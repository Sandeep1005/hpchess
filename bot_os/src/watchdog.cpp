#include "watchdog.h"

#include "config.h"
#include "motor_driver.h"
#include "state_machine.h"

// ---------------------------------------------------------
// Internal State
// ---------------------------------------------------------

static uint32_t last_command_timestamp = 0;

static bool watchdog_is_expired = false;


// ---------------------------------------------------------
// Initialization
// ---------------------------------------------------------

void watchdog_init()
{
    last_command_timestamp = millis();
    watchdog_is_expired = false;
}


// ---------------------------------------------------------
// Reset Watchdog
// ---------------------------------------------------------

void watchdog_reset()
{
    last_command_timestamp = millis();

    // If we were previously timed out, clear the flag.
    if (watchdog_is_expired)
    {
        watchdog_is_expired = false;

        // Recover from idle timeout.
        if (get_state() == BotState::IDLE)
        {
            // Future cmd_vel packets will move the robot again.
        }
    }
}


// ---------------------------------------------------------
// Watchdog Polling
// ---------------------------------------------------------

void watchdog_process()
{
    static uint32_t last_poll = 0;

    uint32_t now = millis();

    if ((now - last_poll) < WATCHDOG_CHECK_INTERVAL_MS)
    {
        return;
    }

    last_poll = now;

    // Do not interfere with emergency stop.
    if (get_state() == BotState::EMERGENCY_STOP)
    {
        return;
    }

    if ((now - last_command_timestamp) >= WATCHDOG_TIMEOUT_MS)
    {
        if (!watchdog_is_expired)
        {
            Serial.println(
                "[WATCHDOG] cmd_vel timeout. "
                "Stopping motors.");

            watchdog_is_expired = true;

            motor_stop();

            // Timeout returns robot to idle.
            if (get_state() != BotState::ERROR)
            {
                set_state(BotState::IDLE);
            }
        }
    }
}


// ---------------------------------------------------------
// Status
// ---------------------------------------------------------

bool watchdog_expired()
{
    return watchdog_is_expired;
}