#include "stm32f103xb.h"
#include "stm32f1xx_hal_gpio.h"
#define UART_RX_DONE 1<<0
#define UART_TX_DONE 1<<1
typedef struct{
    GPIO_TypeDef *GPION;
    uint16_t PIN;
}PINPACK ;

