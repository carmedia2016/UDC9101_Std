/*********************************************************************
;* 文件名:SCI.c *
;* 作  者:
;* 描  述:SCI通信部分函数
功能：SNMP协议部分
;**********************************************************************/



/*********************************************************************
函数名:SCI_RXINT_ISR()
描  述:SCI接收中断函数		
**********************************************************************/
void SCIA_RXINT_ISR(void)
{
	uint8_t Temp;

	// EINT; WLM
	NoSCIAINTRxCnt = 0;
	
	if(USART_GetITStatus(USART2, USART_IT_RXNE) != RESET)	
	{
        USART_ClearITPendingBit(USART2,USART_IT_RXNE);		      //清除中断标志
		Temp = USART_ReceiveData(USART2);	//读取数据
		if((Temp >=0x20)||(Temp==0x0D))
		{
			if(Temp==0x0D)
			{
			    *PointSCIARxBuff =Temp;
				PointSCIARxBuff++;	
				SCIARxCnt++;
				SCIARxNum = SCIARxCnt;
				SCIARxCnt = 0;
				SCIARxReady = 1;
			}
			else
			{
				SCIARxReady = 0;
				if((SCIARxCnt == 0)||(SCIARxCnt >=120))
					PointSCIARxBuff = SCIARxRing;
				*PointSCIARxBuff =Temp;
				PointSCIARxBuff++;	
				SCIARxCnt++;
			}
		}	
			
	}
}


/*********************************************************************
函数名:SCI_TXINT_ISR()
描  述:SCI发送中断函数	
每发送16个字节中断一次,中断时间约5us
**********************************************************************/
void SCIA_TXINT_ISR(void)
{
	uint8_t Temp;

	NoSCIAINTTxCnt = 0;
	if(SCIATxCnt==0)
	{	
        USART_ITConfig(USART2,USART_IT_TXE,DISABLE);	//禁止SCIATX中断	
		SCIATxOver = 1;
	}
    else if(SCIATxCnt>0)
	{

		Temp = *PointSCIATxBuff;
			
		USART_SendData(USART2, Temp );
		PointSCIATxBuff++;

		SCIATxCnt  --;

	}	
  USART_ClearITPendingBit(USART2,USART_IT_TXE);			     //清除中断标志
//  USART_ITConfig(USART1,USART_IT_TXE,DISABLE);						     //关发送中断
}

void vSciACase(void)
{  
  if(sLogicState.bit.b1min)
	{
		NoSCIAINTTxCnt ++;
		NoSCIAINTRxCnt ++;
		NoSCIAFullRxCnt ++;

		if((NoSCIAINTTxCnt > 10) || (NoSCIAINTRxCnt > 10) || (NoSCIAFullRxCnt > 10)
			|| (USART_GetFlagStatus(USART2,USART_FLAG_FE|USART_FLAG_NE|USART_FLAG_ORE|USART_FLAG_PE)==SET))
		{
			USART2_Configuration();
			
			USART_ITConfig(USART2,USART_IT_TXE,ENABLE);			  //使能SCIARX中断
			NoSCIAINTTxCnt = 0;
			NoSCIAINTRxCnt = 0;
			NoSCIAFullRxCnt = 0;
			SCIATxCount = 0;
			SCIATxOver = 1;
			SCIARxCnt = 0;
		}
	}

	if(SCIATxOver && (USART_GetFlagStatus(USART2,USART_FLAG_TXE)==SET)&& (SCIATxCount==0))
		USART_ITConfig(USART2,USART_IT_RXNE,ENABLE);			 //使能SCIARX中断
	
	if(SCIARxReady)		 // receive
	{
		NoSCIAFullRxCnt = 0;
		
		USART_ITConfig(USART2,USART_IT_RXNE,DISABLE);			 //禁止SCIARX中断
        USART_ITConfig(USART2,USART_IT_TXE,DISABLE);		 //禁止SCIATX中断
		SCIARxReady = 0;
		SCIATxCnt =0;	
		
		sSnmptalkParsing(0,(unsigned char *)&SCIARxRing,SCIARxNum);
		SCIARxNum=0; 
		PointSCIATxBuff = bTxBuffer[0];
	    SCIATxCnt=bTxLength[0];
		
		SCIATxCount++;
	}

	
	if(SCIATxCount)
	{
		SCIATxCount++;

		if(SCIATxCount >= 100)
		{
			SCIATxOver = 0;
			USART_ITConfig(USART2,USART_IT_TXE,ENABLE); //使能SCIATX中断
			SCIATxCount = 0;
		}
	}
}

