#ifndef _I2C_H_
#define _I2C_H_

#include "cw3802.h"

enum
{
	I2C_SPEED_STANDARD=0,
	I2C_SPEED_FAST,
	//I2C_SPEED_HIGH,
	I2C_ADDR_WIDTH_7BIT,
	I2C_ADDR_WIDTH_10BIT,
	I2C_CMD_WRITE,
	I2C_CMD_READ,
};

#define I2C_TX_EMPTY_INT	0x0010
#define I2C_RX_FULL_INT		0x0004

typedef struct _I2C_InitStruct
{
	uint8_t target_addr;
	uint8_t self_addr;
    uint8_t master_mode;
    uint8_t slave_mode;
    uint8_t speed;
    uint8_t addr_width;
	uint8_t restart_en;
	uint8_t int_mask;

} I2C_InitStruct;

uint32_t I2C_GetIntFlag(void);
uint32_t I2C_ClearInt(void);
void I2C_EnableInt(void);
void I2C_DisableInt(void);
void I2C_Enable(void);
void I2C_Disable(void);
void I2C_Set_RX_FIFO_Level(uint32_t level);
void I2C_Set_TX_FIFO_Level(uint32_t level);
uint32_t I2C_Get_RX_FIFO_Level(void);
uint32_t I2C_Get_TX_FIFO_Level(void);
uint8_t I2C_Get_RX_FIFO(void);
uint8_t I2C_Fill_TX_FIFO(uint8_t dat);
uint8_t I2C_Check_RX_FIFO_Not_Empty(void);
uint8_t I2C_Check_RX_FIFO_Full(void);
uint8_t I2C_Check_TX_FIFO_Full(void);
uint8_t I2C_Check_TX_FIFO_Empty(void);
uint8_t I2C_Check_Activity(void);
void I2C_StructInit(I2C_InitStruct *Initstruct);

#endif
