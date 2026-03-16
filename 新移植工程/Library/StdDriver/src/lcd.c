#include "lcd.h"

void LCD_SetPixel(uint32_t u32Com, uint32_t u32Seg, uint32_t u32OnFlag)
{
    int32_t memnum = u32Seg / 4;
    int32_t seg_shift = 8 * (u32Seg - (4 * memnum));

		if(u32Com>=4||u32Seg>=38)
		{
			return;
		}
    if(u32OnFlag)
    {
		  (*(vu32*)(0x02000008 + (memnum *4))) |= (1 << u32Com) << seg_shift;
    }
    else
    {
		  (*((vu32*)(((0x02000008) + (memnum * 4))))) &= ~((1<< u32Com) << seg_shift);
    }
}

void LCD_SetAllPixels(uint32_t u32OnOff)
{
    uint8_t i;
    if(u32OnOff)
    {
        for(i = 0; i < 36; i++)
        {
           *(((uint32_t *)&LCD->MEM_0) + i) = 0xffffffffUL;
        }
    }
    else
    {
        for(i = 0; i < 36; i++)
        {
            *(((uint32_t *)&LCD->MEM_0) + i) = 0;
        }   
    }
}

void LCD_SetAllPixels_Hardware(uint32_t u32OnOff)
{
    if(u32OnOff)
    {
        LCD->DISPCTL |= LCD_DISPCTL_DISP_ALL_ON_Msk;
				LCD->DISPCTL &= ~LCD_DISPCTL_DISP_ALL_OFF_Msk;
    }
    else
    {
				LCD->DISPCTL &= ~LCD_DISPCTL_DISP_ALL_ON_Msk;
        LCD->DISPCTL |= LCD_DISPCTL_DISP_ALL_OFF_Msk;
    }
}

uint32_t LCD_EnableFrameCounter(uint32_t u32Count)
{
    uint32_t div = 1;   // default prediv == LCD_FCPRESC_DIV1

    LCD->FCR = 0x00;
    LCD->FCSTS |= LCD_FCSTS_FCSTS_Msk;  // clear fcsts flag

    //if(u32Count == 0) return 0;

    if(u32Count > 0x3F)
    {
        // top value max. 63 = 0x3F
        div = u32Count / 64;

        if(div > 4)
        {
            div = 8;
            LCD->FCR = LCD->FCR & ~LCD_FCR_PRESCL_Msk | LCD_FCPRESC_DIV8;
        }
        else if(div > 2)
        {
            div = 4;
            LCD->FCR = LCD->FCR & ~LCD_FCR_PRESCL_Msk | LCD_FCPRESC_DIV4;
        }
        else if(div > 1)
        {
            div = 2;
            LCD->FCR = LCD->FCR & ~LCD_FCR_PRESCL_Msk | LCD_FCPRESC_DIV2;
        }
        else
        {
            div = 1;
            LCD->FCR = LCD->FCR & ~LCD_FCR_PRESCL_Msk | LCD_FCPRESC_DIV1;
        }

        u32Count = (u32Count + (div / 2)) / div;
    }
    else
    {
        div = 1;
        LCD->FCR = LCD->FCR & ~LCD_FCR_PRESCL_Msk | LCD_FCPRESC_DIV1;
    }

    LCD->FCR = LCD->FCR & ~LCD_FCR_FCV_Msk | (u32Count << LCD_FCR_FCV_Pos);

    u32Count = u32Count * div;

    LCD->FCR |= LCD_FCR_FCEN_Msk;       // enable LCD frame count

    return u32Count;
}

void LCD_DisableFrameCounter(void)
{
    LCD->FCR = 0x00;        // disable LCD frame count

    if( LCD->FCSTS & LCD_FCSTS_FCSTS_Msk)   // clear status flag
    {
		LCD->FCSTS |= LCD_FCSTS_FCSTS_Msk;
	}
}

void LCD_DisplayON(void)
{
  LCD->DISPCTL|=LCD_CTL_DIS_Msk;
}

void LCD_StructInit(LCD_InitStrcut *Initstruct)
{
	LCD->CTL &= ~LCD_CTL_EN_Msk;
	
    switch(Initstruct->ComNum)
    {
    case LCD_MUX_4X36:
        LCD->DISPCTL = (LCD->DISPCTL & (~LCD_DISPCTL_LCD_MODE_Msk)) | ((LCD_MUX_4X36) << LCD_DISPCTL_LCD_MODE_Pos);
        break;

    case LCD_MUX_6X34:
        LCD->DISPCTL = (LCD->DISPCTL & (~LCD_DISPCTL_LCD_MODE_Msk)) | ((LCD_MUX_6X34) << LCD_DISPCTL_LCD_MODE_Pos);
        break;

    case LCD_MUX_8X32:
        LCD->DISPCTL = (LCD->DISPCTL & (~LCD_DISPCTL_LCD_MODE_Msk));
        break;
    }
    LCD->CTL = (LCD->CTL & (~LCD_CTL_DUTY_SET_Msk)) | Initstruct->Duty;
    switch(Initstruct->BiasLevel)
    {
    case LCD_BIAS_STATIC:
        LCD->DISPCTL = (LCD->DISPCTL & (~LCD_DISPCTL_BIAS_SEL_Msk));
        break;

    case LCD_BIAS_HALF:
        LCD->DISPCTL = (LCD->DISPCTL & (~LCD_DISPCTL_BIAS_SEL_Msk)) | (LCD_BIAS_HALF << LCD_DISPCTL_BIAS_SEL_Pos);
        break;

    case LCD_BIAS_THIRD:
        LCD->DISPCTL = (LCD->DISPCTL & (~LCD_DISPCTL_BIAS_SEL_Msk)) | (LCD_BIAS_THIRD << LCD_DISPCTL_BIAS_SEL_Pos);
        break;

    case LCD_BIAS_FOUR:
        LCD->DISPCTL = (LCD->DISPCTL & (~LCD_DISPCTL_BIAS_SEL_Msk)) | (LCD_BIAS_FOUR << LCD_DISPCTL_BIAS_SEL_Pos);
        break;
    }
    LCD->DISPCTL = (LCD->DISPCTL & (~LCD_DISPCTL_CPUMP_VOL_SET_Msk)) | (Initstruct->DrivingVol << LCD_DISPCTL_CPUMP_VOL_SET_Pos);
    LCD->DISPCTL &= ~(BIT14 | BIT15);
}

void LCD_Disable(void)
{
	LCD_EnableIntReq(LCD_POWERDOWN_INT_REQ);
	while(!(LCD->FCSTS & LCD_FCSTS_PDSTS_Msk));
	LCD->CTL &= ~LCD_CTL_EN_Msk;
}

void LCD_Enable(void)
{
    LCD->CTL |= LCD_CTL_EN_Msk;
}

uint32_t LCD_EnableBlink(uint32_t u32ms)
{
	LCD_EnableFrameCounter(u32ms);
    /* Enable Blink LCD */
    LCD->CTL |= LCD_CTL_BLINK_Msk;

    return u32ms;
}

void LCD_DisableBlink(void)
{
    /* Disable Blink LCD */
    LCD->CTL &= ~LCD_CTL_BLINK_Msk;

    /* Disable frame count */
    LCD->FCR = 0x00;        // disable LCD frame count

    if( LCD->FCSTS & LCD_FCSTS_FCSTS_Msk)   // clear status flag
        LCD->FCSTS |= LCD_FCSTS_FCSTS_Msk;
}

void LCD_EnableInt(uint32_t IntSrc)
{
    if((IntSrc & LCD_FRAMECOUNT_INT) == LCD_FRAMECOUNT_INT )
    {
        LCD->FCR |= LCD_FCR_FCINTEN_Msk;
		NVIC_EnableIRQ(LCD_FRAMECNT_IRQn);
    }

    if((IntSrc & LCD_POWERDOWN_INT) == LCD_POWERDOWN_INT )
    {
        LCD->CTL |= LCD_CTL_PDINT_EN_Msk;
		NVIC_EnableIRQ(LCD_PWRDR_IRQn);
    }

    if((IntSrc & LCD_WAKEUP_INT) == LCD_WAKEUP_INT )
    {
        LCD->CTL |= LCD_CTL_WKINT_EN_Msk;
		NVIC_EnableIRQ(LCD_WKPD_IRQn);
    }
}

void LCD_DisableInt(uint32_t IntSrc)
{
    if((IntSrc & LCD_FRAMECOUNT_INT) == LCD_FRAMECOUNT_INT )
    {
        LCD->FCR &= ~LCD_FCR_FCEN_Msk;
        LCD->FCSTS |= LCD_FCSTS_FCSTS_Msk;
		NVIC_DisableIRQ(LCD_FRAMECNT_IRQn);
    }

    if((IntSrc & LCD_POWERDOWN_INT) == LCD_POWERDOWN_INT )
    {
        LCD->CTL &= ~LCD_CTL_PDINT_EN_Msk;
        LCD->FCSTS |= LCD_FCSTS_PDSTS_Msk;
		    NVIC_DisableIRQ(LCD_PWRDR_IRQn);
    }
}

void LCD_EnableIntReq(uint32_t IntSrc)
{
    if((IntSrc & LCD_POWERDOWN_INT_REQ) == LCD_POWERDOWN_INT_REQ )
    {
        LCD->CTL |= LCD_CTL_PDREQ_EN_Msk;
        LCD->FCSTS |= LCD_FCSTS_PDSTS_Msk;
    }

    if((IntSrc & LCD_WAKEUP_INT_REQ) == LCD_WAKEUP_INT_REQ )
    {
        LCD->CTL |= LCD_CTL_WKREQ_EN_Msk;
        LCD->FCSTS |= LCD_FCSTS_WKSTS_Msk;
    }
}

void LCD_DisableIntReq(uint32_t IntSrc)
{
    if((IntSrc & LCD_POWERDOWN_INT_REQ) == LCD_POWERDOWN_INT_REQ )
    {
        LCD->CTL &= ~LCD_CTL_PDREQ_EN_Msk;
        LCD->FCSTS |= LCD_FCSTS_PDSTS_Msk;
    }

    if((IntSrc & LCD_WAKEUP_INT_REQ) == LCD_WAKEUP_INT_REQ )
    {
        LCD->CTL &= ~LCD_CTL_WKREQ_EN_Msk;
        LCD->FCSTS |= LCD_FCSTS_WKSTS_Msk;
    }
}

void LCD_EnableCP(void)             //使能CHARGE_PUMP
{
   LCD->DISPCTL|=LCD_DISPCTL_CPUMP_EN_Msk;
}
void LCD_DisableCP(void)
{
   LCD->DISPCTL&=~LCD_DISPCTL_CPUMP_EN_Msk;
}

void  VLCD_EnableSetVolt(void)   //函数需要优化
{
   //VLCD->VLCD_CTL=0x07000A;
	*(vu32*)(0x04000030ul)=0x020002;
}
void  VLCD_DisableSetVolt(void)
{
   VLCD->VLCD_CTL&=~VLCD_ENSET_Msk;
}
void VLCD_SetVolt(void)
{
    VLCD->VLCD_CTL&=~VLCD_SETVOLUT8_Msk;
	  VLCD->VLCD_CTL&=~VLCD_SETVOLUT9_Msk;
	  VLCD->VLCD_CTL&=~VLCD_SETVOLUT10_Msk;
}
