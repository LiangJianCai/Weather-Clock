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
#include "wifi.h"
#include "image.h"
#include "page.h"
#include "ui.h"
#include "FreeRTOS.h"
#include "task.h"
#include "workqueue.h"

#define MILLISECONDS(x)	(x)
#define SECONDS(x)	MILLISECONDS((x) * 1000)
#define MINUTES(x)	SECONDS((x) * 60)
#define HOURS(x)	MINUTES((x) * 60)
#define DAYS(x)	HOURS((x) * 24)

#define TIME_SYNC_INTERVAL	DAY(1)
#define WIFI_UPDATE_INTERVAL	SECONDS(5)
#define TIME_UPDATE_INTERVAL	SECONDS(1)
#define INNER_UPDATE_INTERVAL	SECONDS(3)
#define OUTDOOR_UPDATE_INTERVAL	MINUTES(1)

static uint32_t time_sync_delay;
static uint32_t wifi_update_delay;
static uint32_t time_update_delay;
static uint32_t inner_update_delay;
static uint32_t outdoor_update_delay;


static void time_periodic_callback(void)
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


//static void LED1_Toggle()
//{
//	static bool status = false;
//	LED_Set(led1,status);
//	status = !status;
//}
//static void LED2_Toggle()
//{
//	static bool status = false;
//	LED_Set(led2,status);
//	status = !status;
//}

//static void LED3_Toggle()
//{
//	static bool status = false;
//	LED_Set(led3,status);
//	status = !status;
//}

//static void receive_func(uint8_t data)
//{
//  switch(data)
//	{
//		case '1':LED1_Toggle();break;
//		case '2':LED2_Toggle();break;
//		case '3':LED3_Toggle();break;
//		default:break;
//	}
//}

//typedef struct{
//	led_desc_t *led;
//	uint32_t period;
//}led_blink_t;

//led_blink_t led1_blink={&led1,500};
//led_blink_t led2_blink={&led2,1000};
//led_blink_t led3_blink={&led3,1500};


//static void LED_Blink(void *p)
//{
//	led_blink_t *blink = p;
//	led_desc_t *led = blink->led;
//	uint32_t period = blink->period;
//	for(int i=0;i<20;i++)
//	{
//		LED_ON(*led);
//		vTaskDelay(pdMS_TO_TICKS(period));
//		LED_OFF(*led);
//		vTaskDelay(pdMS_TO_TICKS(period));
//	}
//	vTaskDelete(NULL);
//}

static void main_init(void *param)
{
	Board_Init();
	workqueue_init();
	ui_init();

	Welcom_Page_Display();

	WiFi_Page_Display();
	WiFi_Init();
	WiFi_Wait_Connect();
	Esp32_Sntp_Init();
	//CPU_Register_Periodic_Callback(cpu_periodic_callback);
	APP_Init();
	Main_Page_Display();
	
	vTaskDelete(NULL);
	
}

int main(void)
{
	Board_LowLevel_Init();
	xTaskCreate(main_init,"init",1024,NULL,9,NULL);

	vTaskStartScheduler();

	while (1)
	{
		;//code should not at here			
	}
}



