#include "main.h"
#include "led.h"
#include "flash.h"
#include "ccr.h"

extern TIM_HandleTypeDef htim3;

Light_State_t  Light_state ;
Light_Mode_t  Light_mode ;
uint8_t  Light_level ;
Light_general_t Light_general;
float Duty;

uint32_t channel_state ;

void Light_Response(Light_general_t *a){
	
if (a->Light_state == OPEN){

	if(a->Light_mode == COLD ){
	
	HAL_TIM_PWM_Start (&htim3,TIM_CHANNEL_1 ) ;
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);
	channel_state = TIM_CHANNEL_1 ;
	
	}
	
	else if(a->Light_mode == WARMTH ){
	
	HAL_TIM_PWM_Start (&htim3,TIM_CHANNEL_2) ;
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);
	channel_state = TIM_CHANNEL_2 ;
	
}
	Light_level_shift(a);
}

if(a->Light_state == CLOSE){
	HAL_TIM_PWM_Stop (&htim3,TIM_CHANNEL_1) ;
	HAL_TIM_PWM_Stop (&htim3,TIM_CHANNEL_2) ;
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);
}
}
	
//灯开关状态转换
void Light_state_shift(Light_general_t *a){

	//灭就亮
	if(a->Light_state == CLOSE)                                           
	{
		a->Light_state = OPEN;
		Light_Response(a);
		Flash_SaveState(a->Light_state,a->Light_mode,a->Light_level);
	}
	
	//亮就灭
	else {         
		a->Light_state = CLOSE;
		Light_Response (a);
		Flash_SaveState(a->Light_state,a->Light_mode,a->Light_level);
		}

}

//冷暖光转换

void Light_mode_shift(Light_general_t *a){
	if(a->Light_mode == COLD){
		a->Light_mode = WARMTH;
		Light_Response(a);
		Flash_SaveState(a->Light_state,a->Light_mode,a->Light_level);
	}
	else  
		a->Light_mode = COLD;
		Light_Response(a);
		Flash_SaveState(a->Light_state,a->Light_mode,a->Light_level);
}


//亮度档位转换函数

void Light_level_shift (Light_general_t *a){
switch(a->Light_level){
	
case 1:
Duty = 0.25;
ccr_value_write(&htim3,channel_state ,Duty);
Flash_SaveState(a->Light_state,a->Light_mode,a->Light_level);
Light_level = 2;
break;

case 2:
Duty = 0.65;
ccr_value_write(&htim3,channel_state,Duty);
Flash_SaveState(a->Light_state,a->Light_mode,a->Light_level);
Light_level = 3;
break;

case 3:
Duty = 1.0;
ccr_value_write(&htim3,channel_state,Duty);
Flash_SaveState(a->Light_state,a->Light_mode,a->Light_level);
Light_level = 1;
break;

}
}

