#include "ap_list.hpp"

#include <stdio.h>

namespace packetSniffer {

ApList::ApList() : mutex(xSemaphoreCreateMutex()), count(0) {}

void ApList::replaceAll(const wifi_ap_record_t *records, int newCount) {
  if (newCount > MAX_AP) {
    newCount = MAX_AP;
  }

  xSemaphoreTake(mutex, portMAX_DELAY);

  for (int i = 0; i < newCount; i++) {
    snprintf(entries[i].ssid, sizeof(entries[i].ssid), "%s",
             (const char *)records[i].ssid);
    entries[i].rssi = records[i].rssi;
    entries[i].channel = records[i].primary;
  }
  count = newCount;

  xSemaphoreGive(mutex);
}

int ApList::getAll(ApEntry *out) {
  xSemaphoreTake(mutex, portMAX_DELAY);

  for (int i = 0; i < count; i++) {
    out[i] = entries[i];
  }
  int n = count;

  xSemaphoreGive(mutex);
  return n;
}

} // namespace packetSniffer
