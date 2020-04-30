/***********************************************************************************************
|^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
| 函数名称 :    void Display_number(u8 number[])
| 功能描述 :    显示传入的数值，
| 参    数 :    需要显示的值
| 返(回)值 :    无
|_______________________________________________________________________________________________
***********************************************************************************************/
//==============================================================================================
#if 0
//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
void Display_error(void)                            //userloop, superloop
{
    if(HintLock5s>0)                                //(a_muber[6]>0) //锁键提示 'Lo'
    {

        if(DATA_RAM.bits.__flag_key3)
        {
            led_number[4]=15;
            led_number[5]=14;
        }
        else
        {
            led_number[4]=10;
            led_number[5]=10;
        }

        if(SystemActivity==0)                       //DATA_RAM.bits.__flag_key2
        {
            for(i=0;i<3;i++)
            {
                if(h_delay[i]>0)
                     led_number[i]=11;              //锁键关机 'H' 常亮
                else led_number[i]=10;
            }

            for(i=0;i<3;i++)
            { abcde_dian[i]=0xff;   }               //灭点
        }
    }
    else                                            //非锁键显示
    {
        if(SystemActivity)                          //DATA_RAM.bits.__flag_key2
        {
            if(work_state==0)
            {
                 if(ban_hao>0)
                 {
                    led_number[0]=1;
                    led_number[1]=5;
                    led_number[2]=7;
                    led_number[5]=10;
                    led_number[4]=10;
                 }
                 else
                 {
                    for(i=0;i<3;i++)
                    {
                        abcde_dian[i]=0xff;

                        if(h_delay[i]>0)
                        {
                            if(DATA_RAM.bits.__flag_key3)led_number[i]=11; //待机 'H'<-->'0'
                            else led_number[i]=0;
                        }
                        else led_number[i]=ovenA2B1C0[i];

                        TM_timer[i]=0;
                        ovenA2B1C0[i]=0;
                    }
                    led_number[4]=10;
                    led_number[5]=10;

                 }

            }
            else if(work_state==1)
            {
                //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
                //...............................................炉头小数点
                //______________________________________________________________________________
                if(DATA_RAM.bits.__flag_key3)
                {
                    if(ovenfocus==4)               //默认提醒闹钟显示 focusStove  focusClock
                    {
                        for(i=0;i<3;i++)
                        {
                            if(TM_timer[i]>0)
                                 abcde_dian[i]=0xfe;
                            else abcde_dian[i]=0xff;
                        }
                    }
                    else
                    {
                        for(i=0;i<3;i++)            //炉头焦点,不需要丢失,InOperationFlag
                        {
                            if(i==ovenfocus)       //当前炉头/焦点炉头 focusStove focusClock
                            {
                                //if(pwm_bur[focusStove]>1)
                                {
                                    if((DATA_RAM.bits.__flag_key7)||(TM_timer[ovenfocus]>0))
                                            abcde_dian[ovenfocus]=0xfe;
                                    else    abcde_dian[ovenfocus]=0xff;
                                }
                            }
                            else
                            {
                                if(TM_timer[i]>0)
                                     abcde_dian[i]=0xfe;
                                else abcde_dian[i]=0xff;
                            }
                        }
                    }

                }
                else
                {
                    if(ovenfocus==4)               //默认提醒闹钟显示 focusStove  focusClock
                    {
                        for(i=0;i<3;i++)
                        {
                            if(TM_timer[i]>0)
                                 abcde_dian[i]=0xfe;
                            else abcde_dian[i]=0xff;
                        }
                    }
                    else
                    {
                        for(i=0;i<3;i++)
                        {
                            if(i==ovenfocus)       //当前炉头/焦点炉头 focusStove focusClock
                            {
                                abcde_dian[ovenfocus]=0xff;
//                              if(pwm_bur[focusStove]>1)
//                              {
//                                  if(DATA_RAM.bits.__flag_key7)       //DATA_RAM.bits.__flag_key7 操作闹钟
//                                           abcde_dian[focusStove]=0xff;
//                                  else
//                                  {
//                                      if(TM_timer[focusStove]>0)
//                                           abcde_dian[focusStove]=0xfe;
//                                      else abcde_dian[focusStove]=0xff;
//                                  }
//                              }
                            }
                            else
                            {
                                if(TM_timer[i]>0)
                                     abcde_dian[i]=0xfe;
                                else abcde_dian[i]=0xff;
                            }
                        }
                    }
                }
                //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
                //...............................................炉头数码管
                //______________________________________________________________________________
                for(i=0;i<3;i++)                                //i=0, 1, 2  ovenC, ovenB, ovenA
                {
                    if(ovenA2B1C0[i]>0)
                    {
                        led_number[i]=ovenA2B1C0[i];            //非0档, 显示档位
                    }
                    else
                    {
                        if( (i==ovenfocus)&&(u8Beep_30s==0) )   //当前焦点炉头 focusStove focusClock
                        {
                            led_number[ovenfocus]=ovenA2B1C0[ovenfocus];
                        }
                        else
                        {
                            if(h_delay[i]>0)
                            {
                                if(DATA_RAM.bits.__flag_key3)
                                     led_number[i]=11;          //有炉头,工作中...,'H'
                                else
                                {   if(i==ovenfocus)
                                         led_number[i]=0;       //焦点炉头,   H <---> 0
                                    else led_number[i]=10;      //非焦点,零档炉头, 'H' 闪烁
                                }
                            }
                            else led_number[i]=ovenA2B1C0[i];     //闪烁完成了...
                        }
                    }
                }
                //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
                //...............................................定时数码管,只有一个,显示当前的.
                //______________________________________________________________________________
                //if(TM_timer[focusStove]>0)          //当前炉头/焦点炉头 focusStove focusClock
                if(ovenfocus==4)
                {

                    if(DATA_RAM.bits.__flag_key7)           //闹钟,调节,设置,设定中...
                    {
                        if(DATA_RAM.bits.__flag_key3)
                        {
                            led_number[5]=TM_timer[ovenfocus]/10;
                            led_number[4]=TM_timer[ovenfocus]%10;
                        }
                        else
                        {
                            led_number[5]=10;
                            led_number[4]=10;
                        }
                    }
                    else
                    {
                        //if(TM_timer[focusClock]>0)        //闹钟,运行中....
                        {
                            led_number[5]=TM_timer[ovenfocus]/10;
                            led_number[4]=TM_timer[ovenfocus]%10;
                        }
                    }
                }
                else
                {
                    if(DATA_RAM.bits.__flag_key7)
                    {
                        if(DATA_RAM.bits.__flag_key3)
                        {
                            led_number[5]=TM_timer[ovenfocus]/10;
                            led_number[4]=TM_timer[ovenfocus]%10;
                        }
                        else
                        {
                            led_number[5]=10;
                            led_number[4]=10;
                        }
                    }
                    else
                    {
                        if(TM_timer[ovenfocus]>0)
                        {
                            led_number[5]=TM_timer[ovenfocus]/10;
                            led_number[4]=TM_timer[ovenfocus]%10;
                        }
                        else
                        {
                            if(u8Beep_30s>0)        //定时结束, 30提醒期间, 闹钟数码管,显示'00'
                            {
                                led_number[5]=0;
                                led_number[4]=0;
                            }
                            else
                            {
                                led_number[5]=10;   //LED数码管 十位
                                led_number[4]=10;   //LED数码管 个位
                            }
                        }

                    }
                }
                //~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
            }
            else if(work_state==2)                  //调整结束,进行加热
            {
                //------------点--------------------//
                if(TM_timer[4]>0)
                {
                    if(TM_timer[0]>0)   abcde_dian[0]=0xfe;     //和段碼相与, 定时指示
                    else                abcde_dian[0]=0xff;

                    if(TM_timer[1]>0)   abcde_dian[1]=0xfe;
                    else                abcde_dian[1]=0xff;

                    if(TM_timer[2]>0)   abcde_dian[2]=0xfe;
                    else                abcde_dian[2]=0xff;

                    led_number[5]=TM_timer[4]/10;
                    led_number[4]=TM_timer[4]%10;
                }
                else
                {
                    if(TM_timer[0]>0)
                    {
                        if(DATA_RAM.bits.__flag_key3)abcde_dian[0]=0xfe;
                        else abcde_dian[0]=0xff;

                        if(TM_timer[1]>0)abcde_dian[1]=0xfe;
                        else abcde_dian[1]=0xff;

                        if(TM_timer[2]>0)abcde_dian[2]=0xfe;
                        else abcde_dian[2]=0xff;

                        led_number[5]=TM_timer[0]/10;
                        led_number[4]=TM_timer[0]%10;
                    }
                    else
                    {
                        if(TM_timer[1]>0)
                        {
                            if(DATA_RAM.bits.__flag_key3)abcde_dian[1]=0xfe;
                            else abcde_dian[1]=0xff;

                            if(TM_timer[0]>0)abcde_dian[0]=0xfe;
                            else abcde_dian[0]=0xff;
                            if(TM_timer[2]>0)abcde_dian[2]=0xfe;
                            else abcde_dian[2]=0xff;
                            led_number[5]=TM_timer[1]/10;
                            led_number[4]=TM_timer[1]%10;
                        }
                        else
                        {
                            if(TM_timer[2]>0)
                            {
                                if(DATA_RAM.bits.__flag_key3)abcde_dian[2]=0xfe;
                                else abcde_dian[2]=0xff;

                                if(TM_timer[0]>0)abcde_dian[0]=0xfe;
                                else abcde_dian[0]=0xff;
                                if(TM_timer[1]>0)abcde_dian[1]=0xfd;
                                else abcde_dian[1]=0xff;
                                led_number[5]=TM_timer[2]/10;
                                led_number[4]=TM_timer[2]%10;
                            }
                            else
                            {
                                for(i=0;i<3;i++)
                                {
                                    abcde_dian[i]=0xff;
                                    led_number[5]=10;
                                    led_number[4]=10;
                                }
                            }
                        }
                    }
                }

                //------------数码管--------------------//
                /*
                for(i=0;i<3;i++)
                {
                    if(abcde_lu[i]>0)
                    {
                        led_number[i]=abcde_lu[i];
                    }
                    else
                    {
                        if(h_delay[i]>0)
                        {
                            if(DATA_RAM.bits.__flag_key3)led_number[i]=11;
                            else led_number[i]=10;
                        }
                        else led_number[i]=abcde_lu[i];
                    }
                }
                */
            }
        }
        else    //>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>关机状态显示
        {
            for(i=0;i<3;i++) abcde_dian[i]=0xff;

            if(DATA_RAM1.bits.__Flag7)
            {
                for(i=0;i<3;i++)
                {
                    led_number[i]=0;
                }

                led_number[4]=0;
                led_number[5]=0;

                if(BeepCnt==0)                      //fh???
                {
                    DATA_RAM1.bits.__Flag7=0;
                }
            }
            else
            {
                if(_bKeyAbnormal)                   //DATA_RAM1.bits.__Flag8)
                {
                    led_number[0]=10;
                    led_number[4]=10;
                    led_number[5]=10;

                    if(a_muber[10]<500)             //'Er03'
                    {
                        led_number[2]=12;           //'E'=12 ovenA led_number[2]
                        led_number[1]=13;           //'r'=13

                        BeepCnt=BEEP_300MS;
                    }
                    else if((a_muber[10]>=500)&&(a_muber[10]<1000))
                    {
                        led_number[1]=10;
                        led_number[2]=10;
                        BeepCnt=0;
                    }
                    else if((a_muber[10]>=1000)&&(a_muber[10]<1500))
                    {
                        led_number[2]=0;
                        led_number[1]=3;
                        BeepCnt=BEEP_300MS;
                    }
                    else if((a_muber[10]>=1500)&&(a_muber[10]<2000))
                    {
                        led_number[1]=10;
                        led_number[2]=10;
                        BeepCnt=0;
                    }
                    else a_muber[10]=0;
                }
                else
                {
                    for(i=0;i<3;i++)
                    {
                        if(h_delay[i]>0)led_number[i]=11;        //没有锁键,关机状态
                        else led_number[i]=10;
                    }

                    led_number[4]=10;
                    led_number[5]=10;
                }
            }
        }
    }
}

//;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
#endif
////////////////////////////////////////////////////////////////////////////////////////////////