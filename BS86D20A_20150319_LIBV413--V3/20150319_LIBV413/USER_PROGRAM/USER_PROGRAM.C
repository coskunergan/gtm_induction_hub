/*
 *  Demo Project
 *
 *  Created on: Apr 19, 2020
 *
 *  Author: Coskun ERGAN
 */
 
#include  "USER_PROGRAM.H"  

//#define TEST_MODE  

/****************************************************************************/
typedef enum 
{
	SYSTEM_OFF,	
	SYSTEM_ON,	
	SYSTEM_LOCK	
}System_t;

typedef enum 
{
	NO_ERROR=0x00,	
	OVERHEAT=0x01,
	NO_CONNECTION_NTC=0x02,
	NO_CONNECTION_OVEN=0x04,
	IGBT_OVERHEAT=0x08,
	LOW_VOLTAGE=0x10,
	HIGH_VOLTAGE=0x20
}Oven_Error_t;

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
uint8_t MultiKey_Fail_Flag=0;
uint8_t System_Lock_Flag=0;
uint8_t i,j,k;
uint8_t Receive_Buffer[16];
uint8_t Receive_Byte;
uint16_t Oven_Start_Timeout[4]={0};
uint8_t Oven_Communication_Timeout[4]={0};
Oven_Error_t Ovens_Error[4]={0};
uint8_t Show_Version=0;
uint8_t Fan_Stop_Timeout_AB=0;
uint8_t Fan_Stop_Timeout_CD=0;
uint8_t display_test=0;
uint8_t Timer_SetMode_On=0;
uint8_t Timer_SetDisplay_On=0;
uint8_t Timer_Set_Value=0;
uint8_t timer_alarm=0;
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
    Fan_Control_Tick_Ms();
    Refresh_Display();
}
/****************************************************************************/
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
void USER_PROGRAM_INITIAL(void)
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
 
 	  FanSpeed_Control_AB(FAN_OFF);
 	  FanSpeed_Control_CD(FAN_OFF);
 	   
      BeepXms=500;
      
		Display_CharacterWrite(DISPLAY_DB1, '8');
		Display_CharacterWrite(DISPLAY_DB2, '8');
		Display_DotPointWrite(DISPLAY_DB1,TRUE);						
		Display_DotPointWrite(DISPLAY_DB2,TRUE); 	
		Display_CharacterWrite(DISPLAY_ZONE(ZONE1), '8');   
		Display_CharacterWrite(DISPLAY_ZONE(ZONE2), '8');   
		Display_CharacterWrite(DISPLAY_ZONE(ZONE3), '8');   
		Display_CharacterWrite(DISPLAY_ZONE(ZONE4), '8'); 
		Display_DotPointWrite(DISPLAY_ZONE(ZONE1),TRUE);
		Display_DotPointWrite(DISPLAY_ZONE(ZONE2),TRUE);
		Display_DotPointWrite(DISPLAY_ZONE(ZONE3),TRUE);
		Display_DotPointWrite(DISPLAY_ZONE(ZONE4),TRUE);       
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
void Timer_Alarm_Done(uint8_t zone)
{
	if(zone<4)
	{
		Oven_Step[zone] = STEP_0;
		Display_DotPointWrite(DISPLAY_ZONE(zone),FALSE);
	}
	timer_alarm=ALARM_BEEP_TIMEOUT;	
}
/****************************************************************************/
void Timer_Menu_Procces(void)
{
	uint8_t zone=ZONE_NONE,delay;
	
	delay=Get_Elapsed_Time(&zone);
		
	Display_DotPointWrite(DISPLAY_DB1,FALSE);						
	
	if(Show_Version == 1)
	{
		Display_DotPointWrite(DISPLAY_DB2,FALSE);	
		if((Show_Time % 40) < 10)
		{
			Display_CharacterWrite(DISPLAY_DB1, 'H');
			Display_CharacterWrite(DISPLAY_DB2, 'R');	
		}	
		else if(((Show_Time % 40) >= 10) && ((Show_Time % 40) < 20))
		{
			Display_CharacterWrite(DISPLAY_DB1, (HARDWARE_VERSION/10)+'0');
			Display_CharacterWrite(DISPLAY_DB2, (HARDWARE_VERSION%10)+'0');	
			Display_DotPointWrite(DISPLAY_DB1,TRUE);		
		}	
		else if(((Show_Time % 40) >= 20) && ((Show_Time % 40) < 30))
		{
			Display_CharacterWrite(DISPLAY_DB1, 'S');
			Display_CharacterWrite(DISPLAY_DB2, 'R');	
		}	
		else if((Show_Time % 40) >= 30)
		{
			Display_CharacterWrite(DISPLAY_DB1, (SOFTWARE_VERSION/10)+'0');
			Display_CharacterWrite(DISPLAY_DB2, (SOFTWARE_VERSION%10)+'0');	
			Display_DotPointWrite(DISPLAY_DB1,TRUE);		
		}
		if(Show_Time == 40)												
		{
		 	Show_Time = 0;		
		}
		Display_DotPointWrite(DISPLAY_DB2,FALSE);	
	}
	else if((Ovens_Error[ZONE1] & NO_CONNECTION_NTC)
	|| (Ovens_Error[ZONE2] & NO_CONNECTION_NTC)
	|| (Ovens_Error[ZONE3] & NO_CONNECTION_NTC)
	|| (Ovens_Error[ZONE4] & NO_CONNECTION_NTC))
	{
		Display_DotPointWrite(DISPLAY_DB2,FALSE);	
		Display_CharacterWrite(DISPLAY_DB1, 'F');
		Display_CharacterWrite(DISPLAY_DB2, '3');					
	}
	else if(MultiKey_Fail_Flag)
	{
		Display_DotPointWrite(DISPLAY_DB2,FALSE);	
		if((Show_Time % MENU_SHOW_TIME)<(MENU_SHOW_TIME/2))
		{
			Display_CharacterWrite(DISPLAY_DB1, 'E');
			Display_CharacterWrite(DISPLAY_DB2, 'R');		
		}	
		else
		{
			Display_CharacterWrite(DISPLAY_DB1, '0');
			Display_CharacterWrite(DISPLAY_DB2, '3');			
		}				
	}
	else if((delay != 0) || (Timer_SetDisplay_On == 1) || (timer_alarm != 0))
	{
		if((Timer_SetDisplay_On == 1) || (timer_alarm != 0))
		{
			if((Show_Time % MENU_SHOW_TIME)<(MENU_SHOW_TIME/2))
			{
				if(Timer_SetDisplay_On == 1)
				{
					DisplayDB_IntNumberWrite(Timer_Set_Value);				
				}
				else
				{
					DisplayDB_IntNumberWrite(delay);					
				}
			}	
			else
			{
				Display_CharacterWrite(DISPLAY_DB1, ' ');
				Display_CharacterWrite(DISPLAY_DB2, ' ');						
			}	
		}
		else
		{
			DisplayDB_IntNumberWrite(delay);
			if(zone<4)		
			{			
				if((Show_Time % MENU_SHOW_TIME)<(MENU_SHOW_TIME/2))
				{
					Display_DotPointWrite(DISPLAY_ZONE(zone),FALSE);
				}	
				else
				{
					Display_DotPointWrite(DISPLAY_ZONE(zone),TRUE);			
				}	
			}
			else
			{
				if((Show_Time % MENU_SHOW_TIME)<(MENU_SHOW_TIME/2))
				{
					Display_DotPointWrite(DISPLAY_DB2,FALSE);
				}	
				else
				{
					Display_DotPointWrite(DISPLAY_DB2,TRUE);		
				}		
			}						
		}	
	}
	else
	{
		Display_DotPointWrite(DISPLAY_DB2,FALSE);	
		switch(System)
		{
			case SYSTEM_OFF:			
			case SYSTEM_ON:
				Display_CharacterWrite(DISPLAY_DB1, ' ');
				Display_CharacterWrite(DISPLAY_DB2, ' ');					
			break;
			case SYSTEM_LOCK:				
				if(Display_Info_Timeout < LOCK_KEY_DISPLAY_TIMEOUT)
				{
					Display_CharacterWrite(DISPLAY_DB1, 'L');
					Display_CharacterWrite(DISPLAY_DB2, 'o');			
				}			
				else
				{
					Display_Info_Timeout=LOCK_KEY_DISPLAY_TIMEOUT;
					Display_CharacterWrite(DISPLAY_DB1, ' ');
					Display_CharacterWrite(DISPLAY_DB2, ' ');
				}
			break;				
		}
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
	uint8_t display_char[2];
	switch(System)
	{
		case SYSTEM_OFF:
			Oven_Step[zone]=STEP_0;
			Display_DotPointWrite(DISPLAY_ZONE(zone),FALSE);
			if(Ovens_Error[zone])
			{
				Timer_Set(0, zone);
				Timer_Set(0, ZONE_NONE);  				
				switch(Ovens_Error[zone])
				{
					case NO_CONNECTION_OVEN:
						display_char[0]='F';
						display_char[1]='1';
					break;
					case NO_CONNECTION_NTC:
						display_char[0]='E';
						display_char[1]='E';
					break;					
					case OVERHEAT:
						display_char[0]='H';
						display_char[1]='H';					
					break;
					default:
						display_char[0]='E';
						display_char[1]='R';
					break;	
				}
				if((Show_Time % MENU_SHOW_TIME)<(MENU_SHOW_TIME/2))
				{
					Display_CharacterWrite(DISPLAY_ZONE(zone), display_char[0]);
				}
				else
				{			
					Display_CharacterWrite(DISPLAY_ZONE(zone), display_char[1]);
				}				
			}
			else
			{					
				Display_CharacterWrite(DISPLAY_ZONE(zone), ' ');				
			}
		break;
		case SYSTEM_LOCK:
		case SYSTEM_ON:			
			//-----------------------
			if(Timer_SetMode_On==1)
			{
				if(Select_Zone==ZONE_NONE)
				{
					Timer_SetDisplay_On=1;
					Timer_Set_Value=DEFAULT_TIME_VALUE;	
				}
				else if(Oven_Step[Select_Zone] > STEP_0)
				{
					Timer_SetDisplay_On=1;
					Timer_Set_Value=DEFAULT_TIME_VALUE;	
				}							
			}
			if(Timer_SetDisplay_On == 1)
			{				
				if(Select_Zone==ZONE_NONE)
				{
					Timer_Set((uint16_t)Timer_Set_Value, Select_Zone);
					if(Timer_Set_Value)
					{
						Display_DotPointWrite(DISPLAY_DB2,TRUE);
					}
					else
					{
						Display_DotPointWrite(DISPLAY_DB2,FALSE);	
					}
				}
				else if(Oven_Step[Select_Zone] > STEP_0)
				{
					Timer_Set((uint16_t)Timer_Set_Value, Select_Zone);
					if(Timer_Set_Value)
					{
						Display_DotPointWrite(DISPLAY_ZONE(Select_Zone),TRUE);	
					}
					else
					{
						Display_DotPointWrite(DISPLAY_ZONE(Select_Zone),FALSE);		
					}
				}
			}									
			//-----------------------
			#ifndef TEST_MODE
			Oven_Communication_Timeout[zone]++;
			#endif
			if(Oven_Communication_Timeout[zone] > OVEN_COMMUNICATION_TIMEOUT)
			{
				Oven_Communication_Timeout[zone] = OVEN_COMMUNICATION_TIMEOUT;	
				Ovens_Error[zone]|=NO_CONNECTION_OVEN;							
				Oven_Step[zone]=STEP_0;
			}		
			if(Ovens_Error[zone])
			{	
				Timer_Set(0, zone);
				Timer_Set(0, ZONE_NONE);  
				Display_DotPointWrite(DISPLAY_ZONE(zone),FALSE);				
				Oven_Step[zone]=STEP_0;
				switch(Ovens_Error[zone])
				{
					case NO_CONNECTION_OVEN:
						display_char[0]='F';
						display_char[1]='1';
					break;
					case NO_CONNECTION_NTC:
						display_char[0]='E';
						display_char[1]='E';
					break;					
					case OVERHEAT:
						display_char[0]='H';
						display_char[1]='H';																	
					break;
					default:
						display_char[0]='E';
						display_char[1]='R';
					break;	
				}
				if((Show_Time % MENU_SHOW_TIME)<(MENU_SHOW_TIME/2))
				{
					Display_CharacterWrite(DISPLAY_ZONE(zone), display_char[0]);
				}
				else
				{			
					Display_CharacterWrite(DISPLAY_ZONE(zone), display_char[1]);
				}
			}
			else if(Select_Zone == zone)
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
			else if(Oven_Step[zone] > STEP_0)
			{							
				#ifndef TEST_MODE
				Oven_Start_Timeout[zone]++;				
				#endif
				if(Oven_Start_Timeout[zone] > OVEN_START_TIMEOUT)
				{
					Timer_Set(0, zone);
					Display_DotPointWrite(DISPLAY_ZONE(zone),FALSE);						
					if(Oven_Start_Timeout[zone] > OVEN_EXIT_TIMEOUT)
					{
						Oven_Start_Timeout[zone]=0;	
						Oven_Step[zone]=STEP_0;
					}
					if((Show_Time % MENU_SHOW_TIME)<(MENU_SHOW_TIME/2))
					{
						Display_CharacterWrite(DISPLAY_ZONE(zone), 'U');
					}
					else
					{			
						Display_CharacterWrite(DISPLAY_ZONE(zone), '_');
					}
				}
				else if(Oven_Step[zone] == STEP_BOOST)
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
				Oven_Start_Timeout[zone]=0;
				Display_CharacterWrite(DISPLAY_ZONE(zone), '-');												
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
	
	if(oven > 3)
	{
		oven=0;	
		return;
	}	
	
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
	
	oven++;			
}
/****************************************************************************/
void Receive_Packet_Handle(Zone_t zone)
{
   	Ovens_Error[zone]=NO_ERROR;
   	Oven_Communication_Timeout[zone]=0;
   	if(Receive_Buffer[4]&0x3F)
   	{
   		Oven_Start_Timeout[zone]=0;
   	}   
   	if(Receive_Buffer[4]&0x08)
	{
		Ovens_Error[zone]|=OVERHEAT;
		if(zone == ZONE1 || zone == ZONE2)
		{
			Fan_Stop_Timeout_AB=10;	
			FanSpeed_Control_AB(FAN_MAX);  				    		
		}
		else
		{
			Fan_Stop_Timeout_CD=10;	
			FanSpeed_Control_CD(FAN_MAX);  	
		}
	}				     		
    if(Receive_Buffer[5]&0x40)
	{
		Ovens_Error[zone]|=NO_CONNECTION_NTC;
	}
}
/****************************************************************************/
void Get_Command_Ovens(void)
{
	uint16_t crc;
    Receive_Byte=Uart_Get_Buffer(Receive_Buffer);   
    if(Receive_Byte==11)
    {
    	crc=Calc_CRC16(Receive_Buffer,7);    	
    	if(	(Receive_Buffer[7]==(uint8_t)(crc>>8)) && (Receive_Buffer[8]==(uint8_t)(crc)))
    	{
		    if(Receive_Buffer[0]== 'R' && Receive_Buffer[1]== 'X' && Receive_Buffer[2]== 'A' && Receive_Buffer[3]== ':')
		    {		    	 
		     	switch(Receive_Buffer[4] & 0xC0) 
		     	{		     	
		     		case 0x40: 
						Receive_Packet_Handle(ZONE1);
		     		break;		     		
		     		case 0xC0:
						Receive_Packet_Handle(ZONE2);			     			     		
		     		break;		     		
		     		case 0x80:
						Receive_Packet_Handle(ZONE3);			     			     		
		     		break;		     		
		     		case 0x00:
						Receive_Packet_Handle(ZONE4);						    			     		  		
		     		break;		     				     				     		
		     	}		    
		    }
    	}
    }	
}
/****************************************************************************/
void USER_PROGRAM(void)
{	
	if(display_test==0)
	{		
		if(TimeEvent.sec_1)
		{
			display_test=1;	
		}
		return;		
	}
	if(Rx_Done_Flag)
	{
		Rx_Done_Flag=0;
		Get_Command_Ovens();
	}
    if(TimeEvent.ms_10)
    {
    	TimeEvent.ms_10=0;    	
    }
    if(TimeEvent.ms_100)
    {
    	TimeEvent.ms_100=0;
    	Display_Info_Timeout++;    	
    	if(Show_Time>MENU_TIMEOUT)
    	{
    		Show_Time=0;
    		Timer_SetDisplay_On=0;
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
		Timer_SetMode_On=0;
		Show_Time++;
    }
    if(TimeEvent.ms_200)
    {
    	TimeEvent.ms_200=0;
    	Send_Command_Ovens();
    }
    if(TimeEvent.sec_1)
    {
    	TimeEvent.sec_1=0;
		if(timer_alarm != 0)
		{
			timer_alarm--;
			BeepXms=ALARM_BEEP_MS;
		}    	
    	Boost_Timer_Procces();
    	Timer_Second_Procces();
    	#ifndef TEST_MODE
    	System_Off_Timeout++;
    	#endif
    	if(System_Off_Timeout>SYSTEM_OFF_TIMEOUT)
    	{
    		System_Off_Timeout=0;
    		if(System==SYSTEM_ON || System== SYSTEM_LOCK)
    		{
    			System=SYSTEM_OFF;						
				Timer_Set(0, ZONE_NONE);    				
    		}
    		else
    		{    	    		
    			Relay_Zero();
    		}
    	}       	        
    	if(Fan_Stop_Timeout_AB==0)
    	{
	    	switch(Oven_Step[ZONE1]|Oven_Step[ZONE2])    		
	    	{
	    		case 0:	
	    		FanSpeed_Control_AB(FAN_OFF);	
	    		break;
	    		case 1:
	    		case 2:  	 
	    		Fan_Stop_Timeout_AB=3;		
	    		FanSpeed_Control_AB(FAN_SILENCE);
	    		break;
	    		case 3:
	    		case 4:
	    		Fan_Stop_Timeout_AB=5;  	    		
	    		FanSpeed_Control_AB(FAN_LOW);
	    		break;   
	    		case 5:
	    		case 6:   	    		
	    		case 7:
	    		Fan_Stop_Timeout_AB=10; 
	    		FanSpeed_Control_AB(FAN_MID);
	    		break;    		
	    		case 8:  
	    		default: 	    	
	    		Fan_Stop_Timeout_AB=10;	
	    		FanSpeed_Control_AB(FAN_MAX);    		
	    		break;    		 		
	    	}  
    	} 
    	else
    	{
    		Fan_Stop_Timeout_AB--;
    	}    
    	if(Fan_Stop_Timeout_CD==0)
    	{
	    	switch(Oven_Step[ZONE3]|Oven_Step[ZONE4])    		
	    	{
	    		case 0:	
	    		FanSpeed_Control_CD(FAN_OFF);	
	    		break;
	    		case 1:
	    		case 2:  	 
	    		Fan_Stop_Timeout_CD=3;		
	    		FanSpeed_Control_CD(FAN_SILENCE);
	    		break;
	    		case 3:
	    		case 4:
	    		Fan_Stop_Timeout_CD=5;  	    		
	    		FanSpeed_Control_CD(FAN_LOW);
	    		break;   
	    		case 5:
	    		case 6:   	    		
	    		case 7:
	    		Fan_Stop_Timeout_CD=10; 
	    		FanSpeed_Control_CD(FAN_MID);
	    		break;    		
	    		case 8:  
	    		default: 	    	
	    		Fan_Stop_Timeout_CD=10;	
	    		FanSpeed_Control_CD(FAN_MAX);    		
	    		break;    		 		
	    	}  
    	} 
    	else
    	{
    		Fan_Stop_Timeout_CD--;
    	}       	
    }
//------------------------------- 
	if(SCAN_CYCLEF) // 10ms
	{
		GET_KEY_BITMAP();
		Key_Value=0;
		MultiKey_Fail_Flag=0;
		Show_Version=0;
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
				Timer_Set(0, ZONE1);					
				Timer_Set(0, ZONE2);					
				Timer_Set(0, ZONE3);					
				Timer_Set(0, ZONE4);					
				Timer_Set(0, ZONE_NONE);					
			}
		}
		else if(System==SYSTEM_ON)
		{			
			Relay_Pull();
			BeepXms=KEY_BEEP_MS;									
			switch(Key_Value)
			{
				case KEY_ON_OFF:					
					System=SYSTEM_OFF;	
					Timer_Set(0, ZONE1);					
					Timer_Set(0, ZONE2);					
					Timer_Set(0, ZONE3);					
					Timer_Set(0, ZONE4);					
					Timer_Set(0, ZONE_NONE);					
					break;
				case KEY_TIMER:
					if(timer_alarm != 0)
					{
						timer_alarm=0;
					}
					else if(Timer_SetDisplay_On==0)
					{
						Timer_SetMode_On=1;				
					}
					else
					{
						Timer_SetDisplay_On=0;
						Select_Zone=ZONE_NONE;									
					}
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
							Timer_SetDisplay_On=0;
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
							Timer_SetDisplay_On=0;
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
							Timer_SetDisplay_On=0;							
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
							Timer_SetDisplay_On=0;							
						}
						else
						{
							Show_Time=0;
							Select_Zone=ZONE4;
							Slider_Value=Oven_Step[ZONE4];
						}
					break;
			case KEY_S1:
				if(Timer_Set_Value)
				{
					Timer_Set_Value--;
				}		
				break;			
			case KEY_S6:
				if(Timer_Set_Value<99)
				{
					Timer_Set_Value++;
				}					
				default:
					break;
			}			
		}
		timer_alarm=0;
	}
	if(Key_Value && Pressed_Time != 0 )// pressed keys
	{
		for(j=i=0;i<16;i++)
		{
			if((Key_Value >> i) & 0x1);
			{
				j++;	
			}	
		}
		if(((KEY_S1 | KEY_S6) == Key_Value) && (System==SYSTEM_OFF) && (Pressed_Time > VERSION_SHOW_LONG_PRESS_TIME)) 
		{
			Show_Version=1;	
		}	
		else if((j>1) && (Pressed_Time > MULTI_KEY_FAIL_TIME))
		{
			MultiKey_Fail_Flag=1;
			BeepXms=KEY_BEEP_MS;
			Oven_Step[ZONE1]=Oven_Step[ZONE2]=Oven_Step[ZONE3]=Oven_Step[ZONE4]=STEP_0;
		}
		else
		{
			Show_Version=0;
			Show_Time=0;		
		}						
		if((Key_Value == KEY_ON_OFF) && (System==SYSTEM_OFF) && (Pressed_Time == ONOFF_KEY_LONG_PRESS_TIME))
		{
			Relay_Pull();
			BeepXms=START_BEEP_MS;
			Select_Zone=ZONE_NONE;
			if(System_Lock_Flag)
			{
				System=SYSTEM_LOCK;	
			}
			else
			{
				System=SYSTEM_ON;	
			}
		}
		if((Key_Value == KEY_LOCK) && (System!=SYSTEM_OFF) && (Pressed_Time == LOCK_KEY_LONG_PRESS_TIME))		
		{
			BeepXms=KEY_BEEP_MS;
			if(System==SYSTEM_LOCK)
			{
				System=SYSTEM_ON;
				System_Lock_Flag=0;
			}
			else
			{
				Select_Zone=ZONE_NONE;
				System=SYSTEM_LOCK;	
				Display_Info_Timeout=0;							
				System_Lock_Flag=1;
			}
		}
		if(Timer_SetDisplay_On==1)
		{
			if((System!=SYSTEM_OFF) && (Pressed_Time == TIMER_LONG_PRESS_TIME))
			{
				Pressed_Time-=5;				
				if(Key_Value == KEY_S1)
				{
					if(Timer_Set_Value>=10)
					{
						BeepXms=KEY_BEEP_MS;
						Timer_Set_Value-=10;	
					}
					else 
					{
						Timer_Set_Value=0;								
					}
				}
				else if(Key_Value == KEY_S6)
				{
					if(Timer_Set_Value<=89)
					{
						BeepXms=KEY_BEEP_MS;
						Timer_Set_Value+=10;	
					}
					else
					{
						Timer_Set_Value=99;								
					}	
				}
				
			}
		}
		else
		{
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
			if((Slider_Value==0) && (Select_Zone != ZONE_NONE))
			{
				Timer_Set(0, Select_Zone);	
				Display_DotPointWrite(DISPLAY_ZONE(Select_Zone),FALSE);	
			}
		}	
	}
//-------------------------------
}
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
