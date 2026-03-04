/*********************************************************************
;* 文件名: MainP.h *
;* *
;* 作者: 林宇
;* *
;* 最后修改日期: 06/12/07 *
;* *
;* 描述: C语言主程序部分函数定义
;* 
;* *参考文件:spra755a.pdf spru024e.pdf spru160c.pdf spru357.pdf
;**********************************************************************/
#ifndef	_GLOBALVAR_H
#define _GLOBALVAR_H

struct SWorkMode_BITS
{
   uint16_t	bBasicMode:3;
			/*	BIT0~2
			基本运行模式
			000：工作模式
			001：单板检测模式
			010：维修模式
			011：UPS测试模式
			100：自老化模式
			*/
	
	uint16_t	bParallelMode:1;
			/*	BIT3
			并机模式
			0:单机
			1:并机
			*/
			
	uint16_t	bSingleMode:2;
			/*	BIT4~5
			单机工作模式：
			00：在线式
			01：热备份主机
			10：热备份从机
			11：ECO模式
			*/
			
	uint16_t	bRateCapacity:2;
			/*	BIT6~7
				额定容量
				000:1KVA
				001:2KVA
				002:3KVA
				
			*/

	uint16_t	bExtBattery:1;
			/*	BIT8
				标机长机机型
				0:标机
				1:长机
			*/
			
	uint16_t	bOutVolt:2;
			/*	BIT9~10
			输出电压等级
			00:220V
			01:230V
			10:240V
			11:208V
			*/
			
	uint16_t	bOutFreq:1;
			/*	BIT11
			输出频率等级
			0:50Hz
			1:60Hz
			*/

	uint16_t	bRuningMode:1;
			/*	BIT12
			当前运行模式
			0:单机在线式
			1：ECO模式
			*/

	uint16_t	bPF90:2;
			/*	BIT13-BIT14
				输出PF
				1:80%PF
				2:90%PF
			*/
			
	uint16_t	bADSelectMode:1;
			/*	BIT15
				采样选择
				0：采样 /控制PFC
				1: 采样 /控制INV
			*/
};



struct SMonitorCommand_BITS
{
	uint16_t	bShutDown:1;
			/*	BIT0
			集中监控关机命令
			置位有效
			*/

	uint16_t	bConnect1:1;
			/*	BIT1
			集中监控关机命令
			置位有效
			*/

	uint16_t	bConnect2:1;
			/*	BIT2
			集中监控关机命令
			置位有效
			*/

	uint16_t	bBIT3_4:2;
			/*	BIT3~4
			保留
			*/

	uint16_t	bManualOff1:1;
			/*	BIT5
			手动关机命令
			置位有效
			*/

	uint16_t	bManualOn2:1;
			/*	BIT6
			手动开机命令
			置位有效
			*/

	uint16_t	bManualOff2:1;
			/*	BIT7
			手动关机命令
			置位有效
			*/
	
	uint16_t	bBIT8_15:8;
			/*	BIT8~15
			保留
			*/
};



struct SMonitorConfirm_BITS
{
	uint16_t	bManualOn:1;
			/*	BIT0
			手动开机命令
			置位有效
			*/
		
	uint16_t	bManualOff:1;
			/*	BIT1
			手动关机命令
			置位有效
			*/

	uint16_t	bFaultClear:1;
			/*	BIT2
			故障清除
			置位有效
			*/
	
	uint16_t	bBIT3:1;
			/*	BIT3
			保留
			*/
	
	uint16_t	bConfirm:1;
			/*	BIT4
			确认命令
			置位有效
			*/
		
	uint16_t	bCancel:1;
			/*	BIT5
			取消命令
			置位有效
			*/

	uint16_t	bMonitorOnline:1;
			/*	BIT6
			监控联机位
			置位有效
			*/
			
	uint16_t	bManualOnBuzz:1;
			/*	BIT7
			开机响应位
			置位有效
			*/
	
	uint16_t	bManualOffBuzz:1;
			/*	BIT8
			关机响应位
			置位有效
			*/
		
	uint16_t	bParamSetBuzz:1;
			/*	BIT9
			参数设置响应位
			置位有效
			*/

	uint16_t	bSelectPress:1;
			/*	BIT10
			段码LCD面板Select键按下
			置位有效
			*/

	uint16_t	bSelectBuzz:1;
			/*	BIT11
			Select按键音
			置位有效
			*/
			
	uint16_t	bBIT12_15:4;
			/*	BIT10~15
			保留
			*/
};



struct	SRecState_BITS
{
	uint16_t	bRecStage:2;
			/*	BIT0~1
			整流器开机状态
			00：关机
			01：整流器软启动
			10：正常运行
			*/

	uint16_t	bRecSource:2;
			/*	BIT2~3
			整流器运行状态
			00: 未供电
			01: 主路供电
			10: 电池供电
			11: 联合供电
			*/

	uint16_t	bBatterySource:1;
			/*	BIT4
			电池模式运行
			0： 
			1：电池模式运行
			*/

	uint16_t	bMainsToBattSwitch:1;
			/*	BIT5
			主路电池间断切换中
			置位有效
			*/	

	uint16_t	bPhaseLock:1;
			/*	BIT6
			相位锁定标志
			置位有效
			*/

	uint16_t	bRecOverCur:1;
			/*	BIT7
			整流器过流
			置位有效
			*/

	uint16_t	bPowerWalkInForbid:1;
			/*	BIT8
			Power Walk In禁止
			置位有效
			*/

	uint16_t	bRecReady:1;
			/*	BIT9
			整流器准备好
			置位有效
			*/

	uint16_t	bLowLevelReg:1;
			/*	BIT10
			电池供电轻载下调节
			置位有效
			*/

	uint16_t	bLoadImpact:1;
			/*	BIT11
			突加突卸载冲击
			置位有效
			*/

	uint16_t	bHardRegDeadT:1;
			/*	BIT12
			动态响应恢复期
			置位有效
			*/

	uint16_t	bSwitchStage:2;
			/*	BIT13~14
			主路电池间断切换阶段
			00:无间断切换
			01:间断切换一,合A相正负晶闸管，断继电器执行时间20ms，封BC相主路脉冲
			10:间断切换二,断A相晶闸管，封A相主路脉冲
			11:间断切换三,一个主循环后后切到电池
			*/
			
	uint16_t	bBattToMainsSwitch:1;
			/*	BIT15
			电池主路间断切换中
			置位有效
			*/	
};



struct SRecAuxState_BITS
{
	uint16_t	bMainPowLost:1;
			/*	BIT0
			主路电掉电标志
			置位为主路电掉电
			*/

	uint16_t	bMainRenewTimeOut:1;
			/* BIT1
			主路恢复延时到标志
			置位有效
			*/

	uint16_t	bMSTSSoftStart:2;
			/*	BIT2~3
			晶闸管软启动状态标志
			00:主路晶闸管未开启
			01:主路晶闸管软启动阶段1
			10:主路晶闸管软启动阶段2
			11:主路晶闸管软启动结束
			*/

	uint16_t bMainRange:1;
			/*	BIT4
			主路范围
			0：正常
			1：异常
			*/

	uint16_t	bSysPowered:1;
			/*	BIT5
			系统已经发生过上电
			置位有效
			*/

	uint16_t	bBatColdBootEnd:1;
			/*	BIT6
			电池冷启动结束
			置位有效
			*/

	uint16_t	bBatChecking:1;
			/*	BIT7
			电池自检中
			置位有效
			*/

	uint16_t	bBatColdBootFail:1;
			/*	BIT8
			电池冷启动失败
			置位有效
			*/

	uint16_t	bChargerNChkOver:1;
			/*	BIT9
			负充电器自检结束
			置位有效
			*/
			
	uint16_t	bMainsSequence:2;
			/*	BIT10~11
			输入三相相序
			00:未判断
			01:正序
			10:反序
			11:同相
			*/

	uint16_t	bMainFreqErr:1;
			/* BIT12
			主路频率异常
			置位有效
			*/

	uint16_t	bMainVoltErr:1;
			/* BIT13
			主路电压异常
			置位有效
			*/

	uint16_t	bNoMains:1;
			/* BIT14
			主路无
			置位有效
			*/
			
	uint16_t	bMainVoltLow187:1;
			/*	BIT15
			主路电压低于187V
			*/	
};



struct SBatState_BITS
{
	uint16_t	bBatOffline:1;
			/*	BIT0
			电池无
			置位有效
			*/

	uint16_t	bBatSupply:1;
			/*	BIT1
			电池供电
			置位有效
			*/

	uint16_t	bBatCheckOver:1;
			/*	BIT2
			
			*/

	uint16_t	bBatEOD:1;
			/*	BIT3
			电池放电终了
			置位有效
			*/

	uint16_t	bBatReverse:1;
			/*	BIT4
			电池接反
			置位有效
			*/

	uint16_t	bBatAvgChrgForbid:1;
			/*	BIT5
			均充禁止
			置位有效
			*/

	uint16_t	bBatSingleVolt:2;
			/*	BIT6~7
			单节电池电压
			00:		2V
			01:		4V
			10:		6V
			11:		12V
			*/

	uint16_t	bBatOverVoltage:1;
			/*	BIT8
			电池过压
			置位有效
			*/

	uint16_t	bBatCheckingStart:1;
			/*	BIT9
			电池自检计时开始
			置位有效
			*/
			
	uint16_t	bBatLowVoltPreAlarm:1;
			/*	BIT10
			电池电压低预告警
			置位有效
			*/

	uint16_t	bBatColdStartOff:1;
			/*	BIT11
			电池冷启动关机(保留－－源于7.5K问题)
			电池冷启动晶闸管开通时，如果马上关机不能关掉
			置位有效
			*/
			
	uint16_t	bBatCapInitComp:1;
			/*	BIT12
			电池容量初始化完成
			置位有效
			*/
			
	uint16_t	bBatCapReCalc:1;
			/*	BIT13
			电池容量重新计数命令
			置位无效
			*/	
			
	uint16_t	bBatFault:1;
			/*	BIT14
			电池故障
			置位有效
			*/


	uint16_t	bBatAvailable:1;
			/*	BIT15
			电池可用(指电池可以供电，要求电池有电池无过压接反及欠压)
			置位有效
			*/
};

//电池容量预测之老化率校正
struct SBatAgingState_BITS
{
	uint16_t	bEnble:1;
			/*BIT00
			使能老化率
			置位有效
			*/
			
	uint16_t	bAgingStateChecking:1;
			/*BIT01
			电池老化率自检中
			置位有效
			*/		
			
	uint16_t	bAgingStateSaveCmd:1;
			/*BIT02
			电池老化率保存控制指令位
			置位有效
			*/
			
	uint16_t	bBIT03:1;
			/*BIT003
			保留

			*/

	uint16_t	bOutCapacityChange:1;
			/*BIT04
			老化率自检中负载跳变位
			置位有效
			*/
			
	uint16_t	bBatAgingError:1;
			/*BIT05
			老化率低于20 %报电池故障位
			置位有效
			*/

	uint16_t	bDateInitial:1;
			/*BIT06
			老化率数据初始化
			置位有效
			*/

	uint16_t	bBatChecking:1;
			/*BIT07
			电池自检启动老化率状态
			置位有效
			*/
	uint16_t	bPercent98Star:1;
			/*BIT08
			容量率达98%启动电池老化率状态
			置位有效
			*/
	uint16_t	bCommunicationError:1;
			/*BIT09
			整流逆变IIC读写错误标志
			置位有效
			*/
	uint16_t	BIT1_15:6;
			/*BIT10_15
			保留
			*/
	
};


struct SBalanceState_BITS
{
	uint16_t	BalWork:1;
			/*	BIT0
			平衡电路工作
			置位有效
			*/

	uint16_t	bBIT1_2:2;
			/*	BIT1~2
				保留
			*/

	uint16_t	BalWorking:1;
			/*	BIT3
			平衡电路正在工作
			置位有效
			*/
			
	uint16_t	bBalVoltCorr:1;
			/*	BIT4
			平衡电压已校正(现未使用)
			置位有效
			*/
	
	uint16_t	bBIT5_15:11;
			/*	BIT5~15
				保留
			*/
};



struct SChargerState_BITS
{
	uint16_t	bBatChg:1;
			/*	BIT0
			充电器充电
			置位有效
			*/

	uint16_t	bBatChgType:2;
			/*	BIT1~2
			负充电器充电类型
			00: 没有充电
			01: 均充(恒流充电)
			10: 浮充(恒压充电)
			*/

	uint16_t	bBatCharging:1;
			/*	BIT3
			充电器正在充电
			置位有效
			*/
			
	uint16_t	bBIT4:1;
			/*	BIT4
				保留
			*/

	uint16_t	bBatChgPermit:1;
			/*	BIT5
			充电器充电允许
			置位有效
			*/

	uint16_t	bBatAvgTimeOut:1;
			/*	BIT6
			均充时间到
			置位有效
			*/

	uint16_t	bChgChecking:1;
			/*	BIT7
			充电器自检中
			置位有效
			*/

	uint16_t	bChargSoftStart:1;
			/*	BIT8
			充电软启动中
			置位有效
			*/

	uint16_t	bNoBattery:1;
			/*	BIT9
			充电时判断电池无
			置位有效
			*/

	uint16_t	bBatChgStage1:1;
			/*	BIT10
			充电器自检中
			置位有效
			*/

	uint16_t	bBatChgStage2:1;
			/*	BIT11
			充电器自检中
			置位有效
			*/

	uint16_t	bBatChgStage3:1;
			/*	BIT12
			充电器自检中
			置位有效
			*/
			
	uint16_t	bBattChged:1;     //lanju
			/*	BIT13
			电池非初次充电
			置位有效
			*/
			
	uint16_t	bChgBreak:1;
			/*	BIT14
				充电中断中，用于电池无检测
				置位有效
			*/
	uint16_t	bBIT15:1;
			/*	BIT15
			保留
			*/
};



struct SInvRunState_BITS
{
	uint16_t	bInvEnergyRelease:1;
			/*	BIT0
			逆变能量释放开机,非正常供电开机(限时)
			高有效
			*/

	uint16_t	bBIT1:1;
			/*	BIT1
			保留
			*/
		
	uint16_t	bBpStatus:2;
			/*	BIT2~3
			旁路范围
			00：跟踪范围内
			01：超跟踪
			10：超保护
			*/
	
	uint16_t	bBpEmergency:1;			//NoPOffEnhance
			/*	BIT4
			旁路紧急可供电位(在逆变不能供电而可能导致断电时，旁路如果瞬时正常也可供电)
			*/
	
	uint16_t	bAutoOnForbid:1;
			/*	BIT5
			自启动禁止
			置位有效
			*/
	
	uint16_t	bBpInvSupply:2;
			/*	BIT6~7
			UPS供电状态
			00：均不供电
			01：旁路供电
			10：逆变供电
			*/

	uint16_t	bPowerLostForInvOff:1;
			/*	BIT8
			关机导致断电提示
			梦挥行?




			*/

	uint16_t	bOverLoadForInvOff:1;
			/*	BIT9
			关机导致过载提示
			置位有效
			*/

	uint16_t	bBpOverCurr:1;
			/*	BIT10
			旁路负载大于125%
			置位有效
			*/
			
	uint16_t	bHaveInvMaster:1;
			/*	BIT11
			有逆变
			置位有效
			*/
		
	uint16_t	bOutForbid:1;
			/*	BIT12
			输出禁止状态
			置位有效
			*/

	uint16_t	bStartPowerShortage:1;
			/*	BIT13
			启动容量不足
			置位有效
			*/

	uint16_t	bInvToBpIntSwitchPrompt:1;
			/*	BIT14
			间断切换到旁路提示
			置位有效
			*/

	uint16_t	bBpToInvIntSwitchPrompt:1;
			/*	BIT15
			间断谢坏侥姹涮崾?






			置位有效
			*/
};



struct	SInvAuxState_BITS
{
	uint16_t	bBIT0:1;
			/*	BIT0
			保留
			赋零
			*/

	uint16_t	bParaImpact:1;
			/*	BIT1
			并联冲击位，如果并机时环流导致母线冲高则走此位
			赋零
			*/

	uint16_t	bLBSInTrace:1;
			/*	BIT2
			LBS可跟踪
			置位有效
			*/

	uint16_t bLBSStatus:1;
			/*  BIT3
			LBS跟踪
			0：跟踪范围内
			1：超跟踪
			*/
		
	uint16_t	bMaster:1;
			/*	BIT4
			逆变主机
			置位有效
			*/
		
	uint16_t	bBpInTrace:1;
			/*	BIT5
			旁路可跟踪
			置位有效
			*/
		
	uint16_t	bSwitchClamp:1;
			/*	BIT6
			一小时内切换次数到
			置位有效
			*/

	uint16_t	bBpPermit:1;
			/*	BIT7
			旁路放开允许,初始上电需要整流器开启才放开
			置位有效
			*/

	uint16_t	bDCReady:1;
			/*	BIT8
			切换前直流分量判断
			置位有效
			*/

	uint16_t	bOverloadDeadline:1;
			/*	BIT9
			逆变过载延时到
			置位有效
			*/

	uint16_t	bAutoOnForbidEnable:1;
			/*	BIT10
			自启动禁止
			置位有效
			*/

	uint16_t	bBpCross:1;
			/*	BIT11
			旁路切换过零
			置位有效
			*/

	uint16_t bInvCross:1;
			/* BIT12
			逆变切换过零
			置位有效
			*/
	
	uint16_t	bMasterSYNSignal:1;
			/*	BIT13
			主机同步信号正常
			置位有效
			*/

	uint16_t	bInvPWMOn:1;
			/*	BIT14
			逆变桥臂开通位
			置位有效
			*/

	uint16_t	bBpOverLoad:1;
			/*	BIT15
			旁路过载
			置位有效
			*/		
};



/*struct	SHardFaultSignal_BITS
{
	uint16_t	bInvOverCurent:1;
				BIT0
			逆变过流
			置位有效
			
		
	uint16_t	bInvOverTemp:1;
				BIT1
			逆变模块过温
			置位有效
			

	uint16_t	bBIT2:1;
				BIT2
			保留
			

	uint16_t	bDCOverVoltage:1;
				BIT3
			直流母线过压
			置位有效
			
		
	uint16_t	bAuxPowerLost:1;
				BIT4
			辅助电源掉电
			置位有效
			
		
	uint16_t	bParaCableDisConnect:1;
				BIT5
			并机线未连接
			置位有效
			
		
	uint16_t	bParaRelayFault:1;
				BIT6
			并联继电器故障
			置位有效
			

	uint16_t	bIBusProtect:1;
				BIT7
			逆变过流
			置位有效
			

	uint16_t	bBatChgFault:1;
				BIT8
			负充电器故障
			置位有效
			

	uint16_t	bBatChgPFault:1;
				BIT9
			正充电器故障
			置位有效
			

	uint16_t	bBIT10_15:6;
				BIT10~15
			保留		
			
};*/



struct	SRecSystemFault_BITS
{
	uint16_t	bRecFault:1;
			/*	BIT0
			整流器故障
			置位有效
			*/

	uint16_t	bBatPChgFault:1;
			/*	BIT1
			正组电池充电器故障
			置位有效
			*/

	uint16_t	bBatNChgFault:1;
			/*	BIT2
			负组电池充电器故障
			置位有效
			*/

	uint16_t	bSoftStartupFault:1;
			/*	BIT3
			软启动失败
			置位有效
			*/

	uint16_t	bBatDchgSTSFault:1;
			/*	BIT4
			电池放电晶闸管故障
			置位有效
			*/

	uint16_t	bMainSTSFault:1;
			/*	BIT5
			主路晶闸管故障
			置位有效
			*/

	uint16_t	bBatChgSTSFault:1;
			/*	BIT6
			电池充电晶闸管故障
			置位有效
			*/

	uint16_t	bBusVoltDiffOver:1;
			/*	BIT7
			母线压差大
			置位有效
			*/

	uint16_t	bBatReverse:1;
			/*	BIT8
			电池接反
			置位有效
			*/

	uint16_t	bNAbsent:1;
			/*	BIT9
			输入缺零
			置位有效
			*/

	uint16_t	bRecTempOver:1;
			/* BIT10
			整流模块过温
			置位有效
			*/

	uint16_t	bDcAbnormal:1;
			/*	BIT11
			直流母线电压异常故障
			置位有效
			*/

	uint16_t	bDCOverVoltage:1;
			/*	BIT12
			直流母线过压
			置位有效
			*/

	uint16_t	bDCLowVolt:1;
			/*	BIT13
			直流母线欠压
			置位有效
			*/

	uint16_t	bBIT14_15:2;
			/*	BIT14~15
			保留
			*/
};



struct	SInvSystemFault_BITS
{
	uint16_t	bInvFault:1;
			/*	BIT0
			逆变器故障
			置位有效
			*/
		
	uint16_t	bInvBrigeShort:1;
			/*	BIT1
			逆变桥臂直通
			置位有效
			*/
		
	uint16_t	bInvSTSShort:1;
			/*	BIT2
			逆变晶闸管短路
			置位有效
			*/
		
	uint16_t	bInvSTSOpen:1;
			/*	BIT3
			逆变晶闸管断路
			置位有效
			*/
		
	uint16_t	bBpSTSShort:1;
			/*	BIT4
			旁路晶闸管短路
			置位有效
			*/
		
	uint16_t	bBpSTSOpen:1;
			/*	BIT5
			旁路晶闸管断路
			置位有效
			*/

	uint16_t	bParaComFault:1;
			/*	BIT6
			并机通讯故障
			置位有效
			*/
		
	uint16_t	bCurrShareFault:1;
			/*	BIT7
			并机均流故障
			置位有效
			*/
		
	uint16_t	bOperateFault:1;
			/*	BIT8
			用户操作故障
			置位有效
			*/
		
	uint16_t	bParaRelayFault:1;
			/*	BIT9
			并联继电器故障
			置位有效
			*/
		
	uint16_t	bInvDCOver:1;
			/*	BIT10
			逆变直流分量过大
			置位有效
			*/

	uint16_t	bInvTempOver:1;
			/*	BIT11
			逆变模块过温
			置位有效
			*/	

	uint16_t	bFeedbackProtect:1;
			/*	BIT12
			回馈保护
			置位有效
			*/

	uint16_t	bParaCableDisConnect:1;
			/*	BIT13
			并机线未连接
			置位有效
			*/

	uint16_t	bFuseOpen:1;
			/* BIT14
			熔丝断
			置位有效
			*/
			
	uint16_t	bCANFault:1;
			/*	BIT15
			并机CAN通讯故障
			置位有效
			*/
};


struct	SLogicState_BITS
{
	uint16_t	b1ms:1;
			/*	BIT0
			1ms到
			置位有效
			*/

	uint16_t	b20ms:1;
			/*	BIT1
			20ms到
			置位有效
			*/

	uint16_t	bInitialReady:1;
			/*	BIT2
			初始化准备完毕
			置位有效
			*/

	uint16_t	bParamsetReq:1;
			/*	BIT3
			监控参数设置请求
			置位有效
			*/
		
	uint16_t	bParamFresh:1;
			/*	BIT4
			参数设置更新标志
			置位有效
			*/
		
	uint16_t	bNewFaultArise:1;
			/*	BIT5
			有新故障
			置位有效
			*/
		
	uint16_t	bXsFaultRecordReq:1;
			/*	BIT6
			上传故障记录请求标志
			置位有效
			*/

	uint16_t	bRamCheckError:1;
			/*	BIT7
			内存自检错误
			置位有效		
			*/

	uint16_t	bSCIOnOffCtrl:1;
			/*	BIT8
			SCI发送的控制S,SR 命令
			置位有效
			*/

	uint16_t	b1min:1;
			/*	BIT9
			1min到
			置位有效
			*/

	uint16_t	bPowerOnTimeOut:1;
			/*	BIT10
			上电延时到
			置位有效
			*/

	uint16_t	bSelfChecking:1;
			/*	BIT11
			监控发送的自检控制命令
			置位有效
			*/

	uint16_t	bInitialFault:1;
			/*	BIT12
			上电初始化故障
			置位有效
			*/

	uint16_t	bSCIBatCheckingCtrl:1;
			/*	BIT13
			SCI电池自检命令
			置位有效(电池自检开始和取消均置位)
			*/

	uint16_t	bSPIBatCheckingCtrl:1;
			/*	BIT14
			SPI电池自检命令
			置位有效(电池自检开始和取消均置位)
			*/

	uint16_t	bSPIMonitorCtrl:1;
			/*	BIT15
			SPI发送的控制命令
			置位有效
			*/
} ;
	


struct	SRMSCALLogic_BITS
{
	uint16_t	bInvRMSCAL:1;
			/*	BIT0
			逆变有效值更新标志
			置位有效
			*/

	uint16_t	bBPRMSCAL:1;
			/*	BIT1
			旁路有效值更新标志
			主旁同源
			*/

	uint16_t	bOutRMSCAL:1;
			/*	BIT2
			输出有效值更新标志
			置位有效
			*/

	uint16_t	bInvHarmoCAL:1;
			/*	BIT3
			谐波控制计算更新标志
			置位有效
			*/

	uint16_t	bMainsVoltCAL:1;
			/*	BIT4
			主路电压计算更新标志
			置位有效
			*/

	uint16_t	bMainsCurrCAL:1;
			/*	BIT5
			主路电流计算更新标志
			置位有效
			*/

	uint16_t	bMainsFilterCAL:1;
			/*	BIT6
			主路电压电流滤波值计算
			置位有效
			*/

	uint16_t	bInvFilterCAL:1;
			/*	BIT7
			主路电压电流滤波值计算
			置位有效
			*/

	uint16_t	bOutFilterCAL:1;
			/*	BIT8
			主路电压电流滤波值计算
			置位有效
			*/

	uint16_t	bTemperatureCal:1;
			/*	BIT9
			温度采样值换算由输出电压计算标志触发
			置位有效
			*/
			
	uint16_t	bCarrySyn:1;
			/*  BIT10
			表示进行载波同步校正
			置位有效
			*/

	uint16_t	bCirDynamicReg:1;
			/*  BIT10
			表示本周期进行了环流动态调节(一般来说是输入源的频率发生了波动)
			置位有效
			*/
			
	uint16_t	bBIT12_15:4;
			/*	BIT12~15
			保留
			*/
};
	


struct	SInvState_BITS
{
	uint16_t	bInvStage:2;
			/*	BIT0~1
			逆变开机状态
			00: 关机
			01：软启动
			10: 起动完毕未供电
			11：正常
			*/

	uint16_t	bFreqTarget:4;
			/*	BIT2~5
			频率跟踪对象
			0000：本振
			0001：旁路
			0010：输出
			0100：LBS
			1000：主机
			*/

	uint16_t	bAmpTarget:2;
			/*	BIT6~7
			幅值跟踪对象
			00：额定
			01：旁路
			10：输出
			*/
		
	uint16_t	bPhaseLock:1;
			/*	BIT8
			相位锁定
			置位有效
			*/
		
	uint16_t	bAmpLock:1;
			/*	BIT9
			幅值锁定
			置位有效
			*/

	uint16_t	bInvReady:1;
			/*	BIT10
			本机逆变待机位
			置位有效
			*/

	uint16_t	bMasterSYN:1;
			/*	BIT11
			与主机同步
			置位有效
			*/

	uint16_t	bInvOverload:1;
			/*	BIT12
			逆变过载
			置位有效
			*/

	uint16_t	bOutShort:1;
			/*	BIT13
			输出短路
			置位有效
			*/

	uint16_t	bParaOverload:1;
			/*	BIT14
			并机过载
			置位有效
			*/

	uint16_t	bSystemUnlock_B:1;
			/*	BIT15
			并机系统不锁定旁路
			置位有效
			*/
};


struct SMainState_BITS
{
	uint16_t	bVoltRangeA:4;
			/*  BIT0~3
			主路电压范围
			0001: 异常低
			0010: 欠压
			0100: 正常范围内
			1000: 异常高
			*/

	uint16_t	bVoltRangeB:4;
			/*  BIT4~7
			主路电压范围
			0001: 异常低
			0010: 欠压
			0100: 正常范围内
			1000: 异常高
			*/
			
	uint16_t	bVoltRangeC:4;
			/*  BIT8~11
			主路电压范围
			0001: 异常低
			0010: 欠压
			0100: 正常范围内
			1000: 异常高
			*/

	uint16_t	bMainFreqRange:3;
			/*  BIT12~14
			主路电压频率范围
			001: 异常低
			010: 正常范围内
			100: 异常高
			*/
	
	uint16_t 	bReverse:1;
			/*	BIT15
			输入反序
			置位有效
			*/
};



struct	SBpState_BITS
{
	uint16_t	bBpVoltRange:4;
			/*	BIT0~3
			旁路电压范围
			0001：保护范围下
			0010：保护范围内跟踪范围下
			0000：跟踪范围内
			0100：保护范围内跟踪范围上
			1000：保护范围上
			*/

	uint16_t	bBpFreqRange:4;
			/*	BIT4~7
			旁路频率范围
			0001：保护范围下
			0010：保护范围内跟踪范围下
			0000：跟踪范围内
			0100：保护范围内跟踪范围上
			1000：保护范
			*/

	uint16_t	bBIT8_15:8;
			/*	BIT8~15
			保留
			*/
};



struct	SLBSState_BITS
{
	uint16_t	bLBSFreqRange:4;
			/*	BIT0~3
			LBS频率范围
			0001：保护范围下
			0010：保护范围内跟踪范围下
			0000：跟踪范围内
			0100：保护范围内跟踪范围上
			1000：保护范围上
			*/

	uint16_t	bBIT4_15:12;
			/*	BIT4~15
			保留
			*/
};



struct	SOutState_BITS
{
	uint16_t	bOutputAmpStatus:1;
			/*	BIT0
			输出电压幅值正常
			置位有效
			*/

	uint16_t	bOutputFreqStatus:1;
			/*	BIT1
			输出电压频率正常
			置位有效
			*/

	uint16_t	bOverLoadState:3;
			/*	BIT2~4
			过载状态
			000:未过载
			001:过载110% 以内
			010:过载125%
			011:过载150%
			100:过载大于150%
			*/

	uint16_t	bBIT5_15:11;
			/*	BIT5~15
			保留
			*/
};



struct	SBreakState_BITS
{
	uint16_t	bBpBreaker:1;
			/*	BIT0
			旁路空开状态
			置位合上
			*/

	uint16_t	bOutBreaker:1;
			/*	BIT1
			输出空开状态
			置位合上
			*/
		
	uint16_t	bMaintenceBreaker:1;
			/*	BIT2
			维修空开状态
			置位合上
			*/

	uint16_t	bBpSideHoldConfirm:1;
			/*	BIT3
			强制旁路确认信号
			置位合上
			*/
			
	uint16_t	bInvStatusConfirm:1;
			/*	BIT4
			系统逆变侧确认信号
			置位合上
			*/

	uint16_t	bMainsBreaker:1;
			/*	BIT5
			主路空开状态
			置位合上
			*/
			
	uint16_t	bBIT6_7:2;
			/*	BIT6~7
			保留
			*/
			
	uint16_t	bInvRlyStickConf:1;
			/*	BIT8
			逆变继电器粘死确认
			置位合上
			*/
			
	uint16_t	bBIT9_15:7;
			/*	BIT9~15
			保留
			*/
};
	
struct	SSwitchMode_BITS
{
	uint16_t	bBPInvSwitch:2;
			/*	BIT0~1
			切换意愿
			00：不做切换；
			01：切换至逆变
			10：切换至旁路
			*/
	
	uint16_t	bIntSwitch:1;
			/*	BIT2
			间断切换
			置位有效
			*/
			
	uint16_t	bIntProcessing:1;
			/*	BIT3
			间断进行中
			置位有效
			*/

	uint16_t	bBIT4_8:5;
			/*	BIT4~8
			保留
			*/

	uint16_t	bOutSwitchStage:2;
			/*	BIT9~10
			0:无切换动作
			1:切换过程一，旁路晶闸管合旁路晶闸管断阶段
			2:切换过程二，逆变旁路晶闸管兼断，均不供电阶段(此阶段存在于间断切换)
			3:切换过程三，逆变晶闸管合逆变晶闸管断阶段
			*/

	uint16_t	bInvOffToBpUninterrupt:1;
			/*	BIT11
			逆变关机不间断切换
			置位有效
			*/

	uint16_t	bECOStage2:1;
			/*	BIT12
			ECO切换阶段2
			置位有效
			*/

	uint16_t	bECOStage1:1;
			/*	BIT13
			ECO切换阶段1
			置位有效
			*/

	uint16_t	bCrossSwitch:1;
			/*	BIT14
			需要过零切换
			置位有效
			*/	

	uint16_t	bIntTimeOn:1;
			/*	BIT15
			间断时间到
			置位有效
			*/
};



struct	STemperatureSignal_BITS
{
	uint16_t	bTemp1:1;
			/*	BIT0
			温度1
			*/
	
	uint16_t	bTemp2:1;
			/*	BIT1
			温度1
			*/
			
	uint16_t	bTemp3:1;
			/*	BIT2
			温度1
			*/
			
	uint16_t	bTemp4:1;
			/*	BIT3
			温度1
			*/

	uint16_t	bBIT4_15:12;
			/*	BIT4~15
			保留
			*/
};

struct	SRecOnOff_BITS
{
	uint16_t	bRecFaultOff:1;
			/*	BIT0
			整流器故障关机
			置位有效
			*/
			
	uint16_t	b15VPowerLost:1;
			/*	BIT1
			辅助电源掉电关机
			置位有效
			*/
			
	uint16_t	bOverTemp:1;
			/*	BIT2
			过温关机
			置位有效
			*/
			
	uint16_t	bSTSFaultOff:1;
			/*	BIT3
			晶闸管故障关机
			置位有效
			*/
			
	uint16_t	bNoPowerSupply:1;
			/*	BIT4
			均不供电关机
			置位有效
			*/
			
	uint16_t	bFanFault:1;
			/* BIT5
			风扇故障关机
			置位有效
			*/
	
	uint16_t	bEPO:1;
			/*	BIT6
			EPO关机
			置位有效
			*/

	uint16_t	bBridgeShort:1;
			/*	BIT7
			桥臂直通关机
			置位有效
			*/
			
	uint16_t	bManualOff:1;
			/*	BIT8
			无市电电池下电关机
			置位有效
			*/

	uint16_t	bPowerFault:1;
			/*	BIT9
			电源板故障
			低有效
			*/

	uint16_t	bSoftStartupFault:1;
			/*	BIT10
			软启动失败
			置位有效
			*/

	uint16_t	bOperateFault:1;
			/*	BIT11
			用户操作故障
			置位有效
			*/

	uint16_t	bBatEOD:1;
			/* BIT12
			电池电压低关机
			置位有效
			*/
			
       uint16_t	bOverCurr:1;
			/*	BIT13 
			整流器过流
			*/
			
	uint16_t	bSysAbnormal:1;
			/*	BIT14
			系统异常导致整流器关机
			*/

	uint16_t	bRecSumOnOff:1;
			/*	BIT15
			整流器总开机位
			置位有效
			*/
};



struct SInvOff_BITS
{
	uint16_t	bOperateFault:1;
			/*	BIT0
			用户操作故障
			置位有效
			*/

	uint16_t	bOverloadDeadline:1;
			/*	BIT1
			逆变过载延时到
			置位有效
			*/

	uint16_t	bOutForbid:1;
			/*	BIT2
			输出禁止关机
			置位有效
			*/

	uint16_t	bOverTemp:1;
			/*	BIT3
			逆变过温关机
			置位有效
			*/

	uint16_t	bDcAbnormal:1;
			/*	BIT4
			直流母线异常
			置位有效
			*/

	uint16_t	bInvFault:1;
			/*	BIT5
			逆变器故障
			置位有效
			*/
	
	uint16_t	bEPO:1;
			/*	BIT6
			EPO关机
			置位有效
			*/

	uint16_t	bInvSTSShort:1;
			/*	BIT7
			逆变晶闸管短路
			置位有效
			*/
	
	uint16_t	bInvBrigeShort:1;
			/*	BIT8
			逆变桥臂直通
			置位有效
			*/
	
	uint16_t	bParaRelayFault:1;
			/*	BIT9
			并联继电器故障
			置位有效
			*/
	
	uint16_t	bBpSTSShort:1;
			/*	BIT10
			旁路晶闸管短路
			置位有效
			*/
	
	uint16_t	bInvSTSOpen:1;
			/*	BIT11
			逆变晶闸管断路
			置位有效
			*/
	
	uint16_t	bOutShort:1;
			/*	BIT12
			短路关机
			置位有效
			*/
	
	uint16_t	bInvRlyStick:1;
			/*	BIT13
			逆变继电器粘住
			置位有效
			*/

	uint16_t	bAutoOnForbid:1;
			/*	BIT14
			逆变启动禁止关机
			置位有效
			*/

	uint16_t	bManualOff:1;
			/*	BIT15
			手动关机
			置位有效
			*/	
};


	
struct SInvOn_BITS
{
	uint16_t	bBpSideHold:1;
			/*	BIT0
			强制旁路关机
			置位有效
			*/

	uint16_t	bParaImpact:1;
			/*	BIT1
			并联冲击切旁路
			置位有效
			*/

	uint16_t	bLCDSet:1;
			/*   BIT2
			LCD设置关机
			*/
	uint16_t	bPowerLost:1;
			/*	BIT3
			 辅助电源异常关机
			*/		
	uint16_t	bBIT4_8:5;
			/*	BIT3~8
			保留
			*/
		
	uint16_t	bInvManualOn:1;
			/*	BIT9
			手动开机
			置位有效
			*/
	
	uint16_t	bInvAutoOn:1;
			/*	BIT10
			无故障自开机
			置位有效
			*/
	
	uint16_t	bBIT11_14:4;
			/*	BIT11~14
			保留
			赋零
			*/
	
	uint16_t	bSumOnOff:1;
			/*	BIT15
			总开关机位
			置位开机
			*/		
};



struct SCan_BITS
{
	uint16_t	bInitialReady:1;
			/*	BIT0
			CAN初始化完毕
			置位有效
			*/

	uint16_t	bTransmit:1;
			/*	BIT1
			已经发送数据
			置位有效
			*/

	uint16_t	bReceProcessing:1;
			/*	BIT2
			处于数据接收状态
			置位有效
			*/

	uint16_t	bCompetitionPermit:1;
			/*	BIT3
			竞争允许
			置位有效
			*/

	uint16_t	bMaster:1;
			/*	BIT4
			本机通信主机
			置位有效
			*/

	uint16_t	bHaveMaster:1;
			/*	BIT5
			系统有通信主机
			置位有效
			*/
	
	uint16_t	bInquireTwo:1;
			/*	BIT6
			查询信息2
			置位有效
			*/

	uint16_t	bSendErr:1;
			/*	BIT7
			发送错误
			置位有效
			*/

	uint16_t	bParaChg:1;
			/*	BIT8
			并联充电位，表示已经有机子开始充电
			置位有效(仅模块机使用)
			*/

	uint16_t	bParaChgStyle:1;
			/*	BIT9
			均浮充判断位
			置位浮充(仅模块机使用)
			清零均充
			*/

	uint16_t	bParaSynSwBp:1;
			/*	BIT10
			并联同步旁路切换位，用于刚上电时并机同步旁路供电
			置位浮充(仅模块机使用)
			清零均充
			*/

	uint16_t	bBIT11_15:5;
			/*	BIT11~15
			保留
			*/
};

struct SADC_RESULT_MIRROR_REGS
{
	uint16_t  ADCRESULT0;    // Conversion Result Buffer 0
	uint16_t  ADCRESULT1;    // Conversion Result Buffer 1
	uint16_t  ADCRESULT2;    // Conversion Result Buffer 2
	uint16_t  ADCRESULT3;    // Conversion Result Buffer 3
	uint16_t  ADCRESULT4;    // Conversion Result Buffer 4
	uint16_t  ADCRESULT5;    // Conversion Result Buffer 5
	uint16_t  ADCRESULT6;    // Conversion Result Buffer 6
	uint16_t  ADCRESULT7;    // Conversion Result Buffer 7
	uint16_t  ADCRESULT8;    // Conversion Result Buffer 8
	uint16_t  ADCRESULT9;    // Conversion Result Buffer 9
	uint16_t  ADCRESULT10;   // Conversion Result Buffer 10
	uint16_t  ADCRESULT11;   // Conversion Result Buffer 11
	uint16_t  ADCRESULT12;   // Conversion Result Buffer 12
	uint16_t  ADCRESULT13;   // Conversion Result Buffer 13
	uint16_t  ADCRESULT14;   // Conversion Result Buffer 14
	uint16_t  ADCRESULT15;   // Conversion Result Buffer 15
};
struct	SCommandSignal_BITS
{
	uint16_t	bPFCEnable:1;
			/*	BIT0
			PFC使能
			置位有效
			*/
		
	uint16_t	bSystemUnlock:1;
			/*	BIT1
			本机未锁定旁路
			置位有效
			*/
		
	uint16_t  bInvParallelSumWait:1;
			/*	BIT2
			并联逆变总待机位
			置位有效
			*/
		
	uint16_t  bManualOnBuzz:1;
			/*	BIT3
			开机蜂鸣,置上则向监控发蜂鸣提示
			置位有效
			*/
		
	uint16_t  bManualOffBuzz:1;
			/*	BIT4
			关机蜂鸣,置上则向监控发蜂鸣提示
			置位有效
			*/
		
	uint16_t	bBIT5_7:3;
			/*	BIT5~7
			保留
			*/

	uint16_t	bConfirm:1;
			/*	BIT8
			确认命令
			置位有效
			*/

	uint16_t	bCancel:1;
			/*	BIT9
			取消命令
			置位有效
			*/

	uint16_t	bInvOnInvalid:1;
			/*	BIT10
			开机无效
			置位有效
			*/

	uint16_t	bManualOn:1;
			/*	BIT11
			手动开机
			置位有效
			*/

	uint16_t	bBpSTSBak:1;
			/*	BIT12
			旁路晶闸管驱动备份信号,防DSP跑飞掉电
			置位有效
			*/

	uint16_t	bBpSTS:1;
			/*	BIT13
			旁路晶闸管驱动
			置位有效
			*/
			
	uint16_t	bInvSTS:1;
			/*	BIT14
			逆变晶闸管驱动
			置位有效
			*/
		
	uint16_t	bManualOff:1;
			/*	BIT15
			手动关机备份
			置位有效
			*/
};



struct SRmsCalcState_BITS
{
	uint16_t	bMainsVoltage:1;
			/*	BIT0
			计算主路电压信号
			清零有效
			*/

	uint16_t	bMainsCurr:1;
			/*	BIT1
			计算主路电流信号
			清零有效
			*/
			
	uint16_t	bInverterVoltCurr:1;
			/*	BIT2
			计算逆变电压电流信号
			清零有效
			*/

	
	uint16_t	bOutputVoltCurr:1;
			/*	BIT3
			计算逆变电压电流信号
			清零有效
			*/

	uint16_t	bBIT4_15:12;
			/*	BIT4~15
			保留
			*/	
};







union	UBatAgingState
{
	uint16_t								all;
	struct	SHalf						half;
	struct	SBatAgingState_BITS		bit;
};

struct SVoltBPRange	{uint16_t	Bound[4];	uint16_t	Status[5];	uint16_t	Half_gap;};

struct SFreqRange	{uint16_t	Bound[4];	uint16_t	Status[5];	uint16_t	Half_gap;};

union UGeneralWord	{uint16_t all;struct SHalf	half;struct SGeneralWord_BITS bit;};
	
union UWorkMode	{uint16_t all;struct SWorkMode_BITS bit;};

union UMonitorCommand	{uint16_t all;struct SMonitorCommand_BITS bit;};

union UMonitorConfirm	{uint16_t all;struct SMonitorConfirm_BITS bit;};

union URecState	{uint16_t all;struct SRecState_BITS bit;};

union URecAuxState	{uint16_t all;struct SRecAuxState_BITS bit;};

union UBatState	{uint16_t all;struct SBatState_BITS bit;};

union UBalanceState	{uint16_t all;struct SBalanceState_BITS bit;};

union UChargerNState	{uint16_t all;struct SChargerState_BITS bit;};

union UInvRunState	{uint16_t all;struct SInvRunState_BITS bit;};

union UInvAuxState	{uint16_t all;struct SInvAuxState_BITS bit;};

union URecSystemFault	{uint16_t all;struct SRecSystemFault_BITS bit;};

union UInvSystemFault	{uint16_t all;struct SInvSystemFault_BITS bit;};

union ULogicState	{uint16_t all;struct SLogicState_BITS bit;};

union URMSCALLogic	{uint16_t all;struct SRMSCALLogic_BITS bit;};

union UInvState	{uint16_t all;struct SInvState_BITS bit;};

union UMainState	{uint16_t all;struct SMainState_BITS bit;};

union UBpState	{uint16_t all;struct SBpState_BITS bit;};

union ULBSState	{uint16_t all;struct SLBSState_BITS bit;};

union UOutState	{uint16_t all;struct SOutState_BITS bit;};

union UBreakState	{uint16_t all;struct SBreakState_BITS bit;};

union UCommandSignal	{uint16_t all;struct SCommandSignal_BITS bit;};

union USwitchMode	{uint16_t all;struct SSwitchMode_BITS bit;};

union UTemperatureSignal	{uint16_t all;struct STemperatureSignal_BITS bit;};

union URecOnOff	{uint16_t all;struct SRecOnOff_BITS bit;};

union UInvOff	{uint16_t all;struct SInvOff_BITS bit;};

union UInvOn	{uint16_t	all;struct SHalf half;	struct SInvOn_BITS bit;};

union UCan	{uint16_t all;struct SCan_BITS bit;};

union UOverLoadDelay	{uint32_t  all;struct SBit32 bit;};

union URmsCalcState	{uint16_t all;struct SRmsCalcState_BITS bit;};

	union	UGeneralWord				sTestData;

	union	UGeneralWord				sDialData;

	union	UWorkMode					sWorkMode;

	union	UMonitorConfirm				sMonitorConfirm;

	union	URecState					sRecState;

	union	URecAuxState				sRecAuxState;

	union	UBatState					sBatState;

	union	UBalanceState				sBalanceState;

	union	UChargerNState				sChargerState;

	union	UInvRunState				sInvRunState;

	union	UInvAuxState				sInvAuxState;

	union	URecSystemFault				sRecSystemFault;

	union	UInvSystemFault				sInvSystemFault;

	union	ULogicState					sLogicState;

	union	URMSCALLogic				sRMSCALLogic;

	union	UInvState					sInvState;

	union	UMainState					sMainState;

	union	UBpState					sBpState;

	union	ULBSState					sLBSState;

	union	UOutState					sOutState;

	union	UBreakState					sBreakState;

	union	UCommandSignal				sCommandSignal;

	union	USwitchMode					sSwitchMode;

	union	UTemperatureSignal			sTemperatureSignal;

	union	URecOnOff					sRecOnOff;

	union 	UInvOff						sInvOff;

	union 	UInvOn						sInvOn;

	union	UCan						sCan;

	union	UOverLoadDelay				sOverLoadDelay;

	struct	SVoltBPRange				sVoltBPRange;
	
       struct	SVoltBPRange				sVoltLineRange;
	   
	struct	SFreqRange					sFreqRange;

    union	UBatAgingState					sBatAgingState;
	
	struct SADC_RESULT_MIRROR_REGS   Adc1Mirror	;
	struct SADC_RESULT_MIRROR_REGS   Adc2Mirror	;
	uint16_t	ISRFullDrive;
	
	uint16_t	PFCOcStop;

	
	uint16_t	CurrExLoadRange;

	uint16_t	BuzzOnOffCnt;

	uint16_t	BuzzOnFlag;

	int16_t  	IntNum1ms;
	
	int16_t  	IntNum3ms;
	
	int16_t  	IntNum20ms;
	
	int16_t  	IntNum1minute;
	
	uint16_t	SoftVersion3;
	
	uint16_t	MRecoverTime;			//市电恢复延时计时

	uint16_t	SCRSoftTime;			//主路晶闸管软启动计时

	uint16_t	TransAngle;			//晶闸管导通角度

	uint16_t	RecSoftCount;

	uint16_t	RecCount;

	uint16_t	RecCurrentLimCnt;

	uint16_t	RecFanFaultCnt;

         uint16_t      PChgOverCnt;
         uint16_t      NChgOverCnt;
         uint16_t      PChgRuinCnt;
         uint16_t      NChgRuinCnt;


	int16_t	*point;

       uint16_t      WorkMode;                         //UPS工作模式
      
	uint16_t	UPSModel;				//机型信息
	
       uint16_t     DsplayModel;                     //面板显示的类型
	   
	uint16_t	RatingCapacity;		//额定功率

	uint16_t	SoftVersion1;			//软件版本

	uint16_t	SoftVersion2;

	uint16_t	PowerOnDelayCnt;		//上电延时记时器

	uint16_t 	SoftStartCounter;		//软启动计时器

	uint16_t	InvAutoOnCounter;		//无故障自开机计时器

	uint16_t 	InvReadyNum;			//逆变待机台数

	int16_t 	InvSupplyNum;			//逆变供电台数

	uint16_t	NoInvSupplyCnt;		//非逆变供电时间

	int16_t 	InvOnNum;				//逆变开机台数

	int16_t	BpSupplyNum;			//旁路供电台数

	int16_t	ParaSumNum;			//并机总台数

	int16_t	UPSOnNum;				//UPS上电台数

	int16_t	ParaRedundanceNum;	//并机冗余台数

	int16_t	BPInvSwitchNum;		//旁路逆变切换次数

	int16_t	HotBakTime;				//热备份时间

	int16_t	ParaChgNum;			//并联充电台数

	int16_t	ParaChgFloatNum;		//并联浮充台数

	int16_t	BpNormalNum;		//旁路正常台数

	int16_t	UpsSupplyNum;

	uint16_t 	ParallelOutPower;		//并机输出总容量	负载率的概念

	uint16_t	InvTimer2ms;			// 2ms时基计数器

	uint16_t	InvTimer3ms;			// 2ms时基计数器

	uint16_t	InvTimer20ms;			//20ms时基计数器

	uint16_t	InvTimer1min;			// 1min时基计数器

	uint16_t	IntSwitchTime;			//间断切换时间

	uint16_t	IntSwitchStartTime;	//间断时间计时器

	uint16_t	OverloadConfirmCnt;	//过载确认计数器

	uint16_t	VoltUpProtectPoint;	//电压保护范围上限
	
	uint16_t	VoltUpTracePoint;		//电压跟踪范围上限

	uint16_t	VoltDnTracePoint;		//电压跟踪范围下限

	uint16_t	VoltDnProtectPoint;	//电压保护范围下限

	uint16_t	VoltHalfHysteresis;	//电压回差的一半

	uint16_t	FreqUpProtectPoint;	//频率保护范围上限

	uint16_t	FreqUpTracePoint;		//频率跟踪范围上限

	uint16_t	FreqDnTracePoint;		//频率跟踪范围下限

	uint16_t	FreqDnProtectPoint;	//频率保护范围下限

	uint16_t	FreqHalfHysteresis;	//频率回差的一半

	uint16_t	MFreqUpProtPoint;	//主路频率范围上限
	uint16_t	MFreqDnProtPoint;	//主路频率范围下限

	int16_t	BPFreq_Old;			//旁路上个周期频率

	uint16_t	BusOverVoltCnt;		//母线过压计时器

	uint16_t	BusLowVoltCnt;			//母线电压过低计时器

	uint16_t	DCLowFaultCnt;			//直流母线低故障计时器

	uint16_t	DCDiffFaultCnt;		//直流母线压差大故障计时器

	uint16_t	InvFault500msCnt;		//逆变器故障确认500ms计数器

	uint16_t	OverLoad_Bound[4];	//过载判断用

	uint16_t	LoadPercent_Old;		//上一周期过载判断最大值
	
       uint16_t     OverLoadPoint;                 //输出过载基准点

	uint16_t     NonOverLoadPoint;                 //输出过载恢复点
	   
	uint16_t	LoadPower;				//逆变负载有功功率(过载判断用)

	uint16_t	StepRegRate;			//步长调节速率

	uint16_t	PhaseLockCnt;			//相位锁定确认计数器

	uint16_t	AmpLockCnt;			//幅值锁定确认计数器

	uint16_t	InvSupplyCnt;			//逆变供电时间

	uint16_t	BpSupplyCnt;			//旁路供电时间

	uint16_t	EnergyReleaseCnt;		//能量释放关机计数

	uint16_t	InvRlyStickCnt;			//逆变继电器粘死延时上报

	uint16_t	NoSingleInvCnt;			//非本机逆变供电计时

	uint16_t	BpNormalConfirmCnt;	//旁路从异常到正常确认计数器
	
	uint16_t	BpAbnormalConfirmCnt;	//旁路从正常到异常确认计数器

	uint16_t	BpInTraceConfirmCnt;	//旁路在跟踪范围内确认计数器


	uint16_t	LoadPercent;			//负载率

	uint16_t	CanCompetitionCnt;	//竞争主机计时器

	uint16_t	CompetitionWaitCnt;	//等待接收竞争主机信息计时器(CAN通信用)

	uint16_t	CanSendDataCnt;		//发送数据计时器

	uint16_t	CanReceiveCnt;			//接收数据计时器

	uint16_t	CanSendId;				//发送标识符(CAN通信用)

	uint16_t	CanSendCtl;			//发送控制符(CAN通信用)

	uint16_t	CanSendA;				//发送内容A(CAN通信用)

	uint16_t	CanSendB;				//发送内容B(CAN通信用)

	uint16_t	CanSendC;				//发送内容C(CAN通信用)

	uint16_t	CanSendD;				//发送内容D(CAN通信用)

	uint16_t	CanMasterNum;			//CAN通信主机NUM

	uint16_t	CanSelfStatus1;			//CAN的本机状态1
	
	uint16_t	CanSelfStatus2;			//CAN的本机状态2

	uint16_t	CanSelfStatus3;			//CAN的本机状态2
	
	uint16_t	CanSysStatus1;			//CAN的并机状态1

	uint16_t	CanSysStatus2;			//CAN的并机状态2
	
	uint16_t	CanSysStatus3;			//CAN的并机状态2
	
	uint16_t	CanSelfID;				//CAN的本机ID

	uint16_t	CanChgCnt;				//CAN通信查询的有充电确认计数器
	
	uint16_t	CanChgTypeCnt;			//CAN通信查询的浮充确认计数器

	uint16_t	NoCanINTTxCnt;			//未发送数据计数器，以1ms为单位，考虑1秒钟没有动作则复位
	uint16_t	NoCanINTRxCnt;

	uint16_t	SumOutCapacity;		//输出总视在功率

	uint16_t	SumActivePower;		//输出总有功功率

	uint16_t	InvSTSShortCnt;		//逆变晶闸管短路确认计数器

	uint16_t	BpSTSShortCnt1;		//旁路晶闸管短路确认计数器

	uint16_t	BpSTSShortCnt2;

	uint16_t	OutAmpConfirm;			//输出幅值正常计数器

	uint16_t	OutFreqConfirm;		//输出频率正常计数器

	uint16_t	CurrShareFaultCnt;	//均流故障确认计时器

	uint16_t	ParaOverLoadCnt;		//并机过载确认计数器

	uint16_t	ParaComFaultCnt;		//并机通信故障计时器

	uint16_t	PowerShortageCnt;		//启动容量不足确认计数器

	uint16_t	FreqRate;				//额定频率

	uint16_t	InvSetBusVolt;			//母线电压设置

	uint16_t	BusVoltLowPoint;			//母线电压设置

	uint16_t	BatModeBusVoltSet;			//母线电压设置

	uint16_t	InvSetBusVoltTemp;

	uint16_t	BusProtPoint;			//母线电压保护点

	uint16_t	AutoOnForbidCnt;		//自启动禁止计数器

	uint16_t	BpSideHoldCnt;			//置位强制旁路计时器计时器

	uint16_t	AmpLockVolt;			//幅值锁定判断用电压

	uint16_t	AmpLockMode;			//幅值锁定判断用模值

	uint16_t	BatColdBootFailCnt;	//电池冷启动失败计数器

	uint16_t	DCReadyCnt;			//直流分量判断计数器

	uint16_t	ChargerMaxCur;			//充电电流限幅,100倍定标

	uint16_t	BatSingleCapacity;	//单节电池容量

	uint16_t	BatPreEODTime;			//电池电压低预告警时间(单位:秒)

	uint16_t	BatParaNum;			//电池并联组数

	uint16_t	BatNum;					//电池节数

	uint16_t	BatSingleVolt;			//单节电池电压

	int16_t	BatEODVolt;			//电池放电终止电压

	uint16_t	BatAvgChgMaxVolt;		//均充电压上限

	uint16_t	BatFloatChrgNorm;		//浮充电压基准

	uint16_t	InvMasterNum;			//逆变主机机号
	
	uint16_t	ManualOffCnt;			//关机信号确?	
	
	uint16_t	ManualOff1Cnt;			//关机信号确认

	uint16_t	ManualOnCnt;			//开机信号确认

	uint16_t	ManualOnFlag;	//  手动开机标志位，置位后开始升母线
	
	uint16_t	LedTestFlag;         //    LED 灯测试结束标志
	
	uint16_t	LedTestCnt;  

	uint16_t	BatCheckDelayCnt;  

	uint16_t	NoBatCheckCnt;  

	uint16_t	BatCheckDelayNum;  

	uint16_t	BatCheckingFlag;  
	
	uint16_t	ShutdownFlag;	//  关机进行中
	
       uint16_t	ManualBatTestCnt;			//电池自检信号确认

	uint16_t	ParaRelayFaultCnt;	//并联继电器故障计数器

	uint16_t	CurrLmtCnt;			//整流过载计数器

	uint16_t	PowerFaultCnt;			//电源板故障计数器

	uint16_t	CalcChargerMaxCur;	//实际计算的最大充电电流,百倍定标

	uint16_t	BatTemp;				//电池温度

	uint16_t	ChgPCorrCnt;			//正充电器电压校准计时

	uint16_t	ChgCorrCnt;			//负充电器电压校准计时

	uint16_t	Chg5minCnt;

	uint16_t	ChgCnt;

	uint16_t	Chg5sCnt;				//充电确认计数器

	uint16_t	BatDectectCnt;				// 电池侦测

	uint16_t	    BattChged_Cnt;		//初次充电计时，一般如果是初次充电则均充开始，需要均充一定时间才认为是初次

	uint16_t	LBSFreq_Old;			//LBS上个周期频率

	uint16_t	SoftStartFaultCnt;	//软启动失败计数器

	int16_t	BatOverVolt;			//电池过压点

	int16_t	NoBatJudgePoint;			//电池无判断点

	uint16_t	BatOverVoltCnt;			//电池过压计数器

	uint16_t	BatOnLineCnt;			//电池有确认计时器

	uint16_t	BatOffLineCnt;

	uint16_t	SwitchStartTime;		//切换计时开始

	uint16_t	Switch5msTime;			//切换时5毫秒计时

	uint16_t	Switch8msTime;			//切换时8毫秒计时

	uint16_t	Switch10msTime;		//切换时10毫秒计时

	uint16_t	Switch15msTime;		//切换时15毫秒计时

	uint16_t	SwitchStage1Time;	//切换阶段一计时

	uint16_t	SwitchStage3Time;	//切换阶段三计时

	uint16_t	NoSupplyConfirm;		//断电确认计数

	uint16_t	MainToBattTime;		//主路切电池时间

	uint16_t	BattToMainTime;		//电池切主路时间

	uint16_t	PFCPwmOnDelay;		// PFC发波延时计数器

	uint16_t	RecReadyCnt;			//整流器准备好计时器

	uint16_t	BatToMainCurr;			//电池切回主路电流点

	uint16_t	ManualOffConfirm;		//手动关机确认

	uint16_t	LockBpDelay;			//锁定旁路延时

	uint16_t	ParLockBpDelay;			//并机系统锁定旁路延时
	

	uint16_t	CirShortCnt;			//短路确认

	int16_t	RecOverTempCnt;		//整流器过温计时器

	int16_t	InvOverTempCnt;		//逆变器过温计时器
	uint16_t	BatAvgChgCnt;			//电池均充计时器

	int16_t	IBatPDcharg;			//电池放电电流按额定算
	int16_t	IBatNDcharg;			//电池放电电流

	int16_t	IBatPDchg;			//电池放电电流按十倍定标算
	int16_t	IBatPDchgOld;
	int16_t	IBatNDchg;			//电池放电电流
	int16_t	IBatNDchgOld;
	
	uint16_t	ChargerNChkCnt;		//充电器自检计时器

	uint16_t	BatChgStage1Cnt;		//电池充电启动计时器1

	uint16_t	BatChgStage2Cnt;		//电池充电启动计时器2

	uint16_t	BatChgStartCnt;		//充电开始计时器

	uint16_t	BatNoCnt;				//电池无计时器

	uint16_t	BatColdStartCnt;		//电池冷启动延时

	uint32_t 	BatSelfCheckingCnt;	//电池自检计时

	uint16_t	BatCheckingTime;		//电池自检时间

	uint16_t	ChgTypePoint;		//电池均浮充电压判断点

	int16_t	DcFaultRecoverCnt;	//母线异常恢复计数器

	uint16_t	BatPreWarningPoint;	//电池放电预告警电压,	10倍定标

	uint16_t     ECOSwitchCnt;           //ECO  逆变模式计数器
	
	   
	uint32_t      UPSOffCntolCnt;        //UPS 关机计数器
	uint32_t      UPSOnCntolCnt;        //UPS开机计数器
//--------------------------------------------------------------------------
	uint16_t	BatDChgT;				//电池满额运行时的已放电时间

	uint16_t	BatPNodeU;				//正组电池端电压(有内阻)
	uint16_t	BatNNodeU;				//负组电池端电压(有内阻)
	uint16_t	BatNodeUmin;
	
	uint16_t	BatPRealU;				//正组电池实际电压(无内阻)
	uint16_t	BatNRealU;				//负组电池实际电压(无内阻)
	
	uint16_t	BatPEOD;				//正组电池实际电压(无内阻)	V 100倍定标
	uint16_t	BatNEOD;				//负组电池实际电压(无内阻)
	
	uint16_t  BatPDchargI100AH;			//正组电池折合到100AH的放电电流10倍定标
	uint16_t  BatNDchargI100AH;			//负组电池折合到100AH的放电电流

	uint32_t 	BatStandardC;			//电池标称容量A.min百倍定标

	uint32_t 	BatRealFullC;			//电池满额容量(放电电流为0时的实际容量)

	uint32_t 	BatPDchargC;			//正组电池放电电量
	uint32_t 	BatNDchargC;			//负组电池放电电量
	
	uint16_t	BatDchargCnt;			//电池放电积分计数
	uint16_t	BatChargCnt;			//电池充电积分计数

	uint16_t	BatEODCnt;				//正组电池EOD计数

	uint16_t	BatPreEODCnt;			//正组电池电压低预告警计数器

	uint32_t 	BatPDchargISum;			//正组电池放电电流累加值
	uint32_t 	BatNDchargISum;			//负组电池放电电流累加值
	
	uint32_t 	BatPChargISum;			//正组电池充电电流累加值
	uint32_t 	BatNChargISum;			//负组电池充电电流累加值
	
	uint16_t	BatPChargRate;			//正组电池充电效率
	uint16_t	BatNChargRate;			//负组电池充电效率
	
	uint16_t	BatPDchargIAvr;			//正组电池放电平均电流
	uint16_t	BatNDchargIAvr;			//负组电池放电平均电流
	
	uint16_t	BatPChargIAvr;			//正组电池充电平均电流
	uint16_t	BatNChargIAvr;			//负组电池充电平均电流
	
	uint32_t 	BatPDchgDropCorr;		//正组电池放电降额系数
	uint32_t 	BatNDchgDropCorr;		//负组电池充电降额系数
	
	uint32_t 	BatPPercentC;			//正组电池容量率
	uint32_t 	BatNPercentC;			//负组电池容量率
	uint32_t 	BatPercentC;			//电池容量率
	uint16_t	BatRemainT;				//电池放电剩余时间	
	uint16_t	BatRemainT94;
	uint16_t	BatRemainTErr;
	uint16_t	BatRemainT94Real;

	uint32_t 	BatPPrecentC1LastTime;	//正组电池上次下电时容量率
	uint32_t 	BatNPrecentC1LastTime;	//负组电池上次下电时容量率	
	
	uint16_t	BatRes;					//电池内阻
	uint32_t 	BatPCi;					//电流i情况下正组电池降额容量
	uint32_t 	BatNCi;					//电流i情况下负组电池降额容量
	uint32_t 	BatPCiOld;
	uint32_t 	BatNCiOld;

	uint32_t 	BatPCr;					//正组电池剩余容量
	uint32_t 	BatNCr;					//负组电池剩余容量

	uint32_t   BatPDchargInt;			//整组电池已放电积分
	uint32_t 	BatNDchargInt;			//负组电池已放电积分

	uint32_t   BatPDchargIntOld;			//整组电池上次下电已放电积分
	uint32_t 	BatNDchargIntOld;			//负组电池上次下电已放电积分

	uint32_t 	BatPDchargIntCurr;
	uint32_t 	BatNDchargIntCurr;

	uint32_t  	BatPChargC;				//正组电池充电电量
	uint32_t 	BatNChargC;				//负组电池充电电量

        uint16_t  BatPrecentInitialCnt =0;
	  uint16_t  OutPowerCnt=0;
	  uint16_t  BatDChgPWTemp=0;
	  uint16_t  BatDChgPWAvr=0;
	  uint16_t  BatTimeDchgPWAvg=0;
	  uint16_t  OutPowerCalcCnt=0;
	  uint16_t  BatDchgPWSum=0;
	  uint16_t  BatDChgAllT100=0;
	  uint16_t  BatDChgAllT=0;
	  uint16_t  BatDChgAllTOld=0;
	  uint16_t  BatAgingStarTime=0;
	  uint32_t   EquDchgTime=0;
	  uint32_t   BatDchargPWSum=0;
	  uint32_t   ActualDchgTime=0;
//--------------------------------------------------------------------------

	uint16_t	RecOverCurrLoad;		//主路过流时的负载

	int16_t	IMainsExLoad;			//主路除去输出负载外剩余电流能力，按100倍定标
	int16_t	IChgExLoad;			//主路除去输出负载外剩余充电电流能力，按100倍定标


	uint16_t	PFCPhaseLockCnt;		//PFC相位锁定计数器

	uint16_t	ParaTestCnt;			//para test

	uint16_t	IMainMax;				//主路输入允许的最大电流，百倍定标

	uint16_t	HWChargerMaxCurr;		//硬件允许的最大充电电流，百倍定标
	
       uint16_t     MainsOver265VCnt;           //主路电压高于265V计数器

       uint16_t     MainsOver255VCnt;           //主路电压高于255V计数器
       
	uint16_t     MainsOver245VCnt;           //主路电压高于245V计数器

	uint16_t     MainsOver235VCnt;           //主路电压高于235V计数器
	
	uint16_t     MainsUnder235VCnt;           //主路电压低于235V计数 
       uint16_t     *DacPoint;
	uint16_t     DacOffset;
	uint16_t     DacShiftR;
	uint16_t     DacShiftL;
	uint16_t     *DacPoint1;
	uint16_t     DacOffset1;
	uint16_t     DacShiftR1;
	uint16_t     DacShiftL1;
	uint16_t	TestValue;
	uint16_t	TestValue1;

//---------------------------------以下为中断控制变量------------------------------


	//ADC_CALIBRATION_DRIVER_VARS adc;		//ADC转换后经过校准的结果

	
struct SACVoltLockState_BITS
{
	uint16_t	bMainsACross:1;
			/*  BIT0
			A相电压过零
			置位有效
			*/

	uint16_t	bMainsBCross:1;
			/*  BIT1
			B相电压过零
			置位有?



			*/

	uint16_t	bMainsCCross:1;
			/*  BIT2
			C相电压过零
			置位有效
			*/

	uint16_t	bMainsRmsCycle:1;
			/*  BIT3
			主路周期标志，用于有效值计算的周期标志
			置位有效
			*/

	uint16_t	bMainsVCycleBak:1;
			/*  BIT4
			用于电压有效值计算的周期标志备份，用于主程序运算参考
			置位有效
			*/

	uint16_t	bMainsICycleBak:1;
			/*  BIT5
			用于电流有效值计算的周期标志备份，用于主程序运算参考
			置位有效
			*/

	uint16_t	bInvCross:1;
			/*  BIT6
			逆变过零标志
			置位有效
			*/
			
	uint16_t	bOutCross:1;
			/*  BIT7
			输出过零标志
			置位有效
			*/
			
	uint16_t	bInvRmsCycle:1;
			/*  BIT8
			逆变周期标志，用于有效值计算的周期标志
			置位有效
			*/

	uint16_t	bOutRmsCycle:1;
			/*  BIT9
			输出周期标志，用于有效值计算的周期标志
			置位有效
			*/

	uint16_t	bInvCycleBak:1;
			/*  BIT10
			用于电压有效值计算的周期标志备份，用于主程序运算参考
			置位有效
			*/

	uint16_t	bOutCycleBak:1;
			/*  BIT11
			用于电压有效值计算的周期标志备份，用于主程序运算参考
			置位有效
			*/

	uint16_t	bBatteryDischgCycle:1;
			/*  BIT12
			用于电池供电时的放电电流计算
			置位有效
			*/
			
	uint16_t	bCarrySynCap:1;
			/*  BIT13
			表示目前已经捕获到载波同步信号
			置位有效
			*/
			
	uint16_t	bJumpPreJudge:1;
			/*  BIT14
			主路频率跳变预判断
			置位有效
			*/
			
	uint16_t bBIT15:1;
			/*	BIT15
			保留
			*/
};

struct SIntChargeState_BITS
{
	uint16_t	bBIT0:1;
			/*  BIT0
			保留
			*/

	uint16_t	bNVoltHigh1:1;
			/*  BIT1
			负充电电压高,比基准高1V
			置位有效
			*/

	uint16_t	bNVoltHigh2:1;
			/*  BIT2
			负充电电压高,比基准高5V
			置位有效
			*/

	uint16_t	bBIT3_4:2;
			/*  BIT3~4
			保留
			*/
			
	uint16_t	bPVoltHigh1:1;
			/*  BIT5
			正充电电压高,比基准高1V
			置位有效
			*/

	uint16_t	bPVoltHigh2:1;
			/*  BIT6
			正充电电压高,比基准高5V
			置位有效
			*/

	uint16_t	bBIT7_11:5;
			/*  BIT7~11
			保留
			*/

	uint16_t	bPOverCurr:1;
			/*  BIT12
			正充电过流
			置位有效
			*/

	uint16_t	bPOverVolt:1;
			/*  BIT13
			正充电过压
			置位有效
			*/

	uint16_t	bNOverCurr:1;
			/*  BIT14
			正充电过流
			置位有效
			*/

	uint16_t	bNOverVolt:1;
			/*  BIT15
			正充电过压
			置位有效
			*/
};


struct SIntFaultState_BITS
{
	uint16_t	bBpLostRapid:1;
			/*  BIT0
			旁路掉电标志
			置位有效
			*/

	uint16_t	bBpSTSOpenRapid:1;
			/*  BIT1
			旁路晶闸管断路快速判断
			置位有效
			*/

	uint16_t	bInvSTSOpenRapid:1;
			/*  BIT2
			逆变晶闸管断路快速判断
			置位有效
			*/

	uint16_t	bMainsLostRapid:1;
			/*  BIT3
			主路掉电标志
			置位有效
			*/

	uint16_t	bBIT4_15:12;
			/*  BIT4~15
			保留
			*/

};


union	UACVoltLockState
{
	uint16_t 	all;
	struct  SACVoltLockState_BITS bit;
};

union	UIntChargeState
{
	uint16_t 	all;
	struct  SIntChargeState_BITS bit;
};

union	UIntFaultState
{
	uint16_t 	all;
	struct  SIntFaultState_BITS bit;
};
	union	UACVoltLockState	sACVoltLockState;

	union	UIntChargeState		sIntChargeState;
	
	union	UIntFaultState		sIntFaultState;
	
	int16_t	LoopCount;			//中断周期计数，三个中断一个循环

	//升母线相关变量
	int16_t  	PFCPWMApCmpValue;
	int16_t  	PFCPWMAnCmpValue;
	int16_t  	PFCPWMChangeLmt;

	int16_t  	BatPWMCmpValue;

	int16_t	VBatFeed;

	int16_t   BatPBusPID_Ki;
	int16_t   BatNBusPID_Ki;
	int16_t   BatPBusPID_Kp;
	int16_t   BatNBusPID_Kp;

	int16_t	VoltBusPID_Kp;
	int16_t	VoltBusPID_Ki;
	
	int16_t   IBatPID_Ki;
	int16_t   IBatPID_Kp;
	
	int16_t  	PFCPWMCmpLimit;
	int16_t  	BatPWMCmpLimit;
	int16_t  	BatPWMCmpValueUpLimt;
	int16_t  	BatPWMCmpValueDnLimt;

	int16_t	EnablePushPullPwmCnt;
	int16_t	Tim4IntEnableFlag;
	int16_t	DCDCPWMSTATE;


	// 逆变相关变量
	int16_t   InvPWMCmpValue;
	int16_t	InvPWMUpLmt;
	int16_t	InvPWMDnLmt;

	


	uint16_t	InvAutoOnCounter;
	uint16_t	InvAutoOn;
	uint16_t     InvOnInvalidCnt;
	uint16_t	InvSoftStartCnt;

	uint16_t	ClockTestCnt;

	uint16_t	StopCnt;


	//	采样信号变量

	//----------母线电压---------------
	int16_t	VoltBUSPSample;		//正母线电压采样值
	int16_t	VoltBUSNSample;		//负母线电压采样值
	int16_t	VoltBusPRated;		
	int16_t	VoltBusNRated;		

	union UDWords	VoltBUSPF;			//正母线电压小滤波值
	union UDWords	VoltBUSNF;			//负母线电压小滤波值
	
	union UDWords	VoltBUSPFH;			//正母线电压大滤波值
	union UDWords	VoltBUSNFH;			//负母线电压大滤波值


	

//----------输入电流---------------
	int16_t  IaInPSample;		//A相输入电流正半周采样值
	int16_t  IaInNSample;		//A相输入电流负半周采样值
	
	int16_t  IaInPRated;		//A相输入电流正半周定标值
	int16_t  IaInNRated;		//A相输入电流负半周定标值

	union UDWords	IaInPZeroFilter;		//A相输入电流定标值	
	union UDWords	IaInNZeroFilter;		//A相输入电流定标值	
	
	int16_t   IaInPZero;			//正A相电流采样校偏值
	int16_t   IaInNZero;			//负A相电流采样校偏值

	int16_t	MainsCycleCnt;		//主路周期计数器，按18K计
	int16_t	MainsCycleNum;		//主路周期计数值，按18K计
	int16_t	MainsCntRef;		//频率折算，按18K计

	int32_t  IapInSum;			//输入A相电流平方和累加
	int32_t  IanInSum;			//输入A相电流平方和累加

	union UDWords	  IapInSumF;			//输入A相电流平方和累加
	union UDWords	  IanInSumF;			//输入A相电流平方和累加

	int16_t	IInPSumAvg;		//正边三相平均电流累加值
	int16_t	IInNSumAvg;		//负边三相平均电流累加值

	uint32_t   IaInSumF;			//一周期内输入A相电流平方和累加值
	uint16_t  IaInRms;			//A相输入电流有效值
	
	union UDWords	  IaInRmsF;			//A相输入电流有效值(小滤波)
	union UDWords	  IaInRmsFH;			//A相输入电流有效值(大滤波)
	
//----------输入电压----------------
	int16_t	VinASample1;		//输入A相电压下溢中断时采样值
	int16_t	VinASample2;		//输入A相电压周期中断时采样值
//	int16_t	VinASampleDelta;	//输入A相电压周期采样差值
	int16_t   	VinARated;			//A相输入电压定标值	十倍定标
	int16_t   	VinARatedAC;		//A相输入电压定标值交流部分	十倍定标
	int16_t	VinMode;			//输入电压模值

//	int16_t   VinARatedStep;			//A相输入电压单周期改变量	十倍定标
//	int16_t   VinARatedFore;		//A相输入电压下周期预测值 十倍定标
	union UDWords	  VinARatedACF;		//A相输入电压瞬时值交流部分滤波值
	int16_t   VinARatedAvg;		//A相输入电压定标值直流部分	十倍定标
	
	int32_t  VinARatedSum;			//输入电压A相瞬时值的和
	int32_t  VinARatedSumF;
	
	int16_t	VinA6KOld;		//A相输入电压上一次采样值，用于求有效值(6k频率)
	int16_t	VinA18KOld;		//A相输入电压上一次采样值，用于锁相(18k频率)
	
	uint32_t   VinASum;			//输入A相电压平方和累加 Q9^2
	
	uint32_t   VinASumF;			//一周期内输入A相电压平方和累加值
	
	uint16_t  VinARms;			//输入A相电压有效值

	int16_t	BpCycleCnt;		//旁路周期计数器，按18K计
	
	uint16_t	VBpRmsShow;				//旁路电压按4096定标
	uint16_t	VBpRms;			//旁路电压按4096定标
	uint16_t	VBpRmsF;			//旁路电压按4096定标	
	uint16_t	VBpRmsOld;			//旁路电压按4096定标
	uint16_t	BpModeMinStd;
	
	union UDWords	  VinARmsF;			//输入A相电压有效值(小滤波)
	union UDWords	  VinARmsFH;			//输入A相电压有效值(大滤波)
	//union UDWords	  VinASampleDeltaF;	   	//采样差值滤波
//----------输入电压相位----------------
	int32_t 	VectorAlpha;		//输入电压的alpha矢量
	int32_t 	VectorBelta;		//输入电压的belta矢量

	uint16_t  VectorModule;		//矢量模值

	int16_t   PFCSinRefA;
	int16_t   PFCCosRefA;
	
//----------缓启动变量----------
	int16_t	APAngleCnt;
	int16_t	ANAngleCnt;
	int16_t	STSSoftAngle;
	uint16_t  SoftStartCnt;
	uint16_t 	PowerOnDelayCnt;


	
//----------输入频率----------------
	int16_t   VinFreq;			//输入频率
	union UDWords	  VinFreqFH;			//输入频率滤波值

//----------逆变频率----------------
	int16_t   VinvFreq;			//输入频率
	union UDWords	  VinvFreqFH;			//输入频率滤波值
	
//----------输出频率----------------
	int16_t   VOutFreq;			//输出频率
	union UDWords	  VOutFreqFH;			//输出频率滤波值

	
//----------电池电压----------------
	int16_t  VbatPSample;		//正组电池电压采样值	
	int16_t  VbatPRated;			//正电池电压定标值

	union UDWords	  VbatPF;				//正组电池电压(小滤波)
	union UDWords	  VbatPFH;			//正组电池电压(大滤波)
	
//----------充电侦测电压----------------
	int16_t  VchgDectPSample;		//充电侦测电压
	int16_t  VchgDectPRated;		
	

	union UDWords	  VchgPF;				//正组电池充电电压(小滤波)
	union UDWords	  VchgPFH;				//正组电池充电电压(大滤波)

//----------充电电流----------------
	int16_t  IchgPSample;		//正组电池充电电流采样值
	int16_t  IchgScale;			//充电电流校正定标系数 Q12，按输入输出电流定标
	int16_t  IchgPRated;
	int16_t  IBatRated;	// 电池放电电流
	int16_t  IBatLimt;		// 最大放电电流
	int16_t  IchgAcRms;           //充电电流交流折算值10倍定标
	uint16_t ChgActivePower;   //充电器有功功率,10倍定标
	uint16_t ChgActivRate;       //充电器功率所占机器总功率比例
	union UDWords	  IchgPF;				//正组电池充电电流(小滤波)--电感电流上升沿中间值充电电流
	union UDWords	  IchgNF;				//负组电池充电电流(小滤波)--电感电流上升沿中间值充电电流
	union UDWords	  IchgPFH;			//正组电池充电电流(大滤波)--电池侧充电电流
	union UDWords	  IchgNFH;			//负组电池充电电流(大滤波)--电池侧充电电流



//----------输出电压----------------
	int16_t   VOutSample;			//输出电压采样值
	int16_t   VOutRated;
	int16_t   VOutRatedOld;
	uint32_t   VOutSum;			//输出电压平方和累加
	uint32_t   VOutSumF;			//一周期内输出电压平方和累加值
	uint16_t  VOutRms;			//输出电压有效值
	union UDWords	  VOutRmsF;			//输出电压有效值(小滤波)
	union UDWords	  VOutRmsFH;			//输出电压有效值(大滤波)

	uint16_t	OutCycleCnt;		//输出周期计数器，按6K计
	uint16_t	OutCycleNum;		//输出周期计数值，按6K计

//----------输出功率----------------
	union UDWords	    PowerSum;			//输出功率累加
	union UDWords	    PowerSumF;
	int16_t	OutActivePower;		//输出有功功率,按4.12定标,按容量定标
	uint16_t	OutActivePowerRate;	//输出有功功率,按4.12定标,按满载输出功率定标(注意如果功因为80则功率为容量的80%)
	uint16_t	OutActivePowerShow;		//输出有功功率显示,单位W
	uint16_t	OutCapacity;		//输出视在功率,按4.12定标,按容量定标
	uint16_t	OutCapacityShow;		//输出视在功率显示,单位VA
	uint16_t	KCapacity;			//容量折算率，对于硬件没有改变而通过软件来改的机型，需要通过这个折算在逻辑上以机型一致

	uint16_t	HarmonicLimt;
//----------逆变电压----------------
	int16_t   VInvSample;			//逆变电压采样值
	int16_t   VInvRated;
	int16_t   VInvRatedStep;
	uint32_t   VInvSum;			//逆变电压平方和累加
	uint32_t   VInvSumF;			//一周期内逆变电压平方和累加值
	uint16_t  VInvRms;			//逆变电压有效值
	int16_t  VInvACRated,BasicWave_Dphase, BasicWave_Dphase_enable,BasicWaveCosSum;
	int32_t  VInvRatedSum;			//逆变电压瞬时值的和
	int32_t  VInvRatedSumF;

	union UDWords	  VInvRmsF;			//逆变电压有效值(小滤波)
	union UDWords	  VInvRmsFH;			//逆变电压有效值(大滤波)

	int16_t	InvCycleCnt;		//逆变周期计数器，按6K计
	uint16_t	InvCycleNum;		//逆变周期计数值，按6K计
	
//----------逆变电压直流分量----------------
	int16_t   VInvDCSample;		//逆变电压直流分量采样值
	union UDWords	  VInvDCSum;			//逆变电压直流分量累加
	union UDWords	  VInvDCSumF;			//一周期内逆变电压直流分量累加值
	union UDWords	  VInvDCIngt;		//逆变电压直流分量积分调节值
	int16_t	VInvDCAvg;			//直流分量平均值


//----------电感电流----------------	
	int16_t   ILSample;			//电感电流采样值
	int16_t   ILRated;		//
	int16_t   ICRated;		//	输出电容电流计算值
	union UDWords	  ILBiasFliter;	//电感电流采样零滤波值
	int16_t   ILBias;				//电感电流校零值
	uint32_t   ILSum;
	uint32_t   ILSumF;				//整周期内电感电流平方和累加
	uint16_t  ILRms;			//电感电流有效值
	union UDWords	  ILRmsF;				//电感电流有效值(小滤波)
	union UDWords	  ILRmsFH;			//电感电流有效值(大滤波)
		

//----------逆变电流----------------	
	int16_t   IInvRated;

	uint16_t  IInvRms;			//逆变电流有效值
	union UDWords	  IInvRmsF;			//逆变电流有效值(小滤波)
	union UDWords	  IInvRmsFH;			//逆变电流有效值(大滤波)
		
//----------输出电流----------------	
	int16_t   IOutSample;			//输出电流采样值
	int16_t   IOutRated;
	union UDWords	  IOutBiasFliter;	//电感电流采样零滤波值
	int16_t   IOutBias;				//电感电流校零值
	uint16_t	IOutPeak;
	uint16_t	IOutPeakRate;			//峰值比按10倍定标
	union UDWords	  IOutPeakRateF;
	
	uint32_t   IOutSum;				
	uint32_t   IOutSumF;			//整周期内输出电流平方和累加
	uint16_t  IOutRms;			//输出电流有效值
	uint16_t  IcRmsSquare;
	union UDWords	  IOutRmsF;			//输出电流有效值(小滤波)
	union UDWords	  IOutRmsFH;			//输出电流有效值(大滤波)

	int32_t	IOutRatedSum;
	int32_t	IOutRatedSumF;			//输出电流瞬时值的和
	int16_t	IOutRatedAvg;
	int16_t	IOutACRated;
		
//----------环流-------------------	
	int16_t   ICirSample;			//环流采样值
	int16_t   ICirRated;
	union UDWords	  ICirBiasFliter;	//电感电流采样零滤波值
	int16_t   ICirBias;				//电感电流校零值
	uint32_t   ICirSum;				
	uint32_t   ICirSumF;			//整周期内环流平方和累加
	uint16_t  ICirRms;			//环流电流有效值
	union UDWords	  ICirRmsF;			//环流有效值(小滤波)
	union UDWords	  ICirRmsFH;			//环流有效值(大滤波)

	union UDWords	  ICirActSum;		//有功环流积分值(工频周期不清零)
	union UDWords	  ICirInActSum;		//无功环流积分值(工频周期不清零,主机或未供电除外)
	int16_t  ICirInActSumFH;		//每个工频期结束时读取的ICirInActSum值
	int16_t  ICirInActFHOld;		//记录上一个周期积分值(ICirInActSum)





//----------温度-------------------	
	uint16_t  TempInSideSample;	//机内温度采样值
	uint16_t  TempPFC1Sample;		//PFC模块1温度采样值
	uint16_t  TempINV1Sample;		//INV模块1温度采样值

	uint16_t	TempInsideFH;     	//机内温度
	uint16_t	TempPFCFH;			//PFC温度
	uint16_t	TempINVFH;			//逆变温度
		
	uint16_t  AdcInit;
	uint16_t  AdcInitCnt;

	uint16_t	EPOConfirmCnt;
	uint16_t	ParaUnConnectCnt;

	uint16_t  VoltBusCoffeTest;

	uint16_t	VoltBusPOverCnt;
	uint16_t	VoltBusNOverCnt;

	uint16_t	BridgeShortCnt;

	int16_t	InterruptCount;
	int16_t	SecondCount;
	uint16_t	HourCount;
	
	uint16_t  LedCnt;
	uint16_t	InputTempPowerRange;		//此变量用于风扇调速
	uint16_t  InputLoadPowerRange;
	uint16_t	TempValueCnt;
	uint16_t	TempUpCmpValue;
	uint16_t	TempValue;
	uint16_t	TempFlag;
	uint16_t	TempDnCmpValue;
	uint16_t	TempDnFlag,uMaxRange;

//逻辑及故障判断
	int16_t	BpLossIntg;
	uint16_t	BpLossStd;		//旁路掉电比较值
	int16_t	MainsLossIntg;
	int16_t	BpSTSOpenIngt;
	int16_t	InvSTSOpenIngt;

	int16_t	BpSTSOpenCnt;

	int16_t	InvDCOverCnt;
	
//	PID调节变量

	PI_TYPE	VoltPBusPID;	
	PI_TYPE	VoltNBusPID;

	PI_TYPE	BatPBusPID;	
	PI_TYPE	BatNBusPID;

	int16_t	VBusNormalCnt;
	int16_t	LoadImpactCnt;		//负载动太响应计时器
	int16_t	NoImpactCnt;		//负载动太响应恢复计时器

	PFC_PD_TYPE	ImianPID;

	PFC_PD_TYPE	IBatPID;

	PID_TYPE	VInvPid;
	PI_TYPE		IInvPid;

	PI_TYPE		IPBattChgPID;
	PI_TYPE		INBattChgPID;
	
	I_TYPE		VPBattChgPID;
	I_TYPE		VNBattChgPID;

	int16_t	VBusAFeed;
	
//逆变相位步进量
	int16_t  InvStepPhaseStd;		//逆变本振标准步进相位值
	int16_t  InvStepPhaseExct;	//逆变本振实际执行的步进相位值(包括基本步长加上调频及调相值的最终结果)
	int16_t  InvDeltaPhaseStep;		//逆变调相步进调节值，无累积效应,用于锁相的相位调节
	union UDWords	InvStepPhaseBase;		//逆变基本步长量,对应逆变的频率(调频需改变此值)
	union UDWords	InvPhasePosition;		//逆变相位,高位360度对应4096
	int16_t  BpInvDphase;

	int16_t  VInvSinRef;
	int16_t  VInvCosRef;
	int16_t  VInvModeRef;
	int16_t  VModeInvStd;

	
	int16_t  VInvRatedAvg;
	int16_t  VInvErrIntg;
	int16_t  VInvFeed;
	int16_t  VInvExtOut;
	int16_t  VInvCirBias;
	

//逆变谐波变量定义
	HARMO_TYPE	BasicWave;
	HARMO_TYPE	Harmonic2;
	HARMO_TYPE	Harmonic3;
	HARMO_TYPE	Harmonic5;
	HARMO_TYPE	Harmonic7;
//	HARMO_TYPE	Harmonic9;


//环流控制变量
	uint16_t	SoftDDStartFaultCnt;
	uint16_t	BatColdStartCnt;

	
	uint32_t 	ECAP1_cap1;
	uint32_t 	ECAP1_cap2;
	uint32_t 	ECAP1_cap3;
	uint32_t 	ECAP1_cap4;
	int16_t	ECAP1_cnt;
	int16_t	EPWM1_cnt;
	int16_t	ECAP1_diff;
	int16_t	Carry_Step;
	int16_t	Carry_half;
	int16_t	ECAP1_IntCnt;
	int16_t	ECAP1_IntNum;


	int16_t	VMasterFreq;
	union UDWords	  VMasterFreqFH;			//输入频率滤波值
	int16_t	VMaterStandartStep;
	union UDWords	  MasterInvDphase;

	uint32_t 	ECAP2_cap1;
	uint32_t 	ECAP2_cap2;

	union UDWords	VOutStandartStep;
	union UDWords	VOutPLLIntgCos;
	
//电池
	int16_t	VChgSet;
	int16_t	IChgSet;
	int16_t	IChgSetBak;
	int16_t	CurrPRange;
	int16_t	ChgDebug;
	int16_t	ChgPDuty;
	int16_t	ChgDutyRef;
       int16_t       ChgPWMCmpLimit;
	int16_t	VChgLmtValue;		//设置充电电压限幅值，比均充电压上限高20V，据设置电池数定值

	int16_t	IChgIntgMAX_P;		//历史最大积分值记录
	int16_t	VChgPLmtValue;		//充电电压最低值记录，根据之前充电情况不断调整的充电积分限幅值
	int16_t	IChgPLmtUpOut;		//电流积分限幅值，根据历史不断调整

	int16_t	IChgIntgMAX_N;		//历史最大积分值记录
	int16_t	VChgNLmtValue;		//充电电压最低值记录，根据之前充电情况不断调整的充电积分限幅值
	int16_t	IChgNLmtUpOut;		//电流积分限幅值，根据历史不断调整
	
	uint16_t	PowerWalkInTime;		//Power walk in 实际延时
	uint16_t     PowerWalkInSet;		//Power walk in 设置时间
	uint16_t	HotBakSwitchTime;		//热备份主、从机交替时间，单位为月
//	uint16_t	AverageChgHoldTime;		//均充持续时间
	uint16_t	FloatChgVoltComp;			//浮充电压补偿系数
	
	int16_t	InputActivePowerA;		//输入A相有功功率
	int16_t	InputCapacityA;		//输入A相视在功率
	uint16_t	InputPowerfactA;
	union UDWords	InputActiveSumA;	//输入A相功率累加
	union UDWords	InputActiveSumAF;

	
	int16_t	IMainsLoad;
	uint16_t	TempBat1FH;
	uint16_t	TempBat2FH;
	uint16_t	TempBat3FH;
	uint16_t	TempBat4FH;

	int16_t	CheckTabPtr;
	int16_t	CheckTabResult;
	int16_t	RevCheckTabPtr;
	int16_t	RevCheckTabResult;

	uint16_t	TestPWMCnt;
	uint16_t	TestSCRCnt;	
//debug
	uint32_t   sincostest;
	int16_t	FreqMainsCnt;
	int16_t	FreqMainsNum;
	uint16_t	FreqJumpCnt;
//如果频率跳变，则对跳变的过零处计正电压值如果跳变后一直为正则判断无误
	int16_t	FreqJumpPCnt;
	int16_t	MainsNumDiff;
	union UDWords	VmainPhaseAPosition;
	union UDWords	VmainPLLIntgSin;
	union UDWords	VmainPLLIntgCos;
	int16_t	VmainStandartStep;
	int16_t	VmainExcuteStep;
	int16_t	VmainDeltaStep;
	
	uint16_t	SciDebugCycle;
	uint16_t	SciDataCnt;
	uint16_t	SciNameCharCnt;
	uint16_t	SciDataCharCnt;


struct SSciDebugState_BITS
{
	uint16_t	bXsing:1;
			/*  BIT0
			正在发送中
			置位有效
			*/

	uint16_t	bNameOrDataXs:1;
			/*  BIT1
			发送名字还是发送数据
			置位发数据
			*/

	uint16_t	bBufferFilled:1;
			/*  BIT2
			缓冲区已经赋值
			置位有效
			*/

	uint16_t	bASCIIXsed:1;
			/*  BIT3
			已经转换成ASCII
			置位有效
			*/

	uint16_t bBIT4_15:12;
			/*	BIT4~15
			保留
			*/
};

struct SSciDebugState_BITS	sSciDebugState;

#endif

	uint16_t	ParaId;
       uint16_t  FrqDetectCnt;
       uint16_t     FrqDetect;                  //系统开机频率侦测结果
	int16_t	MasterInvDCAvg;	//主机直流分量平均值
	uint16_t 	MaintenceBreakCnt;	//维修空开信号防干扰计数器
	uint16_t	InvSwitchOffCnt;	//逆变延时关机保护计时器
	uint16_t	ShutdowndelayCnt;	//UPS延时正电计时器

	uint16_t	InputCurrRange;	
	uint16_t	BpSideHoldBCnt;		//系统强制旁路线计数器
	uint16_t	InvStatusBCnt;		//系统逆变侧计数器

	uint16_t	Ikp_Std,ImianPID_KpP,ImianPID_KpN;		//输入电流比例系数标准值
	uint16_t	Ikp_Weak;		//输入电流比例系数过载值
	uint16_t	Ikp_Batt;		//输入电流比例系数电池供电值

	uint16_t	OffRecord1;
	uint16_t	OffRecord2;

	uint16_t	Vkp_Debug;
	uint16_t	Vki_Debug;
	
	uint16_t	Para_Debug;
	uint16_t	Para_Debug1;
	uint16_t	Para_Debug2;
	uint16_t	Para_Debug3;
	uint16_t	Para_Debug4;
	uint16_t  DebugStart;
       uint16_t  para_Debug[4][4];

	   
//----------自老化控制变量----------------

	union UDWords ScopeTemp;
//#pragma DATA_SECTION(uwFlashUpdateFlag,"RamApp");   // 在线更新功能
      uint16_t uwFlashUpdateFlag = 0;

