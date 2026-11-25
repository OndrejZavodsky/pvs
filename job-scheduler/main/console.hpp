#pragma once

#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include <stddef.h>
namespace job_scheduler {
class Console {
public:
  Console();
  void print(const char *format, ...);
  void lock();
  void printUnlocked(const char *format, ...);
  void unlock();
  void readLine(char *buffer, size_t size);

private:
  SemaphoreHandle_t mutex;
};

} // namespace job_scheduler
