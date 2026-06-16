#ifndef BOT_OS_HAL_H
#define BOT_OS_HAL_H

#include <Arduino.h>

/*=========================================================
=            Motor Driver HAL                            =
=========================================================*/

void motor_init();
void motor_set(int16_t left_pwm, int16_t right_pwm);
void motor_stop();
void motor_process();


/*=========================================================
=            Battery HAL                                =
=========================================================*/

void battery_init();
float battery_get_voltage();
void battery_process();


/*=========================================================
=            Wi-Fi HAL                                  =
=========================================================*/

void wifi_init();
void wifi_process();
bool wifi_is_connected();
int32_t wifi_rssi();


/*=========================================================
=            MQTT HAL                                   =
=========================================================*/

void mqtt_init();
void mqtt_process();
bool mqtt_is_connected();

bool mqtt_publish(
    const String& topic,
    const String& payload);

bool mqtt_subscribe(
    const String& topic);


/*=========================================================
=            Watchdog HAL                               =
=========================================================*/

void watchdog_init();
void watchdog_reset();
void watchdog_process();


/*=========================================================
=            Heartbeat HAL                              =
=========================================================*/

void heartbeat_process();


/*=========================================================
=            Scheduler HAL                              =
=========================================================*/

void scheduler_init();
void scheduler_run();


/*=========================================================
=            State Machine HAL                           =
=========================================================*/

void state_machine_process();

void set_state(BotState state);
BotState get_state();

const char* state_to_string(BotState state);

#endif