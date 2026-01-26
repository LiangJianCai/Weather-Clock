#ifndef __KEY_DESC_H__
#define __KEY_DESC_H__
#include "stm32f4xx.h"
#include <stdint.h>
#include "key.h"

struct Key_Desc
{
	GPIO_TypeDef *Port;
	uint16_t Pin;
	uint8_t EXTI_PORT_SOURCE;
	uint8_t EXTI_PIN_SOURCE;
	uint32_t EXTI_Line;
	uint8_t EXTI_IRQ;
	key_func_t func;
};


#endif
