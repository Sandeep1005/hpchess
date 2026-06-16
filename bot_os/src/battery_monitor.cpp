#include "battery_monitor.h"

#include "config.h"

// ---------------------------------------------------------
// Internal State
// ---------------------------------------------------------

static float current_battery_voltage = 0.0f;


// ---------------------------------------------------------
// Initialization
// ---------------------------------------------------------

void battery_init()
{
    pinMode(PIN_BATTERY_ADC, INPUT);

    battery_process();
}


// ---------------------------------------------------------
// Periodic Measurement
// ---------------------------------------------------------

void battery_process()
{
    uint16_t adc_value = analogRead(
        PIN_BATTERY_ADC);

    // ESP8266 ADC:
    // 0 - 1023 corresponds to 0 - ADC_REFERENCE_VOLTAGE.
    float adc_voltage =
        (static_cast<float>(adc_value) / 1023.0f)
        * ADC_REFERENCE_VOLTAGE;

    current_battery_voltage =
        adc_voltage *
        BATTERY_DIVIDER_RATIO;
}


// ---------------------------------------------------------
// Read Current Voltage
// ---------------------------------------------------------

float battery_get_voltage()
{
    return current_battery_voltage;
}