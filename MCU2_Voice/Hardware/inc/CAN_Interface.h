#ifndef __CAN_INTERFACE_H__
#define __CAN_INTERFACE_H__

#include "stm32f1xx_hal.h"
#include "stm32f1xx_hal_can.h"

#define MY_CAN_ID 0x02
#define CAN_STD_ID 0x01

typedef struct {
    uint32_t id;
    uint8_t data[8];
    uint8_t length;
} CAN_Message_Def;

void CAN_Ready(CAN_HandleTypeDef *hcan_ptr);

void CAN_SendMessage(uint32_t id, uint8_t *data, uint8_t length);
uint8_t CAN_CheckFIFO0MessagePending(void);
void CAN_ReceiveMessage(CAN_Message_Def *msg);
#endif
