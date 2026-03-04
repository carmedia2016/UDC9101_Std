/*=====================================================*/
//函 数 名:IPRG_DATA2_PREDEAL(void)
//功能描述:第二组数据定标处理
//输入变量:空
//输出变量:空
/*=====================================================*/
void IPRG_DATA2_PREDEAL(void)
{
	int16_t	Temp1;//,Temp2;
	
	IaInPSample = (int16_t)Adc2Mirror.ADCRESULT0  - IaInPZero;	
       VchgDectPSample = Adc1Mirror.ADCRESULT0;	
	IchgPSample = -(int16_t)Adc1Mirror.ADCRESULT1 + 2048;  // 放电为参考方向
	VInvSample  = Adc1Mirror.ADCRESULT5 - 2048;				
	VinASample2 = (int16_t)Adc1Mirror.ADCRESULT4  - 2048;							
	TempINV1Sample = Adc1Mirror.ADCRESULT8;					
	//TempPFC1Sample = Adc1Mirror.ADCRESULT9;					
	VOutSample  = Adc1Mirror.ADCRESULT0 - 2048;				
	TempInSideSample= Adc1Mirror.ADCRESULT6;				


	
	VInvRated   = ((int32_t)VInvSample * VInvScale)>>12;
	Temp1 = VInvRated - VInvRatedAvg;
	VInvRatedStep = 	Temp1 - VInvACRated;
	VInvACRated = Temp1;

	//采样值定标处理
	ILRated 	= ((int32_t)ILSample * ILScale)>>11;
	//ICRated = (int32_t)VInvRatedStep * 41 / 10;

	
	IOutRated   = -((IOutSample * (int32_t)IOutScale)>>11);
	
	//IOutRated = (IOutRated) + (ICRated);
	
	IOutACRated = IOutRated - IOutRatedAvg;

	
	if(sInvRunState.bit.bBpInvSupply == 2)
		IInvRated = IOutACRated;
	else
		IInvRated = 0;

	
	if(sInvRunState.bit.bBpInvSupply == 2)
	    VOutRated   = VInvRated;
	else if(sInvRunState.bit.bBpInvSupply == 1)
	    VOutRated   = (int32_t)(VinARated<<12)/VOutPutVoltFactor;
	else
	   VOutRated  =0;

	VchgDectPRated   = ((int32_t)VchgDectPSample * VchgPScale)>>15;
	VchgPFH.s32 = Int_Signal_Filte(VchgDectPRated,VchgPFH,8);
}


/*=====================================================*/
//函 数 名:IPRG_INV_PHASE(void)
//功能描述:逆变相位处理
//输入变量:空
//输出变量:空
/*=====================================================*/

void IPRG_INV_PHASE(void)
{
	int16_t Temp,TempA,TempB,TempC;

	if(sInvState.bit.bFreqTarget == 0)	//本振
	{
		if(InvStepPhaseBase.DW.HWord > InvStepPhaseStd)
			InvStepPhaseBase.s32 -= 500;		//0.59Hz/s
		else if(InvStepPhaseBase.DW.HWord < InvStepPhaseStd)
			InvStepPhaseBase.s32 += 500;		

		InvStepPhaseExct = InvStepPhaseBase.DW.HWord;			//Q22
		
		InvPhasePosition.all += ((uint32_t )InvStepPhaseExct << 6);    //Q28	
	}
	else if(sInvState.bit.bFreqTarget == 1)			//跟旁路
	{
		if(InvStepPhaseBase.DW.HWord > VmainStandartStep)
			InvStepPhaseBase.s32 -= 500;		//0.59Hz/s调节速率，11651*2^16/50Hz/18000
		else if(InvStepPhaseBase.DW.HWord < VmainStandartStep)
			InvStepPhaseBase.s32 += 500;		//0.59Hz/s调节速率，11651*2^16/50Hz/18000


		if(abs(VinvFreq - VinFreqFH.DW.HWord) <= 10)
		{
			BpInvDphase = VmainPhaseAPosition.DW.HWord - InvPhasePosition.DW.HWord - ICirInActSum.DW.HWord;
			if(BpInvDphase < 0)
				BpInvDphase += 4096;

			if(BpInvDphase > 2048)
				InvDeltaPhaseStep = -120;		//锁相速率0.64Hz/s
			else if(BpInvDphase > 0)
				InvDeltaPhaseStep = 120;
		}
		else if((sInvAuxState.bit.bMaster == 0) && (sInvState.bit.bInvStage == 3))
		{			
			if(ICirInActSum.DW.HWord > 0)
				InvDeltaPhaseStep = -120;		//锁相速率0.64Hz/s
			else if(ICirInActSum.DW.HWord < 0)
				InvDeltaPhaseStep = 120;
		}
		else
			InvDeltaPhaseStep = 0;
		
		InvStepPhaseExct = InvStepPhaseBase.DW.HWord + InvDeltaPhaseStep ;		//Q22
		InvPhasePosition.all += ((uint32_t )InvStepPhaseExct << 6);		//InvPhasePosition为Q28定标
	}		
	else
	{
		InvStepPhaseExct = InvStepPhaseBase.DW.HWord;		//Q22
		InvPhasePosition.all += ((uint32_t )InvStepPhaseExct << 6) - (ICirInActSum.s32 >> Para_Debug);		//InvPhasePosition为Q28定标
	}



	VinvFreq = ((uint32_t )InvStepPhaseBase.DW.HWord * 7031) >> 14;
	VinvFreqFH.s32 = Int_Signal_Filte(VinvFreq,VinvFreqFH,10);

	sACVoltLockState.bit.bInvCross = 0;
	
	if(InvPhasePosition.DW.HWord >= 4096)
	{
		InvPhasePosition.DW.HWord -= 4096;
		sACVoltLockState.bit.bInvCross = 1;
	}

	Temp = InvPhasePosition.DW.HWord & 0x03ff;
	TempA = SINTAB[Temp];
	TempB = SINTAB[1024 - Temp];
	TempC = InvPhasePosition.DW.HWord & 0x0c00;

	switch(TempC)
	{
		case 0:
			VInvSinRef = TempA;
			VInvCosRef = TempB;
		break;

		case 0x400:
			VInvSinRef = TempB;
			VInvCosRef = -TempA;
		break;

		case 0x800:
			VInvSinRef = -TempA;
			VInvCosRef = -TempB;
		break;

		case 0xc00:
			VInvSinRef = -TempB;
			VInvCosRef = TempA;
		break;
	}

}


/*=====================================================*/
//函 数 名:IPRG_VOLT_REG(void)
//功能描述:逆变电压调节
//输入变量:空
//输出变量:空
/*=====================================================*/
void  IPRG_VOLT_REG(void)
{
	if((VInvModeRef != VModeInvStd) && (LoopCount == 1))
	{
		if(VInvModeRef < VModeInvStd)	VInvModeRef += 1;
		else	VInvModeRef --;
	}

	VInvPid.RefValue = ((int32_t)(VInvModeRef - ICirActSum.DW.HWord) * VInvSinRef) >> 14;	
	VInvPid.Error = VInvPid.RefValue - VInvACRated;

	if(VInvPid.Error > 1000)		VInvPid.Error = 1000;
	else if(VInvPid.Error < -1000)		VInvPid.Error = -1000;

	VInvPid.PidOut = (((int32_t)VInvPid.Error * VInvPid.Kp)>>12)
					   +  (((int32_t)VInvPid.SumError.DW.HWord * BasicWave.SinValue)>>14);
	
	VInvPid.dError = abs(VInvPid.RefValue) - abs(VInvACRated);			//此处借用微分误差作为交流积分误差
	VInvPid.SumError.s32 += (((int32_t)VInvPid.dError * VInvPid.Ki)<<4) - (VInvPid.SumError.s32 >> 12);
}
/*=====================================================*/
//函 数 名:IPRG_CURR_REG(void)
//功能描述:电流环处理
//输入变量:空
//输出变量:空
/*=====================================================*/

void IPRG_CURR_REG(void)
{
//	int16_t	temp;
	IInvPid.RefValue = VInvPid.PidOut;

/*	temp = IInvRated;
	if(temp > 6371)	temp = 6371;
	else if(temp < -6371)	temp = -6371;*/

	IInvPid.Error = IInvPid.RefValue - ICirRated;
	IInvPid.PidOut = ((int32_t)IInvPid.Error*IInvPid.Kp)>>12;// _IQ12mpy(IInvPid.Error,IInvPid.Kp);

}


/*=====================================================*/
//函 数 名:IPRG_HARMO_COMP(void)
//功能描述:前馈及谐波补偿
//输入变量:空
//输出变量:空
/*=====================================================*/

void IPRG_HARMO_COMP(void)
{
       VInvFeed = (((int32_t)BasicWave.SinValue * VInvModeRef) ) >> 14;
	VInvExtOut = VInvFeed + IInvPid.PidOut ;
}



/*=====================================================*/
//函 数 名:IPRG_Spwm_DEAL(void)
//功能描述:SPWM处理
//输入变量:空
//输出变量:空
/*=====================================================*/

void IPRG_Spwm_DEAL(void)
{
	int32_t	LTemp;
	
	Harmonic3.InstantValue = (((int32_t)Harmonic3.AmpValue * Harmonic3.SinValue) >> 14);
	VInvFeed = (((int32_t)BasicWave.SinValue * VInvModeRef) - (VInvDCIngt.s32 >> 4)) >> 14;		
	VInvExtOut = VInvFeed + IInvPid.PidOut  + Harmonic3.InstantValue;// + Harmonic5.InstantValue;//+ Harmonic7.InstantValue;  // 20140801
	
	LTemp = (((int32_t)VInvExtOut * VOutPutVoltFactor) >> 12);

	InvPWMCmpValue = (int16_t)((int32_t)((LTemp + VoltBUSNF.DW.HWord) * PR_25K)/(VoltBUSPF.DW.HWord + VoltBUSNF.DW.HWord));
	if(InvPWMCmpValue < InvPWMDnLmt)	InvPWMCmpValue = InvPWMDnLmt;		//26
	if(InvPWMCmpValue > InvPWMUpLmt)	InvPWMCmpValue = InvPWMUpLmt;	//2750

	TIM_SetCompare1(TIM1,PR_25K-InvPWMCmpValue);

	// 逆变直流分量调节
	if(abs(VInvDCSample) > 20)
		VInvDCIngt.s32 += VInvDCSample ;
	
	VInvDCSum.s32 += VInvDCSample;
	VInvRatedSum += VInvRated;

}



//函 数 名:IPRG_HARMO_DEAL(void)
//功能描述:谐波运算处理
//输入变量:空
//输出变量:空SETA5AE0040
/*=====================================================*/

void IPRG_HARMO_DEAL()
{
	int16_t	Temp,TempA,TempB,TempC,InvPhaseTemp;
//	int32_t	VinvTemp;

//	VinvTemp = VInvPid.Error;
	InvPhaseTemp = InvPhasePosition.DW.HWord;

	//if(BasicWave_Dphase_enable == 1)
	//	BasicWave_Dphase =  BasicWave.Dphase;
	//else BasicWave_Dphase = 0;
//基波补偿角运算
	BasicWave.CosSum.s32 += (((int32_t)VInvACRated * VInvCosRef) >> 8);  //  给定与反馈
	BasicWave.HarmoPhase = InvPhaseTemp + BasicWave.Dphase;//BasicWave_Dphase;

	Temp = BasicWave.HarmoPhase & 0x03ff;
	TempA = SINTAB[Temp];
	TempB = SINTAB[1024 - Temp];
	TempC = BasicWave.HarmoPhase & 0x0c00;

	switch(TempC)
	{
		case 0:
			BasicWave.SinValue = TempA;
			BasicWave.CosValue = TempB;
		break;

		case 0x400:
			BasicWave.SinValue = TempB;
			BasicWave.CosValue = -TempA;
		break;

		case 0x800:
			BasicWave.SinValue = -TempA;
			BasicWave.CosValue = -TempB;
		break;

		case 0xc00:
			BasicWave.SinValue = -TempB;
			BasicWave.CosValue = TempA;
		break;
	}


	switch(LoopCount)
	{
		case 1:
			//三次谐波补偿角运算
			Harmonic3.HarmoPhase = (InvPhaseTemp << 1) + InvPhaseTemp + Harmonic3.Dphase;

			Temp = Harmonic3.HarmoPhase & 0x03ff;
			TempA = SINTAB[Temp];
			TempB = SINTAB[0x400 - Temp];
			TempC = Harmonic3.HarmoPhase & 0x0c00;

			switch(TempC)
			{
				case 0:
					Harmonic3.SinValue = TempA;
					Harmonic3.CosValue = TempB;
				break;

				case 0x400:
					Harmonic3.SinValue = TempB;
					Harmonic3.CosValue = -TempA;
				break;

				case 0x800:
					Harmonic3.SinValue = -TempA;
					Harmonic3.CosValue = -TempB;
				break;

				case 0xc00:
					Harmonic3.SinValue = -TempB;
					Harmonic3.CosValue = TempA;
				break;
			}
			Harmonic3.SinSum.s32 += (((int32_t)VInvPid.Error * Harmonic3.SinValue));
			Harmonic3.CosSum.s32 += (((int32_t)VInvPid.Error * Harmonic3.CosValue));

		break;

		case 2:
			//五次谐波补偿角运算
	

		break;

		
		case 3:
			//七次谐波补偿角运算


		break;

	}
//*/
	if(sACVoltLockState.bit.bInvCross)
	{
		BasicWave.CosSumF.all = BasicWave.CosSum.all;
		BasicWaveCosSum  = BasicWave.CosSumF.DW.HWord;
		//Harmonic2.SinSumF = Harmonic2.SinSum;
		//Harmonic2.CosSumF = Harmonic2.CosSum;
		Harmonic3.SinSumF.all= Harmonic3.SinSum.all;
		Harmonic3.CosSumF.all= Harmonic3.CosSum.all;
		//Harmonic5.SinSumF.all = Harmonic5.SinSum.all;
		//Harmonic5.CosSumF.all = Harmonic5.CosSum.all;
		//Harmonic7.SinSumF.all = Harmonic7.SinSum.all;
		//Harmonic7.CosSumF.all = Harmonic7.CosSum.all;
		VInvDCSumF.s32 = VInvDCSum.s32;
		VInvRatedSumF = VInvRatedSum;

		BasicWave.CosSum.s32 = 0;
		//Harmonic2.SinSum.s32 = 0;
		//Harmonic2.CosSum.s32 = 0;
		Harmonic3.SinSum.s32 = 0;
		Harmonic3.CosSum.s32 = 0;
		//Harmonic5.SinSum.s32 = 0;
		//Harmonic5.CosSum.s32 = 0;
		//Harmonic7.SinSum.s32 = 0;
		//Harmonic7.CosSum.s32 = 0;
		VInvDCSum.s32 = 0;
		VInvRatedSum = 0;
	}

}


/*=====================================================*/
//函 数 名:IPRG_DC_REG(void)
//功能描述:直流分量调节
//输入变量:空
//输出变量:空
/*=====================================================*/

void IPRG_DC_REG()
{

}


/*=====================================================*/
//函 数 名:IPRG_CHG_DEAL(void)
//功能描述:电池充电控制函数
//输入变量:
//输出变量:
/*=====================================================*/
void  IPRG_CHG_DEAL(void)
{
	if(sChargerState.bit.bChgBreak==0)
	{
		IPBattChgPID.Error = IPBattChgPID.RefValue - IchgPF.DW.HWord;
		
		//if(abs(IPBattChgPID.Error) > CurrPRange)
			IPBattChgPID.SumError.s32 +=  (((int32_t)IPBattChgPID.Error * IPBattChgPID.Ki) << 4);

		IPBattChgPID.PidOut =  (((int32_t)IPBattChgPID.Error * IPBattChgPID.Kp)>>12)
						   +  IPBattChgPID.SumError.DW.HWord;
	}
	
	if(sChargerState.bit.bChgBreak==0)
	{
		IPBattChgPID.Error = IPBattChgPID.RefValue - IchgPF.DW.HWord;
		
		//if(abs(IPBattChgPID.Error) > CurrPRange)
			IPBattChgPID.SumError.s32 +=  (((int32_t)IPBattChgPID.Error * IPBattChgPID.Ki) << 4);

		IPBattChgPID.PidOut =  (((int32_t)IPBattChgPID.Error * IPBattChgPID.Kp)>>12)
						   +  IPBattChgPID.SumError.DW.HWord;
	}
}

/*=====================================================*/
//函 数 名:IPRG_CHG_MANAGE(void)
//功能描述:充电相关参数控制处理
//输入变量:
//输出变量:
/*=====================================================*/
void  IPRG_CHG_MANAGE(void)
{
	if(sChargerState.bit.bChgBreak==0)
	{
		IPBattChgPID.Error = IPBattChgPID.RefValue - IchgPF.DW.HWord;
		
		//if(abs(IPBattChgPID.Error) > CurrPRange)
			IPBattChgPID.SumError.s32 +=  (((int32_t)IPBattChgPID.Error * IPBattChgPID.Ki) << 4);

		IPBattChgPID.PidOut =  (((int32_t)IPBattChgPID.Error * IPBattChgPID.Kp)>>12)
						   +  IPBattChgPID.SumError.DW.HWord;
	}
	  // 正负母线一起给电池充电
         ChgPDuty = ((int32_t)IPBattChgPID.PidOut * PR_DCDC) / (VoltBUSPF.DW.HWord + VoltBUSNF.DW.HWord);
	  #if CHG_DEBUG == 1
	  ChgPDuty = ChgDutyRef;  //  测试用
	  #endif
         if(ChgPDuty > ChgPWMCmpLimit)  ChgPDuty = ChgPWMCmpLimit;
         else if(ChgPDuty < 1)        ChgPDuty = 1;
        
      	 TIM_SetCompare4(TIM4, PR_DCDC-ChgPDuty);
}

/*=====================================================*/
//函 数 名:IPRG_CHG_OFF_DEAL(void)
//功能描述:关充电处理
//输入变量:
//输出变量:
/*=====================================================*/
void  IPRG_CHG_OFF_DEAL(void)
{
	sIntChargeState.all = 0;
	IPBattChgPID.SumError.s32 = 0;
	ChgPDuty = 0;
	VChgPLmtValue = VChgLmtValue;
	IChgPLmtUpOut = VChgLmtValue;		

}

/*=====================================================*/
//函 数 名:IPRG_INV_OFF_DEAL(void)
//功能描述:逆变关机处理
//输入变量:空
//输出变量:空
/*=====================================================*/

void IPRG_INV_OFF_DEAL()
{

	InvStepPhaseBase.DW.HWord = InvStepPhaseStd;

	InvStepPhaseBase.DW.LWord = 0;

	VInvModeRef = 0;

	VInvPid.SumError.all = 0;

	VInvDCIngt.all = 0;

	BasicWave.Dphase = 0;
	Harmonic3.Dphase = 0;
	Harmonic3.AmpValue = 0;
	Harmonic5.Dphase = 0;
	Harmonic5.AmpValue = 0;
	Harmonic7.Dphase = 0;
	Harmonic7.AmpValue = 0;

}

/*=====================================================*/
//函 数 名:IPRG_INV_SAMPLE_BIAS_CAL(void)
//功能描述:电流采样直流偏差处理
//输入变量:空
//输出变量:空
/*=====================================================*/

void IPRG_INV_SAMPLE_BIAS_CAL()
{
	if(sLogicState.bit.bPowerOnTimeOut == 0)
	{
		if(PowerOnDelayCnt < (POWERONDELAYTIME - 5))
		{
			ILBiasFliter.s32 = Int_Signal_Filte(ILSample,ILBiasFliter,6);
//			IInvBiasFliter.s32 = Int_Signal_Filte(IInvSample,IInvBiasFliter,6);
			IOutBiasFliter.s32 = Int_Signal_Filte(IOutSample,IOutBiasFliter,6);
			ICirBiasFliter.s32 = Int_Signal_Filte(ICirSample,ICirBiasFliter,6);
		}
		else
		{
			ILBias = ILBiasFliter.DW.HWord;
//			IInvBias = IInvBiasFliter.DW.HWord;
			IOutBias = IOutBiasFliter.DW.HWord;
			ICirBias = ICirBiasFliter.DW.HWord;
		}
	}
}

/*=====================================================*/
//函 数 名:IPRG_OUT_CALC(void)
//功能描述:逆变电压电流的平方和累加
//输入变量:空
//输出变量:空
/*=====================================================*/

void IPRG_OUT_CALC(void)
{
	uint16_t	uTemp;
	
	if(sRMSCALLogic.bit.bInvRMSCAL)
		sACVoltLockState.bit.bInvCycleBak = 0;
	else if(sRMSCALLogic.bit.bOutRMSCAL)
		sACVoltLockState.bit.bOutCycleBak = 0;	

	sACVoltLockState.bit.bOutCross = 0;

	if((VOutRated >= 0) && (VOutRatedOld < 0) && (OutCycleCnt > 84))
		sACVoltLockState.bit.bOutCross = 1;

	if((sACVoltLockState.bit.bInvCross) || (InvCycleCnt > 153))
	{
		sACVoltLockState.bit.bInvRmsCycle = 1;
		sACVoltLockState.bit.bBatteryDischgCycle = 1;
	}

	if((sACVoltLockState.bit.bOutCross)||(OutCycleCnt > 153))
		sACVoltLockState.bit.bOutRmsCycle = 1;

	uTemp = abs(IOutACRated);
	if(IOutPeak < uTemp)
		IOutPeak = uTemp;
				
						     
	switch(LoopCount)
	{
		case 1:
			InvCycleCnt ++;
			VInvSum += ((int32_t)VInvACRated*VInvACRated)>>6;//_IQ6mpy(VInvACRated,VInvACRated);


			if(IfGPIO_OutputRLY()==INV_RELAY_ON)		//由于之前会误判，将差值的绝对值改为绝对值之差
				InvSTSOpenIngt += ((abs(VInvRated) - abs(VOutRated)) >> 7);
			else if(IfGPIO_OutputRLY()==BPS_RELAY_ON)
				BpSTSOpenIngt += ((abs(VinARatedAC) - abs(((uint32_t )VOutPutVoltFactor * VOutRated)>>12)) >> 7);
			else
			{
				InvSTSOpenIngt = 0;
				BpSTSOpenIngt = 0;
			}

		break;


		case 2:
			ILSum += ((int32_t)ILRated*ILRated)>>6;//_IQ6mpy(ILRated,ILRated);
		//	ICirSum += ((int32_t)ICirRated*ICirRated)>>6;//_IQ6mpy(ICirRated,ICirRated);

			if(sACVoltLockState.bit.bInvRmsCycle)
			{
				sACVoltLockState.bit.bInvCycleBak = 1;
				sACVoltLockState.bit.bInvRmsCycle = 0;

				InvCycleNum = InvCycleCnt;
				VInvSumF = VInvSum;
//				IInvSumF = IInvSum;
				ICirSumF = ICirSum;
				ILSumF = ILSum;
				ICirInActSumFH = ICirInActSum.DW.HWord;
				VInvSum = 0;
//				IInvSum = 0;
				ICirSum = 0;
				ILSum = 0;
				InvCycleCnt = 0;
				InvSTSOpenIngt = 0;
			}

		break;
		
		case 3:
			OutCycleCnt ++;
			VOutSum +=((int32_t)VOutRated*VOutRated)>>6;// _IQ6mpy(VOutRated,VOutRated);
			IOutSum +=((int32_t)IOutACRated*IOutACRated)>>6;// _IQ6mpy(IOutACRated,IOutACRated);
			IOutRatedSum += IOutRated;
			PowerSum.s32 += (((int32_t)VOutRated * IOutACRated) >> 4);
			
			
			if(sACVoltLockState.bit.bOutRmsCycle)
			{
				sACVoltLockState.bit.bOutCycleBak = 1;
				sACVoltLockState.bit.bOutRmsCycle = 0;
				
				OutCycleNum = OutCycleCnt;
				VOutSumF = VOutSum;
				IOutSumF = IOutSum;
				IOutRatedSumF = IOutRatedSum;
				PowerSumF.s32 = PowerSum.s32;
				VOutSum = 0;
				IOutSum = 0;
				IOutRatedSum = 0;
				OutCycleCnt = 0;
				PowerSum.s32 = 0;
			}

		break;
	}
	
	VOutRatedOld = VOutRated;
}

/*=====================================================*/
//函 数 名:IPRG_Timer_Count(void)
//功能描述:时钟处理函数
//输入变量:
//输出变量:
/*=====================================================*/

void IPRG_Timer_Count(void)
{

	InterruptCount++;

	if(InterruptCount >= 18000)
	{
		InterruptCount = 0;
		SecondCount ++;

		if(SecondCount >= 7200)//			//2 hour
		{
			SecondCount = 0;
			UpsRunTime ++;

			if(UpsRunTime >= 50000)		 
				UpsRunTime = 0;
		}
			
	}

}

