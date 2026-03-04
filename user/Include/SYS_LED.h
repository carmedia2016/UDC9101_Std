/*********************************************************************
;* 文件名: LED.h *
;* 作者: 
;* 最后修改日期:  *
;* 描述: 
;* *参考文件:
;**********************************************************************/

struct SPANELLDE_BITS
{
     uint16_t	bStatusInv:1;   // 逆变状态 1 on 0 off
     uint16_t	bStatusBat:1;   // 电池状态 1 on 0 off
     uint16_t	bStatusBps:1;   //        状态 1 on 0 off
     uint16_t	bStatusFault:1;   // 故障状态 1 on 0 off

     uint16_t	bStatusLoad:1;   // 负载状态 1 on 0 off
     uint16_t	bLoadLevel1:1;   // 负载25% 1 on 0 off
     uint16_t	bLoadLevel2:1;   // 负载50% 1 on 0 off
     uint16_t	bLoadLevel3:1;   // 负载75% 1 on 0 off
     uint16_t	bLoadLevel4:1;   // 负载100% 1 on 0 off

     uint16_t	bStatusBatCap:1;   // 电池容量状态 1 on 0 off
     uint16_t	bBatCapLevel1:1;   // 负载25% 1 on 0 off
     uint16_t	bBatCapLevel2:1;   // 负载50% 1 on 0 off
     uint16_t	bBatCapLevel3:1;   // 负载75% 1 on 0 off
     uint16_t	bBatCapLevel4:1;   // 负载100% 1 on 0 off
     uint16_t       bBit14_15:2;
};
struct SLedCtlFlag_BITS
{
    uint16_t	bShowLoader:1;			//BIT0, 0显示负载信息 1显示电池容量信息
    uint16_t bBuzzerOn:1;                       //bit 1: 1  on
    uint16_t bBuzzerEnable:1;              //bit 2: 0 enable
    uint16_t bSysFault:1;                     // bit 3:1 系统电池模式下fault
    uint16_t bSysWarning:1;               // bit 4:1 系统warning
    uint16_t bSelectCap:1;                  // bit 5:1 选择显示电池容量
    uint16_t bLedSelfTest:1;               // bit 6:1LED 自检运行
    uint16_t	bBIT15:1;				//BIT15保留		
};
union	UPanelLedFlag 
{
	uint16_t						all;
	struct	SHalf				half;
	struct	SPANELLDE_BITS		bit;
};
union	ULedCtlFlag 
{
	uint16_t						all;
	struct	SHalf				half;
	struct	SLedCtlFlag_BITS		bit;
};
union	UPanelLedFlag  sPanelLedFlag; 
union	ULedCtlFlag     sLedControlFlag;
uint16_t   wKeyFunDownCnt;
uint16_t   wKeyFunUpCnt;
