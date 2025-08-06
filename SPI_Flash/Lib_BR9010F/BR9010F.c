#include <BR9010F.h>
Button_Typdef button1; //B12
Button_Typdef button2; //B13
Button_Typdef button3; //B14
int verify = 0;
uint16_t cnt = 1;

uint16_t data_1 = 4000;
uint8_t test = 0;
uint16_t Command = 0;

uint16_t Rx_Buffer_read[64] = {0};

uint16_t Tx_test_sample[64] = {0};
char Empty_Buffer[128] = "";

char padding_buffer[16] = {0};

const char Tx_Buffer_read_1[LENGHT_TX]  = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
const char Tx_Buffer_read_2[LENGHT_TX]  = "EB34D8100S1030X           Y¯ èÿ    ÿÿw@öMø                ÿÿ      7H6Z0761                                              ";
const char Tx_Buffer_read_3[LENGHT_TX]  = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
const char Tx_Buffer_read_4[LENGHT_TX]  = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
const char Tx_Buffer_read_5[LENGHT_TX]  = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
const char Tx_Buffer_read_6[LENGHT_TX]  = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
const char Tx_Buffer_read_7[LENGHT_TX]  = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
const char Tx_Buffer_read_8[LENGHT_TX]  = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
const char Tx_Buffer_read_9[LENGHT_TX]  = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
const char Tx_Buffer_read_10[LENGHT_TX] = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
const char Tx_Buffer_read_11[LENGHT_TX] = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
const char Tx_Buffer_read_12[LENGHT_TX] = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
const char Tx_Buffer_read_13[LENGHT_TX] = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
const char Tx_Buffer_read_14[LENGHT_TX] = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
const char Tx_Buffer_read_15[LENGHT_TX] = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
const char Tx_Buffer_read_16[LENGHT_TX] = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
const char Tx_Buffer_read_17[LENGHT_TX] = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
const char Tx_Buffer_read_18[LENGHT_TX] = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
const char Tx_Buffer_read_19[LENGHT_TX] = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
const char Tx_Buffer_read_20[LENGHT_TX] = "EK34D0100S1030X           Y        ÿÿë ¢©Œª                ÿÿ                                                              ";
const char str_data1[8] = {0};


uint8_t i_add = 0x00;
uint8_t i_add_1 = 0x00;
int j_wri= 0;
void BR9010F_init(){
	SSD1306_Init();
	button_init(&button1, GPIOB, GPIO_PIN_12);
	button_init(&button2, GPIOB, GPIO_PIN_13);
	button_init(&button3, GPIOB, GPIO_PIN_14);
}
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
	SSD1306_Puts("- Write", &Font_7x10, 1);
	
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
		full_command = ((0xA4 << 24) | ((Address & 0xFC) << 16) | Data); //0XA4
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
	while(res--)
	{
		if(*arr1 != *arr2)
		{
			return 0;
		}
		res --;
		arr1++;
		arr2++;
	}
	return 1;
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
		memset(Tx_test_sample, 0, sizeof(Tx_test_sample));
		string_Read(Rx_Buffer_read);
		assign_Buffer(Tx_test_sample, Empty_Buffer);
		Tx_test_sample[0] = 0x00;
		if(Check(Rx_Buffer_read, Tx_test_sample) == 1){
			SSD1306_GotoXY(90,33);
			SSD1306_Puts("OK", &Font_7x10, 1);
			SSD1306_UpdateScreen();
		}else{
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


void user(void)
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
}