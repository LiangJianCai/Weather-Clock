#ifndef __LED_H__
#define __LED_H__
#include <stdint.h>
#include <stdbool.h>

struct Led_Desc;
typedef struct Led_Desc* led_desc_t;


void LED_Init(led_desc_t led);
void LED_ALL_Init(void);
void LED_Set(led_desc_t led,bool onoff);
void LED_ON(led_desc_t led);
void LED_OFF(led_desc_t led);
void LED_Toggle(led_desc_t led);
void LED_Breatch(int duty,int time);
void LED_Wave(void);
void SOS(led_desc_t led);
void LED_ALL_OFF(void);
void LED_Time_Tragger(void);

#endif

