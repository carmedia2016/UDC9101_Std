
/***************************************************************
函数名:Test_PWMInit()
描  述:单板测试模式PWM初始化
***************************************************************/
void Test_PWMInit(void)
{
       if(sRecAuxState.bit.bSysPowered == 0)
	{/* wlm
		   EPwm1Regs.TZSEL.all 			= 0X0100;
		   EPwm1Regs.TZCTL.all 			= EPWM1_TZCTL_INIT;
		   EPwm1Regs.TZEINT.all      		= EPWM1_TZEINT_INIT;
		   EPwm1Regs.TZFRC.all     		= EPWM1_TZFRC_INIT;
		   EPwm2Regs.TZSEL.all 			= 0x0400;
		   EPwm2Regs.TZCTL.all 			= EPWM2_TZCTL_INIT;
		   EPwm2Regs.TZEINT.all      		= EPWM2_TZEINT_INIT;
		   EPwm2Regs.TZFRC.all     		= EPWM2_TZFRC_INIT;
		ENABLE_ACPFC_ALL_PWM();
		EPwm3Regs.DBRED = 160;		//死区时间为1.6us
		EPwm3Regs.DBFED = 160;
			
		ENABLE_INV_GH_PWM();
		ENABLE_INV_GB_PWM();
		
		ENABLE_CHG_P_PWM();
		ENABLE_CHG_N_PWM();
		ENABLE_MASTER_SYN_PWM();
	
		EPwm1Regs.CMPA.half.CMPA = HALF_PR_18K;
		EPwm1Regs.CMPB = HALF_PR_18K;
		EPwm2Regs.CMPA.half.CMPA = HALF_PR_18K;
		EPwm2Regs.CMPB = HALF_PR_18K;
		EPwm3Regs.CMPA.half.CMPA = HALF_PR_18K;
		EPwm3Regs.CMPB = HALF_PR_18K;
		EPwm4Regs.CMPA.half.CMPA = PR_36K;

               EPwm6Regs.CMPA.half.CMPA = EPWM6_TIMER_TBPRD/2;
		sRecAuxState.bit.bSysPowered =1;
          */
	}
	 
}

/***************************************************************
函数名:Test_ScrAction()
描  述:开关及继电器动作函数
***************************************************************/
void Test_ScrActionCase(void )
{
	if(sLogicState.bit.b20ms)
		TestSCRCnt++;
	if(TestSCRCnt>100) TestSCRCnt=1;
	if((TestSCRCnt<50))
	{ 
//	       sSpiIODataOutput.bit.bACSoft =0; 
		   
//		sSpiIODataOutput.bit.bRlyBp = 0 ;						//旁路继电器

	//	sSpiIODataOutput.bit.bBpSTS =0;						//旁路晶闸管
		
	//	sSpiIODataOutput.bit.bInvSTS =0;						//逆变晶闸管

//		sSpiIODataOutput.bit.bRlyInv =0;							//逆变继电器

	//	sSpiIODataOutput.bit.bBatSTS =0;	   //电池STS

	//	sSpiIODataOutput.bit.bPowerRly =0;	//辅助电源
		
		GPIO_ResetBits(GPIOD,GPIO_Pin_8); 

//		sSpiIODataOutput.bit.bBatSoftStart =0; //电池冷启动
	}
	else
	{
//		    sSpiIODataOutput.bit.bACSoft =1; 
		   
//		sSpiIODataOutput.bit.bRlyBp = 1 ;						//旁路继电器

	//	sSpiIODataOutput.bit.bBpSTS =1;						//旁路晶闸管
		
	//	sSpiIODataOutput.bit.bInvSTS =1;						//逆变晶闸管

//		sSpiIODataOutput.bit.bRlyInv =1;							//逆变继电器

	//	sSpiIODataOutput.bit.bBatSTS =1;	   //电池STS

//		sSpiIODataOutput.bit.bPowerRly =1;	//辅助电源
		
		GPIO_SetBits(GPIOD,GPIO_Pin_8);

//		sSpiIODataOutput.bit.bBatSoftStart =1; //电池冷启动
	}
}


/***************************************************************
函数名:Test_PFCCase()
描  述:单板测试模式PFC动作函数
***************************************************************/

void Test_BZCase(void)
{

	if(sLogicState.bit.b20ms)
		TestPWMCnt++;
	if(TestPWMCnt%2==0)
	{
		ALARM_ON();
	}
	else if(TestPWMCnt%2==1)
	{
		ALARM_OFF();
	}	
}
/***************************************************************
函数名:vTest_SwActionNumber()
描  述:输入开关动作编码函数
***************************************************************/
uint16_t vTest_SwActionNumber()
{
	uint16_t	Temp=0;
        /*
	 if((EPwm1Regs.TZFLG.bit.OST))	 			//PFC过流
	 {
		Temp = 14;
		EPwm1Regs.TZCLR.all = 0x04;
	}
	else if(EPwm2Regs.TZFLG.bit.OST)		// 充电电感过流	 
	{
		Temp = 10;
		EPwm2Regs.TZCLR.all = 0x04;
	}
	else if(EPwm3Regs.TZFLG.bit.OST)		//Inv过流	 
		Temp = 12;
	else if(IfGPIO_SwitchOn()==SET)		//SW_On信号
		Temp = 4;
	else if(sSpiIOInputFinal.bit.bFanFault==0)		//风扇故障
		Temp = 5;
	else if(GPIO_ReadOutputDataBit(GPIOE,GPIO_Pin_10)==SET)			//EPO
		Temp = 6;
	else if(sSpiIOInputFinal.bit.bMaintenceAuxSW == 0)	//维修空开
		Temp = 9;
	else if(sSpiIOInputFinal.bit.bPowerOk == 0)		//Power_OK
		Temp = 11;
	else Temp = 0;
        */
	return Temp;
}
/***************************************************************
函数名:vTest_Mode()
描  述:单板测试模式
***************************************************************/
void vDSP_BoardTest(void)
{
	Test_PWMInit();

	Test_BZCase();											//PFC 20ms发波一个桥臂

	Test_ScrActionCase();										//继电器动作函数

	
	vSciACase();

	vSciBCase();
			
       vFlash_Case();
	   
	//vMonitor_Case();
       sRecState.bit.bRecSource =1;  //计算输入电流用
	vMonitorData_Cal();
	
	//vExtState_Case();
//
	vOverLoad_Case();
	
	//vFault_Check();		

	vAnalog_Flag();
}


