#pragma once

// ============================================================
//  config.h — WiFi credentials, hardware constants (R4 v2)
// ============================================================

// ---------- WiFi Access Point ----------
const char *ssid     = "HexapodWifi";
const char *password = "12345678";

// ---------- PCA9685 Servo Channel Map ----------
//  Ch  0 = Right-Front Hip    Ch  1 = RF Femur    Ch  2 = RF Tibia
//  Ch  3 = Left-Front  Hip    Ch  4 = LF Femur    Ch  5 = LF Tibia
//  Ch  6 = Left-Mid    Hip    Ch  7 = LM Femur    Ch  8 = LM Tibia
//  Ch  9 = Right-Mid   Hip    Ch 10 = RM Femur    Ch 11 = RM Tibia
//  Ch 12 = Left-Back   Hip    Ch 13 = LB Femur    Ch 14 = LB Tibia
//  Ch 15 = Right-Back  Hip

// ---------- Extra Servo Pins (Direct Arduino) ----------
// Used for the Right-Back leg joints that don't fit on the 16-ch PCA
#define EXTRA_S1_PIN 2  // RB Femur
#define EXTRA_S2_PIN 3  // RB Tibia

// ---------- Servo PWM range (microseconds) ----------
#define SERVO_MIN_US   600
#define SERVO_MAX_US  2400
#define SERVO_CENTER  1440

// ---------- PCA9685 frequency ----------
#define PWM_FREQ_HZ    50

// ---------- Default step speed ----------
#define DEFAULT_STEP_SPEED  50
#define FAST_STEP_SPEED    300
