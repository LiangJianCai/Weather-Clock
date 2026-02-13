#ifndef __BL24C512_H__
#define __BL24C512_H__

#include "i2c.h"
#include "stm32f4xx.h"
#include <stdbool.h>
#include "time_delay.h"

bool BL24C512_Page_Write(uint16_t address,uint8_t data[],uint32_t length);
bool BL24C512_Page_Read(uint16_t address,uint8_t data[],uint32_t length);
bool BL24C512_Random_Write(uint16_t address,uint8_t data[],uint32_t length);
bool BL24C512_Random_Read(uint16_t address,uint8_t data[],uint32_t length);
void BL24C512_Init(void);

#endif
