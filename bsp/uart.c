#include "main.h"
#include "uart.h"
#include "voice.h"
#include "bluetooth.h"
#include "gizwits_product.h"


void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)   
{
    if (huart->Instance == USART1) {
        
		bluetooth_cmd = bluetooth_tx;  // 保存收到的指令字节,提供一个缓冲区，防止数据发快了，前面一个字节还没处理完，后面的就将它覆盖
		
		// 重新开启接收，准备下一字节
        HAL_UART_Receive_IT(huart,& bluetooth_tx, 1);
    }
	else if(huart->Instance == USART2) {  
		gizPutData(&aRxBuffer, 1);

		HAL_UART_Receive_IT(huart, &aRxBuffer, 1);//开启下一次接收中断  
    }
	
	if (huart->Instance == USART3) {
        if(voice_tx[0]==0xA0){
			if(voice_tx[1] != 0xA0){
				voice_cmd = voice_tx[1];  // 保存收到的指令字节
		}
	}
		// 重新开启接收，准备下一字节
        HAL_UART_Receive_IT(huart,voice_tx, 2);
    }
}
