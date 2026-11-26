#include "terminal.hpp"

#include <stdio.h>

#include "driver/usb_serial_jtag.h"
#include "driver/usb_serial_jtag_vfs.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"

static SemaphoreHandle_t terminalMutex;

void terminalInit() {
  terminalMutex = xSemaphoreCreateMutex();

  setvbuf(stdin, NULL, _IONBF, 0);

  usb_serial_jtag_driver_config_t config = {};
  config.rx_buffer_size = 512;
  config.tx_buffer_size = 512;
  ESP_ERROR_CHECK(usb_serial_jtag_driver_install(&config));

  usb_serial_jtag_vfs_use_driver();
}

void terminalLock() { xSemaphoreTake(terminalMutex, portMAX_DELAY); }

void terminalUnlock() { xSemaphoreGive(terminalMutex); }

void terminalReadLine(char *buffer, size_t size) {
  size_t length = 0;

  while (true) {
    int c = getchar();

    if (c == EOF) {
      vTaskDelay(pdMS_TO_TICKS(10));
      continue;
    }

    if (c == '\r' || c == '\n') {
      if (length == 0) {
        continue; // ignore empty line
      }
      printf("\r\n");
      buffer[length] = '\0';
      return;
    }

    if (c == 0x08 || c == 0x7F) { // backspace
      if (length > 0) {
        length--;
        printf("\b \b");
        fflush(stdout);
      }
      continue;
    }

    if (length < size - 1) {
      buffer[length] = (char)c;
      length++;
      putchar(c); // echo
      fflush(stdout);
    }
  }
}
