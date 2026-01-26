#ifndef __LED_DESC_H__
#define __LED_DESC_H__
#include "stm32f4xx.h"
struct Led_Desc
{
	GPIO_TypeDef* PORT;
	uint32_t GPIO_Pin;
	BitAction OnBit;
	BitAction OffBit;
};

#endif
