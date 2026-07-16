#ifndef __FLASH_H
#define __FLASH_H

#include "stm32f10x.h"

void FLASH_W(u32 add, u16 supplyVal, u16 drainVal);
u16 FLASH_R(u32 add);

#endif
