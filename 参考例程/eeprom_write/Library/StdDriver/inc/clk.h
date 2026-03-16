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

void CLK_Enable(uint32_t clksrc);
void CLK_Disable(uint32_t clksrc);

#endif
