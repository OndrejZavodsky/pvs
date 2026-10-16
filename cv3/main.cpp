#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

void taskA(void *) {
  while (true) {
    ESP_LOGI("A", "Task A");
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void taskB(void *) {
  while (true) {
    ESP_LOGI("B", "Task B");
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

extern "C" void app_main() {
  const BaseType_t a = xTaskCreate(taskA, "TaskA", 4096, nullptr, 2, nullptr);
  const BaseType_t b = xTaskCreate(taskB, "TaskB", 4096, nullptr, 2, nullptr);
  if (a != pdPASS || b != pdPASS) {
    ESP_LOGE("MAIN", "Task creation failed");
  }
}
