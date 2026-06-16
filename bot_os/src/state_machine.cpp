#include "state_machine.h"

#include <Arduino.h>

static BotState current_state = BotState::BOOTING;

void set_state(BotState state)
{
    if (state == current_state)
    {
        return;
    }

    Serial.print("[STATE] ");
    Serial.print(state_to_string(current_state));
    Serial.print(" -> ");
    Serial.println(state_to_string(state));

    current_state = state;
}

BotState get_state()
{
    return current_state;
}

const char* state_to_string(BotState state)
{
    switch (state)
    {
        case BotState::BOOTING:
            return "booting";

        case BotState::CONNECTING_WIFI:
            return "connecting_wifi";

        case BotState::CONNECTING_MQTT:
            return "connecting_mqtt";

        case BotState::UNASSIGNED:
            return "unassigned";

        case BotState::IDENTIFYING:
            return "identifying";

        case BotState::IDLE:
            return "idle";

        case BotState::EXECUTING:
            return "executing";

        case BotState::EMERGENCY_STOP:
            return "emergency_stop";

        case BotState::ERROR:
            return "error";

        default:
            return "unknown";
    }
}

void state_machine_process()
{
    // Reserved for future logic:
    //
    // - LED state indication.
    // - Automatic state recovery.
    // - Runtime diagnostics.
    // - Error escalation.
}