#pragma once

#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

void buttonInit(QueueHandle_t jobQueue);
