# Tools for running and tracing the game

All of these need your own disc image.

- `tools/patch_disc.py` writes `build/SLUS_010.41` into a copy of your disc BIN
  (MODE2/2352) and fixes EDC/ECC; with a matching build the output is identical
  to the original disc.
- `tools/ds_trace.py` connects to DuckStation's GDB server (enable it, and
  StartPaused, in DuckStation's settings), breaks on every main-EXE function and
  logs the first time each one runs. `tools/trace_funcs.py` makes its function list.
- `tools/ds_dump.py NAME` (Windows python, while DuckStation runs with its GDB
  server on) saves main RAM and the scratchpad as `dumps/NAME_ram.bin` /
  `NAME_scratch.bin` in a few seconds and lets the game continue. Nothing needs to
  run while you play to the screen you want. `tools/find_overlays.py` then says
  which code files the dump has loaded.
- `tools/quest.py <trace>` turns `progress/traces/<trace>.csv` into
  `progress/quest_<trace>.csv` with each function's file, size and matched status.

First quest: `progress/traces/boot_to_title.csv`, everything the main EXE runs
from power-on to the title screen (opening movie skipped with START).
