#include "button.hpp"

#include "driver/gpio.h"
#include "esp_attr.h"
#include "esp_err.h"
#include "freertos/task.h"

#include "job.hpp"

using namespace packetSniffer;

#define BUTTON_PIN GPIO_NUM_9

static TickType_t lastPress = 0;

static void IRAM_ATTR buttonIsr(void *arg) {
  QueueHandle_t queue = (QueueHandle_t)arg;

  TickType_t now = xTaskGetTickCountFromISR();
  if (now - lastPress < pdMS_TO_TICKS(200)) {
    return;
  }
  lastPress = now;

  Job job;
  job.type = JobType::Scan;
  job.source = JobSource::Button;

  BaseType_t higherPriorityWoken = pdFALSE;
  xQueueSendFromISR(queue, &job, &higherPriorityWoken);
  portYIELD_FROM_ISR(higherPriorityWoken);
}

void buttonInit(QueueHandle_t jobQueue) {
  gpio_config_t config = {};
  config.pin_bit_mask = 1ULL << BUTTON_PIN;
  config.mode = GPIO_MODE_INPUT;
  config.pull_up_en = GPIO_PULLUP_ENABLE;
  config.pull_down_en = GPIO_PULLDOWN_DISABLE;
  config.intr_type = GPIO_INTR_NEGEDGE;
  ESP_ERROR_CHECK(gpio_config(&config));

  ESP_ERROR_CHECK(gpio_install_isr_service(0));
  ESP_ERROR_CHECK(gpio_isr_handler_add(BUTTON_PIN, buttonIsr, jobQueue));
}
