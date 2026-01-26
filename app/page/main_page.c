#include "st7789.h"
#include "font.h"
#include "image.h"
#include "app.h"
#include "string.h"
#include "stdio.h"
#include "page.h"
#include "rtc.h"

#define color_bg_time mkcolor(248,248,248)
#define color_bg_inner mkcolor(136,217,234)
#define color_bg_outdoor mkcolor(254,135,75)

void Main_Page_Display(void)
{
	st7789_fill_color(0,0,ST7789_WIDTH-1,ST7789_HEIGHT-1,mkcolor(0,0,0));
	do{
		st7789_fill_color(15,15,224,154,color_bg_time);
		main_page_redraw_wifi_icon(999);
		main_page_redraw_wifi_ssid(WIFI_SSID);
		//显示时间
		st7789_write_string(25,42,"--:--",mkcolor(0,0,0),color_bg_time,&font76);
		//显示日期
		st7789_write_string(35,121,"----/--/-- 星期六",mkcolor(143,143,143),color_bg_time,&font20);	
	}while(0);
	do{
		st7789_fill_color(15,165,114,304,color_bg_inner);
		st7789_write_string(19,170,"室内环境",mkcolor(0,0,0),color_bg_inner,&font24);
		st7789_write_string(86,191,"C",mkcolor(0,0,0),color_bg_inner,&font32);
		st7789_write_string(91,262,"%",mkcolor(0,0,0),color_bg_inner,&font32);
		main_page_redraw_inner_temperature(999);
		main_page_redraw_inner_humi(999);
	
	}while(0);
	do{
		st7789_fill_color(125,165,224,304,color_bg_outdoor);
		main_page_redraw_city("天津");
		main_page_redraw_outdoor_temperature(999);
		st7789_write_string(192,189,"C",mkcolor(0,0,0),color_bg_outdoor,&font32);
		st7789_draw_image(139,249,&icon_wenduji);
		main_page_redraw_weather_icon(999);
	}while(0);

}

void main_page_redraw_wifi_ssid(const char *ssid)
{
	char str[21];
	snprintf(str,21,"%20s",ssid);
	st7789_write_string(50,23,str,mkcolor(143,143,143),color_bg_time,&font16);		
}

void main_page_redraw_time(rtc_date_time_t *time)
{
	char str[6];
	char comma = (time->second % 2 ==0) ? ':': ' ';
	snprintf(str,sizeof(str),"%02u%c%02u",time->hour,comma,time->minute);
	st7789_write_string(25,42,str,mkcolor(0,0,0),color_bg_time,&font76);
}

void main_page_redraw_data(rtc_date_time_t *data)
{
	char str[18];
	snprintf(str,sizeof(str),"%04u/%02u/%02u 星期%s",data->year,data->month,data->day,
		data->weekday == 1 ? "一":
		data->weekday == 2 ? "二": 
		data->weekday == 3 ? "三": 
		data->weekday == 4 ? "四": 
		data->weekday == 5 ? "五": 
		data->weekday == 6 ? "六": 
		data->weekday == 7 ? "天": "X"
		);
	st7789_write_string(35,121,str,mkcolor(143,143,143),color_bg_time,&font20);
}

void main_page_redraw_inner_temperature(float temperature)
{
	char str[3]={'-','-'};
	if(temperature >= -10.0f && temperature <= 99.9f)
		snprintf(str,sizeof(str),"%2.0f",temperature);	
	st7789_write_string(30,192,str,mkcolor(0,0,0),color_bg_inner,&font54);	
}

void main_page_redraw_inner_humi(float humi)
{
	char str[3]={'-','-'};
	if(humi >= 0.0f && humi <= 99.9f)
		snprintf(str,sizeof(str),"%2.0f",humi);	
	st7789_write_string(25,239,str,mkcolor(0,0,0),color_bg_inner,&font64);
	
}

void main_page_redraw_outdoor_temperature(float temperature)
{
	char str[3]={'-','-'};
	if(temperature >= -30.0f && temperature <= 100.0f)
		snprintf(str,sizeof(str),"%2.0f",temperature);	
	st7789_write_string(135,190,str,mkcolor(0,0,0),color_bg_outdoor,&font54);	
}

void main_page_redraw_city(const char *city)
{
	st7789_write_string(127,170,city,mkcolor(0,0,0),color_bg_outdoor,&font24);	
}

void main_page_redraw_weather_icon(const int code)
{
	switch(code)
	{
		case 0:		st7789_draw_image(166,240,&icon_qing);		break;
		case 1:		st7789_draw_image(166,240,&icon_yueliang);	break;
		case 2:		st7789_draw_image(166,240,&icon_qing);		break;
		case 3:		st7789_draw_image(166,240,&icon_yueliang);	break;
		case 4:		st7789_draw_image(166,240,&icon_yintian);	break;
		case 5:		st7789_draw_image(166,240,&icon_duoyun);	break;
		case 6:		st7789_draw_image(166,240,&icon_duoyun);	break;
		case 7:		st7789_draw_image(166,240,&icon_duoyun);	break;
		case 8:		st7789_draw_image(166,240,&icon_duoyun);	break;
		case 9:		st7789_draw_image(166,240,&icon_yintian);	break;
		case 10:	st7789_draw_image(166,240,&icon_zhongyu);	break;
		case 11:	st7789_draw_image(166,240,&icon_leizhenyu);	break;
		case 12:	st7789_draw_image(166,240,&icon_leizhenyu);	break;
		default:   st7789_draw_image(166,240,&icon_na);break;
	}	
}

void main_page_redraw_wifi_icon(const int strength)
{
	switch(strength)
	{
		case 0:		st7789_draw_image(23,20,&icon_wifi0);	break;
		case 1:		st7789_draw_image(23,20,&icon_wifi1);	break;
		case 2:		st7789_draw_image(23,20,&icon_wifi2);	break;
		case 3:		st7789_draw_image(23,20,&icon_wifi3);	break;
		case 4:		st7789_draw_image(23,20,&icon_wifi4);	break;
		default:   st7789_draw_image(23,20,&icon_wifiX);break;
	}	
}

