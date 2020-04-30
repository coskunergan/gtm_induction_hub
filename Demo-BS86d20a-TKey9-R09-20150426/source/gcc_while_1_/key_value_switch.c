

#include "..\MAIN_PROGRAM_fh0620\MAIN_PROGRAM_V10X.H"
#include "..\gcc_while_1_\typedef.H"
#include "data.h"


/***************************************************************************************
*|﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
*|  触摸通道-->按键键值
*|______________________________________________________________________________________
*/
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#ifdef      _Board_ITS664C      /// _Board_ITS664C  方板; 只有,触控版本; 没有,滑动版本
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
const uint8 KeyNum_KeyName[]    =// KeyOnOff, KeyClock, KeyChild, KeyAddup, KeyDown0
                                {// KeyBoost, KeyPan_A, KeyPan_B, KeyPan_C, KeyPan_D
                                    0x000000,
                                    //------------------
                                    0x000000,       //1
                                    0x000000,       //2
                                    0x000000,       //3
                                    0x000000,       //4
                                    0x000000,       //5
                                    0x000000,       //6
                                    KeyPan_A,       //7
                                    KeyPan_B,       //8
                                    0x000000,       //9
                                    KeyPan_C,       //10
                                    KeyPan_D,       //11
                                    0x000000,       //12
                                    0x000000,       //13
                                    0x000000,       //14
                                    KeyDown0,       //15
                                    KeyClock,       //16
                                    KeyAddup,       //17
                                    KeyBoost,       //18
                                    KeyOnOff,       //19
                                    KeyChild,       //20
                                    //==================    模版化,标准化,风格化
                                    0x000000,       //21
                                    KeyFactory,     //22    KeyMonitor[废]
                                    KeyVersion,     //23
                                    KeySetZero,     //24
                                    0x000000,       //25
                                    0x000000,       //26
                                    0x000000,       //27
                                    0x000000,       //28
                                    //-------------------
                                    0x000000,       //29
                                    KeySlide_0,     //30
                                    KeySlide_1,     //31
                                    KeySlide_2,     //32
                                    KeySlide_3,     //33
                                    KeySlide_4,     //34
                                    KeySlide_5,     //35
                                    KeySlide_6,     //36
                                    KeySlide_7,     //37
                                    KeySlide_8,     //38
                                    KeySlide_9,     //39
                                    //------------------
                                    0x000000,       //40
                                };
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#endif
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


/***************************************************************************************
;|﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
;|  触摸通道-->按键键值
;|______________________________________________________________________________________
*/
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#ifdef      _Board_ITS724C      /// 旧平台滑动机型,开机和童锁,对调;无区机型,C/D炉头,对调
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
const uint8 KeyNum_KeyName[]    =// KeyOnOff, KeyClock, KeyChild, KeyAddup, KeyDown0
                                {// KeyBoost, KeyPan_A, KeyPan_B, KeyPan_C, KeyPan_D
                                    0x000000,
                                    //------------------
                                    KeyClock,       //1
                                    KeyBoost,       //2
                                    //>>>>>>>>>>>>>>>>>>
                                    //%%%%%%%%%%%%%%%%%%
                                    KeyOnOff,       //3     滑动=KeyOnOff, 触控=KeyChild
                                    //==================    2017年,9月4日,
                                    KeyChild,       //4     滑动=KeyChild, 触控=KeyOnOff
                                    //%%%%%%%%%%%%%%%%%%
                                    //>>>>>>>>>>>>>>>>>>
                                    KeySlide_0,     //5     KeySlide_0//KeyDown0
                                    KeySlide_1,     //6
                                    KeySlide_9,     //7     KeySlide_9//KeyAddup
                                    KeySlide_7,     //8
                                    0x000000,       //9
                                    KeySlide_5,     //10
                                    KeySlide_3,     //11
                                    0x000000,       //12
                                    0x000000,       //13
                                    0x000000,       //14
                                    KeyPan_D,       //15
                                    KeyPan_C,       //16
                                    KeyPan_B,       //17
                                    KeyPan_A,       //18
                                    0x000000,       //19
                                    0x000000,       //20
                                    //--------------------------------------------------
                                    //BS86B12A-3/BS86C16A-3/BS86D20A-3,LED/LCD,A/D,TKey
                                    //● 内建 12/16/20    触控按键功能,无需增加外接元件
                                    //--------------------------------------------------
                                    0x000000,       //21
                                    KeyFactory,     //22    KeyMonitor[废]
                                    KeyVersion,     //23
                                    KeySetZero,     //24
                                    KeyLimited,     //25
                                    KeyLinkAge,     //26
                                    0x000000,       //27
                                    0x000000,       //28
                                    //--------------------------------------------------
                                    //BS66F340/BS66F350/BS66F360/BS66F370,A/D+LED, TKey
                                    //● 内建 12/20/28/36 触控按键功能,无需增加外接元件
                                    //--------------------------------------------------
                                    0x000000,       //29    KeyTmpNull_sn[空]
                                    KeySlide_0,     //30
                                    KeySlide_1,     //31
                                    KeySlide_2,     //32
                                    KeySlide_3,     //33
                                    KeySlide_4,     //34
                                    KeySlide_5,     //35
                                    KeySlide_6,     //36
                                    KeySlide_7,     //37
                                    KeySlide_8,     //38
                                    KeySlide_9,     //39
                                    //------------------
                                    0x000000,       //40    KeyTmpNull_sn[空]
                                };
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#endif
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;


#define         KeyFactory_sn       22
#define         KeyVersion_sn       23
#define         KeySetZero_sn       24
#define         KeyLimited_sn       25
#define         KeyLinkAge_sn       26

#define         KeyBridgeABsn       27
#define         KeyBridgeCDsn       28

#define         KeySlide_0_sn       30
#define         KeySlide_1_sn       31
#define         KeySlide_2_sn       32
#define         KeySlide_3_sn       33
#define         KeySlide_4_sn       34
#define         KeySlide_5_sn       35
#define         KeySlide_6_sn       36
#define         KeySlide_7_sn       37
#define         KeySlide_8_sn       38
#define         KeySlide_9_sn       39

#define         KeyTmpNull_sn       40


/***********************************************************************
;|﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
;|  历史遗留问题, 长度=10=7+3
;|______________________________________________________________________
*/

extern  unsigned char DATA_BUF[];

//temperary data RAM;

//extern  unsigned char KEY_BUF;

//asm("extern  _DATA_BUF  :BYTE");

//static volatile unsigned long keyValue  __attribute__ (( at(0x580)));


unsigned char KEY_VALUE;                //keyShift
unsigned char Key_Shift;                //keyShift
unsigned char coumpoundKey1;
unsigned char coumpoundKey2;


void SWITCHKEYVALUE ( void )            //void switchKeyValue ( void )
{
    unsigned long KeyBitMap32;
    
    #if 0
    static unsigned char keyPressedCnt;
    static unsigned char keyValue_last;
    static unsigned char keyValue_first;
    #endif

    //unsigned long u32keytemp;
    unsigned char i;
    unsigned char keyTouchNums;

    ((unsigned char *)&KeyBitMap32)[0]=DATA_BUF[0];
    ((unsigned char *)&KeyBitMap32)[1]=DATA_BUF[1];
    ((unsigned char *)&KeyBitMap32)[2]=DATA_BUF[2];
    ((unsigned char *)&KeyBitMap32)[3]=0x00;

    asm("nop");

    _nop();
    //u32keytemp = keyBitMap32;
    keyTouchNums=0;
    Key_Shift   =0;

    _nop();
    _emi=1;
    _nop();
    for ( i=0; i<32; i++)
    {
        if( (KeyBitMap32)&0x01 )
        {
            keyTouchNums++;
            if(keyTouchNums<=1) KEY_VALUE = i+1;
            else Key_Shift = i+1;
            if(keyTouchNums>=3) { KEY_VALUE = 0; Key_Shift = 0; }
        }

        KeyBitMap32 = KeyBitMap32 >> 1;
    }
    _nop();
    _emi = 1;
    _nop();

    switch(keyTouchNums)
    {
        default :
        KEY_VALUE = 0x00;
        break;

        case 1:                                     //单独按键
        KEY_VALUE =  KeyNum_KeyName[KEY_VALUE];
        break;

        case 2:                                     //组合按键
        _nop();
        coumpoundKey1 =  KeyNum_KeyName[KEY_VALUE];
        coumpoundKey2 =  KeyNum_KeyName[Key_Shift];
        _nop();
        KEY_VALUE = 0x00;
        _nop();
        switch(coumpoundKey1)
        {
            default:
            _nop();
            KEY_VALUE = 0x00;
            _nop();
            break;

            //----------------------------------------------------------
            //联动对码              KeyPan_D <||> KeyPan_A = KeyLinkAge
            case KeyPan_D:
            {
                if(coumpoundKey2==KeyPan_A)
                KEY_VALUE = KeyNum_KeyName[KeyLinkAge_sn];
            }
            break;

            //----------------------------------------------------------
            //工厂模式              KeyClock <||> KeyPan_B = KeyFactory
            case KeyClock:
            {
                if(coumpoundKey2==KeyPan_B)
                KEY_VALUE = KeyNum_KeyName[KeyFactory_sn];

            //限制功率              (KeyClock || KeyPan_A) = KeyLimited
                if(coumpoundKey2==KeyPan_A)
                KEY_VALUE = KeyNum_KeyName[KeyLimited_sn];
            }
            break;

            //----------------------------------------------------------
            //版本显示              (KeyPan_A || KeyPan_D) = KeyVersion
            case KeyPan_A:
            {
                if(coumpoundKey2==KeyPan_B)
                KEY_VALUE = KeyNum_KeyName[KeyTmpNull_sn];  //版本显示
            }
            break;

            case KeyPan_B:
            {
                if(coumpoundKey2==KeyPan_A)
                KEY_VALUE = KeyNum_KeyName[KeyTmpNull_sn];  //版本显示
            }
            break;

            //----------------------------------------------------------
            //按键清零              (KeyDown0 || KeyAddup) = KeySetZero
            //版本显示              (KeyDown0 || KeyAddup) = KeyVersion
            case KeyDown0:
            {
                if(coumpoundKey2==KeyAddup)
                KEY_VALUE = KeyNum_KeyName[KeySetZero_sn];


            //滑动按键              KeyDown0 || KeySlide_1 = KeySlide_1
                if(coumpoundKey2==KeySlide_1)
                KEY_VALUE = KeyNum_KeyName[KeySlide_1_sn];
            }
            break;

            //***********************************************************
            //按键清零              (KeyDown0 || KeyAddup) = KeySetZero
            case KeyAddup:
            {//KeySlide_9||KeySlide_0

                if(coumpoundKey2==KeyDown0)
                KEY_VALUE = KeyNum_KeyName[KeySetZero_sn];
                //else KEY_VALUE = 0x00;

            //滑动按键              KeySlide_9 | KeySlide_7 = KeySlide_8
                if(coumpoundKey2==KeySlide_7)
                KEY_VALUE = KeyNum_KeyName[KeySlide_8_sn];
            }
            break;
            //*/

            /***********************************************************
            滑动机型,档位按键,组合方法
            //*/
            //----------------------------------------------------------
            //滑动按键              KeySlide_1 | KeySlide_3 = KeySlide_2
            case KeySlide_1:
            {
                if(coumpoundKey2==KeySlide_3)
                KEY_VALUE = KeyNum_KeyName[KeySlide_2_sn];
            }
            break;

            //----------------------------------------------------------
            //滑动按键              KeySlide_3 | KeySlide_5 = KeySlide_4
            case KeySlide_5:
            {
                if(coumpoundKey2==KeySlide_3)
                KEY_VALUE = KeyNum_KeyName[KeySlide_4_sn];
            }
            break;

            //----------------------------------------------------------
            //滑动按键              KeySlide_5 | KeySlide_7 = KeySlide_6
            case KeySlide_7:
            {
                if(coumpoundKey2==KeySlide_5)
                KEY_VALUE = KeyNum_KeyName[KeySlide_6_sn];
            }
            break;

        }
        break;

    }

    asm("nop");

//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#if 0
    if( (KEY_VALUE)&&(!keyPressedCnt) )
    {
        keyValue_first=KEY_VALUE;
        keyPressedCnt++;
        KEY_VALUE = 0x00;
    }

    else if(KEY_VALUE)
    {
        keyValue_last=KEY_VALUE;
        keyPressedCnt++;
        if((keyValue_last==keyValue_first)&&(keyPressedCnt>=1))
            KEY_VALUE=keyValue_last;
        else
            KEY_VALUE = 0x00;
    }

    else
    {
        KEY_VALUE = 0x00;
        keyPressedCnt=0;
    }
#endif
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

}


/***********************************************************************
*|﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
*|  关机状态下B键和TIME键同时按3s，进入测试模式。
*|______________________________________________________________________
****************************************
KEY_DO5:        MOV     A,KEY_BUF       ;复合键-->测试模式
                XOR     A,00000001B
                SNZ     Z
                JMP     KEY_Do_END
                MOV     A,KEY_BUF1      ;复合键-->测试模式
                XOR     A,00010000B
                SNZ     Z
                JMP     KEY_Do_END
;---------------------------------------
//*/



void TIME_POWER_DOWN (void )            //run@1分钟
{

    if(++A_10_20_Minute == 10) A_10min_Flag = 1;
    if(++B_10_20_Minute == 10) B_10min_Flag = 1;
    if(++C_10_20_Minute == 10) C_10min_Flag = 1;
    if(++D_10_20_Minute == 10) D_10min_Flag = 1;

    if( A_10_20_Minute >= 20 )
    {
        A_10min_Flag = 0;
        A_20min_Flag = 1;
        A_10_20_Minute = 88;
    }

    if( B_10_20_Minute >= 20 )
    {
        B_10min_Flag = 0;
        B_20min_Flag = 1;
        B_10_20_Minute = 88;
    }

    if( C_10_20_Minute >= 20 )
    {
        C_10min_Flag = 0;
        C_20min_Flag = 1;
        C_10_20_Minute = 88;
    }

    if( D_10_20_Minute >= 20 )
    {
        D_10min_Flag = 0;
        D_20min_Flag = 1;
        D_10_20_Minute = 88;
    }

}


/***********************************************************************************************
*|﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
*| UART_CRC16_TXD(vid)  预置1个16位的寄存器为十六进制FFFF（即全为1），称此寄存器为CRC寄存器
*|______________________________________________________________________________________________
*/
void UART_CRC16_TXD ( void )            //( uint8_t *pdata, uint8_t length)
{
    uint8_t j;
    //（1）、预置1个16位的寄存器为十六进制FFFF（即全为1），称此寄存器为CRC寄存器
    uint16_t reg_crc = 0xFFFF;

    uint8_t *pData = (uint8_t *)&TXD_BUFFER[0];

    uint8_t length = 5;

    _nop();

    while(length--)
    {
        _clrwdt1();
        _clrwdt2();
        //（2）、把第一个8位二进制数据（既通讯信息帧的第一个字节）与16位的CRC寄存器的
        //       低8位相异或，把结果放于CRC寄存器，高八位数据不变；
        reg_crc^=*pData++;
        //（3）、把CRC寄存器的内容右移一位（朝低位）用0填补最高位，并检查[移出位]/[待移出位]
        for(j=0;j<8;j++)
        {
            //（4）、如果移出位为0：重复第3步（再次右移一位）
            //       如果移出位为1，CRC寄存器与多生成多项式A001进行异或；
            if(reg_crc&0x01)
                reg_crc=(reg_crc>>1)^0xA001;    //0x8005
            else
                reg_crc=reg_crc>>1;
            //（5）、重复步骤3和4，直到右移8次，这样整个8位数据全部进行了处理；
        }
            //（6）、重复步骤2到步骤5，进行通讯信息帧下一个字节的处理；
    }
    TXD_BUFFER[5] =  (uint8_t)(reg_crc>>8);
    TXD_BUFFER[6] =  (uint8_t)(reg_crc>>0);
    _nop();
    //return reg_crc;
}
//（7）、将该通讯信息帧所有字节按上述步骤计算完成后，得到的16位CRC寄存器的高、低字节进行交换；
//（8）、最后得到的CRC寄存器内容即为：CRC码。
// (9) 、以上计算步骤中的多项式A001是8005按位颠倒后的结果.


/***********************************************************************************************
*|﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
*| UART_CRC16_RXD(vid)  预置1个16位的寄存器为十六进制FFFF（即全为1），称此寄存器为CRC寄存器
*|______________________________________________________________________________________________
*/
void UART_CRC16_RXD ( void )            //( uint8_t *pdata, uint8_t length)
{
    uint8_t j;
    //（1）、预置1个16位的寄存器为十六进制FFFF（即全为1），称此寄存器为CRC寄存器
    uint16_t reg_crc = 0xFFFF;

    uint8_t *pdata = (uint8_t *)&RXD_BUFFER[0];

    uint8_t length = 7;

    _nop();
    CRC16_Check_OK = 0;

    while(length--)
    {
        _clrwdt1();
        _clrwdt2();
        //（2）、把第一个8位二进制数据（既通讯信息帧的第一个字节）与16位的CRC寄存器的
        //       低8位相异或，把结果放于CRC寄存器，高八位数据不变；
        reg_crc^=*pdata++;
        //（3）、把CRC寄存器的内容右移一位（朝低位）用0填补最高位，并检查[移出位]/[待移出位]
        for(j=0;j<8;j++)
        {
            //（4）、如果移出位为0：重复第3步（再次右移一位）
            //       如果移出位为1，CRC寄存器与多生成多项式A001进行异或；
            if(reg_crc&0x01)
                reg_crc=(reg_crc>>1)^0xA001;    //0x8005
            else
                reg_crc=reg_crc>>1;
            //（5）、重复步骤3和4，直到右移8次，这样整个8位数据全部进行了处理；
        }
            //（6）、重复步骤2到步骤5，进行通讯信息帧下一个字节的处理；
    }
    RXD_BUFFER[14] =  (uint8_t)(reg_crc>>8);
    RXD_BUFFER[15] =  (uint8_t)(reg_crc>>0);

    if( (RXD_BUFFER[7]==RXD_BUFFER[14])&&(RXD_BUFFER[8]==RXD_BUFFER[15]) )
    CRC16_Check_OK = 1;
    _nop();
    //return reg_crc;
}
//（7）、将该通讯信息帧所有字节按上述步骤计算完成后，得到的16位CRC寄存器的高、低字节进行交换
//（8）、最后得到的CRC寄存器内容即为：CRC码。
// (9) 、以上计算步骤中的多项式A001是8005按位颠倒后的结果.

//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
//{}
//*/