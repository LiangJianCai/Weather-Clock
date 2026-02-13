#include "board.h"
#include "string.h"
#include "stm32f4xx.h"
#include <stdio.h>
#include <stdint.h>
#include "FreeRTOS.h"
#include "semphr.h"


volatile uint8_t rxdata = 0;
usart_func_t receive_func;

static SemaphoreHandle_t write_sync_semphore;

static void terminal_io_init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_StructInit(&GPIO_InitStructure);
	
	
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource9, GPIO_AF_USART1);
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource10,GPIO_AF_USART1);
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_10;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructure);	
}

static void terminal_usart_init(void)
{
	USART_InitTypeDef USART_InitStructure;
	USART_StructInit(&USART_InitStructure);
	
	USART_InitStructure.USART_BaudRate = 115200u;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_Parity = USART_Parity_No;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	USART_Init(USART1,&USART_InitStructure);

	USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
	USART_DMACmd(USART1, USART_DMAReq_Tx, ENABLE);
	USART_Cmd(USART1,ENABLE);
	
}

static void terminal_dma_init(void)
{
	DMA_InitTypeDef DMA_InitStructure;
	DMA_StructInit(&DMA_InitStructure);
	DMA_InitStructure.DMA_Channel = DMA_Channel_4;
	DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&SPI2->DR;
	DMA_InitStructure.DMA_DIR = DMA_DIR_MemoryToPeripheral;
	DMA_InitStructure.DMA_PeripheralInc =DMA_PeripheralInc_Disable;
	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
	DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
	DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
	DMA_InitStructure.DMA_Mode = DMA_Mode_Normal;
	DMA_InitStructure.DMA_Priority = DMA_Priority_Low;
	DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Enable;
	DMA_InitStructure.DMA_FIFOThreshold = DMA_FIFOThreshold_Full;
	DMA_InitStructure.DMA_MemoryBurst = DMA_MemoryBurst_INC8;
	DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;
	DMA_ITConfig(DMA2_Stream7,DMA_IT_TC,ENABLE);
	DMA_Init(DMA2_Stream7,&DMA_InitStructure);
	DMA_Cmd(DMA2_Stream7,ENABLE);
}

static void terminal_int_init(void)
{
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 5;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
	NVIC_SetPriority(USART1_IRQn,5);
	
	NVIC_InitStructure.NVIC_IRQChannel = DMA2_Stream7_IRQn;
	NVIC_Init(&NVIC_InitStructure);
	NVIC_SetPriority(DMA2_Stream7_IRQn,5);
}

void Terminal_Init(void)
{
	write_sync_semphore = xSemaphoreCreateBinary();
	terminal_usart_init();
	terminal_dma_init();
	terminal_int_init();
	terminal_io_init();	
}
void Terminal_Write(const char str[])
{
	uint32_t len = strlen(str);
	do
	{
		uint32_t chunk_size = len < 65535 ? len : 65535;
		
		//DMA_InitStructure.DMA_Memory0BaseAddr = (uint32_t)data;
		DMA1_Stream4->M0AR = (uint32_t)str;

		//DMA_InitStructure.DMA_BufferSize =chunk_size;
		DMA1_Stream4->NDTR = chunk_size;


		xSemaphoreTake(write_sync_semphore, portMAX_DELAY);
		
		str += chunk_size;
		len -= chunk_size;

	}while(len > 0);

    while (USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);
	USART_ClearFlag(USART1,USART_FLAG_TC);

}
int fputc(int c,FILE *stream)
{
	 (void)stream;
	 while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET){;};
	 USART_SendData(USART1, (uint16_t)c);
	 return c;
}

void Terminal_Receive_CallBack_Register(usart_func_t usart_func)
{	
	receive_func = usart_func;
}

void USART1_IRQHandler(void)
{
    if (USART_GetITStatus(USART1, USART_IT_RXNE) == SET)
    {
        if(receive_func != NULL)
				{
					uint8_t data = USART_ReceiveData(USART1);
					receive_func(data);
				}
        USART_ClearITPendingBit(USART1, USART_IT_RXNE);
    }
}

void DMA2_Stream7_IRQnHandler(void)
{
	if(DMA_GetITStatus(DMA2_Stream7,DMA_IT_TCIF7) == SET)
	{
		BaseType_t pxHigherPriorityTaskWorken;
		
		xSemaphoreGiveFromISR(write_sync_semphore, &pxHigherPriorityTaskWorken);
		
		DMA_ClearITPendingBit(DMA2_Stream7,DMA_IT_TCIF7);
	}
}
