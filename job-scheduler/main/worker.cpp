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
} // namespace job_scheduler
