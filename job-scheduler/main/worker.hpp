#pragma once
#include "console.hpp"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include <stdint.h>
namespace job_scheduler {
enum class JobType {
  PRIME,
};

struct JobData {
  int id;
  JobType type;
  uint32_t arg;
  char text[32];
};
bool parseCommand(const char *line, JobData *job, int id);
class Worker {
public:
  Worker(int workerId, QueueHandle_t jobQueue, Console *consolePtr);

private:
  static void taskEntry(void *param);
  void run();
  bool isPrime(uint32_t n);

  int id;
  QueueHandle_t queue;
  Console *console;
};
} // namespace job_scheduler
