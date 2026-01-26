#include "st7789.h"
#include "font.h"
#include "image.h"
#include "stdint.h"
#include "string.h"
#include "app.h"

void WiFi_Page_Display(void)
{
	static const char *ssid = WIFI_SSID;
	const uint16_t color_bg = mkcolor(0,0,0);
	st7789_fill_color(0,0,ST7789_WIDTH-1,ST7789_HEIGHT-1,color_bg);
	st7789_draw_image(30,10,&image_wifi);
	uint16_t stax=0;
	int ssid_len = strlen(ssid)*font24.size/2;
	if(ssid_len < ST7789_WIDTH)
		stax = (ST7789_WIDTH-ssid_len+1)/2;			
	st7789_write_string(88,205,"[WiFi]",mkcolor(237,128,147),color_bg,&font24);
	st7789_write_string(stax,231,ssid,mkcolor(255,255,255),color_bg,&font32);
	st7789_write_string(70,285,"Á¬½ÓÖÐ...",mkcolor(148,198,255),color_bg,&font24);
}
