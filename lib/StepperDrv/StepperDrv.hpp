/*
 * StepperDrv.hpp
 *
 * Simple stepper driver using ESP32 LEDC for pulse generation and
 * GPIO for direction/enable. Pins come from BOARD::cfg in
 * WESHARE_ESP32S3_ETH_POE.hpp.
 *
 * Assumptions:
 *  - STEPPER_ENA is active LOW (drive LOW to enable). If your driver
 *    uses the opposite polarity, invert the call to digitalWrite in
 *    setEnabled().
 *  - STEPPER_PUL is used as the pulse output; we either drive it via
 *    LEDC (continuous PWM) or toggle it directly for blocking steps.
 */

#ifndef STEPPER_DRV_HPP
#define STEPPER_DRV_HPP

#include <Arduino.h>
#include "WESHARE_ESP32S3_ETH_POE.hpp"

class StepperDrv {
public:
  // channel: ledc channel to use for PWM pulses (0-15)
  // resolution_bits: LEDC resolution in bits (e.g. 8)
  // steps_per_rev: mechanical steps per full revolution (default 200)
  StepperDrv(uint8_t channel = 1, uint8_t resolution_bits = 8, uint16_t steps_per_rev = 200);

  // Initialize pins and LEDC attachment
  void begin();

  // Enable/disable the driver (true = enabled)
  void setEnabled(bool enabled);

  // Set direction pin (true = forward/high)
  void setDirection(bool dir);

  // Set target speed in RPM (used by start() / stepBlocking if rpm not provided)
  void setRPM(float rpm);
  float getRPM() const { return _rpm; }

  // Start continuous stepping at previously set RPM (uses LEDC PWM)
  void start();

  // Stop continuous stepping
  void stop();

  // Blocking step for a given number of steps. If rpm <= 0 uses current RPM.
  // This method will detach LEDC from the PUL pin, toggle GPIO directly,
  // then re-attach LEDC when finished.
  void stepBlocking(uint32_t steps, float rpm = -1.0f);

private:
  uint8_t _channel;
  uint8_t _resolution_bits;
  uint16_t _steps_per_rev;
  float _rpm;
  bool _enabled;
  bool _dir;

  uint32_t maxDuty() const { return ((1u << _resolution_bits) - 1u); }
};

#endif // STEPPER_DRV_HPP
