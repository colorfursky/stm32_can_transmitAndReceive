#include "spiInterface_OLED.h"
#include "spiInterface_OLED_Fonts.h"
#include "stm32f1xx_hal_spi.h"

SPI_HandleTypeDef *OLED_SPI_Handle;

const uint8_t pData_Commands[] = {
    0xAE, 0xD5, 0x90, 0xA8, 0x3F, 0xD3, 0x00, 0x40, 0xA1, 0xC8,
    0xDA, 0x12, 0x81, 0xB0, 0xD9, 0x22, 0xDB, 0x30, 0xA4, 0xA6,
    0x8D, 0x14, 0xAF
};

static void OLED_GPIO_Config(void){
    OLED_GPIO_HIGH;
    HAL_Delay(20);
    OLED_RES_LOW;
    HAL_Delay(20);
    OLED_RES_HIGH;
    HAL_Delay(20);
}

static void OLED_SendCommand(uint8_t data){
    OLED_DC_LOW;
    HAL_SPI_Transmit(OLED_SPI_Handle, (const uint8_t *) &data, 1, 100);
}

static void OLED_SendData(uint8_t data){
    OLED_DC_HIGH;
    HAL_SPI_Transmit(OLED_SPI_Handle, (const uint8_t *) &data, 1, 100);
}

void OLED_Init(SPI_HandleTypeDef *SPI_Handle){
    OLED_SPI_Handle = SPI_Handle;
    OLED_GPIO_Config();
    OLED_CS_LOW;
    OLED_DC_LOW;
    for(uint8_t i = 0; i< sizeof(pData_Commands); i++)
        OLED_SendCommand(pData_Commands[i]);
    OLED_CS_HIGH;
}

void OLED_SetCursor(uint8_t X, uint8_t Page){
	OLED_SendCommand(0x00 | (X & 0x0F));
	OLED_SendCommand(0x10 | ((X & 0xF0) >> 4));
	
	OLED_SendCommand(0xB0 | Page);
}

void OLED_Clear(void){
    OLED_CS_LOW;
	for(uint8_t j = 0; j<8; j++){
		OLED_SetCursor(0, j);
		for(uint8_t i = 0; i < 128; i++){
			OLED_SendData(0x00);
		}
	}
    OLED_CS_HIGH;
}

void OLED_ShowChar(uint8_t X, uint8_t Page, char Char){
    OLED_CS_LOW;
    OLED_SetCursor(X, Page);
	for(uint8_t i=0; i<8; i++)
		OLED_SendData(OLED_F8x16[Char - ' '][i]);
		
	OLED_SetCursor(X, Page+1);
	for(uint8_t i=0; i<8; i++)
		OLED_SendData(OLED_F8x16[Char - ' '][i + 8]);
    OLED_CS_HIGH;
}

void OLED_ShowNumber(uint8_t X, uint8_t Page, uint16_t number){
    if(number == 0){
        OLED_ShowChar(X, Page, '0');
        return;
    }else{
        while(number > 0){
            // Implementation for showing number
            uint8_t numbers[5];
            uint8_t i = 0;
            while(number > 0){
                numbers[i++] = number % 10;
                number /= 10;
            }
            while(i > 0){
                OLED_ShowChar(X, Page, numbers[--i] + '0');
                X += 8; // Move cursor for next digit
            }
        }
    }
}

void OLED_ShowString(uint8_t X, uint8_t Page, char *str){
    while(*str){
        OLED_ShowChar(X, Page, *str++);
        X += 8; // Move cursor for next character
    }
}