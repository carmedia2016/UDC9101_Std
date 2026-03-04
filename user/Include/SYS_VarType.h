
struct	SHalf
{
	uint16_t	LByte:8;
	uint16_t	HByte:8;
};

struct	SBit32
{
	uint16_t	LWord:16;
	int16_t	HWord:16;
};

struct SGeneralWord_BITS
{
	uint16_t	bit0:	1;
	uint16_t	bit1:	1;
	uint16_t	bit2:	1;
	uint16_t	bit3:	1;
	uint16_t	bit4:	1;
	uint16_t	bit5:	1;
	uint16_t	bit6:	1;
	uint16_t	bit7:	1;
	uint16_t	bit8:	1;
	uint16_t	bit9:	1;
	uint16_t	bit10:	1;
	uint16_t	bit11:	1;
	uint16_t	bit12:	1;
	uint16_t	bit13:	1;
	uint16_t	bit14:	1;
	uint16_t	bit15:	1;
};


union UDWords	{uint32_t  all;int32_t s32;struct  SBit32	DW;};

typedef struct PID
{
	int16_t RefValue;			//给定值

	int16_t Kp;				//比例系数

	int16_t Ki;				//积分系数

	int16_t Kd;				//微粉系数

	int16_t Error;			//当前误差

	int16_t LastError;		//Error[-1]
	
	union UDWords	SumError;			//误差积分

	int16_t dError;			//误差微分

	int16_t PidOut;			//PID计算结果输出

	int16_t LimitMax;

	int16_t LimitMin;

}PID_TYPE;

typedef struct PFC_PD
{
	int16_t Ap_Ref;			//a正边给定值

	int16_t An_Ref;			//负边给定值

	int16_t Kp;				//比例系数

	int16_t Ki;				//积分系数

	int16_t Kd;				//微粉系数

	int16_t Ap_Error;			//Ap当前误差

	int16_t An_Error;			//An当前误差

	int16_t Ap_LastError;		//Ap_Error[-1]

	int16_t An_LastError;		//An_Error[-1]
	
	union UDWords	Ap_SumError;			//误差积分

	union UDWords	An_SumError;			//误差积分

	int16_t Ap_dError;			//误差微分

	int16_t An_dError;			//误差微分

	int16_t Ap_PidOut;			//PID计算结果输出

	int16_t An_PidOut;			//PID计算结果输出

	int16_t LimitMax;

	int16_t LimitMin;

}PFC_PD_TYPE;

typedef struct PI
{
	int16_t RefValue;			//给定值

	int16_t Kp;				//比例系数

	int16_t Ki;				//积分系数

	int16_t Error;			//当前误差

	union UDWords	SumError;			//误差积分

	int16_t PidOut;			//PID计算结果输出

	int16_t LimitMax;

	int16_t LimitMin;
	

}PI_TYPE;

typedef struct PD
{
	int16_t RefValue;			//给定值

	int16_t Kp;				//比例系数

	int16_t Kd;				//微粉系数

	int16_t Error;			//当前误差

	int16_t LastError;		//Error[-1]
	
	int16_t dError;			//误差微分

	int16_t PidOut;			//PID计算结果输出

	int16_t LimitMax;

	int16_t LimitMin;

}PD_TYPE;

typedef struct I
{
	int16_t RefValue;			//给定值

	int16_t Ki;				//积分系数

	int16_t Error;			//当前误差

	union UDWords	SumError;			//误差积分

	int16_t LimitMax;

	int16_t LimitMin;
	
}I_TYPE;

typedef struct HARMO
{
	int16_t HarmoPhase;			//谐波相角// +0

	int16_t Dphase;				//谐波与给定基波角度差	// +2

	int16_t SinValue;				// +4

	int16_t CosValue;				// +6

	int16_t AmpValue;				// +8

	int16_t InstantValue;				// +AH

	union UDWords SinSum;			//正弦与电压积分值//.H	+0EH

	union UDWords CosSum;			//正弦与电压积分值//.H +12H
	
	union UDWords SinSumF;			//正弦与电压积分周期值//.H	+16H
	
	union UDWords CosSumF;			//正弦与电压积分周期值//.H	+1AH
	
}HARMO_TYPE;



