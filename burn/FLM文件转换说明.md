# FLM 文件转换为 pyOCD Flash 算法 - 操作说明

## 1. 什么是 FLM 文件

`.FLM` 文件是 Keil MDK 的 Flash 算法描述文件，本质是一个 **ELF 格式的二进制文件**。
里面包含：

- **Flash 算法机器码**（.text 段）：在目标芯片 RAM 中运行，执行实际的擦除/编程操作
- **函数入口地址**（符号表）：Init / UnInit / EraseSector / ProgramPage / EraseAll 等
- **配置数据**（.data 段）：Flash 起始地址、大小、扇区大小、页大小等

pyOCD 不直接支持 FLM 文件，需要将其内容提取为 Python 字典格式（`fr30xx_algo.py`）。

---

## 2. 转换流程总览

```
FR30xx.FLM (ELF)
    │
    ├─ 1. 提取 .text 段机器码 → instructions 列表
    ├─ 2. 提取符号表 → pc_init / pc_unInit / pc_erase_sector / pc_program_page / pc_eraseAll
    ├─ 3. 提取 .data 段配置 → flash_start / flash_size / sector_sizes / page_size
    └─ 4. 组装成 Python 字典 → fr30xx_algo.py
```

---

## 3. 所需工具

- **arm-none-eabi-objdump** 或 **arm-none-eabi-readelf**（GCC ARM 工具链）
- Python 3（用 pyelftools 解析 ELF 也行）
- 或者直接用 Keil 自带的 fromelf 工具

```bat
:: 检查是否有 arm-none-eabi 工具链
arm-none-eabi-objdump --version
```

如果没有，可以用 Python 的 `pyelftools` 库：
```bat
pip install pyelftools
```

---

## 4. 逐步操作

### 步骤 1：查看 FLM 的 ELF 头和段信息

```bat
arm-none-eabi-readelf -h FR30xx.FLM
arm-none-eabi-readelf -S FR30xx.FLM
```

关注：
- `.text` 段的文件偏移（offset）和大小（size）→ 这是算法机器码
- `.data` 段的文件偏移和大小 → 这是配置数据（Flash 几何信息）

### 步骤 2：提取符号表（函数入口地址）

```bat
arm-none-eabi-objdump -t FR30xx.FLM
:: 或
arm-none-eabi-nm FR30xx.FLM
```

找到以下符号的地址（这些就是要填入 algo 字典的 pc_xxx 值）：

| 符号名 | algo 字典键 | 说明 |
|--------|------------|------|
| `Init` | `pc_init` | 算法初始化入口 |
| `UnInit` | `pc_unInit` | 算法反初始化入口 |
| `EraseSector` | `pc_erase_sector` | 扇区擦除入口 |
| `ProgramPage` | `pc_program_page` | 页编程入口 |
| `EraseAll` | `pc_eraseAll` | 全片擦除入口（可能无效） |

符号地址通常是 Thumb 模式（bit0=1），pyOCD 会自动处理。

### 步骤 3：提取 .text 段机器码

用 Python 提取 .text 段并转换为 32 位整数列表：

```python
from elftools.elf.elffile import ELFFile

with open('FR30xx.FLM', 'rb') as f:
    elf = ELFFile(f)
    text_section = elf.get_section_by_name('.text')
    code_bytes = text_section.data()
    
    # 转换为 32 位整数列表（小端序）
    instructions = []
    for i in range(0, len(code_bytes), 4):
        word = int.from_bytes(code_bytes[i:i+4], 'little')
        instructions.append(word)
    
    print(f"代码大小: {len(code_bytes)} bytes, {len(instructions)} words")
    print(f"前 4 个 word: {[hex(x) for x in instructions[:4]]}")
```

### 步骤 4：提取 .data 段配置

FLM 的 `.data` 段包含一个 Flash 配置结构体，格式如下（Keil FlashDev 结构体）：

```
偏移 0x00:  Flash 起始地址 (4 bytes, 小端)
偏移 0x04:  Flash 大小 (4 bytes)
偏移 0x08:  页大小 (4 bytes)
偏移 0x0C:  擦除扇区大小 (4 bytes)
...后续保留字段
```

```python
from elftools.elf.elffile import ELFFile
import struct

with open('FR30xx.FLM', 'rb') as f:
    elf = ELFFile(f)
    data_section = elf.get_section_by_name('.data')
    data = data_section.data()
    
    flash_start = struct.unpack_from('<I', data, 0)[0]
    flash_size = struct.unpack_from('<I', data, 4)[0]
    page_size = struct.unpack_from('<I', data, 8)[0]
    sector_size = struct.unpack_from('<I', data, 0xC)[0]
    
    print(f"flash_start = 0x{flash_start:08x}")
    print(f"flash_size  = 0x{flash_size:08x}")
    print(f"page_size  = 0x{page_size:08x}")
    print(f"sector_size = 0x{sector_size:08x}")
```

### 步骤 5：确定 RAM 加载地址

Flash 算法需要加载到目标芯片的 RAM 中运行。FR30xx 的 RAM 起始地址是 `0x20000000`。

- `load_address` = `0x20000000`（RAM 起始）
- `begin_stack` = `0x20001f40`（栈顶，RAM 高地址区）
- `end_stack` = `0x20000f40`（栈底）
- `static_base` = `load_address + 4 + ro_size`（静态数据基址）

`ro_size` 从符号表中的 `Image$$ER_IROM1$$RO$$Length` 或 ELF 段大小获取。

### 步骤 6：组装 fr30xx_algo.py

将以上信息组装成 Python 字典：

```python
FLASH_ALGO_FR30XX = {
    'load_address': 0x20000000,          # RAM 加载地址
    'instructions': [                     # 从 .text 段提取的机器码
        0xe7fdbe00,
        0x2404b510,
        0x040bf2ce,
        # ... 所有机器码 ...
    ],
    'pc_init': 0x20000005,               # Init 函数地址（Thumb）
    'pc_unInit': 0x2000006d,             # UnInit 函数地址
    'pc_program_page': 0x20000099,        # ProgramPage 函数地址
    'pc_erase_sector': 0x2000007d,       # EraseSector 函数地址
    'pc_eraseAll': 0x20000071,           # EraseAll 函数地址（可能无效）
    'static_base': 0x20000000 + 0x4 + 0xd20,  # 静态数据基址
    'begin_stack': 0x20001f40,           # 栈顶
    'end_stack': 0x20000f40,             # 栈底
    'page_size': 0x100,                  # 页大小 256 bytes
    'analyzer_supported': False,         # 不支持 CRC 分析器
    'analyzer_address': 0x00000000,
    'page_buffers': [0x20000d40, 0x20000e40],  # 编程缓冲区地址
    'min_program_length': 0x100,        # 最小编程长度
    'ro_start': 0x4,                     # .text 段在文件中的偏移
    'ro_size': 0xd20,                    # .text 段大小
    'rw_start': 0xd24,                   # .data 段偏移
    'rw_size': 0x8,
    'zi_start': 0xd2c,
    'zi_size': 0x8,
    'flash_start': 0x8000000,            # Flash 起始地址
    'flash_size': 0x1000000,             # Flash 大小（按实际改）
    'sector_sizes': ((0x0, 0x1000),),    # 扇区大小：4KB
}
```

---

## 5. 一键提取脚本

以下 Python 脚本可以自动从 FLM 文件提取所有信息并生成 algo 字典：

```python
#!/usr/bin/env python3
"""
从 FLM 文件提取 Flash 算法信息，生成 fr30xx_algo.py
需要: pip install pyelftools
"""
import sys
import struct
from elftools.elf.elffile import ELFFile

def extract_algo(flm_path, ram_base=0x20000000):
    with open(flm_path, 'rb') as f:
        elf = ELFFile(f)
        
        # 1. 提取 .text 段机器码
        text = elf.get_section_by_name('.text')
        code = text.data()
        instructions = [
            struct.unpack_from('<I', code, i)[0]
            for i in range(0, len(code), 4)
        ]
        ro_start = text['sh_offset']
        ro_size = len(code)
        
        # 2. 提取 .data 段配置
        data_sec = elf.get_section_by_name('.data')
        data = data_sec.data()
        flash_start = struct.unpack_from('<I', data, 0)[0]
        flash_size = struct.unpack_from('<I', data, 4)[0]
        page_size = struct.unpack_from('<I', data, 8)[0]
        sector_size = struct.unpack_from('<I', data, 0xC)[0]
        
        # 3. 提取符号表
        symbols = {}
        for section in elf.iter_sections():
            if hasattr(section, 'iter_symbols'):
                for sym in section.iter_symbols():
                    if sym.name in ('Init', 'UnInit', 'EraseSector', 
                                   'ProgramPage', 'EraseAll'):
                        symbols[sym.name] = sym['st_value']
        
        # 4. 组装 algo 字典
        algo = {
            'load_address': ram_base,
            'instructions': instructions,
            'pc_init': symbols.get('Init', 0),
            'pc_unInit': symbols.get('UnInit', 0),
            'pc_program_page': symbols.get('ProgramPage', 0),
            'pc_erase_sector': symbols.get('EraseSector', 0),
            'pc_eraseAll': symbols.get('EraseAll', 0),
            'static_base': ram_base + 4 + ro_size,
            'begin_stack': ram_base + 0x1f40,
            'end_stack': ram_base + 0x0f40,
            'page_size': page_size,
            'analyzer_supported': False,
            'analyzer_address': 0,
            'page_buffers': [ram_base + 0xd40, ram_base + 0xe40],
            'min_program_length': page_size,
            'ro_start': ro_start,
            'ro_size': ro_size,
            'rw_start': ro_start + ro_size,
            'rw_size': len(data),
            'zi_start': ro_start + ro_size + len(data),
            'zi_size': 8,
            'flash_start': flash_start,
            'flash_size': flash_size,
            'sector_sizes': ((0x0, sector_size),),
        }
        
        return algo

def main():
    flm = sys.argv[1] if len(sys.argv) > 1 else 'FR30xx.FLM'
    algo = extract_algo(flm)
    
    print(f"# 从 {flm} 提取的 Flash 算法")
    print(f"FLASH_ALGO_FR30XX = {{")
    for k, v in algo.items():
        if k == 'instructions':
            print(f"    '{k}': [")
            for i in range(0, len(v), 8):
                line = ', '.join(f'0x{w:08x}' for w in v[i:i+8])
                print(f"        {line},")
            print(f"    ],")
        else:
            if isinstance(v, str):
                print(f"    '{k}': '{v}',")
            else:
                print(f"    '{k}': {v}," if isinstance(v, bool) else f"    '{k}': 0x{v:x},")
    print(f"}}")

if __name__ == '__main__':
    main()
```

使用方法：
```bat
pip install pyelftools
python extract_flm.py FR30xx.FLM > fr30xx_algo.py
```

---

## 6. 字段说明

### 核心 字段

| 字段 | 类型 | 说明 |
|------|------|------|
| `load_address` | int | 算法加载到 RAM 的起始地址（FR30xx: 0x20000000） |
| `instructions` | list[int] | 机器码，每元素 4 字节（32 位小端序） |
| `pc_init` | int | Init 函数入口（Thumb 地址，bit0=1） |
| `pc_unInit` | int | UnInit 函数入口 |
| `pc_program_page` | int | ProgramPage 函数入口 |
| `pc_erase_sector` | int | EraseSector 函数入口 |
| `pc_eraseAll` | int | EraseAll 函数入口（FR30xx 的 eraseAll 无效，不用） |

### RAM 布局字段

| 字段 | 说明 |
|------|------|
| `static_base` | 静态数据基址 = load_address + 4 + ro_size |
| `begin_stack` | 栈顶（高地址） |
| `end_stack` | 栈底（低地址） |
| `page_buffers` | 编程缓冲区地址列表（双缓冲） |

### Flash 几何字段

| 字段 | 说明 |
|------|------|
| `page_size` | 页大小（FR30xx: 0x100 = 256B） |
| `min_program_length` | 最小编程长度（通常 = page_size） |
| `flash_start` | Flash 起始地址（FR30xx: 0x08000000） |
| `flash_size` | Flash 总大小（按实际改，FR30xx 实测 2MB） |
| `sector_sizes` | 扇区大小列表，格式 `((偏移, 大小),)` |

### 段信息字段

| 字段 | 说明 |
|------|------|
| `ro_start` | .text 段在 ELF 文件中的偏移 |
| `ro_size` | .text 段大小 |
| `rw_start` | .data 段偏移 |
| `rw_size` | .data 段大小 |
| `zi_start` | .bss 段偏移 |
| `zi_size` | .bss 段大小 |

### 分析器字段

| 字段 | 说明 |
|------|------|
| `analyzer_supported` | 是否支持 CRC 分析器（FR30xx: False） |
| `analyzer_address` | CRC 分析器地址（不支持则为 0） |

---

## 7. 验证提取结果

生成 `fr30xx_algo.py` 后，用以下命令验证算法是否正确：

```bat
:: 1. 查看 target 是否正确加载
python pyocd_fr30xx.py commander -c "list"

:: 2. 连接并读 Flash 前 16 个字
python pyocd_fr30xx.py commander -c "read32 0x08000000 16"

:: 3. 擦除一个扇区并验证
python pyocd_fr30xx.py commander -c "erase_sector 0x08000000"

:: 4. 烧录固件
python pyocd_fr30xx.py load Project_burn.bin

:: 5. 校验
python verify_flash.py
```

如果以上全部成功，说明 FLM 提取正确。

---

## 8. 常见问题

### Q: 提取后烧录报 "flash algo not responding"
**A**: 检查 `load_address` 是否在有效 RAM 范围内，`pc_init` 地址是否正确（Thumb 模式 bit0=1）。

### Q: EraseAll 不工作
**A**: 部分 FLM 的 EraseAll 函数实现不完整（FR30xx 就是这样）。pyOCD 配置 `chip_erase: sector` 改用扇区擦除即可。

### Q: 换了不同型号芯片怎么改
**A**: 
1. 用本文方法从新芯片的 FLM 提取算法
2. 修改 `fr30xx_target.py` 中的 `REAL_FLASH_SIZE` 和 RAM 映射
3. 修改 `pyocd.yaml` 中的 `target_override`（如果改了 target 名）

### Q: 没有 arm-none-eabi 工具链
**A**: 用 Python 的 pyelftools 库即可，不需要 GCC 工具链。`pip install pyelftools` 然后跑上面的提取脚本。
