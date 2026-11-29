#pragma once
#include <stdint.h>

namespace packetSniffer {
const int MAX_APS = 20;
struct ApEntry {
  char ssid[33]; // name, empty = hidden
  int8_t rssi;   // signal strength in dBm, closer to 0 = stronger
  uint8_t channel;
};

} // namespace packetSniffer
