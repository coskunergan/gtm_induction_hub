/*******************************
*|﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
*| 子程序声明, 消除调用顺序限制.
*|______________________________
********************************
//*/

void Initialise ( void );
void PowerOn_LED_8888( void );
void enableInterruptMask( void );


/***************************************************
*|﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
*|   USER_PROGRAM_INITIAL()
*|__________________________________________________
*/
void USER_PROGRAM_INITIAL()
{
    _emi=0;
    _nop();
    Initialise();
    _nop();
    //PowerOnLED_8888();
    _nop();
    _nop();
    enableInterruptMask();
    _nop();
}

/***************************************************
*|﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
*| 函数名称 :   void Initialise ( void )
*| 功能描述 :   初始化
*| 参    数 :
*| 返(回)值 :
*|__________________________________________________
*/
void Initialise ( void )
{
//======================================================================
//﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
//      简易型 CTM0 10bit ++timer      CTM0_A      Vector=0x14
//      66F360(M.F.0)  风扇调速PWM
//      86D20A(INTC1)  蜂鸣器 4Khz
//----------------------------------------------------------------------
//CTMnC0 寄存器
//CTMnC0 CTnPAU CTnCK2 CTnCK1 CTnCK0 || CTnON CTnRP2 CTnRP1 CTnRP0
//Bit   6~4  CTnCK2~CTnCK0：选择 CTMn 计数时钟位
//000:  fsys/4
//001:  fsys
//010:  fH/16
//011:  fH/64
//100:  fsub
//101:  fsub
//110:  CTCKn 上升沿时钟
//111:  CTCKn 下降沿时钟
//----------------------------------------------------------------------
//比较器 P 匹配周期
//Bit   2~0  CTnRP2~CTnRP0  CCRP 3bit寄存器，对应 CTMn 计数器 bit9~7
//001:  128  个 CTMn 时钟周期
//010:  256  个 CTMn 时钟周期
//011:  384  个 CTMn 时钟周期
//100:  512  个 CTMn 时钟周期
//101:  640  个 CTMn 时钟周期
//110:  768  个 CTMn 时钟周期
//111:  896  个 CTMn 时钟周期
//000:  1024 个 CTMn 时钟周期
//----------------------------------------------------------------------
        _ctm0c0 =(1<<7)         //  CTnPAU  运行=0
                |(0<<6)         //
                |(0<<5)         //  000:    CTMn Clock = fsys/4 = 4 Mzh
                |(0<<4)         //
                |(1<<3)         //  CTnON   运行=1
                |(1<<2)         //
                |(1<<1)         //
                |(1<<0);        //  111:    896 个 CTMn 时钟周期

//======================================================================
//CTMnC1 寄存器
//CTMnC1 CTnM1 CTnM0 CTnIO1 CTnIO0 CTnOC CTnPOL CTnDPX CTnCCLR
//----------------------------------------------------------------------
//Bit7~6  CTnM1~CTnM0：选择 CTMn 工作模式位
//00：  比较匹配输出模式
//01：  未定义模式
//10：  PWM 模式
//11：  定时 / 计数器模式
//----------------------------------------------------------------------
//Bit5~4  CTnIO1~CTnIO0：选择 CTMn 外部引脚 CTPn 功能位
//比较匹配输出模式
//00：  无变化
//01：  输出低
//10：  输出高
//11：  输出翻转
//----------------------------------------------------------------------
//PWM 输出模式
//00：  强制无效状态
//01：  强制有效状态
//10：  PWM 输出
//11：  未定义

//======================================================================
//Bit3 CTnOC：CTMn CTPn 输出控制位
//比较匹配: 0：初始低   1：初始高
//PWM 模式: 0：低有效   1：高有效

//----------------------------------------------------------------------
//Bit2 CTnPOL：CTMn CTPn 输出极性控制位
//0：   同相  CTPn 输出脚同相,另一输出脚 CTPnB 信号与 CTPn 输出反向
//1：   反相  CTPn 输出脚反相,另一输出脚 CTPnB 信号与 CTPn 输出反向

//======================================================================
//Bit0 CTnCCLR：选择 CTMn 计数器清零条件位
//0:    CTMn 比较器 P 匹配
//1:    CTMn 比较器 A 匹配
//----------------------------------------------------------------------
        _ctm0c1 =(1<<7)         //
                |(0<<6)         //  10: PWM 模式
                |(1<<5)         //
                |(0<<4)         //  10: PWM 输出
                |(1<<3)         //
                |(0<<2)         //
                |(0<<1)         //  0:  CCRP 周期;  CCRA 占空比
                |(0<<0);        //  0:  CTMn 比较器 P 匹配

                                //  111:  896 个 CTMn 时钟周期
        _ctm0al =   448%256;    //  fpwmout=4Mhz/895≈4Khz Ts≈250us
        _ctm0ah =   448/256;    //  占空比Duty=50% CCRA=896*50%=448

//======================================================================
//MFI0  寄存器  66F360
//MFI0  － － CTM0AF CTM0PF || － － CTM0AE CTM0PE

//======================================================================
//INTC1 寄存器  86D20A
//INTC1 PTMA1F PTMP1F CTMA0F CTMP0F || PTMA1E PTMP1E CTMA0E CTMP0E
        //----------------------
        _ctma0e =   0;
        _ctmp0e =   0;
        //----------------------
        _ctma0f =   0;
        _ctmp0f =   0;
        //----------------------
        _ct0on  =   1;
        _ct0pau =   0;

//======================================================================
//INTC1 寄存器  66F360
//INTC1 ADF MF1F MF0F URF || ADE MF1E MF0E URE
//      _mf0f   =   0;
//      _mf0e   =   1;

//======================================================================
//﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
//      简易型 CTM1 10bit ++timer          Vector=0x18
//      66F360(M.F.1)  风扇调速PWM
//----------------------------------------------------------------------
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#ifdef  _BS66F360_
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        _ctm1c0 =(1<<7)         //  CTnPAU  运行=0
                |(0<<6)         //
                |(1<<5)         //  010:    CTMn Clock = fH/16 = 1 Mzh
                |(0<<4)         //
                |(1<<3)         //  CTnON   运行=1
                |(1<<2)         //
                |(1<<1)         //
                |(1<<0);        //  111:    896 个 CTMn 时钟周期

        _ctm1c1 =(1<<7)         //
                |(0<<6)         //  10: PWM 模式
                |(1<<5)         //
                |(0<<4)         //  10: PWM 输出
                |(1<<3)         //
                |(0<<2)         //
                |(0<<1)         //  0:  CCRP 周期;  CCRA 占空比
                |(0<<0);        //  0:  CTMn 比较器 P 匹配

//寄存器 CTMnAH CTMnAL D9,D8,D7...D0;   CTMn 10-bit CCRA bit 9 ~ bit 8

        _ctm1al =   448%256;    //  111:  896 个 CTMn 时钟周期
        _ctm1ah =   448/256;    //  Clock = fsys/4 = 16/4 = 4 Mzh

//MFI1 寄存器  66F360
//MFI1 STMAF STMPF CTM1AF CTM1PF || STMAE STMPE CTM1AE CTM1PE
        _ctm1ae =   0;
        _ctm1af =   0;

        _ct1on  =   1;
        _ct1pau =   0;

//INTC1 寄存器  66F360
//INTC1 ADF MF1F MF0F URF || ADE MF1E MF0E URE
        _mf1f   =   0;
        _mf1e   =   0;

//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#endif
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

//======================================================================
//﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
//      简易型 STM 16bit ++timer           Vector=0x18
//      66F360(M.F.1)  时间基准10ms
//----------------------------------------------------------------------
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#ifdef  _BS66F360_
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
//STMC0: STPAU STCK2 STCK1 STCK0 STON — — —
        _stmc0  =(1<<7)         //  STPAU 运行=0
                |(0<<6)         //
                |(1<<5)         //  011: fH/64  = 16/64 = 250Kh 250Khz
                |(1<<4)         //
                |(1<<3)         //  STON  运行=1
                |(1<<2)         //  ___null___
                |(1<<1)         //  ___null___
                |(1<<0);        //  ___null___

//STMC1: STM1 STM0 STIO1 STIO0 || STOC STPOL STDPX STCCLR
//Bit[5:4] STIO1 STIO0
//00: 比较模式:无变化; PWM模式:强制无效; 捕捉模式:在STPI上升沿输入捕捉
        _stmc1  =(1<<7)         //
                |(1<<6)         //  11: 定时 / 计数器模式
                |(0<<5)         //
                |(0<<4)         //  00: 比较:无变化
                |(0<<3)         //
                |(0<<2)         //
                |(0<<1)         //  0:  CCRP - 周期；CCRA - 占空比
                |(1<<0);        //  1:  STM 比较器 A 匹配

//CCRA  寄存器  STMAH(D15,D14,D13...D8) STMAL(D9,D8,D7...D0); STM 16-bit

        _stmal  =   2500%256;   //  250Khz/2500=250000/2500=100Hz
        _stmah  =   2500/256;   //

//STMRP 寄存器  (66F360)
//STMRP STRP7 STRP6 STRP5 STRP4 STRP3 STRP2 STRP1 STRP0
//STM CCRP 是 8 位寄存器, 与 STM 计数器 bit15~bit8 比较。比较器 P 匹配
//0:        65536 个 STM 时钟周期
//1~255:    256×(1~255) 个 STM 时钟周期

        _stmrp  =   0;

//MFI1  寄存器  66F360
//MFI1  STMAF STMPF CTM1AF CTM1PF || STMAE STMPE CTM1AE CTM1PE
        _stmpe  =   0;
        _stmpf  =   0;

        _stmae  =   0;
        _stmaf  =   0;

        _ston   =   1;
        _stpau  =   0;

//INTC1 寄存器  66F360
//INTC1 ADF MF1F MF0F URF || ADE MF1E MF0E URE
        _mf1f   =   0;
        _mf1e   =   0;

//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#endif
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

//======================================================================
//﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
//      周期型  16bit ++timer   PTM            Vector=0x20
//      66F360(PTM)        蜂鸣器
//----------------------------------------------------------------------
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#ifdef  _BS66F360_
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
//PTMC0  寄存器 (BS66F360)
//PTMC0  PTPAU  PTCK2  PTCK1  PTCK0  || PTON  ─ ─ ─               66F360
//----------------------------------------------------------------------
//PTMnC0 寄存器 (n=1 或 2)
//PTMnC0 PTnPAU PTnCK2 PTnCK1 PTnCK0 || PTnON — — —               86D20A
//----------------------------------------------------------------------
        _ptmc0  =(1<<7)         //  PTnPAU 运行=0   fsys=fH
                |(0<<6)         //
                |(1<<5)         //
                |(0<<4)         //  010: fh/16  PTnClk = fsys/16 = 1Mzh
                |(1<<3)         //  PTnON  运行=1
                |(1<<2)         //  __null__
                |(1<<1)         //  __null__
                |(1<<0);        //  __null__
//PTMC1  寄存器 (BS66F360)  _ptmc1
//PTMC1  PTM1  PTM0  PTIO1  PTIO0  || PTOC  PTPOL  PTCAPTS  PTCCLR
//PTMnC1 寄存器 (n=1 or 2)  _ptm1c1
//PTMnC1 PTnM1 PTnM0 PTnIO1 PTnIO0 || PTnOC PTnPOL PTnCAPTS PTnCCLR
        _ptmc1  =(1<<7)         //
                |(0<<6)         //  10: PWM 模式
                |(1<<5)         //
                |(0<<4)         //  10: PWM 输出
                |(0<<3)         //
                |(0<<2)         //
                |(0<<1)         //
                |(0<<0);        //  0:  PTnCCLR 比较器 P 匹配

//PTMnAH 寄存器 (86D20A)       //   _ptm1al _ptm1ah _ptm1rpl _ptm1rph
//PTMnAH — — — — — — D9 D8
//PTMAL  寄存器 (66F360)       //    _ptmal  _ptmah  _ptmrpl  _ptmrph
//PTMAL  D7 D6 D5 D4 D3 D2 D1 D0
        _ptmal   =  125%256;    //  PWM duty 50%
        _ptmah   =  125/256;

        _ptmrpl  =  250%256;    //  PWM Period 250us PTnClk =fH/16 =1Mhz
        _ptmrph  =  250/256;

//INTC1 寄存器 86D20A           //  _ptma1e _ptmp1e _ptma1f _ptmp1f
//INTC1 PTMA1F PTMP1F CTMA0F CTMP0F || PTMA1E PTMP1E CTMA0E CTMP0E

//MFI2  寄存器 66F360           //  _ptmae  _ptmpe  _ptmaf  _ptmpf
//MFI2  － SIMF PTMAF PTMPF || － SIME PTMAE PTMPE
        _ptmae  =   0;
        _ptmpe  =   0;

        _ptmaf  =   0;
        _ptmpf  =   0;

        _pton   =   1;          //  _pt1on
        _ptpau  =   0;          //  _pt1pau

//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#endif
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


//======================================================================
//﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
//      周期型  16bit ++timer   PTM1_P              Vector=0x18
//      86D20A(INTC1)  风扇调速PWM
//______________________________________________________________________
//----------------------------------------------------------------------
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#ifdef  _BS86D20A_
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
//PTMnC0 寄存器 (n=1 或 2)
//PTMnC0 PTnPAU PTnCK2 PTnCK1 PTnCK0 || PTnON — — —
        _ptm1c0 =(1<<7)         //  PTnPAU 运行=0
                |(0<<6)         //
                |(1<<5)         //
                |(0<<4)         //  010: fh/16  PTnClk = fsys/16 = 1Mzh
                |(1<<3)         //  PTnON  运行=1
                |(0<<2)         //
                |(0<<1)         //
                |(0<<0);        //  PTMn定时器,无定义
//PTMnC1 寄存器 (n=1 或 2)
//PTMnC1 PTnM1 PTnM0 PTnIO1 PTnIO0 || PTnOC PTnPOL PTnCAPTS PTnCCLR
        _ptm1c1 =(1<<7)         //
                |(0<<6)         //  10：PWM 模式
                |(1<<5)         //
                |(0<<4)         //  10：PWM 输出
                |(1<<3)         //
                |(1<<2)         //
                |(0<<1)         //
                |(0<<0);        //  0：PTnCCLR 比较器 P 匹配

//PTMnAH 寄存器                 //  10bit 计数器
//PTMnAH — — — — — — D9 D8
        _ptm1al  =  490%256;    //  PWM duty 50%
        _ptm1ah  =  490/256;

        _ptm1rpl =  980%256;    //  PWM Period 1ms   PTnClk=1Mhz =fH/16
        _ptm1rph =  980/256;

//INTC1 寄存器 86d20
//INTC1 PTMA1F PTMP1F CTMA0F CTMP0F || PTMA1E PTMP1E CTMA0E CTMP0E

        _ptma1e  =   0;
        _ptmp1e  =   0;

        _ptma1f  =   0;
        _ptmp1f  =   0;

        _pt1on   =   1;
        _pt1pau  =   0;
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#endif
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

//======================================================================
//﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
//      周期型  16bit ++timer   PTM2_P              Vector=0x38
//      86D20A(INTC1)  风扇调速PWM
//______________________________________________________________________
//----------------------------------------------------------------------
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#ifdef  _BS86D20A_
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
//PTMnC0 寄存器 (n=1 或 2)
//PTMnC0 PTnPAU PTnCK2 PTnCK1 PTnCK0 || PTnON — — —
        _ptm2c0 =(1<<7)         //  PTnPAU 运行=0
                |(0<<6)         //
                |(1<<5)         //
                |(0<<4)         //  010: fh/16  PTnClk = fsys/16 = 1Mzh
                |(1<<3)         //  PTnON  运行=1
                |(0<<2)         //
                |(0<<1)         //
                |(0<<0);        //  PTMn定时器,无定义
//PTMnC1 寄存器 (n=1 或 2)
//PTMnC1 PTnM1 PTnM0 PTnIO1 PTnIO0 || PTnOC PTnPOL PTnCAPTS PTnCCLR
        _ptm2c1 =(1<<7)         //
                |(0<<6)         //  10：PWM 模式
                |(1<<5)         //
                |(0<<4)         //  10：PWM 输出
                |(1<<3)         //
                |(1<<2)         //
                |(0<<1)         //
                |(0<<0);        //  0：PTnCCLR 比较器 P 匹配

//PTMnAH 寄存器                 //  10bit 计数器 — — — — || — — D9 D8
        //----------------------
        _ptm2al  =  490%256;    //  PWM duty 50%
        _ptm2ah  =  490/256;
        //----------------------
        _ptm2rpl =  980%256;    //  PWM Period 1ms   PTnClk=1Mhz =fH/16
        _ptm2rph =  980/256;

//INTC1 寄存器 86d20
//INTC1 PTMA1F PTMP1F CTMA0F CTMP0F || PTMA1E PTMP1E CTMA0E CTMP0E
        _ptma2e  =   0;
        _ptmp2e  =   0;
        //----------------------
        _ptma2f  =   0;
        _ptmp2f  =   0;
        //----------------------
        _pt2on   =   1;
        _pt2pau  =   0;
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#endif
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

//======================================================================
//﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
//      风扇,蜂鸣器,PWM输出IO设定
//______________________________________________________________________
//----------------------------------------------------------------------
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#ifdef  _BS66F360_
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
//----------------------------------------------------------------------
//PAS0  寄存器(66F360)
//PAS0  PAS07 PAS06 PAS05 PAS04 || PAS03 PAS02 PAS01 PAS00
//          PA3         PA2            PA1         PA0
//00/10/11: PA1
//01:       CTP0
//----------------------------------    风扇AB  PA1
        _pas03=0;
        _pas02=1;

//----------------------------------------------------------------------
//PBE1  寄存器(66F360)
//PBE1  PBE17 PES16 PES15 PES14 || PES13 PES12 PES11 PES10
//          PE7         PE6            PE5         PE4
//00:   PE6
//01:   CTP1
//10:   KEY25
//11:   PE6
//----------------------------------    风扇CD  PE6
        _pes15=0;
        _pes14=1;

//----------------------------------------------------------------------
//PBS1  寄存器(66F360)
//PBS1  PBS17 PBS16 PBS15 PBS14 || PBS13 PBS12 PBS11 PBS10
//          PB7         PB6            PB5         PB4
//00:   PB4/PTPI
//01:   PTPB
//10:   KEY1
//11:   AN4
//----------------------------------    蜂鸣器  PB4
        _pbs11=0;
        _pbs10=1;

//----------------------------------------------------------------------
//PBS0  寄存器(66F360)
//PBS0  PBS07 PBS06 PBS05 PBS04 || PBS03 PBS02 PBS01 PBS00
//          PB3         PB2            PB1         PB0
//----------------------------------
//PBS07~06: PB3     功能选择
//00/10:    PB3
//01：      RX
//11：      AN3
//PBS05~04: PB2     功能选择
//00：      PB2/PTPI
//01：      TX
//10：      PTP
//11：      AN2
//----------------------------------    TXD=PB2, RXD=PB3
        _pbs07=0;
        _pbs06=1;

        _pbs05=0;
        _pbs04=1;

//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#endif
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

//======================================================================
//﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
//      86D20A(TMPC)   风扇和蜂鸣器
//______________________________________________________________________
//----------------------------------------------------------------------
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#ifdef  _BS86D20A_
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
//TMPC  寄存器(86D20A)
//TMPC  — — TM2PC1 TM2PC0 || TM1PC1 TM1PC0 TM0PC1 TM0PC0
//TM2PC1：PTP2B
//TM2PC0：PTP2
//TM1PC1：PTP1B
//TM1PC0：PTP1
//TM0PC1：CTP0B
//TM0PC0：CTP0
//----------------------------------
        _tm0pc1=1;                  //PD1 CTP0B 蜂鸣器输出
        //--------------------------
        _tm1pc1=0;                  //PD0 PTM1B 风机调转速  Fan_AB
        //--------------------------
        _tm2pc1=0;                  //PD3 PTM2B 风机调转速  Fan_CD
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#endif
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

//======================================================================
//﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
// 上电复位,所有IO都是输入; IO配置, 只需设置输出方向即可, 默认输出均为高
//______________________________________________________________________
//----------------------------------------------------------------------
//寄存器    上电复位    LVR(正常)   WDT(正常)   WDT(空闲或休眠)/热复位
//PA        1--1 1111   1--1 1111   1--1 1111   u--u uuuu
//PAC       1--1 1111   1--1 1111   1--1 1111   u--u uuuu
//PACn/PBCn/PCCn/PDCn   I/O口 输入/输出 控制    0:输出  1:输入
//PAC   PAC7 - - PAC4 || PAC3 PAC2 PAC1 PAC0    0:输出  1:输入
//----------------------------------------------------------------------
        _pac = 0;
        _pbc = 0;
        _pcc = 0;
        _pdc = 0;
        
        
        _papu3=1;
        _papu7=1;
        



//======================================================================
//﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
//      串口 4800 波特率
//______________________________________________________________________
//----------------------------------------------------------------------
//      ;-----------------------------------
//      ;UART,波特率=4800
//      ;-----------------------------------
//      MOV     A,10000000B     ;使能TX,RX引脚; 8BIT,1位停止位
//      MOV     UCR1,A
//      MOV     A,11100111B     ;高速波特率; 使能收发中断
//      MOV     UCR2,A
//      MOV     A,206           ;波特率4800=fsys/(16*(N+1))=207
//      MOV     BRG,A           ;fsys=16Mhz
//      SET     UARTE           ;允许中断
//UCR1  寄存器
//UCR1  UARTEN BNO PREN PRT || STOPS TXBRK RX8 TX8
//UCR1  UARTEN BNO PREN PRT || STOPS TXBRK RX8 TX8
//Bit 7  UARTEN：UART 功能使能位;   1：UART 使能，TX 和 RX 为 UART 功能
//Bit 6  BNO：发送数据位数选择位;   0：8-bit 传输数据; 1：9-bit 传输数据
//Bit 5  PREN：奇偶校验使能位       1：奇偶校验使能
//Bit 4  PRT：奇偶校验选择位
//Bit 3  STOPS：停止位的长度选择位  0：有一位停止位
//Bit 2  TXBRK：暂停字发送控制位    0：没有暂停字要发送
//Bit 1  RX8：接收 9-bit 数据传输格式中的第 9 位 ( 只读 )
//Bit 0  TX8：发送 9-bit 数据传输格式中的第 9 位 ( 只写 )

        _ucr1=_0000_0000;                   //禁用串口模块

//UCR2  寄存器
//UCR2  TXEN RXEN BRGH ADDEN || WAKE RIE TIIE TEIE
//UCR2  TXEN RXEN BRGH ADDEN || WAKE RIE TIIE TEIE
//Bit 7  TXEN:  UART 发送使能位
//Bit 6  RXEN:  UART 接收使能位
//Bit 5  BRGH:  波特率发生器高低速选择位
//Bit 4  ADDEN: 地址检测使能位
//Bit 3  WAKE:  RX 脚下降沿唤醒 UART 功能使能位
//Bit 2  RIE:   接收中断使能位
//Bit 1  TIIE:  发送器空闲中断使能位
//Bit 0  TEIE:  发送移位寄存器为空中断使能位

//发送中断只要一种(TIIE)即可,不然的话,干扰

        _ucr2=_0010_0000;

//波特率设置和误差计算
//UCR2 的 BRGH (0,1)
//波特率 (BR)  0: fSYS/[64 (N+1)]   1: fSYS/[16 (N+1)]
//BRGH=0，BR = fSYS/[64 (N+1)];     N = [fSYS/(BR×64)]-1
//BRGH=1，BR = fSYS/[16 (N+1)];     N = [fSYS/(BR×16)]-1
//4800=16(16(N+1))          N 和 BR 反比
//N=16Mhz/16/4800-1=207     209错误, 208对错,[207~186],185对错

        _brg=206;

//INTC2 寄存器(86D20a)
//INTC2 UARTF DEF SIMF TB1F || UARTE DEE SIME TB1E
//Bit7  UARTF：UART 中断请求标志位, auto reset in ISR
//Bit3  UARTE：UART 中断控制位

//INTC0 －   TKMF INT1F INT0F || TKME INT1E INT0E EMI       66F360
//INTC1 ADF  MF1F MF0F  URF   || ADE  MF1E  MF0E  URE       66F360
//INTC2 MF3F TB1F TB0F  MF2F  || MF3E TB1E  TB0E  MF2E      66F360

        _uarte=0;

//USR   寄存器(只读)
//USR   PERR NF FERR OERR || RIDLE RXIF TIDLE TXIF


//__________________________________________________________________________
//INTC3 PTMA2F PTMP2F ADF LVDF || PTMA2E PTMP2E ADE LVDE    86D20a


//**************************************************************************
//^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
//      IIC 从机配置
//==========================================================================
//●SIMA寄存器
//Bit  7  6  5  4  3  2  1   0
//Name A6 A5 A4 A3 A2 A1 A0 ---
//Bit 7~1   A6~A0：I2C从机地址位; A6~A0是从机地址对应的7~1位。 
        _sima=0x81;     


//●SIMC0寄存器
//Name SIM2 SIM1 SIM0 — || SIMDBNC1 SIMDBNC0 SIMEN SIMIC
//--------------------------------------------------------------------------
//Bit7~5    SIM2~SIM0：SIM工作模式控制位
//000：     SPI主机模式；SPI时钟为fSYS/4
//001：     SPI主机模式；SPI时钟为fSYS/16
//010：     SPI主机模式；SPI时钟为fSYS/64
//011：     SPI主机模式；SPI时钟为fSUB
//100：     SPI主机模式；SPI时钟为PTM1 CCRP匹配频率/2
//101：     SPI从机模式
//110：     I2C从机模式
//111：     未使用模式

//Bit4      未使用，读为“0”

//Bit3~2    SIMDBNC1~SIMDBNC0：I2C 去抖时间选择位
//00：      无去抖时间
//01：      2 个系统时钟去抖时间
//10：      4 个系统时钟去抖时间
//11：      4 个系统时钟去抖时间
//Bit1      SIMEN:  SIM控制位; 1:使能
//Bit0      SIMICF: SIM未完成标志位         ????
        _simc0=0xC2;
        
//SIMC1寄存器
//Name HCF HAAS HBB HTX || TXAK SRW IAMWU RXAK  
//--------------------------------------------------------------------------
//Bit7 HCF：    I2C总线数据传输结束标志位,      1:传输完成,并中断 Ronly
//Bit6 HAAS：   I2C地址匹配标志位,              1:地址匹配=1,进入中断服务程序,需检测此位和SIMTOF
//Bit5 HBB：    I2C总线忙标志位                 0:检测到stop信号; 1:忙, 检测到start信号, 总线忙
//Bit4 HTX:     从机处于发送或接收模式标志位    1:从机,处于发送模式, 0:从机,接收模式(从机设置之)
//Bit3 TXAK：   I2C总线发送确认标志位           0:从机,发送确认标志,应答
//Bit2 SRW：    I2C从机读/写位                  0:从机应该处于接收模式, 数据的第8bit,读写控制位!
//Bit1 IAMWU:   IC 地址匹配控制位               0:从机地址,匹配唤醒!
//Bit0 RXAK:    I2C总线接收确认标志位           0:从机接收到,确认/应答标志位
        _simc1=_0000_0000;
        
//●SIMTOC寄存器
//Bit   7       6       5       4       3       2       1       0
//Name SIMTOEN SIMTOF SIMTOS5 SIMTOS4 SIMTOS3 SIMTOS2 SIMTOS1 SIMTOS0        
//Bit7      SIMTOEN:    I2C超时控制位
//Bit6      SIMTOF:     I2C超时标志位
//Bit5~0    SIMTOS5~SIMTOS0：I2C超时时间选择位
//I2C超时时钟源是fSUB/32，I2C超时时间计算方法：([SIMTOS5:SIMTOS0]+1)×(32/fSUB); 范围为1ms~64ms    

        _simtoc=0x82;           //超时=3ms

//INTC2 寄存器(86D20a)
//INTC2 UARTF DEF SIMF TB1F || UARTE DEE SIME TB1E
        _sime=1;                //使能IIC中断
//__________________________________________________________________________
//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
        J1_OFF;
        J2_OFF;
        J3_OFF;
        J4_OFF;
        J5_OFF;

        uint8_t jj;
        for(jj=0; jj<3; jj++)
        abcde_dian[jj]=0xff;

        shift_num=0;

        BeepXms=BEEP_999MS;                         //开机长鸣

        DATA_RAM1.bits.__Flag7=1;

		
		#ifdef  It_IS_DEBUG_MODE
		//wmwmwmwmwmwmwmwmwmwmwmwmwmwmwmwmwmwmwm
		ovenABCD[0][0]=0x03;
		ovenABCD[1][0]=0x03;
		ovenABCD[2][0]=0x03;
		ovenABCD[3][0]=0x03;
		//wmwmwmwmwmwmwmwmwmwmwmwmwmwmwmwmwmwmwm
		#endif


}//void Initialise (void)


//__________________________________________________________________________
//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
//^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
void enableInterruptMask( void )
{
//--------------------------------------------------
//INTC0 寄存器
//INTC0 — TB0F TKMF INTF TB0E TKME INTE EMI
        _emi=1;                 //enableInterruptMask
        _emi=1;                 //enableInterruptMask
}


/***************************************************************************
*|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
*| 函数名称 :   void PowerOnLED_8888( void )
*| 功能描述 :   开机画面
*| 参    数 :
*| 返(回)值 :
//  TM1652/66f360   TM3130/86d20a
*|__________________________________________________________________________
*
void PowerOnLED_8888( void )                                
{
    volatile u8   TM3130ChipCnt=0;
    volatile u8   TM3130BitsCnt=0;
    volatile  unsigned long bit32Cache=0;

    for(TM3130BitsCnt=0;  TM3130BitsCnt<99; TM3130BitsCnt++ )
    {
        TM3130_DIN = 0;
    }

    {
        for(TM3130ChipCnt=1; TM3130ChipCnt<=3; TM3130ChipCnt++)                 //耗时500us
        {
            switch (TM3130ChipCnt)                                              //asm("nop");
            {
                case 1:
                    videoRamOvenA.LEDnum[3]=LED_SEG_TAB[8];  //数码管1 0-15-P   videoBufOvenA[3]
                    videoRamOvenA.LEDnum[1]=LED_SEG_TAB[8];  //数码管2          videoBufOvenA[1]
                    videoRamOvenA.LEDnum[0]=LED_SEG_TAB[8];  //数码管3 00～99   videoBufOvenA[0]
                    videoRamOvenA.LEDnum[2]=LED_SEG_TAB[8];  //数码管4          videoBufOvenA[2]
                    bit32Cache= videoRamOvenA.V32bits;
                break;

                case 2:
                    videoRamOvenB.LEDnum[3]=LED_SEG_TAB[8];  //数码管1 0-15-P   videoBufOvenA[3]
                    videoRamOvenB.LEDnum[1]=LED_SEG_TAB[8];  //数码管2          videoBufOvenA[1]
                    videoRamOvenB.LEDnum[0]=LED_SEG_TAB[8];  //数码管3 00～99   videoBufOvenA[0]
                    videoRamOvenB.LEDnum[2]=LED_SEG_TAB[8];  //数码管4          videoBufOvenA[2]
                    bit32Cache= videoRamOvenB.V32bits;
                break;

                case 3:
                    videoRamOvenC.LEDnum[3]=LED_SEG_TAB[8];  //数码管1 0-15-P   videoBufOvenA[3]
                    videoRamOvenC.LEDnum[1]=LED_SEG_TAB[8];  //数码管2          videoBufOvenA[1]
                    videoRamOvenC.LEDnum[0]=LED_SEG_TAB[8];  //数码管3 00～99   videoBufOvenA[0]
                    videoRamOvenC.LEDnum[2]=LED_SEG_TAB[8];  //数码管4          videoBufOvenA[2]
                    bit32Cache= videoRamOvenC.V32bits;
                break;
                
            }//switch (TM3130ChipCnt)

            for(TM3130BitsCnt=0; TM3130BitsCnt<32; TM3130BitsCnt++ )
            {
                if(bit32Cache&0x80000000)
                {
                    TM3130_DIN = 1;     //send bit1
                    TM3130_DIN = 1;     //send bit1
                    //-------------
                    TM3130_DIN = 1;
                    TM3130_DIN = 1;
                    TM3130_DIN = 1;
                    TM3130_DIN = 1;
                    //-------------
                    TM3130_DIN = 0;
                    TM3130_DIN = 0;
                }
                else
                {
                    TM3130_DIN = 1;     //send bit0
                    TM3130_DIN = 1;     //send bit0
                    //-------------
                    TM3130_DIN = 0;
                    TM3130_DIN = 0;
                    //-------------
                    TM3130_DIN = 0;
                    TM3130_DIN = 0;
                    TM3130_DIN = 0;
                    TM3130_DIN = 0;
                }
                bit32Cache = (bit32Cache<<1);
                
            }//for(TM3130BitsCnt=0; TM3130BitsCnt<32; TM3130BitsCnt++ )
            
        }//for(TM3130ChipCnt=1; TM3130ChipCnt<=3; TM3130ChipCnt++)

        for(TM3130BitsCnt=0;  TM3130BitsCnt<99; TM3130BitsCnt++ )
        {
            TM3130_DIN = 0;
        }
        
    }//Just a pair of {}
    
}//>>void PowerOnLED_8888 (void);////*/



/***************************************************************************
*|^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
*| 函数名称 :   DEFINE_ISR( Name, 0x24 )  
*| 函数名称 :   void    __attribute((interrupt(0x24)))  Name ( void )
*| 功能描述 :
*| 参    数 :
*| 返(回)值 :
*|__________________________________________________________________________
*/
DEFINE_ISR( IIC_0x24, 0x24 )                
{                                           
    
    //Address Match HAAS=1(接收地址匹配)
    //SIMTOF=1(总线超时)
    
    static volatile uint8_t  u8Test=1;      //HCF=1(收发完成)   //volatile
    static volatile uint8_t  u8Buff=0;
        
    if(_simtof)                             //I2C,超时中断; 直接退出
    {
        _simtoen=1;
        _simtof=0;
        _htx=0;
        _txak=0; 
        
        //dummy read from simd to release scl line
		u8Test=_simd;                       
		u8Test=0; 
		_pa3=1;
		return;		       
    }	    
    
	if(_haas)                               //地址匹配中断
	{
        //_haas=1,address match trig interrupt
		if(_srw)
		{   //srw=1:slave in transfer mode	
			_htx=1;			
			_htx=1;                         //从机,设置为发送模式;
			u8Buff=KeyBitByte1^0xFF;
			_simd=u8Buff;                   //有按键,传输零
			u8Test=0x11;									
		}
		else
		{   //srw=0:slave in receive mode	    			
			_htx=0;  
			_txak=0;           
			
			//dummy read from simd to release scl line			
			u8Test=_simd;                   
		} 
	}
	
	else                                    //收发完成,中断
	{   
		//_haas=0,data trig interrupt
		if( (_htx) )//&& (u8Test==0x11) )   //(u8Test==0x11)    //第二字节				
		{   //htx=1:slave in write state;
		
            //rxak=1:master stop receiving next byte,master releases scl bus
			if(_rxak)
			{
			
				_htx=0;  				
				_txak=0;         	
				
				//dummy read from simd to release scl line			   									    
				u8Test=_simd;               
			}
			else
			{//rxak=0:master wants to receive next byte;					
				u8Buff=KeyBitByte2^0xFF;
				_simd=u8Buff;               //有按键,传输零
                u8Test=0x22;				
			}			
		}
		else
		{   //htx=0:slave in read state
            //dummy read from simd to release scl line   
			u8Test=_simd;                   
			
			//receive data show by pc port			
            //_pc = rx_data;	            
			_txak = 0;	
		}		
	}
	

    
    
    #if(0)
    //wmwmwmwmwmwmwmwmwmwmwmwmwmwmwmwmwmwmwm
    if(_simtof)                             //I2C, 直接退出
    {
        _simtoen=1;
        _simtof=0;
    }
	else
	{
		_nop();
		
		if(_haas)                           //地址匹配! ReadOnly
		//if(u8Test==0x00)                  //第一字节
		{

			if(_srw)                        //读取数据
			{			
				_htx=1;                     //从机,设置为发送模式;
				u8Buff=KeyBitByte1^0xFF;
				_simd=u8Buff;               //有按键,传输零
				u8Test=0x11;
		    }
		    else
		    {
				_htx=0;  
				_txak=0;           
				u8Buff=_simd;
				_simd=0xff;
				u8Test=0;	    			    	
            }			
			
		}
		
		else if((_htx)&&(u8Test==0x11))     //(u8Test==0x11)    //第二字节				
		{
			u8Test=255;
			while(_rxak)
			{
				u8Test--;
				if(u8Test==0)_rxak=0;
				_nop();					
	        }

            {
				u8Buff=KeyBitByte2^0xFF;
				_simd=u8Buff;               //有按键,传输零
                u8Test=0x22;	                            	
            }            		
        } 
        
        else
        {   
		    _htx=0;  
            _txak=0;         	
			u8Buff=_simd;
			_pa3=1;
			_simd=0xff;      
			u8Test=0;			
        }  
	}
	#endif//>>#if(0)::://////*/
		
    _nop();
    _simf=0;                        
    _nop();   	   
}

/*******************************
*|﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
*|  This is a style of lhx6sean.
*|______________________________
********************************
//*/
