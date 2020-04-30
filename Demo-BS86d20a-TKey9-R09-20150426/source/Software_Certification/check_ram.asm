;*******************************
;|﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋
;| This is a style of lhx6sean.
;|______________________________
;/*/

extern      _INC_RAM_INDEX      :near               ;:near is 'C' subroutine

INCLUDE     "..\Software_Certification\DATA.INC"

#define     DATA_PATTERN_AA     0AAH                ;march-x mask or pattern
#define     DATA_PATTERN_55     055H

;===========================================================================
;=16.4ms    Interrupt and Clock Check 使用内部32K晶振
;时钟检测模块，正确errflag_INT_CLOCK=0，错误errflag_INT_CLOCK=1
;---------------------------------------------------------------------------
_ISR_TBC1       PROC
;---------------------------------------------------------------------------
ISR_TimeBase1:  CLR     TB1F                        ;Clr TimeBase1 INT  Flag
                ;---------------------
                MOV     ACC_backup,A                ;@16.4ms
                ;---------------------
                MOV     A,STATUS
                MOV     Status_backup,A
                ;---------------------
                MOV     A,IAR0
                MOV     IAR0_backup,A
                MOV     A,IAR1
                MOV     IAR1_backup,A
                MOV     A,IAR2
                MOV     IAR2_backup,A
                ;---------------------
                MOV     A,MP0
                MOV     MP0_backup,A

                MOV     A,MP1L
                MOV     MP1L_backup,A
                MOV     A,MP1H
                MOV     MP1H_backup,A

                MOV     A,MP2L
                MOV     MP2L_backup,A
                MOV     A,MP2H
                MOV     MP2H_backup,A
                ;---------------------
                MOV     A,TBLP
                MOV     TBLP_BACKUP,A
                MOV     A,TBHP
                MOV     TBHP_BACKUP,A
                ;===========================================================
                Lsnz    chkFlag7_XOR                ;
                jmp     switch_OSC_INC
                jmp     switch_chk_Ram
                ;-----------------------------------------------------------
switch_OSC_INC: nop                                 ;chkFlag7_XOR = 0
                ;-----------------------------------
                ;计算待校验的起始地址,覆盖算法.
                ;-----------------------------------
                call    _INC_RAM_INDEX
                lset    chkFlag7_XOR                ;chkFlag7_XOR = 1
                CLR     Int1msCounter
                jmp     end_sw_check
                ;-----------------------------------------------------------
switch_chk_Ram: nop                                 ;chkFlag7_XOR = 1
                call    check_int_clock             ;时钟校验,耗时=5us
                lclr    chkFlag7_XOR                ;chkFlag7_XOR=1 ; then clr it
                nop
                LMOV    A, _INDEX_SWCHK             ;#define at 0x5F2
                sub     a, (9*5+7+1)
                snz     c                           ;>=53, 检测SFR; 累加ROM
                jmp     SW_Check_Ram
                jmp     SW_Check_ROM_SFR            ;>=53, C=1
;===========================================================================
SW_Check_Ram:
                ;-----------------------------------------------------------
if_bank_is_5:   lmov    A, U8_STARTADDR[1]          ;which bank is ?
                xor     a, 5
                snz     z
                jmp     check_normal_section
                jmp     RamBank_5_Over_0xDA
                ;-----------------------------------
                ;safeRam in Bank5, 0xE0-0xFF
                ;-----------------------------------
RamBank_5_Over_0xDA:    NOP                         ;if_section_OV_0xDA
                lmov    A, U8_STARTADDR[0]
                SUB     a, 0DAH
                snz     c                           ;A >= 数字, then C=1
                jmp     check_normal_section        ;SNZ, if x=1, then goto
                ;-----------------------------------;SZ,  if x=0, then goto
                Nop
                ;-----------------------------------------------------------
                lmov    A, U8_STARTADDR[0]
                xor     a, 0E9H
                snz     z
                jmp     if_section_is_0xF0
                ;-----------------------------------
                mov     a, 0E0H
                lmov    U8_STARTADDR[0],a
                lset    chkFlag6_5E0
                jmp     check_SafeRam_0x5E0         ;check safeRam
                ;-----------------------------------------------------------
if_section_is_0xF0:
                lmov    A, U8_STARTADDR[0]          ;Bank5==0xF0
                xor     a, 0F0H
                sz      z
                jmp     Bank5_0xF0_SFR              ;0x5F0 check as SFR
                ;-----------------------------------------------------------
                lmov    A, U8_STARTADDR[0]          ;Bank5==0xDA
                xor     a, 0DAH
                snz      z
                jmp     Bank5_0xF0_SFR
                ;-----------------------------------
                mov     a, 0D0H
                lmov    U8_STARTADDR[0],a
                jmp     check_normal_section
                ;-----------------------------------------------------------
                ;IndexRamPart/section   0~8 80-8F-9E-AD-BC-CB-DA--E9--F0(F8)
                ;IndexRamBank           0~4  0  1  2  3  4  5 [6] (7)  (8)
;---------------------------------------------------------------------------
check_normal_section:
                nop
                lclr    chkFlag6_5E0
                call    RamCopy2SafeSpace           ;
                nop
check_SafeRam_0x5E0:
                ;-----------------------------------
                ;check Ram by March-X in 6 steps
                ;-----------------------------------
                ;/* 1) fill all 0x55 */             ;[55--->>>-----]
                call    fillCurrentBlock
                nop
                ;/* 2) Starting at lowest address and incrementing up
                ;check read 0x55 then write 0xAA */ ;[55--->>>---AA]
                mov     A,055H
                lmov    Read_Pattern,a
                mov     a,0aah
                lmov    WritePattern,a
                call    March_X_WOM_increment
                nop
                ;/* 3) Starting at lowest address and incrementing up
                ;check read 0x55 then write 0xAA */ ;[AA--->>>---55]
                mov     A,0AAH
                lmov    Read_Pattern,a
                mov     a,055h
                lmov    WritePattern,a
                call    March_X_WOM_increment
                nop
                ;/* 4) Starting at highest address and decrementing down
                ;check read 0x55 then write 0xAA */ ;[AA---<<<---55]
                mov     A,055H
                lmov    Read_Pattern,a
                mov     a,0AAh
                lmov    WritePattern,a
                call    March_X_WOM_decrement
                nop
                ;/* 5) Starting at highest address and decrementing down
                ;check read 0x55 then write 0xAA */ ;[55---<<<---AA]
                mov     A,0AAH
                lmov    Read_Pattern,a
                mov     a,055h
                lmov    WritePattern,a
                call    March_X_WOM_decrement
                nop
                ;/* 6) Starting at highest address and decrementing down
                ;check read 0x55 then write 0xAA */ ;[88---<<<---55]
                mov     A,055H
                lmov    Read_Pattern,a
                mov     a,0BBh
                lmov    WritePattern,a
                call    March_X_WOM_decrement
                nop
                ;-----------------------------------
                ;check 0x5E0 不需恢复数据动作
                ;-----------------------------------
                nop
                lsnz    chkFlag6_5E0
                call    ReStoreCurrBlock
                nop
                jmp     end_sw_check
;---------------------------------------------------------------------------
SW_Check_ROM_SFR:
                ;-----------------------------------
                ;VarDef at 0x5F2; RAM校验45+7=52
                ;-----------------------------------
                LMOV    A, _INDEX_SWCHK
                XOR     A, 53
                SNZ     Z
                JMP     SW_Check_ROM                ;不等于53, 大于52, >>>
                ;-----------------------------------
                ;LSET    chkFlag1_SFR
                call    check_status_reg            ;check status registor
                CALL    SFR_CHECK_MAIN              ;CHECK SFR registor
                JMP     end_chk_rom_sfr
                ;-----------------------------------
SW_Check_ROM:   NOP
                call    _CODE_CHECK_SUM             ;每次累加32个字节
                NOP
                ;---------------------
end_chk_rom_sfr:NOP
                jmp     end_sw_check
;---------------------------------------------------------------------------
Bank5_0xF0_SFR: nop
                call    check_0x5F0_0x5FF
                nop
                jmp     end_sw_check
;===========================================================================
end_sw_check:
;---------------------------------------------------------------------------
exit_isr_TBC1:
                ;-----------------------------------------------------------
                MOV     A, 0FFH                     ;破坏RAM_BanK0, 0xFF
                MOV     MP0,A
                MOV     MP1L,A
                MOV     MP2L,A
                MOV     A, 000H
                MOV     MP1H,A
                MOV     MP2H,A
                ;---------------------
                MOV     A,IAR0_backup               ;间接访问
                MOV     IAR0,A
                MOV     A,IAR1_backup
                MOV     IAR1,A
                MOV     A,IAR2_backup
                MOV     IAR2,A
                ;-----------------------------------------------------------
                MOV     A,MP0_backup                ;间接指针
                MOV     MP0,A
                MOV     A,MP1L_backup
                MOV     MP1L,A
                MOV     A,MP1H_backup
                MOV     MP1H,A
                MOV     A,MP2L_backup
                MOV     MP2L,A
                MOV     A,MP2H_backup
                MOV     MP2H,A
                ;---------------------
                MOV     A,TBLP_BACKUP               ;查表指针
                MOV     TBLP,A
                MOV     A,TBHP_BACKUP
                MOV     TBHP,A
                ;---------------------
                MOV     A,Status_backup             ;restore Status
                MOV     STATUS,A
                ;---------------------
                MOV     A,ACC_backup                ;restore A
                ;---------------------
                RETI                                ;ISR_TBC1
;---------------------------------------------------------------------------
_ISR_TBC1       ENDP
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;
;
;***************************************************************************
;时钟和中断校验
;---------------------------------------------------------------------------
chk_int_clock_  PROC
;---------------------------------------------------------------------------
check_int_clock:                                    ;(16.4+0.5ms)+(16.4+0.5ms)
                ;SET     Interrupt_flag
                ;---------------------
                MOV     A,Int1msCounter
                SUB     A,MaxSysClockCnt            ;MaxSysClockCnt <= 24-1
                SNZ     C
                JMP     TIMER_LOW_CHECK
                JMP     TIMER_NG                    ;>=0, C = 1
                ;-----------------------------------------------------------
TIMER_LOW_CHECK:MOV     A,Int1msCounter
                SUB     A,MinSysClockCnt            ;MinSysClockCnt >= 11
                SNZ     C
                JMP     TIMER_NG
                JMP     TIMER_PASS                  ;>=0, C = 1
                ;------------------------------------
                ;时钟检测错误
                ;---------------------
TIMER_NG:       LSET    errFlag2_OSC
                JMP     EXT_ISR_TBC1                ;SysClock Error
                ;------------------------------------
                ;时钟检测OK
                ;---------------------
TIMER_PASS:     LCLR    errFlag2_OSC
                JMP     EXT_ISR_TBC1                ;SysClock Normal
                ;------------------------------------
EXT_ISR_TBC1:   CLR     Int1msCounter
                ;-----------------------------------------------------------
                Ret
chk_int_clock_  ENDP
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;
;
;***************************************************************************
;备份当前数据块
;---------------------------------------------------
;16个Ram
RamCopy2SafeSpace:

                Lmov    A, U8_STARTADDR[0]
                MOV     MP1L,A
                Lmov    A, U8_STARTADDR[1]
                MOV     MP1H,A

                mov     A, LOW  OFFSET pSafeRam     ;pSafeRam=0x5E0
                MOV     MP2L,A
                mov     A, HIGH OFFSET pSafeRam     ;pSafeRam=0x5E0
                MOV     MP2H,A
CopyNextRamCell:
                mov     a,iar1
                mov     iar2,a

                inc     MP1L
                inc     MP2L

                mov     A, LOW  OFFSET pSafeRam     ;pSafeRam=0x5E0
                ADD     A, 16
                XOR     A,MP2L
                SNZ     Z
                JMP     CopyNextRamCell
                nop
                ;-----------------------------------
EndofRamCopy:   nop
                ret
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;
;
;***************************************************************************
;恢复当前校验数据块
;---------------------------------------------------
ReStoreCurrBlock:
                Lmov    A, U8_STARTADDR[0]          ;current check block
                MOV     MP1L,A
                Lmov    A, U8_STARTADDR[1]
                MOV     MP1H,A

                mov     A, LOW  OFFSET pSafeRam     ;pSafeRam=0x5E0
                MOV     MP2L,A
                mov     A, HIGH OFFSET pSafeRam     ;pSafeRam=0x5E0
                MOV     MP2H,A
RestorNextRamCell:
                mov     a,iar2
                mov     iar1,a

                inc     MP1L
                inc     MP2L

                mov     A, LOW  OFFSET pSafeRam     ;pSafeRam=0x5E0
                ADD     A, 16
                XOR     A,MP2L
                SNZ     Z
                JMP     RestorNextRamCell
                nop
                ;-----------------------------------
EndRamRestore:  nop
                ret

;___________________________________________________________________________
;$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
;```````````````````````````````````````````````````````````````````````````

fillCurrentBlock:

                Lmov    A, U8_STARTADDR[0]          ;current check block
                MOV     MP1L,A
                Lmov    A, U8_STARTADDR[1]
                MOV     MP1H,A

                mov     a,0
                mov     MP2L,A

fillNextRamCell:
                mov     a,055H                      ;fill all by 0x55
                mov     iar1,a

                inc     MP1L
                inc     MP2L

                mov     a,MP2L
                XOR     A,16
                SNZ     Z
                JMP     fillNextRamCell
                nop
                ;-----------------------------------
End_fillRam:    nop
                ret
;___________________________________________________________________________
;$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
;```````````````````````````````````````````````````````````````````````````

March_X_WOM_increment:

                Lmov    A, U8_STARTADDR[0]          ;current check block
                MOV     MP1L,A
                Lmov    A, U8_STARTADDR[1]
                MOV     MP1H,A                      ;Current Ram-Bank-[x]

                mov     a,0
                mov     MP2L,A

check_inc_RamCell:
                mov     a,iar1                      ;check Read_Pattern
                Lxor     a,Read_Pattern
                snz     z
                jmp     check_inc_error
                ;-----------------------------------
                nop
                lmov    a, WritePattern             ;fill WritePattern
                mov     iar1, a
                nop
                inc     MP1L
                inc     MP2L

                mov     a,MP2L
                XOR     A,16
                SNZ     Z
                JMP     check_inc_RamCell
                ;-----------------------------------
check_inc_good:
                Lclr    errFlag0_RAM
                nop
                jmp     End_inc_RamCell
                ;-----------------------------------
check_inc_error:
                Lset    errFlag0_RAM
                nop
                ;-----------------------------------
End_inc_RamCell:
                nop
                ret
;___________________________________________________________________________
;$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
;```````````````````````````````````````````````````````````````````````````
March_X_WOM_decrement:
                Lmov    A, U8_STARTADDR[0]          ;current check block
                add     a, 15
                MOV     MP1L,A
                Lmov    A, U8_STARTADDR[1]
                MOV     MP1H,A                      ;Current Ram-Bank-[x]

                mov     a,16
                mov     MP2L,A

check_dec_RamCell:
                mov     a,iar1                      ;check Read_Pattern
                Lxor     a,Read_Pattern
                snz     z
                jmp     check_dec_error
                ;-----------------------------------
                nop
                lmov    a, WritePattern             ;fill WritePattern
                mov     iar1, a
                nop
                dec     MP1L
                dec     MP2L

                mov     a,MP2L
                XOR     A,0
                SNZ     Z
                JMP     check_dec_RamCell
                ;-----------------------------------
check_dec_good:
                Lclr    errFlag0_RAM
                nop
                jmp     End_dec_RamCell
                ;-----------------------------------
check_dec_error:
                Lset    errFlag0_RAM
                nop
                ;-----------------------------------------------------------
End_dec_RamCell:
                nop
                ret
;___________________________________________________________________________
;$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$$
;```````````````````````````````````````````````````````````````````````````
check_0x5F0_0x5FF:
                Lclr    errFlag1_SFR                ;check bank5 0xF0--0xFF
                ;-----------------------------------------------------------
                nop
                call    RamCopy2SafeSpace           ;备份区块
                ;-----------------------------------

                Lmov    A, U8_STARTADDR[0]          ;current check block
                MOV     MP1L,A
                Lmov    A, U8_STARTADDR[1]
                MOV     MP1H,A                      ;Current Ram-Bank-[x]

                mov     a,0
                mov     MP2L,A

check_5F0_RamCell:
                mov     a,055H
                mov     IAR1,a
                MOV     A, IAR1
                XOR     a,055H
                snz     z
                jmp     check_5F0_error
                ;-----------------------------------
                mov     a,0AAH
                mov     IAR1,a
                MOV     A, IAR1
                XOR     a,0AAH
                snz     z
                jmp     check_5F0_error
                ;-----------------------------------
                inc     MP1L
                inc     MP2L

                mov     a,MP2L
                XOR     A,16
                SNZ     Z
                JMP     check_5F0_RamCell
                ;-----------------------------------
check_5F0_good: NOP
                Lclr    errFlag0_RAM
                nop
                jmp     End_5F0_RamCell
                ;===================================
check_5F0_error:
                Lset    errFlag0_RAM
                nop
;---------------------------------------------------------------------------
End_5F0_RamCell:
                nop
                mov     a, 0F0H                     ;重建,遭到破坏的数据指针
                Lmov    U8_STARTADDR[0],a
                mov     a, 005H
                Lmov    U8_STARTADDR[1],a
                call    ReStoreCurrBlock            ;恢复区块
                ;-----------------------------------
                nop
                Ret


;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
IFDEF           _Board_ITS664C
Reversal_IO:    nop                                 ;Toggle_trigger_Pluse:
                SZ      TestIO
                jmp     Clr_Test_IO
                set     TestIO
                jmp     CPL_Test_IO
Clr_Test_IO:    clr     TestIO
CPL_Test_IO:    nop
                Ret
ENDIF
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


;*******************************
;|﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋
;| Here is the end of this file!
;|______________________________
;|==============================
;/*/
