
#ifndef _TYPEDEF_H
#define _TYPEDEF_H


typedef enum 
{
	SYSTEM_OFF,	
	SYSTEM_ON,	
	SYSTEM_LOCK	
}System_t;

typedef enum 
{
	NO_ERROR=			0x00,	
	OVERHEAT=			0x01,
	NO_CONNECTION_NTC=	0x02,
	NO_CONNECTION_OVEN=	0x04,
	IGBT_OVERHEAT=		0x08,
	LOW_VOLTAGE=		0x10,
	HIGH_VOLTAGE=		0x20
}Oven_Error_t;

typedef enum 
{
	ZONE1,	
	ZONE2,	
	ZONE3,
	ZONE4,
	ZONE_NONE	
}Zone_t;

typedef enum 
{
	STEP_0,	
	STEP_1,	
	STEP_2,
	STEP_3,
	STEP_4,
	STEP_5,
	STEP_6,
	STEP_7,
	STEP_8,
	STEP_9,
	STEP_BOOST
}OvenStep_t;

typedef enum
{
  RESET = 0,
  SET = !RESET
} FlagStatus;


#endif
