#include "st7789.h"
#include "font.h"
#include "image.h"

void Welcom_Page_Display(void)
{
	const uint16_t color_bg = mkcolor(0,0,0);
	st7789_fill_color(0,0,ST7789_WIDTH-1,ST7789_HEIGHT-1,color_bg);
	st7789_draw_image(30,10,&image_ma2026);
	st7789_write_string(60,205,"天津itcai",mkcolor(237,128,147),color_bg,&font24);
	st7789_write_string(56,233,"天气时钟",mkcolor(237,128,147),color_bg,&font32);
	st7789_write_string(60,285,"Loading...",mkcolor(237,128,147),color_bg,&font24);
}
