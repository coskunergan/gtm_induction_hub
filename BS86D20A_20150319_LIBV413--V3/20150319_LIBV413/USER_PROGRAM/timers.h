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

void Timer_Done(uint8_t index);
void Alarm_Stop(void);
void Timer_Second_Procces(void);
void Timer_Set(uint16_t delay, uint8_t index);
uint8_t Get_Elapsed_Time(uint8_t *index);

#endif 