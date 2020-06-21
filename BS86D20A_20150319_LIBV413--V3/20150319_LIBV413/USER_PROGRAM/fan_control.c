/*
 *  Fan Speed Control Library
 *
 *  Created on: May 17, 2020
 *
 *  Author: Coskun ERGAN
 */

#include "fan_control.h"

static volatile uint8_t Pwm_Counter=0;
static volatile uint8_t Pwm_Value_AB=0;
static volatile uint8_t Pwm_Value_CD=0;
static uint8_t Fan_Coff_AB=0;
static uint8_t Fan_Coff_CD=0;

/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
void Fan_Control_Tick_Ms(void)
{
	if(Pwm_Counter == 0)
	{
		Pwm_Counter = 10;					
	}
	if(Pwm_Counter <= Pwm_Value_AB)
	{
		FAN_AB_RUN();
	}
	else
	{
		FAN_AB_OFF();
	}
	if(Pwm_Counter <= Pwm_Value_CD)
	{
		FAN_CD_RUN();		
	}	
	else
	{
		FAN_CD_OFF();
	}	
	Pwm_Counter--;		
}
/****************************************************************************/
void FanSpeed_Control_AB(FanSpeed_t speed)
{
	switch(speed)
	{
		case FAN_OFF: 
            Pwm_Value_AB=0;
		break;
		case FAN_SILENCE:
			Pwm_Value_AB=1;
		break;
		case FAN_LOW:
			Pwm_Value_AB=2;
		break;
		case FAN_MID:
			Pwm_Value_AB=5;
		break;
		case FAN_MAX:
			Pwm_Value_AB=10;		
		break;
		default:
		break;
	}
}
/****************************************************************************/
void FanSpeed_Control_CD(FanSpeed_t speed)
{
	switch(speed)
	{
		case FAN_OFF: 
            Pwm_Value_CD=0;
		break;
		case FAN_SILENCE:
			Pwm_Value_CD=1;
		break;
		case FAN_LOW:
			Pwm_Value_CD=3;
		break;
		case FAN_MID:
			Pwm_Value_CD=6;
		break;
		case FAN_MAX:
			Pwm_Value_CD=10;
		break;
		default:
		break;
	}
}
/****************************************************************************/
void Add_AB_Fan_Totalizer(uint8_t value)
{
	Fan_Coff_AB+=value;
}
/****************************************************************************/
void Add_CD_Fan_Totalizer(uint8_t value)
{
	Fan_Coff_CD+=value;
}
/****************************************************************************/
void Fan_Procces(void)
{     	        
	//-----------------------
   	if(Fan_Coff_AB>40)
   	{
   		Fan_Coff_AB=40;				
   	}	 		
	if(Fan_Coff_AB==0)
	{
		FanSpeed_Control_AB(FAN_OFF);
	}
	else if(Fan_Coff_AB<=10)
	{
		Fan_Coff_AB-=1;
		FanSpeed_Control_AB(FAN_SILENCE);
	}
	else if((Fan_Coff_AB>10)&&(Fan_Coff_AB<=30))
	{
		Fan_Coff_AB-=2;
		FanSpeed_Control_AB(FAN_LOW);
	}
	else if((Fan_Coff_AB>30)&&(Fan_Coff_AB<=35))
	{
		Fan_Coff_AB-=3;		
		FanSpeed_Control_AB(FAN_MID);
	}
	else if((Fan_Coff_AB>35)&&(Fan_Coff_AB<=40))
	{
		Fan_Coff_AB-=4;
		FanSpeed_Control_AB(FAN_MAX);  
	}	
	//-----------------------
   	if(Fan_Coff_CD>40)
   	{
   		Fan_Coff_CD=40;				
   	}	 		
	if(Fan_Coff_CD==0)
	{
		FanSpeed_Control_CD(FAN_OFF);
	}
	else if(Fan_Coff_CD<=10)
	{
		Fan_Coff_CD-=1;
		FanSpeed_Control_CD(FAN_SILENCE);
	}
	else if((Fan_Coff_CD>10)&&(Fan_Coff_CD<=30))
	{
		Fan_Coff_CD-=2;
		FanSpeed_Control_CD(FAN_LOW);
	}
	else if((Fan_Coff_CD>30)&&(Fan_Coff_CD<=35))
	{
		Fan_Coff_CD-=3;		
		FanSpeed_Control_CD(FAN_MID);
	}
	else if((Fan_Coff_CD>35)&&(Fan_Coff_CD<=40))
	{
		Fan_Coff_CD-=4;
		FanSpeed_Control_CD(FAN_MAX);  
	}	
	//-----------------------		
}
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
