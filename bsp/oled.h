#ifndef __OLED_H
#define __OLED_H

#include "main.h"

#define OLED_I2C_ADDR  0x78

void OLED_WriteCmd(uint8_t cmd);
void OLED_Clear(void);
void OLED_Init(void);
void OLED_Set_Pos(uint8_t x, uint8_t y);
void OLED_ShowChar(uint8_t x, uint8_t y, char chr);
void OLED_ShowString(uint8_t x, uint8_t y, const char *str);
void OLED_display_fixed(void);
void OLED_display_change(void);

extern uint8_t temp,humi;
extern uint8_t blink_flag;

#endif
