/*
 *  Timers Control Headers
 *
 *  Created on: May 24, 2020
 *
 *  Author: Coskun ERGAN
 */

#ifndef __TIMERS_H
#define __TIMERS_H

#include "USER_PROGRAM.H"

typedef enum 
{	
	ZONE1_BOOST_TIMER=0,	
	ZONE2_BOOST_TIMER,	
	ZONE3_BOOST_TIMER,
	ZONE4_BOOST_TIMER,
	ZONE1_PAN_TIMER,
	ZONE2_PAN_TIMER,
	ZONE3_PAN_TIMER,
	ZONE4_PAN_TIMER,
	ZONE1_COMMUNICATIN_TIMER,
	ZONE2_COMMUNICATIN_TIMER,
	ZONE3_COMMUNICATIN_TIMER,
	ZONE4_COMMUNICATIN_TIMER,	
	ZONE1_ALARM_TIMER,	
	ZONE2_ALARM_TIMER,	
	ZONE3_ALARM_TIMER,	
	ZONE4_ALARM_TIMER,		
	FREE_ALARM_TIMER,	
	ALARM_TONE_TIMER,
	SYSTEM_OFF_TIMER,	
	MENU_TIMEOUT_TIMER,	
	UART_PROCCES_TIMER,	
	FAN_AB_STOP_TIMER,
	FAN_CD_STOP_TIMER,
	DISPLAY_CLEAR_TIMER,
	ZONE_STATE_PROCCES_TIMER,	
	DISPLAY_FLIP_TIMER,
    KEY_LONG_PRESS_TIMER,			
	MULTI_KEY_PRESS_TIMER,
	FAST_KEY_TIMER,
	POWER_LIMIT_PROCCES_TIMER,
	TIME_DISPLAY_PROCCES_TIMER,
	NUMBER_OF_TIMER
}Timers_t;

void Timers_Ms_Tick(void);
void Procces_Scheduled_Timer(void);
void Start_Timer(Timers_t timer_id, uint16_t delay);
void Stop_Timer(Timers_t timer_id);
void Stop_All_Timers(void);
void Event_Scheduled_Timer(Timers_t timer_id);
FlagStatus_t Is_Timer_Active(Timers_t timer_id);
uint16_t Get_Timer_Elapsed(Timers_t timer_id);

#endif 