#include "main.h"
#include "ADC.h"

extern ADC_HandleTypeDef hadc1;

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
        adc_base = adc_read_avg(); //每次转换状态调时间时，都要重设基准
        set_state = SET_HOUR;
        break;

    case SET_HOUR:
		adc_base = adc_read_avg();
        set_state = SET_MIN;
        break;

    case SET_MIN:
		time_data.Hours = preview.hour;	
        time_data.Minutes  = preview.min;
        HAL_RTC_SetTime(&hrtc, &time_data, RTC_FORMAT_BIN);   //全部设置完毕，写入RTC
		set_state = NORMAL;	
        break;
    }
}

void set_mode_task(void)
{	
	if (set_state == NORMAL) return;

    static uint32_t last_tick = 0;
    uint32_t now = HAL_GetTick();
    if (now - last_tick < 80) return;   // 80ms 限速，防止狂读 ADC
    last_tick = now;
	
	int16_t step = adc_delta_steps();
	
    if (step == 0) return;
	

    switch (set_state) {
		
		case NORMAL:			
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
