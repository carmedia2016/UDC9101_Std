/*=====================================================*/
//函 数 名:IPRG_DATA1_PREDEAL(void)
//功能描述:第一组数据定标处理
//输入变量:空
//输出变量:空
/*=====================================================*/
//#pragma CODE_SECTION(IPRG_DATA1_PREDEAL, "ramfuncs");//将IPRG_DATA1_PREDEAL指定到ramfuncs段
void  IPRG_DATA1_PREDEAL(void)
{
	//采样值        
	IaInPSample = (int16_t)Adc2Mirror.ADCRESULT0  - IaInPZero;	
	
	ILSample 	= Adc1Mirror.ADCRESULT3 - 2048;//ILBias;			
	VInvSample  = Adc1Mirror.ADCRESULT5 - 2048;			
	VinASample1 = (int16_t)Adc1Mirror.ADCRESULT4  - 2048;		
	VbatPSample = Adc1Mirror.ADCRESULT7;						
	VoltBUSPSample 	= (int16_t)Adc1Mirror.ADCRESULT10;			
	VoltBUSNSample 	= (int16_t)Adc1Mirror.ADCRESULT11;		
	IOutSample  = (int16_t)Adc1Mirror.ADCRESULT3 - 2048;//ILBias;	//    //和电感电流共用	
	VInvDCSample = Adc1Mirror.ADCRESULT2 - VInvDCBias;	
	
	VbatPRated = ((int32_t)VbatPSample * VbatPScale) >> 15;

	IchgPRated   = ((int32_t)IchgPSample * IchgScale)>>9;   //  
	IchgPF.s32 = Int_Signal_Filte(IchgPRated,IchgPF,12);  // 14

	

	VinARated = ((int32_t)(VinASample1 +VinASample2)* VinAScale)>>13;
	VinARatedAC = VinARated - VinARatedAvg;		//A相输入电压定标值-A相输入电压直流部分	
	//母线电压采样值定标处理
	if(VoltBUSPSample > 0)	VoltBusPRated = ((int32_t)VoltBUSPSample * VBUSPScale)>>12;
	else	VoltBusPRated = 0;
	VoltBUSPF.s32 = Int_Signal_Filte(VoltBusPRated,VoltBUSPF,14);
	VoltBUSPFH.s32 = Int_Signal_Filte(VoltBusPRated,VoltBUSPFH,8);
	

	if(VoltBUSNSample > 0)	VoltBusNRated = ((uint32_t )VoltBUSNSample * VBUSNScale)>>12;
	else	VoltBusNRated = 0;
	VoltBUSNF.s32 = Int_Signal_Filte(VoltBusNRated,VoltBUSNF,14);	
	VoltBUSNFH.s32 = Int_Signal_Filte(VoltBusNRated,VoltBUSNFH,8);
		
	//电流采样值定标处理
	if(sRecState.bit.bRecSource == 1)
	{
		if(VinARatedAC > 0)
		{
			IaInPRated = ((int32_t)IaInPSample * IMainsScale)>>12;
			IaInNRated = 0;
		}
		else
		{
			IaInNSample = -IaInPSample;
			IaInNRated = ((int32_t)IaInNSample * IMainsScale)>>12;
			IaInPRated = 0;
		}
	}
	else
	{
		IaInPRated = ((int32_t)IaInPSample * IMainsScale)>>12;
//		IaInNRated = ((int32_t)IaInNSample * IMainsScale)>>12;
	}
	VbatPF.s32 = Int_Signal_Filte(VbatPRated,VbatPF,14);
	VbatPFH.s32 = Int_Signal_Filte(VbatPRated,VbatPFH,8);	
	VinARatedACF.s32 = Int_Signal_Filte(VinARatedAC,VinARatedACF,14);
}
/*=====================================================*/
//函 数 名:IPRG_PHAS_FREQ(void)
//功能描述:PFC输入相位/频率计算
//输入变量:空
//输出变量:空
/*=====================================================*/
//#pragma CODE_SECTION(IPRG_PHAS_FREQ, "ramfuncs");

void  IPRG_PHAS_FREQ()
{
	int32_t   TempA;

	TempA = 1800000;			//1800000=5000*360
	FreqMainsCnt ++;
	sACVoltLockState.bit.bMainsACross = 0;

	if((VinARatedACF.DW.HWord >= 0)&&(VinA18KOld < 0)&&(FreqMainsCnt > 240))
	{
		if((VmainPhaseAPosition.DW.HWord < 137)||(VmainPhaseAPosition.DW.HWord > 3959))	//12度
 		{
			FreqMainsNum = FreqMainsCnt;
		}
		else		//考虑相差较大，快速调整
		{
			if(abs(FreqMainsCnt - FreqMainsNum) > 10)		//如果有突变则要加三次确认
			{
				sACVoltLockState.bit.bJumpPreJudge = 1;
				FreqJumpPCnt = 0;
				MainsNumDiff = FreqMainsCnt - FreqMainsNum;
			
				/*FreqJumpCnt ++;

				if(FreqJumpCnt >= 3)
				{
					VmainPhaseAPosition.all = 0;
					FreqMainsNum = FreqMainsCnt;
				}*/
			}
			else
			{
				VmainPhaseAPosition.all = 0;
				FreqMainsNum = FreqMainsCnt;
				//FreqJumpCnt = 0;
				FreqJumpPCnt = 0;
			}
		}

		sACVoltLockState.bit.bMainsACross = 1;
		VinFreq = TempA / FreqMainsNum;
		FreqMainsCnt = 0;

		/*if(FreqJumpCnt >= 3)
		{
			FreqJumpCnt = 0;
			VinFreqFH.DW.HWord = VinFreq;
		}*/
//********锁频运算**********
//直接用频率滤波值做步长标准值。
		VmainStandartStep = ((int32_t)VinFreqFH.DW.HWord * 19089) >> 13;	//19089*5000/8192=11651	11651*360=2^22
//********锁相运算**********
		if(abs(VmainPLLIntgCos.DW.HWord) > 18)			//如果是1018则相差90，则17.7对应1度
			VmainDeltaStep = VmainPLLIntgCos.DW.HWord << 1; 		//调节量19089对应360度，则530对应10度
		else
			VmainDeltaStep = 0;

		//VmainDeltaStep = VmainPLLIntgCos.DW.HWord <<1; 

		VmainPLLIntgCos.all = 0;

		if(VmainDeltaStep > 530)
			VmainDeltaStep = 530;
		else if(VmainDeltaStep < -530)
			VmainDeltaStep = -530;

		VmainExcuteStep = VmainStandartStep + VmainDeltaStep;		//VmainDeltaStep为正锁相滞后，为负锁相超前
	}
	else if(sACVoltLockState.bit.bJumpPreJudge)		//跳变预判断
	{
		if(VinARatedACF.DW.HWord >= 0)
			FreqJumpPCnt ++;

		if(FreqMainsCnt == 8)
		{
			if(FreqJumpPCnt >= 7)		//预判跳变过零后确实8次有7次都是正电压说明真实过零了
			{
				FreqMainsNum += MainsNumDiff;
				VinFreq = TempA / FreqMainsNum;
				//VinFreqFH.DW.HWord = VinFreq;			//先不改滤波频率以免误判频率异常
				VmainStandartStep = ((int32_t)VinFreq * 19089) >> 13;
				VmainExcuteStep = VmainStandartStep;
				VmainPhaseAPosition.all = (uint32_t )VmainStandartStep << 9;	//左移6位再加8个步进周期故为左移9位
			}
			
			sACVoltLockState.bit.bJumpPreJudge = 0;
			FreqJumpPCnt = 0;
		}
	}
	
	VinA18KOld = VinARatedACF.DW.HWord;

//	VmainPLLIntgSin.all += ((PFCSinRefA * VinARatedAC)>>6);
	VmainPLLIntgCos.s32 += (((int32_t)PFCCosRefA * VinARatedAC)>>8);			//积分值为正锁相滞后，为负锁相超前
	VmainPhaseAPosition.all += ((uint32_t )VmainExcuteStep << 6);					//按360度定标为Q22对应移6位为Q28

	if(VmainPhaseAPosition.DW.HWord > 4096)
		//VmainPhaseAPosition.DW.HWord -= 4096;// 电池模式 死机，数组越界
		VmainPhaseAPosition.DW.HWord  %= 4096;
	else if(VmainPhaseAPosition.DW.HWord < 0)
		VmainPhaseAPosition.DW.HWord = 0;
		


	if(VmainPhaseAPosition.DW.HWord < 2048)
	{
		if(VmainPhaseAPosition.DW.HWord < 1024)
		{
			PFCSinRefA = SINTAB[VmainPhaseAPosition.DW.HWord];
			PFCCosRefA = SINTAB[1024 - VmainPhaseAPosition.DW.HWord];
		}
		else
		{
			PFCSinRefA = SINTAB[2048 - VmainPhaseAPosition.DW.HWord];
			PFCCosRefA = - SINTAB[VmainPhaseAPosition.DW.HWord - 1024];
		}
	}
	else if(VmainPhaseAPosition.DW.HWord <= 4096)
	{
		if(VmainPhaseAPosition.DW.HWord < 3072)
		{
			PFCSinRefA = - SINTAB[VmainPhaseAPosition.DW.HWord - 2048];
			PFCCosRefA = - SINTAB[3072 - VmainPhaseAPosition.DW.HWord];
		}
		else
		{
			PFCSinRefA = - SINTAB[4096 - VmainPhaseAPosition.DW.HWord];
			PFCCosRefA = SINTAB[VmainPhaseAPosition.DW.HWord - 3072];
		}
	}
}



/*=====================================================*/
//函 数 名:IPRG_BUS_REG(void)
//功能描述:母线电压调节
//输入变量:空
//输出变量:空
/*=====================================================*/
//#pragma CODE_SECTION(IPRG_BUS_REG, "ramfuncs");

void  IPRG_BUS_REG(void)
{
	int32_t	LTemp;
	int16_t	Temp,Temp1,	VBusPTemp,	VBusNTemp;

	if((sRecState.bit.bRecStage == 2)
	    &&((sRecState.bit.bRecSource == 1) ||(sRecState.bit.bRecSource == 3)))
	{
		/*-----------------------------------------*/
		//正母线电压环调节
		/*-----------------------------------------*/
		VoltPBusPID.Error     = VoltPBusPID.RefValue - VoltBUSPF.DW.HWord;	//10
		VoltPBusPID.PidOut =  (((int32_t)VoltPBusPID.Error * VoltBusPID_Kp)>>12)
						   +  VoltPBusPID.SumError.DW.HWord;
		if(abs(VoltPBusPID.Error) >= 50)	
		VoltPBusPID.SumError.s32 += (((int32_t)VoltPBusPID.Error * VoltBusPID_Ki)<<4);

		/*-----------------------------------------*/
		//负母线电压环调节
		/*-----------------------------------------*/
		VoltNBusPID.Error     = VoltNBusPID.RefValue - VoltBUSNF.DW.HWord;	//10VoltBusNRated;//	
		VoltNBusPID.PidOut =  (((int32_t)VoltNBusPID.Error * VoltBusPID_Kp)>>12)
						   +  VoltNBusPID.SumError.DW.HWord;
		if(abs(VoltNBusPID.Error) >= 50)
		VoltNBusPID.SumError.s32 += (((int32_t)VoltNBusPID.Error * VoltBusPID_Ki)<<4);
		
		if(VoltBUSPF.DW.HWord <= 3400)		VBusPTemp = 3400;
		else		VBusPTemp = VoltBUSPF.DW.HWord;
		
		if(VoltBUSNF.DW.HWord <= 3400)		VBusNTemp = 3400;
		else		VBusNTemp = VoltBUSNF.DW.HWord;


		/*-----------------------------------------*/
		//A相电流环调节
		/*-----------------------------------------*/
	
		if(PFCSinRefA > 0)	//Ap_正半周
		{
			if(VoltPBusPID.PidOut > 0)
				ImianPID.Ap_Ref = ((int32_t)VoltPBusPID.PidOut * PFCSinRefA) >> 14;
			else
				ImianPID.Ap_Ref = VoltPBusPID.PidOut;

			ImianPID.Ap_LastError = ImianPID.Ap_Error;
			ImianPID.Ap_Error 	= ImianPID.Ap_Ref - IaInPRated;
			Temp = (ImianPID.Ap_Error>>1) + (ImianPID.Ap_LastError>>1);
			//Temp = ImianPID.Ap_Error ;
			ImianPID.Ap_PidOut   =((int32_t)Temp*ImianPID_KpP)>>12;
	
			if(ImianPID.Ap_PidOut > 250)
				ImianPID.Ap_PidOut=250;
			else if(ImianPID.Ap_PidOut < -980)
				ImianPID.Ap_PidOut = -980;
	
			LTemp = abs(VinARatedAC);
			VBusAFeed = PR_36K - ((LTemp * PR_36K)/VBusPTemp);
			Temp = VBusAFeed + ImianPID.Ap_PidOut;
			PFCPWMApCmpValue = Temp;
			PFCPWMAnCmpValue = 1;				//第一次赋零时会出现一个周期低电平
			Temp1 = Temp - PFCPWMApCmpValue;
				
			if((abs(Temp1) <= PFCPWMChangeLmt) || (PFCPWMApCmpValue == 1))
				PFCPWMApCmpValue = Temp;
			else
			{
				if(Temp1 > PFCPWMChangeLmt)
					PFCPWMApCmpValue += PFCPWMChangeLmt;
				else
					PFCPWMApCmpValue -= PFCPWMChangeLmt;
			}

			
			if(VinARatedAC > (VoltBUSPF.DW.HWord - 100))
			{
			      PFCPWMApCmpValue = 1;
			}
			else if((PFCPWMApCmpValue <10)&&(VoltPBusPID.PidOut > 0)) 
			{
			      PFCPWMApCmpValue = 10;
			}  
			if(PFCPWMApCmpValue > PFCPWMCmpLimit) PFCPWMApCmpValue = PFCPWMCmpLimit;
			if(PFCPWMApCmpValue < 1)  PFCPWMApCmpValue = 1;
		}
		else				//负半周
		{
			if(VoltNBusPID.PidOut > 0)
				ImianPID.An_Ref = ((int32_t)VoltNBusPID.PidOut * (-PFCSinRefA)) >> 14;
			else
				ImianPID.An_Ref = VoltNBusPID.PidOut;

			ImianPID.An_LastError = ImianPID.An_Error;
			ImianPID.An_Error 	= ImianPID.An_Ref - IaInNRated;
			Temp = (ImianPID.An_Error>>1) + (ImianPID.An_LastError>>1);
			Temp= ImianPID.An_Error;
			ImianPID.An_PidOut   =((int32_t)Temp*ImianPID_KpP)>>12;
			
			if(ImianPID.An_PidOut > 250)
				ImianPID.An_PidOut=250;
			else if(ImianPID.An_PidOut < -980)
				ImianPID.An_PidOut = -980;
	
			LTemp = abs(VinARatedAC);
			VBusAFeed = PR_36K - ((LTemp * PR_36K)/VBusNTemp);
			Temp = VBusAFeed + ImianPID.An_PidOut;
			PFCPWMApCmpValue = 1;
                     PFCPWMAnCmpValue = Temp;
			Temp1 = Temp - PFCPWMAnCmpValue;
				
			if((abs(Temp1) <= PFCPWMChangeLmt) || (PFCPWMAnCmpValue == 1))
				PFCPWMAnCmpValue = Temp;
			else
			{
				if(Temp1 > PFCPWMChangeLmt)
					PFCPWMAnCmpValue += PFCPWMChangeLmt;
				else
					PFCPWMAnCmpValue -= PFCPWMChangeLmt;
			}
			
			if((-VinARatedAC) > (VoltBUSNF.DW.HWord - 100))
			{
			      PFCPWMAnCmpValue = 1;
			}
			else if((PFCPWMAnCmpValue <10)&&(VoltNBusPID.PidOut > 0)) 
			{
			      PFCPWMAnCmpValue = 10;
			} 
			if(PFCPWMAnCmpValue > PFCPWMCmpLimit)
				PFCPWMAnCmpValue = PFCPWMCmpLimit;
			if(PFCPWMAnCmpValue < 1)
				PFCPWMAnCmpValue = 1;
		}

		//更新比较寄存器
		if((PFCOcStop==1)&&(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_6)==SET)) //发生了过流事件
		{
		         ENABLE_ACPFC_ALL_PWM();    //从新打开PFC
		         PFCOcStop =0;
		}
		if(GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_6)==RESET)
		{
		         DISABLE_ACPFC_ALL_PWM();    //低电平封锁PFC
		         PFCOcStop =1;
		}
		if(PFCSinRefA > 0)
		{
			TIM_SetCompare1(TIM3,PFCPWMApCmpValue);	
		}
		else
		{
			TIM_SetCompare1(TIM3,PFCPWMAnCmpValue);	
		}
		
	}


	// ---------------------------------------------------------------------------------
	//		DC-DC MODE        push-pull
	//---------------------------------------------------------------------------------
	
	if( (sRecState.bit.bRecSource == 2)
	    ||(sRecState.bit.bRecSource == 3)
	    ||(RecSoftCount < REC_SOFT_TIME_CNT))
	{
		BatPBusPID.Error = BatPBusPID.RefValue -(VoltBusPRated+VoltBusNRated)/2;  // (VoltBUSPF.DW.HWord + VoltBUSNF.DW.HWord)
		
		BatPBusPID.SumError.s32 += ((int32_t)BatPBusPID.Error * BatPBusPID_Ki  << 3);
		if(BatPBusPID.SumError.DW.HWord > BatPBusPID.LimitMax)	
			BatPBusPID.SumError.DW.HWord = BatPBusPID.LimitMax;
		else if(BatPBusPID.SumError.DW.HWord < BatPBusPID.LimitMin)	
			BatPBusPID.SumError.DW.HWord = BatPBusPID.LimitMin;

		BatPBusPID.PidOut =  ((int32_t)BatPBusPID.Error * BatPBusPID_Kp >> 13) +  
								BatPBusPID.SumError.DW.HWord ;//>> DCDC_SHIFT_CONST;

		Temp = (VoltBUSPF.DW.HWord + VoltBUSNF.DW.HWord)>>1;  // 2 * V2
		
		if(Temp<3000)Temp=3000;
		else if (Temp>3550) Temp = 3550;

		// 变压器变比:		53/3
		
		//VBatFeed = (int32_t)Temp*3/(53*2*VbatPFH.DW.HWord);
			
		BatPWMCmpValue = BatPBusPID.PidOut;// + VBatFeed ;
		
		if(BatPWMCmpValue > BatPWMCmpValueUpLimt)		       BatPWMCmpValue = BatPWMCmpValueUpLimt;
		else if(BatPWMCmpValue < 0)  	BatPWMCmpValue = 0;//BatPWMCmpValueDnLimt;		

		// Enable TIM4 interrupt
		if(EnablePushPullPwmCnt == 2)
		{
			 EnablePushPullPwmCnt = 0;
			 Tim4IntEnableFlag = 1;
		}

	}

}


/*=====================================================*/
//函 数 名:IPRG_REC_SAMPLE_BIAS_CAL(void)
//功能描述:电流采样直流偏差处理
//输入变量:空
//输出变量:空
/*=====================================================*/
//#pragma CODE_SECTION(IPRG_REC_SAMPLE_BIAS_CAL, "ramfuncs");

void IPRG_REC_SAMPLE_BIAS_CAL()
{
	if(sLogicState.bit.bPowerOnTimeOut == 0)
	{
		if(PowerOnDelayCnt < (POWERONDELAYTIME - 5))
		{
			IaInPZeroFilter.s32 = Int_Signal_Filte(IaInPSample,IaInPZeroFilter,6);
		}
		else
		{
			IaInPZero = IaInPZeroFilter.DW.HWord;
		}
	}
}

/*=====================================================*/
//函 数 名:IPRG_MAINS_CALC(void)
//功能描述:主路电压电流的平方和累加
//输入变量:空
//输出变量:空
/*=====================================================*/
//#pragma CODE_SECTION(IPRG_MAINS_CALC, "ramfuncs");

void  IPRG_MAINS_CALC(void)
{
	int16_t	Temp1,Temp2;

	if(sRMSCALLogic.bit.bMainsVoltCAL )
		sACVoltLockState.bit.bMainsVCycleBak = 0;
	else if(sRMSCALLogic.bit.bMainsCurrCAL )
		sACVoltLockState.bit.bMainsICycleBak = 0;	

	if((sACVoltLockState.bit.bMainsACross)||(MainsCycleCnt > 513))		//对应35Hz
		sACVoltLockState.bit.bMainsRmsCycle = 1;

	MainsCycleCnt ++;
	LoopCount ++;
	if(LoopCount > 3)
	{
		LoopCount = 1;
	}

	if( (RecSoftCount < REC_SOFT_TIME_CNT) && (RecSoftCount >= REC_SOFT_TIME_CNT - 10))	// 
	{
		if((sMainState.bit.bVoltRangeA == 4)
		   &&(sRecSystemFault.bit.bSoftStartupFault == 0))
		{
			if(  MainsCycleNum - MainsCycleCnt == 118 )  //输入继电器吸合 约6.5ms
				GPIO_InputRlyOn();
		}
	}

	if(sRecState.bit.bRecSource != 2)
	{
		
		Temp1 = ((int32_t)PFCSinRefA*BpLossStd)>>14;		//PFCSinRefA为2.14定标，BpLossStd代表旁路保护值的峰值
		Temp2 = ((int32_t)PFCSinRefA*1697)>>14;
					
		if(VinARatedAC > 0)
		{
			InputActiveSumA.s32 += ((int32_t)VinARatedAC*IaInPRated)>>4;//_IQ4mpy(VinARatedAC,IaInPRated);
			IapInSum +=((int32_t)IaInPRated*IaInPRated)>>6;// _IQ6mpy(IaInPRated,IaInPRated);
			if(FreqJumpPCnt ==0)
			{
			    BpLossIntg += ((abs(Temp1) - VinARatedAC)>>3);
			    MainsLossIntg += ((abs(Temp2) - VinARatedAC)>>3);
			}
			else
			{
			     BpLossIntg = 0;
			    MainsLossIntg = 0;
			}

		}
		else
		{
			InputActiveSumA.s32-=((int32_t)VinARatedAC*IaInNRated)>>4;//_IQ4mpy(VinARatedAC,IaInNRated);	
			IanInSum += ((int32_t)IaInNRated*IaInNRated)>>6;//_IQ6mpy(IaInNRated,IaInNRated);
			if(FreqJumpPCnt ==0)
			{
			    BpLossIntg += ((abs(Temp1) + VinARatedAC)>>3);
			    MainsLossIntg += ((abs(Temp2) + VinARatedAC)>>3);			
			}
			else
			{
			     BpLossIntg = 0;
			    MainsLossIntg = 0;
			}

		}
		VinASum += ((int32_t)VinARatedAC*VinARatedAC)>>6;//_IQ6mpy(VinARatedAC,VinARatedAC);

		if(sACVoltLockState.bit.bMainsRmsCycle)
		{
			sACVoltLockState.bit.bMainsRmsCycle = 0;
			sACVoltLockState.bit.bMainsICycleBak = 1;
			sACVoltLockState.bit.bMainsVCycleBak = 1;
		
			MainsCycleNum = MainsCycleCnt;
			IapInSumF.s32 = IapInSum;
			IanInSumF.s32 = IanInSum;
				
			VinASumF = VinASum;

			InputActiveSumAF.s32= InputActiveSumA.s32;
			
			IapInSum = 0;
			IanInSum = 0;
				
			VinASum = 0;
			MainsCycleCnt = 0;
			BpSTSOpenIngt = 0;

			InputActiveSumA.s32 = 0;
		}
	}
	else
	{
		VinASum += ((int32_t)VinARatedAC*VinARatedAC)>>6;//_IQ6mpy(VinARatedAC,VinARatedAC);

		if(sACVoltLockState.bit.bBatteryDischgCycle)		//需要电池供电时按逆变来算周期
		{
			sACVoltLockState.bit.bBatteryDischgCycle = 0;
			sACVoltLockState.bit.bMainsICycleBak = 1;
					
			IapInSumF.s32 = IapInSum;
			IanInSumF.s32 = IanInSum;
			
			IapInSum = 0;
			IanInSum = 0;
		}
		
		if(sACVoltLockState.bit.bMainsRmsCycle)
		{
			sACVoltLockState.bit.bMainsRmsCycle = 0;
			sACVoltLockState.bit.bMainsVCycleBak = 1;
		
			MainsCycleNum = MainsCycleCnt;
			VinASumF = VinASum;
			VinASum = 0;
			MainsCycleCnt = 0;
		}			

		IapInSum += IaInPRated;
		IanInSum += IaInNRated;
	}

	//if(sRecAuxState.bit.bMainRange == 0)
	//{
		VinARatedSum += VinARated;

		if(sACVoltLockState.bit.bMainsACross)
		{
			VinARatedSumF = VinARatedSum;
			VinARatedSum = 0;
		}
	//}
	/*else
	{
		VinARatedSumF = 0;
		VinARatedSum = 0;
	}*/
			
}

