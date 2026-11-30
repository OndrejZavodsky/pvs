#pragma once

#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

class Button {
public:
  explicit Button(QueueHandle_t jobQueue);

private:
  static void isr(void *arg);

  static constexpr gpio_num_t PIN = GPIO_NUM_9;

  QueueHandle_t queue;
  TickType_t lastPress;
};
