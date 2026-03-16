#ifndef _CLK_H_
#define _CLK_H_

#include "cw3802.h"

#define CLK_PLL			(uint32_t)0x00000001
#define CLK_PWM			(uint32_t)0x00000002
#define CLK_LCD			(uint32_t)0x00000004
#define CLK_TIM			(uint32_t)0x00000008
#define CLK_APB			(uint32_t)0x00000010
#define CLK_CP			(uint32_t)0x00000020
#define CLK_ADC			(uint32_t)0x00000080
#define CLK_SPI			(uint32_t)0x00000100
#define CLK_I2C			(uint32_t)0x00000200
#define CLK_UART		(uint32_t)0x00000400
#define CLK_USB			(uint32_t)0x00000800
#define CLK_RTC			(uint32_t)0x00001000
#define CLK_WDT			(uint32_t)0x00002000
#define CLK_HSE			(uint32_t)0x00004000
#define CLK_SOUND		(uint32_t)0x00008000

enum CLK_PLL_FREQ
{
	PLL_16M = 0,
	PLL_32M,
};

extern uint8_t PLL_N;
extern uint8_t PLL_M;
extern CLK_T CLK_RAM;

extern void CLK_Enable(uint32_t clksrc);
extern void CLK_Disable(uint32_t clksrc);
extern void CLK_Switch_PLL_16M(void);
extern void CLK_Switch_PLL_32M(void);
extern uint32_t CLK_Get_Fsys(void);
extern uint32_t CLK_Get_SIO_Freq(void);
extern uint32_t CLK_Get_PWM_Freq(void);
extern uint32_t CLK_Get_SOUND_Freq(void);
extern uint32_t CLK_Get_APB_Freq(void);
extern uint32_t CLK_Get_TIMER_Freq(void);
extern uint32_t CLK_Get_LCD_Freq(void);
extern uint32_t CLK_Get_AHB_Freq(void);
extern uint32_t CLK_Get_ChargePump_Freq(void);

void CLK_SPI_Div(uint8_t div);
#endif
