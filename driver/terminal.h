#ifndef __TERMINAL_H__
#define __TERMINAL_H__

#include "stm32f4xx.h"

extern volatile uint8_t rxdata;
typedef void (*usart_func_t)(uint8_t data); 
void Terminal_Init(void);
void Terminal_Write(const char str[]);
void Terminal_Read(void);
void Terminal_Receive_CallBack_Register(usart_func_t usart_func);

#endif


