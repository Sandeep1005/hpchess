#ifndef BOT_OS_HEARTBEAT_H
#define BOT_OS_HEARTBEAT_H

#include <Arduino.h>

// Publish one heartbeat.
// Safe to call periodically.
void heartbeat_process();

#endif