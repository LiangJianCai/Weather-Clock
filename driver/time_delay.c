#include "stm32f4xx.h"
#include "time_delay.h"

static time_periodic_callback_t periodic_callback;

uint64_t time_tick_count;


void TIME_Delay_Init(void)
{
	RCC_ClocksTypeDef RCC_ClocksStruct;
	RCC_GetClocksFreq(&RCC_ClocksStruct);
	uint32_t apb1_time_freq_mhz = RCC_ClocksStruct.PCLK1_Frequency / 1000 /1000 * 2;
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
	TIM_TimeBaseStructInit(&TIM_TimeBaseStructure);
	TIM_TimeBaseStructure.TIM_Prescaler = apb1_time_freq_mhz - 1;
	TIM_TimeBaseStructure.TIM_Period = 999;
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInit(TIM6,&TIM_TimeBaseStructure);
	
	TIM_ITConfig(TIM6,TIM_IT_Update,ENABLE);
	
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = TIM6_DAC_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 10;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
	TIM_Cmd(TIM6,ENABLE);
}
uint64_t TIME_Get_Now(void)
{
	 uint64_t now,last_count;
	do
	{
		last_count = time_tick_count;
		now = time_tick_count+TIM_GetCounter(TIM6);
	}while(last_count!=time_tick_count);
	return now;
}

uint64_t TIME_Get_US(void)
{
	 return TIME_Get_Now();
}

uint64_t TIME_Get_MS(void)
{
	 return TIME_Get_Now()/1000;
}
void TIME_Delay_US(uint32_t us)
{
	uint64_t now = TIME_Get_Now();
	while(TIME_Get_Now()-now < (uint64_t)us);
}

void TIME_Delay_MS(uint32_t ms)
{
	uint64_t now = TIME_Get_Now();
	while(TIME_Get_Now()-now < (uint64_t)ms*1000);
}

void TIME_Register_Periodic_Callback(time_periodic_callback_t callback)
{
	periodic_callback = callback;
}

void TIM6_DAC_IRQHandler(void)
{
	if(TIM_GetITStatus(TIM6,TIM_IT_Update) != RESET)
	{
		TIM_ClearITPendingBit(TIM6,TIM_IT_Update);
		time_tick_count += 1000;
		if(periodic_callback)
			periodic_callback();
	}
}
