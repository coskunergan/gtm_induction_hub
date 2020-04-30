/*
 *  Display Headers
 *
 *  Created on: Apr 25, 2020
 *
 *  Author: Coskun ERGAN
 */

#ifndef __DISPLAY_H
#define __DISPLAY_H

#include "USER_PROGRAM.H"

typedef enum 
{
	DISPLAY_1,	
	DISPLAY_2,	
	DISPLAY_3,
	DISPLAY_4,
	DISPLAY_5,
	DISPLAY_6,
	NUMBEROFDISPLAY,	
}Display_t;

#define DISPLAY_DB1 DISPLAY_1
#define DISPLAY_DB2 DISPLAY_2
#define DISPLAY_A	DISPLAY_5
#define DISPLAY_B	DISPLAY_6
#define DISPLAY_C	DISPLAY_4
#define DISPLAY_D	DISPLAY_3

#define seg_a	7
#define seg_b	6
#define seg_c	5
#define seg_d	0
#define seg_e	1
#define seg_f	2
#define seg_g	3
#define seg_db  4
#define dbit(x)  (1<<x)

#define comm_1 7
#define comm_2 6
#define comm_3 4
#define comm_4 3
#define comm_5 2
#define comm_6 1

//#define catode_display 1

void Refresh_Display(void);
void Display_DotPointWrite(Display_t sel, bool dot_point);
void Display_HexNumberWrite(Display_t sel, uint8_t value);
void Display_IntNumberWrite(Display_t sel, uint8_t value);
void DisplayDB_IntNumberWrite(unsigned char value);

#endif
