/***************************************************************************
;```````````````````````````````````````````````````````````````````````````
; Created by: Holtek Touch Key Workshop, Version 3.0.2.6
; MAIN_PROGRAM_V101.inc
; 05:48:27 PM Friday, October 24, 2014
; ==========================================================================
*/
//--------------------------------------------------------------------------
//  MAIN_PROGRAM INCLUDE FILE
//  INCLUDE LIBRARY
//  EXTERNAL REFERENCE FILE
//--------------------------------------------------------------------------
//INCLUDE "..\TKS_GLOBE_VARIES.INC"
//INCLUDE "MAIN_PROGRAM_20160302.MCU"
#ifndef _main_program_v10x_H
#define _main_program_v10x_H

#include "..\TKS_GLOBE_VARIES.H"

////给汇编调用的C函数名, 要用大写; 对外声明, 要在函数名前加"_"
//#include "..\BS86D20A_LIBV413\BS86D20A_LIBV413.CEX"
//#define EXTEND_FUNCTION_1A_INITIAL      BS86D20A_LIBV413_INITIAL
//#define EXTEND_FUNCTION_1A              BS86D20A_LIBV413

//给汇编调用的C函数名, 要用大写; 对外声明, 要在函数名前加"_"
#include "..\BS86D20A_LIBV413\BS86D20A_LIBV413.CEX"
#define EXTEND_FUNCTION_1A_INITIAL      BS86D20A_LIBV413_INITIAL
#define EXTEND_FUNCTION_1A              BS86D20A_LIBV413

#include "..\USER_PROGRAM\USER_PROGRAM.CEX"
#define EXTEND_FUNCTION_1B_INITIAL      USER_PROGRAM_INITIAL
#define EXTEND_FUNCTION_1B              USER_PROGRAM


//#include "UART_TEST.AEX"
//#define EXTEND_FUNCTION_1C_INITIAL      _UART_TEST_INITIAL
//#define EXTEND_FUNCTION_1C              _UART_TEST
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//#include "..\BS86D20A_asmCall\mcu_initial.cex"
//#include "..\BS86D20A_asmCall\load_tks_globe_varies.cex"


#endif