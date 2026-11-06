#pragma once
#include "driver/gpio.h"
class Button {
public:
  Button(gpio_num_t pin);
  void configure();
  bool readLevel();

private:
  gpio_num_t pin_;
};
