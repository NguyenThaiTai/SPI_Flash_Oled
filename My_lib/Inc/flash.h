#ifndef FLASH_H
#define FLASH_H

#include "stm32f1xx_hal.h"
void flash_unclock(void);
void flash_clock(void);
void flash_erase(uint32_t adrr);
void flash_write_array(uint32_t adrr, uint8_t *data, uint16_t lenght);
void flash_read_array(uint32_t adrr, uint8_t *data, uint16_t lenght);

#endif
