;***********************************************************************
;-MCU RAM check
;RAM检测模块，每1ms检测一个RAM
;-----------------------------------------------------------------------
macrchx_ram_chk:
                SZ      errflag_RAM_DONE            ;errflag_RAM_DONE=1?
                JMP     end_ram_check
                ;-------------------------------------------------------
                ;保存现场IAR1,MP1H,MP1L
                ;-------------------------------------------------------
                MOV     A,IAR1
                MOV     IAR1_backup,A
                MOV     A,MP1H
                MOV     MP1H_backup,A
                MOV     A,MP1L
                MOV     MP1L_backup,A
                nop
                ;-------------------------------------------------------
                SNZ     errflag_RAM_ING             ;errflag_RAM_ING=1
                jmp     RAM_Check_main              ;秨﹍浪琩眖繷秨﹍
                JMP     RAM_PROTECT
                ;-------------------------------------------------------
RAM_Check_main: clr     errflag_RAM
                MOV     A,80H                       ;开始地址=0x80
                MOV     MP1L,A
                MOV     RAM_MP1L_backup,A
                CLR     mp1h
                CLR     RAM_MP1H_backup
                set     errflag_RAM_ING
                ;-------------------------------------------------------
RAM_PROTECT:    MOV     A,RAM_MP1H_backup           ;近暗Ч MP1H,MP1L
                MOV     MP1H,A
                MOV     A,RAM_MP1L_backup
                MOV     MP1L,A
                ;-------------------------------------------------------
CHECK_RAM1_LOOP:MOV     A,IAR1
                LMOV    RAM_PROTECT_DATA1,A
                CLR     IAR1                        ;WRITE 00H
                SZ      IAR1                        ;CHECK 00H
                SET     errflag_RAM  
                ;-----------------------------------               
                ;CLR IAR1 if IAR1!=0, then IAR1>=1
                ;-------------------------------------------------------
                SET     IAR1
                MOV     A,IAR1                      ;CHECK 0FFH
                XOR     A,0FFH
                SNZ     Z
                SET     errflag_RAM
                ;---------------------
                ;还原 RAM
                ;---------------------
                LMOV    A,RAM_PROTECT_DATA1
                MOV     IAR1,A
                ;---------------------
                ;准备检查下一个RAM
                ;---------------------
                MOV     A,MP1L
                XOR     A,0FFH
                SZ      Z
                JMP     NEXT_BANK_CHECK             ;同一BANK检测是否结束
                ;-----------------------------------
                INC     MP1L
                MOV     A,MP1L
                MOV     RAM_MP1L_backup,A
                MOV     A,MP1H
                MOV     RAM_MP1H_backup,A
                JMP     RAM_CHECK_OUT
                ;-------------------------------------------------------
NEXT_BANK_CHECK:MOV     A,MP1H
                XOR     A,5                         ;检测是否BANK5
                SZ      Z
                JMP     RAM_BANK5_END
                MOV     A,80H
                MOV     MP1L,A
                INC     MP1H
                MOV     A,MP1H
                XOR     A,5                         ;检测是否BANK5
                SZ      Z
                JMP     RAM_BANK5_START             ;如果是,MP1从81H开始
                MOV     A,MP1H
                MOV     RAM_MP1H_backup,A
                MOV     A,MP1L
                MOV     RAM_MP1L_backup,A
                JMP     RAM_CHECK_OUT
                ;-------------------------------------------------------
RAM_BANK5_START:MOV     A,5
                MOV     RAM_MP1H_backup,A
                MOV     A,81H                       ;从第二个RAM开始检测
                MOV     RAM_MP1L_backup,A
                JMP     RAM_CHECK_OUT
                ;-------------------------------------------------------
RAM_BANK5_END:  SET     errflag_RAM_DONE            
                ;-------------------------------------------------------
                ;还原现场
                ;-------------------------------------------------------
RAM_CHECK_OUT:  MOV     A,MP1H_backup
                MOV     MP1H,A
                MOV     A,MP1L_backup
                MOV     MP1L,A
                MOV     A,IAR1_backup               ;还原现场
                MOV     IAR1,A
                ;-------------------------------------------------------
end_ram_check:  nop
                ret
;=======================================================================
;RAM CHECK
;OK:errflag_RAM=0, NG:errflag_RAM=1
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;UL RAM CHECK END;;;;;;;;;;;;;;;;;;;;;
;//{}
;//*/
