#pragma once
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
} // namespace job_scheduler
