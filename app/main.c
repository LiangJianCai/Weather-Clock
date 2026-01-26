#include "board.h"
#include <stdio.h>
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

#define TIME_SYNC_INTERVAL	DAY(1)
#define WIFI_UPDATE_INTERVAL	SECONDS(5)
#define TIME_UPDATE_INTERVAL	SECOND(1)
#define INNER_UPDATE_INTERVAL	SECOND(3)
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


static void LED1_Toggle()
{
	static bool status = false;
	LED_Set(led1,status);
	status = !status;
}
static void LED2_Toggle()
{
	static bool status = false;
	LED_Set(led2,status);
	status = !status;
}

static void LED3_Toggle()
{
	static bool status = false;
	LED_Set(led3,status);
	status = !status;
}

static void receive_func(uint8_t data)
{
  switch(data)
	{
		case '1':LED1_Toggle();break;
		case '2':LED2_Toggle();break;
		case '3':LED3_Toggle();break;
		default:break;
	}
}
const char *weather_url = "https://api.seniverse.com/v3/weather/now.json?key=SifApENMp3cJmtrf6&location=Tianjin&language=en&unit=c";
const char *weather_respone;
int main(void)
{
		Board_LowLevel_Init();
		Board_Init();
		Terminal_Init();
		LED_ALL_Init();
		LED_ALL_OFF();
		Timer_Init();
		CPU_Tick_Init();
		Rtc_Init();
		//IIC_Init();
		//Spi_Init();
		//BL24C512_Init();

		//AHT20_Init();


		Welcom_Page_Display();
		WiFi_Init();
		WiFi_Page_Display();
		WiFi_Wait_Connect();
		Esp32_Sntp_Init();
		CPU_Register_Periodic_Callback(cpu_periodic_callback);
		Mloop_Init();
		Main_Page_Display();

		while (1)
		{

			Mloop();
			

		}
}
