#include "ui.h"

void Welcom_Page_Display(void)
{
	const uint16_t color_bg = mkcolor(0,0,0);
	ui_fill_color(0,0,UI_WIDTH-1,UI_HEIGHT-1,color_bg);
	ui_draw_image(30,10,&image_ma2026);
	ui_write_string(60,205,"天津itcai",mkcolor(237,128,147),color_bg,&font24);
	ui_write_string(56,233,"天气时钟",mkcolor(237,128,147),color_bg,&font32);
	ui_write_string(60,285,"Loading...",mkcolor(237,128,147),color_bg,&font24);
}
