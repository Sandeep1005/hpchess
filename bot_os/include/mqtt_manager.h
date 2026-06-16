#ifndef BOT_OS_MQTT_MANAGER_H
#define BOT_OS_MQTT_MANAGER_H

#include <Arduino.h>

// Initialize MQTT layer.
// Safe to call multiple times.
void mqtt_init();

// Maintain MQTT connectivity.
// Called continuously from loop().
void mqtt_process();

// Connection status.
bool mqtt_is_connected();

// Publish payload.
bool mqtt_publish(
    const String& topic,
    const String& payload);

// Subscribe to topic.
bool mqtt_subscribe(
    const String& topic);

#endif