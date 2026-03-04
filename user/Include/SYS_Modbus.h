/*********************************************************************
;* 文件名: SCI.h *
;* 作者: 
;* 最后修改日期:  *
;* 描述: SCI通信部分数据结构定义
;* *参考文件:
;**********************************************************************/

//接收数据
	uint16_t	SCIRxRing[128];					//接收数据缓冲区
	uint16_t	*PointSCIRxBuff;
	uint16_t	SCIRxCnt;						// receiver buffer count

//发送数据
	uint16_t	SCITxRing[160];					//发送数据缓冲器
	uint16_t	*PointSCITxBuff;
	uint16_t	SCITxCnt;						// receiver buffer count
	uint16_t	SCITxCount;						//发送延时

	uint16_t 	FunCode;
	uint16_t	ReadNum;
	uint16_t	ReadAddr;

	uint16_t		SCISetId;						//ID号
	uint16_t		SCISetCapacity;				//UPS机型容量
	uint16_t		SCISetUPSSumNum;				//并机总台数
	uint16_t		SCISetRedundanceNum;			//并机冗余台数
	uint16_t		SCISetWorkMode;				//工作模式
	uint16_t		SCISetWorkModeOld;			//上次工作模式
	uint16_t		SCISetOutFreq;					//输出频率等级
	uint16_t		SCISetOutVolt;					//输出电压等级
	uint16_t		SCISetSwitchNum;				//切换次数
	uint16_t		SCISetHotBakTime;				//热备份交替时间
	uint16_t		SCISetBpFreqTracePoint;		//旁路频率跟踪范围
	uint16_t		SCISetBpVoltUpProtectPoint;	//旁路电压保护范围上限
	uint16_t		SCISetBpVoltDnProtectPoint;	//旁路电压保护范围下限
	int16_t		SCISetInvVoltInching;			//逆变输出电压微调
	uint16_t		SCISetStateCtrl;				//逆变状态控制
	uint16_t		InvSetVdStd;					//给定标称值
	uint16_t		SCISetLBS;						//LBS设置
	uint16_t            SCIOutputRate;                              //输出电压比例
	uint16_t            SCIOutputLevel;                              //输出电压等级
	uint16_t 		SCISetBatNum;				//电池节数
	uint16_t		SCISetBatSingleVolt;			//单节电池电压
	uint16_t		SCISetBatParaNum;			//电池并联组数
	uint16_t		SCISetBatFloatChrgNorm;
	uint16_t		SCISetBatAvgChgMaxVolt;
	uint16_t 		SCISetBatEODVolt;
	uint16_t		SCISetBatPreEODTime;
	uint16_t		SCISetChargerMaxCur;
	uint16_t		SCISetPowerWalkInTime;
	uint16_t		PowerWalkInTime;
	uint16_t		SCISetAverageChgHoldTime;
	uint16_t		AverageChgHoldTime;
	uint16_t		SCISetFloatChgVoltComp;
	uint16_t		FloatChgVoltComp;
	uint16_t		SCISetBatSingleVolt;
	uint16_t            UpsRunTime;                           //母线电容运行时间单位小时
	uint16_t            SCIUpsRating;                         //机器显示功率
       uint16_t            SCIFactoryName[16];
	uint16_t            SCIModelName[11];
		

	uint16_t		SetInvOnDelay;
	uint16_t		SetInvOffDelay;

	uint16_t	OutFreqShow;
	uint16_t	BpFreqShow;
	uint16_t	InvFreqShow;

	uint16_t	PeakPercentA;					//负载峰值比
	uint16_t	PeakPercentB;
	uint16_t	PeakPercentC;

	
	int16_t	SCIState[569];
	
	
	uint16_t 	SCIOperate;					//指令行为（功能）
	uint16_t 	SCIKind;						//指令类型
	uint16_t	SCIVersion;					//SCI软件版本
	uint16_t	SCIAddr;						//SCI消息帧地址
	uint16_t	SCITxFlag;					//SCI发送数据标志
	uint16_t 	SCIUPSRunState;					//UPS运行状态
	uint16_t	SCIBatCheckingTime;				//电池自检时间

	uint32_t  *FirstAddr;
	uint32_t  *SeconAddr;	
	uint32_t  *ThirdAddr;		
	uint32_t  *FourAddr;
	uint32_t  *FifthAddr;
	uint32_t  *SixthAddr;

	uint16_t FirstAddr_test;
	uint16_t SeconAddr_test;
	uint16_t ThirdAddr_test;
	uint16_t FourAddr_test;
	uint16_t FifthAddr_test;
	uint16_t SixthAddr_test;

	uint16_t ParaLoadPercent;			//并机系统负载率
	uint16_t RatingActivePower;			//额定有功功率

/*	const char Manu[16]="KSTAR";			//厂商名称
	const char ProductID[7]="1234";		//产品代码*/
	const char MSVersion[11]="B00D020";		//主次版本号
/*	const char ProName[11]="UPS";			//产品名称
	const char StyName[11]="33";			//型号名称*/

	uint16_t TestNum1;
	uint16_t TestNum2;
	uint16_t TestNum3;
	uint16_t TestNum4;
	uint16_t TestNum5;
	uint16_t TestNum6;

	

/*****-----------调试---------*/

	union	USCIFlagISR				sSCIBFlagISR;
	
	union	USCIFlagMain				sSCIBFlagMain;


	uint16_t	SCIBRxTime;
	uint16_t 	FunCodeB;
	uint16_t	ReadNumB;
	uint16_t	ReadAddrB;
	uint16_t	SCIBNoRxCnt;
	uint16_t	CRCTxdataB;						//CRC校验计算值
	uint16_t	CRCRxdataB;						//CRC校验计算值

	uint16_t	*SCIMoDBusRegister[180];
	uint16_t		**SCIWriteAddr;



