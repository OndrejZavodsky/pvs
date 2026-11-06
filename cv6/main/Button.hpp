#pragma once
#include "driver/gpio.h"
class Button {
public:
  Button(gpio_num_t pin);
  void configure();
  bool readLevel();
  bool confirmLevel(bool expected);
  void waitForLevel(bool expected);

private:
  gpio_num_t pin_;
};
