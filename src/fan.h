#ifndef FAN_H
#define FAN_H

#include <Arduino.h>

// Potentiometer (POT_PIN) -> PWM output (PWM_PIN).
void      fanInit();
void      fanUpdate();            // read ADC, filter, write PWM
void      fanOverride(int32_t percent);  // pin duty 0-100, -1 = follow the pot

uint32_t  fanPotMv();             // smoothed pot voltage, mV
uint32_t  fanPotPct();            // pot position, 0-100 %
uint32_t  fanDutyPct();           // duty actually written to the pin
uint32_t  fanDutyRaw();           // LEDC duty value
uint32_t  fanLedcMax();           // LEDC full-scale value
uint32_t  fanPwmFreqHz();         // frequency LEDC actually configured
int32_t   fanOverridePct();       // -1 when the pot is in control

#endif // FAN_H
