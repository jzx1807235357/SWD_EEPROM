#ifndef _TIMER_H_
#define _TIMER_H_

#include "cw3802.h"

typedef struct _TIMER_InitStruct
{
	uint8_t  run_mode;
    uint32_t load_counter;
} TIMER_InitStruct;

enum
{
	TIMER_MODE_FREERUN,
	TIMER_MODE_DOWNCOUNT,
};

uint8_t Timer_GetIntFlag(TIMER_T *timer);
uint8_t Timer_ClearIntFlag(TIMER_T *timer);
uint32_t Timer_Get_CV(TIMER_T *timer);
void Timer_SetLC(TIMER_T *timer, uint32_t load_counter);
void Timer_StructInit(TIMER_T *timer, TIMER_InitStruct *TIMER_Init);
void Timer_DisableInt(TIMER_T *timer);
void Timer_EnableInt(TIMER_T *timer);
void Timer_Disable(TIMER_T *timer);
void Timer_Enable(TIMER_T *timer);

#endif



