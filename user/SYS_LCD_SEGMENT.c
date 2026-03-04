//--------------------------------------------------------------------------
// Name: 1621 clock delay, after delay , WR clock to be about 25KHz
//--------------------------------------------------------------------------
__asm void wait()
{
    nop
    BX lr
}
void s1621_CLK_DELAY(void)
{
	uint16_t i;
	for(i=0;i<6;i++)
	   wait();
}   
//--------------------------------------------------------------------------
// Name: Write_1621_RAM
//--------------------------------------------------------------------------
void s1621_Success_Write(void)
{
	uint8_t i,tmp;
	
	// CMD - 0000_0101  write command ID
	
  	tmp = cDataWriteID;		

  	for (i = 3; i > 0; --i)
  	{
  		if(tmp & 0x04)
  		{
  			M_1621_DATA_HIGH;
  		}
  		else
  		{
  			M_1621_DATA_LOW;
  		}
    	 
		tmp <<= 1;

		M_1621_WR_LOW; 
		s1621_CLK_DELAY();
		M_1621_WR_HIGH;
		s1621_CLK_DELAY();	// DATA to LCD :   rising edge
	}

  	for (i=6; i>0; --i)
  	{
	    	M_1621_DATA_LOW;  // A5A4A3A2A1A0

	    	M_1621_WR_LOW;
	    	s1621_CLK_DELAY();
		M_1621_WR_HIGH;
		s1621_CLK_DELAY();
  	}	
		
}
void sWrite_1621_RAM(uint16_t bpDataBuf) 
{
	uint16_t i;
	uint16_t tmp;


  	// data - 2 byte
    	    tmp = bpDataBuf;
	    for (i=16; i>0; --i)
	    {
		       if( tmp & 0x8000)
	  		{
	  		    M_1621_DATA_HIGH;
		       }
			else
			{
	  		    M_1621_DATA_LOW;
		       }  	
		    	tmp <<= 1;
	    
			M_1621_WR_LOW; 
			s1621_CLK_DELAY();
			M_1621_WR_HIGH; 
			s1621_CLK_DELAY();
    	    }
}
//--------------------------------------------------------------------------
// Name: Write_1621_COMMAND
//--------------------------------------------------------------------------
void sWrite_1621_COMMAND(uint16_t bCSNum,uint16_t bCommand)
{
	uint8_t i;
	uint8_t cmd;
	
	if(bCSNum == 0)  // 当出现命令模式时或转换模式，都需在CS上给出高电平脉冲
	{
		M_1621_1_CS_HIGH;
		s1621_CLK_DELAY();
		M_1621_1_CS_LOW;
	}
	else
	{
		M_1621_2_CS_HIGH;
		s1621_CLK_DELAY();
		M_1621_2_CS_LOW;	
	} 
	s1621_CLK_DELAY();
  	cmd = cCommandModeID;

  	// CMD - 100
  	for (i = 3; i > 0; --i)
  	{
  		if(cmd & 0x04)
  		{
    			M_1621_DATA_HIGH; 
    		}
    		else
	    	{
	    		M_1621_DATA_LOW;
	    	}
			
    		cmd <<= 1;
		s1621_CLK_DELAY();
		M_1621_WR_LOW; 
		s1621_CLK_DELAY();
		M_1621_WR_HIGH; 
		s1621_CLK_DELAY();
	}

  	// config
  	for (i = 9; i > 0; --i)
  	{
  		if(bCommand & 0x80)
  		{
  			M_1621_DATA_HIGH;
  		}
  		else
  		{
  			M_1621_DATA_LOW;
  		}
    		bCommand <<= 1;

		M_1621_WR_LOW; 
		s1621_CLK_DELAY();
		M_1621_WR_HIGH; 
		s1621_CLK_DELAY();
	}
}	

void VoltageDx(uint16_t	Data)
{
	uint16_t H,D,E;

	if(Data <= 1000)
	{
		H = Data / 100;
		D = (Data - H * 100) / 10;
		E = Data - H * 100 - D * 10;
	}
	else
	{
		H = 9;
		D = 9;
		E = 9;
	}
	

/*******百位显示*******/
	if(H > 0)
	{
		bLcdBuffer2[3] |= voltagedata100[H] >> 8;
		bLcdBuffer2[4] |= voltagedata100[H] << 8;
	}

/*******十位显示*******/

	bLcdBuffer2[0]|=voltagedata10[D];

	switch(D)
  	{
		case 0:
		if(H != 0)
		{
			bLcdBuffer2[3] |= voltagedata10_2[0] >> 8;
			bLcdBuffer2[4] |= voltagedata10_2[0] << 8;
		}
			break;
		
		case 2:
			bLcdBuffer2[4] |= voltagedata10_2[1] << 8;
			break;
		
		case 4: 
			bLcdBuffer2[3] |= voltagedata10_2[2] >> 8;
			break;
		
		case 5:
			bLcdBuffer2[3] |= voltagedata10_2[3] >> 8;
			break;
		
		case 6:
			bLcdBuffer2[3]|=voltagedata10_2[4] >> 8;
			bLcdBuffer2[4]|=voltagedata10_2[4] << 8;
			break;
		
		case 8:
			bLcdBuffer2[3]|=voltagedata10_2[5] >> 8;
			bLcdBuffer2[4]|=voltagedata10_2[5] << 8;
			break;
		
		case 9:
			bLcdBuffer2[3]|=voltagedata10_2[6] >> 8;
			break;

		default:
			break;
  	}

/*******个位显示*******/  
	bLcdBuffer2[0]|=voltagedata1[E];

	if(H== 0 && D== 0)
	{
		bLcdBuffer2[0] &= 0xEFEC;
		bLcdBuffer2[3] &= 0xFFDF;
		bLcdBuffer2[4] &= 0xFEFF;
	}
}

void FreqDx(uint16_t	Data)
{
	uint16_t H,D,E;

	if(Data <= 1000)
	{
		H = Data / 100;
		D = (Data - H * 100) / 10;
		E = Data - H * 100 - D * 10;
	}
	else
	{
		H = 9;
		D = 9;
		E = 9;
	}

	if(H>0)
		bLcdBuffer1[2] |= freqdata10[H];	//十位显示
	
	bLcdBuffer1[1] |= freqdata1[D];		//个位显示

	bLcdBuffer1[1] |= freqdata0[E]<<8;	//小数位显示
	bLcdBuffer1[0] |= freqdata0[E]>>8;
	bLcdBuffer1[1] |= 0x0200;				//小数点显示
}

void AlarmDx(uint16_t	Data)
{
	uint16_t D,E;
	if(Data <= 100)
	{
		D = Data  / 10;
		E = Data - D * 10;
	}
	else
	{
		D = 9;
		E = 9;
	}

	if(D>0)
		bLcdBuffer1[1] |= freqdata1[D];	//十位显示
	bLcdBuffer1[1] |= freqdata0[E]<<8;	//个位显示
	bLcdBuffer1[0] |= freqdata0[E]>>8;
}
void OnOrOffForBuzzer(uint16_t Data)
{
	if(Data==0)
	{
		//off
		bLcdBuffer2[4] |= 0x4D00;
		bLcdBuffer2[3] |= 0x004A;	
		bLcdBuffer2[3] |= 0x0004;
		bLcdBuffer2[0] |= 0x0C69;
	}
	else if(Data == 1)
	{
		//on
		bLcdBuffer2[4] |= 0x0100;
		bLcdBuffer2[3] |= 0x0002;
		bLcdBuffer2[0] |= 0x94DB;
	}
}
void LoadCapacityDx(uint16_t LoadCapacity)
{
	bLcdBuffer1[0] |= 0x1000;		

	if(LoadCapacity<100)
	{
		bLcdBuffer2[1] &= 0xFF40;
		bLcdBuffer2[2] &= 0x3F10;	
	}
	else if(LoadCapacity<300)
	{
		bLcdBuffer2[1] |= 0x008C;
		bLcdBuffer2[2] |= 0x8000;
	}
	else if(LoadCapacity <500)
	{
		bLcdBuffer2[1] |= 0x00AE;
		bLcdBuffer2[2] |= 0xC000;
	}
	else if(LoadCapacity <700)
	{
		bLcdBuffer2[1] |= 0x00BF;
		bLcdBuffer2[2] |= 0xC001;		
	}
	else if(LoadCapacity <900)
	{
		bLcdBuffer2[1] |= 0x00BF;
		bLcdBuffer2[2] |= 0xC063;	
	}
	else
	{
		bLcdBuffer2[1] |= 0x00BF;
		bLcdBuffer2[2] |= 0xC0EF;	
	}
	
}

void BattCapacityDx(uint16_t BattCapacity)
{
	bLcdBuffer1[0] |= 0x2000;	

	if(BattCapacity < 100)
	{
		bLcdBuffer2[1] &= 0xE00F;
		bLcdBuffer2[2] &= 0xFFF9;
		bLcdBuffer2[3] &= 0x15FF;
	}
	else if(BattCapacity < 300)
		bLcdBuffer2[1] |= 0x0CC0;
	else if(BattCapacity <500)
		bLcdBuffer2[1] |= 0x0FE0;
	else if(BattCapacity <700)
	{
		bLcdBuffer2[1] |= 0x1FF0;
		bLcdBuffer2[3] |= 0x2000;
	}
	else if(BattCapacity <900)
	{
		bLcdBuffer2[1] |= 0x1FF0;
		bLcdBuffer2[2] |= 0x0002;
		bLcdBuffer2[3] |= 0x6200;
	}
	else
	{
		bLcdBuffer2[1] |= 0x1FF0;
		bLcdBuffer2[2] |= 0x0006;
		bLcdBuffer2[3] |= 0xEA00;
	}
}


void BattStateDx()
{
	uint16_t	Temp;

	BattStateCnt ++;

	if(sChargerState.bit.bBatChgType == 1)	//均充
	{
		Temp = BattStateCnt / 3;
		if(BattStateCnt >= 18)
			BattStateCnt= 0;
		
		switch(Temp)
		{
			case 0x00:
				bLcdBuffer2[6] |= 0xC000;
				break;	

			case 0x01:
				bLcdBuffer2[6] |= (0xC000 | 0x1000);
				bLcdBuffer2[5] |= 0x0040;
				break;
			
			case 0x02:
				bLcdBuffer2[6] |= (0xC000 | 0x1000);
				bLcdBuffer2[5] |= (0x0040 | 0x0600);
				break;
			
			case 0x03:
				bLcdBuffer2[6] |= (0xC000 | 0x1000);
				bLcdBuffer2[5] |= (0x0040 | 0x0600 |0xA000) ;
				break;
			
			case 0x04:
				bLcdBuffer2[5] |= (0x0040 | 0x0600 |0xA000) ;
				bLcdBuffer2[6] |= (0xC000 | 0x1000);
				bLcdBuffer2[4] |= 0x0006;
				break;
			
			case 0x05:
				bLcdBuffer2[5] |= (0x0040 | 0x0600 |0xA000) ;
				bLcdBuffer2[6] |= (0xC000 | 0x1000);
				bLcdBuffer2[4] |= (0x0006 | 0x00A0);
				break;

			default:
				break;
		}
	}
	else if(sChargerState.bit.bBatChgType == 2)   //浮充
	{
		Temp = BattStateCnt / 3;
		if(BattStateCnt >= 9)
			BattStateCnt= 0;

		switch(Temp)
		{
			case 0:
				bLcdBuffer2[6] |= 0xC000;
				break;
			case 1:
				bLcdBuffer2[6] |= 0xC000;
				bLcdBuffer2[5] |= 0x0600;
				break;
			case 2:
				bLcdBuffer2[6] |= 0xC000;
				bLcdBuffer2[5] |= 0x0600;
				bLcdBuffer2[4] |= 0x0006;
				break;
			default:
				break;
		}
	}
	else if (sChargerState.bit.bBatChg && BatPercentC>= 95)		//饱和
	{
		bLcdBuffer2[4] |= 0x00A6;
		bLcdBuffer2[5] |= 0xA640;
		bLcdBuffer2[6] |= 0xD000;
	}
	 else if(sChargerState.bit.bBatChgType == 0)				//未充电
	 {
	 	bLcdBuffer2[4] &= 0xFF59; 
		bLcdBuffer2[5] &= 0x69BF;
		bLcdBuffer2[6] &= 0x2FFF;					 
	 }
}
	

void LCD_Page_Dx()
{
	if((IfGPIO_LCD_SW4()==SET) && (IfGPIO_LCD_SW3() == RESET)		//页面切换
		&& (IfGPIO_SwitchOn()==RESET))
	{
		if(sLogicState.bit.b20ms)
		{
			LcdPageCnt ++;
			//LcdResetCnt++;
		}

		if((LcdPageCnt >= 100) && (sLcdFlag.bit.bLcd2s == 0))	
		{
			sLcdFlag.bit.bKeyPress = 1;	// 按住2s时间到，响一声
			sLcdFlag.bit.bLcd2s = 1;
			//LcdPageCnt = 100;
			//sLcdFlag.bit.bLcdReset =1;
			//LcdPageCnt = 0;
			//LCDPage ++;
		}

		if((LcdPageCnt >= 500) && (sLcdFlag.bit.bLcd10s == 0)) // 按住10s时间到，响一声
		{
			LcdPageCnt = 500;
			sLcdFlag.bit.bKeyPress = 1;
			sLcdFlag.bit.bLcd10s = 1;
		}
		
	}
	else
	{

		if(LcdPageCnt >= 500) // 10s
		{
			sSCISetCmd.bit.bBuzzSilence ^= 1;  // 蜂鸣器静音与恢复
		}
		else if(LcdPageCnt >= 100 )//	2s 
		{
			if(sRecState.bit.bRecSource == 1)
			{
				sLogicState.bit.bSCIBatCheckingCtrl = 1; // 开始电池自检
				SCIBatCheckingTime = 10;
			}
			else if(sRecState.bit.bRecSource == 2)	// 电池模式告警音消除
			{
				sSCISetCmd.bit.bBuzzSilence ^= 1;  
			}
		}
		else if(LcdPageCnt >= 10)			//按键切换放开后才有效
		{
			sLcdFlag.bit.bKeyPress = 1;		// 正常翻页
			LCDPage ++;
		}
		
		LcdPageCnt = 0;
		sLcdFlag.bit.bLcd10s = 0;
		sLcdFlag.bit.bLcd2s = 0;
		
	}

	//如果第一个记录为空，则没有故障告警，没有故障页面
	if(sCommandSignal.bit.bInvOnInvalid)
		LCDPage = 0x07;
	else if((LCDPage == 0x07)&&(AlarmResult[0] > ALL_ALARM_NUM)&& ((sLcdFlag.bit.bInvNoSwFlg == 0)||(sWorkMode.bit.bRuningMode )))
		LCDPage ++;	

	if(LCDPage >= LAST_PAGE)
		LCDPage = 0;		

	if((IfGPIO_LCD_SW4()==RESET) &&  (IfGPIO_LCD_SW3() == RESET)
		&& (IfGPIO_SwitchOn()==RESET) && (AlarmResult[0] > 25))
	{
		if(sLogicState.bit.b20ms)
			LCDBlaCnt ++;
		if(LCDBlaCnt >= 9000)//		//3分钟
		{
			LCDBlaCnt = 9000;
			LCD_BLA_OFF;
		}
	}
	else
	{
		LCDBlaCnt = 0;
		LCD_BLA_ON;
	}

}



void WorkModeDx(uint16_t ModeFlag)
{
	switch(ModeFlag)
	{
		case 0:	//NOR
			bLcdBuffer2[1] |= 0x19CF;
			bLcdBuffer2[2] |= 0x80C9;
			bLcdBuffer2[3] |= 0xE000;
			break;

		case 1:	//ECO			
			bLcdBuffer2[1] |= 0x1C4D;			
			bLcdBuffer2[2] |= 0x808D;
			bLcdBuffer2[3] |= 0xA800;
			break;

		case 2://PAL
			bLcdBuffer2[1] |= 0x0557;
			bLcdBuffer2[2] |= 0x00CD;
			bLcdBuffer2[3] |= 0xA000;
			break;

		default:
			break;
	}
}

void WorkCodeDx()
{	if(sInvOff.bit.bEPO)
		LcdSysStateCode = 10;					//EPO模式
	else if(sBreakState.bit.bMaintenceBreaker)
		LcdSysStateCode = 11;					//维修旁路模式
	else if((AlarmResult[0]<=25))
		LcdSysStateCode = 12;					//故障模式
	else
	{
		if(sInvRunState.bit.bBpInvSupply == 2)
		{
			if(sRecAuxState.bit.bBatChecking)
				LcdSysStateCode = 7;				//电池自检状态
			else if(sRecAuxState.bit.bNoMains == 0)
				LcdSysStateCode = 5;				//市电供电状态
			else
				LcdSysStateCode = 6;				//电池供电状态
		}
		else if(sInvRunState.bit.bBpInvSupply == 1)
		{
			if((sWorkMode.bit.bRuningMode)
				&& (sInvState.bit.bInvReady))
				LcdSysStateCode = 9;				//eco状态
			else if(sInvState.bit.bInvReady)
				LcdSysStateCode = 2;				//逆变待机状态
			else
				LcdSysStateCode = 4;				//旁路状态
		}
		else if(sInvState.bit.bInvStage == 1)
			LcdSysStateCode = 8;					//逆变启动中
		else if(sLogicState.bit.bInitialReady)
			LcdSysStateCode = 3;					//无输出状态
		else 
			LcdSysStateCode = 1;					//初始化状态
	}
}
  

void AlarmCodeDX()
{
	int16_t	i;
	
	switch(FaultCheckNum)
	{
		case 1:// 1
			if(sRecSystemFault.bit.bRecFault)	sLcdFlag.bit.bAlarm = 1;		//整流器故障
			break;

		case 2:// 2 
			if((sInvSystemFault.bit.bInvFault)||(sInvSystemFault.bit.bInvBrigeShort))	sLcdFlag.bit.bAlarm = 1;		//逆变器故障
			break;

		case 3://3// 3
			if((sInvSystemFault.bit.bInvSTSShort)||(sBreakState.bit.bInvRlyStickConf ))	sLcdFlag.bit.bAlarm = 1;	//逆变晶闸管短路故障
			break;

		case 4://4//4
			 if(sInvSystemFault.bit.bInvSTSOpen)	sLcdFlag.bit.bAlarm = 1;	//逆变晶闸管断路故障
			break;

		case 5://5
			if(sInvSystemFault.bit.bBpSTSShort) 	sLcdFlag.bit.bAlarm = 1;	//旁路晶闸管短路故障
			break;

		case 6://6
			if(sInvSystemFault.bit.bBpSTSOpen)	sLcdFlag.bit.bAlarm = 1;	//旁路晶闸管断路故障
			break;

		case 7://7													
			if(sInvSystemFault.bit.bFuseOpen)  		sLcdFlag.bit.bAlarm = 1;	//熔丝断故障
			break;

		case 8://8
			 if(sInvSystemFault.bit.bParaRelayFault)	sLcdFlag.bit.bAlarm = 1;	//并机继电器故障
			break;

		case 9://9
			 if(sRecOnOff.bit.bFanFault)	 			sLcdFlag.bit.bAlarm = 1;	//风扇故障
			break;

		case 10://10
			if(0)									sLcdFlag.bit.bAlarm = 1;	//风扇电源故障
			break;

		case 11://11
			if(sRecOnOff.bit.b15VPowerLost)		sLcdFlag.bit.bAlarm = 1;		//辅助电源故障
			break;

		case 12://12
			if(sLogicState.bit.bInitialFault)			sLcdFlag.bit.bAlarm = 1;	//上电初始化故障
			break;

		case 13://13
			if(sRecSystemFault.bit.bBatPChgFault)	sLcdFlag.bit.bAlarm = 1;	//正组电池充电器故障
			break;

		case 14://14
			if(sRecSystemFault.bit.bBatNChgFault)	sLcdFlag.bit.bAlarm = 1;	//负组电池充电器故障
			break;

		case 15://15
			if(sRecSystemFault.bit.bDCOverVoltage)	sLcdFlag.bit.bAlarm = 1;	//母线电压过压
			break;

		case 16://16
			if(sRecSystemFault.bit.bDCLowVolt)		sLcdFlag.bit.bAlarm = 1;	//母线电压欠压
			break;

		case 17://17
			if(sRecSystemFault.bit.bBusVoltDiffOver)	sLcdFlag.bit.bAlarm = 1;	//母线电压压差大
			break;

		case 18://18
			if(sRecSystemFault.bit.bSoftStartupFault)	sLcdFlag.bit.bAlarm = 1;	//软启动失败
			break;

		case 19://19
			if(sRecSystemFault.bit.bRecTempOver)	sLcdFlag.bit.bAlarm = 1;	//整流模块过温
			break;

		case 20://20
			if(sInvSystemFault.bit.bInvTempOver)	sLcdFlag.bit.bAlarm = 1;	//逆变过温
			break;

		case 21://21
			if(sRecSystemFault.bit.bNAbsent)		sLcdFlag.bit.bAlarm = 1;	//输入缺零
			break;

		case 22://22
			if(sRecSystemFault.bit.bBatReverse)	sLcdFlag.bit.bAlarm = 1;	//电池接反
			break;

		case 23://23
			if(sInvSystemFault.bit.bParaCableDisConnect)	sLcdFlag.bit.bAlarm = 1;	//并机连线故障
			break;

		case 24://24
			if(sInvSystemFault.bit.bParaComFault)	sLcdFlag.bit.bAlarm = 1;	//并机通讯故障
			break;

		case 25://25
			if(sInvSystemFault.bit.bCurrShareFault)	sLcdFlag.bit.bAlarm = 1;	//并机均流故障
			break;
			
		case 26://26
			if(sBatState.bit.bBatOverVoltage)	sLcdFlag.bit.bAlarm = 1;	//电池电压高
			break;

		case 27://27
			if(sMainState.bit.bReverse)		sLcdFlag.bit.bAlarm = 1;		//输入电压相序反
			break;

		case 28://28															
			if(sMainState.bit.bReverse)		sLcdFlag.bit.bAlarm = 1;			//旁路反序
			break;

		case 29://29	
			if(sInvState.bit.bOutShort)	sLcdFlag.bit.bAlarm = 1;				//输出短路
			break;

		case 30:// 30
			if(sRecState.bit.bRecOverCur)	sLcdFlag.bit.bAlarm = 1;	//整流器过流
			break;

		case 31://31
			if(sInvRunState.bit.bBpOverCurr )	sLcdFlag.bit.bAlarm = 1;		//旁路过流
			break;

		case 32://32
			if(sInvState.bit.bInvOverload)	sLcdFlag.bit.bAlarm = 1;	//过载
			break;

		case 33://33
			if(sBatState.bit.bBatOffline)		sLcdFlag.bit.bAlarm = 1;	//电池无
			break;

		case 34://34
		       if(sBatState.bit.bBatEOD)		sLcdFlag.bit.bAlarm = 1;		//电池电压低
			break;

		case 35://35
			if(sBatState.bit.bBatLowVoltPreAlarm)	sLcdFlag.bit.bAlarm = 1;	//电池电压低预告警
			break;
		
		case 36://36
			if(sInvOff.bit.bOverloadDeadline)	sLcdFlag.bit.bAlarm = 1;		//过载延时到
			break;
		
		case 37://37
			if(sInvSystemFault.bit.bInvDCOver)	sLcdFlag.bit.bAlarm = 1;	//逆变直流分量过大
			break;

		case 38://38
			if(sInvState.bit.bParaOverload)	sLcdFlag.bit.bAlarm = 1;	//并机过载
			break;

		case 39://39
			if(sRecAuxState.bit.bMainVoltErr)	sLcdFlag.bit.bAlarm = 1;	//市电电压异常
			break;

		case 40://40
			if(sRecAuxState.bit.bMainFreqErr)	sLcdFlag.bit.bAlarm = 1;	//市电频率异常
			break;

		case 41://41 
			if((sInvRunState.bit.bBpStatus == 2)&&(sBpState.all&0x99)&&(!sRecAuxState.bit.bNoMains )&&(sLogicState.bit.bPowerOnTimeOut))	sLcdFlag.bit.bAlarm = 1;	//旁路超保护
			break;

		case 42://42
			if((sInvRunState.bit.bBpStatus == 1)&&(sBpState.all&0x66)&&(!sRecAuxState.bit.bNoMains )&&(sLogicState.bit.bPowerOnTimeOut))	sLcdFlag.bit.bAlarm = 1;	//旁路超跟踪
			break;//sBpState.bit.bBpFreqRange

		case ALL_ALARM_NUM://43
			if(sCommandSignal.bit.bInvOnInvalid)	sLcdFlag.bit.bAlarm = 1;	//开机无效
			break;

		default:
			break;
	}
			
	
	if(sLcdFlag.bit.bAlarm)
	{
		sLcdFlag.bit.bAlarm = 0;
		
		if(AlarmResult[AlarmRecordCnt] > FaultCheckNum)
		{
			NewAlarmCnt = 10;
			sLcdFlag.bit.bNewAlarm = 1;
			LCDPage = 0x07;
		}

		AlarmResult[AlarmRecordCnt] = FaultCheckNum;
		
		AlarmRecordCnt++;
	}
	else if(AlarmResult[AlarmRecordCnt] <= FaultCheckNum)
	{//如果原故障码消失，则后面记录往前移以保证最严重故障记录在最前面
		if(AlarmRecordCnt == (ALARM_RECORD_NUM - 1))
			AlarmResult[AlarmRecordCnt] = ALL_ALARM_NUM + 1;
		else
		{
			for(i=AlarmRecordCnt;i<(ALARM_RECORD_NUM-1);i++)
				AlarmResult[i] = AlarmResult[i + 1];
		}
	}

	FaultCheckNum++;
	
	NewAlarmCnt--;
	if(NewAlarmCnt == 0)
	{
		sLcdFlag.bit.bNewAlarm = 0;
	}	

	//故障码已经记满或已经查完一轮则转到第一个重新查询
	if((AlarmRecordCnt > (ALARM_RECORD_NUM - 1)) || (FaultCheckNum > ALL_ALARM_NUM))
	{
		if((FaultCheckNum > ALL_ALARM_NUM) && (AlarmRecordCnt <= (ALARM_RECORD_NUM - 1)))
		{
			for(i=AlarmRecordCnt;i<(ALARM_RECORD_NUM-1);i++)
				AlarmResult[i] = ALL_ALARM_NUM + 1;
		}
		AlarmRecordCnt = 0;
		FaultCheckNum = 1;
	}
}


void BuzzControl()
{
	//判断故障类别用于蜂鸣器做不同的发声
	if((AlarmResult[0]>0&&AlarmResult[0] <= 18)||(sRecOnOff.bit.bEPO))
		sLcdFlag.bit.bAlarmStyle = 1;
	else if(AlarmResult[0]>0&&AlarmResult[0] <= 25)
		sLcdFlag.bit.bAlarmStyle = 2;
	else if(AlarmResult[0]>0&&AlarmResult[0] <= 35)
		sLcdFlag.bit.bAlarmStyle = 3;
	else if((AlarmResult[0]>0&&AlarmResult[0] <= 40)||(sRecState.bit.bRecSource == 2))
		sLcdFlag.bit.bAlarmStyle = 4;
	else
		sLcdFlag.bit.bAlarmStyle = 0;

	//sLcdFlag.bit.bAlarmStyle = 2;   // for test
	if((sLcdFlag.bit.bKeyPress)||(sCommandSignal.bit.bManualOffBuzz)||(sCommandSignal.bit.bManualOnBuzz))
	{
		if(sLogicState.bit.b20ms)
			LCDSelectCnt++;
              ALARM_ON();
		if(LCDSelectCnt > 10)
		{
			sLcdFlag.bit.bKeyPress = 0;
			sCommandSignal.bit.bManualOffBuzz=0;
			sCommandSignal.bit.bManualOnBuzz=0;
			LCDSelectCnt = 0;
			ALARM_OFF();
			
		}
	}
	else
	{
	       if(sSCISetCmd.bit.bBuzzSilence && (sBatState.bit.bBatLowVoltPreAlarm == 0)) // 不包括预告警
		{
		      sLcdFlag.bit.bAlarmStyle = 0;
		}
		//蜂鸣器控制
		switch(sLcdFlag.bit.bAlarmStyle)
		{
			case 0:
			       ALARM_OFF();
				break;
				
			case 1:
				ALARM_ON();
				break;
				
			case 2:		//每秒2次
				if((InterruptCount < 4500)
					|| ((InterruptCount >= 9000)&&(InterruptCount < 13500)))
					 ALARM_ON();
				else					
				    ALARM_OFF();
				break;
				
			case 3:		//每秒1次
				if(InterruptCount < 9000)
					ALARM_ON();
				else					
				     ALARM_OFF();
				break;
				
			case 4:		//每2秒1次
				if((InterruptCount < 9000)&&(SecondCount&0x1))
					ALARM_ON();
				else					
				       ALARM_OFF();
				break;
		
			default:
				sLcdFlag.bit.bAlarmStyle = 0;
				break;
		}		
	}
}

void vLCD_LED_DX()
{
	int16_t Temp;
	
	LCD_LED_OFF;

	if(sBatState.bit.bBatCheckingStart)	// 电池自检，三个灯循环亮
	{
		Temp = InterruptCount / 6000;
			
		//Temp = SecondCount % 3;
		
		if(Temp == 1)
		{
			LCD_BAT_ON;
		}
		else if(Temp == 2)
		{
			LCD_INV_ON;
		}
		else
		{
			LCD_BPS_ON;
		}

		return;
	}
	
   if((sRecState.bit.bRecSource == 1)&&(sInvRunState.bit.bBpInvSupply == 2)&&(sInvState.bit.bInvStage > 0)) // 市电模式   
	{															//  逆变输出短路，关驱动，逆变灯灭
		if(sInvState.bit.bInvOverload) //逆变过载
		{
			if(InterruptCount<9000)
				LCD_INV_OFF; //INV led
			else 
				LCD_INV_ON;
		}
		else
			LCD_INV_ON;
	}
	
	if((sRecState.bit.bRecSource == 2)&&(sInvRunState.bit.bBpInvSupply == 2) )		//电池模式
		LCD_BAT_ON;	//电池LED
    if(sInvRunState.bit.bBpInvSupply == 1&&sLogicState.bit.bPowerOnTimeOut)   //  旁路模式
	{
		if(sInvAuxState.bit.bBpOverLoad ) //过载
		{
			if(InterruptCount<9000)
				LCD_BPS_OFF;	 //BPS led
			else 
				LCD_BPS_ON;
		}
		else if((sRecAuxState.bit.bNoMains==0))
		{
			LCD_BPS_ON;
		}
	}

	if((AlarmResult[0] <= 25&&AlarmResult[0]>0)||((sRecOnOff.bit.bEPO))) //故障模式
	   	LCD_FAULT_ON;


	if((AlarmResult[0] >= 26 && AlarmResult[0] <= 30) )
	{
		if(InterruptCount<9000)			//故障灯闪烁
			LCD_FAULT_OFF;
		else 
			LCD_FAULT_ON;
	}

	if((sInvRunState.bit.bBpStatus)&&(!sRecAuxState.bit.bNoMains)&&sLogicState.bit.bPowerOnTimeOut)
	{
		if(InterruptCount<9000)
			LCD_BPS_OFF;		//旁路灯闪烁
		else 
			LCD_BPS_ON;
	}

	if((sBatState.bit.bBatEOD) || (sBatState.bit.bBatLowVoltPreAlarm) || (sBatState.bit.bBatOffline))
	{
		if(InterruptCount<9000)
			LCD_BAT_OFF;		//电池灯闪烁
		else 
			LCD_BAT_ON;
	}

	if(sInvSystemFault.bit.bInvDCOver||sInvState.bit.bParaOverload)
	{
		if(InterruptCount<9000)
			LCD_INV_ON;		//逆变灯闪烁
		else 
			LCD_INV_OFF;
	}
}




void LCD_UserSetting(void)					//在无逆变输出时用
{
	uint16_t i;
	if(sLcdUserSet.bit.bUserSetMode==0)
	{	// OFF						// 翻页	
		if((IfGPIO_LCD_SW3() == SET)&&(IfGPIO_LCD_SW4()==SET))		
		{
			if(sLogicState.bit.b20ms)
				LcdUserSetEnterCnt1++;
			if(LcdUserSetEnterCnt1>=100)			//大于2s进入用户设置模式
			{
				LcdUserSetEnterCnt1=0;
				sLcdUserSet.bit.bUserSetMode=1;
				for(i=0;i<4;i++)				//清缓冲区数据
					bLcdBuffer1[i] = 0;	
				for(i=0;i<7;i++)
					bLcdBuffer2[i] = 0;
				sLcdUserSet.bit.bUserDataLoadIn=1;

				LcdUserEnterCnt = 0;			//清按键计数器
				LcdUserUpCnt = 0;
				LcdUserDownCnt = 0;
			}
		}
		else
			LcdUserSetEnterCnt1=0;
	}
	else
	{
		if(((IfGPIO_LCD_SW4()==SET)) && (IfGPIO_LCD_SW3() == RESET))
		{
			LcdUserSetEnterCnt2=0;
			if(sLogicState.bit.b20ms)
				LcdUserSetEnterCnt1++;
			if(LcdUserSetEnterCnt1>=5)		//100ms按键有效
			{
				sLcdUserSet.bit.bUserEnterKeyUp=1;
				LcdSetTmeOutCnt = 0;		//清设置超时计数器
			}
		}
		else
		{
			LcdUserSetEnterCnt1=0;
			if(sLogicState.bit.b20ms)
				LcdUserSetEnterCnt2++;
			if(LcdUserSetEnterCnt2>=5)
				sLcdUserSet.bit.bUserEnterKeyDown=1;
		}
		if(sLcdUserSet.bit.bUserEnterKeyDown && sLcdUserSet.bit.bUserEnterKeyUp)
		{
			sLcdUserSet.bit.bUserEnterKeyDown=0;
			sLcdUserSet.bit.bUserEnterKeyUp=0;
			LcdUserEnterCnt++;
			if(LcdUserEnterCnt%2==0)
				sLcdUserSet.bit.bUserSetEnter=1;
//			else sLcdUserSet.bit.bUserSetEnter=0;
		}
//		else sLcdUserSet.bit.bUserSetEnter=0;
		if((IfGPIO_LCD_SW4()==SET) && (IfGPIO_LCD_SW3() == RESET))
		{
			if(sLogicState.bit.b20ms)
				LcdUserSetEnterLongCnt++;
			 if(LcdUserSetEnterLongCnt>=60)		//用于电池容量设置时加快计数
			{
				sLcdUserSet.bit.bUserLongSet=1;
				LcdUserSetEnterLongCnt=0;
				LcdSetTmeOutCnt = 0;		//清设置超时计数器
			}
		}
		else
		{
			sLcdUserSet.bit.bUserLongSet=0;
			LcdUserSetEnterLongCnt=0;
		}
		if(((IfGPIO_LCD_SW3() == SET) && (IfGPIO_LCD_SW4()==RESET)))	
		{
			LcdUserSetUpCnt2=0;
			if(sLogicState.bit.b20ms)
				LcdUserSetUpCnt1++;
			if(LcdUserSetUpCnt1>=5)		//小于2s进入用户设置模式
			{
				sLcdUserSet.bit.bUserOffKeyUp=1;
				LcdSetTmeOutCnt = 0;		//清设置超时计数器
			}
		}
		else
		{
			LcdUserSetUpCnt1=0;
			if(sLogicState.bit.b20ms)
				LcdUserSetUpCnt2++;
			if(LcdUserSetUpCnt2>=5)
				sLcdUserSet.bit.bUserOffKeyDown=1;
		}
		if(sLcdUserSet.bit.bUserOffKeyDown==1&&sLcdUserSet.bit.bUserOffKeyUp==1)
		{
			sLcdUserSet.bit.bUserOffKeyDown=0;
			sLcdUserSet.bit.bUserOffKeyUp=0;
			LcdUserUpCnt++;
			if(LcdUserUpCnt%2==0)
				sLcdUserSet.bit.bUserSetUp=1;
			else
				sLcdUserSet.bit.bUserSetUp=0;
		}
		else sLcdUserSet.bit.bUserSetUp=0;
		
		if(IfGPIO_SwitchOn()==SET)		
		{
			if(sLogicState.bit.b20ms)
				LcdUserSetDownCnt1++;
			if(LcdUserSetDownCnt1>=5)
			{
				sLcdUserSet.bit.bUserOnKeyUp=1;
				LcdSetTmeOutCnt = 0;		//清设置超时计数器
			}
			 LcdUserSetDownCnt2=0;
		}
		else
		{
			if(sLogicState.bit.b20ms)
				LcdUserSetDownCnt2++;
			if(LcdUserSetDownCnt2>=5)
				sLcdUserSet.bit.bUserOnKeyDown=1;
			LcdUserSetDownCnt1=0;
		}
		if(sLcdUserSet.bit.bUserOnKeyDown&&sLcdUserSet.bit.bUserOnKeyUp)
		{
			sLcdUserSet.bit.bUserOnKeyDown=0;
			sLcdUserSet.bit.bUserOnKeyUp=0;
			LcdUserDownCnt++;
			if(LcdUserDownCnt%2==0)
				sLcdUserSet.bit.bUserSetDown=1;
			else
				sLcdUserSet.bit.bUserSetDown=0;		
		}
		else sLcdUserSet.bit.bUserSetDown=0;
		
#ifdef	LCD_SET_DEBUG
		if((sLcdUserSet.bit.bUserSetDown==1)||(sLcdUserSet.bit.bUserSetUp==1))
#else
		if(sLcdUserSet.bit.bUserSetDown==1)
#endif
		{
			LcdUserSetRow++;
			if((LcdUserSetRow == 10) && (LcdUserSet8<LcdUserSet7))	//如果机柜台数小于ID号则重新设置ID
				LcdUserSetRow = 8;
		}
		else if(sLcdUserSet.bit.bUserSetUp==1)
		{
			LcdUserSetRow--;			//BUG
			if((LcdUserSetRow == 7) && (LcdUserSet8<LcdUserSet7))	//如果机柜台数小于ID号则重新设置台数
				LcdUserSetRow = 9;
		}
		
		if(LcdUserSet0!=2)
		{
			if(LcdUserSetRow<0)
				LcdUserSetRow=7;
			if(LcdUserSetRow<10&&LcdUserSetRow>7)
				LcdUserSetRow=11;
			if(LcdUserSetRow>11)
				LcdUserSetRow=0;
		}
		else 
		{
			if(LcdUserSetRow<0)
				LcdUserSetRow=10;
			if(LcdUserSetRow>11)
				LcdUserSetRow=0;
		}
		if(sLogicState.bit.b20ms)
			LcdUserSetCoruscate++;
		if(LcdUserSetCoruscate<25)
			sLcdUserSet.bit.bUserSetCoruscate=1;
		else if(LcdUserSetCoruscate>=25&&LcdUserSetCoruscate<50)	
			sLcdUserSet.bit.bUserSetCoruscate=0;
		else LcdUserSetCoruscate=0;
	}

	if(sLcdUserSet.bit.bUserDataToIICReady /*|| LcdDelayToIIC*/)					//LCD设置命令保存写IIC
	{
/*		if((sLcdUserSet.bit.bUserDataToIICReady== 0)&&(LcdDelayToIIC==1))
		{
			//SCIParaSet();
			;//延时取消
		}
		else if(sLcdUserSet.bit.bUserDataToIICReady)
		{
			LcdDelayToIIC=3;
			//sI2CMainFlag.bit.bLCDSetCmd = 1;

		}
		else LcdDelayToIIC--;*/
		sLcdUserSet.bit.bUserDataToIICReady = 0;

		//sI2CMainFlag.bit.bLCDSetCmd = 1;
	}

	if(sLogicState.bit.b20ms)
	{
		LcdSetTmeOutCnt ++;
		if(LcdSetTmeOutCnt >= 1500)		//30s无操作则自动退出
		{
			sLcdUserSet.bit.bUserSetMode = 0;
			LcdSetTmeOutCnt = 0;
		}
	}
}

void BatSetDX(uint16_t Data)
{
	uint16_t H,D,E;

	if(Data <= 1000)
	{
		H = Data / 100;
		D = (Data - H * 100) / 10;
		E = Data - H * 100 - D * 10;
	}
	else
	{
		H = 9;
		D = 9;
		E = 9;
	}
      if(Side_temp==0)
	   	{	
			/*******百位显示*******/

			if(H > 0)
			{
			       bLcdBuffer2[2] |= UserSetBat_100[H] >> 8;
			       bLcdBuffer2[3] |= UserSetBat_100[H] << 8;
		        }

			  /*******十位显示*******/

		        bLcdBuffer2[1] |=UserSetBat_10[D];
			 bLcdBuffer2[2] |=UserSetBat_10_1[D]>>8;
			 bLcdBuffer2[3] |=UserSetBat_10_1[D]<<8;

			/*******个位显示*******/  
			bLcdBuffer2[1] |=UserSetBat_1[E];
			bLcdBuffer2[2] |=UserSetBat_1_1[E];
			if(H== 0 && D== 0)
			{
				bLcdBuffer2[1] &= 0xEccc;
				bLcdBuffer2[2] &= 0xbf10;
				bLcdBuffer2[3] &= 0x15b1;
			}
	   	}
}


void LCDUserSetLoadData()
{	
	if(sLcdUserSet.bit.bUserDataLoadOut==1)
	{
		ParaRedundanceNum=LcdUserSet9;
		ParaSumNum=LcdUserSet8;
		if(LcdUserSet0==2)
		{
			sWorkMode.bit.bSingleMode=0;
			sWorkMode.bit.bRuningMode=0;
			sWorkMode.bit.bParallelMode=1;
		}
		else if(LcdUserSet0==1)
		{
			sWorkMode.bit.bSingleMode=3;
			sWorkMode.bit.bRuningMode=1;
			sWorkMode.bit.bParallelMode=0;
		}
		else if(LcdUserSet0==0)
		{
		 	sWorkMode.bit.bSingleMode=0;
			sWorkMode.bit.bRuningMode=0;
			sWorkMode.bit.bParallelMode=0;
		}
		SCISetId=LcdUserSet7;
		SCISetBpVoltDnProtectPoint=(int16_t)LcdUserSet6;

		SCISetBpVoltUpProtectPoint=LcdUserSet5;
		SCISetBatNum=LcdUserSet4;
		SetBatSingleCapacity=LcdUserSet3;

		if(sWorkMode.bit.bOutFreq !=((LcdUserSet2-500)/100))
		{
			sWorkMode.bit.bOutFreq=(LcdUserSet2-500)/100;
			sInvOn.bit.bLCDSet = 1;
		}
		if((LcdUserSet1 ==220)||(LcdUserSet1 ==230)||(LcdUserSet1 ==240))
		{
			sWorkMode.bit.bOutVolt=(LcdUserSet1-220)/10;
			SCIOutputRate =0;

			if(SCIOutputLevel != LcdUserSet1)
			{
			        sInvOn.bit.bLCDSet = 1;
			}
		}
		else if((LcdUserSet1 ==110)||(LcdUserSet1 ==115)||(LcdUserSet1 ==120)||(LcdUserSet1 ==127))
		{
                     if(LcdUserSet1==110)
                     {
                            sWorkMode.bit.bOutVolt=0;
				SCIOutputRate =20;
                     }
			else if(LcdUserSet1==115)
                     {
                            sWorkMode.bit.bOutVolt=1;
				SCIOutputRate =20;
                     }
			else if(LcdUserSet1==120)
                     {
                            sWorkMode.bit.bOutVolt=2;
				SCIOutputRate =20;
                     }
			else if(LcdUserSet1==127)
                     {
                            sWorkMode.bit.bOutVolt=1;
				SCIOutputRate =18;
                     }
			if(SCIOutputLevel != LcdUserSet1)
			{
			        sInvOn.bit.bLCDSet = 1;
			}
		}
		SCIOutputLevel = LcdUserSet1;
              if(LcdUserSet10%2 == 1)
			sSCISetCmd.bit.bBuzzSilence = 1;
		else 
			sSCISetCmd.bit.bBuzzSilence = 0;
		sLcdUserSet.bit.bUserDataToIICReady=1;
	 	sLcdUserSet.bit.bUserDataLoadOut=0;
		LCDBlaConfirm = 0;		//
		LCDBlaCnt = 0;			//出来的时候背光计算清零
	}
	
	if(sLcdUserSet.bit.bUserDataLoadIn==1)
	{
		if(sWorkMode.bit.bParallelMode==1)
			LcdUserSet0=2;
		else if(sWorkMode.bit.bSingleMode==3)
			LcdUserSet0=1;
		else
			LcdUserSet0=0;	
		
		//LcdUserSet1=10*(sWorkMode.bit.bOutVolt)+220;
		//if(sWorkMode.bit.bOutVolt==3)
		//	LcdUserSet1=208;
		LcdUserSet1 = SCIOutputLevel;
		LcdUserSet2=100*(sWorkMode.bit.bOutFreq)+500;
		LcdUserSet3=BatSingleCapacity;	
		LcdUserSet4=SCISetBatNum;
		LcdUserSet5=SCISetBpVoltUpProtectPoint;		
		LcdUserSet6=SCISetBpVoltDnProtectPoint;	
		LcdUserSet7=SCISetId;
		LcdUserSet8=ParaSumNum;	
		LcdUserSet9=ParaRedundanceNum;
             if(sSCISetCmd.bit.bBuzzSilence)
			LcdUserSet10 = 1;
		else 
			LcdUserSet10 = 0;
		sLcdUserSet.bit.bUserDataLoadIn=0;
	}
	

}

/********************************************************************

*********************************************************************/



void vLCD_UserSetPage(uint16_t row)
{
	uint16_t i;

	for(i=0;i<4;i++)				//清缓冲区数据
		bLcdBuffer1[i] = 0;	
	for(i=0;i<7;i++)
		bLcdBuffer2[i] = 0;
	
	if((row!=LcdUserRow)||(LcdDallyChange<2))
	{
		if(row!=LcdUserRow)
			LcdDallyChange=0;
		LcdUserRow=row;
		LcdDallyChange++;
	}
	else 
	{
		LcdDallyChange=2;
	}
	
	switch(row)
		{
		case 0x00:						//工作模式设置页
	     	if(sLcdUserSet.bit.bUserSetEnter==1)
				LcdUserSet0++;
			
			if(LcdUserSet0>1)
				LcdUserSet0=0;
			if(sLcdUserSet.bit.bUserSetCoruscate==1)
				WorkModeDx(LcdUserSet0);
			else
			{
				bLcdBuffer2[1] &= 0xE00F;
				bLcdBuffer2[2] &= 0xFFF9;
				bLcdBuffer2[3] &= 0x15FF;
				bLcdBuffer2[1] &= 0xFF40;
				bLcdBuffer2[2] &= 0x3F10;	
			}
			VoltageDx(LcdUserSet1);
			bLcdBuffer1[2] |= 0x0008;	// X25       VAC
			bLcdBuffer1[0] |= 0x0200;   // X32        Hz
			bLcdBuffer1[3] |= 0x0600;   // T8  T9    |
				FreqDx(LcdUserSet2);
			break;
		case 0x01:
			WorkModeDx(LcdUserSet0);
		     	if(sLcdUserSet.bit.bUserSetEnter==1)
		     	{
			    if(LcdUserSet1<200)
				  LcdUserSet1 =220;
				
			     LcdUserSet1+=10;

		     	}
			if(LcdUserSet1>240)
				LcdUserSet1=220;		 
			if(sLcdUserSet.bit.bUserSetCoruscate==1)
				VoltageDx(LcdUserSet1);
			else
			{
				bLcdBuffer2[0] &= 0x2304;
				bLcdBuffer2[3] &= 0xFFB1;
				bLcdBuffer2[4] &= 0x32FF;
			}
			bLcdBuffer1[2] |= 0x0008;
			bLcdBuffer1[0] |= 0x0200;
			bLcdBuffer1[3] |=0x0600;
				FreqDx(LcdUserSet2);
			break;
		case 0x02:
			if(sLcdUserSet.bit.bUserSetEnter==1)
				LcdUserSet2+=100;
			if(LcdUserSet2>600)
				LcdUserSet2=500;
			WorkModeDx(LcdUserSet0);
			VoltageDx(LcdUserSet1);
			
			if(sLcdUserSet.bit.bUserSetCoruscate==1)
				FreqDx(LcdUserSet2);
			else 
				{
				bLcdBuffer1[0]&=0xFFF8;
				bLcdBuffer1[1] &=0x0f10;
				bLcdBuffer1[2] &=0xDA0f;
				}
			bLcdBuffer1[2] |= 0x0008;
			bLcdBuffer1[0] |= 0x0200;
			bLcdBuffer1[3] |=0x0600;
			break;
		case 0x03:						//默认电池容量装载
			if(sLcdUserSet.bit.bUserLongSet==1)
				LcdUserSet3+=10;
			else if(sLcdUserSet.bit.bUserSetEnter==1)
				LcdUserSet3++;
			if(LcdUserSet3>200)
				LcdUserSet3=0;
			if(sLcdUserSet.bit.bUserSetCoruscate==1)
				BatSetDX(LcdUserSet3);
			else 
			{
				bLcdBuffer2[1] &= 0xE000;
				bLcdBuffer2[2] &= 0x3f10;
				bLcdBuffer2[3] &= 0x15b1;
			}
			FreqDx(LcdUserSet4);
			
	              bLcdBuffer1[1] &= 0xfdff;				
		       bLcdBuffer2[0] |=0x1023;
		       bLcdBuffer2[3] |=0x0002;
	  	       bLcdBuffer2[4] |=0x0100;
		       bLcdBuffer2[0] |=0x8c40;
			bLcdBuffer1[0] |=0x2000;
			bLcdBuffer1[3] |=0x0100;
			bLcdBuffer1[3] |=0x055a;
			break;
		case 0x04:							//默认电池节数装载
			if(sLcdUserSet.bit.bUserSetEnter==1)
				LcdUserSet4+=1;
			if(LcdUserSet4>8)      
				LcdUserSet4=2;  
			else if(LcdUserSet4<2)
				LcdUserSet4=2;   
			if(sLcdUserSet.bit.bUserSetCoruscate==1)
				FreqDx(LcdUserSet4);
			else 
			{
				bLcdBuffer1[0]&=0xFFF8;
				bLcdBuffer1[1] &=0x0f10;
				bLcdBuffer1[2] &=0xDA0f;
			}
		
			BatSetDX(LcdUserSet3);
			bLcdBuffer1[1] &= 0xfdff;				
			bLcdBuffer2[0] |=0x1023;
			bLcdBuffer2[3] |=0x0002;
			bLcdBuffer2[4] |=0x0100;
			bLcdBuffer2[0] |=0x8c40;
			bLcdBuffer1[0] |=0x2000;
			bLcdBuffer1[3] |=0x0100;
			bLcdBuffer1[3] |=0x055a;
			break;
		case 0x05:				//默认旁路电压上限设置
                     if(sLcdUserSet.bit.bUserLongSet==1)
                     {
			      LcdUserSet5+=10;	
			      if(LcdUserSet5>264)
					LcdUserSet5=230;
                     }
			else if(sLcdUserSet.bit.bUserSetEnter==1)
			{
				LcdUserSet5+=1;
			
				if(LcdUserSet5>264)
					LcdUserSet5=230;
			}
			if(sLcdUserSet.bit.bUserSetCoruscate==1)
				VoltageDx(LcdUserSet5);
			else
				{
				bLcdBuffer2[0] &= 0x2304;
				bLcdBuffer2[3] &= 0xFFB1;
				bLcdBuffer2[4] &= 0x32FF;
				}
			FreqDx(LcdUserSet6);
	              bLcdBuffer1[1] &= 0xfdff;	
			bLcdBuffer2[2] |=0x000c;
			bLcdBuffer2[3] |=0xc800;
			bLcdBuffer2[1] |=0x0013;
			bLcdBuffer2[2] |=0x0001;
			bLcdBuffer2[3] |=0x2000;
			bLcdBuffer2[1] |=0x0c84;
			bLcdBuffer2[2] |=0x8000;
			bLcdBuffer1[0] |=0x0400;
			bLcdBuffer1[3] |=0x0658;
			break;
		case 0x06:						//默认旁路电压下限设置
                     if(sLcdUserSet.bit.bUserLongSet==1)
                     {
			     LcdUserSet6+=10;
				if(LcdUserSet6>220)
					LcdUserSet6 =170;
                     }
			else if(sLcdUserSet.bit.bUserSetEnter==1)
			{
				LcdUserSet6+=1;
				if(LcdUserSet6>220)
					LcdUserSet6 =170;
			}			
			if(sLcdUserSet.bit.bUserSetCoruscate==1)
				FreqDx(LcdUserSet6);
			else
				{
				bLcdBuffer1[0]&=0xFFF8;
				bLcdBuffer1[1] &=0x0f10;
				bLcdBuffer1[2] &=0xDA0f;
				}
			VoltageDx(LcdUserSet5);
	              bLcdBuffer1[1] &= 0xfdff;	
			bLcdBuffer2[2] |=0x000c;
			bLcdBuffer2[3] |=0xc800;
			bLcdBuffer2[1] |=0x0013;
			bLcdBuffer2[2] |=0x0001;
			bLcdBuffer2[3] |=0x2000;
			bLcdBuffer2[1] |=0x0c84;
			bLcdBuffer2[2] |=0x8000;
			bLcdBuffer1[0] |=0x0400;
			bLcdBuffer1[3] |=0x0658;
			break;
		case 0x07:
			if(sLcdUserSet.bit.bUserSetEnter==1)
				LcdUserSet10++;
			if(sLcdUserSet.bit.bUserSetCoruscate==1)
				OnOrOffForBuzzer(LcdUserSet10%2);
			else
			{
				bLcdBuffer2[0] &= 0x2304;
				bLcdBuffer2[3] &= 0xFFB1;
				bLcdBuffer2[4] &= 0x32FF;
			}
			//mute
			bLcdBuffer1[3] |= 0x8086;
			bLcdBuffer1[2] |= 0x2176;	
			bLcdBuffer1[1] |= 0xF00E;
			bLcdBuffer1[0] |= 0x0002;
			break;	
		case 0x08:				//并机机柜ID号
			if(sLcdUserSet.bit.bUserSetEnter)
				LcdUserSet7++;
			if(LcdUserSet7>4)
				LcdUserSet7=1;
						
			WorkModeDx(2);
			
			if(sLcdUserSet.bit.bUserSetCoruscate==1)
				VoltageDx(LcdUserSet7);
			else
			{
				bLcdBuffer2[0] &= 0x3337;
			}
			bLcdBuffer1[2] |= freqdata10[LcdUserSet8];
	        bLcdBuffer1[1] |= freqdata0[LcdUserSet9]<<8;	
	        bLcdBuffer1[0] |= freqdata0[LcdUserSet9]>>8;
			bLcdBuffer1[1] &=0xff10;
	        bLcdBuffer1[1] &= 0xfdff;	
			bLcdBuffer1[1] |=0x0040;
			bLcdBuffer2[0] |=0x1032;
			bLcdBuffer2[3] |=0x0004;
			bLcdBuffer2[4] |=0x4100;
			bLcdBuffer1[3] |=0x0644;
			break;
		case 0x09:				//并机台数装载
			if(sLcdUserSet.bit.bUserSetEnter==1)
				LcdUserSet8++;
			if(LcdUserSet8>4)
				LcdUserSet8=2;
			
			/*if(LcdUserSet8<LcdUserSet7)		//机柜总台不能小于ID号
				LcdUserSet8=LcdUserSet7;*/
			
			WorkModeDx(2);
			
			if(sLcdUserSet.bit.bUserSetCoruscate==1)
			{
				bLcdBuffer1[2] |= freqdata10[LcdUserSet8];
			}
			else
			{
				bLcdBuffer1[0]&=0xFFF8;
				bLcdBuffer1[1]&=0x0f10;
				bLcdBuffer1[2]&=0xDA0f;
			}
	        bLcdBuffer1[1] |= freqdata0[LcdUserSet9]<<8;	
	        bLcdBuffer1[0] |= freqdata0[LcdUserSet9]>>8;
			VoltageDx(LcdUserSet7);
			bLcdBuffer1[1] &=0xff10;
	        bLcdBuffer1[1] &=0xfdff;	
			bLcdBuffer1[1] |=0x0040;
			bLcdBuffer2[0] |=0x1032;
			bLcdBuffer2[3] |=0x0004;
			bLcdBuffer2[4] |=0x4100;
			bLcdBuffer1[3] |=0x0644;
			break;
		case 0x0A:
			if(sLcdUserSet.bit.bUserSetEnter==1)
				LcdUserSet9++;

			if(LcdUserSet9>=LcdUserSet8)	//冗余台数要小于并机总台数
				LcdUserSet9=0;

			WorkModeDx(2);
			if(sLcdUserSet.bit.bUserSetCoruscate==1)
			{
			      bLcdBuffer1[1] |= freqdata0[LcdUserSet9]<<8;	
	          	  bLcdBuffer1[0] |= freqdata0[LcdUserSet9]>>8;
			}
			else
			{
				bLcdBuffer1[0]&=0xFFF8;
				bLcdBuffer1[1]&=0x0fff;
			}
			VoltageDx(LcdUserSet7);
			bLcdBuffer1[2] |= freqdata10[LcdUserSet8];
			bLcdBuffer1[1] &=0xff10;
	        bLcdBuffer1[1] &=0xfdff;	
			bLcdBuffer1[1] |=0x0040;
			bLcdBuffer2[0] |=0x1032;
			bLcdBuffer2[3] |=0x0004;
			bLcdBuffer2[4] |=0x4100;
			bLcdBuffer1[3] |=0x0644;
			break;
		case 0x0B:
			LcdUserSetRow++;
				
			sLcdUserSet.bit.bUserSetMode=0;
			
			sLcdUserSet.bit.bUserDataLoadOut=1;
			break;
		default:
			break;
		}
	sLcdUserSet.bit.bUserLongSet=0;
	sLcdUserSet.bit.bUserSetEnter=0;
	sLcdUserSet.bit.bUserSetDown=0;
	sLcdUserSet.bit.bUserSetUp=0;
}


void vLCD_Page_Analyse(uint16_t Page)
{
	uint16_t Temp,Temp1,Temp2;
	
	switch(Page)
	{
		case 0x00:	// 默认主页面

			WorkModeDx(sWorkMode.bit.bRuningMode);	//ECO or NOR						
			bLcdBuffer2[0] |= 0xDCB0;				//显示cod
			bLcdBuffer2[4] |= 0x8D00;	
			AlarmDx(LcdSysStateCode);				//运行模式码			
			break;
			
		case 0x01:	// 输入电压与频率
			if(sRecAuxState.bit.bNoMains == 0)
			{
				Temp =(((uint32_t )VinARmsF.DW.HWord+5)*410)>>12;
				VoltageDx(Temp);									//输入电压显示
				Temp = (((uint32_t )VinFreqFH.DW.HWord+5) * 410)>>12;
				FreqDx(Temp);										//输入频率显示
			}
			else
			{
				VoltageDx(0);								
				FreqDx(0);									
			}

			// 单位显示
			bLcdBuffer1[0] |= 0x0200;   // Hz
			bLcdBuffer1[2] |= 0x0008;   // VAC
			bLcdBuffer1[3] |= 0x0001;	// INPUT
			break;	

		case 0x02:	// 电池电压、容量


			FreqDx(VbatPFH.DW.HWord);			// 电池电压
			BattCapacityDx(BatPercentC*10);		//电池后备容量

			bLcdBuffer1[0] |= 0x2020;	//  电池符号及电压单位 V
			bLcdBuffer1[3] |= 0x0100;	//  BATTERY	
			break;

		case 0x03:	// 输出电压与频率

			Temp1 = VOutRmsF.DW.HWord;
			if(Temp1 <= 800)
				Temp1 = 0;
			Temp2 = (((uint32_t )VOutPutVoltFactor * Temp1>>12) + 5 )/10;

			VoltageDx(Temp2);						//输出电压显示
			Temp =(((uint32_t )VOutFreq+5)*410)>>12;
			if(Temp1 == 0) Temp = 0;
			FreqDx(Temp);							//输出频率显示
			bLcdBuffer1[2] |= 0x0009;	// VAC    OUTPUT
			bLcdBuffer1[0] |= 0x0200;   //  Hz
			break;

		case 0x04:	// 负载功率显示

			if( (OutCapacity >205)&&(OutActivePower>180))  // 视在功率大于5%
			//if(1) 
			{
	
				{
					// 有功功率显示
		 			Temp =((uint32_t )OutActivePower * RatingCapacity* 1000 + 2048)>>12;  //加0.5W， 四舍五入
		 			if(Temp < 1000)
		 			{
						VoltageDx(Temp);		

						// 单位显示
						bLcdBuffer1[0] |= 0x0800 ;  // W  
					}
					else 
					{
						Temp =((uint32_t )OutActivePower * RatingCapacity * 10)>>12;
						bLcdBuffer1[0] |= 0x8800 ;  // KW  
						VoltageDx(Temp);		
						
						if(Temp<10)// 显示零
						{
							bLcdBuffer2[0] |= 0x1013;
							bLcdBuffer2[3] |= 0x0002;
							bLcdBuffer2[4] |= 0x0100;	
						}

						bLcdBuffer2[0] |= 0x0100;
					}

					//无功功率显示
					Temp = ((uint32_t )OutCapacity * RatingCapacity * 1000 + 2048)>>12;	
					if(Temp < 1000)
					{
						FreqDx(Temp);			//视在功率	
						bLcdBuffer1[0] |= 0x0030 ;  //  VA
						bLcdBuffer1[1] &= 0xFDFF;	//视在功率DP2 不显示
					}
					else
					{
						Temp = ((uint32_t )OutCapacity * RatingCapacity *10)>>12;	
						FreqDx(Temp);				//视在功率
						bLcdBuffer1[0] |= 0x0070 ;  //  KVA
					}


					//负载率框格显示
					Temp = ((uint32_t )LoadPercent * 1000)>>12;				
					LoadCapacityDx(Temp);	//A相负载率，框格显示
					bLcdBuffer1[1] |= 0x0010;  // LOAD
					
				}
				
			}
			else							// 负载率小于5% 不显示
			{				
				bLcdBuffer2[0] |= 0xC4C8;   //有功功率，显示0				
				bLcdBuffer1[0] |= 0x0005;   //视在功率，显示0
				bLcdBuffer1[1] |= 0xF000; 			
				LoadCapacityDx(0);			//负载率
				// 单位显示
				bLcdBuffer1[0] |= 0x0830;	// W  VA
				bLcdBuffer1[1] |= 0x0010;	// LOAD
			}
			break;

		case 0x05:	//  机内温度和环境温度显示
			
			VoltageDx(TempINVFH);		//逆变器温度( PFC与INV接同一个散热器 )
									
			FreqDx(TempInsideFH);
			
			bLcdBuffer1[1] &= 0xFDFF;	//视在功率DP2 不显示
			bLcdBuffer1[0] |= 0x0080;		// ℃
			bLcdBuffer1[1] |= 0x0100;		// TEMP
			break;
	
		case 0x06:  //软件版本和机型信息
		
			//第一行显示VER(UER)
			bLcdBuffer2[1] |= 0x18DD;
			bLcdBuffer2[2] |= 0x8049;
			bLcdBuffer2[3] |= 0XE800;					

			//显示版本
			//VoltageDx((SoftVersion1&0xFF)*10+(SoftVersion3&0x0F));		

			Temp = (SoftVersion1&0xFF);
			VoltageDx(Temp);
			if(Temp < 100)			// 百位显示0
			{
				bLcdBuffer2[3] |= voltagedata100[0] >> 8;	// T42  T48  T53
				bLcdBuffer2[4] |= voltagedata100[0] << 8;	// T41  T46  T52
			} 
			if(Temp < 10)			// 十位显示0
			{
				bLcdBuffer2[0] |= 0x1013;
				bLcdBuffer2[3] |= 0x0002;
				bLcdBuffer2[4] |= 0x0100;	
			} 

			//显示机型容量
			if((SCIUpsRating<1)||(SCIUpsRating>250))
			{
			      FreqDx(RatingCapacity*10);
			}
			else
			{
			    FreqDx(SCIUpsRating);		
			}
			bLcdBuffer1[0] |= 0x0070;	//KVA
			break;
		
		case 0x07:	// 告警信息
		
			LCDAlarmCnt ++;		//200ms加一
			Temp = LCDAlarmCnt >> 2;
				
			if(sCommandSignal.bit.bInvOnInvalid)
				AlarmDx(ALL_ALARM_NUM);			//最后一个为开机无效
			else
			{
				//如果显示完一周或者目前没有故障告警显示则返回第一条显示
				if((LCDAlarmCnt > (4*ALARM_RECORD_NUM-1)) || (AlarmResult[Temp] > ALL_ALARM_NUM))
				{
					LCDAlarmCnt = 0;
					LcdSysAlarmCode = AlarmResult[0];
				}
				else
					LcdSysAlarmCode = AlarmResult[Temp];

				AlarmDx(LcdSysAlarmCode);		//报警码
			}
	
			bLcdBuffer2[0] |= 0xDCB0;			//显示cod
			bLcdBuffer2[4] |= 0x8D00;	

			bLcdBuffer1[0] |= 0x0100;	// X33   告警感叹号

			
			if(sLcdFlag.bit.bInvNoSwFlg)	//逆变1分钟未供电
			{
				if(sRecState.bit.bRecReady)  //整流开启完毕
				{
					if(sInvOn.bit.bSumOnOff)
					{
						bLcdBuffer2[5] |= 0x00B7;	//小竖条T22/23及V形T21/27倒V形T19/25合成星形

						if(sInvState.bit.bInvReady == 0)		//逆变未待机
						{
							bLcdBuffer1[3] |= 0x0200;
						}
			                    if(sInvRunState.bit.bBpEmergency == 0) 
			                    {
			                          bLcdBuffer1[3] |= 0x0010;  //旁路异常	
			                    }
					
						//旁路空开断	bLcdBuffer1[3] |= 0x0002;
		   				if(sInvState.bit.bInvStage != 2) 
		   				{
		   				      bLcdBuffer1[2] |= 0x0002;  //逆变软启动未完毕
		   				}
		   				if(sInvState.bit.bSystemUnlock_B)
		   				{
		   				      bLcdBuffer1[3] |= 0x0400;  //系统未锁旁路
		   				}
		   				if(sInvState.bit.bPhaseLock == 0)
		   				{
		   				      bLcdBuffer1[3] |= 0x0020;  //逆变未锁定相位
		   				}
		   				if(sInvState.bit.bAmpLock == 0)
		   				{
		   				      bLcdBuffer1[3] |= 0x2000;  //逆变未锁定幅值
		   				}
		   				if(sInvAuxState.bit.bDCReady == 0)
		   				{
		   				      bLcdBuffer1[3] |= 0x0040;  //直流分量不正常
		   				}
		   				//if(sInvState.bit.bMasterSYN == 0)
		   				//{
		   				//      bLcdBuffer1[3] |= 0x4000;  //与主机不同步
		   				//}
		   				//if(0)
		   				//{
		   				//      bLcdBuffer1[3] |= 0x0008;  //输出空开合
		   				//}
		   				if((sBreakState.bit.bMaintenceBreaker))
		   				{
		   				      bLcdBuffer1[3] |= 0x0800;  //维修空开断开
		   				} 
		   			
					}
					else	//逆变未开机
					{
						if(SecondCount & 0x02)
						{
							bLcdBuffer2[5] |= 0x0005;	//显示倒V形T19/25及
						
							bLcdBuffer1[3] |= (sInvOff.all & 0xfefe);	//0x0101两段不在指定位置
							
							if(sInvOff.bit.bOperateFault)
							{
				   				bLcdBuffer1[2] |= 0x0002;  //操作故障关机
							}
							if(sInvOff.bit.bInvBrigeShort)
							{
				   				bLcdBuffer1[2] |= 0x0004;  //逆变桥臂直通关机
							}
						}
						else
						{
							bLcdBuffer2[5] |= 0x0002;		//小竖条T22

						//0x0101两段不在指定位置,BIT8为空只需显示BIT0
							bLcdBuffer1[3] |= (sInvOn.all & 0x06fe);
						
							
						}
					}
				}
				else	//整流未开启完毕
				{
					bLcdBuffer1[3] |= sRecOnOff.all & 0xfefe;	//0x0101两段不在指定位置
					
					if(sRecOnOff.bit.bRecFaultOff)
					{
		   				bLcdBuffer1[2] |= 0x0002;  //整流器故障关机
					}
					if(sRecOnOff.bit.bManualOff)
					{
		   				bLcdBuffer1[2] |= 0x0004;  //电池下手动关机
					}
				}
			}
			break;



		case 0x08:	// 正负母线电压

			Temp = ((uint32_t )VoltBUSPFH.DW.HWord*410)>>12;
			VoltageDx(Temp);
			Temp = ((uint32_t )VoltBUSNFH.DW.HWord*410)>>12;
			FreqDx(Temp);	
			
			bLcdBuffer1[1] &= ~0x0200;		// 清DP2
			bLcdBuffer1[0] |= 0x4020;		// VDC  V

			bLcdBuffer1[3] |= 0x4040;	//  -
			bLcdBuffer2[5] |= 0x0062;   // +
			bLcdBuffer2[6] |= 0x1000;
			
			break;

		default:
			break;
	}
}


void vLCD_Ram_Write()
{
	int16_t TempA;
//	GPIO_InitTypeDef GPIO_InitStructure;  
	if(sLcdFlag.bit.bRamFlag)
	{
		if(sLcdFlag.bit.bCS1Flag)
		{
			M_1621_2_CS_HIGH;	
			if(sLcdFlag.bit.bCS1AddrFlag)
			{
			    	M_1621_1_CS_HIGH;
				
				s1621_CLK_DELAY();
				M_1621_1_CS_LOW;
				s1621_Success_Write();
				LCDTxTime = InterruptCount;
				LCDDataSendCnt =0;
				sLcdFlag.bit.bCS1DataFlag = 1;
				sLcdFlag.bit.bCS1AddrFlag = 0;
			}
			else if(sLcdFlag.bit.bCS1DataFlag)
			{
				TempA = InterruptCount  - LCDTxTime;
				if(TempA <0)
					TempA += 18000;
				if(TempA >= 2)
				{
					if(LCDDataSendCnt==0)
					{	
						sWrite_1621_RAM(bLcdBuffer1[0]);
						LCDDataSendCnt++;
					}
					else if(LCDDataSendCnt==1)
					{
						sWrite_1621_RAM(bLcdBuffer1[1]);
						LCDDataSendCnt++;
					}
					else if(LCDDataSendCnt==2)
					{
						sWrite_1621_RAM(bLcdBuffer1[2]);
						LCDDataSendCnt++;
					}
					else if(LCDDataSendCnt==3)
					{
						sWrite_1621_RAM(bLcdBuffer1[3]);

						sLcdFlag.bit.bCS1DataFlag = 0;
						LCDTxTime = InterruptCount;
						LCDDataSendCnt=0;
					}
				}
			}
			else
			{
				TempA = InterruptCount  - LCDTxTime;
				if(TempA <0)
					TempA += 18000;

				if(TempA >= 8)
				{
					sLcdFlag.bit.bCS1Flag = 0;
					M_1621_1_CS_HIGH;
				}				
			}
		}
		else if(sLcdFlag.bit.bCS2Flag)
		{
			M_1621_1_CS_HIGH;
				
			if(sLcdFlag.bit.bCS2AddrFlag)
			{		
				M_1621_2_CS_HIGH;	
				SPI_Cmd(SPI2, DISABLE);                          									 //结构体定义

				//GPIO_InitStructure.GPIO_Pin = hoLCD_RW;
				//GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;		// 推挽输出
				//GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		//口线翻转速度为50MHz
				//GPIO_Init(GPIOB, &GPIO_InitStructure);
				//GPIO_InitStructure.GPIO_Pin = hoLCD_DATA;
				//GPIO_Init(GPIOB, &GPIO_InitStructure);
				
				s1621_CLK_DELAY();
				M_1621_2_CS_LOW;
				s1621_Success_Write();
				LCDTxTime = InterruptCount;
				sLcdFlag.bit.bCS2DataFlag = 1;
				sLcdFlag.bit.bCS2AddrFlag = 0;	
                		LCDDataSendCnt=0;				
			}
			else if(sLcdFlag.bit.bCS2DataFlag)
			{
				TempA = InterruptCount  - LCDTxTime;
				if(TempA <0)
					TempA += 18000;
				if(TempA >= 2)
				{
							
					//if(SPI_I2S_GetFlagStatus(SPI2, SPI_I2S_FLAG_RXNE) == SET)
				//	{
					//	LCDRead = SPI_I2S_ReceiveData(SPI2);
                        if(LCDDataSendCnt==0)
						{
							sWrite_1621_RAM(bLcdBuffer2[0]);
							LCDDataSendCnt++;
						}
						else if(LCDDataSendCnt==1)
						{
						    //SPI_I2S_SendData(SPI2, bLcdBuffer2[1]);
							sWrite_1621_RAM(bLcdBuffer2[1]);
							LCDDataSendCnt++;
						}
						else if(LCDDataSendCnt==2)
						{
						   // SPI_I2S_SendData(SPI2, bLcdBuffer2[2]);
							sWrite_1621_RAM(bLcdBuffer2[2]);
							LCDDataSendCnt++;
						}
						else if(LCDDataSendCnt==3)
						{
						    //SPI_I2S_SendData(SPI2, bLcdBuffer2[3]);
							sWrite_1621_RAM(bLcdBuffer2[3]);
							LCDDataSendCnt++;
						}
						else if(LCDDataSendCnt==4)
						{
						   // SPI_I2S_SendData(SPI2, bLcdBuffer2[4]);
							sWrite_1621_RAM(bLcdBuffer2[4]);
							LCDDataSendCnt++;
						}
						else if(LCDDataSendCnt==5)
						{
						    //SPI_I2S_SendData(SPI2, bLcdBuffer2[5]);
							sWrite_1621_RAM(bLcdBuffer2[5]);
							LCDDataSendCnt++;
						}
						else if(LCDDataSendCnt==6)
						{
						    //SPI_I2S_SendData(SPI2, bLcdBuffer2[6]);
							sWrite_1621_RAM(bLcdBuffer2[6]);
						    sLcdFlag.bit.bCS2DataFlag = 0;
						    LCDTxTime = InterruptCount;
							LCDDataSendCnt=0;
						}
					//}
				}
			}
			else
			{
				TempA = InterruptCount  - LCDTxTime;
				if(TempA <0)
					TempA += 18000;

				if(TempA >= 12)
				{
					sLcdFlag.bit.bCS2Flag = 0;
					M_1621_2_CS_HIGH;
				}

			}
		}

		if(sLcdFlag.bit.bCS1Flag == 0 && sLcdFlag.bit.bCS2Flag == 0)
			sLcdFlag.bit.bRamFlag = 0;	
	}
	
}
 /*********************************************************************
函数名:LCD_ResetB()
输入输出变量:
函数作用:硬件复位处理
**********************************************************************/



//--------------------------------------------------------------------------
// Name: sInit_1621
//--------------------------------------------------------------------------
void lcd_init(void)
{
	int i;
       GPIO_InitTypeDef GPIO_InitStructure;   

	//IO输出配置
	GPIO_InitStructure.GPIO_Pin = hoLCD_RW;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;		// 推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		//口线翻转速度为50MHz
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	GPIO_InitStructure.GPIO_Pin = hoLCD_DATA;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	M_1621_1_CS_HIGH;
	M_1621_2_CS_HIGH;
	M_1621_WR_HIGH;
	M_1621_DATA_HIGH;	
	LCD_RESET_HIGH;
	
	s1621_CLK_DELAY();
	
	sWrite_1621_COMMAND(0,0x29);    // 4 comm

	sWrite_1621_COMMAND(0,0x03);    // Turn On LCD

 	sWrite_1621_COMMAND(0,0x01);    // Enable System


	M_1621_1_CS_HIGH;	
	M_1621_2_CS_HIGH;
	M_1621_WR_HIGH;
	M_1621_DATA_HIGH;
	s1621_CLK_DELAY();

  	sWrite_1621_COMMAND(1,0x29);    // 4 comm

  	sWrite_1621_COMMAND(1,0x03);    // Turn On LCD

 	sWrite_1621_COMMAND(1,0x01);    // Enable System

   	 M_1621_1_CS_HIGH;	
	M_1621_2_CS_HIGH;
	for(i=0;i<4;i++)				//清缓冲区数据
		bLcdBuffer1[i] = 0;	
	for(i=0;i<7;i++)
		bLcdBuffer2[i] = 0;

	sLcdFlag.all |= 0x007F;
        Side_temp=0;
	LCD_BLA_OFF;
		
}

void vLCD_Parse()
{
	int i;
	
	for(i=0;i<4;i++)				//清缓冲区数据
		bLcdBuffer1[i] = 0;	
	for(i=0;i<7;i++)
		bLcdBuffer2[i] = 0;

	WorkCodeDx();

	BattStateDx();	

	vLCD_LED_DX();
}

void vLCD_Case()
{
	if(sLcdUserSet.bit.bUserSetMode==0)
		LCD_Page_Dx();
	
	LCD_UserSetting();	
	
	AlarmCodeDX();

	BuzzControl();
	
	if(LCDRfreshCnt>=200)
	{
		sLcdFlag.all |= 0x007F;
		LCDRfreshCnt = 0;
		if((sInvRunState.bit.bBpInvSupply != 2)&&(sWorkMode.bit.bRuningMode !=1) 	)	//逆变未供电
		{
			if(InvNoSwCnt >= 600)	// 2分钟
				sLcdFlag.bit.bInvNoSwFlg = 1;
			else
				InvNoSwCnt ++;
		}
		else
		{
			InvNoSwCnt = 0;
			sLcdFlag.bit.bInvNoSwFlg = 0;
		}
		if(sLcdUserSet.bit.bUserSetMode==1)	
		{
			if(sLcdUserSet.bit.bUserDataLoadIn==1)
				LCDUserSetLoadData();

			vLCD_LED_DX();
			
			LCD_BLA_ON;
			
			vLCD_UserSetPage(LcdUserSetRow);
			
			if(sLcdUserSet.bit.bUserDataLoadOut==1)
				LCDUserSetLoadData();
		}
		else
		{
			vLCD_Parse();
			vLCD_Page_Analyse(LCDPage);
		}
	}
	else if(sLogicState.bit.b1ms)
		LCDRfreshCnt ++;

	vLCD_Ram_Write();
	
}


