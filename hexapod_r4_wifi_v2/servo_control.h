#pragma once

// ============================================================
//  servo_control.h — Servo state arrays and control (R4 v2)
//
//  Index 0-15  -> PCA9685 channels
//  Index 16-17 -> Extra Arduino pins (D2/D3)
// ============================================================

#include <Adafruit_PWMServoDriver.h>
#include <Servo.h>
#include <WiFiS3.h>
#include "config.h"

extern Adafruit_PWMServoDriver pwm;
extern Servo extraServo1;
extern Servo extraServo2;
extern WiFiServer httpServer;
extern int StepSpeed;

// ---------- Servo state arrays (18 elements) ----------
int SMov[18] = {
  SERVO_CENTER, SERVO_CENTER, SERVO_CENTER, // 0-2
  SERVO_CENTER, SERVO_CENTER, SERVO_CENTER, // 3-5
  SERVO_CENTER, SERVO_CENTER, SERVO_CENTER, // 6-8
  SERVO_CENTER, SERVO_CENTER, SERVO_CENTER, // 9-11
  SERVO_CENTER, SERVO_CENTER, SERVO_CENTER, // 12-14
  SERVO_CENTER, SERVO_CENTER, SERVO_CENTER  // 15, 16(D2), 17(D3)
};

int SAdj[18] = { 0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0,0,0, 0,0 };

void wait_serial_return_ok() {
  unsigned long startWait = millis();
  while (millis() - startWait < (unsigned long)StepSpeed) {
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
  // Stop RB femur/tibia too
  SMov[16] = SAdj[16] + SERVO_CENTER;
  SMov[17] = SAdj[17] + SERVO_CENTER;
  Send_Comm();
}
