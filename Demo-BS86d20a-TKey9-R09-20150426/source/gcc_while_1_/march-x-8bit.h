/***********************************************************************************
				The 6 steps of the algorithm:-
				(Note: The data values written depend on the defined access width,
				below is an example if using 16 bits.)				
				STEP1 - Write all zeros to RAM.
				STEP2 - Starting at lowest address,
						 check read zeros, write ones(0xFFFF).
				STEP3 - Starting at highest address,
						 read ones(0xFFFF), write zeros(0x0000).
				STEP4 - Starting at lowest address,
						 check read zeros, write 0xAAAA.
				STEP5 - Starting at highest address,
						 read 0xAAAA, write 0x5555.
				STEP6 - Check read all 0x5555 from RAM.
***********************************************************************************/
#ifdef  March_x_Globals
#define March_x_ext
#else
#define March_x_ext  extern         //其他文件引用,自动增加 _extern
#endif


/**********************************************************************************
Revision History
DD-MMM-YYYY OSO-UID Description
24-Feb-2009 RTE-PJI First Release
28-May-2009 VDE (Version 1.0)
***********************************************************************************/

#ifndef _RAMTEST_MARCH_X_WOM_H_INCLUDED_
#define _RAMTEST_MARCH_X_WOM_H_INCLUDED_

//================================================================================
//------Includes                
//--------------------------------------------------------------------------------
//#include "misraTypedef.h"


/**********************************************************************************
 #defines
***********************************************************************************/
/*Set the RAM access size.
Define RAMTEST_MARCH_X_WOM_ACCESS_SIZE to be one of the following:*/
#define RAMTEST_MARCH_X_WOM_ACCESS_SIZE_8BIT 	1
//#define RAMTEST_MARCH_X_WOM_ACCESS_SIZE_16BIT	2
//#define RAMTEST_MARCH_X_WOM_ACCESS_SIZE_32BIT	3

#define RAMTEST_MARCH_X_WOM_ACCESS_SIZE 	RAMTEST_MARCH_X_WOM_ACCESS_SIZE_8BIT

/*Limiting the maximum size of the test area will decrease the run time of the test.
This limiting is done by reducing the maximum number of words that the test area
can consist of so that a variable of a smaller type can be used.
The size of a word is defined by the RAM_ACCESS_SIZE.
Define RAMTEST_MARCH_X_WOM_MAX_WORDS to be one of the following:*/
#define RAMTEST_MARCH_X_WOM_MAX_WORDS_8BIT  	1 /*(h'FF words)*/
//#define RAMTEST_MARCH_X_WOM_MAX_WORDS_16BIT 	2 /*(h'FFFF words)*/
//#define RAMTEST_MARCH_X_WOM_MAX_WORDS_32BIT 	3 /*(h'FFFFFFFF words).*/

#define RAMTEST_MARCH_X_WOM_MAX_WORDS 		RAMTEST_MARCH_X_WOM_MAX_WORDS_8BIT

/***********************************************************************************
 Function Prototypes
***********************************************************************************/
bool_t RamTest_March_X_WOM(         const uint8_t       ui32_StartAddr,
                                    const uint8_t       ui32_EndAddr,
                                    uint8_t * const   p_RAMSafe       );






#endif