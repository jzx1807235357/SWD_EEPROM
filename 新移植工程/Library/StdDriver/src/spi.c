#include "spi.h"

uint32_t SPI_ReadWriteByte(uint32_t byte)
{
    vu32 r;

    SPI->DR = byte;
    while(!(SPI->SR & SPI_SR_TFE_Msk));
   // while(SPI->SR & SPI_SR_BUSY_Msk);

	  r = SPI->ICR;
    r = SPI->DR;
	
	  return r;
}

void SPI_StructInit(SPI_InitStruct *Initstruct)
{
    uint32_t reg_val;
	  vu32 r;
	
    reg_val = SPI->CTRLR0;
    reg_val &= 0xfff0;
    reg_val |= Initstruct->dfs;	
	
    switch(Initstruct->mode)
    {
    case SPI_TMOD_TR:
        reg_val &= ~(BIT8 | BIT9);
        break;

    case SPI_TMOD_TO:
        reg_val |= BIT8;
        reg_val &= ~BIT9;
        break;

    default:
        reg_val |= BIT9;
        reg_val &= ~BIT8;
        break;
    }
    if(Initstruct->scpol == SPI_SCPOL_LOW)
    {
        reg_val &= ~BIT7;
    }
    else
    {
        reg_val |= BIT7;
    }
    if(Initstruct->scph == SPI_SCPH_MIDDLE)
    {
        reg_val &= ~BIT6;
    }
    else
    {
        reg_val |= BIT6;
    }
    if(Initstruct->frf == SPI_FRF_SPI)
    {
        reg_val &= ~(BIT4 | BIT5);
    }
    else
    {
        reg_val |= (BIT4);
        reg_val &= ~(BIT5);
    }

	  SPI->SSIENR = 0;
    SPI->CTRLR0 = reg_val;
    SPI->BAUDR = Initstruct->baund;
    SPI->TXFTLR = 1;
    SPI->RXFTLR = 1;
    SPI->SER    = 1;
	  SPI->IMR    = 0;
	  r = SPI->ICR;
	  SPI->SSIENR = 1;
}
