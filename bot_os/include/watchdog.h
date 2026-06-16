#ifndef BOT_OS_WATCHDOG_H
#define BOT_OS_WATCHDOG_H

#include <Arduino.h>

// Initialize watchdog subsystem.
void watchdog_init();

// Reset watchdog timer.
// Call this whenever a valid cmd_vel is received.
void watchdog_reset();

// Check for watchdog timeout.
// Should be called periodically (10-20 ms).
void watchdog_process();

// Returns true if watchdog is currently expired.
bool watchdog_expired();

#endif