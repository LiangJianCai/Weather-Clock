#ifndef __ESP32_H__
#define __ESP32_H__

#include "stdbool.h"
#include "stdint.h"

typedef struct
{
	char ssid[64];
	char bssid[18];
	int channel;
	int rssi;
	bool connected;
} esp_wifi_info_t;

typedef struct
{
    uint16_t year;
    uint8_t month;
    uint8_t day;
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
    uint8_t weekday;
} esp_date_time_t;

bool Esp32_Init(void);
bool Esp32_Write_Command(const char *command,uint32_t timeout);
const char *Esp32_Get_Response(void);
bool Esp_Wifi_Init(void);
bool Esp32_Connect_Wifi(const char *ssid, const char *pwd, const char *mac);
bool Esp32_Get_Wifi_Info(esp_wifi_info_t *info);
bool Wifi_Is_Connected(void);
bool Esp32_Sntp_Init(void);
bool Esp32_Sntp_Get_Time(esp_date_time_t *date);
const char *Esp32_Http_Get(const char *url);

#endif
