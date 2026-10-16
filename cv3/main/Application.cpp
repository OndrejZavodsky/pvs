#include "Application.hpp"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
void Application::run() {
  while (true) {
    ESP_LOGI("A", "Task A");
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void Application::start() {
  const BaseType_t result =
      xTaskCreate(taskEntry, "TaskA", 4096, this, 2, nullptr);
  if (result != pdPASS) {
    ESP_LOGE("APP", "Task creation failed");
  }
}

void Application::taskEntry(void *context) {
  Application *app = static_cast<Application *>(context);
  app->run();
}
