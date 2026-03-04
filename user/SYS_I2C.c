

void vI2C_DataSend(void)
{
	uint16_t i;
       StrEeprom.wDataBuf[0] = VInvRevise;		//向E2PROM写逆变侧校正参数
	StrEeprom.wDataBuf[1] = 0;
	StrEeprom.wDataBuf[2] = 0;
	StrEeprom.wDataBuf[3] = VBpRevise;
	StrEeprom.wDataBuf[4] = 0;
	StrEeprom.wDataBuf[5] = 0;
	StrEeprom.wDataBuf[6] = VOutRevise;
	StrEeprom.wDataBuf[7] = 0;
	StrEeprom.wDataBuf[8] = 0;
	StrEeprom.wDataBuf[9] = VBusPRevise;
	StrEeprom.wDataBuf[10] = VBusNRevise;
	StrEeprom.wDataBuf[11] = 0;
	StrEeprom.wDataBuf[12] = 0;
	StrEeprom.wDataBuf[13] = VInvDcRevise;
	StrEeprom.wDataBuf[14] = 0;
	StrEeprom.wDataBuf[15] = 0;

	StrEeprom.wDataBuf[16] = sWorkMode.all;	//向EWPROM写逆变侧设置参数
	StrEeprom.wDataBuf[17] = SCISetId;
	StrEeprom.wDataBuf[18] = UpsRunTime;
	StrEeprom.wDataBuf[19] = SCISetBatParaNum;
	StrEeprom.wDataBuf[20] = ParaSumNum;
	StrEeprom.wDataBuf[21] = ParaRedundanceNum;
	StrEeprom.wDataBuf[22] = BPInvSwitchNum;
	StrEeprom.wDataBuf[23] = SCISetHotBakTime;
	StrEeprom.wDataBuf[24] = SCISetBpFreqTracePoint;
	StrEeprom.wDataBuf[25] = SCISetBpVoltUpProtectPoint;
	StrEeprom.wDataBuf[26] = SCISetBpVoltDnProtectPoint;
	StrEeprom.wDataBuf[27] = SCISetInvVoltInching;
	StrEeprom.wDataBuf[28] = SCISetLBS;
	StrEeprom.wDataBuf[29] = SCISetStateCtrl;
	StrEeprom.wDataBuf[30] = SCIOutputRate;
	StrEeprom.wDataBuf[31] = SCIOutputLevel;

	StrEeprom.wDataBuf[32] = VinARevise;		//向E2PROM写整流侧校正参数
	StrEeprom.wDataBuf[33] = VinBRevise;
	StrEeprom.wDataBuf[34] = VinCRevise;
	StrEeprom.wDataBuf[35] = VBatPRevise;
	StrEeprom.wDataBuf[36] = VBatNRevise;
	StrEeprom.wDataBuf[37] = VBusPRevise;
	StrEeprom.wDataBuf[38] = VBusNRevise;
	StrEeprom.wDataBuf[39] = VChgPRevise;
	StrEeprom.wDataBuf[40] = VChgNRevise;
	StrEeprom.wDataBuf[41] = SCIRecAddr;
	StrEeprom.wDataBuf[42] = RecValue;
	StrEeprom.wDataBuf[43] = 0 ;
	StrEeprom.wDataBuf[44] = BatAgingRevise;
	StrEeprom.wDataBuf[45] = SCIUpsRating;
	StrEeprom.wDataBuf[46] = 88;
	StrEeprom.wDataBuf[47] = 88;

	StrEeprom.wDataBuf[48] = sWorkMode.all;	//向EWPROM写整流侧设置参数
	StrEeprom.wDataBuf[49] = SCISetBatNum;
	StrEeprom.wDataBuf[50] = SCISetBatSingleVolt;
	StrEeprom.wDataBuf[51] = SCISetBatParaNum;
	StrEeprom.wDataBuf[52] = SCISetBatAvgChgMaxVolt;
	StrEeprom.wDataBuf[53] = SCISetBatFloatChrgNorm;
	StrEeprom.wDataBuf[54] = SCISetBatEODVolt;
	StrEeprom.wDataBuf[55] = SetBatSingleCapacity;
	StrEeprom.wDataBuf[56] = SCISetBatPreEODTime;
	StrEeprom.wDataBuf[57] = SCISetChargerMaxCur;
	StrEeprom.wDataBuf[58] = SCISetPowerWalkInTime;
	StrEeprom.wDataBuf[59] = SCISetAverageChgHoldTime;
	StrEeprom.wDataBuf[60] = SCISetFloatChgVoltComp;
	StrEeprom.wDataBuf[61] = sSCISetCmd.all;	
	StrEeprom.wDataLength = sizeof(SIIC_EEPROM_MAP);
	StrEeprom.wCheckSum = 0 ;
	
	for(i=0; i<62 ;i++)
	    StrEeprom.wCheckSum = (uint16_t)(StrEeprom.wCheckSum+StrEeprom.wDataBuf[i]);
	for(i=0; i<15 ;i++)
           StrEeprom.wStringBuf[i] = SCIFactoryName[i];;
	StrEeprom.wStringBuf[i]  = '\0';
	for(i=0; i<10 ;i++)
           StrEeprom.wStringBuf[15+i] = SCIModelName[i];;
	StrEeprom.wStringBuf[15+i] ='\0';
	
	
	//for(i=0; i<32 ;i++)
	//    StrEeprom.wCheckSum = (uint16_t)(StrEeprom.wCheckSum+StrEeprom.wStringBuf[i]);
}
void vI2C_DataVerified(void)
{
    uint16_t	i;
    uint16_t    wCheckSum;
    wCheckSum = 0 ;
    for(i=0; i<62;i++)
    {
         wCheckSum = (uint16_t)(wCheckSum+StrEeprom.wDataBuf[i]);
    }
    if((StrEeprom.wDataLength !=sizeof(SIIC_EEPROM_MAP))||(wCheckSum !=StrEeprom.wCheckSum))
    {
        sWorkMode.all=0;    //向EWPROM写逆变侧设置参数
        UpsRunTime =0;
        SCISetId=1;
	 SCISetBatParaNum=1;
        ParaSumNum=1;
	 ParaRedundanceNum=0;
	 BPInvSwitchNum=0;
	 SCISetHotBakTime=0;
	 SCISetBpFreqTracePoint=10;
	 SCISetBpVoltUpProtectPoint=264;
        SCISetBpVoltDnProtectPoint=170;
        SCISetInvVoltInching=0;
	 SCISetLBS=0;
        SCISetStateCtrl=0;
	 SCISetBatNum=2;
	 SetJarNum = 6;   
        SCISetBatSingleVolt=20*SetJarNum;
        SCISetBatAvgChgMaxVolt=230;
        SCISetBatFloatChrgNorm=225;
        SCISetBatEODVolt=175;
        SetBatSingleCapacity=7;
        SCISetBatPreEODTime=1;
        SCISetChargerMaxCur=600;
        SCISetPowerWalkInTime=1;
        SCISetAverageChgHoldTime=1;
        SCISetFloatChgVoltComp=1;	
	 SCIOutputRate =0;
	 SCIOutputLevel = 220;
        VInvRevise = 0x1000;        //向E2PROM写逆变侧校正参数
        VBpRevise=0;
        VOutRevise = 0x1000;
        VBusPRevise =0x1000;
        VBusNRevise =0x1000;
        VInvDcRevise =0x1000;
        BatAgingRevise =0x1000;		
        VinARevise = 0x1000;       
        VinBRevise=0;
        VinCRevise=0;
        VBatPRevise=0x1000;
        VBatNRevise =0x1000;
        VBusPRevise=0x1000;
        VBusNRevise=0x1000;
        VChgPRevise=0x1000;
        VChgNRevise=0x1000;
	 SCIUpsRating =0;
        SCIRecAddr=0;
        RecValue=0;    
        sSCISetCmd.all=0;

	for(i=0;i<15;i++)
	    SCIFactoryName[i]=' ';   //出厂默认为空
	SCIFactoryName[i]='\0';     
	for(i=0;i<10;i++)
	    SCIModelName[i]=' ';   //出厂默认为空	
	SCIModelName[i]='\0';    	
    }

}
void vI2C_DataRead(void )
{
   uint16_t	Temp;
 //   uint32_t 	LTemp = 4096;
    uint16_t	i;
    uint16_t    wCheckSum;
    wCheckSum =0 ;
    for(i=0; i<62;i++)
    {
         wCheckSum = (uint16_t)(wCheckSum+StrEeprom.wDataBuf[i]);
    }
    if((StrEeprom.wDataLength ==sizeof(SIIC_EEPROM_MAP))&&(wCheckSum ==StrEeprom.wCheckSum))
    {
         pEepromBuf = StrEeprom.wDataBuf;

         sWorkMode.all = pEepromBuf[16];

        if(pEepromBuf[17] >= 1)
            SCISetId = pEepromBuf[17];
		
        UpsRunTime  = pEepromBuf[18] ;
		
        if(pEepromBuf[19] >= 1)
            SCISetBatParaNum = pEepromBuf[19];

        if(pEepromBuf[20] >= 1)
            ParaSumNum = pEepromBuf[20];
        if( pEepromBuf[21] <ParaSumNum)
            ParaRedundanceNum = pEepromBuf[21];

        if(pEepromBuf[22] >= 1)
            BPInvSwitchNum = pEepromBuf[22];

        if(pEepromBuf[23] >= 1)
            SCISetHotBakTime = pEepromBuf[23];

       if(( pEepromBuf[24] >0)&&( pEepromBuf[24] <20))
             SCISetBpFreqTracePoint = pEepromBuf[24];
	 	 
	 if((pEepromBuf[25]<300)&&(pEepromBuf[25]>220))
            SCISetBpVoltUpProtectPoint = pEepromBuf[25];
       else
	    SCISetBpVoltUpProtectPoint =264;	
	 if((pEepromBuf[26]<=220)&&(pEepromBuf[26]>=120)) 
            SCISetBpVoltDnProtectPoint = pEepromBuf[26];
        else
		SCISetBpVoltDnProtectPoint =170;

	 if((pEepromBuf[27])<=50) 	
             SCISetInvVoltInching = pEepromBuf[27];
        SCISetLBS = pEepromBuf[28];
        SCISetStateCtrl = pEepromBuf[29];                       
        if((pEepromBuf[30]>=10)&&(pEepromBuf[30]<=200))
	            SCIOutputRate = pEepromBuf[30];
	else
		     SCIOutputRate=0; 
		     
	if((pEepromBuf[31]==110)||(pEepromBuf[31]==115)||(pEepromBuf[31]==120)||(pEepromBuf[31]==127)
		||(pEepromBuf[31]==220)||(pEepromBuf[31]==230)||(pEepromBuf[31]==240))
	            SCIOutputLevel = pEepromBuf[31];
	else
		     SCIOutputLevel=220;
	
        SCIRecAddr = pEepromBuf[41];
         
	if(pEepromBuf[44]>820)
            BatAgingRevise = pEepromBuf[44];
	 
	if((pEepromBuf[45]>=1)&&(pEepromBuf[45]<=250))
	            SCIUpsRating = pEepromBuf[45];
	else
		     SCIUpsRating=0;
		
	 if(( pEepromBuf[49]<=10)&&( pEepromBuf[49]>=1))
            SCISetBatNum = pEepromBuf[49];
		 
	 if( pEepromBuf[50]<200)
            SCISetBatSingleVolt = pEepromBuf[50];
			 
        if((pEepromBuf[52] >= 230) && (pEepromBuf[52] <= 240))
             SCISetBatAvgChgMaxVolt = pEepromBuf[52];
		 
        if((pEepromBuf[53] >= 220) && (pEepromBuf[53] <= 229))
            SCISetBatFloatChrgNorm = pEepromBuf[53];
		
        if((pEepromBuf[54] >= 120) && (pEepromBuf[54] <= 190))
            SCISetBatEODVolt = pEepromBuf[54];
	  	  
        if(pEepromBuf[55] >= 5)
            SetBatSingleCapacity = pEepromBuf[55];
		
        if(pEepromBuf[56] >= 1)
            SCISetBatPreEODTime = pEepromBuf[56];
        if(pEepromBuf[57] >= 1 && pEepromBuf[57] <= 3000)
            SCISetChargerMaxCur = pEepromBuf[57];
        else
	    SCISetChargerMaxCur =600;

        if(pEepromBuf[58] >= 1)
            SCISetPowerWalkInTime = pEepromBuf[58];
	 	 
        if(pEepromBuf[59] >= 1)
            SCISetAverageChgHoldTime = pEepromBuf[59];
		
        if(pEepromBuf[60] >= 1)
            SCISetFloatChgVoltComp = pEepromBuf[60];
		
        sSCISetCmd.all = pEepromBuf[61];
        
        if((pEepromBuf[0]>= 3891) && (pEepromBuf[0] <= 4301))           
        {
            VInvRevise = pEepromBuf[0];
        }
        
        if((pEepromBuf[3]>= 3891) && (pEepromBuf[3] <= 4301))
        {
            VBpRevise = pEepromBuf[3];
        }
       
        if((pEepromBuf[6]>= 3891) && (pEepromBuf[6] <= 4301))
        {
            VOutRevise = pEepromBuf[6];
        }
          
        if((pEepromBuf[9]>= 3891) && (pEepromBuf[9] <= 4301))
        {
            VBusPRevise = pEepromBuf[9];
        }
       
        if((pEepromBuf[10]>= 3891) && (pEepromBuf[10] <= 4301))
        {
            VBusNRevise = pEepromBuf[10];
        }
               
        if((pEepromBuf[13]>= 3891) && (pEepromBuf[13] <= 4301))
        {
            VInvDcRevise = pEepromBuf[13];
        }
       
        if((pEepromBuf[32]>= 3891) && (pEepromBuf[32] <= 4301)) 
        {
		VinARevise = pEepromBuf[32];
        }
       
/*        if((pEepromBuf[33]>= 3891) && (pEepromBuf[33] <= 4301)) 
            VinBRevise = pEepromBuf[33];

        if((pEepromBuf[34]>= 3891) && (pEepromBuf[34] <= 4301)) 
            VinCRevise = pEepromBuf[34];*/

        if((pEepromBuf[35]>= 3891) && (pEepromBuf[35] <= 4301)) 
        {
		VBatPRevise = pEepromBuf[35];
        }
       
        if((pEepromBuf[36]>= 3891) && (pEepromBuf[36] <= 4301))
        {
		VBatNRevise = pEepromBuf[36];
        }
      
/*        if((pEepromBuf[37]>= 3891) && (pEepromBuf[37] <= 4301))
            VBusPRevise = pEepromBuf[37];

        if((pEepromBuf[38]>= 3891) && (pEepromBuf[38] <= 4301))
            VBusNRevise = pEepromBuf[38];*/

        if((pEepromBuf[39]>= 3891) && (pEepromBuf[39] <= 4301))
        {
		VChgPRevise = pEepromBuf[39];
        }
      
        if((pEepromBuf[40]>= 3891) && (pEepromBuf[40] <= 4301))
        {
		VChgNRevise = pEepromBuf[40];
        }                  
    }
//字符串不做校验
	for(i=0;i<15;i++)
	{
	       if((pEepromBuf[62+i] <0x20)||(pEepromBuf[62+i] >=0x80))
		   	SCIFactoryName[i]=' ';
		else
		       SCIFactoryName[i]=pEepromBuf[62+i] ;  
	}
	SCIFactoryName[i]='\0';
	for(i=0;i<10;i++)
	{
		if((pEepromBuf[62+15+i] <0x20)||(pEepromBuf[62+15+i] >=0x80))
		   	SCIModelName[i]=' ';
		else
		       SCIModelName[i]=pEepromBuf[62+15+i] ;  
	}	
	SCIModelName[i]='\0';
////////根据EEPROM 值初始化其他参数


	// 额定功率判断
	Temp = (UPSModel & 0x000F);
	if(Temp == 0x0001)
	{
		RatingCapacity = 1;
		sWorkMode.bit.bRateCapacity = 0;
	}	
	else if(Temp == 0x0002)
	{
		RatingCapacity = 2;
		sWorkMode.bit.bRateCapacity = 1;
	}
	else if(Temp == 0x0003)
	{
		RatingCapacity = 3;
		sWorkMode.bit.bRateCapacity = 2;
	}	

	// 标机长机判断
	Temp = (UPSModel & 0x00F0) >> 4;
       if(Temp == 0)
   	{
		sWorkMode.bit.bExtBattery = 1;		// 长机
   	}
	else
	{
		sWorkMode.bit.bExtBattery = 0;		// 标机
	}

	// 功率因数判断
	Temp = (UPSModel & 0xF000) >> 12;
	if(Temp == 1)
   	{
		sWorkMode.bit.bPF90 = 2;		// PF0.9
   	}
	else if(Temp == 0)
	{
		sWorkMode.bit.bPF90 = 1;		//PF0.8
	}
	
       if(WorkMode==1)
	{
	      sWorkMode.bit.bBasicMode=1;
	}
	else
	{
	      sWorkMode.bit.bBasicMode=0;
	}

	 //输入频率侦测
	if(FrqDetect ==500) 
	{
	     sWorkMode.bit.bOutFreq = 0;
	}
	else if(FrqDetect ==600)
	{
	     sWorkMode.bit.bOutFreq = 1;
	}
	
	switch(sWorkMode.bit.bRateCapacity)
	 {
		case 0:			// 1 k
		default:
			KCapacity = RATE;	
			PowerGradeFactor = RATE;
			
			IMainsScale = IMAINS_SCALE_COEF_1K;   // 	20140903
			IchgScale    = ICHG_SACLE_COEF_1K;	
			IOutScale    = IOUT_SCALE_COEF_1K;	// 输出只采样逆变电感电流
			ILScale 	     = IOUT_SCALE_COEF_1K;

			VbatScaleTemp	= VBAT_SCALE_COEF_1K;
			VchgPScaleTemp	= VCHG_DETECT_COEF_1K;
			IInOverPoint =  3620;	
			BatToMainCurr = 3277;	
			
			IMainMax = 3830;		//ActTemp	//百倍定标，最大允许输入电流
			HWChargerMaxCurr = 1000;	//ActTemp	//百倍定标

		break;

		case 1:			//  2k
			KCapacity = RATE;			
			PowerGradeFactor = RATE*2;
		
			IMainsScale = IMAINS_SCALE_COEF_2K;	// 20140903
			IchgScale    = ICHG_SACLE_COEF_2K;	
			IOutScale    = IOUT_SCALE_COEF_2K;	
			ILScale	     = IOUT_SCALE_COEF_2K;

			VbatScaleTemp	= VBAT_SCALE_COEF_2K;
			VchgPScaleTemp	= VCHG_DETECT_COEF_2K;
			
			IInOverPoint =  6030;	//60.3a	??
			BatToMainCurr = 3277;	//21.8A		//ActTemp	6k主路过流电池供电回切点，额定80%
			

			IMainMax = 6300;   //63.0a
			HWChargerMaxCurr = 1000;	//百倍定标，与10K同为5.5A
			
		break;
		case 2:			//  3k
		
			KCapacity = RATE;			
			PowerGradeFactor = RATE*3;
			IMainsScale = IMAINS_SCALE_COEF_3K;	
			IchgScale    = ICHG_SACLE_COEF_3K;
			IOutScale    = IOUT_SCALE_COEF_3K;	
			ILScale        = IOUT_SCALE_COEF_3K;

			VbatScaleTemp	= VBAT_SCALE_COEF_3K;
			VchgPScaleTemp	= VCHG_DETECT_COEF_3K;
			
			IInOverPoint =  6030;	//60.3a	??
			BatToMainCurr = 3277;	//21.8A		//ActTemp	6k主路过流电池供电回切点，额定80%
				

			IMainMax = 6300;   //63.0a
			HWChargerMaxCurr = 1000;	//百倍定标，与10K同为5.5A

		break;
	}
        switch(sWorkMode.bit.bOutVolt)
        {
            case 0:
		default:		
                VoltGradeFactor = 4096;
                VOutPutVoltFactor = 2200;
                AcInvVoltCoff = VINV220_SCALE_COEF;
				
                InvSetBusVolt = BUS_REF_POINT;
                VoltHalfHysteresis = 47;
		  ACCurrFactor = ((uint32_t )PowerGradeFactor*45)>>12;
                break;

            case 1:
                VoltGradeFactor = 4282;
                VOutPutVoltFactor = 2300;
                AcInvVoltCoff = VINV230_SCALE_COEF;
				
                InvSetBusVolt = BUS_REF_POINT;
                VoltHalfHysteresis = 45;
                ACCurrFactor = ((uint32_t )PowerGradeFactor*43)>>12;
                break;

            case 2:
                VoltGradeFactor = 4468;
                VOutPutVoltFactor = 2400;
                AcInvVoltCoff = VINV240_SCALE_COEF;
				
                InvSetBusVolt = BUS_REF_POINT2;
                VoltHalfHysteresis = 43;
                ACCurrFactor = ((uint32_t )PowerGradeFactor*42)>>12;
                break;
        }


	Temp = VoltGradeFactor;

	IMainsScale = ((uint32_t )IMainsScale *Temp)>>12;
	ILScale = ((uint32_t )ILScale*Temp)>>11;
	IOutScale = ((uint32_t )IOutScale*Temp)>>12;
	//IInOverPoint = ((uint32_t )IInOverPoint*Temp)>>12;
	BatToMainCurr = ((uint32_t )BatToMainCurr*Temp)>>12;
	IchgScale = ((uint32_t )IchgScale*Temp)>>12;

	sVoltBPRange.Half_gap = VoltHalfHysteresis;
		
        switch(sWorkMode.bit.bOutFreq)
        {
            case 0:
	     default:
                sWorkMode.bit.bOutFreq = 0;
                FreqRate = 5000;
                InvStepPhaseStd = 11651;
	      	  InvStepPhaseBase.DW.HWord = InvStepPhaseStd;
		  FreqUpProtectPoint = 5500;  
                FreqDnProtectPoint = 4500;
                break;

            case 1:
                sWorkMode.bit.bOutFreq = 1;
                FreqRate = 6000;
                InvStepPhaseStd = 13981;
		  InvStepPhaseBase.DW.HWord = InvStepPhaseStd;      
		  FreqUpProtectPoint = 6600;  
                FreqDnProtectPoint = 5400;
                break;
        }
        CurrFactor100toRate = ((int32_t)4096 * 410)/ACCurrFactor;
	
        if(SCISetBatNum >= 1 && SCISetBatNum <= 10)
            BatNum = SCISetBatNum;
	 BatAvgChgMaxVolt = ((int32_t)SCISetBatAvgChgMaxVolt*SetJarNum*BatNum*410)>>12;
	VChgLmtValue = BatAvgChgMaxVolt + 200;
        BatFloatChrgNorm = ((int32_t)SCISetBatFloatChrgNorm*SetJarNum*BatNum*410)>>12;
        BatEODVolt=((int32_t)SCISetBatEODVolt*SetJarNum*BatNum*410)>>12;
        //ChargerMaxCur = SCISetChargerMaxCur*100;
	BatSingleCapacity = SetBatSingleCapacity;
	
 	if(sWorkMode.bit.bExtBattery !=0) //长机
	{
		//SetBatSingleCapacity = BatSingleCapacity;
	       SetBatEODVolt = SCISetBatEODVolt-134;
		BatEODVolt = ((int32_t)(134+SetBatEODVolt) *BatNum*SetJarNum * 410)>>12;
		BatOverVolt = ((int32_t)245 *BatNum* SetJarNum * 410)>>12;
		ChargerMaxCur = SetBatSingleCapacity*15;  // 0.15C
		if(ChargerMaxCur>SCISetChargerMaxCur)
			ChargerMaxCur = SCISetChargerMaxCur; //以最大允许充电电流为限制
		ChgTypePoint = ((uint32_t )BatFloatChrgNorm*3809) >> 12;
		BatPreWarningPoint = 15 * BatNum* SetJarNum;		//电池预告警电压，以EOD电压每个JAR加0.15V算
		BatPreWarningPoint = (((int32_t)BatPreWarningPoint * 410)>>12) + BatEODVolt;

	}
	else
	{
		//SetBatSingleCapacity = BatSingleCapacity;
	       SetBatEODVolt = SCISetBatEODVolt-134;
		BatEODVolt = ((int32_t)(134+SetBatEODVolt) *BatNum*SetJarNum * 410)>>12;
		BatOverVolt = ((int32_t)245 *BatNum* SetJarNum * 410)>>12;	
		ChargerMaxCur = 100; // 1A
		ChgTypePoint = ((uint32_t )BatFloatChrgNorm*3809) >> 12;
		BatPreWarningPoint = 15 * BatNum* SetJarNum;		//电池预告警电压，以EOD电压每个JAR加0.15V算
		BatPreWarningPoint = (((int32_t)BatPreWarningPoint * 410)>>12) + BatEODVolt;
	}

	NoBatJudgePoint = BatNum * 85;	// 低于8.5V 判断电池无

	//---------- 频率保护及跟踪范围-------------------
	
	MFreqUpProtPoint = 7000;		//主路频率保护范围上限
	MFreqDnProtPoint = 4000;		//主路频率保护范围下限

	if(sWorkMode.bit.bOutFreq == 0)
	{
	     FreqUpTracePoint = 5300;
	     FreqDnTracePoint = 4700;
	}
	else
	{
	      FreqUpTracePoint = 6300;
	      FreqDnTracePoint = 5700;
	}

       sFreqRange.Bound[0] = FreqDnProtectPoint;
	sFreqRange.Bound[1] = FreqDnTracePoint;
	sFreqRange.Bound[2] = FreqUpTracePoint;
	sFreqRange.Bound[3] = FreqUpProtectPoint;
	sFreqRange.Half_gap = FreqHalfHysteresis;
	//--------------------------------------------------------------

	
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

	 
        if(SCISetInvVoltInching >= -50 && SCISetInvVoltInching <= 50)
            InvSetVdStd = ((uint32_t )5793*(1000+SCISetInvVoltInching))/1000;

        if(SCISetBatSingleVolt >= 20 && SCISetBatSingleVolt <= 120)
            BatSingleVolt = SCISetBatSingleVolt;

        if(SCISetBatParaNum >= 1)
            BatParaNum = SCISetBatParaNum;
        
        
         ParaId =SCISetId;

	if(SCISetPowerWalkInTime <= 20)
		PowerWalkInTime = SCISetPowerWalkInTime;

	 if(SCISetFloatChgVoltComp >= 1 && SCISetFloatChgVoltComp <= 6)
		FloatChgVoltComp = SCISetFloatChgVoltComp;

	 if(SCISetAverageChgHoldTime < 1000)
		AverageChgHoldTime = SCISetAverageChgHoldTime;

	if(SCISetBatPreEODTime >= 1 && SCISetBatPreEODTime <= 100)
		BatPreEODTime = SCISetBatPreEODTime;
	
      	if(SCISetHotBakTime>1)
		HotBakTime = SCISetHotBakTime;

		
  //       if(SCISetLBS == 0)
   //         sWorkMode.bit.bLBSMode = 0;
   //     else if(SCISetLBS == 1)
   //         sWorkMode.bit.bLBSMode = 1;
    //    else if(SCISetLBS == 2)
    //        sWorkMode.bit.bLBSMode = 2;

        //if(SCISetStateCtrl & 0x8000)
          //  sInvRunState.bit.bOutForbid = 1;
        //else
          //  sInvRunState.bit.bOutForbid = 0;

        if(SCISetStateCtrl & 0x4000)
            sInvRunState.bit.bAutoOnForbid = 1;
        else
            sInvRunState.bit.bAutoOnForbid = 0;

        /*if(SCISetStateCtrl & 0x1000)
            sSCISetCmd.bit.bBuzzSilence = 1;
        else
            sSCISetCmd.bit.bBuzzSilence = 0;*/	

       VInvScale = ((uint32_t )VInvRevise * AcInvVoltCoff)>>12;
   
       VBpScale = ((uint32_t )VBpRevise * AcInvVoltCoff)>>12;
   
       VOutScale = ((uint32_t )VOutRevise * AcInvVoltCoff)>>12;
   
       VBUSPScale = ((uint32_t )VBusPRevise * VPBUS_SCALE_COEF)>>12;
   
       VBUSNScale = ((uint32_t )VBusNRevise * VNBUS_SCALE_COEF)>>12;

       VInvDCBias = ((uint32_t )VInvDcRevise * 2048)>>12;

	VinAScale = ((uint32_t )VinARevise * MAINS_VOLT_COEF)>>12;

    
		
	VchgPScale = ((uint32_t )VChgPRevise* VchgPScaleTemp)>>12;	
       VbatPScale = ((uint32_t )VBatPRevise* VbatScaleTemp)>>12;
       
}
///////////////////////////////故障记录处理函数/////////////////////////////////

void sInitEvent(void)
{
       uint16_t i;
	sEventLogWrite.wDataLength=sizeof(EVENTLOG);
       sEventLogWrite.wFaultCode = cNoFault;
	for(i =0; i<cMAXLOG; i++)
	{
		sEventLogWrite.wLineInputRVolt[i]=0;    // 输入R相电压
		sEventLogWrite.wLineInputRFrq[i]=0;    // 输入频率
              sEventLogWrite.wInvOutputRVolt[i]=0;    
	  	sEventLogWrite.wInvOutputRFrq[i]=0;    
	  	sEventLogWrite.wIInvRmsF[i]=0;    
		sEventLogWrite.wLineOutputRVolt[i]=0;    // 输出RST 三相电压
		sEventLogWrite.wLineOutputRFrq[i]=0;    // 输出频率

		sEventLogWrite.wNBusVolt[i]=0;
		sEventLogWrite.wPBusVolt[i]=0;
		sEventLogWrite.wNBatteryVolt[i]=0;
		sEventLogWrite.wPBatteryVolt[i]=0;
		sEventLogWrite.wIchgPF[i]=0;
		sEventLogWrite.wIchgNF[i]=0;

		sEventLogWrite.wLoadRPercent[i]=0;     // 输出负载

		//位变量数据  
		sEventLogWrite.wMainState_BITS[i]=0;
  	       sEventLogWrite.wBpState_BITS[i]=0;
  	       sEventLogWrite.wOutState_BITS[i]=0;
  	       sEventLogWrite.wRecOnOff_BITS[i]=0;
  	       sEventLogWrite.wInvOff_BITS[i]=0;
		sEventLogWrite.wRecState_BITS[i]=0;
		sEventLogWrite.wBatState_BITS[i]=0;
		sEventLogWrite.wInvState_BITS[i]=0;
		sEventLogWrite.wRecSystemFault_BITS[i]=0;
		sEventLogWrite.wInvSystemFault_BITS[i]=0;

		sEventLogWrite.wSpiIOInputFinalL[i]=0;
		sEventLogWrite.wSpiIOInputFinalH[i]=0;
		sEventLogWrite.wSpiIOOutputL[i]=0;
		sEventLogWrite.wSpiIOOutputH[i]=0;

		sEventLogWrite.wRecAuxState_BITS[i]=0;
		sEventLogWrite.wChargerState_BITS[i]=0;
		sEventLogWrite.wInvRunState_BITS[i]=0;
		sEventLogWrite.wInvAuxState_BITS[i]=0;
		sEventLogWrite.sIntFaultState[i]=0;
	}
	sEventLogWrite.wCheckSum=0;
}
void sEventDataVerified(void )
{
     uint16_t i,wCheckSum;
     uint16_t   *pData;
    
     wCheckSum =0;
     pData = &sEventLogRead.wDataLength;
     for(i=0; i<sizeof(EVENTLOG)-1;i++)
     {
          wCheckSum = wCheckSum+*pData;
          pData++;
     }
     if((sEventLogRead.wDataLength!=sizeof(EVENTLOG))||(wCheckSum !=sEventLogRead.wCheckSum))
     {
           sEventLogRead.wFaultCode = cNoFault;
           sI2CMainFlag.bit.bNewEvent =0;
	    sI2CMainFlag.bit.bWriteEvent =0;	    
     }
     else if( sEventLogRead.wFaultCode != cNoFault)
     {
         // sI2CMainFlag.bit.bNewEvent =1;    //先前故障未被取走
	   sI2CMainFlag.bit.bWriteEvent =0;
     }
}
////////////////////////////////////////////////////////////////////
//sClearEventRecod   在读取故障记录后调用
/////////////////////////////////////////////////////////////////////
void sClearEventRecod(void)
{
     sInitEvent();  
     sI2CMainFlag.bit.bNewEvent =0;
     sI2CMainFlag.bit.bWriteEvent =1;	     //保存eeprom	 
}
void sEventDataCopy(void)
{
     uint16_t i;
     uint16_t   *pRead,*pWrite;
     pRead = &sEventLogRead.wDataLength;
     pWrite = &sEventLogWrite.wDataLength;
     for(i=0; i<sizeof(EVENTLOG);i++)
     {
          *pRead++ = *pWrite++;
     } 
}
void I2C_ReadByte(void)
{
	uint16_t *pAddr;
//	pAddr = (uint32_t *)EEPROM_START_ADDRESS; 
	for(pAddr = (uint16_t *)EEPROM_START_ADDRESS;pAddr<(uint16_t *)(EEPROM_START_ADDRESS+sizeof(SIIC_EEPROM_MAP));)
	{
		*pEepromBuf++ = *pAddr++;
		 I2CReadCnt++;
	}
}
void I2C_WriteByte(uint16_t wLength)
{
	  FLASH_Status temp_stat;
		uint32_t temp_addr = EEPROM_START_ADDRESS;
		if(sI2CRunFlag.bit.bWriteHighAddr) //擦除FLASH
		{			
		    FLASH_Unlock();                                                                                                        // Flash??,??????????
		    temp_stat = FLASH_ErasePage(EEPROM_START_ADDRESS);           // ??????
				if(temp_stat != FLASH_COMPLETE)
		    {
						FLASH_Lock();
						return ;
		    }
				sI2CRunFlag.bit.bWriteHighAddr=0;
		} 
	  else 
		{
			  temp_addr = EEPROM_START_ADDRESS+I2CWriteCnt*2;
			  temp_stat = FLASH_ProgramHalfWord(temp_addr,*pEepromBuf);
				if(temp_stat != FLASH_COMPLETE)
				{
						FLASH_Lock();
						return ;
				}
		    I2CWriteCnt++;
				pEepromBuf++;
				if(I2CWriteCnt>=wLength)
				{
					  FLASH_Lock();
				}
		}     
}
void vFlash_Case(void)
{
   
    if(sI2CMainFlag.bit.bParInitial == 0)    // 上电初始化保存的参数 
    {		
        if(sI2CMainFlag.bit.bReadFlag==0)
        {
            sI2CMainFlag.bit.bReadFlag = 1;

            sI2CRunFlag.bit.bDelayFlag = 0;
            sI2CRunFlag.bit.bReadHighAddr = 1;
            sI2CRunFlag.bit.bReadByte = 1;
		
            EepromRomAddr = 0x00;		//读数据起始E2PROM地址
            I2CReadNum = sizeof(SIIC_EEPROM_MAP)/2;	//读数据个数
            I2CReadCnt = 0;
            I2CReadDelay = 0;
            I2CWriteDelay = 0;
            pEepromBuf = &StrEeprom.wDataLength;
        }
        else
        {
              if(I2CReadCnt < I2CReadNum)//将E2PROM数据读入I2CReciveData
                      I2C_ReadByte();
                else        //数据已读完
                {   
                      sI2CMainFlag.bit.bReadFlag = 0;
                      vI2C_DataVerified();
                      vI2C_DataRead();
                      sLogicState.bit.bParamFresh =1;
                      sI2CMainFlag.bit.bParInitial =1;
                }           
        }
    }
    else if(sI2CMainFlag.bit.bSCISetCmd || sI2CMainFlag.bit.bLCDSetCmd)   // 通讯设置参数
    {
        if(sI2CMainFlag.bit.bWriteFlag==0)
        {
            vI2C_DataSend();

            sI2CMainFlag.bit.bWriteFlag = 1;
		    
            sI2CRunFlag.bit.bDelayFlag = 1;	
            sI2CRunFlag.bit.bWriteHighAddr = 1;
            sI2CRunFlag.bit.bWriteByte = 1;

            I2CWriteCount = 0;
            EepromRomAddr = 0x00;
            I2CWriteNum = sizeof(SIIC_EEPROM_MAP);
            I2CWriteCnt = 0;
            pEepromBuf =  &StrEeprom.wDataLength;
	}
	else
	{
		 if(I2CWriteCnt < I2CWriteNum )
			I2C_WriteByte(I2CWriteNum); 
		 else
		 {
				 sI2CMainFlag.bit.bWriteFlag =0;
				 sI2CMainFlag.bit.bReadFlag =0;	   
				 sI2CMainFlag.bit.bSCISetCmd =0;
				 sI2CMainFlag.bit.bLCDSetCmd =0;
				 sI2CMainFlag.bit.bParInitial =0;
		} 
	} 
    }
	  
}
