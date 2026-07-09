#include "scheduler.h"
#include "config.h"

#include "heartbeat.h"
#include "battery_monitor.h"

// ---------------------------------------------------------
// Internal Task Timers
// ---------------------------------------------------------

static uint32_t last_heartbeat = 0;
static uint32_t last_battery = 0;


// ---------------------------------------------------------
// Initialization
// ---------------------------------------------------------

void scheduler_init()
{
    uint32_t now = millis();

    last_heartbeat = now;
    last_battery = now;
}


// ---------------------------------------------------------
// Cooperative Scheduler
// ---------------------------------------------------------

void scheduler_run()
{
    uint32_t now = millis();

    // ---------------------------------------------
    // Battery Monitor Task
    // ---------------------------------------------
    if ((now - last_battery) >=
        BATTERY_UPDATE_INTERVAL_MS)
    {
        last_battery = now;
        battery_process();
    }

    // ---------------------------------------------
    // Heartbeat Task
    // ---------------------------------------------
    if ((now - last_heartbeat) >= HEARTBEAT_INTERVAL_MS)
    {
        last_heartbeat = now;
        heartbeat_process();
    }

    // Additional periodic tasks can be inserted
    // here in the future:
    //
    // - OTA maintenance
    // - LED status updates
    // - Telemetry aggregation
    // - Runtime configuration sync
}