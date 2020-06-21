/*
 *  Fan Speed Control Headers
 *
 *  Created on: May 17, 2020
 *
 *  Author: Coskun ERGAN
 */

#ifndef __FAN_CONTROL_H
#define __FAN_CONTROL_H

#include "USER_PROGRAM.H"

typedef enum 
{	
	FAN_OFF,
	FAN_SILENCE,	
	FAN_LOW,
	FAN_MID,
	FAN_MAX
}FanSpeed_t;

void Fan_Control_Tick_Ms(void);
void FanSpeed_Control_AB(FanSpeed_t speed);
void FanSpeed_Control_CD(FanSpeed_t speed);
void Add_AB_Fan_Totalizer(uint8_t value);
void Add_CD_Fan_Totalizer(uint8_t value);
void Fan_Procces(void);

#endif 