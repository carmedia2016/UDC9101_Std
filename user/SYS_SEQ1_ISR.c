//º¯ÊýÉùÃ÷
void Timer_Clock_Maint(void);
void IPRG_CAP_DEAL(void);
void IPRG_Spwm_DEAL(void);
void IPRG_DATA1_PREDEAL(void);
void IPRG_DATA2_PREDEAL(void);
void IPRG_BUS_REG(void);
void IPRG_INV_PHASE(void);


void SEQ_INT_ISR(void)
{
	if((ISRFullDrive==0)||(ISRFullDrive==2))
	{		
	      // GPIO_SetBits(GPIOA,GPIO_Pin_11 );
		IPRG_DATA1_PREDEAL();				

		IPRG_PHAS_FREQ();				
		
		if(sCommandSignal.bit.bPFCEnable)
			IPRG_BUS_REG();
		else
			IPRG_REC_SAMPLE_BIAS_CAL();    		//½ÏÆ«
	
		IPRG_MAINS_CALC();

		IPRG_OUT_CALC();

		IPRG_Timer_Count();		

		//GPIO_ResetBits(GPIOA,GPIO_Pin_11 );

	}
	else if((ISRFullDrive==1)||(ISRFullDrive==3))
	{

		IPRG_DATA2_PREDEAL();			

		if(sInvState.bit.bInvStage > 0)
		{
		      IPRG_INV_PHASE();
			  
		      if(ISRFullDrive==1)
		      	{
				IPRG_VOLT_REG();

				IPRG_CURR_REG();
	 
		      	}
			else
			{
				IPRG_Spwm_DEAL();

				IPRG_HARMO_DEAL();
			}
			
		}
		else
		{
			IPRG_INV_OFF_DEAL();

			IPRG_INV_SAMPLE_BIAS_CAL();
		}
	   
	}
	ISRFullDrive ++;
	BuzzOnOffCnt++;
	ISRFullDrive=ISRFullDrive&0x03;

	//IO ¿ÚÄ£Äâ  ·äÃùÆ÷Âö³å
	if(BuzzOnOffCnt == 7 && BuzzOnFlag == 1)	
	{
		GPIO_SetBits(GPIOC,GPIO_Pin_8 );
	}
	else if(BuzzOnFlag == 0 || BuzzOnOffCnt >= 15 )	//  36k/2.4k = 15
	{
		GPIO_ResetBits(GPIOC,GPIO_Pin_8 );
		BuzzOnOffCnt = 0;
	}

//////debug/////////////////////////////////////


}

