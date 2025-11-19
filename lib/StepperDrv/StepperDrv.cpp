#include "StepperDrv.hpp"

StepperDrv::StepperDrv(uint8_t channel, uint8_t resolution_bits, uint16_t steps_per_rev)
  : _channel(channel), _resolution_bits(resolution_bits), _steps_per_rev(steps_per_rev),
    _rpm(60.0f), _enabled(false), _dir(true) {}

void StepperDrv::begin() {
  // DIR and ENA are normal GPIO outputs
  pinMode(BOARD::STEPPER_DIR, OUTPUT);
  pinMode(BOARD::STEPPER_ENA, OUTPUT);

  // Default disable (assume active LOW enable)
  digitalWrite(BOARD::STEPPER_ENA, HIGH);

  // Attach LEDC to PUL pin but do not start PWM yet
  ledcSetup(_channel, 1000, _resolution_bits); // initial freq 1kHz placeholder
  ledcAttachPin(BOARD::STEPPER_PUL, _channel);
  ledcWrite(_channel, 0); // no output until start()

  Serial.printf("[StepperDrv] initialized: PUL=%d DIR=%d ENA=%d channel=%d res=%d\n",
                BOARD::STEPPER_PUL, BOARD::STEPPER_DIR, BOARD::STEPPER_ENA, _channel, _resolution_bits);
}

void StepperDrv::setEnabled(bool enabled) {
  // Assumption: ENA is active LOW (LOW enables). If your board is opposite,
  // invert the logic here.
  digitalWrite(BOARD::STEPPER_ENA, enabled ? LOW : HIGH);
  _enabled = enabled;
}

void StepperDrv::setDirection(bool dir) {
  digitalWrite(BOARD::STEPPER_DIR, dir ? HIGH : LOW);
  _dir = dir;
}

void StepperDrv::setRPM(float rpm) {
  if (rpm < 0.0f) rpm = 0.0f;
  _rpm = rpm;
}

void StepperDrv::start() {
  if (!_enabled) {
    Serial.println("[StepperDrv] start() called while stepper disabled");
    return;
  }

  // Convert RPM to pulse frequency (Hz): steps/sec = rpm * steps_per_rev / 60
  float steps_per_sec = (_rpm * (float)_steps_per_rev) / 60.0f;
  uint32_t freq = (uint32_t)max(1.0f, steps_per_sec);

  // Reconfigure LEDC with desired frequency
  ledcSetup(_channel, freq, _resolution_bits);

  // Set duty to 50% (square wave) for pulses
  uint32_t duty = maxDuty() / 2u;
  ledcWrite(_channel, duty);

  Serial.printf("[StepperDrv] start: rpm=%.2f steps/s=%.2f freq=%u duty=%u\n", _rpm, steps_per_sec, freq, duty);
}

void StepperDrv::stop() {
  // stop PWM output by writing 0 duty
  ledcWrite(_channel, 0);
}

void StepperDrv::stepBlocking(uint32_t steps, float rpm) {
  if (rpm > 0.0f) {
    setRPM(rpm);
  }
  if (!_enabled) {
    LOG_INFO(SYS_TAG, "stepBlocking called while stepper disabled");
    return;
  }

  // Calculate half-period in microseconds
  float steps_per_sec = (_rpm * (float)_steps_per_rev) / 60.0f;
  if (steps_per_sec <= 0.0f) {
    Serial.printf("[StepperDrv] ERROR: Invalid RPM (%.2f), cannot step\n", _rpm);
    return;
  }
  float period_us = 1000000.0f / steps_per_sec; // period for one step pulse (squared)
  uint32_t half_us = (uint32_t)(period_us * 0.5f);
  if (half_us < 1) half_us = 1;

  // Detach LEDC and toggle GPIO directly for precise blocking steps
  ledcDetachPin(BOARD::STEPPER_PUL);
  pinMode(BOARD::STEPPER_PUL, OUTPUT);

  for (uint32_t i = 0; i < steps; ++i) {
    digitalWrite(BOARD::STEPPER_PUL, HIGH);
    delayMicroseconds(half_us);
    digitalWrite(BOARD::STEPPER_PUL, LOW);
    delayMicroseconds(half_us);
  }

  // Reattach LEDC
  ledcAttachPin(BOARD::STEPPER_PUL, _channel);
  Serial.printf("[StepperDrv] stepBlocking finished %u steps at rpm=%.2f\n", steps, _rpm);
}
