;***********************************************************************************
;|﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
;| ROM CHECK:   0000H~1FFFH
;| OK: errflag_ROM=0, NG: errflag_ROM=1
;| ROM检测模块, 上电检测, 第一次上电会把ROM校验数据储存在内部EEPROM内
;|__________________________________________________________________________________
;===================================================================================
ROM_CHECK_MAIN: LCLR    errFlag3_ROM
                ;---------------------
                MOV     A,EEPROM_ADDR_3
                MOV     EEPROM_ADDR,A
                CALL    EEPROM_READ
                ;---------------------
                MOV     A,EER_DATA
                XOR     A,0FFH                      ;空白空间=0xFF
                SZ      Z
                JMP     CRC_WRITE_EEPROM            ;首次上电, 写入RomCheckSum
                MOV     A,EER_DATA
                XOR     A,55H
                SZ      Z
                JMP     CRC_CMP                     ;已经写入CodeCheckSum,执行校验
                LSET    errFlag3_ROM                ;EEPROM错误,或写入了异常数据
                RET

;===================================================================================
;CRC_CMP
;-----------------------------------------------------------------------------------
CRC_CMP:        MOV     A,EEPROM_ADDR_1             ;compare High Byte of checksum
                MOV     EEPROM_ADDR,A
                CALL    EEPROM_READ
                MOV     A,ROM_CUSUM_H
                XOR     A,EER_DATA
                SZ      Z                           ;Z=1,EER_DATA=Test_result_H
                JMP     CRC_CMP_LOW_BYTE
                LSET    errFlag3_ROM
                RET


;===================================================================================
;CRC_CMP_LOW_BYTE
;-----------------------------------------------------------------------------------
CRC_CMP_LOW_BYTE:
                MOV     A,EEPROM_ADDR_2
                MOV     EEPROM_ADDR,A
                CALL    EEPROM_READ
                MOV     A,ROM_CUSUM_L
                XOR     A,EER_DATA
                SZ      Z                           ;Z=1,EER_DATA=ROM_CUSUM_L
                RET
                LSET    errFlag3_ROM
                RET

;===================================================================================
;CRC_WRITE_EEPROM
;-----------------------------------------------------------------------------------
CRC_WRITE_EEPROM:
                MOV     A,EEPROM_ADDR_1             ;01H  ==>ROM_CUSUM_H
                MOV     EEPROM_ADDR,A
                MOV     A,ROM_CUSUM_H
                MOV     EEW_DATA,A
                CALL    EEPROM_WRITE
                ;-----------------------------------
                MOV     A,EEPROM_ADDR_2             ;02H  ==>ROM_CUSUM_L
                MOV     EEPROM_ADDR,A
                MOV     A,ROM_CUSUM_L
                MOV     EEW_DATA,A
                CALL    EEPROM_WRITE
                ;-----------------------------------
                MOV     A,EEPROM_ADDR_3             ;03H  ==>55H
                MOV     EEPROM_ADDR,A
                MOV     A,55H
                MOV     EEW_DATA,A
                CALL    EEPROM_WRITE

;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
if      0
                ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                MOV     A,EEPROM_ADDR_1
                MOV     EEPROM_ADDR,A
                CALL    EEPROM_READ
                NOP
                ;---------------------
                MOV     A,EEPROM_ADDR_2
                MOV     EEPROM_ADDR,A
                CALL    EEPROM_READ
                NOP
                ;---------------------
                MOV     A,EEPROM_ADDR_3
                MOV     EEPROM_ADDR,A
                CALL    EEPROM_READ
                nop
endif           ;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
                RET


;===================================================================================
;上电一次性ROM累加和
;-----------------------------------------------------------------------------------
ReWrite_EE03_0xFF:
                MOV     A,EEPROM_ADDR_3             ;03H  ==> 0xFF
                MOV     EEPROM_ADDR,A
                MOV     A,0FFH
                MOV     EEW_DATA,A
                CALL    EEPROM_WRITE
                ;---------------------
                nop
                nop
                nop
                nop
                ;---------------------
                MOV     A,EEPROM_ADDR_3
                MOV     EEPROM_ADDR,A
                CALL    EEPROM_READ
                nop
                ;---------------------
                Ret

;===================================================================================
;上电一次性ROM累加和
;-----------------------------------------------------------------------------------
Rom_Check_Sum:  CLR     ROM_CUSUM_L                 ;上电一次性ROM累加和
                CLR     ROM_CUSUM_H

                MOV     A,ROM_START_ADDR_HIGH
                ;CLR    TBHP
                MOV     TBHP,A
CRC_check_START:
                ;MOV    TBHP,A
                MOV     A,ROM_START_ADDR
                MOV     TBLP,A
CRC_check_LOOP:
                ;MOV    TBLP,A
                TABRD   ROM_SUM_U16_L               ;u16_L
                MOV     A,TBLH
                MOV     ROM_SUM_U16_H,A
                ;---------------------
                MOV     A,ROM_SUM_U16_L
                ADDM    A,ROM_CUSUM_L               ;cumulation to ROM_CUSUM_L
                MOV     A,ROM_SUM_U16_H
                ADCM    A,ROM_CUSUM_H               ;cumulation to ROM_CUSUM_H
                ;---------------------
CRC_CHECK_LOW_ADDR:
                MOV     A,TBLP
                XOR     A,ROM_END_ADDR
                SZ      Z
                JMP     CRC_CHECK_HIGH_ADDR         ;if xor=0,则 Z=1; check HighAddr
                INC     TBLP
                JMP     CRC_check_LOOP
CRC_CHECK_HIGH_ADDR:
                MOV     A,TBHP
                XOR     A,ROM_END_ADDR_HIGH
                SZ      Z
                JMP     EXT_ROM_CHECK               ;Z=1,ROM空间累加完成
                INC     TBHP                        ;后INC,最好一个字节,依然包含在内
                JMP     CRC_check_START
                ;-----------------------------------
EXT_ROM_CHECK:  nop
                RET
;=======================================================================
;写EEPROM
;-----------------------------------------------------------------------
EEPROM_WRITE:
                CLR     emi_backup
                SZ      EMI
                ;-----------------------------------
                SET     emi_backup
                CLR     EMI
                ;-----------------------------------
                MOV     A,EEPROM_ADDR               ;43H
                MOV     EEA,A
                MOV     A,EEW_DATA
                MOV     EED,A
                ;---------------------
                nop
                ;---------------------
                MOV     A,40H
                MOV     MP1L,A
                MOV     A,1
                MOV     MP1H,A
                ;---------------------
                SET     IAR1.3                      ;EEC in Bank1,0x140
                SET     IAR1.2                      ;这两个指令,必须相邻
                ;LSET   WREN
                ;LSET   WR
EEPROM_WRITE_waiting:
                SZ      IAR1.2
                JMP     EEPROM_WRITE_waiting        ;waiting for writing
                ;-----------------------------------
                nop
                ;---------------------
                SZ      emi_backup                  ;恢复中断状态
                SET     EMI                         ;EEPROM_WRITE
                RET

;=======================================================================
;读EEPROM
;-----------------------------------------------------------------------
EEPROM_READ:    ;clear data cache for new read
                CLR     EED
                CLR     emi_backup
                SZ      EMI
                ;-----------------------------------
                SET     emi_backup
                CLR     EMI
                ;-----------------------------------
                MOV     A,EEPROM_ADDR
                MOV     EEA,A
                ;---------------------
                nop
                ;---------------------
                MOV     A,40H
                MOV     MP1L,A
                MOV     A,01H
                MOV     MP1H,A
                ;---------------------
                SET     IAR1.1                      ;EEC in Bank1, 0x140
                SET     IAR1.0                      ;这两个指令,必须相邻
EEPROM_READ_waiting:
                SZ      IAR1.0
                JMP     EEPROM_READ_waiting         ;waiting for Reading
                ;-----------------------------------
                MOV     A,EED
                MOV     EER_DATA,A
                ;---------------------
                nop
                ;---------------------
                SZ      emi_backup
                SET     EMI                         ;EEPROM_READ
                RET
;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
;//{}
;//*/
