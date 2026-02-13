#include "board.h"
#include "string.h"
#include "stm32f4xx.h"
#include <stdio.h>
#include <stdint.h>
#include "terminal.h"
#include "string.h"
#include "stdbool.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "esp32.h"



typedef enum
{
    AT_ACK_NONE,
    AT_ACK_OK,
    AT_ACK_ERROR,
    AT_ACK_BUSY,
    AT_ACK_READY,
} at_ack_t;

//https://api.seniverse.com/v3/weather/now.json?key=SifApENMp3cJmtrf6&location=Tianjin&language=en&unit=c
#define ESP_AT_DEBUG    1

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

static SemaphoreHandle_t at_ack_semphore;
static uint32_t rxlen = 0;
static char rxbuf[1024];
static char *rxline;
static at_ack_t _rxack;

static bool Esp32_Wait_Ready(uint32_t timeout);
bool Esp32_Write_Command(const char *command,uint32_t timeout);



typedef struct
{
	at_ack_t ack;
	const char *string; 
}at_ack_match_t;

static at_ack_match_t at_ack_matches[]=
{
    {AT_ACK_OK, "OK\r\n"},
    {AT_ACK_ERROR, "ERROR\r\n"},
    {AT_ACK_BUSY, "busy p¡­\r\n"},
    {AT_ACK_READY, "ready\r\n"},	 
};

static void Esp32_IO_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_StructInit(&GPIO_InitStructure);
	
	
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource2, GPIO_AF_USART2);
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource3, GPIO_AF_USART2);
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2 | GPIO_Pin_3;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
	GPIO_InitStructure.GPIO_Speed = GPIO_High_Speed;
	GPIO_Init(GPIOA,&GPIO_InitStructure);	
}

static void Esp32_USART_Init(void)
{
	
	
	USART_InitTypeDef USART_InitStructure;
	USART_StructInit(&USART_InitStructure);
	
	USART_InitStructure.USART_BaudRate = 115200u;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	USART_InitStructure.USART_StopBits = USART_StopBits_1;
	USART_InitStructure.USART_Parity = USART_Parity_No;
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	USART_Init(USART2,&USART_InitStructure);
	USART_DMACmd(USART2,USART_DMAReq_Tx,ENABLE);
	USART_ITConfig(USART2,USART_IT_RXNE,ENABLE);
	USART_Cmd(USART2,ENABLE);
}

static void Esp32_DMA_Init(void)
{
	DMA_InitTypeDef DMA_InitStructure;
	DMA_StructInit(&DMA_InitStructure);
	DMA_InitStructure.DMA_Channel = DMA_Channel_4;
	DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&USART2->DR;
	DMA_InitStructure.DMA_DIR = DMA_DIR_MemoryToPeripheral;
	DMA_InitStructure.DMA_PeripheralInc =DMA_PeripheralInc_Disable;
	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
	DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
	DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
	DMA_InitStructure.DMA_Mode = DMA_Mode_Normal;
	DMA_InitStructure.DMA_Priority = DMA_Priority_Medium;
	DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Enable;
	DMA_InitStructure.DMA_FIFOThreshold = DMA_FIFOThreshold_Full;
	DMA_InitStructure.DMA_MemoryBurst = DMA_MemoryBurst_INC8;
	DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;
	DMA_Init(DMA1_Stream6,&DMA_InitStructure);
}

static void Esp32_Int_Init(void)
{
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 5;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
	NVIC_SetPriority(USART2_IRQn,5);
}

static void Esp32_Lowlevel_Init(void)
{
	Esp32_USART_Init();
	Esp32_DMA_Init();
	Esp32_Int_Init();
	Esp32_IO_Init();
}

static bool Esp32_Wait_Boot(uint32_t timeout)
{
    for (int t = 0; t < timeout; t += 100)
    {
        if (Esp32_Write_Command("AT\r\n", 100))
            return true;
    }
    
    return false;
}


bool Esp32_Init(void)
{
	at_ack_semphore = xSemaphoreCreateBinary();
	configASSERT(at_ack_semphore);
	
	 Esp32_Lowlevel_Init();
	
   if (!Esp32_Wait_Boot(3000))
       return false;
   if (!Esp32_Write_Command("AT+RESTORE\r\n", 2000))
       return false;
   if (!Esp32_Wait_Ready(5000))
       return false;
	 return true;
}


static void Esp32_USART_Write(const char *data)
{
    while(DMA_GetCmdStatus(DMA1_Stream6) != DISABLE);
	
	uint32_t len = strlen(data);
	
	DMA1_Stream6->M0AR = (uint32_t)data;
	DMA1_Stream6->NDTR = len;
	
	DMA_ClearFlag(DMA1_Stream6,DMA_FLAG_TCIF6);
	
	DMA_Cmd(DMA1_Stream6, ENABLE);
}

static at_ack_t Match_Internal_Ack(const char *str)
{
    for (uint32_t i = 0; i < ARRAY_SIZE(at_ack_matches); i++)
    {
        if (strcmp(str, at_ack_matches[i].string) == 0)
            return at_ack_matches[i].ack;
    }
    
    return AT_ACK_NONE;
}

static at_ack_t Esp32_USART_Wait_Receive(uint32_t timeout)
{
    rxlen = 0;
	rxline = rxbuf;
	
	bool acked = xSemaphoreTake(at_ack_semphore,pdMS_TO_TICKS(timeout)) == pdPASS;
	printf("[ACKED] :%d,[RXACK]:%d",acked,_rxack);
	return acked ? _rxack : AT_ACK_NONE;
}

static bool Esp32_Wait_Ready(uint32_t timeout)
{
	rxlen = 0; 
    memset(rxbuf, 0, sizeof(rxbuf));
	
	at_ack_t ack_ready=Esp32_USART_Wait_Receive(timeout) ;
	printf("[Esp32_Wait_Ready] :%d\r\n",ack_ready);
    //return Esp32_USART_Wait_Receive(timeout) == AT_ACK_READY;
	return ack_ready == AT_ACK_READY;
}

static bool Esp32_Write_Command(const char *command,uint32_t timeout)
{
#if ESP_AT_DEBUG
    printf("[DEBUG] Send: %s\n", command);
#endif

    Esp32_USART_Write(command);
    at_ack_t ack = Esp32_USART_Wait_Receive(timeout);

#if ESP_AT_DEBUG
    printf("[DEBUG] Response:\n%s\n", rxbuf);
#endif

    return ack == AT_ACK_OK;
}

static const char *Esp32_Get_Response(void)
{
    return rxbuf;
}

bool Esp_Wifi_Init(void)
{
    return Esp32_Write_Command("AT+CWMODE=1\r\n", 2000);
}

bool Esp32_Connect_Wifi(const char *ssid, const char *pwd, const char *mac)
{
    if (ssid == NULL || pwd == NULL)
        return false;
    
    char *cmd =  rxbuf;
    int len = snprintf(cmd, sizeof(rxbuf), "AT+CWJAP=\"%s\",\"%s\"\r\n", ssid, pwd);
    if (mac)
        snprintf(cmd + len, sizeof(rxbuf) - len, ",\"%s\"", mac);
    
    return Esp32_Write_Command(cmd, 5000);
}

static bool parse_cwstate_response(const char *response, esp_wifi_info_t *info)
{
//    AT+CWSTATE?
//    +CWSTATE:2,"Xiaomi Mi MIX 3_5577"

//    OK
	response = strstr(response, "+CWSTATE:");
	if (response == NULL)
		return false;
	
	int wifi_state;
	if (sscanf(response, "+CWSTATE:%d,\"%63[^\"]", &wifi_state, info->ssid) != 2)
		return false;
	
	info->connected = (wifi_state == 2);
	
	return true;
}

static bool parse_cwjap_response(const char *response, esp_wifi_info_t *info)
{
//    AT+CWJAP?
//    +CWJAP:"Xiaomi Mi MIX 3_5577","da:b5:3a:e3:2f:60",9,-48,0,1,3,0,1

//    OK
	response = strstr(response, "+CWJAP:");
	if (response == NULL)
		return false;
	
	if (sscanf(response, "+CWJAP:\"%63[^\"]\",\"%17[^\"]\",%d,%d", info->ssid, info->bssid, &info->channel, &info->rssi) != 4)
		return false;
	
	return true;
}

bool Esp32_Get_Wifi_Info(esp_wifi_info_t *info)
{
    if (!Esp32_Write_Command("AT+CWSTATE?\r\n", 2000))
        return false;
    
    if (!parse_cwstate_response(Esp32_Get_Response(), info))
        return false;
	if(info->connected == true)
	{
		if (!Esp32_Write_Command("AT+CWJAP?\r\n", 2000))
			return false;
    
		if (!parse_cwjap_response(Esp32_Get_Response(), info))
			return false;		
	}
    
   
    
    return true;
}

bool Wifi_Is_Connected(void)
{
    esp_wifi_info_t info;
    if (Esp32_Get_Wifi_Info(&info))
    {
        return info.connected;
    }
    return false;
}

bool Esp32_Sntp_Init(void)
{
    if (!Esp32_Write_Command("AT+CIPSNTPCFG=1,8\r\n", 2000))
        return false;
    
    return true;
}

static uint8_t month_str_to_num(const char *month_str)
{
	const char *months[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", 
		"Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
	for (uint8_t i = 0; i < 12; i++)
	{
		if (strcmp(month_str, months[i]) == 0)
		{
			return i + 1;
		}
	}
	return 0;
}


static uint8_t weekday_str_to_num(const char *weekday_str)
{
	const char *weekdays[] = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
	for (uint8_t i = 0; i < 7; i++) {
		if (strcmp(weekday_str, weekdays[i]) == 0)
		{
			return i + 1;
		}
	}
	return 0;
}

static bool parse_cipsntptime_response(const char *response, esp_date_time_t *date)
{
//	AT+CIPSNTPTIME?
//	+CIPSNTPTIME:Sun Jul 27 14:07:19 2025
//	OK
	char weekday_str[8];
	char month_str[4];
	response = strstr(response, "+CIPSNTPTIME:");
	if (sscanf(response, "+CIPSNTPTIME:%3s %3s %hhu %hhu:%hhu:%hhu %hu", 
			   weekday_str, month_str, 
			   &date->day, &date->hour, &date->minute, &date->second, &date->year) != 7)
		return false;
	
	date->weekday = weekday_str_to_num(weekday_str);
	date->month = month_str_to_num(month_str);
	
	return true;
}

bool Esp32_Sntp_Get_Time(esp_date_time_t *date)
{
    if (!Esp32_Write_Command("AT+CIPSNTPTIME?\r\n", 2000))
        return false;
    
    if (!parse_cipsntptime_response(Esp32_Get_Response(), date))
        return false;
    
    return true;
}


const char *Esp32_Http_Get(const char *url)
{
//    AT+HTTPCLIENT=2,1,"https://api.seniverse.com/v3/weather/now.json?key=SfRic8Wmp-Qh3OeFk&location=WTEMH46Z5N09&language=en&unit=c",,,2
//    +HTTPCLIENT:261,{"results":[{"location":{"id":"WTEMH46Z5N09","name":"Hefei","country":"CN","path":"Hefei,Hefei,Anhui,China","timezone":"Asia/Shanghai","timezone_offset":"+08:00"},"now":{"text":"Cloudy","code":"4","temperature":"32"},"last_update":"2025-07-26T16:30:00+08:00"}]}

//    OK
    char *txbuf = rxbuf;
    snprintf(txbuf, sizeof(rxbuf), "AT+HTTPCLIENT=2,1,\"%s\",,,2\r\n", url);
    bool ret = Esp32_Write_Command(txbuf, 5000);
    return ret ? Esp32_Get_Response() : NULL;
}


void USART2_IRQHandler(void)
{	
    if (USART_GetITStatus(USART2, USART_IT_RXNE) == SET)
    {
		if(rxlen < sizeof(rxbuf) - 1)
		{
			rxbuf[rxlen++] = USART_ReceiveData(USART2);

			if (rxbuf[rxlen - 1] == '\n')
			{
				rxbuf[rxlen] = '\0';
				at_ack_t ack = Match_Internal_Ack(rxline);
				if (ack != AT_ACK_NONE)
				{
					_rxack = ack;
					BaseType_t pxHigherPriorityTaskWorken;
					xSemaphoreGiveFromISR(at_ack_semphore, &pxHigherPriorityTaskWorken);
					portYIELD_FROM_ISR(pxHigherPriorityTaskWorken);
				}
				rxline = rxbuf + rxlen;

			}
		}
		USART_ClearITPendingBit(USART2, USART_IT_RXNE);
	}	

}


