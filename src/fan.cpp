#include "fan.h"
#include "config.h"

static const uint8_t PWM_CHANNEL = 0;

static uint32_t ledcMax  = 0;
static uint32_t samples[ADC_SAMPLES];
static size_t   sNext    = 0;
static size_t   sFilled  = 0;
static uint32_t potMv    = 0;
static uint32_t potPct   = 0;
static uint32_t dutyPct  = 0;
static uint32_t dutyRaw  = 0;

static void writeDuty(uint32_t percent) {
  dutyPct = constrain((int)percent, 0, 100);
  dutyRaw = (uint32_t)((uint64_t)ledcMax * dutyPct / 100);
  ledcWrite(PWM_CHANNEL, dutyRaw);
}

void fanInit() {
  ledcMax = (1u << PWM_RESOLUTION) - 1;
  analogSetAttenuation(ADC_ATTENUATION);
  ledcSetup(PWM_CHANNEL, PWM_FREQ_HZ, PWM_RESOLUTION);
  ledcAttachPin(PWM_PIN, PWM_CHANNEL);
  writeDuty(FAN_MIN_DUTY_PCT);
}

void fanUpdate() {
  samples[sNext] = analogReadMilliVolts(POT_PIN);
  sNext = (sNext + 1) % ADC_SAMPLES;
  if (sFilled < ADC_SAMPLES) sFilled++;

  uint64_t sum = 0;
  for (size_t i = 0; i < sFilled; i++) sum += samples[i];
  potMv = (uint32_t)(sum / sFilled);

  double frac = (double)potMv / (double)ADC_MV_FULL;
  if (frac < 0.0) frac = 0.0;
  if (frac > 1.0) frac = 1.0;

  potPct = (uint32_t)(frac * 100.0 + 0.5);

  frac = pow(frac, FAN_CURVE);
  writeDuty(FAN_MIN_DUTY_PCT + (uint32_t)(frac * (FAN_MAX_DUTY_PCT - FAN_MIN_DUTY_PCT) + 0.5));
}

uint32_t fanPotMv()   { return potMv; }
uint32_t fanPotPct()  { return potPct; }
uint32_t fanDutyPct() { return dutyPct; }
uint32_t fanDutyRaw() { return dutyRaw; }
uint32_t fanLedcMax() { return ledcMax; }
