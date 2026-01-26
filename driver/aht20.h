#ifndef __AHT20_H__
#define __AHT20_H__

#include "stm32f4xx.h"
#include <stdbool.h>

bool AHT20_Init(void);
bool AHT20_Write(uint8_t data[],uint32_t length);
bool AHT20_Read(uint8_t data[],uint32_t length);
bool AHT20_Read_Status(uint8_t *status);
bool AHT20_is_busy(void);
bool AHT20_is_ready(void);
bool AHT20_Start_Measurement(void);
bool AHT20_Wait_Measurement(void);
bool AHT20_Read_Measurement(float *temp,float *hmi);

#endif
