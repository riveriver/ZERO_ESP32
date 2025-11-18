#include <Arduino.h>
#include "WESHARE_ESP32S3_ETH_POE.hpp"
#include "BlackBox.hpp"
#include "StepperDrv.hpp"

// Button pins
constexpr int32_t BUTTON_UP  = 16;
constexpr int32_t BUTTON_DOWN  = 18;


void heartbeat_task(void* pvParameters) {
  (void) pvParameters;
  led_init_heartbeat();
  for (;;) {
    led_update_heartbeat();
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

StepperDrv stepper(1, 8, 400); // channel 1, 8-bit, 400 steps/rev
void user_task(void* pvParameters) {
  (void) pvParameters;
  // initialize stepper
  stepper.begin();
  stepper.setEnabled(true);
  stepper.setDirection(true); // set desired direction
  stepper.setRPM(30.0f); // 30 RPM

  // configure buttons as input with internal pull-up
  pinMode(BUTTON_UP, INPUT_PULLUP);
  pinMode(BUTTON_DOWN, INPUT_PULLUP);

  // runtime state to avoid redundant start/stop calls
  bool isRunning = false;
  bool lastDir = true;

  for (;;) {
    int upState = digitalRead(BUTTON_UP);
    int downState = digitalRead(BUTTON_DOWN);

    bool upPressed = (upState == LOW);   // active low
    bool downPressed = (downState == LOW);

    // Control logic: UP -> clockwise (dir = true), DOWN -> counter-clockwise (dir = false)
    if (upPressed && !downPressed) {
      // clockwise
      if (!isRunning || !lastDir) {
        stepper.setDirection(true);
        stepper.start();
        isRunning = true;
        lastDir = true;
      }
    } else if (downPressed && !upPressed) {
      // counter-clockwise
      if (!isRunning || lastDir) {
        stepper.setDirection(false);
        stepper.start();
        isRunning = true;
        lastDir = false;
      }
    } else {
      // neither or both pressed -> stop
      if (isRunning) {
        stepper.stop();
        isRunning = false;
      }
    }
    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

void setup() {

  init_board();

  xTaskCreatePinnedToCore(
    heartbeat_task,
    "heartbeat",
    2048,
    NULL,
    1,
    NULL,
    1
  );

  xTaskCreatePinnedToCore(
    user_task,
    "user_task",
    4096,
    NULL,
    1,
    NULL,
    0
  );
}

void loop() {}