#ifndef _LFS_PORT_H_
#define _LFS_PORT_H_

#include "lfs.h"

#define LFS_FLASH_START_ADRRESS     0xC8000
#define HAL_FLASH_BLOCK_SIZE        0x1000
#define LFS_FLASH_SIZE              HAL_FLASH_BLOCK_SIZE * 48

#define LFS_RAM_SIZE                256

extern lfs_t lfs;

void    lfs_custom_init(void);
int32_t lfs_free_size(void);

#endif
