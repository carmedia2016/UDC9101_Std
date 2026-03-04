

#define Key_Esc		1
#define Key_Ent		2
#define Key_Left		3
#define Key_Right	4


uint16_t    bWinShowPage;
uint16_t    bMenuLevel;
uint16_t	Keymemory;              //有效按键的存储位
uint16_t	KeyChange;                //按键改变值
uint16_t 	Keyunmber0;
uint16_t 	KeyOFF_cnt;             //按键检测电平为高计数器
uint16_t 	KeyON_cnt;             //按键检测电平为低计数器

uint16_t	keyunmber1;
uint16_t	Keynumber2;
uint16_t	Keynumber3;
uint16_t	Keynumber4;
uint16_t  	Keynumber5;
uint16_t	Keynumber6;
uint16_t	Keynumber7;
uint16_t	Keynumber8;
uint16_t	Keystoke;
uint16_t	language_temp;
uint16_t	Cusor_Y_temp;

uint16_t	Information;                   
uint16_t 	State;
uint16_t	setup_temp;
uint16_t     setup_case;
int16_t	Set_Temp;
int16_t	Set_Temp1;
int16_t	Set_Temp2;
int16_t	Set_Temp3;

uint16_t	Set_Show;
uint16_t	Set_Show1;
uint16_t	Set_Show2;
uint16_t	Set_Show3;

uint16_t	error;

	struct KeyUpdate_BITS
	{
		uint16_t	kflag:1;
		uint16_t	keyBITu:2;						 //key数据更新位
		//0表示未被按下，1表示短按有效，2表示长按有效
		uint16_t	keyup:1;                    				              
		uint16_t	keydown:1;						 
		uint16_t     KeyEsc:1;
		uint16_t     keyEnter:1;
		uint16_t	keySd:1; 						 
		uint16_t     keyupLong:1;                                    // 向上键按下长按传递位
		uint16_t	keynumber:3;                                   //按键等效数值位
		uint16_t     keysdLong:1;                                    //长按有效位(置位有效)
		
		uint16_t	BIT12_15:4;				               //保留	
		
	};
	union KeyUpdate
	{
		uint16_t					all;
		struct	SHalf			half;
		struct	KeyUpdate_BITS bit;
	};
	union KeyUpdate  Key_Update;



