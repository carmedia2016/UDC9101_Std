/*********************************************************************
;* 文件名: SCI.h *
;* 作者: 
;* 最后修改日期:  *
;* 描述: SCI通信部分数据结构定义
;* *参考文件:
;**********************************************************************/

struct SSCIFlagISR_BITS
{
	uint16_t	bSCIReceiving:1;
			/*	BIT0
			SCI处于接收数据中
			置位有效
			*/

	uint16_t	bSCIRxdHByte:1;
			/*	BIT1
			SCI接收高字节标志
			置位有效
			*/

	uint16_t	bSCIRxdReady:1;
			/*	BIT2
			SCI接收完成标志
			置位有效
			*/

	uint16_t	bBIT3:1;
			/*	BIT3
			保留
			*/
	
	uint16_t	bSCITxdHByte:1;
			/*	BIT4
			SCI发送高字节标志
			置位有效
			*/

	uint16_t	bSCITxdOver:1;
			/*	BIT5
			SCI发送数据结束标志
			置位有效
			*/

	uint16_t	bBIT6_7:2;
			/*	BIT6~7
			保留
			*/

	uint16_t	bSCIRxdNull:1;
			/*	BIT8
			SCI接收数据无效标志
			置位有效
			*/
			
	uint16_t	bSOIFlag:1;
			/*	BIT9
			SCI接收到帧起始标志
			置位有效
			*/
	uint16_t	bDataUpdate:1;
			/*BIT10
			Modbus_SCI数据更新标志
			置位有效
			*/
	uint16_t	bBIT11_15:5;
			/*	BIT10~15
			保留
			*/
	
};



struct SSCIFlagMain_BITS
{
	uint16_t	bFuncodeError:1;
			/*	BIT0
			接受功能码错误
			置位有效
			*/
			
	uint16_t	bAddrError:1;
			/*	BIT1
			接受地址错误
			置位有效
			*/
			
	uint16_t	bValueError:1;
			/*	BIT2
			接受数据内容错误
			置位有效
			*/

	uint16_t	bCRCError:1;
			/*	BIT3
			接收数据CRC校验和错误
			置位有效
			*/

	uint16_t	bBatCheckCmd:1;
			/*	BIT4
			收到电池自检命令
			置位有效
			*/
			
	uint16_t	bSetRecValue:1;
			/*	BIT5
			收到SCI内码值设置指令
			置位有效
			*/
			
	uint16_t	bSetRecAddress:1;
			/*	BIT6
			收到SCI内码地址设置指令
			置位有效
			*/
			
	uint16_t	bBIT7_15:9;
			/*	BIT7~15
			保留
			*/
	
};



struct SSCISetCmd_BITS
{
	uint16_t bSCIExeMode:2;
			/*	BIT0~1	指令执行方式
			00	直接执行指令
			01	预设指令
			10	确定指令
			11	取消指令
			*/

	uint16_t	bChgForbid:1;
			/*Bit2
			充电禁止
			置位有效
			*/
			
	uint16_t	bBit3_5:3;
			/*	BIT3~5
			保留
			*/

	uint16_t	bOutBreaker:1;
			/*	BIT6
			输出空开状态
			置位表示闭合
			*/

	uint16_t	bGenerator:1;
			/*	BIT7
			发电机接入状态
			置位表示有接入
			*/
			
	uint16_t	bSCIFaultClear:1;
			/*	BIT8
			故障清除
			置位有效
			*/

	uint16_t	bSCIManualOn:1;	
			/*	BIT9
			手动开机
			置位有效
			*/	
			
	uint16_t	bSCIManualOff:1;	
			/*	BIT10
			手动关机
			置位有效
			*/

	uint16_t	bBatSelfChecking:1;	
			/*	BIT11
			启动电池自检命令
			置位有效
			*/

	uint16_t	bBatEOD:1;
			/*	BIT12
			电池电压低关机
			置位有效
			*/

	
	uint16_t	bBatCheckingCanecl:1;
			/*	BIT13
			取消电池自检命令
			置位有效
			*/

	uint16_t	bIntSwitch:1;
			/*	BIT14
			间断切换
			置位有效
			*/
			
	uint16_t	bBuzzSilence:1;
			/*	SCI设置蜂鸣器静音位
			置位静音
			保留
			*/		
};



union	USCIFlagISR
{
	uint16_t								all;
	struct	SHalf						half;
	struct	SSCIFlagISR_BITS			bit;
};



union	USCIFlagMain
{
	uint16_t								all;
	struct	SHalf						half;
	struct	SSCIFlagMain_BITS			bit;
};


union	USCISetCmd
{
	uint16_t								all;
	struct	SHalf						half;
	struct	SSCISetCmd_BITS				bit;
};



	
	union	USCIFlagMain				sSCIFlagMain;
	
	union	USCISetCmd					sSCISetCmd;




	union	UGeneralWord				SciInvAlarmH;			//BIT0~BIT15 -> D16~D31



//	uint16_t TestNum1;
//	uint16_t TestNum2;
//	uint16_t TestNum3;
//	uint16_t TestNum4;
//	uint16_t TestNum5;
//	uint16_t TestNum6;
/*****-----------调试---------*/

	union	USCIFlagISR				sSCIBFlagISR;
	
	union	USCIFlagMain				sSCIBFlagMain;



//接收数据
	//#pragma	DATA_SECTION(SCIARxRing, "buffsec")
	uint8_t	SCIARxRing[128];					//接收数据缓冲区
	uint8_t	*PointSCIARxBuff;
	uint16_t	SCIARxCnt;						// receiver buffer count
	uint16_t	SCIARxNum;

//发送数据
	uint8_t	*PointSCIATxBuff;
	uint16_t	SCIATxCnt;						// receiver buffer count
	uint16_t	SCIATxCount;					//发送延时

	uint16_t	SCIARxReady;
	uint16_t	SCIATxOver;

	uint16_t	UPSTurnOffCnt;
	uint16_t	UPSRestoreCnt;
	uint16_t	UPSTurnOffTime;
	uint32_t 	UPSRestoreTime;
	
	uint16_t	NoSCIAINTTxCnt;					//未发送数据计数器，以20ms为单位，考虑1分钟没有动作则复位
	uint16_t	NoSCIAINTRxCnt;
	uint16_t	NoSCIAFullRxCnt;		

