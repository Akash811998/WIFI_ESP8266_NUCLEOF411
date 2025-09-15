/*
 * fifo.h
 *
 *  Created on: Sep 14, 2025
 *      Author: virendra
 */

#ifndef INC_FIFO_H_
#define INC_FIFO_H_

#include <stdint.h>

typedef char tx_dataType;
typedef char rx_dataType;

void tx_fifo_initialise(void);
uint8_t tx_put_fifo(tx_dataType);
uint8_t tx_get_fifo(tx_dataType*);
uint32_t tx_fifo_size(void);

void rx_fifo_initialise(void);
uint8_t rx_put_fifo(tx_dataType);
uint8_t rx_get_fifo(tx_dataType*);
uint32_t rx_fifo_size(void);



#endif /* INC_FIFO_H_ */
