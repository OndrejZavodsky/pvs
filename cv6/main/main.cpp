#include "Button.hpp"
#include "esp_err.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
constexpr gpio_num_t BUTTON = GPIO_NUM_9;
static Button button(BUTTON);

void heartbeatTask(void *) {
  while (true) {
    ESP_LOGI("HEARTBEAT", "Task is running");
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void buttonTask(void *) {
  bool previous = button.readLevel();
  while (true) {
    vTaskDelay(pdMS_TO_TICKS(20));
    bool level = button.readLevel();
    if (level != previous) {
      ESP_LOGI("BUTTON", "level=%d", level);
      previous = level;
    }
  }
}

extern "C" void app_main() {
  button.configure();
  if (xTaskCreate(heartbeatTask, "Heartbeat", 4096, nullptr, 1, nullptr) !=
      pdPASS) {
    ESP_LOGE("MAIN", "Heartbeat creation failed");
    return;
  }
  if (xTaskCreate(buttonTask, "Button", 4096, nullptr, 3, nullptr) != pdPASS) {
    ESP_LOGE("MAIN", "Button task creation failed");
  }
}
