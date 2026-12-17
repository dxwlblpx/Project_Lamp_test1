#include "main.h"
#include "flash.h"

void Flash_SaveState(uint8_t power, uint8_t color, uint8_t brightness)
{
    LampParam_t param;
    param.magic      = PARAM_MAGIC;
    param.power      = power;
    param.color      = color;
    param.brightness = brightness;

    // 1. 从页首开始扫描，找到第一个全 0xFF 的空位
    uint32_t addr = PARAM_PAGE_ADDR;
    while (addr < PARAM_PAGE_ADDR + PARAM_PAGE_SIZE) {
        // 读出一个字（4字节）判断是否为空
        uint32_t val = *(volatile uint32_t *)addr;
        if (val == 0xFFFFFFFF) break;   // 找到空位
        addr += sizeof(LampParam_t);    // 跳过已写记录
    }
	    HAL_FLASH_Unlock();
	    uint16_t *p = (uint16_t *)&param;
	    HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD, addr,     p[0]);
	    HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD, addr + 2, p[1]);
	    HAL_FLASH_Lock();
	    
    // 2. 如果整页写满了，擦除整页，从页首重新写
    if (addr >= PARAM_PAGE_ADDR + PARAM_PAGE_SIZE) {
         FLASH_EraseInitTypeDef erase;
         uint32_t page_error = 0;

	    erase.TypeErase   = FLASH_TYPEERASE_PAGES;
	    erase.PageAddress = PARAM_PAGE_ADDR;
	    erase.NbPages     = 1;

	    HAL_FLASH_Unlock();
	    HAL_FLASHEx_Erase(&erase, &page_error);
	    
	    if(HAL_FLASHEx_Erase(&erase, &page_error)!=HAL_OK){
		    HAL_FLASH_Lock();
		    return;
	    }
	    else{
	    addr =PARAM_PAGE_ADDR;
	    // 3. 写入 4 字节（按半字写两次，或按字写一次，取决于 HAL 函数）
	    // F103 用半字写入，把 4 字节拆成两个 uint16_t
	    uint16_t *p = (uint16_t *)&param;
	    HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD, addr,     p[0]);
	    HAL_FLASH_Program(FLASH_TYPEPROGRAM_HALFWORD, addr + 2, p[1]);
	    HAL_FLASH_Lock();
	    }
        
    }

}


//上电时用掉点前的状态去初始化

uint8_t Flash_LoadState(uint8_t *power, uint8_t *color, uint8_t *brightness)
{
    uint32_t addr = PARAM_PAGE_ADDR;
    uint32_t last_valid = 0;
    uint8_t found = 0;

    while (addr < PARAM_PAGE_ADDR + PARAM_PAGE_SIZE) {
        LampParam_t *p = (LampParam_t *)addr;
        if (p->magic == PARAM_MAGIC) {
            last_valid = addr;   // 记录最后一个有效记录的位置
            found = 1;
        }
        addr += sizeof(LampParam_t);
    }

    if (!found) return 0;        // 没有任何有效记录（首次上电）

    LampParam_t *last = (LampParam_t *)last_valid;
    *power      = last->power;
    *color      = last->color;
    *brightness = last->brightness;
    return 1;
}
