#ifndef _SPI_FUNC_H_
#define _SPI_FUNC_H_

#include "cw3802.h"

enum
{
	SPI_DFS_4BIT = 3,
	SPI_DFS_5BIT,
	SPI_DFS_6BIT,
	SPI_DFS_7BIT,
	SPI_DFS_8BIT,
	SPI_DFS_9BIT,
	SPI_DFS_10BIT,
	SPI_DFS_11BIT,
	SPI_DFS_12BIT,
	SPI_DFS_13BIT,
	SPI_DFS_14BIT,
	SPI_DFS_15BIT,
	SPI_DFS_16BIT,

	SPI_TMOD_TR,
	SPI_TMOD_TO,
	SPI_TMOD_RO,

	SPI_SCPOL_LOW,
	SPI_SCPOL_HIGH,

	SPI_SCPH_MIDDLE,
	SPI_SCPH_FIRST,

	SPI_FRF_SPI,
	SPI_FRF_SSP,
};

typedef struct _SPI_InitStruct
{
    uint8_t frf;
    uint8_t mode;
    uint8_t scpol;
    uint8_t scph;
    uint8_t dfs;
    uint8_t baund;

} SPI_InitStruct;

uint32_t SPI_ReadWriteByte(uint32_t byte);
void SPI_StructInit(SPI_InitStruct *Initstruct);

#endif


