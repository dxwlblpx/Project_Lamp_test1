#ifndef __ADC_H
#define __ADC_H

#include "main.h"

typedef enum {
    NORMAL,       // 正常显示
    SET_HOUR,     // 调时
    SET_MIN,      // 调分
    CONFIRM       // 确认
} SetState_t;

typedef struct { 
	uint8_t hour; 
	uint8_t min; 
} Time_t;

#define DEAD_ZONE 60
#define ADC_SAMPLES 8

uint16_t adc_read_avg(void);
int16_t adc_delta_steps(void);
void advance_state(void);
void set_mode_task(void);
uint16_t ADC_Read_Once (void);
extern RTC_TimeTypeDef time_data;

extern ADC_HandleTypeDef hadc1;
extern RTC_TimeTypeDef time_data;
extern RTC_HandleTypeDef hrtc;
extern uint16_t adc_base;
#endif
