#include "board.h"
#include <stdio.h>
#include <string.h>
#include "led.h"
#include "terminal.h"
#include "key.h"
#include "timer.h"
#include "i2c.h"
#include "bl24c512.h"
#include "aht20.h"
#include "spi.h"
#include "st7789.h"
#include "esp32.h"
#include "weather.h"
#include "welcom_page.h"
#include "app.h"
#include "image.h"
#include "page.h"
#include "cpu_delay.h"

#define MILLISECONDS(x)	(x)
#define SECONDS(x)	MILLISECONDS((x) * 1000)
#define MINUTES(x)	SECONDS((x) * 60)
#define HOURS(x)	MINUTES((x) * 60)
#define DAYS(x)	HOURS((x) * 24)

#define TIME_SYNC_INTERVAL	DAYS(1)
#define WIFI_UPDATE_INTERVAL	SECONDS(5)
#define TIME_UPDATE_INTERVAL	SECONDS(1)
#define INNER_UPDATE_INTERVAL	SECONDS(3)
#define OUTDOOR_UPDATE_INTERVAL	MINUTES(1)

static uint32_t time_sync_delay;
static uint32_t wifi_update_delay;
static uint32_t time_update_delay;
static uint32_t inner_update_delay;
static uint32_t outdoor_update_delay;


static void cpu_periodic_callback(void)
{
	if(time_sync_delay)
		time_sync_delay--;
	if(wifi_update_delay)
		wifi_update_delay--;
	if(time_update_delay)
		time_update_delay--;
	if(inner_update_delay)
		inner_update_delay--;	
	if(outdoor_update_delay)
		outdoor_update_delay--;
}

void Mloop_Init(void)
{
	CPU_Register_Periodic_Callback(cpu_periodic_callback);
}

static void time_sync(void)
{
	if(time_sync_delay > 0)
		return;
	time_sync_delay = TIME_SYNC_INTERVAL;
	esp_date_time_t esp_data = { 0 };
	if(!Esp32_Sntp_Get_Time(&esp_data))
	{
		printf("[SNTP] get time failed\n");
		time_sync_delay = SECONDS(5);
		return;
	}
	if(esp_data.year < 2000)
	{
		printf("[SNTP] invalid data formate\n");
		time_sync_delay = SECONDS(5);
		return;	
	}
	printf("[SNTP] %04u-%02u-%02u %02u:%02u:%02u (%s)\n",
					esp_data.year, esp_data.month, esp_data.day, esp_data.hour, esp_data.minute, esp_data.second,
					esp_data.weekday == 1 ? "Monday":
					esp_data.weekday == 2 ? "Tuesday":
					esp_data.weekday == 3 ? "Wednesday":
					esp_data.weekday == 4 ? "Thursday":
					esp_data.weekday == 5 ? "Friday":
					esp_data.weekday == 6 ? "Saturday":
					esp_data.weekday == 7 ? "Sunday" : "Unknown");
	rtc_date_time_t rtc_data_time = {0};
	
	rtc_data_time.year = esp_data.year;
	rtc_data_time.month = esp_data.month;
	rtc_data_time.day = esp_data.day;
	rtc_data_time.hour = esp_data.hour;
	rtc_data_time.minute = esp_data.minute;
	rtc_data_time.second = esp_data.second;
	rtc_data_time.weekday = esp_data.weekday;
	Rtc_Set_Time(&rtc_data_time);
	
	time_update_delay = 10;
}

static void wifi_update(void)
{
	static esp_wifi_info_t last_info = {0};
	if(wifi_update_delay > 0)
		return;
	wifi_update_delay = WIFI_UPDATE_INTERVAL;
	esp_wifi_info_t info = { 0 };
	if(!Esp32_Get_Wifi_Info(&info))
	{
		printf("[AT] wifi info get failed\n");
		return;
	}
	if(memcmp(&last_info,&info,sizeof(esp_wifi_info_t))==0)
	{
		return;
	}
	if(last_info.connected == info.connected)
	{
		return;
	}
	if(info.connected)
	{
		printf("[WIFI] connected to %s\n",info.ssid);
		printf("[WIFI] SSID:%s, BSSID: %s,Channel: %d,RSSI: %d\n",info.ssid,info.bssid,info.channel,info.rssi);
		main_page_redraw_wifi_ssid(info.ssid);
	}
	else
	{
		printf("[WIFI] disconnected from %s\n",last_info.ssid);
		main_page_redraw_wifi_ssid("wifi lost");
	}
	memcpy(&last_info,&info,sizeof(esp_wifi_info_t));
}

static void time_update(void)
{
	static rtc_date_time_t last_data = { 0 };
	if(time_update_delay > 0)
		return;
	time_update_delay = TIME_UPDATE_INTERVAL;
	rtc_date_time_t data = { 0 };
	Rtc_Get_Time(&data);
	if(last_data.hour != data.hour || last_data.minute != data.minute || last_data.second != data.second)
	{
		main_page_redraw_time(&data);
	}
	if(last_data.year != data.year || last_data.month != data.month || last_data.day != data.day || last_data.weekday != data.weekday)
	{
		main_page_redraw_data(&data);
	}
	memcpy(&last_data,&data,sizeof(rtc_date_time_t));
}

static void inner_update(void)
{
	static float last_temperature,last_humi;
	if(inner_update_delay > 0)
	{
		return;
	}
	inner_update_delay = INNER_UPDATE_INTERVAL;
	if(!AHT20_Start_Measurement())
	{
		printf("[AHT20] start measurement failed\n");
		return;
	}
	if(!AHT20_Wait_Measurement())
	{
		printf("[AHT20] Wait measurement failed\n");
		return;
	}
	
	float temperature=0.0f,humi=0.0f;
	if(!AHT20_Read_Measurement(&temperature,&humi))
	{
		printf("[AHT20] read measurement failed\n");
		return;
	}
	if(last_temperature == temperature && last_humi == humi)
	{
		return;
	}
	
	last_temperature = temperature;
	last_humi = humi;
	printf("[AHT20] Temperature:%.1f,Humidity:%.1f",temperature,humi);
	main_page_redraw_inner_temperature(temperature);
	main_page_redraw_inner_humi(humi);
}

static void outdoor_update(void)
{
	weather_info_t last_weather = { 0 };
	
	weather_info_t weather = { 0 };
    const char *weather_url = "https://api.seniverse.com/v3/weather/now.json?key=SifApENMp3cJmtrf6&location=Tianjin&language=en&unit=c";
	const char *weather_response = Esp32_Http_Get(weather_url);
    if (weather_response == NULL)
    {
        printf("[WEATHER] http error\n");
        return;
    }
    
    if (!parse_seniverse_response(weather_response, &weather))
    {
        printf("[WEATHER] parse failed\n");
        return;
    }
    
    if (memcmp(&last_weather, &weather, sizeof(weather_info_t)) == 0)
    {
        return;
    }
    
    memcpy(&last_weather, &weather, sizeof(weather_info_t));
    printf("[WEATHER] %s, %s, %.1f\n", weather.city, weather.weather, weather.temperature);
    
    main_page_redraw_outdoor_temperature(weather.temperature);
    main_page_redraw_weather_icon(weather.weather_code);
}


int Mloop(void)
{
	time_sync();
	wifi_update();
	time_update();
	inner_update();
	outdoor_update();
}
