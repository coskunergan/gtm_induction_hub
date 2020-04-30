
                INCLUDE "..\TKS_GLOBE_VARIES.INC"


                PUBLIC  _asm_mcu_Initial


                ;EXTERN  POR_ID     :BYTE
                PUBLIC   POR_ID

                ;==============
                ;=DATA SETCTION
                ;==============
Data_section    .SECTION            'DATA'
                POR_ID  DB  2 DUP(?)

                ;========================================
                ;= MACRO define for MCU hardware initial=
                ;========================================
                ;   MACRO
MCU_INITIAL     .SECTION            'CODE'
_asm_mcu_Initial:
                ;   Proc
                ;--------------------------------
                ;-INITIAL FOR BS84C12A  ---------
                ;--------------------------------
                ;-SET SYSTEM CLOCK
                MOV     A,((SystemClock<<4)^00110000B)&00110000B
                MOV     CTRL,A
                ;--
                MOV     A,00000011B
                MOV     SMOD,A
                ;-WDT INITIAL USE 125/500MS WHEN ENABLE POWER SAVE MODE
;;;;;;;;;;;;;;;;MOV     A,01010011B     ;500   MS
                MOV     A,01010010B     ;125   MS
                MOV     WDTC,A
                ;-IF POWER SAVING MODE ENABLE
                if      PowerSave==1
                SZ      TO
                JMP     WDT_WAKEUP      ;IF WAKEUP BY WDT TIME OUT
                endif
                ;-DISABLE ADC
                CLR     ACERL
                MOV     A,01100000B
                MOV     ADCR0,A
                CLR     ADCR1
                ;-CLEAR BANK2 280H~2DFH
                MOV     A,2
                MOV     BP,A
                MOV     A,80H
                CALL    CLEAR_RAM
                ;-CLEAR BANK1 180H~1FFH
                MOV     A,1
                MOV     BP,A
                MOV     A,80H
                CALL    CLEAR_RAM
                ;-CLEAR BANK0 060H~0FFH
                CLR     BP
                MOV     A,60H
                CALL    CLEAR_RAM

                Ret

;;;;;;;;;;;;;;;;ENDM

;MCU_INITIAL    ENDP


CLEAR_RAM:
                MOV     MP1,A
            ifdef  BP
                ;-CHECK BANK
                SZ      BP
                JMP     $+7
            endif
                ;-CHECK POR_ID RAM
                MOV     A,OFFSET POR_ID
                XOR     A,MP1
                MOV     A,OFFSET POR_ID+1
                SNZ     Z
                XOR     A,MP1
                SNZ     Z
                ;-CLEAR RAM
                CLR     IAR1
                SIZA    MP1
                JMP     CLEAR_RAM
                Nop
                RET

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;//{}
;//*/
