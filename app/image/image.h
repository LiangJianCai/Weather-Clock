#ifndef __IMAGE_H__
#define __IMAGE_H__


#include <stdint.h>

typedef struct
{
    uint16_t width;
    uint16_t height;
    const uint8_t *data;
} image_t;

extern const image_t image_tv;
extern const image_t image_ma2026;
extern const image_t image_ma;
extern const image_t image_err;
extern const image_t image_wifi;
extern const image_t icon_gu11;
extern const image_t icon_gu12;
extern const image_t icon_wifi0;
extern const image_t icon_wifi1;
extern const image_t icon_wifi2;
extern const image_t icon_wifi3;
extern const image_t icon_wifi4;
extern const image_t icon_wifiX;
extern const image_t icon_duoyun;
extern const image_t icon_wenduji;
extern const image_t icon_qing;
extern const image_t icon_leizhenyu;
extern const image_t icon_yueliang;
extern const image_t icon_yintian;
extern const image_t icon_zhongxue;
extern const image_t icon_zhongyu;
extern const image_t icon_na;

#endif /* __IMAGE_H__ */
