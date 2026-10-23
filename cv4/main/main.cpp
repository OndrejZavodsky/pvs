#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <cinttypes>
#include <cstdint>

constexpr UBaseType_t CAPACITY = 5;
constexpr uint32_t PRODUCER_MS = 500;
constexpr uint32_t CONSUMER_MS = 1000;
constexpr TickType_t SEND_TIMEOUT = 0;

void producerTask(void *parameter) {
  const auto queue = static_cast<QueueHandle_t>(parameter);
  uint32_t value = 0, failed = 0;
  TickType_t wake = xTaskGetTickCount();
  while (true) {
    xTaskDelayUntil(&wake, pdMS_TO_TICKS(PRODUCER_MS));
    ++value;
    if (xQueueSend(queue, &value, SEND_TIMEOUT) == pdPASS) {
      ESP_LOGI("PRODUCER", "Sent value=%" PRIu32, value);
    } else {
      ++failed;
      ESP_LOGW("PRODUCER", "DROP value=%" PRIu32 " failed=%" PRIu32, value,
               failed);
    }
  }
}

void consumerTask(void *parameter) {
  const auto queue = static_cast<QueueHandle_t>(parameter);
  uint32_t value = 0;
  while (true) {
    if (xQueueReceive(queue, &value, portMAX_DELAY) == pdPASS) {
      ESP_LOGI("CONSUMER", "Received value=%" PRIu32, value);
      if (CONSUMER_MS > 0) {
        vTaskDelay(pdMS_TO_TICKS(CONSUMER_MS));
      }
    }
  }
}
extern "C" void app_main() {
  const QueueHandle_t queue = xQueueCreate(CAPACITY, sizeof(uint32_t));
  if (queue == nullptr) {
    ESP_LOGE("MAIN", "Queue creation failed");
    return;
  }
  TaskHandle_t consumer = nullptr;
  if (xTaskCreate(consumerTask, "Consumer", 4096, queue, 3, &consumer) !=
      pdPASS) {
    vQueueDelete(queue);
    ESP_LOGE("MAIN", "Consumer creation failed");
    return;
  }
  if (xTaskCreate(producerTask, "Producer", 4096, queue, 2, nullptr) !=
      pdPASS) {
    vTaskDelete(consumer);
    vQueueDelete(queue);
    ESP_LOGE("MAIN", "Producer creation failed");
  }
}
