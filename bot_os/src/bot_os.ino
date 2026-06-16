/*
 * =========================================================
 * Bot OS
 * Main Entry Point
 *
 * Target: ESP8266 NodeMCU
 * Framework: Arduino
 * =========================================================
 */

#include <Arduino.h>

#include "config.h"
#include "platform_config.h"

#include "hal.h"
#include "state_machine.h"
#include "motor_driver.h"
#include "wifi_manager.h"
#include "mqtt_manager.h"
#include "heartbeat.h"
#include "watchdog.h"
#include "battery_monitor.h"
#include "scheduler.h"

// ----------------------------------------------------------
// Global boot identifier
// ----------------------------------------------------------

String boot_id;

// ----------------------------------------------------------
// Generate runtime boot ID
// ----------------------------------------------------------

String generateBootID()
{
    uint32_t r1 = random(0xFFFFFFFF);
    uint32_t r2 = random(0xFFFFFFFF);

    return String(r1, HEX) + String(r2, HEX);
}

// ----------------------------------------------------------
// Safe hardware initialization
// ----------------------------------------------------------

void initializeHardware()
{
    pinMode(PIN_STATUS_LED, OUTPUT);
    digitalWrite(PIN_STATUS_LED, HIGH);

    motor_init();
    battery_init();
}

// ----------------------------------------------------------
// Configuration loading
// (placeholder for EEPROM implementation)
// ----------------------------------------------------------

void loadConfiguration()
{
    // Future implementation:
    // Read EEPROM configuration.
    // If invalid, populate defaults.
}

// ----------------------------------------------------------
// Arduino Setup
// ----------------------------------------------------------

void setup()
{
    Serial.begin(115200);
    Serial.println();
    Serial.println("==============================");
    Serial.println("      Bot OS Boot Start       ");
    Serial.println("==============================");

    randomSeed(ESP.getChipId() ^ micros());

    set_state(BotState::BOOTING);

    // 1. Initialize CPU and peripherals.
    initializeHardware();

    // 2. Load persistent configuration.
    loadConfiguration();

    // 3. Initialize scheduler.
    scheduler_init();

    // 4. Initialize watchdog.
    watchdog_init();

    // 5. Generate runtime boot ID.
    boot_id = generateBootID();

    // 6. Initialize Wi-Fi.
    set_state(BotState::CONNECTING_WIFI);
    wifi_init();

    Serial.print("Generated boot_id: ");
    Serial.println(boot_id);

    Serial.println("Boot initialization complete.");
}

// ----------------------------------------------------------
// Cooperative Main Event Loop
// ----------------------------------------------------------

void loop()
{
    // ------------------------------------------------------
    // Connectivity Management
    // ------------------------------------------------------

    wifi_process();
    mqtt_process();

    // ------------------------------------------------------
    // Scheduler Tasks
    // ------------------------------------------------------

    scheduler_run();

    // ------------------------------------------------------
    // Communication Watchdog
    // ------------------------------------------------------

    watchdog_process();

    // ------------------------------------------------------
    // State Machine Maintenance
    // ------------------------------------------------------

    state_machine_process();

    // ------------------------------------------------------
    // Motor Maintenance
    // (future ramp limiting, etc.)
    // ------------------------------------------------------

    motor_process();

    // Yield to ESP8266 background tasks.
    yield();
}