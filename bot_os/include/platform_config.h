#ifndef BOT_OS_PLATFORM_CONFIG_H
#define BOT_OS_PLATFORM_CONFIG_H

#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <EEPROM.h>

constexpr uint16_t EEPROM_SIZE_BYTES = 512;

// Future persistent configuration layout.
constexpr uint16_t EEPROM_CONFIG_START = 0;

#endif