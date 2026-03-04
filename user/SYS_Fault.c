void RecFault_Check(void)
{
   uint32_t  ChgPower;
   uint32_t  uTemp;
//输入过流检测
     if(sRecState.bit.bRecSource == 1)	 
	{
	       //计算电池消耗功率
	      if(sChargerState.bit.bBatChg)	
	       {
		       ChgPower = (((uint32_t )IchgPFH.DW.HWord*ACCurrFactor)>>12)*((((uint32_t )VbatPFH.DW.HWord+5)*4096)>>12);
			IchgAcRms = ChgPower/((((uint32_t )VinARmsF.DW.HWord+5)*410)>>12);  //折算成输入电流100倍定标
	       }
		else
		{
		     IchgAcRms=0;
		} 
		if(sLogicState.bit.b20ms)					//PFC过流检测
		{
		       if(IaInRms >(IchgAcRms+IMainsLoad))
			  	IInputCurrRms=IaInRms;
		       else
			   	IInputCurrRms = IchgAcRms+IMainsLoad;
			if(IInputCurrRms >IMainMax)   //大于空开值
			{
			       IInOverCurrCnt=IInOverCurrCnt+140; 
				 RecOverCurrLoad = IInputCurrRms;                     //记录过流时的负载百分比
			}
			else if(IInputCurrRms > IInOverPoint) 
			{
			       IInOverCurrCnt++;
				 RecOverCurrLoad = IInputCurrRms;                     //记录过流时的输入电流
			}
			else
			{
			      if(IInOverCurrCnt>0)
					 IInOverCurrCnt --;
			}
				
		}
		if(IInOverCurrCnt >= 3500)//	//70S/0.5S
		{
			IInOverCurrCnt= 3500;
			sRecState.bit.bRecOverCur = 1;
			//sRecState.bit.bBatterySource=1; 
		    //  sRecOnOff.bit.bOverCurr = 1;
		}
		else if(IInOverCurrCnt==0)
		{
		      sRecState.bit.bRecOverCur = 0;
		     // sRecState.bit.bBatterySource=0; 
			//sRecOnOff.bit.bOverCurr = 0;
		}
		RecCurrentLimCnt =0;
	}
	else 
	{
	      IInOverCurrCnt =0;   //非市电供电清0
	       if((sRecAuxState.bit.bMainRange == 0)&&(VinARmsF.DW.HWord>1770) //大于177V
                            && (sRecState.bit.bRecOverCur)
                            && (sLogicState.bit.b20ms))
              {
			      uTemp = ((int32_t)OutActivePower *RatingCapacity*10000)>>12;
		             IInputCurrRms = ( (int32_t)(uTemp*100/VinARmsF.DW.HWord)*4551)>>12;		//90%效率折算输入电流
//如果本机负载不小于过流时负载的75%不清过流
                            if((IInputCurrRms<(((int32_t)RecOverCurrLoad*3686)>>12)))
                                     RecCurrentLimCnt++;
                            else
                                     RecCurrentLimCnt = 0;

                            if(RecCurrentLimCnt >= 100)
                            {
                                     sRecState.bit.bRecOverCur = 0;
					 sRecOnOff.bit.bOverCurr = 0;
					 // sRecState.bit.bBatterySource=0; 
                                     RecCurrentLimCnt = 0;
                            }
            }  
	      
	}

//过温检测
	if(sLogicState.bit.b20ms)
	{
                // 硬件接地，NC PFC 温度报警
		if((TempINVFH >= 77)
			||((TempINV1Sample > 4000) && (TempInsideFH > 5))	//环境温度大于5度而模块温度低于0度
			||(TempInsideFH > 90))	//环境温度大于90度
			InvOverTempCnt += 3;
		else if((InvOverTempCnt > 0)
			&& (TempINVFH <= 65))
			InvOverTempCnt-= 6;

		//持续0.2s大于77度则报INV过温
		if(InvOverTempCnt >= 30)
		{
			sInvSystemFault.bit.bInvTempOver = 1;
			InvOverTempCnt = 30;
			sRecOnOff.bit.bOverTemp = 1;
			sInvOff.bit.bOverTemp = 1;
		}
		else if(InvOverTempCnt <= 0)
		{
			sInvSystemFault.bit.bInvTempOver = 0;
			InvOverTempCnt = 0;

			sRecOnOff.bit.bOverTemp = 0;
			sInvOff.bit.bOverTemp = 0;
		}

		//if(sRecSystemFault.bit.bRecTempOver)
		//	sRecOnOff.bit.bOverTemp = 1;
		//else
		///	sRecOnOff.bit.bOverTemp = 0;
		
		//if(sInvSystemFault.bit.bInvTempOver)
		//	sInvOff.bit.bOverTemp = 1;
		//else
		//	sInvOff.bit.bOverTemp = 0;
	}

// 软启动检测
	if((sLogicState.bit.b20ms)&&(sRecAuxState.bit.bMSTSSoftStart == 2))
	{
		if((VoltBUSPFH.DW.HWord < (((uint32_t )VinARmsF.DW.HWord * 4915)>>12))		//22181－－120%
			||  (VoltBUSNFH.DW.HWord < (((uint32_t )VinARmsF.DW.HWord * 4915)>>12)))
			SoftStartFaultCnt++;
		else
			SoftStartFaultCnt = 0;

		if(SoftStartFaultCnt >= 5)
		{
			sRecSystemFault.bit.bSoftStartupFault = 1;
			sRecOnOff.bit.bSoftStartupFault = 1;
			SoftStartFaultCnt = 0;
		}
	}

	if((RecSoftCount == (REC_SOFT_TIME_CNT-1))
			&& ((VoltBUSPF.DW.HWord < 3000)		//4915－－120%
			|| (VoltBUSNF.DW.HWord < 3000)))
	{
		sRecSystemFault.bit.bSoftStartupFault = 1;
		sRecOnOff.bit.bSoftStartupFault = 1;
	}

//电池自检时，电池断电检测
	if((sBatState.bit.bBatOffline) &&(sRecAuxState.bit.bBatChecking))
		sBatState.bit.bBatFault = 1;			//考虑到电池自检时断电，要用快速判断确定电池故障切主路

//均不供电检测
	if(((sRecState.bit.bPhaseLock == 1)
		&& (sRecState.bit.bRecOverCur == 0))
		|| ((sBatState.bit.bBatAvailable)
		&& (sRecAuxState.bit.bBatColdBootFail == 0)))
		sRecOnOff.bit.bNoPowerSupply = 0;
	else
		sRecOnOff.bit.bNoPowerSupply = 1;

	if(abs(VInvACRated) > VBRIDGESHORT_POINT)
	{
		if(sLogicState.bit.b1ms)
		{
			if(++BridgeShortCnt >= 500)
			{
				sInvSystemFault.bit.bInvBrigeShort = 1;	//桥臂直通故障置位
				sRecOnOff.bit.bBridgeShort = 1;
				BridgeShortCnt = 500;
			}
		}
	}
	else
		BridgeShortCnt = 0;

	
	if((sLogicState.bit.bPowerOnTimeOut) && 
		(((sRecAuxState.bit.bMainRenewTimeOut == 0) && (sInvRunState.bit.bBpInvSupply == 2))
		|| (sRecAuxState.bit.bMainRenewTimeOut)))
	{
	//风扇故障检测(母线压差可能会误触发此信号，故判断时间加大到两秒)
		if(IfGPIO_FAN_FAULT() == SET)
		{
			if(sLogicState.bit.b20ms)
			{
				RecFanFaultCnt++;
				if(RecFanFaultCnt > 250)
				{
				       sRecOnOff.bit.bFanFault = 1;  
					RecFanFaultCnt = 0;
				}
			}
		}
		else
			RecFanFaultCnt = 0;
	}


}

void ChgFault_Check(void)
{
         if(sChargerState.bit.bBatChg)
         {
                   if(((VbatPFH.DW.HWord + 100) < BatFloatChgVolt) && (ChgPDuty > (CHARGE_PWM_CMP_LMT - 100))
                            && (IchgPF.DW.HWord < 26))                    //充电电流小于0.2A 
                   {
                            if(sLogicState.bit.b20ms)
                                     PChgRuinCnt ++;
                            if(PChgRuinCnt > 500)               //      10秒
                                   ;//  sRecSystemFault.bit.bBatPChgFault = 1;
                   }
                   else
                            PChgRuinCnt = 0;
 
                   if(VchgDectPRated > BatOverVolt)
                   {
                            if(sLogicState.bit.b20ms)
                                     PChgOverCnt ++;
                            if(PChgOverCnt > 3000)   //      1分钟
                                  ;//   sRecSystemFault.bit.bBatPChgFault = 1;
                   }
                   else
                            PChgOverCnt = 0;    
         }
}



void BusFault_Check(void )
{
	if((sCommandSignal.bit.bPFCEnable)
		&& (!(sRecSystemFault.all & 0x3080)))				//母线压差大和过压不进
	{
		if(((VoltBUSPF.DW.HWord >= VBUS_HIGH) || (VoltBUSNF.DW.HWord >= VBUS_HIGH)))
		{
			DCDiffFaultCnt = 0;
			DCLowFaultCnt = 0;
			BusLowVoltCnt = 0;
			
			if(sLogicState.bit.b1ms)
			{
					BusOverVoltCnt++;
				
				if(BusOverVoltCnt >= 20)
				{
					sRecSystemFault.bit.bDCOverVoltage = 1;				//母线过压
					BusOverVoltCnt = 0;
				}
			}
		}
		else if((sRecState.bit.bRecReady)
		&& ((VoltBUSPF.DW.HWord < BUS_LOW_POINT) || (VoltBUSNF.DW.HWord < BUS_LOW_POINT)))
		{
			BusOverVoltCnt = 0;
			DCDiffFaultCnt = 0;
			DCLowFaultCnt = 0;
			if(sLogicState.bit.b1ms)		//TempAct 改为20ms时基
			{
				BusLowVoltCnt ++;

				if(BusLowVoltCnt >=20)
				{
					if((sRecState.bit.bRecSource == 2)
						//&&(VMainsRms_18 <= 800)			//TempAct	是否要加此条件
						&&((VbatPF.DW.HWord < 200))
						)
					{
						sBatState.bit.bBatEOD = 1;
						BusLowVoltCnt = 0;
					}

				}
				else if(BusLowVoltCnt >=200)
				{
					sRecSystemFault.bit.bDCLowVolt = 1;
					BusLowVoltCnt = 0;
						
				}
			}
		}
		else if((abs(VoltBUSPF.DW.HWord - VoltBUSNF.DW.HWord)) >= VBUS_DIFF)	//母线压差大于30V
		{
			DCLowFaultCnt = 0;
			BusOverVoltCnt = 0;
			BusLowVoltCnt = 0;
			if(sLogicState.bit.b20ms)
			{
				DCDiffFaultCnt++;
				if(DCDiffFaultCnt >= 3000)
				{
					sRecSystemFault.bit.bBusVoltDiffOver = 1;		//母线压差大
					DCDiffFaultCnt = 0;
				}
			}
		}
		else if((VoltBUSPF.DW.HWord < BusVoltLowPoint)	//母线电压低于设定10V
				|| (VoltBUSNF.DW.HWord < BusVoltLowPoint))
		{
			DCDiffFaultCnt = 0;
			BusOverVoltCnt = 0;
			BusLowVoltCnt = 0;
			if(sLogicState.bit.b20ms)
			{
				DCLowFaultCnt++;
				if(DCLowFaultCnt >= 6000)
				{
					sRecSystemFault.bit.bDCLowVolt = 1;		//母线欠压
					DCLowFaultCnt = 0;
					
					if((sRecState.bit.bRecSource == 2)
						//&&(VMainsRms_18 <= 800)			//TempAct	是否要加此条件
						&&((VbatPF.DW.HWord < 200))
						)
						sBatState.bit.bBatEOD = 1;
				}
			}
		}
		else
		{
//			sRecSystemFault.all &= 0x0D7FF;					//只清母线欠压和母线异常
			DCDiffFaultCnt = 0;
			DCLowFaultCnt = 0;
			BusOverVoltCnt = 0;
			BusLowVoltCnt = 0;
		}
	}	            

	if(sRecSystemFault.bit.bDCOverVoltage)	//DPFC
	{
		DISABLE_ACPFC_ALL_PWM();
	}

	if(((sRecSystemFault.all & 0x3080))&&(sCommandSignal.bit.bPFCEnable))
	{
		sRecSystemFault.bit.bDcAbnormal = 1;
		DcFaultRecoverCnt = 5;
	}

	if((sCommandSignal.bit.bPFCEnable)
		&& (sRecSystemFault.bit.bDcAbnormal)
		&& (sBatState.bit.bBatEOD == 0))
	{
		sRecSystemFault.bit.bRecFault = 1;
		sRecOnOff.bit.bRecFaultOff = 1;
	}

//加母线异常包括过压的5分钟自恢复
	if(sRecSystemFault.bit.bDcAbnormal)
	{
		
		if((sLogicState.bit.b1min) && (DcFaultRecoverCnt > 0))
			DcFaultRecoverCnt--;
		else if(DcFaultRecoverCnt == 0)
		{
			sRecSystemFault.all &= 0x0C77E;		//清母线欠压、过压、母线电压异常、压差大
			sRecOnOff.bit.bRecFaultOff = 0;
		}
	}
}

/*********************************************************************
函数名:vOverLoad_Case()
描  述:负载判别模块
输入量:
输出量:
*********************************************************************/
void vOverLoad_Case(void )
{
	uint16_t	i;
	uint16_t	Value;

	if(sInvRunState.bit.bBpInvSupply == 2)				//本机逆变供电
	{
		sInvAuxState.bit.bBpOverLoad = 0;
		sInvRunState.bit.bBpOverCurr = 0;

		if(sRMSCALLogic.bit.bOutFilterCAL)	//  // sRMSCALLogic.bit.bInvRMSCAL
		{
			if(OutActivePowerRate >= OutCapacity)
				LoadPercent = OutActivePowerRate;
			else
				LoadPercent = OutCapacity;

			if(LoadPercent <= OverLoad_Bound[0])		//未过载
			{
				sInvState.bit.bInvOverload = 0;
				OverloadConfirmCnt = 0;
			}
			else if(sOverLoadDelay.all > 0)				//之前有过载延时
			{
				if(LoadPercent > OVERLOADPOINT)
					sInvState.bit.bInvOverload = 1;
			}
			else if(LoadPercent > OVERLOADPOINT)			//过载确认
			{
				OverloadConfirmCnt++;
				if(OverloadConfirmCnt >= 3)
				{
					sInvState.bit.bInvOverload = 1;
					OverloadConfirmCnt = 0;			
				}
			}
	
			if(sInvState.bit.bInvOverload)
			{
				//负载回差处理
				if(LoadPercent >= LoadPercent_Old)
				{
					Value = LoadPercent - OVERLOAD_GAP;
					for(i=sOutState.bit.bOverLoadState;i<4;i++)
					{
						if(Value < OverLoad_Bound[i])
							break;
					}
				}
				else
				{
					for(i=sOutState.bit.bOverLoadState;i>0;i--)
					{
						if(LoadPercent> OverLoad_Bound[i-1])
							break;
					}
				}
	
				sOutState.bit.bOverLoadState = i;
			}
			else	
				sOutState.bit.bOverLoadState = 0;
		}
	}
	else if(sInvRunState.bit.bBpInvSupply == 1)			//旁路供电
	{
		sOutState.bit.bOverLoadState = 0;
		sInvState.bit.bInvOverload = 0;

		if(OutActivePowerRate >= OutCapacity)
			LoadPercent = OutActivePowerRate;
		else
			LoadPercent = OutCapacity;

		if(LoadPercent < NONOVERLOADPOINT)
		{
			sInvAuxState.bit.bBpOverLoad = 0;
			sInvRunState.bit.bBpOverCurr = 0;
		}
		else
		{
			sInvAuxState.bit.bBpOverLoad = 1;

			if(LoadPercent < BPOVERLOADPOINT)
				sInvRunState.bit.bBpOverCurr = 0;
			else
				sInvRunState.bit.bBpOverCurr = 1;
		}
	}
	else													//均不供电
	{
		sOutState.bit.bOverLoadState = 0;
		sInvAuxState.bit.bBpOverLoad = 0;
		sInvRunState.bit.bBpOverCurr = 0;
		sInvState.bit.bInvOverload = 0;
		LoadPercent = 0;
	}

	if(sLogicState.bit.b20ms)
	{     
		#if TURKEY == 1	// 土耳其过载逻辑
			if(TempInsideFH < 35)
			{
				switch(sOutState.bit.bOverLoadState)			//过载延时处理
				{
					case 0:
						if(sOverLoadDelay.all >= 60)
							sOverLoadDelay.all -= 60;
						else
							sOverLoadDelay.all = 0;
						
						break;

					case 1:		sOverLoadDelay.all+= 6;		break;	// 10min
					case 2:		sOverLoadDelay.all+= 60;		break;	// 1min
					case 3:		sOverLoadDelay.all+= 1200;	break;	// 3s
					case 4:		//sOverLoadDelay.all+= 12000;	break;
					default:                                                       break;
				}
			}
			else// if(TempInsideFH > 35)
			{
				switch(sOutState.bit.bOverLoadState)			//过载延时处理
				{
					case 0:
						if(sOverLoadDelay.all >= 60)
							sOverLoadDelay.all -= 60;
						else
							sOverLoadDelay.all = 0;
						
						break;

					case 1:		sOverLoadDelay.all+= 60;		break;	//  1min
					case 2:		sOverLoadDelay.all+= 1200;	break;	//  3s
					case 3:		//sOverLoadDelay.all+= 1200;	break;
					case 4:		//sOverLoadDelay.all+= 12000;	break;
					default:                                                       break;
				}
			}
		#else

		if(sRecState.bit.bRecSource == 2)   //电池供电
	     	{
			switch(sOutState.bit.bOverLoadState)			//过载延时处理
			{
				case 0:
					if(sOverLoadDelay.all >= 60)
						sOverLoadDelay.all -= 60;
					else
						sOverLoadDelay.all = 0;
					
					break;

				case 1:		//sOverLoadDelay.all+= 6;		break;
				case 2:		sOverLoadDelay.all+= 144;		break;
				case 3:		//verLoadDelay.all+= 60;		break;
				case 4:		sOverLoadDelay.all+= 12000;	break;//300MS
				default:                                                         break;
			}
	     	}
		else 
	 	{
	 	       switch(sOutState.bit.bOverLoadState)			//过载延时处理
			{
				case 0:
					if(sOverLoadDelay.all >= 60)
						sOverLoadDelay.all -= 60;
					else
						sOverLoadDelay.all = 0;
					
					break;

				case 1:	//	sOverLoadDelay.all++;		break;
				case 2:		sOverLoadDelay.all+= 144;	break; //25S
				case 3:		//sOverLoadDelay.all+= 60;		break;
				case 4:		sOverLoadDelay.all+= 12000;	break;//300MS
				default:                                                         break;
			}
	 	}

		#endif
		
	     

		
		if(sOverLoadDelay.bit.HWord >= 2)				//过载延时到
		{
			if(sOverLoadDelay.bit.LWord>=0xBF20)
			{
				    sInvAuxState.bit.bOverloadDeadline = 1;
				    sInvOff.bit.bOverloadDeadline = 1;			//过载导致关机
				    sOverLoadDelay.all = 180000;				
			}
		}
		else if(sOverLoadDelay.all == 0)
		{
			sInvAuxState.bit.bOverloadDeadline = 0;
			sInvOff.bit.bOverloadDeadline = 0;	
		}
	}

	LoadPercent_Old = LoadPercent;
}


void InvFault_Check(void )
{
	if(sLogicState.bit.b20ms)
	{
		if(sInvRunState.bit.bBpInvSupply == 2)
		{
			if((abs(VInvDCAvg)) >= INVDCOVER)
			{
				InvDCOverCnt++;
				if(InvDCOverCnt >= 100)	//	2S
				{
					sInvSystemFault.bit.bInvDCOver = 1;			//逆变电压直流分量过大
					InvDCOverCnt = 100;
				}
			}
			else
			{
				InvDCOverCnt = 0;
				sInvSystemFault.bit.bInvDCOver = 0;
			}
		}
		else
			sInvSystemFault.bit.bInvDCOver = 0;
	}

//逆变器故障判断
/*	if((sInvRunState.bit.bBpInvSupply == 2)			//逆变供电
		&& (sInvSystemFault.bit.bInvFault == 0)
		&& (sInvSystemFault.bit.bInvSTSOpen == 0))	//逆变晶闸管未断路
	{
		if((VOutRms > OUTOVERVOLT_HIGH)
			|| (VOutRms < OUTOVERVOLT_LOW))
		{
			if(sLogicState.bit.b20ms)
			{
				InvFault500msCnt ++;
				if(InvFault500msCnt >= 25)
				{
					sInvSystemFault.bit.bInvFault = 1;
					sInvOff.bit.bInvFault = 1;
					InvFault500msCnt = 0;
				}
			}
		}
		else
			InvFault500msCnt = 0;
	}
	else
		InvFault500msCnt = 0; */
}


void STSFault_Check(void )
{

	if(sLogicState.bit.bPowerOnTimeOut)
	{
		BpSTSShortCnt1 = 0;
		//逆变晶闸管断路判断
		if(InvSTSOpenIngt > 1152)		//一个周期120个点1229*120/128 = 1152	30%
		{
			sIntFaultState.bit.bInvSTSOpenRapid = 1;
			if(sInvRunState.bit.bBpEmergency == 1)//if(sInvRunState.bit.bBpStatus < 2)	//NoPOffEnhance
				sInvOff.bit.bInvSTSOpen = 1;
		}
		else
			sIntFaultState.bit.bInvSTSOpenRapid = 0;
		
		
		if(sInvState.bit.bInvStage < 3)			//本机非逆变侧
		{
			InvSTSOpenIngt = 0;			//逆变未供电，不判晶闸管短路快速判断
				
			/*if(sLogicState.bit.b20ms)
			{
				if((IInvRmsF.DW.HWord > STSSHORTCURR)
					&& ((abs(VInvRmsF.DW.HWord - VOutRmsF.DW.HWord)) < STSSHORTVOLTDIFF)
					&& (VOutRmsF.DW.HWord > OUTSHORTVOLT))
				{
					InvSTSShortCnt++;
					if(InvSTSShortCnt >= 500)
					{
						DISABLE_INV_PWM();
						EPwm3Regs.DBCTL.all = 0x0000;			//死区设置
						sInvSystemFault.bit.bInvSTSShort = 1;
						sInvOff.bit.bInvSTSShort = 1;
						InvSTSShortCnt = 0;
					}
				}
				else
					InvSTSShortCnt = 0;
			} */
		}
		else
		{
			InvSTSShortCnt = 0;
			
			if(InvSupplyCnt > 50)
			{
				if(abs(IOutRated) > STS_OPEN_CURR)		//大于10%清InvSTSOpenIngt_19
					InvSTSOpenIngt = 0;
				else if(sIntFaultState.bit.bInvSTSOpenRapid)
					sInvSystemFault.bit.bInvSTSOpen = 1;
			}
			else
				InvSTSOpenIngt = 0;
		}
	
	}
	if((sInvRunState.bit.bBpInvSupply != 2) && (sInvState.bit.bInvStage == 0)
		&& (((VOutRms > 2048) && ((abs(VOutRms - VInvRms)) < 410)
				&& (abs(VInvRatedAvg) < 800))))
		sInvOff.bit.bInvRlyStick = 1;
	else
		sInvOff.bit.bInvRlyStick = 0;

	if(sInvOff.bit.bInvRlyStick)
	{
		if((InvRlyStickCnt < 200) && (sLogicState.bit.b20ms))
			InvRlyStickCnt ++;

		if(InvRlyStickCnt >= 150)
			sBreakState.bit.bInvRlyStickConf = 1;
	}
	else
	{
		sBreakState.bit.bInvRlyStickConf = 0;
		InvRlyStickCnt = 0;
	}
}


void SystemFault_Check(void )
{
	uint16_t	Temp;

	//输出短路判断
	if((sRMSCALLogic.bit.bOutRMSCAL)
		&& (sInvRunState.bit.bBpInvSupply))
	{
		if(sInvRunState.bit.bBpInvSupply == 2)	//逆变输出则电压判断点为额定的75%
			Temp = OUTSHORTVOLT;
		else											//旁路输出则为电压保护范围下限的75%
			Temp = (((uint32_t )VoltDnProtectPoint * OUTSHORTVOLT)>>12);

		if((VOutRms < Temp)						//电压小
			&& (IOutRms > OUTSHORTCURR))			//电流大
			CirShortCnt++;
		else
			CirShortCnt = 0;

		if(CirShortCnt >= 3)
		{
			sInvState.bit.bOutShort = 1;
			sInvOff.bit.bOutShort = 1;
			CirShortCnt = 0;
		}
	}

}

void ParallelFault_Check(void )
{

}

void NoParallelFault(void )
{

}



/*********************************************************************
函数名:vFault_Check()
功  能:故障检测处理模块
输入量:
输出量:
*********************************************************************/
void vFault_Check(void )
{
	RecFault_Check();				//整流器故障检测
	ChgFault_Check();
	BusFault_Check();				//直流母线故障检测

	InvFault_Check();				//逆变器故障检测
	//if(sLogicState.bit.bInitialReady)
	//    STSFault_Check();				//晶闸管故障检测

	//if((sWorkMode.bit.bParallelMode))
	//	ParallelFault_Check();			//并机故障检测
	//else
		NoParallelFault();
		
	SystemFault_Check();			//系统故障检测
}
