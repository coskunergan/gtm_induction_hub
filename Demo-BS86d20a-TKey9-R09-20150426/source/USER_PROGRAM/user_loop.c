/*==================================================
@|﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌﹌
@|  复合按键,非触摸通道
@|  按键编码,>=0x70=112
@|  备用区域,(0x70..0x7F)
@|  按键区域,(0x80..0x9F)
@|__________________________________________________
@|==================================================
*/

#define     KeyOnOff        0x70        //没有使用
#define     KeyClock        0x71
#define     DoubleCircle    0x72        //单双线圈Single

#define     KeyNullity      0x7F        //占位编号
//------------------------------------------------------------------
#define     KeyVersion      0x80
//----------------------------------------------------------------------------------------------
//单独按键,触摸通道号; 按键编码小于等于0x6F=111
//----------------------------------------------------------------------------------------------
#define     KeyChild        6

#define     KeyRunOvenA     10
#define     KeyRunOvenB     15
#define     KeyRunOvenC     1           //三头炉, 使用D炉头,地址编码:Hob_Oven_D=0x00
//#define   KeyRunOvenD     xx

#define     KeyIncPowerA    12
#define     KeyDecPowerA    11
#define     KeyIncTimerA    14
#define     KeyDecTimerA    13

#define     KeyIncPowerB    17
#define     KeyDecPowerB    16
#define     KeyIncTimerB    19
#define     KeyDecTimerB    18

#define     KeyIncPowerC    3           //按键显示,数据索引使用C=3; 串口数据地址=0x00(炉头D)
#define     KeyDecPowerC    2
#define     KeyIncTimerC    5
#define     KeyDecTimerC    4

//#define   KeyIncPowerD    xx
//#define   KeyDecPowerD    xx
//#define   KeyIncTimerD    xx
//#define   KeyDecTimerD    xx

//______________________________________________________________________________________________
//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
void USER_PROGRAM()
{
    //volatile u8 jj;

    static volatile u8 KEY_DATA;

    asm("clr wdt");

    //package_uart_data();                            //内部触发间隔220ms

    if(_89ms_triggle)
    {
        _89ms_triggle=0;
        //update_video_buffer();

    }

    if(_bTrigger_1s)
    {
        _bTrigger_1s=0;

        //adjustFanSpeed();

        //long_work_timer();
        //update_H_timer
    }

    //Work_Stste();
    //Display_error();
    //UpdataRelayStatus();

    //close_work_timer();
    //setup_default_timer();

    if(SystemActivity)  _bDispVersion=0;            //开机了,清除版本显示
    
    
    if(SCAN_CYCLEF)
    {
        GET_KEY_BITMAP();
        KEY_DATA=0;
        KEY_DATA|=DATA_BUF[0];
        KEY_DATA|=DATA_BUF[1];
        KEY_DATA|=DATA_BUF[2];
        
        _emi=0;
        KeyBitByte1=DATA_BUF[0];
        KeyBitByte2=DATA_BUF[1];
        _emi=1;
    }        
    
    /*******************************************************************************************
    if(SCAN_CYCLEF)
    {
        GET_KEY_BITMAP();
        KEY_DATA=0;
        KEY_DATA|=DATA_BUF[0];
        KEY_DATA|=DATA_BUF[1];
        KEY_DATA|=DATA_BUF[2];
        
        _emi=0;
        KeyBitByte1=DATA_BUF[0];
        KeyBitByte2=DATA_BUF[1];
        _emi=1;
        
        
        if(KEY_DATA)
        {
            if(_bKeyPressed==0)                                     //DATA_RAM.bits.__flag_key1
            {
                u8RelayOff60s=0;                                    //任意按键,继电器延时关闭

                if( (u8Beep_30s>0) && (!_bKeyLocked) )              //DATA_RAM1.bits.__Flag1
                {
                    u8Beep_30s=0;                                   //任意键,结束,定时,闹钟提醒
                    u8BeepLoop=0;
                    autoClose20s=19;
                }
                else
                {
                    _bKeyPressed=1;                                 //DATA_RAM.bits.__flag_key1

                    //if(ban_hao>0)       ban_hao=0;

                    if(_bKeyLocked)     HintLock5s=5;               //a_muber[6]=5; 锁键提示 5s

                    //if(SystemActivity)                            //系统激活状态,长按10s,报错
                    KeyHold10s=22;

                         if(DATA_BUF[0]==0x14) KeyChannel=KeyNullity;   //原来的童锁

                    else if(DATA_BUF[1]==0x30) KeyChannel=KeyVersion;   //版本

                    else if(DATA_BUF[0]==0x01) KeyChannel=1;
                    else if(DATA_BUF[0]==0x02) KeyChannel=2;
                    else if(DATA_BUF[0]==0x04) KeyChannel=3;
                    else if(DATA_BUF[0]==0x08) KeyChannel=4;

                    else if(DATA_BUF[0]==0x10) KeyChannel=5;
                    else if(DATA_BUF[0]==0x20) KeyChannel=6;
                    else if(DATA_BUF[0]==0x40) KeyChannel=7;
                    else if(DATA_BUF[0]==0x80) KeyChannel=8;

                    else if(DATA_BUF[1]==0x01) KeyChannel=9;
                    else if(DATA_BUF[1]==0x02) KeyChannel=10;
                    else if(DATA_BUF[1]==0x04) KeyChannel=11;
                    else if(DATA_BUF[1]==0x08) KeyChannel=12;

                    else if(DATA_BUF[1]==0x10) KeyChannel=13;
                    else if(DATA_BUF[1]==0x20) KeyChannel=14;
                    else if(DATA_BUF[1]==0x40) KeyChannel=15;
                    else if(DATA_BUF[1]==0x80) KeyChannel=16;

                    else if(DATA_BUF[2]==0x01) KeyChannel=17;
                    else if(DATA_BUF[2]==0x02) KeyChannel=18;
                    else if(DATA_BUF[2]==0x04) KeyChannel=19;
                    else if(DATA_BUF[2]==0x08) KeyChannel=20;
                    else KeyChannel=0;
                }
            }
        }
        else                                                //按键松开了
        {
            if(_bKeyPressed)                                //DATA_RAM.bits.__flag_key1
            {
                _bKeyPressed=0;

                jj=14;                                      //按键长按计数器变量复位
                while(jj)
                {
                    u8LongKeyCnt[jj]=0;
                    jj--;
                }

                KeyHold10s=0;                               //按键异常(长按), 变量复位

                a_muber[3]=0;                               //快速加减,未使用

                BeepXms=0;                                  //按键释放,关闭蜂鸣器

                _bKeyIncOneStep=0;                          //DATA_RAM.bits.__flag_key6=0
                _bKeyDecOneStep=0;                          //DATA_RAM.bits.__flag_key5=0


                a_muber[4]=0;                               //开关
                a_muber[1]=0;
                a_muber[2]=0;

                u8KeyLockCnt=0;


                if(KeyinProcessClock)                       //闹钟操作中,延时5秒,结束闹钟操作
                {
                    //if(ovenfocus==4) a_muber[11]=5;       //fh???
                }

                if(_bKeyAbnormal)                           //按键松开了
                {                                           //DATA_RAM1.bits.__Flag8
                    _bKeyAbnormal=0;                        //DATA_RAM1.bits.__Flag8=0;
                    BeepXms=0;                              //停止蜂鸣器
                    a_muber[10]=0;
                }

                //if((work_state==1)||(work_state==0))
                //if(SystemActivity)                        //按键释放了, 触发系统检测自动关机
                {
                    autoClose20s=19;
                    addto1s=0;                              //fick_1s=0;
                }
            }

        }//按键释放了吗?

    }//检测到按键了.....

    //__________________________________________________________________________________________
    //||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

    if(KeyChannel>0)
    {
        autoClose20s=19;                            //20秒,自动关机

        if(KeyChannel==KeyRunOvenA)
        {
            if(WorkingStateOvenA)                   //ovenState.ovens.ovenA=1
            {
                WorkingStateOvenA=0;
                BeepXms=BEEP_300MS;

                KeyinProcessDelay=1;
                jitter1s=97;                        //979-971=8ms 后, 触发按键延时执行
            }
            else
            {
                if(!_bKeyLocked)                    //DATA_RAM1.bits.__Flag1 //长按1s,开机,无童锁
                u8LongKeyCnt[1]=111;                //a_muber[4]=999;
            }
        }

        else if(KeyChannel==KeyRunOvenB)
        {
            if(WorkingStateOvenB)                   //ovenState.ovens.ovenB=2
            {
                WorkingStateOvenB=0;
                BeepXms=BEEP_300MS;

                KeyinProcessDelay=1;
                jitter1s=97;                        //979-971=8ms 后, 触发按键延时执行
            }
            else
            {
                if(!_bKeyLocked)                    //DATA_RAM1.bits.__Flag1) //长按1s,开机,无童锁
                u8LongKeyCnt[2]=111;                //a_muber[4]=999;
            }
        }

        else if(KeyChannel==KeyRunOvenC)            //Hob_Oven_C
        {
            if(WorkingStateOvenC)                   //ovenState.ovens.ovenC=3
            {
                WorkingStateOvenC=0;
                BeepXms=BEEP_300MS;

                KeyinProcessDelay=1;
                jitter1s=97;                        //979-971=8ms 后, 触发按键延时执行
            }
            else
            {
                if(_bKeyLocked==0)
                u8LongKeyCnt[3]=111;                //a_muber[4]=999;
            }
        }

        else if(KeyChannel==KeyChild)               //童锁  单键/复合按键
        {
            u8KeyLockCnt = 139;                     //10ms=139  1ms=1397
            KeyLockToggle =0;
        }

        else if(KeyChannel==KeyVersion)
        {
            KeyVersionCnt=2;
        }

        //______________________________________________________________________________________
        //||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
        //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
        //锁键,系统状态; 按键权限分隔
        //======================================================================================

        else if((!_bKeyLocked)&&(SystemActivity))   //入口: 锁键了吗 && SystemActivity
        {
            BeepXms=BEEP_300MS;                     //开机后,按键统一鸣叫

            switch (KeyChannel)
            {
                default:
                BeepXms=0;                          //按键无效,立即关闭蜂鸣器
                break;
                //______________________________________________________________________________
                //||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
                //^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
                case KeyIncPowerA:                  //加(+)(+)(+)(+)(+)(+)(+)(+)   PowerIncOvenB
                    if(WorkingStateOvenA)           //if(work_state==1)
                    {
                        a_muber[2]=999;             //1ms           PowerIncOvenB
                        _bKeyIncOneStep=1;

                        sysInOperation.byte=0;      //ovenA,B,C,D; Key inPower or inClock
                        OvenA_InOperation=1;
                        KeyinProcessPower=1;
                        KeyinProcessClock=0;

                        ovenfocus=1;                //ovenA=1;

                    }else BeepXms=0;
                break;

                case KeyDecPowerA:                  //减(-)(-)(-)(-)(-)(-)(-)(-)(-) PowerA
                    if(WorkingStateOvenA)
                    {
                        a_muber[1]=999;             //1ms
                        _bKeyDecOneStep=1;

                        sysInOperation.byte=0;
                        OvenA_InOperation=1;
                        KeyinProcessPower=1;
                        KeyinProcessClock=0;

                        ovenfocus=1;
                    }else BeepXms=0;
                break;
                //------------------------------------------------------------------------------
                case KeyIncTimerA:                  //加(+)(+)(+)(+)(+)(+)(+)(+)   TimerIncOvenA
                    if(WorkingStateOvenA)           //if(work_state==1)
                    {
                        u8LongKeyCnt[4]=111;        //10ms=Key(+)=TimerIncOvenA
                        _bKeyIncOneStep=1;

                        sysInOperation.byte=0;
                        OvenA_InOperation=1;
                        KeyinProcessPower=0;
                        KeyinProcessClock=1;

                        ovenfocus=1;
                    }else BeepXms=0;
                break;

                case KeyDecTimerA:                  //减(-)(-)(-)(-)(-)(-)(-)(-)(-) TimerA
                    if(WorkingStateOvenA)           //if(work_state==1)
                    {
                        u8LongKeyCnt[5]=111;        //10ms
                        _bKeyDecOneStep=1;

                        sysInOperation.byte=0;
                        OvenA_InOperation=1;
                        KeyinProcessPower=0;
                        KeyinProcessClock=1;

                        ovenfocus=1;
                    }else BeepXms=0;
                break;
                //______________________________________________________________________________
                //||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
                //^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
                case KeyIncPowerB:                  //加(+)(+)(+)(+)(+)(+)(+)(+)   PowerIncOvenB
                    if(WorkingStateOvenB)           //if(work_state==1)
                    {
                        u8LongKeyCnt[4]=111;        //10ms=Key(+)=PowerIncOvenB
                        _bKeyIncOneStep=1;

                        sysInOperation.byte=0;
                        OvenB_InOperation=1;
                        KeyinProcessPower=1;
                        KeyinProcessClock=0;

                        ovenfocus=2;
                    }else BeepXms=0;
                break;

                case KeyDecPowerB:                  //减(-)(-)(-)(-)(-)(-)(-)(-)(-) PowerB
                    if(WorkingStateOvenB)           //if(work_state==1)
                    {
                        u8LongKeyCnt[5]=111;        //10ms
                        _bKeyDecOneStep=1;

                        sysInOperation.byte=0;
                        OvenB_InOperation=1;
                        KeyinProcessPower=1;
                        KeyinProcessClock=0;

                        ovenfocus=2;
                    }else BeepXms=0;
                break;
                //------------------------------------------------------------------------------
                case KeyIncTimerB:                  //加(+)(+)(+)(+)(+)(+)(+)(+)   TimerIncOvenB
                    if(WorkingStateOvenB)           //if(work_state==1)
                    {
                        u8LongKeyCnt[4]=111;        //10ms=Key(+)=TimerIncOvenB
                        _bKeyIncOneStep=1;

                        sysInOperation.byte=0;
                        OvenB_InOperation=1;
                        KeyinProcessPower=0;
                        KeyinProcessClock=1;

                        ovenfocus=2;
                    }else BeepXms=0;
                break;

                case KeyDecTimerB:                  //减(-)(-)(-)(-)(-)(-)(-)(-)(-) TimerB
                    if(WorkingStateOvenB)           //if(work_state==1)
                    {
                        u8LongKeyCnt[5]=111;
                        _bKeyDecOneStep=1;

                        sysInOperation.byte=0;
                        OvenB_InOperation=1;
                        KeyinProcessPower=0;
                        KeyinProcessClock=1;

                        ovenfocus=2;
                    }else BeepXms=0;
                break;
                //______________________________________________________________________________
                //||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
                //^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
                case KeyIncPowerC:                  //加(+)(+)(+)(+)(+)(+)(+)(+)   PowerIncOvenC
                    if(WorkingStateOvenC)           //if(work_state==1)
                    {
                        u8LongKeyCnt[4]=111;        //10ms=Key(+)=PowerIncOvenC
                        _bKeyIncOneStep=1;

                        sysInOperation.byte=0;
                        OvenC_InOperation=1;
                        KeyinProcessPower=1;
                        KeyinProcessClock=0;

                        ovenfocus=3;
                    }else BeepXms=0;
                break;

                case KeyDecPowerC:                  //减(-)(-)(-)(-)(-)(-)(-)(-) PowerDecOvenC
                    if(WorkingStateOvenC)           //if(work_state==1)
                    {
                        u8LongKeyCnt[5]=111;
                        _bKeyDecOneStep=1;

                        sysInOperation.byte=0;
                        OvenC_InOperation=1;
                        KeyinProcessPower=1;
                        KeyinProcessClock=0;

                        ovenfocus=3;
                    }else BeepXms=0;
                break;
                //------------------------------------------------------------------------------
                case KeyIncTimerC:                  //加(+)(+)(+)(+)(+)(+)(+)(+)   TimerIncOvenC
                    if(WorkingStateOvenC)           //if(work_state==1)
                    {
                        u8LongKeyCnt[4]=111;        //10ms=Key(+)=TimerIncOvenC
                        _bKeyIncOneStep=1;

                        sysInOperation.byte=0;
                        OvenC_InOperation=1;
                        KeyinProcessPower=0;
                        KeyinProcessClock=1;

                        ovenfocus=3;
                    }else BeepXms=0;
                break;

                case KeyDecTimerC:                  //减(-)(-)(-)(-)(-)(-)(-)(-) TimerDecOvenC
                    if(WorkingStateOvenC)           //if(work_state==1)
                    {
                        u8LongKeyCnt[5]=111;
                        _bKeyDecOneStep=1;

                        sysInOperation.byte=0;
                        OvenC_InOperation=1;
                        KeyinProcessPower=0;
                        KeyinProcessClock=1;

                        ovenfocus=3;
                    }else BeepXms=0;
                break;
                //______________________________________________________________________________
                //||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
                //^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
                //炉头D, Stove,Burner,Hob_Oven_D    ovenfocus=4
                //______________________________________________________________________________
                //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//              case KeyIncPowerD:                  //加(+)(+)(+)(+)(+)(+)(+)(+)   PowerIncOvenD
//                  if(WorkingStateOvenD)           //if(work_state==1)
//                  {
//                      LongKeyCnt[4]=111;          //10ms=Key(+)=PowerIncOvenD
//                      _bKeyIncOneStep=1;
//
//                      sysInOperation.byte=0;
//                      OvenD_InOperation=1;
//                      KeyinProcessPower=1;
//                      KeyinProcessClock=0;
//
//                      ovenfocus=4;
//                  }else BeepCnt=0;
//              break;
//
//              case KeyDecPowerD:                  //减(-)(-)(-)(-)(-)(-)(-)(-)   PowerDecOvenD
//                  if(WorkingStateOvenD)           //if(work_state==1)
//                  {
//                      LongKeyCnt[5]=111;
//                      _bKeyDecOneStep=1;
//
//                      sysInOperation.byte=0;
//                      OvenD_InOperation=1;
//                      KeyinProcessPower=1;
//                      KeyinProcessClock=0;
//
//                      ovenfocus=4;
//                  }else BeepCnt=0;
//              break;
//              //------------------------------------------------------------------------------
//              case KeyIncTimerD:                  //加(+)(+)(+)(+)(+)(+)(+)(+)   TimerIncOvenD
//                  if(WorkingStateOvenC)           //if(work_state==1)
//                  {
//                      LongKeyCnt[4]=111;          //10ms=Key(+)=TimerIncOvenD
//                      _bKeyIncOneStep=1;
//
//                      sysInOperation.byte=0;
//                      OvenD_InOperation=1;
//                      KeyinProcessPower=0;
//                      KeyinProcessClock=1;
//
//                      ovenfocus=4;
//                  }else BeepCnt=0;
//              break;
//
//              case KeyDecTimerD:                  //减(-)(-)(-)(-)(-)(-)(-)(-)   TimerDecOvenD
//                  if(WorkingStateOvenC)           //if(work_state==1)
//                  {
//                      LongKeyCnt[5]=111;
//                      _bKeyDecOneStep=1;
//
//                      sysInOperation.byte=0;
//                      OvenD_InOperation=1;
//                      KeyinProcessPower=0;
//                      KeyinProcessClock=1;
//
//                      ovenfocus=4;
//                  }else BeepCnt=0;
//              break;

                //______________________________________________________________________________
                //||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
                //^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
                //炉头独立开关按键
                //______________________________________________________________________________
                //==============================================================================

                case KeyRunOvenC:                   //C炉子
                if((KeyinProcessDelay>0)&&(ovenfocus==3))
                {
                    KeyinProcessDelay=0;
                    jitter1s=97;                    //979-971=8ms 后, 触发按键延时执行
                }
                else                                //当前炉头/焦点炉头 focusStove focusClock
                {
                    KeyinProcessDelay=9;

//                  pwm_bur[0]=19;
//                  pwm_bur[1]=19;
//                  pwm_bur[2]=19;

                    //work_state=1;                 //focus=ovenC
                    ovenfocus=3;                    //focus=ovenC=3

                    KeyinProcessClock=0;            //DATA_RAM.bits.__flag_key7=0;
                }
                a_muber[11]=1;                      //结束闹钟操作
                break;

                //------------------------------------------------------------------------------

                case KeyRunOvenB:                   //B炉子
                if((KeyinProcessDelay>0)&&(ovenfocus==2))
                {
                    KeyinProcessPower=0;
                    KeyinProcessDelay=1;
                    jitter1s=97;                    //979-971=8ms 后, 触发按键延时执行
                }
                else
                {
                    KeyinProcessPower=1;
                    KeyinProcessDelay=9;

                  //work_state=1;                   //focus = ovenB
                    ovenfocus=2;                    //focus = ovenB = 2

                    KeyinProcessClock=0;            //DATA_RAM.bits.__flag_key7=0;
                }
                a_muber[11]=0;                      //结束闹钟操作
                break;

                //______________________________________________________________________________
                //||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
                //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

                case KeyRunOvenA:                   //A炉子          执行到这里, 这个不执行
                if((KeyinProcessDelay>0)&&(ovenfocus==1))
                {
                    KeyinProcessPower=0;
                    KeyinProcessDelay=1;
                    jitter1s=97;                    //979-971=8ms 后, 触发按键延时执行
                }
                else
                {
                    KeyinProcessPower=1;
                    KeyinProcessDelay=9;

                    //work_state=1;                 //focus = ovenA
                    ovenfocus=1;                    //focus = ovenA = 1

                    KeyinProcessClock=0;            //DATA_RAM.bits.__flag_key7=0;
                }
                a_muber[11]=0;                      //结束闹钟操作
                break;

                //______________________________________________________________________________
                //||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
                //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

                case KeyClock:                      //定时 入口检测: 锁键
                //if(work_state>0)
                {
                    //work_state  = 1;              //定时按键

                    if((KeyinProcessDelay==0)||(ovenfocus==4))
                    {                               //当前炉头/焦点炉头 focusStove focusClock

                        ovenfocus=4;                //focus=Clock=4


                        KeyinProcessClock=1;
                        KeyinProcessPower=0;
                        KeyinProcessDelay=9;        //KeyOperationDelay

                        if(ovens.TimerClock[ovenfocus]==0) ovens.TimerClock[ovenfocus]=12;

                        KeyinProcessClock=1;        //DATA_RAM.bits.__flag_key7=1


                    }
                    else
                    {
                        ovenfocus=ovenfocus;

                        KeyinProcessClock=1;
                        KeyinProcessPower=0;
                        KeyinProcessDelay=9;

                        if(ovens.PowerLevel[ovenfocus]>0)
                        {
                            KeyinProcessClock=1;     //闹钟操作中...

                            if(ovens.TimerClock[ovenfocus]==0)
                            ovens.TimerClock[ovenfocus]=10;
                        }
                        else
                        {   KeyinProcessClock=0;    }
                    }
                }
                break;

                //==============================================================================

                case DoubleCircle:                  //单双圈 入口: 锁键, 系统状态
                if(ovens.PowerLevel[ovenfocus]>0)   //当前炉头/焦点炉头 focusStove focusClock
                {                                   //系统状态 DATA_RAM.bits.__flag_key2
                    if(!three_flag)three_flag=1;

                    else three_flag=0;

                    BeepXms=BEEP_300MS;
                }
                break;

                //==============================================================================

                case KeyVersion:                    //版本显示, doing

                    _bDispVersion=1;                //ban_hao=3;

                break;

            }//switch (KeyChannel)

        }//else if((!_bKeyLocked)&&(SystemActivity))

        KeyChannel=0;

    }//if(KeyChannel>0)

    //__________________________________________________________________________________________
    //||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
    //^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
    //童锁按键,执行!    锁键状态,切换!
    //__________________________________________________________________________________________
    //==========================================================================================
    if(KeyLockToggle)                               //锁键状态,切换!
    {
        KeyLockToggle=0;

        BeepXms=BEEP_300MS;                         //童锁

        if(_bKeyLocked)                             //解锁
        {
            _bKeyLocked=0;                          //DATA_RAM1.bits.__Flag1=0;
            HintLock5s=0;                           //a_muber[6]=0;
            _500ms_flick=0;                         //DATA_RAM.bits.__flag_key3=0; 1s->500ms 灭
        }
        else                                        //上锁
        {
            _bKeyLocked=1;                          //DATA_RAM1.bits.__Flag1=1;
            HintLock5s=5;                           //a_muber[6]=5;
            _500ms_flick=1;                         //DATA_RAM.bits.__flag_key3=1; 500ms->1s 亮
        }

    }//if(KeyLockToggle)


    //__________________________________________________________________________________________
    //||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
    //^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
    //加减按键执行                                          //入口条件判读
    //__________________________________________________________________________________________
    //==========================================================================================
    if(SystemActivity)                                      //加减按键执行
    {
        //if( (work_state==1) )

        Relay_Pull();

        {
            //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
            //,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,//单加(+) or 连加(+)
            //__________________________________________________________________________________
            if( (_bKeyIncOneStep) || (_bKeyIncProLong) )    //单加(+) or 连加(+)
            {
                a_muber[0]=0;                               //500ms-->1s 亮
                _500ms_flick=1;                             //闪烁标志=1 常亮 显示

                if(ovenfocus!=4)                            //当前炉头/焦点炉头 focusStove focusClock
                        { a_muber[11]=0;    KeyinProcessDelay=10;   }
                else    { a_muber[11]=5;    KeyinProcessDelay=0;    }

                if(KeyinProcessClock)                       //炉头定时/闹钟(定时提醒)
                {
                    if(ovenfocus!=0)                        //炉头定时操作;;;;;;;;;;;;;;;;;;;;;;
                    {
                        if(_bKeyIncOneStep)                 //单加
                        {
                            _bKeyIncOneStep=0;
                            ovens.TimerClock[ovenfocus]++;
                            if(ovens.TimerClock[ovenfocus]>=99)
                               ovens.TimerClock[ovenfocus]=99;
                        }
                        else if(_bKeyIncProLong)            //loog_key==1)//连加
                        {
                            _bKeyIncProLong=0;
                            ovens.TimerClock[ovenfocus]=ovens.TimerClock[ovenfocus]+10;
                            if(ovens.TimerClock[ovenfocus]>=90)ovens.TimerClock[ovenfocus]=99;
                        }
                    }
                    else                                    //闹钟操作/定时提醒/默认闹钟;;;;;;;;
                    {
                        if(_bKeyIncOneStep)                 //DATA_RAM.bits.__flag_key6//单加
                        {
                            _bKeyIncOneStep=0;              //DATA_RAM.bits.__flag_key6
                            ovens.TimerClock[ovenfocus]++;
                            if(ovens.TimerClock[ovenfocus]>=99)ovens.TimerClock[ovenfocus]=99;
                        }
                        else if(_bKeyIncProLong)            //loog_key==1)//连加
                        {
                            _bKeyIncProLong=0;
                            ovens.TimerClock[ovenfocus]=ovens.TimerClock[ovenfocus]+10;
                            if(ovens.TimerClock[ovenfocus]>=90)ovens.TimerClock[ovenfocus]=99;
                        }
                    }
                }
                else
                {                                           //当前炉头/焦点炉头 focusStove focusClock
                    _bKeyIncProLong=0;                      //loog_key=0;
                    _bKeyIncOneStep=0;                      //DATA_RAM.bits.__flag_key6=0;

                    ovens.PowerLevel[ovenfocus]++;

                    //close_5sec[ovenfocus]=0;
                    ovens.noPan_6sec[ovenfocus]=6;          //减(-)按键,设置锅具检测延时信号!
                    ovens.check_oven[ovenfocus]=0;          //锅具异常,5秒钟后,给出提示!

                    ovens._10_20mins[ovenfocus]=0;
                    ovens.WorkedTime[ovenfocus]=0;
                    ub10Minutes.byte &=~(1<<ovenfocus);     //10分钟,功率调整,重新设置||功率恢复
                    ub20Minutes.byte &=~(1<<ovenfocus);

                    if(ovens.PowerLevel[ovenfocus]>=16)     //10='bo';  Boost=16='P'
                    {
                        ovens.PowerLevel[ovenfocus]=16;     //MaxPowerLevel=16
                        ovens.Boost5mins[ovenfocus]=0;      //Boost[P档];5分钟
                    }

                    _bKeyReloadData=1;                      //触发,依据档位设置/更改默认定时
                    _bKeyReloadData=1;                      //DATA_RAM1.bits.__Flag4=1
                }

                ovens.noPanClose[ovenfocus]=0;              //无锅55秒,关闭相应的炉头

            }

            //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
            //,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,,//单减(-) or 连减(-)
            //__________________________________________________________________________________
            if( (_bKeyDecOneStep) || (_bKeyDecProLong) )    //单减(-) or 连减(-)
            {
                a_muber[0]=0;                               //500ms-->1s 亮
                _500ms_flick=1;                             //闪烁标志=1 显示;操作常亮

                if(ovenfocus!=4)                            //当前炉头/焦点炉头 focusStove focusClock
                        { a_muber[11]=0;    KeyinProcessDelay=10;   }
                else    { a_muber[11]=5;    KeyinProcessDelay=0;    }

                if(KeyinProcessClock)                       //闹钟操作
                {

    //            if(TM_timer[choose_abcde]==0)TM_timer[choose_abcde]=99;
    //            else TM_timer[choose_abcde]--;
                    //static volatile u8 shiftFocus;

//                    if(focusClock==focusStove)
//                         shiftFocus =
//                    else
                    //shiftFocus = focusClock;

                    _nop();

                    if(_bKeyDecOneStep)                     //DATA_RAM.bits.__flag_key5//点按(-)
                    {
                        _bKeyDecOneStep=0;                  //DATA_RAM.bits.__flag_key5=0;

                        if(ovens.TimerClock[ovenfocus]==0) ovens.TimerClock[ovenfocus]=0;
                        else ovens.TimerClock[ovenfocus]--;
                    }
                    else if(_bKeyDecProLong)                //loog_key==2//连续(-)
                    {
                        _bKeyDecProLong=0;

                        if(ovens.TimerClock[ovenfocus]==0) ovens.TimerClock[ovenfocus]=0;
                        else
                        {
                           if(ovens.TimerClock[ovenfocus]<=10)ovens.TimerClock[ovenfocus]=0;
                           else ovens.TimerClock[ovenfocus]=ovens.TimerClock[ovenfocus]-10;
                        }
                    }
                }
                else
                {
                    if(ovens.PowerLevel[ovenfocus]==0)
                    {
                        if(_bKeyDecOneStep)                 //DATA_RAM.bits.__flag_key5//单击(-),循环
                        {
                            _bKeyDecOneStep=0;              //DATA_RAM.bits.__flag_key5=0;
                            ovens.PowerLevel[ovenfocus]=16;
                            ovens.Boost5mins[ovenfocus]=0;  //Boost[P档];5分钟
                        }
                        else if(_bKeyDecProLong)            //loog_key==2//连按(-),归零
                        {
                            _bKeyDecProLong=0;              //loog_key=0;
                            ovens.PowerLevel[ovenfocus]=0;
                        }
                    }
                    else
                    {
                        _bKeyDecProLong=0;                  //loog_key=0;
                        _bKeyDecOneStep=0;                  //DATA_RAM.bits.__flag_key5=0;

                        ovens.PowerLevel[ovenfocus]--;

                        //close_5sec[ovenfocus]=5;           //fh???
                    }

                    ovens._10_20mins[ovenfocus]=0;
                    ovens.WorkedTime[ovenfocus]=0;
                    ub10Minutes.byte &=~(1<<ovenfocus);     //10分钟,功率调整,重新设置||功率恢复
                    ub20Minutes.byte &=~(1<<ovenfocus);

                    ovens.noPan_6sec[ovenfocus]=5;          //加(+)按键,设置锅具检测延时信号!
                    ovens.check_oven[ovenfocus]=0;          //锅具异常,5秒钟后,给出提示!


                    _bKeyReloadData=1;                      //触发,依据档位设置/更改默认定时
                    _bKeyReloadData=1;                      //DATA_RAM1.bits.__Flag4=1;
                }
                ovens.noPanClose[ovenfocus]=0;              //无锅55秒,关闭相应的炉头
            }
        }
    }
    else                                            //SystemActivity==0
    {
        //Relay_Zero();                             //继电器关闭逻辑;风扇停转后,延时1分钟,才关闭


        KeyinProcessDelay=0;

        //work_state=0;
        WorkingStateOvenA=0;                        //0:待机; 1:操作中，工作中。。。
        WorkingStateOvenB=0;
        WorkingStateOvenC=0;
        WorkingStateOvenD=0;


        u8Beep_30s=0;
        u8BeepLoop=0;

        J1_OFF;
        J2_OFF;
        J3_OFF;
        J4_OFF;
        J5_OFF;


        for(jj=0; jj<5; jj++)                       //SystemActivity==0
        {
            ovens.PowerLevel[jj]=0;
            ovens.TimerClock[jj]=0;
            ovens.Boost5mins[jj]=0;
            ovens.noPan_6sec[jj]=6;
            ovens.check_oven[jj]=0;
            ovens.noPanClose[jj]=0;
            ovens.comm_error[jj]=0;

            ovens._10_20mins[jj]=0;
            ovens.DefaultTMR[jj]=0;
            ovens.WorkedTime[jj]=0;

            //close_5sec[jj]=0;
        }

        //ovens.TimerClock[4]=0;  高位闹钟

    }//if(SystemActivity) else{}
    //*/

}//void USER_PROGRAM()