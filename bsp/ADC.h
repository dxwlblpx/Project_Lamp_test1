#ifndef __ADC_H
#define __ADC_H

#include "main.h"

typedef enum {
    NORMAL,       // 正常显示
    SET_HOUR,     // 调时
    SET_MIN,      // 调分
    CONFIRM       // 确认
} SetState_t;

typedef struct { uint8_t hour; uint8_t min; } Time_t;

#define DEAD_ZONE 60
#define ADC_SAMPLES 8

#endif
