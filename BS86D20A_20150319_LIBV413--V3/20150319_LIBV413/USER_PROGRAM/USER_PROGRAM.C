/*
 *  Demo Project
 *
 *  Created on: Apr 19, 2020
 *
 *  Author: Coskun ERGAN
 */
 
#include  "USER_PROGRAM.H"      

/****************************************************************************/
volatile union {
    unsigned char value;
    struct
    {
        unsigned ms_1	:1;
        unsigned ms_10	:1;
        unsigned ms_100	:1;
        unsigned ms_200	:1;
        unsigned sec_1	:1;
       	unsigned min_1	:1;
    }Flag;
}TimeEvent;

volatile uint16_t timecounter=0;
volatile uint16_t BeepXms=0;
uint16_t Key_Value=0;
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
DEFINE_ISR( TIMER_ISR, 0x1C )
{
	_ptma1f=0;

	timecounter++;

	TimeEvent.Flag.ms_1=1;
	if((timecounter % 10)==0)
	{
		TimeEvent.Flag.ms_10=1;
		if((timecounter % 100)==0)
		{
			TimeEvent.Flag.ms_100=1;
			if((timecounter % 200)==0)
			{
				TimeEvent.Flag.ms_200=1;
				if((timecounter % 1000)==0)
				{
					TimeEvent.Flag.sec_1=1;
					if((timecounter % 60000)==0)
					{
						TimeEvent.Flag.min_1=1;
						timecounter=0;
					}
				}
			}
		}
	}

    if(BeepXms!=0)
    {
    	BeepXms--;
		BEEP_ON;
    }
    else
    {
    	BEEP_OFF;
    }

}
/****************************************************************************/
DEFINE_ISR( UART_TXD_RXD, 0x2C )
{
	uint8_t b;

    if(_tidle)
    {       
    	_tidle=0; 		
		if ( uart_pop(&b) == TRUE ) 
		{
		   _txr_rxr = b;		   		   
		} 
		else 
		{
		   /* Buffer is empty. Turn off TXBL */		   
		   _txen=0;
		}	
			
    }

    if(_rxif)
    {
        _rxif=0;
    }
}
/****************************************************************************/
void USER_PROGRAM_INITIAL()
{
	  _pdc=0;
	  _pbc=0;
	  _pac=0x08;
	  _pcc=0;
	  _pc =0;
	  _pb2=1;

	  _ptm1c0 = 0x38;
	  _ptm1c1 = 0xC1;
	  _ptm1al = 250;
	  _ptm1ah=  0;
      _ptma1e = 1;
      _ptmp1e = 0;
      _ptma1f = 0;
      _pt1on  = 1;
      _pt1pau = 0;

      _ctm0c0 = 0x8F;
      _ctm0c1 = 0xA8;
      _ctm0al = 448%256;
      _ctm0ah = 448/256;
      _ctma0e = 0;
      _ctmp0e = 0;
      _ct0on  = 1;
      _ct0pau = 0;

      _ucr1= _1000_0000;
      _ucr2= _0010_0010;
      _brg = 206;
      _uarte=1;
 	  BeepXms=500;
}
/****************************************************************************/
void USER_PROGRAM(void)
{
    if(TimeEvent.Flag.ms_1)
    {
    	TimeEvent.Flag.ms_1=0;
    	Refresh_Display();
    }

    if(TimeEvent.Flag.ms_10)
    {
    	TimeEvent.Flag.ms_10=0;
    }

    if(TimeEvent.Flag.ms_100)
    {
    	TimeEvent.Flag.ms_100=0;
    }

    if(TimeEvent.Flag.ms_200)
    {
    	TimeEvent.Flag.ms_200=0;
    }

    if(TimeEvent.Flag.sec_1)
    {
    	TimeEvent.Flag.sec_1=0;
		BeepXms=20;
        Uart_Send_Buffer((uint8_t*)"Coskun ERGAN\r\n",14);
    }

    if(TimeEvent.Flag.min_1)
    {
    	TimeEvent.Flag.min_1=0;
    }

	Display_IntNumberWrite(DISPLAY_A, 0);
	Display_IntNumberWrite(DISPLAY_B, 1);
	Display_IntNumberWrite(DISPLAY_C, 2);
	Display_IntNumberWrite(DISPLAY_D, 3);
	Display_DotPointWrite(DISPLAY_DB1,FALSE);
	Display_DotPointWrite(DISPLAY_DB2,FALSE);
	Display_DotPointWrite(DISPLAY_A,FALSE);
	Display_DotPointWrite(DISPLAY_B,FALSE);
	Display_DotPointWrite(DISPLAY_C,FALSE);
	Display_DotPointWrite(DISPLAY_D,FALSE);

	if(SCAN_CYCLEF)
	{
		GET_KEY_BITMAP();
		Key_Value=0;
		_emi=0;
		DATA_BUF[2]<<=4;
		Key_Value|=DATA_BUF[0];
		Key_Value|=(uint16_t)((uint16_t)DATA_BUF[1]<<8);
		Key_Value|=(uint16_t)((uint16_t)DATA_BUF[2]<<8);
		_emi=1;
	}

	if(Key_Value)
	{
		BeepXms=20;
		switch(Key_Value)
		{
			case KEY_ON_OFF:
				DisplayDB_IntNumberWrite(3);
				break;
			case KEY_LOCK:
				DisplayDB_IntNumberWrite(4);
				break;
			case KEY_TIMER:
				DisplayDB_IntNumberWrite(1);
				break;
			case KEY_BOOST:
				DisplayDB_IntNumberWrite(2);
				break;
			case KEY_ZONE1:
				DisplayDB_IntNumberWrite(14);
				break;
			case KEY_ZONE2:
				DisplayDB_IntNumberWrite(13);
				break;
			case KEY_ZONE3:
				DisplayDB_IntNumberWrite(12);
				break;
			case KEY_ZONE4:
				DisplayDB_IntNumberWrite(11);
				break;
			case KEY_S1:
				DisplayDB_IntNumberWrite(5);
				break;
			case KEY_S2:
				DisplayDB_IntNumberWrite(6);
				break;
			case KEY_S3:
				DisplayDB_IntNumberWrite(10);
				break;
			case KEY_S4:
				DisplayDB_IntNumberWrite(9);
				break;
			case KEY_S5:
				DisplayDB_IntNumberWrite(8);
				break;
			case KEY_S6:
				DisplayDB_IntNumberWrite(7);
				break;
			default:
				break;
		}
	}
}
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
