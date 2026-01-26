#include "st7789.h"
#include "font.h"
#include "image.h"
#include "string.h"

void Error_Page_Display(const char *msg)
{
	const uint16_t color_bg = mkcolor(0,0,0);
	st7789_fill_color(0,0,ST7789_WIDTH-1,ST7789_HEIGHT-1,color_bg);
	st7789_draw_image(30,10,&image_err);
	int len = strlen(msg)*font24.size/2;
	if(len < ST7789_WIDTH)
	{
		int stax = (ST7789_WIDTH-len-1)/2;
		st7789_write_string(stax,205,msg,mkcolor(237,128,147),color_bg,&font24);
	}

//	st7789_write_string(56,233,"ÌìÆøÊ±ÖÓ",mkcolor(237,128,147),color_bg,&font32);
//	st7789_write_string(60,285,"Loading...",mkcolor(237,128,147),color_bg,&font24);
}
