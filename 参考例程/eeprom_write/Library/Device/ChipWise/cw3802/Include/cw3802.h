#ifndef __CW3802_H__
#define __CW3802_H__

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @details  Interrupt Number Definition. The maximum of 32 Specific Interrupts are possible.
 */
typedef enum IRQn 
{
	/******  Cortex-M0 Processor Exceptions Numbers *****************************************/

	NonMaskableInt_IRQn   = -14,    /*!< 2 Non Maskable Interrupt                           */
	HardFault_IRQn        = -13,    /*!< 3 Cortex-M0 Hard Fault Interrupt                   */
	SVCall_IRQn           = -5,     /*!< 11 Cortex-M0 SV Call Interrupt                     */
	PendSV_IRQn           = -2,     /*!< 14 Cortex-M0 Pend SV Interrupt                     */
	SysTick_IRQn          = -1,     /*!< 15 Cortex-M0 System Tick Interrupt                 */

	/******  Nano1x2 specific Interrupt Numbers ***********************************************/
	WDT_IRQn              	= 0,
	TIMER0_IRQn             = 1,
	TIMER1_IRQn            	= 2,
	GPIO_IRQn            	= 3,
	GPIO_WAKEUP_IRQn        = 4,
	SOUND_IRQn            	= 5,
	USB_IRQn             	= 6,
	UART_IRQn             	= 7,
	LCD_PWRDR_IRQn          = 8,
	LCD_WKPD_IRQn           = 9,
	LCD_FRAMECNT_IRQn       = 10,
	LOW_VOLTAGE_IRQn        = 11,
	SPI_IRQn            	= 12,
	I2C_IRQn             	= 13,
	Reseved_IRQn            = 14,
	RTC_IRQn             	= 15,
	ADC_IRQn             	= 16,
	ADC_INT_FAIL_IRQn       = 17,
	ADC_INT_RISE_IRQn       = 18,
}
IRQn_Type;

/*
 * ==========================================================================
 * ----------- Processor and Core Peripheral Section ------------------------
 * ==========================================================================
 */

/* Configuration of the Cortex-M0 Processor and Core Peripherals */
#define __CM0_REV                0x0201    /*!< Core Revision r2p1                               */
#define __NVIC_PRIO_BITS         2         /*!< Number of Bits used for Priority Levels          */
#define __Vendor_SysTickConfig   0         /*!< Set to 1 if different SysTick Config is used     */
#define __MPU_PRESENT            0         /*!< MPU present or not                               */
#define __FPU_PRESENT            0         /*!< FPU present or not                               */

#include "core_cm0.h"                       /* Cortex-M0 processor and core peripherals           */
#include "system_cw3802.h"
#include <stdint.h>
#include <stdio.h>

/******************************************************************************/
/*                Device Specific Peripheral registers structures             */
/******************************************************************************/

#if defined ( __CC_ARM  )
#pragma anon_unions
#endif

typedef struct
{
	__IO 	uint16_t  	CR0;				//0x00
	__IO 	uint16_t  	PWM_DIV;		//0x02
	__IO 	uint16_t  	SPI_DIV;		//0x04
	__IO  uint16_t  	TIM_DIV;		//0x06
	__IO  uint16_t  	APB_DIV;		//0x08
	__IO  uint16_t  	LCD_DIV;		//0x0a
	__IO  uint16_t  	AHB_DIV;		//0x0c
	__IO  uint16_t  	SOUND_DIV;	//0x1e
	__IO  uint16_t  	CP_DIV;			//0x10
	__O  	uint16_t  	CR1;				//0x12  由于芯片设计限制，只能写不能读，默认值0x103f
} CLK_T;

typedef struct
{
	__O uint32_t N;				//0x00
	__O uint32_t M;				//0x04
} PLL_T;

typedef struct
{
	__IO 	uint32_t  	DC1;
	__IO 	uint32_t  	DC2;
	__IO 	uint32_t  	DC3;
	__IO  	uint32_t  	DC4;
	__IO 	uint32_t  	MC1;
	__IO 	uint32_t  	MC2;
	__IO 	uint32_t  	MC3;
	__IO  	uint32_t  	MC4;	
	__IO  	uint32_t  	CR;
} PWM_T;

#define PWM_CR_PWM1_EN_Pos                   0
#define PWM_CR_PWM1_EN_Msk                   (0x1ul << PWM_CR_PWM1_EN_Pos)
#define PWM_CR_PWM2_EN_Pos                   1
#define PWM_CR_PWM2_EN_Msk                   (0x1ul << PWM_CR_PWM2_EN_Pos)
#define PWM_CR_PWM3_EN_Pos                   2
#define PWM_CR_PWM3_EN_Msk                   (0x1ul << PWM_CR_PWM3_EN_Pos)
#define PWM_CR_PWM4_EN_Pos                   3
#define PWM_CR_PWM4_EN_Msk                   (0x1ul << PWM_CR_PWM4_EN_Pos)
#define PWM_CR_DEAD_ZONE1_EN_Pos             4
#define PWM_CR_DEAD_ZONE1_EN_Msk             (0x1ul << PWM_CR_DEAD_ZONE1_EN_Pos)
#define PWM_CR_DEAD_ZONE2_EN_Pos             5
#define PWM_CR_DEAD_ZONE2_EN_Msk             (0x1ul << PWM_CR_DEAD_ZONE2_EN_Pos)

typedef struct
{
	__O 	uint32_t  	FIFO0;
	__O 	uint32_t  	FIFO1;
	__O 	uint32_t  	CR;
	__I  	uint32_t  	SR;
	__O  	uint32_t  	EOFI;
	__O  	uint32_t  	PSV;
} SOUND_T;

#define SOUND_CR_ADPCM_EN_Pos                   15
#define SOUND_CR_ADPCM_EN_Msk                   (0x1ul << SOUND_CR_ADPCM_EN_Pos)
#define SOUND_CR_USIGH_EN_Pos                 	14
#define SOUND_CR_USIGH_EN_Msk                 	(0x1ul << SOUND_CR_USIGH_EN_Pos)

#define SOUND_SR_FIFO_POINTER_Pos               0
#define SOUND_SR_FIFO_POINTER_Msk               (0x1ul << SOUND_SR_FIFO_POINTER_Pos)
#define SOUND_SR_SOUND_INT_Pos                 	3
#define SOUND_SR_SOUND_INT_Msk                 	(0x1ul << SOUND_SR_SOUND_INT_Pos)

typedef struct
{
	__IO uint32_t  	LC;
	__I  uint32_t  	CV;
	__IO uint32_t  	CR;
	__I  uint32_t  	EOI;
	__I  uint32_t  	IS;
} TIMER_T;

#define TIMER_CR_ENABLE_Pos                   	0
#define TIMER_CR_ENABLE_Msk                   	(0x1ul << TIMER_CR_ENABLE_Pos)
#define TIMER_CR_TIMER_MODE_Pos                 1
#define TIMER_CR_TIMER_MODE_Msk                 (0x1ul << TIMER_CR_TIMER_MODE_Pos)
#define TIMER_CR_INT_MASK_Pos                   2
#define TIMER_CR_INT_MASK_Msk                   (0x1ul << TIMER_CR_INT_MASK_Pos)

/*------------- General Purpose I/O (GPIO) -----------------------------*/
typedef struct
{
	__IO uint32_t  DATA;
	uint32_t  RESERVED0;
	uint32_t  RESERVED1;
	uint32_t  RESERVED2;
	__IO uint32_t  DIR;
	uint32_t  RESERVED3;
	uint32_t  RESERVED4;
	uint32_t  RESERVED5;
	__IO uint32_t  MODE;
} GPIO_T;

typedef struct
{
	__IO uint32_t  ISR;			//0x30
	__IO uint32_t  IER;			//0x34
	__IO uint32_t  IMR;			//0x38
	uint32_t  RESERVED0;	
	__IO uint32_t  CR;			//0x40
	__IO uint32_t  WKE;			//0x44
	uint32_t  RESERVED1;
	uint32_t  RESERVED2;
	__IO uint32_t  PUE;			//0x50
	uint32_t  RESERVED3;
	uint32_t  RESERVED4;
	uint32_t  RESERVED5;
	__IO uint32_t  ADCIOEN;		//0x60
} GPIO_MISC_T;

/*------------- I2C Serial Interface Controller (Master/Slave) (I2C) -----------------------------*/
typedef struct
{
	__IO uint32_t  CON;				//0x00
	__IO uint32_t  TAR;				//0x04
	__IO uint32_t  SAR;				//0x08
	__IO uint32_t  HS_MADDR;		//0x0c
	__IO uint32_t  DATA_CMD;		//0x10
	__IO uint32_t  SS_SCL_HCNT;		//0x14
	__IO uint32_t  SS_SCL_LCNT;		//0x18
	__IO uint32_t  FS_SCL_HCNT;		//0x1c
	__IO uint32_t  FS_SCL_LCNT;		//0x20
	__IO uint32_t  HS_SCL_HCNT;		//0x24
	__IO uint32_t  HS_SCL_LCNT;		//0x28
	__I  uint32_t  INTR_STAT;		//0x2c
	__IO uint32_t  INTR_MASK;		//0x30
	__IO uint32_t  RAW_INTR_STAT;	//0x34
	__IO uint32_t  RX_TL;			//0x38
	__IO uint32_t  TX_TL;			//0x3c
	__IO uint32_t  CLR_INTR;		//0x40
	__I  uint32_t  CLR_RX_UNDER;	//0x44
	__I  uint32_t  CLR_RX_OVER;		//0x48
	__I  uint32_t  CLR_TX_OVER;		//0x4c
	__I  uint32_t  CLR_RD_REQ;		//0x50
	__I  uint32_t  CLR_TX_ABORT;	//0x54
	__I  uint32_t  CLR_RX_DONE;		//0x58
	__I  uint32_t  CLR_ACTIVITY;	//0x5C
	__I  uint32_t  CLR_STOP_DET;	//0x60
	__I  uint32_t  CLR_START_DET;	//0x64
	__I  uint32_t  CLR_GEN_CALL;	//0x68
	__IO uint32_t  EN;				//0x6C
	__I  uint32_t  STATUS;			//0x70
	__I  uint32_t  TXFLR;			//0x74
	__I  uint32_t  RXFLR;			//0x78
	uint32_t  RESERVE0;				//0x7C
	__IO uint32_t  TX_ABORD_SOURCE;	//0x80
	uint32_t  RESERVE1;				//0x84
	__IO uint32_t  DMA_CR;			//0x88
	__IO uint32_t  DMA_TDLR;		//0x8C
	__IO uint32_t  DMA_RDLR;		//0x90

} I2C_T;

/* I2C CON Bit Field Definitions */
#define I2C_CON_MASTER_MODE_Pos                   	0
#define I2C_CON_MASTER_MODE_Msk                   	(0x1ul << I2C_CON_MASTER_MODE_Pos)
#define I2C_CON_SPEED_Pos                 			1
#define I2C_CON_SPEED_Msk                 			(0x3ul << I2C_CON_SPEED_Pos)
#define I2C_CON_SLAVE_ADDR_10BIT_Pos                3
#define I2C_CON_SLAVE_ADDR_10BIT_Msk                (0x1ul << I2C_CON_SLAVE_ADDR_10BIT_Pos)
#define I2C_CON_MASTER_ADDR_10BIT_Pos               4
#define I2C_CON_MASTER_ADDR_10BIT_Msk               (0x1ul << I2C_CON_MASTER_ADDR_10BIT_Pos)
#define I2C_CON_RESTART_EN_Pos                     	5
#define I2C_CON_RESTART_EN_Msk                     	(0x1ul << I2C_CON_RESTART_EN_Pos)
#define I2C_CON_SLAVE_DISABLE_Pos                   6
#define I2C_CON_SLAVE_DISABLE_Msk                   (0x1ul << I2C_CON_SLAVE_DISABLE_Pos)

/* I2C INTSTS Bit Field Definitions */
#define I2C_SR_ACTIVITY_Pos      	0
#define I2C_SR_ACTIVITY_Msk      	(0x1ul << I2C_SR_ACTIVITY_Pos)
#define I2C_SR_TFNF_Pos             1
#define I2C_SR_TFNF_Msk             (0x1ul << I2C_SR_TFNF_Pos)
#define I2C_SR_TFE_Pos              2
#define I2C_SR_TFE_Msk              (0x1ul << I2C_SR_TFE_Pos)
#define I2C_SR_RFNE_Pos             3
#define I2C_SR_RFNE_Msk             (0x1ul << I2C_SR_RFNE_Pos)
#define I2C_SR_RFF_Pos             	4
#define I2C_SR_RFF_Msk             	(0x1ul << I2C_SR_RFF_Pos)

/*----------------------------- Watch Dog Timer Controller -------------------------------*/
typedef struct
{
	__I  uint32_t  CCVR;        //0x00
	__IO uint32_t  CMR;        //0x04
	__IO uint32_t  CLR;        //0x05
	__IO uint32_t  CCR;        //0x0c
	__I  uint32_t  STAT;        //0x10
	__I  uint32_t  RSTAT;       //0x14
	__I  uint32_t  EOI;         //0x18
} WDT_T;

#define WDT_CCR_IEN_Pos   	0
#define WDT_CCR_IEN_Msk   	(1ul << WDT_CCR_IEN_Pos)
#define WDT_CCR_MASK_Pos   	1
#define WDT_CCR_MASK_Msk   	(1ul << WDT_CCR_MASK_Pos)

/*----------------------------- Real Time Clock Controller -------------------------------*/
typedef struct
{
	__I  uint32_t  CCVR;        //0x00
	__IO uint32_t  CMR;        //0x04
	__IO uint32_t  CLR;        //0x05
	__IO uint32_t  CCR;        //0x0c
	__I  uint32_t  STAT;        //0x10
	__I  uint32_t  RSTAT;       //0x14
	__I  uint32_t  EOI;         //0x18
} RTC_T;

#define RTC_CCR_IEN_Pos   	0
#define RTC_CCR_IEN_Msk   	(1ul << RTC_CCR_IEN_Pos)
#define RTC_CCR_MASK_Pos   	1
#define RTC_CCR_MASK_Msk   	(1ul << RTC_CCR_MASK_Pos)


/*-------------------- Serial Peripheral Interface (SPI) ----------------------*/
typedef struct
{
	__IO uint32_t  CTRLR0;  //0x00
	__IO uint32_t  CTRLR1;	//0x04
	__IO uint32_t  SSIENR; 	//0x08
	__IO uint32_t MWCR;		//0x0c
	__IO uint32_t SER;		//0x10
	__IO uint32_t  BAUDR;	//0x14
	__IO uint32_t TXFTLR;	//0x18
	__IO uint32_t RXFTLR;	//0x1c
	__IO uint32_t TXFLR;	//0x20
	__IO uint32_t RXFLR;	//0x24
	__I  uint32_t  SR;		//0x28
	__IO uint32_t  IMR;		//0x2C
	__I  uint32_t  ISR;		//0x30
	__I  uint32_t  RISR;	//0x34
	__I  uint32_t  TXOICR;	//0x38
	__I  uint32_t  RXOICR;	//0x3C
	__I  uint32_t  RXUICR;	//0x40
	__I  uint32_t  MSTICR;	//0x44
	__I  uint32_t  ICR;		//0x48
	__IO uint32_t  DMACR;	//0x4C
	__IO uint32_t  DMATDLR;	//0x50
	__IO uint32_t  DMARDLR;	//0x54
	uint32_t  RESERVE[2];
	__IO  uint16_t  DR;		//0x60
} SPI_T;

/* SPI_CTL Bit Field Definitions */
#define SPI_CTRLR0_CTRLR0_Pos       0                                   /*!< SPI CTL: CTRLR0 Position */
#define SPI_CTRLR0_CTRLR0_Msk       (0xful << SPI_CTRLR0_CTRLR0_Pos)        /*!< SPI CTRLR0: CTRLR0 Mask */
#define SPI_CTRLR0_RFR_Pos        	4                                   /*!< SPI CTRLR0: RFR Position */
#define SPI_CTRLR0_RFR_Msk        	(3ul << SPI_CTRLR0_RFR_Pos)         /*!< SPI CTRLR0: RFR Mask */
#define SPI_CTRLR0_SCPH_Pos        	6                                   /*!< SPI CTRLR0: SCPH Position */
#define SPI_CTRLR0_SCPH_Msk        (1ul << SPI_CTRLR0_SCPH_Pos)         /*!< SPI CTRLR0: SCPH Mask */
#define SPI_CTRLR0_SCPOL_Pos    	7                                   /*!< SPI CTRLR0: SCPOL Position */
#define SPI_CTRLR0_SCPOL_Msk    	(1ul << SPI_CTRLR0_SCPOL_Pos)  /*!< SPI CTRLR0: SCPOL Mask */
#define SPI_CTRLR0_TMOD_Pos         8                                  /*!< SPI CTRLR0: TMOD Position */
#define SPI_CTRLR0_TMOD_Msk         (3ul << SPI_CTRLR0_TMOD_Pos)            /*!< SPI CTRLR0: TMOD Mask */
#define SPI_CTRLR0_CFS_Pos          12                                  /*!< SPI CTRLR0: CFS Position */
#define SPI_CTRLR0_CFS_Msk          (0x1ful << SPI_CTRLR0_CFS_Pos)           /*!< SPI CTRLR0: CFS Mask */

/* SPI_STATUS Bit Field Definitions */
#define SPI_SR_BUSY_Pos            	0                                   /*!< SPI SR: BUSY Position */
#define SPI_SR_BUSY_Msk            	(1ul << SPI_SR_BUSY_Pos)            /*!< SPI SR: BUSY Mask */
#define SPI_SR_TFNF_Pos             1                                   /*!< SPI SR: TFNF Position */
#define SPI_SR_TFNF_Msk             (1ul << SPI_SR_TFNF_Pos)            /*!< SPI SR: TFNF Mask */
#define SPI_SR_TFE_Pos            	2                                   /*!< SPI SR: TFE Position */
#define SPI_SR_TFE_Msk            	(1ul << SPI_SR_TFE_Pos)             /*!< SPI SR: TFE Mask */
#define SPI_SR_RFNE_Pos             3                                   /*!< SPI SR: RFNE Position */
#define SPI_SR_RFNE_Msk             (1ul << SPI_SR_RFNE_Pos)            /*!< SPI SR: RFNE Mask */
#define SPI_SR_TXE_Pos    			4                                   /*!< SPI SR: RFNE Position */
#define SPI_SR_TXE_Msk    			(1ul << SPI_SR_TXE_Pos)   			/*!< SPI SR: RFNE Mask */

/*------------- UART -----------------------------*/
typedef struct
{
	union
	{
		__I  uint32_t  RBR;      /*!< Offset: 0x0000   UART Receive Buffer Register               */
		__O  uint32_t  THR;      /*!< Offset: 0x0000   UART Transmit Holding Register             */
		__IO uint32_t  DLL;
	};
	union
	{
		__IO uint32_t  DLH;      /*!< Offset: 0x0004 */
		__IO uint32_t  IER;      /*!< Offset: 0x0004 */
	};
	union
	{
		__I  uint32_t  IIR;      /*!< Offset: 0x0008 */
		__O  uint32_t  FCR;      /*!< Offset: 0x0008 */
	};
	__IO uint32_t  LCR;        /*!< Offset: 0x000C   UART Control State Register                */
	uint32_t  RESERVED0;
	__IO uint32_t  LSR;        /*!< Offset: 0x0014   UART Control State Register                */
	uint32_t RESERVES[64];
	__I	uint32_t   USR;
} UART_T;

/* UART CTL Bit Field Definitions */
#define UART_LCR_DLS_Pos      	0
#define UART_LCR_DLS_Msk      	(0x3ul << UART_LCR_DLS_Pos)
#define UART_LCR_STOP_Pos      	2
#define UART_LCR_STOP_Msk      	(0x1ul << UART_LCR_STOP_Pos)
#define UART_LCR_PEN_Pos      	3
#define UART_LCR_PEN_Msk      	(0x1ul << UART_LCR_PEN_Pos)
#define UART_LCR_EPS_Pos      	4
#define UART_LCR_EPS_Msk      	(0x1ul << UART_LCR_EPS_Pos)
#define UART_LCR_BC_Pos 		6
#define UART_LCR_BC_Msk 	  	(0x1ul << UART_LCR_BC_Pos)
#define UART_LCR_DLAB_Pos 		7
#define UART_LCR_DLAB_Msk 	  	(0x1ul << UART_LCR_DLAB_Pos)


/* UART LSR Bit Field Definitions */
#define UART_LSR_DR_Pos  		0
#define UART_LSR_DR_Msk  		(0x1ul << UART_LSR_DR_Pos)
#define UART_LSR_OE_Pos       	1
#define UART_LSR_OE_Msk       	(0x1ul << UART_LSR_OE_Pos)
#define UART_LSR_PE_Pos       	2
#define UART_LSR_PE_Msk       	(0x1ul << UART_LSR_PE_Pos)
#define UART_LSR_FE_Pos       	3
#define UART_LSR_FE_Msk       	(0x1ul << UART_LSR_FE_Pos)
#define UART_LSR_BI_Pos       	4
#define UART_LSR_BI_Msk       	(0x1ul << UART_LSR_BI_Pos)
#define UART_LSR_THRE_Pos       5
#define UART_LSR_THRE_Msk       (0x1ul << UART_LSR_THRE_Pos)
#define UART_LSR_TEMT_Pos     	6
#define UART_LSR_TEMT_Msk     	(0x1ul << UART_LSR_TEMT_Pos)
#define UART_LSR_RFE_Pos   		7
#define UART_LSR_RFE_Msk   		(0x1ul << UART_LSR_RFE_Pos)

/* UART IER Bit Field Definitions */
#define UART_IER_ERBFI_Pos     	0
#define UART_IER_ERBFI_Msk     	(0x1ul << UART_IER_ERBFI_Pos)
#define UART_IER_ETBEI_Pos    	1
#define UART_IER_ETBEI_Msk    	(0x1ul << UART_IER_ETBEI_Pos)
#define UART_IER_ELSI_Pos     	2
#define UART_IER_ELSI_Msk     	(0x1ul << UART_IER_ELSI_Pos)
#define UART_IER_EDSSI_Pos   	3
#define UART_IER_EDSSI_Msk   	(0x1ul << UART_IER_EDSSI_Pos)
#define UART_IER_PTIME_Pos     	7
#define UART_IER_PTIME_Msk     	(0x3ul << UART_IER_PTIME_Pos)

/* UART ISR Bit Field Definitions */
#define UART_IIR_IID_Pos     	0
#define UART_IIR_IID_Msk     	(0xful << UART_IIR_IID_Pos)
#define UART_IIR_FIFOSE_Pos    	6
#define UART_IIR_FIFOSE_Msk    	(0x3ul << UART_IIR_FIFOSE_Pos)

#define UART_USR_BUSY_Pos		0
#define UART_USR_BUSY_Msk		(0x1ul << UART_USR_BUSY_Pos)
#define UART_USR_TFNF_Pos		1
#define UART_USR_TFNF_Msk		(0x1ul << UART_USR_TFNF_Pos)
#define UART_USR_TFE_Pos		2
#define UART_USR_TFE_Msk		(0x1ul << UART_USR_TFE_Pos)
#define UART_USR_RFNE_Pos		3
#define UART_USR_RFNE_Msk		(0x1ul << UART_USR_RFNE_Pos)
#define UART_USR_RFF_Pos		4
#define UART_USR_RFF_Msk		(0x1ul << UART_USR_RFF_Pos)


/*------------- LCD (LCD) -----------------------------*/
typedef struct
{
	__IO uint32_t  CTL;       /*!< Offset: 0x0000   LCD Control Register                 */
	__IO uint32_t  DISPCTL;   /*!< Offset: 0x0004   LCD Display Control Register        */
	__IO uint32_t  MEM_0;     /*!< Offset: 0x0008   LCD SEG3 ~ SEG0 data                */
	__IO uint32_t  MEM_1;     /*!< Offset: 0x000C   LCD SEG7 ~ SEG4 data                */
	__IO uint32_t  MEM_2;     /*!< Offset: 0x0010   LCD SEG11 ~ SEG8 data               */
	__IO uint32_t  MEM_3;     /*!< Offset: 0x0014   LCD SEG15 ~ SEG12 data              */
	__IO uint32_t  MEM_4;     /*!< Offset: 0x0018   LCD SEG19 ~ SEG16 data              */
	__IO uint32_t  MEM_5;     /*!< Offset: 0x001C   LCD SEG23 ~ SEG20 data              */
	__IO uint32_t  MEM_6;     /*!< Offset: 0x0020   LCD SEG27 ~ SEG24 data              */
	__IO uint32_t  MEM_7;     /*!< Offset: 0x0024   LCD SEG31 ~ SEG28 data              */
	
	uint32_t  RESERVED0[2];
	__IO uint32_t  FCR;       /*!< Offset: 0x0030   LCD frame counter control register  */
	__IO uint32_t  FCSTS;     /*!< Offset: 0x0034   LCD frame counter status            */
} LCD_T;



/* LCD CTL Bit Field Definitions */
#define LCD_CTL_DUTY_SET_Pos    0                                   /*!< LCD CTL: DUTY_SET Posistion */
#define LCD_CTL_DUTY_SET_Msk    (0x7ul << LCD_CTL_DUTY_SET_Pos)     /*!< LCD CTL: DUTY_SET Mask */
#define LCD_CTL_BLINK_Pos       7                                   /*!< LCD CTL: BLINK Posistion */
#define LCD_CTL_BLINK_Msk       (0x1ul << LCD_CTL_BLINK_Pos)        /*!< LCD CTL: BLINK Mask */
#define LCD_CTL_PDDISP_EN_Pos   8                                   /*!< LCD CTL: PDDISP_EN Posistion */
#define LCD_CTL_PDDISP_EN_Msk   (0x1ul << LCD_CTL_PDDISP_EN_Pos)    /*!< LCD CTL: PDDISP_EN Mask */
#define LCD_CTL_PDINT_EN_Pos    9                                   /*!< LCD CTL: PDINT_EN Posistion */
#define LCD_CTL_PDINT_EN_Msk    (0x1ul << LCD_CTL_PDINT_EN_Pos)     /*!< LCD CTL: PDINT_EN Mask */
#define LCD_CTL_PDREQ_EN_Pos    10                                  /*!< LCD CTL: PDREQ_EN Posistion */
#define LCD_CTL_PDREQ_EN_Msk    (0x1ul << LCD_CTL_PDREQ_EN_Pos)     /*!< LCD CTL: PDREQ_EN Mask */
#define LCD_CTL_WKINT_EN_Pos    11                                  /*!< LCD CTL: WKINT_EN Posistion */
#define LCD_CTL_WKINT_EN_Msk    (0x1ul << LCD_CTL_WKINT_EN_Pos)      /*!< LCD CTL: WKINT_EN Mask */
#define LCD_CTL_WKREQ_EN_Pos    12                                  /*!< LCD CTL: WKREQ_EN Posistion */
#define LCD_CTL_WKREQ_EN_Msk    (0x1ul << LCD_CTL_WKREQ_EN_Pos)     /*!< LCD CTL: WKREQ_EN Mask */


#define LCD_CTL_EN_Pos          31                                   /*!< LCD CTL: EN Posistion */
#define LCD_CTL_EN_Msk          (0x1ul << LCD_CTL_EN_Pos)            /*!< LCD CTL: EN Mask */

/* LCD DISPCTL Bit Field Definitions */
#define LCD_DISPCTL_CPUMP_EN_Pos        0                                       /*!< LCD DISPCTL: CPUMP_EN Posistion */
#define LCD_DISPCTL_CPUMP_EN_Msk        (0x1ul << LCD_DISPCTL_CPUMP_EN_Pos)     /*!< LCD DISPCTL: CPUMP_EN Mask */
#define LCD_DISPCTL_BIAS_SEL_Pos        1                                       /*!< LCD DISPCTL: BIAS_SEL Posistion */
#define LCD_DISPCTL_BIAS_SEL_Msk        (0x3ul << LCD_DISPCTL_BIAS_SEL_Pos)     /*!< LCD DISPCTL: BIAS_SEL Mask */
#define LCD_DISPCTL_CPUMP_VOL_SET_Pos   8                                       /*!< LCD DISPCTL: CPUMP_VOL_SET Posistion */
#define LCD_DISPCTL_CPUMP_VOL_SET_Msk   (0x7ul << LCD_DISPCTL_CPUMP_VOL_SET_Pos)/*!< LCD DISPCTL: CPUMP_VOL_SET Mask */
#define LCD_DISPCTL_DISP_ALL_OFF_Pos   	14                                      /*!< LCD DISPCTL: DISP_ALL_OFF Posistion */
#define LCD_DISPCTL_DISP_ALL_OFF_Msk   	(0x1ul << LCD_DISPCTL_DISP_ALL_OFF_Pos) /*!< LCD DISPCTL: DISP_ALL_OFF Mask */
#define LCD_DISPCTL_DISP_ALL_ON_Pos     15                                      /*!< LCD DISPCTL: DISP_ALL_ON Posistion */
#define LCD_DISPCTL_DISP_ALL_ON_Msk     (0x1ul << LCD_DISPCTL_DISP_ALL_ON_Pos)  /*!< LCD DISPCTL: DISP_ALL_ON Mask */
#define LCD_DISPCTL_DOUBLE_DRVIE_Pos    16                                      /*!< LCD DISPCTL: DOUBLE_DRVIE Posistion */
#define LCD_DISPCTL_DOUBLE_DRVIE_Msk    (0x1ul << LCD_DISPCTL_LCD_MODE_Pos)   	/*!< LCD DISPCTL: DOUBLE_DRVIE Mask */
#define LCD_DISPCTL_LCD_MODE_Pos        17                                      /*!< LCD DISPCTL: LCD_MODE Posistion */
#define LCD_DISPCTL_LCD_MODE_Msk        (0x3ul << LCD_DISPCTL_LCD_MODE_Pos)   	/*!< LCD DISPCTL: LCD_MODE Mask */

/* LCD FCR Bit Field Definitions */
#define LCD_FCR_FCEN_Pos        0                               /*!< LCD FCR: FCEN Posistion */
#define LCD_FCR_FCEN_Msk        (0x1ul << LCD_FCR_FCEN_Pos)     /*!< LCD FCR: FCEN Mask */
#define LCD_FCR_FCINTEN_Pos     1                               /*!< LCD FCR: FCINTEN Posistion */
#define LCD_FCR_FCINTEN_Msk     (0x1ul << LCD_FCR_FCINTEN_Pos)  /*!< LCD FCR: FCINTEN Mask */
#define LCD_FCR_PRESCL_Pos      2                               /*!< LCD FCR: PRESCL Posistion */
#define LCD_FCR_PRESCL_Msk      (0x3ul << LCD_FCR_PRESCL_Pos)   /*!< LCD FCR: PRESCL Mask */
#define LCD_FCR_FCV_Pos         4                               /*!< LCD FCR: FCV Posistion */
#define LCD_FCR_FCV_Msk         (0x3Ful << LCD_FCR_FCV_Pos)     /*!< LCD FCR: FCV Mask */

/* LCD FCSTS Bit Field Definitions */
#define LCD_FCSTS_FCSTS_Pos     1                               /*!< LCD FCSTS: FCSTS Posistion */
#define LCD_FCSTS_FCSTS_Msk     (0x1ul << LCD_FCSTS_FCSTS_Pos)  /*!< LCD FCSTS: FCSTS Mask */
#define LCD_FCSTS_PDSTS_Pos     2                               /*!< LCD FCSTS: PDSTS Posistion */
#define LCD_FCSTS_PDSTS_Msk     (0x1ul << LCD_FCSTS_FCSTS_Pos)  /*!< LCD FCSTS: PDSTS Mask */
#define LCD_FCSTS_WKSTS_Pos     3                               /*!< LCD FCSTS: WKSTS Posistion */
#define LCD_FCSTS_WKSTS_Msk     (0x1ul << LCD_FCSTS_WKSTS_Pos)  /*!< LCD FCSTS: WKSTS Mask */

typedef  struct{
   __IO uint32_t  VLCD_CTL; 
}VLCD_T;

#define VLCD_SETVOLUT8_Pos     8                               /*!< LCD FCSTS: WKSTS Posistion */
#define VLCD_SETVOLUT8_Msk     (0x1ul<<LCD_FCSTS_WKSTS_Pos)  /*!< LCD FCSTS: WKSTS Mask */

#define VLCD_SETVOLUT9_Pos     9                               /*!< LCD FCSTS: WKSTS Posistion */
#define VLCD_SETVOLUT9_Msk     (0x1ul<<LCD_FCSTS_WKSTS_Pos)  /*!< LCD FCSTS: WKSTS Mask */

#define VLCD_SETVOLUT10_Pos     10                               /*!< LCD FCSTS: WKSTS Posistion */
#define VLCD_SETVOLUT10_Msk     (0x1ul<<LCD_FCSTS_WKSTS_Pos)  /*!< LCD FCSTS: WKSTS Mask */

#define VLCD_ENSET_Pos     16                               /*!< LCD FCSTS: WKSTS Posistion */
#define VLCD_ENSET_Msk     (0x1ul<<LCD_FCSTS_WKSTS_Pos)  /*!< LCD FCSTS: WKSTS Mask */
/*------------------------------ADC-----------------------------------------*/
typedef struct
{
	__IO uint32_t CR;			//0x10
	__IO uint32_t RC;			//0x14
	uint32_t  RESERVED0[6];
	__IO uint32_t CS;			//0x30
	uint32_t  RESERVED1;
	__IO uint32_t SS;			//0x38
	__IO uint32_t DR;			//0x3C
}ADC_T;


#if defined ( __CC_ARM   )
#pragma no_anon_unions
#endif

/*!<Peripheral memory map */
#define WDT_BASE              ((vu32)0x10000700UL)    ///< WDT register base address
#define RTC_BASE              ((vu32)0x10000500UL)    ///< RTC register base address
#define TIMER0_BASE           ((vu32)0x10000900UL)    ///< TIMER0 register base address
#define TIMER1_BASE           ((vu32)0x10000914UL)    ///< TIMER1 register base address
#define I2C_BASE              ((vu32)0x10000400UL)    ///< I2C register base address
#define SPI_BASE              ((vu32)0x10000300UL)    ///< SPI register base address
#define PWM_BASE              ((vu32)0x05000000UL)    ///< PWM register base address
#define UART_BASE             ((vu32)0x10000800UL)    ///< UART register base address
#define LCD_BASE              ((vu32)0x02000000UL)    ///< LCD register base address
#define SOUND_BASE			      ((vu32)0x06000000UL)	  ///< SOUND register base address
#define CLK_BASE              ((vu32)0x10000000UL)    ///< CLK register base address
#define PLL_BASE              ((vu32)0x04000018UL)    ///< PLL register base address
#define VLCD_BASE             ((vu32)0x04000030UL)    // LCD升压参数设定
#define ADC_BASE       		    ((vu32)0x04000010UL)    ///< ADC register base address
#define GPIOA_BASE            ((vu32)0x10000100UL)    ///< GPIO port A register base address
#define GPIOB_BASE            ((vu32)0x10000104UL)    ///< GPIO port B register base address
#define GPIO_MISC_BASE        ((vu32)0x10000130UL)    ///< GPIO Misc register base address

#define USB_CLOCK_BASE					((vu32)0x10000000UL)		//   USB register base address

#define USB_GIE_BASE					((vu32)0xE000E100UL)		//   USB register base address
#define USB_IE_BASE						((vu32)0x01000004UL)		//   USB register base address
#define USB_CON1_BASE					((vu32)0x01000000UL)		//   USB register base address
#define USB_CON2_BASE					((vu32)0x01000008UL)		//   USB register base address
#define USB_STATUS_BASE				((vu32)0x01000080UL)		//   USB register base address
#define EP0_BUF1_BASE					((vu32)0x010000C0UL)		//   USB register base address
#define EP0_BUF2_BASE					((vu32)0x010000C4UL)		//   USB register base address
#define EP1_BUF1_BASE					((vu32)0x010000D0UL)		//   USB register base address
#define EP1_BUF2_BASE					((vu32)0x010000D4UL)		//   USB register base address
#define EP2_BUF1_BASE					((vu32)0x010000E0UL)		//   USB register base address
#define EP2_BUF2_BASE					((vu32)0x010000E4UL)		//   USB register base address
#define EP3_BUF1_BASE					((vu32)0x010000F0UL)		//   USB register base address
#define EP3_BUF2_BASE					((vu32)0x010000F4UL)		//   USB register base address
#define EP0_LENGTH_BASE 			((vu32)0x010000C8UL)		//   USB register base address
#define EP1_LENGTH_BASE 			((vu32)0x010000D8UL)		//   USB register base address
#define EP2_LENGTH_BASE 			((vu32)0x010000E8UL)		//   USB register base address
#define EP3_LENGTH_BASE 			((vu32)0x010000F8UL)		//   USB register base address


#define USB_CLOCK							(*(vu32 *)USB_CLOCK_BASE)		//   USB register base address
#define USB_GIE								(*(vu32 *)USB_GIE_BASE)		//   USB register base address
#define USB_IE								(*(vu32 *)USB_IE_BASE)		//   USB register base address
#define USB_CON1							(*(vu32 *)USB_CON1_BASE)		//   USB register base address
#define USB_CON2							(*(vu32 *)USB_CON2_BASE)		//   USB register base address
#define USB_STATUS						(*(vu32 *)USB_STATUS_BASE)		//   USB register base address
#define EP0_BUF1							(*(vu32 *)EP0_BUF1_BASE)		//   USB register base address
#define EP0_BUF2							(*(vu32 *)EP0_BUF2_BASE)	//   USB register base address
#define EP1_BUF1							(*(vu32 *)EP1_BUF1_BASE)		//   USB register base address
#define EP1_BUF2							(*(vu32 *)EP1_BUF2_BASE)		//   USB register base address
#define EP2_BUF1							(*(vu32 *)EP2_BUF1_BASE)		//   USB register base address
#define EP2_BUF2							(*(vu32 *)EP2_BUF2_BASE)	//   USB register base address
#define EP3_BUF1							(*(vu32 *)EP3_BUF1_BASE)	//   USB register base address
#define EP3_BUF2							(*(vu32 *)EP3_BUF2_BASE)		//   USB register base address
#define EP0_LENGTH						(*(vu32 *)EP0_LENGTH_BASE)		//   USB register base address
#define EP1_LENGTH						(*(vu32 *)EP1_LENGTH_BASE)		//   USB register base address
#define EP2_LENGTH						(*(vu32 *)EP2_LENGTH_BASE)		//   USB register base address
#define EP3_LENGTH						(*(vu32 *)EP3_LENGTH_BASE)		//   USB register base address

/*@}*/ /* end of group NANO1X2_PERIPHERAL_MEM_MAP */


    /** @addtogroup NANO1X2_PERIPHERAL_DECLARATION NANO1X2 Peripheral Declaration
      The Declaration of NANO1X2 Series Peripheral
      @{
     */
		 

#define WDT                   ((WDT_T *) WDT_BASE)              ///< Pointer to WDT register structure
#define RTC                   ((RTC_T *) RTC_BASE)              ///< Pointer to RTC register structure
#define TIMER0                ((TIMER_T *) TIMER0_BASE)         ///< Pointer to TIMER0 register structure
#define TIMER1                ((TIMER_T *) TIMER1_BASE)         ///< Pointer to TIMER0 register structure
#define I2C                   ((I2C_T *) I2C_BASE)             ///< Pointer to I2C0 register structure
#define SPI                   ((SPI_T *) SPI_BASE)             ///< Pointer to SPI0 register structure
#define PWM                   ((PWM_T *) PWM_BASE)             ///< Pointer to PWM0 register structure
#define UART                  ((UART_T *) UART_BASE)           ///< Pointer to UART0 register structure
#define LCD                   ((LCD_T *) LCD_BASE)              ///< Pointer to LCD register structure
#define ADC                   ((ADC_T *) ADC_BASE)              ///< Pointer to ADC register structure
#define SYS                   ((GCR_T *) GCR_BASE)
#define CLK                   ((CLK_T *) CLK_BASE)
#define PLL					          ((PLL_T *) PLL_BASE)
#define SOUND                 ((SOUND_T *) SOUND_BASE)
#define GPIOA                 ((GPIO_T *) GPIOA_BASE)           ///< Pointer to GPIO port A register structure
#define GPIOB                 ((GPIO_T *) GPIOB_BASE)           ///< Pointer to GPIO port B register structure
#define GPIO_MISC			        ((GPIO_MISC_T *) GPIO_MISC_BASE)
#define VLCD                  ((VLCD_T *) VLCD_BASE)

typedef volatile unsigned char  vu8;        ///< Define 8-bit unsigned volatile data type
typedef volatile unsigned short vu16;       ///< Define 16-bit unsigned volatile data type
typedef volatile unsigned long  vu32;       ///< Define 32-bit unsigned volatile data type
typedef volatile signed char  vs8;        ///< Define 8-bit unsigned volatile data type
typedef volatile signed short vs16;       ///< Define 16-bit unsigned volatile data type
typedef volatile signed long  vs32;       ///< Define 32-bit unsigned volatile data type
/**
  * @brief Get a 8-bit unsigned value from specified address
  * @param[in] addr Address to get 8-bit data from
  * @return  8-bit unsigned value stored in specified address
  */
#define M8(addr)  (*((vu8  *) (addr)))

/**
  * @brief Get a 16-bit unsigned value from specified address
  * @param[in] addr Address to get 16-bit data from
  * @return  16-bit unsigned value stored in specified address
  * @note The input address must be 16-bit aligned
  */
#define M16(addr) (*((vu16 *) (addr)))

/**
  * @brief Get a 32-bit unsigned value from specified address
  * @param[in] addr Address to get 32-bit data from
  * @return  32-bit unsigned value stored in specified address
  * @note The input address must be 32-bit aligned
  */
#define M32(addr) (*((vu32 *) (addr)))

/**
  * @brief Set a 32-bit unsigned value to specified I/O port
  * @param[in] port Port address to set 32-bit data
  * @param[in] value Value to write to I/O port
  * @return  None
  * @note The output port must be 32-bit aligned
  */
#define outpw(port,value)     *((volatile unsigned int *)(port)) = value

/**
  * @brief Get a 32-bit unsigned value from specified I/O port
  * @param[in] port Port address to get 32-bit data from
  * @return  32-bit unsigned value stored in specified I/O port
  * @note The input port must be 32-bit aligned
  */
#define inpw(port)            (*((volatile unsigned int *)(port)))

/**
  * @brief Set a 16-bit unsigned value to specified I/O port
  * @param[in] port Port address to set 16-bit data
  * @param[in] value Value to write to I/O port
  * @return  None
  * @note The output port must be 16-bit aligned
  */
#define outps(port,value)     *((volatile unsigned short *)(port)) = value

/**
  * @brief Get a 16-bit unsigned value from specified I/O port
  * @param[in] port Port address to get 16-bit data from
  * @return  16-bit unsigned value stored in specified I/O port
  * @note The input port must be 16-bit aligned
  */
#define inps(port)            (*((volatile unsigned short *)(port)))

/**
  * @brief Set a 8-bit unsigned value to specified I/O port
  * @param[in] port Port address to set 8-bit data
  * @param[in] value Value to write to I/O port
  * @return  None
  */
#define outpb(port,value)     *((volatile unsigned char *)(port)) = value

/**
  * @brief Get a 8-bit unsigned value from specified I/O port
  * @param[in] port Port address to get 8-bit data from
  * @return  8-bit unsigned value stored in specified I/O port
  */
#define inpb(port)            (*((volatile unsigned char *)(port)))

/**
  * @brief Set a 32-bit unsigned value to specified I/O port
  * @param[in] port Port address to set 32-bit data
  * @param[in] value Value to write to I/O port
  * @return  None
  * @note The output port must be 32-bit aligned
  */
#define outp32(port,value)    *((volatile unsigned int *)(port)) = value

/**
  * @brief Get a 32-bit unsigned value from specified I/O port
  * @param[in] port Port address to get 32-bit data from
  * @return  32-bit unsigned value stored in specified I/O port
  * @note The input port must be 32-bit aligned
  */
#define inp32(port)           (*((volatile unsigned int *)(port)))

/**
  * @brief Set a 16-bit unsigned value to specified I/O port
  * @param[in] port Port address to set 16-bit data
  * @param[in] value Value to write to I/O port
  * @return  None
  * @note The output port must be 16-bit aligned
  */
#define outp16(port,value)    *((volatile unsigned short *)(port)) = value

/**
  * @brief Get a 16-bit unsigned value from specified I/O port
  * @param[in] port Port address to get 16-bit data from
  * @return  16-bit unsigned value stored in specified I/O port
  * @note The input port must be 16-bit aligned
  */
#define inp16(port)           (*((volatile unsigned short *)(port)))

/**
  * @brief Set a 8-bit unsigned value to specified I/O port
  * @param[in] port Port address to set 8-bit data
  * @param[in] value Value to write to I/O port
  * @return  None
  */
#define outp8(port,value)     *((volatile unsigned char *)(port)) = value

/**
  * @brief Get a 8-bit unsigned value from specified I/O port
  * @param[in] port Port address to get 8-bit data from
  * @return  8-bit unsigned value stored in specified I/O port
  */
#define inp8(port)            (*((volatile unsigned char *)(port)))

/******************************************************************************/
/*                Legacy Constants                                            */
/******************************************************************************/

#ifndef NULL
#define NULL           (0)      ///< NULL pointer
#endif

#define SET           (1)      ///< Boolean true
#define RESET         (0)      ///< Boolean false

#define TRUE           (1)      ///< Boolean true, define to use in API parameters or return value
#define FALSE          (0)      ///< Boolean false, define to use in API parameters or return value

#define ENABLE         (1)      ///< Enable, define to use in API parameters
#define DISABLE        (0)      ///< Disable, define to use in API parameters

/* Define one bit mask */
#define BIT0     (0x00000001)       ///< Bit 0 mask of an 32 bit integer
#define BIT1     (0x00000002)       ///< Bit 1 mask of an 32 bit integer
#define BIT2     (0x00000004)       ///< Bit 2 mask of an 32 bit integer
#define BIT3     (0x00000008)       ///< Bit 3 mask of an 32 bit integer
#define BIT4     (0x00000010)       ///< Bit 4 mask of an 32 bit integer
#define BIT5     (0x00000020)       ///< Bit 5 mask of an 32 bit integer
#define BIT6     (0x00000040)       ///< Bit 6 mask of an 32 bit integer
#define BIT7     (0x00000080)       ///< Bit 7 mask of an 32 bit integer
#define BIT8     (0x00000100)       ///< Bit 8 mask of an 32 bit integer
#define BIT9     (0x00000200)       ///< Bit 9 mask of an 32 bit integer
#define BIT10    (0x00000400)       ///< Bit 10 mask of an 32 bit integer
#define BIT11    (0x00000800)       ///< Bit 11 mask of an 32 bit integer
#define BIT12    (0x00001000)       ///< Bit 12 mask of an 32 bit integer
#define BIT13    (0x00002000)       ///< Bit 13 mask of an 32 bit integer
#define BIT14    (0x00004000)       ///< Bit 14 mask of an 32 bit integer
#define BIT15    (0x00008000)       ///< Bit 15 mask of an 32 bit integer
#define BIT16    (0x00010000)       ///< Bit 16 mask of an 32 bit integer
#define BIT17    (0x00020000)       ///< Bit 17 mask of an 32 bit integer
#define BIT18    (0x00040000)       ///< Bit 18 mask of an 32 bit integer
#define BIT19    (0x00080000)       ///< Bit 19 mask of an 32 bit integer
#define BIT20    (0x00100000)       ///< Bit 20 mask of an 32 bit integer
#define BIT21    (0x00200000)       ///< Bit 21 mask of an 32 bit integer
#define BIT22    (0x00400000)       ///< Bit 22 mask of an 32 bit integer
#define BIT23    (0x00800000)       ///< Bit 23 mask of an 32 bit integer
#define BIT24    (0x01000000)       ///< Bit 24 mask of an 32 bit integer
#define BIT25    (0x02000000)       ///< Bit 25 mask of an 32 bit integer
#define BIT26    (0x04000000)       ///< Bit 26 mask of an 32 bit integer
#define BIT27    (0x08000000)       ///< Bit 27 mask of an 32 bit integer
#define BIT28    (0x10000000)       ///< Bit 28 mask of an 32 bit integer
#define BIT29    (0x20000000)       ///< Bit 29 mask of an 32 bit integer
#define BIT30    (0x40000000)       ///< Bit 30 mask of an 32 bit integer
#define BIT31    (0x80000000)       ///< Bit 31 mask of an 32 bit integer

/* Byte Mask Definitions */
#define BYTE0_Msk              (0x000000FF)         ///< Mask to get bit0~bit7 from a 32 bit integer
#define BYTE1_Msk              (0x0000FF00)         ///< Mask to get bit8~bit15 from a 32 bit integer
#define BYTE2_Msk              (0x00FF0000)         ///< Mask to get bit16~bit23 from a 32 bit integer
#define BYTE3_Msk              (0xFF000000)         ///< Mask to get bit24~bit31 from a 32 bit integer

#define GET_BYTE0(u32Param)    ((u32Param & BYTE0_Msk)      )  /*!< Extract Byte 0 (Bit  0~ 7) from parameter u32Param */
#define GET_BYTE1(u32Param)    ((u32Param & BYTE1_Msk) >>  8)  /*!< Extract Byte 1 (Bit  8~15) from parameter u32Param */
#define GET_BYTE2(u32Param)    ((u32Param & BYTE2_Msk) >> 16)  /*!< Extract Byte 2 (Bit 16~23) from parameter u32Param */
#define GET_BYTE3(u32Param)    ((u32Param & BYTE3_Msk) >> 24)  /*!< Extract Byte 3 (Bit 24~31) from parameter u32Param */

#ifdef __cplusplus
}
#endif


/******************************************************************************/
/*                         Peripheral header files                            */
/******************************************************************************/
#include "clk.h"
#include "gpio.h"
//#include "i2c.h"
//#include "pwm.h"
//#include "rtc.h"
//#include "spi.h"
#include "timer.h"
//#include "uart.h"
//#include "wdt.h"
//#include "audio.h"
//#include "lcd.h"
//#include "adc.h"
//#include "usb.h"


//#define		USB_DP_PULL_TEST	1
#endif
