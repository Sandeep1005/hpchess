#ifndef BOT_OS_STATE_MACHINE_H
#define BOT_OS_STATE_MACHINE_H

#include "config.h"

void set_state(BotState state);

BotState get_state();

const char* state_to_string(BotState state);

void state_machine_process();

#endif