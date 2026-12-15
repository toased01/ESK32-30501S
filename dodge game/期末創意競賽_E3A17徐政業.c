/*********************************************************************************************************
 * @file    IP/Example/main.c
 * @version $Rev:: 1         $
 * @date    $Date:: 2019-07-22 #$
 * @brief   Main program.
 *************************************************************************************************************/
 
/* Includes ------------------------------------------------------------------------------------------------*/
#include "ht32.h"
#define T500US_count 24000 //24000/48M=500us
#define T200US_count 14400


vu32 t500us, t500ms;
vu8  t500us_flag, t500ms_flag;
/* Settings ------------------------------------------------------------------------------------------------*/
/* Private types -------------------------------------------------------------------------------------------*/
/* Private constants ---------------------------------------------------------------------------------------*/
/* Private function prototypes -----------------------------------------------------------------------------*/
void CKCU_Configuration(void);
void GPIO_Configuration(void);

static void Delay(u32 count);

/*********************************************************************************************************//**
  * @brief  Configure the GPIO ports.
  * @retval None
  ***********************************************************************************************************/
void GPIO_Configuration(void)
{
  //Configure PB0-7 pins as output direction for LEDs

	GPIO_DirectionConfig(HT_GPIOB, GPIO_PIN_0, GPIO_DIR_OUT);
	GPIO_DirectionConfig(HT_GPIOB, GPIO_PIN_1, GPIO_DIR_OUT);
	GPIO_DirectionConfig(HT_GPIOB, GPIO_PIN_2, GPIO_DIR_OUT);
	GPIO_DirectionConfig(HT_GPIOB, GPIO_PIN_3, GPIO_DIR_OUT);
	GPIO_DirectionConfig(HT_GPIOB, GPIO_PIN_4, GPIO_DIR_OUT);
	GPIO_DirectionConfig(HT_GPIOB, GPIO_PIN_5, GPIO_DIR_OUT);
	GPIO_DirectionConfig(HT_GPIOB, GPIO_PIN_6, GPIO_DIR_OUT);
	GPIO_DirectionConfig(HT_GPIOB, GPIO_PIN_7, GPIO_DIR_OUT);
	GPIO_DirectionConfig(HT_GPIOC, GPIO_PIN_0, GPIO_DIR_OUT);
	GPIO_DirectionConfig(HT_GPIOD, GPIO_PIN_0, GPIO_DIR_OUT);
	GPIO_DirectionConfig(HT_GPIOD, GPIO_PIN_1, GPIO_DIR_OUT);
	GPIO_DirectionConfig(HT_GPIOD, GPIO_PIN_2, GPIO_DIR_OUT);	

	GPIO_DirectionConfig(HT_GPIOC, GPIO_PIN_8 , GPIO_DIR_IN);
	GPIO_DirectionConfig(HT_GPIOC, GPIO_PIN_9 , GPIO_DIR_IN);
	

	GPIO_PullResistorConfig(HT_GPIOC, GPIO_PIN_8 , GPIO_PR_UP);
	GPIO_PullResistorConfig(HT_GPIOC, GPIO_PIN_9 , GPIO_PR_UP);
		
		
	GPIO_InputConfig(HT_GPIOC, GPIO_PIN_8 , ENABLE);
	GPIO_InputConfig(HT_GPIOC, GPIO_PIN_9 , ENABLE);

}
/*
void Initialize()
{
  // initialize parameters for time counting
  t500ms=0;
  t500ms_flag=RESET;
 }
 
void NVIC_Configuration(void)
{
    NVIC_EnableIRQ(BFTM0_IRQn);
}

void BFTM0_Configuration()
{
    BFTM_SetCompare(HT_BFTM0,T500US_count);
    
//    BFTM_SetCompare(HT_BFTM0, SystemCoreClock/10 * 5);
    BFTM_SetCounter(HT_BFTM0, 0);
    BFTM_IntConfig(HT_BFTM0, ENABLE);
    BFTM_EnaCmd(HT_BFTM0, ENABLE);	
}
*/
//--------------------------------------------------------------
//LCD??????
void wlcm_data(u16 I) 
{
   GPIO_WriteOutData(HT_GPIOB, I);
	 printf("Data= %c\r\n", I);
   GPIO_SetOutBits(HT_GPIOD, GPIO_PIN_0);
	 GPIO_ClearOutBits(HT_GPIOD, GPIO_PIN_1);
   GPIO_SetOutBits(HT_GPIOD, GPIO_PIN_2);
	 Delay(7000);
	 GPIO_ClearOutBits(HT_GPIOD, GPIO_PIN_2);
}
//--------------------------------------------
// LCD??????
void wlcm_command(u16 I)
{
   GPIO_WriteOutData(HT_GPIOB, I);
	 printf("Command= %x\r\n", I);
   GPIO_ClearOutBits(HT_GPIOD, GPIO_PIN_0);
	 GPIO_ClearOutBits(HT_GPIOD, GPIO_PIN_1);
   GPIO_SetOutBits(HT_GPIOD, GPIO_PIN_2);
	 Delay(7000);
	 GPIO_ClearOutBits(HT_GPIOD, GPIO_PIN_2); 
   
}
//-----------------------------------------------
//20*2 LCD????
void lcm_initial()
{
   wlcm_command(0x38);//0011 1000B;8bits,2 rows, 5x7 dots
   Delay(2500);
   wlcm_command(0x0E);//0000 1100B;LCD ON, ?? OFF
   Delay(2500);
   wlcm_command(0x06);//0000 0110B;??????????1?
   Delay(2500);
   wlcm_command(0x01);//0000 0001B;??LCD
   Delay(2500);
   wlcm_command(0x02);//0000 0001B;??LCD
   Delay(2500);
}
//---------------------------------------------
char data1[4][20]={"                    ",
                   "                    ",
                   "                    ",
                   "                    "};
void lcm_display_11()
{
     u8 i;
	   wlcm_command(0x80);  
	   Delay(50000);
	   for ( i=0; i<sizeof(data1[0])-1; i++ )
	   {
			 wlcm_data(data1[0][i]);
			 Delay(800000);
		 }
	   wlcm_command(0xC0);  
	   Delay(50000);
	   for ( i=0; i<sizeof(data1[1])-1; i++ )
	   {
			 wlcm_data(data1[1][i]);
			 Delay(800000);
		 }
		 wlcm_command(0x94);  
	   Delay(50000);
	   for ( i=0; i<sizeof(data1[2])-1; i++ )
	   {
			 wlcm_data(data1[2][i]);
			 Delay(800000);
		 }
		 wlcm_command(0xD4);  
	   Delay(50000);
	   for ( i=0; i<sizeof(data1[3])-1; i++ )
	   {
			 wlcm_data(data1[3][i]);
			 Delay(800000);
		 }
}
//---------------------------------------------
void lcm_display_12()
{

	  wlcm_command(0xC6);  

	  Delay(14000);
	  wlcm_data('R');
		wlcm_data('u');
  	wlcm_data('n');
  	wlcm_data('!');
    wlcm_data(' ');
    wlcm_data('O');
    wlcm_data('!');//Run! O!
	
	  wlcm_command(0x96);
    wlcm_data('P');
    wlcm_data('r');
    wlcm_data('e');
    wlcm_data('s');
    wlcm_data('s');
    wlcm_data(' ');
    wlcm_data('a');
    wlcm_data('n');
    wlcm_data('y');
    wlcm_data(' ');
    wlcm_data('b');
	  wlcm_data('u');
  	wlcm_data('t');
		wlcm_data('t');
		wlcm_data('o');
		wlcm_data('n');//Press any button
}

void lcm_display_13()
{

	  wlcm_command(0xC6);  

	  Delay(14000);
	  wlcm_data('G');
		wlcm_data('a');
  	wlcm_data('m');
  	wlcm_data('e');
    wlcm_data(' ');
    wlcm_data('O');
    wlcm_data('v');
	  wlcm_data('e');
    wlcm_data('r');
	  wlcm_data('!');//Game Over!
}

void voice(int t1,int t2,u8 t3)
{
	u8 j;
	for (j=0; j<t3; j++)
	   {
		   GPIO_ClearOutBits(HT_GPIOC, GPIO_PIN_0);
		   Delay(t1);
		   GPIO_SetOutBits(HT_GPIOC, GPIO_PIN_0);
		    Delay(t2);
	   }
}
//const u8 number[16]={0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,0x88,0x83,0xc6,0xa1,0x86,0x8e}; 

/*********************************************************************************************************//**
  * @brief  Main program.
  * @retval None
  ***********************************************************************************************************/
int main(void) {
	
//    Initialize();
  CKCU_Configuration();
  GPIO_Configuration();
  RETARGET_Configuration();
  lcm_initial();
	u8 l=3;
	u8 flag=1;
	u8 j,k;
	char sc[10]={'0','1','2','3','4','5','6','7','8','9'};
	int score=0;
	
	while(GPIO_ReadInBit(HT_GPIOC, GPIO_PIN_8)!=0&&GPIO_ReadInBit(HT_GPIOC, GPIO_PIN_9)!=0)
	{	
	lcm_display_12();
	};
	
	while(flag==1)
	{
		u8 i=18;
		
		voice(30000,50000,50);
		for(j=0;j<=3;j++)
		{
			for(k=0;k<=7;k++)
			{
			 data1[j][k]=' ';
			}
		}
    wlcm_command(0x01);
		
		data1[l][6]='O';
		
		//score
		data1[0][8]='S';
		data1[0][9]='c';
		data1[0][10]='o';
		data1[0][11]='r';
		data1[0][12]='e';
		data1[0][13]=':';
		data1[0][14]=sc[score/1000];
		data1[0][15]=sc[score%1000/100];
		data1[0][16]=sc[score%1000%100/10];
		data1[0][17]=sc[score%1000%100%10];
		
		while((i-5)>1)
    {
			if(l<3&&GPIO_ReadInBit(HT_GPIOC, GPIO_PIN_9)==0)
			{
				data1[l][6]=' ';
				l+=1;
				data1[l][6]='O';
				voice(20000,20000,50);
			}//down
			
      if(l>1&&GPIO_ReadInBit(HT_GPIOC, GPIO_PIN_8)==0)
			{
				data1[l][6]=' ';
				l-=1;
				data1[l][6]='O';
				voice(20000,20000,50);
			}//up
			
			//line1
      if(data1[1][i-1]!='O')				
			   data1[1][i-1]=' ';
			
			if(data1[1][i-2]=='O')
				voice(50000,40000,50);
			data1[1][i-2]='>';
			
			//line2
			if(data1[2][i+1]!='O')
			   data1[2][i+1]=' ';
			
			if(data1[2][i]=='O')
				voice(50000,40000,50);
			data1[2][i]='=';
			
			if(data1[2][i-1]!='O')
			   data1[2][i-1]=' ';
			
			if(data1[2][i-2]!='O')
			   data1[2][i-2]=' ';
			
			if(data1[2][i-3]!='O')
			   data1[2][i-3]=' ';
			
			if(data1[2][i-4]!='O')
			   data1[2][i-4]=' ';
			
			if(data1[2][i-5]=='O')
				voice(50000,40000,50);
			data1[2][i-5]='=';
			
			//line3
			if(data1[3][i+1]!='O')
			   data1[3][i+1]=' ';
			
			if(data1[3][i-3]=='O')
				voice(50000,40000,50);
			data1[3][i-3]='+';
			
			if(data1[3][i-2]=='O')
				voice(50000,40000,50);
			data1[3][i-2]='+';
			
		  if(data1[3][i-1]=='O')
				voice(50000,40000,50);
			data1[3][i-1]='-';
			
		  lcm_display_11();
		  Delay(10);
			i--;

			if(data1[l][6]!='O')
				flag=0;
		}
		
	 score+=100;
	}
	
	voice(100000,100000,100);
	wlcm_command(0x01);
	lcm_display_13();
	wlcm_command(0x0C);
}//end main
	

/*********************************************************************************************************//**
  * @brief  Configure the system clocks.
  * @retval None
  ***********************************************************************************************************/
void CKCU_Configuration(void)
{
  CKCU_PeripClockConfig_TypeDef CKCUClock = {{ 0 }};
	
  CKCUClock.Bit.PDMA       = 0;
  CKCUClock.Bit.USBD       = 0;
  CKCUClock.Bit.CKREF      = 0;
  CKCUClock.Bit.EBI        = 0;
  CKCUClock.Bit.CRC        = 0;
  CKCUClock.Bit.PA         = 0;
  CKCUClock.Bit.PB         = 1;
  CKCUClock.Bit.PC         = 1;
  CKCUClock.Bit.PD         = 1;
  CKCUClock.Bit.I2C0       = 0;
  CKCUClock.Bit.I2C1       = 0;
  CKCUClock.Bit.SPI0       = 0;
  CKCUClock.Bit.SPI1       = 0;
  CKCUClock.Bit.USART0     = 0;
  CKCUClock.Bit.USART1     = 0;
  CKCUClock.Bit.UART0      = 0;
  CKCUClock.Bit.UART1      = 0;
  CKCUClock.Bit.AFIO       = 0;
  CKCUClock.Bit.EXTI       = 0;
  CKCUClock.Bit.SCI0       = 0;
  CKCUClock.Bit.SCI1       = 0;
  CKCUClock.Bit.I2S        = 0;
  CKCUClock.Bit.MCTM0      = 0;
  CKCUClock.Bit.WDT        = 0;
  CKCUClock.Bit.BKP        = 0;
  CKCUClock.Bit.GPTM0      = 0;
  CKCUClock.Bit.GPTM1      = 0;
  CKCUClock.Bit.BFTM0      = 0;
  CKCUClock.Bit.BFTM1      = 0;
  CKCUClock.Bit.CMP        = 0;
  CKCUClock.Bit.ADC        = 0;
  CKCUClock.Bit.SCTM0      = 0;
  CKCUClock.Bit.SCTM1      = 0;
  CKCUClock.Bit.SCTM2      = 0;
  CKCUClock.Bit.SCTM3      = 0;
  CKCU_PeripClockConfig(CKCUClock, ENABLE);
}

/* Private functions ---------------------------------------------------------------------------------------*/
/*********************************************************************************************************
  * @brief  delay function
  * @param  count: delay count for loop
  * @retval None
  ***********************************************************************************************************/
static void Delay(u32 count)
{
  while(count--)
  {
    __NOP(); // Prevent delay loop be optimized
  }
}
