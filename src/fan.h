#ifndef FAN_H
#define FAN_H

#include <Arduino.h>

// Potentiometer (POT_PIN) -> PWM output (PWM_PIN).
void     fanInit();
void     fanUpdate();          // read ADC, filter, write PWM

uint32_t fanPotMv();           // smoothed pot voltage, mV
uint32_t fanPotPct();          // pot position, 0-100 %
uint32_t fanDutyPct();         // fan duty, 0-100 %
uint32_t fanDutyRaw();         // LEDC duty value written to the pin
uint32_t fanLedcMax();         // LEDC full-scale value

#endif // FAN_H
