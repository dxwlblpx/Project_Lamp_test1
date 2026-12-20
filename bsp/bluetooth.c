#include "main.h"
#include "bluetooth.h"
#include "led.h"
#include "flash.h"

extern UART_HandleTypeDef huart1;

uint8_t bluetooth_tx;
uint8_t bluetooth_rx[] = "OK";
volatile uint8_t bluetooth_cmd = 0;


void Bluetooth_Respose(uint8_t bluetooth_tx_data,Light_general_t *a){
	if(bluetooth_tx_data != 0){
		switch(bluetooth_tx_data){
			case 'O':
			case 'o':
			case 'C':
			case 'c':
					Light_state_shift(a);
					Flash_SaveState(a->Light_state,a->Light_mode,a->Light_level);
			    break;
			
			case 1:
			case 2:
			case 3:
				    a->Light_level = bluetooth_tx_data -1 ;
					Light_level_shift (a);
					Flash_SaveState(a->Light_state,a->Light_mode,a->Light_level);
				break;
			case 'W':
		    case 'w':
		    case 'L':
			case 'l':
					Light_mode_shift(a);
					Flash_SaveState(a->Light_state,a->Light_mode,a->Light_level);
			    break;
			 
					
	}
		HAL_UART_Transmit(& huart1,bluetooth_rx,2,100);
		bluetooth_tx_data = 0;
  }	
}
