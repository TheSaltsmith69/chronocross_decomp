# Building everything

The [README](../README.md) shows the short version, which builds only the main program.
This page covers the whole game: the main program, 12 overlays and 93 battle effect
programs. Run every command from the root of the repository, on Linux or WSL.

## 1. Install

```bash
sudo apt install build-essential binutils-mips-linux-gnu python3-venv git curl
python3 -m venv .venv
.venv/bin/pip install -r requirements.txt
bash tools/setup_tools.sh
```

`setup_tools.sh` downloads fixed versions of the PS1 compilers
([old-gcc](https://github.com/decompals/old-gcc)),
[maspsx](https://github.com/mkst/maspsx) and the tools for matching work into `tools/`.

## 2. The main program

Create a folder `iso/` and copy `SLUS_010.41` from disc 1 into it. Its SHA1 must be
`9ac369fbda85651d13e1d2ebdd619becee068ad2`.

```bash
make split   # disassemble it with splat
make         # rebuild it and compare it with the original
```

## 3. The overlays

Most of the game's code is not in the main program: the game loads it from the disc when
it needs it (see [overlays.md](overlays.md)). Take these files from your image of disc 1
and split each one:

```bash
python3 tools/extract_files.py "<disc 1>.bin" iso/files 3 5 39 7 8 37 225 2053 2054 2057 2056 4
for o in field battle menu enct result name shop party monmenu party2 playinit miyatest; do make split-ov_$o; done
```

## 4. The battle effects

93 small programs, all loaded at `0x801C5E00`. Disc 2 is needed for only 6 of them.

```bash
python3 tools/mkeffects.py extract "<disc 1>.bin" "<disc 2>.bin"
python3 tools/mkeffects.py split
```

## 5. Check everything

```bash
make verify
```

It rebuilds what changed and compares every file with the original. It ends with
`VERIFIED` only if the main program, all overlays and all effect programs were checked and
match. If a file is missing or from another version of the game, it stops and lists it.
Plain `make` does the same but skips overlays you have not extracted.

## The overlays in detail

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

`tools/find_overlays.py` finds the disc's other code files and tells which of them a
memory dump has loaded.

## Compiler

Game code is built with **GCC 2.8.1 (PsyQ)** at `-O2 -G0`, piped through
[maspsx](https://github.com/mkst/maspsx) and GNU `as`. Small functions in
`src/game/` match with both 2.8.0 and 2.8.1; 2.7.2 does not match.
Override with `make CC_VERSION=2.8.0`.
