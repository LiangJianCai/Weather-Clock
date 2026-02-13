#include "stm32f4xx.h"
#include "led_desc.h"
#include "key_desc.h"
#include "led.h"
#include "stddef.h"
#include "st7789.h"
#include "terminal.h"
#include <stdio.h>
#include "esp32.h"
#include "aht20.h"
#include "i2c.h"
#include "rtc.h"
#include "FreeRTOS.h"
#include "task.h"
#include "time_delay.h"

//#LED1 PE9
//#LED2 PB1
//#LED3 PB0
static struct Led_Desc led1_desc={GPIOE,GPIO_Pin_9,Bit_RESET,Bit_SET};
static struct Led_Desc led2_desc={GPIOB,GPIO_Pin_1,Bit_RESET,Bit_SET};
static struct Led_Desc led3_desc={GPIOB,GPIO_Pin_0,Bit_RESET,Bit_SET};

led_desc_t led1=&led1_desc;
led_desc_t led2=&led2_desc;
led_desc_t led3=&led3_desc;

#define KEY_DEFINE(KEYn,PORT,PIN,IRQn)\
static struct Key_Desc key##KEYn##_desc= \
{ \
	.Port = GPIO##PORT, \
	.Pin = GPIO_Pin_##PIN, \
	.EXTI_PORT_SOURCE = EXTI_PortSourceGPIO##PORT, \
	.EXTI_PIN_SOURCE = EXTI_PinSource##PIN, \
	.EXTI_Line = EXTI_Line##PIN, \
	.EXTI_IRQ = IRQn, \
}; \
key_desc_t key##KEYn = &key##KEYn##_desc

KEY_DEFINE(1,A,0,EXTI0_IRQn);
KEY_DEFINE(2,C,4,EXTI4_IRQn);
KEY_DEFINE(3,C,5,EXTI9_5_IRQn);
		


void Board_LowLevel_Init(void)
{
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI2, ENABLE);	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM6, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM6,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C1, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C2, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR, ENABLE);
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA1,ENABLE);
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2,ENABLE);
	
	PWR_BackupAccessCmd(ENABLE);
	RCC_LSEConfig(RCC_LSE_ON);
	while(RCC_GetFlagStatus(RCC_FLAG_LSERDY) == RESET);
	RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE);
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
	
}

void Board_Init(void)
{
	TIME_Delay_Init();
	Terminal_Init();
	printf("[SYS]:Build Time:%s,%s\n",__DATE__,__TIME__);
	Rtc_Init();
	st7789_init();
	IIC_Init();	
	AHT20_Init();
	
}

void EXTI0_IRQHandler(void)
{
	if(key1->func != NULL)
	{
		key1->func();
	}
	EXTI_ClearITPendingBit(EXTI_Line0);

}
void EXTI4_IRQHandler(void)
{
	if(key2->func != NULL)
	{
		key2->func();
	}
	EXTI_ClearITPendingBit(EXTI_Line4);

}

void EXTI9_5_IRQHandler(void)
{
	if(key3->func != NULL)
	{
		key3->func();
	}
	EXTI_ClearITPendingBit(EXTI_Line5);
}

void vAssertCalled(const char *file,int line)
{
	portDISABLE_INTERRUPTS();
	printf("Assert Called:%s(%d)\n",file,line);
}

void vApplicationStackOverflowHook(TaskHandle_t xTask,char *pcTaskName)
{
	printf("Stack Overflowed:%s\n",pcTaskName);
	configASSERT(0);
}

void vApplicationMallocFailedHook(void)
{
	printf("Malloc Failed\n");
	configASSERT(0);
}
