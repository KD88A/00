#ifndef KD88A_H
#define KD88A_H

#include "main.h"
#include "cmsis_os.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "usbd_cdc_if.h" 

typedef struct{
    GPIO_TypeDef *GPION;
    uint16_t PIN;
}PINPACK;

#define UART_RX_DONE 1<<0
#define UART_TX_DONE 1<<1

void kd88a_Init();
void STR_SEND(uint8_t *str, uint8_t len);
void USB_Send(void *pv);

#endif





