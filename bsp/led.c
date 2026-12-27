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
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);
			channel_state = TIM_CHANNEL_1 ;
		}
		
		else if(a->Light_mode == WARMTH ){
			__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);	
			channel_state = TIM_CHANNEL_2 ;		
	   }
		
	   if(a->Light_level == 0) a->Light_level =1;           //首次上电，按下开关为一档
	   else if (a->Light_level == 1) a->Light_level =3;     //由于只有在转换状态和模式时才会调用Light_Response（），在这里换挡以保持原来亮度
	   else   a->Light_level = a->Light_level -1;
	   Light_level_shift(a);
	}
	

	if(a->Light_state == CLOSE){
		__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);
		__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);
		Flash_SaveState(a->Light_state,a->Light_mode,a->Light_level);
	}
}
	
//灯开关状态转换
void Light_state_shift(Light_general_t *a){

	//灭就亮
	if(a->Light_state == CLOSE)                                           
	{
		a->Light_state = OPEN;
		Light_Response(a);
	
	}
	
	//亮就灭
	else {         
		a->Light_state = CLOSE;
		Light_Response (a);
		
		}

}

//冷暖光转换

void Light_mode_shift(Light_general_t *a){
	if(a->Light_state == OPEN){             //灯是开的时候转换才有效
		if(a->Light_mode == COLD){
			a->Light_mode = WARMTH;
			Light_Response(a);
			
		}
		else{  
			a->Light_mode = COLD;
			Light_Response(a);
			
		}
	}
}


//亮度档位转换函数

void Light_level_shift (Light_general_t *a){
	switch(a->Light_level){
		case 1:
			Duty = 0.25;
			ccr_value_write(&htim3,channel_state ,Duty);
			a->Light_level = 2;
			Flash_SaveState(a->Light_state,a->Light_mode,a->Light_level);	//无论是改变状态，模式还是亮度最终还是会调用Light_level_shift，所以在这里统一保存灯的各个参数	
		break;

		case 2:
			Duty = 0.55;
			ccr_value_write(&htim3,channel_state,Duty);
			a->Light_level = 3;
			Flash_SaveState(a->Light_state,a->Light_mode,a->Light_level);		
		break;

		case 3:
			Duty = 1.0;
			ccr_value_write(&htim3,channel_state,Duty);
			a->Light_level = 1;
			Flash_SaveState(a->Light_state,a->Light_mode,a->Light_level);		
		break;
	}

}

void Light_init(Light_general_t *a){
	
	uint8_t power, color, brightness;
	if (Flash_LoadState(&power, &color, &brightness)) {
	   if (power <= 1 && color <= 1 && brightness >= 1 && brightness <= 3) { //数据有效性判断
		   a->Light_state  = (Light_State_t) power;
		   a->Light_mode  = (Light_Mode_t )color;
		   a->Light_level = brightness ;
	   }
	  else {                              //若数据无效，重新初始化
	      a->Light_state  = CLOSE;
		  a->Light_mode  = COLD;
		  a->Light_level = 0;
	  }
	} else {
		// 首次上电，给默认值
			a->Light_state  = CLOSE;
			a->Light_mode  = COLD;
			a->Light_level = 0;
	}
}
