#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include "ui.h"
#include "stm32f4xx.h"
#include "st7789.h"
#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"
#include "font.h"
#include <string.h> 


typedef enum
{
	UI_ACTION_FILL_COLOR,
	UI_ACTION_WRITE_STRING,
	UI_ACTION_DRAW_IMAGE,
} ui_action_t;

typedef struct
{
	ui_action_t action;
	union
	{
		struct
		{
			uint16_t x;
			uint16_t y;
			uint16_t width;
			uint16_t height;
			uint16_t color;
		}fill_color;
		struct 
		{
			uint16_t x;
			uint16_t y;
			const char *str;
			uint16_t color;
			uint16_t bg_color;
			const font_t *font;
		}write_string;
		struct
		{
			uint16_t x;
			uint16_t y;
			const image_t * image;
		}draw_image;
	};
}ui_message_t;

QueueHandle_t ui_queue;

static void ui_func(void *param)
{
	ui_message_t ui_msg;
	st7789_init();
	while(1)
	{
		xQueueReceive(ui_queue,&ui_msg,portMAX_DELAY);
		switch(ui_msg.action)
		{
			case UI_ACTION_FILL_COLOR:
				st7789_fill_color(ui_msg.fill_color.x,ui_msg.fill_color.y,
								  ui_msg.fill_color.width,ui_msg.fill_color.height,
								  ui_msg.fill_color.color);
			break;
			case UI_ACTION_WRITE_STRING:
				st7789_write_string(ui_msg.write_string.x,ui_msg.write_string.y,
									ui_msg.write_string.str,
									ui_msg.write_string.color,ui_msg.write_string.bg_color,
									ui_msg.write_string.font);
				vPortFree((void *)ui_msg.write_string.str);
				break;
			case UI_ACTION_DRAW_IMAGE:
				st7789_draw_image(ui_msg.draw_image.x,ui_msg.draw_image.y,
								  ui_msg.draw_image.image);
				break;
			default:
				printf("Unknown UI action£º%d\n",ui_msg.action);
				break;
		}	
	}
}	

void ui_init(void)
{
	ui_queue = xQueueCreate(16,sizeof(ui_message_t));
	configASSERT(ui_queue);
	xTaskCreate(ui_func,"ui",1024,NULL,8,NULL);
	
}
void ui_fill_color(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t color)
{
	ui_message_t ui_msg;
	ui_msg.action = UI_ACTION_FILL_COLOR;
	ui_msg.fill_color.x = x;
	ui_msg.fill_color.y = y;
	ui_msg.fill_color.width = width;
	ui_msg.fill_color.height = height;
	ui_msg.fill_color.color = color;
	
	xQueueSend(ui_queue,&ui_msg,portMAX_DELAY);

}
void ui_write_string(uint16_t x, uint16_t y, const char *str, uint16_t color, uint16_t bg_color, const font_t *font)
{
	char *pstr = pvPortMalloc(strlen(str) + 1);
	if(pstr == NULL)
	{
		printf("ui write string malloc failed:%s",str);
		return;
	}
	ui_message_t ui_msg;
	ui_msg.action = UI_ACTION_WRITE_STRING;
	ui_msg.write_string.x = x;
	ui_msg.write_string.y = y;
	ui_msg.write_string.str = str;
	ui_msg.write_string.color = color;
	ui_msg.write_string.bg_color = bg_color;
	ui_msg.write_string.font = font;
	
	xQueueSend(ui_queue,&ui_msg,portMAX_DELAY);

}

void ui_draw_image(uint16_t x, uint16_t y, const image_t *image)
{
	ui_message_t ui_msg;
	ui_msg.action = UI_ACTION_DRAW_IMAGE;
	ui_msg.draw_image.x = x;
	ui_msg.draw_image.y = y;
	ui_msg.draw_image.image = image;
	
	xQueueSend(ui_queue,&ui_msg,portMAX_DELAY);

}
