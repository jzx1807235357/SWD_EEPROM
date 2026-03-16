/******************************************************************************
 * @file     system_Nano1X2Series.c
 * @version  V1.00
 * $Revision: 6 $
 * $Date: 13/12/16 4:27p $
 * @brief    Nano1X2 series system clock init code and assert handler
 *
 * @note
 * Copyright (C) 2013 Nuvoton Technology Corp. All rights reserved.
*****************************************************************************/

#include <stdint.h>
#include "cw3802.h"

/*----------------------------------------------------------------------------
  Clock Variable definitions
 *----------------------------------------------------------------------------*/

#define PLLCLOCK		(uint32_t)(16000000)
 
uint32_t SystemCoreClock  = PLLCLOCK;              /*!< System Clock Frequency (Core Clock) */
uint32_t CyclesPerUs      = (PLLCLOCK / 1000000);  		/*!< Cycles per micro second */

/**
  * @brief  This function is used to update the variable SystemCoreClock
  *   and must be called whenever the core clock is changed.
  * @param  None.
  * @retval None.
  */

void SystemCoreClockUpdate (void)
{
	SystemCoreClock  = CLK_Get_Fsys();
	CLK_RAM.SPI_DIV = CLK->SPI_DIV = 0x02;
	CLK_RAM.SOUND_DIV = CLK->SOUND_DIV = 0x02;
	CLK_RAM.PWM_DIV = CLK->PWM_DIV = 0x04;
	CLK_RAM.APB_DIV = CLK->APB_DIV = 0x04;
}

void SystemInit (void)
{

}

#if USE_ASSERT

/**
 * @brief      Assert Error Message
 *
 * @param[in]  file  the source file name
 * @param[in]  line  line number
 *
 * @return     None
 *
 * @details    The function prints the source file name and line number where
 *             the ASSERT_PARAM() error occurs, and then stops in an infinite loop.
 */
void AssertError(uint8_t *file, uint32_t line)
{

    // printf("[%s] line %d : wrong parameters.\r\n", file, line);

    /* Infinite loop */
    while(1) ;
}
#endif

/*** (C) COPYRIGHT 2013 Nuvoton Technology Corp. ***/
