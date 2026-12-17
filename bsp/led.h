#ifndef __LED_H
#define __LED_H

#include "main.h"

typedef enum{
OPEN,
CLOSE
}Light_State_t;

typedef enum{
COLD,
WARMTH
}Light_Mode_t;

typedef struct{
Light_State_t  Light_state;
Light_Mode_t  Light_mode;
uint8_t  Light_level;
}Light_general_t;

extern Light_State_t  Light_state;
extern Light_Mode_t  Light_mode ;
extern uint8_t  Light_level;
extern Light_general_t Light_general;

void Light_state_shift(Light_general_t *a);
void Light_mode_shift(Light_general_t *a);
void Light_level_shift(Light_general_t *a);
void Light_Response(Light_general_t *a);
void Light_init(Light_general_t *a);	
#endif
