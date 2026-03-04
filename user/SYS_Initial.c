void vChip_Initial(void);
void vVariable_Initial(void);
void vRam_Check(void);


/****************************************************************************
* 名    称：void RCC_Configuration(void)
* 功    能：系统时钟配置为72MHZ
* 入口参数：无
* 出口参数：无
* 说    明：
* 调用方法：无 
****************************************************************************/ 
void RCC_Configuration(void)
{   
	//SystemInit();
	ErrorStatus HSEStartUpStatus;//定义外部高速晶体启动状态枚举变量
  /* SYSCLK, HCLK, PCLK2 and PCLK1 configuration -----------------------------*/   
  /* RCC system reset(for debug purpose) */
  RCC_DeInit();	// Resets the RCC clock configuration to the default reset state. 

  /* Enable HSE */
  RCC_HSEConfig(RCC_HSE_ON);	//Configures the External High Speed oscillator (HSE).

  /* Wait till HSE is ready */
  HSEStartUpStatus = RCC_WaitForHSEStartUp();

  if (HSEStartUpStatus == SUCCESS)
  {
    /* Enable Prefetch Buffer */
    FLASH_PrefetchBufferCmd(FLASH_PrefetchBuffer_Enable);

    /* Flash 2 wait state */
    FLASH_SetLatency(FLASH_Latency_2);
 
    /* HCLK = SYSCLK */
    RCC_HCLKConfig(RCC_SYSCLK_Div1);  // Configures the AHB clock (HCLK). 
  
    /* PCLK2 = HCLK */
    RCC_PCLK2Config(RCC_HCLK_Div1);  // Configures the High Speed APB clock (PCLK2). 

    /* PCLK1 = HCLK/2 */
    RCC_PCLK1Config(RCC_HCLK_Div2); // Configures the Low Speed APB clock (PCLK1).

    /* PLLCLK = 8MHz * 9 = 72 MHz */
    RCC_PLLConfig(RCC_PLLSource_HSE_Div1, RCC_PLLMul_9); // Configures the PLL clock source and multiplication factor.

    /* Enable PLL */ 
    RCC_PLLCmd(ENABLE);

    /* Wait till PLL is ready */
    while (RCC_GetFlagStatus(RCC_FLAG_PLLRDY) == RESET)
    {
    }

    /* Select PLL as system clock source */
    RCC_SYSCLKConfig(RCC_SYSCLKSource_PLLCLK); // Configures the system clock (SYSCLK).

    /* Wait till PLL is used as system clock source */
    while(RCC_GetSYSCLKSource() != 0x08); // 0x08: PLL used as system clock 
    
  }

}

//-------------------------------------------------------------------------------------------------------
//  GPIO_Mode_AIN 模拟输入, GPIO_Mode_IN_FLOATING 浮空输入,  GPIO_Mode_IPD 输入下拉,
//  GPIO_Mode_IPU 输入上拉, GPIO_Mode_Out_OD      开漏输出,  GPIO_Mode_Out_PP 推挽输出,
//  GPIO_Mode_AF_OD开漏复用输出 , GPIO_Mode_AF_PP 推挽复用输出
//------------------------------------------------------------------------------------------------------- 
//-------------------------------------------------------------------------------------------------------
//  GPIO_Speed_10MHz = 1,  GPIO_Speed_2MHz,  GPIO_Speed_50MHz
//-------------------------------------------------------------------------------------------------------
void GPIO_Configuration(void)							                
{
	GPIO_InitTypeDef	GPIO_InitStructure;    

	// Enable GPIO clock
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_GPIOB|RCC_APB2Periph_GPIOC
							|RCC_APB2Periph_GPIOD|RCC_APB2Periph_GPIOE, ENABLE);		
	
	//GPIO  output  configuration	      
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;		
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;	
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8|GPIO_Pin_9|GPIO_Pin_10|GPIO_Pin_11|GPIO_Pin_12;	
	GPIO_Init(GPIOA, &GPIO_InitStructure);		

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5|GPIO_Pin_6|GPIO_Pin_12|GPIO_Pin_13|GPIO_Pin_15;	
 	GPIO_Init(GPIOB, &GPIO_InitStructure);	

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9|GPIO_Pin_10;	
	GPIO_Init(GPIOC, &GPIO_InitStructure);	
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_8|GPIO_Pin_9;	
	GPIO_Init(GPIOD, &GPIO_InitStructure);	
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4|GPIO_Pin_5|GPIO_Pin_6;	
	GPIO_Init(GPIOE, &GPIO_InitStructure);
	
    	//GPIO input configuration
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;		
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;		
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_7|GPIO_Pin_8|GPIO_Pin_9|GPIO_Pin_14;	
	GPIO_Init(GPIOB, &GPIO_InitStructure);	

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11|GPIO_Pin_12|GPIO_Pin_13;	
	GPIO_Init(GPIOC, &GPIO_InitStructure);	
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_7|GPIO_Pin_10|GPIO_Pin_11;	
	GPIO_Init(GPIOD, &GPIO_InitStructure);	
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_7|GPIO_Pin_12|GPIO_Pin_13;	
	GPIO_Init(GPIOE, &GPIO_InitStructure);	

	//  IO口翻转模拟蜂鸣器PWM
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;		
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;	
	GPIO_Init(GPIOC, &GPIO_InitStructure);	
	
}
void Exit_Configuration(void)
{
       GPIO_InitTypeDef GPIO_InitStructure;
       EXTI_InitTypeDef EXTI_InitStructure;
       //外部中断使用的 RCC 时钟
       RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_AFIO, ENABLE);//使能 GPIO时钟
       //外部中断使用的 GPIO 配置
       GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;// TIM3 BKIN
       GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
       GPIO_Init(GPIOA, &GPIO_InitStructure);
       /* Connect EXTI Line12 to PC.12 */
       GPIO_EXTILineConfig(GPIO_PortSourceGPIOA, GPIO_PinSource6);
       /* Configure EXTI Line12 to generate an interrupt on falling edge */
       //配置外部中断
       EXTI_InitStructure.EXTI_Line = EXTI_Line6;
       EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
       EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
       EXTI_InitStructure.EXTI_LineCmd = ENABLE;
       EXTI_Init(&EXTI_InitStructure);
       /* Generate software interrupt: simulate a falling edge applied on EXTI line 12 */
       //这里是软件模拟产生中断
       EXTI_GenerateSWInterrupt(EXTI_Line6);
       if(EXTI_GetITStatus(EXTI_Line6) != RESET)
       {
            /* Clear the EXTI line 12 pending bit */
            EXTI_ClearITPendingBit(EXTI_Line6);
       }
       
}
/****************************************************************************
* 名    称：void NVIC_Configuration(void)
* 功    能：中断源配置
* 入口参数：无
* 出口参数：无
* 说    明：
* 调用方法：无 
****************************************************************************/
void NVIC_Configuration(void)
{
	/*  结构声明*/
	NVIC_InitTypeDef NVIC_InitStructure;

	/* 优先级组 说明了抢占优先级所用的位数，和子优先级所用的位数   在这里是1， 7 */    
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);	  

	NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;			     	//设置串口1中断
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;	     		//抢占优先级 0
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;				//子优先级为0
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;				//使能
	NVIC_Init(&NVIC_InitStructure);


	//NVIC_PriorityGroupConfig(NVIC_PriorityGroup_0);	  

	NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;			     	//设置串口3中断
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;	     		//抢占优先级 0
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;				//子优先级为0
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;				//使能
	NVIC_Init(&NVIC_InitStructure);

	//NVIC_PriorityGroupConfig(NVIC_PriorityGroup_0);           //中断优先级分组为1
	NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;  //嵌套中断通道为TIM8
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1; //抢占优先级为1
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;    //响应优先级为0
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;     //使能中断
	NVIC_Init(&NVIC_InitStructure);  

	/* Configure and enable ADC interrupt */
	NVIC_InitStructure.NVIC_IRQChannel = ADC1_2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);

	
	NVIC_InitStructure.NVIC_IRQChannel = TIM4_IRQn;  //嵌套中断通道为TIM1
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0; //抢占优先级为1
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;    //响应优先级为0
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;     //使能中断
	NVIC_Init(&NVIC_InitStructure);  

	//外部中断使用的 NVIC 配置
       /* Enable the EXTI15_10 Interrupt */
       NVIC_InitStructure.NVIC_IRQChannel = EXTI9_5_IRQn;
       NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
       NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
       NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
       NVIC_Init(&NVIC_InitStructure);

}

/****************************************************************************
* 名    称：void USART2_Configuration(void)
* 功    能：
* 入口参数：无
* 出口参数：无
* 说    明：
* 调用方法：
****************************************************************************/  
void USART2_Configuration(void)
{				 
	GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;

	// step1:   串口时钟使能，GPIO时钟使能 ，重映射
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD | RCC_APB2Periph_AFIO, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);
	GPIO_PinRemapConfig(GPIO_Remap_USART2 , ENABLE);

	// step2:  串口复位
	USART_DeInit(USART2); 

	// step3:  GPIO端口模式设置
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;	// USART2_TX
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOD, &GPIO_InitStructure);
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;	// USART2_RX
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIOD, &GPIO_InitStructure);
	
	//step4: 串口参数初始化
	USART_InitStructure.USART_BaudRate = 2400*2;									
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;		//数据位8位
	USART_InitStructure.USART_StopBits = USART_StopBits_1;			//停止位1位
	USART_InitStructure.USART_Parity = USART_Parity_No;				//无校验位
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None; //无硬件流控
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;	//收发模式
	USART_Init(USART2, &USART_InitStructure);

	// 如下语句解决第1个字节无法正确发送出去的问题 */
	USART_ClearFlag(USART2, USART_FLAG_TC);     // 清标志
	
	// Receive Data register not empty interrupt 
	USART_ITConfig(USART2, USART_IT_RXNE, ENABLE); 

	// 使能串口
	USART_Cmd(USART2, ENABLE);

	

}


/****************************************************************************
* 名    称：void USART3_Configuration(void)
* 功    能：
* 入口参数：无
* 出口参数：无
* 说    明：
* 调用方法：
****************************************************************************/  
void USART3_Configuration(void)
{				 
	GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;

	/* 第1步：打开GPIO和USART部件的时钟 */
	RCC_APB2PeriphClockCmd( RCC_APB2Periph_GPIOB |RCC_APB2Periph_AFIO ,ENABLE); 
	RCC_APB1PeriphClockCmd( RCC_APB1Periph_USART3, ENABLE);  

	/* 第2步：将USART Tx的GPIO配置为推挽复用模式 */
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	/* 第3步：将USART Rx的GPIO配置为浮空输入模式
	由于CPU复位后，GPIO缺省都是浮空输入模式，因此下面这个步骤不是必须的*/
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	/* 第4步：配置USART1参数*/
	USART_InitStructure.USART_BaudRate = 2400*2;							//速率2400bps,时钟36M所以要*2
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;			//数据位8位
	USART_InitStructure.USART_StopBits = USART_StopBits_1;					//停止位1位
	USART_InitStructure.USART_Parity = USART_Parity_No;						//无校验位
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//无硬件流控
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;		//收发模式
	USART_Init(USART3, &USART_InitStructure);

	/* 若接收数据寄存器满，则产生中断 */
	USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);

	/* 第5步：使能 USART1， 配置完毕 */
	USART_Cmd(USART3, ENABLE);

	/* 如下语句解决第1个字节无法正确发送出去的问题 */
	USART_ClearFlag(USART3, USART_FLAG_TC);     // 清标志
}
void PWM_Configuration(void)
{
	// TIM1:  INV           FAN
	// TIM8:  PFC 
	// TIM4:  DC-DC    CHG
	
	GPIO_InitTypeDef	GPIO_InitStructure;
	TIM_TimeBaseInitTypeDef TIM_BaseInitStructure;
    	TIM_OCInitTypeDef TIM_OCInitStructure;
	TIM_BDTRInitTypeDef TIM_BDTRInitStructure;
	
	//---------------------------------------------------------
	// INV pwm 
	//---------------------------------------------------------
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1|RCC_APB2Periph_AFIO, ENABLE);
	GPIO_PinRemapConfig(GPIO_FullRemap_TIM1 , ENABLE);
	GPIO_InitStructure.GPIO_Pin =GPIO_Pin_14|GPIO_Pin_9|GPIO_Pin_8; // FAN  |half bridge INV
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOE, &GPIO_InitStructure);
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_15;			// TIM1_BKIN    \OC_INVL
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;		
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;	
	GPIO_Init(GPIOE, &GPIO_InitStructure);	

	TIM_BaseInitStructure.TIM_Period = PR_25K;    		// ARR
	TIM_BaseInitStructure.TIM_Prescaler = 1-1;    		// PSC    
	TIM_BaseInitStructure.TIM_ClockDivision = 0;
	TIM_BaseInitStructure.TIM_CounterMode = TIM_CounterMode_CenterAligned2;
	TIM_BaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM1, &TIM_BaseInitStructure);
	TIM_ARRPreloadConfig(TIM1, ENABLE);	
	
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM2;		
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_OutputNState = TIM_OutputNState_Enable;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
	TIM_OCInitStructure.TIM_OCNPolarity = TIM_OCNPolarity_High;
	TIM_OCInitStructure.TIM_OCIdleState = TIM_OCIdleState_Reset;
       TIM_OCInitStructure.TIM_OCNIdleState = TIM_OCNIdleState_Reset;
	TIM_OCInitStructure.TIM_Pulse =PR_25K-100;
	TIM_OC1Init(TIM1, &TIM_OCInitStructure);
	TIM_OC1PreloadConfig(TIM1, TIM_OCPreload_Enable);
	TIM_OC4Init(TIM1, &TIM_OCInitStructure);	// FAN
	TIM_OC4PreloadConfig(TIM1, TIM_OCPreload_Enable);
	
	//死区设置
	TIM_BDTRInitStructure.TIM_OSSRState = TIM_OSSRState_Enable;
	TIM_BDTRInitStructure.TIM_OSSIState = TIM_OSSIState_Enable;
	TIM_BDTRInitStructure.TIM_LOCKLevel = TIM_LOCKLevel_1;
	TIM_BDTRInitStructure.TIM_DeadTime = 0x3a;//0x73;  // 1.6us; 
	TIM_BDTRInitStructure.TIM_Break = TIM_Break_Enable;
	TIM_BDTRInitStructure.TIM_BreakPolarity = TIM_BreakPolarity_Low;
	TIM_BDTRInitStructure.TIM_AutomaticOutput = TIM_AutomaticOutput_Enable;
	TIM_BDTRConfig(TIM1, &TIM_BDTRInitStructure);
	
 	//中断源
       TIM_ClearFlag(TIM1, TIM_FLAG_Update);			 
       TIM_ITConfig(TIM1, TIM_IT_Update, DISABLE); 
	TIM_Cmd(TIM1, ENABLE);	
	TIM_CtrlPWMOutputs(TIM1, ENABLE);	// MOE = 1
	TIM_CCxCmd(TIM1, TIM_Channel_1, TIM_CCx_Disable);
       TIM_CCxNCmd(TIM1, TIM_Channel_1, TIM_CCxN_Disable);
	//TIM_CCxCmd(TIM1, TIM_Channel_4, TIM_CCx_Disable);
	
	//------------------------------------------------------
	//市电PFC pwm
	//------------------------------------------------------
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC|RCC_APB2Periph_AFIO, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
  	GPIO_PinRemapConfig(GPIO_FullRemap_TIM3 , ENABLE);
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;	// TIM8_CH1   PWM_PFCP
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC, &GPIO_InitStructure);
		
	TIM_BaseInitStructure.TIM_Period = PR_36K;	   
	TIM_BaseInitStructure.TIM_Prescaler = 1-1;  //72MHZ
	TIM_BaseInitStructure.TIM_ClockDivision = 0;
	TIM_BaseInitStructure.TIM_CounterMode = TIM_CounterMode_CenterAligned2;
	TIM_BaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM3, &TIM_BaseInitStructure);
	TIM_ARRPreloadConfig(TIM3, ENABLE);
	
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable; 
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;	// active high
	TIM_OCInitStructure.TIM_Pulse = 100;
	TIM_OC1Init(TIM3, &TIM_OCInitStructure);  // PC6
	TIM_OC1PreloadConfig(TIM3, TIM_OCPreload_Enable);
	
	
 	//中断源
       TIM_ClearFlag(TIM3, TIM_FLAG_Update);			 
       TIM_ITConfig(TIM3, TIM_IT_Update, ENABLE);
	TIM_Cmd(TIM3, ENABLE);
	TIM_CtrlPWMOutputs(TIM3, ENABLE);
	TIM_CCxCmd(TIM3, TIM_Channel_1, TIM_CCx_Disable);


	//------------------------------------------------------
	//DC-DC pwm  TIM4
	//------------------------------------------------------
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOD|RCC_APB2Periph_AFIO, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);
	GPIO_PinRemapConfig(GPIO_Remap_TIM4 , ENABLE);
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12| GPIO_Pin_13| GPIO_Pin_14| GPIO_Pin_15;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOD, &GPIO_InitStructure);
	
	TIM_BaseInitStructure.TIM_Period = PR_DCDC;	   
	TIM_BaseInitStructure.TIM_Prescaler = 1-1;      //72MHZ
	TIM_BaseInitStructure.TIM_ClockDivision = 0;
	TIM_BaseInitStructure.TIM_CounterMode = TIM_CounterMode_CenterAligned2;
	TIM_BaseInitStructure.TIM_RepetitionCounter = 0;
	TIM_TimeBaseInit(TIM4, &TIM_BaseInitStructure);
	TIM_ARRPreloadConfig(TIM4, ENABLE);

	// PWM_DCDC1   push-pull
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
	TIM_OCInitStructure.TIM_Pulse = 10;
	TIM_OC1Init(TIM4, &TIM_OCInitStructure);      
	TIM_OC1PreloadConfig(TIM4, TIM_OCPreload_Enable);
	//PWM_DCDC2  push-pull
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM2;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
	TIM_OCInitStructure.TIM_Pulse = PR_DCDC-10;
	TIM_OC2Init(TIM4, &TIM_OCInitStructure);
	TIM_OC2PreloadConfig(TIM4, TIM_OCPreload_Enable);

	// CHG    PD15
	TIM_OC4Init(TIM4, &TIM_OCInitStructure);
	TIM_OC4PreloadConfig(TIM4, TIM_OCPreload_Enable);
	
       TIM_ClearFlag(TIM4, TIM_FLAG_Update);			 
       TIM_ITConfig(TIM4, TIM_IT_Update, DISABLE);
	TIM_Cmd(TIM4, ENABLE);
	TIM_CtrlPWMOutputs(TIM4, ENABLE);
	TIM_CCxCmd(TIM4, TIM_Channel_1, TIM_CCx_Disable);
	TIM_CCxCmd(TIM4, TIM_Channel_2, TIM_CCx_Disable);
	TIM_CCxCmd(TIM4, TIM_Channel_4, TIM_CCx_Disable);
	
}


/****************************************************************************
* 名    称：void Adc_Configuration(void)
* 功    能：SPI1初始化
* 入口参数：无
* 出口参数：无
****************************************************************************/ 
void  Adc_Configuration(void)
{ 	
	ADC_InitTypeDef ADC_InitStructure; 
	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA |RCC_APB2Periph_GPIOB |RCC_APB2Periph_GPIOC 
	                       |RCC_APB2Periph_ADC1|RCC_APB2Periph_ADC2, ENABLE );	  //使能ADC1、2通道时钟
 
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);   //72M/6=12,ADC最大时间不能超过14M
	//PA0/1/2/3 作为模拟通道输入引脚                         
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;		//模拟输入引脚
	GPIO_Init(GPIOA, &GPIO_InitStructure);	

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0|GPIO_Pin_1;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;		//模拟输入引脚
	GPIO_Init(GPIOB, &GPIO_InitStructure);	

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_5;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;		//模拟输入引脚
	GPIO_Init(GPIOC, &GPIO_InitStructure);	

	ADC_DeInit(ADC1);  //将外设 ADC1 的全部寄存器重设为缺省值
	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;	//ADC工作模式:ADC1和ADC2工作在独立模式
	ADC_InitStructure.ADC_ScanConvMode = ENABLE;	//模数转换工作在多道模式
	ADC_InitStructure.ADC_ContinuousConvMode = ENABLE;	//模数转换工作在单次转换模式
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;;	//转换由软件而不是外部触发启动
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;	//ADC数据右对齐
	ADC_InitStructure.ADC_NbrOfChannel = 12;	//顺序进行规则转换的ADC通道的数目
	ADC_Init(ADC1, &ADC_InitStructure);	//根据ADC_InitStruct中指定的参数初始化外设ADCx的寄存器   

	/* ADC1 regular channel12 configuration */ 
	//设置指定ADC的规则组通道，设置它们的转化顺序和采样时间
	//ADC1,ADC通道x,规则采样顺序值为y,采样时间为7.5周期
	ADC_RegularChannelConfig(ADC1, ADC_Channel_0, 1, ADC_SampleTime_7Cycles5 );	 // AD_V_CHG
	ADC_RegularChannelConfig(ADC1, ADC_Channel_1, 2, ADC_SampleTime_7Cycles5 );  	// AD_I_BAT	 	              
	ADC_RegularChannelConfig(ADC1, ADC_Channel_2, 3, ADC_SampleTime_7Cycles5 );  // AD_V_INV_DC       
	ADC_RegularChannelConfig(ADC1, ADC_Channel_11,4, ADC_SampleTime_7Cycles5 ); // AD_I_INV
	ADC_RegularChannelConfig(ADC1, ADC_Channel_12,5, ADC_SampleTime_7Cycles5 ); // AD_V_MAIN 
	ADC_RegularChannelConfig(ADC1, ADC_Channel_13,6, ADC_SampleTime_7Cycles5 ); // AD_V_INV 
	ADC_RegularChannelConfig(ADC1, ADC_Channel_3, 7, ADC_SampleTime_7Cycles5 );	 //AD_T_ENV
	ADC_RegularChannelConfig(ADC1, ADC_Channel_7, 8, ADC_SampleTime_7Cycles5 );	 //AD_v_bat 
	ADC_RegularChannelConfig(ADC1, ADC_Channel_8, 9, ADC_SampleTime_7Cycles5 );	 //散热器温度
	ADC_RegularChannelConfig(ADC1, ADC_Channel_9, 10, ADC_SampleTime_7Cycles5 );	 //保留
	ADC_RegularChannelConfig(ADC1, ADC_Channel_14,11, ADC_SampleTime_7Cycles5 ); // ADV_BUS+	 
	ADC_RegularChannelConfig(ADC1, ADC_Channel_15,12, ADC_SampleTime_7Cycles5 ); // ADV_BUS- 

	ADC_DMACmd(ADC1, ENABLE);//使能ADC1模块DMA
		
	ADC_Cmd(ADC1, ENABLE);	//使能指定的ADC1	
	ADC_ResetCalibration(ADC1);	//重置指定的ADC1的校准寄存器	 
	while(ADC_GetResetCalibrationStatus(ADC1));	//获取ADC1重置校准寄存器的状态,设置状态则等待	
	ADC_StartCalibration(ADC1);		//开始指定ADC1的校准状态
	while(ADC_GetCalibrationStatus(ADC1));		//获取指定ADC1的校准程序,设置状态则等待
	
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);		//使能指定的ADC1的软件转换启动功能

   	ADC_DeInit(ADC2);  //将外设 ADC1 的全部寄存器重设为缺省值
	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;	//ADC工作模式:ADC2工作在独立模式
	ADC_InitStructure.ADC_ScanConvMode = DISABLE;//ENABLE;	//模数转换工作在多道模式
	ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;	//模数转换工作在单次转换模式
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;	//转换由软件而不是外部触发启动
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;	//ADC数据右对齐
	ADC_InitStructure.ADC_NbrOfChannel = 1;	//顺序进行规则转换的ADC通道的数目
	ADC_Init(ADC2, &ADC_InitStructure);	//根据ADC_InitStruct中指定的参数初始化外设ADCx的寄存器   

	ADC_RegularChannelConfig(ADC2, ADC_Channel_10,1, ADC_SampleTime_7Cycles5 ); // ADI_PFC
	ADC_ITConfig(ADC2, ADC_IT_EOC, ENABLE);
	ADC_Cmd(ADC2, ENABLE);	//使能指定的ADC1	
	ADC_ResetCalibration(ADC2);	//重置指定的ADC1的校准寄存器	 
	while(ADC_GetResetCalibrationStatus(ADC2));	//获取ADC1重置校准寄存器的状态,设置状态则等待	
	ADC_StartCalibration(ADC2);		//开始指定ADC1的校准状态
	while(ADC_GetCalibrationStatus(ADC2));		//获取指定ADC1的校准程序,设置状态则等待
	
//	ADC_SoftwareStartConvCmd(ADC2, ENABLE);		//使能指定的ADC1的软件转换启动功能
}	
/****************************************************************************
* 名    称：void DAC_Configuration(void)
* 功    能：SPI1初始化
* 入口参数：无
* 出口参数：无
****************************************************************************/
void DAC_Configuration(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    DAC_InitTypeDef            DAC_InitStructure;
    /* Once the DAC channel is enabled, the corresponding GPIO pin is automatically 
     connected to the DAC converter. In order to avoid parasitic consumption, 
     the GPIO pin should be configured in analog */
    GPIO_InitStructure.GPIO_Pin =  GPIO_Pin_4|GPIO_Pin_5;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
     /* DAC Periph clock enable */
     RCC_APB2PeriphClockCmd( RCC_APB2Periph_GPIOA | RCC_APB2Periph_AFIO, ENABLE );
     RCC_APB1PeriphClockCmd( RCC_APB1Periph_DAC, ENABLE );

    DAC_StructInit(&DAC_InitStructure);
    DAC_InitStructure.DAC_Trigger = DAC_Trigger_None;
    DAC_InitStructure.DAC_WaveGeneration = DAC_WaveGeneration_None;
    DAC_InitStructure.DAC_LFSRUnmask_TriangleAmplitude = DAC_LFSRUnmask_Bits11_0;
    DAC_InitStructure.DAC_OutputBuffer = DAC_OutputBuffer_Disable;
	
    DAC_Init( DAC_Channel_1, &DAC_InitStructure );
    DAC_Cmd(DAC_Channel_1, ENABLE);
    DAC_SoftwareTriggerCmd(DAC_Channel_1, ENABLE);
	
    DAC_Init( DAC_Channel_2, &DAC_InitStructure );
    DAC_Cmd(DAC_Channel_2, ENABLE);
    DAC_SoftwareTriggerCmd(DAC_Channel_2, ENABLE);
}
/****************************************************************************
* 名    称：void DMA_Configuration(void)
* 功    能：SPI1初始化
* 入口参数：无
* 出口参数：无
****************************************************************************/
void DMA_Configuration(void)
{
#define ADC1_DR_Address    ((u32)0x4001244C)

    /* 定义 DMA 初始化结构体 DMA_InitStructure */
    DMA_InitTypeDef DMA_InitStructure;
		
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);	//使能DMA传输
    /* 将 DMA 6通道的寄存器重设为默认值  */
    DMA_DeInit(DMA1_Channel1);
    DMA_InitStructure.DMA_PeripheralBaseAddr =ADC1_DR_Address;//(u32)&ADC1->DR;
    DMA_InitStructure.DMA_MemoryBaseAddr =(u32)&Adc1Mirror.ADCRESULT0;
    DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC;
    DMA_InitStructure.DMA_BufferSize = 12;
    DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
    DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_HalfWord;
    DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;
    DMA_InitStructure.DMA_Priority = DMA_Priority_High;
    DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;
    DMA_Init(DMA1_Channel1, &DMA_InitStructure);

	//DMA_ITConfig(DMA1_Channel1,DMA_IT_TC,ENABLE);
    DMA_Cmd(DMA1_Channel1,ENABLE);


}


/****************************************************************************
* 名    称：void vHardware_Intial(void)
* 功    能：硬件相关初始化函数
* 入口参数：无
* 出口参数：无
* 说    明：
* 调用方法：无 
****************************************************************************/ 
void vHardware_Intial(void)
{
	RCC_Configuration();          //RCC时钟初始化	

	GPIO_Configuration();         //GPIO初始化

	Exit_Configuration();
		
	NVIC_Configuration();		      //中断初始化函数

	USART2_Configuration();		 

	USART3_Configuration();		    //串口2初始化函数

       PWM_Configuration();		      //PWM初始化函数

       DMA_Configuration();          //使用DMA做AD采样

	Adc_Configuration();		     

    //   DAC_Configuration();
}
void vSystem_Initial(void)
{
	vRam_Check();
	
	vHardware_Intial();
	
	vVariable_Initial();
	//EnableDog();
}


void vRam_Check(void)
{
	uint8_t *point;
	uint32_t	err,StackAddr;
	err=0;

 // __ASM volatile ("   MRS     StackAddr, MSP  ");
   	StackAddr=__get_MSP();
	for (point = (uint8_t *)0x20000000;point < (uint8_t *)&StackAddr;point++)
	{
		*point = 0x55;
		if (*point != 0x55)	err++;			
		*point = 0xAA;
		if (*point != 0xAA)	err++;
		*point = 0x0;	
	}

	if(err > 0)
		sLogicState.bit.bRamCheckError = 1;
 
}


void vVariable_Initial(void)
{
//	sSpiIODataOutput.all = 0x00020000;
	sInvRunState.bit.bBpStatus = 2;

//-------  test--------------------


	BatPWMCmpValueUpLimt = 0;
	BatPWMCmpValueDnLimt = 0;
	DCDCPWMSTATE = 0;  
	EnablePushPullPwmCnt = 2;
	InvSetBusVoltTemp = 3700;

	TempUpCmpValue = 50;//
	TempDnCmpValue = 45;//

	uMaxRange = PR_25K /5;

	InvAutoOn = 0;

	HarmonicLimt = 512;


	IBatLimt = 200;//  20A

	BusVoltLowPoint = 3400;  // 
	
//-------------------------------

//==================================================
//校正和定标系数初始化
//32768->1
//==================================================
	ILBias = 0;
//	IInvBias = 0;
	IOutBias = 0;
	ICirBias = 0;
	VInvDCBias = 2048;

	sBatState.all = 0;

	SoftVersion1 = 0x0B01;    //内部基线版本
	SoftVersion2 = 0x0D00;   // 开发版本
	SoftVersion3 =1; 

	VinARevise = 4096;			//主路A相电压校正系数 Q12
	VInvRevise = 0x1000;			//逆变电压校正系数 Q12
	VOutRevise = 0x1000;			//输出电压校正系数 Q12
	VBusPRevise = 4096;			//正母线电压校正系数 Q12
	VBusNRevise = 4096;			//负母线电压校正系数 Q12
	VBatPRevise = 0x1000;			//正组电池电压校正系数 Q12
	VBatNRevise = 0x1000;			//负组电池电压校正系数 Q12
	VChgPRevise = 0x1000;			//正组充电电压校正系数 Q12
	VChgNRevise = 0x1000;			//负组充电电压校正系数 Q12
	VInvDcRevise = 0x1000;

	//需校正的定标系数
	VBUSPScale = VPBUS_SCALE_COEF;		//正电池电压校正定标系数10倍定标
	VBUSNScale = VNBUS_SCALE_COEF;		//负电池电压校正定标系数10倍定标
	VinAScale = MAINS_VOLT_COEF;			//A相输入电压校正定标系数10倍定标
	VbatPScale = VBAT_SCALE_COEF_1K;		//正充电电压校正定标系数10倍定标
	//VbatNScale = VBATT_SCALE_COEF;		//负充电电压校正定标系数10倍定标
	VchgPScale = VBAT_SCALE_COEF_1K;		//正充电电压校正定标系数10倍定标
	//VchgNScale = VCHG_SCALE_COEF;		//负充电电压校正定标系数10倍定标
	VOutScale = VINV220_SCALE_COEF;			//输出电压校正定标系数 Q12定标
	VInvScale = VINV220_SCALE_COEF;			//输出电压校正定标系数 Q12定标

	AcInvVoltCoff = VINV220_SCALE_COEF;
	VOutPutVoltFactor = 2200;

	//不需校正的定标系数
	IMainsScale = IMAINS_SCALE_COEF_1K;
	IchgScale = ICHG_SACLE_COEF_1K;
	IOutScale = IOUT_SCALE_COEF_1K;

	IntSwitchTime = 198;		//间断切换时间11ms

	VoltUpProtectPoint= 4710;			//+15%,定标4.12
	VoltUpTracePoint= 4505;			//+10%,定标4.12
	VoltDnTracePoint= 3584;			//-12.5%,定标4.12
	VoltDnProtectPoint= 3277;			//-20%,定标4.12
	VoltHalfHysteresis = 47;			//回差的一半，2.5V(220V),定标4.12
	FreqUpProtectPoint= 5500;			//+10%,额定为5000
	FreqUpTracePoint= 5300;			//+6%,额定为5000
	FreqDnTracePoint= 4700;			//-6%,额定为5000
	FreqDnProtectPoint= 4500;			//-10%,额定为5000
	FreqHalfHysteresis = 20;			//回差的一半，0.2Hz


	#if TURKEY == 1
	OverLoad_Bound[0] = 3891;			//95%,定标4.12
	OverLoad_Bound[1] = 4506;			//110%,定标4.12
	OverLoad_Bound[2] = 5325;			//130%,定标4.12
	OverLoad_Bound[3] = 6114;			//200%,定标4.12
	#else
	OverLoad_Bound[0] = 3891;			//95%,定标4.12
	OverLoad_Bound[1] = 4300;			//105%,定标4.12
	OverLoad_Bound[2] = 6144;			//150%,定标4.12
	OverLoad_Bound[3] = 8192;			//200%,定标4.12
	#endif

	OverLoadPoint = 4301;                           //输出过载报警点
	NonOverLoadPoint = 3891;
	HWChargerMaxCurr = 550;	//ActTemp	//百倍定标
	MFreqUpProtPoint = 5500;		//主路频率保护范围上限
	MFreqDnProtPoint = 4500;		//主路频率保护范围下限

	sVoltLineRange.Status[0] = 1;
	sVoltLineRange.Status[1] = 1;
	sVoltLineRange.Status[2] = 0;
	sVoltLineRange.Status[3] = 8;
	sVoltLineRange.Status[4] = 8;
	sVoltLineRange.Bound[0] = VoltDnProtectPoint;
	sVoltLineRange.Bound[1] = VoltDnTracePoint;
	sVoltLineRange.Bound[2] = VoltUpTracePoint;
	sVoltLineRange.Bound[3] = VoltUpProtectPoint;
	sVoltLineRange.Half_gap = VoltHalfHysteresis;

	sVoltBPRange.Status[0] = 1;
	sVoltBPRange.Status[1] = 1;
	sVoltBPRange.Status[2] = 0;
	sVoltBPRange.Status[3] = 8;
	sVoltBPRange.Status[4] = 8;
	sVoltBPRange.Bound[0] = VoltDnProtectPoint;
	sVoltBPRange.Bound[1] = VoltDnTracePoint;
	sVoltBPRange.Bound[2] = VoltUpTracePoint;
	sVoltBPRange.Bound[3] = VoltUpProtectPoint;
	sVoltBPRange.Half_gap = VoltHalfHysteresis;

	sFreqRange.Status[0] = 1;
	sFreqRange.Status[1] = 2;
	sFreqRange.Status[2] = 0;
	sFreqRange.Status[3] = 4;
	sFreqRange.Status[4] = 8;
	sFreqRange.Bound[0] = FreqDnProtectPoint;
	sFreqRange.Bound[1] = FreqDnTracePoint;
	sFreqRange.Bound[2] = FreqUpTracePoint;
	sFreqRange.Bound[3] = FreqUpProtectPoint;
	sFreqRange.Half_gap = FreqHalfHysteresis;

#ifdef	DSP_VIRIABLE_MONITOR
	AddressData1 = (uint16_t*)(&OffRecord1);
	AddressData2 = (uint16_t*)(&OffRecord2);
	AddressData3 = (uint16_t*)(&Vkp_Debug);
	AddressData4 = (uint16_t*)(&Vki_Debug);
#endif

	SetBpVoltUpProtectPoint=20;
	SetBpVoltDnProtectPoint=-20;
//==================================================
//正负母线电压PID参数初始化
//32768->1
//==================================================
	VoltPBusPID.Kp = 3000;	//Q12
	VoltPBusPID.Ki = 20;	//Q12,
	VoltPBusPID.LimitMax =  VBUS_INTG_LMT;
	VoltPBusPID.LimitMin = -VBUS_INTG_LMT;

	VoltNBusPID.Kp = 3000;	//Q12,
	VoltNBusPID.Ki = 20;	//Q12,
	VoltNBusPID.LimitMax =  VBUS_INTG_LMT;
	VoltNBusPID.LimitMin = -VBUS_INTG_LMT;	

	VoltBusPID_Kp = 4096*3;
	VoltBusPID_Ki = 20;

	BatPBusPID_Ki = 0x000A;
	BatPBusPID_Kp = 0x2000;
	
	BatNBusPID_Ki = 5;
	BatNBusPID_Kp = 512;

	IBatPID_Kp = 4096;
	IBatPID_Ki = 1;
	//  10   0
	

	BatPBusPID.Kp = BatPBusPID_Kp;		//Q12
	BatPBusPID.Ki  = BatPBusPID_Ki;		//Q12
	BatNBusPID.Kp = BatNBusPID_Ki;		//Q12,
	BatNBusPID.Ki  = BatNBusPID_Kp;		//Q12,
	
	BatPBusPID.LimitMax =  324 ;  
	BatPBusPID.LimitMin = -500 ;
	BatNBusPID.LimitMax =  BatPBusPID.LimitMax;
	BatNBusPID.LimitMin = -BatPBusPID.LimitMin;


	BatCheckDelayNum = 800;

	PFCPWMChangeLmt = 30;		//2778*3%=83	2778*5%=139

	ImianPID.Kp  = 0x700;
	ImianPID.Ki  = 0x010;
	ImianPID.Kd  = 0x080;
	ImianPID.LimitMax = IIN_INTG_LMT;
	ImianPID.LimitMin = -IIN_INTG_LMT;
//	VBusFeedBase = 1388;

	IPBattChgPID.Ki = 1;
	INBattChgPID.Ki = 1;
	IPBattChgPID.Kp = 0x800;
	INBattChgPID.Kp = 0x800;
	VPBattChgPID.Ki = 80;
	VNBattChgPID.Ki = 80;


	SetInvVdStd = 5793;
	VModeInvStd = 5793;			//TempAct
//母线电压给定值	
	InvSetBusVolt  = BUS_REF_POINT;	
	BatModeBusVoltSet = 3500;
	PFCPWMCmpLimit = 1;
	BatPWMCmpLimit = 1;
	
	VInvPid.Kp = 2048/2;
	VInvPid.Ki = 96;//128/8;

	IInvPid.Kp = 2048/2;


	InvPWMUpLmt = INVPWM_UP_LMT;		//PWM发波限幅,
	InvPWMDnLmt = INVPWM_DN_LMT;		//考虑到突加整流载时
	
//	SET_485_RX;
	PointSCIRxBuff = SCIRxRing;

	SetJarNum = 6;     //  wlm 
	BatNum = 1;
	BatSingleVolt = 20*SetJarNum;
	BatEODVolt = ((int32_t)(119 + SetBatEODVolt) *BatNum*SetJarNum * 410)>>12;
	BatOverVolt = ((int32_t)245 *BatNum* SetJarNum * 410)>>12;

	ChgTypePoint = 20 *BatNum* SetJarNum;		//以每jar电池2V，每节电池12V作为电池均浮充判断点
	BatPreWarningPoint = 15 * BatNum* SetJarNum;		//电池预告警电压，以EOD电压每个JAR加0.15V算
	BatPreWarningPoint = (((int32_t)BatPreWarningPoint * 410)>>12) + BatEODVolt;	
	sBatState.bit.bBatSingleVolt = 3;

	TempINVFH = 1;
	TempPFCFH = 1;

	Ikp_Std = 640;		//0x0800;
	Ikp_Weak = 512;		//0x0600;
	Ikp_Batt = 768;		//0x0b00;
	
	ImianPID_KpP = 168;
	ImianPID_KpN = 300;
	Carry_half = PR_36K;	//2778
	KCapacity = 4096;

	Vkp_Debug = 12000;
	Vki_Debug = 96;

	Para_Debug = 0x0008;
	

	TestValue = 0x40;
	TestValue1 = 0x80;

       MainsOver265VCnt =0;
	MainsOver255VCnt=0;
	MainsOver245VCnt=0;

       MainsOver235VCnt =0;
	   
	MainsUnder235VCnt=0;

	PowerFaultCnt =0;

	
       FrqDetectCnt=1000;
	FrqDetect =0;


	
//==================================================
//spwm初始化
//
//==================================================
	InvStepPhaseStd = 11651;		//Q22


	ScopeTemp.DW.HWord =6000;
	ScopeTemp.DW.LWord =64;


	IcRmsSquare = 0x2000;	//  用于算视在功率，

}





