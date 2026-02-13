#ifndef __TIME_DELAY__
#define __TIME_DELAY__

#include <stdint.h>

typedef void (*time_periodic_callback_t)(void);

void TIME_Delay_Init(void);
uint64_t TIME_Get_Now(void);
uint64_t TIME_Get_US(void);
uint64_t TIME_Get_MS(void);
void TIME_Delay_US(uint32_t us);
void TIME_Delay_MS(uint32_t ms);
void TIME_Register_Periodic_Callback(time_periodic_callback_t callback);

#endif
