#pragma once

namespace packetSniffer {
enum class JobType {
  Scan,     // scan networks and store them in the list
  List,     // list all the networks
  Channels, // list all the networks on the channel
};

enum class JobSource {
  Terminal,
  Button,
};
struct Job {
  JobType type;
  JobSource source;
  int channel;
};
} // namespace packetSniffer
