/*********************************************************************
;* 文件名: SYS_I2C.h *
;* 作者: 
;* 最后修改日期:  *
;* 描述: SCI通信部分数据结构定义
;* *参考文件:
;**********************************************************************/
/////////////////////////////////////////////////////////////////////////////////
#define   cMAXLOG        8
/************************************************************************************
	Fault code  
************************************************************************************/
#define  cNoFault                             0        //系统无故障         
#define  cConverterFault 		       1  	 //整流器故障
#define  cInverterFault                   2    // 逆变器故障
#define  cInvSTSShort                     3    // 逆变晶闸管短路
#define  cInvSTSOpen                      4   // 逆变晶闸管开路
#define  cBpsSTSShort                     5    // 旁路晶闸管短路
#define  cBpsSTSOpen                      6   // 旁路晶闸管开路
#define  cBUSOverVoltage                7
#define  cBusUnderVoltage               8
#define  cBusUnBlance                      9
#define  cConTempOver                    10  //整流器温度过高
#define  cInvTempOver                    11  //逆变器温度过高
#define  cBatOverCharge                  12 //电池电压过冲
#define  cBatNOverCharge                  13 //电池电压过冲
#define  cChargerPFail                  14 //充电器P 故障
#define  cChargerNFail                  15 //充电器N 故障
#define  cFanFail                            16 // 风扇故障
#define  cSoftStartFail                    17  // 软启动失败
#define  cOutputShort                     18 //输出短路
#define  cCanFail                            19 //CANFault
#define  cCurrShareFault                20 //均流故障
#define  cSysInitFail                        21 //系统初始化故障

struct I2CMainFlagStruct_BITS
{
	uint16_t	bParInitial:1;				//BIT0,置位代表参数已初始化
	
       uint16_t	bEvtInitial:1;				//BIT0,置位代表故障记录已初始化
       
	uint16_t	bNewEvent:1;			//BIT1,发生故障 
	
	uint16_t	bWriteEvent:1;			//BIT1,发生故障需要保存数据
	
	uint16_t	bSCISetCmd:1;			//BIT1,SCI发送设置命令

	uint16_t     bLCDSetCmd:1;			//Bit5,lcd设置命令

	uint16_t	bI2cWriteToRead:1;		//Bit6
		
	uint16_t  	bLCDCheck:	1;       //保留
		
	uint16_t	bReadFlag:1;			//BIT8,I2C读eeprom操作

	uint16_t	bWriteFlag:1;			//BIT8,I2C写EEPROM操作

	uint16_t	bSetRenew:1;		//BIT10 IIC有数据更新位

	uint16_t	bBIT11_15:5;			//保留
};
union UI2CMainFlag
{
	uint16_t						 	all;
	struct	SHalf				 	half;
	struct	I2CMainFlagStruct_BITS	 	bit;
};
struct I2CRunFlagStruct_BITS
{
	uint16_t	bWriteFlag:1;			//BIT0,写数据标志

	uint16_t	bWriteHighAddr:1;		//BIT1,写地址高位

	uint16_t	bWriteLowAddr:1;		//BIT2,写地址低位

	uint16_t	bWriteData:1;			//BIT3,写数据

	uint16_t	bWriteByte:1;			//BIT4,1:写高字节数据; 0:写低字节数据

	uint16_t	bReadFlag:1;			//BIT5,读数据标志

	uint16_t	bReadHighAddr:1;		//BIT6,虚写地址高位

	uint16_t	bReadLowAddr:1;		//BIT7,虚写地址低位

	uint16_t	bReadMode:1;			//BIT8,读模式

	uint16_t	bReadData:1;			//BIT9,读数据区

	uint16_t	bReadByte:1;			//BIT10,1:读高字节数据；0:读低字节数据	

	uint16_t	bDelayFlag:1;			//BIT11,延时到标志

	uint16_t	bBIT12_15:4;			//保留	
};
union UI2CRunFlag
{
	uint16_t							all;
	struct	SHalf					half;
	struct	I2CRunFlagStruct_BITS		bit;
};

typedef struct  
{
    uint16_t    wDataLength;       // EEPROM数据长度
    uint16_t    wDataBuf[62];      // eeprom数据
    uint16_t    wStringBuf[32];   //eeprom字符串
    uint16_t    wCheckSum;         // 前95个数据校验和	  
}SIIC_EEPROM_MAP;
union UI2CMainFlag	sI2CMainFlag;
union UI2CRunFlag	sI2CRunFlag;
SIIC_EEPROM_MAP StrEeprom;
typedef struct   _EVENTLOG
{
      uint16_t  wDataLength;
      uint16_t  wFaultCode;
      uint16_t  wLineInputRVolt[cMAXLOG];    // 输入R相电压
      uint16_t  wLineInputRFrq[cMAXLOG];    // 输入频率
      uint16_t  wInvOutputRVolt[cMAXLOG];
      uint16_t  wInvOutputRFrq[cMAXLOG]; 
      uint16_t  wIInvRmsF[cMAXLOG]; 
      uint16_t  wLineOutputRVolt[cMAXLOG];    // 输出RST 三相电压
      uint16_t  wLineOutputRFrq[cMAXLOG];    // 输出频率
      
      uint16_t  wNBusVolt[cMAXLOG];
      uint16_t  wPBusVolt[cMAXLOG];
      uint16_t  wNBatteryVolt[cMAXLOG];
      uint16_t  wPBatteryVolt[cMAXLOG]; 
      uint16_t  wIchgPF[cMAXLOG]; 
      uint16_t  wIchgNF[cMAXLOG]; 
      uint16_t  wLoadRPercent[cMAXLOG];     // 输出负载
  
      //位变量数据
      uint16_t  wMainState_BITS[cMAXLOG];
      uint16_t  wBpState_BITS[cMAXLOG];
      uint16_t  wOutState_BITS[cMAXLOG];
      uint16_t  wRecOnOff_BITS[cMAXLOG];
      uint16_t  wInvOff_BITS[cMAXLOG];
      uint16_t  wRecState_BITS[cMAXLOG];
      uint16_t  wBatState_BITS[cMAXLOG];
      uint16_t  wInvState_BITS[cMAXLOG];
      uint16_t  wRecSystemFault_BITS[cMAXLOG];
      uint16_t  wInvSystemFault_BITS[cMAXLOG];
  
      uint16_t  wSpiIOInputFinalL[cMAXLOG];
      uint16_t  wSpiIOInputFinalH[cMAXLOG];
      uint16_t  wSpiIOOutputL[cMAXLOG];
      uint16_t  wSpiIOOutputH[cMAXLOG];
  
      uint16_t  wRecAuxState_BITS[cMAXLOG];
      uint16_t  wChargerState_BITS[cMAXLOG];
      uint16_t  wInvRunState_BITS[cMAXLOG];
      uint16_t  wInvAuxState_BITS[cMAXLOG];
      uint16_t  sIntFaultState[cMAXLOG];
  
      uint16_t wCheckSum;
	  
}EVENTLOG;


EVENTLOG sEventLogWrite; 
EVENTLOG sEventLogRead;

uint16_t 	EepromRomAddr;
uint16_t  *pEepromBuf; 

uint16_t	I2CWriteNum;
uint16_t	I2CWriteCnt;
uint16_t	I2CReadNum;
uint16_t	I2CReadCnt;

uint16_t	I2CDelay;
uint16_t	I2CReadDelay;
uint16_t	I2CWriteDelay;
uint16_t	I2CErrCnt;

uint16_t	I2CWriteCount;
uint16_t	I2CReadCount;

uint16_t	VBpRevise;
uint16_t	VInvDcRevise;
uint16_t	VBusPRevise;
uint16_t	VBusNRevise;
uint16_t	VInvRevise;
uint16_t	VOutRevise;

uint16_t  	VBUSPScale;			//正电池电压校正定标系数10倍
uint16_t  	VBUSNScale;			//负电池电压校正定标系数10倍
uint16_t	IMainsScale;			//输入电流定标系数 Q12
uint16_t	VinAScale;			//A相输入电压校正定标系数 Q12
uint16_t	VBpScale;			//旁路电压校正系数Q12

uint16_t  	VbatScaleTemp;		// 未校正的电池定标系数
uint16_t  	VbatPScale;			//正电池电压校正定标系数10倍

uint16_t  	VchgPScaleTemp;
uint16_t  	VchgPScale;			//正充电电压校正定标系数 Q12
uint16_t  	VOutScale;			//输出电压校正定标系数 Q12
uint16_t  	VInvScale;			//输出电压校正定标系数 Q10
uint16_t  	ILScale;				//电感电流校正定标系数 Q11
uint16_t  	IOutScale;			//输出电流校正定标系数 Q11
uint16_t		VInvDCBias;			//直流分量采样偏置(可校正)

uint16_t     BatAgingRevise;        // 电池容量校准
uint16_t	InvAddr;
uint16_t	InvValue;
uint16_t	SCIRecAddr;
uint16_t	RecValue;
uint16_t	SCIRecValue;
		
uint16_t	I2CWriteToReadCnt;
/* Define the STM32F10Xxx Flash page size depending on the used STM32 device */
#define PAGE_SIZE  1024  /* Page size = 1KByte */

/* EEPROM start address in Flash */
#define EEPROM_START_ADDRESS    (uint32_t)(0x08000000 + 126*PAGE_SIZE) /* EEPROM emulation start address:
                                                  after 1KByte of used Flash memory */

/* Pages 0 base and end addresses */
#define PAGE0_BASE_ADDRESS      ((uint32_t)(EEPROM_START_ADDRESS + 0x000))
#define PAGE0_END_ADDRESS       ((uint32_t)(EEPROM_START_ADDRESS + (PAGE_SIZE - 1)))








