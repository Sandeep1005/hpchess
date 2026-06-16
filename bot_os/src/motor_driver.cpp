#include "motor_driver.h"

#include "config.h"
#include "state_machine.h"

// ---------------------------------------------------------
// Internal State
// ---------------------------------------------------------

static int16_t current_left_pwm = 0;
static int16_t current_right_pwm = 0;

// Maximum expected wheel speed (m/s).
// Used for simple linear PWM scaling.
// Can be calibrated later.
constexpr float MAX_WHEEL_SPEED = 0.50f;


// ---------------------------------------------------------
// Internal Helpers
// ---------------------------------------------------------

static int16_t clamp_pwm(int16_t value)
{
    if (value > MOTOR_PWM_LIMIT)
        return MOTOR_PWM_LIMIT;

    if (value < -MOTOR_PWM_LIMIT)
        return -MOTOR_PWM_LIMIT;

    return value;
}

static int16_t apply_deadband(int16_t pwm)
{
    if (pwm == 0)
        return 0;

    int16_t magnitude = abs(pwm);

    if (magnitude < MOTOR_MIN_PWM)
        magnitude = MOTOR_MIN_PWM;

    return (pwm > 0) ? magnitude : -magnitude;
}

static void apply_single_motor(
    int16_t pwm,
    uint8_t pin_in1,
    uint8_t pin_in2,
    uint8_t pin_pwm)
{
    pwm = clamp_pwm(pwm);

    if (pwm == 0)
    {
        digitalWrite(pin_in1, LOW);
        digitalWrite(pin_in2, LOW);
        analogWrite(pin_pwm, 0);
        return;
    }

    pwm = apply_deadband(pwm);

    if (pwm > 0)
    {
        digitalWrite(pin_in1, HIGH);
        digitalWrite(pin_in2, LOW);
        analogWrite(pin_pwm, pwm);
    }
    else
    {
        digitalWrite(pin_in1, LOW);
        digitalWrite(pin_in2, HIGH);
        analogWrite(pin_pwm, -pwm);
    }
}

// ---------------------------------------------------------
// HAL API
// ---------------------------------------------------------

void motor_init()
{
    pinMode(PIN_LEFT_IN1, OUTPUT);
    pinMode(PIN_LEFT_IN2, OUTPUT);
    pinMode(PIN_RIGHT_IN1, OUTPUT);
    pinMode(PIN_RIGHT_IN2, OUTPUT);

    pinMode(PIN_LEFT_PWM, OUTPUT);
    pinMode(PIN_RIGHT_PWM, OUTPUT);

    motor_stop();
}

void motor_set(
    int16_t left_pwm,
    int16_t right_pwm)
{
    current_left_pwm = clamp_pwm(left_pwm);
    current_right_pwm = clamp_pwm(right_pwm);

    apply_single_motor(
        current_left_pwm,
        PIN_LEFT_IN1,
        PIN_LEFT_IN2,
        PIN_LEFT_PWM);

    apply_single_motor(
        current_right_pwm,
        PIN_RIGHT_IN1,
        PIN_RIGHT_IN2,
        PIN_RIGHT_PWM);

    if (current_left_pwm == 0 &&
        current_right_pwm == 0)
    {
        if (get_state() == BotState::EXECUTING)
        {
            set_state(BotState::IDLE);
        }
    }
    else
    {
        if (get_state() == BotState::IDLE)
        {
            set_state(BotState::EXECUTING);
        }
    }
}

void motor_stop()
{
    current_left_pwm = 0;
    current_right_pwm = 0;

    digitalWrite(PIN_LEFT_IN1, LOW);
    digitalWrite(PIN_LEFT_IN2, LOW);
    digitalWrite(PIN_RIGHT_IN1, LOW);
    digitalWrite(PIN_RIGHT_IN2, LOW);

    analogWrite(PIN_LEFT_PWM, 0);
    analogWrite(PIN_RIGHT_PWM, 0);
}

void motor_process()
{
    // Reserved for future features:
    //
    // - acceleration limiting
    // - velocity ramping
    // - encoder closed-loop control
    // - current limiting
}

void motor_compute_pwm(
    float v,
    float w,
    int16_t* left_pwm,
    int16_t* right_pwm)
{
    float left_velocity =
        v - (TRACK_WIDTH * 0.5f * w);

    float right_velocity =
        v + (TRACK_WIDTH * 0.5f * w);

    float left_ratio =
        left_velocity / MAX_WHEEL_SPEED;

    float right_ratio =
        right_velocity / MAX_WHEEL_SPEED;

    left_ratio = constrain(left_ratio, -1.0f, 1.0f);
    right_ratio = constrain(right_ratio, -1.0f, 1.0f);

    *left_pwm =
        static_cast<int16_t>(left_ratio * MOTOR_PWM_LIMIT);

    *right_pwm =
        static_cast<int16_t>(right_ratio * MOTOR_PWM_LIMIT);
}

void motor_set_velocity(
    float v,
    float w)
{
    int16_t left_pwm;
    int16_t right_pwm;

    motor_compute_pwm(
        v,
        w,
        &left_pwm,
        &right_pwm);

    motor_set(
        left_pwm,
        right_pwm);
}