
	struct SLcdFlag_BITS
	{
		uint16_t	bRamFlag:1;			//BIT0,LCD Ram更新标志
		uint16_t	bCS1Flag:1;			//BIT1,CS1更新标志
		uint16_t 	bCS1AddrFlag:1;		//BIT2,CS1地址更新标志
		uint16_t	bCS1DataFlag:1;		//BIT3.CS1数据更新标志
		uint16_t	bCS2Flag:1;			//BIT4,CS2更新标志
		uint16_t	bCS2AddrFlag:1;		//BIT5,CS2地址更新标志
		uint16_t	bCS2DataFlag:1;		//BIT6,CS2数据更新标志
		uint16_t	bAlarm:1;			//BIT7,CS2有故障
		uint16_t	bAlarmStyle:3;		//BIT8~10,蜂鸣器报警类型
										/*	00:无声	01:长鸣	10:2次/秒	11:1次/秒	100:1次/3秒*/
		uint16_t	bKeyPress:1;		//BIT11	有按键整流侧为SELECT按键
		uint16_t	bNewAlarm:1;		//BIT12,有新故障
		uint16_t	bLcd1Init:1;			//BIT13
		uint16_t	bLcd2Init:1;			//BIT14
		uint16_t	bBIT15:1;				//BIT15保留		
	};
	union ULcdFlag
	{
		uint16_t					all;
		struct	SHalf			half;
		struct	SLcdFlag_BITS	bit;
	};
	union ULcdFlag sLcdFlag;


	uint16_t  cnt_v;
	uint16_t  LCDDataSendCnt;
	uint16_t  LCDData;
	uint16_t  LCDRead;
	uint16_t  LCDTest;
	uint16_t  LCDTest1;
	uint16_t  BattStateCnt;
	uint16_t  FanCnt;
	uint16_t  LcdPageCnt;		//页面切换确认计数器
	uint16_t  LCDPage;
 	uint16_t  LCDTxTime;
	uint16_t  LcdSysAlarmCode;
	//uint16_t  LcdSysStateCode;
	uint16_t  LCDRfreshCnt;
	uint16_t  LCDKeyCnt;
	uint16_t  LCDSelectCnt;
	uint16_t  LCDBlaCnt;

	uint16_t  NewAlarmCnt;
	uint16_t	AlarmRecordCnt;
	uint16_t	LCDAlarmCnt;
	uint16_t	FaultCheckNum;
	
	uint16_t	bLcdBuffer1[4];
	uint16_t	bLcdBuffer2[7];

  const uint16_t voltagedata100[10]={0x4c4c,0x0440,0x448c,0x44c4,0x0cc0,
  	                               0x48c4,0x48cc,0x4440,0x4ccc,0x4cc4};
  const uint16_t voltagedata10[10]={0x1013,0x1002,0x0033,0x1033,0x1022,
  	                              0x1031,0x1031,0x1003,0x1033,0x1033};
  const uint16_t voltagedata10_2[7]={0x0201,0x0001,0x0200,0x0200,0x0201,
  	                               0x0201,0x0200};
  const uint16_t voltagedata1[10]={0xc4c8,0x8080,0x4c88,0xc888,0x88c0,
  	                             0xc848,0xcc48,0x8088,0xccc8,0xc8c8};

  const uint16_t freqdata10[10] ={0x21F0,0x2020,0x05B0,0x25A0,0x2460,0x25C0,0x25D0,0x20A0,0x25F0,0x25E0};
  const uint16_t freqdata1[10]={0x00AF,0x00A0,0x00CB,0x00E9,0x00E4,0x006D,0x006F,0x00A8,0x00EF,0x00ED};
  const uint16_t freqdata0[10]={0x05F0,0x0500,0x06B0,0x0790,0x0740,0x03D0,0x03F0,0x0580,0x07F0,0x07D0};

	uint16_t AlarmResult[4];


