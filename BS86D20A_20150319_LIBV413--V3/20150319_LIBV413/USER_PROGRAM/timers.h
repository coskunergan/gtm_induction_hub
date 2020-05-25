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

typedef union
{
    unsigned char Value;
    struct
    {
        unsigned ms_1		: 1;
        unsigned ms_10		: 1;
        unsigned ms_100		: 1;
        unsigned ms_200		: 1;
        unsigned sec_1		: 1;
        unsigned min_1		: 1;
        unsigned min_10		: 1;
        unsigned hour		: 1;
    };
}TimeEvent_t;

void Timers_Ms_Tick(void);
void Buzzer_Beep(uint16_t value);
void Timer_Done(uint8_t index);
void Alarm_Stop(void);
void Timer_Second_Procces(void);
void Timer_Set(uint16_t delay, uint8_t index);
uint8_t Get_Elapsed_Time(uint8_t *index);

#endif 