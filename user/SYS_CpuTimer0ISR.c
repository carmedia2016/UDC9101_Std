//函数声明
inline void Timer_Clock_Maint(void);
inline void IPRG_Spwm_DEAL(void);
inline void IPRG_DATA1_PREDEAL(void);
inline void IPRG_DATA2_PREDEAL(void);
inline void IPRG_BUS_REG(void);

/*=====================================================*/
//函 数 名:cpu_timer0_isr(void)
//功能描述:定时中断服务程序
//输入变量:空
//输出变量:空
/*=====================================================*/
#pragma CODE_SECTION(cpu_timer0_isr, "ramfuncs");

interrupt void cpu_timer0_isr(void) 
{

//	Uint16 i;
	
	//STARTADC();									//启动第一组采样信号转换

	
	

	
	//WAITE_FOR_ADC();							//等待ADC转换结束
	
//	SELTCTE_SIGNAL2();							//选择第二组采样信号

//	ADCcalibrationDriverUpdate(&adc);		  	//ADC转换结果校正

//	IPRG_DATA1_PREDEAL();						//第一组信号预处理(减去偏移量,定标)

//	IPRG_IO_SPI_OUTPUT();

//	IPRG_CAP_DEAL();

//	IPRG_IO_SPI_INPUT();

//	IPRG_LCD_SPI_TX();

//	IPRG_Spwm_DEAL();


	//for(i=0;i<300;i++)NOP;

	//STARTADC();									//启动第二组信号转换
	
	//WAITE_FOR_ADC();							//等待ADC转换结束
	
//	SELTCTE_SIGNAL1();							//选择第一组信号

//	ADCcalibrationDriverUpdate(&adc);		  	//读取转换结果并进行校正


//	IPRG_DATA2_PREDEAL();						//第二组采样数据预处理(减去偏移量,保存到对应变量)

//	IPRG_PFC_PHASE_DEAL();

//	IPRG_BUS_REG();
	





	//退出中断
	CpuTimer0Regs.TCR.bit.TIF = 1;				//清中断标志
	PieCtrlRegs.PIEACK.all = PIEACK_GROUP1;		//使能同组中断

}









