# Chrono Cross decompilation

A work-in-progress, byte-matching decompilation of **Chrono Cross (USA)** for the PlayStation.

This repository does **not** contain any game data. You need your own copy of the game.

## Target

| File          | SHA1                                       |
|---------------|--------------------------------------------|
| `SLUS_010.41` | `9ac369fbda85651d13e1d2ebdd619becee068ad2` |

## Setup (Linux / WSL)

```bash
sudo apt install build-essential binutils-mips-linux-gnu python3-venv git curl
python3 -m venv .venv
.venv/bin/pip install -r requirements.txt
```

Download the PS1 compilers (gcc 2.7.2/2.8.0/2.8.1 from decompals/old-gcc) and maspsx:

```bash
bash tools/setup_tools.sh
```

Run every command from the repo root. Copy `SLUS_010.41` from your disc into `iso/`, then:

```bash
make split   # disassemble with splat
make         # rebuild and compare against the original
```

## Overlays

Most of the game's code is not in the EXE. It is loaded from disc at runtime;
see [docs/overlays.md](docs/overlays.md). Each overlay is split and rebuilt on
its own:

| Overlay | Disc file | Load address | SHA1 |
|---|---|---|---|
| `ov_field` (field engine, title) | #3 | `0x800A3308` | `ed96f819aa8ba1982bda8b767cdff9164d1c2fa5` |
| `ov_battle` (battle engine) | #5 | `0x800A3308` | `67825d31d9ad59b1cc939fbd39e7c03a1b073598` |
| `ov_menu` (menu, runs on top of the field engine) | #39 | `0x801D2800` | `0c8bf75bab12d78b468027142453fe4311acbc72` |
| `ov_enct` (battle effect module, loaded with the battle engine) | #7 | `0x801EE000` | `915042e00a30849a789682832e8fef7ceab3abc9` |
| `ov_result` (after-battle results screen) | #8 | `0x801EA000` | `1f2ad7deff356a6e60232be50ccd09ee1c1cb6fa` |
| `ov_name` (name entry, runs on top of the field engine) | #37 | `0x801D2800` | `c6e6e0dfb7083938b5196b0f5cf1f58806d8e213` |
| `ov_shop` (Element shop and smith, on top of the field engine) | #225 | `0x801D2800` | `53aefadb0fa980d295fc75c0db1cd85d6cdfd68e` |
| `ov_party` (party swap screen, on top of the field engine) | #2053 | `0x801EE000` | `b956e8b3eae311ddd1b083797b6a6d406f6480a1` |
| `ov_monmenu` (dev name `monmenu.prg`, the screen for choosing three monsters, on top of the field engine) | #2054 | `0x801EE000` | `39abc84252a02379bb3c1b54a1cc8b60fd9cfa2a` |
| `ov_party2` (dev name `memmenu2.prg`, second party screen) | #2057 | `0x801EE000` | `dfc5af5060135012e2a01709f8548aae63cdc7a2` |
| `ov_playinit` (dev name `playinit.prg`, takes over the finished game at the start of a New Game+) | #2056 | `0x801EE000` | `2b5dd06535be420ba6f9d4c149188a6180388403` |
| `ov_miyatest` (dev name `miyatest.prg`, a graphics test the retail game never loads) | #4 | `0x800A3308` | `ac1fca5eb994544bed6aa801e80bd09ef3463157` |

```bash
python3 tools/extract_files.py "<disc 1>.bin" iso/files 3 5 39 7 8 37 225 2053 2054 2057 2056 4   # extract the overlays
for o in field battle menu enct result name shop party monmenu party2 playinit miyatest; do make split-ov_$o; done  # disassemble them
make                                                              # now also checks the overlays
```

The 93 battle effect programs (`effects/`, loaded at `0x801C5E00`) have their own helper:

```bash
python3 tools/mkeffects.py extract "<disc 1>.bin" "<disc 2>.bin"   # Disc 2 is only needed for 6 of them
python3 tools/mkeffects.py split                                  # disassemble them all
make
```

## Checking everything

```bash
make verify
```

This rebuilds what changed and compares the EXE, all 12 overlays and all 93 effect
programs with the originals. Plain `make` skips overlays you have not extracted;
`make verify` stops with a list of the missing files instead, and also makes sure
that your disc files are the right version. It ends with `VERIFIED` only if every
file was checked and matches. It needs both discs.

`tools/find_overlays.py` finds the disc's other code files and tells which of
them a RAM dump has loaded (see docs/overlays.md).

## Compiler

Game code is built with **GCC 2.8.1 (PsyQ)** at `-O2 -G0`, piped through
[maspsx](https://github.com/mkst/maspsx) and GNU `as`. Small functions in
`src/game/main.c` match with both 2.8.0 and 2.8.1; 2.7.2 does not match.
Override with `make CC_VERSION=2.8.0`.

## Booting and tracing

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

## Contributing

Every function that was compiled from C is matching C, and all functions and nearly all variables have
names. What helps now is making the code easier to read: names of locals and parameters,
comments, and the lines marked `/* FAKE: ... */`, which are only there to match.

1. Change the C file. Names and comments should say only what the code or the data shows.
2. `make` must still print `OK`; `make verify` checks every file.

`docs/matching_tips.md` has what is known about how the compiler turns C into code.

## Layout

- `slus_010.41.yaml` – splat config describing how the EXE is split
- `ov_*.yaml` – splat configs for the overlays (disc files #3, #5, #39, #7, #8, #37, #225, #2053, #2054, #2057, #2056, #4)
- `src/` – the C code: `game/`, `actor/` (models and characters) and `lib/` (the PsyQ library) for the EXE, `ov_*/` (overlays), `ov_eff_*/` (battle effect programs)
- `include/` – the shared headers; `engine.h` is the one for everybody. `src/*/*_parts.h`: what only the files in that folder share
- `effects/` – splat configs for the battle effect programs (`effects.tsv` lists them)
- `symbol_addrs.txt` – known function/data names, `symbol_addrs_blob.txt` – those of `src/actor/` (only for `slus_010.41.yaml`), `symbol_addrs_exe.txt` – overlay functions the EXE calls
- `undefined_funcs.txt` – hand-maintained external symbols
- `asm/`, `assets/`, `build/` – generated, not committed

## Status

- The EXE, all overlays and all effect programs rebuild byte-for-byte.
- 4,449 of 4,678 functions are matching C (96.83% of the code bytes; `progress/history.csv` has the current numbers).
- All 4,092 game functions that were compiled from C are done (the "game C" line of
  `tools/progress.py`).
- The other 229 stay assembly: 168 functions in the PsyQ library files (`src/lib`) and 61
  hand-written ones, listed with reasons in `tools/hand_asm.txt`.
