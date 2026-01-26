#ifndef __BOARD_H__
#define __BOARD_H__

#include "led.h"
#include "terminal.h"

extern led_desc_t led1;
extern led_desc_t led2;
extern led_desc_t led3;

void Board_LowLevel_Init(void);
void Board_Init(void);

#endif

