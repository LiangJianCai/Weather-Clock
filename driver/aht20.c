#include "i2c.h"
#include "stm32f4xx.h"
#include <stdbool.h>
#include "FreeRTOS.h"
#include "task.h"
#include <string.h> 
#include <stdio.h> 
#include "time_delay.h"


static bool AHT20_is_busy(void);	
static bool AHT20_is_ready(void);
bool AHT20_Write(uint8_t data[],uint32_t length);

#define I2C_CHECK_EVENT(EVENT,TIMEOUT)\
	do\
	{  \
		uint32_t timeout=TIMEOUT; \
		while(!I2C_CheckEvent(I2C2,EVENT) && timeout>0)\
		{\
			TIME_Delay_US(10);\
			timeout-=10; \
		}\
		if(timeout<=0) return false;\
	}while(0)

bool AHT20_Init(void)
{
		vTaskDelay(pdMS_TO_TICKS(40));	
		if (AHT20_is_ready())
        return true;
		if(!AHT20_Write((uint8_t[]){0xBE,0x08,0x00},3))
		{
			return false;
		}
		for(uint32_t t=0;t<20;t++)
		{
			vTaskDelay(pdMS_TO_TICKS(5));
			if(AHT20_is_ready())
			{
				return true;
			}
		}
		return false;
}
	
bool AHT20_Write(uint8_t data[],uint32_t length)
{
	I2C_AcknowledgeConfig(I2C2,ENABLE);
	I2C_GenerateSTART(I2C2,ENABLE);
	I2C_CHECK_EVENT(I2C_EVENT_MASTER_MODE_SELECT,1000);
	I2C_Send7bitAddress(I2C2,0x70,I2C_Direction_Transmitter);
	I2C_CHECK_EVENT(I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED,1000);
	for(uint32_t i = 0;i<length;i++)
	{
		I2C_SendData(I2C2,data[i]);
		I2C_CHECK_EVENT(I2C_EVENT_MASTER_BYTE_TRANSMITTING,1000);
	}
	I2C_GenerateSTOP(I2C2,ENABLE);
	return true;
}
bool AHT20_Read(uint8_t data[],uint32_t length)
{
	I2C_AcknowledgeConfig(I2C2,ENABLE);
	I2C_GenerateSTART(I2C2,ENABLE);
	I2C_CHECK_EVENT(I2C_EVENT_MASTER_MODE_SELECT,1000);
	I2C_Send7bitAddress(I2C2,0x70,I2C_Direction_Receiver);
	I2C_CHECK_EVENT(I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED,1000);
	for(uint32_t i =0;i<length;i++)
	{
		if(i==length-1)
		{
			I2C_AcknowledgeConfig(I2C2,DISABLE);
		}
		I2C_CHECK_EVENT(I2C_EVENT_MASTER_BYTE_RECEIVED,1000);
	 	data[i] = I2C_ReceiveData(I2C2);
	}
	I2C_AcknowledgeConfig(I2C2,ENABLE);
	I2C_GenerateSTOP(I2C2,ENABLE);
	return true;
}

static bool AHT20_Read_Status(uint8_t *status)
{
	uint8_t cmd=0x71;
	if(!AHT20_Write(&cmd,1))
		return false;
	vTaskDelay(pdMS_TO_TICKS(1));
	if(!AHT20_Read(status,1))
		return false;
	return true;
}
static bool AHT20_is_busy(void)
{
	uint8_t status;
	if(!AHT20_Read_Status(&status))
		return false;
	return (status & 0x80) != 0;
}
static bool AHT20_is_ready(void)
{
	uint8_t status;
	if(!AHT20_Read_Status(&status))
		return false;
	return (status & 0x08) != 0;
}

bool AHT20_Start_Measurement(void)
{
	return AHT20_Write((uint8_t[]){0xAC,0x33,0x00},3);
}
bool AHT20_Wait_Measurement(void)
{
	for(uint32_t t=0;t<20;t++)
	{
		vTaskDelay(pdMS_TO_TICKS(10));
		if(!AHT20_is_busy())
		{
			return true;
		}
	}
	return false;
}
bool AHT20_Read_Measurement(float *temp,float *hmi)
{
	uint8_t data[6];
	if(!AHT20_Read(data,6))
		return false;
	uint32_t raw_hmi = (uint32_t)data[1]<<12|
										 (uint32_t)data[2]<<4|
								 		 (uint32_t)(data[3]&0xF0)>>4;
	uint32_t raw_temp = (uint32_t)((data[3]&0x0F)<<16)|
											(uint32_t)data[4]<<8|
											(uint32_t)data[5];
	*hmi = (float)raw_hmi *100.0f/(float)0x100000;
	*temp = (float)raw_temp *200.0f/(float)0x100000-50.0f;
	
	return true;
}
