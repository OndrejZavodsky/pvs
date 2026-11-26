#include <stdio.h>
#include <string.h>

#include "esp_err.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "nvs_flash.h"

#include "terminal.hpp"

#define MAX_AP 20

static void wifiInit() {
  esp_err_t err = nvs_flash_init();
  if (err == ESP_ERR_NVS_NO_FREE_PAGES ||
      err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
    ESP_ERROR_CHECK(nvs_flash_erase());
    err = nvs_flash_init();
  }
  ESP_ERROR_CHECK(err);

  ESP_ERROR_CHECK(esp_netif_init());
  ESP_ERROR_CHECK(esp_event_loop_create_default());
  esp_netif_create_default_wifi_sta();

  wifi_init_config_t config = WIFI_INIT_CONFIG_DEFAULT();
  ESP_ERROR_CHECK(esp_wifi_init(&config));
  ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
  ESP_ERROR_CHECK(esp_wifi_start());
}

static void scanOnce() {
  printf("scanning...\r\n");

  // NULL = default settings, true = wait until the scan is done
  ESP_ERROR_CHECK(esp_wifi_scan_start(NULL, true));

  wifi_ap_record_t records[MAX_AP];
  uint16_t count = MAX_AP; // in: array size, out: real count
  ESP_ERROR_CHECK(esp_wifi_scan_get_ap_records(&count, records));

  printf("found %d networks\r\n", count);
  printf("SSID                              CH  RSSI\r\n");
  for (int i = 0; i < count; i++) {
    const char *name = (const char *)records[i].ssid;
    if (name[0] == '\0') {
      name = "(hidden)";
    }
    printf("%-32s  %2d  %d\r\n", name, records[i].primary, records[i].rssi);
  }
}

extern "C" void app_main() {
  terminalInit();
  wifiInit();
  printf("scanner ready, type scan\r\n");

  char line[64];
  while (true) {
    terminalReadLine(line, sizeof(line));

    if (strcmp(line, "scan") == 0) {
      scanOnce();
    } else {
      printf("unknown command\r\n");
    }
  }
}
