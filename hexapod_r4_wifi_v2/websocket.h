#pragma once

// ============================================================
//  websocket.h — Minimal RFC-6455 WebSocket server helpers
//
//  Implements only what the Arduino needs:
//    - SHA-1 hash (for the handshake accept key)
//    - Base-64 encode
//    - HTTP → WebSocket upgrade handshake
//    - Read a single text frame from a client
//    - Send a single text frame to a client
// ============================================================

#include <WiFiS3.h>

// ---- Base-64 encoder ----------------------------------------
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

// ---- SHA-1 hash (needed for the WS accept key) ---------------
void sha1(const uint8_t *msg, size_t len, uint8_t digest[20]) {
  uint32_t h0 = 0x67452301, h1 = 0xEFCDAB89, h2 = 0x98BADCFE,
           h3 = 0x10325476, h4 = 0xC3D2E1F0;

  size_t padLen = ((len + 9 + 63) / 64) * 64;
  uint8_t buf[128]; // Handshake keys are always short
  if (padLen > 128) return; 
  memset(buf, 0, padLen);
  memcpy(buf, msg, len);
  buf[len] = 0x80;
  uint64_t bitLen = (uint64_t)len * 8;
  for (int i = 0; i < 8; i++)
    buf[padLen - 1 - i] = (bitLen >> (8 * i)) & 0xFF;

  for (size_t blk = 0; blk < padLen; blk += 64) {
    uint32_t w[80];
    for (int i = 0; i < 16; i++)
      w[i] = ((uint32_t)buf[blk + 4*i]     << 24) |
             ((uint32_t)buf[blk + 4*i + 1] << 16) |
             ((uint32_t)buf[blk + 4*i + 2] <<  8) |
                        buf[blk + 4*i + 3];
    for (int i = 16; i < 80; i++) {
      uint32_t x = w[i-3] ^ w[i-8] ^ w[i-14] ^ w[i-16];
      w[i] = (x << 1) | (x >> 31);
    }
    uint32_t a=h0, b=h1, c=h2, d=h3, e=h4;
    for (int i = 0; i < 80; i++) {
      uint32_t f, k;
      if      (i < 20) { f = (b & c) | ((~b) & d); k = 0x5A827999; }
      else if (i < 40) { f = b ^ c ^ d;              k = 0x6ED9EBA1; }
      else if (i < 60) { f = (b&c)|(b&d)|(c&d);     k = 0x8F1BBCDC; }
      else             { f = b ^ c ^ d;              k = 0xCA62C1D6; }
      uint32_t temp = ((a << 5) | (a >> 27)) + f + e + k + w[i];
      e = d; d = c; c = (b << 30) | (b >> 2); b = a; a = temp;
    }
    h0 += a; h1 += b; h2 += c; h3 += d; h4 += e;
  }
  uint32_t hh[5] = {h0, h1, h2, h3, h4};
  for (int i = 0; i < 5; i++)
    for (int j = 3; j >= 0; j--)
      digest[i * 4 + (3 - j)] = (hh[i] >> (j * 8)) & 0xFF;
}

// ---- HTTP → WebSocket upgrade handshake ----------------------
// Returns true on success, false if the request had no WS key.
bool wsHandshake(WiFiClient &client) {
  String req = "";
  req.reserve(256);
  unsigned long t = millis();
  while (millis() - t < 1500) {
    if (client.available()) {
      char c = client.read();
      req += c;
      if (req.endsWith("\r\n\r\n")) goto done;
    }
  }
done:
  int ki = req.indexOf("Sec-WebSocket-Key: ");
  if (ki < 0) return false;
  ki += 19;
  int ke = req.indexOf("\r\n", ki);
  String key = req.substring(ki, ke);
  key.trim();

  String magic = key + "258EAFA5-E914-47DA-95CA-C5AB0DC85B11";
  uint8_t sha[20];
  sha1((const uint8_t *)magic.c_str(), magic.length(), sha);
  String accept = base64Encode(sha, 20);

  client.print("HTTP/1.1 101 Switching Protocols\r\n"
               "Upgrade: websocket\r\n"
               "Connection: Upgrade\r\n"
               "Sec-WebSocket-Accept: " + accept + "\r\n\r\n");
  return true;
}

// ---- Read one text frame from the client ---------------------
// Returns the payload string, or "" if nothing is available.
// Also handles close frames (opcode 8) by stopping the client.
String wsRead(WiFiClient &client, bool &wsConnected) {
  if (!client.available()) return "";

  uint8_t  b0     = client.read();
  uint8_t  b1     = client.read();
  bool     masked = b1 & 0x80;
  uint64_t plen   = b1 & 0x7F;

  if (plen == 126) {
    plen = ((uint16_t)client.read() << 8) | client.read();
  } else if (plen == 127) {
    plen = 0;
    for (int i = 0; i < 8; i++) plen = (plen << 8) | client.read();
  }

  uint8_t mask[4] = {0, 0, 0, 0};
  if (masked) for (int i = 0; i < 4; i++) mask[i] = client.read();

  String payload = "";
  if (plen > 0 && plen < 1024) {
    payload.reserve((size_t)plen);
    for (uint64_t i = 0; i < plen; i++) {
      uint8_t c = client.read();
      payload += (char)(masked ? (c ^ mask[i % 4]) : c);
    }
  }

  // Close frame — opcode 8
  if ((b0 & 0x0F) == 8) {
    client.stop();
    wsConnected = false;
    return "";
  }
  return payload;
}

// ---- Send one text frame to the client -----------------------
void wsSend(WiFiClient &client, const String &msg) {
  if (!client.connected()) return;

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
