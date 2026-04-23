# Hexapod R4 WiFi v2 — Technical Guide (18 Servos)

A modular, high-performance hexapod controller for the **Arduino UNO R4 WiFi**. This project implements a full **18-servo** setup (3 per leg) using a 16-channel PCA9685 driver and 2 high-speed Arduino pins.

---

## 🏗️ Technical Workflow

The controller uses a **Multi-Layered Architecture** to handle high-latency WiFi and low-latency motor control simultaneously.

### 1. Networking Layer (HTTP & WebSockets)
- **HTTP Server (:80)**: Serves the control interface (`webpage.h`). To stay within RAM limits, the HTML is stored in **PROGMEM** and streamed in 128-byte chunks.
- **WebSocket Server (:81)**: Once the UI loads, it upgrades the connection to a raw WebSocket (RFC-6455). This allows bi-directional, near-zero-latency communication.

### 2. Command Dispatch Layer
- Incoming WebSocket packets are parsed in the main `loop()`.
- Commands like `w 1 1` (Move Forward) are dispatched to the appropriate **Gait Functions** in `motion.h`.
- The system uses a `lastComm` buffer to ensure gait functions can finish their current step before processing the next one.

### 3. Motion & Kinematics Layer (`motion.h`)
- Gait functions calculate the target position for all 18 joints at each "step."
- The **Tripod Gait** is used: it alternates two sets of 3 legs, ensuring the robot is always supported by a stable triangle.
- Positions are adjusted by **Trim Offsets** (`SAdj`) allowing the user to level the body while moving.

### 4. Servo Driver Layer (`servo_control.h`)
- This layer acts as the hardware abstraction.
- **PCA9685 (I2C)**: 16 channels are driven over I2C at 50Hz. Microsecond values are mapped to 12-bit counts.
- **Direct GPIO (PWM)**: The 17th and 18th servos are drive via the `Servo.h` library on pins **D2** and **D3** to support a full hexapod build.

---

## 🔌 Circuit Design & Connections

> [!WARNING]
> **External Power Required**: 18 servos can draw up to **8A-10A** under load. You MUST use an external 5V-6V power supply (e.g., a 2S LiPo with a high-current UBEC) connected to the PCA9685 screw terminals.

### 1. Arduino to PCA9685 Wiring
| Function | Arduino R4 Pin | PCA9685 Pin |
| :--- | :--- | :--- |
| **I2C Data** | **SDA** (A4) | **SDA** |
| **I2C Clock** | **SCL** (A5) | **SCL** |
| **Logic VCC** | **5V** | **VCC** |
| **Common GND**| **GND** | **GND** |

### 2. Servo Mapping (Total 18)
| Leg | Component | Channel/Pin |
| :--- | :--- | :--- |
| **Right-Front** | Hip, Femur, Tibia | PCA 0, 1, 2 |
| **Left-Front** | Hip, Femur, Tibia | PCA 3, 4, 5 |
| **Left-Middle** | Hip, Femur, Tibia | PCA 6, 7, 8 |
| **Right-Middle**| Hip, Femur, Tibia | PCA 9, 10, 11 |
| **Left-Back** | Hip, Femur, Tibia | PCA 12, 13, 14 |
| **Right-Back** | Hip | PCA 15 |
| **Right-Back** | **Femur** | **Arduino D2** |
| **Right-Back** | **Tibia** | **Arduino D3** |

---

## 🚀 Setup Instructions
1.  Connect the PCA9685 and Servos as per the diagram above.
2.  Flash the code using the Arduino IDE.
3.  Connect your phone to the **"HexapodWifi"** network.
4.  Open `http://192.168.3.1` in your browser.
