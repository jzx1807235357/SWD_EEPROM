#include "clk.h"

uint8_t PLL_N = 0;	//PLL_N默认为0
uint8_t PLL_M = 3;	//PLL_M默认为3

CLK_T CLK_RAM =
{
	0x4010,
	0x1FF,
	0x8,
	0x8,
	0x4,
	0x28,
	0x1,
	0x1,
	0x1,
	0x103f
};

void delay_nop(void)
{
	__nop();__nop();__nop();__nop();__nop();
	__nop();__nop();__nop();__nop();__nop();
	__nop();__nop();__nop();__nop();__nop();
	__nop();__nop();__nop();__nop();__nop();
	__nop();__nop();__nop();__nop();__nop();
	__nop();__nop();__nop();__nop();__nop();
	__nop();__nop();__nop();__nop();__nop();
	__nop();__nop();__nop();__nop();__nop();
	__nop();__nop();__nop();__nop();__nop();
	__nop();__nop();__nop();__nop();__nop();
	__nop();__nop();__nop();__nop();__nop();
	__nop();__nop();__nop();__nop();__nop();
	__nop();__nop();__nop();__nop();__nop();
	__nop();__nop();__nop();__nop();__nop();
	__nop();__nop();__nop();__nop();__nop();
	__nop();__nop();__nop();__nop();__nop();
	__nop();__nop();__nop();__nop();__nop();
	__nop();__nop();__nop();__nop();__nop();
	__nop();__nop();__nop();__nop();__nop();
	__nop();__nop();__nop();__nop();__nop();
	__nop();__nop();__nop();__nop();__nop();
	__nop();__nop();__nop();__nop();__nop();	
}	

void CLK_Enable(uint32_t clksrc)
{
	//CLK_RAM.CR0 |= clksrc;
	//CLK->CR0 = CLK_RAM.CR0;
	CLK->CR0 |= clksrc;
}

void CLK_Disable(uint32_t clksrc)
{
//	CLK_RAM.CR0 &= ~clksrc;
//	CLK->CR0 = CLK_RAM.CR0;
	CLK->CR0 &= ~clksrc;
}

//void CLK_Switch_To_PLL(void)
//{
//	vu16 i;
//	
//	delay_nop();
//	CLK_RAM.CR0 &=~BIT0;
//	CLK->CR0 = CLK_RAM.CR0;
//	CLK->CR0 = CLK_RAM.CR0;
//	delay_nop();
//	__WFE();
//	delay_nop();
//	__WFE();
//	delay_nop();
//}

//void CLK_Switch_To_32K(void)
//{
//	vu16 i;
//	
//	delay_nop();
//	CLK_RAM.CR0 |=BIT0;
//	CLK->CR0 = CLK_RAM.CR0;
//	CLK->CR0 = CLK_RAM.CR0;
//	delay_nop();
//	__WFE();
//	delay_nop();
//}

//系统时钟fsys = Fpll / (PLL_M+1)
void CLK_Switch_PLL_16M(void)
{
	delay_nop();
	*(vu16*)(0x10000000ul) |=BIT0;
	*(vu16*)(0x10000000ul) |=BIT0;
	delay_nop();
	__WFE();
	delay_nop();
//	*(vu32*)(0x04000018ul)=0;
//	*(vu32*)(0x04000018ul)=0;	
	delay_nop();	
	*(vu32*)(0x0400001Cul)=3;
	*(vu32*)(0x0400001Cul)=3;
	delay_nop();
	*(vu16*)(0x10000000ul) &=~BIT0;
	*(vu16*)(0x10000000ul) &=~BIT0;
	delay_nop();
	__WFE();
	delay_nop();
	__WFE();
	delay_nop();
}

void CLK_Switch_PLL_32M(void)
{
	delay_nop();
	*(vu16*)(0x10000000ul) |=BIT0;
	*(vu16*)(0x10000000ul) |=BIT0;
	delay_nop();
	__WFE();
	delay_nop();
//	*(vu32*)(0x04000018ul)=0;
//	*(vu32*)(0x04000018ul)=0;	
	delay_nop();	
	*(vu32*)(0x0400001Cul)=1;
	*(vu32*)(0x0400001Cul)=1;
	delay_nop();
	*(vu16*)(0x10000000ul) &=~BIT0;
	*(vu16*)(0x10000000ul) &=~BIT0;
	delay_nop();
	__WFE();
	delay_nop();
	__WFE();
	delay_nop();
}


uint32_t CLK_Get_Fsys(void)
{
	vu32 Fpll;
	vu32 freq;	
	
	switch(PLL_N)
	{
		case 0:
			Fpll = 64000000;
			break;
		
		case 1:
			Fpll = 96000000;
			break;
		
		case 2:
			Fpll = 12800000;
			break;
		
		default:
			while(1);//!!!!!!!!!!!!!!!!
	}
	freq = Fpll / (PLL_M + 1);
	
	return freq;
}

uint32_t CLK_Get_SIO_Freq(void)
{
	vu32 freq;
	
	freq = CLK_Get_Fsys() / ((uint8_t)CLK_RAM.SPI_DIV);
	
	return freq;
}

uint32_t CLK_Get_PWM_Freq(void)
{
	vu32 freq;
	
	freq = CLK_Get_Fsys() / ((uint16_t)CLK_RAM.PWM_DIV);			//62.5K
	
	return freq;
}

uint32_t CLK_Get_SOUND_Freq(void)
{
	vu32 freq;
	
	freq = CLK_Get_Fsys() / ((uint8_t)CLK_RAM.SOUND_DIV);
	
	return freq;
}

uint32_t CLK_Get_APB_Freq(void)
{
	vu32 freq;
	
	freq = CLK_Get_Fsys() / ((uint8_t)CLK_RAM.APB_DIV);
	
	return freq;
}

uint32_t CLK_Get_TIMER_Freq(void)
{
	vu32 freq;
	
	freq = CLK_Get_Fsys() / ((uint8_t)CLK_RAM.TIM_DIV);
	
	return freq;
}

uint32_t CLK_Get_LCD_Freq(void)
{
	vu32 freq;
	
	freq = CLK_Get_Fsys() / ((uint8_t)CLK_RAM.LCD_DIV);
	
	return freq;
}

uint32_t CLK_Get_AHB_Freq(void)
{
	vu32 freq;
	
	freq = CLK_Get_Fsys() / ((uint8_t)CLK_RAM.AHB_DIV);
	
	return freq;
}

uint32_t CLK_Get_ChargePump_Freq(void)
{
	vu32 freq;
	
	freq = CLK_Get_Fsys() / ((uint8_t)CLK_RAM.CP_DIV);
	
	return freq;
}


void CLK_SPI_Div(uint8_t div)
{
	switch(div)
	{
		case 0x02:
		CLK->SPI_DIV=1<<1;
		break;
		case 0x04:			
		CLK->SPI_DIV=1<<2;
		break;
		case 0x08:
		CLK->SPI_DIV=1<<3;
		break;
  }
}
