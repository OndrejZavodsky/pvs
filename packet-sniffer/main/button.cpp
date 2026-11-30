#include "button.hpp"

#include "esp_attr.h"
#include "esp_err.h"
#include "freertos/task.h"

#include "job.hpp"

using namespace packetSniffer;

Button::Button(QueueHandle_t jobQueue) : queue(jobQueue), lastPress(0) {
  gpio_config_t config = {};
  config.pin_bit_mask = 1ULL << PIN;
  config.mode = GPIO_MODE_INPUT;
  config.pull_up_en = GPIO_PULLUP_ENABLE;
  config.pull_down_en = GPIO_PULLDOWN_DISABLE;
  config.intr_type = GPIO_INTR_NEGEDGE;
  ESP_ERROR_CHECK(gpio_config(&config));

  ESP_ERROR_CHECK(gpio_install_isr_service(0));
  ESP_ERROR_CHECK(gpio_isr_handler_add(PIN, isr, this));
}

void IRAM_ATTR Button::isr(void *arg) {
  Button *self = (Button *)arg;

  TickType_t now = xTaskGetTickCountFromISR();
  if (now - self->lastPress < pdMS_TO_TICKS(200)) {
    return;
  }
  self->lastPress = now;

  Job job;
  job.type = JobType::Scan;
  job.source = JobSource::Button;

  BaseType_t higherPriorityWoken = pdFALSE;
  xQueueSendFromISR(self->queue, &job, &higherPriorityWoken);
  portYIELD_FROM_ISR(higherPriorityWoken);
}
