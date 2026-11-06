#include "Button.hpp"
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
constexpr bool USE_DEBOUNCE = true;
static TaskHandle_t buttonTaskHandle = nullptr;
constexpr gpio_num_t BUTTON = GPIO_NUM_9;
static Button button(BUTTON);
void buttonIsr(void *) { vTaskNotifyGiveFromISR(buttonTaskHandle, nullptr); }
void heartbeatTask(void *) {
  while (true) {
    ESP_LOGI("HEARTBEAT", "Task is running");
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void buttonTask(void *) {
  unsigned presses = 0;
  button.waitForLevel(1);
  while (true) {
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    if (!button.confirmLevel(0)) {
      continue;
    }
    ++presses;
    ESP_LOGI("BUTTON", "presses=%u", presses);
    button.waitForLevel(1);
  }
}
void rawButtonTask(void *) {
  while (true) {
    const unsigned count = ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    ESP_LOGI("RAW", "notifications=%u", count);
  }
}
extern "C" void app_main() {
  button.configure();
  if (xTaskCreate(heartbeatTask, "Heartbeat", 4096, nullptr, 1, nullptr) !=
      pdPASS) {
    ESP_LOGE("MAIN", "Heartbeat creation failed");
    return;
  }
  TaskFunction_t entry = rawButtonTask;
  if (USE_DEBOUNCE) {
    entry = buttonTask;
  }
  if (xTaskCreate(entry, "Button", 4096, nullptr, 3, &buttonTaskHandle) !=
      pdPASS) {
    ESP_LOGE("MAIN", "Button task creation failed");
    return;
  }
  ESP_ERROR_CHECK(gpio_install_isr_service(0));
  ESP_ERROR_CHECK(gpio_isr_handler_add(BUTTON, buttonIsr, nullptr));
  ESP_ERROR_CHECK(gpio_set_intr_type(BUTTON, GPIO_INTR_NEGEDGE));
  ESP_ERROR_CHECK(gpio_intr_enable(BUTTON));
}
