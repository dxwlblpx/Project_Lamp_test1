#include "main.h"
#include "key.h"
#include "led.h"
#include "flash.h"

//按键1：实现灯的开关及冷暖光转换

void key1_task(void){    //主函数每过一段时间就调用一次

	static uint8_t last = 1;
	static uint8_t cnt = 0;
	static uint8_t key_lock = 0;
	static uint32_t  start_time = 0;
	static uint32_t  end_time = 0;
	uint8_t now = HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_3);//第一个GPIO

	//按键消抖
	if(now!=last){
	cnt=0;
	last=now;
	return;
	}

	if(cnt < 3){
	cnt++;
	return;
	}

	if(now == 0 && key_lock ==  0){
	start_time  = HAL_GetTick();
	key_lock = 1;
	return;
	}

	else if(now == 1 && start_time !=0 ){
	end_time = HAL_GetTick();
	key_lock = 0;
	}

	if(start_time !=0 && end_time !=0){

		uint32_t duration = end_time - start_time;

	//短按改变状态
		if(duration <=1000){
		Light_state_shift (& Light_general );
		Flash_SaveState (Light_general .Light_state ,Light_general .Light_mode ,Light_general .Light_level );
		}

	//长按改变模式
	else{
		Light_mode_shift (& Light_general );
		Flash_SaveState (Light_general .Light_state ,Light_general .Light_mode ,Light_general .Light_level );
	}
  }
}


//按键2：实现灯亮度变化
void key2_task(void){  
static uint8_t last = 1;
static uint8_t cnt = 0;
static uint8_t key_lock = 0;
uint8_t now = HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_4);

//按键消抖
if(now!=last){
	cnt=0;
	last=now;
	return;
}

if(cnt < 3){
	cnt++;
	return;
}

if (now == 0 && key_lock ==  0){
	Light_level_shift (& Light_general);
	key_lock =1;
}

if (now == 1){
 key_lock = 0;
}

}



