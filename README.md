<p align="center">
  <img src="docs/images/banner.svg" alt="Chrono Cross: a matching decompilation" width="100%">
</p>

<p align="center">
  <img src="https://img.shields.io/badge/game_code-100%25_decompiled-2ea44f" alt="Game code: 100% decompiled">
  <img src="https://img.shields.io/badge/build-byte--identical-2ea44f" alt="Build: byte-identical">
  <img src="https://img.shields.io/badge/platform-PlayStation-4078c0" alt="Platform: PlayStation">
  <img src="https://img.shields.io/badge/version-USA_(SLUS--01041)-4078c0" alt="Version: USA, SLUS-01041">
</p>

This is the source code of **Chrono Cross** (PlayStation, USA), rebuilt from the game
itself as readable C. Compile it with the compiler of the time and you get back the same
program that is on the disc, byte for byte.

**All 4,092 of the game's compiled C functions are done**: exploration, battles, menus,
shops, sound and all 93 battle effect programs.

> [!IMPORTANT]
> This repository contains no game data. To build it, you need your own copy of the game.

## What it looks like

Chrono Cross has no ordinary experience levels, but it does watch how far ahead you are.
This function makes a monster tougher when your party is ahead of it:

```c
/* Raise a value of a monster by a part of what the party is ahead: 0, 1/16, 1/8 or 1/4. */
void monsterRaiseValue(u8 *value, u8 how) {
    s16 v = *value;

    switch (how) {
    case 1:
        v += gMonsterRaise / 16;
        break;
    case 2:
        v += gMonsterRaise / 8;
        break;
    case 3:
        v += gMonsterRaise / 4;
        break;
    }
    if (v > 255)
        v = 255;
    *value = v;
}
```

It is in [`src/ov_battle/fighter.c`](src/ov_battle/fighter.c), next to `monsterRaise`,
which decides which values go up.

## Status

| Part of the game | Functions in C | Code in C |
|---|---:|---:|
| **Game code compiled from C** | **4,092 of 4,092** | **100%** |
| Everything, with Sony's library and handwritten assembly | 4,449 of 4,678 | 96.83% |

- **It matches.** The main program, all 12 overlays (code the game loads from the disc
  when it needs it) and all 93 battle effect programs rebuild byte for byte.
- **It is readable.** Functions, variables and structures have names, and most functions
  have a comment. Some names are the developers' own; most were chosen here from what the
  code does, so corrections are welcome.
- **What stays assembly:** 229 functions. 168 belong to Sony's PsyQ library and 61 are
  handwritten; [`tools/hand_asm.txt`](tools/hand_asm.txt) gives the reasons.
- **Not tested yet:** changes that make code or data larger or smaller. For now, the
  project is for reading, studying and rebuilding the original game.

## Explore the code

| If you are curious about... | Start here |
|---|---|
| How damage, healing and status effects work | [`src/ov_battle/hit.c`](src/ov_battle/hit.c) |
| How monsters decide what to do | [`src/ov_battle/ai.c`](src/ov_battle/ai.c) |
| Walking around, talking and story scripts | [`src/ov_field/`](src/ov_field) (`event_*.c` are the script commands) |
| The Element grid and the other menus | [`src/ov_menu/`](src/ov_menu) |
| Shops and the smith | [`src/ov_shop/`](src/ov_shop) |
| Characters, models and animation | [`src/actor/`](src/actor) |
| Music and sound | [`src/game/sound_driver.c`](src/game/sound_driver.c) |
| Cameras, particles, disc loading | [`src/game/`](src/game) |
| Battle effects, one program each | `src/ov_eff_*/`, with the script commands in [`docs/effect_commands.md`](docs/effect_commands.md) |

## Build it

You need Linux or WSL and disc images (`.bin`) of your own game. Create a
folder `iso/`, copy `SLUS_010.41` from disc 1 into it, then:

```bash
sudo apt install build-essential binutils-mips-linux-gnu python3-venv git curl
python3 -m venv .venv
.venv/bin/pip install -r requirements.txt
bash tools/setup_tools.sh     # downloads the old compilers and helper tools

make split                    # prepare the main program
make                          # build it and compare it with yours
```

If it worked, the last line is `OK: build/SLUS_010.41 matches`.

That is the main program only. Most of the game is in the overlays and effect programs:
[**docs/building.md**](docs/building.md) shows how to add them and check everything.

## Documentation

| Page | What it covers |
|---|---|
| [Building](docs/building.md) | The complete build, the overlay list, checks and compilers |
| [Overlays](docs/overlays.md) | How the game's code is spread over the disc and memory |
| [Effect commands](docs/effect_commands.md) | The script language of the battle effects |
| [Matching tips](docs/matching_tips.md) | How the old compiler turns C into code; useful for other PS1 projects too |
| [Tools](docs/tools.md) | Building a playable disc image, tracing and memory dumps |

<details>
<summary><b>What is in which folder</b></summary>

<br>

| Path | What |
|---|---|
| `src/game/`, `src/actor/` | Main program: engine, models and characters |
| `src/lib/` | Main program: Sony's PsyQ library |
| `src/ov_*/` | Overlays: field, battle, menu, shop and so on |
| `src/ov_eff_*/` | Battle effect programs |
| `include/` | Shared headers; `engine.h` is the one for everybody |
| `src/*/*_parts.h` | What only the files in that folder share |
| `slus_010.41.yaml`, `ov_*.yaml`, `effects/` | How the original files are split, for [splat](https://github.com/ethteck/splat) |
| `symbol_addrs*.txt`, `undefined_funcs.txt` | Names and addresses of functions and data |
| `tools/`, `progress/` | Helper scripts; progress numbers |
| `iso/`, `asm/`, `assets/`, `build/` | Your game files and generated files, never committed |

</details>

## Contributing

Help with readability is welcome:

- better names and comments, based on what the code or the data shows
- cleaner versions of lines marked `/* FAKE: ... */`, which exist only so that the
  compiler gives the same result

After a change, `make` must still print `OK`. Before you open a pull request, please run
`make verify`, which checks every file.

## License

The tools, build files and documentation of this project are under the
[MIT license](LICENSE). It does not cover the reconstructed game code in `src/` and
`include/`: rights in the original game belong to their owners, and this project grants
no license for that part. [`LICENSE`](LICENSE) has the details.

## Thanks

This project stands on the work of others: [splat](https://github.com/ethteck/splat),
[maspsx](https://github.com/mkst/maspsx),
[old-gcc](https://github.com/decompals/old-gcc),
[m2c](https://github.com/matt-kempster/m2c),
[decomp-permuter](https://github.com/simonlindholm/decomp-permuter) and
[decomp-repair](https://github.com/RetroReversing/decomp-repair).

---

<sub>An unofficial fan project, not affiliated with or endorsed by Square Enix or Sony.
Chrono Cross is a trademark of its owner.</sub>
