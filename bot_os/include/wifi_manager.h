#ifndef BOT_OS_WIFI_MANAGER_H
#define BOT_OS_WIFI_MANAGER_H

#include <Arduino.h>

// Initialize Wi-Fi subsystem.
void wifi_init();

// Maintain Wi-Fi connection.
// Should be called continuously from loop().
void wifi_process();

// Returns true if currently connected.
bool wifi_is_connected();

// Returns current RSSI.
// If disconnected, returns 0.
int32_t wifi_rssi();

#endif