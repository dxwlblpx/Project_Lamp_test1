#ifndef __VOICE_H
#define __VOICE_H

#include "main.h"
#include "led.h"

extern uint8_t voice_tx;
extern volatile uint8_t voice_cmd;

void Voice_Response(uint8_t voice_tx_data,Light_general_t *a);
void Voice_Delay(void);

#endif
