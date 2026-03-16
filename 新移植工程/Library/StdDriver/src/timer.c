#include "timer.h"

void Timer_Enable(TIMER_T *timer)
{
    timer->CR |= TIMER_CR_ENABLE_Msk;
}

void Timer_Disable(TIMER_T *timer)
{
    timer->CR &= ~TIMER_CR_ENABLE_Msk;
}

void Timer_EnableInt(TIMER_T *timer)
{
    Timer_ClearIntFlag(timer);
    timer->CR &= ~TIMER_CR_INT_MASK_Msk;
    if(timer == TIMER0)
    {
        NVIC_EnableIRQ(TIMER0_IRQn);
    }
    else
    {
        NVIC_EnableIRQ(TIMER1_IRQn);
    }
}

void Timer_DisableInt(TIMER_T *timer)
{
    Timer_ClearIntFlag(timer);
    timer->CR |= TIMER_CR_INT_MASK_Msk;
    if(timer == TIMER0)
    {
        NVIC_DisableIRQ(TIMER0_IRQn);
    }
    else
    {
        NVIC_DisableIRQ(TIMER1_IRQn);
    }
}

uint8_t Timer_GetIntFlag(TIMER_T *timer)
{
    return timer->IS;
}

uint8_t Timer_ClearIntFlag(TIMER_T *timer)
{
    return timer->EOI;
}

void Timer_StructInit(TIMER_T *timer, TIMER_InitStruct *Initstruct)
{
    timer->CR &= ~TIMER_CR_ENABLE_Msk;

	if(Initstruct->run_mode == TIMER_MODE_DOWNCOUNT)
	{
		timer->CR |=TIMER_CR_TIMER_MODE_Msk;
	}
	else
	{
		timer->CR &=~TIMER_CR_TIMER_MODE_Msk;
	}
    //timer->CR |= TIMER_CR_ENABLE_Msk;
    timer->LC = Initstruct->load_counter;
}

void Timer_SetLC(TIMER_T *timer, uint32_t load_counter)
{
    timer->LC = load_counter;
}

uint32_t Timer_Get_CV(TIMER_T *timer)
{
    return timer->CV;
}
