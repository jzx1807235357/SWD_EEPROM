#include <stdio.h>
#include "uart.h"

int fputc(int ch, FILE *f)
{
    UART->THR = (uint8_t) ch;
    /* Loop until the end of transmission */
    while((UART->LSR & UART_LSR_TEMT_Msk) == 0)
    {

    }
    return ch;
}

uint32_t UART_GetIntFlag(void)
{
    return UART->IIR;
}

void UART_DisableInt(uint32_t u32InterruptFlag )
{
    NVIC_DisableIRQ(UART_IRQn);
    UART->IER &= ~ u32InterruptFlag;
}

void UART_EnableInt(uint32_t u32InterruptFlag )
{
    NVIC_EnableIRQ(UART_IRQn);
    UART->IER |= u32InterruptFlag;
}

void UART_StructInit(UART_InitStruct *InitStruct)
{
//波特率代入计算之后得到的可能不是整数，若出现乱码问题，可在UART->DLL表达式后进行加1或者减1,如下
//UART->DLL  = (clk & 0xff)+1;
//UART->DLL  = (clk & 0xff)-1; 
//若经过这三个表达式还是出现乱码问题，请查看主频以及UART分频，尽量确保CLK运算之后是整数    
    
    uint32_t clk;

    clk = CLK_Get_APB_Freq() / 16 / InitStruct->baundrate;
    while(UART->USR & 0x01);//wait uart idl
    UART->LCR |= UART_LCR_DLAB_Msk;
    UART->DLL  = clk & 0xff;
    UART->DLH  = clk >> 8 ;
	switch(InitStruct->framesize)
	{
		case UART_FRAMESIZE_5:
			UART->LCR &=~BIT0;
			UART->LCR &=~BIT1;
			break;
		
		case UART_FRAMESIZE_6:
			UART->LCR |=BIT0;
			UART->LCR &=~BIT1;
			break;
		
		case UART_FRAMESIZE_7:
			UART->LCR &=~BIT0;
			UART->LCR |=BIT1;
			break;		

		default:
			UART->LCR |=BIT0;
			UART->LCR |=BIT1;
			break;
	}
	
	if(InitStruct->stopbit == UART_STOP_BIT_1)
	{
		UART->LCR &=~UART_LCR_STOP_Msk;
	}
	else
	{
		UART->LCR |=UART_LCR_STOP_Msk;
	}
	
	if(InitStruct->parity != UART_PARITY_NONE)
	{
		UART->LCR |=UART_LCR_PEN_Msk;
		if(InitStruct->parity == UART_PARITY_EVEN)
		{
			UART->LCR |=UART_LCR_EPS_Msk;
		}
		else
		{
			UART->LCR &=~UART_LCR_EPS_Msk;
		}
	}
	else
	{
		UART->LCR &=~UART_LCR_PEN_Msk;
	}
    UART->LCR &= ~UART_LCR_DLAB_Msk;
}

uint32_t UART_Read(uint8_t *pu8RxBuf, uint32_t u32ReadBytes)
{
    uint32_t  u32Count, u32delayno;

    for(u32Count = 0; u32Count < u32ReadBytes; u32Count++)
    {
        u32delayno = 0;

        while(!(UART->LSR & UART_LSR_DR_Msk))
        {
            /* Check RX empty => failed */
            u32delayno++;
            if( u32delayno >= 0x40000000 )
                return FALSE;
        }
        pu8RxBuf[u32Count] = UART->RBR;    /* Get Data from UART RX  */
    }

    return u32Count;

}

uint32_t UART_Write(uint8_t *pu8TxBuf, uint32_t u32WriteBytes)
{
    uint32_t  u32Count, u32delayno;

    for(u32Count = 0; u32Count != u32WriteBytes; u32Count++)
    {
        u32delayno = 0;
        while((UART->LSR & UART_LSR_TEMT_Msk) == 0)
        {
            /* Wait Tx empty and Time-out manner */
            u32delayno++;
            if( u32delayno >= 0x40000000 )
                return FALSE;
        }
        UART->THR = pu8TxBuf[u32Count];    /* Send UART Data from buffer */
    }

    return u32Count;
}
