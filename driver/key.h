#ifndef __KEY_H__
#define __KEY_H__
#include <stdbool.h>

struct Key_Desc;
typedef struct Key_Desc *key_desc_t;

typedef void (*key_func_t)(void);
void Key_Init(key_desc_t key);
void Key_CallBack_Register(key_desc_t key,key_func_t key_func);
bool Key_Read(key_desc_t key);

#endif
