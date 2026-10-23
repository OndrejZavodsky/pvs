#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <cinttypes>
#include <cstdint>

void receiverTask(void *) {
  while (true) {
    const uint32_t count = ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    ESP_LOGI("RECEIVER", "Received count=%" PRIu32, count);
  }
}

void senderTask(void *parameter) {
  const auto receiver = static_cast<TaskHandle_t>(parameter);
  TickType_t wake = xTaskGetTickCount();
  while (true) {
    xTaskDelayUntil(&wake, pdMS_TO_TICKS(1000));
    ESP_LOGI("SENDER", "Sending signal");
    xTaskNotifyGive(receiver);
  }
}

extern "C" void app_main() {
  TaskHandle_t receiver = nullptr;
  xTaskCreate(receiverTask, "receiver", 4096, nullptr, 3, &receiver);
  xTaskCreate(senderTask, "sender", 4096, receiver, 2, nullptr);
  xTaskNotifyGive(receiver);
}
