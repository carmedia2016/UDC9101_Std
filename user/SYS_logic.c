
const uint16_t Batt100AH_time[14] = {1,5,10,15,30,45,60,120,180,300,480,600,720,1440};		//min/jar
const uint16_t Batt100AH_power[7][14] = {		//0.1w/jar
										{6250,5710,3940,3070,1910,1480,1190,700,491,324,229,183,157,81},		//1.60
										{6170,5420,3890,3040,1850,1460,1150,691,490,322,228,182,156,81},		//1.65
										{6100,5400,3860,3020,1730,1440,1140,688,486,319,227,182,155,81},		//1.67
										{6020,5060,3790,2910,1620,1420,1110,684,477,316,223,181,154,81},		//1.70
										{5410,4610,3460,2740,1560,1410,1080,679,464,310,217,180,153,81},		//1.75V
										{4960,4230,3300,2640,1510,1380,1070,666,461,305,214,177,152,81},		//1.80V
										{3980,3390,2730,2310,1410,1270,1040,642,450,295,201,169,144,76}		//1.85
										};
const uint16_t Batt100AH_EODVolt[7] ={160,165,167,170,175,180,185};
const uint16_t LowLineTransfer[11]={1140,1140,1140,1140,1140,1140,1200,1400,1600,1600,1600}; 
const uint16_t LowLineComeback[11]={1220,1220,1220,1220,1220,1220,1280,1480,1680,1680,1680}; 
/*********************************************************************
函数名:vMax()
描  述:求出四个参数中的最大的
**********************************************************************/
uint16_t vMax(uint16_t ParaA, uint16_t ParaB, uint16_t ParaC, uint16_t ParaD)
{
	uint16_t MaxData;

	if(ParaA >= ParaB)
		MaxData = ParaA;
	else
		MaxData = ParaB;

	if(MaxData < ParaC)
		MaxData = ParaC;

	if(MaxData < ParaD)
		MaxData = ParaD;

	return(MaxData);
}
/***************************************************************
函数名:vCheckTab()
描  述:查表函数
输入值:data,4096定标，可能为负数
返回值:反查表结果，10倍定标
***************************************************************/
int16_t vCheckTab(uint16_t ptr)
{
	uint16_t	i;
	int16_t	result;
	
	if(ptr < 10)				//调整BatIDivI1的值到(10~100)的范围，提高查表精度
	{
		i = 4;					//BatIDivI1<10,->BatIDivI1*=10,即(I/I1)放大了10^4倍
		ptr *= 10;
	}
	else if(ptr<100)
		i = 3;					//BatIDivI1<100,(I/I1)放大了10^3倍
	else if(ptr<1000)
	{	
		i = 2;					//BatIDivI1<1000,->BatIDivI1/=10,即(I/I1)放大了10^2倍
		ptr /= 10;
	}
	else if(ptr<10000)
	{	
		i = 1;					//BatIDivI1<10000,->BatIDivI1/=100,即(I/I1)放大了10^1倍
		ptr /= 100;
	}
	else						
	{	
		i = 0;
		ptr /= 1000;
	}

	CheckTabPtr = ptr; 

	CheckTabResult = I_K_TAB[CheckTabPtr];		//查表结果为(10^i)(I/I1)的LG值

	result = CheckTabResult-(i<<12);//LG(I/I1)=LG((10^i)(I/I1))-LG(10^i)=LG((10^i)(I/I1))-i,(i为4096定标:i*4096)

	return result;

}
/***************************************************************
函数名:vTemperature_Cal
描  述:温度测量值换算
***************************************************************/
int16_t vTemperature_Cal(uint16_t t_ad,int16_t old_temp)
{
	
	int16_t temperature;
	temperature=old_temp;

	if(t_ad<temp_adu[temperature+1])
	{
		temperature++;
		
		if(temperature>99)
			temperature=99;
	}
	else if(t_ad>temp_adu[temperature-1])
	{
		temperature--;

		if(temperature<1)
			temperature=1;
	}
	
	return temperature;

}

/***************************************************************
函数名:vReverseCheckTab()
描  述:反查表函数
输入值:data,4096定标，可能为负数
返回值:反查表结果，2.14定标 2^14 -> 64
***************************************************************/
uint16_t vReverseCheckTab(int16_t Data,uint16_t	EODData)
{
	uint16_t Temp1=0,Temp2=0,i=0,Result=0,Result1=0;
	uint16_t j=0,EODRevise=0,TempB=0;
	
	if(EODData>=185)
		EODData = 185;
	else if(EODData <= 160)
		EODData = 160;
	
	for(j=1;j<7;j++)
	{
		if(EODData<=Batt100AH_EODVolt[j])
		{
			Temp1 = Batt100AH_EODVolt[j] -EODData; 
			Temp2 = Batt100AH_EODVolt[j]-Batt100AH_EODVolt[j-1];
			EODRevise = Temp1*10/Temp2;			//10倍
			TempB = j;
			break;
		}
	}

	if(Data >= Batt100AH_power[TempB][0])
		return (Batt100AH_time[0]);
	if(Data <= Batt100AH_power[TempB][13])
		return (Batt100AH_time[13]);

	for(i=1;i<14;i++)
	{
		if(Data >= Batt100AH_power[TempB][i])
		{
			Temp1 = Data - Batt100AH_power[TempB][i];
			Temp2 = Batt100AH_power[TempB][i-1] - Batt100AH_power[TempB][i];
			Result = ((uint32_t )Temp1 * (Batt100AH_time[i] - Batt100AH_time[i-1]))/Temp2;
			Result = Batt100AH_time[i] - Result;
			break;
		}
	}
	Result1 = Result;
	
	for(i=1;i<14;i++)
	{
		if(Data >= Batt100AH_power[TempB-1][i])
		{
			Temp1 = Data - Batt100AH_power[TempB-1][i];
			Temp2 = Batt100AH_power[TempB-1][i-1] - Batt100AH_power[TempB-1][i];
			Result = ((uint32_t )Temp1 * (Batt100AH_time[i] - Batt100AH_time[i-1]))/Temp2;
			Result = Batt100AH_time[i] - Result;
			break;
		}
	}
	Result = Result1 +EODRevise*(Result -Result1)/10;
		
		
	return(Result);
}
/*******************************************************************************
Function Name:
    suwRoot
Parameters:
    dwNumber
Internal Variable:
    ubii: Counter for approaching loop
    udwSquareRoot: Temporary register of Square Root
Return Value:
    Root of dwNumber
Formula:
    1.1 dwNumber < 65536*64 ==> Guess: dwNumber / 1024 + 63
    1.2 dwNumber < 65536*2048 ==> Guess: dwNumber / 4096 + 255
    1.3 else ==> Guess: dwNumber / 16384 + 1023
    2. Y1 = ((dwNumber / Y0 + Y0) / 2
*******************************************************************************/
uint32_t  _IQDiy18sqrt(uint32_t udwNumber)
{
    uint8_t   ubii;
    uint32_t  udwSquareRoot;

    udwNumber  <<= 8;  // 20140709  duchao
	
    if(udwNumber == 0)
    {
        return (0);
    }
    if(udwNumber <= 4194304)
    {
        udwSquareRoot = (udwNumber >> 10) + 63;
    }
    else if (udwNumber <= 134217728)
    {
        udwSquareRoot = (udwNumber >> 12) + 255;
    }
    else
    {
        udwSquareRoot = (udwNumber >> 14) + 1023;
    }
    
    for (ubii = 0;ubii < 5;ubii++)
    {
        udwSquareRoot = (udwSquareRoot + udwNumber / udwSquareRoot) >> 1;
    }
    
    return((uint32_t)(udwSquareRoot << 5));  // 20140709  duchao
}

/*=====================================================*/
//函 数 名:vClock_Maint(void)
//功能描述:时钟处理函数
//输入变量:
//输出变量:
/*=====================================================*/

void vClock_Maint(void)
{
	int16_t Temp;

	sLogicState.all &= 0x0FDFC;
	sSPIMainFlag.bit.bSendSecond = 0;		//TempAct

	Temp = InterruptCount - IntNum1ms;
	if((Temp >= 18) || (Temp < 0))
	{
		sLogicState.bit.b1ms = 1;
		IntNum1ms += 18;
		if(IntNum1ms >= 18000) 
			IntNum1ms = 0;
			
		Temp = InterruptCount - IntNum20ms;
		if((Temp >= 360) || (Temp < 0))
		{
			sLogicState.bit.b20ms = 1;
			IntNum20ms += 360;
			if(IntNum20ms >= 18000)
				IntNum20ms = 0;
		}
	}

	Temp = InterruptCount - IntNum3ms;
	
	if((Temp >= 60) || (Temp < 0))
	{
		sSPIMainFlag.bit.bSendSecond = 1;		//实际上为3.3s发一次		//TempAct
		IntNum3ms += 60;
		if(IntNum3ms >= 18000) 
			IntNum3ms = 0;
	}
	

	if(sLogicState.bit.b20ms)
	{
		IntNum1minute++;
		if(IntNum1minute >= 3000)
		{
			sLogicState.bit.b1min = 1;
			IntNum1minute = 0;
		}
	}

//上电延时到标志维护
	if((sLogicState.bit.bPowerOnTimeOut == 0) 
		&& (sLogicState.bit.b20ms))
	{	
		PowerOnDelayCnt++;

//	 	if(PowerOnDelayCnt < 10)
//			sSpiIODataOutput.bit.bReset = 0;
//		else
//			sSpiIODataOutput.bit.bReset = 1;
		
		if(PowerOnDelayCnt >= POWERONDELAYTIME)
			sLogicState.bit.bPowerOnTimeOut = 1;
	}
}


/*=====================================================*/
//函 数 名:vMonitorData_Cal(void)
//功能描述:主要用于监控显示的数据运算，大多数为电压电流有效值
//输入变量:
//输出变量:
/*=====================================================*/
void vMonitorData_Cal(void )
{
	uint32_t  uTemp;
	uint16_t temp16,	TempA,	TempB;
//	int16_t temp;
	if(sACVoltLockState.bit.bMainsVCycleBak == 0)
		sRMSCALLogic.bit.bMainsVoltCAL = 0;

	if(sACVoltLockState.bit.bMainsICycleBak == 0)
		sRMSCALLogic.bit.bMainsCurrCAL = 0;

	if(sACVoltLockState.bit.bInvCycleBak == 0)
		sRMSCALLogic.bit.bInvRMSCAL = 0;

	if(sACVoltLockState.bit.bOutCycleBak == 0)
		sRMSCALLogic.bit.bOutRMSCAL = 0;


	if((sACVoltLockState.bit.bInvCycleBak) && (sRMSCALLogic.bit.bInvRMSCAL == 0))
	{
		sRMSCALLogic.bit.bInvRMSCAL = 1;

		//基波相位补偿角
		if(BasicWave.CosSumF.DW.HWord > 0)		//大于零则逆变电压超前于给定
			BasicWave.Dphase --;
		else if(BasicWave.CosSumF.DW.HWord < 0)
			BasicWave.Dphase ++;


		uTemp = VInvSumF/InvCycleNum;
		VInvRms = _IQDiy18sqrt(uTemp) >> 6;		//相乘的时候4.12平方左移了6位，为Q18

		uTemp = ILSumF/InvCycleNum;
		ILRms = _IQDiy18sqrt(uTemp) >> 6;		//相乘的时候4.12平方左移了6位，为Q18
		uTemp = ICirSumF/InvCycleNum;
		ICirRms = _IQDiy18sqrt(uTemp) >> 6;		//相乘的时候4.12平方左移了6位，为Q18

		sRMSCALLogic.bit.bInvFilterCAL = 1;
		sRMSCALLogic.bit.bInvHarmoCAL = 1;
	}
	else if(sRMSCALLogic.bit.bInvHarmoCAL)
	{
		sRMSCALLogic.bit.bInvHarmoCAL = 0;

		if(BasicWave.Dphase > 682)			BasicWave.Dphase = 682;				//60度，此限幅一般不会发生
		else if(BasicWave.Dphase < -682)	BasicWave.Dphase = -682;

//二次谐波相位补偿角及幅值
		TempA = abs(Harmonic2.CosSumF.DW.HWord);
		TempB = abs(Harmonic2.SinSumF.DW.HWord);
	//	if((OutCapacity < 820) || (IOutPeakRateF.DW.HWord < 20))
	//		temp16 = 1;
	//	else if(TempA > TempB)	//防止分母为零
		//	temp16 = ((uint32_t )TempA * (57/4))/TempB;	//调节目标COSSUM接近于零
		//else
	//		temp16 = 10;

		if(Harmonic2.CosSumF.DW.HWord > 0)		//大于零则补偿相位滞后于谐波
			Harmonic2.Dphase +=1;// temp16;				//注意由于基波是保留，谐波是消除，所以两呦嘟堑拇硎遣煌?		else if(Harmonic2.CosSumF.DW.HWord < 0)
			Harmonic2.Dphase -=1;// temp16;
		
		Harmonic2.Dphase &= 0x0fff;

		if(sWorkMode.bit.bParallelMode == 0)
		{
			if(Harmonic2.SinSumF.DW.HWord < 0x20)	Harmonic2.AmpValue --;
			else if(TempA < TempB)
			{
				if(Harmonic2.SinSumF.DW.HWord > 0x80)	Harmonic2.AmpValue += 4;
				else if(Harmonic2.SinSumF.DW.HWord > 0x60)	Harmonic2.AmpValue += 3;
				else if(Harmonic2.SinSumF.DW.HWord > 0x40)	Harmonic2.AmpValue ++;
			}
		}
		else
		{
			if(Harmonic2.SinSumF.DW.HWord < TestValue)	Harmonic2.AmpValue --;
			else	if(Harmonic2.SinSumF.DW.HWord > TestValue1)	Harmonic2.AmpValue ++;
		}
            
		//三次谐波相位补偿角及幅值
		if(Harmonic3.CosSumF.DW.HWord > 0)		//大于零则补偿相位滞后于谐波
			Harmonic3.Dphase ++;				//注意由于基波是保留，谐波是消除，所以两者相角的处理是不同的
		else if(Harmonic3.CosSumF.DW.HWord < 0)
			Harmonic3.Dphase --;

		if(Harmonic3.Dphase < 0)  Harmonic3.Dphase += 4096;
		Harmonic3.Dphase &= 0x0fff;

		if(Harmonic3.SinSumF.DW.HWord < 0x20)	Harmonic3.AmpValue --;  // 0x30
		else	if(Harmonic3.SinSumF.DW.HWord > 0x40)	Harmonic3.AmpValue ++;  // 0x60
			
		//五次谐波相位补偿角及幅值
		if(Harmonic5.CosSumF.DW.HWord > 0)		//大于零则补偿相位滞后于谐波
			Harmonic5.Dphase ++;
		else if(Harmonic5.CosSumF.DW.HWord < 0)
			Harmonic5.Dphase --;
		
		Harmonic5.Dphase &= 0x0fff;

		if(Harmonic5.SinSumF.DW.HWord < 0x20)	Harmonic5.AmpValue --;
		else if(Harmonic5.SinSumF.DW.HWord > 0x40)		Harmonic5.AmpValue ++;
		
		//七次谐波相位补偿角及幅值
		if(Harmonic7.CosSumF.DW.HWord > 0)		//大于零则补偿相位滞后于谐波
			Harmonic7.Dphase ++;
		else if(Harmonic7.CosSumF.DW.HWord < 0)
			Harmonic7.Dphase --;

		Harmonic7.Dphase &= 0x0fff;
		
		if(Harmonic7.SinSumF.DW.HWord < 0x20)	Harmonic7.AmpValue --;
		else if(Harmonic7.SinSumF.DW.HWord > 0x40)	Harmonic7.AmpValue ++;


		//谐波补偿限幅
		temp16 = (OutCapacity >> 3);
		TempA = 0;
		if(IOutPeakRateF.DW.HWord > 15)
			TempA = (IOutPeakRateF.DW.HWord - 15) * 30;
		if(temp16 > TempA)
			temp16 = TempA;
		if(temp16 > HarmonicLimt)	temp16 = HarmonicLimt;  // 256
		else if(temp16 < 50)	temp16 = 50;
		
		if(Harmonic2.AmpValue < 0)		Harmonic2.AmpValue = 0;
		else if(Harmonic2.AmpValue > temp16)		Harmonic2.AmpValue = temp16;
		//else if(Harmonic2.AmpValue < 0)		Harmonic2.AmpValue = 0;
		if(Harmonic3.AmpValue < 0)		Harmonic3.AmpValue = 0;
		else if(Harmonic3.AmpValue > temp16)		Harmonic3.AmpValue = temp16;
		//else if(Harmonic3.AmpValue < 0)		Harmonic3.AmpValue = 0;
		if(Harmonic5.AmpValue < 0)		Harmonic5.AmpValue = 0;
		else if(Harmonic5.AmpValue > temp16)		Harmonic5.AmpValue = temp16;
		//else if(Harmonic5.AmpValue < 0)		Harmonic5.AmpValue = 0;
		if(Harmonic7.AmpValue < 0)		Harmonic7.AmpValue = 0;
		else if(Harmonic7.AmpValue > temp16)		Harmonic7.AmpValue = temp16;
		//else if(Harmonic7.AmpValue < 0)		Harmonic7.AmpValue = 0;


		VInvDCAvg =	VInvDCSumF.s32 / (InvCycleNum * 3);
		VInvRatedAvg = VInvRatedSumF / (InvCycleNum * 3);

		//对应DSP采样值偏差0.0165V
		if(VInvRatedAvg > 80)	VInvRatedAvg = 80;
		else if(VInvRatedAvg < -80)	VInvRatedAvg = -80;
		
	}
	else if((sACVoltLockState.bit.bMainsVCycleBak) && (sRMSCALLogic.bit.bMainsVoltCAL == 0))
	{
		sRMSCALLogic.bit.bMainsVoltCAL = 1;

		if((BpLossIntg > 2000) && (VBpRms > (VoltDnProtectPoint + 410)))
			BpLossIntg = BpLossIntg >> 1;
		else
			BpLossIntg = 0;

		if((MainsLossIntg > 2000) && (VinARms > 1440))
			MainsLossIntg = MainsLossIntg >> 1;
		else
			MainsLossIntg = 0;

		
		uTemp = VinASumF/MainsCycleNum;
		VinARms = _IQDiy18sqrt(uTemp) >> 6;		//相乘的时候4.12平方左移了6位，为Q18

		VinARatedAvg = VinARatedSumF / FreqMainsNum;
		
		if(VinARatedAvg > 80)	VinARatedAvg = 80;
		else if(VinARatedAvg < -80)	VinARatedAvg = -80;

		VBpRms = ((uint32_t )VinARms * 4096)/VOutPutVoltFactor;
	}
	else if((sACVoltLockState.bit.bMainsICycleBak) && (sRMSCALLogic.bit.bMainsCurrCAL == 0))
	{
		sRMSCALLogic.bit.bMainsCurrCAL = 1;
		
		if(sRecState.bit.bRecSource == 1)
		{
			IaInSumF = IapInSumF.s32 + IanInSumF.s32;
		
			uTemp = IaInSumF/MainsCycleNum;
			IaInRms = _IQDiy18sqrt(uTemp) >> 6;		//相乘的时候4.12平方左移了6位，为Q18
  		      //IaInRmsF.s32 = Signal_Filte(IaInRms,IaInRmsF,12);
		    //  IaInRmsFH.s32 = Signal_Filte(IaInRms,IaInRmsFH,8);	
		      IaInRms= ((int32_t)IaInRms * ACCurrFactor * 10)>>12;
		}
		else if(sRecState.bit.bRecSource == 2)
		{
		//	IBatPDcharg = IapInSumF.s32/InvCycleNum/3;
		//	IBatNDcharg = IanInSumF.s32/InvCycleNum/3;
			 uTemp = ((int32_t)OutActivePower *RatingCapacity*10000)>>12;
			 uTemp = 3000+((uTemp*4818)>>12); //85%效率折算输入电流//机器  功耗300W
			 uTemp = ( uTemp*10)>>1;   // 1/2功率.电流为0.1A
			 IBatPDcharg =  uTemp /VbatPF.DW.HWord;
		      //  IMainsLoad = ( (int32_t)(uTemp*100/VinARmsF.DW.HWord)*4551)>>12;		//90%效率折算输入电流
		}
		else
		{
			IaInRms = 0;
			IBatPDcharg = 0;
			IBatNDcharg = 0;
		}

		sRMSCALLogic.bit.bMainsFilterCAL = 1;
	}
	else if((sACVoltLockState.bit.bOutCycleBak) && (sRMSCALLogic.bit.bOutRMSCAL == 0))
	{
		sRMSCALLogic.bit.bOutRMSCAL = 1;

		uTemp = VOutSumF/OutCycleNum;
		VOutRms = _IQDiy18sqrt(uTemp) >> 6;		//相乘的时候4.12平方左移了6位，为Q18
		uTemp = IOutSumF/OutCycleNum;

		if(uTemp > IcRmsSquare) uTemp -= IcRmsSquare;   //  减去电容电流   duchao 
		IOutRms = _IQDiy18sqrt(uTemp) >> 6;		//相乘的时候4.12平方左移了6位，为Q18

		IOutRatedAvg = IOutRatedSumF / OutCycleNum;

	       uTemp = ((int32_t)OutActivePower *RatingCapacity*10000)>>12;
		if(sRecState.bit.bRecSource == 1)
		     IMainsLoad = ( (int32_t)(uTemp*100/VinARmsF.DW.HWord)*4551)>>12;		//90%效率折算输入电流
              else
		     IMainsLoad =0;
//对应DSP采样值偏差
		if(sRecState.bit.bRecSource != 2)
		{
			if(IOutRatedAvg > 205)	IOutRatedAvg = 205;
			else if(IOutRatedAvg < -205)	IOutRatedAvg = -205;

		}
		else
		{
			if(IOutRatedAvg > 410)	IOutRatedAvg = 410;
			else if(IOutRatedAvg < -410)	IOutRatedAvg = -410;
		}


		if(sInvRunState.bit.bBpInvSupply == 2)
		{
			IInvRms = IOutRms;
			IInvRmsF.s32 = IOutRmsF.s32;
		}
		else
		{
			IInvRms = 0;
			IInvRmsF.s32 = 0;
		}


		VOutFreq = 600000/OutCycleNum;

		IOutPeakRate = ((uint32_t )IOutPeak * 10)/IOutRms;
		IOutPeak = 0;
              
		sRMSCALLogic.bit.bOutFilterCAL = 1;
	}
	else if(sRMSCALLogic.bit.bMainsFilterCAL)
	{
		sRMSCALLogic.bit.bMainsFilterCAL = 0;
		
		VinFreqFH.s32 = Signal_Filte(VinFreq,VinFreqFH,14);		//频率，百倍定标

		VinARmsF.s32 = Signal_Filte(VinARms,VinARmsF,12);
		VBpRmsF = ((uint32_t )VinARmsF.DW.HWord * 4096)/VOutPutVoltFactor;
		IaInRmsF.s32 = Signal_Filte(IaInRms,IaInRmsF,12);
	}
	else if(sRMSCALLogic.bit.bInvFilterCAL)
	{
		sRMSCALLogic.bit.bInvFilterCAL = 0;
		
		VInvRmsF.s32 = Signal_Filte(VInvRms,VInvRmsF,10);
		IInvRmsF.s32 = Signal_Filte(IInvRms,IInvRmsF,10);
		ICirRmsF.s32 = Signal_Filte(ICirRms,ICirRmsF,10);
		ILRmsF.s32 = Signal_Filte(ILRms,ILRmsF,10);
	}
	else if(sRMSCALLogic.bit.bOutFilterCAL)
	{
		sRMSCALLogic.bit.bOutFilterCAL = 0;
		sRMSCALLogic.bit.bTemperatureCal = 1;
		
		VOutFreqFH.s32 = Signal_Filte(VOutFreq,VOutFreqFH,13);		//频率，百倍定标
		VOutRmsF.s32 = Signal_Filte(VOutRms,VOutRmsF,12);
		IOutRmsF.s32 = Signal_Filte(IOutRms,IOutRmsF,12);
		IOutPeakRateF.s32 = Signal_Filte(IOutPeakRate,IOutPeakRateF,10);
		OutActivePower = (((PowerSumF.s32>>8)/OutCycleNum)*KCapacity)>>12;
		OutActivePower = abs(OutActivePower);
		OutCapacity = (((int32_t)VOutRmsF.DW.HWord * IOutRmsF.DW.HWord) >> 12);
		OutCapacity = ((int32_t)OutCapacity*KCapacity)>>12;  

		if(sWorkMode.bit.bPF90 == 2)
			OutActivePowerRate = ((uint32_t )OutActivePower * 4551)>>12;		//按90%功因来算 70%->5851 80%->5120
              else  if(sWorkMode.bit.bPF90 == 1)
			OutActivePowerRate = ((uint32_t )OutActivePower * 5120)>>12;		//按80%功因来算 70%->5851 80%->5120
		else  
			OutActivePowerRate = ((uint32_t )OutActivePower * 5851)>>12;		//按70%功因来算 70%->5851 80%->5120

		

	}
	else if(sRMSCALLogic.bit.bTemperatureCal)
	{
		sRMSCALLogic.bit.bTemperatureCal = 0;
		
		TempINVFH = vTemperature_Cal(TempINV1Sample,TempINVFH);
		TempPFCFH = vTemperature_Cal(TempPFC1Sample,TempPFCFH);
		temp16=TempInSideSample;
		TempInsideFH = vTemperature_Cal(temp16,TempInsideFH);

		
		InputActivePowerA=(((InputActiveSumAF.s32>>8)/MainsCycleNum)*KCapacity)>>12;
		InputCapacityA=((int32_t)VinARmsF.DW.HWord*IaInRmsF.DW.HWord)>>12;
		InputCapacityA=((int32_t)InputCapacityA*KCapacity)>>12;
		InputPowerfactA=((int32_t)InputActivePowerA*4096)/InputCapacityA;
		InputPowerfactA=(InputPowerfactA<4095)?InputPowerfactA:4095;
		
	}
}

void vExtState_Case(void)
{
//	uint16_t	TempA;
//       uint16_t	uTemp;
	if((sLogicState.bit.bInitialReady == 0) 
		&& (sLogicState.bit.bInitialFault == 0))
	{
		if(((sSPISetFlag.all & 0x01FF) == 0x01FF)
			&& ((sSPIReviseFlag.all & 0x07FF) == 0x07FF))		//监控设置完成
		{
			sLogicState.bit.bParamFresh = 1;
			sSPISetFlag.all = 0;
			sSPIReviseFlag.half.LByte = 0;
		}

		if(sLogicState.bit.bPowerOnTimeOut)
		{
			if((sLogicState.bit.bRamCheckError == 0)
				&& (sLogicState.bit.bParamFresh)			//TempAct
				)
			{
				sLogicState.bit.bInitialReady = 1;
				sLogicState.bit.bParamFresh = 0;
				InvWorkModeOld = InvWorkMode;
			}
			else
				sLogicState.bit.bInitialFault = 1;
		}
	}


	//母线异常关机
	if(sRecState.bit.bRecReady)
		sInvOff.bit.bDcAbnormal = 0;
	else
		sInvOff.bit.bDcAbnormal = 1;	// 母线没起来不开逆变

	//判断旁路供电还是逆变供电
	if(IfGPIO_OutputRLY()==INV_RELAY_ON)
	{
		sInvRunState.bit.bBpInvSupply = 2;
		NoSupplyConfirm = 0;
	}
	else if((IfGPIO_OutputRLY()==BPS_RELAY_ON)&&(IfGPIO_InputRlyOff()==INPUT_RELAY_ON))
	{
		sInvRunState.bit.bBpInvSupply = 1;
		NoSupplyConfirm = 0;
	}
	else
	{
		NoSupplyConfirm++;			
		if(NoSupplyConfirm >= 2)
		{
			sInvRunState.bit.bBpInvSupply = 0;
			NoSupplyConfirm = 2;
		}
	}

	
	//添加FAN调试功能
	if(sLogicState.bit.b20ms)
	{
		TempValueCnt++;
		if( TempValueCnt >= 100 )
		{
			TempValueCnt = 0;
			// 温度上行
			if( TempValue > TempUpCmpValue)
			{
				TempUpCmpValue++;
				TempFlag = 1;  		// 温度值变大, 风扇占空比增大
				TempDnCmpValue = 45;	// 低于四十五度开始减速
			}
			else
			{
				TempFlag = 0;
			}

			// 温度下行
			if( (TempValue < TempDnCmpValue) && (InputTempPowerRange >1111) )
			{
				TempDnCmpValue--;
				TempDnFlag = 1;  		// 温度值变小
				TempUpCmpValue = 50;	// 超过50度开始加速
			}
			else
			{
				TempDnFlag = 0;
			}
		}
		
	     TempValue = TempINVFH;//(TempINVFH > TempPFCFH)? TempINVFH : TempPFCFH;
	

            if((TempValue >= 65))
            	{    
            	       if(InputTempPowerRange < PR_25K -10)  //100%  
				InputTempPowerRange +=  10;		   	
		 	else
		 		InputTempPowerRange = PR_25K - 10;
            	}
		else if((TempFlag == 1)&&(TempValue >= 50)&&(InputTempPowerRange < PR_25K - 10)) 
		{
			InputTempPowerRange ++; //加速旋转
			if( InputTempPowerRange < uMaxRange )
				  	InputTempPowerRange = uMaxRange;
		}
		else if((TempDnFlag == 1)&&(TempValue < 45)&&(InputTempPowerRange >390))  
		{
			
			InputTempPowerRange  -= 5; //减速旋转             
		}
              if(InputTempPowerRange <390) // 27%
			InputTempPowerRange = 390;
	 
		if(OutActivePower >3072) //  >75%
		{ 
		       if(InputLoadPowerRange < PR_25K-10)
				InputLoadPowerRange += 10;		   	
			 else
			 	InputLoadPowerRange = PR_25K-10;
		}
		else if(OutActivePower > 2048) // >50%
		{ 
		     if( InputLoadPowerRange <  (int32_t)PR_25K*OutActivePower/3072 )
		      {
				  InputLoadPowerRange ++;
				  if( InputLoadPowerRange < uMaxRange )
				  	InputLoadPowerRange = uMaxRange;
		     	}
		    else
			   InputLoadPowerRange--;	
		}          
		else
		{
			if(InputLoadPowerRange > 390 )
		     		 InputLoadPowerRange--;
			else InputLoadPowerRange = 390;
		}
		

		uMaxRange = vMax(InputTempPowerRange,InputLoadPowerRange,390,390);
		TIM_SetCompare4(TIM1, uMaxRange);
	}
	
	//自启动禁止处理
	if((sInvRunState.bit.bAutoOnForbid)
		&& (sInvOff.bit.bAutoOnForbid == 0)
		&& (sInvAuxState.bit.bAutoOnForbidEnable)	//一但供电，此位使能，此位为辅助位需提前置上
		&& (VOutRms < VoltDnProtectPoint)		//考虑到并机，需要用输出电压
		)
	{
		if(sRMSCALLogic.bit.bOutRMSCAL)
		{
			if(AutoOnForbidCnt < 6)
				AutoOnForbidCnt++;
			else
				sInvOff.bit.bAutoOnForbid = 1;
		}
	}
	else
		AutoOnForbidCnt = 0;


	//模式设置
	if(sWorkMode.bit.bSingleMode == 0)
	{
             sWorkMode.bit.bRuningMode = 0; 			
	}
	else if(sWorkMode.bit.bSingleMode == 3)
	{
		sWorkMode.bit.bRuningMode = 1;
	}
      
}



/***************************************************************
函数名:vSource_Switch()
描  述:输入切换模块
***************************************************************/
void vSource_Switch(void )
{
	int16_t	Temp;
	
	if(sRecOnOff.bit.bRecSumOnOff)
	{
		if(sRecState.bit.bRecStage == 2)		//  整流器正常运行
		{
			if(sRecState.bit.bRecSource == 1)	
			{
				if((sRecState.bit.bRecOverCur)
				   || (sRecState.bit.bPhaseLock == 0)
				   || ((sRecAuxState.bit.bBatChecking)&&(sBatState.bit.bBatFault == 0))
				   || (sIntFaultState.bit.bMainsLostRapid))	
				{
					if(sBatState.bit.bBatAvailable)
					{
						if(BatPBusPID.SumError.DW.HWord < 0)
							BatPBusPID.SumError.DW.HWord = 0;
						//BatPBusPID.SumError.s32 = 0;  // 不清零
						//BatNBusPID.SumError.s32 = 0;
						GPIO_InputRlyOff();	
						GPIO_CHGOff();
						DISABLE_ACPFC_ALL_PWM();
					       ENABLE_DCPFC_ALL_PWM(); 
						sRecState.bit.bRecSource = 2;
						sRecState.bit.bSwitchStage = 0;
					}
					else
					{
						GPIO_InputRlyOff();
						DISABLE_ACPFC_ALL_PWM();
						DISABLE_DCPFC_ALL_PWM();
						DCDCPWMSTATE = DISABLE ;
						sRecState.bit.bRecSource = 0;
					}
						
				}
			}
			else if(sRecState.bit.bRecSource >= 2)
			{
				 if((sRecAuxState.bit.bMainRenewTimeOut) 
					&& (sIntFaultState.bit.bMainsLostRapid ==0 )
					&& (sRecState.bit.bRecOverCur == 0)
					&&((sRecAuxState.bit.bBatChecking == 0)||(sBatState.bit.bBatFault)||(sBatState.bit.bBatEOD)))
				{
					GPIO_InputRlyOn();   // 电池切市电，合输入继电器
					GPIO_CHGOn();
					if(sLogicState.bit.b20ms)
					{
						PFCPwmOnDelay++;
						if(PFCPwmOnDelay >= 100) // 延时2s 发脉冲
						{
							PFCPwmOnDelay = 0;
							sRecState.bit.bSwitchStage = 1;
							BattToMainTime = InterruptCount;					
							VoltPBusPID.SumError.s32 = 0;
							VoltNBusPID.SumError.s32 = 0;
							TIM_SetCompare1(TIM3,10);
						//	if(sInvState.bit.bInvStage >0 )	//  测试
								ENABLE_ACPFC_ALL_PWM();  
							sRecState.bit.bRecSource = 3; // 联合供电100ms再切到市电供电
						}
					}
					
					if(sRecState.bit.bSwitchStage == 1)
					{
						Temp = InterruptCount - BattToMainTime;
						if(Temp < 0)
							Temp += 18000;

						if(Temp >= 1800)		// 100ms 联合供电时间
							sRecState.bit.bSwitchStage = 2;
					}
					else if(sRecState.bit.bSwitchStage == 2)
					{
						DISABLE_DCPFC_ALL_PWM();
						DCDCPWMSTATE = DISABLE ;
						sRecState.bit.bRecSource = 1;
						sRecState.bit.bSwitchStage = 0;
						PFCPwmOnDelay = 0;
					}
				}
				else if(sBatState.bit.bBatAvailable == 0)
				{
					sRecState.bit.bRecSource = 0;
					GPIO_InputRlyOff();
					DISABLE_ACPFC_ALL_PWM();
					DISABLE_DCPFC_ALL_PWM();
					DCDCPWMSTATE = DISABLE ;
				}	
			}
		}
		else if(sRecAuxState.bit.bMainRenewTimeOut)  // 有电池才工作
		{
			sRecState.bit.bRecSource = 1;
		}
		else if((sBatState.bit.bBatAvailable))   
		{	
			sRecState.bit.bRecSource = 2;
			sRecAuxState.bit.bBatColdBootFail = 0;
		}

	}
	else
	{
		sRecState.bit.bBattToMainsSwitch = 0;
		sRecState.bit.bMainsToBattSwitch = 0;
		sRecState.bit.bSwitchStage = 0;
	}

	if(sRecState.bit.bRecSource < 2)
		sBatState.bit.bBatSupply = 0;				//电池状态改捶诺?	
	else
		sBatState.bit.bBatSupply = 1;				//电池状态改为放电

}

/***************************************************************
函数名:vRec_Process()
描  述:整流动作执行模块
***************************************************************/
void vRec_Process(void )
{
//	int16_t	Temp;
	if(sRecOnOff.bit.bRecSumOnOff)
	{
		if(sRecState.bit.bRecStage > 0)
		{ 
			if((sRecState.bit.bRecStage == 1)	 
				//&& (ManualOnFlag == 1) // 面板开机后才起母线
				//&& (LedTestFlag == 1)
				&& (sLogicState.bit.b20ms)) 
			{
				if(sCommandSignal.bit.bPFCEnable)
				{
					RecSoftCount++;

					#if 0
					if(sRecState.bit.bRecSource == 1)
					{
						if(PFCPWMCmpLimit < PFC_PWM_CMP_LMT)	
							PFCPWMCmpLimit += 1;
						else
							PFCPWMCmpLimit = PFC_PWM_CMP_LMT;

						if(VoltPBusPID.RefValue < InvSetBusVolt)  
						{
							VoltPBusPID.RefValue += 9;	
						}	
						else
							VoltPBusPID.RefValue = InvSetBusVolt;
						
						if(VoltNBusPID.RefValue < InvSetBusVolt)
						{
							VoltNBusPID.RefValue += 9;
						}
						else
							VoltNBusPID.RefValue = InvSetBusVolt;
					}
					#endif

				
					//else if(sRecState.bit.bRecSource == 2)  // 电池软起
					{
						if(BatPWMCmpValueUpLimt < DCDC_UP_PWM_CMP_LMT)		
							BatPWMCmpValueUpLimt ++;
						else
							BatPWMCmpValueUpLimt = DCDC_UP_PWM_CMP_LMT;

						if(BatPBusPID.RefValue < BatModeBusVoltSet)  
						{
							BatPBusPID.RefValue += 6;	
						}	
						else 
							BatPBusPID.RefValue = BatModeBusVoltSet;
						
						if(BatNBusPID.RefValue < BatModeBusVoltSet)
						{
							BatNBusPID.RefValue += 6;
						}
						else
							BatNBusPID.RefValue = BatModeBusVoltSet;
					}
					
				}
				else if((sBatState.bit.bBatAvailable) || (sRecAuxState.bit.bMainRenewTimeOut))	
				{
					sCommandSignal.bit.bPFCEnable = 1;
				       ENABLE_DCPFC_ALL_PWM(); 
				}
				//else if(sRecAuxState.bit.bMainRenewTimeOut)
				//{
					//sCommandSignal.bit.bPFCEnable = 1;
					//GPIO_InputRlyOn();
				//}
				
				if(RecSoftCount >= REC_SOFT_TIME_CNT)
				{
					sRecState.bit.bRecStage = 2;
					
					VoltPBusPID.RefValue = InvSetBusVolt;
					VoltNBusPID.RefValue = InvSetBusVolt;
					PFCPWMCmpLimit = PFC_PWM_CMP_LMT;

					
					BatPBusPID.RefValue  = BatModeBusVoltSet;
					BatNBusPID.RefValue  = BatModeBusVoltSet;

					
					
					BatPWMCmpValueUpLimt = DCDC_UP_PWM_CMP_LMT;
					BatPWMCmpValueDnLimt = DCDC_DN_PWM_CMP_LMT;  
						
					RecSoftCount = REC_SOFT_TIME_CNT;
					sRecAuxState.bit.bSysPowered = 1;

					if(sRecState.bit.bRecSource == 1)
					{
						ENABLE_ACPFC_ALL_PWM();
						DISABLE_DCPFC_ALL_PWM();
						DCDCPWMSTATE = DISABLE ;
					}
				}
				
			}		
		}
		else 
			sRecState.bit.bRecStage = 1;
	}
	else
	{
		sRecState.bit.bRecStage = 0;
		sRecState.bit.bRecSource = 0;
		RecSoftCount = 0;

		BatPBusPID.SumError.s32 = 0;
		BatNBusPID.SumError.s32 = 0;
		VoltPBusPID.SumError.s32 = 0;
		VoltNBusPID.SumError.s32 = 0;
		
		VoltPBusPID.RefValue = 0;
		VoltNBusPID.RefValue = 0;
		//if((sCommandSignal.bit.bPFCEnable))	
		{
			sCommandSignal.bit.bPFCEnable = 0;
			DISABLE_ACPFC_ALL_PWM();
			DISABLE_DCPFC_ALL_PWM();
			DCDCPWMSTATE = DISABLE ;
			RecCount = 0;
			PFCPWMCmpLimit = 1;
			BatPWMCmpLimit = 1;
		}
	}

	//PFC锁定判断
	if(sRecAuxState.bit.bMainRenewTimeOut == 0)			//主路恢复延时到
		sRecState.bit.bPhaseLock = 0;
	else if(sRecState.bit.bPhaseLock == 0)
		sRecState.bit.bPhaseLock = 1;		//相位锁定


	//整流器启动完毕处理
	if(sRecState.bit.bRecStage == 2)
	{
		sInvAuxState.bit.bBpPermit = 1;
		sRecState.bit.bRecReady = 1;
	}
	else
	{
		sRecState.bit.bRecReady = 0;
		RecReadyCnt = 0;
	}

}



/***************************************************************
函数名:vRec_Behavior()
描  述:整流器行为控制
输入量:见子函数
输出量:见子函数
***************************************************************/
void vRec_Behavior(void )
{
	
	if((sRecOnOff.all & 0x7FFF)||((sInvOff.bit.bManualOff) && (sInvState.bit.bInvStage == 0)))
		sRecOnOff.bit.bRecSumOnOff = 0; // 手动关机关PFC 驱动
	else
		sRecOnOff.bit.bRecSumOnOff = 1;

	OffRecord1 |= (sRecOnOff.all & 0x0fff);
	OffRecord1 |= ((sInvOn.all & 0x000f) << 12);

	//vSCR_Soft_Start();
	//GPIO_InputRlyOn();
	vRec_Process();	
}



/***************************************************************
函数名:vInv_Onoff_PreDeal()
描  述:逆变开关机预处理
输入量:sInvOn,sInvOff	
输出量:sInvAuxState,sInvOn
***************************************************************/
void vInv_Onoff_PreDeal(void )
{
	if(sInvOn.bit.bSumOnOff)
	{
		if((sInvOff.all) || (sInvOn.half.LByte))
		{
			OffRecord2 |= sInvOff.all;
			sInvOn.half.HByte = 0;
		}

		InvAutoOnCounter = 0;			//无关机自启动计数器
	}
	else												//总开关位为关机
	{
		if((sInvOff.all == 0) && (sInvOn.half.LByte == 0))
		{
			sCommandSignal.bit.bInvOnInvalid = 0;
			
			if(sInvOn.all & 0x7F00)				//有开机命令
			{
				//if(InvAutoOn == 1)  // 调试用，正常不需要
					sInvOn.bit.bSumOnOff = 1;				//总开关机位为开机
				sInvOn.all &= 0x80FF;					//清所有开机位
			}
		}
		else
		{
			if((sInvOn.bit.bInvManualOn)
				&& ((sInvOff.all & 0x3fff)))	//除手动关机及自启动禁止关机
			{
				//sCommandSignal.bit.bInvOnInvalid = 1;	//整流器起动前手动按开机键
				sInvOn.bit.bInvManualOn = 0;  // 整流器起动前，该位被清除
			}
		}
		
              if(sCommandSignal.bit.bInvOnInvalid)
	  	{
	  	     if((sLogicState.bit.b20ms)&&(InvOnInvalidCnt <100))
			 	InvOnInvalidCnt++;
		     if( InvOnInvalidCnt>=50)
			     sCommandSignal.bit.bInvOnInvalid=0;	
	  	}  
		else
		{
		     InvOnInvalidCnt =0;
		}
		
		if(sInvOff.all)							//非自清除关机位则不开机
			InvAutoOnCounter = 0;
		else if(sLogicState.bit.b1ms)
		{
			InvAutoOnCounter++;
			if(InvAutoOnCounter >= 10)	// 10ms
			{
				sInvOn.bit.bInvAutoOn = 1;			//逆变开机
				sInvOn.half.LByte = 0;				//清自清除关机位
				InvAutoOnCounter = 0;
			}		
		}
	}
	
	sInvRunState.bit.bInvEnergyRelease = 0;
}




/***************************************************************
函数名:vInv_Process()
描  述:逆变动作执行模?输入量:sInvOn,sInvState,sLogicState
输出量:SoftStartCounter,sInvState,ACTRA
***************************************************************/
void vInv_Process(void )
{
	if(sInvOn.bit.bSumOnOff)					//逆变开关机总命令为开机
	{
		
		if(sInvState.bit.bInvStage > 0)			//逆变原处于开机状态
		{
			if(sInvRunState.bit.bBpInvSupply == 2)
			{
				sInvState.bit.bInvStage = 3;
				InvSoftStartCnt=50;
			}
			else if(InvSoftStartCnt >= 50)
			{
				sInvState.bit.bInvStage = 2;	
				InvSoftStartCnt = 50;
			}
			else if((sInvState.bit.bInvStage == 1) 
				&& (sLogicState.bit.b20ms))
			{
				InvSoftStartCnt++;		
				
			}
		}
		else if(sRecState.bit.bRecReady == 1)		//逆变原处于关机状态
		{
			TIM_SetCompare2(TIM1,PR_25K-500);
			ENABLE_INV_PWM();	 
			
			sInvState.bit.bInvStage = 1;			//置逆变开机状态
			sInvAuxState.bit.bInvPWMOn = 1;
			InvSwitchOffCnt = 0;
			InvSoftStartCnt = 0;					//软启动计时器清零			
		}
	}
	else if(sInvAuxState.bit.bInvPWMOn)
	{
		if(sLogicState.bit.b1ms)
			InvSwitchOffCnt ++;
		
		if((sInvRunState.bit.bBpInvSupply != 2) || (sInvState.bit.bOutShort)||(sRecOnOff.bit.b15VPowerLost==1)|| (InvSwitchOffCnt >= 30))
		{
			DISABLE_INV_PWM();
                 
			sInvState.bit.bInvStage = 0;				//逆变处于关机状态
			InvSoftStartCnt = 0;						//软启动计时器清零
			InvSwitchOffCnt = 0;
			sInvAuxState.bit.bInvPWMOn = 0;
		}
	}
	else if(sInvState.bit.bInvStage)				//总开关机命令为关机且逆变未处于关机状态
	{
		DISABLE_INV_PWM();
          
		sInvState.bit.bInvStage = 0;				//逆变处于关机状态
		InvSoftStartCnt = 0;						//软启动计时器清零
		InvSwitchOffCnt = 0;
	}

}




/***************************************************************
函数名:vInv_Trace()
描  述:逆变跟踪源判断模块
输入量:sWorkMode,sInvAuxState,sInvRunState,sParallelSignalT,
		sSpiIOInputFinal,sOutState		
输出量:sParallelSignalT,sInvState
***************************************************************/
void vInv_Trace(void )
{
	
	if(sInvState.bit.bInvStage == 0)
		return;

	if(sInvRunState.bit.bBpInvSupply == 2)	//本机逆变供电
	{

		if(sInvAuxState.bit.bBpInTrace == 0) //旁路不可跟踪
		{
			sInvState.bit.bAmpTarget  = 0;		//幅值跟踪额定
			sCommandSignal.bit.bSystemUnlock = 1;
		}
		//当逆变初始供电60ms内,如果旁路在跟踪范围内,逆变的幅值仍跟旁路
		else if(((InvSupplyCnt <= 30)||(sWorkMode.bit.bRuningMode))
			&&(sInvRunState.bit.bBpStatus == 0))
		{
			sInvState.bit.bAmpTarget  = 1;		//幅值跟踪旁路
			sCommandSignal.bit.bSystemUnlock = 0;
		}
		else
		{
			sInvState.bit.bAmpTarget  = 0;		//幅值跟踪额定
			sCommandSignal.bit.bSystemUnlock = 0;
		}

		if(sCommandSignal.bit.bSystemUnlock==0)
			sInvState.bit.bFreqTarget = 1;		//频率跟踪旁路
		else
			sInvState.bit.bFreqTarget = 0;		//本振
				
	}
	else		//本机非逆变供电
	{
		if(sInvAuxState.bit.bBpInTrace)		
		{
			sInvState.bit.bFreqTarget = 1;		
			sCommandSignal.bit.bSystemUnlock = 0;

			if(sInvRunState.bit.bBpStatus < 2)		
				sInvState.bit.bAmpTarget  = 1;	
			else
				sInvState.bit.bAmpTarget  = 0;	

		}
		else		
		{
			sInvState.bit.bFreqTarget = 0;		
			sInvState.bit.bAmpTarget  = 0;		
			sCommandSignal.bit.bSystemUnlock = 1;
		}
	}

	if(sInvState.bit.bFreqTarget == 0)
		InvDeltaPhaseStep = 0;


	if(sInvState.bit.bAmpTarget == 1)
		VModeInvStd = ((uint32_t)VBpRmsF*5793)>>12;
 	else if(sInvState.bit.bAmpTarget == 2)
 		VModeInvStd = ((uint32_t)VOutRmsF.DW.HWord*5793)>>12;		
	else
		VModeInvStd = SetInvVdStd;

	
}



/****************************************************************************************
函数名:vInv_Ready()
描  述:逆变待机判断
输入量:sWorkMode,sInvAuxState,sInvRunState,InvOnNum,
		sSpiIOInputFinal,sOutState
输出量:sLogicState,sInvState,sParallelSignalT
*****************************************************************************************/
void vInv_Ready(void )
{
	//chenjia	20081101逆变供电时bInvReady=1
	if(sInvRunState.bit.bBpInvSupply == 2)
	{
		sInvState.bit.bInvReady = 1;
	}
	else if(sInvAuxState.bit.bDCReady)
	{
		if((sCommandSignal.bit.bSystemUnlock) || (sInvRunState.bit.bBpStatus == 2))
		{
			sInvState.bit.bInvReady = 1;
		}
		else 
		{
			if((sInvState.bit.bAmpLock) && (sInvState.bit.bPhaseLock))	
			{
				sInvState.bit.bInvReady = 1;
			}
			else
			{
				sInvState.bit.bInvReady = 0;
			}
		}			  					
	}
	else
	{
		sInvState.bit.bInvReady = 0;
	}
}




/***************************************************************
函数名:vInv_Behavior()
描  述:逆变器行为控制
输入量:见子函数
输出量:见子函数
***************************************************************/
void vInv_Behavior(void )
{
	vInv_Onoff_PreDeal();
	vInv_Process();
	vInv_Trace();
	vInv_Ready();
}


/****************************************************************************************
函数名:vSwitch_Mode()
描  述:输出切换命令和切换模式判断
输入量:sParallelSignalT,sInvState,sInvAuxState,sSpiIOInputFinal
		sInvRunState,sWorkMode,sInvSystemFault
输出量:sSwitchMode
****************************************************************************************/
void vSwitch_Mode(void )
{
	if(sSwitchMode.bit.bOutSwitchStage > 0)	//切换过程中不作切换判断
		return;
	else
	{
		if((IfGPIO_OutputRLY()!=INV_RELAY_ON))  // 非逆变供电
		{
			sInvRunState.all &= 0xBCFF;
			ManualOffConfirm = 0;

			if((sInvState.bit.bInvStage >= 2) && (sInvOn.bit.bSumOnOff))
			{
				if((sInvState.bit.bInvReady)||((sWorkMode.bit.bRuningMode)&&(sIntFaultState.bit.bBpLostRapid)))	//当ECO旁路掉电时，为保证不断电可不用判断直流分量	ActTemp
				{	//不用旁路异常是因为旁路异常有可能是旁路一直没有供电，而快速掉电则是旁路有供电
					LockBpDelay = 0;
				
					if(sInvRunState.bit.bBpStatus == 2)
					{
						sSwitchMode.bit.bBPInvSwitch = 1;	// 切逆变
					}
					else if(sWorkMode.bit.bRuningMode)		//ECO模式
					{
						if(sInvRunState.bit.bBpStatus != 0)
						{
							sSwitchMode.bit.bBPInvSwitch = 1;	// 切逆变
						}		
					}
					else if((sInvAuxState.bit.bBpOverLoad == 0))
					{
						sSwitchMode.bit.bBPInvSwitch = 1;	// 切逆变
					}							
				}
				else if(sCommandSignal.bit.bSystemUnlock == 0)		//旁路可锁定，而逆变未准备好
				{
					if(sWorkMode.bit.bRuningMode)
					{
						if((sIntFaultState.bit.bBpSTSOpenRapid) || (sInvSystemFault.bit.bBpSTSOpen))
						{
							LockBpDelay = 0;
							sSwitchMode.all &= INV_BP_SW_CLEAR;
							sSwitchMode.all |= NO_INT_NO_CROSS_INV_SW;		 
						}
						else if(sInvRunState.bit.bBpStatus == 1)
						{
							if(sLogicState.bit.b20ms)
							{
								LockBpDelay++;
								if(LockBpDelay >= 1500)
								{
									LockBpDelay = 0;
									sSwitchMode.all &= INV_BP_SW_CLEAR;
									sSwitchMode.all |= NO_INT_NO_CROSS_INV_SW;		 
								}
							}
						}
					}
					else if((sInvAuxState.bit.bBpOverLoad == 0)
							&& (sInvAuxState.bit.bDCReady))
					{
						if((sWorkMode.bit.bParallelMode == 0))
						{
							if((sIntFaultState.bit.bBpSTSOpenRapid) || (sInvSystemFault.bit.bBpSTSOpen))		//此处没考虑并机其它机子仍有月返情况
							{
								sSwitchMode.all &= INV_BP_SW_CLEAR;
								sSwitchMode.all |= NO_INT_NO_CROSS_INV_SW;		//间断切换至逆变
							}
							else if(sLogicState.bit.b20ms)
							{
								LockBpDelay++;
								if(LockBpDelay >= 3000)		//超过1分钟则间断切换
								{
									LockBpDelay = 3000;
									
									sSwitchMode.all &= INV_BP_SW_CLEAR;
									sSwitchMode.all |= NO_INT_NO_CROSS_INV_SW;		//间断切换至逆变
								}
							}
						}
					}
				}
				else
				{
					LockBpDelay = 0;
				}
			}
			else
			{
				LockBpDelay = 0;
			}
		}
		else if((IfGPIO_OutputRLY()==INV_RELAY_ON))		//本机逆变供电
		{
			LockBpDelay = 0;
			sSwitchMode.bit.bCrossSwitch = 0;
	
			if(sInvOn.bit.bSumOnOff == 0)
			{
				sSwitchMode.all &= INV_BP_SW_CLEAR;
				sSwitchMode.all |= NO_INT_NO_CROSS_BP_SW;			//不间断切换至旁路
				
			}
			else if(sCommandSignal.bit.bManualOff)	//手动关机命令
			{

				if(sRecState.bit.bRecSource == 2)	//  先不关脉冲
				{
					sSwitchMode.all &= INV_BP_SW_CLEAR;	
					sSwitchMode.all |= NO_INT_NO_CROSS_BP_SW;			//不间断切换至旁路
				}
				else
				{	
					sInvOff.bit.bManualOff = 1;			//手动关机位
					sCommandSignal.bit.bManualOff = 0;
				}
			}
			else if(sWorkMode.bit.bRuningMode)			//ECO模式
			{
			       if(  (sInvRunState.bit.bBpStatus == 0))
				{
				       if((sLogicState.bit.b20ms == 1)&& (ECOSwitchCnt< 3000))
					     ECOSwitchCnt++;
					   
					if( (ECOSwitchCnt >= 3000) // 1min
					&&(sInvState.bit.bPhaseLock)
					&& (sInvState.bit.bAmpLock))
					{
						sSwitchMode.all &= INV_BP_SW_CLEAR;
						sSwitchMode.all |= NO_INT_NO_CROSS_BP_SW;				//不间断切换至旁路
						BpSideHoldCnt = 1;								//考虑到并机要置BPSIDE位
						ECOSwitchCnt = 0;
					}
				}
				else
				{
				      ECOSwitchCnt=0;
				}
			}
			else
			{
				sInvRunState.all &= 0x0BCFF;
			}
		}	

		
		if(((sBpState.all & 0x0008) && (VBpRmsF > VoltUpProtectPoint))
			&& (sInvRunState.bit.bBpInvSupply == 1) && (sSwitchMode.bit.bBPInvSwitch == 0))
			//加条件"无切换意愿"避免重复发切换指令
		{
			sSwitchMode.all &= INV_BP_SW_CLEAR;
			sSwitchMode.all |= INT_INV_SW;		//间断切换至逆变(实际上只是进入切换流程并不会切逆变)
		}

		sCommandSignal.all &= OFF_CONFIRM_CLEAR;
		
	}
}

/****************************************************************************************
函数名:vSwitch_Execute()
描  述:输出切换的结果执行
****************************************************************************************/
void vSwitch_Execute(void )
{
//       int16_t	TempA;
	if(sSwitchMode.bit.bBPInvSwitch == 1)	// 切逆变
	{
              if((sSwitchMode.bit.bOutSwitchStage == 0) &&(IfGPIO_OutputRLY()==BPS_RELAY_ON)) // 旁路供电
		{
			sSwitchMode.bit.bOutSwitchStage = 1;	
		}
		else if(sSwitchMode.bit.bOutSwitchStage == 1)
		{
			       if((sRecOnOff.bit.bEPO)
					|| (sInvOff.bit.bOutShort)
					|| (sInvRunState.bit.bOutForbid))
			      {
					sSwitchMode.bit.bBPInvSwitch = 0;
					sSwitchMode.bit.bOutSwitchStage = 0;
					NoSupplyConfirm = 2;		//相当于直接确认断电
			       }
				else
			   	{
			   		// 继电器约延时2ms开始动作，在空中约飞2ms
			   		if(((MainsCycleNum - MainsCycleCnt <= 18*4) && (MainsCycleNum - MainsCycleCnt >= 18*3))
			   		    ||((sWorkMode.bit.bRuningMode)&&(sIntFaultState.bit.bBpLostRapid))  // ECO 掉电切逆变
					) 
			   	       { 	
						GPIO_INVRlyOn();
						sSwitchMode.bit.bBPInvSwitch = 0;
						sSwitchMode.bit.bOutSwitchStage = 0;
			   		}
			   	}
		}
	}
	else if(sSwitchMode.bit.bBPInvSwitch == 2)		//切旁路
	{
		if((sSwitchMode.bit.bOutSwitchStage == 0) && (sInvRunState.bit.bBpInvSupply == 2))
		{
			sSwitchMode.bit.bOutSwitchStage = 1;
			SwitchStage1Time = InterruptCount;
		}
		else if(sSwitchMode.bit.bOutSwitchStage == 1)
		{
		       if((sBpState.bit.bBpFreqRange == 0 && sBpState.bit.bBpVoltRange == 0) // 旁路正常
		          || (sRecState.bit.bRecSource == 2)) // 电池模式下关机
		       {
		       	if((sRecOnOff.bit.bEPO)
				|| (sInvOff.bit.bOutShort)
				|| (sInvRunState.bit.bOutForbid)
				|| (sInvAuxState.bit.bBpPermit == 0))
				{
					sSwitchMode.bit.bBPInvSwitch = 0;
					sSwitchMode.bit.bOutSwitchStage = 0;
					NoSupplyConfirm = 2;		//相当于直接确认断电
			       }
				else
				{
				      if(InvCycleNum - InvCycleCnt < 6)  //接近 零点切换
					{  	
						if((sRecAuxState.bit.bNoMains)&&(sRecState.bit.bRecSource == 2))  // 市电异常
						{
							if(sCommandSignal.bit.bManualOff)
							{
								sInvOff.bit.bManualOff = 1;	//电池模式关机
								sCommandSignal.bit.bManualOff = 0;
							}
								
						}
						else
						{
							GPIO_BPSRlyOn();
							
							//if(sWorkMode.bit.bRuningMode != 1)
							//	sInvOff.bit.bManualOff = 1;			//  ECO  模式不关逆变
						}

						sSwitchMode.bit.bBPInvSwitch = 0;
				       	sSwitchMode.bit.bOutSwitchStage = 0;
				      	}
				}
				
		       }	
		}
	}

	
       if(sInvRunState.bit.bBpInvSupply ==1)
	{
		BpSideHoldBCnt++;
		if(BpSideHoldBCnt >= 36)
		{
			sBreakState.bit.bBpSideHoldConfirm = 1;
			BpSideHoldBCnt = 36;
			sBreakState.bit.bInvStatusConfirm = 0;
			InvStatusBCnt = 0;
		}
	}
	else if(BpSideHoldBCnt >= 5)
		BpSideHoldBCnt -= 5;
	else
	{
		BpSideHoldBCnt = 0;
		sBreakState.bit.bBpSideHoldConfirm = 0;
	}
	
	if(sInvRunState.bit.bBpInvSupply == 2)
	{
		InvStatusBCnt++;
		if(InvStatusBCnt >= 18)
		{
			sBreakState.bit.bInvStatusConfirm = 1;
			InvStatusBCnt = 18;
		}
	}
	else if(InvStatusBCnt >= 3)
		InvStatusBCnt -= 3;
	else
	{
		InvStatusBCnt = 0;
		sBreakState.bit.bInvStatusConfirm = 0;
	}
	if(sBreakState.bit.bInvStatusConfirm == 0)
		InvSupplyCnt = 0;
	else if((sLogicState.bit.b1ms) && (InvSupplyCnt< 400))
		InvSupplyCnt ++;





	if(sBreakState.bit.bInvStatusConfirm)
		NoInvSupplyCnt = 0;
	else if((sLogicState.bit.b1ms) && (NoInvSupplyCnt< 400))
		NoInvSupplyCnt ++;

	if(sInvRunState.bit.bBpInvSupply != 1)
		BpSupplyCnt = 0;
	else if((sLogicState.bit.b1ms) && (BpSupplyCnt< 400))
		BpSupplyCnt ++;
	
	if(sInvRunState.bit.bBpInvSupply == 2)
		NoSingleInvCnt = 0;
	else if((sLogicState.bit.b1ms) && (NoSingleInvCnt< 400))
		NoSingleInvCnt ++;
	
}


/****************************************************************************************
函数名:vOut_Switch()
描  述:输出切换模块,包函切换模式,切换过程处理,切换执行模块
输入量:见子模块
输出量:见子模块
****************************************************************************************/
void vOut_Switch(void )
{
	vSwitch_Mode();
	vSwitch_Execute();
}



/*********************************************************************
函数名:vAnalog_flag()
描  述:对由测量获得的模拟量进行标志化处理
*********************************************************************/
void vAnalog_Flag(void )
{
//	int16_t	Temp;
	uint16_t	i,j,Value;
//	int32_t	LTemp;

//主路标志化
	if(sRecSystemFault.bit.bNAbsent == 0)
	{
		sMainState.bit.bVoltRangeA = vMains_Vlot_Flag_Set(sMainState.bit.bVoltRangeA, VinARms);

		/*
		*频率状态
		*异常高
		*---------------------         _____________________
		*正常                          ↓  ↑
		*-------	    ______________________
		*异常低	    ↓  ↑
		*------------38--40------------70--72---------------
		*            1    2            3    4
		*各临界点的标么值均按50Hz计算
		*频率状态初始化为异常低
		*/
		switch(sMainState.bit.bMainFreqRange)
		{
			case 1:
				if(VinFreqFH.DW.HWord >= (MFreqUpProtPoint + FreqHalfHysteresis))
					sMainState.bit.bMainFreqRange = 4;
				else if(VinFreqFH.DW.HWord >= (MFreqDnProtPoint + FreqHalfHysteresis))
				sMainState.bit.bMainFreqRange = 2;
				break;
			case 2:
				if(VinFreqFH.DW.HWord >= (MFreqUpProtPoint + FreqHalfHysteresis))
					sMainState.bit.bMainFreqRange = 4;
					else if(VinFreqFH.DW.HWord <= (MFreqDnProtPoint - FreqHalfHysteresis))
					sMainState.bit.bMainFreqRange = 1;
				break;
			case 4:
				if(VinFreqFH.DW.HWord <= (MFreqDnProtPoint - FreqHalfHysteresis))
					sMainState.bit.bMainFreqRange = 1;
				else if(VinFreqFH.DW.HWord <= (MFreqUpProtPoint - FreqHalfHysteresis))
					sMainState.bit.bMainFreqRange = 2; 
				break;
			default:
				sMainState.bit.bMainFreqRange = 1;
			break;
		}
		
		if((sMainState.all & 0x5999)
//			|| (sIntFaultState.bit.bMainsLostRapid)
				)
			sRecAuxState.bit.bMainRange = 1;
		else
			sRecAuxState.bit.bMainRange = 0;
	}
	else
		sRecAuxState.bit.bMainRange = 1;

	
	if(sRecAuxState.bit.bMainRange == 0)
	{
		if(sRecAuxState.bit.bMainRenewTimeOut == 0)
		{
			if(sLogicState.bit.b20ms)
				MRecoverTime++;
			
			PowerWalkInTime = 7;    
			
			if(MRecoverTime >= PowerWalkInTime)  // 160ms
			{
				sRecAuxState.bit.bMainRenewTimeOut = 1;
				MRecoverTime= 0;
				SCRSoftTime = 0;
				TransAngle = 0;
			}
		}
	}
	else
	{
		sRecAuxState.bit.bMainRenewTimeOut = 0;
		MRecoverTime= 0;
//		VinVectDphaseF.s32 = 0;
		sRecAuxState.bit.bMainsSequence = 0;
	}

//旁路标志化
	if(VBpRmsOld != VBpRms)
	{
		sBpState.bit.bBpVoltRange = vBPVoltHysteresis_Flag(VBpRmsOld,VBpRms,sBpState.bit.bBpVoltRange);
		VBpRmsOld = VBpRms;
	}

	for(i=0;i<5;i++)									//旁路频率回差处理
	{
		if(sFreqRange.Status[i] == sBpState.bit.bBpFreqRange)
		{
			if(VinFreqFH.DW.HWord > BPFreq_Old)
			{
				Value = VinFreqFH.DW.HWord -sFreqRange.Half_gap;
				for(j=i;j<4;j++)
				{
					if(Value < sFreqRange.Bound[j])
						break;
				}
				sBpState.bit.bBpFreqRange = sFreqRange.Status[j];	
			}

			else
			{
				if(i > 0)
				{
					Value = VinFreqFH.DW.HWord +sFreqRange.Half_gap;
					for(j=i;j>0;j--)
					{
						if(Value > sFreqRange.Bound[j-1])
							break;
					}
					sBpState.bit.bBpFreqRange = sFreqRange.Status[j];
				}
			}

			break;
		}
	}

	BPFreq_Old = VinFreqFH.DW.HWord;

	if(((sBpState.all & 0x0099) == 0x0000)			//NoPOffEnhance
		&& (sIntFaultState.bit.bBpLostRapid == 0))
		sInvRunState.bit.bBpEmergency = 1;
	else
		sInvRunState.bit.bBpEmergency = 0;

	if(sLogicState.bit.b20ms)
	{
		if(sInvRunState.bit.bBpEmergency == 0)			//NoPOffEnhance
		{
			BpNormalConfirmCnt = 0;
			BpInTraceConfirmCnt = 0;
			if(sInvRunState.bit.bBpStatus < 2)
			{
				BpAbnormalConfirmCnt++;
				if(BpAbnormalConfirmCnt >= 3)
				{
					sInvRunState.bit.bBpStatus = 2;	//旁路超保护
					BpAbnormalConfirmCnt = 3;
				}
			}
		}
		else if(sInvRunState.bit.bBpStatus < 2)
		{
			if(sBpState.all & 0x0066)
			{
				sInvRunState.bit.bBpStatus = 1;		//旁路超跟踪
				BpInTraceConfirmCnt = 0;
			}
			else
			{
				BpInTraceConfirmCnt++;

				if(BpInTraceConfirmCnt >= 50)
				{
					sInvRunState.bit.bBpStatus = 0;	//旁路在跟踪范围内
					BpInTraceConfirmCnt = 50;
				}
			}
		}
		else
		{
			BpAbnormalConfirmCnt = 0;
			BpInTraceConfirmCnt = 0;

			if(BpNormalConfirmCnt < 250)
				BpNormalConfirmCnt++;
			else
			{
				BpNormalConfirmCnt = 250;
				sInvRunState.bit.bBpStatus = 1;		//旁路超跟踪
			}
		}

		//如果旁路异常而旁路又复供电且旁路瞬时正常则改旁路为超跟踪
		if((sInvRunState.bit.bBpEmergency) && (sInvRunState.bit.bBpInvSupply == 1)			//NoPOffEnhance
			&& (sInvRunState.bit.bBpStatus == 2))
		{
			BpNormalConfirmCnt = 250;
			sInvRunState.bit.bBpStatus = 1;
		}
	}

	if(BpLossIntg > 3000)		//120V-80V=40V	400*60/8=3000
	{
		sIntFaultState.bit.bBpLostRapid = 1;

		if(BpLossIntg > 6000)
			BpLossIntg = 6000;
	}
	else
	{
		if(BpLossIntg < 300)
			sIntFaultState.bit.bBpLostRapid = 0;
		
		if(BpLossIntg < 0)
			BpLossIntg = 0;
	}

	if(sIntFaultState.bit.bBpLostRapid)					//旁路掉电
		sInvRunState.bit.bBpStatus = 2;			//旁路超保护

	if((sBpState.bit.bBpFreqRange == 0)
		&& (VinARms > 853))
		sInvAuxState.bit.bBpInTrace = 1;			//旁路可跟踪
	else
		sInvAuxState.bit.bBpInTrace = 0;

//相位锁定判断
	if((sInvAuxState.bit.bBpInTrace) 
		&& (sInvState.bit.bInvStage > 1))
	{
		if((sLogicState.bit.b1ms))
		{
			if((abs(InvCycleNum*3 - MainsCycleNum) <= 6)
				 && ((BpInvDphase < 137) || (BpInvDphase > 3959)))	//12?			
				 PhaseLockCnt++;
			else if(PhaseLockCnt > 10)
				PhaseLockCnt -= 10;
			else
				PhaseLockCnt = 0;

			if(PhaseLockCnt>= 400)
			{
				sInvState.bit.bPhaseLock = 1;		//相位锁定
				PhaseLockCnt= 400;
			}
			else if(PhaseLockCnt< 360)
			{
				sInvState.bit.bPhaseLock = 0;
			}
		}
	}
	else
	{
		sInvState.bit.bPhaseLock = 0;
		PhaseLockCnt  = 0;
	}

//旁路过零判断
	if((VinARated < 0)
		&& ((MainsCycleNum - MainsCycleCnt) <= 12))
		sInvAuxState.bit.bBpCross = 1;
	else
		sInvAuxState.bit.bBpCross = 0;

//幅值锁定判断
	if(sLogicState.bit.b20ms)
	{
		if((sInvState.bit.bInvStage > 1)
			&& (sInvRunState.bit.bOutForbid == 0))
		{
			if(sInvState.bit.bAmpTarget  == 0)
			{
				AmpLockMode = 5793;
				AmpLockVolt = 0x1000;
			}
			else if(sWorkMode.bit.bBasicMode == 3)
			{
				AmpLockMode = ((uint32_t )VBpRmsF * 5793) >> 12;
				AmpLockVolt = VBpRmsF;
			}
			else
			{
				AmpLockMode = ((uint32_t )VOutRmsF.DW.HWord * 5793) >> 12;
				AmpLockVolt = VOutRmsF.DW.HWord;
			}
		


			if((abs(VInvModeRef - AmpLockMode) <= AMPLOCKPOINT)
				&& (abs(VInvRms - AmpLockVolt) <= AMPLOCKPOINT)
				&& (AmpLockVolt >= VoltDnProtectPoint) 
				&& (AmpLockVolt <= VoltUpProtectPoint))
			{
				AmpLockCnt++;
				if(AmpLockCnt>31)
					AmpLockCnt=31;
			}
			else if(AmpLockCnt>0)
				AmpLockCnt --;
			else
				AmpLockCnt = 0;

			if(AmpLockCnt>= 30)
				sInvState.bit.bAmpLock = 1;
			else if(AmpLockCnt < 28)
				sInvState.bit.bAmpLock = 0;
		}
		else
		{
			sInvState.bit.bAmpLock = 0;
			AmpLockCnt = 0;
		}
	}



	if(sBreakState.bit.bInvStatusConfirm)		//系统处于逆变侧
	{
		if(sLogicState.bit.b20ms)
		{
		//输出电压幅值判断
			if((VOutRmsShow < OUTVOLTNORMAL_LOW) 
				|| (VOutRmsShow > OUTVOLTNORMAL_HIGH))
			{
				OutAmpConfirm = 0;
				sOutState.bit.bOutputAmpStatus = 0;
			}	
			else if(OutAmpConfirm < 100)
				OutAmpConfirm++;

			if(OutAmpConfirm >= 100)
			{
				sOutState.bit.bOutputAmpStatus = 1;
				OutAmpConfirm = 100;
			}
			else
				sOutState.bit.bOutputAmpStatus = 0;
		}

		//输出电压频率判断
		if(sLogicState.bit.b20ms)
		{
			if(((abs(FreqRate - VOutFreq)) <= OUTFREQNORMAL)&&(OutFreqConfirm < 20))
				OutFreqConfirm++;
			else
				OutFreqConfirm --;

			if(OutFreqConfirm >= 20)
				sOutState.bit.bOutputFreqStatus = 1;
			else if(OutFreqConfirm < 19)
				sOutState.bit.bOutputFreqStatus = 0;
		}
	}
	else												//系统处于非逆变侧
	{
		sOutState.all &= 0x0FFFC;
		OutAmpConfirm = 0;
		OutFreqConfirm = 0;
	}

//切换前直流分量判断
	if((sInvState.bit.bInvStage > 0) && (sInvOn.bit.bSumOnOff))
	{
		if(sLogicState.bit.b20ms)
		{
			if((abs(VInvDCAvg)) <= INVDCREADY)	
				DCReadyCnt++;
			else if(DCReadyCnt > 2)
				DCReadyCnt -= 2;
			else
				DCReadyCnt = 0;

			if(DCReadyCnt >= 115)
			{
				sInvAuxState.bit.bDCReady = 1;
				DCReadyCnt = 115;
			}
			else if(DCReadyCnt < 100)
				sInvAuxState.bit.bDCReady = 0;
		}
	}
	else
	{
		DCReadyCnt = 0;
		sInvAuxState.bit.bDCReady = 0;
	}


/*	if(sLogicState.bit.b1ms)
	{
		if(sRecAuxState.bit.bMainsSequence < 3)
		{
			if(VinMode < (1697*3/2))			//1697 = 1200 * 2^0.5
			{
				MainsLostCnt ++;

				if(VinMode < (849*3/2))		//如果低于60V则加速判断
					MainsLostCnt += 4;
			
				if(MainsLostCnt >= 15)
				{
					MainsLostCnt = 3;
					sIntFaultState.bit.bMainsLostRapid = 1;
				}
			}
			else
			{
				MainsLostCnt = 0;
				sIntFaultState.bit.bMainsLostRapid = 0;
			}
			
			MainsLossIntg = 0;
		}
		else*/
		{
	 		if(MainsLossIntg > 3000)		//120V-80V=40V	400*60/8=3000
			{
				if(sRecState.bit.bPhaseLock)
					sIntFaultState.bit.bMainsLostRapid = 1;
				else
					MainsLossIntg = 0;

				if(MainsLossIntg > 6000)
					MainsLossIntg = 6000;
			}
			else
			{
				if(MainsLossIntg < 300)
					sIntFaultState.bit.bMainsLostRapid = 0;
		
				if(MainsLossIntg < 0)
					MainsLossIntg = 0;
			}
		}
	//}


	//判主路无需要快速判断,而恢复需要慢速判断
	if(VinARms < 500)
		sRecAuxState.bit.bNoMains = 1;
	else if(VinARms> 500)
		sRecAuxState.bit.bNoMains = 0;

	if((sLogicState.bit.bInitialReady) && (sRecAuxState.bit.bNoMains == 0))
	{
		if(sMainState.bit.bMainFreqRange == 2) 
			sRecAuxState.bit.bMainFreqErr = 0;
		else
			sRecAuxState.bit.bMainFreqErr = 1;
		if(sMainState.all & 0x0999) 
			sRecAuxState.bit.bMainVoltErr = 1;
		else
			sRecAuxState.bit.bMainVoltErr = 0;
		
	}
	else
	{
		sRecAuxState.bit.bMainFreqErr = 0;
		sRecAuxState.bit.bMainVoltErr = 0;
	}
}



/*********************************************************************
函数名:vBattery_Detect()
描  述:根据电池电压判断是否有电池
**********************************************************************/
void vBattery_Detect(void )
{
       if(sBatState.bit.bBatOffline==0)  //电池有
       {
	   	//-------电池电压高判断-------------------
	       if((VbatPFH.DW.HWord >= BatOverVolt))
		{
			if(sLogicState.bit.b20ms)
				BatOverVoltCnt++;

			if(BatOverVoltCnt >= 3000)
			{
				sBatState.bit.bBatOverVoltage = 1;		
				BatOverVoltCnt = 100;
			}
		}
		else if( (VbatPFH.DW.HWord <= (BatOverVolt - 30)))
		{
			BatOverVoltCnt = 0;
			sBatState.bit.bBatOverVoltage = 0;
		}
		//------------------------------------------------

		
	       if(abs(VbatPF.DW.HWord) <= NoBatJudgePoint)
		{
			if(sLogicState.bit.b1ms)
			{
				BatOffLineCnt++;
				if(BatOffLineCnt >= 10)
				{
					BatOffLineCnt = 10;
					sBatState.all = (sBatState.all | 0x01) & 0x0FEEF;	//置过电池无，清过压接反
                           	BatOnLineCnt =0;

					BatCheckDelayCnt = BatCheckDelayNum;

					GPIO_CHGOn();
					sRecAuxState.bit.bBatChecking = 0;
					sBatState.bit.bBatCheckingStart = 0;
				}
			}		
		 }
		 else if(BatOffLineCnt > 0)
		 {
			BatOffLineCnt--;
		 }
       }
	else
	{

		if((BatCheckingFlag) && (NoBatCheckCnt >= BatCheckDelayNum))
		{
			//sBatState.bit.bBatOffline = 0;			//电池有
		}
	
	}

	


	//清电池电压低处理
	if((sBatState.bit.bBatEOD)&&(sChargerState.bit.bBatChg))
	{
		if(sChargerState.bit.bBatChgType == 2)
			sBatState.bit.bBatEOD = 0;
		else if((sChargerState.bit.bBatChgType == 1)
			&& (sLogicState.bit.b20ms))
		{
			Chg5minCnt++;
			if(Chg5minCnt >= 15000)
			{
				sBatState.bit.bBatEOD = 0;
				Chg5minCnt = 0;
			}
		}
	}

	if(sBatState.all & BAT_FAULT_BIT)
		sBatState.bit.bBatAvailable = 0;
	else		
		sBatState.bit.bBatAvailable = 1;

}

/*=====================================================*/
//函 数 名:vBus_Protect(void)
//功能描述:母线电压保护
//输入变量:空
//输出变量:空
/*=====================================================*/
//#pragma CODE_SECTION(IPRG_BUS_PROTECT, "ramfuncs");

void  vBus_Protect(void)
{
	/*-----------------------------------------*/
	//母线过压软件保护
	/*-----------------------------------------*/
       if(sRecState.bit.bRecSource == 1 )
       {
		if((VoltBUSPF.DW.HWord >=BusProtPoint)||(VoltBUSNF.DW.HWord >= BusProtPoint))				
		{
			DISABLE_ACPFC_ALL_PWM();
		}
		else if((sCommandSignal.bit.bPFCEnable)&&(sRecState.bit.bSwitchStage == 0)
			&& (sRecOnOff.bit.bRecSumOnOff)&&(PFCOcStop==0) )
		{
			ENABLE_ACPFC_ALL_PWM();			
		}
       }
	   
       if((sRecState.bit.bRecSource >= 2) || (RecSoftCount < REC_SOFT_TIME_CNT))
       {
             if((VoltBUSPF.DW.HWord >=BusProtPoint) ||(VoltBUSNF.DW.HWord >= BusProtPoint))		
		{
			DCDCPWMSTATE = DISABLE ;
			DISABLE_ACPFC_ALL_PWM();

			// 考虑突卸载
			if(BatPBusPID.SumError.DW.HWord > 0)	
				BatPBusPID.SumError.DW.HWord = 0;
			
			if(BatNBusPID.SumError.DW.HWord > 0)	
				BatNBusPID.SumError.DW.HWord = 0;


		}
		else if((sCommandSignal.bit.bPFCEnable)&&(sRecState.bit.bSwitchStage == 0)
			&& (sRecOnOff.bit.bRecSumOnOff))
		{
			ENABLE_DCPFC_ALL_PWM();
		}
       }

	if(sInvState.bit.bInvStage == 0) // 逆变开启前打PFC 母线电压不断升高
	{
		//BusProtPoint =  InvSetBusVoltTemp+100;

		if(sRecState.bit.bRecSource == 1)
			BusProtPoint = InvSetBusVolt;
		else 
			BusProtPoint = BatModeBusVoltSet;
	}	
	else
	{
		if(sRecState.bit.bRecSource == 1)
			BusProtPoint = BUS_PFC_PROTECT;
		else 
			BusProtPoint = BUS_BAT_PROTECT;
	}
		
	
//防止切换或并机时旁路冲击逆变过压
	if(((InvSupplyCnt < 20) || (UpsSupplyNum > 1)) && (sInvRunState.bit.bBpInvSupply == 2)
		&& ((VoltBUSPF.DW.HWord > (BUS_INV_PROTECT+100)) || (VoltBUSNF.DW.HWord > (BUS_INV_PROTECT+100)))
		)
	{
		sInvAuxState.bit.bParaImpact = 1;
		sInvOn.bit.bParaImpact = 1;
		
	}
	else if(((sInvRunState.bit.bBpInvSupply == 2) && (sInvOn.bit.bSumOnOff))		//再次逆变供电才清零
		|| (sBreakState.bit.bInvStatusConfirm == 0))
	{
		sInvAuxState.bit.bParaImpact = 0;
	}

}

/*=====================================================*/
//函 数 名:vAgorithm_Aux_Deal(void)
//功能描述:控制算法部分的一部分处理
//输入变量:空
//输出变量:空
/*=====================================================*/
void vAgorithm_Aux_Deal()
{
	int16_t	Temp;
	
//母线电压等级调整

   if(sRecState.bit.bRecStage==2) 
    {
	     if(  VinARmsF.DW.HWord >= UTILITY_250V)
	     {
	              MainsOver235VCnt =0;
			MainsOver245VCnt=0;
			MainsUnder235VCnt =0;
			if((  VinARmsF.DW.HWord >= UTILITY_260V)&&(sLogicState.bit.b20ms) )
			{
			       MainsOver255VCnt=0;
				if((MainsOver265VCnt <500))
				     MainsOver265VCnt ++;
			}
			else if ((  VinARmsF.DW.HWord >= UTILITY_250V)&&(sLogicState.bit.b20ms))
			{
			       MainsOver265VCnt=0;
				if(MainsOver255VCnt <500)
				    MainsOver255VCnt ++;
			}
			if( MainsOver265VCnt >=20)
			{
			       if( (sLogicState.bit.b20ms)&&(InvSetBusVolt < BUS_REF_POINT3)) // 415V
			            InvSetBusVolt  ++;  
			}
			else if(MainsOver255VCnt>=20)
			{
			       if( (sLogicState.bit.b20ms)&&(InvSetBusVolt < BUS_REF_POINT2)) // 390V
			            InvSetBusVolt ++;   
			}
				
	     }
	     else if((  VinARmsF.DW.HWord >= UTILITY_235V))
	     {
	              MainsOver255VCnt=0;
		       MainsOver265VCnt =0;
		       MainsUnder235VCnt =0;
			if((  VinARmsF.DW.HWord >= UTILITY_245V)&&(sLogicState.bit.b20ms))
			{
			     MainsOver235VCnt=0;
			     if(MainsOver245VCnt <500)
			          MainsOver245VCnt++;
			}
		       else if((  VinARmsF.DW.HWord >= UTILITY_235V)&&(sLogicState.bit.b20ms))
		       {
		              MainsOver245VCnt=0;
		              if(MainsOver235VCnt <500)
				    MainsOver235VCnt ++;
		       }
			if( MainsOver245VCnt >=20)
			{
			        if( (sLogicState.bit.b20ms)&&(InvSetBusVolt < BUS_REF_POINT2)) // 390V
			            InvSetBusVolt  ++;  
			        else if ( (sLogicState.bit.b20ms)&&(InvSetBusVolt > BUS_REF_POINT2)) // 390V
			           InvSetBusVolt--;
			}
			else if(MainsOver235VCnt>20)
			{
			        if ( (sLogicState.bit.b20ms)&&(InvSetBusVolt > BUS_REF_POINT2)) // 390V
			           InvSetBusVolt--;
			}
	     }
	     else// if(  VinARmsF.DW.HWord < UTILITY_230V)
	     {
	             MainsOver235VCnt=0;  
	             MainsOver245VCnt=0;
		      MainsOver255VCnt=0;	 
		      MainsOver265VCnt=0;	 
	             if((sLogicState.bit.b20ms)&&(MainsUnder235VCnt <500))
				MainsUnder235VCnt ++;
			if( MainsUnder235VCnt >=10)
			{
			      switch(sWorkMode.bit.bOutVolt)
			        {
			            case 0:
					default:		
			                InvSetBusVolt = BUS_REF_POINT;
			                break;
			             case 1:
			                InvSetBusVolt = BUS_REF_POINT;
			                break;
			             case 2:
			                InvSetBusVolt = BUS_REF_POINT2;
			                break;
			        }
			}
	     }
    }
   else
   {
         MainsUnder235VCnt=0;
         MainsOver235VCnt=0;  
         MainsOver245VCnt=0;
        MainsOver255VCnt=0;	 
        MainsOver265VCnt=0;
         switch(sWorkMode.bit.bOutVolt)
        {
            case 0:
		default:		
                InvSetBusVolt = BUS_REF_POINT;
                break;
             case 1:
                InvSetBusVolt = BUS_REF_POINT;
                break;
             case 2:
                InvSetBusVolt = BUS_REF_POINT2;
                break;
         }
    }
	
//整流控制限幅
	Temp = (VoltBUSPF.DW.HWord + VoltBUSNF.DW.HWord) - (VoltPBusPID.RefValue + VoltNBusPID.RefValue);
	if((Temp < -800) && (abs(IInvRated) > 2048))  
	{
		if(VoltPBusPID.SumError.DW.HWord < 0)	VoltPBusPID.SumError.DW.HWord = 0;
		if(VoltNBusPID.SumError.DW.HWord < 0)	VoltNBusPID.SumError.DW.HWord = 0;

		
	}

		
	if(VoltPBusPID.SumError.DW.HWord > VoltPBusPID.LimitMax)	VoltPBusPID.SumError.DW.HWord = VoltPBusPID.LimitMax;
	else if(VoltPBusPID.SumError.DW.HWord < VoltPBusPID.LimitMin)	VoltPBusPID.SumError.DW.HWord = VoltPBusPID.LimitMin;
	
	if(VoltNBusPID.SumError.DW.HWord > VoltNBusPID.LimitMax)	VoltNBusPID.SumError.DW.HWord = VoltNBusPID.LimitMax;
	else if(VoltNBusPID.SumError.DW.HWord < VoltNBusPID.LimitMin)	VoltNBusPID.SumError.DW.HWord = VoltNBusPID.LimitMin;

	if(ImianPID.Ap_SumError.DW.HWord > ImianPID.LimitMax)	ImianPID.Ap_SumError.DW.HWord = ImianPID.LimitMax;
	else if(ImianPID.Ap_SumError.DW.HWord < ImianPID.LimitMin)	ImianPID.Ap_SumError.DW.HWord = ImianPID.LimitMin;
	if(ImianPID.An_SumError.DW.HWord > ImianPID.LimitMax)	ImianPID.An_SumError.DW.HWord = ImianPID.LimitMax;
	else if(ImianPID.An_SumError.DW.HWord < ImianPID.LimitMin)	ImianPID.An_SumError.DW.HWord = ImianPID.LimitMin;

		
	if(IPBattChgPID.SumError.DW.HWord > 5000)		IPBattChgPID.SumError.DW.HWord = 5000;
	else if(IPBattChgPID.SumError.DW.HWord < 0)		IPBattChgPID.SumError.DW.HWord = 0;

	if(INBattChgPID.SumError.DW.HWord > 5000)		INBattChgPID.SumError.DW.HWord = 5000;
	else if(INBattChgPID.SumError.DW.HWord < 0)		INBattChgPID.SumError.DW.HWord = 0;

//逆变控制限幅
	if(VInvDCIngt.DW.HWord > 820)	VInvDCIngt.DW.HWord = 820;
	else if(VInvDCIngt.DW.HWord < -820)	VInvDCIngt.DW.HWord = -820;
	
	
	if(VInvPid.SumError.DW.HWord > VInvModeRef)	VInvPid.SumError.DW.HWord = VInvModeRef;
	else if(VInvPid.SumError.DW.HWord < (-VInvModeRef))	VInvPid.SumError.DW.HWord = -VInvModeRef;

	if((sLogicState.bit.b1ms) && (sRecState.bit.bRecSource == 1))
	{
		if(((abs(VoltPBusPID.Error) > 600)&&(abs(VoltNBusPID.Error) > 600))
			&&(abs(IInvRated) > 1024))
		{
			VoltPBusPID.Kp = 12000;
			VoltPBusPID.Ki = 150;
			VBusNormalCnt = 0;
			
			VoltNBusPID.Kp = VoltPBusPID.Kp;
			VoltNBusPID.Ki = VoltPBusPID.Ki;
		}
		else
		{
			if(VBusNormalCnt < 200)
				VBusNormalCnt ++;
				
			if(VBusNormalCnt >= 200)
			{
				sRecState.bit.bLowLevelReg = 0;

				 switch(InputCurrRange)
				 {
  					 case 0:
   						if(IaInRmsF.DW.HWord >= 800)
     						InputCurrRange = 1;					

						VoltPBusPID.Kp = 12000;
						VoltPBusPID.Ki = 96;
						//Ikp_Std = 512;
						//PFCDeltaTheta = 96;

					break;
 
   					case 1:
   						 if(IaInRmsF.DW.HWord <= 500)
 							InputCurrRange = 0;
   						 else if(IaInRmsF.DW.HWord >= 2000)
     						InputCurrRange = 2;

						 VoltPBusPID.Kp = ScopeTemp.DW.HWord;
						 VoltPBusPID.Ki = ScopeTemp.DW.LWord;
						 //Ikp_Std = 520;
						 //PFCDeltaTheta = 80;
 
   					 break;
 
   					case 2:
  						if(IaInRmsF.DW.HWord <= 1500)
   							InputCurrRange = 1;
                        if(sInvState.bit.bInvOverload) //过载调节加大
                        {
                            VoltPBusPID.Kp = 6000;
						    VoltPBusPID.Ki = 64;
                        }
					    else
					 	{
					 	 	VoltPBusPID.Kp = ScopeTemp.DW.HWord;//2140
 						    VoltPBusPID.Ki = ScopeTemp.DW.LWord;//30
					 	}

							
   					break;

					default:
   					break;
				}
				
				VoltNBusPID.Kp = VoltPBusPID.Kp;
				VoltNBusPID.Ki = VoltPBusPID.Ki;
			}
		}
	}
	else if((sLogicState.bit.b1ms)&&(sRecState.bit.bRecSource == 2))
	{
		sRecState.bit.bLowLevelReg = 1;
		
		if(((abs(BatPBusPID.Error) > 600)||(abs(BatNBusPID.Error) > 600))
			&&(abs(IInvRated) > 1024))
		{
			BatPBusPID.Kp = 13600;
			BatPBusPID.Ki = 70;
			VBusNormalCnt = 0;
		}
		else
		{
			if((VBusNormalCnt < 200))
				VBusNormalCnt ++;
				
			if(VBusNormalCnt >= 200)
			{
				 switch(InputCurrRange)
				{
  					 case 0:
   						if(IaInRmsF.DW.HWord >= 800)
     						InputCurrRange = 1;					

						BatPBusPID.Kp = 20000;
						BatPBusPID.Ki = 48;
						break;
 
   					case 1:
   						if(IaInRmsF.DW.HWord <= 500)
 							InputCurrRange = 0;
   						else if(IaInRmsF.DW.HWord >= 2000)
     						InputCurrRange = 2;

						BatPBusPID.Kp = 13600;
						BatPBusPID.Ki = 48;
   					break;
 
   					case 2:
  						if(IaInRmsF.DW.HWord <= 1500)
   							InputCurrRange = 1;

						BatPBusPID.Kp = 13600;
						BatPBusPID.Ki = 48;
   					break;

					default:
   					break;
				}
			}
		}
		BatNBusPID.Kp = BatPBusPID.Kp;
		BatNBusPID.Ki = BatPBusPID.Ki;
	}

	if(sRecState.bit.bRecSource == 1)
	{
		if(sInvState.bit.bInvOverload)
			ImianPID.Kp = Ikp_Weak;
		else
			ImianPID.Kp = Ikp_Std;
	}
	else if(sRecState.bit.bRecSource == 2)
	{
		ImianPID.Kp = Ikp_Batt;
	}


	if(VInvSinRef >= 0)
	{
		InvPWMDnLmt = INVPWM_DN_LMT;
	}
	else
	{
		InvPWMUpLmt = INVPWM_UP_LMT;
	}
		
}


/*=====================================================*/
//函 数 名:vChg_Volt_Reg(void)
//功能描述:将充电电压环移至主程序，减轻中断执行负担
//输入变量:空
//输出变量:空
/*=====================================================*/
void vChg_Volt_Reg()
{
	int32_t	LTemp;
	
	if((sChargerState.bit.bBatChg) && (sChargerState.bit.bChgBreak == 0))
	{
		VPBattChgPID.Error = VChgSet - VbatPFH.DW.HWord;

		if(sLogicState.bit.b1ms)
		{
			LTemp = (int32_t)VPBattChgPID.Error * VPBattChgPID.Ki + VPBattChgPID.SumError.s32;
			
			if(VPBattChgPID.Error < 0)	//  充电电压高于设定值
				VPBattChgPID.SumError.s32 = LTemp - (VPBattChgPID.SumError.s32 >> 11); //原单单中断处理移14位
			else if(VPBattChgPID.Error > 30)	// 充电电压低于设定值3V 以上
				VPBattChgPID.SumError.s32 = LTemp;

			if(VPBattChgPID.SumError.DW.HWord > IChgSet)
				VPBattChgPID.SumError.DW.HWord = IChgSet;
			else if(VPBattChgPID.SumError.DW.HWord < -IChgSet)
				VPBattChgPID.SumError.DW.HWord = -IChgSet;

			IPBattChgPID.RefValue = VPBattChgPID.SumError.DW.HWord;
		}

		if(IPBattChgPID.SumError.DW.HWord > IChgIntgMAX_P)
			IChgIntgMAX_P = IPBattChgPID.SumError.DW.HWord;

		//此限幅可不断调整
		if(IPBattChgPID.SumError.DW.HWord > IChgPLmtUpOut)
			IPBattChgPID.SumError.DW.HWord = IChgPLmtUpOut;
		else if(IPBattChgPID.SumError.DW.HWord < 0)
			IPBattChgPID.SumError.DW.HWord = 0;

		//如果充电电压高,则分两档调低充电限幅	
		if(sIntChargeState.bit.bPVoltHigh1) //bit5
		{
			if(sIntChargeState.bit.bPVoltHigh2 == 0) //bit6
			{
				if(VPBattChgPID.Error <= -50)
				{
					IChgPLmtUpOut = IChgIntgMAX_P - 100;
					IChgIntgMAX_P = IChgPLmtUpOut - 50;
					sIntChargeState.bit.bPVoltHigh2 = 1;	// 充电电压比给定值高5V
				}
			}
		}
		else if(VPBattChgPID.Error <= -10)
		{
			IChgPLmtUpOut = IChgIntgMAX_P - 30;
			IChgIntgMAX_P = IChgPLmtUpOut - 10;
			sIntChargeState.bit.bPVoltHigh1 = 1;	// 充电电压比给定值高1V
			VChgPLmtValue = VChgLmtValue;
		}

		if(VPBattChgPID.Error >= 10)		// 充电电压小于给定值1V 以上
		{
			sIntChargeState.bit.bPVoltHigh1 = 0;	
			sIntChargeState.bit.bPVoltHigh2 = 0;
			if(IPBattChgPID.SumError.DW.HWord == IChgPLmtUpOut)
			{
				VChgPLmtValue = VbatPFH.DW.HWord;

				if(sLogicState.bit.b1min)
					IChgPLmtUpOut += 3;
			}
		}
	}
	else if(sChargerState.bit.bBatChg == 0)
	{
		IChgIntgMAX_P = 0;
		sIntChargeState.all = 0;
		ChgPWMCmpLimit = 0;  
		IChgPLmtUpOut = 0;
		IChgNLmtUpOut = 0;
		VPBattChgPID.SumError.s32 = 0;
	}

	//正负充电电流积分限幅本身需要限幅,此限幅由均充电压值加上20V来决定
	if(IChgPLmtUpOut < 5)	IChgPLmtUpOut = 5;
	else if(IChgPLmtUpOut > VChgLmtValue)	IChgPLmtUpOut = VChgLmtValue;
	
}



void vBordTest(void)
{

	 FirstAddr_test=0xAAAA;
	 SeconAddr_test=0xBBBB;
	 ThirdAddr_test=0xCCCC;
	 FourAddr_test =0xDDDD;
	 FifthAddr_test=0xEEEE;
	 SixthAddr_test=0xFFFF;	


/*	
//=================================
//测试ADC转换时间
//转换时间:2.56us = 单通道转换时间0.16us*16
//ADC处理时间(加校正):3.84us
//================================
	PieCtrlRegs.PIEIER1.bit.INTx1 = 0;	 		//使能SEQ1 CPU级中断
	AdcRegs.ADCTRL2.bit.RST_SEQ1 = 1;			//序列发生器复位
	AdcRegs.ADCST.bit.INT_SEQ1_CLR = 1;			//清中断标志
	SET_WATCHDOG();								//WD清硬件看门狗
	STARTADC();
	while(AdcRegs.ADCST.bit.INT_SEQ1 == 0);
	ADCcalibrationDriverUpdate(&adc);			//ADC转换结果校正
	
	CLR_WATCHDOG();
//================================	
*/


}


/*********************************************************************
函数名:vCharger_Manage()
描  述:充电器自检判断、充电电流大小判断、均浮充管理、充电时断电池判断
		是否充电、电池充电电压校正
**********************************************************************/
void vCharger_Manage(void )
{					
	//判断是否进行充电
	if((sRecAuxState.bit.bMainRange == 0)
		&& (sRecState.bit.bRecSource == 1)
		&& (sBatState.bit.bBatOffline == 0)
		&& (sBatState.bit.bBatFault == 0)
		&& (sRecAuxState.bit.bBatChecking == 0)		//无电池自检命令
		&& (sBatState.bit.bBatOverVoltage == 0)
			&& (sRecOnOff.bit.b15VPowerLost ==0)      //内部电源正常
		&& (sRecSystemFault.bit.bBatPChgFault == 0)
		&& (sBatState.bit.bBatOffline == 0)
		)
	{
		if(sLogicState.bit.b20ms)
		{
			Chg5sCnt++;
			if(Chg5sCnt >= 250)
			{
				sChargerState.bit.bBatChgPermit = 1;
				Chg5sCnt = 250;
			}
		}
	}
	else
	{
		sChargerState.bit.bBatChgPermit = 0;
		Chg5sCnt = 0;
	}

	if(sChargerState.bit.bBatChgPermit)				//充电允许
	{
		sChargerState.bit.bBatChg = 1;
		sChargerState.bit.bBatChgType = 1;		

		if(VbatPFH.DW.HWord > 274)		// 27.4V
		{
			GPIO_CHG_LEVEL_LOW();
		}
		else if(VbatPFH.DW.HWord < 270)	// 27.0V
		{
			GPIO_CHG_LEVEL_HIGH();
		}
	}
	else				
	{
		sChargerState.bit.bBatChg = 0;
		sChargerState.all &= 0x0E2F0;
		GPIO_CHG_LEVEL_LOW();
	}


	// 每分钟关充电，用于判断电池有无20140924
	if(sRecAuxState.bit.bBatChecking == 0)
	{
		if((SecondCount & 0x003F) == 0)
		{
			sChargerState.bit.bChgBreak=1;		// 一分钟检测一次
		}
		else
		{
			sChargerState.bit.bChgBreak=0;
			NoBatCheckCnt=0;
		}

		if(sChargerState.bit.bChgBreak == 1)
		{
			if(NoBatCheckCnt <= BatCheckDelayNum)
			{
				GPIO_CHGOff();
				BatCheckingFlag = 1;

				if((sBatState.bit.bBatOffline) && (abs(VbatPF.DW.HWord) <= NoBatJudgePoint))
				{
					BatCheckingFlag = 0;
					NoBatCheckCnt = BatCheckDelayNum + 1;
				}
				else if((abs(VbatPF.DW.HWord) > NoBatJudgePoint)
					&&(NoBatCheckCnt>=BatCheckDelayNum))
				{
					sBatState.bit.bBatOffline = 0;	// 清电池无
				}

				if(sLogicState.bit.b1ms)
					NoBatCheckCnt ++;
			}
			else
			{
				GPIO_CHGOn();
				BatCheckingFlag = 0;
			}

		}
		else if(BatCheckingFlag == 0)
		{
			GPIO_CHGOn();
		}

	}
}
/***************************************************************
函数名:vBat_DChgCalc()
描  述:电池后备时间和容量率计算
***************************************************************/
void vBat_DChgCalc(void )
{
	uint16_t		TempA;
	uint32_t		TempB;

	if((sBatState.bit.bBatOffline==0)
		&& (sBatState.bit.bBatReverse == 0)
		&& (sBatState.bit.bBatOverVoltage == 0)
		&& (sLogicState.bit.bInitialReady))
		//&& (sChargerState.bit.bBatChg || sBatState.bit.bBatSupply))
	{

		//=======================初始化数据=======================
		BatPNodeU    = (VbatPFH.DW.HWord/BatNum)*10;		//正组电池(一节) 实际端电压, 100倍定标
		BatNodeUmin = BatPNodeU;	//(BatPNodeU <= BatNNodeU)?BatPNodeU:BatNNodeU;

		BatStandardC = (uint32_t )BatSingleCapacity * 3600;		//电池标称容量,单位A*s
			
		if((sBatState.bit.bBatCapInitComp==0)||BatPrecentInitialCnt)
		{	
			if(sBatState.bit.bBatCapInitComp == 0)
			{
				sBatState.bit.bBatCapInitComp = 1;
				BatPrecentInitialCnt = 1;
			}
			
			if(sLogicState.bit.b1ms)
				BatPrecentInitialCnt++;

			if(BatPrecentInitialCnt>50)					//初始化延时
				BatPrecentInitialCnt = 0;
			
			if(sBatState.bit.bBatCapReCalc==0)
			{
				sBatState.bit.bBatCapReCalc = 1;
				
				if(BatNodeUmin>1350)
					BatPercentC = 98;
				else if(BatNodeUmin>1300)
					BatPercentC = 95;
				else if(BatNodeUmin>1280)
					BatPercentC = 85;
				else if(BatNodeUmin>1260)
					BatPercentC = 70;
				else if(BatNodeUmin>1240)
					BatPercentC = 55;
				else if(BatNodeUmin>1200)
					BatPercentC = 30;
				else if(BatNodeUmin>1120)
					BatPercentC = 14;
				else
					BatPercentC = 10;
				
				BatPCr = BatStandardC;
				BatPCr = ((uint32_t )BatPercentC*BatPCr)/100;		//按电池容量率来算剩余容量
				BatNCr = BatPCr;
			}
		}

		if(sLogicState.bit.b20ms)
		{
			if(1)
			{
				TempB =((uint32_t )OutActivePower * RatingCapacity* 1000 + 2048)>>12;
				
				//TempB = OutActivePower;
				//92%效率算对应4452加上70W的损耗,计算结果单位为0.1W所以要乘10每节电池6个jar
				BatDChgPWTemp = (((uint32_t )TempB * 44522 >> 12) + 700*1)/(BatNum * 6);
			}			
			BatDchargPWSum += BatDChgPWTemp;	//92的效率加上70W的损耗
			
			OutPowerCnt ++;		
			
			if(OutPowerCnt >= 50)//			//1S
			{
				OutPowerCnt = 0;

				//==计算1s内平均功率==
				BatDChgPWAvr = BatDchargPWSum / 50;
				BatDchargPWSum = 0;

				if((abs(BatDChgPWAvr - BatTimeDchgPWAvg) > (1 * 24))	//按32节算约有500W的总负载变化
					&& (OutPowerCalcCnt > 1))		//OutPowerCalcCnt为1时表示刚刚变载进入稳定而为0时表示前1秒变载不稳定
				{//这1秒内的平均负载不准确，因为有可能是在1秒的开始也有可能在1秒的结束处变载的
					OutPowerCalcCnt = 0;
				}
				else if(OutPowerCalcCnt == 0)
				{
					OutPowerCalcCnt = 1;
					BatDchgPWSum = BatDChgPWAvr;
					BatTimeDchgPWAvg = BatDChgPWAvr;
					
					BatDChgAllT100 = vReverseCheckTab(BatTimeDchgPWAvg,SCISetBatEODVolt);
					
					BatDChgAllT = ((uint32_t )BatSingleCapacity * BatDChgAllT100)/100;	// 分钟单位
					{//
						if(sBatState.bit.bBatSupply)
							TempA = 99;			//考虑小数点后直接舍弃放电时容量率会误减1
						else
							TempA = 100;
						EquDchgTime = ((uint32_t )BatDChgAllT * (abs(TempA - BatPercentC)) * 60)/100;	//单位秒
//						BatSupplyInitialBit = 1;			// 待修改
					}
				}
				else if(OutPowerCalcCnt < 10)
				{
					OutPowerCalcCnt ++;
					
					BatDchgPWSum += BatDChgPWAvr;

					if((BatDChgAllTOld > 0) && (OutPowerCalcCnt == 10))
					{
						BatTimeDchgPWAvg = BatDchgPWSum/OutPowerCalcCnt;

						BatDChgAllT100 = vReverseCheckTab(BatTimeDchgPWAvg,SCISetBatEODVolt);
					
						BatDChgAllT = ((uint32_t )BatSingleCapacity * BatDChgAllT100)/100;
						
						EquDchgTime = ((uint32_t )BatDChgAllT * (100 - BatPercentC) * 60)/100;
						
						if((sBatState.bit.bBatSupply)&&(sRecAuxState.bit.bBatChecking == 0))								//电池逆变供电
							sBatAgingState.bit.bOutCapacityChange = 1;
					}
				}
				else
					BatDChgAllTOld = BatDChgAllT;
			}
		}

//=================电池供电，放电电量计算================
		if(sBatState.bit.bBatSupply)
		{
			//=============判断电池EOD点===============
			//2009-4-29 zhengkk 完全不考虑内阻
			if(sLogicState.bit.b1ms)
			{
				if(((VbatPFH.DW.HWord <= BatEODVolt))
					&& (sRecSystemFault.bit.bRecFault == 0))
				{
					BatEODCnt++;
					
					if(BatEODCnt >= 4000)	//	//4S
					{
						sBatState.bit.bBatEOD = 1;
						sBatAgingState.bit.bAgingStateChecking = 0;
						BatEODCnt = 4000;
					}
				}
				else if(BatEODCnt > 0)
				{ 
					BatEODCnt--;
				}
			}
			
			if(sLogicState.bit.b20ms)
			{
				BatDchargCnt++;
				
				if((BatDchargCnt >= 50) && (BatPercentC <= 100))//			//1S
				{
					BatDchargCnt = 0;

					ActualDchgTime ++;
					EquDchgTime ++;		//放电时间累加,单位s
//					if(BatSupplyInitialBit==1)
					{
						BatPercentC = ((((uint32_t )BatDChgAllT * 60) - EquDchgTime/*-ActualDchgTime*/) * 100)/BatDChgAllT/60;
						
						if( BatPercentC<1 )
							BatPercentC = 0;
						if(BatPercentC>100)
							BatPercentC = 99;
							
						BatPCr = (BatStandardC * BatPercentC)/100;
						BatNCr = BatPCr;
					}
				}//end of if(BatDchargCnt==50)


			}//end of if(sLogicState.bit.b20ms==1)

		}//end of if(sBatState.bit.bBatSupply)
		
//===========电池充电，充电电量计算=============
		else if(sChargerState.bit.bBatChg)
		{
			ActualDchgTime = 0;	//放电时间累加,单位s
			
			BatEODCnt = 0;
			
			if(sLogicState.bit.b20ms)
			{
				BatChargCnt++;
				BatPChargISum += ((uint32_t )IchgPF.DW.HWord*ACCurrFactor)>>12;
				BatNChargISum += ((uint32_t )IchgNF.DW.HWord*ACCurrFactor)>>12;
				
				if(BatChargCnt >= 50)		//		//1S
				{
					//==计算电池1s内平均电流和放电电量==
					BatPChargIAvr = BatPChargISum  / 50;
					BatNChargIAvr = BatNChargISum  / 50;

					if(VbatPFH.DW.HWord < 270)
					{
						BatPChargIAvr  = 8;
						BatNChargIAvr  = 8;
					}
					else
					{
						BatPChargIAvr  = 2;
						BatNChargIAvr  = 2;
					}
					
					BatPChargISum = 0;
					BatNChargISum = 0;
					BatChargCnt  = 0;

					//20111207考虑有的电池充很长时间一直显示为百分之七八十，充电电流考虑保底保证24小时充满
					//24小时充满则充电电流为总容量A*s/24/60/60
					TempA = (BatStandardC * 10) / 3600 / 24;
					if(TempA == 0)	TempA = 1;
					if(BatPChargIAvr < TempA)			BatPChargIAvr = TempA;
					if(BatNChargIAvr < TempA)			BatNChargIAvr = TempA;

					//==计算正组电池充电效率==
					
					BatPChargC = ((uint32_t )BatPChargIAvr * 51) >> 6;		//近似按80%的充电效率
					if(BatPChargC == 0)		BatPChargC = 1;		//细微充电按最小单位计算	1A*s
					
					BatNChargC = ((uint32_t )BatNChargIAvr * 51) >> 6;
					if(BatNChargC == 0)		BatNChargC = 1;		//细微充电按最小单位计算

					BatPCr += BatPChargC;
					BatNCr += BatNChargC;
					if(BatPCr > BatStandardC)	BatPCr = BatStandardC;
					if(BatNCr > BatStandardC)	BatNCr = BatStandardC;

					BatPPercentC = ((uint32_t )BatPCr * 100 )/ BatSingleCapacity / 3600;
					BatNPercentC = ((uint32_t )BatNCr * 100 )/ BatSingleCapacity / 3600;
					//BatPercentC = (BatPPercentC <= BatNPercentC)?BatPPercentC:BatNPercentC;
					BatPercentC = BatPPercentC;
					EquDchgTime = ((uint32_t )BatDChgAllT * (100 - BatPercentC) * 60)/100;
				}
			}
		}


//=============计算电池容量率===============
		if((sBatState.bit.bBatSupply) && (ActualDchgTime))		//需要放电1s后
		{
			BatRemainT = BatDChgAllT - (EquDchgTime/60);
		}
		else
		{
			if(BatPCr <= BatNCr)
				BatRemainT = ((uint32_t )BatPCr / BatSingleCapacity) * BatDChgAllT / 3600;			//uint32_t 
			else
				BatRemainT = ((uint32_t )BatNCr / BatSingleCapacity)  * BatDChgAllT/ 3600;
		}

		BatRemainT =((uint32_t ) BatAgingRevise*BatRemainT)>>12;		//老化率校正


		if(sBatState.bit.bBatSupply)
		{
			//判断电池预告警20100203---chenjia---电池预告警直接用电压判，以11V电池电压做为判断点
			if((sLogicState.bit.b20ms)
				&& (VbatPFH.DW.HWord < BatPreWarningPoint))
			{
				BatPreEODCnt++;

				if(BatPreEODCnt>=250)	//5s
				{
					BatPreEODCnt = 250;
					sBatState.bit.bBatLowVoltPreAlarm = 1;
				}

			}
		}
		else if((sLogicState.bit.b20ms)
			&&((VbatPFH.DW.HWord > BatPreWarningPoint) )
			||(sChargerState.bit.bBatChg))
		{
			sBatState.bit.bBatLowVoltPreAlarm = 0;
			BatPreEODCnt = 0;
		}

	}
	else	//电池未接，过压或接反
	{
		sBatState.bit.bBatLowVoltPreAlarm = 0;

	}
	
//老化率 校正
	if((sRecAuxState.bit.bBatChecking)&&(sBatAgingState.bit.bBatChecking == 0))			//电池自检启动老化率检测
	{
		sBatAgingState.bit.bEnble = 1;			//使能
		sBatAgingState.bit.bBatChecking = 1;	//状态
		sBatAgingState.bit.bDateInitial = 0;
	}

	
	if((BatPercentC >=98)&&(sBatState.bit.bBatSupply)&&(sBatAgingState.bit.bPercent98Star == 0))		//电池供电且容量率大于98%启动老化率检测
	{
		sBatAgingState.bit.bEnble = 1;
		sBatAgingState.bit.bPercent98Star = 1;
		sBatAgingState.bit.bDateInitial = 0;
	}


	
	if(sBatAgingState.bit.bEnble)
	{
		if(sBatAgingState.bit.bDateInitial == 0)				//使能老化时保持后备时间；
		{
			BatAgingStarTime = BatRemainT;	
			sBatAgingState.bit.bDateInitial = 1;
			sBatAgingState.bit.bAgingStateChecking = 1;
			ActualDchgTime = 0;
		}

		if((sBatAgingState.bit.bOutCapacityChange == 1)&&(sBatAgingState.bit.bPercent98Star == 1)		//非电池自检 有负载率跳变跳出老化率跳出
			&& (sRecAuxState.bit.bBatChecking ==0))
		{
			sBatAgingState.bit.bEnble = 0;
			sBatAgingState.bit.bPercent98Star = 0;
		}
		
		if((sRecAuxState.bit.bBatChecking == 0)&&(sBatAgingState.bit.bBatChecking == 1))			//电池自检下退出老化率校正
		{
			sBatAgingState.bit.bEnble = 0;
			sBatAgingState.bit.bBatChecking = 0;
		}
			
		
		if(sBatAgingState.bit.bAgingStateChecking == 0)											//时间计算
		{
			BatAgingRevise = (ActualDchgTime<<12)/BatAgingStarTime/60;	

			if(BatAgingRevise>4096)
				BatAgingRevise = 4096;
			
			if(BatAgingRevise < 820)		//20%
			{
				sBatAgingState.bit.bBatAgingError = 1;

			}
			else
			{
				sBatAgingState.bit.bBatAgingError = 0;
				//sI2CMainFlag.bit.bSCISetCmd=1;
				//sBatAgingState.bit.bAgingStateSaveCmd = 1;
				
			}
			sBatAgingState.bit.bEnble = 0;
			sBatAgingState.bit.bBatChecking = 0;
			sBatAgingState.bit.bPercent98Star = 0;
			sBatAgingState.bit.bDateInitial = 0;
			ActualDchgTime =0;
		}
			
	}
	else
	{
		ActualDchgTime = 0 ;
		sBatAgingState.bit.bDateInitial = 0;
		sBatAgingState.bit.bPercent98Star = 0;
		sBatAgingState.bit.bBatChecking = 0;
	}	
}

/***************************************************************
函数名:vMonitor_Case()
描  述:主要处理监控命令，如手动开关机、故障清除等
***************************************************************/
void vMonitor_Case(void )
{
	
	 if((sLogicState.bit.bSPIBatCheckingCtrl)
		|| (sLogicState.bit.bSCIBatCheckingCtrl))	//收到电池自检命令
	{
		if(((sLogicState.bit.bSPIBatCheckingCtrl)
			&& (SPIBatCheckingTime == 0))
			|| ((sLogicState.bit.bSCIBatCheckingCtrl)		//?此处有修改
			&& ((sSCISetCmd.bit.bBatCheckingCanecl)
			|| (SCIBatCheckingTime == 0)))
			|| (sBatState.bit.bBatAvailable == 0)
			|| (sInvRunState.bit.bBpInvSupply != 2))
		{
			sBatState.bit.bBatCheckingStart = 0;
			sRecAuxState.bit.bBatChecking = 0;
			sLogicState.bit.bSCIBatCheckingCtrl=0;
			sLogicState.bit.bSPIBatCheckingCtrl=0;
			sSCISetCmd.bit.bBatCheckingCanecl=0;
		}
		else
		{
			if(sRecAuxState.bit.bBatChecking == 0)
				BatSelfCheckingCnt = 0;

			if(sLogicState.bit.bSPIBatCheckingCtrl)
				BatCheckingTime = SPIBatCheckingTime;
			else if(sLogicState.bit.bSCIBatCheckingCtrl)
				BatCheckingTime = SCIBatCheckingTime;

			sBatState.bit.bBatCheckingStart = 1;//条件允许则立即自检
			sRecAuxState.bit.bBatChecking = 1;
		}

		if(sBatState.bit.bBatFault)			//如果电池故障则清电池故障位并等待下一个周期执行自检
			sBatState.bit.bBatFault = 0;
		else
		{
			sLogicState.all &= 0x9FFF;		//清SCI/SPI电池自检命令
			sSCISetCmd.all &= 0x9FFF;		//
		}
	}

	//电池自检计时
	if(sBatState.bit.bBatCheckingStart)
	{
		if(sLogicState.bit.b20ms)
		{
			BatSelfCheckingCnt++;
			if((BatSelfCheckingCnt >= ((uint32_t )BatCheckingTime*50))
				|| (sBatState.bit.bBatAvailable == 0))
			{
				sRecAuxState.bit.bBatChecking = 0;
				sBatState.bit.bBatCheckingStart = 0;
				BatSelfCheckingCnt = 0;
			}
		}
	}
	else
	{
		sRecAuxState.bit.bBatChecking = 0;
		BatSelfCheckingCnt = 0;
	}

	if(IfGPIO_EPO()== SET)	 //EPO
	{
		if(sLogicState.bit.b20ms)
			EPOConfirmCnt++;
		
		if(EPOConfirmCnt >= 150)
		{
			sRecOnOff.bit.bEPO = 1;
			sInvOff.bit.bEPO = 1;
		}
	}
	else if((EPOConfirmCnt > 0) && (sLogicState.bit.b20ms))
		EPOConfirmCnt--;

	//SCI 关机处理
      if(sLogicState.bit.bSCIOnOffCtrl)  //收到关机控制命令
      	{
      	      if((sInvRunState.bit.bBpInvSupply == 2)&&(sLogicState.bit.b20ms) )  //关机时间未到且 为逆变供电
      	      	{
      	      	       if(UPSOffCntolCnt<UPSTurnOffTime*50)
      	      	               UPSOffCntolCnt++; 
			if((UPSOffCntolCnt>=UPSTurnOffTime*50))	
			{
			       UPSOffCntolCnt=UPSTurnOffTime*50;
				sInvOff.bit.bManualOff = 1;				//手动关机位
			}
      	      	}
		else  if((sInvRunState.bit.bBpInvSupply == 1)&&(sLogicState.bit.b20ms))
		{
		        if(UPSOnCntolCnt<UPSRestoreTime*50)
      	      	               UPSOnCntolCnt++; 
			if((UPSOnCntolCnt>=UPSRestoreTime*50))	
			{
			       UPSOnCntolCnt=UPSRestoreTime*50;
				sCommandSignal.bit.bManualOn=1;  
				sLogicState.bit.bSCIOnOffCtrl =0;
			}
		}
      	}
	else
	{
	       UPSOffCntolCnt =0;
		UPSOnCntolCnt =0; 
	}
	
	//逆变关机处理
	if(sCommandSignal.bit.bManualOff == 0)
	{
		if((IfGPIO_LCD_SW3() == SET)&&(IfGPIO_LCD_SW4() == RESET)&&(IfGPIO_SwitchOn() == RESET))
		{     
			if(sLogicState.bit.b1ms)
			{
				ManualOff1Cnt++;
				if(ManualOff1Cnt >= 512)		//510ms
				{
					sCommandSignal.bit.bManualOff = 1;
					sCommandSignal.bit.bManualOffBuzz=1;
					ManualOff1Cnt = 0;
				}
			}
		}
		else
		{
			ManualOff1Cnt = 0;
		} 
	}
	else
		ManualOff1Cnt = 0;


//电池下手动关机则关闭整流器
//仅BIT2输出禁止和BIT14自启动禁止两种情况不关整流器,还加上母线异常和操作故障
	if((sInvOff.all & 0xbfea)||(sCommandSignal.bit.bManualOff)
		&& (sMainState.bit.bVoltRangeA == 1)
		&& (sRecState.bit.bRecSource != 1))
	{
		if((sCommandSignal.bit.bManualOff) || (sInvOff.bit.bManualOff))
			sRecOnOff.bit.bManualOff = 1;
		else
			sRecOnOff.bit.bSysAbnormal = 1;	
	}
	else if((sMainState.bit.bVoltRangeA == 4))
	{
		sRecOnOff.bit.bManualOff = 0;
	}

	if((sInvOff.all & 0x3fea) == 0)
		sRecOnOff.bit.bSysAbnormal = 0;

	if((sCommandSignal.bit.bManualOff)&&(!sInvOn.bit.bSumOnOff))//(sInvState.bit.bOutShort)
//	if((sCommandSignal.bit.bManualOff)&&(sRecOnOff.bit.bSysAbnormal))//(sInvState.bit.bOutShort)
		sRecOnOff.bit.bManualOff = 1;


	//sInvOff.bit.bOverTemp

	

//逆变开机处理
	if(IfGPIO_SwitchOn()==SET)			//模块面板开机
	{
		if(sLogicState.bit.b1ms)
			ManualOnCnt ++;

		if(ManualOnCnt >= 1000)
			ManualOnCnt = 1000;
	}
	else	
	{
		if(ManualOnCnt > 0)
			ManualOnCnt --;
		
		if((ManualOnFlag == 0) 
		    &&(ManualOnCnt==0)
		    && (sRecState.bit.bRecSource == 2))
		{
			//GPIO_UpsShutDown(); // 关机
		}
	}

	if((ManualOnCnt >= 1000)			//模块面板开机
		|| (sCommandSignal.bit.bManualOn))			//SCI/SPI命令开机
	{
		ManualOnFlag = 1;
		sInvOn.bit.bInvManualOn = 1;
		sInvAuxState.bit.bAutoOnForbidEnable = 0;
		sInvOff.all &= 0x3FFF;					//清自启动禁止和手动关机
		sCommandSignal.all &= 0x77FF;
		
		if(sInvOn.bit.bSumOnOff == 0)
			sCommandSignal.bit.bManualOnBuzz = 1;
	}

	if((BatCheckDelayCnt < BatCheckDelayNum)
	    &&(sBatState.bit.bBatOffline==0)
	    &&(ManualOnFlag == 1))
	{
		GPIO_CHGOff(); // 开机后先关充电, 开始电池检测
		BatCheckingFlag = 1;
		if(sLogicState.bit.b1ms)
			BatCheckDelayCnt++;
		if(BatCheckDelayCnt >= BatCheckDelayNum)
		{
			BatCheckDelayCnt = BatCheckDelayNum;	 // 按开机键后，延时一段时间，开始LED灯测试 
			sBatState.bit.bBatCheckOver = 1;  
			BatCheckingFlag = 0;
		}
	}
	else if(((sBatState.bit.bBatOffline) || (sRecState.bit.bRecSource != 2))
		&& (BatCheckingFlag == 0 || (BatCheckDelayCnt == BatCheckDelayNum))
		&&(sRecAuxState.bit.bBatChecking == 0))	//未做电池有无检测
	{//电池无或非电池供电时需开启充电器
		GPIO_CHGOn(); // 
		BatCheckingFlag = 0;
	}
	
	//  开机LED 灯测试
	if( (LedTestCnt < 175)
	     && (BatCheckDelayCnt >= BatCheckDelayNum)
	     && (sLogicState.bit.b20ms))
	{
		LedTestCnt ++;
		if(((LedTestCnt /25) % 2) == 0)
		{
			LCD_LED_OFF;
		}
		else
		{
			LCD_LED_ON;
		}

		if(LedTestCnt >= 175)
		{
			LedTestCnt = 175;
			LedTestFlag = 1;
		}
			
	}
	

	//非逆变供电手动关机关逆变
	if((sCommandSignal.bit.bManualOff)
		&& (IfGPIO_OutputRLY()!=INV_RELAY_ON))
	{
		sInvOff.bit.bManualOff = 1;
		sCommandSignal.bit.bManualOff = 0;
	}
	

	//辅助电源下电处理
	if(	(sRecOnOff.bit.bEPO)		
		||(	(sMainState.bit.bVoltRangeA == 1)		//主路异常低
				&&	(  (sBatState.bit.bBatOffline)
					||(sBatState.bit.bBatEOD)
					||(sRecOnOff.bit.bBatEOD)		//仅手动关机、EOD关机、均不供电三种情况下电
					||(sRecOnOff.bit.bManualOff )
					||(sRecOnOff.bit.bNoPowerSupply)
					)
		   )
	)
	{
		ShutdownFlag = 1;	// 正在关机
		
		if((sLogicState.bit.b20ms) && (sLcdUserSet.bit.bUserSetMode==0))
			ShutdowndelayCnt++;
		
		if(ShutdowndelayCnt==50)  // 1S时保存数据到eeprom
		       sI2CMainFlag.bit.bSCISetCmd =1;

		if(ShutdowndelayCnt==225)		// 开充电
			GPIO_CHGOn();
		
		// 延时5s开逆变，放母线电压，实测4s母线电压放完	
		if((ShutdowndelayCnt >= 250)&&(ShutdowndelayCnt <= 750)) 
		{
			TIM_SetCompare1(TIM1,PR_25K/2);           
			ENABLE_INV_PWM();	

			//TIM_SetCompare1

			if((VoltBUSPF.DW.HWord > 100)||(VoltBUSNF.DW.HWord > 100))	// 10V
			{
				if(ShutdowndelayCnt == 750)
					ShutdowndelayCnt--;	// 母线未放完，延长放电时间
			}
		}
		else
		{
			DISABLE_INV_PWM();
		}

		if(ShutdowndelayCnt == 775)
			GPIO_CHGOff();

		if((ShutdowndelayCnt > 750)&&(ShutdowndelayCnt < 950))   // LED 
		{
			if(ShutdowndelayCnt<=800)
			{
				LCD_LED_ON;
			}
			else if(ShutdowndelayCnt<=850)
			{
				LCD_LED_OFF;
			}
			else if(ShutdowndelayCnt<=900)
			{
				LCD_LED_ON;
			}
			else
			{
				LCD_LED_OFF;
			}
		}
				
		if((ShutdowndelayCnt >= 950)
			) // SD
		{
			if((VinARmsF.DW.HWord < 900) && (sLcdUserSet.bit.bUserSetMode==0)) // 在设置页面不关机
				GPIO_UpsShutDown(); 
			ShutdowndelayCnt = 950;
		}
	}
	else
	{
		ShutdownFlag = 0;
	}
}



void vSysFreqChk(void)
{
	 if((sLogicState.bit.b20ms)&&(VinARms> 500))
	 {
		//VinFreqFH.s32 = Signal_Filte(VinFreq,VinFreqFH,14);		//频率，百倍
		if((VinFreqFH.DW.HWord<5500) &&(VinFreqFH.DW.HWord>4000)) //// 40<x<55HZ
		{
		     FrqDetectCnt++;
		}
		else if((VinFreqFH.DW.HWord>5500) &&(VinFreqFH.DW.HWord<7500))   // 55<x<75HZ
		{
		    FrqDetectCnt--;
		}
	 }
	 if(FrqDetectCnt >1020)  
	 	FrqDetect = 500;
	 else  if(FrqDetectCnt <980) 
	 	FrqDetect = 600;
	 else
	 	FrqDetect = 0;  //未侦测到频率
	 	
}

void	vSetInputVRange(void)
{
        uint16_t LoadIndex=((uint16_t)LoadPercent*10)>>12;
        if(LoadIndex>10)  
	  	LoadIndex=10;

        sVoltLineRange.Bound[2] = 2900;  // 异常高回复点
        sVoltLineRange.Bound[3] =  2950;  // 异常高

        sVoltLineRange.Bound[0] = LowLineTransfer[LoadIndex];  // 转电池
 	 sVoltLineRange.Bound[1] = LowLineComeback[LoadIndex];  // 转回市电

	 VoltUpProtectPoint =  (((int32_t)SCISetBpVoltUpProtectPoint*40960)/VOutPutVoltFactor);
	 VoltUpTracePoint = (((int32_t)SCISetBpVoltUpProtectPoint*40960)/VOutPutVoltFactor);

        sVoltBPRange.Bound[2] = VoltUpTracePoint;
        sVoltBPRange.Bound[3] = VoltUpProtectPoint;

        VoltDnProtectPoint =  (((int32_t)SCISetBpVoltDnProtectPoint*40960)/VOutPutVoltFactor);
	 VoltDnTracePoint = (((int32_t)SCISetBpVoltDnProtectPoint*40960)/VOutPutVoltFactor);
	 
        sVoltBPRange.Bound[0] = VoltDnProtectPoint;
 	 sVoltBPRange.Bound[1] = VoltDnTracePoint;
	 
        BpLossStd =((int32_t)VoltDnProtectPoint*VOutPutVoltFactor)>>12;// _IQ12mpy(VoltDnProtectPoint,VOutPutVoltFactor);		//将旁路掉电的旁路下限电压比较值转化为10倍定标
	    BpLossStd = ((int32_t)BpLossStd * 5793) >> 12;		//转为峰值
        BpModeMinStd =((int32_t)(VoltDnProtectPoint - 200)*SQRT_TWO)>>14;// _IQ14mpy((VoltDnProtectPoint - 200),SQRT_TWO);

	   
}
void vUpsModelDetection_Case(void)
{
//       static  uint16_t    bTestCnt=0;
//	static  uint16_t    UPSModelOld=0;
	
      if(sLogicState.bit.b1ms)
      {
      		// 功率因数
		if(IfGPIO_TEST1()==SET)		
		{
			UPSModel &= 0x0FFF;
			UPSModel |= 0x1000;  // PF0.9
		}
		else
		{
			UPSModel &= 0x0FFF;  //PF0.8
		}  

		// 标机长机
		if((IfGPIO_TEST2()==SET))
		{
			UPSModel &= 0xFF0F;
			UPSModel |= 0x0010;  // 标机
		}
		else
		{
			UPSModel &= 0xFF0F;  // 长机
		} 

		
		// TEST3:TEST4   11(1KVA)		10(2KVA)		01(3KVA)		 00(reserved)
		if((IfGPIO_TEST3()==SET) && (IfGPIO_TEST4()==SET))  
		{
			UPSModel &= 0xFFF0;
			UPSModel |= 0x0001;  // 1KVA
		}
		else if((IfGPIO_TEST3()==SET) && (IfGPIO_TEST4()== RESET))
		{
			UPSModel &= 0xFFF0;
			UPSModel |= 0x0002;  // 2KVA 
		} 
		else if((IfGPIO_TEST3()== RESET) && (IfGPIO_TEST4()==SET))
		{
			UPSModel &= 0xFFF0;
			UPSModel |= 0x0003;  // 3KVA 
		}

       }
	  
	
	WorkMode = 0;	//正常模式
	DsplayModel =SEGMENTMODLE;
	
		
}
