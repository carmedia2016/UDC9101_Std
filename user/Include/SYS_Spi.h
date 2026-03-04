/******************************************************************
;* 文件名: SPI.h *
;* 描  述: SPI通信部分变量定义
;******************************************************************/

struct 	SSPIMainFlag_BITS
{
	uint16_t	bCycInfStart:1;
			/*	BIT0
			循环发送信息开始
			置位有效
			*/

	uint16_t	bBIT1_7:7;
			/*	BIT1~7
			保留
			*/

	uint16_t	bSendSecond:1;
			/*	BIT9
			发送数据标志(约3ms发送一次)
			置位有效
			*/

	uint16_t	bSPIDataNull:1;
			/*	BIT9
			数据无效标志
			置位有效
			*/

	uint16_t	bSPIChkSumError:1;
			/*	BIT10
			接收的CHKSUM错
			置位有效
			*/

	uint16_t	bSPIOrderNull:1;
			/*	BIT11
			接收的ORDER无效
			置位有效
			*/

	uint16_t	bSPIKindNull:1;
			/*	BIT12
			接收的KIND无效
			置位有效
			*/

	uint16_t	bBIT13_15:3;
			/*	BIT13~15
			保留
			*/
};



struct 	SSPITxFlag_BITS
{
	uint16_t	bCycInfTxStart:1;
			/*	BIT0
			发送帧消息开始
			置位有效
			*/

	uint16_t	bBIT1:1;
			/*	BIT1
			保留
			*/

	uint16_t	bSPITxHByte:1;
			/*	BIT2
			发送高字节标志
			置位有效
			*/

	uint16_t	bSPITxOver:1;
			/*	BIT3
			发送数据结束标志
			置位有效
			*/

	uint16_t	bSPITxBuffLoad:1;
			/*	BIT4
			发送数据装载标志
			置位有效
			*/

	uint16_t	bBIT5_15:11;
			/*	BIT5~15
			保留
			*/
};



struct 	SSPIRxFlag_BITS
{
	uint16_t	bSPIReceiving:1;
			/*	BIT0
			处于接收数据中
			置位有效
			*/

	uint16_t	bSPIRxHByte:1;
			/*	BIT1
			接收高字节标志
			置位有效
			*/

	uint16_t	bSPIRxReady:1;
			/*	BIT2
			一帧数据接收完成标志
			置位有效
			*/

	uint16_t	bSPIRxBuffLoad:1;
			/*	BIT3
			单个数据接收到标志
			置位有效
			*/

	uint16_t	bBIT4_15:12;
			/*	BIT4~15
			保留
			*/
};



struct 	SSPISetFlag_BITS
{
	uint16_t	b0x31:1;
			/*	BIT0
			接受到kind为0x31的设置
			置位有效
			*/

	uint16_t	b0x32:1;
			/*	BIT1
			接受到kind为0x32的设置
			置位有效
			*/

	uint16_t	b0x33:1;
			/*	BIT2
			接受到kind为0x33的设置
			置位有效
			*/

	uint16_t	b0x34:1;
			/*	BIT3
			接受到kind为0x34的设置
			置位有效
			*/

	uint16_t	b0x35:1;
			/*	BIT4
			接受到kind为0x35的设置
			置位有效
			*/

	uint16_t	b0x36:1;
			/*	BIT5
			接受到kind为0x36的设置
			置位有效
			*/

	uint16_t	b0x37:1;
			/*	BIT6
			接受到kind为0x37的设置
			置位有效
			*/

	uint16_t	b0x38:1;
			/*	BIT7
			接受到kind为0x38的设置
			置位有效
			*/

	uint16_t	b0x39:1;
			/*	BIT8
			接受到kind为0x39的设置
			置位有效
			*/

	uint16_t	bBIT9_15:7;
			/*	BIT9~15
			保留
			*/
};



struct 	SSPIReviseFlag_BITS
{
	uint16_t	b0x3A:1;
			/*	BIT0
			接受到kind为0x3A的设置
			置位有效
			*/

	uint16_t	b0x3B:1;
			/*	BIT1
			接受到kind为0x3B的设置
			置位有效
			*/

	uint16_t	b0x3C:1;
			/*	BIT2
			接受到kind为0x3C的设置
			置位有效
			*/

	uint16_t	b0x3D:1;
			/*	BIT3
			接受到kind为0x3D的设置
			置位有效
			*/

	uint16_t	b0x3E:1;
			/*	BIT4
			接受到kind为0x3E的设置
			置位有效
			*/

	uint16_t	b0x3F:1;
			/*	BIT5
			接受到kind为0x3F的设置
			置位有效
			*/

	uint16_t	b0x40:1;
			/*	BIT6
			接受到kind为0x40的设置
			置位有效
			*/
			
	uint16_t	b0x41:1;
			/*	BIT7
			接受到kind为0x41的设置
			置位有效
			*/
			
	uint16_t	b0x42:1;
			/*	BIT8
			接受到kind为0x42的设置
			置位有效
			*/

	uint16_t	b0x43:1;
			/*	BIT9
			接受到kind为0x43的设置
			置位有效
			*/
			
	uint16_t	b0x44:1;
			/*	BIT10
			接受到kind为0x44的设置
			置位有效
			*/

	uint16_t	b0x45:1;
			/*	BIT11
			接受到kind为0x45的设置
			置位有效
			*/
			
	uint16_t	bBIT12_15:4;
			/*	BIT12~15
			保留
			*/
};



union		USPIMainFlag
{
	uint16_t									all;
	struct		SHalf						half;
	struct		SSPIMainFlag_BITS			bit;
};



union		USPITxFlag
{
	uint16_t									all;
	struct		SHalf						half;
	struct		SSPITxFlag_BITS				bit;
};



union		USPIRxFlag
{
	uint16_t									all;
	struct		SHalf						half;
	struct		SSPIRxFlag_BITS				bit;
};



union		USPISetFlag
{
	uint16_t									all;
	struct		SHalf						half;
	struct		SSPISetFlag_BITS			bit;
};



union		USPIReviseFlag
{
	uint16_t									all;
	struct		SHalf						half;
	struct		SSPIReviseFlag_BITS			bit;
};



	union		USPIMainFlag				sSPIMainFlag;

	union		USPITxFlag					sSPITxFlag;

	union		USPIRxFlag					sSPIRxFlag;

	union		USPISetFlag					sSPISetFlag;

	union		USPIReviseFlag				sSPIReviseFlag;

	union		UGeneralWord 				sSPICtrlInst;

	union		UGeneralWord 				SysTermState1,SysTermState2;

	union		UGeneralWord 				RecAlarm1,RecAlarm2;

	union		UGeneralWord 				InvAlarm1,InvAlarm2;



//接收数据
//	#pragma		DATA_SECTION(SPIRxRing, "Vsct24")
	uint16_t		SPIRxRing[10];
	uint16_t		*PointSPIRxBuff;
	uint16_t		SPIRxCnt;						// receiver buffer count

//发送数据
//	#pragma 	DATA_SECTION(SPITxRing, "Vsct24")
	uint16_t		SPITxRing[10];
	uint16_t		*PointSPITxBuff;
	uint16_t		SPITxCnt;						// receiver buffer count

//额定参数设置
	uint16_t		RatingVolt;					//额定电压
	uint16_t		RatingFreq;					//额定频率
	uint16_t		SetWorkMode;					//工作模式
	uint16_t		InvWorkMode;					//工作模式
	uint16_t		InvWorkModeOld;				//上次工作模式

	uint16_t		SetNum;							//ID号
	uint16_t		SetUPSSumNum;					//并机总台数
	uint16_t		SetRedundanceNum;				//并机冗余台数

	uint16_t		SetBpVoltUpProtectPoint;		//旁路电压保护范围上限
	int16_t		SetBpVoltDnProtectPoint;		//旁路电压保护范围下限
	uint16_t		SetBpFreqTracePoint;			//旁路频率跟踪范围
	uint16_t		SetSwitchNum;					//切换次数

	uint16_t		InvSetNum;						//ID号
	uint16_t		InvSetCapacity;				//UPS机型容量
	uint16_t		InvSetUPSSumNum;				//并机总台数
	uint16_t		InvSetRedundanceNum;			//并机冗余台数

	uint16_t		SetInvVoltInching;			//逆变输出电压微调
	uint16_t		SetInvVdStd;					//逆变给定标称值

	uint16_t		SetBatParaNum;					//电池并联组数
	uint16_t		SetBatNum;						//电池节数
	uint16_t		SetJarNum;						//每节电池的最小单位，一般用jar表示
	uint16_t		SetBatSingleVolt;				//单节电池电压
	uint16_t		SetBatEODVolt;					//EOD电压

	uint16_t		SetBatSingleCapacity;			//单节电池容量
	uint16_t		SetBatPreEODTime;				//EOD预告警时间

	uint16_t		SetBatAvgChgMaxVolt;			//均冲电压上限
	uint16_t		SetBatFloatChrgNorm;			//浮充电压基准

	uint16_t		AvgChgMaxParameter;			//均冲电压参数
	uint16_t		FloatChgParameter;			//浮充电压参数

	uint16_t		SetStateCtrl;					//逆变状态控制

	uint16_t		SetLBS;							//LBS设置

	uint16_t		BatFloatChgVolt;				//浮充电压

//	uint16_t		IaDischShow;					//TempAct
//	uint16_t		IbDischShow;
//	uint16_t		IcDischShow;
	uint16_t		IInARmsShow;							//输入电压有效值
//	uint16_t		IInBRmsShow;							//输入电流有效值
//	uint16_t		IInCRmsShow;					//输入功率因数
	uint16_t		FreqInShow;							//输入电压频率
	uint16_t		VOutRmsShow;						//输出电压有效值
	uint16_t		FreqOutShow;						//输出电压频率
	uint16_t		IOutRmsShow;						//输出电压有效值
	uint16_t		PeakPercent;					//输出峰值比
	uint16_t		VBpRmsShow;							//旁路电压有效值
	uint16_t		FreqBpShow;							//旁路频率
	uint16_t		FreqInvShow;						//逆变频率
	uint16_t		OutPercent;					//输出负载率上报
	uint16_t		OutPowerFact;				//输出功因
//	uint16_t		OutActPowerShow;				//输出有功功率
//	uint16_t		OutCapacityShow;					//输出视在功率
	uint16_t		VinvRmsShow;						//逆变电压有效值
	uint16_t		IinvRmsShow;						//逆变电压有效值

	uint16_t		AcInvVoltCoff;					//交流电压采样系数
//	uint16_t		AcInvCurrCoff;					//交流电流采样系数
//	uint16_t		AcRecCurrCoff;					//交流电流采样系数
	uint16_t		SetBusVolt;					//母线电压等级

	uint16_t		CycSendInfCnt;					//循环发送信息计数器
	uint16_t		VOutPutVoltFactor;			//输出电压转换系数
	uint16_t		ACCurrFactor;			//输出电流转换系数，用于换算成十倍定标数
	uint16_t		CurrFactor100toRate;	//百倍电流转额定转换系数，主要用于充电
	uint16_t		VoltGradeFactor;		//电压等级系数--以220为基点，与电压正相关
	uint16_t		PowerGradeFactor;		//功率等级换算系数//6K10K--与功率正相关

	uint16_t		IInOverPoint;					//输入过流点，46A
       uint16_t            IInOverCurrCnt ;                            //输入过流点计数器
       uint16_t            RecOverCurrLoad ;                        //输入过流点负载值
       uint16_t            IInputCurrRms;                             //输入电流计算值
	uint16_t		VinARevise;			//主路A相电压校正系数 Q12
	uint16_t		VinBRevise;			//主路B相电压校正系数 Q12
	uint16_t		VinCRevise;			//主路C相电压校正系数 Q12
	uint16_t		VInvRevise;			//逆变电压校正系数 Q12
	uint16_t		VOutRevise;			//输出电压校正系数 Q12
	uint16_t		VBusPRevise;		//正母线电压校正系数 Q12
	uint16_t		VBusNRevise;		//负母线电压校正系数 Q12
	uint16_t		VBatPRevise;		//正组电池电压校正系数 Q12
	uint16_t		VBatNRevise;		//负组电池电压校正系数 Q12
	uint16_t		VChgPRevise;		//正组充电电压校正系数 Q12
	uint16_t		VChgNRevise;		//负组充电电压校正系数 Q12
	uint16_t		VInvDcRevise;		//直流分量采样偏置(可校正)
	uint16_t		SPIBatCheckingTime;			//电池自检时间

	uint16_t		SPISendData;
	uint16_t		SPIReceiveData;

	uint16_t		OnOffBuzzCnt;
	
	uint16_t		*AddressData1;
	uint16_t		*AddressData2;
	uint16_t		*AddressData3;
	uint16_t		*AddressData4;
	uint16_t		ValueSendCnt;

