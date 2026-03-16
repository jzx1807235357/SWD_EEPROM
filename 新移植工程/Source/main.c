#include "cw3802.h"

//////////////////////////////////////////////////////////
/**********************************************/
//  EEPROM/FLASH读写样例
//  支持FLASH通过SWD读写
//  EEPROM数据存储区: 0x00010000 - 0x000100FF (256B)
//  主FLASH(MTP)程序区: 0x00000000 - 0x0000FFFF (64KB)
/**********************************************/
//////////////////////////////////////////////////////////

/* 寄存器地址定义 */
#define EEPROM_CR1_ADDR         0x0000FFFCul   // EEPROM控制寄存器CR1（SWD/FLASH权限核心控制）
#define EEPROM_CR2_ADDR         0x04000040ul   // EEPROM/FLASH写操作解锁寄存器CR2
#define MTP_VOLTAGE_CTRL_ADDR   0x10000150ul   // MTP写电压控制寄存器

/* 存储区地址定义 */
#define EEPROM_BASE_ADDR        0x00010000ul   // EEPROM数据存储区起始地址
#define EEPROM_END_ADDR         0x000100FFul   // EEPROM数据存储区结束地址
#define FLASH_BASE_ADDR         0x00000000ul   // 主FLASH(MTP)程序区起始地址
#define FLASH_END_ADDR          0x0000FFFFul   // 主FLASH(MTP)程序区结束地址

/* CR2解锁值定义 */
#define CR2_UNLOCK_EEPROM       0x0000000Aul   // 解锁EEPROM写权限
#define CR2_UNLOCK_FLASH        0x00000005ul   // 解锁主FLASH(MTP)写权限

/**
 * @brief  配置SWD可自由读写FLASH的权限
 * @note   必须在操作FLASH前调用，配置CR1寄存器确保SWD读写权限
 *         警告：绝对不要向CR1写入位30和位28不同的值，否则SWD读FLASH权限会被永久锁定
 */
void SWD_FLASH_Permission_Init(void)
{
    /* 步骤1: 解锁EEPROM写权限，以便修改CR1寄存器 */
    *(vu32*)EEPROM_CR2_ADDR = CR2_UNLOCK_EEPROM;
    __nop(); __nop(); __nop(); __nop();
    
    /* 步骤2: 配置CR1寄存器，确保SWD可自由读写FLASH
     * 写入0x00000000确保：
     * - 位30=位28=0（SWD读FLASH权限解锁）
     * - 位27=位26=0（FLASH写权限解锁）
     */
    *(vu32*)EEPROM_CR1_ADDR = 0x00000000ul;
    __nop(); __nop(); __nop(); __nop();
    
    /* 步骤3: 关闭EEPROM写权限 */
    *(vu32*)EEPROM_CR2_ADDR = 0x00000000ul;
    __nop(); __nop(); __nop(); __nop();
}

/**
 * @brief  写入EEPROM数据
 * @param  EEPaddr: EEPROM地址（0x10000~0x100FF）
 * @param  Udata: 要写入的32位数据
 * @retval 0: 成功, 非0: 失败
 */
int EEPROM_WriteData(vu32 EEPaddr, vu32 Udata)
{
    uint32_t r_data;
    
    /* 写入数据 */
    *(vu32*)(EEPaddr) = Udata;
    
    /* 读回校验 */
    r_data = *(vu32*)(EEPaddr);
    if (r_data != Udata)
    {
        return 1;  // 校验失败
    }
    
    return 0;  // 成功
}

/**
 * @brief  EEPROM写入操作（带解锁/锁定）
 * @param  addr: EEPROM地址
 * @param  data: 要写入的数据
 * @retval 0: 成功, 非0: 失败
 */
int EEPROM_Write(vu32 addr, vu32 data)
{
    int result;
    
    /* 使能MTP写电压 */
    *(vu32*)MTP_VOLTAGE_CTRL_ADDR &= ~BIT10;
    __nop(); __nop(); __nop(); __nop();
    
    /* 解锁EEPROM写权限 */
    *(vu32*)EEPROM_CR2_ADDR = CR2_UNLOCK_EEPROM;
    __nop(); __nop(); __nop(); __nop();
    
    /* 执行写入 */
    result = EEPROM_WriteData(addr, data);
    
    /* 关闭EEPROM写权限 */
    *(vu32*)EEPROM_CR2_ADDR = 0x00000000ul;
    __nop(); __nop(); __nop(); __nop();
    
    /* 关闭MTP写电压 */
    *(vu32*)MTP_VOLTAGE_CTRL_ADDR |= BIT10;
    __nop(); __nop(); __nop(); __nop();
    
    return result;
}

/**
 * @brief  FLASH写入操作（带解锁/锁定）
 * @param  addr: FLASH地址（0x00000000~0x0000FFFF）
 * @param  data: 要写入的32位数据
 * @retval 0: 成功, 非0: 失败
 */
int FLASH_Write(vu32 addr, vu32 data)
{
    uint32_t r_data;
    int result = 0;
    
    /* 使能MTP写电压 */
    *(vu32*)MTP_VOLTAGE_CTRL_ADDR &= ~BIT10;
    __nop(); __nop(); __nop(); __nop();
    
    /* 解锁FLASH写权限 */
    *(vu32*)EEPROM_CR2_ADDR = CR2_UNLOCK_FLASH;
    __nop(); __nop(); __nop(); __nop();
    
    /* 写入数据 */
    *(vu32*)(addr) = data;
    __nop(); __nop(); __nop(); __nop();
    
    /* 读回校验 */
    r_data = *(vu32*)(addr);
    if (r_data != data)
    {
        result = 1;  // 校验失败
    }
    
    /* 关闭FLASH写权限 */
    *(vu32*)EEPROM_CR2_ADDR = 0x00000000ul;
    __nop(); __nop(); __nop(); __nop();
    
    /* 关闭MTP写电压 */
    *(vu32*)MTP_VOLTAGE_CTRL_ADDR |= BIT10;
    __nop(); __nop(); __nop(); __nop();
    
    return result;
}

/**
 * @brief  从EEPROM读取数据
 * @param  addr: EEPROM地址（0x10000~0x100FF）
 * @retval 读取的32位数据
 */
uint32_t EEPROM_Read(vu32 addr)
{
    return *(vu32*)(addr);
}

/**
 * @brief  从FLASH读取数据
 * @param  addr: FLASH地址（0x00000000~0x0000FFFF）
 * @retval 读取的32位数据
 */
uint32_t FLASH_Read(vu32 addr)
{
    return *(vu32*)(addr);
}

/**
 * @brief  Main entry point
 */
int main(void)
{
    uint32_t read_val;
    int result;
    
    /* 配置SWD可自由读写FLASH的权限 */
    SWD_FLASH_Permission_Init();
    
    /**********************************************/
    /* EEPROM写入测试：向0x10000写入0xAA55AA55 */
    /**********************************************/
    result = EEPROM_Write(EEPROM_BASE_ADDR, 0xAA55AA55ul);
    
    /* 读回验证 */
    read_val = EEPROM_Read(EEPROM_BASE_ADDR);
    
    /**********************************************/
    /* 主循环 */
    /**********************************************/
    while(1)
    {
        /* 可在此添加其他功能 */
        ;
    }
}