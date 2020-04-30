/***********************************************************************************************
*|^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
*| 函数名称 :   void UpdataRelayStatus( void )          void Work_Stste(void)
*| 功能描述 :   刷新继电器状态
*| 参    数 :
*| 返(回)值 :
*|______________________________________________________________________________________________
*/
//void UpdataRelayStatus( void )
//{
////    if(abcde_lu[0]>0)                //RelaySwitch---C炉
////    {
////        if(close_5sec[0]>0)
////        {
////            J1_OFF;
////            J2_OFF;
//////          J3_OFF;
////            if(three_flag==0)led=0;
////            else if(three_flag==1)led=1;
////        }
//// //         if(close_5sec[0]>0) J3_OFF;
////        else
////        {
//////          if((work_timer[0]>=0)&&(work_timer[0]<temp_8[abcde_lu[0]][0]))J3_ON;
////            if((work_timer[0]>=0)&&(work_timer[0]< OnOff_Tab8[ abcde_lu[0] ][0]))
////            {
////                if(three_flag==0)
////                {
////                    J1_ON;
////                    J2_ON;
//////                  J3_ON;
////                    led=0;
////                }
////                else if(three_flag==1)
////                {
////                    J1_OFF;
////                    J2_ON;
//////                  J3_ON;
////                    led=1;
////                }
//////              else if(three_flag==2)
//////              {
//////                  J1_OFF;
//////                  J2_OFF;
//////                  J3_ON;
//////              }
////            }
////            else if((work_timer[0]>=OnOff_Tab8[abcde_lu[0]][0])&&(work_timer[0]<OnOff_Tab8[abcde_lu[0]][1]))
////            {
////                J1_OFF;
////                J2_OFF;
//////              J3_OFF;
////            }
//////          else if((work_timer[0]>=temp_8[abcde_lu[0]][0])&&(work_timer[0]<temp_8[abcde_lu[0]][1]))J3_OFF;
//////          else if((work_timer[0]>=temp_8[abcde_lu[0]][1])&&(work_timer[0]<temp_8[abcde_lu[0]][2]))J3_ON;
////            else if((work_timer[0]>=OnOff_Tab8[abcde_lu[0]][1])&&(work_timer[0]<OnOff_Tab8[abcde_lu[0]][2]))
////            {
////                if(three_flag==0)
////                {
////                    J1_ON;
////                    led=0;
////                    J2_ON;
//////                  J3_ON;
////                }
////                else if(three_flag==1)
////                {
////                    J1_OFF;
////                    J2_ON;
//////                  J3_ON;
////                    led=1;
////                }
//////              else if(three_flag==2)
//////              {
//////                  J1_OFF;
//////                  J2_OFF;
//////                  J3_ON;
//////              }
////            }
////            else if(work_timer[0]>=OnOff_Tab8[abcde_lu[0]][2]){work_timer[0]=OnOff_Tab8[abcde_lu[0]][0];}
////        }
////    }
////    //  else J3_OFF;
////    else
////    {
////        J1_OFF;
////        J2_OFF;
////        //      J3_OFF;
////        led=1;
////    }
//
//    if(ovenA2B1C0[1]>0)                //RelaySwitch---B炉
//    {
//        if(close_5sec[1]>0){ J3_OFF; }
//        else
//        {
//            if((work_timer[1]>=0) && (work_timer[1]<OnOff_Tab8[ abcde_lu[1] ][0]))
//            {
//                J3_ON;
//            }
//            else if((work_timer[1]>=OnOff_Tab8[ abcde_lu[1] ][0])&&(work_timer[1]<OnOff_Tab8[ abcde_lu[1] ][1]))
//            {
//                J3_ON;
//            }
//            else if((work_timer[1]>=OnOff_Tab8[ abcde_lu[1] ][1])&&(work_timer[1]<OnOff_Tab8[ abcde_lu[1] ][2]))
//            {
//                J3_OFF;
//            }
//            else if((work_timer[1]>=OnOff_Tab8[ abcde_lu[1] ][2]))
//            {
//                work_timer[1]=OnOff_Tab8[ abcde_lu[1] ][0];
//            }
//        }
//
//    }
//    else {J3_OFF;}
//
//
//    static volatile u8 shiftPreHeat;
//    if(abcde_lu[2]>0)                               //RelaySwitch---A炉
//    {
//        if(close_5sec[2]>0) { J4_OFF; }
//        else
//        {
//            if(abcde_lu[2]==9)                      //那个是大炉盘
//                 shiftPreHeat=abcde_lu[2]+1;
//            else shiftPreHeat=abcde_lu[2];
//
//            if((work_timer[2]>=0)&&(work_timer[2]<OnOff_Tab8[ shiftPreHeat ][0]))
//            {
//                J4_ON;
//            }
//            else if((work_timer[2]>=OnOff_Tab8[ abcde_lu[2] ][0])&&(work_timer[2]<OnOff_Tab8[ abcde_lu[2] ][1]))
//            {
//                J4_ON;
//            }
//            else if((work_timer[2]>=OnOff_Tab8[ abcde_lu[2] ][1])&&(work_timer[2]<OnOff_Tab8[ abcde_lu[2] ][2]))
//            {
//                J4_OFF;
//            }
//            else if((work_timer[2]>=OnOff_Tab8[ abcde_lu[2] ][2]))
//            {
//                work_timer[2]=OnOff_Tab8[ shiftPreHeat ][0];
//            }
//        }
//    }
//    else { J4_OFF; }
//}


/***********************************************************************************************
*|^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
*| 函数名称 :   void update_video_buffer ( void )
*| 功能描述 :
*| 参    数 :
*| 返(回)值 :   89ms
*|______________________________________________________________________________________________
*/
void update_video_buffer ( void )                   //videoRamOvenA[] 3,1 档位显示; 0,2 分钟显示
{
    volatile u8 i;
    volatile u8 errCodeTest;
    volatile u8 _H_TempTest;

    if(_bKeyAbnormal==1)                            //Er03
    {
        videoBufOvenA[3]=errCode_E;
        videoBufOvenA[1]=errCode_r;
        videoBufOvenA[0]=0;
        videoBufOvenA[2]=3;

        videoBufOvenB[3]=errCode_E;
        videoBufOvenB[1]=errCode_r;
        videoBufOvenB[0]=0;
        videoBufOvenB[2]=3;

        videoBufOvenC[3]=errCode_E;
        videoBufOvenC[1]=errCode_r;
        videoBufOvenC[0]=0;
        videoBufOvenC[2]=3;
        if(_500ms_flick) BeepXms=BEEP_300MS;        //按键,断续,长鸣
    }
//______________________________________________________________________________________________
////////////////////////////////////////////////////////////////////////////////////////////////
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
    if(_bKeyAbnormal==0)                            //videoBufOvenA[] 3,1 档位显示; 0,2 分钟显示
    {
        if(HintLock5s)                              //优先显示锁键
        {
            videoBufOvenA[3]=seg8Font_L;            //"Lo"
            videoBufOvenA[1]=seg8Font_o;            //"Lo"
            videoBufOvenA[0]=31;
            videoBufOvenA[2]=31;

            videoBufOvenB[3]=seg8Font_L;
            videoBufOvenB[1]=seg8Font_o;
            videoBufOvenB[0]=31;
            videoBufOvenB[2]=31;

            videoBufOvenC[3]=seg8Font_L;
            videoBufOvenC[1]=seg8Font_o;
            videoBufOvenC[0]=31;
            videoBufOvenC[2]=31;
        }


        else if(_bDispVersion)
        {

            if(_500ms_flick)
            {
                videoBufOvenA[3]=seg8Font_i;        //'i'
                videoBufOvenA[1]=seg8Font_n;        //'n'
            }
            else
            {
                videoBufOvenA[3]=seg8Font_3dot;     //"3."
                videoBufOvenA[1]=seg8Font_C;        //'C'
            }

            videoBufOvenA[0]=0;
            videoBufOvenA[2]=5;


        }



        else
        {
            for(i=1; i<=4; i++)                             //i=1~4; ovenA, ovenB, ovenC, ovenD
            {
                switch (i)                                  //videoRamOvenA[] 3,1 档位; 0,2 分钟
                {                                           //videoBufOvenA[] 3,1 档位; 0,2 分钟
                    //__________________________________________________________________________
                    //||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
                    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
                    case 1:

                    _H_TempTest=(ovenABCD[0][0]&0x08);      //炉面高温提示"H"

                    if(WorkingStateOvenA)                   //WorkingStateOvenA>0
                    {
                        _nop();
                        if((ovens.check_oven[i]) && ((ovenABCD[0][0]&0x03)==0))
                        {
                            if(_500ms_flick)
                            {
                                videoBufOvenA[3]=31;        //31=熄灭
                                videoBufOvenA[1]=28;        //28=_U_
                            }
                            else
                            {
                                videoBufOvenA[3]=31;        //31=熄灭
                                videoBufOvenA[1]=31;        //31=熄灭
                            }
                        }
                        else
                        {
                            if(ovenABCD[0][0]&0x03)         //锅具状态正常,重载锅具检测延时信号!
                            {
                                ovens.check_oven[i]=0;      //锅具异常,5秒钟后,给出提示!
                                ovens.noPan_6sec[i]=5;
                            }

                            if(ovens.PowerLevel[i]==16)     //Boost=16='P'
                            {
                                videoBufOvenA[3]=seg8_Blank;
                                videoBufOvenA[1]=seg8Font_P;
                            }
                            else if((ovens.PowerLevel[i]>=10)&&(ovens.PowerLevel[i]<=15))
                            {
                                videoBufOvenA[3]=ovens.PowerLevel[i]/10;    //"10~~~15"
                                videoBufOvenA[1]=ovens.PowerLevel[i]%10;    //"10~~~15"
                            }
                            else
                            {
                                videoBufOvenA[3]=seg8_Blank;                //灭零or消隐;ovenA
                                videoBufOvenA[1]=ovens.PowerLevel[i];       //="1~9"
                            }
                        }
                    }
                    else
                    {
                        if((_H_TempTest)&&(_500ms_flick))                   //3,1 档位; 0,2 分钟
                        {
                            videoBufOvenA[3]=seg8_Blank;
                            videoBufOvenA[1]=seg8Font_H;                    //'H'<--->'-'
                        }

                        else
                        {
                            videoBufOvenA[3]=seg8_Blank;                    //'-'=29
                            videoBufOvenA[1]=seg8_Blank;                    //'-'=29
                        }
                    }
                    break;
                    //__________________________________________________________________________
                    //||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
                    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
                    case 2:

                    _H_TempTest=(ovenABCD[1][0]&0x08);      //炉面高温提示"H"

                    if(WorkingStateOvenB)                   //WorkingStateOvenB>0
                    {
                        if((ovens.check_oven[i]) && ((ovenABCD[1][0]&0x03)==0))
                        {
                            if(_500ms_flick)
                            {
                                videoBufOvenB[3]=31;        //31=熄灭
                                videoBufOvenB[1]=28;        //28=_U_
                            }
                            else
                            {
                                videoBufOvenB[3]=31;        //31=熄灭
                                videoBufOvenB[1]=31;        //31=熄灭
                            }
                        }

                        else
                        {
                            if(ovenABCD[1][0]&0x03)         //锅具状态正常,重载锅具检测延时信号!
                            {
                                ovens.check_oven[i]=0;      //如果异常,5秒钟后,给出提示!
                                ovens.noPan_6sec[i]=5;
                            }

                            if(ovens.PowerLevel[i]==16)     //Boost=16='P'
                            {
                                videoBufOvenB[3]=seg8_Blank;
                                videoBufOvenB[1]=seg8Font_P;
                            }
                            else if((ovens.PowerLevel[i]>=10)&&(ovens.PowerLevel[i]<=15))
                            {
                                videoBufOvenB[3]=ovens.PowerLevel[i]/10;    //"10~~~15"
                                videoBufOvenB[1]=ovens.PowerLevel[i]%10;    //"10~~~15"
                            }
                            else
                            {
                                videoBufOvenB[3]=seg8_Blank;                //灭零or消隐;ovenB
                                videoBufOvenB[1]=ovens.PowerLevel[i];       //="1~9"
                            }
                        }
                    }
                    else
                    {
                        if((_H_TempTest)&&(_500ms_flick))                   //3,1 档位; 0,2 分钟
                        {
                            videoBufOvenB[3]=seg8_Blank;
                            videoBufOvenB[1]=seg8Font_H;                    //'H'<--->'-'
                        }

                        else
                        {
                            videoBufOvenB[3]=seg8_Blank;                    //'-'
                            videoBufOvenB[1]=seg8_Blank;                    //'-'
                        }
                    }
                    break;
                    //__________________________________________________________________________
                    //||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
                    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
                    case 3:

                    _H_TempTest=(ovenABCD[2][0]&0x08);      //炉面高温提示"H"

                    if(WorkingStateOvenC)                   //update_video_buffer()
                    {
                        if( (ovens.check_oven[i]) && ((ovenABCD[2][0]&0x03)==0) )
                        {
                            if(_500ms_flick)                //检锅状态---->U和H交替
                            {
                                videoBufOvenC[3]=31;        //31=熄灭
                                videoBufOvenC[1]=28;        //28=_U_
                            }
                            else
                            {
                                videoBufOvenC[3]=31;        //31=熄灭
                                videoBufOvenC[1]=31;        //31=熄灭
                            }
                        }
                        else                                //加热状态---->显示档位
                        {
                            if(ovenABCD[2][0]&0x03)         //锅具状态正常,重载锅具检测延时信号!
                            {
                                ovens.check_oven[i]=0;      //锅具异常,5秒钟后,给出提示!
                                ovens.noPan_6sec[i]=5;
                            }

                            if(ovens.PowerLevel[i]==16)     //Boost=16='P'
                            {
                                videoBufOvenC[3]=seg8_Blank;
                                videoBufOvenC[1]=seg8Font_P;
                            }

                            else if((ovens.PowerLevel[i]>=10)&&(ovens.PowerLevel[i]<=15))
                            {
                                videoBufOvenC[3]=ovens.PowerLevel[i]/10;    //"10~~~15"
                                videoBufOvenC[1]=ovens.PowerLevel[i]%10;    //"10~~~15"
                            }

                            else
                            {
                                videoBufOvenC[3]=seg8_Blank;                //灭零or消隐;ovenA
                                videoBufOvenC[1]=ovens.PowerLevel[i];       //="1~9"
                            }
                        }
                    }
                    else                                                    //待机状态---->显示H
                    {
                        if((_H_TempTest)&&(_500ms_flick))                   //3,1 档位; 0,2 分钟
                        {
                            videoBufOvenC[3]=seg8_Blank;
                            videoBufOvenC[1]=seg8Font_H;                    //'H'<--->'-'
                        }

                        else
                        {
                            videoBufOvenC[3]=seg8_Blank;                    //'-'
                            videoBufOvenC[1]=seg8_Blank;                    //'-'
                        }
                    }
                    break;
                    //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
                }///switch (i)
//______________________________________________________________________________________________
//||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
//              ERR_FLAG    7       6       5       4       3       2   1   0
//                          F_T45M  GUO_E   IGBT_E  GUO_TH  IGBT_TH V_L V_H LJ_EER
//              errCode     E5      F3      F4      E1      E2      E4  E3  F1
//==============================================================================================
                switch (i)                          //videoRamOvenA[] 3,1 档位显示; 0,2 分钟显示
                {                                   //videoBufOvenA[] 3,1 档位显示; 0,2 分钟显示
                    ////////////////////////////////////////////////////////////////////////////
                    case 1:
                    errCodeTest=ovenABCD[0][1];             //_H_TempTest
                    if( (errCodeTest) && (WorkingStateOvenA) )
                    {
                            videoBufOvenA[3]=seg8_Blank;    //31=熄灭=Black=Blank
                            videoBufOvenA[1]=seg8Font_E;    //E
                        switch (errCodeTest)
                        {
                            case 0x80:                      //E5
                            videoBufOvenA[0]=seg8Font_E;
                            videoBufOvenA[2]=5;
                            break;

                            case 0x40:                      //F3
                            videoBufOvenA[0]=seg8Font_F;
                            videoBufOvenA[2]=3;
                            break;

                            case 0x20:                      //F4
                            videoBufOvenA[0]=seg8Font_F;
                            videoBufOvenA[2]=4;
                            break;

                            case 0x10:                      //E1
                            videoBufOvenA[0]=seg8Font_E;
                            videoBufOvenA[2]=1;
                            break;

                            case 0x08:                      //E2
                            videoBufOvenA[0]=seg8Font_E;
                            videoBufOvenA[2]=2;
                            break;

                            case 0x04:                      //E4
                            videoBufOvenA[0]=seg8Font_E;
                            videoBufOvenA[2]=4;
                            break;

                            case 0x02:                      //E3
                            videoBufOvenA[0]=seg8Font_E;
                            videoBufOvenA[2]=3;
                            break;

                            //case 0x01:                      //F1
                            //videoBufOvenA[0]=seg8Font_F;
                            //videoBufOvenA[2]=1;
                            //break;
                        }
                    }
                    else
                    {

                        if( ovens.comm_error[1]>=33 )       //F1    通讯错误,自己一侧
                        {
                            videoBufOvenA[0]=seg8Font_F;
                            videoBufOvenA[2]=1;
                        }

                        else if( (WorkingStateOvenA) && (ovens.TimerClock[1]) )
                        {
                            videoBufOvenA[0]=ovens.TimerClock[i]/10;
                            videoBufOvenA[2]=ovens.TimerClock[i]%10;
                        }

                        else
                        {
                            videoBufOvenA[0]=31;            //灭
                            videoBufOvenA[2]=31;            //灭
                        }
                    }
                    break;

                    ////////////////////////////////////////////////////////////////////////////
                    case 2:
                    errCodeTest=ovenABCD[1][1];
                    if( (errCodeTest) && (WorkingStateOvenB) )
                    {
                            videoBufOvenB[3]=seg8_Blank;    //灭
                            videoBufOvenB[1]=seg8Font_E;    //E
                        switch (errCodeTest)
                        {
                            case 0x80:                      //E5
                            videoBufOvenB[0]=seg8Font_E;
                            videoBufOvenB[2]=5;
                            break;

                            case 0x40:                      //F3
                            videoBufOvenB[0]=seg8Font_F;
                            videoBufOvenB[2]=3;
                            break;

                            case 0x20:                      //F4
                            videoBufOvenB[0]=seg8Font_F;
                            videoBufOvenB[2]=4;
                            break;

                            case 0x10:                      //E1
                            videoBufOvenB[0]=seg8Font_E;
                            videoBufOvenB[2]=1;
                            break;

                            case 0x08:                      //E2
                            videoBufOvenB[0]=seg8Font_E;
                            videoBufOvenB[2]=2;
                            break;

                            case 0x04:                      //E4
                            videoBufOvenB[0]=seg8Font_E;
                            videoBufOvenB[2]=4;
                            break;

                            case 0x02:                      //E3
                            videoBufOvenB[0]=seg8Font_E;
                            videoBufOvenB[2]=3;
                            break;

                            //case 0x01:                      //F1
                            //videoBufOvenB[0]=seg8Font_F;
                            //videoBufOvenB[2]=1;
                            //break;

                        }
                    }
                    else
                    {

                        if( ovens.comm_error[2]>=33 )       //F1
                        {
                            videoBufOvenB[0]=seg8Font_F;
                            videoBufOvenB[2]=1;
                        }

                        else if( (WorkingStateOvenB) && (ovens.TimerClock[2]) )
                        {
                            videoBufOvenB[0]=ovens.TimerClock[i]/10;
                            videoBufOvenB[2]=ovens.TimerClock[i]%10;
                        }
                        else
                        {
                            videoBufOvenB[0]=31;            //灭
                            videoBufOvenB[2]=31;            //灭
                        }
                    }
                    break;

                    ////////////////////////////////////////////////////////////////////////////
                    case 3:
                    errCodeTest=ovenABCD[2][1];
                    if( (errCodeTest) && (WorkingStateOvenC) )
                    {
                            videoBufOvenC[3]=seg8_Blank;    //灭
                            videoBufOvenC[1]=seg8Font_E;    //E
                        switch (errCodeTest)
                        {
                            case 0x80:                      //E5
                            videoBufOvenC[0]=seg8Font_E;
                            videoBufOvenC[2]=5;
                            break;

                            case 0x40:                      //F3
                            videoBufOvenC[0]=seg8Font_F;
                            videoBufOvenC[2]=3;
                            break;

                            case 0x20:                      //F4
                            videoBufOvenC[0]=seg8Font_F;
                            videoBufOvenC[2]=4;
                            break;

                            case 0x10:                      //E1
                            videoBufOvenC[0]=seg8Font_E;
                            videoBufOvenC[2]=1;
                            break;

                            case 0x08:                      //E2
                            videoBufOvenC[0]=seg8Font_E;
                            videoBufOvenC[2]=2;
                            break;

                            case 0x04:                      //E4
                            videoBufOvenC[0]=seg8Font_E;
                            videoBufOvenC[2]=4;
                            break;

                            case 0x02:                      //E3
                            videoBufOvenC[0]=seg8Font_E;
                            videoBufOvenC[2]=3;
                            break;

                            //case 0x01:                    //F1
                            //videoBufOvenC[0]=seg8Font_F;
                            //videoBufOvenC[2]=1;
                            //break;
                        }

                    }
                    else
                    {
                        if( ovens.comm_error[3]>=33 )       //F1
                        {
                            videoBufOvenC[0]=seg8Font_F;
                            videoBufOvenC[2]=1;
                        }
                        else if( (WorkingStateOvenC) && (ovens.TimerClock[3]) )
                        {
                            videoBufOvenC[0]=ovens.TimerClock[i]/10;
                            videoBufOvenC[2]=ovens.TimerClock[i]%10;
                        }
                        else
                        {
                            videoBufOvenC[0]=31;            //灭
                            videoBufOvenC[2]=31;            //灭
                        }
                    }
                    break;
                }

            }//三个炉头循环刷新显示数据

        }//非锁键显示

    }//按键正常模式显示
}

/***********************************************************************************************
|^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
| 函数名称 : void setup_default_timer(void)         //void close_work_timer(void)
| 功能描述 : 自动关机/默认定时
| 参    数 :
| 返(回)值 :
|_______________________________________________________________________________________________
*/
void setup_default_timer(void)                      //void close_work_timer(void)
{
    if(_bKeyReloadData)                             //DATA_RAM1.bits.__Flag4==1
    {
        _bKeyReloadData=0;                          //DATA_RAM1.bits.__Flag4=0

        switch (ovens.PowerLevel[ovenfocus])        //focusStove  focusClock
        {
            case 1:
            case 2:
            case 3:
            ovens.DefaultTMR[ovenfocus]=360*60;     //6小时     360 分钟
            break;

            case 4:
            case 5:
            case 6:
            ovens.DefaultTMR[ovenfocus]=180*60;     //3小时     180 分钟
            break;

            case 7:
            case 8:
            ovens.DefaultTMR[ovenfocus]=120*60;     //2小时     120 分钟
            break;

            case 9:
            case 10:
            ovens.DefaultTMR[ovenfocus]=90*60;      //1.5小时   90 分钟
            break;
        }
    }
}