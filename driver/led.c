#include "led.h"
#include "board.h"
#include <stdlib.h>
#include "led_desc.h"
#include "FreeRTOS.h"
#include "task.h"

GPIO_InitTypeDef  GPIO_InitStructure;

void LED_Init(led_desc_t led)
{
	if(led == NULL)
		return; 
	
	GPIO_InitTypeDef  GPIO_InitStructure;
	GPIO_StructInit(&GPIO_InitStructure);
	
	
    GPIO_InitStructure.GPIO_Pin = led->GPIO_Pin;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_High_Speed;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(led->PORT, &GPIO_InitStructure);

}
void LED_ALL_Init(void)
{
	LED_Init(led1);
	LED_Init(led2);
	LED_Init(led3);
}

void LED_Set(led_desc_t led,bool onoff)
{
	if(led == NULL)
		return; 
	GPIO_WriteBit(led->PORT,led->GPIO_Pin,onoff ? led->OnBit : led->OffBit);
}

void LED_ON(led_desc_t led)
{
	if(led == NULL)
		return; 
	GPIO_WriteBit(led->PORT,led->GPIO_Pin,led->OnBit);
}
void LED_OFF(led_desc_t led)
{
	if(led == NULL)
		return; 
	 GPIO_WriteBit(led->PORT,led->GPIO_Pin,led->OffBit);
}
void LED_Toggle(led_desc_t led)
{
	if(led == NULL)
		return; 
	GPIO_ToggleBits(led->PORT,led->GPIO_Pin);
}

void LED_Breatch(int duty,int time)
{
	for(int t=0;t<time;t++)
	{
		LED_ON(led1);
		LED_OFF(led2);
		LED_ON(led3);
		for(int i=0;i<duty;i++);
		LED_OFF(led1);
		LED_ON(led2);
		LED_OFF(led3);
		for(int i=duty;i<100;i++);
	}
}
void LED_Wave(void)
{
	int Led1_duty=0,Led1_inc=1;
	int Led2_duty=20,Led2_inc=1;
	int Led3_duty=40,Led3_inc=1;
	while(1)
	{
		for(int i=0;i<50;i++)
		{
			for(int t=0;t<100;t++)
			{
				LED_Set(led1,t<Led1_duty);
				LED_Set(led2,t<Led2_duty);
				LED_Set(led3,t<Led3_duty);
			}	
		}
		
		Led1_duty += Led1_inc;if(Led1_duty>=100||Led1_duty<0) Led1_inc = -Led1_inc;
		Led2_duty += Led2_inc;if(Led2_duty>=100||Led2_duty<0) Led2_inc = -Led2_inc;
		Led3_duty += Led3_inc;if(Led3_duty>=100||Led3_duty<0) Led3_inc = -Led3_inc;
	}
}

void SOS(led_desc_t led)
{
			for(int i=0;i<3;i++)
			{
				GPIO_WriteBit(led->PORT,led->GPIO_Pin,Bit_RESET);
				//GPIO_ResetBits(led->PORT,led->GPIO_Pin);
				vTaskDelay(pdMS_TO_TICKS(500));
				GPIO_WriteBit(led->PORT,led->GPIO_Pin,Bit_SET);
				//GPIO_SetBits(led->PORT,led->GPIO_Pin);
				vTaskDelay(pdMS_TO_TICKS(500));
			}
			for(int i=0;i<3;i++)
			{
				GPIO_WriteBit(led->PORT,led->GPIO_Pin,Bit_RESET);
				//GPIO_ResetBits(led->PORT,led->GPIO_Pin);
				vTaskDelay(pdMS_TO_TICKS(200));
				GPIO_WriteBit(led->PORT,led->GPIO_Pin,Bit_SET);
				//GPIO_SetBits(led->PORT,led->GPIO_Pin);
				vTaskDelay(pdMS_TO_TICKS(200));
			}	
			vTaskDelay(pdMS_TO_TICKS(2000));
}
void LED_ALL_OFF(void)
{
	LED_OFF(led1);
	LED_OFF(led2);
	LED_OFF(led3);
}

void LED_Time_Tragger(void)
{
	SysTick->LOAD = SystemCoreClock/1000;
	SysTick->VAL = 0;
	SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_TICKINT_Msk;
	SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;

	NVIC_SetPriority(SysTick_IRQn,5);
}

//void SysTick_Handler(void)
//{
//	static bool Led_Status = false;
//	static int count=0;
//	
//	if(++count >= 500)
//	{
//		count = 0;
//		Led_Status = !Led_Status;
//		LED_Set(led1,Led_Status);
//	}
//}


