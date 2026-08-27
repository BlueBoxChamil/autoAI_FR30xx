"""
Author: BlueboxChamil
Date: 2026-08-27 14:08:18
LastEditTime: 2026-08-27 14:20:08
FilePath: \pyocd_fr30xx.py
Description: pyOCD entry, registers FR30xx custom target, with auto-retry on connect failure
Copyright (c) 2026 by BlueboxChamil, All Rights Reserved.
"""

import sys
import os

# Windows console defaults to GBK encoding; pyOCD logs contain non-ASCII chars
# that cause 'gbk codec can't decode byte 0xac...' errors.
# Must force UTF-8 BEFORE importing pyOCD so its logging handler uses UTF-8 streams.
# write_through=True makes progress bars update in real-time (not buffered until end).
if sys.platform == "win32":
    os.environ.setdefault("PYTHONIOENCODING", "utf-8")
    try:
        sys.stdout.reconfigure(encoding="utf-8", errors="replace", write_through=True)
        sys.stderr.reconfigure(encoding="utf-8", errors="replace", write_through=True)
    except AttributeError:
        pass  # old Python without reconfigure, skip

import pyocd.target as target_pkg
import pyocd.target.builtin as builtin
from fr30xx_target import FR30xx

# Register custom target (must register in both tables)
name = target_pkg.normalise_target_type_name("fr30xx")
builtin.BUILTIN_TARGETS[name] = FR30xx
target_pkg.TARGET[name] = FR30xx

from pyocd.__main__ import PyOCDTool


def _has_freq_arg(argv):
    """Check if -f/--frequency is explicitly given by user."""
    for a in argv:
        if a in ("-f", "--frequency"):
            return True
    return False


def main():
    user_argv = sys.argv[:]
    user_set_freq = _has_freq_arg(user_argv)

    # If user didn't specify -f, use config's frequency (100kHz, reliable).
    # If user specified -f, respect their choice (no retry/fallback).
    code = PyOCDTool().run()

    # If failed and user didn't specify -f, retry once at config default.
    # SWD port sometimes needs a moment to recover between connections.
    if code != 0 and not user_set_freq:
        # Clear log handlers from first run to avoid duplicate output
        # (color_log.py adds a handler each time without removing old ones)
        import logging
        logging.getLogger().handlers.clear()
        print(f"\n[retry] connect failed, retrying at config default...",
              file=sys.stderr, flush=True)
        code = PyOCDTool().run()

    sys.exit(code)


if __name__ == "__main__":
    main()
