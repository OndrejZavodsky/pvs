#pragma once

enum class JobType {
  Scan,
  List,
  Channels,
};

enum class JobSource {
  Terminal,
  Button,
};
struct Job {
  JobType type;
  JobSource source;
};
