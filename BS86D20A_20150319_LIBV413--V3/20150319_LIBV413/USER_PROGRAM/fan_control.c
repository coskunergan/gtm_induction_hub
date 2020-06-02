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
/****************************************************************************/
/****************************************************************************/
