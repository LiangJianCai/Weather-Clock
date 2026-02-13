#include "stm32f4xx.h"
#include "rtc.h"
#include "string.h"
#include "time_delay.h"


void Rtc_Init(void)
{
	RTC_InitTypeDef RTC_InitStructure;
	RTC_StructInit(&RTC_InitStructure);
	
	RTC_Init(&RTC_InitStructure);
	RCC_RTCCLKCmd(ENABLE);
	RTC_WaitForSynchro();  	
}	


void _Rtc_Set_Time_Once(rtc_date_time_t *time)
{
	RTC_TimeTypeDef RTC_TimeStructure;
    RTC_TimeStructInit(&RTC_TimeStructure);
	
	RTC_TimeStructure.RTC_Hours = time->hour;
	RTC_TimeStructure.RTC_Minutes = time->minute;
	RTC_TimeStructure.RTC_Seconds = time->second;	
	
	RTC_SetTime(RTC_Format_BIN, &RTC_TimeStructure);
	
	RTC_DateTypeDef RTC_DataStructure;
	RTC_DateStructInit(&RTC_DataStructure);
	
	RTC_DataStructure.RTC_Date = time->day;
	RTC_DataStructure.RTC_Month = time->month;
	RTC_DataStructure.RTC_WeekDay = time->weekday;
	RTC_DataStructure.RTC_Year = time->year - 2000;
	
	RTC_SetDate(RTC_Format_BIN, &RTC_DataStructure);
}

void Rtc_Set_Time(rtc_date_time_t *time)
{
	rtc_date_time_t rtime;
	
	do{
		_Rtc_Set_Time_Once(time);
		_Rtc_Get_Time_Once(&rtime);
	}while(time->second != rtime.second);

}

void _Rtc_Get_Time_Once(rtc_date_time_t *time)
{
	RTC_TimeTypeDef RTC_TimeStructure;
	RTC_DateTypeDef RTC_DateStructure;
	
	RTC_DateStructInit(&RTC_DateStructure);
    RTC_TimeStructInit(&RTC_TimeStructure);
	
	RTC_GetTime(RTC_Format_BIN, &RTC_TimeStructure);
	RTC_GetDate(RTC_Format_BIN, &RTC_DateStructure);
	
	time->hour = RTC_TimeStructure.RTC_Hours;
	time->minute = RTC_TimeStructure.RTC_Minutes;
	time->second = RTC_TimeStructure.RTC_Seconds;		
	time->day =RTC_DateStructure.RTC_Date;
	time->month = RTC_DateStructure.RTC_Month;
	time->weekday = RTC_DateStructure.RTC_WeekDay;
	time->year = 2000+RTC_DateStructure.RTC_Year;	

}
void Rtc_Get_Time(rtc_date_time_t *time)
{
	rtc_date_time_t time1,time2;

	do{
		_Rtc_Get_Time_Once(&time1);
		_Rtc_Get_Time_Once(&time2);
	}while(memcmp(&time1,&time2, sizeof(rtc_date_time_t)) != 0);

    memcpy(time, &time1, sizeof(rtc_date_time_t));
}
