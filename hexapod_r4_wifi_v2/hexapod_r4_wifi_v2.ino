// ============================================================
//  hexapod_r4_wifi_v2.ino — Main entry point (18 Servos)
// ============================================================

#include <Adafruit_PWMServoDriver.h>
#include <Servo.h>
#include <WiFiS3.h>
#include <Wire.h>

#include "config.h"
#include "webpage.h"
#include "websocket.h"
#include "servo_control.h"
#include "motion.h"

// ---------- Hardware objects ----------
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();
Servo extraServo1;
Servo extraServo2;

WiFiServer httpServer(80);
WiFiServer wsServer(81);
WiFiClient wsClient;
bool wsConnected = false;

String CommOut  = "";
String lastComm = "";

int StepSpeed = DEFAULT_STEP_SPEED;
int lastSpeed = DEFAULT_STEP_SPEED;

int StaBlink = 0;
int IntBlink = 0;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);

  pwm.begin();
  pwm.setPWMFreq(PWM_FREQ_HZ);

  // Initialize direct pin servos (Pins D2 and D3)
  extraServo1.attach(EXTRA_S1_PIN);
  extraServo2.attach(EXTRA_S2_PIN);

  Serial.println(">> Hexapod R4 WiFi v2 starting...");

  WiFi.beginAP(ssid, password);
  delay(1000);

  Serial.print("AP IP: ");
  Serial.println(WiFi.localIP());

  httpServer.begin();
  wsServer.begin();
  Serial.println("HTTP :80  |  WS :81");
}

void loop() {
  if (++IntBlink >= 5000) {
    StaBlink = !StaBlink;
    digitalWrite(LED_BUILTIN, StaBlink ? HIGH : LOW);
    IntBlink = 0;
  }

  WiFiClient httpClient = httpServer.available();
  if (httpClient) {
    bool currentLineIsBlank = true;
    String req = "";
    while (httpClient.connected()) {
      if (httpClient.available()) {
        char c = httpClient.read();
        req += c;
        if (c == '\n' && currentLineIsBlank) {
          // End of HTTP headers
          if (req.startsWith("GET")) {
            httpClient.println("HTTP/1.1 200 OK");
            httpClient.println("Content-Type: text/html");
            httpClient.println("Connection: close");
            httpClient.println();
            
            const int CHUNK = 512;
            int len = strlen_P(INDEX_HTML);
            for (int i = 0; i < len; i += CHUNK) {
              char buf[CHUNK + 1];
              int n = min(CHUNK, len - i);
              memcpy_P(buf, INDEX_HTML + i, n);
              buf[n] = '\0';
              httpClient.write(buf, n);
            }
          }
          break;
        }
        if (c == '\n') currentLineIsBlank = true;
        else if (c != '\r') currentLineIsBlank = false;
      }
    }
    delay(1);
    httpClient.stop();
  }

  if (!wsConnected) {
    WiFiClient newClient = wsServer.available();
    if (newClient && newClient.connected()) {
      if (wsHandshake(newClient)) {
        wsClient    = newClient;
        wsConnected = true;
        Serial.println("WS client connected");
      }
    }
  }

  if (wsConnected) {
    if (!wsClient.connected()) {
      wsConnected = false;
    } else {
      String msg = wsRead(wsClient, wsConnected);
      if (msg.length() > 0) {
        lastComm = CommOut;
        CommOut  = msg;
        Serial.print("WS rx: ");
        Serial.println(CommOut);
        wsSend(wsClient, CommOut);
      }
    }
  }

  if (CommOut == "w 0 1") { Move_STP(); return; }
  if (CommOut == "w 1 1") { Move_FWD(); return; }
  if (CommOut == "w 2 1") { Move_BWD(); return; }
  if (CommOut == "w 3 1") { Move_LFT(); return; }
  if (CommOut == "w 4 1") { Move_RGT(); return; }
  if (CommOut == "w 5 3") { lastSpeed = StepSpeed; StepSpeed = FAST_STEP_SPEED; Move_SHK(); StepSpeed = lastSpeed; CommOut = lastComm; return; }
  if (CommOut == "w 6 3") { lastSpeed = StepSpeed; StepSpeed = FAST_STEP_SPEED; Move_WAV(); StepSpeed = lastSpeed; CommOut = lastComm; return; }
  if (CommOut == "w 15")   { Pos_INT(); CommOut = lastComm; return; }
  if (CommOut == "w 11 5") { Adj_LF();  CommOut = lastComm; return; }
  if (CommOut == "w 10 5") { Adj_RG();  CommOut = lastComm; return; }
  if (CommOut == "w 8 5")  { Adj_HU();  CommOut = lastComm; return; }
  if (CommOut == "w 9 5")  { Adj_HD();  CommOut = lastComm; return; }
  if (CommOut == "w 13")   { Adj_HG();  CommOut = lastComm; return; }
  if (CommOut == "w 14")   { Adj_LW();  CommOut = lastComm; return; }
  if (CommOut == "w 16")   { Adj_TL();  CommOut = lastComm; return; }
  if (CommOut == "w 17")   { Adj_TR();  CommOut = lastComm; return; }
}
