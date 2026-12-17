#ifndef __CCR_H
#define __CCR_H

#include "main.h"

void ccr_value_write(TIM_HandleTypeDef *htim,uint32_t channel,float duty);

#endif
