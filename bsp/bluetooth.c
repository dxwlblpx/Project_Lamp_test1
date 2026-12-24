#include "main.h"
#include "bluetooth.h"
#include "led.h"
#include "flash.h"

extern UART_HandleTypeDef huart1;

uint8_t bluetooth_tx;
volatile uint8_t bluetooth_cmd = 0;


void Bluetooth_Response(uint8_t bluetooth_tx_data,Light_general_t *a){
	if(bluetooth_tx_data != 0){
		switch(bluetooth_tx_data){
			case 'O':
			case 'o':
				if(a->Light_state == CLOSE){
					Light_state_shift(a);
				}
			    break;
			
			case 'C':
			case 'c':
				if(a->Light_state == OPEN){
					Light_state_shift(a);
				}
			    break;
			
			case 1:
			case 2:
			case 3:
				if(a->Light_state ==OPEN){
				    a->Light_level = bluetooth_tx_data;
					Light_level_shift (a);
				}
				break;
			
			case 'W':
		    case 'w':
			 if(a->Light_state == OPEN){
				if(a->Light_mode == COLD){
					Light_mode_shift(a);
				}
			}
			    break;
			
			case 'L':
			case 'l':
			  if(a->Light_state == OPEN){
				if(a->Light_mode == WARMTH){
					Light_mode_shift(a);
				}
			}
			    break;
			 
		}
		bluetooth_tx_data = 0;
  }	
}
