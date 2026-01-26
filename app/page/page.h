#ifndef __PAGE_H__
#define __PAGE_H__

#include "rtc.h"

void Error_Page_Display(const char *msg);
void WiFi_Page_Display(void);
void Main_Page_Display(void);
void main_page_redraw_wifi_ssid(const char *ssid);
void main_page_redraw_time(rtc_date_time_t *time);
void main_page_redraw_data(rtc_date_time_t *time);
void main_page_redraw_inner_temperature(float temperature);
void main_page_redraw_inner_humi(float humi);
void main_page_redraw_outdoor_temperature(float temperature);
void main_page_redraw_city(const char *city);
void main_page_redraw_weather_icon(const int code);
void main_page_redraw_wifi_icon(const int strength);

#endif
