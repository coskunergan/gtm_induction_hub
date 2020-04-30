//______________________________________________________________________________________________
//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
//^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
//  Data define
//______________________________________________________________________________________________
//==============================================================================================
typedef unsigned char   u8;
typedef unsigned char   uint8_t;
typedef unsigned int    u16;
typedef unsigned int    uint16_t;
typedef unsigned long   u32;

//----------------------------------------------------------------------------------------------
#define     fosc        16          //振荡频率,时钟频率=16Mhz
#define     fsys        (fosc/4)
#define     t100us_Cnt  100*fsys
#define     t128us_Cnt  112*fsys

#include    "iomap.h"

//==============================================================================================
#ifdef      _BS66F360_
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
const uint8_t TabKeyName_HT[]       =   //KeyOnOff,KeyClock,KeyBoost,KeyChild,KeyAddup,KeyDown0
                                    {   //KeyPause
                                        0x000000,
                                        0x000000,       //1     Null-TK01
                                        KeySlid_AA,     //2
                                        KeySlid_A9,     //3
                                        KeySlid_A7,     //4
                                        0x000000,       //5     Null-TK05
                                        0x000000,       //6     Null-TK06
                                        KeySlid_A5,     //7
                                        KeySlid_A3,     //8
                                        KeySlid_A1,     //9
                                        KeySlid_A0,     //10
                                        KeyWarmOvenA,   //11
                                        KeyChild,       //12    童锁
                                        0x000000,       //13    Null-TK13
                                        KeyOnOff,       //14    开关
                                        //----------------------------------
                                        KeyPause,       //15    暂停
                                        KeySlid_BA,     //16
                                        KeySlid_B9,     //17
                                        KeySlid_B7,     //18
                                        KeySlid_B5,     //19
                                        KeySlid_B3,     //20
                                        //------------------
                                        0x000000,       //21    Null-TK21
                                        0x000000,       //22    Null-TK22
                                        KeySlid_B1,     //23
                                        KeySlid_B0,     //24
                                        0x000000,       //25    Null-TK25
                                        KeyWarmOvenB,   //26
                                        KeyDown0,       //27    减(-)
                                        KeyAddup,       //28    加(+)
                                        //==================================
                                        KeyClock,       //29    //复合按键
                                        KeyChild,       //30
                                        KeySetZero,     //31
                                        KeyVersion,     //32
                                        KeyMonitor,     //33
                                        KeyFactory,     //34
                                        KeyBridge_AC,   //35
                                        KeyBridge_BD,   //36
                                        //==================================
                                        KeySlid_A0,     //37    KeySlid_A1
                                        KeySlid_A2,     //38    KeySlid_A3
                                        KeySlid_A4,     //39    KeySlid_A5
                                        KeySlid_A6,     //40    KeySlid_A7
                                        KeySlid_A8,     //41    KeySlid_A9
                                        //----------------------------------
                                        KeySlid_B0,     //42    KeySlid_A1
                                        KeySlid_B2,     //43    KeySlid_A3
                                        KeySlid_B4,     //44    KeySlid_A5
                                        KeySlid_B6,     //45    KeySlid_A7
                                        KeySlid_B8,     //46    KeySlid_A9
                                        //----------------------------------
                                        0x000000,
                                    };
//----------------------------------------------------------------------------------------------
//复合按键查表地址重新定位(查表设定)
//----------------------------------
#define     setKeyClock     29
#define     setBridgeAC     35
#define     setBridgeBD     36

#define     setSlid_A2      38
#define     setSlid_A4      39
#define     setSlid_A6      40
#define     setSlid_A8      41

#define     setSlid_B2      43
#define     setSlid_B4      44
#define     setSlid_B6      45
#define     setSlid_B8      46

//==============================================================================================
const uint8_t TabKeyOvenC_DK[]      =   //KeyOnOff,KeyClock,KeyBoost,KeyChild,KeyAddup,KeyDown0
                                    {
                                        0x000000,
                                        0x000000,       //1     Null-TK01
                                        KeySlid_CA,     //2
                                        KeySlid_C9,     //3
                                        KeySlid_C7,     //4
                                        KeySlid_C5,     //5
                                        KeySlid_C3,     //6
                                        KeySlid_C1,     //7
                                        KeySlid_C0,     //8
                                        KeyWarmOvenC,   //9
                                        0x000000,       //10    Null-TK10
                                        0x000000,       //11    Null-TK11
                                        0x000000,       //12    Null-TK12
                                        //==================================
                                        KeySlid_C0,     //13    KeySlid_A1
                                        KeySlid_C2,     //14    KeySlid_A3
                                        KeySlid_C4,     //15    KeySlid_A5
                                        KeySlid_C6,     //16    KeySlid_A7
                                        KeySlid_C8,     //17    KeySlid_A9
                                        0x000000,
                                    };
//----------------------------------------------------------------------------------------------
//复合按键查表地址重新定位(查表设定)
//----------------------------------
#define     setSlid_C2      14
#define     setSlid_C4      15
#define     setSlid_C6      16
#define     setSlid_C8      17

//==============================================================================================
const uint8_t TabKeyOvenD_DK[]      =   //KeyOnOff,KeyClock,KeyBoost,KeyChild,KeyAddup,KeyDown0
                                    {
                                        0x000000,
                                        0x000000,       //1     Null-TK01
                                        KeySlid_DA,     //2
                                        KeySlid_D9,     //3
                                        KeySlid_D7,     //4
                                        KeySlid_D5,     //5
                                        KeySlid_D3,     //6
                                        KeySlid_D1,     //7
                                        KeySlid_D0,     //8
                                        KeyWarmOvenD,   //9
                                        0x000000,       //10    Null-TK10
                                        0x000000,       //11    Null-TK11
                                        0x000000,       //12    Null-TK12
                                        //==================================
                                        KeySlid_D0,     //13    KeySlid_A1
                                        KeySlid_D2,     //14    KeySlid_A3
                                        KeySlid_D4,     //15    KeySlid_A5
                                        KeySlid_D6,     //16    KeySlid_A7
                                        KeySlid_D8,     //17    KeySlid_A9
                                        0x000000,
                                    };
//----------------------------------------------------------------------------------------------
//复合按键查表地址重新定位(查表设定)
//----------------------------------
#define     setSlid_D2      14
#define     setSlid_D4      15
#define     setSlid_D6      16
#define     setSlid_D8      17
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#endif
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

//______________________________________________________________________________________________
//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
//^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
//  LED_SEG8_TAB
//==============================================================================================
const u8 LED_SEG_TAB[]  =
                            {
                                0xFA,/*0*/
                                0x50,/*1*/
                                0xB6,/*2*/
                                0x76,/*3*/
                                0x5C,/*4*/
                                0x6E,/*5*/
                                0xEE,/*6*/
                                0x52,/*7*/
                                0xFE,/*8*/
                                0x7E,/*9*/
                                0xDE,/*A*/          //10    A
                                0xEC,/*b*/          //11    b
                                0xAA,/*C*/          //12    C
                                0xF4,/*d*/
                                0xAE,/*E*/          //14    E
                                0x8E,/*F*/          //15    F
                                //----------------------------------
                                0xDC,/*H*/          //16    H
                                0xCC,/*h*/
                                0xA4,/*c*/          //18    c
                                0x70,/*J*/
                                0xA8,/*L*/          //20    L
                                0xC4,/*n*/          //21      n
                                0xDA,/*N*/
                                0xE4,/*o*/          //23    o
                                0x9E,/*P*/          //24
                                0x5E,/*q*/
                                0x84,/*r*/          //26    r
                                0xAC,/*t*/
                                _0011_1100,         //28    _U_     0xF8=U
                                0x04,/*-*/          //29
                                0x20,/*_*/
                                0x00,/***/          //31    灭
                                //----------------------------------
                                _0100_0000,         //32    i
                                _0111_0111,         //33    3.

                            };

#define     errCode_E       14
#define     errCode_r       26

#define     seg8Font_E      14
#define     seg8Font_F      15

#define     seg8Font_H      16

#define     seg8Font_L      20
#define     seg8Font_o      23

#define     seg8Font_i      32
#define     seg8Font_n      21
#define     seg8Font_3dot   33
#define     seg8Font_C      12

#define     seg8Font_P      24
#define     seg8_Black      31
#define     seg8_Blank      31

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//______________________________________________________________________________________________
//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
//^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
//  LEDseg8
//==============================================================================================
//                                     ___0___
//                                    |       |
//                                  5 |       |1
//                                    |___4___|
//                                    |       |
//                                  6 |       |2
//                                    |___7___|。3
//
//                                   TM1652 共阴    独立滑控
//----------------------------------------------------------------------------------------------
//                                     ___1___
//                                    |       |
//                                  3 |       |4
//                                    |___2___|
//                                    |       |
//                                  7 |       |6
//                                    |___5___|。0
//
//                                   TM3130 共阴    独立定时
//______________________________________________________________________________________________
//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
//^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
//  Data define
//==============================================================================================
u8  three_flag;
u8  abcde_dian[3];
u8  shift_num;

u8  KeyChannel;                     //key_buer;

u8  KeyBitByte1;                    //key_buer;
u8  KeyBitByte2;                    //key_buer;

//u8  ban_hao
//u8  i;
//u8  close_5sec[5];                //fh1027  ???

//u8  led_number[6];
//u8  pwm_bur[3];                   //LED亮度
//u8  PWM_A;
//u8  PWM_B;
//u8  PWM_C;

u8  BeepXms;                        //s_beep-->BeepCnt-->BeepXms    10ms

u8  addto1s;                        //fick_1s-->flick_1s-->addto1s
u8  jitter1s;                       //fick1_1s-->flick1s-->jitter1s; trimble, 抖动, 方便人为调整

u16 h_delay[3];
u16 h_muber[3];
//==============================================================================================
u16 a_muber[12];                    //(单独/独立使用,统一清零)
//------------------------------------------------------------------
//a_muber[0]                        //500ms-->1000ms 闪烁时间                       addto500ms
//a_muber[1]                        //PowerA(-) 长按
//a_muber[2]                        //PowerA(+)
//a_muber[3]                        //联合u16 key_muber 没有使用                    快速加减
//a_muber[4]                        //长按开机1s
//a_muber[5]                        //20s自动关机-------------------                autoclose20s
//a_muber[6]                        //锁键计时----------------------                HintLock5s
//a_muber[7]                        //定时到了, 蜂鸣器响30s                         u8Beep_30s
//a_muber[8]                        //定时到了, 循环提醒计数器                      u8BeepLoop
//a_muber[9]                        //按键长按10s异常---------------                KeyHold10s
//a_muber[10]                       //按键长按10s异常,报警声音处理
//a_muber[11]                       //时钟操作延时
//----------------------------------------------------------------------------------------------
u8  addto500ms;                     //a_muber[0]




u8  autoClose20s;                   //a_muber[5]
u8  HintLock5s;                     //a_muber[6]
u8  u8Beep_30s;                     //a_muber[7]
u8  u8BeepLoop;                     //a_muber[8]
u8  KeyHold10s;                     //a_muber[9]

u8  u8LongKeyCnt[14];               //10ms
//0:Null-NU-NU-NU
//1:RunOvenA
//2:RunOvenB
//3:RunOvenC

//4:nTimerIncOvenA                  //Key(+)/(++)
//5:nTimerDecOvenA                  //Key(-)/(--)

//6:nPowerIncOvenB
//7:nPowerDecOvenB
//8:nTimerIncOvenB
//9:nTimerDecOvenB

//10:nPowerIncOvenC
//11:nPowerDecOvenC
//12:nTimerIncOvenc
//13:nTimerDecOvenC

//______________________________________________________________________________________________
////////////////////////////////////////////////////////////////////////////////////////////////
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
u8  u8RelayOff60s;                                  //继电器延时1分钟关闭

u8  TXD_BUFFER[9];
u8  RXD_BUFFER[16];
u8  OvenTxdIndex;
volatile u8  DataTxdIndex;
u8  rUartRxCnt;
u8  rUartRxErrTimer;
u8  u8UartNoDataCnt;
u8  u8UartTxdLength;

u8  ovenABCD[4][10];


volatile u8 KeySlideXX;


//______________________________________________________________________________________________
//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//u8  videoRam[13]={0,1,2,3,4,5,6,7,8,9,10,11,12};



    typedef struct
    {
        unsigned char       Num1;
        unsigned char       Dot1;
        unsigned char       Dot2;
    }   __LEDseg_VRAM_S;

    typedef union
    {
        unsigned char   LEDnum[4];
        unsigned long   V32bits;
    }   __videoRamOvenS_U;

volatile    __videoRamOvenS_U    videoRamOvenA;
volatile    __videoRamOvenS_U    videoRamOvenB;
volatile    __videoRamOvenS_U    videoRamOvenC;

u8  videoBufOvenA[4];
u8  videoBufOvenB[4];
u8  videoBufOvenC[4];


u8  u8KeyLockCnt;
u8  KeyLockToggle;

u8  KeyVersionCnt;                  //u8 ban_hao



//u8  abcde_lu[3];
//u8  ovenA2B1C0[5];                //0,1,2,3,4
//u8  TM_timer[5];
//u16 DefaultTMR[5];                //delay_work1[5];
//u16 DefaultTMR[5];                //delay_work1[5];

//u16 work_timer[5];
//----------------------------------------------------------------------------------------------
//______________________________________________________________________________________________
//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
volatile uint8_t  ovenfocus;                        //choose_abcde focusStove focusClock

    typedef struct                                  //1:ovenA, 2:ovenB, 3:ovenC
    {
        unsigned char   PowerLevel[5];              //1~9 当， 10档 ‘P’
        unsigned char   TimerClock[5];              //99分钟
        unsigned char   Boost5mins[5];              //per@2s 5*60=300/2=150
        unsigned char   noPan_6sec[5];              //noPan_5sec
        unsigned char   check_oven[5];              //Detect5sec ovens.check_oven[ovenfocus]
        unsigned char   noPanClose[5];              //无锅1分钟,关闭炉头
        unsigned char   comm_error[5];              //无连接30s,显示'F1'

        unsigned int    _10_20mins[5];              //per@1s
        unsigned int    DefaultTMR[5];              //ovens.DefaultTMR
        unsigned int    WorkedTime[5];              //ovens.WorkedTime
    }   __ovenStruct;

volatile __ovenStruct    ovens;

//______________________________________________________________________________________________
////////////////////////////////////////////////////////////////////////////////////////////////
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    typedef struct
    {
        unsigned char   b0: 1;                      //;;;;;;;;;;;;;;;;;;;;;;null蜂鸣器
        unsigned char   b1: 1;                      //TouchKeyPressedFlag
        unsigned char   b2: 1;                      //MachineInOperationFlag
        unsigned char   b3: 1;                      //闪烁
        unsigned char   b4: 1;                      //;;;;;;;;;;;;;;;;;;;;;;
        unsigned char   b5: 1;                      //KeyDecOneStep
        unsigned char   b6: 1;                      //KeyIncOneStep
        unsigned char   b7: 1;                      //KeyinProcessClock
    }   __BIT_BAND_S;

    typedef union
    {
        __BIT_BAND_S    bits;
        unsigned char   byte;
    }   __BIT_BYTE_U;




//--------------------------------------------------------------------------------------
        __BIT_BYTE_U    ubVersion;                  //版本显示

#define _bDispVerToggle ubVersion.bits.b6

#define _bDispVersion   ubVersion.bits.b7


//------------------------------------------------------------------
        __BIT_BYTE_U    ubUartStatus;               //串口,风扇,继电器

#define bUartGetDatas   ubUartStatus.bits.b0
#define RxDataVerified  ubUartStatus.bits.b1

#define _bFanStatus_AB  ubUartStatus.bits.b2
#define _bFanStatus_CD  ubUartStatus.bits.b3


//------------------------------------------------------------------
        __BIT_BYTE_U    ub10Minutes;                //10分钟

#define _ovenA_10mins   ub10Minutes.bits.b1
#define _ovenB_10mins   ub10Minutes.bits.b2
#define _ovenC_10mins   ub10Minutes.bits.b3
#define _ovenD_10mins   ub10Minutes.bits.b4


//------------------------------------------------------------------
        __BIT_BYTE_U    ub20Minutes;                //20分钟

#define _ovenA_20mins   ub20Minutes.bits.b1
#define _ovenB_20mins   ub20Minutes.bits.b2
#define _ovenC_20mins   ub20Minutes.bits.b3
#define _ovenD_20mins   ub20Minutes.bits.b4




u8              u8TK_BridgeAC;
u8              u8TK_BridgeBD;
//------------------------------------------------------------------
        __BIT_BYTE_U    ubTKlong;                   //定时器时标
#define _bTK_BridgeAC   ubTKlong.bits.b0
#define _bTK_BridgeBD   ubTKlong.bits.b1



//------------------------------------------------------------------
        __BIT_BYTE_U    ubTimer;                    //定时器时标
#define _89ms_triggle   ubTimer.bits.b0
#define _b223ms_Flag    ubTimer.bits.b1             //240ms
#define _2s_flipflop    ubTimer.bits.b2

#define _bFakeIsr1ms    ubTimer.bits.b3

#define _500ms_flash    ubTimer.bits.b4             //闹钟数码管,操作时候不闪烁

#define _500ms_flick    ubTimer.bits.b5             //小数点闪烁控制
#define _bTrigger_1s    ubTimer.bits.b6             //_1s_Trigger
#define _1s_flipflop    ubTimer.bits.b7


//------------------------------------------------------------------
        __BIT_BYTE_U    ubTKeyXW12A;                //按键状态 触摸芯片
#define _bKeyXW12A_L    ubTKeyXW12A.bits.b0         //左
#define _bKeyXW12A_R    ubTKeyXW12A.bits.b1         //右

#define _bChipXW12A_L   ubTKeyXW12A.bits.b2         //左
#define _bChipXW12A_R   ubTKeyXW12A.bits.b3         //右

#define _bKeySlideFlag  ubTKeyXW12A.bits.b5         //按键滑动区域
#define _bBuzSlideFlag  ubTKeyXW12A.bits.b6         //滑动按键只响一次
#define _flipflop_30ms  ubTKeyXW12A.bits.b7         //


//------------------------------------------------------------------
        __BIT_BYTE_U    ubTouchKey;                 //按键状态
#define _bKeyLocked     ubTouchKey.bits.b0
#define _bKeyPressed    ubTouchKey.bits.b1

#define _bKeyIncOneStep ubTouchKey.bits.b2
#define _bKeyIncProLong ubTouchKey.bits.b3

#define _bKeyDecOneStep ubTouchKey.bits.b4
#define _bKeyDecProLong ubTouchKey.bits.b5

#define _bKeyReloadData ubTouchKey.bits.b6          //加减按键,重载默认定时,更新功率表格

#define _bKeyAbnormal   ubTouchKey.bits.b7          //按键异常abnormal(长按)

//------------------------------------------------------------------
        __BIT_BYTE_U    ubStatus;                   //系统状态
#define SystemActivity  ubStatus.bits.b0
#define SystemTestMode  ubStatus.bits.b1

#define SystemBridgeAC  ubStatus.bits.b4
#define SystemBridgeBD  ubStatus.bits.b5

#define bSystemPowerUp  ubStatus.bits.b6            //开机画面

#define SystemHaltMode  ubStatus.bits.b7

//----------------------------------------------------------------------------------------------
        __BIT_BYTE_U        sysInOperation;         //炉头 和 按键 操作指示; OvenInOperation
        
#define KeyinProcessClock   sysInOperation.bits.b0  //定时按键  KeyInOperationFlag
#define OvenA_InOperation   sysInOperation.bits.b1  //ovenA
#define OvenB_InOperation   sysInOperation.bits.b2  //ovenB
#define OvenC_InOperation   sysInOperation.bits.b3  //ovenC
#define OvenD_InOperation   sysInOperation.bits.b4  //ovenD

#define KeyinProcessPower   sysInOperation.bits.b7  //档位按键  KeyInOperationFlag

volatile u8  KeyinProcessDelay;                     //pwm_muber KeyInOperationHold
//----------------------------------------------------------------------------------------------
typedef union                                       //u8 work_state;  u8  WorkingStateOvenA
{
    struct                                          //DATA_RAM.bits.__flag_key2
    {
        u8  oven0;                                  //0:待机; 1:操作中，工作中。。。
        u8  ovenA;
        u8  ovenB;
        u8  ovenC;
        u8  ovenD;
    }   ovens;

    u8  ovenXX[5];

}   __OVEN_STATE;

    __OVEN_STATE    ovenState;      //work_state    0:待机;     1:操作中or工作中;   2:保温模式


#define WorkingStateOvenA   ovenState.ovens.ovenA
#define WorkingStateOvenB   ovenState.ovens.ovenB
#define WorkingStateOvenC   ovenState.ovens.ovenC
#define WorkingStateOvenD   ovenState.ovens.ovenD

//----------------------------------------------------------------------------------------------
//______________________________________________________________________________________________
//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    typedef struct                                  //DATA_RAM.bits.__flag_key2  SystemActivity
    {
        unsigned char  __null___b0: 1;              //;;;;;;;;;;;;;;;;;;;;;蜂鸣器;;;;;;;;;;;;;;;
        unsigned char  __null___b1: 1;              //TouchKeyPressedFlag           __flag_key1
        unsigned char  __null___b2: 1;              //SystemActivity                __flag_key2
        unsigned char  __null___b3: 1;              //闪烁|_500ms_flick             __flag_key3
        unsigned char  __null___b4: 1;              //;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        unsigned char  __null___b5: 1;              //KeyDecOneStep(-)              __flag_key5
        unsigned char  __null___b6: 1;              //KeyIncOneStep(+)              __flag_key6
        unsigned char  __null___b7: 1;              //KeyinProcessClock             __flag_key7
    }   __BIT_T;

    typedef union
    {
        __BIT_T         bits;
        unsigned char   byte;
    }   __BYTE_BIT_T;

    __BYTE_BIT_T        DATA_RAM;
//----------------------------------------------------------------------------------------------
//______________________________________________________________________________________________
//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    typedef struct                                  //锁键 DATA_RAM1.bits.__Flag1
    {
        unsigned char  _null_1: 1;                  //锁键(_bKeyLocked)                 __Flag1
        unsigned char  __Flag2: 1;                  //                                  __Flag2
        unsigned char  _null_3: 1;                  //_bTrigger_1s, update_H_timer      __Flag3
        unsigned char  _null_4: 1;                  //Reload Default Timer              __Flag4
        unsigned char  _null_5: 1;                  //定时按键按下/定时操作中           __Flag5
        unsigned char  __Flag6: 1;
        unsigned char  __Flag7: 1;
        unsigned char  _null_8: 1;                  //按键错误长按_bKeyAbnormal         __Flag8
    }   __WorkFlag2_bits;

    typedef union
    {
        __WorkFlag2_bits bits;
        unsigned char byte;
    }   __WorkFlag2_type;

    __WorkFlag2_type  DATA_RAM1;

//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//void HC595SendData(u8 SendVal);
//
//void Work_Stste(void);
//______________________________________________________________________________________________