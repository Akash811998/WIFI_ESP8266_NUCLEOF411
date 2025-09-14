/*
 * circular_buffer.h
 *
 *  Created on: Sep 14, 2025
 *      Author: virendra
 */
#include <stdint.h>
#include <stm32f4xx.h>

#define UART_BUFFER_SIZE	512
#define INIT_VAL			0

typedef uint8_t portType;

typedef struct
{
	unsigned char buffer[UART_BUFFER_SIZE];
	volatile uint32_t head;
	volatile uint32_t tail;
}cir_buf;


void circular_buffer(void);
//static void buff_store_char(unsigned char, cir_buf);
uint8_t find_str(char *str2, char *str1);
