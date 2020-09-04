/*
 *  Power Table Map Headers
 *
 *  Created on: Apr 29, 2020
 *
 *  Author: Coskun ERGAN
 */


#define  _50W       (1)
#define  _100W      (2)
#define  _150W      (3)
#define  _200W      (4)
#define  _250W      (5)
#define  _300W      (6)
#define  _350W      (7)
#define  _400W      (8)
#define  _450W      (9)
#define  _500W      (10)
#define  _550W      (11)
#define  _600W      (12)
#define  _650W      (13)
#define  _700W      (14)
#define  _750W      (15)
#define  _800W      (16)
#define  _850W      (17)
#define  _900W      (18)
#define  _950W      (19)            
#define  _1000W     (20)
#define  _1100W     (21)
#define  _1200W     (22)
#define  _1300W     (23)
#define  _1400W     (24)
#define  _1500W     (25)
#define  _1600W     (26)
#define  _1700W     (27)
#define  _1800W     (28)
#define  _1900W     (29)
#define  _2000W     (30)
#define  _2100W     (31)
#define  _2200W     (32)
#define  _2300W     (33)
#define  _2400W     (34)
#define  _2500W     (35)
#define  _2600W     (36)
#define  _2700W     (37)
#define  _2800W     (38)
#define  _2900W     (39)
#define  _3000W     (40)
#define  _3100W     (41)

// Pan_A=0xC0; Burner_A
#define POWER_TABLE_ZONE1 	\
                        0,  \
                     _50W,  \
                    _100W,  \
                    _150W,  \
                    _200W,  \
                    _250W,  \
                    _350W,  \
                    _600W,  \
                    _1000W, \
                    _1200W, \
                    _1500W
// Pan_B=0x40; Burner_B
#define POWER_TABLE_ZONE2 	\
                        0,  \
                     _50W,  \
                    _100W,  \
                    _150W,  \
                    _200W,  \
                    _250W,  \
                    _350W,  \
                    _600W,  \
                    _1000W, \
                    _1200W, \
                    _1500W
//  Pan_C=0x80; Burner_C
#define POWER_TABLE_ZONE3 	\
                        0,  \
                     _50W,  \
                    _100W,  \
                    _150W,  \
                    _200W,  \
                    _250W,  \
                    _350W,  \
                    _600W,  \
                    _1000W, \
                    _1200W, \
                    _1500W
// Pan_D=0x00; Burner_D												
#define POWER_TABLE_ZONE4 	\
                        0,  \
                     _50W,  \
                    _100W,  \
                    _150W,  \
                    _200W,  \
                    _250W,  \
                    _350W,  \
                    _600W,  \
                    _1000W, \
                    _1200W, \
                    _1500W
                    
// All Zone Reduction Power Table                    
#define POWER_REDUCTION_TABLE    \
				{_1200W,_1000W}, \
				{_1200W,_1000W}, \
				{_1200W,_1000W}, \
				{_1200W,_1000W} 			
						                    