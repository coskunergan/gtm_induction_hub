

;;**********************************************************************
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;SFR CHECK START;;;;;;;;;;;;;;;;;;;;;
;;;SFR CHECK
;;;OK:errflag_SFR=0, NG:errflag_SFR=1
;;;内部寄存器检测模块
;-----------------------------------------------------------------------
SFR_CHECK_MAIN: ;CLR     emi_backup                 ;中断,给标识;再检测!
                ;---------------------
                ;SZ      EMI
                ;SET     emi_backup
                ;CLR     EMI
                ;---------------------
                LCLR    errFlag1_SFR                ;异常标识,预先置零
SFR_WRITE_55_AND_CMP:
;---------------------------------------------------
;ACC
;---------------------------------------------------
                ;mov     TEMP_ACC0,A                 ;ACC
                MOV     A,55H
                CALL    SFR_CMP_55
                NOP
                LSZ     errFlag1_SFR
                JMP     EXT_SFR_CHECK
;---------------------------------------------------
;MP0
;---------------------------------------------------
                mov     a,MP0
                mov     TEMP_SFR,a                  ;MP0
                ;-----------------------------------
                MOV     A,55H
                MOV     mp0,A
                MOV     A,MP0           ;MP0=55H?
                CALL    SFR_CMP_55
                mov     a,TEMP_SFR
                mov     MP0,a
                LSZ     errFlag1_SFR
                JMP     EXT_SFR_CHECK
;---------------------------------------------------
;MP1L
;---------------------------------------------------
                mov     a,MP1L
                mov     TEMP_SFR,a                  ;MP1L
                ;---------------------
                MOV     A,55H
                MOV     MP1L,A
                MOV     A,MP1L          ;MP1L=55H?
                CALL    SFR_CMP_55
                ;---------------------
                mov     a,TEMP_SFR
                mov     MP1L,a
                ;---------------------
                LSZ     errFlag1_SFR
                JMP     EXT_SFR_CHECK
;---------------------------------------------------
;MP1H
;---------------------------------------------------
                mov     a,MP1H
                mov     TEMP_SFR,a                  ;MP1H
                ;---------------------
                MOV     A,55H
                MOV     MP1H,A
                MOV     A,MP1H          ;MP1H=55H?
                CALL    SFR_CMP_55
                ;---------------------
                mov     a,TEMP_SFR
                mov     MP1H,a
                ;---------------------
                LSZ     errFlag1_SFR
                JMP     EXT_SFR_CHECK
;---------------------------------------------------
;MP2L
;---------------------------------------------------
                mov     a,MP2L
                mov     TEMP_SFR,a                  ;MP2L
                ;---------------------
                MOV     A,55H
                MOV     MP2L,A
                MOV     A,MP2L          ;MP2L=55H?
                CALL    SFR_CMP_55
                ;---------------------
                mov     a,TEMP_SFR
                mov     MP2L,a
                ;---------------------
                LSZ     errFlag1_SFR
                JMP     EXT_SFR_CHECK
;---------------------------------------------------
;MP2H
;---------------------------------------------------
                mov     a,MP2H
                mov     TEMP_SFR,a                  ;MP2H
                ;---------------------
                MOV     A,55H
                MOV     MP2H,A
                MOV     A,MP2H          ;MP2H=55H?
                CALL    SFR_CMP_55
                ;---------------------
                mov     a,TEMP_SFR
                mov     MP2H,a
                ;---------------------
                LSZ     errFlag1_SFR
                JMP     EXT_SFR_CHECK
;---------------------------------------------------
;TBLP
;---------------------------------------------------
                mov     a,TBLP
                mov     TEMP_SFR,a                  ;TBLP
                MOV     A,55H
                MOV     TBLP,A
                MOV     A,TBLP          ;TBLP=55H?
                CALL    SFR_CMP_55
                mov     a,TEMP_SFR
                mov     TBLP,a
                LSZ     errFlag1_SFR
                JMP     EXT_SFR_CHECK
;---------------------------------------------------
;TBHP
;---------------------------------------------------
                mov     a,TBHP                      ;xxx1-1111
                mov     TEMP_SFR,a                  ;TBHP
                ;---------------------
                MOV     A,15H
                MOV     TBHP,A
                MOV     A,TBHP          ;TBLH=15H?
                XOR     A,15H
                snz     z
                LSET    errFlag1_SFR                ;errFlag1_SFR = 1;
                ;-----------------------------------
                mov     a,TEMP_SFR
                mov     TBHP,a
                LSZ     errFlag1_SFR
                JMP     EXT_SFR_CHECK
;---------------------------------------------------
;TBLH
;---------------------------------------------------
                mov     a,TBLH
                mov     TEMP_SFR,a                  ;TBLH
                ;---------------------
                MOV     A,55H
                MOV     TBLH,A
                MOV     A,TBLH          ;TBLH=55H?
                CALL    SFR_CMP_55
                ;---------------------
                mov     a,TEMP_SFR
                mov     TBLH,a
                LSZ     errFlag1_SFR
                JMP     EXT_SFR_CHECK
;---------------------------------------------------
;IAR0
;chaos Ram for Indirect address test
;---------------------------------------------------
                mov     a,0FFH                      
                mov     MP0,a
                MOV     A,55H
                MOV     IAR0,A
                MOV     A,IAR0
                CALL    SFR_CMP_55
                Nop
                LSZ     errFlag1_SFR
                JMP     EXT_SFR_CHECK
;---------------------------------------------------
;IAR1
;chaos Ram for Indirect address test
;---------------------------------------------------
                mov     a,0FFH                      
                mov     MP1L,a
                mov     a,0
                mov     MP1H,a
                ;---------------------
                MOV     A,55H
                MOV     IAR1,A
                MOV     A,IAR1
                CALL    SFR_CMP_55
                Nop
                LSZ     errFlag1_SFR
                JMP     EXT_SFR_CHECK
;---------------------------------------------------
;IAR2
;chaos Ram for Indirect address test
;---------------------------------------------------
                mov     a,0FFH                      
                mov     MP2L,a
                mov     a,0
                mov     MP2H,a
                ;---------------------
                MOV     A,55H
                MOV     IAR2,A
                MOV     A,IAR2
                CALL    SFR_CMP_55
                Nop
                LSZ     errFlag1_SFR
                JMP     EXT_SFR_CHECK
;=======================================================================
SFR_WRITE_AA_AND_CMP:
;-----------------------------------------------------------------------
;ACC
;---------------------------------------------------
                MOV     A,0AAH
                CALL    SFR_CMP_AA
                NOP
                LSZ     errFlag1_SFR
                JMP     EXT_SFR_CHECK
;---------------------------------------------------
;MP0
                mov     a,MP0
                mov     TEMP_SFR,a
                MOV     A,0AAH
                MOV     mp0,A
                MOV     A,MP0           ;MP0=0xAA?
                CALL    SFR_CMP_AA
                mov     a,TEMP_SFR
                mov     MP0,a
                LSZ     errFlag1_SFR
                JMP     EXT_SFR_CHECK
;---------------------------------------------------
;MP1L
                mov     a,MP1L
                mov     TEMP_SFR,a
                MOV     A,0AAH
                MOV     MP1L,A
                MOV     A,MP1L          ;MP1L=0xAA?
                CALL    SFR_CMP_AA
                mov     a,TEMP_SFR
                mov     MP1L,a
                LSZ     errFlag1_SFR
                JMP     EXT_SFR_CHECK
;---------------------------------------------------
;MP1H
                mov     a,MP1H
                mov     TEMP_SFR,a
                MOV     A,0AAH
                MOV     MP1H,A
                MOV     A,MP1H          ;MP1H=0xAA?
                CALL    SFR_CMP_AA
                mov     a,TEMP_SFR
                mov     MP1H,a
                LSZ     errFlag1_SFR
                JMP     EXT_SFR_CHECK
;---------------------------------------------------
;MP2L
                mov     a,MP2L
                mov     TEMP_SFR,a
                MOV     A,0AAH
                MOV     MP2L,A
                MOV     A,MP2L          ;MP2L=0xAA?
                CALL    SFR_CMP_AA
                mov     a,TEMP_SFR
                mov     MP2L,a
                LSZ     errFlag1_SFR
                JMP     EXT_SFR_CHECK
;---------------------------------------------------
;MP2H
                mov     a,MP2H
                mov     TEMP_SFR,a
                MOV     A,0AAH
                MOV     MP2H,A
                MOV     A,MP2H          ;MP2H=0xAA?
                CALL    SFR_CMP_AA
                mov     a,TEMP_SFR
                mov     MP2H,a
                LSZ     errFlag1_SFR
                JMP     EXT_SFR_CHECK
;===================================================
;TBLP
                mov     a,TBLP
                mov     TEMP_SFR,a
                MOV     A,0AAH
                MOV     TBLP,A
                MOV     A,TBLP          ;TBLP=0xAA?
                CALL    SFR_CMP_AA
                mov     a,TEMP_SFR
                mov     TBLP,a
                LSZ     errFlag1_SFR
                JMP     EXT_SFR_CHECK
;---------------------------------------------------
;TBHP
                mov     a,TBHP                      ;xxx1-1111
                mov     TEMP_SFR,a                  ;TBHP
                ;---------------------
                MOV     A,0AH
                MOV     TBHP,A
                MOV     A,TBHP          ;TBLH=0x0A?
                XOR     A,0AH
                snz     z
                LSET    errFlag1_SFR                ;errFlag1_SFR = 1;
                ;-----------------------------------
                mov     a,TEMP_SFR
                mov     TBHP,a
                LSZ     errFlag1_SFR
                JMP     EXT_SFR_CHECK
;---------------------------------------------------
;TBLH
                mov     a,TBLH
                mov     TEMP_SFR,a                  ;TBLH
                ;---------------------
                MOV     A,0AAH
                MOV     TBLH,A
                MOV     A,TBLH          ;TBLH=0AAH?
                CALL    SFR_CMP_AA
                ;---------------------
                mov     a,TEMP_SFR
                mov     TBLH,a
                LSZ     errFlag1_SFR
                JMP     EXT_SFR_CHECK
;---------------------------------------------------
;IAR0
;chaos Ram for Indirect address test
;---------------------------------------------------
                mov     a,0FFH                      
                mov     MP0,a
                MOV     A,0AAH
                MOV     IAR0,A
                MOV     A,IAR0
                CALL    SFR_CMP_AA
                Nop
                LSZ     errFlag1_SFR
                JMP     EXT_SFR_CHECK
;---------------------------------------------------
;IAR1
;chaos Ram for Indirect address test
;---------------------------------------------------
                mov     a,0FFH                      
                mov     MP1L,a
                mov     a,0
                mov     MP1H,a
                ;---------------------
                MOV     A,0AAH
                MOV     IAR1,A
                MOV     A,IAR1
                CALL    SFR_CMP_AA
                Nop
                LSZ     errFlag1_SFR
                JMP     EXT_SFR_CHECK
;---------------------------------------------------
;IAR2
;chaos Ram for Indirect address test
;---------------------------------------------------
                mov     a,0FFH                      
                mov     MP2L,a
                mov     a,0
                mov     MP2H,a
                ;---------------------
                MOV     A,0AAH
                MOV     IAR2,A
                MOV     A,IAR2
                CALL    SFR_CMP_AA
                Nop
                LSZ     errFlag1_SFR
                JMP     EXT_SFR_CHECK
;-----------------------------------------------------------------------
EXT_SFR_CHECK:  ;mov     A,TEMP_ACC0                ;恢复ACC
                ;-----------------------------------
                ;SZ      emi_backup
                ;SET     EMI                        
                ;SFR_CHECK_MAIN, 中断内调用!!!
                RET
;=======================================================================
;
;
;
;=======================================================================
SFR_CMP_55:
                XOR     A,55H
                SNZ     Z               ;A=55H,Z=1
                LSET    errFlag1_SFR
                RET
SFR_CMP_AA:
                XOR     A,0AAH
                SNZ     Z               ;A=0AAH,Z=1
                LSET    errFlag1_SFR
                RET
;;;;;;;;;;;;;;;;;;;;;;;;SFR CHECK END;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;=======================================================================
check_status_reg:
                Lclr    errFlag1_SFR                ;PDT TO 不检测和校验
                ;-------------------------------------------------------
                mov     a, 48H                      ;AC, OV = 1
                add     a, 48H
                snz     AC
                jmp     status_check_error
                snz     OV
                jmp     status_check_error
                mov     a, 00H                      ;AC, OV = 0
                add     a, 7FH
                sz      AC
                jmp     status_check_error
                sz      OV
                jmp     status_check_error
                ;-------------------------------------------------------
                mov     a, 00H                      ;SC = 1
                add     a, 80H
                snz     SC
                jmp     status_check_error
                mov     a, 00H                      ;SC = 0
                add     a, 08H
                sz      SC
                jmp     status_check_error
                ;-------------------------------------------------------
                mov     a, 66H                      ;Z, CZ, C = 1
                sub     a, 66H
                snz     CZ
                jmp     status_check_error
                snz     z
                jmp     status_check_error
                snz     c
                jmp     status_check_error
                ;-----------------------------------
                mov     a, 55H                      ;Z, CZ, C = 0
                sub     a, 66H
                sz      CZ
                jmp     status_check_error
                sz      z
                jmp     status_check_error
                sz      c
                jmp     status_check_error
                ;-------------------------------------------------------
                Nop                                 ;check OK, goto end
                jmp     end_check_status
status_check_error:
                LSET    errFlag1_SFR                ;errFlag1_SFR=1
                jmp     end_check_status
                ;-----------------------------------
end_check_status:
                Ret
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;//{}
;//*/
