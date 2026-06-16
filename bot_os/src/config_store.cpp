#include "config_store.h"

#include <EEPROM.h>

#include "config.h"
#include "platform_config.h"

// ---------------------------------------------------------
// Internal Constants
// ---------------------------------------------------------

constexpr uint32_t CONFIG_MAGIC =
    0x424F544F;  // "BOTO"

// ---------------------------------------------------------
// Global Configuration Object
// ---------------------------------------------------------

static BotConfig g_config;


// ---------------------------------------------------------
// Public API
// ---------------------------------------------------------

BotConfig* config_get()
{
    return &g_config;
}


void config_store_load_defaults()
{
    memset(&g_config, 0, sizeof(g_config));

    strncpy(
        g_config.robot_id,
        DEFAULT_ROBOT_ID,
        sizeof(g_config.robot_id) - 1);

    strncpy(
        g_config.wifi_ssid,
        DEFAULT_WIFI_SSID,
        sizeof(g_config.wifi_ssid) - 1);

    strncpy(
        g_config.wifi_password,
        DEFAULT_WIFI_PASSWORD,
        sizeof(g_config.wifi_password) - 1);

    strncpy(
        g_config.mqtt_server,
        DEFAULT_MQTT_SERVER,
        sizeof(g_config.mqtt_server) - 1);

    g_config.mqtt_port =
        DEFAULT_MQTT_PORT;

    g_config.heartbeat_interval_ms =
        HEARTBEAT_INTERVAL_MS;

    g_config.watchdog_timeout_ms =
        WATCHDOG_TIMEOUT_MS;

    g_config.motor_pwm_limit =
        MOTOR_PWM_LIMIT;

    strncpy(
        g_config.firmware_version,
        FIRMWARE_VERSION,
        sizeof(g_config.firmware_version) - 1);

    g_config.config_magic =
        CONFIG_MAGIC;
}


void config_store_init()
{
    EEPROM.begin(
        EEPROM_SIZE_BYTES);
}


bool config_store_load()
{
    EEPROM.get(
        EEPROM_CONFIG_START,
        g_config);

    if (g_config.config_magic !=
        CONFIG_MAGIC)
    {
        Serial.println(
            "[CONFIG] EEPROM invalid. "
            "Loading defaults.");

        config_store_load_defaults();

        return config_store_save();
    }

    Serial.println(
        "[CONFIG] Configuration loaded.");

    return true;
}


bool config_store_save()
{
    g_config.config_magic =
        CONFIG_MAGIC;

    EEPROM.put(
        EEPROM_CONFIG_START,
        g_config);

    return EEPROM.commit();
}