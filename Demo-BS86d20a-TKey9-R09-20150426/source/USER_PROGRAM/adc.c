#if 0
//*************************************************
//启动AD转换
//*************************************************
unsigned int adc(u8 ch)
{
    unsigned int adv;
    _tse=0;
    _ade=0;         //disable A/D interrupt
    _vrefp_ext=1;
    _adcr1=0x04;    //select fSYS/8 as A/D clock and switch off 1.19V
    _adcen=1;
    _pbs0=0xff;
    _pbs1|=0x03;
    _adcr0=0x30|ch;

//  if(DATA_RAM1.bits.__Flag4==0)_acerl=0xf8;
//  else _acerl=0x00;  //select AN1 channel to A/D converter
//  _acerl=0xf8;

    _start = 0;
    _start = 1;
    _start = 0;
    _clrwdt();
    while(_adbz == 1);
    adv = _adrh*256+_adrl;
    return adv;
}
//********       adc_enhanced         ********
//***  ADC检测6次，去除最大最小值，取平均  ***
unsigned int adc_enhanced(u8 ch1)
{
    unsigned char i;
    unsigned int ad_buf = 0;
    unsigned int ad_res = 0;

    for(i=0;i<6;i++)
    {
        _clrwdt();
        ad_buf = adc(ch1);
        ad_res += ad_buf;
    }
    _adcen=1;
    return (ad_res/6);
}
//********       adc_Calculation        ********
//***  判断pd0口电压范围  ***
void adc_Calculation()
{

/*
      Temperature_a=adc_enhanced(3);
      ad_buer[0]=Temperature_a*100/819;
      Temperature_b=adc_enhanced(1);
      ad_buer[1]=Temperature_b*100/819;
      Temperature_c=adc_enhanced(4);
      ad_buer[2]=Temperature_c*100/819;
      Temperature_d=adc_enhanced(2);
      ad_buer[3]=Temperature_d*100/819;
      */

}
#endif