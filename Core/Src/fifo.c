/*
 * fifo.c
 *
 *  Created on: Sep 14, 2025
 *      Author: virendra
 */


#include "fifo.h"


#define TX_FIFO_SIZE 	1024
#define TX_FAIL 		0
#define TX_SUCCESS		1
uint32_t volatile tx_put_itr;
uint32_t volatile tx_get_itr;

tx_dataType static TXFIFO[TX_FIFO_SIZE];


#define RX_FIFO_SIZE 	1024
#define RX_FAIL 		0
#define RX_SUCCESS		1
uint32_t volatile rx_put_itr;
uint32_t volatile rx_get_itr;

rx_dataType static RXFIFO[RX_FIFO_SIZE];


/* Initialize TX FIFO */
void tx_fifo_initialise(void)
{
	tx_put_itr=0;
	tx_get_itr=0;
}

/* Put data into TX FIFO*/
uint8_t tx_put_fifo(tx_dataType data)
{
	//Check if FIFO is full
	if((tx_put_itr - tx_get_itr) & ~(TX_FIFO_SIZE - 1 ))
	{
		//FIFO is full
		return TX_FAIL;
	}
	//Put data into the FIFO
	TXFIFO[tx_put_itr & (TX_FIFO_SIZE - 1)] = data;

	//increment pointer
	tx_put_itr++;
	return  TX_SUCCESS;
}

/* Get  data from TX FIFO*/
uint8_t tx_get_fifo(tx_dataType *data)
{
	//Check if FIFO is empty
	if(tx_put_itr == tx_get_itr)
	{
		//FIFO EMPTY
		return TX_FAIL;
	}
	//Get the data
	*data = TXFIFO[tx_get_itr & (TX_FIFO_SIZE - 1)];

	//Increment the itr
	tx_get_itr++;

	return TX_SUCCESS;
}

uint32_t tx_fifo_size(void)
{
	return (uint32_t)(tx_put_itr-tx_get_itr);
}


/* Initialize RX FIFO */
void rx_fifo_initialise(void)
{
	rx_put_itr=0;
	rx_get_itr=0;
}

/* Put data into RX FIFO*/
uint8_t rx_put_fifo(rx_dataType data)
{
	//Check if FIFO is full
	if((rx_put_itr - rx_get_itr) & ~(RX_FIFO_SIZE - 1 ))
	{
		//FIFO is full
		return RX_FAIL;
	}
	//Put data into the FIFO
	RXFIFO[rx_put_itr & (RX_FIFO_SIZE - 1)] = data;

	//increment pointer
	rx_put_itr++;
	return  RX_SUCCESS;
}

/* Get  data from RX FIFO*/
uint8_t rx_get_fifo(rx_dataType *data)
{
	//Check if FIFO is empty
	if(rx_put_itr == rx_get_itr)
	{
		//FIFO EMPTY
		return RX_FAIL;
	}
	//Get the data
	*data = RXFIFO[rx_get_itr & (RX_FIFO_SIZE - 1)];

	//Increment the itr
	rx_get_itr++;

	return RX_SUCCESS;
}

uint32_t rx_fifo_size(void)
{
	return (uint32_t)(rx_put_itr-rx_get_itr);
}

