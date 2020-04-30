//______________________________________________________________________________________________
//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
//^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
//使用 AT89S52 单片机读取 XW12A 程序
//==============================================================================================
#define     SDA         _pb0
#define     SCL         _pb1

#define     SDA_R       _pf5
#define     SCL_R       _pf3

#define     errIO_L     _pe5            //指示通信过程有问题
#define     errIO_R     _pe0            //指示通信过程有问题

#define     CON_ADDR    0x85            //{A[6:0] + RWB}=81H; ASEL 高/0x89; 低/0x85; 悬空/0x81


//______________________________________________________________________________________________
//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
//^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
unsigned int getTK12_Left( void )
{
    volatile uint8_t  jj;
    volatile uint8_t  addr;
    volatile uint8_t  bitnum;
    volatile u16 key2byte;
    //bit          bit_temp;

    _emi=0;                             //屏蔽全局中断
    addr=CON_ADDR;
    key2byte=0xffff;
                                        //when SCL=1; SDA 下降沿开始数据传送; 上升沿停止数据传输
                                        //when SCL=0; SDA 改变状态产生新数据; SCL上升沿数据有效
    SCL=0;
    for(jj=0; jj<11; jj++){;}           //延时
    SDA=1;
    for(jj=0; jj<11; jj++){;}           //延时
    SCL=1;
    for(jj=0; jj<11; jj++){;}           //延时
    SDA=0;                              //拉低  SDA  端口送出  START  信号

    for(jj=0; jj<11; jj++){;}           //延时

    for(bitnum=0; bitnum<8; bitnum++)   //发送  8  位地址字节  (A[6:0]+RWB)
    {
        SCL=0;                          //SCL=0; 准备数据; 高位先发
        //temp=addr&0x80;
        if(addr&0x80)
            SDA=1;
        else
            SDA=0;

        addr=addr<<1;                   //高位先发,左移<<

        for(jj=0; jj<11; jj++){;}       //延时

        SCL=1;                          //上升沿,数据有效

        for(jj=0; jj<11; jj++){;}

        SCL=0;                          //SCL=0; 准备数据
    }

    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK

    SDA=1;                              //释放  SDA  端口,将  SDA  设置为输入端口
    _pbc0=1;

    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK

    SCL=0;
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    SCL=1;
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    //bit_temp=SDA;
    if(SDA)                             //读ack  回应
    errIO_L=0;                          //ack    信号没有读到，指示通信有误

                                        //读  16 位按键数据字节(D[15:0])
    for(bitnum=0; bitnum<16; bitnum++)
    {
        SCL=0;
        for(jj=0; jj<11; jj++){;}       //SCL=0, wait data  changing
        SCL=1;
        for(jj=0; jj<5;  jj++){;}       //SCL=0, read data  prepared
        //bit_temp=SDA;
        if(SDA)                         //key2byte=0xffff
        {
            key2byte=key2byte>>1;       //先发出来的是D0...D11...D15
            key2byte=key2byte|0x8000;
        }
        else
        {
            key2byte=key2byte>>1;       //低电平,有按键
        }
        SCL=0;
    }
        SCL=0;

    _pbc0=0;
    for(jj=0; jj<11; jj++){;}
    SDA=1;
    for(jj=0; jj<11; jj++){;}
    SCL=1;                              //发送  NACK  信号
    for(jj=0; jj<11; jj++){;}

    SCL=0;
    _nop();                             //准备发送停止信号
    _nop();
    _nop();
    _nop();
    SDA=0;
    for(jj=0; jj<11; jj++){;}
    SCL=1;
    for(jj=0; jj<11; jj++){;}
    SDA=1;                              //when SCL=1; SDA上升沿,停止信号

    key2byte=key2byte^0xffff;           //低电平有按键

    _emi=1;                             //全局中断使能

    return(key2byte);
}
//______________________________________________________________________________________________
//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
//^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
unsigned int getTK12_Right( void )      //右侧ovenD 触摸按键读取
{
    volatile uint8_t  jj;
    volatile uint8_t  addr;
    volatile uint8_t  bitnum;
    volatile u16 key2byte;
    //bit          bit_temp;

    _emi=0;                             //屏蔽全局中断
    addr=CON_ADDR;
    key2byte=0xffff;
                                        //when SCL=1; SDA 下降沿开始数据传送; 上升沿停止数据传输
                                        //when SCL=0; SDA 改变状态产生新数据; SCL上升沿数据有效
    SCL_R=0;
    for(jj=0; jj<11; jj++){;}
    SDA_R=1;
    for(jj=0; jj<11; jj++){;}
    SCL_R=1;
    for(jj=0; jj<11; jj++){;}
    SDA_R=0;                            //拉低  SDA  端口送出  START  信号
    for(jj=0; jj<11; jj++){;}

    for(bitnum=0; bitnum<8; bitnum++)   //发送  8  位地址字节  (A[6:0]+RWB)
    {
        SCL_R=0;                        //SCL=0; 准备数据; 高位先发
        //temp=addr&0x80;
        if(addr&0x80)
            SDA_R=1;
        else
            SDA_R=0;
        addr=addr<<1;                   //高位先发,左移<<
        for(jj=0; jj<11; jj++){;}
        SCL_R=1;                        //上升沿,数据有效
        for(jj=0; jj<11; jj++){;}
        SCL_R=0;                        //SCL=0; 准备数据
    }

    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK

    SDA_R=1;                            //释放  SDA  端口,将  SDA  设置为输入端口
    _pfc5=1;

    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    SCL_R=0;
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    SCL_R=1;
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    _nop();                             //上升沿读取 ACK
    //bit_temp=SDA;
    if(SDA_R)                           //读ack  回应
    errIO_R=0;                          //ack    信号没有读到，指示通信有误

                                        //读  16 位按键数据字节(D[15:0])
    for(bitnum=0; bitnum<16; bitnum++)
    {
        SCL_R=0;
        for(jj=0; jj<11; jj++){;}       //SCL=0, wait data  changing
        SCL_R=1;
        for(jj=0; jj<5;  jj++){;}       //SCL=1, read data  prepared
        //bit_temp=SDA;
        if(SDA_R)                       //key2byte=0xffff
        {
            key2byte=key2byte>>1;       //先发出来的是D0...D11...D15
            key2byte=key2byte|0x8000;
        }
        else
        {
            key2byte=key2byte>>1;       //低电平,有按键
        }
        SCL_R=0;
    }
        SCL_R=0;

    _pfc5=0;                            //SDA 设置为输出IO
    for(jj=0; jj<11; jj++){;}

    SDA_R=1;
    for(jj=0; jj<11; jj++){;}
    SCL_R=1;
    for(jj=0; jj<11; jj++){;}           //发送  NACK  信号

    SCL_R=0;
    _nop();                             //准备发送停止信号
    _nop();
    _nop();
    _nop();
    SDA_R=0;
    for(jj=0; jj<11; jj++){;}
    SCL_R=1;
    for(jj=0; jj<11; jj++){;}
    SDA_R=1;                            //when SCL=1; SDA上升沿,停止信号

    key2byte=key2byte^0xffff;           //低电平有按键

    _emi=1;                             //全局中断使能

    return(key2byte);
}