#include "stdio.h"
#include "esp32.h"
#include "app.h"
#include "wifi.h"
#include "FreeRTOS.h"
#include "task.h"
#include "page.h"

void WiFi_Init(void)
{

		if(!Esp32_Init())
		{
			printf("[AT] Init Failed\r\n");
			goto err;
		}
		printf("[AT] inited\r\n");
		if(!Esp_Wifi_Init())
		{
			printf("[WIFI] Init Failed\r\n");
			goto err;
		}
		printf("[WiFi] inited\r\n");
		if(!Esp32_Sntp_Init())
		{
			printf("[SNTP] Init Failed\r\n");
			goto err;
		}
		printf("[SNTP] inited\r\n");
		return;
err:
		Error_Page_Display("ESP32 ERR");
		while(1)
		{
			;
		}
}

void WiFi_Wait_Connect(void)
{
		Esp32_Connect_Wifi(WIFI_SSID,WIFI_MIMA,NULL);
		for(uint8_t i=0;i<100;i++)
		{
			esp_wifi_info_t wifi_info = {0};
			vTaskDelay(pdMS_TO_TICKS(100));
			if(Esp32_Get_Wifi_Info(&wifi_info) && wifi_info.connected)
			{
				printf("[WIFI] Connected\r\n");
				printf("SSID:%s,BSSID:%s,RSSI:%d,CHANNEL:%d\n",wifi_info.ssid,wifi_info.bssid,wifi_info.channel,wifi_info.channel);
				return;
			}			
		}
		printf("[WIFI] Connect Timeout\r\n");
		Error_Page_Display("Wireless Connect Failed!!!");
		while(1)
		{
			;
		}			
}
