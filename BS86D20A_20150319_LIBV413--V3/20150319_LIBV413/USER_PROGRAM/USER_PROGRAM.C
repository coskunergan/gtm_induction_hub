/*
 *  Demo Project
 *
 *  Created on: Apr 19, 2020
 *
 *  Author: Coskun ERGAN
 */
 
#include  "USER_PROGRAM.H"      

/****************************************************************************/
typedef enum 
{
	SYSTEM_OFF,	
	SYSTEM_ON,	
	KEYS_LOCK	
}System_t;

typedef enum 
{
	ZONE1,	
	ZONE2,	
	ZONE3,
	ZONE4,
	ZONE_NONE	
}Zone_t;

typedef enum 
{
	STEP_0,	
	STEP_1,	
	STEP_2,
	STEP_3,
	STEP_4,
	STEP_5,
	STEP_6,
	STEP_7,
	STEP_8,
	STEP_9,
	STEP_P
}OvenStep_t;

typedef enum 
{
	OVEN_OFF,	
	OVEN_ON,	
	OVEN_BOOST
}Oven_t;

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
    };
}TimeEvent;


volatile uint16_t timecounter=0;
volatile uint16_t BeepXms=0;
uint16_t Key_Value=0;
System_t System=0;
Zone_t Select_Zone=ZONE_NONE;
uint8_t Pressed_Time=0;
OvenStep_t Oven_Step[4]={STEP_0};
Oven_t Oven_State[4]={OVEN_OFF};
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
DEFINE_ISR( TIMER_ISR, 0x1C )
{
	_ptma1f=0;

	timecounter++;

	TimeEvent.ms_1=1;
	if((timecounter % 10)==0)
	{
		TimeEvent.ms_10=1;
		if((timecounter % 100)==0)
		{
			TimeEvent.ms_100=1;
			if((timecounter % 200)==0)
			{
				TimeEvent.ms_200=1;
				if((timecounter % 1000)==0)
				{
					TimeEvent.sec_1=1;
					if((timecounter % 60000)==0)
					{
						TimeEvent.min_1=1;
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
void Timer_Menu_Procces(void)
{
	switch(System)
	{
		case SYSTEM_OFF:			
		case SYSTEM_ON:
			Display_CharacterWrite(DISPLAY_DB1, ' ');
			Display_CharacterWrite(DISPLAY_DB2, ' ');
			Display_DotPointWrite(DISPLAY_DB1,FALSE);						
			Display_DotPointWrite(DISPLAY_DB2,FALSE);						
		break;
		case KEYS_LOCK:
			Display_CharacterWrite(DISPLAY_DB1, 'L');
			Display_CharacterWrite(DISPLAY_DB2, 'o');
			Display_DotPointWrite(DISPLAY_DB1,FALSE);						
			Display_DotPointWrite(DISPLAY_DB2,FALSE);			
		break;				
	}	
}
/****************************************************************************/
void Zone_Menu_Procces(Zone_t zone)
{	
	switch(System)
	{
		case SYSTEM_OFF:			
			Display_CharacterWrite(DISPLAY_ZONE(zone), ' ');
			Display_DotPointWrite(DISPLAY_ZONE(zone),FALSE);
		break;
		case SYSTEM_ON:
			if(Oven_State[zone]==OVEN_ON)
			{
				Display_IntNumberWrite(DISPLAY_ZONE(zone), Oven_Step[zone]);
			}
			else if(Oven_State[zone]==OVEN_OFF)
			{
				if(Select_Zone == zone)
				{
					Display_IntNumberWrite(DISPLAY_ZONE(zone), Oven_Step[zone]);
				}
				else
				{
					Display_CharacterWrite(DISPLAY_ZONE(zone), '-');
					Display_DotPointWrite(DISPLAY_ZONE(zone),FALSE);					
				}					
			}						
		break;		
		default:
		break;
	}	
}
/****************************************************************************/
void USER_PROGRAM(void)
{
//-------------------------------
    if(TimeEvent.ms_1)
    {
    	TimeEvent.ms_1=0;
    	Refresh_Display();
    }
    if(TimeEvent.ms_10)
    {
    	TimeEvent.ms_10=0;
    }
    if(TimeEvent.ms_100)
    {
    	TimeEvent.ms_100=0;
    	if(Key_Value)
    	{
    		Pressed_Time++;
    	}
    	else
    	{
    		Pressed_Time=0;
    	}
		Timer_Menu_Procces();
		Zone_Menu_Procces(ZONE1);
		Zone_Menu_Procces(ZONE2);
		Zone_Menu_Procces(ZONE3);
		Zone_Menu_Procces(ZONE4);    	
    }
    if(TimeEvent.ms_200)
    {
    	TimeEvent.ms_200=0;
    }
    if(TimeEvent.sec_1)
    {
    	TimeEvent.sec_1=0;
		BeepXms=20;
        Uart_Send_Buffer((uint8_t*)"Coskun ERGAN\r\n",14);
    }
    if(TimeEvent.min_1)
    {
    	TimeEvent.min_1=0;
    }
//-------------------------------    
	if(SCAN_CYCLEF)
	{
		GET_KEY_BITMAP();
		Key_Value=0;
		disableinterrupt();
		DATA_BUF[2]<<=4;
		Key_Value|=DATA_BUF[0];
		Key_Value|=(uint16_t)((uint16_t)DATA_BUF[1]<<8);
		Key_Value|=(uint16_t)((uint16_t)DATA_BUF[2]<<8);
		enableinterrupt();
	}
//-------------------------------
	if(Key_Value && Pressed_Time == 0 )
	{
		Pressed_Time++;
		if(System==SYSTEM_OFF)
		{
			if(Key_Value == KEY_ON_OFF) // 3 second
			{
				BeepXms=500;
				Select_Zone=ZONE_NONE;
				System=SYSTEM_ON;
			}
		}
		else if(System==KEYS_LOCK)
		{
			if(Key_Value == KEY_ON_OFF)
			{
				System=SYSTEM_OFF;
			}
			else if(Key_Value == KEY_LOCK)
			{
				System=SYSTEM_ON;
			}
		}
		else
		{			
			BeepXms=20;			
			switch(Key_Value)
			{
				case KEY_ON_OFF:
					System=SYSTEM_OFF;			
					break;
				case KEY_LOCK:
					Select_Zone=ZONE_NONE;
					System=KEYS_LOCK;
					break;
				case KEY_TIMER:
					break;
				case KEY_BOOST:
					break;
				case KEY_ZONE1:
						if(Select_Zone==ZONE1)
						{
							Select_Zone=ZONE_NONE;
						}
						else
						{
							Select_Zone=ZONE1;
						}
					break;
				case KEY_ZONE2:
						if(Select_Zone==ZONE2)
						{
							Select_Zone=ZONE_NONE;
						}
						else
						{
							Select_Zone=ZONE2;
						}
					break;
				case KEY_ZONE3:
						if(Select_Zone==ZONE3)
						{
							Select_Zone=ZONE_NONE;
						}
						else
						{
							Select_Zone=ZONE3;
						}
					break;
				case KEY_ZONE4:
						if(Select_Zone==ZONE4)
						{
							Select_Zone=ZONE_NONE;
						}
						else
						{
							Select_Zone=ZONE4;
						}
					break;
				case KEY_S1:
					break;
				case KEY_S2:
					break;
				case KEY_S3:
					break;
				case KEY_S4:
					break;
				case KEY_S5:
					break;
				case KEY_S6:
					break;
				default:
					break;
			}
		}
	}
//-------------------------------
}
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
