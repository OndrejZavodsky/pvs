#include "HelloApplication.hpp"
#include "esp_system.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <cstdio>
void HelloApplication::run() {
  printf("Hello world!\n");
  for (secondsLeft_ = 10; secondsLeft_ >= 0; --secondsLeft_) {
    printf("Restarting in %d seconds...\n", secondsLeft_);
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
  printf("Restarting now.\n");
  fflush(stdout);
  esp_restart();
}
