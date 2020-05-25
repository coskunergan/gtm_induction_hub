/*
 *  Timers Control Library
 *
 *  Created on: May 24, 2020
 *
 *  Author: Coskun ERGAN
 */

#include "timers.h"

volatile uint16_t timecounter=0;
volatile TimeEvent_t TimeEvent;
volatile uint16_t BeepXms=0;
uint32_t timers_tick=0;
uint32_t timers[5]={0};
extern void Timer_Alarm_Done(uint8_t zone);

/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
void Timers_Ms_Tick(void)
{
	timecounter++;	
	TimeEvent.ms_1=SET;
	if((timecounter % 10)==0)
	{
		TimeEvent.ms_10=SET;
		if((timecounter % 100)==0)
		{
			TimeEvent.ms_100=SET;
			if((timecounter % 200)==0)
			{
				TimeEvent.ms_200=SET;
				if((timecounter % 1000)==0)
				{
					TimeEvent.sec_1=SET;
					if((timecounter % 60000)==0)
					{
						TimeEvent.min_1=SET;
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
void Timer_Second_Procces(void)
{
	uint8_t i;
	timers_tick++;
	
	for(i=0;i<5;i++)
	{
		if(timers[i]==timers_tick)
		{
			Timer_Alarm_Done(i);		
		}
	}		
}
/****************************************************************************/
void Buzzer_Beep(uint16_t value)
{
	BeepXms=value;
}
/****************************************************************************/
void Timer_Set(uint16_t delay, uint8_t index)
{
	timers[index]=timers_tick + (delay*60)-1;
}
/****************************************************************************/
uint8_t Get_Elapsed_Time(uint8_t *index)
{
	uint8_t i;
	uint32_t temp=0xFFFFFFFF;
	
	for(i=0;i<5;i++)
	{
		if(timers[i] > timers_tick)
		{
			if((timers[i]-timers_tick) < temp)
			{
				temp=timers[i]-timers_tick;
				*index=i;
			}
		}
	}			
	if(temp == 0xFFFFFFFF)			
	{
		return 0;	
	}	
	return (uint8_t)(temp/60)+1;
}
/****************************************************************************/
/****************************************************************************/
/****************************************************************************/
