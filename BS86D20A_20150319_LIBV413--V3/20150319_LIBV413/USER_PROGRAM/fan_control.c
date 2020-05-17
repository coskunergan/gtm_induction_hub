/*
 *  Fan Speed Control Library
 *
 *  Created on: May 17, 2020
 *
 *  Author: Coskun ERGAN
 */

#include "fan_control.h"

/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
void FanSpeed_Control_AB(FanSpeed_t speed)
{
	switch(speed)
	{
		case FAN_OFF: 
            FAN_AB_OFF();
		break;
		case FAN_SILENCE:
			FAN_AB_RUN();
		break;
		case FAN_LOW:
			FAN_AB_RUN();
		break;
		case FAN_MID:
			FAN_AB_RUN();
		break;
		case FAN_MAX:
			FAN_AB_RUN();			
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
            FAN_CD_OFF();
		break;
		case FAN_SILENCE:
			FAN_AB_RUN();
		break;
		case FAN_LOW:
			FAN_AB_RUN();
		break;
		case FAN_MID:
			FAN_AB_RUN();
		break;
		case FAN_MAX:
            FAN_CD_RUN();
		break;
		default:
		break;
	}
}
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
