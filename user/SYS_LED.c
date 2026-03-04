
//////////////////////////////////////////////////////////////////////////

void sLedShowLoaderLevel(uint16_t wTmCnt)
{
     uint16_t  wTemp;
     wTemp=((uint32_t )LoadPercent * 1000)>>12;
     sPanelLedFlag.bit.bStatusLoad =1;
     if((sInvAuxState.bit.bBpOverLoad ==1)||(sInvState.bit.bInvOverload ==1))
     {
         if((wTmCnt%25)==0)
         {
             sPanelLedFlag.bit.bLoadLevel1  =~sPanelLedFlag.bit.bLoadLevel1;   
             sPanelLedFlag.bit.bLoadLevel2  =~sPanelLedFlag.bit.bLoadLevel2;
             sPanelLedFlag.bit.bLoadLevel3  =~sPanelLedFlag.bit.bLoadLevel3;   
             sPanelLedFlag.bit.bLoadLevel4  =~sPanelLedFlag.bit.bLoadLevel4;   
         }
     }
     else if(wTemp<50)
     {
         sPanelLedFlag.bit.bLoadLevel1 =0; 
         sPanelLedFlag.bit.bLoadLevel2 =0;
         sPanelLedFlag.bit.bLoadLevel3 =0;   
         sPanelLedFlag.bit.bLoadLevel4 =0;
     } 
     else if(wTemp<250)
     {
         sPanelLedFlag.bit.bLoadLevel1 =1; 
         sPanelLedFlag.bit.bLoadLevel2 =0;
         sPanelLedFlag.bit.bLoadLevel3 =0;   
         sPanelLedFlag.bit.bLoadLevel4 =0;
     }
     else if(wTemp<500)
     {
         sPanelLedFlag.bit.bLoadLevel1 =1;   
         sPanelLedFlag.bit.bLoadLevel2 =1;  
         sPanelLedFlag.bit.bLoadLevel3 =0;   
         sPanelLedFlag.bit.bLoadLevel4 =0;  
     }
     else if(wTemp<750)
     {
         sPanelLedFlag.bit.bLoadLevel1 =1;   
         sPanelLedFlag.bit.bLoadLevel2 =1;  
         sPanelLedFlag.bit.bLoadLevel3 =1;
         sPanelLedFlag.bit.bLoadLevel4 =0;		
     }
     else 
     {
         sPanelLedFlag.bit.bLoadLevel1 =1;   
         sPanelLedFlag.bit.bLoadLevel2 =1;
         sPanelLedFlag.bit.bLoadLevel3 =1;   
         sPanelLedFlag.bit.bLoadLevel4 =1;  
     }
     
}
void sLedShowBatteryCapLevel(uint16_t wTmCnt)
{
     uint16_t  wTemp;
    wTemp=BatPercentC;
    sPanelLedFlag.bit.bStatusBatCap =1;
    if((sBatState.bit.bBatOffline == 1))
    {
         sPanelLedFlag.bit.bBatCapLevel1 =0;  
         sPanelLedFlag.bit.bBatCapLevel2 =0;  
         sPanelLedFlag.bit.bBatCapLevel3 =0;  
         sPanelLedFlag.bit.bBatCapLevel4 =0; 
    }
    else if((sBatState.bit.bBatEOD)&&(wTemp<25))
    {
       if((wTmCnt%25)==0)
       {
           sPanelLedFlag.bit.bBatCapLevel1  =~sPanelLedFlag.bit.bBatCapLevel1;
	    sPanelLedFlag.bit.bBatCapLevel2 =0;  
           sPanelLedFlag.bit.bBatCapLevel3 =0;  
           sPanelLedFlag.bit.bBatCapLevel4 =0;  
       }
    }
   else if(wTemp<25)
    {
         sPanelLedFlag.bit.bBatCapLevel1 =1;  
         sPanelLedFlag.bit.bBatCapLevel2 =0;  
         sPanelLedFlag.bit.bBatCapLevel3 =0;  
         sPanelLedFlag.bit.bBatCapLevel4 =0;  
    }
    else if(wTemp<50)
    {
        sPanelLedFlag.bit.bBatCapLevel1 =1;   
        sPanelLedFlag.bit.bBatCapLevel2 =1; 
        sPanelLedFlag.bit.bBatCapLevel3 =0;  
        sPanelLedFlag.bit.bBatCapLevel4 =0;  
    }
    else if(wTemp<75)
    {
        sPanelLedFlag.bit.bBatCapLevel1 =1;   
        sPanelLedFlag.bit.bBatCapLevel2 =1;  			 
        sPanelLedFlag.bit.bBatCapLevel3 =1;
        sPanelLedFlag.bit.bBatCapLevel4 =0;  		
    }
    else 
    {
        sPanelLedFlag.bit.bBatCapLevel1 =1;   
        sPanelLedFlag.bit.bBatCapLevel2 =1;
        sPanelLedFlag.bit.bBatCapLevel3 =1;   
        sPanelLedFlag.bit.bBatCapLevel4 =1;  
    }
    
}

void sLedDisplayFail(void)
{
    if(sLedControlFlag.bit.bSysFault !=0)   //显示故障代码
    {
       sPanelLedFlag.bit.bLoadLevel1 =0;
   	sPanelLedFlag.bit.bLoadLevel2 =0;
   	sPanelLedFlag.bit.bLoadLevel3 =0;
   	sPanelLedFlag.bit.bLoadLevel4 =0;	
   	
   	if((sRecSystemFault.bit.bRecFault) ||(sRecState.bit.bRecOverCur))  //整流器故障
   	{
   	    sPanelLedFlag.bit.bLoadLevel3 =1;
   	    sPanelLedFlag.bit.bLoadLevel4 =1;
   	}
       else if((sInvSystemFault.bit.bInvFault)||(sInvSystemFault.bit.bInvBrigeShort))   // 逆变器故障
   	{
   	    sPanelLedFlag.bit.bLoadLevel2=1;
   	    sPanelLedFlag.bit.bLoadLevel4 =1;	
   	}
       else if((sInvSystemFault.bit.bInvSTSShort)||(sInvSystemFault.bit.bInvSTSOpen)  // 逆变晶闸管故障
   		||(sInvSystemFault.bit.bBpSTSShort) ||(sInvSystemFault.bit.bBpSTSOpen)
   		||(sBreakState.bit.bInvRlyStickConf ))           // 旁路晶闸管故障
   	{
                 sPanelLedFlag.bit.bLoadLevel2=1;
   		sPanelLedFlag.bit.bLoadLevel3 =1;
   		sPanelLedFlag.bit.bLoadLevel4 =1; 
   	}
       else if((sRecSystemFault.bit.bDcAbnormal)||(sRecSystemFault.bit.bDCOverVoltage)
   	   	||(sRecSystemFault.bit.bDCLowVolt)||(sRecSystemFault.bit.bBusVoltDiffOver))  // 直流母线异常
   	{
   	    sPanelLedFlag.bit.bLoadLevel1=1;
   	    sPanelLedFlag.bit.bLoadLevel4 =1; 
   	}
       else if((sRecSystemFault.bit.bRecTempOver)||(sInvSystemFault.bit.bInvTempOver))  //整流模块过温,逆变模块过温
   	{
   	    sPanelLedFlag.bit.bLoadLevel1 =1;
   	    sPanelLedFlag.bit.bLoadLevel3=1;
   	    sPanelLedFlag.bit.bLoadLevel4=1;
   	}
       else if((sRecSystemFault.bit.bBatPChgFault)||(sRecSystemFault.bit.bBatNChgFault)||(sBatState.bit.bBatOverVoltage)) // 充电器故障
   	{
   	    sPanelLedFlag.bit.bLoadLevel1 =1;
   	    sPanelLedFlag.bit.bLoadLevel2=1;
   	    sPanelLedFlag.bit.bLoadLevel4=1;
   	}
       else if((sRecOnOff.bit.bFanFault) )   // 风扇故障 (0) 风扇电源
   	{
   	    sPanelLedFlag.bit.bLoadLevel4 =1;
   	}
          else if(sLogicState.bit.bInitialFault)  // 初始化故障
   	{
   	    sPanelLedFlag.bit.bLoadLevel3 =1;	
   	}
   	else if((sRecSystemFault.bit.bSoftStartupFault)||(sRecOnOff.bit.b15VPowerLost))   // 软启动失败
   	{
   	    sPanelLedFlag.bit.bLoadLevel1 =1;
   	    sPanelLedFlag.bit.bLoadLevel3 =1;
   	}
       else if((sInvSystemFault.bit.bCANFault)||(sInvSystemFault.bit.bCurrShareFault)||(sInvSystemFault.bit.bParaCableDisConnect)||(sInvSystemFault.bit.bParaComFault))   //  CAN通信故障并机均流故障
   	{
   	    sPanelLedFlag.bit.bLoadLevel2=1;
   	}
       else if(sInvState.bit.bOutShort)   //短路
      {
              sPanelLedFlag.bit.bLoadLevel1 =1;
              sPanelLedFlag.bit.bLoadLevel2 =1;
              sPanelLedFlag.bit.bLoadLevel3 =1;
              sPanelLedFlag.bit.bLoadLevel4 =1;         
       }
	else
	{
	       if(InterruptCount<9000)
	       {
		       sPanelLedFlag.bit.bLoadLevel1 =1;
	              sPanelLedFlag.bit.bLoadLevel2 =1;
	              sPanelLedFlag.bit.bLoadLevel3 =1;
	              sPanelLedFlag.bit.bLoadLevel4 =1;    
	       }
				 
		else 
		{
			sPanelLedFlag.bit.bLoadLevel1 =0;
	              sPanelLedFlag.bit.bLoadLevel2 =0;
	              sPanelLedFlag.bit.bLoadLevel3 =0;
	              sPanelLedFlag.bit.bLoadLevel4 =0;    
		}
	 }
    }
}

void sLedLedPre(void)
{ 
      sLedControlFlag.bit.bSysFault  =0;
      //故障模式
       if((sRecSystemFault.bit.bRecFault) ||(sRecState.bit.bRecOverCur))  //整流器故障
	{
	    sLedControlFlag.bit.bSysFault  =1;
	}
       if((sInvSystemFault.bit.bInvFault)||(sInvSystemFault.bit.bInvBrigeShort))   // 逆变器故障
	{
	    sLedControlFlag.bit.bSysFault  =1;	
	}
       if((sInvSystemFault.bit.bInvSTSShort)||(sInvSystemFault.bit.bInvSTSOpen)  // 逆变晶闸管故障
		||(sInvSystemFault.bit.bBpSTSShort) ||(sInvSystemFault.bit.bBpSTSOpen)
		||(sBreakState.bit.bInvRlyStickConf ))           // 旁路晶闸管故障
	{
            sLedControlFlag.bit.bSysFault  =1;
	}
      if((sRecSystemFault.bit.bDcAbnormal)||(sRecSystemFault.bit.bDCOverVoltage)
	   	||(sRecSystemFault.bit.bDCLowVolt)||(sRecSystemFault.bit.bBusVoltDiffOver))  // 直流母线异常
	{
            sLedControlFlag.bit.bSysFault  =1;
	}
       if((sRecSystemFault.bit.bRecTempOver)||(sInvSystemFault.bit.bInvTempOver))  //整流模块过温,逆变模块过温
	{
            sLedControlFlag.bit.bSysFault  =1;
	}
      if((sRecSystemFault.bit.bBatPChgFault)||(sRecSystemFault.bit.bBatNChgFault)||(sBatState.bit.bBatOverVoltage)) // 充电器故障
	{
            sLedControlFlag.bit.bSysFault  =1;
	}
       if((sRecOnOff.bit.bFanFault))   // 风扇故障 (0) 风扇电源
	{
            sLedControlFlag.bit.bSysFault  =1;
	}
       if((sLogicState.bit.bInitialFault)||(sRecOnOff.bit.b15VPowerLost)	)  // 初始化故障
	{
            sLedControlFlag.bit.bSysFault  =1;
	}
	if(sRecSystemFault.bit.bSoftStartupFault)   // 软启动失败
	{
            sLedControlFlag.bit.bSysFault  =1;
	}
       if((sInvSystemFault.bit.bCANFault)||(sInvSystemFault.bit.bCurrShareFault)||(sInvSystemFault.bit.bParaCableDisConnect)||(sInvSystemFault.bit.bParaComFault))   //  CAN通信故障并机均流故障
	{
            sLedControlFlag.bit.bSysFault  =1;
	}
       if(sInvState.bit.bOutShort)   //短路
       {
            sLedControlFlag.bit.bSysFault  =1;       
       }	    
	if((sInvRunState.bit.bBpOverCurr ))
	{
            sLedControlFlag.bit.bSysFault  =1;       
       }	
 }
void sLedDisplay(void)
{
	static  uint16_t   wOnOffCnt=0;
	if(wOnOffCnt<999) wOnOffCnt++;
	else wOnOffCnt =0;
	if(PowerOnDelayCnt <= 100)
	{
	      
		if((InterruptCount%3600)<1800)
		{
			sPanelLedFlag.all = 0;

		}
		else 
		{
			sPanelLedFlag.all = 0xffff;
		}
		return;
	}
	//自检模式特殊处理
	if((sRecAuxState.bit.bBatChecking) ||(sLogicState.bit.bPowerOnTimeOut == 0))
	{

		if(sLedControlFlag.bit.bLedSelfTest ==0)
		{
			sPanelLedFlag.all =0;
			sPanelLedFlag.bit.bStatusInv=1;
		}
		if(( wOnOffCnt %25 )==0) 
		{
			sPanelLedFlag.all= sPanelLedFlag.all<<1;
		}
		if((wOnOffCnt %(4*25))==0)
		{
			sPanelLedFlag.all =0;
			sPanelLedFlag.bit.bStatusInv=1;
		}
		sLedControlFlag.bit.bLedSelfTest=1;
		return;
	}
	else
	{
	       sLedControlFlag.bit.bLedSelfTest =0;
	} 
	sPanelLedFlag.bit.bStatusInv =0;
	sPanelLedFlag.bit.bStatusBps =0;
	sPanelLedFlag.bit.bStatusBat =0;
	sPanelLedFlag.bit.bStatusFault=0;
	     // inv 
	if((sRecState.bit.bRecSource == 1)&&(sInvRunState.bit.bBpInvSupply == 2)||(sInvRunState.bit.bBpInvSupply == 2&&sRecState.bit.bRecSource == 2 )) // 市电模式   
	{
		if(sInvState.bit.bInvOverload) //逆变过载
		{
			if(InterruptCount<9000)
				sPanelLedFlag.bit.bStatusInv = 0;
			else 
				sPanelLedFlag.bit.bStatusInv = 1;
		}
		else
		sPanelLedFlag.bit.bStatusInv=1;
	}
	
	if((sRecState.bit.bRecSource == 2))		//电池模式
		sPanelLedFlag.bit.bStatusBat=1;
       else
	   	sPanelLedFlag.bit.bStatusBat=0;
	if(sInvRunState.bit.bBpInvSupply == 1)   //  旁路模式
	{
		if(sInvAuxState.bit.bBpOverLoad ) //过载
		{
			if(InterruptCount<9000)
				sPanelLedFlag.bit.bStatusBps = 0;
			else 
				sPanelLedFlag.bit.bStatusBps = 1;
		}
		else
			sPanelLedFlag.bit.bStatusBps = 1;	
	}

	if((sInvRunState.bit.bBpStatus)&&(!sRecAuxState.bit.bNoMains))
	{
		if(InterruptCount<9000)
			sPanelLedFlag.bit.bStatusBps= 0;		//旁路灯闪烁
		else 
			sPanelLedFlag.bit.bStatusBps = 1;
	}

	if((sBatState.bit.bBatEOD) || (sBatState.bit.bBatLowVoltPreAlarm) || (sBatState.bit.bBatOffline))
	{
		if(InterruptCount<9000)
			sPanelLedFlag.bit.bStatusBat = 0;		//电池灯闪烁
		else 
			sPanelLedFlag.bit.bStatusBat = 1;
	}

	if(sInvSystemFault.bit.bInvDCOver||sInvState.bit.bParaOverload)
	{
		if(InterruptCount<9000)
			sPanelLedFlag.bit.bStatusInv = 0;		//逆变灯闪烁
		else 
			sPanelLedFlag.bit.bStatusInv = 1;
	}
	//负载容量显示选择
	if(wKeyFunUpCnt>3000)  // 按键放开3S
	{
		if(sRecState.bit.bRecSource == 1)
		{
		     sLedControlFlag.bit.bShowLoader=0;  //显示负载
		}
		else
		{
		    sLedControlFlag.bit.bShowLoader=1;
		}
	}
	// fail led
	if(sLedControlFlag.bit.bSysFault  !=0)
	{
		sPanelLedFlag.bit.bStatusFault=1; 
		sLedDisplayFail();
	}
	else if(sInvOff.bit.bOverloadDeadline)  //过载报警
	{
		if(InterruptCount<9000)
		       sPanelLedFlag.bit.bStatusFault =  0;
		else
			sPanelLedFlag.bit.bStatusFault=1;
		if(sLedControlFlag.bit.bShowLoader ==0)
		{
		       sLedShowLoaderLevel(wOnOffCnt);
		}
		else
		{
		       sLedShowBatteryCapLevel(wOnOffCnt);
		}   

	}
	else
	{
		sPanelLedFlag.bit.bStatusFault =0;
		if(sLedControlFlag.bit.bShowLoader ==0)
		{
		      sLedShowLoaderLevel(wOnOffCnt);
		}
		else
		{
		    sLedShowBatteryCapLevel(wOnOffCnt);
		}   

	}
}
void sFunKeyCheck(void)
{
 // 功能键显示选择
    if(IfGPIO_LCD_SW3() == SET)
    {
          if(wKeyFunDownCnt <4000) wKeyFunDownCnt++;
	   wKeyFunUpCnt =0;
    }
    else
    {
        if(wKeyFunUpCnt<5000)  
	   	wKeyFunUpCnt++;
        if((wKeyFunDownCnt>500)&&(wKeyFunDownCnt<2000))   //   0.5S <x<2S
            sLedControlFlag.bit.bShowLoader ^=1;
	if((sRecState.bit.bRecSource == 1)&&(sInvRunState.bit.bBpInvSupply == 2))
	{
	        if(wKeyFunDownCnt >=3000)
	        	{
				SCIBatCheckingTime = 10;
				sLogicState.bit.bSCIBatCheckingCtrl = 1;
	        	}
	}
	else
	{
		 if(wKeyFunDownCnt >=2000)
		     sLedControlFlag.bit.bBuzzerEnable ^=1;
	}
        wKeyFunDownCnt =0;
    }
}
void sBuzzerControl(void)
{
    static  uint16_t   wBZOnOffCnt=0;

    if(sBatState.bit.bBatLowVoltPreAlarm!=0 )//电池电压低不能静音
    {
             if(InterruptCount<9000)
			sLedControlFlag.bit.bBuzzerOn= 0;		 
		else 
			sLedControlFlag.bit.bBuzzerOn = 1;
		return;
    }
		
    if((sLedControlFlag.bit.bBuzzerEnable)) 
    {
        wBZOnOffCnt=0;
        sLedControlFlag.bit.bBuzzerOn=0;
        return;
    }
      // 过载处理
    if((sInvState.bit.bInvOverload ==1)||(sInvAuxState.bit.bBpOverLoad==1))
    {
          if(wBZOnOffCnt<1000*5) wBZOnOffCnt++;
	   if(wBZOnOffCnt <250)  
          {
                   sLedControlFlag.bit.bBuzzerOn=0;
          }
          else if (wBZOnOffCnt <500)  
          {
                  sLedControlFlag.bit.bBuzzerOn=1;
          }
          else
          {
                  wBZOnOffCnt=0;
          }
	   return;
    }
    //电池未接
    if((sBatState.bit.bBatOffline==1)||(sBatState.bit.bBatOverVoltage))  // 0.5s off,0.5s on
    {
        if(wBZOnOffCnt<1000) wBZOnOffCnt++;
        if(wBZOnOffCnt <500)  
        {
            sLedControlFlag.bit.bBuzzerOn=0;
        }
        else if (wBZOnOffCnt <1000)  
        {
            sLedControlFlag.bit.bBuzzerOn=1;
        }
        else
        {
            wBZOnOffCnt=0;
        }
        return;
   }

    //  电池模式
    if((sRecState.bit.bRecSource == 2) ||(sRecState.bit.bRecSource == 3))
    {
         if(wBZOnOffCnt<1000*5) wBZOnOffCnt++;
         if((sBatState.bit.bBatEOD ==1)||(sBatState.bit.bBatLowVoltPreAlarm ))  // 0.25s on,0.25s off
         {
              if(wBZOnOffCnt <250)  
              {
                  sLedControlFlag.bit.bBuzzerOn=0;
              }
              else if (wBZOnOffCnt <500)  
              {
                  sLedControlFlag.bit.bBuzzerOn=1;
              }
              else
              {
                  wBZOnOffCnt=0;
              }
         }
         else       // 3s off,1s on
         {
             if(wBZOnOffCnt <1000*3)  
             {
                 sLedControlFlag.bit.bBuzzerOn=0;
             }
             else if (wBZOnOffCnt <1000*4)  
             {
                 sLedControlFlag.bit.bBuzzerOn=1;
             }
             else
             {
                 wBZOnOffCnt=0;
             }
         }
	  return;
    }
     //  市电模式
     if((sRecState.bit.bRecSource == 1)&&(sInvRunState.bit.bBpInvSupply == 2) )
     {
               sLedControlFlag.bit.bBuzzerOn=0;
     }
    // 旁路模式
    if(sInvRunState.bit.bBpInvSupply == 1)
    {
          if(wBZOnOffCnt<1000*32) wBZOnOffCnt++;
	   if(wBZOnOffCnt <1000*29)     // 29soff 1son
          {
                   sLedControlFlag.bit.bBuzzerOn=0;
          }
          else if (wBZOnOffCnt <1000*30)  
          {
                  sLedControlFlag.bit.bBuzzerOn=1;
          }
          else
          {
                  wBZOnOffCnt=0;
          }

	   if(sLedControlFlag.bit.bSysFault )
	   	sLedControlFlag.bit.bBuzzerOn=1;
	   return;
    }
  
   
   // 其他故障报警
   if((sLedControlFlag.bit.bSysFault ))
   {
       sLedControlFlag.bit.bBuzzerOn=1;
   }
}

void sSendLedToCpld(void)
{
     union	UPanelLedFlag   LedTemp;
     LedTemp.all = ~sPanelLedFlag.all;

     LedTemp.bit.bStatusFault =~LedTemp.bit.bStatusFault;   //fault led 高电平点亮  



     if(sLedControlFlag.bit.bShowLoader==0)
     {
         LedTemp.bit.bLoadLevel2  = ~LedTemp.bit.bLoadLevel2;   //50%,100% 控制电平相反
	  LedTemp.bit.bLoadLevel4  = ~LedTemp.bit.bLoadLevel4;
	  
      //   sSpiIODataOutput.bit.bLEDLoadBat =0;
	  if(LedTemp.bit.bLoadLevel1)
	     GPIO_SetBits(GPIOC,GPIO_Pin_10);
	  else
	     GPIO_ResetBits(GPIOC,GPIO_Pin_10);
//	  sSpiIODataOutput.bit.bLEDPer50  = LedTemp.bit.bLoadLevel2;
//	  sSpiIODataOutput.bit.bLEDPer75  = LedTemp.bit.bLoadLevel3;
//	  sSpiIODataOutput.bit.bLEDPer100  = LedTemp.bit.bLoadLevel4;
     }
     else
     {
         LedTemp.bit.bBatCapLevel2 = ~LedTemp.bit.bBatCapLevel2;   //50%,100% 控制电平相反
	  LedTemp.bit.bBatCapLevel4 = ~LedTemp.bit.bBatCapLevel4;	
	  
//	  sSpiIODataOutput.bit.bLEDLoadBat = 1;
	  if(LedTemp.bit.bBatCapLevel1)
	     GPIO_SetBits(GPIOC,GPIO_Pin_10);
	  else
	     GPIO_ResetBits(GPIOC,GPIO_Pin_10);
//	  sSpiIODataOutput.bit.bLEDPer50  = LedTemp.bit.bBatCapLevel2;
//	  sSpiIODataOutput.bit.bLEDPer75  = LedTemp.bit.bBatCapLevel3;
//	  sSpiIODataOutput.bit.bLEDPer100  = LedTemp.bit.bBatCapLevel4;
     }
}


void vLED_Case(void)
{
    if(sLogicState.bit.b1ms)
    {
		//  function key check
		sFunKeyCheck();
		//  buzzer  control
		sBuzzerControl();   

		if(sLedControlFlag.bit.bBuzzerOn )
		{
			ALARM_ON();
		}
		else
		{
			ALARM_OFF();
		}
    }
    
    if(sLogicState.bit.b20ms)
    {
		sLedLedPre();   
		sLedDisplay();
		// write led  to cpld 
		sSendLedToCpld();
    }
}
