#ifndef __APP_H__
#define __APP_H__

#define VERSION "1.0"
#define WIFI_SSID "Magic6"
#define WIFI_MIMA "66666666"

#include "image.h"

void WiFi_Init(void);
void WiFi_Wait_Connect(void);
void Mloop_Init(void);
int Mloop(void);

#endif
