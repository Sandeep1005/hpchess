#ifndef BOT_OS_CONFIG_STORE_H
#define BOT_OS_CONFIG_STORE_H

#include <Arduino.h>

// ---------------------------------------------------------
// Persistent Configuration Structure
// ---------------------------------------------------------

struct BotConfig
{
    char robot_id[32];

    char wifi_ssid[32];
    char wifi_password[64];

    char mqtt_server[64];
    uint16_t mqtt_port;

    uint32_t heartbeat_interval_ms;
    uint32_t watchdog_timeout_ms;

    uint16_t motor_pwm_limit;

    char firmware_version[32];

    // Configuration validity check.
    uint32_t config_magic;
};

// ---------------------------------------------------------
// Public API
// ---------------------------------------------------------

void config_store_init();

bool config_store_load();

bool config_store_save();

void config_store_load_defaults();

BotConfig* config_get();

#endif