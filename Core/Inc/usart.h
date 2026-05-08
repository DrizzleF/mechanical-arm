#ifndef __USART_H
#define __USART_H

#include "stm32f4xx_hal.h"

typedef struct {
    int16_t x;
    int16_t y;
    char label[32];
} DetectionData;

extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;
extern UART_HandleTypeDef huart6;

extern DetectionData parsed_data;
extern uint8_t rx_data_ready;
extern uint8_t rx_single_byte;

extern int16_t x, y;
extern int16_t good_num, bad_num;

void MX_USART1_UART_Init(void);
void MX_USART2_UART_Init(void);
void MX_USART6_UART_Init(void);

uint8_t Parse_Received_Data(void);
void UART1_SendString(char *str);
void u1_printf(char *format, ...);

#endif


