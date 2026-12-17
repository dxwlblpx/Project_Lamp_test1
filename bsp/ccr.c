#include "main.h"
#include "ccr.h"

void ccr_value_write(TIM_HandleTypeDef *htim,uint32_t channel,float duty){

	uint16_t arr = __HAL_TIM_GET_AUTORELOAD(htim);
	uint16_t ccr = duty * (arr + 1);
	__HAL_TIM_SET_COMPARE(htim,channel,ccr);

}
