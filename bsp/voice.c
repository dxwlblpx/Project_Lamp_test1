#include "main.h"
#include "voice.h"
#include "led.h"
#include "flash.h"

extern UART_HandleTypeDef huart3;

uint8_t voice_tx[2];
uint8_t voice_rx;
volatile uint8_t voice_cmd = 0;


void Voice_Respose(uint8_t voice_tx_data,Light_general_t *a){
	if(voice_tx_data != 0){
		switch(voice_tx_data){
			case 0x01:
			case 0x02:
				Light_state_shift(a);
	           	Flash_SaveState(a->Light_state,a->Light_mode,a->Light_level);
			    break;
							
			case 0x03:
				if(a->Light_level == 0){
				    voice_rx = 0x07;
					HAL_UART_Transmit(& huart3,& voice_rx,1,100);
				}
				else{
				Light_level_shift (a);
				Flash_SaveState(a->Light_state,a->Light_mode,a->Light_level);	
				}
				break;
			
			case 0x04: 	
                 if(a->Light_level == 1){
				    voice_rx = 0x08;
					HAL_UART_Transmit(& huart3,& voice_rx,1,100);
				}
				else if (a->Light_level == 0){
					 a->Light_level = 1;
					 Light_level_shift (a);
				     Flash_SaveState(a->Light_state,a->Light_mode,a->Light_level);
				} 
				
				else{
				    a->Light_level = 0;
					Light_level_shift (a);
					Flash_SaveState(a->Light_state,a->Light_mode,a->Light_level);
				}
				break;
			 case 0x05:
		     case 0x06:
					Light_mode_shift(a);
					Flash_SaveState(a->Light_state,a->Light_mode,a->Light_level);
			    break;
			 
					
	}
		voice_tx_data = 0;
  }	
}
