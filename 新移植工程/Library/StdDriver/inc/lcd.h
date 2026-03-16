#ifndef __LCD_H__
#define __LCD_H__

#include "cw3802.h"
#include <stdint.h>
#include <stdbool.h>


#define LCD_MUX_8X32     ((uint32_t) 0x00000000) /*!< 8 com * 32 seg */
#define LCD_MUX_6X34     ((uint32_t) 0x00000001) /*!< 6 com * 34 seg */
#define LCD_MUX_4X36     ((uint32_t) 0x00000002) /*!< 4 com * 36 seg */

#define LCD_DUTY_STATIC		((uint32_t) 0x00000000) /*!< static   */
#define LCD_DUTY_ONE_TWO	((uint32_t) 0x00000001) /*!< 1/2 duty */
#define LCD_DUTY_ONE_THRID	((uint32_t) 0x00000002) /*!< 1/3 duty */
#define LCD_DUTY_ONE_FOUR	((uint32_t) 0x00000003) /*!< 1/4 duty */
#define LCD_DUTY_ONE_FIFTH  ((uint32_t) 0x00000004) /*!< 1/5 duty */
#define LCD_DUTY_ONE_SIXTH  ((uint32_t) 0x00000005) /*!< 1/6 duty */
#define LCD_DUTY_ONE_SEVEN	((uint32_t) 0x00000006) /*!< 1/7 duty */
#define LCD_DUTY_ONE_EIGHT	((uint32_t) 0x00000007) /*!< 1/8 duty */

#define LCD_BIAS_STATIC     ((uint32_t) 0x00000000) /*!< Static bias */
#define LCD_BIAS_HALF       ((uint32_t) 0x00000001) /*!< 1/2 bias */
#define LCD_BIAS_THIRD      ((uint32_t) 0x00000002) /*!< 1/3 bias */
#define LCD_BIAS_FOUR       ((uint32_t) 0x00000003) /*!< 1/4 bias */

#define LCD_CPVOl_3V  	((uint32_t) 0x00000000) /*!< Set charge pump voltage to 3.0 V */
#define LCD_CPVOl_3_2V  ((uint32_t) 0x00000100) /*!< Set charge pump voltage to 3.2 V */
#define LCD_CPVOl_3_4V  ((uint32_t) 0x00000200) /*!< Set charge pump voltage to 3.4 V */
#define LCD_CPVOl_3_6V  ((uint32_t) 0x00000300) /*!< Set charge pump voltage to 3.6 V */
#define LCD_CPVOl_3_8V  ((uint32_t) 0x00000400) /*!< Set charge pump voltage to 3.8 V */
#define LCD_CPVOl_4V  	((uint32_t) 0x00000500) /*!< Set charge pump voltage to 4.0 V */
#define LCD_CPVOl_4_2V  ((uint32_t) 0x00000600) /*!< Set charge pump voltage to 4.2 V */
#define LCD_CPVOl_4_4V  ((uint32_t) 0x00000700) /*!< Set charge pump voltage to 4.4 V */

#define LCD_FCPRESC_DIV1 ((uint32_t) 0x00000000)    /*!< Set pre-scale divider value to 1 */
#define LCD_FCPRESC_DIV2 ((uint32_t) 0x00000004)    /*!< Set pre-scale divider value to 2 */
#define LCD_FCPRESC_DIV4 ((uint32_t) 0x00000008)    /*!< Set pre-scale divider value to 4 */
#define LCD_FCPRESC_DIV8 ((uint32_t) 0x0000000C)    /*!< Set pre-scale divider value to 8 */

#define LCD_FRAMECOUNT_INT  ((uint32_t) 0x00000001) /*!< Indicate frame count interrupt */
#define LCD_POWERDOWN_INT   ((uint32_t) 0x00000002) /*!< Indicate power down interrupt */
#define LCD_WAKEUP_INT   	((uint32_t) 0x00000004) /*!< Indicate wake up interrupt */
#define LCD_ALL_INT         ((uint32_t) 0x00000007) /*!< Indicate frame count & power down & wake up interrupt */

#define LCD_POWERDOWN_INT_REQ   ((uint32_t) 0x00000001) /*!< Indicate power down interrupt req */
#define LCD_WAKEUP_INT_REQ   	((uint32_t) 0x00000002) /*!< Indicate wake up interrupt req */
#define LCD_ALL_INT_REQ         ((uint32_t) 0x00000003) /*!< Indicate frame count & power down & wake up interrupt req */


#define LCD_CTL_DIS_Pos          15                                   /*!< LCD CTL: EN Posistion */
#define LCD_CTL_DIS_Msk          (0x1ul << LCD_CTL_DIS_Pos)            /*!< LCD CTL: EN Mask */

#define LCD_CTL_DISOF_Pos         15                                   /*!< LCD CTL: EN Posistion */
#define LCD_CTL_DISOF_Msk         (0x0ul << LCD_CTL_DISOF_Pos)            /*!< LCD CTL: EN Mask */


#define VLCD_DISOF_Pos         16                                   /*!< LCD CTL: EN Posistion */
#define VLCD_DISOF_Msk         (0x0ul << LCD_CTL_DISOF_Pos)            /*!< LCD CTL: EN Mask */

#define ERR_LCD_CAL_BLINK_FAIL      0xFFFF0000              /*!< Specifies that overflow to calculate the blinking frequency */

/**
 *    @brief    Get LCD Power Down interrupt flag.
 *
 *    @param    None
 *
 *    @return    LCD Power Down interrupt Flag.
 */
#define LCD_GET_PD_INT_FLAG()        ((LCD->FCSTS & LCD_FCSTS_PDSTS_Msk) >> LCD_FCSTS_PDSTS_Pos)

/**
 *    @brief    Clear LCD Power Down interrupt flag.
 *
 *    @param    None
 *
 *    @return   None.
 */
#define LCD_CLR_PD_INT_FLAG()        (LCD->FCSTS = LCD_FCSTS_PDSTS_Msk)

/**
 *    @brief    Get LCD Frame Count interrupt flag.
 *
 *    @param    None
 *
 *    @return    LCD Frame Count interrupt Flag.
 */
#define LCD_GET_FRAME_CNT_INT_FLAG()  ((LCD->FCSTS & LCD_FCSTS_FCSTS_Msk) >> LCD_FCSTS_FCSTS_Pos)

/**
 *    @brief    Clear LCD Frame Count interrupt flag.
 *
 *    @param    None
 *
 *    @return   None.
 */
#define LCD_CLR_FRAME_CNT_INT_FLAG()   (LCD->FCSTS = LCD_FCSTS_FCSTS_Msk)

/**
 *    @brief    Enable LCD Power Down Display function.
 *
 *    @param    None
 *
 *    @return   None.
 */
#define LCD_ENABLE_PD_DISPLAY()    (LCD->CTL |= LCD_CTL_PDDISP_EN_Msk)

/**
 *    @brief    Disable LCD Power Down Display function.
 *
 *    @param    None
 *
 *    @return   None.
 */
#define LCD_DISABLE_PD_DISPLAY()   (LCD->CTL &= ~LCD_CTL_PDDISP_EN_Msk)

typedef struct _LCD_InitStrcut
{
	uint32_t ComNum;
	uint32_t Duty;
	uint32_t BiasLevel;
	uint32_t DrivingVol;
	
}LCD_InitStrcut;

uint32_t LCD_EnableFrameCounter(uint32_t u32Count);
void LCD_DisableFrameCounter(void);
uint32_t LCD_EnableBlink(uint32_t u32ms);
void LCD_DisableBlink(void);
void LCD_EnableInt(uint32_t IntSrc);
void LCD_DisableInt(uint32_t IntSrc);
void LCD_EnableIntReq(uint32_t IntSrc);
void LCD_StructInit(LCD_InitStrcut *Initstruct);
void LCD_SetPixel(uint32_t u32Com, uint32_t u32Seg, uint32_t u32OnFlag);
void LCD_SetAllPixels(uint32_t u32OnOff);
void LCD_SetAllPixels_Hardware(uint32_t u32OnOff);
void LCD_Enable(void);
void LCD_Disable(void);
void LCD_EnableCP(void);
void LCD_DisableCP(void);
void LCD_DisplayON(void);
void LCD_SetPixel_U789(uint32_t u32Com, uint32_t u32Seg, uint32_t u32OnFlag);
void  VLCD_EnableSetVolt(void);
void  VLCD_DisableSetVolt(void);
void  VLCD_SetVolt(void);
#endif  /* __LCD_H__ */
