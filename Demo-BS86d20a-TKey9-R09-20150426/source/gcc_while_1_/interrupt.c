

#include "..\gcc_while_1_\include.h"



//数码管:正向位置;共阴极;正向连接
uint8_t	const	Tab_Led_seg7[]	=
								{
									0xF6,0x12,0xD5,0x97,0x33,0xA7,0xE7,0x92,0xF7,0xB7,
									0xF3,0x67,0xE4,0x57,0xE5,0xE1,0x00,0xFF
								};
//0-9,A-F,灭


uint8   showcache[] = { 0,  1, 2, 3, 4, 8 };

uint8   nBeep;



//3Wb1mZqBNi

void DisplayLEDs(uint8 index)
{
	
	uint8 dispData,temp;
	
	temp = showcache[index];
		
	dispData = Tab_Led_seg7[temp];
	PC &= 0XF0;
	PC |= (dispData&0X0f);
	PD &= 0XF0;
	PD  |= (dispData>>4);
	/*
	PD0 =1;
	PD1 =1;
	PD2 =1;
	PD3 =1;	
	*/	
	
	
}

void DarkAllLED(void)   //共阴数码管
{
	num1_com1 = 1;
	num2_com2 = 1;
	num3_com3 = 1;
	num4_com4 = 1;
	dot1_com5 = 1;
}
void allLEDlight(void)  //共阴数码管
{
	num1_com1 = 0;
	num2_com2 = 0;
	num3_com3 = 0;
	num4_com4 = 0;
	dot1_com5 = 0;
	PC |= 0x0F;
	PD |= 0x0F;	
	}




//-----------------------------------
// Timer Interrupt Service Routine
//-----------------------------------

void __attribute((interrupt(0x0c))) ISR_TMR_1ms(void)

//#pragma vector ISR_TMR_1ms @ 0x0c
//void ISR_TMR_1ms(void)
{
	static uint8 dispIndex=0;
	static uint8 nCnt;
	
	nCnt++;
	if(nBeep) { BeepIO = BeepON; nBeep--; }
	if(0 == nBeep ) { BeepIO = BeepOFF; }
	
	if( dispIndex >= 6) dispIndex = 0;	
	dispIndex++;
	
	if( dispIndex == 1) { DarkAllLED(); DisplayLEDs(dispIndex); num1_com1 = 0; }
	if( dispIndex == 2) { DarkAllLED(); DisplayLEDs(dispIndex); num2_com2 = 0; }
	if( dispIndex == 3) { DarkAllLED(); DisplayLEDs(dispIndex); num3_com3 = 0; }
	if( dispIndex == 4) { DarkAllLED(); DisplayLEDs(dispIndex); num4_com4 = 0; }
	if( dispIndex == 5) { DarkAllLED(); DisplayLEDs(dispIndex); dot1_com5 = 0; }			
	
	
	//if(nCnt>=100&&nCnt<=200)  darkallLED();
	//if(nCnt>=201)
	
	//FM_Loop_1MSec = TRUE;
	
	LEDout = ~LEDout;
	
	/*
    
    if( wCountDelay )           // Main Loop Counter for 20ms!        
	{
	   --wCountDelay;
	}
	else //wCountDelay == 0
	{
	   wCountDelay = WAIT_COUNT - 1;
	   FM_Loop_20MSec = TRUE;	
	}

	//_stma0f 	= 0; //When comparato A match is used, clear this flag in ISR_STM
	*/

}



