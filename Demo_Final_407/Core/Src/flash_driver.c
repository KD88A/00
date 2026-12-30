
#include "main.h"
#include <flash_driver.h>
//cmake 添加 Core/Src/flash_driver.c

extern SPI_HandleTypeDef hspi3;
void FLASH_CS_SELECT(){
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);
}
void FLASH_CS_RELEASE(){
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_SET);
}

void FLASH_Write_Enable(){
    uint8_t wrt_ena_cmd[1] = {0x06};
    FLASH_CS_SELECT();
    HAL_SPI_Transmit(&hspi3, wrt_ena_cmd, sizeof wrt_ena_cmd, 1000);
    FLASH_CS_RELEASE();
}

void FLASH_Wait_Busy(){
    uint8_t status = 0;
    uint8_t read_busy[1] = {0x05};
    do{
    FLASH_CS_SELECT();
    HAL_SPI_Transmit(&hspi3, read_busy, 1, 1000);
    HAL_SPI_Receive(&hspi3, &status, 1 , 1000);
    FLASH_CS_RELEASE();
    }while((status & 0x01) == 1);
}
//直接调用这个函数传入数据地址与长度即可。此函数包含写使能。
void FLASH_Write(uint8_t *write, uint16_t bytes){
    
    FLASH_Write_Enable();

    uint8_t clr_cmd[4] = {0x20,0x00,0x00,0x00};
    FLASH_CS_SELECT();
    HAL_SPI_Transmit(&hspi3, clr_cmd, sizeof clr_cmd, 1000);
    FLASH_CS_RELEASE();
    FLASH_Wait_Busy();

    FLASH_Write_Enable();

    uint8_t wrt_cmd[4] = {0x02,0x00,0x00,0x00};
    FLASH_CS_SELECT();
    HAL_SPI_Transmit(&hspi3, wrt_cmd, sizeof wrt_cmd, 1000);
    HAL_SPI_Transmit(&hspi3, write, bytes, 1000);
    FLASH_CS_RELEASE();

    FLASH_Wait_Busy();
}

void FLASH_Read(uint8_t *read, uint16_t bytes){
    uint8_t read_cmd[4] = {0x03,0x00,0x00,0x00};
    FLASH_CS_SELECT();
    HAL_SPI_Transmit(&hspi3, read_cmd, 4, 1000);
    HAL_SPI_Receive(&hspi3, read, bytes, 1000);
    FLASH_CS_RELEASE();
}