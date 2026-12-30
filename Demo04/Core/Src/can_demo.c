

#include "stm32f4xx.h"
#include "stm32f4xx_hal_can.h"
#include <kd88a.h>
#include <can_demo.h>
#include <stdint.h>

extern CAN_HandleTypeDef hcan1;
CAN_TxHeaderTypeDef can1handle = {0};
CAN_FilterTypeDef can1filter = {0};
void CAN_START(){

can1handle.StdId = 0x000;
can1handle.ExtId = 0;
can1handle.IDE = CAN_ID_STD;
can1handle.RTR = CAN_RTR_DATA;
can1handle.DLC = 8;
can1handle.TransmitGlobalTime = DISABLE;

can1filter.FilterBank = 0;
can1filter.SlaveStartFilterBank = 14;
can1filter.FilterMode = CAN_FILTERMODE_IDMASK;
can1filter.FilterScale = CAN_FILTERSCALE_32BIT;
can1filter.FilterFIFOAssignment = CAN_FILTER_FIFO0;
can1filter.FilterActivation = ENABLE;
can1filter.FilterIdHigh = 0b00000000;
can1filter.FilterIdLow = 0b00000000;
can1filter.FilterMaskIdHigh = 0b00000000;
can1filter.FilterMaskIdLow = 0b00000000;
CAN_RECEIVE_Start();
}
void CAN_SEND(uint8_t *data){
    uint32_t return_data = 0;
    HAL_CAN_AddTxMessage(&hcan1, &can1handle, data, &return_data);
}

void CAN_RECEIVE_Start(){
    HAL_CAN_ConfigFilter(&hcan1,&can1filter);
    HAL_CAN_Start(&hcan1);
    HAL_CAN_ActivateNotification(&hcan1, CAN_IT_RX_FIFO0_MSG_PENDING);
}
/*接收方示例中断（放在 第四代码区 ）：

void HAL_CAN_RxFifo0MsgPendingCallback(CAN_HandleTypeDef *hcan){
  CAN_RxHeaderTypeDef Rxheader = {0};
  uint8_t data[8];
  if(hcan ->Instance == CAN1){
    HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO0, &Rxheader, data);
    //后续代码
  }
}

*/