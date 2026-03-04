
/*=====================================================*/
//函 数 名:Int_Signal_Filte(void)
//功能描述:中断程序用滤波运算，内联函数，中断用放在RAM中，非中断用于FLASH
//输入变量:
//输出变量:
/*=====================================================*/
//#pragma CODE_SECTION(Int_Signal_Filte, "ramfuncs");

int32_t Int_Signal_Filte(int16_t Sample_Value,union UDWords Last_Value,uint16_t Flite_time)
{
	int32_t Temp,	Return_Value;
	
	Temp = Sample_Value-Last_Value.DW.HWord;
	
	Return_Value = Last_Value.all + (Temp << Flite_time);
	
	return Return_Value;
	
}


/*=====================================================*/
//函 数 名:Signal_Filte(void)
//功能描述:主程序用滤波运算，内联函数，中断用放在RAM中，非中断用于FLASH
//输入变量:
//输出变量:
//	           			
//返回值 = 上一次值+ (当前采样值 - 上一次值)*2^Flite_time
//	          				
/*=====================================================*/
int32_t  Signal_Filte(int16_t Sample_Value,union UDWords Last_Value,uint16_t Flite_time)
{
	int32_t Temp,	Return_Value;
	
	Temp = Sample_Value-Last_Value.DW.HWord;
	
	Return_Value = Last_Value.all + (Temp << Flite_time);
	
	return Return_Value;
	
}


/*********************************************************************
函数名:vMains_Vlot_Flag_Set()
描  述:根据相电压的有效值, 判断当前电压状态
输入量:相电压的有效值
输出量:电压状态

	*异常高
	*--------------------------------------           _____________________
	*正常                                            ↓  ↑
	*---------------------           _____________________
	*欠压                           ↓  ↑
	*-------	    ________________________
	*异常低	    ↓  ↑
	*-----------117.5--122.5-----------173.5--178.5---------273.5--278.5----------------
	*	         1    2             3    4           5    6
	*各临界点的标么值均按电压等级220V(对应4096)计算
	*电压状态初始化为异常低
	*	DupState: 当前状态
	*	DupVin  : 电压有效值
**********************************************************************/
uint16_t vMains_Vlot_Flag_Set(uint16_t DupState, uint16_t DupVin)
{
	switch(DupState)
	{
	      case 1:		//异常低
	      case 2:		//欠压
	              if(DupVin > sVoltLineRange.Bound[3])
				DupState = 8;
			else if(DupVin > sVoltLineRange.Bound[1])
				DupState = 4;
			break;
		case 4:		//正常
			if(DupVin > sVoltLineRange.Bound[3])
				DupState = 8;
			else if(DupVin < sVoltLineRange.Bound[0])
				DupState = 1;
			break;

		case 8:		//异常高
			if(DupVin < sVoltLineRange.Bound[0])
				DupState = 1;
			else if(DupVin < sVoltLineRange.Bound[2])
				DupState = 4;
			break;

		default:
			DupState = 1;	
			break;
	}
	return(DupState);
				
}


/****************************************************************************************
函数名:vBPVoltHysteresis_Flag()
描  述:旁路电压的标志化
输入量:VBpRmsShow
输出量:sBPRange
****************************************************************************************/
uint16_t	vBPVoltHysteresis_Flag(uint16_t BPOldVolt,uint16_t BPNewVolt,uint16_t BPOldStatus)
{
	uint16_t	BPNewStatus=0;
	uint16_t	Value=0;
	uint16_t	i,j;

	for(i=0;i<5;i++)
	{
		if(sVoltBPRange.Status[i] == BPOldStatus)
		{
			if(BPNewVolt > BPOldVolt)
			{
				Value = BPNewVolt -sVoltBPRange.Half_gap;
				for(j=i;j<4;j++)
				{
					if(Value < sVoltBPRange.Bound[j])
						break;
				}
				BPNewStatus= sVoltBPRange.Status[j];	
			}

			else
			{
				if(i == 0)	BPNewStatus = BPOldStatus;
				else
				{
					Value = BPNewVolt +sVoltBPRange.Half_gap;
					for(j=i;j>0;j--)
					{
						if(Value> sVoltBPRange.Bound[j-1])
							break;
					}
					BPNewStatus= sVoltBPRange.Status[j];
				}
			}

			break;
		}
	}

	return(BPNewStatus);
}


/*int16 DphaseStepCal(int16 Va,int16 Vb,int16 Vc,int16 VaDiff,int16 VbDiff,int16 VcDiff)
{
	int32_t	uTemp1,uTemp2;
	int16	SinF,CosF,SinB,CosB;

	
}*/


// Transmit a character from the SCI
void scia_xmit(int a)
{
    if(USART_GetITStatus(USART1, USART_IT_TXE) == SET)		
    {
		USART_SendData(USART1, a);
		if(sSciDebugState.bNameOrDataXs == 0)
			SciNameCharCnt++;
		else
			SciDataCharCnt++;
	}
}

void scia_msg(char * Name_msg,char * Data_msg)
{
    if(sSciDebugState.bNameOrDataXs == 0)
    {
    	if(Name_msg[SciNameCharCnt] == '\0')
    	{
    		sSciDebugState.bNameOrDataXs = 1;		//转而传输数据
			SciNameCharCnt = 0;
		}
		else
		{
       		scia_xmit(Name_msg[SciNameCharCnt]);
		}
    }
	else
	{
    	if(Data_msg[SciDataCharCnt] == '\0')
    	{
    		sSciDebugState.bNameOrDataXs = 0;		//转而变量名
			SciDataCharCnt = 0;
			SciDataCnt ++;				//传下一组数据
		}
		else
		{
       		scia_xmit(Data_msg[SciDataCharCnt]);
		}
	}
}



unsigned char HexToAscii(unsigned char data)//4bit
{
	unsigned char temp;
	if(data<0xA)
	{
		temp = 0x30+data;
	}
	else
	{
		temp = 0x37+data;
	}
	return temp;
}


void OneHexToChar(uint16_t Dec, char* addr)
{
	uint16_t i;
	uint16_t temp;
	uint16_t rate;
	uint16_t tempdata;

	tempdata = Dec;
	rate=0x1000;

	for(i=0;i<4;i++)
	{

		temp = tempdata/rate;
		
		addr[i] = HexToAscii(temp);

		tempdata = Dec%rate;

		rate = rate / 0x10;

	}

}


void OneDecToChar(uint16_t Dec, char* addr)
{
	uint16_t i;
	uint16_t temp;
	uint16_t rate;
	uint16_t tempdata;

	tempdata = Dec;
	rate=10000;

	for(i=0;i<5;i++)
	{

		temp = tempdata/rate;
		
		addr[i] = temp+0x30;

		tempdata = Dec%rate;

		rate = rate / 10;

	}

}



