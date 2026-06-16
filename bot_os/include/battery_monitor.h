#ifndef BOT_OS_BATTERY_MONITOR_H
#define BOT_OS_BATTERY_MONITOR_H

#include <Arduino.h>

// Initialize battery subsystem.
void battery_init();

// Update internal measurement.
// Called periodically by scheduler.
void battery_process();

// Return most recently measured voltage.
float battery_get_voltage();

#endif