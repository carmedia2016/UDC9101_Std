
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
		uint16_t	bLcd2s:1;		//BIT13,2s时间到
		uint16_t	bLcd10s:1;	//BIT14 10s时间到
		uint16_t	bInvNoSwFlg:1;			/// 
		
	};
	union ULcdFlag
	{
		uint16_t					all;
		struct	SHalf			half;
		struct	SLcdFlag_BITS	bit;
	};
	union ULcdFlag sLcdFlag;

	struct SLcdUserSet_BITS
	{
		uint16_t	bUserSetMode:1;			//BIT0	用户设置模式；置位有效
		uint16_t	bUserSetEnter:1;			//BIT1	Enter键按下；置位有效
		uint16_t	bUserSetUp:1;			//BIT2	上键Off按下；置位有效
		uint16_t	bUserSetDown:1;			//BIT3	下键On按下；置位有效
		uint16_t	bUserSetCoruscate:1;	//BIT4	用户设置闪烁0:不闪1:闪烁
		uint16_t	bUserLongSet:1;			//BIT5 	用户设置长按Enter键；置位有效
		uint16_t	bUserEnterKeyDown:1;	//BIT6	Enter键检测到低电平；置位有效
		uint16_t	bUserEnterKeyUp:1;		//BIT7	Enter键检测到高电平；置位有效
		uint16_t	bUserOffKeyDown:1;		//BIT8	上键检测到低电平；置位有效
		uint16_t	bUserOffKeyUp:1;		//BIT9	上键检测到高电平；置位有效
		uint16_t	bUserOnKeyDown:1;		//BIT10	下键检测到低电平；置位有效
		uint16_t	bUserOnKeyUp:1;		//BIT11	下键检测到高电平；置位有效
		uint16_t	bUserDataLoadIn:1;		//BIT12 用户设置数值转载初值；置位有效
		uint16_t	bUserDataToIICReady:1;	//BIT13 用户设置数据完成标志位；置位有效
		uint16_t	bUserDataToInvCheck:1;	//BIT14 用户设置数据写入IIC有效位；置位有效
		uint16_t	bUserDataLoadOut:1;		//BIT15	用户设置数据装载导出；置位有效	
	};
	union ULcdUserSet
	{
		uint16_t					all;
		struct	SHalf			half;
		struct	SLcdUserSet_BITS	bit;
	};
	union ULcdUserSet sLcdUserSet;
	struct SLcdReset_BITS
	{
		uint16_t	bReseting:1;		//BIT0,复位过程中
		uint16_t	bCS1_CS2:1;		//BIT1,0:cs1 1:cs2
		uint16_t	bBIT2_15:12;			//保留		
	};
	union ULcdReset
	{
		uint16_t					all;
		struct	SHalf			half;
		struct	SLcdReset_BITS	bit;
	};
	union ULcdReset sLcdReset;


	const uint16_t LcdCmdCode[9]={0x29,0x03,0x01,0x52,0x30,0x00,0x0a,0x02,0x06};	//复位指令
	uint16_t	LcdCmdNoCnt;
	int16_t	ResetCmdTPoint;		//复位指令时间点记录
	uint16_t	RstCmdPrcessCnt;	//复位指令阶段计数器00:Begin Signal 01:Send Cmd 10:Send Waiting 11:Over Signal

	uint16_t  cnt_v;
	uint16_t  LCDDataSendCnt;
	uint16_t  LCDData;
	uint16_t  LCDRead;
	uint16_t  LCDTest;
	uint16_t  LCDTest1;
	uint16_t  BattStateCnt;
	uint16_t  FanCnt;
	uint16_t  LcdPageCnt;		//页面切换确认计数器
	uint16_t  LcdResetCnt;		//LCD复位确认计数器		
	uint16_t  LCDPage;
 	uint16_t  LCDTxTime;
	uint16_t  LcdSysAlarmCode;
	uint16_t  LcdSysStateCode;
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
	uint16_t    Side_temp;     //侧面切换模式选择置1为侧面显示模式

	uint16_t	LcdUserSetMode;				//用户设置模式选择
	uint16_t 	LcdUserSetEnterCnt1;
	uint16_t 	LcdUserSetEnterCnt2;
	uint16_t	LcdUserSetEnterLongCnt;
	uint16_t 	LcdUserSetUpCnt1;
	uint16_t 	LcdUserSetUpCnt2;
	uint16_t 	LcdUserSetDownCnt1;
	uint16_t 	LcdUserSetDownCnt2;
	int16_t	LcdUserSetRow;
	uint16_t	LcdUserSetPage;
	uint16_t	LcdUserSetCoruscate;
	int16_t	LcdUserSetTemp;
	uint16_t	LcdUserRow;
	uint16_t	LcdUserEnterCnt;
	uint16_t	LcdUserUpCnt;
	uint16_t	LcdUserDownCnt;
	uint16_t	LcdUseringMode;
	uint16_t	LcdUserSet0;
	uint16_t	LcdUserSet1;
	uint16_t	LcdUserSet2;
	uint16_t	LcdUserSet3;
	uint16_t	LcdUserSet4;
	uint16_t	LcdUserSet5;
	uint16_t	LcdUserSet6;
	uint16_t	LcdUserSet7;
	uint16_t	LcdUserSet8;
	uint16_t	LcdUserSet9;
	uint16_t	LcdUserSet10;
	uint16_t 	LcdDallyChange;

	uint16_t	InvNoSwCnt;
	uint16_t	LCDBlaConfirm;
	uint16_t	LcdSetTmeOutCnt;
	uint16_t	LcdDelayToIIC;
	uint16_t     RestLCDCnt;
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


 const uint16_t UserSetBat_100[10]={0xc8c8,0x4040,0xc488,0xc448,0x4c40,0x8c48,0x8cc8,0xc040,0xcc48,0xcc40};
 const uint16_t UserSetBat_10[10]={0x1103,0x0102,0x1013,0x1113,0x0112,0x1111,0x1111,0x0103,0x1113,0x1113};
 const uint16_t UserSetBat_10_1[10]={0x0120,0x0000,0x0020,0x0000,0x0100,0x0100,0x0120,0x0000,0x0120,0x0100};
 const uint16_t UserSetBat_1[10]={0x0c4c,0x0808,0x04c8,0x0c88,0x088c,0x0c84,0x0cc4,0x0808,0x0ccc,0x0c8c};
 const uint16_t UserSetBat_1_1[10]={0x8000,0,0x8000,0x8000,0,0x8000,0x8000,0x8000,0x8000,0x8000};



	uint16_t AlarmResult[4];


