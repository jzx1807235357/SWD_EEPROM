#include "clk.h"

void CLK_Enable(uint32_t clksrc)
{
	CLK->CR0 |= clksrc;
}

void CLK_Disable(uint32_t clksrc)
{
	CLK->CR0 &= ~clksrc;
}
