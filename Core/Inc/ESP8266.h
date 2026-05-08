#ifndef __ESP8266_H
#define __ESP8266_H

#include "stm32f4xx_hal.h"

void ESP8266_Init(void);
void ESP8266_UploadStack(int stack_id, int box_num, int ok);

#endif

