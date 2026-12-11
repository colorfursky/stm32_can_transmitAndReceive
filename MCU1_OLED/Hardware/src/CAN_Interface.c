#include "CAN_Interface.h"
#include <stdint.h>

CAN_HandleTypeDef *Configed_hcan;

/*
 * Initializes the CAN and start CAN interface
 * @param hcan_ptr Pointer to the CAN handle
 */
void CAN_Ready(CAN_HandleTypeDef *hcan_ptr){
    Configed_hcan = hcan_ptr;
    HAL_CAN_Start(Configed_hcan);
    HAL_CAN_ActivateNotification(Configed_hcan, CAN_IT_RX_FIFO0_MSG_PENDING);
}

/*
 * Sends a message over the CAN interface
 * @param id Message ID
 * @param data Pointer to the data to send
 * @param length Length of the data to send
 */
void CAN_SendMessage(uint32_t id, uint8_t *data, uint8_t length){
    uint32_t txMailbox;
    CAN_TxHeaderTypeDef TxHeader;

    TxHeader.StdId = id;
    TxHeader.ExtId = 0;
    TxHeader.IDE = CAN_ID_STD;
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.DLC = length;
    
    if(HAL_CAN_AddTxMessage(Configed_hcan, &TxHeader, data, &txMailbox) != HAL_OK){
        // Handle error
    }
}

/*
 * Checks if there are any messages pending in the CAN RX FIFO0
 * @return 1 if there are messages pending, 0 otherwise
*/
uint8_t CAN_CheckFIFO0MessagePending(void){
    return HAL_CAN_GetRxFifoFillLevel(Configed_hcan, CAN_RX_FIFO0);
}

/*
 * Receives a message from the CAN interface
 * @param msg Pointer to the message structure to fill
 */
void CAN_ReceiveMessage(CAN_Message_Def *msg){
    if(CAN_CheckFIFO0MessagePending()){
        CAN_RxHeaderTypeDef RxHeader;
        HAL_CAN_GetRxMessage(Configed_hcan, CAN_RX_FIFO0, &RxHeader, msg->data);
        msg->id = RxHeader.StdId;
        msg->length = RxHeader.DLC;
    }
}
