#pragma once

#include <stddef.h>

void terminalInit();
void terminalLock();
void terminalUnlock();
void terminalReadLine(char *buffer, size_t size);
