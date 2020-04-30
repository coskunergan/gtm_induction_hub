

#include "..\MAIN_PROGRAM_fh0620\MAIN_PROGRAM_V10X.H"
#include "..\gcc_while_1_\typedef.H"
#include "data.h"


extern unsigned char POWER_A_TMP;
extern unsigned char INDEX_SWCHK;
extern unsigned char BOOST_FLAG;


unsigned char POWER_SET;
unsigned char WHICH_PAN;


uint8_t BRIDGE_MODE_AB;             //BridgePattern.bits.b3
uint8_t BRIDGE_MODE_CD;             //BridgePattern.bits.b7

//==========================================================================
uint16_t RomCodeCheck32B( const u8 * pu16CodeBuf,  u16 CodeCheckSumStep );


//==========================================================================
#define  _000_W     (0)
//----------------------------------
#define  _050_W     (1)             //1*50W=50W
#define  _075_W     (2)
#define  _100_W     (3)
#define  _150_W     (4)
#define  _200_W     (5)
#define  _250_W     (6)
#define  _350_W     (7)
#define  _600_W     (8)
#define  _800_W     (8)
#define  _900_W     (9)
//----------------------------------
#define  _1000W     (10)
#define  _1100W     (11)
#define  _1200W     (12)
#define  _1300W     (13)
#define  _1400W     (14)
#define  _1500W     (15)
#define  _1600W     (16)
#define  _1700W     (17)
#define  _1800W     (18)
#define  _1900W     (19)
#define  _2000W     (20)
#define  _2100W     (21)
#define  _2200W     (22)
#define  _2300W     (23)
#define  _2400W     (24)
#define  _2500W     (25)
#define  _2600W     (26)
#define  _2700W     (27)
#define  _2800W     (28)
#define  _2900W     (29)
#define  _3000W     (30)
#define  _3100W     (31)

//==========================================================================
#define  QQ160_N_A  ( 1)        // 9/1500    N/A    10分钟/1300   20分钟/1000
#define  QQ160_P_1  ( 2)        // 9/1200   P/1500  10分钟/1200   20分钟/1000

#define  QQ180_N_A  ( 3)        // 9/2000    N/A    10分钟/1800   20分钟/1500
#define  QQ180_P_1  ( 4)        // 9/2300   P/2600  10分钟/1800   20分钟/1500
#define  QQ180_P_2  ( 5)        // 9/1800   P/2300  10分钟/1500   20分钟/1500
#define  QQ180_P_3  ( 6)        // 9/1500   P/2000  10分钟/1500   20分钟/1500
#define  QQ180_P_4  ( 7)        // 9/1200   P/1500  10分钟/1200   20分钟/1000

#define  QQ210_N_A  ( 8)        // 9/2300    N/A    10分钟/2000   20分钟/1600
#define  QQ210_P_1  ( 9)        // 9/2300   P/2600  10分钟/2000   20分钟/1600
#define  QQ210_P_2  (10)        // 9/2000   P/2300  10分钟/2000   20分钟/1600
#define  QQ210_P_3  (11)        // 9/1800   P/2300  10分钟/1800   20分钟/1600

#define  QQ280_N_A  (12)        // 9/2300    N/A    10分钟/2300   20分钟/2000
#define  QQ280_P_1  (13)        // 9/2300   P/2600  10分钟/2300   20分钟/2000
#define  QQ280_P_2  (14)        // 9/2300   P/3000  10分钟/2300   20分钟/2000
//==========================================================================


#if 0x00
//--------------------------------------------------------------------------
const uint8 TAB_20_Minute[] =
                            {   //20分钟后,功率调整表格
                                0x0000,
                                //----------
                                _1000W,         //QQ160_N_A     1
                                _1000W,
                                //----------
                                _1500W,         //QQ180_N_A     3
                                _1500W,
                                _1500W,
                                _1500W,
                                _1000W,         //QQ180_P_4     7
                                //----------
                                _1600W,         //QQ210_N_A     8
                                _1600W,
                                _1600W,
                                //----------
                                _2000W,         //QQ280_N_A     11
                                _2000W,
                                _2000W,         //              13
                                //----------
                                0x0000,
                            };
//--------------------------------------------------------------------------
const uint8 TAB_10_Minute[] =
                            {   //10分钟后,功率调整表格
                                0x0000,
                                //----------
                                _1300W,         //QQ160_N_A     1
                                _1200W,         //QQ160_P_1
                                //----------
                                _1800W,         //QQ180_N_A     3
                                _1500W,
                                _1500W,
                                _1800W,
                                _1200W,         //QQ180_P_4     7
                                //----------
                                _2000W,         //QQ210_N_A     8
                                _2000W,
                                _1800W,         //QQ210_P_2
                                //----------
                                _2300W,         //QQ280_N_A     11
                                _2300W,
                                _2300W,         //              13
                                //----------
                                0x0000,
                            };
#endif

//  QQ160: 1200/1500,1000, 600

//  QQ180: 2000/none,1300,1000
//  QQ180: 1500/2000,1300,1000
//  QQ180: 1800/2300,1300,1000
//  QQ180: 2300/2600,1500,1000

//  QQ210: 1800/2300,1500,1000
//  QQ210: 2000/2300,1500,1000
//  QQ210: 2300/2600,1800,1300,1000

//  QQ280: 2300/3000,1800,1300,1000


//  2*160(1200/1500W)+180(1800/2300W)+210(2300/2600W)  7200W


/***************************************************************************
*|﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋
*|  炉头,线盘,各种组合,功率配置表
*|  Burner_Stove_Oven_Hob_Pan; 主板右bit7=1＋面板左bit6=1; Hob_Oven_A==0xC0
*|__________________________________________________________________________
*/
const uint8 TAB_POW_A[] =   {
                                0x0000,
                                //--------------
                                _100_W,     //1
                                _150_W,     //2
                                _200_W,     //3
                                _250_W,     //4
                                _350_W,     //5
                                //----------//6
                                _600_W,
                                //==========//7     线盘φ=180
                                _1000W,
                                //----------//8
                                _1300W,
                                //----------//9
                                _1500W,
                                _2000W,     //P     Boost==[P^9]
                                //------------------------------
                                _1500W,     //11    10分钟后
                                _1500W,     //12    20分钟后
                                //--------------
                                0x0000,
                            };
/***************************************************************************
*|﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋
*|  炉头,线盘,各种组合,功率配置表
*|  Burner_Stove_Oven_Hob_Pan; 主板右bit7=0＋面板左bit6=1; Hob_Oven_B==0x40
*|__________________________________________________________________________
*/
const uint8 TAB_POW_B[] =   {
                                0x0000,
                                //--------------
                                _050_W,     //1
                                _100_W,     //2
                                _150_W,     //3
                                _200_W,     //4
                                _250_W,     //5
                                //----------//6
                                _350_W,
                                //==========//7     线盘φ=160
                                _600_W,
                                //----------//8
                                _1000W,
                                //----------//9
                                _1200W,
                                _1500W,     //P     Boost[P]
                                //--------------------------
                                _1200W,     //11    10分钟后
                                _1000W,     //12    20分钟后
                                0x0000,
                            };
/***************************************************************************
*|﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋
*|  炉头,线盘,各种组合,功率配置表
*|  Burner_Stove_Oven_Hob_Pan; 主板右bit7=1＋面板右bit6=0; Hob_Oven_C==0x80
*|__________________________________________________________________________
*/
const uint8 TAB_POW_C[] =   {
                                0x0000,
                                //--------------
                                _100_W,     //1
                                _150_W,     //2
                                _200_W,     //3
                                _250_W,     //4
                                _350_W,     //5
                                //----------//6
                                _600_W,
                                //==========//7     线盘φ=180
                                _1000W,
                                //----------//8
                                _1300W,
                                //----------//9
                                _1500W,
                                _2000W,     //P     Boost==[P^9]
                                //------------------------------
                                _1500W,     //11    10分钟后
                                _1500W,     //12    20分钟后
                                //--------------
                                0x0000,
                            };
/***************************************************************************
*|﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋
*|  炉头,线盘,各种组合,功率配置表
*|  Burner_Stove_Oven_Hob_Pan; 主板左bit7=0＋面板右bit6=0; Hob_Oven_D==0x80
*|__________________________________________________________________________
*/
const uint8 TAB_POW_D[] =   {
                                0x0000,
                                //--------------    Hob_Oven_D=0x00
                                _050_W,     //1
                                _100_W,     //2
                                _150_W,     //3
                                _200_W,     //4
                                _250_W,     //5
                                //----------//6
                                _350_W,
                                //==========//7     线盘φ=160
                                _600_W,
                                //----------//8
                                _1000W,
                                //----------//9
                                _1200W,
                                _1500W,     //P     Boost==[P^9]
                                //------------------------------
                                _1200W,     //11    10分钟后
                                _1000W,     //12    20分钟后
                                //--------------
                                0x0000,
                            };
//;-------------------------------------------------------------------------

#define     AddressPan_A    (0xC0)
#define     AddressPan_B    (0x40)
#define     AddressPan_C    (0x80)
#define     AddressPan_D    (0x00)

const uint8  XFD2017[] = {0x00,0x01,0x02,0x03,0x04,0x05,0x06,0x07,'X',0x88};

void SWITCH_KEY_POWER (void )                               //@500ms
{
    _nop();

    switch(WHICH_PAN)
    {
        ////////////////////////////////////////////////////////////
        case 'A':

        if( (POWER_SET>=9)&&(A_10min_Flag) )                //10分钟
        {
            POWER_A_TMP = TAB_POW_A[11];
        }

        else if( (POWER_SET>=9)&&(A_20min_Flag) )           //20分钟
        {
            POWER_A_TMP = TAB_POW_A[12];
        }

        else
        {
            if(POWER_SET<9)
            {
                A_10_20_Minute  = 0 ;
                A_10min_Flag    = 0 ;
                A_20min_Flag    = 0 ;
            }

            POWER_A_TMP = TAB_POW_A [POWER_SET];
        }

        POWER_A_TMP |= AddressPan_A;
        _nop();
        break;

        ////////////////////////////////////////////////////////////
        case 'B':

        if( (POWER_SET>=9)&&(B_10min_Flag) )                //10分钟
        {
            POWER_A_TMP = TAB_POW_B[11];
        }

        else if( (POWER_SET>=9)&&(B_20min_Flag) )           //20分钟
        {
            POWER_A_TMP = TAB_POW_B[12];
        }

        else
        {
            if(POWER_SET<9)
            {
                B_10_20_Minute  = 0 ;
                B_10min_Flag    = 0 ;
                B_20min_Flag    = 0 ;
            }

            POWER_A_TMP = TAB_POW_B [POWER_SET];


        }

        POWER_A_TMP |= AddressPan_B;
        _nop();
        break;

        ////////////////////////////////////////////////////////////
        case 'C':
        if( (POWER_SET>=9)&&(C_10min_Flag) )                //10分钟
        {
            POWER_A_TMP = TAB_POW_C[11];
        }

        else if( (POWER_SET>=9)&&(C_20min_Flag) )           //20分钟
        {
            POWER_A_TMP = TAB_POW_C[12];
        }

        else
        {
            if(POWER_SET<9)
            {
                C_10_20_Minute  = 0 ;
                C_10min_Flag    = 0 ;
                C_20min_Flag    = 0 ;
            }


            POWER_A_TMP = TAB_POW_C [POWER_SET];
        }

        POWER_A_TMP |= AddressPan_C;
        _nop();
        break;

        ////////////////////////////////////////////////////////////
        case 'D':

        if( (POWER_SET>=9)&&(D_10min_Flag) )                //10分钟
        {
            POWER_A_TMP = TAB_POW_D[11];
        }

        else if( (POWER_SET>=9)&&(D_20min_Flag) )           //20分钟
        {
            POWER_A_TMP = TAB_POW_D[12];
        }

        else
        {
            if(POWER_SET<9)
            {
                D_10_20_Minute  = 0 ;
                D_10min_Flag    = 0 ;
                D_20min_Flag    = 0 ;
            }

            POWER_A_TMP = TAB_POW_D [POWER_SET];
        }

        POWER_A_TMP |= AddressPan_D;
        _nop();
        break;
    }
}



/***************************************************************************
*|﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋
*|  DEFINE_ISR(name, vector)
*|  auto backup: a(ACC), SMOD, Status, MP1L, MP1H, TBLP, TBHP
*|  汇编文件调用  @16.4ms-switch
*|__________________________________________________________________________
============================================================================
void INC_RAM_INDEX ( void )
{
    static uint8_t IndexRamPart;
    static uint8_t IndexRamBank;

    unsigned char XFD8;

    //if(chkFlag7_XOR == 0)
    {

        INDEX_SWCHK++;

        //#if  0

        if(( INDEX_SWCHK <= (9*5+7) )&&( INDEX_SWCHK >= 1 ) ) //1~52; 检测Ram
        {
            if( IndexRamPart >= 9 )
            {
                IndexRamPart=0;
                IndexRamBank++;
                if(IndexRamBank >= 6)
                {
                    IndexRamBank = 0;
                }
            }
            _nop();

            //-------------------switch or if--------------------
            switch(IndexRamPart)
            {
                default:
                        U8_STARTADDR = (0x80);
                        _nop();
                        break;
                case 0:
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                U8_STARTADDR    = IndexRamBank;
                U8_STARTADDR  <<= 8;
                U8_STARTADDR   |= IndexRamPart*15+0x80;
                _nop();
                break;

                case 8:
                U8_STARTADDR    = IndexRamBank;
                U8_STARTADDR  <<= 8;
                U8_STARTADDR   |= 0xF0;
                _nop();
                break;
            }
            //-------------------switch or if--------------------
            IndexRamPart++;
            _nop();
            //-------------------switch or if--------------------
        }

        if( INDEX_SWCHK == 53 )                     //check Program Counter
        {
            _nop();
            XFD8 = 8;
            if(XFD2017[XFD8]=='X')                  //"0x58"
                    errFlag7_PCP = 0;
            else    errFlag7_PCP = 1;

        }

        //#endif

        if( IndexSWcheck>=70 )
            IndexSWcheck = 0 ;

        //chkFlag7_XOR = 1;         //每次测试到12分钟时就自动关机, fh0807
    }

}//*/


static volatile unsigned int        RomCodeCheckSum;
static volatile unsigned int        CodeCheckSum;
static volatile unsigned int        RomCheckSum;

/***************************************************************************
*|﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋
*|  DEFINE_ISR(name, vector)
*|  auto backup: a(ACC), SMOD, Status, MP1L, MP1H, TBLP, TBHP
*|__________________________________________________________________________
============================================================================
void CODE_CHECK_SUM ( void )        //汇编文件调用  @16.4ms-switch
{
    static volatile uint8_t u8cnt=0;
    static volatile uint16_t IndexRomDuty=0;

    _nop();

    //ROM分片校验, 54~69=16
    if( ( INDEX_SWCHK >= 54 )&&( INDEX_SWCHK <= (54+15) ) )
    {
        RomCodeCheckSum=RomCodeCheck32B((const u8*)(IndexRomDuty*32+0),RomCodeCheckSum);

        if(++u8cnt==15)
        {
            _nop();
            u8cnt=0;
        }
        if(++IndexRomDuty >= 256)
        {
            _nop();
            IndexRomDuty = 0;

            //if( RomCodeCheckSum != (*RomCumulateSum) )
            //     { SetBit(SERR_FLAG, ROM_E ); }
            //else { ClrBit(SERR_FLAG, ROM_E ); }

            RomCodeCheckSum = 0 ;
            RomCheckSum = 0;

        }

        if(INDEX_SWCHK==69)
        _nop();
    }

}//*/


/***************************************************************************
*|﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋
*|  RomCheckSum
*|  CodeCheckSum
*|  RomCodeCheckSum
*|--------------------------------------------------------------------------
*|  DEFINE_ISR(name, vector)
*|  auto backup: a(ACC), SMOD, Status, MP1L, MP1H, TBLP, TBHP
*|__________________________________________________________________________
============================================================================
uint16_t RomCodeCheck32B( const  u8 *pu16CodeBuf, u16 CodeCheckSumStep )
{
    unsigned char       RomIncCnt_u8 = 0;
    unsigned char const  *pRomData_u16;

    CodeCheckSum = CodeCheckSumStep;
    pRomData_u16 =  pu16CodeBuf;

    for(RomIncCnt_u8=0; RomIncCnt_u8 < 32; RomIncCnt_u8++)
    {
        _tbhp= (uint16_t)pRomData_u16>>8;
        _nop();
        _tblp= (uint16_t)pRomData_u16>>0;
        _nop();
        asm("Ltabrd _CodeCheckSum[0]");             //RomCode_LOW_BYTE
        asm("mov a,[08h]");                         //TBLH IN [08H]
        asm("Lmov _CodeCheckSum[1],a");             //RomCode_High_BYTE

        //asm("tabrd _crcdl");

        //crcd_sum=(unsigned int)_tblh;             //ROM_HIGH_BYTE
        //crcd_sum=_acc;
        //crcd_sum=((crcd_sum<<8)+crcdl);

        //Test_result=Test_result+crcd_sum;
        //if(i==0x1fff) break;
        RomCheckSum = RomCheckSum + CodeCheckSum;

        pRomData_u16++;

        GCC_CLRWDT();
    }

    return(RomCheckSum);

}//*/


/***************************************************************************
*|﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋
*|  DEFINE_ISR(name, vector)
*|  void __attribute((interrupt(vector))) name(void)
*|  auto backup: A/ACC, SMOD, Status, MP1L, MP1H, TBLP, TBHP
*|__________________________________________________________________________
============================================================================
DEFINE_ISR( TimeBase1, 0x20 )   //16.4ms
{
    _nop();
    ACC_BACKUP = __acc.byte;
    _nop();

    ISR_TBC1();
}
//*/

/***************************************************************************
static unsigned char  FanAB_Speed;
static unsigned char  FanCD_Speed;
static unsigned char  FanAB_PwmCnt;
static unsigned char  FanCD_PwmCnt;
//*/

/*==========================================================================
*|﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋
*|  DEFINE_ISR(name, vector)
*|  auto backup: a(ACC), SMOD, Status, MP1L, MP1H, TBLP, TBHP
*|__________________________________________________________________________
============================================================================
DEFINE_ISR( PTM1_P, 0x18 )
{
     _ptmp1f=0;             //500us
     _ptma1f=0;             //200us

    //FanAB_Speed = PanA_PowerLevel;
    //FanCD_Speed = PanD_PowerLevel;

    //P_REL^=1;

    if(++FanAB_PwmCnt >= 6) { FanAB_PwmCnt = 0; }
    if(++FanCD_PwmCnt >= 6) { FanCD_PwmCnt = 0; }

    #if 0x00
    switch(PanA_PowerLevel)
    {
        case 0:
        FanAB_Speed = 0;
        break;

        case 1:
        case 2:
        FanAB_Speed = 2;
        break;

        case 3:
        case 4:
        FanAB_Speed = 3;
        break;

        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        FanAB_Speed = 9;
        break;
    }

    switch(PanD_PowerLevel)
    {
        case 0:
        FanCD_Speed = 0;
        break;

        case 1:
        case 2:
        FanCD_Speed = 2;
        break;

        case 3:
        case 4:
        FanCD_Speed = 3;
        break;

        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        FanCD_Speed = 9;
        break;
    }
    #endif

    if(FanAB_PwmCnt>=FanAB_Speed) P_FAN_AB = 0;
    else P_FAN_AB = 1;      //FanAB_PwmCnt = 0~6


    if(FanCD_PwmCnt>=FanCD_Speed) P_FAN_CD = 0;
    else P_FAN_CD = 1;      //FanCD_PwmCnt = 0~6

}
//*/

/***************************************************************************
*|﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋
*|  void AdjustFanSpeed(void )
*|  风扇驱动,改变; 使用频率为1Khz的,硬件PMW,驱动风扇
*|__________________________________________________________________________
*/
void AdjustFanSpeed(void )
{
    //_emi=0;

         if((AFanSpeed3)||(BFanSpeed3)) _ptm1al=27*9;   //FanAB_Speed =9;
    else if((AFanSpeed2)||(BFanSpeed2)) _ptm1al=25*8;   //FanAB_Speed =8;
    else if((AFanSpeed1)||(BFanSpeed1)) _ptm1al=25*5;   //FanAB_Speed =5;
    else if((AFanSpeedX)||(BFanSpeedX)) _ptm1al=25*3;   //FanAB_Speed =3;
    else
        {
            if( (PanA_PowerLevel)||(PanB_PowerLevel) )

                _ptm1al=25*1;       //FanAB_Speed = 1;
            else
                _ptm1al=25*0;       //FanAB_Speed = 0;
        }


    if(BOOST_FLAG&_0000_0011)
    {
        _ptm1al=25*10;              //FanAB_Speed =10;
    }
        _ptm1ah=0x00;               //先写低位,后写高位

    //----------------------------------------------------------------------

         if((CFanSpeed3)||(DFanSpeed3)) _ptm2al=27*9;   //FanCD_Speed =9;
    else if((CFanSpeed2)||(DFanSpeed2)) _ptm2al=25*8;   //FanCD_Speed =8;
    else if((CFanSpeed1)||(DFanSpeed1)) _ptm2al=25*5;   //FanCD_Speed =5;
    else if((CFanSpeedX)||(DFanSpeedX)) _ptm2al=25*3;   //FanCD_Speed =3;
    else
        {
            if( (PanC_PowerLevel)||(PanD_PowerLevel) )

                _ptm2al=25*1;       //FanCD_Speed = 1;
            else
                _ptm2al=25*0;       //FanCD_Speed = 0;
        }

    if(BOOST_FLAG&_0000_1100)
    {
        _ptm2al=25*10;              //FanCD_Speed =10;
    }

    _ptm2ah=0x00;                   //先写低位,后写高位

    //_emi=1;
}

/***************************************************************************
*|﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋
*|  #define    DEFINE_ISR(name, vector)
*|  void __attribute((interrupt(vector))) name(void)
*|  auto backup: a, SMOD, Status, MP1L, MP1H, TBLP, TBHP
*|  一定要有这个空中断, 不然串口数据收不到! fh1127
*|__________________________________________________________________________
*/
DEFINE_ISR( PTM1_A, 0x1C )
{
    _ptma1f=0;
}
//*/


/***************************************************************************
*|﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋
*|  #define    DEFINE_ISR(name, vector)
*|  void __attribute((interrupt(vector))) name(void)
*|  auto backup: a, SMOD, Status, MP1L, MP1H, TBLP, TBHP
*|  一定要有这个空中断, 不然串口数据收不到! fh1127
*|__________________________________________________________________________
*/
DEFINE_ISR( PTM2_A, 0x3C )
{
    _ptma2f=0;
}
//*/


/*==================================================
@|﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋﹋
@|  This is a style of lhx6sean.
@|  按键编码,>=0x70=112
@|  备用区域,(0x70..0x7F)
@|  按键区域,(0x80..0x9F)
@|__________________________________________________
@|==================================================
*/