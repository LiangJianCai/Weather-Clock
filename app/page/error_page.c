#include "ui.h"
#include "string.h"

void Error_Page_Display(const char *msg)
{
	const uint16_t color_bg = mkcolor(0,0,0);
	ui_fill_color(0,0,UI_WIDTH-1,UI_HEIGHT-1,color_bg);
	ui_draw_image(30,10,&image_err);
	int len = strlen(msg)*font24.size/2;
	if(len < UI_WIDTH)
	{
		int stax = (UI_WIDTH-len-1)/2;
		ui_write_string(stax,205,msg,mkcolor(237,128,147),color_bg,&font24);
	}

//	ui_write_string(56,233,"ÌìÆøÊ±ÖÓ",mkcolor(237,128,147),color_bg,&font32);
//	ui_write_string(60,285,"Loading...",mkcolor(237,128,147),color_bg,&font24);
}
