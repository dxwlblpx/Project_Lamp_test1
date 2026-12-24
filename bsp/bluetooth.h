#ifndef __BLUETOOTH_H
#define __BLUETOOTH_H

#include "main.h"
#include "led.h"

void Bluetooth_Response(uint8_t bluetooth_tx_data,Light_general_t *a);

extern uint8_t bluetooth_tx;
extern volatile uint8_t bluetooth_cmd;

#endif
