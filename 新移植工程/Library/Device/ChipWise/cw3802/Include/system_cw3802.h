/**************************************************************************//**
 * @file     system_Nano1X2Series.h
 * @version  V1.00
 * $Revision: 5 $
 * $Date: 13/12/16 4:27p $
 * @brief    Nano1X2 series system clock definition file
 *
 * @note
 * Copyright (C) 2013 Nuvoton Technology Corp. All rights reserved.
*****************************************************************************/


#ifndef __SYSTEM_NANO1X2SERIES_H__
#define __SYSTEM_NANO1X2SERIES_H__

#ifdef __cplusplus
extern "C" {
#endif


    /*----------------------------------------------------------------------------
      Define SYSCLK
     *----------------------------------------------------------------------------*/

    extern uint32_t SystemCoreClock;        /*!< System Clock Frequency (Core Clock) */
    extern uint32_t CyclesPerUs;            /*!< Cycles per micro second */

    /**
     * Update SystemCoreClock variable
     *
     * @param  None
     * @return None
     *
     * @brief  Updates the SystemCoreClock with current core Clock
     *         retrieved from CPU registers.
     */

    extern void SystemCoreClockUpdate (void);
    extern uint32_t SysGet_PLLClockFreq(void);

#ifdef __cplusplus
}
#endif

#endif  //__SYSTEM_NANO1X2SERIES_H__


/*** (C) COPYRIGHT 2013 Nuvoton Technology Corp. ***/
