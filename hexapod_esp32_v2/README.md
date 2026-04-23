# Hexapod ESP32 v2 — Technical Guide (18 Servos)

A modular hexapod controller optimized for the **Seeed Studio XIAO ESP32-S3**. This version supports a full **18-servo** configuration, combining a 16-channel PCA9685 driver with 2 dedicated GPIO pins for the final leg joints.

---

## 🏗️ Technical Workflow

The ESP32 version leverages high-speed processing and the standard `WiFi.h` library for reliable communication.

### 1. Networking Layer (SoftAP)
- **WiFi.softAP**: The ESP32 creates its own network (`SSID: HexapodESP32`).
- **Web Server (:80)**: Serves the control interface from `webpage.h`.
- **WebSocket (:81)**: Uses a lightweight RFC-6455 handshake to handle real-time commands.

### 2. Command Processing
- Commands arrive via WebSockets and are echoed back to the UI for latency confirmation.
- **Dispatch**: `loop()` handles high-level command parsing and calls the synchronous gait functions in `motion.h`.

### 3. Motion & Leg Control
- **Tripod Gait**: The hexapod moves in tripod sets (Legs L1, R2, L3 vs R1, L2, R3).
- **18-Servo Logic**: Every gait function considers all 18 servos. Joints 17 and 18 are specifically mapped to the Right-Back leg's Femur and Tibia.

### 4. Hardware Driver Layer
- **PCA9685 (I2C)**: Driven via GPIO 6 (SDA) and GPIO 7 (SCL).
- **ESP32Servo**: Uses the `ESP32Servo` library to generate precise PWM on GPIO 3 and GPIO 4 (D2/D3). This library ensures we don't interfere with the WiFi timing interrupts.

---

## 🔌 Circuit Design & Connections (XIAO ESP32-S3)

### 1. Master Wiring
| Connection | XIAO Pin | PCA9685 Pin | Notes |
| :--- | :--- | :--- | :--- |
| **I2C SDA** | **D4 (GPIO 5)** | **SDA** | Data Line |
| **I2C SCL** | **D5 (GPIO 6)** | **SCL** | Clock Line |
| **Common GND** | **GND** | **GND** | Shared Ground |
| **5V Power** | **5V** | **VCC** | Logic Only |

### 2. Extra Servos (The "18th" Leg)
For the 18-servo configuration, plug the signal wires for the last two joints directly into the XIAO:
- **Right-Back Femur**: **D2 (GPIO 3)**
- **Right-Back Tibia**: **D3 (GPIO 4)**

### 3. PCA Servo Mapping
*   **PCA Channels 0–2**: Right-Front Leg
*   **PCA Channels 3–5**: Left-Front Leg
*   **PCA Channels 6–8**: Left-Middle Leg
*   **PCA Channels 9–11**: Right-Middle Leg
*   **PCA Channels 12–14**: Left-Back Leg
*   **PCA Channel 15**: Right-Back Hip

---

## 🚀 Installation
1.  **Libraries**: Install `Adafruit PWM Servo Driver` and **`ESP32Servo`** from the Arduino Library Manager.
2.  **Board**: Select **"XIAO_ESP32S3"** in the Board Manager.
3.  **Flash**: Upload from the `hexapod_esp32_v2` folder.
4.  **Connect**: Join the **"HexapodESP32"** WiFi and open `192.168.4.1` in your browser.
