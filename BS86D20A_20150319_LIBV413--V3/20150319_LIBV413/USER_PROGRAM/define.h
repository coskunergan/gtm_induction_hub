
/*
 *  Define Pin Map Headers
 *
 *  Created on: Apr 25, 2020
 *
 *  Author: Coskun ERGAN
 */
 
 #define SOFTWARE_VERSION  10
 #define HARDWARE_VERSION  10
  
#define ST_CP_595_pin_low   _pc2=0 
#define ST_CP_595_pin_high  _pc2=1
#define SH_CP_595_pin_low  	_pc3=0 
#define SH_CP_595_pin_high  _pc3=1 
#define DS_595_pin_low   	_pc1=0	 
#define DS_595_pin_high   	_pc1=1

#define BEEP_ON         _tm0pc1=1
#define BEEP_OFF        _tm0pc1=0  

#define Relay_Pull()    _pa4=1
#define Relay_Zero()    _pa4=0

#define FAN_AB_RUN()    _pd0=1
#define FAN_AB_OFF()    _pd0=0

#define FAN_CD_RUN()    _pd3=1
#define FAN_CD_OFF()    _pd3=0

#define KEY_BEEP_MS   	200
#define START_BEEP_MS   500
#define ALARM_BEEP_MS   500
#define ALARM_BEEP_TIMEOUT  30
#define MENU_TIMEOUT    50
#define MENU_SHOW_TIME  10
#define ONOFF_KEY_LONG_PRESS_TIME 30
#define LOCK_KEY_LONG_PRESS_TIME 30
#define VERSION_SHOW_LONG_PRESS_TIME 30
#define LOCK_KEY_DISPLAY_TIMEOUT 20
#define SYSTEM_OFF_TIMEOUT  60
#define BOOST_TIMER   300
#define MULTI_KEY_FAIL_TIME  100
#define OVEN_START_TIMEOUT   50
#define OVEN_EXIT_TIMEOUT    600
#define OVEN_COMMUNICATION_TIMEOUT 250
#define DEFAULT_TIME_VALUE 10
#define TIMER_LONG_PRESS_TIME  20
//---------------------------
#define POWER_LIMIT  2800
//---------------------------

#define KEY_ON_OFF		4
#define KEY_LOCK		8
#define KEY_TIMER		1
#define KEY_BOOST		2
#define KEY_ZONE1		(1<<12)
#define KEY_ZONE2		(2<<12)
#define KEY_ZONE3		(128<<8)
#define KEY_ZONE4		(64<<8)
#define KEY_S1			16
#define KEY_S2			32
#define KEY_S3			(4<<8)
#define KEY_S4			(2<<8)
#define KEY_S5			128
#define KEY_S6			64

#define disableinterrupt() 	_emi=0
#define enableinterrupt() 	_emi=1
