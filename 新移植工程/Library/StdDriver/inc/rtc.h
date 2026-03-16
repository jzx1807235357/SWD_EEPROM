#ifndef _RTC_H_
#define _RTC_H_

#include "cw3802.h"

typedef struct
{
    uint32_t load_counter;
    uint32_t match_counter;
	  uint8_t  wrap_en;
} RTC_Initstruct;

uint32_t RTC_GetIntFlag(void);
uint32_t RTC_ClearIntFlag(void);
void RTC_EnableInt(void);
void RTC_DisableInt(void);
void RTC_Enable(void);
void RTC_Disable(void);
void RTC_StructInit(RTC_Initstruct *Initstruct);
void RTC_SetCLR(uint32_t load_counter);
void RTC_SetCMR(uint32_t match_counter);
uint32_t RTC_Get_CLR(void);
uint32_t RTC_Get_CMR(void);
uint32_t RTC_Get_CCVR(void);

#endif
