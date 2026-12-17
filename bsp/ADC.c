#include "main.h"
#include "ADC.h"

SetState_t set_state = NORMAL;
Time_t preview;                  // 预览时间
uint16_t adc_base;               // 增量基准
uint8_t  first_run = 1;          // 进入新状态后首次采样标志
uint8_t  btn_lock = 0;           // 按键锁
uint8_t  blink_on = 0;           // 闪烁标志
uint16_t blink_cnt = 0;          // 闪烁计时

// 假设 RTC 当前时间存在这两个全局变量里
uint8_t rtc_hour = 8;
uint8_t rtc_min  = 6;

uint16_t adc_read_avg(void)
{
    uint32_t sum = 0;
    for (uint8_t i = 0; i < ADC_SAMPLES; i++)
        sum += ADC_Read_Once();
    return (uint16_t)(sum / ADC_SAMPLES);
}

int16_t adc_delta_steps(void)
{
    uint16_t now = adc_read_avg();

    if (first_run) {                 // 进入新状态后第一次采样，只设基准
        adc_base = now;
        first_run = 0;
        return 0;
    }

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

uint32_t  ADC_Read_Once(void){
HAL

}