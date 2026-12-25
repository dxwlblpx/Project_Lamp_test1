#include "main.h"
#include <stdio.h>
#include "oled.h"
#include "oledfont.h"
#include "led.h"
#include "dht11.h"
#include "ADC.h"
#include "key.h"

extern I2C_HandleTypeDef hi2c1; 

//写命令或写数据
void OLED_WriteCmd(uint8_t cmd)
{
    HAL_I2C_Mem_Write(&hi2c1, OLED_I2C_ADDR, 0x00,I2C_MEMADD_SIZE_8BIT, &cmd, 1, 100);
}
void OLED_WriteData(uint8_t data)
{
    HAL_I2C_Mem_Write(&hi2c1, OLED_I2C_ADDR, 0x40,I2C_MEMADD_SIZE_8BIT, &data,1, 100);
}

//清屏函数

void OLED_Clear(void)
{
    for (uint8_t page = 0; page < 8; page++) {
        OLED_WriteCmd(0xB0 + page);//找到第几页
        OLED_WriteCmd(0x00);  //低4位地址为0
        OLED_WriteCmd(0x10);  //高4位地址为0
        //从最左边那一列开始
        for (uint8_t col = 0; col < 128; col++) {
            OLED_WriteData(0x00);
        }
        //横向循环128次，向纵列的8个bite写0
    }
}


//屏幕初始化

void OLED_Init(void)
{
    HAL_Delay(100);          // 上电延时等 OLED 稳定
    OLED_WriteCmd(0xAE);     // 关闭显示

    OLED_WriteCmd(0xD5);     // 设置时钟分频因子
    OLED_WriteCmd(0x80);
    OLED_WriteCmd(0xA8);     // 设置复用率
    OLED_WriteCmd(0x3F);
    OLED_WriteCmd(0xD3);     // 设置显示偏移
    OLED_WriteCmd(0x00);
    OLED_WriteCmd(0x40);     // 起始行
    OLED_WriteCmd(0x8D);     // 电荷泵设置
    OLED_WriteCmd(0x14);     // 开启电荷泵
    OLED_WriteCmd(0x20);     // 内存寻址模式
    OLED_WriteCmd(0x00);     // 水平寻址
    OLED_WriteCmd(0xA1);     // 左右方向
    OLED_WriteCmd(0xC8);     // 上下方向
    OLED_WriteCmd(0xDA);     // COM 引脚配置
    OLED_WriteCmd(0x12);
    OLED_WriteCmd(0x81);     // 对比度
    OLED_WriteCmd(0xCF);
    OLED_WriteCmd(0xD9);     // 预充电周期
    OLED_WriteCmd(0xF1);
    OLED_WriteCmd(0xDB);     // VCOMH
    OLED_WriteCmd(0x40);
    OLED_WriteCmd(0xA4);     // 恢复显示内容
    OLED_WriteCmd(0xA6);     // 正常显示（非反相）
    OLED_WriteCmd(0xAF);     // 开启显示

    OLED_Clear();
}

//光标设置函数

void OLED_Set_Pos(uint8_t x, uint8_t y)
{
    OLED_WriteCmd(0xB0 + y);
	OLED_WriteCmd(((x & 0xF0) >> 4) | 0x10);//取出地址的高4位，向后移动4位，前4位补0，再跟0x10（二进制数为0001 0000）进行按位或运算也就是说取出地址的高4位将被完整地保留在新数的低4位，而高4位默认为0001（高 4 位列地址的指令前缀）
    OLED_WriteCmd((x & 0x0F));//取出地址的低4位，高4位补0，0000恰好是低4位列地址的标志
}

//显示字符

void OLED_ShowChar(uint8_t x, uint8_t y, char chr)
{
    uint8_t c = chr - ' ';
    if (y > 7) return;
    OLED_Set_Pos(x, y);
    for (uint8_t i = 0; i < 8; i++)
        OLED_WriteData(F8X16[c * 16 + i]);       // 上半页
    OLED_Set_Pos(x, y + 1);
    for (uint8_t i = 0; i < 8; i++)
        OLED_WriteData(F8X16[c * 16 + i + 8]);   // 下半页
}

//显示字符串

void OLED_ShowString(uint8_t x, uint8_t y, const char *str)
{
    while (*str) {
        OLED_ShowChar(x, y, *str++);
        x += 8;
        if (x > 120) { x = 0; y += 2; }
    }
}

//显示任务

void OLED_display_fixed(void){
	
	 OLED_ShowString(0,0,"Time:");
	 OLED_ShowChar(56,0,':');
	 OLED_ShowString(0,2,"State:");
	 OLED_ShowString(0,4,"Mode:");
	 OLED_ShowString(64,4,"Level:");
	 OLED_ShowString(0,6,"Tem:");
	 OLED_ShowChar(48,6,'C');
	 OLED_ShowString(64,6,"Humi:");
	 OLED_ShowChar(120,6,'%');
}

void OLED_display_change(void){
	
    char c[8]={0};
	
	//显示时间
	//正常或确认状态
	if(set_state == NORMAL){
	    sprintf(c,"%2d",time_data.Hours);  //格式化:将数字转化为字符
		OLED_ShowString(40,0,c);
		sprintf(c,"%02d",time_data.Minutes);
		OLED_ShowString(64,0,c);
	}
	//设时和设分状态下，在OLED对应位置闪烁且显示当前调试情况
	if(set_state == SET_HOUR){
		if(blink_flag == 1){
			sprintf(c,"%2d",preview.hour);
			OLED_ShowString(40,0,c);
		}
		else{
			OLED_ShowString(40,0,"  ");
		}
		sprintf(c,"%02d",time_data.Minutes);
		OLED_ShowString(64,0,c);
	}
	if(set_state == SET_MIN){
		if(blink_flag == 1){
			sprintf(c,"%02d",preview.min);
			OLED_ShowString(64,0,c);
		}
		else{
			OLED_ShowString(64,0,"  ");
		}
		sprintf(c,"%2d",preview.hour);
		OLED_ShowString(40,0,c);
	}	
	
	
	//显示灯的状态
	
	if(Light_general.Light_state == OPEN)
	   OLED_ShowString(48,2,"OPEN ");
	else 
	   OLED_ShowString(48,2,"CLOSE");
	
	if(Light_general.Light_mode == COLD)
	   OLED_ShowString(40,4,"C");
	else
	   OLED_ShowString(40,4,"W");
	
	if(Light_general.Light_level == 1)
	   OLED_ShowChar(112,4,'3');
	else if(Light_general.Light_level == 2)
	   OLED_ShowChar(112,4,'1');
	else
	   OLED_ShowChar(112,4,'2');
	

//显示温湿度
	
	sprintf(c,"%2d",temp);
	OLED_ShowString(32,6,c);
	
	sprintf(c,"%2d",humi);
	OLED_ShowString(104,6,c);
	
}
