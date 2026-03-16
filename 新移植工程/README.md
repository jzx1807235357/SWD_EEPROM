# SWD_EEPROM

CW3802芯片EEPROM/FLASH读写驱动，支持SWD读写FLASH。

## 功能特性

- EEPROM数据存储区读写 (0x00010000 - 0x000100FF, 256B)
- 主FLASH(MTP)程序区读写 (0x00000000 - 0x0000FFFF, 64KB)
- SWD调试接口读写FLASH权限配置

## 寄存器说明

| 寄存器 | 地址 | 功能 |
|--------|------|------|
| CR1 | 0x0000FFFC | SWD/FLASH权限控制 |
| CR2 | 0x04000040 | 写解锁 (0xA=EEPROM, 0x5=FLASH) |

## API

```c
void SWD_FLASH_Permission_Init(void);  // 配置SWD读写FLASH权限
int EEPROM_Write(vu32 addr, vu32 data); // EEPROM写入
uint32_t EEPROM_Read(vu32 addr);        // EEPROM读取
int FLASH_Write(vu32 addr, vu32 data);  // FLASH写入
uint32_t FLASH_Read(vu32 addr);         // FLASH读取
```
