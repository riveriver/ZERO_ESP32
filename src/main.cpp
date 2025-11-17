#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

static const uint8_t neopixel_pin = 21; 
static const uint8_t neopixel_count = 1;
static const uint8_t neopixel_brightness = 10; // 0-255，较低亮度
Adafruit_NeoPixel neopixel(neopixel_count, neopixel_pin, NEO_GRB + NEO_KHZ800);

// 打印芯片信息，变量命名为小写加下划线
void print_chip_info() {
  String chip_model = ESP.getChipModel();
  int chip_revision = ESP.getChipRevision();
  int cpu_freq_mhz = ESP.getCpuFreqMHz();
  int chip_cores = ESP.getChipCores();
  uint32_t flash_size = ESP.getFlashChipSize();
  uint32_t free_heap = ESP.getFreeHeap();

  Serial.println("---- chip info ----");
  Serial.print("chip_model: "); Serial.println(chip_model);
  Serial.print("chip_revision: "); Serial.println(chip_revision);
  Serial.print("cpu_freq_mhz: "); Serial.println(cpu_freq_mhz);
  Serial.print("chip_cores: "); Serial.println(chip_cores);
  Serial.print("flash_size: "); Serial.println(flash_size);
  Serial.print("free_heap: "); Serial.println(free_heap);
}

// 心跳任务：RGB 灯以绿色闪烁，1s 开 / 1s 关
void heartbeat_task(void* pvParameters) {
  (void) pvParameters;
  for (;;) {
    // 开：绿色
    neopixel.setPixelColor(0, neopixel.Color(0, 255, 0));
    neopixel.show();
    vTaskDelay(pdMS_TO_TICKS(1000));

    // 关：黑色
    neopixel.setPixelColor(0, neopixel.Color(0, 0, 0));
    neopixel.show();
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void user_task(void* pvParameters) {
  (void) pvParameters;
  ledcSetup(0, 5000, 8);
  ledcAttachPin(12, 0);
  int dutyCycle = 128;
  for (;;) {
      ledcWrite(0, dutyCycle);
      vTaskDelay(pdMS_TO_TICKS(10));
      Serial.println(dutyCycle);
    }
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("Serial initialized");

  neopixel.begin();
  neopixel.setBrightness(neopixel_brightness);
  neopixel.show();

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