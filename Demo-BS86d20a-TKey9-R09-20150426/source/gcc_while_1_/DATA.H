/***********************************************************************
*|﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
*|  main函数所在文件,定义全局符号: "VarDef_Globals"
*|______________________________________________________________________
*/
#ifdef  VarDef_Globals
#define VarDef
#else
#define VarDef      extern      //其他文件引用,变量名前,自动增加"extern"
#endif

#ifndef _Data_H_
#define _Data_H_

//======================================================================
//  #include
//----------------------------------------------------------------------
#include "misraTypedef.h"
#include "..\gcc_while_1_\typedef.H"


/***********************************************************************
﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
                          ________________________
                        _|                        |_
                    VDD|_.1                     16._|VSS
                        _|                        |_
                    P01|_.2                     15._|P21
                        _|                        |_
                    P02|_.3                     14._|P20
                        _|                        |_
                    P03|_.4                     13._|P17
                        _|                        |_
                    P04|_.5                     12._|P16
                        _|                        |_
                    P05|_.6                     11._|P15
                        _|                        |_
                    P06|_.7                     10._|P14
                        _|                        |_
                    P07|_.8                      9._|P13
                         |________________________|
________________________________________________________________________
************************************************************************
//*/


//======================================================================
//  #defines
//----------------------------------------------------------------------
#define     FanSpeed_10_100     2
#define     FanSpeed_30_100     4
#define     FanSpeed_99_100     5

#define     P_FAN_AB            _pd0                //风扇AB炉头
#define     P_FAN_CD            _pd3                //风扇CD炉头

#define     P_REL               _pb3

#define     TestIO_0            _pa0                //仿真IO,电磁炉空着
#define     TestIO_2            _pa2                //仿真IO,电磁炉空着

#define     LED_Linkage         0xFE

//======================================================================
//  typedef
//----------------------------------------------------------------------
typedef struct
{
    unsigned char b0 : 1;
    unsigned char b1 : 1;
    unsigned char b2 : 1;
    unsigned char b3 : 1;
    unsigned char b4 : 1;
    unsigned char b5 : 1;
    unsigned char b6 : 1;
    unsigned char b7 : 1;
}   BIT_BAND_T;

//======================================================================
//  Bank0
//----------------------------------------------------------------------
static volatile uint8_t     PanA_PowerLevel __attribute__ ((at(0x0EC)));
static volatile uint8_t     PanB_PowerLevel __attribute__ ((at(0x0ED)));
static volatile uint8_t     PanC_PowerLevel __attribute__ ((at(0x0EE)));
static volatile uint8_t     PanD_PowerLevel __attribute__ ((at(0x0EF)));



static volatile BIT_BYTE_S  CRC16chkStatus  __attribute__ ((at(0x0FD)));

#define     CRC16_Check_OK  CRC16chkStatus.b0


static volatile uint8_t     u8disptemp1     __attribute__   ((at(0x1C3)));
static volatile uint8_t     u8disptemp2     __attribute__   ((at(0x1C4)));
static volatile uint8_t     u8disptemp3     __attribute__   ((at(0x1C5)));
static volatile uint8_t     u8disptemp4     __attribute__   ((at(0x1C6)));
static volatile uint8_t     u8disptemp5     __attribute__   ((at(0x1C7)));
static volatile uint8_t     u8disptemp6     __attribute__   ((at(0x1C8)));


/***********************************************************************
static volatile uint8_t     u8disptemp[6]   __attribute__   ((at(0x1C3)));
static volatile uint8_t     u8disptemp[6]   __attribute__   ((at(0x1C3)));
static volatile uint8_t     u8disptemp[6]   __attribute__   ((at(0x1C3)));
static volatile uint8_t     u8disptemp[6]   __attribute__   ((at(0x1C3)));
//*/


//======================================================================
//  Bank3
//----------------------------------------------------------------------
static volatile uint8_t     Bank3_cell_3E0  __attribute__ ((at(0x3E0)));
static volatile uint8_t     A_10_20_Minute  __attribute__ ((at(0x3E1)));
static volatile uint8_t     B_10_20_Minute  __attribute__ ((at(0x3E2)));
static volatile uint8_t     C_10_20_Minute  __attribute__ ((at(0x3E3)));
static volatile uint8_t     D_10_20_Minute  __attribute__ ((at(0x3E4)));

//----------------------------------------------------------------------
static volatile BIT_BYTE_S  u8Flag_10_20    __attribute__ ((at(0x3E5)));
//--------------------------------------------------
#define     A_10min_Flag    u8Flag_10_20.b0
#define     B_10min_Flag    u8Flag_10_20.b1
#define     C_10min_Flag    u8Flag_10_20.b2
#define     D_10min_Flag    u8Flag_10_20.b3
//--------------------------------------------------
#define     A_20min_Flag    u8Flag_10_20.b4
#define     B_20min_Flag    u8Flag_10_20.b5
#define     C_20min_Flag    u8Flag_10_20.b6
#define     D_20min_Flag    u8Flag_10_20.b7


//======================================================================
//  Bank4
//----------------------------------------------------------------------
static volatile BIT_BYTE_S  A_Guo_Flag      __attribute__ ((at(0x480)));
static volatile BIT_BYTE_S  B_Guo_Flag      __attribute__ ((at(0x48A)));
static volatile BIT_BYTE_S  C_Guo_Flag      __attribute__ ((at(0x494)));
static volatile BIT_BYTE_S  D_Guo_Flag      __attribute__ ((at(0x49E)));
//--------------------------------------------------
#define     AFanSpeed1    A_Guo_Flag.b2
#define     AFanSpeed2    A_Guo_Flag.b4
#define     AFanSpeed3    A_Guo_Flag.b5
#define     AFanSpeedX    A_Guo_Flag.b3
//--------------------------------------------------
#define     BFanSpeed1    B_Guo_Flag.b2
#define     BFanSpeed2    B_Guo_Flag.b4
#define     BFanSpeed3    B_Guo_Flag.b5
#define     BFanSpeedX    B_Guo_Flag.b3
//--------------------------------------------------
#define     CFanSpeed1    C_Guo_Flag.b2
#define     CFanSpeed2    C_Guo_Flag.b4
#define     CFanSpeed3    C_Guo_Flag.b5
#define     CFanSpeedX    C_Guo_Flag.b3
//--------------------------------------------------
#define     DFanSpeed1    D_Guo_Flag.b2
#define     DFanSpeed2    D_Guo_Flag.b4
#define     DFanSpeed3    D_Guo_Flag.b5
#define     DFanSpeedX    D_Guo_Flag.b3
//--------------------------------------------------




//======================================================================
//  Bank5
//----------------------------------------------------------------------
static volatile uint8_t     TXD_BUFFER[9]   __attribute__ ((at(0x580)));
//                          Bank5_X_0x581   __attribute__ ((at(0x581)));
//                          Bank5_X_0x582   __attribute__ ((at(0x582)));
//                          Bank5_X_0x583   __attribute__ ((at(0x583)));
//                          Bank5_X_0x584   __attribute__ ((at(0x584)));
//                          Bank5_X_0x585   __attribute__ ((at(0x585)));
//                          Bank5_X_0x586   __attribute__ ((at(0x586)));
//                          Bank5_X_0x587   __attribute__ ((at(0x587)));
//                          Bank5_X_0x588   __attribute__ ((at(0x588)));

static volatile uint8_t     RXD_BUFFER[16]  __attribute__ ((at(0x590)));


/***********************************************************************
*|﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
*|  5E0 安全区Ram, 进行破坏性数据校验, 无需备份和恢复
*|______________________________________________________________________
*/
static volatile uint8_t     pSafeRam[16]    __attribute__ ((at(0x5E0)));



/***********************************************************************
*|﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
*|  使用绝对地址定义, 来达到, C 和 ASM 变量的"共用,共享".
*|______________________________________________________________________
*/
static volatile uint8_t     IndexSWcheck    __attribute__ ((at(0x5F0)));
static volatile uint8_t     Read_Pattern    __attribute__ ((at(0x5F1)));
static volatile uint8_t     WritePattern    __attribute__ ((at(0x5F2)));
static volatile uint8_t     Bank5_0_X_F3    __attribute__ ((at(0x5F3)));
static volatile uint8_t     Bank5_0_X_F4    __attribute__ ((at(0x5F4)));
//----------------------------------------------------------------------
static volatile uint8_t     ovenfocus       __attribute__ ((at(0x5F5)));
static volatile uint8_t     Bank5_0_X_F6    __attribute__ ((at(0x5F6)));
static volatile uint8_t     Bank5_0_X_F7    __attribute__ ((at(0x5F7)));
//----------------------------------------------------------------------
static volatile uint8_t     RXD_CRC16_H     __attribute__ ((at(0x5F8)));
static volatile uint8_t     RXD_CRC16_L     __attribute__ ((at(0x5F9)));
//======================================================================
static volatile BIT_BYTE_S  u8Flag_ALLOT    __attribute__ ((at(0x5FA)));
#define     chkFlag0_RAM    u8Flag_ALLOT.b0
#define     chkFlag1_RAM    u8Flag_ALLOT.b1
#define     chkFlag2_RAM    u8Flag_ALLOT.b2
#define     chkFlag3_RAM    u8Flag_ALLOT.b3
#define     chkFlag4_RAM    u8Flag_ALLOT.b4
#define     chkFlag5_RAM    u8Flag_ALLOT.b5

#define     chkFlag6_5E0    u8Flag_ALLOT.b6     //5E0 安全区破坏性校验
#define     chkFlag7_XOR    u8Flag_ALLOT.b7     //Ram 检测周期减半
//                          Bank5_cell_0xFB __attribute__ ((at(0x5FB)));
//                          Bank5_cell_0xFB __attribute__ ((at(0x5FC)));

/***********************************************************************
*|﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
*|  共享变量: C 定义,变量名,要全部大写; 汇编使用, 变量名前,加下划线前缀.
*|______________________________________________________________________
*/
static volatile uint16_t    U8_STARTADDR    __attribute__ ((at(0x5FD)));
//                          High_Address    __attribute__ ((at(0x5FE)));
//----------------------------------------------------------------------
static volatile BIT_BYTE_S  u8Flag_ERROR    __attribute__ ((at(0x5FF)));

typedef union
{
    BIT_BYTE_S      u8Flag_ERROR;
    unsigned char   error;
} swTest;

#define     errFlag0_RAM    u8Flag_ERROR.b0
#define     errFlag1_SFR    u8Flag_ERROR.b1
#define     errFlag2_OSC    u8Flag_ERROR.b2     //时钟和中断校验

#define     errFlag3_ROM    u8Flag_ERROR.b3

#define     errFlag4_ram    u8Flag_ERROR.b4
#define     errFlag5_ram    u8Flag_ERROR.b5
#define     errFlag6_ram    u8Flag_ERROR.b6
#define     errFlag7_PCP    u8Flag_ERROR.b7

//;;;;;;;;;;;;;;;;;;;;;;;;;;
#endif
//;;;;;;;;;;;;;;;;;;;;;;;;;;
//{}
//*/