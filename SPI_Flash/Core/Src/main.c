/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <flash.h>
#include <ssd1306.h>
#include <fonts.h>
#include <button.h>
#include <string.h>
#include <ctype.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;

SPI_HandleTypeDef hspi1;
DMA_HandleTypeDef hdma_spi1_rx;
DMA_HandleTypeDef hdma_spi1_tx;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_I2C1_Init(void);
static void MX_SPI1_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
Button_Typdef button1; //B12
Button_Typdef button2; //B13
Button_Typdef button3; //B14
uint8_t cnt = 1;
int verify = 0;
uint16_t data_1 = 4000;
uint8_t test = 0;
uint16_t Command = 0;

uint16_t Rx_Buffer_read[64] = {0};
uint16_t Tx_test_sample[64] = {0};

char Empty_Buffer[128] = "";

char padding_buffer[16] = {0};

char str_data1[8] = {0};

char Tx_Buffer_read_1[128]  = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
char Tx_Buffer_read_2[128]  = "EB34D8100S1030X           Y¯ èÿ    ÿÿw@öMø                ÿÿ      7H6Z0761                                              ";
char Tx_Buffer_read_3[128]  = "SA23G6102A0223               Äÿ      XìK8Y                ÿÿ      ES192026                                                ";
char Tx_Buffer_read_4[128]  = "SA13G1101S0225              òÿÌÿ     p>                ÿÿ      ES200584                                                ";
char Tx_Buffer_read_5[128]  = "SA43G2101A0223              2 Éÿ     q©cg                ÿÿ      00110638                                                ";
char Tx_Buffer_read_6[128]  = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
char Tx_Buffer_read_7[128]  = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
char Tx_Buffer_read_8[128]  = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
char Tx_Buffer_read_9[128]  = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
char Tx_Buffer_read_10[128] = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
char Tx_Buffer_read_11[128] = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
char Tx_Buffer_read_12[128] = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
char Tx_Buffer_read_13[128] = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
char Tx_Buffer_read_14[128] = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
char Tx_Buffer_read_15[128] = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
char Tx_Buffer_read_16[128] = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
char Tx_Buffer_read_17[128] = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
char Tx_Buffer_read_18[128] = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
char Tx_Buffer_read_19[128] = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
char Tx_Buffer_read_20[128] = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";

uint8_t i_add = 0x00;
uint8_t i_add_1 = 0x00;
int j_wri= 0;
int check = 0;
void btn_press_short_callback(Button_Typdef *ButtonX)
{
	if(ButtonX == &button1){
		cnt++;
		if(cnt > 20)
		{
			cnt = 1;
			SSD1306_Clear();
		}			
		if(cnt == 10) SSD1306_Clear();
	}
	if(ButtonX == &button2){
		cnt--;
		if(cnt <= 0) 
		{
			SSD1306_Clear();
			cnt = 20;
		}
		if(cnt == 9) SSD1306_Clear();
	}
	if(ButtonX == &button3){
 		verify = 1;
	}
}

void display_oled()
{
	if(cnt > 0 && cnt <10){
		SSD1306_GotoXY(30,3);
		sprintf(&str_data1[0], "%d", cnt);
		SSD1306_Puts(&str_data1[0], &Font_11x18, 1);
		
//		SSD1306_GotoXY(50,3);
//		str_data1[1] = ':';
//		SSD1306_Puts(&str_data1[1], &Font_11x18, 1);
		
//		SSD1306_GotoXY(60,3);
//		sprintf(&str_data1[2], "%d", data_1);
//		SSD1306_Puts(&str_data1[2], &Font_11x18, 1);
	}
	else if(cnt >= 10)
	{	
		SSD1306_GotoXY(30,3);
		test = cnt/10;
		sprintf(&str_data1[0], "%d", test);
		SSD1306_Puts(&str_data1[0], &Font_11x18, 1);
		test = 0;
		test = cnt%10;
		SSD1306_GotoXY(40,3);
		sprintf(&str_data1[1], "%d", test);
		SSD1306_Puts(&str_data1[1], &Font_11x18, 1);
		
//		SSD1306_GotoXY(50,3);
//		str_data1[2] = ':';
//		SSD1306_Puts(&str_data1[2], &Font_11x18, 1);
//		
//		SSD1306_GotoXY(60,3);
//		sprintf(&str_data1[3], "%d", data_1);
//		SSD1306_Puts(&str_data1[3], &Font_11x18, 1);
//		str_data1[4] = '\0';
//		SSD1306_Puts(&str_data1[4], &Font_11x18, 1);
	}
	SSD1306_GotoXY(3,23);
	SSD1306_Puts("- Erase", &Font_7x10, 1);
	
	SSD1306_GotoXY(3,33);
	SSD1306_Puts("- Blk check", &Font_7x10, 1);
	
	SSD1306_GotoXY(3,43);
	SSD1306_Puts("- write", &Font_7x10, 1);
	
	SSD1306_GotoXY(3,53);
	SSD1306_Puts("- Verify", &Font_7x10, 1);
	
	SSD1306_UpdateScreen();
}


uint16_t reverseData(uint16_t data)
{
	uint16_t revered = 0;
	for(int i = 0; i<16; i++)
	{
		if(data & (1<<i))
		{
			revered |= (1<<(15-i));
		}
	}
	return revered;
}

uint8_t reverseAddress(uint16_t address)
{
	uint8_t revered = 0;
	for(int i = 0; i<8; i++)
	{
		if(address & (1<<i))
		{
			revered |= (1<<(7-i));
		}
	}
	return revered;
}

uint16_t Read_data(uint8_t address)
{
	uint16_t data = 0;
	uint8_t Address = reverseAddress(address);
	uint16_t command = (0xA8 << 8) | ((Address) & 0xFC);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
	HAL_SPI_Transmit(&hspi1, (uint8_t*)&command, 1, HAL_MAX_DELAY);
	//HAL_Delay(0.000000000000350);
	HAL_SPI_Receive(&hspi1, (uint8_t*)&data, 1, HAL_MAX_DELAY);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
	return data;
}

void BR9010_WriteEnable(void) {
    uint16_t command = 0xA300; // 1010 0011 000000 00 (EWEN)
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi1, (uint8_t*)&command, 1, HAL_MAX_DELAY);    
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
}

void BR9010_Write(uint8_t address, uint16_t data) {
		uint8_t Address = reverseAddress(address);
		uint16_t Data = reverseData(data);
		uint32_t full_command = 0;
		full_command = ((0xA4<<24) | ((Address & 0xFC) << 16) | Data); //0xA4
		uint32_t command = (full_command<<16) | (full_command>>16);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi1, (uint8_t*)&command, 2, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
}

void BR9010_WriteDisable(void) {
    uint16_t command = 0xA000; // 1010 0000 000000 00 (EWDS)    
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
		HAL_SPI_Transmit(&hspi1, (uint8_t*)&command, 1, HAL_MAX_DELAY);    
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
}

void BR9010_EraseAddress(uint8_t address) {
    BR9010_WriteEnable();
		HAL_Delay(1);
    BR9010_Write(address, 0x0000);
		HAL_Delay(1);
		BR9010_WriteDisable();
		HAL_Delay(1);
}


void assign_Buffer(uint16_t *buffer_read, char *buff_tx)
{
	int i = 0;
	int j = 0;
	while(i<65)
	{
		buffer_read[i] = ((uint16_t)(buff_tx[j+1]<<8) | (buff_tx[j]));
		i++;
		j+=2;
	}
}

uint8_t Check(uint16_t *arr1, uint16_t *arr2)
{
	int res = 64;
	while(res)
	{
		if(*arr1 != *arr2)
		{
			check = 0;
			return check;
		}
		res--;
		arr1++;
		arr2++;
	}
	check = 1;
	return check;
}

void string_Erase(void)
{
	uint8_t i = 0x00;
	while(i < 65)
	{
		BR9010_EraseAddress(i);
		HAL_Delay(5);
		i++;
	}
	SSD1306_GotoXY(90,23);
	SSD1306_Puts("OK", &Font_7x10, 1);
	SSD1306_UpdateScreen();
}

void string_Read(uint16_t *Buffer_read)
{
	int i = 0;
	while(i_add_1 < 65)
	{
		HAL_Delay(10);
		Buffer_read[i] = Read_data(i_add_1);
		HAL_Delay(10);
		Buffer_read[i] = reverseData(Buffer_read[i_add_1]);
		i_add_1++;
		HAL_Delay(10);
		i++;
	}
	i_add_1 = 0x00;
}

void string_Write(char *TX_string)
{
	BR9010_WriteEnable();
	HAL_Delay(1);
	
	while(i_add < 65)
	{
		BR9010_EraseAddress(i_add);
		
		HAL_Delay(1);
		
		if(TX_string[j_wri+1] == 0x20 )
		{
			TX_string[j_wri+1] = 0x00;
		}
		if(TX_string[j_wri] == 0x20)
		{
			TX_string[j_wri] = 0x00;
		}
		BR9010_Write(i_add, ((uint16_t)TX_string[j_wri+1]<<8) | (TX_string[j_wri]));
		HAL_Delay(10);
		i_add++;
		j_wri += 2;
	}
	BR9010_Write(0x00, ((uint16_t)TX_string[1]<<8) | (TX_string[0]));
	BR9010_WriteDisable();
	i_add = 0x00;
	j_wri= 0;
}

void string_Verify(char *number_buffer)
{
	string_Read(Rx_Buffer_read);
	assign_Buffer(Tx_test_sample, number_buffer);
	if(Check(Rx_Buffer_read, Tx_test_sample) == 1)
	{
		SSD1306_GotoXY(90,53);
		SSD1306_Puts("OK", &Font_7x10, 1);
		SSD1306_UpdateScreen();
	}else{
		SSD1306_GotoXY(90,53);
		SSD1306_Puts("FAIL", &Font_7x10, 1);
		SSD1306_UpdateScreen();
		return;
	}
	
	HAL_Delay(1000);
	SSD1306_Clear();
	SSD1306_GotoXY(6,20);
	SSD1306_Puts("SUCCESS", &Font_16x26, 1);
	SSD1306_UpdateScreen();
	HAL_Delay(2000);
	SSD1306_Clear();
}
void All_Handle(char *number_buffer)
{
		memset(Rx_Buffer_read, 0, sizeof(Rx_Buffer_read));
		/*erase*/ 
		string_Erase();
		
		/*read*/
		string_Read(Rx_Buffer_read);
		memset(Tx_test_sample, 0, sizeof(Tx_test_sample));
		assign_Buffer(Tx_test_sample, Empty_Buffer);
		Tx_test_sample[0] = 0x00;
		if(Check(Rx_Buffer_read, Tx_test_sample) == 1){
			SSD1306_GotoXY(90,33);
			SSD1306_Puts("OK", &Font_7x10, 1);
			SSD1306_UpdateScreen();
		}
		else{
			SSD1306_GotoXY(90,33);
			SSD1306_Puts("FAIL", &Font_7x10, 1);
			SSD1306_UpdateScreen();
			
			HAL_Delay(1000);
			SSD1306_Clear();
			SSD1306_GotoXY(30,20);
			SSD1306_Puts("FAIL", &Font_16x26, 1);
			SSD1306_UpdateScreen();
			HAL_Delay(2000);
			SSD1306_Clear();
			return;
		}
		
		/*write*/
		string_Write(number_buffer);
		SSD1306_GotoXY(90,43);
		SSD1306_Puts("OK", &Font_7x10, 1);
		SSD1306_UpdateScreen();
		
		/*verify*/
		string_Verify(number_buffer);
}

void Display_All_Handle(void)
{
	switch(cnt)
	{
		case 1: All_Handle(Tx_Buffer_read_1);
			break;
		case 2: All_Handle(Tx_Buffer_read_2);
			break;
		case 3: All_Handle(Tx_Buffer_read_3);
			break;
		case 4: All_Handle(Tx_Buffer_read_4);
			break;
		case 5: All_Handle(Tx_Buffer_read_5);
			break;
		case 6: All_Handle(Tx_Buffer_read_6);
			break;
		case 7: All_Handle(Tx_Buffer_read_7);
			break;
		case 8: All_Handle(Tx_Buffer_read_8);
			break;
		case 9: All_Handle(Tx_Buffer_read_9);
			break;
		case 10: All_Handle(Tx_Buffer_read_10);
			break;	
		case 11: All_Handle(Tx_Buffer_read_11);
			break;
		case 12: All_Handle(Tx_Buffer_read_12);
			break;
		case 13: All_Handle(Tx_Buffer_read_13);
			break;
		case 14: All_Handle(Tx_Buffer_read_14);
			break;
		case 15: All_Handle(Tx_Buffer_read_15);
			break;
		case 16: All_Handle(Tx_Buffer_read_16);
			break;
		case 17: All_Handle(Tx_Buffer_read_17);
			break;
		case 18: All_Handle(Tx_Buffer_read_18);
			break;
		case 19: All_Handle(Tx_Buffer_read_19);
			break;
		case 20: All_Handle(Tx_Buffer_read_20);
			break;
		default:
			break;
	}
	return;
}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_I2C1_Init();
  MX_SPI1_Init();
  /* USER CODE BEGIN 2 */
	SSD1306_Init();
	button_init(&button1, GPIOB, GPIO_PIN_12);
	button_init(&button2, GPIOB, GPIO_PIN_13);
	button_init(&button3, GPIOB, GPIO_PIN_14);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
		button_handle(&button1);
		button_handle(&button2);
		button_handle(&button3);
		display_oled();
		if(verify == 1)
		{
			Display_All_Handle();
			verify = 0;
		}
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV16;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 400000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

/**
  * @brief SPI1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_SPI1_Init(void)
{

  /* USER CODE BEGIN SPI1_Init 0 */

  /* USER CODE END SPI1_Init 0 */

  /* USER CODE BEGIN SPI1_Init 1 */

  /* USER CODE END SPI1_Init 1 */
  /* SPI1 parameter configuration*/
  hspi1.Instance = SPI1;
  hspi1.Init.Mode = SPI_MODE_MASTER;
  hspi1.Init.Direction = SPI_DIRECTION_2LINES;
  hspi1.Init.DataSize = SPI_DATASIZE_16BIT;
  hspi1.Init.CLKPolarity = SPI_POLARITY_HIGH;
  hspi1.Init.CLKPhase = SPI_PHASE_2EDGE;
  hspi1.Init.NSS = SPI_NSS_SOFT;
  hspi1.Init.BaudRatePrescaler = SPI_BAUDRATEPRESCALER_256;
  hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
  hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
  hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
  hspi1.Init.CRCPolynomial = 10;
  if (HAL_SPI_Init(&hspi1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN SPI1_Init 2 */

  /* USER CODE END SPI1_Init 2 */

}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA1_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA1_Channel2_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Channel2_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Channel2_IRQn);
  /* DMA1_Channel3_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA1_Channel3_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA1_Channel3_IRQn);

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
/* USER CODE BEGIN MX_GPIO_Init_1 */
/* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(SP1_CS_GPIO_Port, SP1_CS_Pin, GPIO_PIN_SET);

  /*Configure GPIO pin : SP1_CS_Pin */
  GPIO_InitStruct.Pin = SP1_CS_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(SP1_CS_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : PB12 PB13 PB14 */
  GPIO_InitStruct.Pin = GPIO_PIN_12|GPIO_PIN_13|GPIO_PIN_14;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
