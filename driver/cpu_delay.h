#ifndef __CPU_DELAY__
#define __CPU_DELAY__

#include <stdint.h>

typedef void (*cpu_periodic_callback_t)(void);

void CPU_Tick_Init(void);
uint64_t CPU_Get_Now(void);
uint64_t CPU_Get_US(void);
uint64_t CPU_Get_MS(void);
void CPU_Delay_US(uint32_t us);
void CPU_Delay_MS(uint32_t ms);
void CPU_Register_Periodic_Callback(cpu_periodic_callback_t callback);

#endif
