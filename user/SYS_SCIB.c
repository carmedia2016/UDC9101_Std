static unsigned short int	SCIBRxReady;
static unsigned short int	SCIBTxOver;
uint16_t   SCIBRxNum;


/*********************************************************************
函数名:SCI_RXINT_ISR()
描  述:SCI接收中断函数		
**********************************************************************/
void SCIB_RXINT_ISR(void)
{
	uint8_t Temp;

	//EINT;
	NoSCIBINTRxCnt = 0;
	
	if(USART_GetITStatus(USART3, USART_IT_RXNE) == SET)
	{
		Temp = USART_ReceiveData(USART3);	//读取数据
		if((Temp >=0x20)||(Temp==0x0D))
		{
			if(Temp==0x0D)
			{
			    *PointSCIBRxBuff =Temp;
				PointSCIBRxBuff++;	
				SCIBRxCnt++;
				SCIBRxNum = SCIBRxCnt;
				SCIBRxCnt = 0;
				SCIBRxReady = 1;
			}
			else
			{
				SCIBRxReady = 0;
				if((SCIBRxCnt == 0)||(SCIBRxCnt >= 120))
					PointSCIBRxBuff = SCIBRxRing;
				*PointSCIBRxBuff =Temp;
				PointSCIBRxBuff++;	
				SCIBRxCnt++;
			}
		}	
	}
	
}


/*********************************************************************
函数名:SCI_TXINT_ISR()
描  述:SCI发送中断函数	
每发送16个字节中断一次,中断时间约5us
**********************************************************************/
void SCIB_TXINT_ISR(void)
{
	uint8_t Temp;

	//EINT;
	NoSCIBINTTxCnt = 0;
	if(SCIBTxCnt==0)
	{	
        USART_ITConfig(USART3,USART_IT_TXE,DISABLE);	//禁止SCIATX中断	
		SCIBTxOver = 1;
	}
	else if(SCIBTxCnt>0)
	{
		Temp = *PointSCIBTxBuff;			
		USART_SendData(USART3, Temp);
		PointSCIBTxBuff++;
		SCIBTxCnt --;

	}		
  USART_ClearITPendingBit(USART3,USART_IT_TXE);			     //清除中断标志
}

void vSciBCase(void)	//SNMP
{ 
	if(sLogicState.bit.b1min)
	{
		NoSCIBINTTxCnt ++;
		NoSCIBINTRxCnt ++;
		NoSCIBFullRxCnt ++;

		if((NoSCIBINTTxCnt > 10) || (NoSCIBINTRxCnt > 10) || (NoSCIBFullRxCnt > 10)
			|| (USART_GetFlagStatus(USART3,USART_FLAG_FE|USART_FLAG_NE|USART_FLAG_ORE|USART_FLAG_PE)==SET))
		{
			USART3_Configuration();
			
			USART_ITConfig(USART3,USART_IT_TXE,ENABLE);				 //使能SCIARX中断
			NoSCIBINTTxCnt = 0;
			NoSCIBINTRxCnt = 0;
			NoSCIBFullRxCnt = 0;
			SCIBTxCount = 0;
			SCIBTxOver = 1;
			SCIBRxCnt = 0;
		}
	}

	if(SCIBTxOver && (USART_GetFlagStatus(USART3,USART_FLAG_TXE)==SET) && (SCIBTxCount==0))
		USART_ITConfig(USART3,USART_IT_RXNE,ENABLE);		 //使能SCIbRX中断
	
	if(SCIBRxReady)		 // receive
	{
		NoSCIBFullRxCnt = 0;
		
		USART_ITConfig(USART3,USART_IT_RXNE,DISABLE);			 
        USART_ITConfig(USART3,USART_IT_TXE,DISABLE);
		SCIBRxReady = 0;
		SCIBTxCnt =0;	
		
		sSnmptalkParsing(1,(unsigned char *)&SCIBRxRing,SCIBRxNum);
		SCIBRxNum=0; 
		PointSCIBTxBuff = bTxBuffer[1];
	    SCIBTxCnt=bTxLength[1];
		
		SCIBTxCount++;
	}

	
	
	if(SCIBTxCount)
	{
		SCIBTxCount++;

		if(SCIBTxCount >= 100)
		{
			SCIBTxOver = 0;
			USART_ITConfig(USART3,USART_IT_TXE,ENABLE);	 //使能SCIATX中断
			SCIBTxCount = 0;
		}
	}
}

