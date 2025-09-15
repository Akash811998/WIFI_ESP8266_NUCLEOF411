/*
 * circular_buffer.c
 *
 *  Created on: Sep 14, 2025
 *      Author: virendra
 */

#include "string.h"
#include "circular_buffer.h"

#define CR1_RXNEIE (1<<5)

portType debug_port=0;
portType esp82xx_port =1;

//Buffers for ESP8266 UART
cir_buf rx_buffer1= {{INIT_VAL},INIT_VAL,INIT_VAL};
cir_buf tx_buffer1= {{INIT_VAL},INIT_VAL,INIT_VAL};

//Buffers for debug UART
cir_buf rx_buffer2= {{INIT_VAL},INIT_VAL,INIT_VAL};
cir_buf tx_buffer2= {{INIT_VAL},INIT_VAL,INIT_VAL};

cir_buf *_rx_buffer1;
cir_buf *_tx_buffer1;
cir_buf *_tx_buffer2;
cir_buf *_rx_buffer2;


void circular_buffer_init(void)
{
	//Initial buffers
	_rx_buffer1 = &rx_buffer1;
	_tx_buffer1 = &tx_buffer1;
	_rx_buffer2 = &rx_buffer2;
	_tx_buffer2 = &tx_buffer2;

	//Enable UARt interrupt
	USART1->CR1= CR1_RXNEIE;
	USART2->CR1= CR1_RXNEIE;

}

static void buff_store_char(unsigned char c, cir_buf *buffer)
{
	int loc = (uint32_t)(buffer->head + 1) % UART_BUFFER_SIZE;

	//Check for overflow
	if(loc != buffer->tail)
	{
		//Store Character
		buffer->buffer[buffer->head] =c;

		//Update Read
		buffer->head=loc;
	}
}

//Find a substring within a string
uint8_t find_str(char *str2, char *str1)
{
	int l,i,j;

	for(l=0;str2[l] != '\0'; l++){}

	for(i=0,j=0;str1[i] != '\0' && str2[j] !='\0'; i++)
	{
		if(str1[i] == str2[j])
		{
			j++;
		}
		else
		{
			j=0;
		}

		if(j==l)
			return l;
		else
			return -1;

	}
}

void buffer_clear(portType uart)
{
	if(uart == esp82xx_port)
	{
		memset(_rx_buffer1->buffer, '\0', UART_BUFFER_SIZE);
		_rx_buffer1->head =0;
	}
	if(uart == debug_port)
	{
		memset(_rx_buffer2->buffer, '\0', UART_BUFFER_SIZE);
		_rx_buffer2->head =0;
	}

}

int32_t buffer_peek(portType uart)
{
	if(uart == esp82xx_port)
	{
		if(_rx_buffer1->head == _rx_buffer1->tail)
		{
			return -1;
		}
		else
		{
			return _rx_buffer1->buffer[_rx_buffer1->tail];
		}
	}
	else if(uart == debug_port)
	{
		if(_rx_buffer2->head == _rx_buffer2->tail)
		{
			return -1;
		}
		else
		{
			return _rx_buffer2->buffer[_rx_buffer2->tail];
		}
	}
	else
	{
		return -1;
	}
}

int32_t buffer_read(portType uart)
{
	if(uart == esp82xx_port)
	{
		if(_rx_buffer1->head == _rx_buffer1->tail)
		{
			return -1;
		}
		else
		{
			unsigned char c= _rx_buffer1->buffer[_rx_buffer1->tail];
			_rx_buffer1->tail= (uint32_t)(_rx_buffer1->tail+1) % UART_BUFFER_SIZE;

			return c;
		}
	}
	else if(uart == debug_port)
	{
		if(_rx_buffer2->head == _rx_buffer2->tail)
		{
			return -1;
		}
		else
		{
			unsigned char c= _rx_buffer2->buffer[_rx_buffer2->tail];
			_rx_buffer2->tail= (uint32_t)(_rx_buffer2->tail+1) % UART_BUFFER_SIZE;

			return c;
		}
	}
	else
	{
		return -1;
	}
}


void buffer_write(portType uart)
