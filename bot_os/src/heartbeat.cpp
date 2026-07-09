#include "heartbeat.h"

#include <ArduinoJson.h>

#include "config.h"
#include "mqtt_manager.h"
#include "wifi_manager.h"
#include "battery_monitor.h"
#include "state_machine.h"

// Defined in bot_os.ino
extern String boot_id;
extern loop_duration_ms;

// ---------------------------------------------------------
// Heartbeat Topic
// ---------------------------------------------------------

static const char HEARTBEAT_TOPIC[] =
    "robots/heartbeat";


// ---------------------------------------------------------
// Publish Heartbeat
// ---------------------------------------------------------

void heartbeat_process()
{
    // MQTT unavailable -> nothing to do.
    if (!mqtt_is_connected())
    {
        return;
    }

    JsonDocument doc;

    doc["robot_id"] = DEFAULT_ROBOT_ID;
    doc["boot_id"] = boot_id;
    doc["april_tag"] = APRIL_TAG;
    doc["timestamp"] =
        static_cast<float>(millis()) / 1000.0f;
    // doc["firmware"] = FIRMWARE_VERSION;
    doc["battery_voltage"] =
        battery_get_voltage();
    // doc["wifi_rssi"] =
    //     wifi_rssi();
    doc["state"] =
        state_to_string(get_state());
    doc["uptime_s"] =
        millis() / 1000UL;
    doc["loop_duration_ms"] = loop_duration_ms;

    String payload;
    serializeJson(doc, payload);

    mqtt_publish(
        HEARTBEAT_TOPIC,
        payload);
}