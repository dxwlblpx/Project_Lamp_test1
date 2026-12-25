#include "main.h"
#include "voice.h"
#include "led.h"
#include "flash.h"

extern UART_HandleTypeDef huart3;

uint8_t voice_tx[2];
uint8_t voice_rx;
volatile uint8_t voice_cmd = 0;


void Voice_Response(uint8_t voice_tx_data,Light_general_t *a){
	if(voice_tx_data != 0){
		switch(voice_tx_data){
			case 0x01:
				if(a->Light_state == CLOSE){
				 Light_state_shift(a);
				}
				else{
				 voice_rx = 0x07;                                //台灯本是打开的状态下回传信息，语音播报给出提示
				 HAL_UART_Transmit(& huart3,& voice_rx,1,100);
				}
				break;
				
			case 0x02:
				if(a->Light_state == OPEN){	
					Light_state_shift(a);
				}
				else{
				    voice_rx = 0x08;                             //台灯本是关闭的状态下回传信息，语音播报给出提示
					HAL_UART_Transmit(& huart3,& voice_rx,1,100);
				}
				break;
							
			case 0x03:
				if(a->Light_level == 1){
				    voice_rx = 0x09;                              //亮度原本已达到最大，语音播报给出提示
					HAL_UART_Transmit(& huart3,& voice_rx,1,100);
				}
				else{
					Light_level_shift (a);	
				}
				break;
			
			case 0x04: 	
                 if(a->Light_level == 2){
				    voice_rx = 0x0A;                              //亮度原本已达到最小，语音播报给出提示
				    HAL_UART_Transmit(& huart3,& voice_rx,1,100);
				}
				 else if (a->Light_level == 3){
					 a->Light_level = 1;
					 Light_level_shift (a);
				} 
				
				 else{
				    a->Light_level = 2;
					Light_level_shift (a);
				}
				break;
				
			 case 0x05:
				 if(a->Light_mode == WARMTH){
					Light_mode_shift(a);
				 }
				 else{
					voice_rx = 0x0B;                            //原本就是冷灯状态，回传信息，语音播报给出提示
					HAL_UART_Transmit(& huart3,& voice_rx,1,100);
					 }
			    break;
				 
		     case 0x06:
				 if(a->Light_mode == COLD){
					Light_mode_shift(a);
				 }
				 else {
				    voice_rx = 0x0C;                             //原本就是暖灯状态，回传信息，语音播报给出提示
					HAL_UART_Transmit(& huart3,& voice_rx,1,100);
				 }
			    break;					
	}
  }	
}
