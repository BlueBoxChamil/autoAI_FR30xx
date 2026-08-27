"""
Author: BlueboxChamil
Date: 2026-08-27 14:08:12
LastEditTime: 2026-08-27 14:10:31
FilePath: \fr30xx_target.py
Description:
Copyright (c) 2026 by BlueboxChamil, All Rights Reserved.
"""

"""
Author: BlueboxChamil
Date: 2026-08-27 14:06:48
LastEditTime: 2026-08-27 14:06:57
FilePath: \scripts\fr30xx_target.py
Description:
Copyright (c) 2026 by BlueboxChamil, All Rights Reserved.
"""

from pyocd.coresight.coresight_target import CoreSightTarget
from pyocd.core.memory_map import FlashRegion, RamRegion, MemoryMap
from fr30xx_algo import FLASH_ALGO_FR30XX

REAL_FLASH_SIZE = 0x00200000   # 按实际大小改

print("========== FR30XX TARGET LOADED ==========")
print("FLASH START:", hex(FLASH_ALGO_FR30XX['flash_start']))
print("FLASH SIZE :", hex(REAL_FLASH_SIZE))

class FR30xx(CoreSightTarget):
    VENDOR = "Generic"

    MEMORY_MAP = MemoryMap(
        FlashRegion(
            start=FLASH_ALGO_FR30XX['flash_start'],
            length=REAL_FLASH_SIZE,
            blocksize=FLASH_ALGO_FR30XX['sector_sizes'][0][1],  # ← 改这里，之前叫 sector_size 是错的
            page_size=FLASH_ALGO_FR30XX['page_size'],
            is_boot_memory=True,
            algo=FLASH_ALGO_FR30XX,
        ),
        RamRegion(start=0x20000000, length=0x00040000),
    )

    def __init__(self, session):
        # 必须把 self.MEMORY_MAP 传给父类，否则会 fallback 到默认 Cortex-M 内存映射，
        # 导致擦除/烧录找不到 Flash 区域（pyOCD 0.45 行为，参考 target_HC32F115.py 等内置 target）
        super(FR30xx, self).__init__(session, self.MEMORY_MAP)
