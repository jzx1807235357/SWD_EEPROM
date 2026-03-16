#include "wdt.h"

static void delay(uint32_t t)
{
	while(t--)
	{
		__nop();
	}
}

uint32_t WDT_GetIntFlag(void)
{
	vu32 r;
	r = WDT->STAT;
	delay(128);
    return r;
}

uint32_t WDT_ClearIntFlag(void)
{
	vu32 r;
    while(WDT->STAT)
	{
		r = WDT->EOI;
		delay(128);
	}
	delay(128);
	return 0;
}

void WDT_EnableInt(void)
{
    NVIC_EnableIRQ(WDT_IRQn);
    WDT->CCR |= WDT_CCR_IEN_Msk;
	delay(128);
}

void WDT_DisableInt(void)
{
    NVIC_DisableIRQ(WDT_IRQn);
    WDT->CCR &= ~WDT_CCR_IEN_Msk;
	delay(128);
}

void WDT_Enable(void)
{
	WDT->CCR |=BIT2;
	delay(128);
}

void WDT_Disable(void)
{
	WDT->CCR &=~BIT2;
	delay(128);
}

void WDT_StructInit(WDT_Initstruct *Initstruct)
{
	delay(128);
    WDT->CLR = Initstruct->load_counter;
	delay(128);
    WDT->CMR = Initstruct->match_counter;
	delay(128);
	if(Initstruct->wrap_en)
	{
		WDT->CCR |=BIT3;
	}
	else
	{
		WDT->CCR &=~BIT3;
	}
	delay(128);
	if(Initstruct->reset_en)
	{
		CLK->CR1 = 0x303f;
	}
	else
	{
		CLK->CR1 = 0x103f;
	}
}

void WDT_SetCLR(uint32_t load_counter)
{
    WDT->CLR = load_counter;
	delay(128);
}

void WDT_SetCMR(uint32_t match_counter)
{
    WDT->CMR = match_counter;
	delay(128);
}

uint32_t WDT_Get_CMR(void)
{
	vu32 r;
	
	r = WDT->CMR;
	delay(128);
	return r;
}

uint32_t WDT_Get_CLR(void)
{
	vu32 r;
	
	r = WDT->CLR;
	delay(128);
	return r;
}

uint32_t WDT_Get_CCVR(void)
{
	vu32 r;
	
	r = WDT->CCVR;
	delay(128);
    return r;
}
