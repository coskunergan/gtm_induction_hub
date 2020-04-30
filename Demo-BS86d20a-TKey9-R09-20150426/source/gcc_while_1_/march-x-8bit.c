/***********************************************************************************
 DISCLAIMER : We (Renesas Technology Europe Limited) do NOT warrant that the Software
              is free from claims by a third party of copyright, patent, trademark,
              trade secret or any other intellectual property infringement.

              Under no circumstances are we liable for any of the following:

              1. third-party claims against you for losses or damages;
              2. loss of, or damage to, your records or data; or
              3. economic consequential damages (including lost profits or savings)
                 or incidental damages, even if we are informed of their possibility.

              We do not warrant uninterrupted or error free operation of the Software.
              We have no obligation to provide service, defect, correction, or any
              maintenance for the Software. We have no obligation to supply any
              Software updates or enhancements to you even if such are or later become
              available.

              IF YOU DOWNLOAD OR USE THIS SOFTWARE YOU AGREE TO THESE TERMS.

              THERE ARE NO WARRANTIES, EXPRESS OR IMPLIED, INCLUDING THE IMPLIED
              WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.

FILE NAME   :   ramtest_march_x_wom.c

DESCRIPTION :   RAM memory test based on March X algorithm.
                The standard March X algorithm has been converted for
                Word Oriented Memories to decrease the run time.
                An extra 2 March elements have been added for detection
                of intra word faults.
                The memory access width is defined in the header,
                see RAMTEST_MARCH_X_WOM_ACCESS_SIZE.
                The maximum ram test area is defined in the header,
                see RAMTEST_MARCH_X_WOM_MAX_WORDS.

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

/**********************************************************************************
Revision History
DD-MMM-YYYY OSO-UID Description
24-Feb-2009 RTE-PJI First Release
28-May-2009 VDE (Version 1.0)
***********************************************************************************/

////#define     March_x_Globals
//#define     Mydef extern


/***********************************************************************************
Includes
***********************************************************************************/
//#include <stddef.h> /*Provides NULL declaration*/
#include "misraTypedef.h"
#include "march-x-8bit.h"
#include "data.h"



/**********************************************************************************
 #defines
***********************************************************************************/



//==================================================================================
/*The selected RAM access size changes the followign #defines.*/
//#if (RAMTEST_MARCH_X_WOM_ACCESS_SIZE == RAMTEST_MARCH_X_WOM_ACCESS_SIZE_8BIT)
    /*8 bit access */

    /*Data Patterns used*/
    #define DATA_PATTERN_00 0x00U
    #define DATA_PATTERN_FF 0xFFU
    #define DATA_PATTERN_AA 0xAAU
    #define DATA_PATTERN_55 0x55U

    /*Number of bytes in WORD*/
    #define BYTES_PER_WORD 1U

    /*Used to check an address is 8 bit alligned */
    #define ALIGNMENT_BITS 0x00UL

    /*Set the variable type used for RAM access*/
    //typedef uint8_t    TYPE_ACCESS_t;



/*Sets the variable type used to hold the number of WORDS in the test are,
see header file for explanation.*/
//#if (RAMTEST_MARCH_X_WOM_MAX_WORDS == RAMTEST_MARCH_X_WOM_MAX_WORDS_8BIT)
    //typedef uint8_t    TYPE_WORDS_t;


/***********************************************************************************
Function Prototypes
***********************************************************************************/
uint8_t RAM_MARCH_X_WOM (void );

static uint8_t March_X_WOM_increment(   //volatile uint8_t idata* pui_RAM,
                                        const uint8_t ui_NumBlocks,
                                        const uint8_t ui_ValueRead,
                                        const uint8_t ui_ValueWrite     );

static uint8_t March_X_WOM_decrement(   //volatile uint8_t idata* pui_RAM,
                                        const uint8_t ui_NumBlocks,
                                        const uint8_t ui_ValueRead,
                                        const uint8_t ui_ValueWrite     );

static void MemoryCopy(     const volatile uint8_t * const pui_Source,
                                  volatile uint8_t * const pui_Dest,
                                     const uint8_t   const ui_NumBlocks );


/***********************************************************************************
User Program Code
***********************************************************************************/



/************************************************************************************
Function Name : RamTest_March_X_WOM
Description   : RAM memory test using March X algorithm for WOM.
Parameters    : ui32_StartAddr - Start address (Aligned with chosen access width).
                ui32_EndAddr   - end address (Aligned with chosen access width)
                pui_RAMSafe    - For a destructive memory test set to NULL.
                                For a non-destructive memory test,
                                set to the start of a buffer
                                that is large enough to copy the contents
                                of the test RAM area into it.
                                (Aligned with chosen access width)

                Note: StartAddr must be less than or equall to the end address.

Return Value  : TRUE = TEST Passed. FALSE = TEST or parameter check Failed.
************************************************************************************/

//=====================================================================================
//uint8_t RAM_MARCH_X_WOM (   const uint8_t ui32_StartAddr,
//                            const uint8_t ui32_EndAddr,
//                                  uint8_t * const p_RAMSafe   )
uint8_t RAM_MARCH_X_WOM (void )
{
    //bool_t
    //b_Result = 1;
    //bool_t
    b_Result = TRUE;

    //U8_STARTADDR = ui32_StartAddr;
    //U8_ENDADDR   = ui32_EndAddr;


    /*Convert to the selected access width*/
    //uint8_t idata* data pui_RAMSafe = (uint8_t idata*)p_RAMSafe;
    pui_RAMSafe = (uint8_t *)pSafeRam;

    /*Check parameters*/
    {
        /*Check start address is alligned with chosen access width.*/

        /*Check end address is alligned with chosen access width*/

        /*Check end address is greater or equall to start address*/
        //if(U8_STARTADDR > U8_ENDADDR)
        {
            //b_Result = FALSE;
        }
        /*Check buffer is alligned with chosen access width (if it is being used)*/
        /*NOTE: This causes MISRA message 0306 -
        "The size of integer required to hold the result of a pointer
         cast is implementation-defined."
        This is recognised as unavoidable for certain embedded applications.*/

        //else
        {
            /*Calculate number of words this covers*/
            u8_NumInBlock = 16;//1 + ((U8_ENDADDR - U8_STARTADDR) / BYTES_PER_WORD);

            /*Check that the number of words required fits into any user defined
            limits that may have been set.*/
            //#if (RAMTEST_MARCH_X_WOM_MAX_WORDS == RAMTEST_MARCH_X_WOM_MAX_WORDS_8BIT)
                if(u8_NumInBlock > 0xFFuL)
                {
                    b_Result = FALSE;
                }

            /*Parameters Ok*/
        }
    }

    /*Only perform the test if the parameter checking was OK */
    if(TRUE == b_Result)
    {
        /*Point to start of RAM to test*/
        /*NOTE: This causes MISRA message 0303 -
        "Cast between a pointer to volatile object and an integral type"
        This is recognised as unavoidable for certain embedded applications.*/
        pui_RAM = (  uint8_t *)U8_STARTADDR;

        /*Do we need to keep the current RAM contents?*/
        if(pui_RAMSafe != NULL)
        {
            /*Copy Test area contents to safe RAM*/
            /*NOTE: This causes MISRA message 0303 -
            "Cast between a pointer to volatile object and an integral type"
            This is recognised as unavoidable for certain embedded applications.*/
            MemoryCopy( (const uint8_t* const )U8_STARTADDR,
                        (volatile uint8_t* const)pui_RAMSafe,
                         (uint8_t)u8_NumInBlock);
        }



        /*Perform the actual test*/
        //b_Result = Start_March_X_WOM(pui_RAM, (uint8_t)ui32_NumBlocks);
        {
            /* 1) Write all zeros */                //[55--->>>-----]
            for(ui_BlockIndex = 0; ui_BlockIndex < u8_NumInBlock; ui_BlockIndex++)
            {
                pui_RAM[ui_BlockIndex] = DATA_PATTERN_55;
            }
            /* 2) Starting at lowest address and incrementing up,
            check read h'0000 then write h'FFFF */  //[55--->>>---AA]
            if(FALSE == March_X_WOM_increment( u8_NumInBlock,
                                                     DATA_PATTERN_55, DATA_PATTERN_AA))
            {
                b_Result = FALSE;
            }
            /* 3) Starting at highest address and decrementing down,
            check read h'FFFF then write h'0000 */  //[AA--->>>---55]
            else if(FALSE == March_X_WOM_increment( u8_NumInBlock,
                                                         DATA_PATTERN_AA, DATA_PATTERN_55))
            {
                b_Result = FALSE;
            }
            /* 4) Starting at lowest address and incrementing up,
            check read h'0000 then write h'AAAA*/   //[AA---<<<---55]
            else if(FALSE == March_X_WOM_decrement( u8_NumInBlock,
                                                          DATA_PATTERN_55, DATA_PATTERN_AA))
            {
                b_Result = FALSE;
            }
            /* 5) Starting at highest address and decrementing down,
            check read h'AAAA then write h'5555*/   //[55---<<<---AA]
            else if(FALSE == March_X_WOM_decrement( u8_NumInBlock,
                                                         DATA_PATTERN_AA, DATA_PATTERN_55))
            {
                b_Result = FALSE;
            }
            else
            {
                /*6) Check read all h'5555*/        //[-----<<<---55]
                for(ui_BlockIndex = (u8_NumInBlock-1); ui_BlockIndex >0; ui_BlockIndex-- )
                {
                    if(pui_RAM[ui_BlockIndex] != DATA_PATTERN_55)
                    {
                        b_Result = FALSE;
                        break;
                    }
                }
            }
        }

        /*Do we need to restore the original RAM contents?*/
        if(pui_RAMSafe != NULL)
        {
            /*Copy Test area contents to safe RAM*/
            /*NOTE: This causes MISRA message 0303 -
            "Cast between a pointer to volatile object and an integral type"
            This is recognised as unavoidable for certain embedded applications.*/
            MemoryCopy( ( const volatile uint8_t* const )pui_RAMSafe,
                        ( uint8_t*  )U8_STARTADDR,
                        ( uint8_t )u8_NumInBlock                    );
        }


    }

    return b_Result;
}
/**************************************************************************************
Function Name : March_X_WOM_increment
Description   : Starting at lowest address and incrementing up, a word at a time,
                check Value equalls ValueRead,
                then write ValueWrite to it.

Parameters    : pui_RAM - pointer to start of RAM to test.
                ui_NumBlocks - number of words to test.
                ui_ValueRead - expected Value to read.
                ui_ValueWrite - value to write.

Return Value  : TRUE = TEST Passed. FALSE = TEST Failed.
*//////////////////////////////////////////////////////////////////////////////////////
static uint8_t March_X_WOM_increment( //volatile uint8_t idata* data pui_RAM,
                                        const uint8_t       ui_NumBlocks,
                                        const uint8_t       ui_ValueRead,
                                        const uint8_t       ui_ValueWrite  )
{
    uint8_t b_Result = TRUE;
    //uint8_t data ui_Value;
    //uint8_t data ui_BlockIndex;
    

    /*For each word*/
    for(ui_BlockIndex = 0; ui_BlockIndex < ui_NumBlocks; ui_BlockIndex++)
    {
        /*** Read RAM ***/
        ui_Value = pui_RAM[ui_BlockIndex];

        /*Check value is valueRead*/
        if(ui_ValueRead != ui_Value)
        {
            /*Value is not as expected*/
            b_Result = FALSE;
        }

        /*** Write RAM ****/
        pui_RAM[ui_BlockIndex] = ui_ValueWrite;

        /*If test has already failed then don't continue*/
        if(FALSE == b_Result)
        {
            break;
        }
    }

    return b_Result;
}

/**************************************************************************************
Function Name : March_X_WOM_decrement
Description   : Starting at highest address and decrementing down, a word at a time,
                check Value equalls ValueRead
                then write ValueWrite to it.

Parameters    : pui_RAM - pointer to start(lowest address) of RAM to test.
                ui_NumBlocks - number of words to test
                ui_ValueRead - expected Value to read.
                ui_ValueWrite - value to write.

Return Value  : TRUE = TEST Passed. FALSE = TEST Failed.
*//////////////////////////////////////////////////////////////////////////////////////
static uint8_t March_X_WOM_decrement(//volatile uint8_t idata*  data pui_RAM,
                                        const uint8_t ui_NumBlocks,
                                        const uint8_t ui_ValueRead,
                                        const uint8_t ui_ValueWrite  )
{
    uint8_t b_Result = TRUE;
    //uint8_t data ui_Value;
    //uint8_t data ui_BlockIndex;
    //uint8_t data ui_BlockLoop;    

    /*For each word*/
    for(ui_BlockLoop = ui_NumBlocks; ui_BlockLoop != 0; ui_BlockLoop--)
    {
        ui_BlockIndex = ui_BlockLoop-1;

        /*** Read RAM ***/
        ui_Value = pui_RAM[ui_BlockIndex];          //Keil 优化的很厉害啊!!!

        /*Check value is valueRead*/
        if(ui_ValueRead != ui_Value)
        {
            /*Value is not as expected*/
            b_Result = FALSE;
        }

        /*** Write RAM ****/
        pui_RAM[ui_BlockIndex] = ui_ValueWrite;

        /*If test has already failed then don't continue*/
        if(FALSE == b_Result)
        {
            break;
        }
    }

    return b_Result;
}

/**************************************************************************************
Function Name : MemoryCopy
Description   : Copy memory contents from a specified source to a
                specified destination.

Parameters    : pui_Source - pointer to start of source.
                pui_Dest - pointer to start of destination.
                ui_NumBlocks - Number of words to copy.

Return Value  : void
*//////////////////////////////////////////////////////////////////////////////////////
static void MemoryCopy(     const volatile uint8_t *     const  pui_Source,
                                  volatile uint8_t *     const  pui_Dest,
                                     const uint8_t       const  ui_NumBlocks            )
{
    uint8_t  ui_BlockIndex;
    

    for(ui_BlockIndex = 0; ui_BlockIndex < ui_NumBlocks; ui_BlockIndex++)
    {
        pui_Dest[ui_BlockIndex] = pui_Source[ui_BlockIndex];
    }
}
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~