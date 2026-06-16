#include "mqtt_manager.h"

#include <ArduinoJson.h>
#include <ESP8266WiFi.h>
#include <PubSubClient.h>

#include "config.h"
#include "wifi_manager.h"
#include "motor_driver.h"
#include "watchdog.h"
#include "state_machine.h"

// boot_id is generated in bot_os.ino
extern String boot_id;

// ---------------------------------------------------------
// MQTT Client Objects
// ---------------------------------------------------------

static WiFiClient wifi_client;
static PubSubClient mqtt_client(wifi_client);

// ---------------------------------------------------------
// Internal State
// ---------------------------------------------------------

static bool mqtt_initialized = false;

static uint32_t last_reconnect_attempt = 0;

// Topic strings
static String topic_cmd_vel;
static String topic_identify;
static String topic_emergency_stop;


static void build_topics()
{
    topic_cmd_vel =
        String("robots/") +
        DEFAULT_ROBOT_ID +
        "/cmd_vel";

    topic_identify =
        String("robots/") +
        DEFAULT_ROBOT_ID +
        "/identify";

    topic_emergency_stop =
        "system/emergency_stop";
}

static void process_emergency_stop()
{
    Serial.println(
        "[MQTT] Emergency stop activated.");

    motor_stop();

    set_state(
        BotState::EMERGENCY_STOP);
}

static void process_identify()
{
    if (get_state() ==
        BotState::EMERGENCY_STOP)
    {
        return;
    }

    Serial.println(
        "[MQTT] Identification request.");

    set_state(
        BotState::IDENTIFYING);

    // Rotate in place.
    motor_set(
        IDENTIFY_ROTATE_PWM,
        -IDENTIFY_ROTATE_PWM);

    delay(
        IDENTIFY_DEFAULT_DURATION_MS);

    motor_stop();

    set_state(
        BotState::IDLE);
}

static void process_cmd_vel(
    const uint8_t* payload,
    unsigned int length)
{
    if (get_state() ==
        BotState::EMERGENCY_STOP)
    {
        return;
    }

    JsonDocument doc;

    DeserializationError err =
        deserializeJson(
            doc,
            payload,
            length);

    if (err)
    {
        Serial.println(
            "[MQTT] Invalid cmd_vel JSON.");
        return;
    }

    if (!doc["v"].is<float>() ||
        !doc["w"].is<float>())
    {
        return;
    }

    float v = doc["v"];
    float w = doc["w"];

    watchdog_reset();

    motor_set_velocity(
        v,
        w);
    Serial.print(
        "[MQTT] Bot velocity is set to"
    );
    Serial.print(v);
    Serial.print(w);

}

static void mqtt_callback(
    char* topic,
    byte* payload,
    unsigned int length)
{
    String topic_string(topic);

    if (topic_string ==
        topic_cmd_vel)
    {
        process_cmd_vel(
            payload,
            length);
    }
    else if (topic_string ==
             topic_identify)
    {
        process_identify();
    }
    else if (topic_string ==
             topic_emergency_stop)
    {
        process_emergency_stop();
    }
}

void mqtt_init()
{
    if (!mqtt_initialized)
    {
        mqtt_client.setServer(
            DEFAULT_MQTT_SERVER,
            DEFAULT_MQTT_PORT);

        mqtt_client.setCallback(
            mqtt_callback);

        build_topics();

        mqtt_initialized = true;
    }
}

bool mqtt_is_connected()
{
    return mqtt_client.connected();
}

bool mqtt_publish(
    const String& topic,
    const String& payload)
{
    if (!mqtt_client.connected())
    {
        return false;
    }

    return mqtt_client.publish(
        topic.c_str(),
        payload.c_str());
}

bool mqtt_subscribe(
    const String& topic)
{
    if (!mqtt_client.connected())
    {
        return false;
    }

    return mqtt_client.subscribe(
        topic.c_str());
}

static bool mqtt_connect()
{
    String client_id =
        String(DEFAULT_ROBOT_ID) +
        "_" +
        boot_id;

    Serial.print(
        "[MQTT] Connecting to broker... ");

    bool success =
        mqtt_client.connect(
            client_id.c_str());

    if (!success)
    {
        Serial.println("failed.");
        return false;
    }

    Serial.println("connected.");

    mqtt_client.subscribe(
        topic_cmd_vel.c_str());

    mqtt_client.subscribe(
        topic_identify.c_str());

    mqtt_client.subscribe(
        topic_emergency_stop.c_str());

    set_state(
        BotState::UNASSIGNED);

    return true;
}

void mqtt_process()
{
    if (!mqtt_initialized)
    {
        return;
    }

    // MQTT requires Wi-Fi.
    if (!wifi_is_connected())
    {
        return;
    }

    // Already connected.
    if (mqtt_client.connected())
    {
        mqtt_client.loop();
        return;
    }

    // Lost connection.
    motor_stop();

    if (get_state() !=
        BotState::CONNECTING_WIFI)
    {
        set_state(
            BotState::CONNECTING_MQTT);
    }

    uint32_t now = millis();

    if ((now - last_reconnect_attempt) <
        MQTT_RECONNECT_INTERVAL_MS)
    {
        return;
    }

    last_reconnect_attempt = now;

    mqtt_connect();
}

