#include "i2c.h"
#include "stm32f4xx.h"
#include <stdbool.h>
#include "FreeRTOS.h"
#include "task.h"
#include <string.h> 
#include <stdio.h> 

#define BL24C512_PAGE_SIZE 128
#define EEPROM_SN_OFFSET 0
#define EEPROM_BOOT_COUNT 30

#define I2C_CHECK_EVENT(EVENT,TIMEOUT)\
	do\
	{  \
		uint32_t timeout=TIMEOUT; \
		while(!I2C_CheckEvent(I2C1,EVENT) && timeout>0)\
		{\
			vTaskDelay(pdMS_TO_TICKS(1));\
			timeout-=1000; \
		}\
		if(timeout<=0) return false;\
	}while(0)

bool BL24C512_Page_Write(uint16_t address,uint8_t data[],uint32_t length)
{
	I2C_AcknowledgeConfig(I2C1,ENABLE);
	I2C_GenerateSTART(I2C1,ENABLE);
	I2C_CHECK_EVENT(I2C_EVENT_MASTER_MODE_SELECT,1000);
	I2C_Send7bitAddress(I2C1,0xA0,I2C_Direction_Transmitter);
	I2C_CHECK_EVENT(I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED,1000);
	I2C_SendData(I2C1,address >> 8 & 0xff );
	I2C_CHECK_EVENT(I2C_EVENT_MASTER_BYTE_TRANSMITTING,1000);
	I2C_SendData(I2C1,address & 0xff);
	I2C_CHECK_EVENT(I2C_EVENT_MASTER_BYTE_TRANSMITTING,1000);
	for(uint32_t i = 0;i<length;i++)
	{
		I2C_SendData(I2C1,data[i]);
		I2C_CHECK_EVENT(I2C_EVENT_MASTER_BYTE_TRANSMITTING,1000);
	}
	I2C_GenerateSTOP(I2C1,ENABLE);
	return true;
}
bool BL24C512_Page_Read(uint16_t address,uint8_t data[],uint32_t length)
{
	I2C_AcknowledgeConfig(I2C1, ENABLE);
	  I2C_GenerateSTART(I2C1, ENABLE);
	  I2C_CHECK_EVENT(I2C_EVENT_MASTER_MODE_SELECT, 1000);
	  I2C_Send7bitAddress(I2C1, 0xA0, I2C_Direction_Transmitter);
	  I2C_CHECK_EVENT(I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED, 1000);
	  I2C_SendData(I2C1, (address >> 8) & 0xff);
	  I2C_CHECK_EVENT(I2C_EVENT_MASTER_BYTE_TRANSMITTING, 1000);
	  I2C_SendData(I2C1, address & 0xff);
	  I2C_CHECK_EVENT(I2C_EVENT_MASTER_BYTE_TRANSMITTING, 1000);
	
	I2C_AcknowledgeConfig(I2C1,ENABLE);
	I2C_GenerateSTART(I2C1,ENABLE);
	I2C_CHECK_EVENT(I2C_EVENT_MASTER_MODE_SELECT,1000);
	I2C_Send7bitAddress(I2C1,0xA0,I2C_Direction_Receiver);
	I2C_CHECK_EVENT(I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED,1000);
	for(uint32_t i =0;i<length;i++)
	{
		if(i==length-1)

		{
			I2C_AcknowledgeConfig(I2C1,DISABLE);
		}
		I2C_CHECK_EVENT(I2C_EVENT_MASTER_BYTE_RECEIVED,1000);
	 	data[i] = I2C_ReceiveData(I2C1);
	}

	I2C_GenerateSTOP(I2C1,ENABLE);
	return true;
}

bool BL24C512_Random_Write(uint16_t address,uint8_t data[],uint32_t length)
{
	uint32_t available_size = BL24C512_PAGE_SIZE - (address % BL24C512_PAGE_SIZE);
	uint32_t write_size = length < available_size ? length : available_size;
	while(length > 0)
	{
		if(BL24C512_Page_Write(address,data,write_size)==false)
			return false;
		address += write_size;
		data += write_size;
		length -= write_size;
		write_size =length < BL24C512_PAGE_SIZE ? length : BL24C512_PAGE_SIZE;
		vTaskDelay(pdMS_TO_TICKS(5));
	}
	return true;
}

bool BL24C512_Random_Read(uint16_t address,uint8_t data[],uint32_t length)
{
	uint32_t available_size = BL24C512_PAGE_SIZE - (address % BL24C512_PAGE_SIZE);
	uint32_t read_size = length < available_size ? length : available_size;
	while(length > 0)
	{
		if(BL24C512_Page_Read(address,data,read_size)==false)
			return false;
		address += read_size;
		data += read_size;
		length -= read_size;
		read_size =length < BL24C512_PAGE_SIZE ? length : BL24C512_PAGE_SIZE;
	}
	return true;
}
void BL24C512_Init(void)
{
		const char default_sn[]="mhdev=2222222";
		char sn[17];
		if(BL24C512_Random_Read(EEPROM_SN_OFFSET,(uint8_t*) sn,17))
		{
			if(memcmp(default_sn,sn,6)==0)
			{
				printf("board sn:%s\r\n",sn);
			}
			else
			{
				if(!BL24C512_Random_Write(EEPROM_SN_OFFSET,(uint8_t*)default_sn,sizeof(default_sn)))
				{
					printf("[EEROR]:EEPROM Write default_sn Failed!!!\r\n");
				}
			}		
		}
		else
		{
			printf("[EEROR]:EEPROM Read sn Failed!!!\r\n");
		}
		
		union {uint32_t value;uint8_t data[4];}boot_count;
		if(BL24C512_Random_Read(EEPROM_BOOT_COUNT,boot_count.data,sizeof(boot_count)))
		{
			if(boot_count.value < 100ul * 10000ul)
			{
				boot_count.value++;
			}
			else
			{
				boot_count.value=0;
			}	
			printf("boot_count:%u\r\n",boot_count.value);
			if(!BL24C512_Random_Write(EEPROM_BOOT_COUNT,boot_count.data,sizeof(boot_count)))
				{
					printf("[EEROR]:EEPROM Write boot_count Failed!!!\r\n");
				}
		}
		else
		{
			printf("[EEROR]:EEPROM Read boot_count Failed!!!\r\n");
		}
}
