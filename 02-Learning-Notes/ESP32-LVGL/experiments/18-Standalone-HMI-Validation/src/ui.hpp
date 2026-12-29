#pragma once
#include <stdint.h>

void initializeUI();
void uiTick(uint32_t now);

const char* activePageName();
uint32_t navigationCount();
