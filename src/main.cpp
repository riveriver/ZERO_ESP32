#include <Arduino.h>
#include "WESHARE_ESP32S3_ETH_POE.hpp"
#include <EasyLogger.h>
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

// An array of animals to choose from
const char *animals[] = {"Horse", "Cow", "Chicken", "Dog", "Snake", "Elephant"};
// An array of services to choose from
const char *services[] = {"SVC1", "SVC2", "SVC3", "SVC4"};
void user_task(void* pvParameters) {
  (void) pvParameters;
  for (;;) {
    // Get some random numbers in order to pick a loglevel, a delay, an animal and a service name
    int rnd_level = random(0, 8);
    int rnd_delay = random(0, 10);

    int rnd_animal_number = random(0, 6);
    const char *rnd_animal = animals[rnd_animal_number];

    int rnd_service_number = random(0, 4);
    const char *rnd_service = services[rnd_service_number];

    LOG_DEBUG("RAND", "Loglevel=" << rnd_level << ", Delay=" << rnd_delay << "ms, Animal number=" << rnd_animal_number);

    // Depending on the random loglevel number a message is logged with specific loglevel.
    // Notice how the stream operator is used to mix text and variables in an easy way
    if (rnd_level == 0)
        LOG_EMERGENCY(rnd_service, "The " << rnd_animal << " is in emergency");
    if (rnd_level == 1)
        LOG_ALERT(rnd_service, "The " << rnd_animal << " is on alert");
    if (rnd_level == 2)
        LOG_CRITICAL(rnd_service, "The " << rnd_animal << " is critical");
    if (rnd_level == 3)
        LOG_ERROR(rnd_service, "Error finding the " << rnd_animal);
    if (rnd_level == 4)
        LOG_WARNING(rnd_service, "Warning! The " << rnd_animal << " is behind you");
    if (rnd_level == 5)
        LOG_NOTICE(rnd_service, "Please notice the " << rnd_animal);
    if (rnd_level == 6)
        LOG_INFO(rnd_service, "For your info the " << rnd_animal << " is here");
    if (rnd_level == 7)
        LOG_DEBUG(rnd_service, "The " << rnd_animal << " wants it's fur debugged");
    vTaskDelay(pdMS_TO_TICKS(rnd_delay));
  }
}

StepperDrv stepper(1, 8, 400); // channel 1, 8-bit, 400 steps/rev
void control_screen_task(void* pvParameters) {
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
    1
  );
}

void loop() {}