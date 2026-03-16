#include "rtc.h"

static void delay(uint32_t t)
{
	while(t--)
	{
		__nop();
	}
}

uint32_t RTC_GetIntFlag(void)
{
	vu32 r;
	r = RTC->STAT;
	delay(128);
    return r;
}

uint32_t RTC_ClearIntFlag(void)
{
	vu32 r;
    while(RTC->STAT)
	{
		r = RTC->EOI;
		delay(128);
	}
	delay(128);
	return 0;
}

void RTC_EnableInt(void)
{
    NVIC_EnableIRQ(RTC_IRQn);
    RTC->CCR |= RTC_CCR_IEN_Msk;
	  delay(128);
}

void RTC_DisableInt(void)
{
    NVIC_DisableIRQ(RTC_IRQn);
    RTC->CCR &= ~RTC_CCR_IEN_Msk;
	  delay(128);
}

void RTC_Enable(void)
{
	RTC->CCR |=BIT2;
	delay(128);
}

void RTC_Disable(void)
{
	RTC->CCR &=~BIT2;
	delay(128);
}

void RTC_StructInit(RTC_Initstruct *Initstruct)
{
    RTC->CLR = Initstruct->load_counter;
	delay(128);
    RTC->CMR = Initstruct->match_counter;
	delay(128);
	if(Initstruct->wrap_en)
	{
		RTC->CCR |=BIT3;
	}
	else
	{
		RTC->CCR &=~BIT3;
	}
	delay(128);
}

void RTC_SetCLR(uint32_t load_counter)
{
    RTC->CLR = load_counter;
	delay(128);
}

void RTC_SetCMR(uint32_t match_counter)
{
    RTC->CMR = match_counter;
	delay(128);
}

uint32_t RTC_Get_CMR(void)
{
	vu32 r;
	
	r = RTC->CMR;
	delay(128);
	return r;
}

uint32_t RTC_Get_CLR(void)
{
	vu32 r;
	
	r = RTC->CLR;
	delay(128);
	return r;
}

uint32_t RTC_Get_CCVR(void)
{
	vu32 r;
	
	r = RTC->CCVR;
	delay(128);
    return r;
}
