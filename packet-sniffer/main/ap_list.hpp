#pragma once

#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include <stdint.h>

namespace packetSniffer {

const int MAX_AP = 20;

struct ApEntry {
  char ssid[33]; // name, empty = hidden
  int8_t rssi;
  uint8_t channel;
};

class ApList {
public:
  ApList();
  void replaceAll(const wifi_ap_record_t *records, int newCount);
  int getAll(ApEntry *out);

private:
  SemaphoreHandle_t mutex;
  ApEntry entries[MAX_AP];
  int count;
};

} // namespace packetSniffer
