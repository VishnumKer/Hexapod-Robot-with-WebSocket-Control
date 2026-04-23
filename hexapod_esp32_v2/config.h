#pragma once

// ============================================================
//  config.h — WiFi credentials, hardware constants (ESP32 v2)
// ============================================================

// ---------- WiFi Access Point ----------
const char *ssid     = "Hexapod";
const char *password = "12345678";

// ---------- PCA9685 Servo Channel Map ----------
//  Ch  0 = Right-Front Hip    Ch  1 = RF Femur    Ch  2 = RF Tibia
//  Ch  3 = Left-Front  Hip    Ch  4 = LF Femur    Ch  5 = LF Tibia
//  Ch  6 = Left-Mid    Hip    Ch  7 = LM Femur    Ch  8 = LM Tibia
//  Ch  9 = Right-Mid   Hip    Ch 10 = RM Femur    Ch 11 = RM Tibia
//  Ch 12 = Left-Back   Hip    Ch 13 = LB Femur    Ch 14 = LB Tibia
//  Ch 15 = Right-Back  Hip

// ---------- XIAO ESP32-S3 Pins ----------
#define I2C_SDA 5
#define I2C_SCL 6
#define LED_PIN 21 

// Extra Servo Pins (Direct GPIO) for RB Leg
// Using D2 and D3 on the XIAO form factor
#define EXTRA_S1_PIN 3  // GPIO 3
#define EXTRA_S2_PIN 4  // GPIO 4

// ---------- Servo PWM range (microseconds) ----------
#define SERVO_MIN_US   600
#define SERVO_MAX_US  2400
#define SERVO_CENTER  1440

// ---------- PCA9685 frequency ----------
#define PWM_FREQ_HZ    50

// ---------- Default step speed ----------
#define DEFAULT_STEP_SPEED  50
#define FAST_STEP_SPEED    300
