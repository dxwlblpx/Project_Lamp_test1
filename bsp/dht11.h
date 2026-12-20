#ifndef __DHT11_H
#define __DHT11_H

#include "main.h"

static void DHT11_SetOutput(void);
static void DHT11_SetInput(void);
uint8_t DHT11_Read(uint8_t *temp, uint8_t *humi);
static uint8_t DHT11_Wait(uint8_t level, uint16_t timeout_us);
void delay_us(uint32_t us);
void DWT_Init(void);

#endif
