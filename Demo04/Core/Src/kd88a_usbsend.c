#include <kd88a.h>
/*
将以下内容放在main中：
#include <kd88a.h>
kd88a_Init();

将以下内容放在cmakelists中：
target_sources(${CMAKE_PROJECT_NAME} PRIVATE
Core/Src/kd88a_usbsend.c
)

将以下内容放在USB_DEVICE\App的if.c中
#include <kd88a_usbsend.h>
extern osThreadId_t USB_Send_handle;

将以下内容放在USB_DEVICE\App的if.c中的CDC_TransmitCplt_FS中：
osThreadFlagsSet(USB_Send_handle, 1);

*/

osMessageQueueId_t USB_DATA_QUEUE;
osMessageQueueId_t USB_NUM_QUEUE;
osThreadId_t USB_Send_handle;

void kd88a_Init(){
USB_DATA_QUEUE = osMessageQueueNew(512, 1, NULL);
USB_NUM_QUEUE = osMessageQueueNew(64, 1, NULL);
USB_Send_handle = osThreadNew(USB_Send, NULL, NULL);
}

/*
字符串发送函数
依赖：USB_SEND函数与USB_SEND_Handle任务

*/
void STR_SEND(uint8_t *str,uint8_t len){
  for (int i = 0; i< len; i++) {
  osMessageQueuePut(USB_DATA_QUEUE, &str[i], 0, osWaitForever);
  }
  osMessageQueuePut(USB_NUM_QUEUE, &len, 0, osWaitForever);
}
/*
  USB发送函数：
  依赖：在USB_DEVICE\App\usbd_cdc_if.c的CDC_TransmitCplt_FS函数中添加：

  osThreadFlagsSet(USB_Send_handle, 1);

  本函数移植方法：初始化两个队列USB_NUM_QUEUE和USB_DATA_QUEUE
  使用注意事项：先传数据再传数据量（NUM）。否则会报错直接进错误处理。
*/

void USB_Send(void *pv){
  uint8_t READY_TO_SEND[64];
  int i_MAX = 0;
  for(;;){
    
    osMessageQueueGet(USB_NUM_QUEUE, &i_MAX, NULL, osWaitForever);
    if(i_MAX > 64 || i_MAX < 1){
      Error_Handler();//超过单包最大长度64字节
    }
    
    
    for(int i = 0;i<i_MAX;i++){
      if(osMessageQueueGet(USB_DATA_QUEUE, &READY_TO_SEND[i], NULL, 0) != osOK){
        Error_Handler();//未能取出指定数量的数据
      }
      
    }
    CDC_Transmit_FS(READY_TO_SEND, i_MAX);
    osThreadFlagsWait(1, osFlagsWaitAny, osWaitForever);
  }
  return;
}