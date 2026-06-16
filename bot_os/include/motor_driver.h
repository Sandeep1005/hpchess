#ifndef BOT_OS_MOTOR_DRIVER_H
#define BOT_OS_MOTOR_DRIVER_H

#include <Arduino.h>

// ---------------------------------------------------------
// HAL API
// ---------------------------------------------------------

void motor_init();

void motor_set(
    int16_t left_pwm,
    int16_t right_pwm);

void motor_stop();

void motor_process();


// ---------------------------------------------------------
// Differential Drive Controller
// ---------------------------------------------------------

// Set desired robot velocity.
// v = linear velocity (m/s)
// w = angular velocity (rad/s)
void motor_set_velocity(
    float v,
    float w);

// Convert wheel velocities to PWM values.
void motor_compute_pwm(
    float v,
    float w,
    int16_t* left_pwm,
    int16_t* right_pwm);

#endif