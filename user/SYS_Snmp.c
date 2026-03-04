//  #define    SNMP_GLOBALS
/*****************************************************************************
#*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-*-

DESCRIPTION :  
 
HISTORY : 
******************************************************************************/
#ifndef   true
    #define true  0
#endif
#ifndef   false
    #define  false 1
#endif

#include "stdio.h"
#include "string.h"            
#include "stdlib.h"
/*********************************************************************************
* Constant declaration                              *
********************************************************************************/
#define     cComLength      16
#define     cProtocolJobMax     17 
static const  char bCompany[]  ="KSTAR          " ;
static const  char bUpsModel1[] ="6KVA      " ;
static const  char bUpsModel2[] ="10KVA     " ;
//static const  char bFWVersion[]="V00B00D001" ;
static const  char b10KUpsRating[]="#220.0 045 96.00 50.0";
static const  char b6KUpsRating[]  ="#220.0 027 96.00 50.0";

// For Ascii To Number
#define     c8UDataErr      0xFF
#define     c16UDataErr     0xFFFF
#define     c32UDataErr     0xFFFFFFFF
/********************************************************************************* 
*these parameters can't be changed by other tasks through interface functions   *
********************************************************************************/
unsigned char  bCmdBufferTemp[3][cComLength];
unsigned char  bTxBuffer[3][96];
unsigned int   bTxLength[3];
/********************************************************************************
* Internal Function Declaration                         *
********************************************************************************/
unsigned char   sbNumToXXx(unsigned short int wNumber,unsigned char *pbBuffer);
unsigned char   sbNumToXXX(unsigned short int wNumber,unsigned char *pbBuffer);
unsigned char   sbNumToXXXx(unsigned short int wNumber,unsigned char *pbBuffer);
unsigned char    sbNumToXXXX(unsigned short int  wNumber,unsigned char *pbBuffer);
void    sNumToAscii(unsigned short int wNumber,unsigned char *pbBuffer);
unsigned char   sbAsciiToX(const unsigned char *pbBuffer);
unsigned char   sbAsciiToXX(const unsigned char *pbBuffer);
unsigned long int   sdwAsciiToXXXXX(const unsigned char *pbBuffer);
unsigned short int  swAsciiToXXX(const unsigned char *pbBuffer);
unsigned short int  swAsciiToXXXX(const unsigned char *pbBuffer);



void    sQ1(unsigned char bSciNo,const unsigned char *bCmdBuffer);
void    sI(unsigned char bSciNo,const unsigned char *bCmdBuffer);
void    sT(unsigned char bSciNo,const unsigned char *bCmdBuffer);
void    sTL(unsigned char bSciNo,const unsigned char *bCmdBuffer);
void    sTn(unsigned char bSciNo,const unsigned char *bCmdBuffer);
void    sQ(unsigned char bSciNo,const unsigned char *bCmdBuffer);
void    sSxx(unsigned char bSciNo,const unsigned char *bCmdBuffer);
void    sSxxRxxxx(unsigned char bSciNo,const unsigned char *bCmdBuffer);
void    sC(unsigned char bSciNo,const unsigned char *bCmdBuffer);
void    sCT(unsigned char bSciNo,const unsigned char *bCmdBuffer);
void    sF(unsigned char bSciNo,const unsigned char *bCmdBuffer);
 
///////////////////////////////////////////////////////////////
///debug function
///////////////////////////////////////////////////////////////////////////////
void    sAdjustXX(unsigned char bSciNo,const unsigned char *bCmdBuffer);
void    sSaveXX(unsigned char bSciNo,const unsigned char *bCmdBuffer);

void    sSetXXXXXXXX(unsigned char bSciNo,const unsigned char *bCmdBuffer);
void    sGetXXXX(unsigned char bSciNo,const unsigned char *bCmdBuffer);
void    sFCTXXXX(unsigned char bSciNo,const unsigned char *bCmdBuffer);
void    sGetUpsInf(unsigned char bSciNo,const unsigned char *bCmdBuffer);
void    sDACXXXXXXXXX(unsigned char bSciNo,const unsigned char *bCmdBuffer);
void    sFlashFirmvare(unsigned char bSciNo,const unsigned char *bCmdBuffer);
/***********************need other task Supply function************************/
 const  struct  CommandArray
{
    const    char   com[cComLength];
    void    (*kk)(unsigned char,const unsigned char *);
}CommandArray[cProtocolJobMax] =
{
    "Q \r             ",sQ1,         //12
    "T\r              ",sT, 
    "TL\r             ",sTL,
    "T  \r            ",sTn,   
    "Q\r              ",sQ, 
    "S  \r            ",sSxx,
    "S  R    \r       ",sSxxRxxxx,  
    "C\r              ",sC,     
    "CT\r             ",sCT,      
    "I\r              ",sI, 
    "F\r              ",sF, 
    //debug command    
    "ADJ      \r      ",sAdjustXX ,   //校准参数
    "SAV     \r       ",sSaveXX,        //保存参数
    "SET        \r    ",sSetXXXXXXXX,
    "GET    \r        ",sGetXXXX,   
    "INF\r            ",sGetUpsInf,
    "ICP\r            ",sFlashFirmvare,
};
////////////////////////////////////////////////////////////////////////////////////////////
/********************************************************************************
*Function name: sbDigitExtract                          *
*Parameters:    dwNumber:   Number to be converted into ASCII code      *
*       bPosition:                          *
*Global vars:                                   *
*Local variable:                                *
*Output:                                    *
*Return:    bCode:      Ascii code converted from number        *
*Description:   Convert the secleced digital to Ascii code          *
********************************************************************************/
unsigned char   sbDigitExtract(unsigned long int  dwNumber,unsigned char bPosition)
{
    unsigned char   bCode;

    switch(bPosition)
    {
        case 1: default:
            bCode = dwNumber % 10 + '0';
            break;
        case 2:
            bCode = (dwNumber / 10) % 10 + '0';
            break;
        case 3:
            bCode = (dwNumber / 100) % 10 + '0';
            break;
        case 4:
            bCode = (dwNumber / 1000) % 10 + '0';
            break;
        case 5:
            bCode = (dwNumber / 10000) + '0';
            break;
    }
    return(bCode);
}

/********************************************************************************
*Function name: sbNumToXxx                          *
*Parameters:    wNumber:    Number to be converted into ASCII code      *
*       pbBuffer:   Pointer of conversion register          *
*Global vars:                                   *
*Local variable:wNumFormated:   Number after formatting             *
*       bConvResult:    Conversion result               *
*Output:                                    *
*Return:    true:       1(The Number to be converted is correction) *
*       false:      0(The Number to be converted is over 9.99,  *
*               and limited to 9.99)                *
*Description:   Convert input wNumber into 1 digital numbers including 2 decimal*
*       represented by ASCII code                   *
********************************************************************************/
unsigned char    sbNumToXxx(unsigned short int  wNumber,unsigned char  *pbBuffer)
{
    unsigned short int   wNumFormated;
    unsigned char    bConvResult = true;

    if(wNumber > 999)
    {
        wNumFormated = 999;
        bConvResult = false;
    }
    else
    {
        wNumFormated = wNumber;
    }
    *(pbBuffer) = sbDigitExtract(wNumFormated,3);
    *(pbBuffer + 1) = '.';
    *(pbBuffer + 2) = sbDigitExtract(wNumFormated,2);
    *(pbBuffer + 3) = sbDigitExtract(wNumFormated,1);
    *(pbBuffer + 4) = '\0';
    return(bConvResult);
}
/********************************************************************************
*Function name: sbNumToXXx                          *
*Parameters:    wNumber:    Number to be converted into ASCII code      *
*       pbBuffer:   Pointer of conversion register          *
*Global vars:                                   *
*Local variable:wNumFormated:   Number after formatting             *
*       bConvResult:    Conversion result               *
*Output:                                    *
*Return:    true:       1(The Number to be converted is correction) *
*       false:      0(The Number to be converted is over 99.9,  *
*               and limited to 99.9)                *
*Description:   Convert input wNumber into 2 digital numbers including 1 decimal*
*       represented by ASCII code                   *
********************************************************************************/
unsigned char   sbNumToXXx(unsigned short int wNumber,unsigned char *pbBuffer)
{
    unsigned short int  wNumFormated;
    unsigned char   bConvResult = true;

    if(wNumber > 999)
    {
        wNumFormated = 999;
        bConvResult = false;
    }
    else
    {
        wNumFormated = wNumber;
    }
    *(pbBuffer) = sbDigitExtract(wNumFormated,3);
    *(pbBuffer + 1) = sbDigitExtract(wNumFormated,2);
    *(pbBuffer + 2) = '.';
    *(pbBuffer + 3) = sbDigitExtract(wNumFormated,1);
    *(pbBuffer + 4) = '\0';
    return(bConvResult);
}
/********************************************************************************
*Function name: sbNumToXX                        *
*Parameters:    wNumber:    Number to be converted into ASCII code      *
*       pbBuffer:   Pointer of conversion register          *
*Global vars:                                   *
*Local variable:wNumFormated:   Number after formatting             *
*       bConvResult:    Conversion result               *
*Output:                                    *
*Return:    true:       1(The Number to be converted is correction) *
*       false:      0(The Number to be converted is over 999,   *
*               and limited to 999)             *
*Description:   Convert input wNumber into 3 digital numbers            *
*       represented by ASCII code                   *
********************************************************************************/
unsigned char   sbNumToXX(unsigned short int wNumber,unsigned char *pbBuffer)
{
    unsigned short int  wNumFormated;
    unsigned char   bConvResult = true;

    if(wNumber > 99)
    {
        wNumFormated = 99;
        bConvResult = false;
    }
    else
    {
        wNumFormated = wNumber;
    }
    *(pbBuffer) = sbDigitExtract(wNumFormated,2);
    *(pbBuffer + 1) = sbDigitExtract(wNumFormated,1);
    *(pbBuffer + 2) = '\0';
    return(bConvResult);
}


/********************************************************************************
*Function name: sbNumToXXX                          *
*Parameters:    wNumber:    Number to be converted into ASCII code      *
*       pbBuffer:   Pointer of conversion register          *
*Global vars:                                   *
*Local variable:wNumFormated:   Number after formatting             *
*       bConvResult:    Conversion result               *
*Output:                                    *
*Return:    true:       1(The Number to be converted is correction) *
*       false:      0(The Number to be converted is over 999,   *
*               and limited to 999)             *
*Description:   Convert input wNumber into 3 digital numbers            *
*       represented by ASCII code                   *
********************************************************************************/
unsigned char   sbNumToXXX(unsigned short int wNumber,unsigned char *pbBuffer)
{
    unsigned short int  wNumFormated;
    unsigned char   bConvResult = true;

    if(wNumber > 999)
    {
        wNumFormated = 999;
        bConvResult = false;
    }
    else
    {
        wNumFormated = wNumber;
    }
    *(pbBuffer) = sbDigitExtract(wNumFormated,3);
    *(pbBuffer + 1) = sbDigitExtract(wNumFormated,2);
    *(pbBuffer + 2) = sbDigitExtract(wNumFormated,1);
    *(pbBuffer + 3) = '\0';
    return(bConvResult);
}

/********************************************************************************
*Function name: sbNumToXXXx                         *
*Parameters:    wNumber:    Number to be converted into ASCII code      *
*       pbBuffer:   Pointer of conversion register          *
*Global vars:                                   *
*Local variable:wNumFormated:   Number after formatting             *
*       bConvResult:    Conversion result               *
*Output:                                    *
*Return:    true:       1(The Number to be converted is correction) *
*       false:      0(The Number to be converted is over 999.9, *
*               and limited to 999.9)               *
*Description:   Convert input wNumber into 3 digital numbers including 1 decimal*
*       represented by ASCII code                   *
********************************************************************************/
unsigned char   sbNumToXXXx(unsigned short int wNumber,unsigned char *pbBuffer)
{
    unsigned short int  wNumFormated;
    unsigned char   bConvResult = true;

    if(wNumber > 9999)
    {
        wNumFormated = 9999;
        bConvResult = false;
    }
    else
    {
        wNumFormated = wNumber;
    }
    *(pbBuffer) = sbDigitExtract(wNumFormated,4);
    *(pbBuffer + 1) = sbDigitExtract(wNumFormated,3);
    *(pbBuffer + 2) = sbDigitExtract(wNumFormated,2);
    *(pbBuffer + 3) = '.';
    *(pbBuffer + 4) = sbDigitExtract(wNumFormated,1);
    *(pbBuffer + 5) = '\0';
    return(bConvResult);
}

/********************************************************************************
*Function name: sbNumToXXXX                         *
*Parameters:    wNumber:    Number to be converted into ASCII code      *
*       pbBuffer:   Pointer of conversion register          *
*Global vars:                                   *
*Local variable:wNumFormated:   Number after formatting             *
*       bConvResult:    Conversion result               *
*Output:                                    *
*Return:    true:       1(The Number to be converted is correction) *
*       false:      0(The Number to be converted is over 9999,  *
*               and limited to 9999)                *
*Description:   Convert input wNumber into 4 digital numbers            *
*       represented by ASCII code                   *
********************************************************************************/
unsigned char    sbNumToXXXX(unsigned short int  wNumber,unsigned char *pbBuffer)
{
    unsigned short int   wNumFormated;
    unsigned char    bConvResult = true;

    if(wNumber > 9999)
    {
        wNumFormated = 9999;
        bConvResult = false;
    }
    else
    {
        wNumFormated = wNumber;
    }
    *(pbBuffer) = sbDigitExtract(wNumFormated,4);
    *(pbBuffer + 1) = sbDigitExtract(wNumFormated,3);
    *(pbBuffer + 2) = sbDigitExtract(wNumFormated,2);
    *(pbBuffer + 3) = sbDigitExtract(wNumFormated,1);
    *(pbBuffer + 4) = '\0';
    return(bConvResult);
}
/********************************************************************************
*Function name: sbNumToXXXXX                            *
*Parameters:    dwNumber:   Number to be converted into ASCII code      *
*       pbBuffer:   Pointer of conversion register          *
*Global vars:                                   *
*Local variable:dwNumFormated:  Number after formatting             *
*       bConvResult:    Conversion result               *
*Output:                                    *
*Return:    true:       1(The Number to be converted is correction) *
*       false:      0(The Number to be converted is over 99999, *
*               and limited to 99999)               *
*Description:   Convert input wNumber into 5 digital numbers            *
*       represented by ASCII code                   *
********************************************************************************/
unsigned char    sbNumToXXXXX(unsigned long int dwNumber,unsigned char  *pbBuffer)
{
    unsigned long int   dwNumFormated;
    unsigned char    bConvResult = true;
	dwNumber = dwNumber&0xFFFF;
    if(dwNumber > 99999)
    {
        dwNumFormated = 99999;
        bConvResult = false;
    }
    else
    {
        dwNumFormated = dwNumber;
    }
    *(pbBuffer) = sbDigitExtract(dwNumFormated,5);
    *(pbBuffer + 1) = sbDigitExtract(dwNumFormated,4);
    *(pbBuffer + 2) = sbDigitExtract(dwNumFormated,3);
    *(pbBuffer + 3) = sbDigitExtract(dwNumFormated,2);
    *(pbBuffer + 4) = sbDigitExtract(dwNumFormated,1);
    *(pbBuffer + 5) = '\0';
    return(bConvResult);
}

/********************************************************************************
*Function name: sNumToAscii                         *
*Parameters:    wNumber:    Number to be converted into ASCII code      *
*       pbBuffer:   pointer of conversion register          *
*Global vars:                                   *
*Local variable:bIndex:     for loop index                  *
*       bPick:      for loop index                  *
*Output:                                    *
*Return:                                    *
*Description:   Convert input wNumber into digital ASCII code and suppress  *
*       leading zero,ONLY deal with number between 0~65535      *
********************************************************************************/
void    sNumToAscii(unsigned short int wNumber,unsigned char *pbBuffer)
{
    unsigned char   bIndex,bPick;

    for(bIndex = 5; bIndex > 1; bIndex--)
    {
        if(sbDigitExtract(wNumber,bIndex) != '0')
        {
            break;
        }
    }

    for(bPick = 0; bPick < bIndex; bPick++)
    {
        *(pbBuffer + bPick) = sbDigitExtract(wNumber,(bIndex - bPick));
    }

    *(pbBuffer+bPick) = '\0';
}

/********************************************************************************
*Function name: sbAsciiToX                          *
*Parameters:    pbBuffer:   Start pointer of conversion register        *
*Global vars:                                   *
*Local variable:blength:    Number to convert               *
*Output:                                    *
*Return:    bNumberTemp:    The accumulated number              *
*       c8UDataErr: Value isn't '0'~'9' in Ascii format     *
*Description:   Convert input Ascii code into number and add up 1 number    *
********************************************************************************/
unsigned char   sbAsciiToX(const unsigned char *pbBuffer)
{
    unsigned char   bNumberTemp = 0;
    unsigned char   blength = 1;

    while(blength != 0)
    {
        if(*pbBuffer < '0' || *pbBuffer > '9')
            return(c8UDataErr);

        bNumberTemp = bNumberTemp * 10 + (*pbBuffer++ - '0');
        blength--;
    }
    return(bNumberTemp);
}

/********************************************************************************
*Function name: sbAsciiToXX                         *
*Parameters:    pbBuffer:   Start pointer of conversion register        *
*Global vars:                                   *
*Local variable:blength:    Number to convert               *
*Output:                                    *
*Return:    bNumberTemp:    The accumulated number              *
*       c8UDataErr: Value isn't '0'~'9' in Ascii format     *
*Description:   Convert input Ascii code into number and add up 2 number    *
********************************************************************************/
unsigned char   sbAsciiToXX(const unsigned char *pbBuffer)
{
    unsigned char   bNumberTemp = 0;
    unsigned char   blength = 2;

    while(blength != 0)
    {
        if(*pbBuffer < '0' || *pbBuffer > '9')
            return(c8UDataErr);

        bNumberTemp = bNumberTemp * 10 + (*pbBuffer++ - '0');
        blength--;
    }
    return(bNumberTemp);
}

/********************************************************************************
*Function name: swAsciiToXXX                            *
*Parameters:    pbBuffer:   Start pointer of conversion register        *
*Global vars:                                   *
*Local variable:blength:    Number to convert               *
*Output:                                    *
*Return:    wNumberTemp:    The accumulated number              *
*       c16UDataErr:    Value isn't '0'~'9' in Ascii format     *
*Description:   Convert input Ascii code into number and add up 3 number    *
********************************************************************************/
unsigned short int  swAsciiToXXX(const unsigned char *pbBuffer)
{
    unsigned short int  wNumberTemp = 0;
    unsigned char   blength = 3;

    while(blength != 0)
    {
        if(*pbBuffer < '0' || *pbBuffer > '9')
            return(c16UDataErr);

        wNumberTemp = wNumberTemp * 10 + (*pbBuffer++ - '0');
        blength--;
    }
    return(wNumberTemp);
}

/********************************************************************************
*Function name: swAsciiToXXXX                           *
*Parameters:    pbBuffer:   Start pointer of conversion register        *
*Global vars:                                   *
*Local variable:blength:    Number to convert               *
*Output:                                    *
*Return:    wNumberTemp:    The accumulated number              *
*       c16UDataErr:    Value isn't '0'~'9' in Ascii format     *
*Description:   Convert input Ascii code into number and add up 4 number    *
********************************************************************************/
unsigned short int  swAsciiToXXXX(const unsigned char *pbBuffer)
{
    unsigned short int  wNumberTemp = 0;
    unsigned char   blength = 4;

    while(blength != 0)
    {
        if(*pbBuffer < '0' || *pbBuffer > '9')
            return(c16UDataErr);

        wNumberTemp = wNumberTemp * 10 + (*pbBuffer++ - '0');
        blength--;
    }
    return(wNumberTemp);
}

/********************************************************************************
*Function name: swAsciiToXXXXX                           *
*Parameters:    pbBuffer:   Start pointer of conversion register        *
*Global vars:                                   *
*Local variable:blength:    Number to convert               *
*Output:                                    *
*Return:    wNumberTemp:    The accumulated number              *
*       c16UDataErr:    Value isn't '0'~'9' in Ascii format     *
*Description:   Convert input Ascii code into number and add up 4 number    *
********************************************************************************/
unsigned  long int  sdwAsciiToXXXXX(const unsigned char *pbBuffer)
{
    unsigned long int  wNumberTemp = 0;
    unsigned char   blength = 5;

    while(blength != 0)
    {
        if(*pbBuffer < '0' || *pbBuffer > '9')
            return(c32UDataErr);

        wNumberTemp = wNumberTemp * 10 + (*pbBuffer++ - '0');
        blength--;
    }
    return(wNumberTemp);
}

/**********************************************************************
SNMP protocol parsing program
***********************************************************************/
void sSnmptalkParsing(unsigned char bSciNo,unsigned char  *bCmdBuffer,unsigned char bLength) 
{
    unsigned char   i,bParsingIndex = 0;
    unsigned char   *bCommandStr;
    bLength=bLength;

    bTxLength[bSciNo] =0;
    //特殊命令处理
    if(strncmp("SET",(char*)bCmdBuffer,3)==0)   
	{
		sSetXXXXXXXX(bSciNo, bCmdBuffer);
		return;
	}
	if(strncmp("GET",(char*)bCmdBuffer,3)==0)
	{
		sGetXXXX(bSciNo, bCmdBuffer);
		return;
	}
	if(strncmp("FCT",(char*)bCmdBuffer,3)==0)
	{
		sFCTXXXX(bSciNo, bCmdBuffer);
		return;
	}
	if((strncmp("DAO",(char*)bCmdBuffer,3)==0)||(strncmp("DAC",(char*)bCmdBuffer,3)==0))
	{
		sDACXXXXXXXXX(bSciNo, bCmdBuffer);
		return;
		
	}

	//普通命令处理
    for(i = 0; i < cComLength; i++)
    {
        if(i<bLength)
            bCmdBufferTemp[bSciNo][i] = bCmdBuffer[i];
        else
	     bCmdBufferTemp[bSciNo][i] =' ';
		
        if(((bCmdBufferTemp[bSciNo][i] >= '0') && (bCmdBufferTemp[bSciNo][i] <= '9')) ||
            (bCmdBufferTemp[bSciNo][i] == '.') || (bCmdBufferTemp[bSciNo][i] == ':'))
        {
            bCmdBufferTemp[bSciNo][i]=' ';
        }
    }
    bCommandStr = bCmdBufferTemp[bSciNo];

// Command Search
    while(bParsingIndex < cProtocolJobMax)
    {
        if(strncmp(CommandArray[bParsingIndex].com,(const char *)(bCommandStr),cComLength) == 0)
        {
            CommandArray[bParsingIndex].kk(bSciNo,bCmdBuffer);
            return;// Command Find out
        }
        bParsingIndex++;
    }
    for(i=0; i<bLength;i++)
        bTxBuffer[bSciNo][i]=*bCmdBuffer++;
   bTxLength[bSciNo]  = bLength;	
   // sSciWriteBuffer(bSciNo,bCmdBuffer,bLength);
}
/********************************************************************************
*   Q1 Command                                                                  
********************************************************************************/
void sQ1(unsigned char bSciNo,const unsigned char *bCmdBuffer)
{
    unsigned char   bTxBufTemp[16];
    unsigned int   Temp1,Temp2;
    bCmdBuffer =bCmdBuffer;
    if(bCmdBuffer[1] != '1')
    {
        return;
    }

    bTxBuffer[bSciNo][0]='(';
    bTxBuffer[bSciNo][1]='\0';
    // 1. Input R voltage
    sbNumToXXXx(VinARmsF.DW.HWord,bTxBufTemp);
    strcat((char *)bTxBufTemp," ");
    strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);

    // 2. Input fault voltage 
    sbNumToXXXx(1200,bTxBufTemp);
  //sbNumToXXXx(BatOverVolt,bTxBufTemp);
    strcat((char *)bTxBufTemp," ");
    strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
    
    // 3. output voltage 
       Temp1 = VOutRmsF.DW.HWord;
	if(Temp1 <= 800)
		Temp1 = 0;
	Temp2 = (((uint32_t )VOutPutVoltFactor * Temp1)>>12);
	if(SCIOutputRate==20)   //  2:1
	{
	    Temp2 = Temp2>>1;
	}
	else if(SCIOutputRate==18)   // 1.8:1
	{
	    Temp2 = Temp2*10/18;
	} 
    sbNumToXXXx(Temp2,bTxBufTemp);
    strcat((char *)bTxBufTemp," ");
    strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
    
    // 4. output current  a percent of maximum current,
    if( (OutCapacity >205)&&(OutActivePower>180))  // 视在功率大于5%
    	Temp2 = LoadPercent;
   else
	Temp2 = 0;
    sbNumToXXX(((unsigned long int)Temp2*100)>>12,bTxBufTemp);       
    strcat((char *)bTxBufTemp," ");
    strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
    
    // 5. Input freq
    if(sRecAuxState.bit.bNoMains == 0)
         sbNumToXXx((unsigned int)(VinFreq / 10),bTxBufTemp);
    else
	   sbNumToXXx(0,bTxBufTemp);
    strcat((char *)bTxBufTemp," ");
    strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
    
    // 6. Bat voltage : fixed format XX.X
    if(sBatState.bit.bBatOffline == 1)
        sbNumToXxx( 0,bTxBufTemp);	  
    else
        sbNumToXxx( 10 * VbatPFH.DW.HWord/BatNum/SetJarNum,bTxBufTemp);
    strcat((char *)bTxBufTemp," ");
    strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
    
    // 7. UPS internal Temp voltage
    sbNumToXXx( TempINVFH*10,bTxBufTemp);
    strcat((char *)bTxBufTemp," ");
    strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
    

    // Bit7 //if Line is abnormal  response 1,else 0.
    if((sRecAuxState.bit.bNoMains ))
        bTxBufTemp[0] = '1';
    else
        bTxBufTemp[0] = '0';

    // Bit6  //if Line is ok, but upsmode may haven't turn to line mode. therefore flag is still one.
     if(sBatState.bit.bBatLowVoltPreAlarm)
        bTxBufTemp[1] = '1';
    else 
        bTxBufTemp[1] = '0';

    // Bit5 :Bypass active mean in line mode or bypass mode
    if(sInvRunState.bit.bBpInvSupply == 1 && sInvAuxState.bit.bBpInTrace== 1)
        bTxBufTemp[2] = '1';
    else
        bTxBufTemp[2] = '0';

    // Bit4
    if( (sRecSystemFault.all & 0x3FFF)|| (sInvSystemFault.all & 0xFFFF))
        bTxBufTemp[3] = '1';
    else
        bTxBufTemp[3] = '0';

    // Bit3 : UPS type is On-line
  //  if(sWorkMode.bit.bSingleMode)
  //     bTxBufTemp[4] = '1';
 //   else
       bTxBufTemp[4] = '0';

    // Bit2
    if(sRecAuxState.bit.bBatChecking)
        bTxBufTemp[5] = '1';
    else
        bTxBufTemp[5] = '0';
     
    // Bit1  
    if((sRecOnOff.bit.bRecSumOnOff == 0) || (sInvOn.bit.bSumOnOff == 0))
       bTxBufTemp[6] = '1';
    else 
       bTxBufTemp[6] = '0';
    // Bit0
    if(!sSCISetCmd.bit.bBuzzSilence)
        bTxBufTemp[7] = '1';
    else
        bTxBufTemp[7] = '0';
    bTxBufTemp[8] = '\r';
    bTxBufTemp[9] = '\0';
    strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
    bTxLength[bSciNo]  = (unsigned char)strlen((const char *)bTxBuffer[bSciNo]);
}
/********************************************************************************
*   T Command                                                                   
********************************************************************************/
void sT(unsigned char bSciNo,const unsigned char *bCmdBuffer)
{
    bCmdBuffer =bCmdBuffer;
    bSciNo =bSciNo; 
    SCIBatCheckingTime = 10;
    sLogicState.bit.bSCIBatCheckingCtrl = 1;
}
/********************************************************************************
*   TL Command                                                                  
********************************************************************************/
void sTL(unsigned char bSciNo,const unsigned char *bCmdBuffer)
{
    bCmdBuffer =bCmdBuffer;
    bSciNo =bSciNo; 
    SCIBatCheckingTime = 0xffff;
	sLogicState.bit.bSCIBatCheckingCtrl = 1;
}
/********************************************************************************
*   Tn Command                                                                  
********************************************************************************/
void sTn(unsigned char bSciNo,const unsigned char *bCmdBuffer)
{
    unsigned char bTM;
    bCmdBuffer =bCmdBuffer;
    bSciNo =bSciNo; 
    if((*(bCmdBuffer+1) >='0')&&(*(bCmdBuffer+1) <='9')
      &&(*(bCmdBuffer+2) >='0')&&(*(bCmdBuffer+2) <='9'))
    {
        bTM =(*(bCmdBuffer+1)-'0')*10+ (*(bCmdBuffer+2)-'0');
        if(bTM <=99)
        {
            SCIBatCheckingTime=bTM*60;
	     sLogicState.bit.bSCIBatCheckingCtrl = 1;
        }
    }
     
}
/********************************************************************************
*   Q Command                                                                   
********************************************************************************/
void sQ(unsigned char bSciNo,const unsigned char *bCmdBuffer)
{
    bCmdBuffer =bCmdBuffer;
    bSciNo =bSciNo;
    if(sSCISetCmd.bit.bBuzzSilence)
        sSCISetCmd.bit.bBuzzSilence=0;
    else
        sSCISetCmd.bit.bBuzzSilence=1;    
}
/**********************************************************************
*   Shutdown Command for UPS
***********************************************************************/
void    sSxx(unsigned char bSciNo,const unsigned char *bCmdBuffer)
{
    unsigned int  wOffTimeTemp;
    bSciNo =bSciNo;
  //  if((bUpsMode == cFaultMode)) 
  //  {
  //      return;
  //  }

    if(bCmdBuffer[1] == '.')
        wOffTimeTemp = sbAsciiToX(&bCmdBuffer[2]) * 6;
    else
        wOffTimeTemp = sbAsciiToXX(&bCmdBuffer[1]) * 60;

    if((wOffTimeTemp < 12) || (wOffTimeTemp > 1800) ||
        (bCmdBuffer[2] > '9') || (bCmdBuffer[2] < '0'))
    {
        return; 
    }
   if((sInvRunState.bit.bBpInvSupply == 1)&&(sLogicState.bit.bSCIOnOffCtrl))
        wOffTimeTemp = 1;
    else if (sInvRunState.bit.bBpInvSupply == 2)
    {
        sLogicState.bit.bSCIOnOffCtrl=1;	
    }
    UPSTurnOffTime = wOffTimeTemp;
    UPSRestoreTime = 1;
}
/**********************************************************************
*   Shutdown and Reboot command
***********************************************************************/
void    sSxxRxxxx(unsigned char bSciNo,const unsigned char *bCmdBuffer)
{
    unsigned int  wOffTimeTemp;
    unsigned long int  dwOnTimeTemp;

  //  if((bUpsMode == cFaultMode)) 
  //  {
  //      return;
  //  }

    if(bCmdBuffer[1] == '.')
        wOffTimeTemp = sbAsciiToX(&bCmdBuffer[2]) * 6;
    else
        wOffTimeTemp = sbAsciiToXX(&bCmdBuffer[1]) * 60;

    dwOnTimeTemp = swAsciiToXXXX(&bCmdBuffer[4])*60;

    if((wOffTimeTemp < 12) || (wOffTimeTemp > 1800) ||
        (dwOnTimeTemp < 1) || (dwOnTimeTemp > 599940) ||  //5999940 =9999*60
        (bCmdBuffer[2] > '9') || (bCmdBuffer[2] < '0'))
    {
        return;
    }

    if((sInvRunState.bit.bBpInvSupply == 1)&&(sLogicState.bit.bSCIOnOffCtrl))
        wOffTimeTemp = 1;
    else if (sInvRunState.bit.bBpInvSupply == 2)
    {
        sLogicState.bit.bSCIOnOffCtrl=1;	
    }
    UPSTurnOffTime = wOffTimeTemp;
    UPSRestoreTime = dwOnTimeTemp;
    
}
/********************************************************************************
*   Cancel Shut Down Command                                            
********************************************************************************/
void    sC(unsigned char bSciNo,const unsigned char *bCmdBuffer)
{
    bSciNo= bSciNo;
    bCmdBuffer =bCmdBuffer;
	
    UPSTurnOffTime = 0;
    UPSRestoreTime = 0;  
}
/********************************************************************************
*   Cancel Test Command                                         
********************************************************************************/
void    sCT(unsigned char bSciNo,const unsigned char *bCmdBuffer)
{
    bSciNo= bSciNo;
    bCmdBuffer =bCmdBuffer;
    if(sRecAuxState.bit.bBatChecking )
    {
        sSCISetCmd.bit.bBatCheckingCanecl = 1;
	sLogicState.bit.bSCIBatCheckingCtrl=1;
    	}
    SCIBatCheckingTime = 0;
}
/********************************************************************************
*   I Command                                                                   
********************************************************************************/
void sI(unsigned char bSciNo,const unsigned char *bCmdBuffer)
{
   unsigned char   bTxBufTemp[16];
   bCmdBuffer =bCmdBuffer;
    bSciNo =bSciNo;
    bTxBuffer[bSciNo][0]='#';
    bTxBuffer[bSciNo][1]='\0';
       
    strcat((char *)bTxBuffer[bSciNo],(const char *)SCIFactoryName);
    strcat((char *)bTxBuffer[bSciNo]," ");
   // if(sWorkMode.bit.bRateCapacity==0)
 //       strcat((char *)bTxBuffer[bSciNo],bUpsModel1);
 //   else
    strcat((char *)bTxBuffer[bSciNo],(const char *)SCIModelName);
    strcat((char *)bTxBuffer[bSciNo]," ");
    
    strcat((char *)bTxBuffer[bSciNo],"B");
    sbNumToXXX(SoftVersion1&0x00FF, bTxBufTemp);
    strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
	
    strcat((char *)bTxBuffer[bSciNo],"D");
    sbNumToXX(SoftVersion2&0x00FF, bTxBufTemp);
    strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);

    bTxBufTemp[0] = (SoftVersion3&0x0F)+'0';
    bTxBufTemp[1] = ' ';
    bTxBufTemp[2] = ' ';
	
    bTxBufTemp[4] = '\r';
    strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
    strcat((char *)bTxBuffer[bSciNo],"\r");
    bTxLength[bSciNo]  = (unsigned char)strlen((const char *)bTxBuffer[bSciNo]);    
}

/********************************************************************************
*   F Command                                           
********************************************************************************/
void    sF(unsigned char bSciNo,const unsigned char *bCmdBuffer)
{
    unsigned char   bTxBufTemp[8];
    bSciNo= bSciNo;
    bCmdBuffer =bCmdBuffer;
    bTxBuffer[bSciNo][0]='\0';
    bTxBuffer[bSciNo][1]='\0';

    if(sWorkMode.bit.bRateCapacity)
        strcat((char *)bTxBuffer[bSciNo],"#220.0 045");
    else
	  strcat((char *)bTxBuffer[bSciNo],"#220.0 027");
    strcat((char *)bTxBuffer[bSciNo]," ");

    if(BatNum<=8)
    {
        sbNumToXXx((BatNum)*120,bTxBufTemp);
        strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
	 strcat((char *)bTxBuffer[bSciNo],"0");
    }
    else
    {
        sbNumToXXXx((BatNum)*120,bTxBufTemp);
        strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
    }
    strcat((char *)bTxBuffer[bSciNo]," 50.0");

    strcat((char *)bTxBuffer[bSciNo],"\r");
    bTxLength[bSciNo]  = (unsigned char)strlen((const char *)bTxBuffer[bSciNo]); 
  
}
/********************************************************************************
* Function :  						*
********************************************************************************/
void	sSetXXXXXXXX(unsigned char bSciNo,const unsigned char *bCmdBuffer)
{
    unsigned char i=0,bTemp=0;
    unsigned int  wObjAddr=0,wObjValue=0;
    bTxBuffer[bSciNo][0]='\0';
    bTxBuffer[bSciNo][1]='\0';
    for(i=3;i<=10;i++)
	{
		if((( bCmdBuffer[i]<'0' || bCmdBuffer[i]>'9' ) && (bCmdBuffer[i]<'A'|| bCmdBuffer[i]>'F')) || (bCmdBuffer[11]!='\r') )
		{
				strcat((char *)bTxBuffer[bSciNo],"NAK\r");
                            bTxLength[bSciNo]  = (unsigned char)strlen((const char *)bTxBuffer[bSciNo]);
				return;
		}	
	}
	for(i=3; i<=6; i++)
    {// XX XX
        if((bCmdBuffer[i]>='A') && (bCmdBuffer[i]<='F') )
		    bTemp=bCmdBuffer[i]-55;
		else 
			bTemp=bCmdBuffer[i]-'0';
					
		wObjAddr = wObjAddr<<4;
		wObjAddr += bTemp;						
	}
	for(i=7; i<=10; i++)
    {// XX XX
        if((bCmdBuffer[i]>='A') && (bCmdBuffer[i]<='F') )
		    bTemp=bCmdBuffer[i]-55;
		else 
			bTemp=bCmdBuffer[i]-'0';
					
		wObjValue = wObjValue<<4;
		wObjValue += bTemp;						
	}
    *((int16_t *)(wObjAddr+0x20000000)) = (int16_t)wObjValue;
    strcat((char *)bTxBuffer[bSciNo],"OK\r");
    bTxLength[bSciNo]  = (unsigned char)strlen((const char *)bTxBuffer[bSciNo]);
}
/********************************************************************************
* Function :                        *
********************************************************************************/
void    sGetXXXX(unsigned char bSciNo,const unsigned char *bCmdBuffer)
{
    unsigned long int  wObjAddr=0;
    unsigned char   i,bTemp;
    unsigned char   bDebugTxBuffer[8];
    bTxBuffer[bSciNo][0]='\0';
    bTxBuffer[bSciNo][1]='\0';
    for(i=3;i<=6;i++)
	{
		if((( bCmdBuffer[i]<'0' || bCmdBuffer[i]>'9' ) && (bCmdBuffer[i]<'A'|| bCmdBuffer[i]>'F')) || (bCmdBuffer[7]!='\r') )
		{
				strcat((char *)bTxBuffer[bSciNo],"NAK\r");
                            bTxLength[bSciNo]  = (unsigned char)strlen((const char *)bTxBuffer[bSciNo]);      
				return;
		}	
	}
	for(i=3; i<=6; i++)
    {// XX XX
        if((bCmdBuffer[i]>='A') && (bCmdBuffer[i]<='F') )
		    bTemp=bCmdBuffer[i]-55;
		else 
			bTemp=bCmdBuffer[i]-'0';
					
		wObjAddr = wObjAddr<<4;
		wObjAddr += bTemp;						
	}   
    wObjAddr=0x20000000+wObjAddr;	
    sbNumToXXXXX(*((unsigned int  *)wObjAddr),bDebugTxBuffer);       // 问题

    strcat((char *)bDebugTxBuffer," \r");
    strcat((char *)bTxBuffer[bSciNo],(char *)bDebugTxBuffer);
    bTxLength[bSciNo]  = (unsigned char)strlen((const char *)bTxBuffer[bSciNo]); 
}
/********************************************************************************
* Function :                        *
********************************************************************************/
void    sFCTXXXX(unsigned char bSciNo,const unsigned char *bCmdBuffer)
{
	unsigned char   i;
	unsigned char   bTxBufTemp[16];
	unsigned long int     dwTemp;
	bTxBufTemp[0]='\0';
	bTxBuffer[bSciNo][0]='\0';
	bTxBuffer[bSciNo][1]='\0';
      if((bCmdBuffer[3]=='1') &&(bCmdBuffer[19]=='\r'))   //设置公司名
      	{
      	    for(i=0;i<15;i++)
      	        SCIFactoryName[i]=bCmdBuffer[4+i];
	    SCIFactoryName[i] = '\0';	
      	    strcat((char *)bTxBufTemp,"OK\r");
	   // sI2CMainFlag.bit.bSCISetCmd=1;
      	}
	else   if((bCmdBuffer[3]=='2') &&(bCmdBuffer[14]=='\r'))    //设置机器名
	{
	     for(i=0;i<10;i++)
      	        SCIModelName[i]=bCmdBuffer[4+i];
	     SCIModelName[i] = '\0'; 
	     strcat((char *)bTxBufTemp,"OK\r");
	 //    sI2CMainFlag.bit.bSCISetCmd=1;
	}
	else   if((bCmdBuffer[3]=='3')&&(bCmdBuffer[4]>='0')&&(bCmdBuffer[5]>='0') &&(bCmdBuffer[6]>='0') 
		&&(bCmdBuffer[4]<='9')&&(bCmdBuffer[5]<='9')&&(bCmdBuffer[6]<='9') &&(bCmdBuffer[7]=='\r'))    //设置机器功率
	{
	     SCIUpsRating =  (unsigned char)swAsciiToXXX(&bCmdBuffer[4]);
	     strcat((char *)bTxBufTemp,"OK\r");
	    // sI2CMainFlag.bit.bSCISetCmd=1; 
	}
	else   if((bCmdBuffer[3]=='4') &&(bCmdBuffer[9]=='\r'))    //设置电容时间
	{
		dwTemp=sdwAsciiToXXXXX(&bCmdBuffer[4]);
		if( dwTemp!=c32UDataErr)
		{
			UpsRunTime =(unsigned long int  )(dwTemp/2); //UpsRunTime 为2小时增加1  
	              strcat((char *)bTxBufTemp,"OK\r");
	              //sI2CMainFlag.bit.bSCISetCmd=1;
		}
		else
		{
		     strcat((char *)bTxBufTemp,"NAK\r");
		}
	}
	else
	{
	     strcat((char *)bTxBufTemp,"NAK\r");
	}
	 
	strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
	 bTxLength[bSciNo]  = (unsigned char)strlen((const char *)bTxBuffer[bSciNo]); 
}
void sAdjustXX(unsigned char bSciNo,const unsigned char *bCmdBuffer)
{

       unsigned char	bIndex;
       unsigned short int wTemp; 
       unsigned char   bTxBufTemp[16];
	 bCmdBuffer =bCmdBuffer;
       bTxBuffer[bSciNo][0]='\0';
       bTxBuffer[bSciNo][1]='\0';
	bIndex = (unsigned char)sbAsciiToXX(&bCmdBuffer[3]);
	wTemp = (unsigned short int)swAsciiToXXXX(&bCmdBuffer[5]);
	if((bIndex <0x80)&&(wTemp>3891)&&(wTemp<4301))
	{
		switch(bIndex)
		{
		       //设置参数
			case 0x00:   //输入电压
				if((wTemp>3891)&&(wTemp<4301))
				{
				      VinARevise = wTemp;
				      sbNumToXXXX(VinARevise,bTxBufTemp);
				      strcat((char *)bTxBufTemp,"\r");
				      strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
				}
			break;
			case 0x01:  //逆变电压
			       if((wTemp>3891)&&(wTemp<4301))
				{
				      VInvRevise = wTemp;
				      sbNumToXXXX(VInvRevise,bTxBufTemp);
				      strcat((char *)bTxBufTemp,"\r");
				      strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
				}
			break;
			case 0x02:  //输出电压
			       if((wTemp>3891)&&(wTemp<4301))
				{
				      VOutRevise = wTemp;
				      sbNumToXXXX(VOutRevise,bTxBufTemp);
				      strcat((char *)bTxBufTemp,"\r");
				      strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
				}
			break;
			case 0x03:  //正母线电压
			       if((wTemp>3891)&&(wTemp<4301))
				{
				      VBusPRevise = wTemp;
				      sbNumToXXXX(VBusPRevise,bTxBufTemp);
				      strcat((char *)bTxBufTemp,"\r");
				      strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
				}
			break;
			case 0x04:  //负母线电压	
			       if((wTemp>3891)&&(wTemp<4301))
				{
				      VBusNRevise = wTemp;
				      sbNumToXXXX(VBusNRevise,bTxBufTemp);
				      strcat((char *)bTxBufTemp,"\r");
				      strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
				}	
			break;
			case 0x05:  //正组电池电压
			       if((wTemp>3891)&&(wTemp<4301))
				{
				      VBatPRevise = wTemp;
				      sbNumToXXXX(VBatPRevise,bTxBufTemp);
				      strcat((char *)bTxBufTemp,"\r");
				      strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
				}		
			break;
			case 0x06:  //负组电池电压
			       if((wTemp>3891)&&(wTemp<4301))
				{
				      VBatNRevise = wTemp;
				      sbNumToXXXX(VBatNRevise,bTxBufTemp);
				      strcat((char *)bTxBufTemp,"\r");
				      strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
				}				
			break;
			case 0x07:  //正组充电电压
			       if((wTemp>3891)&&(wTemp<4301))
				{
				      VChgPRevise = wTemp;
				      sbNumToXXXX(VChgPRevise,bTxBufTemp);
				      strcat((char *)bTxBufTemp,"\r");
				      strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
				}			
			break;
			case 0x08:  //负组充电电压
			       if((wTemp>3891)&&(wTemp<4301))
				{
				      VChgNRevise = wTemp;
				      sbNumToXXXX(VChgNRevise,bTxBufTemp);
				      strcat((char *)bTxBufTemp,"\r");
				      strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
				}				
			break; 
			case 0x09:  //直流分量
			       if((wTemp>3891)&&(wTemp<4301))
				{
				      VInvDcRevise = wTemp;
				      sbNumToXXXX(VInvDcRevise,bTxBufTemp);
				      strcat((char *)bTxBufTemp,"\r");
				      strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
				}				
			break;
                     case 0x40:  //保存参数
		       if((wTemp<=4096))
	       	{
				//sI2CMainFlag.bit.bSCISetCmd=1;
				sbNumToXXXX(wTemp,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
	       	}
			else
			{
				strcat((char *)bTxBuffer[bSciNo],"NAK\r");
			}
			break;
			 //读取参数
			case 0x20:   //输入电压
				sbNumToXXXX(VinARevise,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
			break;
			case 0x21:  //逆变电压
			       sbNumToXXXX(VInvRevise,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
			break;
			case 0x22:  //输出电压
			       sbNumToXXXX(VOutRevise,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);		
			break;
			case 0x23:  //正母线电压
			       sbNumToXXXX(VBusPRevise,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);		
			break;
			case 0x24:  //负母线电压
			       sbNumToXXXX(VBusNRevise,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);		
			break;
			case 0x25:  //正组电池电压
			       sbNumToXXXX(VBatPRevise,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);		
			break;
			case 0x26:  //负组电池电压
			       sbNumToXXXX(VBatNRevise,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);		
			break;
			case 0x27:  //正组充电电压
			       sbNumToXXXX(VChgPRevise,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);		
			break;
			case 0x28:  //负组充电电压
			       sbNumToXXXX(VChgNRevise,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);		
			break; 
			case 0x29:  //直流分量
			       sbNumToXXXX(VInvDcRevise,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);		
			break;
			default:
				strcat((char *)bTxBuffer[bSciNo],"NAK\r");			
			break;
		}
	}
	else
	{
		strcat((char *)bTxBuffer[bSciNo],"NAK\r");
	}
       bTxLength[bSciNo]  = (unsigned char)strlen((const char *)bTxBuffer[bSciNo]); 
}
void sSaveXX(unsigned char bSciNo,const unsigned char *bCmdBuffer)
{

       unsigned char	bIndex;
       unsigned short int wTemp;
       unsigned char   bTxBufTemp[16];
	bCmdBuffer =bCmdBuffer;
       bTxBuffer[bSciNo][0]='\0';
       bTxBuffer[bSciNo][1]='\0';   
	bIndex = (unsigned char)sbAsciiToXX(&bCmdBuffer[3]);
	wTemp = (unsigned char)swAsciiToXXX(&bCmdBuffer[5]);
	switch(bIndex)
	{
	       //设置参数
		case 0x00:   //工作模式
			if(wTemp<=2)
			{
			       if(wTemp==2)
				{
					sWorkMode.bit.bSingleMode=0;
					sWorkMode.bit.bRuningMode=0;
					sWorkMode.bit.bParallelMode=1;
				}
				else if(wTemp==1)
				{
					sWorkMode.bit.bSingleMode=3;
					sWorkMode.bit.bRuningMode=1;
					sWorkMode.bit.bParallelMode=0;
				}
				else if(wTemp==0)
				{
				 	sWorkMode.bit.bSingleMode=0;
					sWorkMode.bit.bRuningMode=0;
					sWorkMode.bit.bParallelMode=0;
				}
				sbNumToXXX(wTemp,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
			}
			else
			{
				strcat((char *)bTxBuffer[bSciNo],"NAK\r");
			}
		break;
		case 0x01:  //并机ID
		       if(wTemp<99)
	       	{
		       	SCISetId = wTemp;
		       	sbNumToXXX(SCISetId,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);		
	       	}
			else
			{
				strcat((char *)bTxBuffer[bSciNo],"NAK\r");
			}
		break;
		case 0x02:  //输出电压等级
		       if((wTemp==220)||(wTemp==230)||(wTemp==240))
	       	{
	       	       if((10*(sWorkMode.bit.bOutVolt)+220)!=wTemp)
				   	sInvOn.bit.bLCDSet = 1;
				if(wTemp==220)
					sWorkMode.bit.bOutVolt  =0;
				else if(wTemp==230)
					sWorkMode.bit.bOutVolt  =1;
				else if(wTemp==240)
					sWorkMode.bit.bOutVolt  =2;
				if((sWorkMode.bit.bOutVolt ==2)&&(SCISetBpVoltUpProtectPoint>276))
					SCISetBpVoltUpProtectPoint = 276; //15;
				if((sWorkMode.bit.bOutVolt ==1)&&(SCISetBpVoltUpProtectPoint>276))
					SCISetBpVoltUpProtectPoint = 276;//20;			
				 sbNumToXXX(10*(sWorkMode.bit.bOutVolt)+220,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);	
	       	}
			else
			{
				strcat((char *)bTxBuffer[bSciNo],"NAK\r");
			}
		break;
		case 0x03:  //输出频率等级
		       if((wTemp==50)||(wTemp==60))
	       	{
	       	       if((10*(sWorkMode.bit.bOutFreq)+50)!=wTemp)
				  	sInvOn.bit.bLCDSet = 1;
				if(wTemp==50)
					sWorkMode.bit.bOutFreq  =0;
				else 
					sWorkMode.bit.bOutFreq  =1;
				 sbNumToXXX(10*(sWorkMode.bit.bOutFreq)+50,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);	
	       	}
			else
			{
				strcat((char *)bTxBuffer[bSciNo],"NAK\r");
			}
		break;
              case 0x04:  //eod电压设置
                     if((wTemp==175)||(wTemp==180))
	       	{
				SCISetBatEODVolt =wTemp; 
				sbNumToXXX(SCISetBatEODVolt,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);	
	       	}
			else
			{
				strcat((char *)bTxBuffer[bSciNo],"NAK\r");
			}
              break;
		case 0x05:  //并机总台数
		       if((wTemp<20))
	       	{
				ParaSumNum =wTemp; 
				sbNumToXXX(ParaSumNum,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);	
	       	}
			else
			{
				strcat((char *)bTxBuffer[bSciNo],"NAK\r");
			}
		break;
		case 0x06:  //并机冗余台数
		       if((wTemp<20)&&(wTemp<=ParaSumNum))
	       	{
				ParaRedundanceNum =wTemp; 
				sbNumToXXX(ParaRedundanceNum,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);	
	       	}
			else
			{
				strcat((char *)bTxBuffer[bSciNo],"NAK\r");
			}
		break;
		case 0x07:  //旁路频率跟踪范围
		        if((wTemp==1)||(wTemp==2)||(wTemp==4)||(wTemp==5)||(wTemp==10)||(wTemp==11))
	       	{
				SCISetBpFreqTracePoint =wTemp; 
				sbNumToXXX(SCISetBpFreqTracePoint,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);	
	       	}
			else
			{
				strcat((char *)bTxBuffer[bSciNo],"NAK\r");
			}
		break;
		case 0x08:  //旁路电压保护上限	
                     if((wTemp>=220)&&(wTemp<=281))
	       	{
				SCISetBpVoltUpProtectPoint =wTemp; 
				sbNumToXXX(SCISetBpVoltUpProtectPoint,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);	
	       	}
			else
			{
				strcat((char *)bTxBuffer[bSciNo],"NAK\r");
			}
		break; 
		case 0x09:  //旁路电压保护下限
		       if((wTemp>=120)&&(wTemp<=192))
	       	{
				SCISetBpVoltDnProtectPoint =wTemp; 
				sbNumToXXX(SCISetBpVoltDnProtectPoint,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);	
	       	}
			else
			{
				strcat((char *)bTxBuffer[bSciNo],"NAK\r");
			}
		break;
		case 0x0A:  //电池节数
		        if(wTemp==2 || wTemp==3 || wTemp==4)
	       	{
				SCISetBatNum = wTemp; 
				sbNumToXXX(SCISetBatNum,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);	
	       	}
			else
			{
				strcat((char *)bTxBuffer[bSciNo],"NAK\r");
			}
		break; 
		case 0x0B:  //电池并联组数
		       if((wTemp<99))
	       	{
				SCISetBatParaNum =wTemp; 
				sbNumToXXX(SCISetBatParaNum,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);	
	       	}
			else
			{
				strcat((char *)bTxBuffer[bSciNo],"NAK\r");
			}
		break; 
		case 0x0C:  //电池容量
		       if((wTemp<=200))
	       	{
				SetBatSingleCapacity =wTemp; 
				sbNumToXXX(SetBatSingleCapacity,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);	
	       	}
			else
			{
				strcat((char *)bTxBuffer[bSciNo],"NAK\r");
			}
		break; 
		case 0x0D:  //浮充基准电压
		       if((wTemp<=230))
	       	{
				SCISetBatFloatChrgNorm =wTemp; 
				sbNumToXXX(SCISetBatFloatChrgNorm,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);	
	       	}
			else
			{
				strcat((char *)bTxBuffer[bSciNo],"NAK\r");
			}
		break; 
		case 0x0E:  //均充电压上限电压
		       if((wTemp<=235))
	       	{
				SCISetBatAvgChgMaxVolt =wTemp; 
				sbNumToXXX(SCISetBatAvgChgMaxVolt,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);	
	       	}
			else
			{
				strcat((char *)bTxBuffer[bSciNo],"NAK\r");
			}
		break; 
		case 0x0f://逆变微调SetInvVoltInching
		       if((wTemp<=5))
	       	{
				SCISetInvVoltInching =wTemp*10; 
				sbNumToXXX(SCISetInvVoltInching/10,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);	
	       	}
			else
			{
				strcat((char *)bTxBuffer[bSciNo],"NAK\r");
			}
		break;  // 
		case  0x10://最大充电电流 SCISetChargerMaxCur
		       if((wTemp>=5)&&(wTemp<=300))
	       	{
				SCISetChargerMaxCur =wTemp*10; 
				sbNumToXXX(SCISetChargerMaxCur/10,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);	
	       	}
			else
			{
				strcat((char *)bTxBuffer[bSciNo],"NAK\r");
			}
		break;
		case 0x30:  //保存参数
		       if((wTemp<=255))
	       	{
				//sI2CMainFlag.bit.bSCISetCmd=1;
				sbNumToXXXX(wTemp,bTxBufTemp);
				strcat((char *)bTxBufTemp,"\r");
				strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
	       	}
			else
			{
				strcat((char *)bTxBuffer[bSciNo],"NAK\r");
			}
		break; 

              //读取参数
		case 0x40:   //工作模式
		       if(sWorkMode.bit.bParallelMode==1)
			     wTemp=2;
		       else if(sWorkMode.bit.bSingleMode==3)
			     wTemp=1;
		       else
			      wTemp=0;
			sbNumToXXX(wTemp,bTxBufTemp);
			strcat((char *)bTxBufTemp,"\r");
			strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
		break;
		case 0x41:  //并机ID
	              sbNumToXXX(SCISetId,bTxBufTemp);
			strcat((char *)bTxBufTemp,"\r");
			strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);		
		break;
		case 0x42:  //输出电压等级
	              sbNumToXXX(10*(sWorkMode.bit.bOutVolt)+220,bTxBufTemp);
			strcat((char *)bTxBufTemp,"\r");
			strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);				
		break;
		case 0x43:  //输出频率等级
	              sbNumToXXX(10*(sWorkMode.bit.bOutFreq)+50,bTxBufTemp);
			strcat((char *)bTxBufTemp,"\r");
			strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);				
		break;
		case 0x44:  //eod电压设置
	              sbNumToXXX(SCISetBatEODVolt,bTxBufTemp);
			strcat((char *)bTxBufTemp,"\r");
			strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);				
		break;
		case 0x45:  //并机总台数
	              sbNumToXXX(ParaSumNum,bTxBufTemp);
			strcat((char *)bTxBufTemp,"\r");
			strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);				
		break;
		case 0x46:  //并机冗余台数
	              sbNumToXXX(ParaRedundanceNum,bTxBufTemp);
			strcat((char *)bTxBufTemp,"\r");
			strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);				
		break;
		case 0x47:  //旁路频率跟踪范围
	              sbNumToXXX(SCISetBpFreqTracePoint,bTxBufTemp);
			strcat((char *)bTxBufTemp,"\r");
			strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);				
		break;
		case 0x48:  //旁路电压保护上限
	              sbNumToXXX(SCISetBpVoltUpProtectPoint,bTxBufTemp);
			strcat((char *)bTxBufTemp,"\r");
			strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);				
		break; 
		case 0x49:  //旁路电压保护下限
	              sbNumToXXX(SCISetBpVoltDnProtectPoint,bTxBufTemp);
			strcat((char *)bTxBufTemp,"\r");
			strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);				
		break;
		case 0x4A:  //电池节数
	              sbNumToXXX(SCISetBatNum,bTxBufTemp);
			strcat((char *)bTxBufTemp,"\r");
			strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);				
		break; 
		case 0x4B:  //电池并联组数
	              sbNumToXXX(SCISetBatParaNum,bTxBufTemp);
			strcat((char *)bTxBufTemp,"\r");
			strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);				
		break; 
		case 0x4C:  //电池容量
		        sbNumToXXX(SetBatSingleCapacity,bTxBufTemp);
			strcat((char *)bTxBufTemp,"\r");
			strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);			
		break; 		
		case 0x4D:  //浮充电压基准
		        sbNumToXXX(SCISetBatFloatChrgNorm,bTxBufTemp);
			strcat((char *)bTxBufTemp,"\r");
			strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);			
		break; 	 
		case 0x4E:  //均充电压上限
		        sbNumToXXX(SCISetBatAvgChgMaxVolt,bTxBufTemp);
			strcat((char *)bTxBufTemp,"\r");
			strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);			
		break;
		case 0x4F:  //逆变微调电压
			 sbNumToXXX(abs(SCISetInvVoltInching)/10,bTxBufTemp);
			strcat((char *)bTxBufTemp,"\r");
			strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);	
		break;
		case 0x50: //充电电流SCISetChargerMaxCur
		        sbNumToXXX(abs(SCISetChargerMaxCur)/10,bTxBufTemp);
			strcat((char *)bTxBufTemp,"\r");
			strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);	
		break;
		default:
			//strcat((char *)bTxBuffer[bSciNo],"NAK\r");			
		break;
	}
	bTxLength[bSciNo]  = (unsigned char)strlen((const char *)bTxBuffer[bSciNo]); 
}
/********************************************************************************
* Function :                        *
********************************************************************************/
void    sGetUpsInf(unsigned char bSciNo,const unsigned char *bCmdBuffer)
{
    unsigned int Temp1,Temp2;
    unsigned char   bTxBufTemp[16];
    bCmdBuffer =bCmdBuffer;

    bTxBuffer[bSciNo][0]='(';
    bTxBuffer[bSciNo][1]='\0';
    // 1. Input R voltage
    sbNumToXXXx(VinARmsF.DW.HWord,bTxBufTemp);
    strcat((char *)bTxBufTemp," ");
    strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
    
    // 2. output voltage 
    Temp1 = VOutRmsF.DW.HWord;
	if(Temp1 <= 800)
		Temp1 = 0;
	Temp2 = (((uint32_t )VOutPutVoltFactor * Temp1)>>12);
	if(SCIOutputRate==20)   //  2:1
	{
	    Temp2 = Temp2>>1;
	}
	else if(SCIOutputRate==18)   // 1.8:1
	{
	    Temp2 = Temp2*10/18;
	} 
    sbNumToXXXx(Temp2,bTxBufTemp);
    strcat((char *)bTxBufTemp," ");
    strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);

    // 3. Inv voltage 
    sbNumToXXXx(((unsigned long int)VOutPutVoltFactor * VInvRmsF.DW.HWord)>>12,bTxBufTemp);
    strcat((char *)bTxBufTemp," ");
    strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);

   // 4. pBat voltage : fixed format XXX.X
    if(sBatState.bit.bBatOffline == 0)
        sbNumToXXXx( VbatPFH.DW.HWord,bTxBufTemp);
    else
	sbNumToXXXx( 0,bTxBufTemp);	
    strcat((char *)bTxBufTemp," ");
    strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);

   // 5. NBat voltage : fixed format XXX.X
    if(sBatState.bit.bBatOffline == 0)
        sbNumToXXXx( 0,bTxBufTemp);
    else
	sbNumToXXXx( 0,bTxBufTemp);	
    strcat((char *)bTxBufTemp," ");
    strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);	
	
    // 6. Input freq
    if(sRecAuxState.bit.bNoMains == 0)
        sbNumToXXx((unsigned int)(VinFreq / 10),bTxBufTemp);
    else
	sbNumToXXx(0,bTxBufTemp);
    strcat((char *)bTxBufTemp," ");
    strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);
    
    //7. 负载 : fixed format XX.X
    sbNumToXXX(((unsigned long int)LoadPercent*100)>>12,bTxBufTemp);       
    strcat((char *)bTxBufTemp," ");
    strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);

    // 8. UPS internal Temp voltage
    sbNumToXXx( TempPFCFH*10,bTxBufTemp);
    strcat((char *)bTxBufTemp," ");
    strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);

	
   // 9. pBat voltage : fixed format XXX.X
    sbNumToXXXx( VoltBUSPFH.DW.HWord,bTxBufTemp);
    strcat((char *)bTxBufTemp," ");
    strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);

   // 10. NBat voltage : fixed format XXX.X
    sbNumToXXXx( VoltBUSNFH.DW.HWord,bTxBufTemp);
    strcat((char *)bTxBufTemp,"\r");
    strcat((char *)bTxBuffer[bSciNo],(char *)bTxBufTemp);	
    bTxLength[bSciNo]  = (unsigned char)strlen((const char *)bTxBuffer[bSciNo]);
}
void    sDACXXXXXXXXX(unsigned char bSciNo,const unsigned char *bCmdBuffer)
{
	unsigned char i=0,bTemp=0;
       unsigned int  wObjAddr=0,wObjOffset=0,wObjShiftR=0,wObjShiftL=0;
       bTxBuffer[bSciNo][0]='\0';
       bTxBuffer[bSciNo][1]='\0';
	for(i=3;i<=11;i++)
	{
		if((( bCmdBuffer[i]<'0' || bCmdBuffer[i]>'9' ) && (bCmdBuffer[i]<'A'|| bCmdBuffer[i]>'F')) || (bCmdBuffer[13]!='\r') )
		{
				strcat((char *)bTxBuffer[bSciNo],"NAK\r");
                            bTxLength[bSciNo]  = (unsigned char)strlen((const char *)bTxBuffer[bSciNo]);
				return;
		}	
	}
	if(((bCmdBuffer[11]>='A') && (bCmdBuffer[11]<='F') )&&((bCmdBuffer[12]>='A') && (bCmdBuffer[12]<='F') ))
	{
	      strcat((char *)bTxBuffer[bSciNo],"NAK\r");
		bTxLength[bSciNo]  = (unsigned char)strlen((const char *)bTxBuffer[bSciNo]);
		return;
	}
	//基准地址
	for(i=3; i<=6; i++)
    {// XX XX
        if((bCmdBuffer[i]>='A') && (bCmdBuffer[i]<='F') )
		    bTemp=bCmdBuffer[i]-55;
		else 
			bTemp=bCmdBuffer[i]-'0';
					
		wObjAddr = wObjAddr<<4;
		wObjAddr += bTemp;						
	}
	//偏移值
	for(i=7; i<=10; i++)
       {// XX XX
        if((bCmdBuffer[i]>='A') && (bCmdBuffer[i]<='F') )
		    bTemp=bCmdBuffer[i]-55;
		else 
			bTemp=bCmdBuffer[i]-'0';
					
		wObjOffset = wObjOffset<<4;
		wObjOffset += bTemp;						
	}
	//右移位值
	for(i=11; i<=11; i++)
      {// X
         if((bCmdBuffer[i]>='A') && (bCmdBuffer[i]<='F') )
		    bTemp=bCmdBuffer[i]-55;
		else 
			bTemp=bCmdBuffer[i]-'0';
					
		wObjShiftR = wObjShiftR<<4;
		wObjShiftR += bTemp;						
     }
     //左移位值
	for(i=12; i<=12; i++)
      {// X
         if((bCmdBuffer[i]>='A') && (bCmdBuffer[i]<='F') )
		    bTemp=bCmdBuffer[i]-55;
		else 
			bTemp=bCmdBuffer[i]-'0';
					
		wObjShiftL = wObjShiftL<<4;
		wObjShiftL += bTemp;						
     } 
 //   *((unsigned int *)(wObjAddr+0x20000000)) = wObjValue;

    if(strncmp("DAO",(char*)bCmdBuffer,3)==0)
    {
	    DacPoint =((unsigned short int *)(wObjAddr+0x20000000)) ; 
	    DacOffset = wObjOffset;
	    DacShiftR=wObjShiftR;
	    DacShiftL = wObjShiftL;
    }
    else
    {
	    DacPoint1 =((unsigned short int *)(wObjAddr+0x20000000)) ; 
	    DacOffset1 = wObjOffset;
	    DacShiftR1=wObjShiftR;
	    DacShiftL1 = wObjShiftL;
    }

	
    strcat((char *)bTxBuffer[bSciNo],"OK\r");
    bTxLength[bSciNo]  = (unsigned char)strlen((const char *)bTxBuffer[bSciNo]);
}
void sFlashFirmvare(unsigned char bSciNo,const unsigned char *bCmdBuffer)
{
       unsigned long int i;
	        uwFlashUpdateFlag=0xAA55;
          
		bTxBuffer[bSciNo][0]=0x04;
		bTxBuffer[bSciNo][1]=0x55;
		bTxBuffer[bSciNo][2]=0xaa;
		bTxBuffer[bSciNo][3]=0x04^0x55^0xaa;
	//	sSpiIODataOutput.bit.ReCtrl =0;
	//	IPRG_IO_SPI_OUTPUT();	WLM
	       for(i=0 ;i<4; i++)
	       {
	           //  ScibRegs.SCITXBUF = bTxBuffer[bSciNo][i] & 0xFF;
	           //  while(ScibRegs.SCICTL2.bit.TXRDY == 0) {;}
	       }
		for(i=0;i<80000;i++)
		{
		//	__ASM volatile ("   NOP");  //等待发送数据完成
		//	__ASM volatile ("   NOP");
		}
            //  asm("    MOV SP,#0");
            //  asm("    LB 0x3F7FF6");	
}
////////////////////////////////////////////////////////////////////////////////////////////////
