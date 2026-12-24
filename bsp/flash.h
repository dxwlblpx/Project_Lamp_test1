#ifndef __FLASH_H
#define __FLASH_H

#include "main.h"

#define PARAM_PAGE_ADDR   0x0800FC00UL   // 最后一页起始地址（64KB - 1KB）
#define PARAM_PAGE_SIZE   1024            // F103 中容量系列每页 1KB
#define PARAM_MAGIC       0xA5            // 魔数，用于判断数据是否有效

typedef struct {
    uint8_t magic;       // 0xA5 表示这条记录有效
    uint8_t power;       // 0关 1开
    uint8_t color;       // 0冷 1暖
    uint8_t brightness;  // 1~4档
} LampParam_t;           // 共4字节

void Flash_SaveState(uint8_t power, uint8_t color, uint8_t brightness);
uint8_t Flash_LoadState(uint8_t *power, uint8_t *color, uint8_t *brightness);
void Flash_ClearParamPage(void);

#endif
