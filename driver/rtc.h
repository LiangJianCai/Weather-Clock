#ifndef __RTC_H__
#define __RTC_H__

#include "stdint.h"

typedef struct
{
    uint16_t year;
    uint8_t month;
    uint8_t day;
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
    uint8_t weekday;
} rtc_date_time_t;

void Rtc_Init(void);
void Rtc_Set_Time(rtc_date_time_t *time);
void _Rtc_Set_Time_Once(rtc_date_time_t *time);
void _Rtc_Get_Time_Once(rtc_date_time_t *time);
void Rtc_Get_Time(rtc_date_time_t *time);


#endif

