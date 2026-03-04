#ifndef	_SYS_MACRO_H
#define _SYS_MACRO_H
//#define DSP_VIRIABLE_MONITOR
//#define AGING_DEBUG
///////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////////
#define         LEDMODLE                     0

#define         SEGMENTMODLE            1
#define         GRAPHICMODLE             2
#define        cDisplayType            SEGMENTMODLE    // 只能选 GRAPHICMODLE 或者SEGMENTMODLE


#define 		TURKEY			1


// ---------  调试用----------------------------------------------------------------------
#define 	     DAC_DEBUG			1   //  dac  输出调试
#define	     CHG_DEBUG		       0   //  充电测试


/*--------------------------------------------------------------
// PWM 频率定义
---------------------------------------------------------------*/
#define PR_36K			1000
#define PR_25K			1440
#define PR_18K			2000
#define EPWM1_TIMER_TBPRD   PR_36K 	 
#define PR_50K			720
//#define PR_DCDC_36K			1000
#define PR_Half50K		360
#define	PR_DCDC		PR_50K
#define		RATE		4096


/*--------------------------------------------------------------
// 采样信号定标系数
---------------------------------------------------------------*/

// PFC 电流
#define		IMAINS_SCALE_COEF_1K		27088	// Q12		0.0998
#define		IMAINS_SCALE_COEF_2K		27088	// Q12		0.0499
#define		IMAINS_SCALE_COEF_3K		27088	// Q12		0.033267

// 逆变电感电流
#define		IOUT_SCALE_COEF_1K		36353	//33048 * 1.1 采样滞后，负载率偏小	// Q11		0.0409
#define		IOUT_SCALE_COEF_2K		41300	//37545	// Q11		0.018 
#define		IOUT_SCALE_COEF_3K		41300	//37545	// Q11		0.012

// 电池电流(  放电为正)
#define		ICHG_SACLE_COEF_1K		 13490	// Q9		0.02505
#define		ICHG_SACLE_COEF_2K		 6745	// Q9		0.02505
#define		ICHG_SACLE_COEF_3K		 4497	// Q9		0.02505

// 输入电压
#define		MAINS_VOLT_COEF			10000	// Q12		0.003	十倍定标

// 逆变电压
#define		VINV220_SCALE_COEF         	18618		// Q12		0.003
#define		VINV230_SCALE_COEF         	17809		// Q12		0.003
#define		VINV240_SCALE_COEF         	17067		// Q12		0.003

// 正负母线电压
#define		VPBUS_SCALE_COEF 			6317		// Q12		0.004749		十倍定标
#define		VNBUS_SCALE_COEF 			5000 		// Q12		0.006		十倍定标

// 电池电压
#define		VBAT_SCALE_COEF_1K 		4800		//Q15		0.05			十倍定标
#define		VBAT_SCALE_COEF_2K 		8000		//Q15		0.03			十倍定标
#define		VBAT_SCALE_COEF_3K 		12000		//Q15		0.02			十倍定标

// 充电侦测电压
#define		VCHG_DETECT_COEF_1K 		4211 		//Q15		0.057		十倍定标
#define		VCHG_DETECT_COEF_2K 		8276 		//Q15		0.029		十倍定标
#define		VCHG_DETECT_COEF_3K 		12000 		//Q15		0.02			十倍定标

// 逆变直流分量


//--------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------




#define		COLD_BOOT_JUDGE			700		// 150V
#define		COLD_SOFT_START_TIME		250		//250*20ms=5s冷启动时间
#define		COLD_START_TO_PFC_TIME	25		//25*20ms=0.5s冷启动转PFC时间
#define		BAT_FAULT_BIT				0x4119	//电池故障、电池无、电池反、电池EOD、电池电压高

#define		VBUS_HIGH					4700			//470V
#define		BUS_PFC_PROTECT			4400			//440V
#define		BUS_BAT_PROTECT			4100			//410V
#define		BUS_INV_PROTECT			4500			//450V
#define		BUS_LOW_POINT				2800			//300V
#define		BUS_REF_POINT				3700			//370V
#define		BUS_REF_POINT2			3900			//390V
#define		BUS_REF_POINT3			4150			//410V
#define		VBUS_DIFF					300				//30V
#define		VBUS_LOW					100				//10V
#define		VBUS_LOST					1500			//150V	母线高于150V才启动放能

#define		OVERLOAD_GAP				123		//额定的3%

#define		OUTOVERVOLT_HIGH			4608	//输出过压,额定的112.5%
#define		OUTOVERVOLT_LOW			3072	//输出欠压,额定的75%

#define		OUTVOLTNORMAL_HIGH		4506	//输出电压正常高点，额定的110%
#define		OUTVOLTNORMAL_LOW		3686	//输出电压正常低点，额定的90%
#define		OUTFREQNORMAL			123		//输出电压频率正常判断点,额定的3%

#define		BPOVERLOADPOINT			5120	//过载点,额定的125%
#define		OVERLOADPOINT				4301	//过载点,额定的105%
#define		NONOVERLOADPOINT			3891	//未过载点,额定的95%

#define		OUTSHORTCURR				2867	//输出短路电流点,额定的70%
#define		OUTSHORTVOLT				1229	//输出短路电压点,额定的30%

#define		POWERONBPSTSSHORT		1229	//上电时旁路晶闸管短路电压点,额定的30%
#define		BPSTSSHORT_HIGH			3413	//200v,RATE 240v
#define		STSSHORTVOLTDIFF			205		//晶闸管短路压差点,额定的5%
#define		STSSHORTCURR				819		//晶闸管短路电流点,额定的20%

#define		SHARECURRPOINT			1229	//并机均流故障判断点,额定的30%

#define		AMPLOCKPOINT				328		//幅值锁定点,额定的8%
#define		OUTFREQNORMAL			123		//输出电压频率正常判断点,额定的3%

#define		INVDCREADY					100		//TempAct	//?V,INVDC	改为0.3V考虑到并机下，有时从机一直不能转逆变

#define		BPSTSSHORT_HIGH			3413	//200v,RATE 240v
#define		BPSTSSHORT_LOW			1862	//100v,RATE 220v

#define		CHG_VOLT_COEF				1835	//1406对应47K	1835对应36K		10倍定标

#define		INVDCOVER					2482	//对应2V的直流电压

#define		VBRIDGESHORT_POINT    		5973		//350V,rated for AC 240V
#define		STS_OPEN_CURR 			615			//15%

//#define PidToPwmCoffe			50				//
#define PidToPwmCoffe					1389			//Q12 50%

#define	BALANCE_DUTY_REG_LMT			20
	

#define PFC_PWM_CMP_LMT			  950			//PFC发波限幅      95%
#define DCDC_UP_PWM_CMP_LMT      324 		//DC-DC 发波限幅45% 
#define DCDC_DN_PWM_CMP_LMT      1 		
#define DCSOFTSTART_PWM_CMP_LMT      216 		//DC-DC  soft start   30%
#define CHARGE_PWM_CMP_LMT           353              //充电发波限幅   49%
#define DCDC_SHIFT_CONST           3              //   积分调节减慢

/*--------------------------------------------------------------
//PFC控制器调节
---------------------------------------------------------------*/
#define VBUS_INTG_LMT	20000
#define IIN_INTG_LMT	1000



/*--------------------------------------------------------------
// 软件看门狗,中断中置位，主循环中清零
---------------------------------------------------------------*/

///////////////////////////////////////////////////////////////
#define  BPS_RELAY_ON      RESET
#define  INV_RELAY_ON      SET 
#define  INPUT_RELAY_ON      SET 
/*--------------------------------------------------------------
// PFC驱动关闭、使能
00:	Force disnable
01:强制低电平				      
10:强制高电平
11:禁止软件强制
---------------------------------------------------------------*/

#define DISABLE_ACPFC_ALL_PWM()     TIM3->CCER &= ~(0x0001 << TIM_Channel_1)
// TIM_CCxCmd(TIM8, TIM_Channel_1, TIM_CCx_Disable)
#define ENABLE_ACPFC_ALL_PWM()       TIM3->CCER  |=  (0x0001 << TIM_Channel_1)
//TIM8->CCER |= 0x0001 

#define  DISABLE_DCPFC_ALL_PWM()  TIM4->CCER &= 0xFFEE   //

#define	DISABLE_DCDC_CH1_PWM()  TIM4->CCER &= 0xFFFE
#define	DISABLE_DCDC_CH2_PWM()  TIM4->CCER &= 0xFFEF
#define	ENABLE_DCDC_CH1_PWM()  TIM4->CCER |= 0x0001
#define	ENABLE_DCDC_CH2_PWM()  TIM4->CCER |= 0x0010

#define   ENABLE_DCPFC_ALL_PWM()   DCDCPWMSTATE = ENABLE
//TIM4->CCER |= 0x0011
#define DISABLE_CHG_PWM()   TIM4->CCER &= 	~(1 << TIM_Channel_4)
#define ENABLE_CHG_PWM()	     TIM4->CCER  |=  (1 << TIM_Channel_4)
/*--------------------------------------------------------------
// INV PWM驱动关闭、使能
00:	Force disnable
01:强制低电平
10:强制高电平
11:禁止软件强制
---------------------------------------------------------------*/
#define DISABLE_INV_PWM() { \
TIM_CCxCmd(TIM1, TIM_Channel_1, TIM_CCx_Disable);\
TIM_CCxNCmd(TIM1, TIM_Channel_1, TIM_CCxN_Disable);\
}

#define ENABLE_INV_PWM() { \
TIM_CCxCmd(TIM1, TIM_Channel_1, TIM_CCx_Enable);\
TIM_CCxNCmd(TIM1, TIM_Channel_1, TIM_CCxN_Enable);\
}

/*--------------------------------------------------------------
// Buzzer PWM驱动关闭、使能
00:	Force disnable
01:强制低电平
10:强制高电平
11:禁止软件强制
---------------------------------------------------------------*/
#define ALARM_ON()    BuzzOnFlag = 1
#define ALARM_OFF()  BuzzOnFlag = 0

/*--------------------------------------------------------------
// 选择采样信号(复用信号)
SELTCTE_SIGNAL1:选择第一组信号
SELTCTE_SIGNAL2:选择第二组信号
---------------------------------------------------------------*/
//#define SELECTE_SIGNAL1() GpioDataRegs.GPADAT.bit.GPIO11 = 1
//#define SELECTE_SIGNAL2() GpioDataRegs.GPADAT.bit.GPIO11 = 0
/*--------------------------------------------------------------*/


/*--------------------------------------------------------------
//1/3;根号3/3;频率计算系数
---------------------------------------------------------------*/
//#define ONE_DIV_THREE				10923	//Q15
#define SQRT_THREE_DIV_TWO		3547	//Q12
#define FREQ_CALC_COFFE			8952	//Q10
#define 	SQRT_TWO					23170	//根号2,2.14

#define SIN_120						14189	//Q14  SIN(2pi/3)
#define COS_120					  (-8192)  //Q14  COS(2pi/3)
//#define SIN_240					  (-3547)  //Q12  SIN(240)
//#define COS_240					  (-2048)  //Q12  COS(240)

#define	MAIN_RECOVER_TIME				150//			//3s
#define POWERONDELAYTIME		200  // 	400		//8s	//此处修改关乎初始化校偏，切记


/*
主路电压状态
异常高
--------------------------------------           _____________________
正常                                            ↓  ↑
---------------------           _____________________
欠压                           ↓  ↑
-------	     _______________________
异常低	    ↓  ↑
-----------117--123-----------173--179---------273--279----------------
	        1    2             3    4           5    6
各临界点的标么值均按电压等级220V(对应2200)计算
*/
#define		UTILITY_VOLTAGE1				1140	// 120V
#define		UTILITY_VOLTAGE2				1440	// 144V
#define		UTILITY_VOLTAGE3				1700	// 170.0V
#define		UTILITY_VOLTAGE4				1820	// 182.0V
#define		UTILITY_VOLTAGE5				2760	// 276.0V
#define		UTILITY_VOLTAGE6				2800	// 280.0V
#define		UTILITY_235V				2350	// 235.0V
#define		UTILITY_245V				2450	// 245.0V
#define		UTILITY_250V				2500	// 250.0V
#define		UTILITY_260V				2600	// 260.0V

/*
主路频率状态
异常高
---------------------           _____________________
 正常                          ↓  ↑
-------	     _______________________
异常低	    ↓  ↑
----------39.8--40------------70--70.2---------------
            1    2             3    4
各临界点的标么值均按50Hz(对应5000)计算
*/
#define		UTILITY_FREQ1					4000	// 38Hz
#define		UTILITY_FREQ2					4200	// 40Hz
#define		UTILITY_FREQ3					6800	// 70Hz
#define		UTILITY_FREQ4					7000	// 72Hz



/*--------------------------------------------------------------
//
---------------------------------------------------------------*/
//#define MAIN_STS_SOFTSTART_STAGE1	320
//#define MAIN_STS_SOFTSTART_STAGE2	40
//#define		COLD_START_TO_PFC_TIME		25		//25*20ms=0.5s冷启动转PFC时间

#define		REC_SOFT_TIME_CNT		700//1500

//#define		BAT_PID_LIMT	 850  	// 612  //50k 85%

//#define		BAT_I_PROTECT	 300  	// 30A

//#define	BATPWMCHANGLIMT		15


/*--------------------------------------------------------------
//
---------------------------------------------------------------*/
#endif
/*-------------------------GPIO部分宏定义---------------------------*/
#define IfGPIO_LCD_SW3()    GPIO_ReadInputDataBit(GPIOD,GPIO_Pin_10)   // OFF 键//  
#define IfGPIO_LCD_SW4()     GPIO_ReadInputDataBit(GPIOD,GPIO_Pin_11)  //  循环键 //  
#define IfGPIO_TEST1()       GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_12)	//  
#define IfGPIO_TEST2()       GPIO_ReadInputDataBit(GPIOE,GPIO_Pin_13)	//  
#define IfGPIO_TEST3()       GPIO_ReadInputDataBit(GPIOE,GPIO_Pin_7)	//  
#define IfGPIO_TEST4()       GPIO_ReadInputDataBit(GPIOE,GPIO_Pin_12)	//  
#define IfGPIO_SwitchOn()    GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_11)   //  开机键//  
//#define IfGPIO_SwitchOFF()   GPIO_ReadInputDataBit(GPIOE,GPIO_Pin_15) 
#define IfGPIO_EPO()              GPIO_ReadInputDataBit(GPIOD,GPIO_Pin_7) //  
#define IfGPIO_OutputRLY()    GPIO_ReadOutputDataBit(GPIOE,GPIO_Pin_5) //  
#define IfGPIO_InputRlyOff()   GPIO_ReadOutputDataBit(GPIOE,GPIO_Pin_4) //  
#define IfGPIO_FAN_FAULT()    GPIO_ReadInputDataBit(GPIOE,GPIO_Pin_3) //  

#define GPIO_INVRlyOn()         GPIO_SetBits(GPIOE,GPIO_Pin_5)//  
#define GPIO_BPSRlyOn()         GPIO_ResetBits(GPIOE,GPIO_Pin_5)//  
#define GPIO_UpsShutDown()   GPIO_SetBits(GPIOB,GPIO_Pin_5); //  
#define GPIO_InputRlyOn()   GPIO_SetBits(GPIOE,GPIO_Pin_4); //  
#define GPIO_InputRlyOff()   GPIO_ResetBits(GPIOE,GPIO_Pin_4); //  

#define GPIO_CHGOff()   GPIO_SetBits(GPIOD,GPIO_Pin_2); //  
#define GPIO_CHGOn()   GPIO_ResetBits(GPIOD,GPIO_Pin_2); //  
#define GPIO_CHG_LEVEL_HIGH()   GPIO_SetBits(GPIOD,GPIO_Pin_1); //  
#define GPIO_CHG_LEVEL_LOW()   GPIO_ResetBits(GPIOD,GPIO_Pin_1); //  

/*-------------------------中断逻辑部分宏定义---------------------------*/
#define	MAIN_RMS_CROSS_BIT_SET	0x0030		
/*				sACVoltLockState.bit.bMainsVCycleBak = 1;
				sACVoltLockState.bit.bMainsVCycleBak = 1;*/


/*-------------------------主逻辑部分宏定义---------------------------*/

/*输入切换部分的晶闸管继电器宏定义Mains_STS/Batt_SoftStart/Battery_STS
分别对应BIT4/6/7	*/
#define		MAINS_SOURCE			0x0010
#define		NO_MAINS_SOURCE			0x0FFEF
#define		NO_MAINS_BATTERY_SOURCE	0x0FF2F


#define	MAIN_RMS_CALC_BIT_SET	0x0030

//切换部分宏定义

#define		INV_BP_SW_CLEAR				0x0BFF8
#define		NO_INT_NO_CROSS_INV_SW		0x0001
#define		NO_INT_NO_CROSS_BP_SW		0x0002
#define		INT_BP_SW					0x0006
#define		INT_INV_SW					0x0005
#define		NO_INT_CROSS_INV_SW			0x4001
#define		OFF_CONFIRM_CLEAR			0x0FCFF


    #define loLCD_CS0	GPIO_Pin_9 
    #define loLCD_CS1	GPIO_Pin_10 

#define cDataWriteID 		0x05
#define cCommandModeID	 	0x04

#define cCommandTurnOnLCD	0x03
#define cCommandTurnOffLCD	0x02

#define lo1621_1_CS		loLCD_CS1
#define lo1621_0_CS		loLCD_CS0
#define hoLCD_RW			GPIO_Pin_13	//   LCD_CLK
#define hoLCD_DATA		GPIO_Pin_15	//   LCD_DAT
//#define M_1621_CLK_DELAY() { asm nop; asm nop;asm nop; asm nop;asm nop; asm nop;}

//#define M_SEL_1621_0	{ lo1621_1_CS = 1; lo1621_0_CS = 1;s1621_CLK_DELAY();lo1621_0_CS = 0; }
//#define M_SEL_1621_1	{ lo1621_0_CS = 1; lo1621_1_CS = 1;s1621_CLK_DELAY();lo1621_1_CS = 0; }


#define M_1621_1_CS_HIGH	 GPIO_SetBits(GPIOB,GPIO_Pin_12 )  //   LCD_CS1
#define M_1621_1_CS_LOW	 GPIO_ResetBits(GPIOB,GPIO_Pin_12 ) 	 //   
#define M_1621_2_CS_HIGH	 GPIO_SetBits(GPIOC,GPIO_Pin_9 )	//   LCD_CS2
#define M_1621_2_CS_LOW	 GPIO_ResetBits(GPIOC,GPIO_Pin_9 ) 	  //   

#define M_1621_WR_HIGH		GPIO_SetBits(GPIOB,hoLCD_RW )  //   
#define M_1621_WR_LOW		GPIO_ResetBits(GPIOB,hoLCD_RW )  //   
#define M_1621_DATA_HIGH		GPIO_SetBits(GPIOB,hoLCD_DATA ) //   
#define M_1621_DATA_LOW		GPIO_ResetBits(GPIOB,hoLCD_DATA )  //   
#define LCD_RESET_HIGH		GPIO_SetBits(GPIOA,GPIO_Pin_8)		//      
#define LCD_BLA_OFF			GPIO_ResetBits(GPIOC,GPIO_Pin_10)	//      
#define LCD_BLA_ON			GPIO_SetBits(GPIOC,GPIO_Pin_10)		//      

#define  bLEDFault    	  GPIO_Pin_9	//     PA9
#define  bLEDInverter     GPIO_Pin_8	//     PD8
#define  bLEDBattery	  GPIO_Pin_9	//     PD9
#define  bLEDBypass       GPIO_Pin_10	//     PA10

 
#define LCD_FAULT_ON  GPIO_ResetBits(GPIOA,bLEDFault)		//     PA9
#define LCD_INV_ON	  GPIO_ResetBits(GPIOD,bLEDInverter)	//     PD8
#define LCD_BAT_ON	  GPIO_ResetBits(GPIOD,bLEDBattery)	//     PD9
#define LCD_BPS_ON    GPIO_ResetBits(GPIOA,bLEDBypass)   	//     PA10

#define LCD_FAULT_OFF  GPIO_SetBits(GPIOA,bLEDFault)		//     PA9
#define LCD_INV_OFF	  GPIO_SetBits(GPIOD,bLEDInverter)	//     PD8
#define LCD_BAT_OFF	  GPIO_SetBits(GPIOD,bLEDBattery)	//     PD9
#define LCD_BPS_OFF    GPIO_SetBits(GPIOA,bLEDBypass)   	//     PA10
#define LCD_LED_OFF	   {GPIO_SetBits(GPIOA,bLEDFault);GPIO_SetBits(GPIOD,bLEDInverter);GPIO_SetBits(GPIOD,bLEDBattery);GPIO_SetBits(GPIOA,bLEDBypass);}// 
#define LCD_LED_ON     {GPIO_ResetBits(GPIOA,bLEDFault);GPIO_ResetBits(GPIOD,bLEDInverter);GPIO_ResetBits(GPIOD,bLEDBattery);GPIO_ResetBits(GPIOA,bLEDBypass);}// 

#define LCD_APH		{bLcdBuffer1[3] |= 0x4E00;bLcdBuffer1[2] |= 0x0006;}
#define LCD_BPH		{bLcdBuffer1[3] |= 0x5600;;bLcdBuffer1[2] |= 0x0002;}
#define LCD_CPH		bLcdBuffer1[3] |= 0x1E00;

#define LAST_PAGE	8//	9//	8   //不显示母线//9   //  
#define ALL_ALARM_NUM		43
#define ALARM_RECORD_NUM		4

//短路回缩
#define	INVPWM_DN_LMT			10 //50
#define	INVPWM_UP_LMT			(PR_25K - INVPWM_DN_LMT)
#define	INVPWM_PROT_NUM		10			//逐波限流个数10个开始回缩
#define	INVPWM_PROT_PROPORT		84		// 回缩比例3%   (2778)


