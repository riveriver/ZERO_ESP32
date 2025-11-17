#include <Arduino.h>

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

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("Serial initialized");
}

void loop() {
  print_chip_info();
  Serial.println();
  delay(5000); // 每 5 秒打印一次
}