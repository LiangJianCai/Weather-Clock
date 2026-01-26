#include "stm32f4xx.h"
#include "cpu_delay.h"

static cpu_periodic_callback_t periodic_callback;




#define TICK_PRE_MS 	SystemCoreClock/1000
#define TICK_PRE_US		SystemCoreClock/1000/1000

uint64_t cpu_tick_count;

void CPU_Tick_Init(void)
{
		SysTick->LOAD = TICK_PRE_MS;
		SysTick->VAL = 0;
		SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_TICKINT_Msk | SysTick_CTRL_ENABLE_Msk;
}
uint64_t CPU_Get_Now(void)
{
	 uint64_t now,last_count;
	do
	{
		last_count = cpu_tick_count;
		now = cpu_tick_count+SysTick->LOAD-SysTick->VAL;
	}while(last_count!=cpu_tick_count);
	return now;
}

uint64_t CPU_Get_US(void)
{
	 return CPU_Get_Now()/TICK_PRE_US;
}

uint64_t CPU_Get_MS(void)
{
	 return CPU_Get_Now()/TICK_PRE_MS;
}
void CPU_Delay_US(uint32_t us)
{
	uint64_t now = CPU_Get_Now();
	while(CPU_Get_Now()-now < us*CPU_Get_US());
}

void CPU_Delay_MS(uint32_t ms)
{
	uint64_t now = CPU_Get_Now();
	while(CPU_Get_Now()-now < ms*CPU_Get_MS());
}

void CPU_Register_Periodic_Callback(cpu_periodic_callback_t callback)
{
	periodic_callback = callback;
}

void SysTick_Handler(void)
{
	 cpu_tick_count+=TICK_PRE_MS;
	if(periodic_callback)	//ÅÐ¿Õ¼ì²ì£¬±ÜÃâµ÷ÓÃ¿ÕÖ¸Õë
		periodic_callback();
}
