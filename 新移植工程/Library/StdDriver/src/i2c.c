#include "i2c.h"

uint32_t I2C_ClearInt(void)
{
	vu32 r;
	
	r = I2C->CLR_INTR;
	I2C->CLR_INTR = 1;
	return r;
}

uint32_t I2C_GetIntFlag(void)
{
	return I2C->INTR_STAT;
}

void I2C_EnableInt(void)
{
	NVIC_EnableIRQ(I2C_IRQn);
}

void I2C_DisableInt(void)
{
	NVIC_DisableIRQ(I2C_IRQn);
}

void I2C_Enable(void)
{
	I2C->EN = 1;
}

void I2C_Disable(void)
{
	I2C->EN = 0;
}

void I2C_Set_TX_FIFO_Level(uint32_t level)
{
	I2C->TX_TL = level;
}

void I2C_Set_RX_FIFO_Level(uint32_t level)
{
	I2C->RX_TL = level;
}

uint32_t I2C_Get_TX_FIFO_Level(void)
{
	return I2C->TXFLR;
}

uint32_t I2C_Get_RX_FIFO_Level(void)
{
	return I2C->RXFLR;
}

uint8_t I2C_Check_TX_FIFO_Empty(void)
{
	return (I2C->STATUS & I2C_SR_TFE_Msk);
}

uint8_t I2C_Check_TX_FIFO_Full(void)
{
	return !(I2C->STATUS & I2C_SR_TFNF_Msk);
}

uint8_t I2C_Check_RX_FIFO_Not_Empty(void)
{
	return (I2C->STATUS & I2C_SR_RFNE_Msk);
}

uint8_t I2C_Check_RX_FIFO_Full(void)
{
	return (I2C->STATUS & I2C_SR_RFF_Msk);
}

uint8_t I2C_Fill_TX_FIFO(uint8_t dat)
{
	I2C->DATA_CMD = dat;
	return I2C->DATA_CMD;
}

uint8_t I2C_Get_RX_FIFO(void)
{
	I2C->DATA_CMD = BIT8;
	while(!I2C_Check_RX_FIFO_Not_Empty());
	return I2C->DATA_CMD;
}

uint8_t I2C_Check_Activity(void)
{
	return I2C->STATUS & I2C_SR_ACTIVITY_Msk;
}

void I2C_StructInit(I2C_InitStruct *Initstruct)
{
	uint8_t reg_value;
	
	I2C->EN = 0;
	
	reg_value = I2C->CON & 0x7f;
	
    if(Initstruct->master_mode)
    {
        reg_value    |= I2C_CON_MASTER_MODE_Msk;
    }
    else
    {
        reg_value    &= ~I2C_CON_MASTER_MODE_Msk;
    }

    switch(Initstruct->speed)
    {
    case I2C_SPEED_STANDARD:
        reg_value |= BIT1;
        reg_value &= ~BIT2;
		I2C->SS_SCL_LCNT = (uint16_t)((CLK_Get_SIO_Freq() * 47) / 10000000);//the min vaild value is 8
		I2C->SS_SCL_HCNT = (uint16_t)((CLK_Get_SIO_Freq() * 40) / 10000000);//the min vaild value is 6
        break;

    case I2C_SPEED_FAST:
        reg_value &= ~BIT1;
        reg_value |= BIT2;
		I2C->FS_SCL_LCNT = (uint16_t)((CLK_Get_SIO_Freq() * 13) / 10000000);//the min vaild value is 6
		I2C->FS_SCL_HCNT = (uint16_t)((CLK_Get_SIO_Freq() * 6) / 10000000);//the min vaild value is 8	
        break;
    }

    if(Initstruct->slave_mode)
    {
        reg_value &= ~I2C_CON_SLAVE_DISABLE_Msk;
    }
    else
    {
        reg_value |= I2C_CON_SLAVE_DISABLE_Msk;
    }

    if(Initstruct->addr_width == I2C_ADDR_WIDTH_10BIT)
    {
        reg_value |= I2C_CON_SLAVE_ADDR_10BIT_Msk;
        reg_value |= I2C_CON_MASTER_ADDR_10BIT_Msk;
    }
    else
    {
        reg_value &= ~I2C_CON_SLAVE_ADDR_10BIT_Msk;
        reg_value &= ~I2C_CON_MASTER_ADDR_10BIT_Msk;
    }

	if(Initstruct->restart_en)
    {
        reg_value |= I2C_CON_RESTART_EN_Msk;
    }
    else
    {
        reg_value &= ~I2C_CON_RESTART_EN_Msk;
    }
	
	I2C->CON = reg_value & 0x7f;
	
    I2C->SAR = Initstruct->self_addr;
    I2C->TAR = (Initstruct->target_addr>>1);
	
	I2C->EN = 1;
}
