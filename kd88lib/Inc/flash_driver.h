#ifndef FLASH_DRIVER_H
#define FLASH_DRIVER_H
#include <kd88a.h>
#include <stdint.h>


void FLASH_Send(uint8_t *send,uint16_t bytes);
void FLASH_Receive(uint8_t *receive,uint16_t bytes);
void FLASH_SR(uint8_t *send,uint8_t *receive,uint16_t bytes);
void FLASH_Write(uint8_t *write,uint16_t bytes);
void FLASH_Write_Enable();
void FLASH_Wait_Busy();
void FLASH_Read(uint8_t *read,uint16_t bytes);


void FLASH_CS_SELECT(void);
void FLASH_CS_RELEASE(void);

#endif