#pragma once

// ============================================================
//  servo_control.h — Servo state arrays and control (ESP32 v2)
//
//  Index 0-15  -> PCA9685 channels
//  Index 16-17 -> Extra GPIO pins (D2/D3)
// ============================================================

#include <Adafruit_PWMServoDriver.h>
#include <ESP32Servo.h>
#include <WiFi.h>
#include "config.h"

extern Adafruit_PWMServoDriver pwm;
extern Servo extraServo1;
extern Servo extraServo2;
extern WiFiServer httpServer;
extern int StepSpeed;

// ---------- Servo state arrays (18 elements) ----------
int SMov[18] = {
  SERVO_CENTER, SERVO_CENTER, SERVO_CENTER,
  SERVO_CENTER, SERVO_CENTER, SERVO_CENTER,
  SERVO_CENTER, SERVO_CENTER, SERVO_CENTER,
  SERVO_CENTER, SERVO_CENTER, SERVO_CENTER,
  SERVO_CENTER, SERVO_CENTER, SERVO_CENTER,
  SERVO_CENTER, SERVO_CENTER, SERVO_CENTER
};

int SAdj[18] = { 0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0 };

void wait_serial_return_ok() {
  unsigned long startWait = millis();
  while (millis() - startWait < (unsigned long)StepSpeed) {
    WiFiClient c = httpServer.available();
    if (c) c.stop();
    yield();
  }
}

void Send_Comm() {
  for (int i = 0; i < 18; i++) {
    if (SMov[i] >= SERVO_MIN_US && SMov[i] <= SERVO_MAX_US) {
      if (i < 16) {
        // PCA9685
        uint16_t ticks = (uint16_t)(SMov[i] * 4096.0 / 20000.0);
        pwm.setPWM(i, 0, ticks);
      } else if (i == 16) {
        extraServo1.writeMicroseconds(SMov[i]);
      } else if (i == 17) {
        extraServo2.writeMicroseconds(SMov[i]);
      }
    }
  }
  wait_serial_return_ok();
}

void Pos_SRV() {
  int lastSpeed = StepSpeed;
  StepSpeed = DEFAULT_STEP_SPEED;
  for (int i = 0; i < 18; i++)
    SMov[i] = SAdj[i] + SERVO_CENTER;
  Send_Comm();
  StepSpeed = lastSpeed;
}

void Pos_INT() {
  for (int i = 0; i < 18; i++) SAdj[i] = 0;
  Send_Comm();
  Pos_SRV();
}

void Move_STP() {
  SMov[4] = SAdj[4] + SERVO_CENTER;
  SMov[5] = SAdj[5] + SERVO_CENTER;
  SMov[16] = SAdj[16] + SERVO_CENTER;
  SMov[17] = SAdj[17] + SERVO_CENTER;
  Send_Comm();
}
