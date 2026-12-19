#include "stm32f407xx.h"
#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_i2c.h"
#include <kd88a.h>
#include <kd88a_oled.h>
#include <System5x7.h>
#include <stdint.h>
#include <string.h>

#define OLED_I2C_ADDR (0x3CU << 1)

uint8_t oled_pixels_new[1024];
uint8_t oled_pixels_old[1024];

I2C_HandleTypeDef *hi2c_default;
uint8_t OLED_Init(I2C_HandleTypeDef *hi2c){
    hi2c_default = hi2c;
    uint8_t init_commands[] = {
    0xAE,             // 先关显示
    0xD5, 0x80,       // 设置显示时钟
    0xA8, 0x3F,       // 64 行
    0xD3, 0x00,       // 显示偏移为 0
    0x40,             // 从第 0 行开始显示
    0xA1, 0xC8,       // 设置显示方向
    0xDA, 0x12,       // COM 引脚配置
    0x81, 0x7F,       // 对比度
    0x8D, 0x14,       // 开启内部电荷泵
    0xA4, 0xA6,       // 显示显存内容，正常黑白
    0x2E,             // 停止滚动
    0x20, 0x00,       // 水平寻址
    0x21, 0x00, 0x7F, // 第 0～127 列
    0x22, 0x00, 0x07  // 第 0～7 页
    };
    if(HAL_I2C_Mem_Write(hi2c, OLED_I2C_ADDR, 0x00, I2C_MEMADD_SIZE_8BIT,init_commands,sizeof init_commands,200) != HAL_OK){
        return 1;//初始化失败
    }  
    uint8_t oled_pixels_new[1024];
    memset(oled_pixels_new, 0xFF, sizeof oled_pixels_new);
    if(HAL_I2C_Mem_Write(hi2c, OLED_I2C_ADDR, 0x40, I2C_MEMADD_SIZE_8BIT,oled_pixels_new,sizeof oled_pixels_new,200) != HAL_OK){
        return 2;//亮屏失败
    }
    uint8_t oled_on[1] = {0xAF};
    if(HAL_I2C_Mem_Write(hi2c, OLED_I2C_ADDR, 0x00, I2C_MEMADD_SIZE_8BIT,oled_on,sizeof oled_on,200) != HAL_OK){
        return 3;//开屏失败
    }
    HAL_Delay(500);
    memset(oled_pixels_new, 0x00, sizeof oled_pixels_new);
    if(HAL_I2C_Mem_Write(hi2c, OLED_I2C_ADDR, 0x40, I2C_MEMADD_SIZE_8BIT,oled_pixels_new,sizeof oled_pixels_new,200) != HAL_OK){
        return 4;//清屏失败
    }

    return 0;//成功
}
void CHAR_TO_INT(uint8_t *str,uint8_t *pixels){
  memset(pixels, 0x00, 1024);
  uint8_t page = 0;
  uint8_t column = 0;
  uint8_t temp_char = '?';
  for (int i = 0;page < 8 && str[i] != '\0' ;i++) {
    if (str[i] == '\n') {
    column = 0;
    page++;
    continue;
    }
    for (int p = 0; p<5; p++) {
    
      if(str[i]<0x20|| str[i] > 0x80){
        
        pixels[page*128 + column + p] = System5x7[6+(temp_char-0x20)*5 + p];
      }else{
        pixels[page*128 + column + p] = System5x7[6+(str[i]-0x20)*5 + p];
      }
      
    }
    column = column + 5;
    if (column >= 125) {
    column = 0;
    page++;
    if (str[i+1] == '\n') {
    i++;
    }
    }
    
    
  }
  
}
void OLED_STR_SEND_DMA(uint8_t *string){
    CHAR_TO_INT(string, oled_pixels_new);
    HAL_I2C_Mem_Write_DMA(hi2c_default, OLED_I2C_ADDR, 0x40, I2C_MEMADD_SIZE_8BIT, oled_pixels_new, sizeof oled_pixels_new);
}
void OLED_STR_SEND(uint8_t *string){
    CHAR_TO_INT(string, oled_pixels_new);
    HAL_I2C_Mem_Write(hi2c_default, OLED_I2C_ADDR, 0x40, I2C_MEMADD_SIZE_8BIT, oled_pixels_new, sizeof oled_pixels_new, 300);
}
void OLED_SEND(uint8_t *p){
    HAL_I2C_Mem_Write(hi2c_default, OLED_I2C_ADDR, 0x40, I2C_MEMADD_SIZE_8BIT, p, 1024, 300);
}
/*
QUICK REFRESH
阻塞快刷函数：会阻塞
DMA快刷函数：需要设置中断回调，需要RTOS
*/
void OLED_STR_QREFRESH(uint8_t *string){
  memcpy(oled_pixels_old, oled_pixels_new, sizeof oled_pixels_old);
  CHAR_TO_INT(string, oled_pixels_new);
  uint8_t tmp_num[32];
  memset(tmp_num, 0, sizeof tmp_num);
  for (uint8_t i = 0; i<32; i++) {
  if (memcmp(oled_pixels_old + 32*i, oled_pixels_new + 32*i, 32) != 0) {
  tmp_num[i] = 1;
  }
  }

  for (uint8_t i = 0; i<32; i++) {
    uint8_t consist = 1;
  if(tmp_num[i] == 1){
    for (uint8_t p = 1; p<4-i%4; p++) {
    if (tmp_num[i+p] == 1) {
      consist++;
    }else {
    break;
    }

    }
    uint8_t command[] = {
      0x21,i%4*32,i%4*32+consist*32 - 1,
      0x22,i/4,i/4
    };
    
    HAL_I2C_Mem_Write(hi2c_default, OLED_I2C_ADDR, 0x00, I2C_MEMADD_SIZE_8BIT, command, sizeof command, 100);
    HAL_I2C_Mem_Write(hi2c_default, OLED_I2C_ADDR, 0x40, I2C_MEMADD_SIZE_8BIT, &oled_pixels_new[i*32], consist*32, 100);
    i += consist - 1;
  }
  
  }
  
  uint8_t command_init[] = {
  0x21, 0x00, 0x7F,
  0x22, 0x00, 0x07
  };
  HAL_I2C_Mem_Write(hi2c_default, OLED_I2C_ADDR, 0x00, I2C_MEMADD_SIZE_8BIT, command_init, sizeof command_init, 100);
  
}
void OLED_QREFRESH(uint8_t *p){
  memcpy(oled_pixels_old, oled_pixels_new, sizeof oled_pixels_old);
  uint8_t tmp_num[32];
  memset(tmp_num, 0, sizeof tmp_num);
  memcpy(oled_pixels_new, p, 1024);
  for (uint8_t i = 0; i<32; i++) {
  if (memcmp(oled_pixels_old + 32*i, oled_pixels_new + 32*i, 32) != 0) {
  tmp_num[i] = 1;
  }
  }

  for (uint8_t i = 0; i<32; i++) {
    uint8_t consist = 1;
  if(tmp_num[i] == 1){
    for (uint8_t p = 1; p<4-i%4; p++) {
    if (tmp_num[i+p] == 1) {
      consist++;
    }else {
    break;
    }

    }
    uint8_t command[] = {
      0x21,i%4*32,i%4*32+consist*32 - 1,
      0x22,i/4,i/4
    };
    
    HAL_I2C_Mem_Write(hi2c_default, OLED_I2C_ADDR, 0x00, I2C_MEMADD_SIZE_8BIT, command, sizeof command, 100);
    HAL_I2C_Mem_Write(hi2c_default, OLED_I2C_ADDR, 0x40, I2C_MEMADD_SIZE_8BIT, &oled_pixels_new[i*32], consist*32, 100);
    i += consist - 1;
  }
  
  }
  
  uint8_t command_init[] = {
  0x21, 0x00, 0x7F,
  0x22, 0x00, 0x07
  };
  HAL_I2C_Mem_Write(hi2c_default, OLED_I2C_ADDR, 0x00, I2C_MEMADD_SIZE_8BIT, command_init, sizeof command_init, 100);
  
}
