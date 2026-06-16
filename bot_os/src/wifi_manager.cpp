#include "wifi_manager.h"

#include <ESP8266WiFi.h>

#include "config.h"
#include "motor_driver.h"
#include "mqtt_manager.h"
#include "state_machine.h"

// ---------------------------------------------------------
// Internal State
// ---------------------------------------------------------

static uint32_t last_reconnect_attempt = 0;

static bool wifi_initialized = false;


// ---------------------------------------------------------
// Internal Helper
// ---------------------------------------------------------

static void begin_connection()
{
    Serial.print("[WIFI] Connecting to ");
    Serial.println(DEFAULT_WIFI_SSID);

    WiFi.mode(WIFI_STA);
    WiFi.begin(
        DEFAULT_WIFI_SSID,
        DEFAULT_WIFI_PASSWORD);

    last_reconnect_attempt = millis();
}


// ---------------------------------------------------------
// Public API
// ---------------------------------------------------------

void wifi_init()
{
    wifi_initialized = true;

    WiFi.persistent(false);
    WiFi.setAutoReconnect(false);

    set_state(BotState::CONNECTING_WIFI);

    begin_connection();
}


bool wifi_is_connected()
{
    return (WiFi.status() == WL_CONNECTED);
}


int32_t wifi_rssi()
{
    if (!wifi_is_connected())
    {
        return 0;
    }

    return WiFi.RSSI();
}


void wifi_process()
{
    if (!wifi_initialized)
    {
        return;
    }

    // -----------------------------------------------------
    // Connected
    // -----------------------------------------------------

    if (wifi_is_connected())
    {
        static bool was_connected = false;

        if (!was_connected)
        {
            was_connected = true;

            Serial.println("[WIFI] Connected.");
            Serial.print("[WIFI] IP Address: ");
            Serial.println(WiFi.localIP());

            // Only transition if MQTT has not
            // already moved us forward.
            if (get_state() ==
                BotState::CONNECTING_WIFI)
            {
                set_state(
                    BotState::CONNECTING_MQTT);
            }

            // Allow MQTT layer to initialize.
            mqtt_init();
        }

        return;
    }

    // -----------------------------------------------------
    // Disconnected
    // -----------------------------------------------------

    static bool was_connected = false;

    if (was_connected)
    {
        was_connected = false;

        Serial.println(
            "[WIFI] Connection lost.");

        // Safety first.
        motor_stop();

        set_state(
            BotState::CONNECTING_WIFI);
    }

    uint32_t now = millis();

    if ((now - last_reconnect_attempt) >=
        WIFI_RECONNECT_INTERVAL_MS)
    {
        Serial.println(
            "[WIFI] Reconnecting...");

        begin_connection();
    }
}