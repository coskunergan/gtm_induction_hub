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
	SYSTEM_LOCK	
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
	STEP_BOOST
}OvenStep_t;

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
uint8_t Slider_Value=0;
uint8_t Show_Time=0;
uint8_t System_Off_Timeout=0;
uint8_t Display_Info_Timeout=0;
uint16_t Boost_Timeout[4]={0};
uint8_t Rx_Timeout_MS=0;
uint8_t Rx_Done_Flag=0;
const uint8_t Table_Zone[4][11]={
						{POWER_TABLE_ZONE1},
						{POWER_TABLE_ZONE2},
						{POWER_TABLE_ZONE3},
						{POWER_TABLE_ZONE4},
						};
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
DEFINE_ISR( TIMER_ISR, 0x1C )
{
	_ptma1f=0;

	timecounter++;
	
	if(Rx_Timeout_MS)
	{		
		Rx_Timeout_MS--;
		if(Rx_Timeout_MS == 0)
		{
			Rx_Done_Flag=1;	
		}	
	}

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
uint8_t Gelen_Buffer[64];
uint8_t Gelen_Byte=0;
DEFINE_ISR( UART_TXD_RXD, 0x2C )
{
	uint8_t b;

    if(_txif)
    {       
    	_txif=0; 	    	
		if ( tx_pop(&b) == TRUE ) 
		{
		   _txr_rxr = b;		   		   
		} 
		else 
		{
		   /* Buffer is empty. Turn off TXBL */		   
		   _rxen=1;
		}				
    }

    if(_rxif)
    {           	
    	_rxif=0;
    	Rx_Timeout_MS=7; // 7ms ~3.5 bytes to 4800 baudrate
        rx_push(_txr_rxr);           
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
      _ucr2= _1110_0101;
      _brg = 206;
      _uarte=1;
 //	  BeepXms=500;
}
/****************************************************************************/
void Boost_Timer_Procces(void)
{
	uint8_t i;
	for(i=0;i<4;i++)
	{
	    if(Boost_Timeout[i] != 0)
	   	{    		
	    	Boost_Timeout[i]--;
	    	if(Boost_Timeout[i]==0)
	    	{
	    		if(Oven_Step[i]==STEP_BOOST)
	    		{
	    			Oven_Step[i]=STEP_9;	
	    		}		
	    	}
	   	}
	} 	   	   		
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
		case SYSTEM_LOCK:
			if(Display_Info_Timeout < LOCK_KEY_DISPLAY_TIMEOUT)
			{
				Display_CharacterWrite(DISPLAY_DB1, 'L');
				Display_CharacterWrite(DISPLAY_DB2, 'o');
				Display_DotPointWrite(DISPLAY_DB1,FALSE);						
				Display_DotPointWrite(DISPLAY_DB2,FALSE);			
			}
			else
			{
				Display_Info_Timeout=LOCK_KEY_DISPLAY_TIMEOUT;
				Display_CharacterWrite(DISPLAY_DB1, ' ');
				Display_CharacterWrite(DISPLAY_DB2, ' ');
				Display_DotPointWrite(DISPLAY_DB1,FALSE);						
				Display_DotPointWrite(DISPLAY_DB2,FALSE);
			}
		break;				
	}	
}
/****************************************************************************/
void Decrease_High_Step_Zone(void)
{
	Zone_t zone1,zone2,zone3;
	
	switch(Select_Zone)
	{
		case ZONE1: 
			zone1=ZONE2;
			zone2=ZONE3;
			zone3=ZONE4;
		break;	
		case ZONE2: 
			zone1=ZONE1;
			zone2=ZONE3;
			zone3=ZONE4;
		break;
		case ZONE3: 
			zone1=ZONE1;
			zone2=ZONE2;
			zone3=ZONE4;
		break;
		case ZONE4: 
		default:
			zone1=ZONE1;
			zone2=ZONE2;
			zone3=ZONE3;				
		break;			
	}
	if((Oven_Step[zone1] >= Oven_Step[zone2]) && (Oven_Step[zone1] >= Oven_Step[zone3]))
	{
		Oven_Step[zone1]--;
	}	
	else if((Oven_Step[zone2] >= Oven_Step[zone1]) && (Oven_Step[zone2] >= Oven_Step[zone3]))
	{
		Oven_Step[zone2]--;
	}
	else if((Oven_Step[zone3] >= Oven_Step[zone1]) && (Oven_Step[zone3] >= Oven_Step[zone2]))
	{
		Oven_Step[zone3]--;
	}		
}
/****************************************************************************/
void Power_Limit_Procces(void)
{
	uint8_t i;
	uint16_t power;
	do
	{
		power=0;
		for(i=0;i<4;i++)
		{
			if(Table_Zone[i][Oven_Step[i]] < 20)
			{
				power+=(uint16_t)Table_Zone[i][Oven_Step[i]] * 50;
			}
			else
			{
				power+=((uint16_t)(Table_Zone[i][Oven_Step[i]] - 20) * 100) + 1000;
			}	
		}	
		//DisplayDB_IntNumberWrite(power/100);// TEST
		if(power > POWER_LIMIT)
		{		
			Decrease_High_Step_Zone();
		}
		else
		{
			break;	
		}		
	}while(1);
}
/****************************************************************************/
void Zone_Menu_Procces(Zone_t zone)
{	
	switch(System)
	{
		case SYSTEM_OFF:			
			Display_CharacterWrite(DISPLAY_ZONE(zone), ' ');
			Display_DotPointWrite(DISPLAY_ZONE(zone),FALSE);
			Oven_Step[zone]=STEP_0;
		break;
		case SYSTEM_ON:			
			if(Select_Zone == zone)
			{
				Oven_Step[zone]=Slider_Value;
				if((Show_Time % MENU_SHOW_TIME)<(MENU_SHOW_TIME/2))
				{
					if(Oven_Step[zone] == STEP_BOOST)
					{
						Display_CharacterWrite(DISPLAY_ZONE(zone), 'P');
					}
					else
					{
						Display_IntNumberWrite(DISPLAY_ZONE(zone), Oven_Step[zone]);
					}
				}
				else
				{
					Display_CharacterWrite(DISPLAY_ZONE(zone), ' ');
				}
			}	
			else if(Oven_Step[zone]>STEP_0)
			{
				System_Off_Timeout=0;
				if(Oven_Step[zone] == STEP_BOOST)
				{
					Display_CharacterWrite(DISPLAY_ZONE(zone), 'P');
				}
				else
				{
					Display_IntNumberWrite(DISPLAY_ZONE(zone), Oven_Step[zone]);
				}
			}
			else
			{
				Display_CharacterWrite(DISPLAY_ZONE(zone), '-');
				Display_DotPointWrite(DISPLAY_ZONE(zone),FALSE);									
			}						
		break;	
		case SYSTEM_LOCK:			
			if(Oven_Step[zone]>STEP_0)
			{
				System_Off_Timeout=0;
				if(Oven_Step[zone] == STEP_BOOST)
				{
					Display_CharacterWrite(DISPLAY_ZONE(zone), 'P');
				}
				else
				{
					Display_IntNumberWrite(DISPLAY_ZONE(zone), Oven_Step[zone]);
				}
			}
			else
			{
				Display_CharacterWrite(DISPLAY_ZONE(zone), '-');
				Display_DotPointWrite(DISPLAY_ZONE(zone),FALSE);									
			}
		break;			
		default:
		break;
	}	
}
/****************************************************************************/
uint16_t Calc_CRC16(uint8_t *pData, uint8_t length)
{
    uint8_t j;
    uint16_t reg_crc = 0xFFFF;

    while(length--)
    {
        reg_crc^=*pData++;

        for(j=0;j<8;j++)
        {
            if(reg_crc&0x01)
                reg_crc=(reg_crc>>1)^0xA001;
            else
                reg_crc=reg_crc>>1;
        }
    } 
    return reg_crc;
}
/****************************************************************************/
void Send_Command_Ovens(void)
{
	static uint8_t oven=0;
	uint8_t uart_buffer[9];
	uint16_t crc;
	
	oven++;
	oven%=4;
	
	uart_buffer[0]='T';
	uart_buffer[1]='X';
	uart_buffer[2]='A';
	uart_buffer[3]=':';
	
	uart_buffer[4]=(oven<<6);
	uart_buffer[4]|=Table_Zone[oven][Oven_Step[oven]];
	
	crc=Calc_CRC16(uart_buffer,5);
	
	uart_buffer[5]=(uint8_t)(crc>>8);	
	uart_buffer[6]=(uint8_t)(crc);	
	
	uart_buffer[7]='\r';	
	uart_buffer[8]='\n';
	
	Uart_Send_Buffer(uart_buffer,9);		
}
/****************************************************************************/
void USER_PROGRAM(void)
{	
//-------------------------------
	if(Rx_Done_Flag)
	{
	    Rx_Done_Flag=0;
    	Gelen_Byte=Uart_Get_Buffer(Gelen_Buffer);    	    	    	        				
    	if(Gelen_Buffer[0]== 'R' && Gelen_Buffer[1]== 'X' && Gelen_Buffer[2]== 'A' && Gelen_Buffer[3]== ':')
    	{		    	 
    		BeepXms=50; 
    	}
	}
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
    	Display_Info_Timeout++;
    	Show_Time++;
    	if(Show_Time>MENU_TIMEOUT)
    	{
    		Show_Time=0;
    		Select_Zone=ZONE_NONE;
    	}    	 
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
		Power_Limit_Procces();
    }
    if(TimeEvent.ms_200)
    {
    	TimeEvent.ms_200=0;
    	Send_Command_Ovens();
    }
    if(TimeEvent.sec_1)
    {
    	TimeEvent.sec_1=0;
    	Boost_Timer_Procces();
    	System_Off_Timeout++;
    	if(System_Off_Timeout>SYSTEM_OFF_TIMEOUT)
    	{
    		System_Off_Timeout=0;
    		System=SYSTEM_OFF;	
    	}       	        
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
	if(Key_Value && Pressed_Time == 0 )// tounch keys
	{				
		System_Off_Timeout=0;
		Display_Info_Timeout=0;
		Pressed_Time++;
		if(System==SYSTEM_LOCK)
		{			
			if(Key_Value == KEY_ON_OFF)
			{
				BeepXms=KEY_BEEP_MS;
				System=SYSTEM_OFF;				
			}
		}
		else if(System==SYSTEM_ON)
		{			
			BeepXms=KEY_BEEP_MS;									
			switch(Key_Value)
			{
				case KEY_ON_OFF:					
					System=SYSTEM_OFF;	
					break;
				case KEY_TIMER:
					break;
				case KEY_BOOST:
					Slider_Value=STEP_BOOST;
					if(Select_Zone!=ZONE_NONE)																
					{
					  Boost_Timeout[Select_Zone]=BOOST_TIMER;	
					}
					break;
				case KEY_ZONE1:
						if(Select_Zone==ZONE1)
						{
							Select_Zone=ZONE_NONE;
						}
						else
						{
							Show_Time=0;							
							Select_Zone=ZONE1;
							Slider_Value=Oven_Step[ZONE1];
						}
					break;
				case KEY_ZONE2:
						if(Select_Zone==ZONE2)
						{
							Select_Zone=ZONE_NONE;
						}
						else
						{
							Show_Time=0;
							Select_Zone=ZONE2;
							Slider_Value=Oven_Step[ZONE2];
						}
					break;
				case KEY_ZONE3:
						if(Select_Zone==ZONE3)
						{
							Select_Zone=ZONE_NONE;
						}
						else
						{
							Show_Time=0;
							Select_Zone=ZONE3;
							Slider_Value=Oven_Step[ZONE3];
						}
					break;
				case KEY_ZONE4:
						if(Select_Zone==ZONE4)
						{
							Select_Zone=ZONE_NONE;
						}
						else
						{
							Show_Time=0;
							Select_Zone=ZONE4;
							Slider_Value=Oven_Step[ZONE4];
						}
					break;
				default:
					break;
			}
		}
	}
	if(Key_Value && Pressed_Time != 0 )// pressed keys
	{
		Show_Time=0;
		if((Key_Value == KEY_ON_OFF) && (System==SYSTEM_OFF) && (Pressed_Time == ONOFF_KEY_LONG_PRESS_TIME))
		{
			BeepXms=START_BEEP_MS;
			Select_Zone=ZONE_NONE;
			System=SYSTEM_ON;
		}
		if((Key_Value == KEY_LOCK) && (System!=SYSTEM_OFF) && (Pressed_Time == LOCK_KEY_LONG_PRESS_TIME))		
		{
			BeepXms=KEY_BEEP_MS;
			if(System==SYSTEM_LOCK)
			{
				System=SYSTEM_ON;
			}
			else
			{
				Select_Zone=ZONE_NONE;
				System=SYSTEM_LOCK;	
				Display_Info_Timeout=0;							
			}
		}		
		switch(Key_Value)
		{
			case KEY_S1:
				Slider_Value=0;
				break;
			case KEY_S1|KEY_S2:
				Slider_Value=0;
				break;					
			case KEY_S2:
				Slider_Value=1;
				break;
			case KEY_S2|KEY_S3:
				Slider_Value=2;
				break;					
			case KEY_S3:
				Slider_Value=3;
				break;
			case KEY_S3|KEY_S4:
				Slider_Value=4;
				break;					
			case KEY_S4:
				Slider_Value=5;
				break;
			case KEY_S4|KEY_S5:
				Slider_Value=6;
				break;						
			case KEY_S5:
				Slider_Value=7;
				break;
			case KEY_S5|KEY_S6:
				Slider_Value=8;
				break;					
			case KEY_S6:
				Slider_Value=9;
				break;
			default:
				break;
		}	
	}
//-------------------------------
}
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
