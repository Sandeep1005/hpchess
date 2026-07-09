#ifndef BOT_OS_CONFIG_H
#define BOT_OS_CONFIG_H

#include <Arduino.h>

/*=========================================================
=            Hardware Pin Configuration                   =
=========================================================*/

// ------------------------------
// L298N Motor Driver
// ------------------------------
constexpr uint8_t PIN_LEFT_IN1  = D1;
constexpr uint8_t PIN_LEFT_IN2  = D2;
constexpr uint8_t PIN_RIGHT_IN1 = D5;
constexpr uint8_t PIN_RIGHT_IN2 = D6;

constexpr uint8_t PIN_LEFT_PWM  = D8;   // ENA
constexpr uint8_t PIN_RIGHT_PWM = D7;   // ENB

// ------------------------------
// Status LED
// ------------------------------
constexpr uint8_t PIN_STATUS_LED = LED_BUILTIN;

// ------------------------------
// Battery Voltage Monitor
// ------------------------------
constexpr uint8_t PIN_BATTERY_ADC = A0;


/*=========================================================
=            Network Configuration Defaults              =
=========================================================*/

// These values act as defaults.
// Future versions will overwrite these using EEPROM.

constexpr char DEFAULT_WIFI_SSID[]     = "ACT-ai_102792860087";
constexpr char DEFAULT_WIFI_PASSWORD[] = "53511048";

constexpr char DEFAULT_MQTT_SERVER[]   = "192.168.1.15";
constexpr uint16_t DEFAULT_MQTT_PORT   = 1883;


/*=========================================================
=            Robot Configuration                         =
=========================================================*/

constexpr char DEFAULT_ROBOT_ID[] = "robot_01";

constexpr char APRIL_TAG[] = "0";

constexpr char FIRMWARE_VERSION[] = "bot_os_v1.0.0";


/*=========================================================
=            Differential Drive Geometry                 =
=========================================================*/

// Wheel radius (meters)
constexpr float WHEEL_RADIUS = 0.0325f;

// Distance between wheels (meters)
constexpr float TRACK_WIDTH = 0.145f;


/*=========================================================
=            Motor Controller Parameters                 =
=========================================================*/

// Maximum PWM output.
constexpr uint16_t MOTOR_PWM_LIMIT = 255;

// Deadband compensation (optional).
constexpr uint16_t MOTOR_MIN_PWM = 60;


/*=========================================================
=            Scheduler Timing                            =
=========================================================*/

constexpr uint32_t HEARTBEAT_INTERVAL_MS = 1000;

constexpr uint32_t BATTERY_UPDATE_INTERVAL_MS = 1000;

constexpr uint32_t WIFI_RECONNECT_INTERVAL_MS = 5000;

constexpr uint32_t MQTT_RECONNECT_INTERVAL_MS = 5000;

constexpr uint32_t WATCHDOG_CHECK_INTERVAL_MS = 10;

constexpr uint32_t WATCHDOG_TIMEOUT_MS = 1000;


/*=========================================================
=            MQTT Configuration                          =
=========================================================*/

constexpr uint16_t MQTT_KEEPALIVE_SECONDS = 15;

constexpr uint16_t MQTT_BUFFER_SIZE = 512;


/*=========================================================
=            Identification Motion                       =
=========================================================*/

constexpr uint16_t IDENTIFY_ROTATE_PWM = 120;

constexpr uint32_t IDENTIFY_DEFAULT_DURATION_MS = 2000;


/*=========================================================
=            Battery Measurement                         =
=========================================================*/

// ADC reference voltage after external divider.
// Adjust these for your resistor divider.

// Example:
// Vbattery --- 220k ---+--- 100k --- GND
//                      |
//                     ADC

constexpr float ADC_REFERENCE_VOLTAGE = 1.0f;

constexpr float BATTERY_DIVIDER_RATIO =
    (220.0f + 100.0f) / 100.0f;


/*=========================================================
=            State Enumeration                           =
=========================================================*/

enum class BotState
{
    BOOTING,
    CONNECTING_WIFI,
    CONNECTING_MQTT,
    UNASSIGNED,
    IDENTIFYING,
    IDLE,
    EXECUTING,
    EMERGENCY_STOP,
    ERROR
};

#endif