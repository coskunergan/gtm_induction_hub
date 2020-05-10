/*
 *  Uart Library
 *
 *  Created on: Apr 25, 2020
 *
 *  Author: Coskun ERGAN
 */

#include "uart.h"

static uint8_t txBuffer[TX_BUFFER_SIZE];
static uint8_t txstart = 0;
static uint8_t txend = 0;

static uint8_t rxBuffer[RX_BUFFER_SIZE];
static uint8_t rxstart = 0;
static uint8_t rxend = 0;
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
bool tx_pop(uint8_t *b)
{				
  	if ( txend - txstart == 0 ) 
  	{
    	return FALSE;
  	}
  
  	*b = txBuffer[txstart];
  
  	if ( ++txstart >= TX_BUFFER_SIZE ) 
 	{
    	txstart = 0;
  	}  
  	return TRUE;
}
/****************************************************************************/
void tx_push(uint8_t b)
{
  	if ( (txend - txstart) % TX_BUFFER_SIZE == (TX_BUFFER_SIZE - 1) ) 
  	{
  		/* Avoid overflow */
    	return;
  	}  
  	txBuffer[txend] = b;
  	if ( ++txend >= TX_BUFFER_SIZE ) 
  	{
    	txend = 0;
  	}
}
/****************************************************************************/
bool rx_pop(uint8_t *b)
{				
  	if ( rxend - rxstart == 0 ) 
  	{
    	return FALSE;
  	}
  
  	*b = rxBuffer[rxstart];
  
  	if ( ++rxstart >= RX_BUFFER_SIZE ) 
 	{
    	rxstart = 0;
  	}  
  	return TRUE;
}
/****************************************************************************/
void rx_push(uint8_t b)
{
  	if ( (rxend - rxstart) % RX_BUFFER_SIZE == (RX_BUFFER_SIZE - 1) ) 
  	{
  		/* Avoid overflow */
    	return;
  	}  
  	rxBuffer[rxend] = b;
  	if ( ++rxend >= RX_BUFFER_SIZE ) 
  	{
    	rxend = 0;
  	}
}
/****************************************************************************/
void Uart_Send_Buffer(uint8_t *ptr, uint8_t size)
{	
	if(size == 0)
    {
    	return;	
    }
    disableinterrupt();	
    if(_tidle)
    {
		_rxen=0;    	
   	 	_txr_rxr=*ptr++;	
   	 	size--;
    }
	while(size--)
	{
		tx_push(*ptr++);		
    }
	enableinterrupt();	
}
/****************************************************************************/
uint8_t Uart_Get_Buffer(uint8_t *ptr)
{	
	uint8_t size=0;
	while(rx_pop(ptr))
	{
		ptr++;	
		size++;
	}
	return size;
}
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
