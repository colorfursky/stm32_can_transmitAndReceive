#ifndef __SPIINTERFACE_OLED_H__
#define __SPIINTERFACE_OLED_H__

#include "stm32f1xx_hal.h"

#define OLED_PWR_GPIO_PORT  GPIOA
#define OLED_PWR_PIN        GPIO_PIN_8

#define OLED_DC_LOW     HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_RESET)
#define OLED_DC_HIGH    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_SET)
#define OLED_RES_LOW    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_RESET)
#define OLED_RES_HIGH   HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_SET)
#define OLED_CS_LOW     HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET)
#define OLED_CS_HIGH    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET)
#define OLED_GPIO_LOW   HAL_GPIO_WritePin(OLED_PWR_GPIO_PORT, OLED_PWR_PIN, GPIO_PIN_RESET)
#define OLED_GPIO_HIGH  HAL_GPIO_WritePin(OLED_PWR_GPIO_PORT, OLED_PWR_PIN, GPIO_PIN_SET)

void OLED_Init(SPI_HandleTypeDef *SPI_Handle);
void OLED_SetCursor(uint8_t X, uint8_t Page);
void OLED_Clear(void);

void OLED_ShowChar(uint8_t X, uint8_t Page, char Char);
void OLED_ShowNumber(uint8_t X, uint8_t Page, uint16_t number);
void OLED_ShowString(uint8_t X, uint8_t Page, char *str);

#endif
