#include "Button.hpp"
#include "esp_err.h"
Button::Button(gpio_num_t pin) : pin_(pin) {}
void Button::configure() {
  gpio_config_t cfg = {};
  cfg.pin_bit_mask = 1ULL << pin_;
  cfg.mode = GPIO_MODE_INPUT;
  cfg.pull_up_en = GPIO_PULLUP_ENABLE;
  cfg.pull_down_en = GPIO_PULLDOWN_DISABLE;
  cfg.intr_type = GPIO_INTR_DISABLE;
  ESP_ERROR_CHECK(gpio_config(&cfg));
}

bool Button::readLevel() { return gpio_get_level(pin_) == 1; }
