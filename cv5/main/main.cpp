#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/projdefs.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
struct SharedData {
  int sequence = 0;
  int value = 0;
};
constexpr int SAMPLES = 20;
static SharedData shared;
static SemaphoreHandle_t mutex;
static TaskHandle_t mainTask;

void writerTask(void *) {
  for (int i = 1; i <= SAMPLES; ++i) {
    const int newValue = 2 * i;
    if (xSemaphoreTake(mutex, portMAX_DELAY) == pdTRUE) {
      shared.sequence = i;
      shared.value = newValue;
      xSemaphoreGive(mutex);
    }
    vTaskDelay(pdMS_TO_TICKS(20));
  }
  xTaskNotifyGive(mainTask);
  vTaskDelete(nullptr);
}

void readerTask(void *) {
  for (int sample = 1; sample <= SAMPLES; ++sample) {
    if (xSemaphoreTake(mutex, portMAX_DELAY) == pdTRUE) {
      const SharedData snapshot = shared;
      xSemaphoreGive(mutex);
      if (snapshot.value == 2 * snapshot.sequence) {
        ESP_LOGI("READER", "sample=%d sequence=%d value=%d OK", sample,
                 snapshot.sequence, snapshot.value);
      } else {
        ESP_LOGI("READER", "sample=%d sequence=%d value=%d ERROR", sample,
                 snapshot.sequence, snapshot.value);
      }
    }
    vTaskDelay(pdMS_TO_TICKS(30));
  }
  xTaskNotifyGive(mainTask);
  vTaskDelete(nullptr);
}

extern "C" void app_main() {
  mutex = xSemaphoreCreateMutex();
  mainTask = xTaskGetCurrentTaskHandle();
  xTaskCreate(writerTask, "writer", 2048, nullptr, 1, nullptr);
  xTaskCreate(readerTask, "reader", 2048, nullptr, 1, nullptr);
  ulTaskNotifyTake(pdFALSE, portMAX_DELAY);
  ulTaskNotifyTake(pdFALSE, portMAX_DELAY);
  vSemaphoreDelete(mutex);
}
