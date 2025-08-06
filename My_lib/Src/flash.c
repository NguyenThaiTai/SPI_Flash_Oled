#include "flash.h"
void flash_unclock(void)
{
	HAL_FLASH_Unlock();
}

void flash_clock(void)
{
	HAL_FLASH_Lock();
}
void flash_erase(uint32_t adrr)
{
	FLASH_EraseInitTypeDef flash_erase_Init;
	flash_erase_Init.PageAddress = adrr;
	flash_erase_Init.TypeErase = FLASH_TYPEERASE_PAGES;
	flash_erase_Init.NbPages = 1;
	uint32_t PageError; 
	HAL_FLASHEx_Erase(&flash_erase_Init, &PageError);
}

void flash_write_array(uint32_t adrr, uint8_t *data, uint16_t lenght)
{
	for(uint16_t i = 0; i<lenght; i+=2)
	{
		HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD, adrr+i, data[i]|((uint16_t)data[i+1]<<8));
	}
}
void flash_read_array(uint32_t adrr, uint8_t *data, uint16_t lenght)
{
	for(uint16_t i = 0; i<lenght; i+=2)
	{
		volatile uint32_t *ptr = (volatile uint32_t *)(adrr+i);
		uint16_t Data_temp = *ptr;
		*(data + i) = Data_temp;
		*(data + i+1) = Data_temp >> 8;
	}
}
