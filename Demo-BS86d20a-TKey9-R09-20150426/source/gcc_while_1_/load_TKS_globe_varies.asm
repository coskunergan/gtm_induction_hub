

INCLUDE "..\TKS_GLOBE_VARIES.INC"


;-----------------------------------------------------------------------
;-PUBLIC LABEL asmCall
PUBLIC  _LOAD_TKS_GLOBE_VARIES
PUBLIC  _LOAD_HXT_REFERENCE


extern  _GLOBE_VARIES    :BYTE
extern  _KEY_IO_SEL      :BYTE


;***********************************************************************
;|©k©k©k©k©k©k©k©k©k©k©k©k©k©k©k©k©k©k©k©k©k©k©k©k©k©k©k©k©k©k©k©k©k©k©k
;| SUB.NAME :
;| INPUT    :
;| OUTPUT   :
;| USED REG :
;| FUNCTION :
;|______________________________________________________________________
;;======================================================================
LOAD_TKS_GLOBE_VARIES       .SECTION          'CODE'
;;----------------------------------------------------------------------
_LOAD_TKS_GLOBE_VARIES      PROC
_LOAD_HXT_REFERENCE:
                ;------------------------
                ;------------------------
                ;-SET TKS LIBRARY OPTION-
                ;------------------------
                MOV     A,GlobeOptionA
                MOV     _GLOBE_VARIES[0],A
                MOV     A,GlobeOptionB
                MOV     _GLOBE_VARIES[1],A
                MOV     A,GlobeOptionC
                MOV     _GLOBE_VARIES[2],A

                ;--------------------------
                ;-SET TOUCH OR IO ATTRIBUTE
                ;--------------------------
                MOV     A,IO_TOUCH_ATTR&0FFH
                MOV     _KEY_IO_SEL[0],A

                ;-IF OVER 2 TOUCH IP (8~16KEY)
                if      TouchIPamount > 2
                MOV     A,(IO_TOUCH_ATTR>>8)&0FFH
                MOV     _KEY_IO_SEL[1],A
                endif

                ;-IF OVER 4 TOUCH IP (17~24KEY)
                if      TouchIPamount > 4
                MOV     A,(IO_TOUCH_ATTR>>16)&0FFH
                MOV     _KEY_IO_SEL[2],A
                endif

                ;-IF OVER 6 TOUCH IP (25~32KEY)
                if      TouchIPamount > 6
                MOV     A,(IO_TOUCH_ATTR>>24)&0FFH
                MOV     _KEY_IO_SEL[3],A
                endif

                ;------------------------
                ;-SET TOUCH KEY THRESHOLD
                ;------------------------
                ;-KEY1 THRESHOLD
                MOV     A,Key1Threshold
                MOV     _GLOBE_VARIES[3],A
                ;-KEY2 THRESHOLD
                MOV     A,Key2Threshold
                MOV     _GLOBE_VARIES[4],A
                ;-KEY3 THRESHOLD
                MOV     A,Key3Threshold
                MOV     _GLOBE_VARIES[5],A
                ;-KEY4 THRESHOLD
                MOV     A,Key4Threshold
                MOV     _GLOBE_VARIES[6],A

                ;-IF OVER 1 TOUCH IP (5~8KEY)
                if      TouchIPamount > 1
                ;-KEY5 THRESHOLD
                MOV     A,Key5Threshold
                MOV     _GLOBE_VARIES[7],A
                ;-KEY6 THRESHOLD
                MOV     A,Key6Threshold
                MOV     _GLOBE_VARIES[8],A
                ;-KEY7 THRESHOLD
                MOV     A,Key7Threshold
                MOV     _GLOBE_VARIES[9],A
                ;-KEY8 THRESHOLD
                MOV     A,Key8Threshold
                MOV     _GLOBE_VARIES[10],A
                endif

                ;-IF OVER 2 TOUCH IP (9~12KEY)
                if     TouchIPamount > 2
                ;-KEY9 THRESHOLD
                MOV     A,Key9Threshold
                MOV     _GLOBE_VARIES[11],A
                ;-KEY10 THRESHOLD
                MOV     A,Key10Threshold
                MOV     _GLOBE_VARIES[12],A
                ;-KEY11 THRESHOLD
                MOV     A,Key11Threshold
                MOV     _GLOBE_VARIES[13],A
                ;-KEY12 THRESHOLD
                MOV     A,Key12Threshold
                MOV     _GLOBE_VARIES[14],A
                endif

                ;-IF OVER 3 TOUCH IP (13~16KEY)
                if      TouchIPamount > 3
                ;-KEY13 THRESHOLD
                MOV     A,Key13Threshold
                MOV     _GLOBE_VARIES[15],A
                ;-KEY14 THRESHOLD
                MOV     A,Key14Threshold
                MOV     _GLOBE_VARIES[16],A
                ;-KEY15 THRESHOLD
                MOV     A,Key15Threshold
                MOV     _GLOBE_VARIES[17],A
                ;-KEY16 THRESHOLD
                MOV     A,Key16Threshold
                MOV     _GLOBE_VARIES[18],A
                endif

                ;-IF OVER 4 TOUCH IP (16~20KEY)
                if      TouchIPamount > 4
                ;-KEY17 THRESHOLD
                MOV     A,Key17Threshold
                MOV     _GLOBE_VARIES[19],A
                ;-KEY18 THRESHOLD
                MOV     A,Key18Threshold
                MOV     _GLOBE_VARIES[20],A
                ;-KEY19 THRESHOLD
                MOV     A,Key19Threshold
                MOV     _GLOBE_VARIES[21],A
                ;-KEY20 THRESHOLD
                MOV     A,Key20Threshold
                MOV     _GLOBE_VARIES[22],A
                endif

                ;-IF OVER 5 TOUCH IP (21~24KEY)
                if      TouchIPamount > 5
                ;-KEY17 THRESHOLD
                MOV     A,Key21Threshold
                MOV     _GLOBE_VARIES[23],A
                ;-KEY18 THRESHOLD
                MOV     A,Key22Threshold
                MOV     _GLOBE_VARIES[24],A
                ;-KEY19 THRESHOLD
                MOV     A,Key23Threshold
                MOV     _GLOBE_VARIES[25],A
                ;-KEY20 THRESHOLD
                MOV     A,Key24Threshold
                MOV     _GLOBE_VARIES[26],A
                endif

                ;-IF OVER 6 TOUCH IP (24~28KEY)
                if      TouchIPamount > 6
                ;-KEY17 THRESHOLD
                MOV     A,Key25Threshold
                MOV     _GLOBE_VARIES[27],A
                ;-KEY18 THRESHOLD
                MOV     A,Key26Threshold
                MOV     _GLOBE_VARIES[28],A
                ;-KEY19 THRESHOLD
                MOV     A,Key27Threshold
                MOV     _GLOBE_VARIES[29],A
                ;-KEY20 THRESHOLD
                MOV     A,Key28Threshold
                MOV     _GLOBE_VARIES[30],A
                endif

                ;-IF OVER 7 TOUCH IP (29~32KEY)
                if    TouchIPamount > 7
                ;-KEY17 THRESHOLD
                MOV     A,Key29Threshold
                MOV     _GLOBE_VARIES[31],A
                ;-KEY18 THRESHOLD
                MOV     A,Key30Threshold
                MOV     _GLOBE_VARIES[32],A
                ;-KEY19 THRESHOLD
                MOV     A,Key31Threshold
                MOV     _GLOBE_VARIES[33],A
                ;-KEY20 THRESHOLD
                MOV     A,Key32Threshold
                MOV     _GLOBE_VARIES[34],A
                endif


                RET
_LOAD_TKS_GLOBE_VARIES  ENDP
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;//{}
;//*/
