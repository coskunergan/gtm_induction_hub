/*
 *  Uart Library
 *
 *  Created on: Apr 25, 2020
 *
 *  Author: Coskun ERGAN
 */

#include "uart.h"

static uint8_t txBuffer[TX_BUFFER_SIZE];
static uint8_t start = 0;
static uint8_t end = 0;
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
bool uart_pop(uint8_t *b)
{				
  	if ( end - start == 0 ) 
  	{
    	return FALSE;
  	}
  
  	*b = txBuffer[start];
  
  	if ( ++start >= TX_BUFFER_SIZE ) 
 	{
    	start = 0;
  	}  
  	return TRUE;
}
/****************************************************************************/
void uart_push(uint8_t b)
{
  	if ( (end - start) % TX_BUFFER_SIZE == (TX_BUFFER_SIZE - 1) ) 
  	{
  		/* Avoid overflow */
    	return;
  	}
  
  	txBuffer[end] = b;
  	if ( ++end >= TX_BUFFER_SIZE ) 
  	{
    	end = 0;
  	}
}
/****************************************************************************/
void Uart_Send_Byte(uint8_t byte)
{		
    disableinterrupt();		
	uart_push(byte);
    enableinterrupt();	    		
}
/****************************************************************************/
void Uart_Send_Buffer(uint8_t *ptr, uint8_t size)
{	
    disableinterrupt();	
	while(size--)
	{
		uart_push(*ptr++);		
	}
	enableinterrupt();	
	
	_tidle=0;
	_txen=1;	
	_txr_rxr=0;		
}
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
