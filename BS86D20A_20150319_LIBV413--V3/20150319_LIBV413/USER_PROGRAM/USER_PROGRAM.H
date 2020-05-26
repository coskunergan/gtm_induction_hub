/*
 *  User Program Headers
 *
 *  Created on: Apr 25, 2020
 *
 *  Author: Coskun ERGAN
 */

#ifndef _USER_PROGRAM_H
#define _USER_PROGRAM_H

#include    "..\TKS_GLOBE_VARIES.H"
//#include    "..\MAIN_PROGRAM_V102\MAIN_PROGRAM_V102.H" 
#include    "..\BS86D20A_LIBV413\BS86D20A_LIBV413.CEX"

#include  "power_table.h"

#include  "define.h"

#include  "typedef.h"

#include  "misratypedef.h"

#include  "display.h"

#include  "uart.h"

#include  "fan_control.h"

#include  "timers.h"

#include  "crc16.h"

#include  "buzzer.h"

void Uart_Rx_Done_Event(void);

#endif 