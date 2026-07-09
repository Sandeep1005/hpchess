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
uint32_t loop_duration_ms;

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
// For printing average loop duration
// ----------------------------------------------------------
constexpr uint16_t LOOP_HISTORY_SIZE = 100;

uint32_t loop_times[LOOP_HISTORY_SIZE] = {0}; // Loop durations in microseconds
uint16_t loop_index = 0;                      // Next write position
bool loop_history_full = false;

void print_mean_loop_time()
{
    uint16_t count = loop_history_full ? LOOP_HISTORY_SIZE : loop_index;

    if (count == 0)
    {
        Serial.println("No loop timing data available.");
        return;
    }

    uint64_t sum = 0;

    for (uint16_t i = 0; i < count; i++)
    {
        sum += loop_times[i];
    }

    float mean = static_cast<float>(sum) / count;

    Serial.print("Mean loop time: ");
    Serial.print(mean);
    Serial.println(" ms");
}

// ----------------------------------------------------------
// Cooperative Main Event Loop
// ----------------------------------------------------------

void loop()
{
    // ------------------------------------------------------
    // Tracking loop duration
    // ------------------------------------------------------
    uint32_t start_time = millis();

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

    // Measure loop execution time
    loop_duration_ms = millis() - start_time;

    // Store in circular buffer
    loop_times[loop_index] = loop_duration_ms;

    loop_index++;

    if (loop_index >= LOOP_HISTORY_SIZE)
    {
        loop_index = 0;
        loop_history_full = true;
    }

    // Print average loop time every 1000 loops
    if (loop_index == 0)
    {
        print_mean_loop_time();
    }
}