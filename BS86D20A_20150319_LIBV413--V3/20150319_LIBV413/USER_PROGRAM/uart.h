/*
 *  Uart Headers
 *
 *  Created on: Apr 25, 2020
 *
 *  Author: Coskun ERGAN
 */

#ifndef __UART_H
#define __UART_H

#include "USER_PROGRAM.H"

#define TX_BUFFER_SIZE  64

bool uart_pop(uint8_t *b);
void Uart_Send_Byte(uint8_t byte);
void Uart_Send_Buffer(uint8_t *ptr, uint8_t size);

#endif 