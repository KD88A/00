
/*
将以下内容放在main中：
#include <can_demo.h>


将以下内容放在cmakelists中：
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
Core/Src/can_demo.c
)


*/

#include <kd88a.h>
#include <can_demo.h>
#include <stdint.h>

#define hcan hcan1//根据具体芯片宏定义hcan

extern CAN_HandleTypeDef hcan;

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
    HAL_CAN_AddTxMessage(&hcan, &can1handle, data, &return_data);
}

void CAN_RECEIVE_Start(){
    HAL_CAN_ConfigFilter(&hcan,&can1filter);
    HAL_CAN_Start(&hcan);
    HAL_CAN_ActivateNotification(&hcan, CAN_IT_RX_FIFO0_MSG_PENDING);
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