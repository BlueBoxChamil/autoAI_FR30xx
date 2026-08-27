"""
Author: BlueboxChamil
Description: 验证 flash 内容与 bin 文件是否一致
            使用 pyOCD API 直接读取 flash 并逐字节比对
Usage:
    python verify_flash.py [bin文件路径] [probe_uid]
    不传参数则默认 Project_burn.bin + 自动选择唯一 probe
"""
import sys
import os
import time
import functools

# Windows console defaults to GBK; pyOCD logs contain non-ASCII chars -> errors.
# Force UTF-8 BEFORE importing pyOCD. write_through=True = real-time progress bars.
if sys.platform == "win32":
    os.environ.setdefault("PYTHONIOENCODING", "utf-8")
    try:
        sys.stdout.reconfigure(encoding="utf-8", errors="replace", write_through=True)
        sys.stderr.reconfigure(encoding="utf-8", errors="replace", write_through=True)
    except AttributeError:
        pass

import pyocd.target as target_pkg
import pyocd.target.builtin as builtin
from fr30xx_target import FR30xx

# 注册自定义 target（和 pyocd_fr30xx.py 一致）
name = target_pkg.normalise_target_type_name("fr30xx")
builtin.BUILTIN_TARGETS[name] = FR30xx
target_pkg.TARGET[name] = FR30xx

from pyocd.core.helpers import ConnectHelper

# conda run 会缓冲 stdout，导致输出迟迟不显示；强制 flush
print = functools.partial(print, flush=True)

FLASH_BASE = 0x08000000
# 100kHz is 100% reliable for this DAPLink + FR30xx MINDP combo.
# 1MHz is intermittent (~50% No ACK on cold connect); not worth the hassle for verify.
FREQ = 100000
RETRIES = 3          # SWD port sometimes needs a moment between connections
RETRY_DELAY = 2.0    # seconds between retries (2s lets SWD port recover)
# Read chunk size: 4KB balances speed and stability
CHUNK = 0x1000


def _open_session(unique_id, retries=3, delay=2.0):
    """Connect using config file settings (same as PyOCDTool), with retries."""
    for attempt in range(retries):
        if attempt > 0:
            print(f"  等待 {delay}s 后重试...")
            time.sleep(delay)
        try:
            # Don't pass explicit options; let pyocd.yaml provide all settings
            # (same connection logic as `python pyocd_fr30xx.py load`)
            session = ConnectHelper.session_with_chosen_probe(
                unique_id=unique_id,  # None = auto-select single probe
                auto_open=False,      # we open manually to catch exceptions
            )
            if session is None:
                continue
            session.open()
            return session
        except Exception as e:
            print(f"  尝试 {attempt+1}/{retries} 失败: {str(e)[:80]}")
            try:
                session.close()
            except Exception:
                pass
    return None


def main():
    # 解析参数：[bin路径] [probe_uid]，都可省
    bin_path = sys.argv[1] if len(sys.argv) > 1 else "Project_burn.bin"
    unique_id = sys.argv[2] if len(sys.argv) > 2 else None  # None=自动选

    # 读取 bin 文件
    with open(bin_path, "rb") as f:
        bin_data = f.read()
    bin_len = len(bin_data)
    print(f"bin 大小: {bin_len} bytes (0x{bin_len:x})")

    # Connect using config (100kHz, under-reset); retry 3x with 2s delay
    print(f"连接中 (重试{RETRIES}次, 间隔{RETRY_DELAY}s)...")
    session = _open_session(unique_id, retries=RETRIES, delay=RETRY_DELAY)
    if session is not None:
        print(f"  -> 连接成功")
    else:
        print("连不上，请检查接线和供电")
        sys.exit(1)

    with session:
        board = session.board
        target = board.target

        mem = target.get_memory_map().get_region_for_address(FLASH_BASE)
        print(f"flash region: {mem.name} start=0x{mem.start:x} end=0x{mem.end:x}")

        mismatch = 0
        offset = 0
        while offset < bin_len:
            size = min(CHUNK, bin_len - offset)
            addr = FLASH_BASE + offset
            try:
                data = target.read_memory_block8(addr, size)
            except Exception as e:
                print(f"读取 0x{addr:x} 失败: {e}")
                mismatch += size
                offset += size
                continue

            ref = bin_data[offset:offset+size]
            if bytes(data) != ref:
                for i in range(size):
                    if data[i] != ref[i]:
                        print(f"不一致 @ 0x{addr+i:x} (bin offset 0x{offset+i:x}): "
                              f"flash=0x{data[i]:02x} bin=0x{ref[i]:02x}")
                        mismatch += 1
                        if mismatch > 16:
                            print("... 不一致过多，停止详细打印")
                            break
                if mismatch <= 16:
                    for i in range(size):
                        if data[i] != ref[i]:
                            mismatch += 1
            offset += size
            # 进度
            if (offset // CHUNK) % 16 == 0:
                pct = offset * 100 // bin_len
                print(f"  进度 {pct:3d}%  offset=0x{offset:x}")

        print("=" * 50)
        if mismatch == 0:
            print(f"验证通过: flash 内容与 {bin_path} 完全一致 ({bin_len} bytes)")
        else:
            print(f"验证失败: 有 {mismatch} 字节不一致")
            sys.exit(2)


if __name__ == "__main__":
    main()
