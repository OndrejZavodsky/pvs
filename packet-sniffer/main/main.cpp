#include <stdio.h>
#include <string.h>

#include "button.hpp"
#include "esp_err.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include "nvs_flash.h"

#include "ap_list.hpp"
#include "job.hpp"
#include "terminal.hpp"

using namespace packetSniffer;

static QueueHandle_t jobQueue;
static TaskHandle_t terminalTaskHandle;

static void initWifi() {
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

static void scanOnce(ApList *list, JobSource source) {
  if (source == JobSource::Button) {
    printf("scan started by button\r\n");
  } else {
    printf("scan started by terminal\r\n");
  }

  ESP_ERROR_CHECK(esp_wifi_scan_start(NULL, true));

  wifi_ap_record_t records[MAX_AP];
  uint16_t count = MAX_AP;
  ESP_ERROR_CHECK(esp_wifi_scan_get_ap_records(&count, records));

  list->replaceAll(records, count);
  printf("scan done: %d networks\r\n", count);
}

static void showList(ApList *list) {
  ApEntry copy[MAX_AP];
  int n = list->getAll(copy);

  if (n == 0) {
    printf("list is empty, type scan\r\n");
    return;
  }

  terminalLock();
  printf("SSID                              CH  RSSI\r\n");
  for (int i = 0; i < n; i++) {
    const char *name = copy[i].ssid;
    if (name[0] == '\0') {
      name = "(hidden)";
    }
    printf("%-32s  %2d  %d\r\n", name, copy[i].channel, copy[i].rssi);
  }
  terminalUnlock();
}

static void showChannels(ApList *list) {
  ApEntry copy[MAX_AP];
  int n = list->getAll(copy);

  if (n == 0) {
    printf("list is empty, type scan\r\n");
    return;
  }

  terminalLock();
  for (int channel = 1; channel <= 13; channel++) {
    bool first = true;

    for (int i = 0; i < n; i++) {
      if (copy[i].channel != channel) {
        continue;
      }

      const char *name = copy[i].ssid;
      if (name[0] == '\0') {
        name = "(hidden)";
      }

      if (first) {
        printf("ch %2d: ", channel);
        first = false;
      } else {
        printf(", ");
      }
      printf("%s (%d)", name, copy[i].rssi);
    }

    if (!first) {
      printf("\r\n");
    }
  }
  terminalUnlock();
}

static void managerTask(void *param) {
  ApList *list = (ApList *)param;
  Job job;

  while (true) {
    xQueueReceive(jobQueue, &job, portMAX_DELAY);

    switch (job.type) {
    case JobType::Scan:
      scanOnce(list, job.source);
      break;
    case JobType::List:
      showList(list);
      break;
    case JobType::Channels:
      showChannels(list);
      break;
    }
  }
}

static void terminalTask(void *param) {
  (void)param;

  char line[64];
  Job job;
  job.source = JobSource::Terminal;

  while (true) {
    terminalReadLine(line, sizeof(line));

    if (strcmp(line, "scan") == 0) {
      job.type = JobType::Scan;
    } else if (strcmp(line, "list") == 0) {
      job.type = JobType::List;
    } else if (strcmp(line, "channels") == 0) {
      job.type = JobType::Channels;
    } else {
      printf("unknown command\r\n");
      continue;
    }

    if (xQueueSend(jobQueue, &job, 0) != pdTRUE) {
      printf("busy, try again\r\n");
    }
  }
}

extern "C" void app_main() {
  static ApList apList;

  terminalInit();
  initWifi();

  jobQueue = xQueueCreate(8, sizeof(Job));
  static Button button(jobQueue);

  xTaskCreate(managerTask, "manager", 6144, &apList, 1, NULL);
  xTaskCreate(terminalTask, "terminal", 4096, NULL, 1, &terminalTaskHandle);

  printf("scanner ready, type scan, list or channels\r\n");
}
