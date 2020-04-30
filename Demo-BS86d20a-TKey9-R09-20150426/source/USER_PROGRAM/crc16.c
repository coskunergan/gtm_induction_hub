/***********************************************************************************************
*|﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
*| 函数名称 : void UART_CRC16_TXD ( void )       //( uint8_t *pdata, uint8_t length)
*| 功能描述 :
*| 参    数 :
*| 返(回)值 :
*|______________________________________________________________________________________________
*/
void UART_CRC16_TXD ( void )       //( uint8_t *pdata, uint8_t length)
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
        //（3）、把CRC寄存器的内容右移一位（朝低位）用0填补最高位，并检查[移出位]/[待移除位]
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
*| 函数名称 :   void UART_CRC16_RXD ( void )    //( uint8_t *pdata, uint8_t length )
*| 功能描述 :
*| 参    数 :
*| 返(回)值 :
*|______________________________________________________________________________________________
*/
void UART_CRC16_RXD ( void )                    //( uint8_t *pdata, uint8_t length )
{
    uint8_t j;
    //（1）、预置1个16位的寄存器为十六进制FFFF（即全为1），称此寄存器为CRC寄存器
    uint16_t reg_crc = 0xFFFF;

    uint8_t *pdata = (uint8_t *)&RXD_BUFFER[0];

    uint8_t length = 7;

    _nop();
    //CRC16_Check_OK = 0;

    while(length--)
    {
        _clrwdt1();
        _clrwdt2();
        //（2）、把第一个8位二进制数据（既通讯信息帧的第一个字节）与16位的CRC寄存器的
        //       低8位相异或，把结果放于CRC寄存器，高八位数据不变；
        reg_crc^=*pdata++;
        //（3）、把CRC寄存器的内容右移一位（朝低位）用0填补最高位，并检查[移出位]/[待移除位]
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
    //CRC16_Check_OK = 1;
    _nop();
    //return reg_crc;
}
//（7）、将该通讯信息帧所有字节按上述步骤计算完成后，得到的16位CRC寄存器的高、低字节进行交换；
//（8）、最后得到的CRC寄存器内容即为：CRC码。
// (9) 、以上计算步骤中的多项式A001是8005按位颠倒后的结果.


/*======================================================================
@|﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
@|  串口,参数,变量,常量,结构,数组,指针,,,etc
@|______________________________________________________________________
*/
static enum UartRxState                     //串口接收状态机
            {
                UartRx_CheckHeadCode1 = 0,  //定义变量,同时赋初值=0
                UartRx_CheckHeadCode2,
                UartRx_CheckHead_A_B_,
                UartRx_CheckHead_mhao,
                UartRx_ReceivingDatas,
                UartRx_Check_CRC_EOF_
            }   rUartRxMode = UartRx_CheckHeadCode1;

#define UART_RX_HEADCODE1   'R'
#define UART_RX_HEADCODE2   'X'
#define UART_RX_HEADCODE3   'A'             //'A' or 'B'
#define UART_RX_HEADCODE4   ':'


//4800波特率, 208us/bit, 一个字节2ms, 5个字节10ms
#define UART_RXD_ERR_TIME   11
#define UART_RXA_DAT_SIZE   11              //正常模式: 11 个字节
#define UART_RXB_DAT_SIZE   15              //测试模式接收字节数

/*
*|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
*| 函数名称 : DEFINE_ISR ( Name, 0x10 )     void    __attribute((interrupt(0x10)))  Name(void)
*| 功能描述 :
*| 参    数 :
*| 返(回)值 : TXR_RXR                       //86D20a: 0x2C      66F360: 0x10
*|______________________________________________________________________________________________
*/
DEFINE_ISR( UART_TXD_RXD, 0x2C )
{
    //USR 寄存器(只读)
    //USR PERR NF FERR OERR || RIDLE RXIF TIDLE TXIF
    //bit 3  RIDLE: 接收状态标志位  1：接收器空闲
    //Bit 1  TIDLE: 发送完成标志位  1：无数据传输

    volatile static u8 txdState;
    volatile static u8 ovenAddr;

    volatile u8 jj;
    volatile u8 kk;

    _nop();

    asm("clr wdt");
    asm("mov a, [28H]");

    ////////////////////////////////////////////////////////////////////

    if(_txif)
    {
        _txif=0;

        DataTxdIndex++;

        switch (txdState)                                   //总共发送9个字节
        {
            case 0:
            case 1:
                if(TXD_BUFFER[DataTxdIndex]=='\r')          //checkend \r0x0d
                {
                     txdState=2;
                }
                //while(_tidle==0);
                _txr_rxr=TXD_BUFFER[DataTxdIndex];          //0,1,3,,,,6,7,8
            break;

            case 2:
                if(TXD_BUFFER[DataTxdIndex]=='\n')          //checkend \n0x0A
                {
                     txdState=3;
                }
                else txdState=1;

                //while(_tidle==0);
                _txr_rxr=TXD_BUFFER[DataTxdIndex];          //0,1,3,,,,6,7,8
            break;

            case 3:
                if(TXD_BUFFER[DataTxdIndex]=='X')           //"TXA/B:",发送完,停留在此状态
                {                                           //下次发送,从这个状态,继续发送
                    txdState=1;
                    //while(_tidle==0);
                    _txr_rxr=TXD_BUFFER[DataTxdIndex];      //0,1,3,,,,6,7,8
                }
                else
                {                                   //第九个数据(DataTxdIndex=8),发完产生中断
                    //while(_tidle==0);             //DataTxdIndex++, DataTxdIndex=9
                    //_txen=0;
                    //_nop();
                    //_nop();
                    //TXDpin=1;
                    //_nop();
                    //_nop();
                    //_rxen=1;
                    //_rxif=0;
                }
            break;

        }//switch (txdState)

        if(txdState==3)
        {
            _nop();                                 //第九个数据(DataTxdIndex=8),发完产生中断
            if(DataTxdIndex>=9)                     //DataTxdIndex++, DataTxdIndex=9
            {
                //while(_tidle==0);
                _txen=0;
                _nop();
                _nop();
                TXDpin=1;
                RXDpin=1;
                _nop();
                _nop();
                _rxif=0;
                _nop();
                _nop();
                _rxen=1;
            }

        }//if(txdState==3)

    }//>{ if(_txif) }

    ////////////////////////////////////////////////////////////////////

    if(_rxif)                                               //接收中断
    {
        _rxif=0;

        volatile unsigned char tmp_rxdat;

        tmp_rxdat=_txr_rxr;

        //状态机接收数据
        switch(rUartRxMode)
        {
            //----------------------------------------------------------
            //default
            default:
            {
                _nop();
            }
            break;

            //----------------------------------------------------------
            //RX head code1 'T'
            case UartRx_CheckHeadCode1:
            {
                if(tmp_rxdat==UART_RX_HEADCODE1)            //'R'
                {
                    rUartRxMode=UartRx_CheckHeadCode2;
                    rUartRxErrTimer = UART_RXD_ERR_TIME;
                    RXD_BUFFER[0] = tmp_rxdat;
                }
            }
            break;

            ////////////////////////////////////////////////////////////
            //RX head code2 'X'
            case UartRx_CheckHeadCode2:
            {
                if(tmp_rxdat==UART_RX_HEADCODE2)            //'X'
                {
                    rUartRxMode=UartRx_CheckHead_A_B_;
                    rUartRxErrTimer = UART_RXD_ERR_TIME;
                    RXD_BUFFER[1] = tmp_rxdat;
                }else rUartRxMode=UartRx_CheckHeadCode1;
            }
            break;

            ////////////////////////////////////////////////////////////
            //RX head code2 'A or B'
            case UartRx_CheckHead_A_B_:
            {
                if((tmp_rxdat=='A')||(tmp_rxdat=='B'))      //'A' or 'B'
                {
                    rUartRxMode=UartRx_CheckHead_mhao;
                    rUartRxErrTimer = UART_RXD_ERR_TIME;
                    RXD_BUFFER[2]=tmp_rxdat;
                }else rUartRxMode=UartRx_CheckHeadCode1;
            }
            break;

            ////////////////////////////////////////////////////////////
            //RX head code2 ':'
            case UartRx_CheckHead_mhao:
            {
                if(tmp_rxdat==':')
                {
                    rUartRxMode=UartRx_ReceivingDatas;
                    rUartRxErrTimer = UART_RXD_ERR_TIME;
                    RXD_BUFFER[3]=tmp_rxdat;                //':'

                    rUartRxCnt=4;

                }else rUartRxMode=UartRx_CheckHeadCode1;
            }
            break;

            ////////////////////////////////////////////////////////////
            //RX Saving Datas
            //接收数据; 分炉头存储数据.
            case UartRx_ReceivingDatas:
            {

                RXD_BUFFER[rUartRxCnt]=tmp_rxdat;

                rUartRxErrTimer = UART_RXD_ERR_TIME;

                //正常模式, 接收11个数据!
                //倒数第二个数据,转换状态!
                if(RXD_BUFFER[2]=='A')
                {
                    if(++rUartRxCnt>=(UART_RXA_DAT_SIZE-1))
                    {
                        rUartRxMode=UartRx_Check_CRC_EOF_;
                    }
                }

                if(RXD_BUFFER[2]=='B')
                {
                    if(++rUartRxCnt>=(UART_RXB_DAT_SIZE-1))
                    {
                        rUartRxMode=UartRx_Check_CRC_EOF_;
                    }
                }
            }
            break;

            ////////////////////////////////////////////////////////////
            //RX UartRx_Check_CRC_EOF_
            case UartRx_Check_CRC_EOF_:
            {

                RXD_BUFFER[rUartRxCnt] = tmp_rxdat;

                UART_CRC16_RXD();

                _nop();
                //SystemTestMode
                //RxDataVerified
                if(SystemTestMode)
                {
                    RxDataVerified=1;
                }
                else
                {
                    if((RXD_BUFFER[7]==RXD_BUFFER[14]) && (RXD_BUFFER[8]==RXD_BUFFER[15]))
                    {
                        if((RXD_BUFFER[9]=='\r') && (RXD_BUFFER[10]=='\n'))//\0D \0A \r \n

                                RxDataVerified=1;

                        else    RxDataVerified=0;

                    }   else    RxDataVerified=0;

                }

                if(RxDataVerified)
                {
                    //提取地址数据,并,保存共10个数据
                    ovenAddr=(RXD_BUFFER[4]&_1100_0000);
                    jj=0;
                    kk=4;
                    switch (ovenAddr)
                    {
                        //面板炉头 CA | BD
                        //地址索引 31 | 24

                        //功率主板 (L)bit7:=0;  (R)bit7:=1
                        //控制面板 (L)bit6:=1;  (R)bit6:=0

                        //地址分配面板(右)Left  0xC0(大), 0x40(小)
                        //地址分配面板(右)Right 0x80(大), 0x00(三)

                        //识别炉头地址, 保存 10 个数据, RXD_BUFFER[4...14]
                        //注意三头炉,第三个炉头地址固定==0x00;
                        //三头炉和四头炉的地址序列,在C,D,炉头正好相反

                        //1234=ovenABCD[0,1,2,3]=ABCD, 注意和丝印的ABCD不同
                        //--------------------------------------------------
                        case 0x40:                      //内部炉头 C-A::B-D
                        {
                            for(kk=4; kk<14; kk++)
                            {
                                ovenABCD[0][jj]=RXD_BUFFER[kk];
                                jj++;
                            }
                            ovens.comm_error[1]=0;      //'F1'
                        }
                        break;

                        //--------------------------------------------------
                        case 0x80:                      //内部炉头 C-A::B-D
                        {

                            for(kk=4; kk<14; kk++)
                            {
                                ovenABCD[1][jj]=RXD_BUFFER[kk];
                                jj++;
                            }
                            ovens.comm_error[2]=0;      //'F1'
                        }
                        break;

                        //==================================================
                        case 0xC0:                      //内部炉头 C-A::B-D
                        {

                            for(kk=4; kk<14; kk++)
                            {
                                ovenABCD[2][jj]=RXD_BUFFER[kk];
                                jj++;
                            }
                            ovens.comm_error[3]=0;      //'F1'
                        }
                        break;

                        //--------------------------------------------------
                        case 0x00:                      //内部炉头 C-A::B-D
                        {

                            for(kk=4; kk<14; kk++)
                            {
                                ovenABCD[3][jj]=RXD_BUFFER[kk];
                                jj++;
                            }
                            ovens.comm_error[4]=0;      //'F1'
                        }
                        break;
                    }

                    //------------------------------------------------------
                    //数据错误计数器清零
                    //数据连接错误
                    //u8UartNoDataCnt=0;
                    //ERR_FLAG &= ~(1<<LJ_ERR);
                    {
                        bUartGetDatas=1;
                    }
                }
                else
                {
                    bUartGetDatas=0;
                }

                rUartRxMode=UartRx_CheckHeadCode1;
                rUartRxErrTimer = 0;

            }
            break;

        }//switch(rUartRxMode)

    }//if(_rxif)

    _nop();

}//DEFINE_ISR ( UART_TXD_RXD, 0x10 )


/*======================================================================
/|﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
/|  串口接收超时, 状态机重置, 从捕获头码HeadCode1开始
/|______________________________________________________________________
//*/
void UartRxdTimeOut( void )                         //接收超时, 重新开始
{
    if(rUartRxErrTimer>0)
    {
        if(--rUartRxErrTimer==0)
        {
            rUartRxMode=UartRx_CheckHeadCode1;
        }
    }
}


/*======================================================================
/|﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
/|  240ms 打包一次数据,并发送.
/|______________________________________________________________________
//*/
void package_uart_data( void )
{

    /*======================================
    static volatile u8 u8KeepWarm_last;
    static volatile u8 u8KeepWarm_curr;
    //*/

    if(_b223ms_Flag)
    {
        _b223ms_Flag=0;


        //先关?后开?
        _rxif=0;
        _rxen=0;


        //版本显示的时候,发送控制字,读取主板日期代码
        TXD_BUFFER[0]='T';
        TXD_BUFFER[1]='X';

        TXD_BUFFER[2]='A';

        TXD_BUFFER[3]=':';

        TXD_BUFFER[4]=0x0;

////////TXD_BUFFER[5] =  (uint8_t)(reg_crc>>8);
////////TXD_BUFFER[6] =  (uint8_t)(reg_crc>>0);

        TXD_BUFFER[7]='\r';     //0x0D
        TXD_BUFFER[8]='\n';     //0x0A

        switch (OvenTxdIndex)
        {
            /***********************************************************
            //炉头串口数据处理,     Hob_Oven_Pan_Pot_A,     ovenfocus==1
            //*/
            case 1:                                                 //ovenA address=0xC0
                 TXD_BUFFER[4] =0xC0;

            if(ovens.PowerLevel[1]>=15)                             //>= 15 档, 10分钟后调整功率
            {
                 if(_ovenA_20mins)
                    TXD_BUFFER[4]|= TAB_POW_A[18];                  //20分钟

            else if(_ovenA_10mins)
                    TXD_BUFFER[4]|= TAB_POW_A[17];                  //10分钟

            else    TXD_BUFFER[4]|= TAB_POW_A[ovens.PowerLevel[1]]; //ovenfocus=1

            }
            else    TXD_BUFFER[4]|= TAB_POW_A[ovens.PowerLevel[1]]; //ovenfocus=1

//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#ifndef     It_IS_DEBUG_MODE

            if(++ovens.comm_error[1]>=33) ovens.comm_error[1]=39;   //'F1'
#endif
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

            if(ovens.PowerLevel[1]>=16)
            if(ovens.PowerLevel[2]>=13)
                ovens.PowerLevel[2]=13;

            break;

            //__________________________________________________________________________________
            //||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
            //^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
            case 2:                                                 //ovenB address=0x40
                 TXD_BUFFER[4] =0x40;

            if(ovens.PowerLevel[2]>=15)                             //>= 15 档, 10分钟后调整功率
            {
                 if(_ovenB_20mins)
                    TXD_BUFFER[4]|= TAB_POW_B[18];

            else if(_ovenB_10mins)
                    TXD_BUFFER[4]|= TAB_POW_B[17];

            else    TXD_BUFFER[4]|= TAB_POW_B[ovens.PowerLevel[2]]; //ovenfocus=2

            }
            else    TXD_BUFFER[4]|= TAB_POW_B[ovens.PowerLevel[2]]; //ovenfocus=2

//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#ifndef     It_IS_DEBUG_MODE

            if(++ovens.comm_error[2]>=33) ovens.comm_error[2]=39;   //'F1'
#endif
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

            if(ovens.PowerLevel[2]>=16)
            if(ovens.PowerLevel[1]>=13)
                ovens.PowerLevel[1]=13;

            break;

            //__________________________________________________________________________________
            //||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
            //^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
            case 3:                                                 //ovenC address=0x80
                 TXD_BUFFER[4] =0x00;                               //发送D炉头,地址编码

            if(ovens.PowerLevel[3]>=15)                             //>= 15 档, 10分钟后调整功率
            {
                 if(_ovenC_20mins)
                    TXD_BUFFER[4]|= TAB_POW_C[18];

            else if(_ovenC_10mins)
                    TXD_BUFFER[4]|= TAB_POW_C[17];

            else    TXD_BUFFER[4]|= TAB_POW_C[ovens.PowerLevel[3]]; //ovenfocus=3

            }
            else    TXD_BUFFER[4]|= TAB_POW_C[ovens.PowerLevel[3]]; //ovenfocus=3

//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#ifndef     It_IS_DEBUG_MODE

            if(++ovens.comm_error[3]>=33) ovens.comm_error[3]=39;   //'F1'
#endif
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

            break;                                                  //变态三头炉, C<-->D

            //__________________________________________________________________________________
            //||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
            //^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
            case 4:                                                 //ovenD Address=0x00
                 TXD_BUFFER[4] =0x80;                               //发送C炉头,地址编码

            if(ovens.PowerLevel[4]>=14)                             //大于14档, 10分钟后调整功率
            {
                 if(_ovenD_20mins)
                    TXD_BUFFER[4]|= TAB_POW_D[18];

            else if(_ovenD_10mins)
                    TXD_BUFFER[4]|= TAB_POW_D[17];

            else    TXD_BUFFER[4]|= TAB_POW_D[ovens.PowerLevel[4]]; //ovenfocus=4

            }
            else    TXD_BUFFER[4]|= TAB_POW_D[ovens.PowerLevel[4]]; //ovenfocus=4

//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#ifndef     It_IS_DEBUG_MODE

            if(++ovens.comm_error[4]>=33) ovens.comm_error[4]=39;   //'F1'
#endif
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;

            break;                                                  //变态三头炉, C<-->D
            //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
        }

        UART_CRC16_TXD();

        TXDpin=1;
        RXDpin=1;

        asm("mov a, [28H]");
        asm("mov a, [28H]");
        asm("mov a, [28H]");

        DataTxdIndex=0;
        _txr_rxr=TXD_BUFFER[0];                     //触发发送
        _nop();
        _nop();
        _nop();
        _txen=1;

    }//>{ if(_b223ms_Flag) }

}//>{ void package_uart_data( void ) }


/*******************************
/|﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
/| Here is the end of this file.
/|______________________________
//==============================
//*/
