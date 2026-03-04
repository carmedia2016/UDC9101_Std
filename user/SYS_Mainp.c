//----------------------------------------------------------------------------------
//	FILE:			Mainp.C
//
//	Description:	 
//
//	Version: 		1.00
//
//  Target:  		TMS320F280x
//
//	Type: 			Device dependent
//
//----------------------------------------------------------------------------------
//  Copyright KSTAR 2014                              				
//----------------------------------------------------------------------------------
//  Revision History:
//----------------------------------------------------------------------------------
//  Date	  | Description




#include  <stdio.h>
#include  <string.h>
#include  <ctype.h>
#include  <stdlib.h>
#include  <stdarg.h>

#include  <stm32f10x_conf.h>
#include  <stm32f10x.h>
#include "stm32f10x_it.h"
#include "SYS_VarType.h"
#include "SYS_GlobalVar.h"
#include "SYS_DataTab.h"
#include "SYS_Macro.h"
#include "SYS_SCIA.h"
#include "SYS_SCIB.h"
#include "SYS_Spi.h"
//#include "SYS_LCD_12864.h"
#include "SYS_Key.h"
#include "SYS_LCD_SEGMENT.h"
#include "SYS_I2C.h"
#include "SYS_LED.h"
#include "SYS_Modbus.h"
#include "SYS_module.c"
#include "SYS_logic.c"
#include "SYS_PFC_REG.c"
#include "SYS_INV_REG.c"
#include "SYS_SEQ1_ISR.c"
#include "SYS_Initial.c"
#include "SYS_Can.c"
#include "SYS_I2C.c"
//#include "SYS_Modbus.c"
#include "SYS_Snmp.c"
#include "SYS_SCIA.c"
#include "SYS_SCIB.c"
#include "SYS_Fault.c"
//#include "SYS_TestMode.c"
#include "SYS_INT.c"

#include "SYS_LCD_SEGMENT.c"
				    

int main(void)
{
   	vSystem_Initial();
	lcd_init();
	  
   	while(1)
   	{
		vClock_Maint(); 

		if((WorkMode==1) && (PowerOnDelayCnt >= 50))   // wlm 
		{
			//if((IfGPIO_TEST3()==SET))
			//	vDSP_BoardTest();
			
			//vLCD_TestModeCase(); 

		}
		else if(PowerOnDelayCnt >= 100)		//上电2s后才进行通信和计算
		{   
			vLCD_Case();   
	
			vSciACase();

			vSciBCase();
  
			vFlash_Case();

			vSetInputVRange();

			vMonitor_Case(); 
	
			vMonitorData_Cal();
			
			vExtState_Case();

			vBattery_Detect();
					 
			vOverLoad_Case();
			
			vFault_Check();

			vAnalog_Flag();
		 
			if(sLogicState.bit.bInitialReady)
			{
				vRec_Behavior();

				vBus_Protect();						//母线电压保护

				vInv_Behavior();

				vSource_Switch();
				
				vCharger_Manage();

				vBat_DChgCalc();

				vOut_Switch();

				vAgorithm_Aux_Deal();

				//vChg_Volt_Reg();

			}
                  
		}
		else if(PowerOnDelayCnt >= 10) 
		{
			vMonitor_Case(); 
			vMonitorData_Cal();
			vSysFreqChk();	
			vLCD_Case();   
		}
		else
		{
			vUpsModelDetection_Case();
		} 
  	} 
} 






