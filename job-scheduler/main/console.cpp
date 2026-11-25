#include "console.hpp"

#include <stdarg.h>
#include <stdio.h>

#include "driver/usb_serial_jtag.h"
#include "driver/usb_serial_jtag_vfs.h"
#include "esp_err.h"
namespace job_scheduler {
Console::Console() {
  mutex = xSemaphoreCreateMutex();

  setvbuf(stdin, NULL, _IONBF, 0);

  usb_serial_jtag_driver_config_t config = {};
  config.rx_buffer_size = 512;
  config.tx_buffer_size = 512;
  ESP_ERROR_CHECK(usb_serial_jtag_driver_install(&config));

  usb_serial_jtag_vfs_use_driver();
}

void Console::lock() { xSemaphoreTake(mutex, portMAX_DELAY); }

void Console::unlock() { xSemaphoreGive(mutex); }

void Console::print(const char *format, ...) {
  lock();

  va_list args;
  va_start(args, format);
  vprintf(format, args);
  va_end(args);
  fflush(stdout);

  unlock();
}

void Console::printUnlocked(const char *format, ...) {
  va_list args;
  va_start(args, format);
  vprintf(format, args);
  va_end(args);
  fflush(stdout);
}

void Console::readLine(char *buffer, size_t size) {
  size_t length = 0;

  while (true) {
    int c = getchar();

    if (c == EOF) {
      vTaskDelay(pdMS_TO_TICKS(10));
      continue;
    }

    if (c == '\r' || c == '\n') {
      if (length == 0) {
        continue;
      }
      print("\r\n");
      buffer[length] = '\0';
      return;
    }

    if (c == 0x08 || c == 0x7F) {
      if (length > 0) {
        length--;
        print("\b \b");
      }
      continue;
    }

    if (length < size - 1) {
      buffer[length] = (char)c;
      length++;
      print("%c", c);
    }
  }
}
} // namespace job_scheduler
