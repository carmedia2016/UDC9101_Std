/*********************************************************************
;* 文件名: SCI.h *
;* 作者: 
;* 最后修改日期:  *
;* 描述: SCI通信部分数据结构定义
;* *参考文件:
;**********************************************************************/
//接收数据
	//#pragma	DATA_SECTION(SCIRxRing, "buffsec")
	uint8_t	SCIBRxRing[128];					//接收数据缓冲区
	uint8_t	*PointSCIBRxBuff;
	uint16_t	SCIBRxCnt;						// receiver buffer count
//发送数据
	uint8_t	*PointSCIBTxBuff;
	uint16_t	SCIBTxCnt;						// receiver buffer count
	uint16_t	SCIBTxCount;					//发送延时
	uint16_t	NoSCIBINTTxCnt;				//未发送数据计数器，以20ms为单位，考虑1分钟没有动作则复位
	uint16_t	NoSCIBINTRxCnt;
	uint16_t	NoSCIBFullRxCnt;				//无数据尾"0D"接收计时器
