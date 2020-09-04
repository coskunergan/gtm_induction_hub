/*
 *  GTM IND Project
 *
 *  Created on: Apr 19, 2020
 *
 *  Author: Coskun ERGAN
 */
 
#include  "USER_PROGRAM.H"  

/****************************************************************************/

uint16_t Key_Value=0;
uint8_t Slider_Value=0;
System_t System=SYSTEM_OFF;
Zone_t Select_Zone=ZONE_NONE;
OvenStep_t Oven_Step[4]={STEP_0};
Global_Flag_t Flag;
Oven_Error_t Ovens_Error[4]={0};
uint16_t Oven_Start_Timeout[4]={0};
uint8_t Oven_Communication_Timeout[4]={0};
FlagStatus_t Zone_NoPan_Flag[4]={0};
uint8_t Display_Show_Char[NUMBEROFDISPLAY][2];
FlagStatus_t Display_Show_Point[NUMBEROFDISPLAY][2];
uint8_t Version_Show=0;
uint8_t Timer_Set_Value=0;
uint8_t Alarm_Repeat_Counter=0;
const uint8_t Table_Zone[4][11]={
						{POWER_TABLE_ZONE1},
						{POWER_TABLE_ZONE2},
						{POWER_TABLE_ZONE3},
						{POWER_TABLE_ZONE4},
						};		
uint8_t Receive_Buffer[16];
uint8_t Receive_Byte;	
uint8_t Zone_Reduction[4]={0,0,0,0};
const uint8_t Power_Reduction_Table[4][2]={POWER_REDUCTION_TABLE};							
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
void System_Shutdown(void)
{
	System=SYSTEM_OFF;		
	Flag.Select_Timer_Display=RESET;
	Flag.Bridge_AB=RESET;
	Flag.Bridge_CD=RESET;
	Select_Zone=ZONE_NONE;
	Stop_Timer(ZONE1_ALARM_TIMER);
	Stop_Timer(ZONE2_ALARM_TIMER);
	Stop_Timer(ZONE3_ALARM_TIMER);
	Stop_Timer(ZONE4_ALARM_TIMER);
	Stop_Timer(FREE_ALARM_TIMER);
	Inflow_Shutdown();
	Start_Timer(DISPLAY_CLEAR_TIMER,0);
}
/****************************************************************************/
void Time_Display_Procces(void)
{
	uint16_t temp,delay;
	uint8_t i,zone;	

	if(Is_Timer_Active(DISPLAY_CLEAR_TIMER)==RESET)
	{
		Display_Show_Char[DISPLAY_5][0]=Display_Show_Char[DISPLAY_5][1]=' ';
		Display_Show_Char[DISPLAY_6][0]=Display_Show_Char[DISPLAY_6][1]=' ';
		Display_Show_Point[DISPLAY_5][0]=Display_Show_Point[DISPLAY_5][1]=RESET;
		Display_Show_Point[DISPLAY_6][0]=Display_Show_Point[DISPLAY_6][1]=RESET;				
	}
	if(Flag.Inflow_Setable==RESET)
	{
		if(Flag.Select_Timer_Display==SET)
		{
			if(Timer_Set_Value)
			{
				Start_Timer(ZONE1_ALARM_TIMER+Select_Zone, _SEC((uint16_t)(Timer_Set_Value)*60));			
			}
			else
			{		
				Stop_Timer(ZONE1_ALARM_TIMER+Select_Zone);							
			}
			Display_Show_Char[DISPLAY_5][0]=((Timer_Set_Value/10)%10)+'0';		
			Display_Show_Char[DISPLAY_5][1]=' ';
			Display_Show_Char[DISPLAY_6][0]= (Timer_Set_Value%10)+'0';
			Display_Show_Char[DISPLAY_6][1]=' ';		
		}
		else
		{
			delay=0xFFFF;
			zone=0xFF;
			for(i=0;i<5;i++)// find to small elapsed time.
			{	
				if(Is_Timer_Active(ZONE1_ALARM_TIMER+i)==SET)
				{
					temp=Get_Timer_Elapsed(ZONE1_ALARM_TIMER+i);
					if(4>i)
					{
						Display_Show_Point[i][0]=Display_Show_Point[i][1]=SET;
					}
					else
					{
						Start_Timer(SYSTEM_OFF_TIMER,SYSTEM_OFF_TIMEOUT); // shift for alarm.
						Display_Show_Point[DISPLAY_6][0]=Display_Show_Point[DISPLAY_6][1]=SET;
					}		
					if(temp < delay)
					{
						delay=temp;
						zone = i;
					}						
				}
				else
				{
					if(4>i)
					{
						Display_Show_Point[i][0]=Display_Show_Point[i][1]=RESET;
					}
					else
					{
						Display_Show_Point[DISPLAY_6][0]=Display_Show_Point[DISPLAY_6][1]=RESET;
					}
				}					
			}
			if(zone != 0xFF)
			{
				switch(zone)
				{
					case ZONE1:
						Display_Show_Point[ZONE1][1]=RESET;		
					break;	
					case ZONE2:
						Display_Show_Point[ZONE2][1]=RESET;				
					break;
					case ZONE3:
						Display_Show_Point[ZONE3][1]=RESET;				
					break;
					case ZONE4:
						Display_Show_Point[ZONE4][1]=RESET;				
					break;
					default:
						Display_Show_Point[DISPLAY_6][1]=RESET;			
					break;								
				}
				delay+=600;
				Display_Show_Char[DISPLAY_5][0]=Display_Show_Char[DISPLAY_5][1]=((delay/6000)%10)+'0';		
				Display_Show_Char[DISPLAY_6][0]=Display_Show_Char[DISPLAY_6][1]=((delay/600)%10) +'0';		
			}
		}	
	}	
	if(Alarm_Repeat_Counter)
	{
		Display_Show_Char[DISPLAY_5][0]='0';
		Display_Show_Char[DISPLAY_6][0]='0';
		Display_Show_Char[DISPLAY_5][1]=' ';
		Display_Show_Char[DISPLAY_6][1]=' ';				
	}						
    if((Ovens_Error[ZONE1] & NO_CONNECTION_NTC)
	|| (Ovens_Error[ZONE2] & NO_CONNECTION_NTC)
	|| (Ovens_Error[ZONE3] & NO_CONNECTION_NTC)
	|| (Ovens_Error[ZONE4] & NO_CONNECTION_NTC))
	{
		Display_Show_Char[DISPLAY_5][0]=Display_Show_Char[DISPLAY_5][1]='F';
		Display_Show_Char[DISPLAY_6][0]=Display_Show_Char[DISPLAY_6][1]='3';
		Display_Show_Point[DISPLAY_5][0]=Display_Show_Point[DISPLAY_5][1]=RESET;
		Display_Show_Point[DISPLAY_6][0]=Display_Show_Point[DISPLAY_6][1]=RESET;					
	}
	else if((Key_Value) && (System == SYSTEM_LOCK))
	{
		Start_Timer(DISPLAY_CLEAR_TIMER,KEY_LOCK_DISPLAY_TIMEOUT); 			
		Display_Show_Char[DISPLAY_5][0]=Display_Show_Char[DISPLAY_5][1]='L';
		Display_Show_Char[DISPLAY_6][0]=Display_Show_Char[DISPLAY_6][1]='o';
		Display_Show_Point[DISPLAY_5][0]=Display_Show_Point[DISPLAY_5][1]=RESET;
		Display_Show_Point[DISPLAY_6][0]=Display_Show_Point[DISPLAY_6][1]=RESET;
	}	
	Display_CharacterWrite(DISPLAY_DB1, Display_Show_Char[DISPLAY_5][Flag.Display_Flip]);
	Display_DotPointWrite(DISPLAY_DB1,Display_Show_Point[DISPLAY_5][Flag.Display_Flip]);
	Display_CharacterWrite(DISPLAY_DB2, Display_Show_Char[DISPLAY_6][Flag.Display_Flip]);
	Display_DotPointWrite(DISPLAY_DB2,Display_Show_Point[DISPLAY_6][Flag.Display_Flip]);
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
void Zone_Procces(Zone_t zone)
{			
	if(Ovens_Error[zone])
	{			
		Oven_Step[zone]=STEP_0;	
		switch(Ovens_Error[zone])
		{
			case NO_CONNECTION_OVEN:
				Display_Show_Char[zone][0]='F';
				Display_Show_Char[zone][1]='1';
			break;
			case NO_CONNECTION_NTC:
				Display_Show_Char[zone][0]='E';
				Display_Show_Char[zone][1]='E';
			break;					
			case OVERHEAT:
				Display_Show_Char[zone][0]='H';
				Display_Show_Char[zone][1]='H';				
			break;
			default:
				Display_Show_Char[zone][0]='E';
				Display_Show_Char[zone][1]='R';
			break;	
		}
		Display_Show_Point[zone][0]=Display_Show_Point[zone][1]=RESET;
	}
	else if(System == SYSTEM_ON || System == SYSTEM_LOCK)
	{		
		if(Flag.Bridge_AB==SET && zone==ZONE1)
		{
			Display_Show_Char[zone][0]='n';
			Display_Show_Char[zone][1]='n';	
			Oven_Step[ZONE1]=Oven_Step[ZONE2];
		}	
		else if(Flag.Bridge_CD==SET && zone==ZONE3)
		{
			Display_Show_Char[zone][0]='n';
			Display_Show_Char[zone][1]='n';	
			Oven_Step[ZONE3]=Oven_Step[ZONE4];
		}			
		else if(Select_Zone == zone)
		{			
			if(Flag.Select_Timer_Display==RESET)
			{
				Oven_Step[zone]=Slider_Value;
			}
			if(Oven_Step[zone] == STEP_B)
			{
				Display_Show_Char[zone][0]='P';
			}
			else
			{
				Display_Show_Char[zone][0]=Oven_Step[zone] + '0';
			}
			Display_Show_Char[zone][1]=' ';					
		}	
		else if(Oven_Step[zone] > STEP_0)
		{		
			Start_Timer(SYSTEM_OFF_TIMER,SYSTEM_OFF_TIMEOUT);			
			if(Zone_NoPan_Flag[zone]==SET)		
			{		
				Display_Show_Char[zone][0]='U';
				Display_Show_Char[zone][1]='_';	
			}
			else								
			{
				if(Oven_Step[zone]==STEP_B)
				{
					Display_Show_Char[zone][0]=Display_Show_Char[zone][1]='P';	
				}
				else
				{
					Display_Show_Char[zone][0]=Display_Show_Char[zone][1]=Oven_Step[zone] + '0';
				}
				if(Is_Timer_Active(ZONE1_PAN_TIMER + zone)==RESET)
				{
					Start_Timer(ZONE1_PAN_TIMER + zone, PAN_TIMEOUT); 
				}
			}
		}
		else
		{
			Stop_Timer(ZONE1_PAN_TIMER + zone);
			Zone_NoPan_Flag[zone]=RESET;
			Display_Show_Char[zone][0]=Display_Show_Char[zone][1]='-';												
		}						
	}	
	else //if(System == SYSTEM_OFF)
	{
		Oven_Step[zone] = STEP_0;
		Display_Show_Char[zone][0]=' ';
		Display_Show_Char[zone][1]=' ';
		Display_Show_Point[zone][0]=Display_Show_Point[zone][1]=RESET;
		Stop_Timer(ZONE1_PAN_TIMER + zone);
		Zone_NoPan_Flag[zone]=RESET;
	}	
	Display_CharacterWrite(DISPLAY_ZONE(zone), Display_Show_Char[zone][Flag.Display_Flip]);
	Display_DotPointWrite(DISPLAY_ZONE(zone),Display_Show_Point[zone][Flag.Display_Flip]);
}
/****************************************************************************/
void Send_Command_Uart(void)
{
	static uint8_t oven=0;
	uint8_t temp;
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
		
	//00 -> zone3
	//01 -> zone1
	//10 -> zone4
	//11 -> zone2
	switch(oven)
	{
		case ZONE1:
			uart_buffer[4]=0x40;
		break;	
		case ZONE2:
			uart_buffer[4]=0xC0;
		break;
		case ZONE3:
			uart_buffer[4]=0x00;
		break;
		case ZONE4:
			uart_buffer[4]=0x80;
		break;
		default:
		break;
	}
	temp=Table_Zone[oven][Oven_Step[oven]];
	if((Zone_Reduction[oven] == 0) && (temp > Zone_Reduction[oven]))
	{
		if(Is_Timer_Active(ZONE1_POWER_REDUCTION_TIMER+oven)==RESET)
		{
			Start_Timer(ZONE1_POWER_REDUCTION_TIMER+oven,POWER_REDUCTION_TIMEOUT);		
		}	
	}
	if(Zone_Reduction[oven] > 0)
	{
		if(temp > Zone_Reduction[oven])
		{
			temp=Zone_Reduction[oven];
		}
	}
	uart_buffer[4]|=temp;
	crc=Calc_CRC16(uart_buffer,5);
	
	uart_buffer[5]=(uint8_t)(crc>>8);	
	uart_buffer[6]=(uint8_t)(crc);	
	
	uart_buffer[7]='\r';	
	uart_buffer[8]='\n';
	
	Uart_Send_Buffer(uart_buffer,9);
	
#ifdef CN4_LED_PWM    
	if(Oven_Step[oven])
	{
		Led_Pwm_Set(oven,1);
	}
	else
	{
		Led_Pwm_Set(oven,0);	
	}
#endif 	
	oven++;			
}
/****************************************************************************/
void Receive_Packet_Handle(Zone_t zone)
{
   	Ovens_Error[zone]=NO_ERROR;      	
   	Start_Timer(ZONE1_COMMUNICATIN_TIMER + zone,ZONE_COMMUNICATIN_TIMEOUT);   	   	
   	if(Receive_Buffer[4]&0x3F)
   	{
   		Zone_NoPan_Flag[zone]=RESET;
		Start_Timer(ZONE1_PAN_TIMER + zone, PAN_TIMEOUT); 
		if(Flag.Bridge_AB==SET && zone==ZONE1)
		{
			Zone_NoPan_Flag[ZONE2]=RESET;
			Start_Timer(ZONE2_PAN_TIMER, PAN_TIMEOUT); 
		}		
		if(Flag.Bridge_CD==SET && zone==ZONE3)
		{
			Zone_NoPan_Flag[ZONE4]=RESET;
			Start_Timer(ZONE4_PAN_TIMER, PAN_TIMEOUT); 			
		}		
   	}   
   	if(Receive_Buffer[4]&0x08)
	{
		Ovens_Error[zone]|=OVERHEAT;
	}				     		
    if(Receive_Buffer[5]&0x40)
	{
		Ovens_Error[zone]|=NO_CONNECTION_NTC; 
	}
	if(zone == ZONE1 || zone == ZONE2)
	{
		#ifdef FAN_SWAP_ACTIVE
	   		Add_CD_Fan_Totalizer(Receive_Buffer[4]&0x3F);		    		
		#else
			Add_AB_Fan_Totalizer(Receive_Buffer[4]&0x3F);			    		
		#endif	   	
	}
	else
	{
		#ifdef FAN_SWAP_ACTIVE
	   		Add_AB_Fan_Totalizer(Receive_Buffer[4]&0x3F);
		#else
			Add_CD_Fan_Totalizer(Receive_Buffer[4]&0x3F);			    		
		#endif	   		
	}	
}
/****************************************************************************/
void Procces_Uart_Received(void)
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
		    	//01 -> zone1  	 
		    	//11 -> zone2
		    	//00 -> zone3				
				//10 -> zone4				
		     	switch(Receive_Buffer[4] & 0xC0) 
		     	{		     	
		     		case 0x40: 
						Receive_Packet_Handle(ZONE1);
		     		break;		     		
		     		case 0xC0:
						Receive_Packet_Handle(ZONE2);			     			     		
		     		break;		     		
		     		case 0x00:
						Receive_Packet_Handle(ZONE3);			     			     		
		     		break;		     		
		     		case 0x80:
						Receive_Packet_Handle(ZONE4);						    			     		  		
		     		break;		     				     				     		
		     	}		    
		    }
    	}
    }
}
/****************************************************************************/
void Zone_State_Procces(void)
{	
	Zone_Procces(ZONE1);
	Zone_Procces(ZONE2);
	Zone_Procces(ZONE3);
	Zone_Procces(ZONE4);
}
/****************************************************************************/
void Key_Procces(void)
{
	uint8_t i,j;
	
	if(SCAN_CYCLEF) // 10ms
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
	//-------------------
	if(Key_Value == 0)
	{
		if(Flag.First_Pressed==SET) // Key Release !
		{
			Flag.First_Pressed=RESET;
			Alarm_Repeat_Counter=0;
		}
		Stop_Timer(KEY_LONG_PRESS_TIMER);	
		Stop_Timer(MULTI_KEY_PRESS_TIMER);								
	}
	else if(Flag.First_Pressed==RESET)// tounch keys
	{	
		Flag.First_Pressed=SET;							
		Start_Timer(KEY_LONG_PRESS_TIMER,KEY_LONG_PRESS_TIMEOUT);
		Start_Timer(SYSTEM_OFF_TIMER,SYSTEM_OFF_TIMEOUT);				
		
		Flag.Display_Flip=RESET;
		Start_Timer(MENU_TIMEOUT_TIMER,MENU_TIMEOUT);// for key sync.
		Start_Timer(DISPLAY_FLIP_TIMER,DISPLAY_FLIP_TIMEOUT);// for key sync.
		
		Start_Timer(FAST_KEY_TIMER,FAST_KEY_TIMEOUT); // for timer
		
		if(System==SYSTEM_LOCK)
		{			
			if(Key_Value == KEY_ON_OFF)
			{
				Buzzer_Beep(KEY_BEEP_MS);				
				System_Shutdown();									
			}
		}
		else if(System==SYSTEM_ON)
		{						
			switch(Key_Value)
			{
				case KEY_ON_OFF:				
					Buzzer_Beep(KEY_BEEP_MS);
					System_Shutdown();
					break;
				case KEY_TIMER:
					Buzzer_Beep(KEY_BEEP_MS);
					if(Flag.Inflow_Setable==SET)
					{
						Flag.Inflow_Setable=RESET;
						Start_Timer(DISPLAY_CLEAR_TIMER,0);	
					}
					if(Alarm_Repeat_Counter)
					{
						Alarm_Repeat_Counter=0;
					}
					else if(Flag.Select_Timer_Display==RESET)
					{
						if(Select_Zone!=ZONE_NONE)
						{
							if(Oven_Step[Select_Zone]>STEP_0)
							{
								Flag.Select_Timer_Display=SET;			 
							}
						}
						else
						{
							Flag.Select_Timer_Display=SET;		
						}
						Timer_Set_Value=DEFAULT_TIME_VALUE;
					}
					else
					{
						Flag.Select_Timer_Display=RESET;
						Select_Zone=ZONE_NONE;									
					}
					break;
				case KEY_BOOST:
					Slider_Value=STEP_B;
					if(Select_Zone!=ZONE_NONE)																
					{
					 	Start_Timer(ZONE1_BOOST_TIMER + Select_Zone, BOOST_TIMEOUT);
					 	Buzzer_Beep(KEY_BEEP_MS);
					}
					break;
				#ifdef BRIDGE_AB_ACTIVE
				case KEY_ZONE1|KEY_ZONE2:	
						Buzzer_Beep(KEY_BEEP_MS);
						if(Select_Zone==ZONE2)
						{
							Select_Zone=ZONE_NONE;
							Flag.Select_Timer_Display=RESET;
							Flag.Bridge_AB=RESET;
							Oven_Step[ZONE1]=STEP_0;							
						}
						else
						{			
							Flag.Bridge_AB=SET;										
							Select_Zone=ZONE2;														
							Slider_Value=Oven_Step[ZONE2];
							Zone_NoPan_Flag[ZONE2]=RESET;							
						}
					break;			
				#endif
				#ifdef BRIDGE_CD_ACTIVE					
				case KEY_ZONE3|KEY_ZONE4:				
						Buzzer_Beep(KEY_BEEP_MS);
						if(Select_Zone==ZONE4)
						{
							Select_Zone=ZONE_NONE;
							Flag.Select_Timer_Display=RESET;
							Flag.Bridge_CD=RESET;
							Oven_Step[ZONE3]=STEP_0;													
						}
						else
						{			
							Flag.Bridge_CD=SET;										
							Select_Zone=ZONE4;							
							Slider_Value=Oven_Step[ZONE4];
							Zone_NoPan_Flag[ZONE4]=RESET;							
						}
					break;	
				#endif							
				case KEY_ZONE1:										
						if(Flag.Bridge_AB==RESET)
						{
							Buzzer_Beep(KEY_BEEP_MS);
							if(Flag.Inflow_Setable==SET)
							{
								Flag.Inflow_Setable=RESET;
								Start_Timer(DISPLAY_CLEAR_TIMER,0);	
							}
							if(Select_Zone==ZONE1)
							{
								Select_Zone=ZONE_NONE;
								Flag.Select_Timer_Display=RESET;							
							}
							else
							{						
								Select_Zone=ZONE1;							
								Slider_Value=Oven_Step[ZONE1];
								Zone_NoPan_Flag[ZONE1]=RESET;							
							}								
						}						
					break;
				case KEY_ZONE2:
						Buzzer_Beep(KEY_BEEP_MS);
						if(Flag.Bridge_AB==SET && Select_Zone==ZONE_NONE)
						{
							Flag.Bridge_AB=RESET;
							Oven_Step[ZONE1]=STEP_0;								
						}				
						if(Flag.Inflow_Setable==SET)
						{
							Flag.Inflow_Setable=RESET;
							Start_Timer(DISPLAY_CLEAR_TIMER,0);	
						}
						if(Select_Zone==ZONE2)
						{
							Select_Zone=ZONE_NONE;
							Flag.Select_Timer_Display=RESET;
						}
						else
						{
							Select_Zone=ZONE2;							
							Slider_Value=Oven_Step[ZONE2];
							Zone_NoPan_Flag[ZONE2]=RESET;							
						}
					break;
				case KEY_ZONE3:						
						if(Flag.Bridge_CD==RESET)
						{
							Buzzer_Beep(KEY_BEEP_MS);	
							if(Flag.Inflow_Setable==SET)
							{
								Flag.Inflow_Setable=RESET;
								Start_Timer(DISPLAY_CLEAR_TIMER,0);	
							}
							if(Select_Zone==ZONE3)
							{
								Select_Zone=ZONE_NONE;
								Flag.Select_Timer_Display=RESET;							
							}
							else
							{
								Select_Zone=ZONE3;							
								Slider_Value=Oven_Step[ZONE3];
								Zone_NoPan_Flag[ZONE3]=RESET;
							}							
						}
					break;
				case KEY_ZONE4:
						Buzzer_Beep(KEY_BEEP_MS);
						if(Flag.Bridge_CD==SET && Select_Zone==ZONE_NONE)
						{
							Flag.Bridge_CD=RESET;	
							Oven_Step[ZONE3]=STEP_0;							
						}				
						if(Flag.Inflow_Setable==SET)
						{
							Flag.Inflow_Setable=RESET;
							Start_Timer(DISPLAY_CLEAR_TIMER,0);	
						}						
						if(Select_Zone==ZONE4)
						{
							Select_Zone=ZONE_NONE;
							Flag.Select_Timer_Display=RESET;							
						}
						else
						{
							Select_Zone=ZONE4;							
							Slider_Value=Oven_Step[ZONE4];
							Zone_NoPan_Flag[ZONE4]=RESET;
						}
					break;
			    case KEY_S1:
			    case KEY_S1|KEY_S2:
			    	Buzzer_Beep(KEY_BEEP_MS);
					if(Timer_Set_Value)
					{
						Timer_Set_Value--;
					}		
				#ifndef SLIDER_MODE	
					if(Flag.Inflow_Setable==SET)	
					{
						Inflow_Decrease();				
						Display_Show_Char[DISPLAY_6][0]=Display_Show_Char[DISPLAY_6][1]=Inflow_GetLevel() + '0';
						Display_Show_Point[DISPLAY_6][0]=Display_Show_Point[DISPLAY_6][1]=Inflow_GetLevel() + '0';	
						Start_Timer(DISPLAY_CLEAR_TIMER,MENU_TIMEOUT);		 							
					}		
					if(Slider_Value>0)
					{
						Slider_Value--;	
					}
					#endif			
				break;	
				#ifdef SLIDER_MODE
				case KEY_S2:
				case KEY_S5:
					Buzzer_Beep(KEY_BEEP_MS);
					break;
				#endif
				#ifndef SLIDER_MODE					
				case KEY_S3:
				case KEY_S3|KEY_S4:	
				case KEY_S4:	
					Buzzer_Beep(KEY_BEEP_MS);					
					if(Select_Zone != ZONE_NONE)
					{
						Select_Zone = ZONE_NONE;
					}												
					if(Flag.Inflow_Setable==RESET)
					{
					 	Flag.Inflow_Setable=SET;	
						Display_Show_Char[DISPLAY_5][0]=Display_Show_Char[DISPLAY_5][1]='F';
						Display_Show_Point[DISPLAY_5][0]=Display_Show_Point[DISPLAY_5][1]='F';
						Display_Show_Char[DISPLAY_6][0]=Display_Show_Char[DISPLAY_6][1]=Inflow_GetLevel() + '0';
						Display_Show_Point[DISPLAY_6][0]=Display_Show_Point[DISPLAY_6][1]=Inflow_GetLevel() + '0';					
						Start_Timer(DISPLAY_CLEAR_TIMER,MENU_TIMEOUT);		 		
					}
					else
					{
						Flag.Inflow_Setable=RESET;
						Start_Timer(DISPLAY_CLEAR_TIMER,0);
					}														
				break;		
				#endif								
				case KEY_S6:
				case KEY_S5|KEY_S6:	
					Buzzer_Beep(KEY_BEEP_MS);			
					if(Timer_Set_Value<99)
					{
						Timer_Set_Value++;				
					}
				#ifndef SLIDER_MODE		
					if(Flag.Inflow_Setable==SET)	
					{
						Inflow_Increase();									
						if(Inflow_GetLevel() == INFLOW_LEVEL_P)					
						{
							Display_Show_Char[DISPLAY_6][0]=Display_Show_Char[DISPLAY_6][1]='P';
							Display_Show_Point[DISPLAY_6][0]=Display_Show_Point[DISPLAY_6][1]='P';
						}
						else
						{
							Display_Show_Char[DISPLAY_6][0]=Display_Show_Char[DISPLAY_6][1]=Inflow_GetLevel() + '0';
							Display_Show_Point[DISPLAY_6][0]=Display_Show_Point[DISPLAY_6][1]=Inflow_GetLevel() + '0';	
						}
						Start_Timer(DISPLAY_CLEAR_TIMER,MENU_TIMEOUT);		 							
					}
					if(Slider_Value==9)
					{
						Slider_Value=0;				
					}			
					else if(Slider_Value<9)
					{
						Slider_Value++;				
					}	
				#endif													
				default:
					break;
			}	
			Alarm_Repeat_Counter=0;					
		}		
	}
	else
	{	
		for(j=i=0;i<16;i++)
		{
			if((Key_Value >> i) & 0x1)
			{
				j++;	
			}	
		}
		if(Is_Timer_Active(MULTI_KEY_PRESS_TIMER)==RESET)
		{
			if(j>1)
			{					
				Stop_Timer(KEY_LONG_PRESS_TIMER);				
				Start_Timer(MULTI_KEY_PRESS_TIMER,MULTI_KEY_PRESS_TIMEOUT);	
			}
		}
		else if(j<=1)
		{
			Stop_Timer(MULTI_KEY_PRESS_TIMER);														
		}	
		if(Select_Zone!=ZONE_NONE)
		{
			Start_Timer(DISPLAY_FLIP_TIMER,DISPLAY_FLIP_TIMEOUT);// for key sync.			
		}
		Start_Timer(MENU_TIMEOUT_TIMER,MENU_TIMEOUT);// for key sync.
#ifdef SLIDER_MODE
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
#endif		
	}		
}
/****************************************************************************/
void Event_Scheduled_Timer(Timers_t timer_id)
{
	uint8_t oven;
	switch(timer_id)
	{
		case ZONE1_BOOST_TIMER: 				
		case ZONE2_BOOST_TIMER:
		case ZONE3_BOOST_TIMER:
		case ZONE4_BOOST_TIMER: 
			if(Oven_Step[timer_id-ZONE1_BOOST_TIMER]==STEP_B)
			{
				Buzzer_Beep(KEY_BEEP_MS);
				Oven_Step[timer_id-ZONE1_BOOST_TIMER]=STEP_9;	
			} 		
		break;
		case ZONE1_PAN_TIMER:
		case ZONE2_PAN_TIMER:
		case ZONE3_PAN_TIMER:
		case ZONE4_PAN_TIMER: 		
		#ifndef TEST_MODE
			if(Zone_NoPan_Flag[timer_id-ZONE1_PAN_TIMER]==SET)
			{				
				Oven_Step[timer_id-ZONE1_PAN_TIMER]=STEP_0;
			}
			else
			{
				Zone_NoPan_Flag[timer_id-ZONE1_PAN_TIMER]=SET;
				Start_Timer(timer_id, PAN_EXIT_TIMEOUT);	
			}
		#endif			 				
		break;
		case ZONE1_COMMUNICATIN_TIMER:
		case ZONE2_COMMUNICATIN_TIMER:
		case ZONE3_COMMUNICATIN_TIMER:
		case ZONE4_COMMUNICATIN_TIMER:
		#ifndef TEST_MODE
			Ovens_Error[timer_id - ZONE1_COMMUNICATIN_TIMER]|= NO_CONNECTION_OVEN;	
			Buzzer_Beep(FAIL_BEEP_MS);
		#endif
		break;
		case ZONE1_ALARM_TIMER:
		case ZONE2_ALARM_TIMER:
		case ZONE3_ALARM_TIMER:
		case ZONE4_ALARM_TIMER:
				Oven_Step[timer_id-ZONE1_ALARM_TIMER]=STEP_0;
		case FREE_ALARM_TIMER: 
				Alarm_Repeat_Counter=ALARM_REPEAT_VALUE;
				Start_Timer(ALARM_TONE_TIMER,ALARM_TONE_TIMEOUT);		
		break;		
		case ALARM_TONE_TIMER: 
			if(Alarm_Repeat_Counter)
			{
				Alarm_Repeat_Counter--;
				Buzzer_Beep(ALARM_BEEP_MS); 
				Start_Timer(ALARM_TONE_TIMER,ALARM_TONE_TIMEOUT);
			}
		break;
		case SYSTEM_OFF_TIMER: 		
			if(System!=SYSTEM_OFF)
			{
				Buzzer_Beep(KEY_BEEP_MS);
				System_Shutdown();		
				Start_Timer(SYSTEM_OFF_TIMER,SYSTEM_OFF_TIMEOUT);
			}
			else
			{
				Start_Timer(UART_PROCCES_TIMER,_SEC(5)); // timer shift until power down
				Stop_Timer(ZONE1_COMMUNICATIN_TIMER);
				Stop_Timer(ZONE2_COMMUNICATIN_TIMER);
				Stop_Timer(ZONE3_COMMUNICATIN_TIMER);
				Stop_Timer(ZONE4_COMMUNICATIN_TIMER);
				Relay_Zero();
			}	
		break;
		case MENU_TIMEOUT_TIMER: 
			Flag.Select_Timer_Display=RESET;
			Select_Zone=ZONE_NONE;
			if(Flag.Inflow_Setable==SET)
			{
				Flag.Inflow_Setable=RESET;
				Start_Timer(DISPLAY_CLEAR_TIMER,0);
			}			
		break;
		case UART_PROCCES_TIMER: 
			Start_Timer(UART_PROCCES_TIMER,UART_PROCCES_TIMEOUT); 
			Send_Command_Uart(); 
		break;
		case FAN_PROCCES_TIMER: 
			 Start_Timer(FAN_PROCCES_TIMER, FAN_PROCCES_TIMEOUT);
			 Fan_Procces();
		break;
		case DISPLAY_CLEAR_TIMER:
		break;
		case ZONE_STATE_PROCCES_TIMER:
			Start_Timer(ZONE_STATE_PROCCES_TIMER,ZONE_STATE_PROCCES_TIMEOUT); 
			disableinterrupt();
			Zone_State_Procces();
			enableinterrupt();
		break;			
		case DISPLAY_FLIP_TIMER:
		Start_Timer(DISPLAY_FLIP_TIMER,DISPLAY_FLIP_TIMEOUT);
		if(Flag.Display_Flip==SET)
		{
			Flag.Display_Flip=RESET;
		}
		else		
		{
			Flag.Display_Flip=SET;	
		}			
		Start_Timer(DISPLAY_FLIP_TIMER,DISPLAY_FLIP_TIMEOUT);
		break;
	    case KEY_LONG_PRESS_TIMER:	
			if(Key_Value == KEY_ON_OFF && System==SYSTEM_OFF)
			{			
				Buzzer_Beep(START_BEEP_MS);
				Relay_Pull();
				Select_Zone=ZONE_NONE;
				if(Flag.System_Locked==RESET)
				{
					System=SYSTEM_ON;							
				}
				else
				{
					System=SYSTEM_LOCK;					
				}
				Start_Timer(ZONE1_COMMUNICATIN_TIMER,ZONE_COMMUNICATIN_TIMEOUT); 
				Start_Timer(ZONE2_COMMUNICATIN_TIMER,ZONE_COMMUNICATIN_TIMEOUT); 
				Start_Timer(ZONE3_COMMUNICATIN_TIMER,ZONE_COMMUNICATIN_TIMEOUT); 
				Start_Timer(ZONE4_COMMUNICATIN_TIMER,ZONE_COMMUNICATIN_TIMEOUT); 
			}
			if(Key_Value == KEY_LOCK)
			{		
				Select_Zone=ZONE_NONE;
				Buzzer_Beep(KEY_BEEP_MS);
				if(System==SYSTEM_ON)		
				{
					Flag.System_Locked=SET;					
					System=SYSTEM_LOCK;	
					Flag.Inflow_Setable=RESET;				
				}
				else if(System==SYSTEM_LOCK)
				{
					Flag.System_Locked=RESET;
					Start_Timer(DISPLAY_CLEAR_TIMER,0);
					System=SYSTEM_ON;
				}
			}		
	    break;
		case MULTI_KEY_PRESS_TIMER: 
			Display_Show_Char[DISPLAY_5][0]='E';
			Display_Show_Point[DISPLAY_5][0]=RESET;
			Display_Show_Char[DISPLAY_6][0]='R';
			Display_Show_Point[DISPLAY_6][0]=RESET;
			Display_Show_Char[DISPLAY_5][1]= '0';
			Display_Show_Point[DISPLAY_5][1]=RESET;
			Display_Show_Char[DISPLAY_6][1]= '3';
			Display_Show_Point[DISPLAY_6][1]=RESET;	
			Oven_Step[ZONE1]=STEP_0;						
			Oven_Step[ZONE2]=STEP_0;						
			Oven_Step[ZONE3]=STEP_0;						
			Oven_Step[ZONE4]=STEP_0;
			Slider_Value=0;						
			Start_Timer(MULTI_KEY_PRESS_TIMER, _SEC(0.3));
			Start_Timer(DISPLAY_CLEAR_TIMER, _SEC(2));	
			Buzzer_Beep(KEY_BEEP_MS); 
		break;
		case FAST_KEY_TIMER: 		
			if((System==SYSTEM_ON) && (Flag.Select_Timer_Display==SET))
			{
				Flag.Display_Flip=RESET;
				Start_Timer(MENU_TIMEOUT_TIMER,MENU_TIMEOUT);
				Start_Timer(DISPLAY_FLIP_TIMER,DISPLAY_FLIP_TIMEOUT);				
				if(Key_Value == KEY_S1)
				{
					Start_Timer(FAST_KEY_TIMER,FAST_KEY_TIMEOUT);
					if(Timer_Set_Value>=10)
					{
						Buzzer_Beep(KEY_BEEP_MS);
						Timer_Set_Value-=10;	
					}
					else 
					{
						Timer_Set_Value=0;								
					}
				}
				else if(Key_Value == KEY_S6)
				{
					Start_Timer(FAST_KEY_TIMER,FAST_KEY_TIMEOUT);	
					if(Timer_Set_Value<=89)
					{
						Buzzer_Beep(KEY_BEEP_MS);
						Timer_Set_Value+=10;	
					}
					else
					{
						Timer_Set_Value=99;								
					}	
				}	
			}	
			else if(((KEY_S1 | KEY_S6) == Key_Value) || (Version_Show))
			{			
				Start_Timer(FAST_KEY_TIMER,VERSION_SHOW_TIMEOUT);
				Start_Timer(DISPLAY_CLEAR_TIMER,VERSION_SHOW_TIMEOUT);				
				Version_Show++;	
				switch(Version_Show)
				{
					case 0:							
					case 1:
						Buzzer_Beep(KEY_BEEP_MS);
						Display_Show_Char[DISPLAY_5][0]=Display_Show_Char[DISPLAY_5][1]='H';
						Display_Show_Point[DISPLAY_5][0]=Display_Show_Point[DISPLAY_5][1]=RESET;
						Display_Show_Char[DISPLAY_6][0]=Display_Show_Char[DISPLAY_6][1]='R';
						Display_Show_Point[DISPLAY_6][0]=Display_Show_Point[DISPLAY_6][1]=RESET;
					break;
					case 2:		
						Display_Show_Char[DISPLAY_5][0]=Display_Show_Char[DISPLAY_5][1]=(HARDWARE_VERSION/10)+'0';
						Display_Show_Point[DISPLAY_5][0]=Display_Show_Point[DISPLAY_5][1]=SET;
						Display_Show_Char[DISPLAY_6][0]=Display_Show_Char[DISPLAY_6][1]=(HARDWARE_VERSION%10)+'0';
						Display_Show_Point[DISPLAY_6][0]=Display_Show_Point[DISPLAY_6][1]=RESET;						
					break;
					case 3:
						Buzzer_Beep(KEY_BEEP_MS);
						Display_Show_Char[DISPLAY_5][0]=Display_Show_Char[DISPLAY_5][1]='S';
						Display_Show_Point[DISPLAY_5][0]=Display_Show_Point[DISPLAY_5][1]=RESET;
						Display_Show_Char[DISPLAY_6][0]=Display_Show_Char[DISPLAY_6][1]='R';
						Display_Show_Point[DISPLAY_6][0]=Display_Show_Point[DISPLAY_6][1]=RESET;
					break;	
					default:
						Version_Show=0;
						Display_Show_Char[DISPLAY_5][0]=Display_Show_Char[DISPLAY_5][1]=(SOFTWARE_VERSION/10)+'0';
						Display_Show_Point[DISPLAY_5][0]=Display_Show_Point[DISPLAY_5][1]=SET;
						Display_Show_Char[DISPLAY_6][0]=Display_Show_Char[DISPLAY_6][1]=(SOFTWARE_VERSION%10)+'0';
						Display_Show_Point[DISPLAY_6][0]=Display_Show_Point[DISPLAY_6][1]=RESET;
						Stop_Timer(FAST_KEY_TIMER);	
					break;																				
				}	
			}			
			break;
		case POWER_LIMIT_PROCCES_TIMER:
				Start_Timer(POWER_LIMIT_PROCCES_TIMER,POWER_LIMIT_PROCCES_TIMEOUT);
				Power_Limit_Procces();
		break;
		case TIME_DISPLAY_PROCCES_TIMER:
				Start_Timer(TIME_DISPLAY_PROCCES_TIMER,TIME_DISPLAY_PROCCES_TIMEOUT);
				disableinterrupt();
				Time_Display_Procces();
				enableinterrupt();
		break;
		case ZONE1_POWER_REDUCTION_TIMER:
		case ZONE2_POWER_REDUCTION_TIMER:
		case ZONE3_POWER_REDUCTION_TIMER:
		case ZONE4_POWER_REDUCTION_TIMER:		
			oven=timer_id-ZONE1_POWER_REDUCTION_TIMER;			
			if(Zone_Reduction[oven] == 0)
			{			
				if(Table_Zone[oven][Oven_Step[oven]] > Zone_Reduction[oven])
				{
					Start_Timer(timer_id, POWER_REDUCTION_TIMEOUT);
					Zone_Reduction[oven]=Power_Reduction_Table[oven][0];
				}					
			}
			else
			{													
				if(Table_Zone[oven][Oven_Step[oven]] > Zone_Reduction[oven])
				{
					Start_Timer(timer_id, POWER_REDUCTION_TIMEOUT);	
					Zone_Reduction[oven]=Power_Reduction_Table[oven][1];										
				}
				else
				{
					if(Zone_Reduction[oven] != Power_Reduction_Table[oven][0])	
					{
						Start_Timer(timer_id, POWER_REDUCTION_TIMEOUT);	
						Zone_Reduction[oven] = Power_Reduction_Table[oven][0];// turn back prev step
					}
					else
					{
						Zone_Reduction[oven] = 0;						
					}									
				}				
			}
		break;
		default:break;
	}	
}
/****************************************************************************/
DEFINE_ISR( TIMER_ISR, 0x1C ) // 1mSec
{
	_ptma1f=0;	

	Uart_Ms_Tick();

	Timers_Ms_Tick();
	
    Fan_Control_Tick_Ms();
    
    Buzzer_Ms_Tick();     
    
#ifdef CN4_LED_PWM    
    Led_Pwm_Ms_Tick();
#endif    
#ifdef CN4_INFLOW
    Inflow_Pwm_Tick();
 #endif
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

	Uart_Init();
 
 	FanSpeed_Control_AB(FAN_OFF);
 	FanSpeed_Control_CD(FAN_OFF); 	  
 	  
    #ifndef TEST_MODE
    Buzzer_Beep(START_BEEP_MS);
    #endif
      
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
	
	Stop_All_Timers();
						
	Start_Timer(ZONE_STATE_PROCCES_TIMER,ZONE_STATE_PROCCES_TIMEOUT + FULL_SEGMENT_TEST_DELAY);   
	Start_Timer(UART_PROCCES_TIMER,UART_PROCCES_TIMEOUT);   
	Start_Timer(DISPLAY_FLIP_TIMER,DISPLAY_FLIP_TIMEOUT);	
	Start_Timer(FAN_PROCCES_TIMER, FAN_PROCCES_TIMEOUT);		
	Start_Timer(POWER_LIMIT_PROCCES_TIMER,POWER_LIMIT_PROCCES_TIMEOUT);
	Start_Timer(TIME_DISPLAY_PROCCES_TIMER,_SEC(1.1));
		
	System_Shutdown();				
}
/****************************************************************************/
void USER_PROGRAM(void)
{	
	//-------------------
    Refresh_Display(); 
	//-------------------
	Procces_Uart();
	//-------------------	
	Procces_Scheduled_Timer();	
	//-------------------	
	Key_Procces();	
	//-------------------
}
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
