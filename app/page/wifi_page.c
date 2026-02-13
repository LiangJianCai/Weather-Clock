#include "ui.h"
#include "stdint.h"
#include "string.h"
#include "app.h"
#include "wifi.h"

void WiFi_Page_Display(void)
{
	static const char *ssid = WIFI_SSID;
	const uint16_t color_bg = mkcolor(0,0,0);
	ui_fill_color(0,0,UI_WIDTH-1,UI_HEIGHT-1,color_bg);
	ui_draw_image(30,10,&image_wifi);
	uint16_t stax=0;
	int ssid_len = strlen(ssid)*font24.size/2;
	if(ssid_len < UI_WIDTH)
		stax = (UI_WIDTH-ssid_len+1)/2;			
	ui_write_string(88,205,"[WiFi]",mkcolor(237,128,147),color_bg,&font24);
	ui_write_string(stax,231,ssid,mkcolor(255,255,255),color_bg,&font32);
	ui_write_string(70,285,"Á¬½ÓÖÐ...",mkcolor(148,198,255),color_bg,&font24);
}
