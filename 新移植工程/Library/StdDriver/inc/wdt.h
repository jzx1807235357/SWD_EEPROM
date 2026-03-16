#ifndef _WDT_H_
#define _WDT_H_

#include "cw3802.h"

typedef struct 
{
    uint32_t load_counter;
    uint32_t match_counter;
	uint8_t  wrap_en;	
	uint8_t  reset_en;
} WDT_Initstruct;

uint32_t WDT_GetIntFlag(void);
uint32_t WDT_ClearIntFlag(void);
void WDT_EnableInt(void);
void WDT_DisableInt(void);
void WDT_Enable(void);
void WDT_Disable(void);
void WDT_StructInit(WDT_Initstruct *WDT_Init);
void WDT_SetCLR(uint32_t load_counter);
void WDT_SetCMR(uint32_t match_counter);
uint32_t WDT_Get_CCVR(void);

#endif

