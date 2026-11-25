#include "worker.hpp"
#include <stdio.h>
#include <string.h>
namespace job_scheduler {
bool parseCommand(const char *line, JobData *job, int id) {
  char word1[16];
  char word2[16];
  unsigned int number;

  int count = sscanf(line, "%15s %15s %u", word1, word2, &number);
  if (count != 3) {
    return false;
  }

  if (strcmp(word1, "submit") != 0) {
    return false;
  }
  if (strcmp(word2, "prime") == 0) {
    job->type = JobType::PRIME;
  } else {
    return false;
  }

  job->id = id;
  job->arg = number;
  job->text[0] = '\0';
  return true;
}
Worker::Worker(int workerId, QueueHandle_t jobQueue, Console *consolePtr) {
  id = workerId;
  queue = jobQueue;
  console = consolePtr;

  xTaskCreate(taskEntry, "worker", 4096, this, 1, NULL);
}

void Worker::taskEntry(void *param) {
  Worker *self = (Worker *)param;
  self->run();
}

void Worker::run() {
  JobData job;

  while (true) {
    xQueueReceive(queue, &job, portMAX_DELAY);

    if (job.type == JobType::PRIME) {
      if (isPrime(job.arg)) {
        console->print("worker %d: job %d: %u is prime\r\n", id, job.id,
                       (unsigned int)job.arg);
      } else {
        console->print("worker %d: job %d: %u is not prime\r\n", id, job.id,
                       (unsigned int)job.arg);
      }
    }
  }
}

bool Worker::isPrime(uint32_t n) {
  if (n < 2) {
    return false;
  }
  for (uint32_t i = 2; i <= n / i; i++) {
    if (n % i == 0) {
      return false;
    }
  }
  return true;
}
} // namespace job_scheduler
