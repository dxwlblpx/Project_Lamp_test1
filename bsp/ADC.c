#include "main.h"
#include "ADC.h"

SetState_t set_state = NORMAL;
Time_t preview;                  // 预览时间
uint16_t adc_base;               // 电位器增量基准
uint16_t now;

uint16_t adc_read_avg(void)
{
    uint32_t sum = 0;
    for (uint8_t i = 0; i < ADC_SAMPLES; i++)
        sum += ADC_Read_Once();
    return (uint16_t)(sum / ADC_SAMPLES);
}

int16_t adc_delta_steps(void)
{
     now = adc_read_avg();

    int16_t diff = (int16_t)now - (int16_t)adc_base;
	adc_base = now;
    int16_t steps = 0;

    if (diff >= DEAD_ZONE) {
        steps = diff / DEAD_ZONE;
        adc_base += steps * DEAD_ZONE;
    } else if (diff <= -DEAD_ZONE) {
        steps = diff / DEAD_ZONE;
        adc_base += steps * DEAD_ZONE;
    }
    return steps;
}

void advance_state(void)
{
    switch (set_state) {
    case NORMAL:
        // 进入设置：拷贝当前时间，准备预览
        preview.hour = time_data.Hours;
        preview.min  = time_data.Minutes;                        
        set_state = SET_HOUR;
        break;

    case SET_HOUR:
        set_state = SET_MIN;
        break;

    case SET_MIN:
        set_state = CONFIRM;
        // 确认写入 RTC
        time_data.Hours = preview.hour;
        time_data.Minutes  = preview.min;
        HAL_RTC_SetTime(&hrtc, &time_data, RTC_FORMAT_BIN);   
        
    case CONFIRM:
        set_state = NORMAL;
        break;
    }
	  
}

void set_mode_task(void)
{	
	int16_t step = adc_delta_steps();
	
    if (step == 0) return;
	

    switch (set_state) {
		
		case NORMAL:
		case CONFIRM:
			
				break;
		
		case SET_HOUR:
			
			preview.hour = (preview.hour + step + 24) % 24;   // 0–23 循环
		   
			break;
		
		case SET_MIN:
			
			preview.min  = (preview.min  + step + 60) % 60;   // 0–59 循环
		    
			break;
    }
}

uint16_t ADC_Read_Once (void){
	
	HAL_ADC_Start (& hadc1);
	uint16_t val = 0;
	
		if(HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK) {
			val = (uint16_t)HAL_ADC_GetValue (&hadc1);
		}
		
    HAL_ADC_Stop(&hadc1);
	return val;
}
