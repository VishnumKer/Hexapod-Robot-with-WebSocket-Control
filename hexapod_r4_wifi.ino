// ============================================================
//  Hexapod Controller — Arduino UNO R4 WiFi
//  Refactored from ESP8266 / ESP32 original
//
//  Key changes vs original:
//   • Replaced ESP8266WiFi / ESP8266WebServer with WiFiS3
//     (the built-in library for the R4 WiFi's u-blox NINA module)
//   • Replaced WebSocketsServer with a lightweight hand-rolled
//     WebSocket server because the popular "arduinoWebSockets"
//     library targets ESP cores; the R4 uses a different
//     WiFiServer/WiFiClient API.
//   • Removed <Hash.h> (ESP-specific, not needed here)
//   • LED blink now uses LED_BUILTIN (pin 13 on the R4)
//   • Serial1 is used to talk to the servo controller board
//     (TX1/RX1 — pins D0/D1 on the R4 WiFi header) so the
//     USB serial (Serial) stays free for debug output.
//   • All logic, servo arrays, motion functions, and the web
//     UI are preserved 1-to-1 from the original.
// ============================================================

#include <Adafruit_PWMServoDriver.h> // 16-channel PCA9685 driver
#include <Servo.h>                   // For direct pin PWM servos
#include <WiFiS3.h>                  // Built-in for Arduino UNO R4 WiFi
#include <Wire.h>                    // I2C communication

// ---------- WiFi credentials ----------
const char *ssid = "HexapodWifi";
const char *password = "12345678";

// ---------- Servers ----------
WiFiServer httpServer(80);

// We manage a single WebSocket client manually.
// The R4 WiFi ships no bundled WebSocket library, so we
// implement the minimal RFC-6455 handshake + framing needed
// to communicate with the browser.
WiFiServer wsServer(81);
WiFiClient wsClient;
bool wsConnected = false;

// ---------- Servo Drivers ----------
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();
Servo extraServo1; // For pin D2
Servo extraServo2; // For pin D3
const int PIN_S1 = 2;
const int PIN_S2 = 3;

// Mapping indices from original code to PCA9685 channels or Pins
// Indices: 1, 2, 3, 5, 6, 7, 13, 14, 15, 17, 18, 19, 25, 26, 27, 29, 30, 31
int getPCAChannel(int index) {
  if (index == 1)
    return 0; // right-front
  if (index == 2)
    return 1;
  if (index == 3)
    return 2;
  if (index == 5)
    return 3; // left-front
  if (index == 6)
    return 4;
  if (index == 7)
    return 5;
  if (index == 13)
    return 6; // left-middle
  if (index == 14)
    return 7;
  if (index == 15)
    return 8;
  if (index == 17)
    return 9; // right-middle
  if (index == 18)
    return 10;
  if (index == 19)
    return 11;
  if (index == 25)
    return 12; // left-back
  if (index == 26)
    return 13;
  if (index == 27)
    return 14;
  if (index == 29)
    return 15; // right-back
  return -1;   // Not on PCA
}

// ---------- State ----------
String CommOut = "";
String CommIn = "";
String lastComm = "";

int StepSpeed = 50;
int lastSpeed = 50;

int SMov[32] = {1440, 1440, 1440, 0,    1440, 1440, 1440, 0,    0,    0, 0,
                0,    1440, 1440, 1440, 0,    1440, 1440, 1440, 0,    0, 0,
                0,    0,    1440, 1440, 1440, 0,    1440, 1440, 1440, 0};

int SAdj[32] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

int StaBlink = 0;
int IntBlink = 0;
int ClawPos = 1500;

// ============================================================
//  Embedded web page (identical UI to the original)
// ============================================================
static const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html><head>
<meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=0">
<title>Arduino R4 Spider Hexapod</title>
<style>
body{background-color:#808080;font-family:Arial,Helvetica,Sans-Serif;color:#000}
#JD{text-align:center;font-family:"Lucida Sans Unicode","Lucida Grande",sans-serif;font-size:24px}
.foot{text-align:center;font-family:"Comic Sans MS",cursive;font-size:9px;color:#F00}
.button{border:none;color:white;padding:20px;text-align:center;display:inline-block;
        font-size:16px;margin:4px 2px;cursor:pointer;border-radius:12px;width:100%}
.red{background-color:#F00}.green{background-color:#090}
.yellow{background-color:#F90}.blue{background-color:#03C}
</style>
<script>
var websock;
function start(){
  websock=new WebSocket('ws://'+window.location.hostname+':81/');
  websock.onopen=function(e){console.log('ws open');};
  websock.onclose=function(e){console.log('ws close');};
  websock.onerror=function(e){console.log(e);};
  websock.onmessage=function(e){
    var el=document.getElementById('ledstatus');
    if(e.data==='ledon'){el.style.color='red';}
    else if(e.data==='ledoff'){el.style.color='black';}
  };
}
function buttonclick(e){websock.send(e.id);}
</script>
</head>
<body onload="javascript:start();">
&nbsp;
<table width="100%" border="1"><tr><td bgcolor="#FFFF33" id="JD">Quadruped Controller</td></tr></table>
<table width="100" height="249" border="0" align="center">
<tr>
  <td>&nbsp;</td>
  <td align="center"><button id="w 1 1" type="button" onclick="buttonclick(this);" class="button green">Forward</button></td>
  <td>&nbsp;</td>
</tr><tr>
  <td align="center"><button id="w 3 1" type="button" onclick="buttonclick(this);" class="button green">Turn_Left</button></td>
  <td align="center"><button id="w 0 1" type="button" onclick="buttonclick(this);" class="button red">Stop_all</button></td>
  <td align="center"><button id="w 4 1" type="button" onclick="buttonclick(this);" class="button green">Turn_Right</button></td>
</tr><tr>
  <td>&nbsp;</td>
  <td align="center"><button id="w 2 1" type="button" onclick="buttonclick(this);" class="button green">Backward</button></td>
  <td>&nbsp;</td>
</tr><tr>
  <td align="center"><button id="w 5 3" type="button" onclick="buttonclick(this);" class="button yellow">Shake</button></td>
  <td align="center"><button id="w 8 5" type="button" onclick="buttonclick(this);" class="button blue">Head_up</button></td>
  <td align="center"><button id="w 6 3" type="button" onclick="buttonclick(this);" class="button yellow">Wave</button></td>
</tr><tr>
  <td align="center"><button id="w 16" type="button" onclick="buttonclick(this);" class="button blue">Twist_Left</button></td>
  <td align="center"><button id="w 9 5" type="button" onclick="buttonclick(this);" class="button blue">Head_down</button></td>
  <td align="center"><button id="w 17" type="button" onclick="buttonclick(this);" class="button blue">Twist_Right</button></td>
</tr><tr>
  <td align="center"><button id="w 11 5" type="button" onclick="buttonclick(this);" class="button blue">Body_left</button></td>
  <td align="center"><button id="w 13" type="button" onclick="buttonclick(this);" class="button blue">Body_higher</button></td>
  <td align="center"><button id="w 10 5" type="button" onclick="buttonclick(this);" class="button blue">Body_right</button></td>
</tr><tr>
  <td align="center"><button id="w 12" type="button" onclick="buttonclick(this);" class="button yellow">Service</button></td>
  <td align="center"><button id="w 14" type="button" onclick="buttonclick(this);" class="button blue">Body_lower</button></td>
  <td align="center"><button id="w 15" type="button" onclick="buttonclick(this);" class="button yellow">Reset_Pose</button></td>
</tr><tr>
  <td align="center"><button id="w 0 0" type="button" onclick="buttonclick(this);" class="button yellow">Walk</button></td>
  <td>&nbsp;</td>
  <td align="center"><button id="w 7 1" type="button" onclick="buttonclick(this);" class="button yellow">Run</button></td>
</tr>
</table>
<p class="foot">Arduino UNO R4 WiFi Hexapod Controller</p>
</body></html>
)rawliteral";

// ============================================================
//  Minimal WebSocket helpers (RFC-6455)
// ============================================================

// Base64 encode (needed for the handshake accept key)
static const char b64chars[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

String base64Encode(const uint8_t *data, size_t len) {
  String out;
  for (size_t i = 0; i < len; i += 3) {
    uint8_t b0 = data[i];
    uint8_t b1 = (i + 1 < len) ? data[i + 1] : 0;
    uint8_t b2 = (i + 2 < len) ? data[i + 2] : 0;
    out += b64chars[b0 >> 2];
    out += b64chars[((b0 & 3) << 4) | (b1 >> 4)];
    out += (i + 1 < len) ? b64chars[((b1 & 0xF) << 2) | (b2 >> 6)] : '=';
    out += (i + 2 < len) ? b64chars[b2 & 0x3F] : '=';
  }
  return out;
}

// SHA-1 (needed for the WebSocket accept key)
void sha1(const uint8_t *msg, size_t len, uint8_t digest[20]) {
  uint32_t h0 = 0x67452301, h1 = 0xEFCDAB89, h2 = 0x98BADCFE, h3 = 0x10325476,
           h4 = 0xC3D2E1F0;
  // Pad message
  size_t padLen = ((len + 9 + 63) / 64) * 64;
  uint8_t *buf = (uint8_t *)calloc(padLen, 1);
  if (!buf)
    return;
  memcpy(buf, msg, len);
  buf[len] = 0x80;
  uint64_t bitLen = (uint64_t)len * 8;
  for (int i = 0; i < 8; i++)
    buf[padLen - 1 - i] = (bitLen >> (8 * i)) & 0xFF;
  // Process blocks
  for (size_t blk = 0; blk < padLen; blk += 64) {
    uint32_t w[80];
    for (int i = 0; i < 16; i++)
      w[i] = ((uint32_t)buf[blk + 4 * i] << 24) |
             ((uint32_t)buf[blk + 4 * i + 1] << 16) |
             ((uint32_t)buf[blk + 4 * i + 2] << 8) | buf[blk + 4 * i + 3];
    for (int i = 16; i < 80; i++) {
      uint32_t x = w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16];
      w[i] = (x << 1) | (x >> 31);
    }
    uint32_t a = h0, b = h1, c = h2, d = h3, e = h4;
    for (int i = 0; i < 80; i++) {
      uint32_t f, k;
      if (i < 20) {
        f = (b & c) | ((~b) & d);
        k = 0x5A827999;
      } else if (i < 40) {
        f = b ^ c ^ d;
        k = 0x6ED9EBA1;
      } else if (i < 60) {
        f = (b & c) | (b & d) | (c & d);
        k = 0x8F1BBCDC;
      } else {
        f = b ^ c ^ d;
        k = 0xCA62C1D6;
      }
      uint32_t temp = ((a << 5) | (a >> 27)) + f + e + k + w[i];
      e = d;
      d = c;
      c = (b << 30) | (b >> 2);
      b = a;
      a = temp;
    }
    h0 += a;
    h1 += b;
    h2 += c;
    h3 += d;
    h4 += e;
  }
  free(buf);
  uint32_t hh[5] = {h0, h1, h2, h3, h4};
  for (int i = 0; i < 5; i++)
    for (int j = 3; j >= 0; j--)
      digest[i * 4 + (3 - j)] = (hh[i] >> (j * 8)) & 0xFF;
}

// Perform the HTTP→WebSocket upgrade handshake
bool wsHandshake(WiFiClient &client) {
  String req = "";
  unsigned long t = millis();
  while (millis() - t < 2000) {
    while (client.available()) {
      char c = client.read();
      req += c;
      if (req.endsWith("\r\n\r\n"))
        goto done;
    }
  }
done:
  // Extract Sec-WebSocket-Key
  int ki = req.indexOf("Sec-WebSocket-Key: ");
  if (ki < 0)
    return false;
  ki += 19;
  int ke = req.indexOf("\r\n", ki);
  String key = req.substring(ki, ke);
  key.trim();
  // Compute accept key
  String magic = key + "258EAFA5-E914-47DA-95CA-C5AB0DC85B11";
  uint8_t sha[20];
  sha1((const uint8_t *)magic.c_str(), magic.length(), sha);
  String accept = base64Encode(sha, 20);
  // Send response
  client.print("HTTP/1.1 101 Switching Protocols\r\n"
               "Upgrade: websocket\r\n"
               "Connection: Upgrade\r\n"
               "Sec-WebSocket-Accept: " +
               accept + "\r\n\r\n");
  return true;
}

// Read a text frame from a connected WS client.
// Returns the payload string, or "" if nothing available.
String wsRead(WiFiClient &client) {
  if (!client.available())
    return "";
  uint8_t b0 = client.read();
  uint8_t b1 = client.read();
  bool masked = b1 & 0x80;
  uint64_t plen = b1 & 0x7F;
  if (plen == 126) {
    plen = ((uint16_t)client.read() << 8) | client.read();
  } else if (plen == 127) {
    plen = 0;
    for (int i = 0; i < 8; i++)
      plen = (plen << 8) | client.read();
  }
  uint8_t mask[4] = {0, 0, 0, 0};
  if (masked)
    for (int i = 0; i < 4; i++)
      mask[i] = client.read();
  String payload = "";
  for (uint64_t i = 0; i < plen; i++) {
    uint8_t c = client.read();
    payload += (char)(masked ? (c ^ mask[i % 4]) : c);
  }
  // Check for close frame (opcode 8)
  if ((b0 & 0x0F) == 8) {
    client.stop();
    wsConnected = false;
    return "";
  }
  return payload;
}

// Send a text frame to the WS client
void wsSend(WiFiClient &client, const String &msg) {
  if (!client.connected())
    return;
  uint8_t hdr[2];
  hdr[0] = 0x81; // FIN + text opcode
  size_t len = msg.length();
  if (len < 126) {
    hdr[1] = (uint8_t)len;
    client.write(hdr, 2);
  } else {
    hdr[1] = 126;
    client.write(hdr, 2);
    client.write((uint8_t)(len >> 8));
    client.write((uint8_t)(len & 0xFF));
  }
  client.print(msg);
}

// ============================================================
//  setup()
// ============================================================
void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200); // USB debug

  // Initialize PCA9685
  pwm.begin();
  pwm.setPWMFreq(50); // Standard 50Hz for servos

  // Initialize direct pin servos
  extraServo1.attach(PIN_S1);
  extraServo2.attach(PIN_S2);

  Serial.println(">> Hexapod R4 WiFi starting…");

  // Start as Access Point
  WiFi.beginAP(ssid, password);
  delay(1000);

  IPAddress myIP = WiFi.localIP();
  Serial.print("AP IP: ");
  Serial.println(myIP);

  httpServer.begin();
  wsServer.begin();
  Serial.println("HTTP server on :80, WS server on :81");
}

// ============================================================
//  loop()
// ============================================================
void loop() {
  // ---- heartbeat blink ----
  IntBlink++;
  if (IntBlink >= 5000) {
    StaBlink = !StaBlink;
    digitalWrite(LED_BUILTIN, StaBlink ? HIGH : LOW);
    IntBlink = 0;
  }

  // ---- HTTP: serve the web page ----
  WiFiClient httpClient = httpServer.available();
  if (httpClient) {
    String req = "";
    unsigned long t = millis();
    while (httpClient.connected() && millis() - t < 1000) {
      if (httpClient.available()) {
        char c = httpClient.read();
        req += c;
        if (req.endsWith("\r\n\r\n"))
          break;
      }
    }
    if (req.startsWith("GET")) {
      httpClient.println("HTTP/1.1 200 OK");
      httpClient.println("Content-Type: text/html");
      httpClient.println("Connection: close");
      httpClient.println();
      // Send PROGMEM string in chunks
      const int CHUNK = 128;
      int htmlLen = strlen_P(INDEX_HTML);
      for (int i = 0; i < htmlLen; i += CHUNK) {
        char buf[CHUNK + 1];
        int n = min(CHUNK, htmlLen - i);
        memcpy_P(buf, INDEX_HTML + i, n);
        buf[n] = '\0';
        httpClient.print(buf);
      }
    }
    httpClient.stop();
  }

  // ---- WebSocket: accept new connections ----
  if (!wsConnected) {
    WiFiClient newClient = wsServer.available();
    if (newClient && newClient.connected()) {
      if (wsHandshake(newClient)) {
        wsClient = newClient;
        wsConnected = true;
        Serial.println("WS client connected");
      }
    }
  }

  // ---- WebSocket: read incoming messages ----
  if (wsConnected) {
    if (!wsClient.connected()) {
      wsConnected = false;
    } else {
      String msg = wsRead(wsClient);
      if (msg.length() > 0) {
        lastComm = CommOut;
        CommOut = msg;
        Serial.print("WS rx: ");
        Serial.println(CommOut);
        // Echo back to client (mirrors original broadcastTXT)
        wsSend(wsClient, CommOut);
      }
    }
  }

  // ---- Dispatch commands (identical to original) ----
  if (CommOut == "w 0 1")
    Move_STP();
  if (CommOut == "w 1 1")
    Move_FWD();
  if (CommOut == "w 2 1")
    Move_BWD();
  if (CommOut == "w 3 1")
    Move_LFT();
  if (CommOut == "w 4 1")
    Move_RGT();

  if (CommOut == "w 5 3") {
    lastSpeed = StepSpeed;
    StepSpeed = 300;
    Move_SHK();
    StepSpeed = lastSpeed;
    CommOut = lastComm;
  }
  if (CommOut == "w 6 3") {
    lastSpeed = StepSpeed;
    StepSpeed = 300;
    Move_WAV();
    StepSpeed = lastSpeed;
    CommOut = lastComm;
  }
  if (CommOut == "w 15") {
    Pos_INT();
    CommOut = lastComm;
  }
  if (CommOut == "w 12") {
    Pos_SRV();
    CommOut = lastComm;
  }
  if (CommOut == "w 11 5") {
    Adj_LF();
    CommOut = lastComm;
  }
  if (CommOut == "w 10 5") {
    Adj_RG();
    CommOut = lastComm;
  }
  if (CommOut == "w 8 5") {
    Adj_HU();
    CommOut = lastComm;
  }
  if (CommOut == "w 9 5") {
    Adj_HD();
    CommOut = lastComm;
  }
  if (CommOut == "w 13") {
    Adj_HG();
    CommOut = lastComm;
  }
  if (CommOut == "w 14") {
    Adj_LW();
    CommOut = lastComm;
  }
  if (CommOut == "w 16") {
    Adj_TL();
    CommOut = lastComm;
  }
  if (CommOut == "w 17") {
    Adj_TR();
    CommOut = lastComm;
  }
  if (CommOut == "w 0 0") {
    StepSpeed = 300;
    CommOut = lastComm;
  }
  if (CommOut == "w 7 1") {
    StepSpeed = 50;
    CommOut = lastComm;
  }
  if (CommOut == "w 20") {
    ClwCls();
    CommOut = lastComm;
  }
  if (CommOut == "w 21") {
    ClwOpn();
    CommOut = lastComm;
  }
}

// ============================================================
//  Serial comms to servo controller board
//  (Serial1 = TX1/RX1 on the R4 WiFi — connect to your SSC-32
//   or compatible board here instead of the USB port)
// ============================================================
void Send_Comm() {
  for (int i = 1; i < 32; i++) {
    if (SMov[i] >= 600 && SMov[i] <= 2400) {
      int us = SMov[i];
      int pcaChan = getPCAChannel(i);

      if (pcaChan != -1) {
        // Convert microseconds to PCA9685 ticks (0-4095)
        // 50Hz frequency means 20,000us per cycle
        uint16_t pulses = (uint16_t)(us * 4096.0 / 20000.0);
        pwm.setPWM(pcaChan, 0, pulses);
      } else if (i == 30) {
        extraServo1.writeMicroseconds(us);
      } else if (i == 31) {
        extraServo2.writeMicroseconds(us);
      }
    }
  }
  // The original code used T<StepSpeed> to control the speed of interpolation.
  // PCA9685/Servo are immediate. To simulate the delay, we wait here.
  wait_serial_return_ok();
}

void wait_serial_return_ok() {
  // We simulate the time it takes for the servo board to complete the move
  // while keeping the web server alive.
  unsigned long startWait = millis();
  while (millis() - startWait < (unsigned long)StepSpeed) {
    // Keep WiFi stack alive while waiting
    WiFiClient httpClient2 = httpServer.available();
    if (httpClient2) {
      httpClient2.stop();
    } // ignore during motion
    yield();
  }
}

// ============================================================
//  Motion & Adjustment functions — unchanged from original
// ============================================================

void ClwOpn() {
  // Claw removed per user request
}

void ClwCls() {
  // Claw removed per user request
}

void Pos_SRV() {
  lastSpeed = StepSpeed;
  StepSpeed = 50;
  SMov[29] = SAdj[29] + 1440;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1440;
  SMov[17] = SAdj[17] + 1440;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1440;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1440;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1440;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1440;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1440;
  Send_Comm();
  StepSpeed = lastSpeed;
}

void Pos_INT() {
  for (int i = 0; i < 32; i++)
    SAdj[i] = 0;
  Send_Comm();
  Pos_SRV();
}

void Move_STP() {
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1440;
  Send_Comm();
}

void Move_SHK() {
  SMov[5] = SAdj[5] + 1117;
  SMov[6] = SAdj[6] + 2218;
  SMov[7] = SAdj[7] + 1828;
  Send_Comm();
  SMov[7] = SAdj[7] + 1246;
  Send_Comm();
  SMov[7] = SAdj[7] + 1795;
  Send_Comm();
  SMov[7] = SAdj[7] + 1182;
  Send_Comm();
  SMov[7] = SAdj[7] + 1763;
  Send_Comm();
  SMov[7] = SAdj[7] + 1117;
  Send_Comm();
  SMov[5] = SAdj[5] + 1440;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  Send_Comm();
}

void Move_WAV() {
  SMov[5] = SAdj[5] + 1058;
  SMov[6] = SAdj[6] + 1975;
  SMov[7] = SAdj[7] + 2280;
  Send_Comm();
  SMov[5] = SAdj[5] + 1478;
  Send_Comm();
  SMov[5] = SAdj[5] + 1096;
  Send_Comm();
  SMov[5] = SAdj[5] + 1478;
  Send_Comm();
  SMov[5] = SAdj[5] + 1096;
  Send_Comm();
  SMov[5] = SAdj[5] + 1478;
  Send_Comm();
  SMov[5] = SAdj[5] + 1440;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  Send_Comm();
}

void Adj_HG() {
  SAdj[6] -= 50;
  SAdj[7] += 25;
  SAdj[14] -= 50;
  SAdj[15] += 25;
  SAdj[26] -= 50;
  SAdj[27] += 25;
  SAdj[2] += 50;
  SAdj[3] -= 25;
  SAdj[18] += 50;
  SAdj[19] -= 25;
  SAdj[30] += 50;
  SAdj[31] -= 25;
  Pos_SRV();
}
void Adj_LW() {
  SAdj[6] += 50;
  SAdj[7] -= 25;
  SAdj[14] += 50;
  SAdj[15] -= 25;
  SAdj[26] += 50;
  SAdj[27] -= 25;
  SAdj[2] -= 50;
  SAdj[3] += 25;
  SAdj[18] -= 50;
  SAdj[19] += 25;
  SAdj[30] -= 50;
  SAdj[31] += 25;
  Pos_SRV();
}
void Adj_HU() {
  SAdj[6] -= 50;
  SAdj[7] += 25;
  SAdj[26] += 50;
  SAdj[27] -= 25;
  SAdj[2] += 50;
  SAdj[3] -= 25;
  SAdj[30] -= 50;
  SAdj[31] += 25;
  Pos_SRV();
}
void Adj_HD() {
  SAdj[6] += 50;
  SAdj[7] -= 25;
  SAdj[26] -= 50;
  SAdj[27] += 25;
  SAdj[2] -= 50;
  SAdj[3] += 25;
  SAdj[30] += 50;
  SAdj[31] -= 25;
  Pos_SRV();
}
void Adj_LF() {
  SAdj[6] += 50;
  SAdj[7] -= 25;
  SAdj[14] += 50;
  SAdj[15] -= 25;
  SAdj[26] += 50;
  SAdj[27] -= 25;
  SAdj[2] += 50;
  SAdj[3] -= 25;
  SAdj[18] += 50;
  SAdj[19] -= 25;
  SAdj[30] += 50;
  SAdj[31] -= 25;
  Pos_SRV();
}
void Adj_RG() {
  SAdj[6] -= 50;
  SAdj[7] += 25;
  SAdj[14] -= 50;
  SAdj[15] += 25;
  SAdj[26] -= 50;
  SAdj[27] += 25;
  SAdj[2] -= 50;
  SAdj[3] += 25;
  SAdj[18] -= 50;
  SAdj[19] += 25;
  SAdj[30] -= 50;
  SAdj[31] += 25;
  Pos_SRV();
}
void Adj_TL() {
  SAdj[5] -= 50;
  SAdj[13] -= 50;
  SAdj[25] -= 50;
  SAdj[1] -= 50;
  SAdj[17] -= 50;
  SAdj[29] -= 50;
  Pos_SRV();
}
void Adj_TR() {
  SAdj[5] += 50;
  SAdj[13] += 50;
  SAdj[25] += 50;
  SAdj[1] += 50;
  SAdj[17] += 50;
  SAdj[29] += 50;
  Pos_SRV();
}

void Move_FWD() {
  SMov[29] = SAdj[29] + 1490;
  SMov[30] = SAdj[30] + 790;
  SMov[31] = SAdj[31] + 1990;
  SMov[17] = SAdj[17] + 1625;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1300;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1480;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1830;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1415;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
  SMov[29] = SAdj[29] + 1690;
  SMov[30] = SAdj[30] + 790;
  SMov[31] = SAdj[31] + 1990;
  SMov[17] = SAdj[17] + 1550;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1225;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1555;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1680;
  SMov[14] = SAdj[14] + 2090;
  SMov[15] = SAdj[15] + 990;
  SMov[25] = SAdj[25] + 1490;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
  SMov[29] = SAdj[29] + 1890;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1475;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1150;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1630;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1530;
  SMov[14] = SAdj[14] + 2090;
  SMov[15] = SAdj[15] + 990;
  SMov[25] = SAdj[25] + 1565;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
  SMov[29] = SAdj[29] + 1815;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1400;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1300;
  SMov[2] = SAdj[2] + 790;
  SMov[3] = SAdj[3] + 1890;
  SMov[5] = SAdj[5] + 1700;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1380;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1640;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
  SMov[29] = SAdj[29] + 1740;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1325;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1450;
  SMov[2] = SAdj[2] + 790;
  SMov[3] = SAdj[3] + 1890;
  SMov[5] = SAdj[5] + 1780;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1455;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1590;
  SMov[26] = SAdj[26] + 2090;
  SMov[27] = SAdj[27] + 890;
  Send_Comm();
  SMov[29] = SAdj[29] + 1665;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1250;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1600;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1855;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1530;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1390;
  SMov[26] = SAdj[26] + 2090;
  SMov[27] = SAdj[27] + 890;
  Send_Comm();
  SMov[29] = SAdj[29] + 1590;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1400;
  SMov[18] = SAdj[18] + 790;
  SMov[19] = SAdj[19] + 1890;
  SMov[1] = SAdj[1] + 1525;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1930;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1605;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1190;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
  SMov[29] = SAdj[29] + 1515;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1550;
  SMov[18] = SAdj[18] + 790;
  SMov[19] = SAdj[19] + 1890;
  SMov[1] = SAdj[1] + 1450;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1780;
  SMov[6] = SAdj[6] + 2090;
  SMov[7] = SAdj[7] + 990;
  SMov[13] = SAdj[13] + 1680;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1265;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
  SMov[29] = SAdj[29] + 1440;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1700;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1380;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1630;
  SMov[6] = SAdj[6] + 2090;
  SMov[7] = SAdj[7] + 990;
  SMov[13] = SAdj[13] + 1755;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1340;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
}

void Move_BWD() {
  SMov[29] = SAdj[29] + 1440;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1700;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1380;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1630;
  SMov[6] = SAdj[6] + 2090;
  SMov[7] = SAdj[7] + 990;
  SMov[13] = SAdj[13] + 1755;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1340;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
  SMov[29] = SAdj[29] + 1515;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1550;
  SMov[18] = SAdj[18] + 790;
  SMov[19] = SAdj[19] + 1890;
  SMov[1] = SAdj[1] + 1450;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1780;
  SMov[6] = SAdj[6] + 2090;
  SMov[7] = SAdj[7] + 990;
  SMov[13] = SAdj[13] + 1680;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1265;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
  SMov[29] = SAdj[29] + 1590;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1400;
  SMov[18] = SAdj[18] + 790;
  SMov[19] = SAdj[19] + 1890;
  SMov[1] = SAdj[1] + 1525;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1930;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1605;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1190;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
  SMov[29] = SAdj[29] + 1665;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1250;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1600;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1855;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1530;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1390;
  SMov[26] = SAdj[26] + 2090;
  SMov[27] = SAdj[27] + 890;
  Send_Comm();
  SMov[29] = SAdj[29] + 1740;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1325;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1450;
  SMov[2] = SAdj[2] + 790;
  SMov[3] = SAdj[3] + 1890;
  SMov[5] = SAdj[5] + 1780;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1455;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1590;
  SMov[26] = SAdj[26] + 2090;
  SMov[27] = SAdj[27] + 890;
  Send_Comm();
  SMov[29] = SAdj[29] + 1815;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1400;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1300;
  SMov[2] = SAdj[2] + 790;
  SMov[3] = SAdj[3] + 1890;
  SMov[5] = SAdj[5] + 1855;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1530;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1390;
  SMov[26] = SAdj[26] + 2090;
  SMov[27] = SAdj[27] + 890;
  Send_Comm();
  SMov[29] = SAdj[29] + 1890;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1475;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1150;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1630;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1530;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1565;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
  SMov[29] = SAdj[29] + 1690;
  SMov[30] = SAdj[30] + 790;
  SMov[31] = SAdj[31] + 1990;
  SMov[17] = SAdj[17] + 1550;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1225;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1555;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1680;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1490;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
  SMov[29] = SAdj[29] + 1490;
  SMov[30] = SAdj[30] + 790;
  SMov[31] = SAdj[31] + 1990;
  SMov[17] = SAdj[17] + 1625;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1300;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1480;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1830;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1415;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
}

void Move_LFT() {
  SMov[29] = SAdj[29] + 1490;
  SMov[30] = SAdj[30] + 790;
  SMov[31] = SAdj[31] + 1990;
  SMov[17] = SAdj[17] + 1625;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1300;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1630;
  SMov[6] = SAdj[6] + 2090;
  SMov[7] = SAdj[7] + 990;
  SMov[13] = SAdj[13] + 1755;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1340;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
  SMov[29] = SAdj[29] + 1690;
  SMov[30] = SAdj[30] + 790;
  SMov[31] = SAdj[31] + 1990;
  SMov[17] = SAdj[17] + 1550;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1225;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1780;
  SMov[6] = SAdj[6] + 2090;
  SMov[7] = SAdj[7] + 990;
  SMov[13] = SAdj[13] + 1680;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1265;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
  SMov[29] = SAdj[29] + 1890;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1475;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1150;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1930;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1605;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1190;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
  SMov[29] = SAdj[29] + 1815;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1400;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1300;
  SMov[2] = SAdj[2] + 790;
  SMov[3] = SAdj[3] + 1890;
  SMov[5] = SAdj[5] + 1855;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1530;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1390;
  SMov[26] = SAdj[26] + 2090;
  SMov[27] = SAdj[27] + 890;
  Send_Comm();
  SMov[29] = SAdj[29] + 1740;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1325;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1450;
  SMov[2] = SAdj[2] + 790;
  SMov[3] = SAdj[3] + 1890;
  SMov[5] = SAdj[5] + 1780;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1455;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1590;
  SMov[26] = SAdj[26] + 2090;
  SMov[27] = SAdj[27] + 890;
  Send_Comm();
  SMov[29] = SAdj[29] + 1665;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1250;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1600;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1700;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1380;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1640;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
  SMov[29] = SAdj[29] + 1590;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1400;
  SMov[18] = SAdj[18] + 790;
  SMov[19] = SAdj[19] + 1890;
  SMov[1] = SAdj[1] + 1525;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1630;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1530;
  SMov[14] = SAdj[14] + 2090;
  SMov[15] = SAdj[15] + 990;
  SMov[25] = SAdj[25] + 1565;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
  SMov[29] = SAdj[29] + 1515;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1550;
  SMov[18] = SAdj[18] + 790;
  SMov[19] = SAdj[19] + 1890;
  SMov[1] = SAdj[1] + 1450;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1555;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1680;
  SMov[14] = SAdj[14] + 2090;
  SMov[15] = SAdj[15] + 990;
  SMov[25] = SAdj[25] + 1490;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
  SMov[29] = SAdj[29] + 1440;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1700;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1380;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1480;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1830;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1415;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
}

void Move_RGT() {
  SMov[29] = SAdj[29] + 1440;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1700;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1380;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1480;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1830;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1415;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
  SMov[29] = SAdj[29] + 1515;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1550;
  SMov[18] = SAdj[18] + 790;
  SMov[19] = SAdj[19] + 1890;
  SMov[1] = SAdj[1] + 1450;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1555;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1680;
  SMov[14] = SAdj[14] + 2090;
  SMov[15] = SAdj[15] + 990;
  SMov[25] = SAdj[25] + 1490;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
  SMov[29] = SAdj[29] + 1590;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1400;
  SMov[18] = SAdj[18] + 790;
  SMov[19] = SAdj[19] + 1890;
  SMov[1] = SAdj[1] + 1525;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1630;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1530;
  SMov[14] = SAdj[14] + 2090;
  SMov[15] = SAdj[15] + 990;
  SMov[25] = SAdj[25] + 1565;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
  SMov[29] = SAdj[29] + 1665;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1250;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1600;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1700;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1380;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1640;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
  SMov[29] = SAdj[29] + 1740;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1325;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1450;
  SMov[2] = SAdj[2] + 790;
  SMov[3] = SAdj[3] + 1890;
  SMov[5] = SAdj[5] + 1780;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1455;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1590;
  SMov[26] = SAdj[26] + 2090;
  SMov[27] = SAdj[27] + 890;
  Send_Comm();
  SMov[29] = SAdj[29] + 1815;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1400;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1300;
  SMov[2] = SAdj[2] + 790;
  SMov[3] = SAdj[3] + 1890;
  SMov[5] = SAdj[5] + 1855;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1530;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1390;
  SMov[26] = SAdj[26] + 2090;
  SMov[27] = SAdj[27] + 890;
  Send_Comm();
  SMov[29] = SAdj[29] + 1890;
  SMov[30] = SAdj[30] + 1440;
  SMov[31] = SAdj[31] + 1490;
  SMov[17] = SAdj[17] + 1475;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1150;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1930;
  SMov[6] = SAdj[6] + 1440;
  SMov[7] = SAdj[7] + 1440;
  SMov[13] = SAdj[13] + 1605;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1190;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
  SMov[29] = SAdj[29] + 1690;
  SMov[30] = SAdj[30] + 790;
  SMov[31] = SAdj[31] + 1990;
  SMov[17] = SAdj[17] + 1550;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1225;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1780;
  SMov[6] = SAdj[6] + 2090;
  SMov[7] = SAdj[7] + 990;
  SMov[13] = SAdj[13] + 1680;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1265;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
  SMov[29] = SAdj[29] + 1490;
  SMov[30] = SAdj[30] + 790;
  SMov[31] = SAdj[31] + 1990;
  SMov[17] = SAdj[17] + 1625;
  SMov[18] = SAdj[18] + 1440;
  SMov[19] = SAdj[19] + 1440;
  SMov[1] = SAdj[1] + 1300;
  SMov[2] = SAdj[2] + 1440;
  SMov[3] = SAdj[3] + 1440;
  SMov[5] = SAdj[5] + 1630;
  SMov[6] = SAdj[6] + 2090;
  SMov[7] = SAdj[7] + 990;
  SMov[13] = SAdj[13] + 1755;
  SMov[14] = SAdj[14] + 1440;
  SMov[15] = SAdj[15] + 1440;
  SMov[25] = SAdj[25] + 1340;
  SMov[26] = SAdj[26] + 1440;
  SMov[27] = SAdj[27] + 1390;
  Send_Comm();
}
