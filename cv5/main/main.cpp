#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
constexpr int ITERATIONS = 100;
static int counter = 0;
static TaskHandle_t mainTask;

void workerTask(void *) {
  for (int i = 0; i < ITERATIONS; ++i) {
    int value = counter;
    vTaskDelay(1);
    counter = value + 1;
  }
  xTaskNotifyGive(mainTask);
  vTaskDelete(nullptr);
}

extern "C" void app_main() {
  mainTask = xTaskGetCurrentTaskHandle();
  const BaseType_t a =
      xTaskCreate(workerTask, "WorkerA", 4096, nullptr, 2, nullptr);
  const BaseType_t b =
      xTaskCreate(workerTask, "WorkerB", 4096, nullptr, 2, nullptr);
  if (a != pdPASS || b != pdPASS) {
    ESP_LOGE("MAIN", "Task creation failed");
    if (a == pdPASS) {
      ulTaskNotifyTake(pdFALSE, portMAX_DELAY);
    }
    if (b == pdPASS) {
      ulTaskNotifyTake(pdFALSE, portMAX_DELAY);
    }
    return;
  }
  ulTaskNotifyTake(pdFALSE, portMAX_DELAY);
  ulTaskNotifyTake(pdFALSE, portMAX_DELAY);
  ESP_LOGI("RESULT", "counter=%d expected=%d", counter, 2 * ITERATIONS);
}
