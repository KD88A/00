#ifndef KD88A_OLED_H
#define KD88A_OLED_H

#include "kd88a.h"
#include <stdint.h>
uint8_t OLED_Init(I2C_HandleTypeDef *hi2c);
void OLED_STR_SEND_DMA(uint8_t *string);
void OLED_STR_SEND(uint8_t *string);
void OLED_STR_QREFRESH(uint8_t *string);
void SPECIAL_OLED(void);
#endif
