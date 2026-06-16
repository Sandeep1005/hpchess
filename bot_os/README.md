# Bot OS

A lightweight firmware runtime for Wi-Fi connected differential-drive robots.

Bot OS provides:

* Hardware abstraction.
* Wi-Fi and MQTT communication.
* Differential drive motor control.
* Communication watchdog.
* Emergency stop handling.
* Heartbeat and health reporting.
* Safe startup and automatic reconnection.

Bot OS intentionally does **not** perform localization, path planning, SLAM, or task execution. All high-level decision making is delegated to the central server.

---

# Features

* ESP8266 (NodeMCU ESP-12E) based.
* MQTT-based command and telemetry interface.
* Differential drive support using L298N motor driver.
* Automatic Wi-Fi and MQTT reconnection.
* Communication watchdog for safe motor shutdown.
* Emergency stop support.
* Periodic heartbeat messages.
* Modular hardware abstraction layer (HAL).
* Designed for multi-robot fleet operation.

---

# Repository Structure

```text
bot_os/
├── platformio.ini
├── include/
│   ├── config.h
│   ├── platform_config.h
│   ├── hal.h
│   ├── state_machine.h
│   ├── motor_driver.h
│   ├── wifi_manager.h
│   ├── mqtt_manager.h
│   ├── heartbeat.h
│   ├── watchdog.h
│   ├── battery_monitor.h
│   └── scheduler.h
│
├── src/
│   ├── bot_os.ino
│   ├── state_machine.cpp
│   ├── motor_driver.cpp
│   ├── wifi_manager.cpp
│   ├── mqtt_manager.cpp
│   ├── heartbeat.cpp
│   ├── watchdog.cpp
│   ├── battery_monitor.cpp
│   └── scheduler.cpp
│
└── README.md
```

---

# Hardware Requirements

## Supported Controller

* ESP8266 NodeMCU ESP-12E

## Supported Motor Driver

* L298N dual H-bridge motor driver.

## Typical Hardware Stack

* 1S Li-Ion or LiPo battery.
* TP4056 charging module.
* 5V boost converter.
* ESP8266 NodeMCU.
* L298N motor driver.
* Two DC geared motors.
* Battery voltage divider connected to ADC.

---

# Software Requirements

## Operating System

Development has been tested with:

* Linux
* Windows
* macOS

## Required Software

Install the following:

* Visual Studio Code
* PlatformIO IDE extension
* Git

No separate Arduino IDE installation is required.

---

# Installing Visual Studio Code

Download and install Visual Studio Code from:

https://code.visualstudio.com/

After installation, launch VS Code.

---

# Installing PlatformIO

1. Open VS Code.
2. Go to the Extensions tab (`Ctrl+Shift+X`).
3. Search for **PlatformIO IDE**.
4. Install the extension published by PlatformIO.
5. Restart VS Code after installation completes.

The first PlatformIO build may take several minutes while toolchains are downloaded.

---

# Cloning the Repository

Clone the Bot OS repository:

```bash
git clone https://github.com/<your-username>/bot_os.git
cd bot_os
```

Alternatively, use the VS Code "Clone Git Repository" option.

---

# Opening the Project

1. Open Visual Studio Code.

2. Select:

   ```
   File → Open Folder
   ```

3. Choose the `bot_os` repository directory.

4. PlatformIO should automatically detect the project.

The PlatformIO toolbar should appear at the bottom of the VS Code window.

---

# PlatformIO Configuration

Create a file named `platformio.ini` in the project root:

```ini
[env:nodemcuv2]
platform = espressif8266
board = nodemcuv2
framework = arduino
monitor_speed = 115200

lib_deps =
    knolleary/PubSubClient
    bblanchon/ArduinoJson @ ^7.0.0
```

For ArduinoJson v6, replace the version line accordingly.

---

# Installing Library Dependencies

PlatformIO automatically downloads dependencies specified in `platformio.ini`.

No manual installation of libraries is required.

The following libraries will be installed automatically:

| Library      | Purpose                          |
| ------------ | -------------------------------- |
| ESP8266WiFi  | Wi-Fi connectivity               |
| PubSubClient | MQTT client                      |
| ArduinoJson  | JSON serialization               |
| EEPROM       | Persistent configuration storage |

---

# Configuring Bot OS

Open:

```text
include/config.h
```

Modify the hardware pin mappings if necessary:

```cpp
constexpr uint8_t PIN_LEFT_IN1  = D1;
constexpr uint8_t PIN_LEFT_IN2  = D2;
constexpr uint8_t PIN_RIGHT_IN1 = D3;
constexpr uint8_t PIN_RIGHT_IN2 = D4;

constexpr uint8_t PIN_LEFT_PWM  = D5;
constexpr uint8_t PIN_RIGHT_PWM = D6;
```

Adjust network defaults:

```cpp
constexpr char DEFAULT_WIFI_SSID[] =
    "YOUR_WIFI";

constexpr char DEFAULT_WIFI_PASSWORD[] =
    "YOUR_PASSWORD";

constexpr char DEFAULT_MQTT_SERVER[] =
    "192.168.1.100";

constexpr uint16_t DEFAULT_MQTT_PORT =
    1883;
```

Configure robot identity:

```cpp
constexpr char DEFAULT_ROBOT_ID[] =
    "robot_01";
```

For multiple robots, each robot should have a unique `DEFAULT_ROBOT_ID`.

---

# Building the Firmware

## Using the VS Code GUI

Click the checkmark icon (✓) in the PlatformIO toolbar.

Or open the Command Palette:

```
Ctrl+Shift+P
```

and run:

```
PlatformIO: Build
```

PlatformIO will compile the firmware and place the generated binary in:

```text
.pio/build/nodemcuv2/firmware.bin
```

---

# Connecting the ESP8266

1. Connect the NodeMCU board via USB.
2. Verify the serial device is detected.

Linux example:

```bash
ls /dev/ttyUSB*
```

Windows example:

Check Device Manager for the assigned COM port.

---

# Uploading the Firmware

## Using VS Code

Click the right-arrow upload button in the PlatformIO toolbar.

Or run:

```
PlatformIO: Upload
```

PlatformIO automatically compiles (if necessary) and uploads the firmware.

---

# Serial Monitor

To open the serial monitor:

* Click the plug icon in the PlatformIO toolbar.

or

* Open Command Palette:

```
PlatformIO: Serial Monitor
```

The monitor baud rate is:

```text
115200
```

Expected startup output:

```text
==============================
      Bot OS Boot Start
==============================
[WIFI] Connecting...
[WIFI] Connected.
[MQTT] Connecting to broker...
[MQTT] Connected.
Generated boot_id: 8fa34b8d29ce11
Boot initialization complete.
```

---

# MQTT Topics

## Publications

| Topic              | Description                        |
| ------------------ | ---------------------------------- |
| `robots/heartbeat` | Periodic robot health information. |

## Subscriptions

| Topic                        | Description                      |
| ---------------------------- | -------------------------------- |
| `robots/<robot_id>/cmd_vel`  | Linear/angular velocity command. |
| `robots/<robot_id>/identify` | Trigger identification motion.   |
| `system/emergency_stop`      | Global emergency stop.           |

---

# Example MQTT Messages

## Velocity Command

Topic:

```text
robots/robot_01/cmd_vel
```

Payload:

```json
{
    "v": 0.20,
    "w": 0.50
}
```

## Identification Command

Topic:

```text
robots/robot_01/identify
```

Payload:

```json
{}
```

(Current firmware ignores the payload and uses the default identification pattern.)

## Emergency Stop

Topic:

```text
system/emergency_stop
```

Payload:

```json
{}
```

---

# Verifying MQTT Communication

A simple way to test the robot is with the Mosquitto command line tools.

Publish a velocity command:

```bash
mosquitto_pub \
-t robots/robot_01/cmd_vel \
-m '{"v":0.2,"w":0.0}'
```

Listen for heartbeat messages:

```bash
mosquitto_sub \
-t robots/heartbeat
```

---

# Build from the Command Line

PlatformIO can also be used without the VS Code GUI.

Build:

```bash
pio run
```

Upload:

```bash
pio run --target upload
```

Open serial monitor:

```bash
pio device monitor
```

Clean build artifacts:

```bash
pio run --target clean
```

---

# Deployment Procedure for a New Robot

1. Clone the repository.
2. Open the project in VS Code.
3. Edit `include/config.h`.
4. Set:

   * Wi-Fi SSID.
   * Wi-Fi password.
   * MQTT broker IP.
   * Unique `robot_id`.
5. Connect the ESP8266 via USB.
6. Build the firmware.
7. Upload the firmware.
8. Open the serial monitor.
9. Verify Wi-Fi and MQTT connection.
10. Verify heartbeat messages are visible on the MQTT broker.

The robot should now appear online and enter the `unassigned` state.

---

# Troubleshooting

## Build fails because libraries are missing

Run:

```bash
pio pkg update
```

or rebuild the project. PlatformIO should automatically install missing dependencies.

---

## Upload fails

* Verify the correct USB cable is used (data cable, not charge-only).
* Check the selected serial port.
* Press and hold the NodeMCU FLASH button if automatic bootloader entry fails.

---

## Robot does not connect to Wi-Fi

* Verify SSID and password.
* Confirm the network operates on 2.4 GHz (ESP8266 does not support 5 GHz only networks).

---

## Robot connects to Wi-Fi but not MQTT

* Verify broker IP address.
* Verify broker port.
* Confirm the MQTT broker is reachable from the Wi-Fi network.
* Check firewall rules.

---

# Future Features

Planned future extensions include:

* EEPROM-backed runtime configuration.
* OTA firmware updates.
* Wheel encoder support.
* IMU integration.
* Servo and gripper control.
* RGB status LEDs.
* Runtime parameter updates over MQTT.
* Additional telemetry topics.

---

# License

This project is intended as the firmware component of the Bot OS multi-robot framework. The licensing model should be selected by the project owner before public release.
