#ifndef BR9010_H
#define BR9010_H
#include "stm32f1xx_hal.h"
#include <stdio.h>
#include <flash.h>
#include <ssd1306.h>
#include <fonts.h>
#include <button.h>
#include <string.h>
#include <ctype.h>
extern I2C_HandleTypeDef hi2c1;
extern SPI_HandleTypeDef hspi1;

#define LENGHT_TX 137

void BR9010F_init();	
void display_oled(void);
uint16_t reverseData(uint16_t data);
uint8_t reverseAddress(uint16_t address);
uint16_t Read_data(uint8_t address);
void BR9010_WriteEnable(void);
void BR9010_Write(uint8_t address, uint16_t data);
void BR9010_WriteDisable(void);
void BR9010_EraseAddress(uint8_t address);
void string_Erase(void);
void string_Read(uint16_t *Buffer_read);
void string_Write(char *TX_string);
void string_Verify(char *number_buffer);
void All_Handle(char *number_buffer);
void Display_All_Handle(void);
void user(void);

#endif
