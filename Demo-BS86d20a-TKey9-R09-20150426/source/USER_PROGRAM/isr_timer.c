/***********************************************************************************************
*|^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
*| 函数名称 : DEFINE_ISR( CTM0_P, 0x14 )    void    __attribute((interrupt(0x14)))  CTM0_P(void)
*| 函数名称 : DEFINE_ISR( PTM2_P, 0x38 )    void    __attribute((interrupt(0x38)))  PTM2_P(void)
*| 功能描述 : CTM0_P: 230uS...270uS 4Khz    蜂鸣器驱动;
*| 参    数 : PTM2_P: 1ms           1Khz    风扇PWM调速
*| 返(回)值 : 中断有抖动
*|______________________________________________________________________________________________
*/
void fake_isr_1ms( void )                   //1ms/86d20a    10ms/66f360
{
    static u8 flick_1ms;                    //null, 原来250us中断时候,累加到1ms

    static u8 addto10ms;

    static u8 addto60s_0;                   //闹钟
    static u8 addto60s_1;                   //炉头A counter second to minute
    static u8 addto60s_2;                   //炉头B
    static u8 addto60s_3;                   //炉头C
    static u8 addto60s_4;                   //炉头D

//  static u8 fick_work_A;
//  static u8 fick_work_B;
//  static u8 fick_work_C;

    volatile u16 TstDefaultTMR;
    volatile u8  jj;

//==============================================================================================
/*
#ifdef  _BS86D20A_                          //`_BS86D20A_   `_BS66F360_

        _ctma0f =   0;                      //86D20a
        _ctmp0f =   0;

        _ptma2f =   0;                      //86D20A
        _ptmp2f =   0;
#endif

#ifdef  _BS66F360_                          //`_BS86D20A_   `_BS66F360_
        _ctm0af =   0;                      //66F360
        _ctm0pf =   0;
#endif
*/
//==============================================================================================
    #if 0
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
    //if( (KeyInOperationHold>0)&&(focusClock<4) )    //调节档位,亮度调整;
    {
        if(shift_num==0)                    //ovenC
        {
            PWM_A++;
            if(PWM_A>=pwm_bur[0])
            {
                COM2=1;
            }
        }

        if(shift_num==1)                    //ovenB
        {
            PWM_B++;
            if(PWM_B>=pwm_bur[1])
            {
                COM3=1;
            }
        }

        if(shift_num==2)                    //ovenA
        {
            PWM_C++;
            if(PWM_C>=pwm_bur[2])
            {
                COM4=1;
            }
        }
    }
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
    #endif
//==============================================================================================

    flick_1ms^=1;                           //Just for  warrion

/***********************************************************************************************
*|^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
*|时间基准: 10ms
*|______________________________________________________________________________________________
*/
////////(10ms)----------------------(1ms...10ms)------------------------------------------------
#ifdef  _BS86D20A_

    if(++addto10ms>=10)                             //定时中断:     1ms/86d20a      10ms/66f360

#endif
////////(10ms)----------------------(1ms...10ms)------------------------------------------------
    {

#ifdef  _BS86D20A_
        addto10ms=0;
#endif

#ifdef  _BS66F360_
        addto10ms^=1;
#endif

    ////(10ms)----------------------(10ms)------------------------------------------------------

        if(BeepXms>0)
        {
            BeepXms--;
            BEEP_ON;
        }
        else
        {
            BEEP_OFF;
        }

        if(_bKeyAbnormal)                           //DATA_RAM1.bits.__Flag8
        {
            a_muber[10]++;                          //Er03 显示方法, 废弃不用
        }

		////////(10ms)----------------------(10ms)----------------------------------------------
		////////////////////////////////////////////////////////////////////////////////////////
		//^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
		//  add 10ms to 1s; 从10ms 累加到1s                 //时间基准统一为: 10ms
		//______________________________________________________________________________________
		////////////////////////////////////////////////////////////////////////////////////////
		////////(10ms)----------------------(10ms)----------------------------------------------

        if(++addto1s>=98)                           //时间基准,调整; 最小计时单位10ms
        {
            addto1s=0;

            bSystemPowerUp=1;                       //上电显示

            TestPin ^=1;

            _1s_flipflop ^=1;
            if(_1s_flipflop)
            {
                _2s_flipflop=1;
            }


        ////(1s)----------------------------(1秒)-----------------------------------------------

            if(KeyinProcessClock==0)                        //时钟操作中...时钟暂停.
            {
                //if((TM_timer[0]>0)||(TM_timer[1]>0)||(TM_timer[2]>0))     只有闹钟,不工作.....
                {
                    if(ovens.TimerClock[0]>0)               //定时提醒,闹钟,默认定时
                    {
                        if(addto60s_0++>=60)                //@1s  先比较,后增加: 0~60
                        {
                            addto60s_0=0;
                            if(--ovens.TimerClock[0]==0)
                            {
                                u8Beep_30s=30;              //闹钟到了, 提醒并蜂鸣 30 秒
                                ovens.PowerLevel[0]=0;
                                ovenfocus=0;                //ovenfocus=T=0
                            }
                        }
                    }

                    if(ovens.TimerClock[1]>0)               //定时(--)ovenA
                    {
                        if(addto60s_1++>=60)                //@1s
                        {
                            addto60s_1=0;
                            if(--ovens.TimerClock[1]==0)
                            {
                                u8Beep_30s=30;
                                ovens.PowerLevel[1]=0;
                                ovenfocus=1;                //ovenfocus=A=1
                            }
                        }
                    }

                    if(ovens.TimerClock[2]>0)               //定时(--)ovenB
                    {
                        if(addto60s_2++>=60)                //@1s
                        {
                            addto60s_2=0;
                            if(--ovens.TimerClock[2]==0)
                            {
                                u8Beep_30s=30;
                                ovens.PowerLevel[2]=0;
                                ovenfocus=2;                //ovenfocus=B=2
                            }
                        }
                    }


                    if(ovens.TimerClock[3]>0)               //定时(--)ovenC
                    {
                        if(addto60s_3++>=60)                //@1s
                        {
                            addto60s_3=0;
                            if(--ovens.TimerClock[3]==0)
                            {
                                u8Beep_30s=30;
                                ovens.PowerLevel[3]=0;
                                ovenfocus=3;                //ovenfocus=C=3
                            }
                        }
                    }

                    if(ovens.TimerClock[4]>0)               //闹钟(--)
                    {
                        if(addto60s_4++>=60)                //(1s)
                        {
                            addto60s_4=0;
                            if(--ovens.TimerClock[4]==0)    //Clock; Alarm;
                            {
                                u8Beep_30s=30;
                                ovens.PowerLevel[4]=0;
                                ovenfocus=0;                //ovenfocus=T=0  闹钟到了, 闹钟=?
                            }
                        }
                    }
                }

            }//if(KeyinProcessClock==0)

        ////(1s)----------------------------(1秒)-----------------------------------------------

            jj=TstDefaultTMR=0;
            while(jj<4)
            {
                TstDefaultTMR|=ovens.DefaultTMR[jj];
                jj++;
            }

            if( TstDefaultTMR >0 )                          //默认工作时间,自动关机/停机
            {
                if(ovens.DefaultTMR[1]>0)
                {
                    //if(fick_work_A++>=60)
                    {
                        //fick_work_A=0;
                        if(--ovens.DefaultTMR[1]==0)ovens.PowerLevel[1]=0;
                    }
                }

                if(ovens.DefaultTMR[2]>0)
                {
                    //if(fick_work_B++>=60)
                    {
                        //fick_work_B=0;
                        if(--ovens.DefaultTMR[2]==0)ovens.PowerLevel[2]=0;
                    }
                }

                if(ovens.DefaultTMR[3]>0)
                {
                    //if(fick_work_C++>=60)
                    {
                        //fick_work_C=0;
                        if(--ovens.DefaultTMR[3]==0)ovens.PowerLevel[3]=0;
                    }
                }

                jj=TstDefaultTMR=0;
                while(jj<4)
                {
                    TstDefaultTMR|=ovens.DefaultTMR[jj];
                    jj++;
                }

                if(TstDefaultTMR==0)
                {
                    BeepXms=BEEP_999MS;                     //默认定时关机 TstDefaultTMR=0
                    SystemActivity=0;                       //默认定时关机 TstDefaultTMR=0
                }
            }

        ////(1s)----------------------------(1秒)-----------------------------------------------

        }///(1s)

    }//if(++addto10ms>=10) {1ms/86d20a}  {10ms/66f360}

}//void fake_isr_1ms( void )


/***********************************************************************************************
*|^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
*| 函数名称 :   void dislay(u8 muber[])
*| 功能描述 :   数码管扫描
*| 参    数 :
*| 返(回)值 :
*|______________________________________________________________________________________________
*/
//==============================================================================================
#if 0
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
void dislay(u8 muber[])
{
    COM1=0;
    COM2=0;
    COM3=0;
    COM4=0;
    COM5=0;
    COM6=0;

    if(shift_num==0)
    {
        duan=LED_SEG_TAB[muber[0]]&abcde_dian[0];   //没有用,ovenC

//        if(KeyInOperationHold>0)
//            {PWM_A=0;}
//        else COM2=1;
    }

    if(shift_num==1)
    {
        duan=LED_SEG_TAB[muber[1]]&abcde_dian[1];   //ovenB

//        if(KeyInOperationHold>0)                  //按键操作中...
//            {PWM_B=0;}
//        else COM3=1;
    }

    if(shift_num==2)
    {
        duan=LED_SEG_TAB[muber[2]]&abcde_dian[2];   //ovenA

//        if(KeyInOperationHold>0)
//            {PWM_C=0;}
//        else COM4=1;
    }

    if(shift_num==3)
    {
        duan=LED_SEG_TAB[muber[4]];                 //Clock2
        COM5=1;
    }

    if(shift_num==4)
    {
        duan=LED_SEG_TAB[muber[5]];                 //Clock1
        COM6=1;
    }
}
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#endif
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~


/***********************************************************************************************
*|^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
*| 函数名称 :   DEFINE_ISR( Name, 0x18 )    void    __attribute((interrupt(0x18)))  Name( void )
*| 功能描述 :
*| 参    数 :   86d20A(PTM1_P)    66f360(CTM1_A)   66f360(_STM_A)
*| 参    数 :
*| 返(回)值 :   TM1652 发送时间占用3ms, 系统时间基准设定为大于3倍;  由原来的1ms, 改为10ms中断!
*|______________________________________________________________________________________________
*/
DEFINE_ISR( PTM1_P_86__STM_A_66, 0x18 )     //时基中断有抖动
{
    static  u8  _2ms;
    static  u8  addto10ms;
    static  u8  addto90ms;
    static  u8  addto100ms;
    static  u8  addto239ms;                 //串口数据发送,间隔220~240ms

    volatile u8 jj;
    volatile u8 PowerTest;
    volatile u8 StateTest;

//==============================================================================================
#ifdef  _BS86D20A_                          //`_BS86D20A_   `_BS66F360_
        _ptma1f=0;                          //86d20A(PTM1_P)
        _ptmp1f=0;
#endif

#ifdef  _BS66F360_                          //`_BS86D20A_   `_BS66F360_
        _ctm1af=0;                          //66f360(CTM1_A)
        _ctm1pf=0;

        _stmaf =0;                          //66f360(_STM_A)
        _stmpf =0;
#endif
//==============================================================================================

        _2ms^=1;

        _bFakeIsr1ms=1;

        //UartRxdTimeOut();                   //串口接收,超时!  1ms/86d20a    10ms/66f360

        TestPin^=1;

//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#ifdef  _BS86D20A_                          //`_BS86D20A_   `_BS66F360_

        addto100ms^=1;                      //消除警告
#endif

#ifdef  _BS66F360_                          //`_BS86D20A_   `_BS66F360_
        if(SystemBridgeAC)
        {
            ovens.PowerLevel[3]=ovens.PowerLevel[1];
            ovens.Thermostat[3]=0;
            ovens.Thermostat[1]=0;
        }

        if(SystemBridgeBD)
        {
            ovens.PowerLevel[4]=ovens.PowerLevel[2];
            ovens.Thermostat[4]=0;
            ovens.Thermostat[2]=0;
        }

        if(++addto100ms>=5)
        {
            addto100ms=0;                   //滑动触发
            if(KeySlideXX>=0xA0)
            _bKeySlideFlag=1;               //滑动触发

        }
#endif
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
//______________________________________________________________________________________________
//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
//^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
//  if(++_2ms>=2)                           //2ms
//  {
//      _2ms=0;
//
//      PWM_A=PWM_B=PWM_C=0;
//
//      if(++shift_num>=5) shift_num = 0;   //0,1,2,3,4
//
//      //dislay(led_number);
//  }
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~



/***********************************************************************************************
*|^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
*|时间基准: 10ms
*|______________________________________________________________________________________________
*/
////////(10ms)----------------------(1ms...10ms)------------------------------------------------
#ifdef  _BS86D20A_

    if(++addto10ms>=10)                             //定时中断:     1ms/86d20a      10ms/66f360

#endif
////////(10ms)----------------------(1ms...10ms)------------------------------------------------
    {

#ifdef  _BS86D20A_
        addto10ms=0;
#endif

#ifdef  _BS66F360_
        addto10ms^=1;
#endif

    ////(10ms)----------------------(10ms...90ms)-----------------------------------------------

        if(++addto90ms>=9)                          //
        {
            addto90ms=0;
            _89ms_triggle=1;

        }

    ////(10ms)----------------------(10ms...240ms)----------------------------------------------

        if(++addto239ms>=24)                        //240ms 串口数据发送周期; 后加加,则为250ms
        {
            addto239ms=0;
            _b223ms_Flag=1;
            if(++OvenTxdIndex>=5) OvenTxdIndex=1;   //1, 2, 3, 4, 1(5)-->(1)
        }

    ////(10ms)----------------------(10ms)----------长按开机------------------------------------

        if(u8LongKeyCnt[1]>0)
        {
            if(--u8LongKeyCnt[1]==0)                //按键开机  KeyOnOff(总) ovenA(单独)
            {
                ovenfocus = 1;

                if(SystemActivity==0)               //按键开机  ovenA=1
                {                                   //PowerOnStatus SystemActivity
                    SystemActivity=1;
                }

                BeepXms=BEEP_300MS;
                WorkingStateOvenA=1;

                ovens.noPan_6sec[ovenfocus]=9;      //减(-)按键,设置锅具检测延时信号!
                ovens.check_oven[ovenfocus]=0;      //锅具异常,5秒钟后,给出提示!

            }
        }

    ////(10ms)----------------------(10ms)----------长按开机------------------------------------

        if(u8LongKeyCnt[2]>0)
        {
            if(--u8LongKeyCnt[2]==0)
            {
                ovenfocus = 2;

                if(SystemActivity==0)               //按键开机  ovenB=2
                {
                    SystemActivity=1;
                }

                BeepXms=BEEP_300MS;
                WorkingStateOvenB=1;
            }
        }

    ////(10ms)----------------------(10ms)----------长按开机------------------------------------

        if(u8LongKeyCnt[3]>0)
        {
            if(--u8LongKeyCnt[3]==0)
            {
                ovenfocus = 3;

                if(SystemActivity==0)               //按键开机  ovenC=3
                {
                    SystemActivity=1;
                }

                BeepXms=BEEP_300MS;
                WorkingStateOvenC=1;
            }
        }

    ////(10ms)----------------------(10ms)----------定时长按------------------------------------
    //^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
    //  实际使用中,同一时间,只有一(个/组)按键会执行长按操作!
    //__________________________________________________________________________________________
    ////(10ms)----------------------(10ms)----------定时长按------------------------------------

        if(u8LongKeyCnt[4]>0)                       //KeyClock(++)
        {
            if(--u8LongKeyCnt[4]==0)
            {
                u8LongKeyCnt[4]=33;                 //按键连发33*10ms=330ms
                _bKeyIncProLong=1;
            }
        }

    ////(10ms)----------------------(10ms)------------------------------------------------------

        if(u8LongKeyCnt[5]>0)                       //KeyClock(--)
        {
            if(--u8LongKeyCnt[5]==0)
            {
                u8LongKeyCnt[5]=33;                 //按键连发33*10ms=330ms
                _bKeyDecProLong=1;
            }
        }

    ////(10ms)----------------------(10ms)------------------------------------------------------

        if( (_2s_flipflop) && (KeyinProcessDelay==0) )
        {
            _2s_flipflop=0;                         //1s-->2s   _2s_flipflop    5分钟=5*60=300秒

            for(jj=1; jj<=4; jj++)
            {
                if(ovens.PowerLevel[jj]>=16)        //Boost[P]档=16, 5分钟后, 降到15档!
                {
                    ovens.Boost5mins[jj]++;
                    if(ovens.Boost5mins[jj]>=150)   //8bit变量,2秒步进; 定时=256*2=512秒/8.5分钟
                    {
                        ovens.Boost5mins[jj]=159;
                        ovens.PowerLevel[jj]=15;
                        ovens._10_20mins[jj]=0;     //重置10分钟,20分钟,功率调整计时器.
                    }
                }
            }
        }

    ////}                                           //时间基准,调整; 最小计时单位10ms
    ////(10ms)----------------------(10ms)------------------------------------------------------
    ////{                                           //时间基准,调整; 最小计时单位10ms

        //------------------------------------------//闪烁
        if(++addto500ms==50)
        {
            _500ms_flick=1;                         //DATA_RAM.bits.__flag_key3=1
            _500ms_flash=1;
        }
        else if(addto500ms>=100)                    //add 10ms to 500ms, continue to 1000ms
        {
            addto500ms=0;

            _500ms_flick=0;                         //DATA_RAM.bits.__flag_key3=0
            _500ms_flash=0;
        }

    ////(10ms)----------------------(10ms)------------------------------------------------------
    ////////////////////////////////////////////////////////////////////////////////////////////
    //  if(a_muber[3]>0)                            //快速加减, 没有使用
    //  {
    //      a_muber[3]--;
    //      if(a_muber[3]==4000)key_muber=500;
    //      else if(a_muber[3]==3000)key_muber=250;
    //      else if(a_muber[3]==2000)key_muber=100;
    //      else if(a_muber[3]==1000){key_muber=50;}
    //      else if(a_muber[3]==0){key_muber=20;a_muber[3]=0;}
    //  }
    ////////////////////////////////////////////////////////////////////////////////////////////
    ////(10ms)----------------------(10ms)------------------------------------------------------

        //if((a_muber[1]>0)||(a_muber[2]>0))
        {
            if(a_muber[1]>0)
            {
                if(--a_muber[1]==0)                 //长按(-)   ovenA
                {
                    a_muber[1]=33;                  //连发333ms
                    _bKeyDecProLong=1;              //loog_key=2
                    //loog_key=2;
                    //DATA_RAM.bits.__flag_key5=1;
                }
            }
            else if(a_muber[2]>0)                   //长按(+)   ovenA
            {
                if(--a_muber[2]==0)
                {
                    a_muber[2]=33;                  //连发333ms
                    _bKeyIncProLong=1;              //loog_key=1
                    //loog_key=1;
                    //DATA_RAM.bits.__flag_key6=1;
                }
            }
        }

    ////(10ms)----------------------(10ms)------------------------------------------------------

        if(u8TK_BridgeAC>0)
        {
            if(--u8TK_BridgeAC==0)_bTK_BridgeAC=1;
        }

        if(u8TK_BridgeBD>0)
        {
            if(--u8TK_BridgeBD==0)_bTK_BridgeBD=1;
        }

    ////(10ms)----------------------(10ms)------------------------------------------------------

        if(u8KeyLockCnt>0)                          //童锁按键,长按
        {
            if(--u8KeyLockCnt==0)
            {
                KeyLockToggle=1;
            }
        }

    ////(10ms)----------------------(10ms)------------------------------------------------------

        if(u8Beep_30s>0)                            //定时到了,蜂鸣器响30秒
        {
            u8BeepLoop++;                           //a_muber[8]++

            if(u8BeepLoop<60)
            {
                     if (u8BeepLoop<=19)                    BeepXms=BEEP_300MS;
                else if((u8BeepLoop>=20)&&(u8BeepLoop<40))  BeepXms=0;
                else if((u8BeepLoop>=40)&&(u8BeepLoop<60))  BeepXms=BEEP_300MS;
            }
            else if((u8BeepLoop>=60)&&(u8BeepLoop<100))
            {
                                                            BeepXms=0;
            }
            else if(u8BeepLoop>=100)    u8BeepLoop=0;
        }

		////////(10ms)----------------------(10ms)------------------------------------------------------
		////}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}}
		//^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
		//  add 1ms to 1s; 从1ms 累加到1s                   //时间基准统一为: 10ms
		//______________________________________________________________________________________________
		////{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{{
		////////(10ms)----------------------(10ms)------------------------------------------------------

        if(++jitter1s>=98)
        {
            jitter1s=0;

            _bTrigger_1s=1;                         //DATA_RAM1.bits.__Flag3=1; update_H_timer

            jj=PowerTest=0;
            while(jj<5)                             //0,1,2,3,4; 4执行完变5,循环入口判断,=5结束.
            {
                PowerTest |=ovens.PowerLevel[jj];
                jj++;
            }

        ////(1s)------------------------------------(1秒)---------------------------------------

            if(PowerTest)
            {
                for(jj=1; jj<5; jj++)               //ovenA,B,C,D ovenfocus=1,2,3,4
                {
                    if(ovens.PowerLevel[jj]>0)
                    {
                        if(ovens.noPan_6sec[jj]>0)
                        {
                            if(--ovens.noPan_6sec[jj]==0 )
                                 ovens.check_oven[jj]=15;
                        }
                    }
                }
            }

        ////(1s)------------------------------------(1秒)---------------------------------------

            for(jj=1; jj<=4; jj++)                  //工作,10分钟,20分钟后; 调整功率
            {
                if(ovens.PowerLevel[jj]>0)
                {
                     ovens.WorkedTime[jj]++;
                     ovens._10_20mins[jj]++;
                }
                else
                {
                    ovens.WorkedTime[jj]=0;
                    ovens._10_20mins[jj]=0;
                    ub10Minutes.byte &= ~(1<<jj);
                    ub20Minutes.byte &= ~(1<<jj);
                }

                if(ovens._10_20mins[jj]==600) ub10Minutes.byte |= (1<<jj);

                if(ovens._10_20mins[jj]>=1200)
                {
                    ovens._10_20mins[jj]=1234;

                    ub10Minutes.byte &= ~(1<<jj);
                    ub20Minutes.byte |=  (1<<jj);
                }
            }

        ////(1s)----------------------------------------(1秒)-----------------------------------
        //  if(close_5sec[0]>0)close_5sec[0]--;                 //延时5秒,上档; 5秒降档时间
        //  if(close_5sec[1]>0)close_5sec[1]--;
        //  if(close_5sec[2]>0)close_5sec[2]--;
        ////(1s)----------------------------------------(1秒)-----------------------------------

            if(KeyinProcessDelay>0)                             //按键操作延时结束
            {
                if(--KeyinProcessDelay==0)
                {
                    if(PowerTest)
                    {
                        //work_state=1;                         //work_state=2;
                        sysInOperation.byte=0;                  //按键操作延时
                        KeyinProcessClock=0;
                        KeyinProcessClock=0;                    //DATA_RAM.bits.__flag_key7=0;

                        if(ovens.PowerLevel[0]==0)ovens.TimerClock[0]=0;
                        if(ovens.PowerLevel[1]==0)ovens.TimerClock[1]=0;
                        if(ovens.PowerLevel[2]==0)ovens.TimerClock[2]=0;
                        if(ovens.PowerLevel[3]==0)ovens.TimerClock[3]=0;
                        if(ovens.PowerLevel[4]==0)ovens.TimerClock[4]=0;
                    }

                    StateTest=0;
                    StateTest|=WorkingStateOvenA;
                    StateTest|=WorkingStateOvenB;
                    StateTest|=WorkingStateOvenC;
                    StateTest|=WorkingStateOvenD;

                    if(StateTest==0)    SystemActivity=0;       //按键操作延时结束

                    if(WorkingStateOvenA==0)
                    {
                        ovens.PowerLevel[1]=0;
                        ovens.TimerClock[1]=0;
                        ovens.check_oven[1]=0;                  //开机,关机后马上开,闪U
                    }

                    if(WorkingStateOvenB==0)
                    {
                        ovens.PowerLevel[2]=0;
                        ovens.TimerClock[2]=0;
                        ovens.check_oven[2]=0;                  //锅具异常,5秒钟后,给出提示!
                    }

                    if(WorkingStateOvenC==0)                    //update_video_buffer()
                    {
                        ovens.PowerLevel[3]=0;
                        ovens.TimerClock[3]=0;
                        ovens.check_oven[3]=0;                  //锅具异常,5秒钟后,给出提示!
                    }

                    //pwm_bur[0]=1;                             //数码管亮度
                    //pwm_bur[1]=1;
                    //pwm_bur[2]=1;

                    if(ovens.TimerClock[ovenfocus]==0)
                    {
                        if(ovens.TimerClock[4]>0) ovenfocus=4;  //ovenD
                        if(ovens.TimerClock[3]>0) ovenfocus=3;  //ovenC
                        if(ovens.TimerClock[2]>0) ovenfocus=2;  //ovenB
                        if(ovens.TimerClock[1]>0) ovenfocus=1;  //ovenA
                        if(ovens.TimerClock[0]>0) ovenfocus=0;  //闹钟优先
                    }
                }
            }

        ////(1s)------------------------------------(1秒)---------------------------------------
        //  if(a_muber[11]>0)
        //  {
        //      if(--a_muber[11]==0)                            //提醒闹钟,定时提醒
        //      {
        //          work_state=1;                               //work_state=2;
        //
        //          KeyInOperationFlag = 0;
        //
        //          DATA_RAM.bits.__flag_key7=0;                //结束闹钟,操作/闪烁
        //
        //          if(ovenA2B1C0[0]==0)TM_timer[0]=0;
        //          if(ovenA2B1C0[1]==0)TM_timer[1]=0;
        //          if(ovenA2B1C0[2]==0)TM_timer[2]=0;
        //          if(TM_timer[4]==0)ovenfocus=ovenfocus;
        //
        //      }
        //  }
        ////(1s)------------------------------------(1秒)---------------------------------------

            if(autoClose20s>0)                                  //20秒; 无操作,无档位,自动关机
            {
                if(--autoClose20s==0)
                {
                    if(PowerTest==0)    SystemActivity=0;       //20秒; 无操作,无档位,自动关机
                }
            }

        //______________________________________________________________________________________
        //||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
        //^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

            if(PowerTest)                                       //有档位,无锅/锅具异常,55秒,关炉
            {
                for(jj=0; jj<4; jj++)
                {
                    if( (ovenABCD[jj][0]&0x03)==0 )
                    {
                        if( ++ovens.noPanClose[jj+1]>=55 )
                        {
                            ovenState.ovenXX[jj+1]=0;
                            ovens.PowerLevel[jj+1]=0;
                            ovens.noPanClose[jj+1]=0;
                        }
                    }
                    else
                    ovens.noPanClose[jj+1]=0;
                }

                for(jj=1; jj<=4; jj++)                          //通讯错误检测
                {
                    if( ovens.PowerLevel[jj]>0 )
                    {
                        if( ovens.comm_error[jj]>=139 )
                        {
                            //ovenState.ovenXX[jj+1]=0;
                            ovens.PowerLevel[jj+1]=0;
                            ovens.noPanClose[jj+1]=0;
                        }
                    }
                }
            }

        ////(1s)------------------------------------(1秒)---------------------------------------

            if(++u8RelayOff60s>=66)                             //继电器关闭策略!!!
            {
                u8RelayOff60s=0;

                ovenState.ovenXX[0]=0;
                ovenState.ovenXX[0]|=ovenState.ovenXX[1];
                ovenState.ovenXX[0]|=ovenState.ovenXX[2];
                ovenState.ovenXX[0]|=ovenState.ovenXX[3];
                ovenState.ovenXX[0]|=ovenState.ovenXX[4];

                if(ovenState.ovenXX[0]==0)                      //炉头均已关闭,关闭系统和继电器!
                {
                    Relay_Zero();
                    SystemActivity=0;                           //炉头均已关闭,关闭系统和继电器!
                }
            }

        ////(1s)------------------------------------(1秒)---------------------------------------

            if(u8Beep_30s>0)                                    //定时到了,响声延时也到了!
            {
                if(--u8Beep_30s==0)
                {
                    if(ovens.TimerClock[ovenfocus]==0)
                    {
                        if(ovens.TimerClock[4]>0) ovenfocus=4;  //ovenD
                        if(ovens.TimerClock[3]>0) ovenfocus=3;  //ovenC
                        if(ovens.TimerClock[2]>0) ovenfocus=2;  //ovenB
                        if(ovens.TimerClock[1]>0) ovenfocus=1;  //ovenA
                        if(ovens.TimerClock[0]>0) ovenfocus=0;  //闹钟优先
                    }

                    u8BeepLoop=0;

                    if(PowerTest==0)    SystemActivity=0;       //定时到了,响声延时也到了!
                }
            }

        ////(1s)------------------------------------(1秒)---------------------------------------

            if(KeyHold10s>0)                                    //按键长按10s,异常,错误,关机处理
            {
                if(--KeyHold10s==0)
                {
                    _bKeyAbnormal=1;                            //DATA_RAM1.bits.__Flag8=1;
                    SystemActivity=0;                           //按键长按错误,关机
                }
            }

        ////(1s)------------------------------------(1秒)---------------------------------------

            if(KeyVersionCnt)
            {
                if(--KeyVersionCnt==0)                          //ban_hao=3;
                {
                    _bDispVersion^=1;
                    BeepXms=BEEP_300MS;                         //版本按键
                }
            }

            //if(ban_hao>0)ban_hao--;                           //显示版本号

        ////(1s)------------------------------------(1秒)---------------------------------------

            if(HintLock5s>0) HintLock5s--;                      //显示"Lo" 时间; 童锁提示时间

        }//if(++jitter1s>=98) 1m/10ms-->1s

    }//just a pair of {10ms};   时间基准统一为: 10ms

    //__________________________________________________________________________________________
    //||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
    //^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
    //  刷新显示/上电显示                                                   //100ms
    //__________________________________________________________________________________________
    //==========================================================================================

    static  u8  addto101ms;
    static  u8  TM3130ChipCnt;
    static  u8  TM3130BitsCnt;
    volatile unsigned long bit32Cache;

    if( (++addto101ms>=101) && (bSystemPowerUp) )
    {
        addto101ms=0;

        for(TM3130ChipCnt=1; TM3130ChipCnt<=3; TM3130ChipCnt++)             //耗时500us
        {
            asm("nop");
            _nop();

            switch (TM3130ChipCnt)
            {
                case 1:
                    videoRamOvenA.LEDnum[3]=LED_SEG_TAB[videoBufOvenA[3]];  //数码管1 P1～P9,'Bo'
                    videoRamOvenA.LEDnum[1]=LED_SEG_TAB[videoBufOvenA[1]];  //数码管2
                    videoRamOvenA.LEDnum[0]=LED_SEG_TAB[videoBufOvenA[0]];  //数码管3 00～99 分钟
                    videoRamOvenA.LEDnum[2]=LED_SEG_TAB[videoBufOvenA[2]];  //数码管4
                    bit32Cache= videoRamOvenA.V32bits;
                break;

                case 2:
                    videoRamOvenB.LEDnum[3]=LED_SEG_TAB[videoBufOvenB[3]];  //数码管1 P1～P9,'Bo'
                    videoRamOvenB.LEDnum[1]=LED_SEG_TAB[videoBufOvenB[1]];  //数码管2
                    videoRamOvenB.LEDnum[0]=LED_SEG_TAB[videoBufOvenB[0]];  //数码管3 00～99 分钟
                    videoRamOvenB.LEDnum[2]=LED_SEG_TAB[videoBufOvenB[2]];  //数码管4
                    bit32Cache= videoRamOvenB.V32bits;
                break;

                case 3:
                    videoRamOvenC.LEDnum[3]=LED_SEG_TAB[videoBufOvenC[3]];  //数码管1 P1～P9,'Bo'
                    videoRamOvenC.LEDnum[1]=LED_SEG_TAB[videoBufOvenC[1]];  //数码管2
                    videoRamOvenC.LEDnum[0]=LED_SEG_TAB[videoBufOvenC[0]];  //数码管3 00～99 分钟
                    videoRamOvenC.LEDnum[2]=LED_SEG_TAB[videoBufOvenC[2]];  //数码管4
                    bit32Cache= videoRamOvenC.V32bits;
                break;
            }

            for(TM3130BitsCnt=0; TM3130BitsCnt<32; TM3130BitsCnt++ )
            {
                if(bit32Cache&0x80000000)
                {
                    TM3130_DIN = 1;     //send bit1
                    //-------------
                    TM3130_DIN = 1;
                    TM3130_DIN = 1;
                    //-------------
                    TM3130_DIN = 0;
                }
                else
                {
                    TM3130_DIN = 1;     //send bit0
                    //-------------
                    TM3130_DIN = 0;
                    TM3130_DIN = 0;
                    //-------------
                    TM3130_DIN = 0;
                }
                bit32Cache = (bit32Cache<<1);
            }

        }//for(TM3130ChipCnt=1; TM3130ChipCnt<=3; TM3130ChipCnt++)

        for(TM3130BitsCnt=0;  TM3130BitsCnt<66; TM3130BitsCnt++ )
        {
            TM3130_DIN = 0;
        }

    }//if(++_100ms>=101)

    //__________________________________________________________________________________________
    ////////////////////////////////////////////////////////////////////////////////////////////
    //^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

    if(_bFakeIsr1ms)                                //放在最后, 时间顺序安排, 防止冲突,程序可控!
    {
        _bFakeIsr1ms=0;
        fake_isr_1ms();                             //伪中断处理程序,中断触发执行,暫不关闭中断!
    }

}//DEFINE_ISR( PTM1_P, 0x18 )   1ms/86d20a    10ms/66f360


/***********************************************************************************************
*|^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
*| 函数名称 :   DEFINE_ISR( Name, 0x14 )  void    __attribute((interrupt(0x38)))  Name ( void )
*| 功能描述 :
*| 参    数 :
*| 返(回)值 :
*|______________________________________________________________________________________________
*/
//DEFINE_ISR( TimerBase1, 0x20 )
//{
//    _ptma2f =   0;              //86D20A
//    _ptmp2f =   0;
//}