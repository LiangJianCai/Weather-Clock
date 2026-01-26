#include "stm32f4xx.h"
#include "string.h"
#include <stdbool.h>
#include "key.h"
#include "key_desc.h"

//KEY0 PA0
//KEY1 PC4
//KEY2 PC5

void Key_Init(key_desc_t key)
{
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_StructInit(&GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_DOWN;
	GPIO_InitStructure.GPIO_Speed = GPIO_Medium_Speed;
	GPIO_InitStructure.GPIO_Pin =key->Pin;
	GPIO_Init(key->Port,&GPIO_InitStructure);
	SYSCFG_EXTILineConfig(key->EXTI_PORT_SOURCE,key->EXTI_PIN_SOURCE);	
	
	EXTI_InitTypeDef EXTI_InitStructure;
	EXTI_StructInit(&EXTI_InitStructure);
	
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising;   
	EXTI_InitStructure.EXTI_Line = key->EXTI_Line;
	EXTI_Init(&EXTI_InitStructure);		
	
	
	NVIC_InitTypeDef NVIC_InitStructure;
	memset(&NVIC_InitStructure,0,sizeof(NVIC_InitStructure));	
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 5;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannel = key->EXTI_IRQ;
	NVIC_Init(&NVIC_InitStructure);
	
}


void Key_CallBack_Register(key_desc_t key,key_func_t key_func)
{
	key->func=key_func;
}

bool Key_Read(key_desc_t key)
{
	return (GPIO_ReadInputDataBit(key->Port,key->Pin)==Bit_SET);

}


