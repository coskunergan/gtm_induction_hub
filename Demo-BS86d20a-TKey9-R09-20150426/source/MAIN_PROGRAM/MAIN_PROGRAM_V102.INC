;===================================================================
;   Created by: Holtek Touch Key Workshop, Version 3.0.2.6
;   MAIN_PROGRAM_V101.inc
;   05:48:27 PM Friday, October 24, 2014
;===================================================================
;|``````````````````````````````````````````````````````````````````
;|  MAIN_PROGRAM INCLUDE FILE
;|__________________________________________________________________
;|``````````````````````````````````````````````````````````````````
;|  INCLUDE   LIBRARY
;|  EXTERNAL  REFERENCE FILE
;|__________________________________________________________________
;;==================================================================
INCLUDE "..\TKS_GLOBE_VARIES.INC"
INCLUDE "MAIN_PROGRAM_20160302.asm"


IF      CPU_IS_BS86D20A==1
        ;-FUNCTION DEFINE               ;-FUNCTION NAME
INCLUDE "..\BS86D20A_LIBV413\BS86D20A_LIBV413.AEX"
#DEFINE EXTEND_FUNCTION_1A_INITIAL      _BS86D20A_LIBV413_INITIAL
#DEFINE EXTEND_FUNCTION_1A              _BS86D20A_LIBV413
#DEFINE TKS_LIBV413_Func                _BS86D20A_LIBV413
ENDIF


IF      CPU_IS_BS66F360==1
        ;-FUNCTION DEFINE               ;-FUNCTION NAME
INCLUDE "..\BS66F360_LIBV413\BS66F360_LIBV413.AEX"
#DEFINE EXTEND_FUNCTION_1A_INITIAL      _BS66F360_LIBV413_INITIAL
#DEFINE EXTEND_FUNCTION_1A              _BS66F360_LIBV413
#DEFINE TKS_LIBV413_Func                _BS66F360_LIBV413
ENDIF


IF  0
        ;-FUNCTION DEFINE               ;-FUNCTION NAME
INCLUDE "..\IIC_SLAVE_TEST_V101\IIC_SLAVE_TEST_V101.AEX"
#DEFINE EXTEND_FUNCTION_1B_INITIAL     _IIC_SLAVE_TEST_V101_INITIAL
#DEFINE EXTEND_FUNCTION_1B             _IIC_SLAVE_TEST_V101
ENDIF

        ;-FUNCTION DEFINE               ;-FUNCTION NAME
INCLUDE "..\USER_PROGRAM\USER_PROGRAM.AEX"
#DEFINE EXTEND_FUNCTION_1D_INITIAL      _USER_PROGRAM_INITIAL
#DEFINE EXTEND_FUNCTION_1D              _USER_PROGRAM