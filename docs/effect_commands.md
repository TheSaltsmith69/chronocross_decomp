# Battle effect scripts

Names from `Chronodata\debug.prg` in the Radical Dreamers Edition (see `overlays.md`): the
developers' effect editor has a table of every effect-script command (name, length in bytes,
opcode, labels for up to three arguments) at 0x80344C3C, and a table of particle-generator
codes at 0x803449E0. `debug.prg` was linked against the Japanese build, so only the numbering
and layouts carry over, not addresses.

## Effect script commands

The interpreter is **`effectCommand`** in the main EXE (`src/game/effect_commands.c`): a switch on the
command code (`jtbl_80062B54`, codes 2..0x7B; case index = code - 2). The names fit what each
case does:

- every `CASTER_*` case calls `lookupCaster`, every `TARGET_*` case `lookupTarget` and the
  `ACTOR_*` cases `lookupChar` (the caster / target / actor lookups);
- `BG_FAR/NEAR/RING/ROOF_ON` and `_OFF` call matching pairs of functions
  (`bgFarOn`/`bgFarOff`, `bgNearOn`/`bgNearOff`, `bgRingOn`/`bgRingOff`,
  `bgRoofOn`/`bgRoofOff`), and `BG_ON`/`BG_OFF` call all four;
- `MUSIC_VOL` calls `songFade` and `SYS_SE` calls `soundPlay` (sound), `JOUTYU_RELOAD`
  loads files, `SCH_END` / `scheduler` / `SEP` work on the scheduler lists.

Codes 2..0x21, `WAIT`, `CDWAIT`, `NEXT_TARGET`, `LOOP_TARGET`, `WAIT_CASTER_SEQ`, `FRAME_BLOCK`
and `WAIT_MUSIC_LOAD` share the default case (`.L8002E204`): they are handled by the caller
(waits, flow control). `include/battle_effect.h` has these as `enum EffectCmd`.

Argument labels are the editor's (`s` short, `b` byte, `k`/`v`/`l`/`m` look like target,
visibility, light and music selectors).

| Code | Name | Bytes | Arguments | Handler |
|---|---|---|---|---|
| 0x20 | `WAIT` | 8 | s time | default |
| 0x22 | `SCH_END` | 16 | r res | `.L8002D08C` |
| 0x23 | `GEN` | 16 | r res | `.L8002E1F0` |
| 0x24 | `FOG_ON` | 8 | s | `.L8002D95C` |
| 0x25 | `FOG_OFF(mukou)` | 8 | s | `.L8002E220` |
| 0x26 | `BG_ON` | 8 | v | `.L8002D880` |
| 0x27 | `BG_OFF` | 8 | v | `.L8002D8A8` |
| 0x28 | `VIB_R` | 8 | p | `.L8002D28C` |
| 0x29 | `VIB_L` | 12 | s p | `.L8002D200` |
| 0x2b | `flash_mask0` | 12 | cccc s | `.L8002DC2C` |
| 0x2c | `flash_mask1` | 12 | cccc s | `.L8002DC2C` |
| 0x2d | `fog` | 16 | s | `.L8002DA38` |
| 0x2e | `shake` | 12 | s | `.L8002D940` |
| 0x2f | `scheduler` | 16 |  | `.L8002CF9C` |
| 0x30 | `ACTOR_ON` | 8 | v | `.L8002DD44` |
| 0x31 | `ACTOR_OFF` | 8 | v | `.L8002DD00` |
| 0x32 | `TEAMMAIT_ON` | 8 | v | `.L8002E0F0` |
| 0x33 | `TEAMMAIT_OFF` | 8 | v | `.L8002E05C` |
| 0x34 | `ENEMY_ON` | 8 | v | `.L8002DE1C` |
| 0x35 | `ENEMY_OFF` | 8 | v | `.L8002DD88` |
| 0x36 | `BG_FAR_ON` | 8 | v | `.L8002D8D0` |
| 0x37 | `BG_FAR_OFF` | 8 | v | `.L8002D8E0` |
| 0x38 | `BG_NEAR_ON` | 8 | v | `.L8002D8F0` |
| 0x39 | `BG_NEAR_OFF` | 8 | v | `.L8002D900` |
| 0x3a | `BG_RING_ON` | 8 | v | `.L8002D898` |
| 0x3b | `BG_RING_OFF` | 8 | v | `.L8002D8C0` |
| 0x3c | `BG_ROOF_ON` | 8 | v | `.L8002D910` |
| 0x3d | `BG_ROOF_OFF` | 8 | v | `.L8002D920` |
| 0x3e | `BLUR_ON` | 8 | s | `.L8002D97C` |
| 0x3f | `BLUR_OFF` | 8 | s | `.L8002DA2C` |
| 0x40 | `BLUR` | 28 | s | `.L8002DADC` |
| 0x41 | `FIRE_MAGIC` | 8 |  | `.L8002D930` |
| 0x42 | `CDWAIT` | 8 |  | default |
| 0x43 | `CASTER_ALL_SEQ` | 12 | s number: k | `.L8002D6F4` |
| 0x44 | `TARGET_ALL_SEQ` | 12 | s number: k | `.L8002D734` |
| 0x45 | `CASTER_SEQ` | 16 | s number: k | `.L8002D774` |
| 0x46 | `TARGET_SEQ` | 16 | s number: k | `.L8002D128` |
| 0x47 | `DAM_VALUE` | 12 | b | `.L8002D6A4` |
| 0x48 | `DAM_VALUE_ALL` | 8 | b | `.L8002D6CC` |
| 0x49 | `ACTOR_FOG_OFF` | 8 | s | `.L8002D4D0` |
| 0x4a | `TARGET_FOG_OFF` | 8 | s | `.L8002D528` |
| 0x4b | `CASTER_FOG_OFF` | 8 | s | `.L8002D4FC` |
| 0x4c | `SEP` | 24 | rLssL m | `.L8002DCA8` |
| 0x4d | `NEXT_TARGET` | 12 | b | default |
| 0x4e | `LOOP_TARGET` | 12 | b | default |
| 0x4f | `CASTER_SYS_SEQ` | 16 | s number k | `.L8002D7B4` |
| 0x50 | `WAIT_CASTER_SEQ` | 12 | k | default |
| 0x51 | `SYS_SE` | 16 | sccl m | `.L8002DCE0` |
| 0x52 | `SUB_SEMA` | 8 | b | `.L8002DC80` |
| 0x53 | `ADD_SEMA` | 8 | b | `.L8002DC98` |
| 0x54 | `MUSIC_VOL` | 12 | s volume m | `.L8002D868` |
| 0x55 | `KILL_GENERATER` | 16 | g Generater | `.L8002DF44` |
| 0x56 | `OLD-SLOW` | 12 | ss s | `.L8002D4A4` |
| 0x57 | `TARGET_SYS_SEQ` | 16 | s seq-num k | `.L8002D7F0` |
| 0x58 | `TARGET_COLOR` | 16 | ccc s | `.L8002DEB0` |
| 0x59 | `TARGET_MOTION` | 16 | ssss k | `.L8002D828` |
| 0x5a | `DELETE_GENERATER` | 16 | g Generater | `.L8002DF64` |
| 0x5b | `TARGET_ON` | 8 | v | `.L8002DFD8` |
| 0x5c | `TARGET_OFF` | 8 | v | `.L8002DF94` |
| 0x5d | `CASTER_ON` | 8 | v | `.L8002E030` |
| 0x5e | `CASTER_OFF` | 8 | v | `.L8002E004` |
| 0x5f | `BG_DECORE_ON` | 8 | v | `.L8002D9E4` |
| 0x60 | `BG_DECORE_OFF` | 8 | v | `.L8002DA08` |
| 0x61 | `TARGET_LIGHT_ON` | 12 | l | `.L8002D3F4` |
| 0x62 | `TARGET_LIGHT_OFF` | 12 | l | `.L8002D420` |
| 0x63 | `CASTER_LIGHT_ON` | 12 | l | `.L8002D44C` |
| 0x64 | `CASTER_LIGHT_OFF` | 12 | l | `.L8002D478` |
| 0x65 | `AMBIENT_LIGHT` | 16 | ccc l | `.L8002D304` |
| 0x66 | `LIGHT_CLEAR` | 8 | l | `.L8002D37C` |
| 0x67 | `FRAME_BLOCK` | 8 |  | default |
| 0x68 | `ACTOR_LIGHT_ON` | 12 | l | `.L8002D39C` |
| 0x69 | `ACTOR_LIGHT_OFF` | 12 | l | `.L8002D3C8` |
| 0x6a | `JOUTYU_RELOAD` | 8 | b | `.L8002D298` |
| 0x6b | `CASTER_VALUE` | 8 | b | `.L8002DFC0` |
| 0x6c | `MAJI_FOG_OFF` | 8 | s | `.L8002D96C` |
| 0x6d | `RING_OT` | 12 | s ot_ofs v | `.L8002D164` |
| 0x6e | `RING_OT_DEFAULT` | 8 | v | `.L8002D1B4` |
| 0x6f | `TARGET_FREEZE` | 12 | k | `.L8002D554` |
| 0x70 | `TARGET_UNFREEZE` | 12 | k | `.L8002D5A8` |
| 0x71 | `ALL_TARGET_FREEZE` | 12 | k | `.L8002D5D4` |
| 0x72 | `ALL_TARGET_UNFREEZE` | 12 | k | `.L8002D674` |
| 0x73 | `BOSS_MODE` | 8 |  | `.L8002D118` |
| 0x74 | `ALL_TARGET_SHADOW_OFF` | 8 | v | `.L8002D604` |
| 0x75 | `ALL_TARGET_SHADOW_ON` | 8 | v | `.L8002D63C` |
| 0x76 | `FACE_DIRECTION_RESET` | 8 | v | `.L8002CF04` |
| 0x77 | `CASTER_FREEZE` | 12 | k | `.L8002D568` |
| 0x78 | `CASTER_UNFREEZE` | 12 | k | `.L8002D594` |
| 0x79 | `NEW_SLOW` | 12 | s slow-rate s | `.L8002D4C0` |
| 0x7a | `WAIT_MUSIC_LOAD` | 8 | m | default |
| 0x7b | `DONT_VOLUME_RESET` | 8 |  | `.L8002DC1C` |

## Particle generator codes

Each code is a command of a particle generator ("generater" in the editor); the number is its
index in the table, the size is the editor's (bytes, probably). A leading `!` marks codes the
editor lists as disabled.

The interpreter is **`particleMake`** in the main EXE (`src/game/particle.c`): it runs a generator's
script once for each new particle. `particleUpdateFromScript` runs it again in every frame for particles
without a limit, but only the 13 commands that set a value or follow a wave. A command is one
u16 (code in bits 0-8, size in bytes in bits 9-14, bit 15: the next command is somewhere else,
its address follows) and its arguments, s16 each. `include/battle_effect.h` has the codes as
`PTC_*`.

The editor's table lists `CODE_BORN_SYNC` twice, so its numbers are one too high from there on.
The numbers below are the game's: 70 turns a particle, 72 sets the function that draws it and 73
is about a character's motion, which fits the names only in this way. Six disabled codes do have
code in the game (`PPATHLINE`, `EXTEND_CASTER`, `EXTEND_TARGET`, `VECTOL`, `SCALE_GRA`,
`ROT_GRA`), and 71 does nothing.

| Code | Name | Size |
|---|---|---|
| 0 | `CODE_END` | 8 |
| 1 | `CODE_NULL` | 6 |
| 2 | `!CODE_ALPHA` | 6 |
| 3 | `CODE_OT_OFS` | 6 |
| 4 | `CODE_PTN_CHANGE_INTERVAL` | 6 |
| 5 | `CODE_GRA_RESOURCE` | 2 |
| 6 | `CODE_STATUS` | 8 |
| 7 | `!CODE_SHAPE_NO` | 3 |
| 8 | `CODE_POS` | 8 |
| 9 | `CODE_POS_SIN` | 6 |
| 10 | `CODE_VELOCITY` | 8 |
| 11 | `CODE_VELOCITY_RAND` | 6 |
| 12 | `CODE_GRA` | 8 |
| 13 | `CODE_GRA_SIN` | 8 |
| 14 | `CODE_GRA_RAND` | 6 |
| 15 | `CODE_LIFE` | 8 |
| 16 | `CODE_LIFE_RAND` | 8 |
| 17 | `CODE_LIFE_SIN` | 6 |
| 18 | `CODE_SCALE` | 8 |
| 19 | `CODE_SCALE_RAND` | 8 |
| 20 | `CODE_SCALE_SIN` | 6 |
| 21 | `CODE_SCALE_VEC` | 8 |
| 22 | `CODE_SCALE_VEC_SIN` | 10 |
| 23 | `!CODE_SCALE_FIN` | 8 |
| 24 | `CODE_SCALE_VEC_RAND` | 6 |
| 25 | `CODE_ROT` | 8 |
| 26 | `CODE_ROT_RAND` | 6 |
| 27 | `CODE_ROT_VEC` | 8 |
| 28 | `CODE_ROT_SIN` | 10 |
| 29 | `!CODE_ROT_FIN` | 8 |
| 30 | `CODE_ROT_VEC_RAND` | 8 |
| 31 | `CODE_ROT_VEC_SIN` | 5 |
| 32 | `CODE_RGB` | 8 |
| 33 | `CODE_RGB_SIN` | 6 |
| 34 | `CODE_RGB_VEC` | 8 |
| 35 | `CODE_RGB_VEC_SIN` | 10 |
| 36 | `!CODE_RGB_FIN` | 8 |
| 37 | `CODE_RGB_RAND` | 8 |
| 38 | `CODE_RGB_VEC_RAND` | 5 |
| 39 | `CODE_LENGE` | 5 |
| 40 | `CODE_LENGE_EXTEND` | 8 |
| 41 | `!CODE_LENGE_SCALE` | 8 |
| 42 | `!CODE_LENGE_ROT` | 8 |
| 43 | `!CODE_LENGE_SIN` | 8 |
| 44 | `!CODE_SPEED` | 8 |
| 45 | `!CODE_SPEED_SIN` | 8 |
| 46 | `!CODE_SPEED_RAND` | 8 |
| 47 | `CODE_VELOCITY_SIN` | 2 |
| 48 | `CODE_REF_MATRIX` | 8 |
| 49 | `CODE_BOUND_RATE` | 8 |
| 50 | `CODE_BOUND_OFFSET` | 8 |
| 51 | `CODE_REBORN` | 10 |
| 52 | `CODE_EXPLODE` | 9 |
| 53 | `CODE_LSTATUS` | 10 |
| 54 | `CODE_LUV_SCROLL` | 10 |
| 55 | `CODE_LMIME` | 11 |
| 56 | `CODE_REVERSE_MOVE` | 2 |
| 57 | `CODE_HARITUKE` | 10 |
| 58 | `CODE_ACCELE` | 8 |
| 59 | `CODE_SOUTAI_ROT` | 8 |
| 60 | `CODE_MOVE_SYNC` | 4 |
| 61 | `CODE_GPATHLINE` | 10 |
| 62 | `!CODE_PPATHLINE` | 10 |
| 63 | `!CODE_EXTEND_CASTER` | 10 |
| 64 | `!CODE_EXTEND_TARGET` | 10 |
| 65 | `!CODE_VECTOL` | 8 |
| 66 | `CODE_SOUTAI_ROT2` | 10 |
| 67 | `!SCALE_GRA` | 10 |
| 68 | `!ROT_GRA` | 8 |
| 69 | `CODE_BORN_SYNC` | 8 |
| 70 | `CODE_SOUTAI_ROT3` | 10 |
| 71 | `CODE_SCALE_FIT` | 10 |
| 72 | `CODE_EXTEND_DRAW` | 10 |
| 73 | `CODE_MOTION_STATUS` | ? |

## Other editor tables

**Easing / timing curves** (0x80347e14, index order): 0=`normal`, 1=`fast-slow`, 2=`slow-fast`, 3=`fast-slow-fast`, 4=`slow-fast-slow`, 5=`eye`, 6=`at`, 7=`projection`, 8=`warikomi`, 9=`atokara`, 10=`yaranai`, 11=`loop`, 12=`one`

**Blend modes** (0x80348104, index order): 0=`nothing`, 1=`half`, 2=`normal`, 3=`negative`, 4=`quarter`, 5=`half`, 6=`normal`, 7=`negative`, 8=`quarter`

**Resource types** (0x803483b8, index order): 0=`null`, 1=`resource`, 2=`model`, 3=`shape`, 4=`tim`, 5=`wave`, 6=`se`, 7=`bin`, 8=`ltd`, 9=`ctd`, 10=`generater`

**Attach points (model joints)** (0x80350924, index order): 0=`GENTEN`, 1=`SINCHO-`, 2=`HEAD`, 3=`MOUTH`, 4=`NECK`, 5=`R_SHOULDER`, 6=`L_SHOULDER`, 7=`R_ELBOW`, 8=`L_ELBOW`, 9=`R_HAND`, 10=`L_HAND`, 11=`WAIST`, 12=`R_KNEE`, 13=`L_KNEE`, 14=`R_ANKLE`, 15=`L_ANKLE`, 16=`CURSOR`, 17=`lenge`, 18=`HIT_POS`, 19=`FIRE_POS`, 20=`ELEM_18`, 21=`ELEM_19`, 22=`ELEM_20`, 23=`ELEM_21`, 24=`ELEM_22`, 25=`ELEM_23`, 26=`ELEM_24`, 27=`ELEM_25`, 28=`ELEM_26`, 29=`ELEM_27`, 30=`ELEM_28`, 31=`ELEM_29`, 32=`ELEM_30`, 33=`ELEM_31`, 34=`JIMEN`

**Target points** (0x803509b8, index order): 0=`NASHI`, 1=`CASTER_POINT`, 2=`TARGET_POINT`, 3=`ALL_CASTER_POINT`, 4=`ALL_TARGET_POINT`, 5=`ALL_ACTOR_POINT`, 6=`SYOUKAN_POINT`, 7=`WORLD_POINT(IMA-MUKOU)`, 8=`CASTER_POINT-1`, 9=`CASTER_POINT0`, 10=`CASTER_POINT1`, 11=`CASTER_POINT2`, 12=`TARGET_POINT-1`, 13=`TARGET_POINT0`, 14=`TARGET_POINT1`, 15=`TARGET_POINT2`, 16=`TARGET_POINT3`, 17=`TARGET_POINT4`, 18=`TARGET_POINT5`, 19=`TARGET_POINT6`, 20=`TARGET_POINT7`, 21=`TARGET_POINT8`, 22=`ALL_TARGET_JIMEN_POINT`, 23=`ALL_TARGET_TATI_POINT`, 24=`HESO`, 25=`CASTER_AREA_CENTER`, 26=`TARGET_AREA_CENTER`, 27=`ACTOR_POINT`

## Commands of single effects (0x100 and up)

Each effect program can have commands of its own. 86 of the 93 still carry the table for the
effect editor: `programStart` gives it to `toolsAddCommands` (0x80029C68), which does nothing in
the game. An entry is `{char *name; s32 size; s32 code; char *types; char *labels; char *defaults}`,
the last has no name; labels are separated by line breaks. The program's `enum` has the names with
`EFC_` in front (the editor's spelling, mistakes included), its handler functions are `command...`.
The effects without a table: 11boru, 27earth, 2boll, jakotu, magtest, miki, yamanek0.

Types: `s` short, `c` byte, `g` name of a particle generator, `h` name of a script, `v` camera script.

The Japanese words, translated by us:

| Word | Meaning |
|---|---|
| ana | hole |
| bakyumu | vacuum (cleaner) |
| deth | death |
| enbos | emboss |
| erase, disapper | disappear |
| genera(te)r | particle generator |
| go_hell | go to hell |
| guruguru | round and round |
| hahen | splinters |
| hakidasi | spit out |
| houbutu | parabola |
| hyouji | show |
| igai | all but |
| jump | jump |
| kaiten | turning (vec: speed, gra: acceleration) |
| kamegesi | turtle erasing |
| kid | the character Kid |
| kie | vanishing |
| kosuu | how many |
| lenge | range |
| luster | scan lines that wobble? ("raster") |
| mikata | own side |
| modoshi | put back |
| negaposi | negative/positive (photo) |
| over_rap | overlap (two pictures) |
| petanko | flat as a pancake |
| prd, ctd | the two kinds of files of an effect |
| rakugaki | scribbling |
| sayuu | left and right |
| sinpuku | amplitude |
| suspend | hang in the air |
| syuuki | period |
| takasa | height |
| tubushi | crushing |
| zengo | front and back |
| zetuen | insulation, cutting off |
| zurasi | offset |

| Effect | Code | Name | Bytes | Types | Arguments |
|---|---|---|---|---|---|
| 14bar | 0x180 | WAVE ON | 16 | ssss | X, Y, Z, TIME |
| 14bar | 0x181 | WAVE OFF | 8 |  |  |
| 155slot | 0x100 | SLOT_ENABLE | 12 | s | slot-speed |
| 155slot | 0x101 | SLOT_EXIT | 8 |  |  |
| 19helf | 0x100 | TUBUSHI | 8 |  |  |
| 19helf | 0x101 | MODOSHI | 8 |  |  |
| 22torune | 0x100 | JUMP | 12 | generater | g |
| 25upli | 0x180 | NEXT STEP | 8 |  |  |
| 38super | 0x100 | TARGET_BAKYUMU | 16 | s | lenge |
| 3mix | 0x100 | TARGET_GURUGURU | 28 | sssssssss | kaiten_vec, kaiten_gra, gravity, velocity, rot_x, rot_y, rot_z, motion_speed, kaiten_vec_zurasi |
| 3mix | 0x101 | TARGET_GURUGURU-RETURN | 12 |  |  |
| 3voice | 0x100 | CASTER_CHANGE | 16 | hs | scheduler, who? |
| 41grav | 0x180 | PUSH | 12 | ss | VELOCITY, DMY |
| 41grav | 0x181 | OHHH | 12 | ss | VELOCITY, DMY |
| 41grav | 0x182 | DROP | 8 |  |  |
| 41grav | 0x183 | DEAD | 8 |  |  |
| 42hevi | 0x100 | ANA | 12 |  |  |
| 42hevi | 0x101 | NEGAPOSI | 12 |  |  |
| 42hevi | 0x102 | RELEASE | 8 |  |  |
| 42hevi | 0x103 | PETANKO-RETURN | 12 |  |  |
| 43acce | 0x180 | HOP | 12 | ss | V0, DMY |
| 43acce | 0x181 | SLOWRY | 12 | ss | V0, HIGHT |
| 43acce | 0x182 | DROP | 12 | ss | V0, DMY |
| 43acce | 0x183 | DEAD | 8 |  |  |
| 44get | 0x180 | UP | 12 | ss | velocity, dummy |
| 44get | 0x181 | DEAD | 20 | ssssss | SX, SY, WIDTH, WaveShift, WidthVelocity, DMY |
| 44get | 0x182 | SEQ | 8 |  |  |
| 45infe | 0x180 | SET_POS | 12 | ss | POS, DMY |
| 45infe | 0x181 | GO_HELL | 12 | ss | velocity, dmy |
| 45infe | 0x182 | DEAD | 8 |  |  |
| 46black | 0x180 | TARGET START | 16 | ssss | ROLL, WAIT, FRAME, DUMMY |
| 46black | 0x181 | BG START | 16 | ssss | ROLL, WAIT, FRAME, DUMMY |
| 46black | 0x182 | EF END | 8 |  |  |
| bboy | 0x100 | RESET_TARGET_POS | 8 |  |  |
| bgchng | 0x100 | BG_CTD_READ | 12 | s | file number |
| bgchng | 0x101 | BG_PRD_READ | 12 | s | file number |
| bgchng | 0x102 | BG_PRD_OPEN | 12 | s | file number |
| bossde | 0x100 | TARGET_DISAPPER | 16 | ss | lenge, col_lenge |
| bossde | 0x101 | NEGAPOSI | 12 |  |  |
| canon | 0x100 | NEGAPOSI | 12 |  |  |
| cook | 0x100 | BAKYUMU | 12 | s | houbutu |
| cook | 0x101 | NEGAPOSI | 12 |  |  |
| daimou_d | 0x180 | ERASE | 12 | ss | Y_VEL, RATE |
| darkfeit | 0x100 | TARGET_CRASH | 16 | ssscc | lenge, col_lenge, takasa, hahen, random |
| darkfeit | 0x101 | NEGAPOSI | 12 |  |  |
| darkfeit | 0x102 | ENVMAP_FADEOUT | 8 |  |  |
| darkfeit | 0x103 | ENVMAP_FADEOUT_RESET | 8 |  |  |
| dorublue | 0x100 | TARGET_DISAPPER | 16 | ssscc | lenge, col_lenge, takasa, kosuu, random |
| dorublue | 0x101 | NEGAPOSI | 12 |  |  |
| dorured | 0x100 | TARGET_CRASH | 16 | ssscc | lenge, col_lenge, takasa, hahen, random |
| dorured | 0x101 | NEGAPOSI | 12 |  |  |
| drg_deth | 0x180 | DETH | 12 | ss | VELO, DMY |
| drg_deth | 0x181 | FREE | 8 |  |  |
| drg_deth | 0x182 | ERASE | 8 |  |  |
| drg_deth | 0x183 | LINER | 16 | ssss | ELEM0, ELEM1, LENGTH, DUMMY |
| enrou | 0x100 | ZETUEN_KILL_GENERATER | 12 | g | target |
| etrap | 0x100 | LUSTER | 12 | ss | sin-x, sin-v |
| etrap | 0x101 | ENVMAP | 8 |  |  |
| fnoise | 0x180 | FREEZ | 12 | ss | DMY, DMY |
| fnoise | 0x181 | P_EXPLODE | 12 | ss | VEL, GRAVI |
| garadeth | 0x180 | ERASE | 8 |  |  |
| garadeth | 0x181 | HMODE | 12 | ss | VEL, DMY |
| garadeth | 0x182 | WMODE | 12 | ss | VEL, DMY |
| ghost1 | 0x100 | NEGAPOSI | 12 |  |  |
| ghost2 | 0x180 | APPEAR | 12 | ss | dummy, dummy |
| godhand | 0x100 | WAVE | 20 | ssssss | SX, SY, WIDTH, WaveShift, WidthVelocity, DMY |
| golem | 0x100 | PETANKO | 12 |  |  |
| golem | 0x101 | PETANKO-RETURN | 12 |  |  |
| hebi | 0x100 | ZETUEN_KILL_GENERATER | 12 | g | target |
| hebi | 0x101 | RELOAD_ALL | 8 |  |  |
| hensin | 0x180 | ERASE | 12 | ss | dummy, dummy |
| hensin | 0x181 | APPEAR | 12 | ss | dummy, dummy |
| hensin | 0x182 | FREE | 12 | ss | dummy, dummy |
| hensin | 0x183 | CHANGE | 12 | ss | dummy, dummy |
| hinsi | 0x100 | LUSTER | 12 | ss | sin-x, sin-v |
| hinsi | 0x101 | ENVMAP | 8 |  |  |
| hip | 0x100 | NEGAPOSI | 12 |  |  |
| icerance | 0x100 | RESET_TARGET_POS | 8 |  |  |
| jigoku | 0x100 | NEGAPOSI | 12 |  |  |
| jitanda | 0x180 | RIPPLE | 12 | ss | DEPTH, WIDTH |
| k_monk | 0x100 | MIME | 8 |  |  |
| k_monk | 0x101 | SET_MOT | 12 | ss | mon_num, dummy |
| k_monk | 0x102 | HIDE_ENV | 8 |  |  |
| kamedes | 0x100 | KAMEGESI | 8 |  |  |
| kamei | 0x100 | CTD_READ | 8 |  |  |
| kamei | 0x101 | PRD_READ | 8 |  |  |
| kamei | 0x102 | PRD_OPEN | 8 |  |  |
| kamei | 0x103 | MON_READ | 8 |  |  |
| kamei | 0x104 | MON_INIT | 8 |  |  |
| ki_deth | 0x180 | DETH | 12 | ss | VELO, DMY |
| ki_deth | 0x181 | FREE | 8 |  |  |
| ki_deth | 0x182 | ERASE | 8 |  |  |
| kroto | 0x100 | TARGET_CRASH | 16 | ssscc | lenge, col_lenge, takasa, hahen, random |
| kroto | 0x101 | NEGAPOSI | 12 |  |  |
| kuzira3 | 0x100 | TARGET_GURUGURU | 28 | ssssss | gravirty, velocity, end_scale, rot_x, rot_y, rot_z |
| kuzira3 | 0x101 | TARGET_GURUGURU-RETURN | 12 |  |  |
| lasbos | 0x100 | BG_CTD_READ | 12 | s | file number |
| lasbos | 0x101 | BG_PRD_READ | 12 | s | file number |
| lasbos | 0x102 | BG_PRD_OPEN | 12 | s | file number |
| lasbos | 0x103 | RING_OPEN | 8 |  |  |
| lasbos | 0x104 | RING_CLOSE_DEBUG | 8 |  |  |
| lasbos | 0x105 | RING_CLOSE_HIDE | 8 |  |  |
| lasbos | 0x106 | TARGET_GURUGURU | 28 | sssssssss | kaiten_vec, kaiten_gra, gravity, velocity, rot_x, rot_y, rot_z, motion_speed, kaiten_vec_zurasi |
| lasbos | 0x107 | TARGET_GURUGURU-RETURN | 12 |  |  |
| lasdes1 | 0x100 | NEGAPOSI | 12 |  |  |
| lasdes1 | 0x101 | TARGET_LUSTER | 24 | sssss | syuuki_x, syuuki_y, syuuki_z, sinpuku, vtx_syuuki |
| lasdes2 | 0x100 | TARGET_CRASH | 20 | sssccss | lenge, col_lenge, takasa, hahen, random, zengo, sayuu |
| lasdes2 | 0x101 | MUSIC_LOAD | 8 |  |  |
| lasdes2 | 0x102 | MUSIC_START | 8 |  |  |
| lasdes2 | 0x103 | MUSIC_STOP | 12 | s | dummuy music |
| lasdes2 | 0x104 | OVER_RAP | 24 | v | camera |
| lasdes2 | 0x105 | OVER_OUT | 8 |  |  |
| lasdes2 | 0x106 | OVER_OUT2 | 8 |  |  |
| lasdes2 | 0x107 | HIDE_ENVELOP | 12 | s | envelop num |
| lasdes2 | 0x108 | SHOW_ENVELOP | 12 | s | envelop num |
| lasdes2 | 0x109 | ENVMAP_FADEOUT | 8 |  |  |
| lasdes2 | 0x10A | ENVMAP_FADEOUT_RESET | 8 |  |  |
| lasdes2 | 0x10B | BOSS_HYOUJI | 8 |  |  |
| lasdes2 | 0x10C | EYE_CON | 12 | s | eye_number |
| lasdes2 | 0x10D | OVER_FLASH_MASK | 16 | cccc | mode, r, g, b |
| lasdes2 | 0x10E | FOG_KID | 8 |  |  |
| lasdes2 | 0x10F | FOG_OFF_KID | 8 |  |  |
| lasdes3 | 0x100 | TARGET_CRASH | 20 | sssccss | lenge, col_lenge, takasa, hahen, random, zengo, sayuu |
| lasdes3 | 0x101 | NEGAPOSI | 12 |  |  |
| lasdes3 | 0x102 | ENVMAP_FADEOUT | 8 |  |  |
| lasdes3 | 0x103 | ENVMAP_FADEOUT_RESET | 8 |  |  |
| lasdes3 | 0x104 | HIDE_ENVELOP | 12 | s | envelop num |
| lasdes3 | 0x105 | SHOW_ENVELOP | 12 | s | envelop num |
| lasdes3 | 0x106 | KIE1_LIFE | 12 | s | life |
| lasdes4 | 0x100 | LUSTER | 12 | ss | sin-x, sin-v |
| lasdes4 | 0x101 | ENVMAP | 8 |  |  |
| malchera | 0x180 | LINE_CREATE | 16 | ssss | TASK_NO, LINE_NUM, PASTE_ELEM, DUMMY |
| malchera | 0x181 | LINE_CONTROL | 20 | ssssss | TASK_NO, GRAVITY, LENGTH, MODE, PASTE_ELEM, FLAG |
| mido2 | 0x100 | TARGET_GURUGURU | 28 | sssssss | kaiten_vec, kaiten_gra, gravity, velocity, rot_x, rot_y, rot_z |
| mido2 | 0x101 | TARGET_GURUGURU-RETURN | 12 |  |  |
| miyademo | 0x100 | BG_PRD_READ | 12 | s | file number |
| miyademo | 0x101 | BG_PRD_OPEN | 12 | s | file number |
| monfish | 0x180 | CREATE | 16 | ssss | TASKNO, LINENUM, PASTEELEM, DUMMY |
| monfish | 0x181 | CTRL | 20 | ssssss | TASKNO, GRAVITY, LENGTH, MODE, PASTEELEM, FLAG |
| mushi | 0x180 | ERASE | 8 |  |  |
| mushi | 0x181 | HMODE | 12 | ss | VEL, DMY |
| mushi | 0x182 | WMODE | 12 | ss | VEL, DMY |
| muteki | 0x180 | FLARE | 24 | ssssssss | X POS, Y POS, X VELOCITY, Y VELOCITY, COLOR[R], COLOR[G], COLOR[B], DUMMY |
| objcrash | 0x100 | TARGET_CRASH | 16 | ssss | lenge, col_lenge, takasa, hahen |
| objcrash | 0x101 | NEGAPOSI | 12 |  |  |
| octdeth | 0x180 | DETH | 12 | ss | VELOCITY, DMY |
| octdeth | 0x181 | FREE | 8 |  |  |
| octdeth | 0x182 | ERASE | 8 |  |  |
| oomono2 | 0x180 | CREATE | 16 | ssss | TASKNO, LINENUM, PASTEELEM, DUMMY |
| oomono2 | 0x181 | CTRL | 20 | ssssss | TASKNO, GRAVITY, LENGTH, MODE, PASTEELEM, FLAG |
| opthedo | 0x100 | CASTER_MOTION | 16 | s | motion_num |
| opthedo | 0x101 | TARGET_HAKIDASI | 20 | s | target_speed |
| rakugaki | 0x180 | RAKUGAKI | 12 | ss | DMY, DMY |
| rakugaki | 0x181 | PAINT | 12 | ss | DMY, DMY |
| ripple | 0x180 | RIPPLE | 12 | ss | WIDTH, DEPTH |
| ripple | 0x181 | RIPPLE OFF | 8 |  |  |
| ripple | 0x182 | NEXT STEP | 8 |  |  |
| saraman | 0x180 | POSITION | 12 | ss | xpos, zpos |
| saraman | 0x181 | WAVE ON | 16 | ssss | X, Y, Z, TIME |
| saraman | 0x182 | WAVE OFF | 8 |  |  |
| saraman | 0x183 | MOTION READ | 8 |  |  |
| saraman | 0x184 | SARAMAN HIDE | 8 |  |  |
| seint | 0x100 | MIKATA_TARGET | 8 |  |  |
| seint | 0x101 | TARGET_RESET | 8 |  |  |
| sfin | 0x100 | TARGET_DISAPPER | 16 | ss | lenge, col_lenge |
| sfin | 0x101 | NEGAPOSI | 12 |  |  |
| shine | 0x100 | CASTER_COLOR | 16 | ccc | red, green, blue |
| shine | 0x101 | CASTER_COLOR2 | 16 | ccc | red, green, blue |
| shock | 0x100 | ZETUEN_KILL_GENERATER | 12 | g | target |
| shock | 0x101 | CASTER_IGAI_OFF | 8 |  |  |
| skadeth | 0x100 | TARGET_DISAPPER | 16 | ss | lenge, col_lenge |
| skadeth | 0x101 | NEGAPOSI | 12 |  |  |
| skadeth | 0x102 | TRANS_GENERATER | 16 | g | generater |
| sky | 0x100 | NEGAPOSI | 12 |  |  |
| sky | 0x101 | ENBOS | 16 | ccc | rgb |
| soidash | 0x100 | CASTER_SHADOW_OFF | 8 |  |  |
| soidash | 0x101 | CASTER_SHADOW_ON | 8 |  |  |
| spark | 0x180 | LINE_CREATE | 16 | ssss | TASK_NO, LINE_NUM, PASTE_ELEM, DUMMY |
| spark | 0x181 | LINE_CONTROL | 20 | ssssss | TASK_NO, GRAVITY, LENGTH, MODE, PASTE_ELEM, FLAG |
| stdmag0 | 0x100 | LUSTER | 12 | ss | sin-x, sin-v |
| stdmag0 | 0x101 | ENVMAP | 8 |  |  |
| stdtech0 | 0x100 | LUSTER | 12 | ss | sin-x, sin-v |
| stdtech0 | 0x101 | ENVMAP | 8 |  |  |
| stdtech1 | 0x100 | LUSTER | 12 | ss | sin-x, sin-v |
| stdtech1 | 0x101 | ENVMAP | 8 |  |  |
| swordbox | 0x100 | BAKYUMU | 12 | s | houbutu |
| swordbox | 0x101 | NEGAPOSI | 12 |  |  |
| tekken | 0x100 | CRACK | 8 | ssss | dummy, dummy, dummy, dummy |
| tfleaf | 0x100 | SUSPEND | 12 | ss | takasa, houbutu |
| tgfrog | 0x100 | SUSPEND | 12 | ss | takasa, houbutu |
| tgolem | 0x100 | SUSPEND | 12 | ss | takasa, houbutu |
| theend | 0x180 | SET_POS | 16 | ssss | XPOS, YPOS, ZPOS, DUMMY |
| theend | 0x181 | DESTRUCT | 16 | ssss | dmy, dmy, dmy, dmy |
| theend | 0x182 | RETURN | 8 |  |  |
| tumaru | 0x180 | FREE | 12 | ss | dummy, dummy |
| tumaru | 0x181 | CHANGE | 12 | ss | dummy, dummy |
| tunico | 0x100 | SUSPEND | 12 | ss | takasa, houbutu |
| unico | 0x100 | LUSTER | 12 | ss | sin-x, sin-v |
| unico | 0x101 | ENVMAP | 8 |  |  |
| uzumaki | 0x100 | TARGET_GURUGURU | 28 | sssssssss | kaiten_vec, kaiten_gra, gravity, velocity, rot_x, rot_y, rot_z, motion_speed, kaiten_vec_zurasi |
| uzumaki | 0x101 | TARGET_GURUGURU-RETURN | 12 |  |  |
| wipeoff | 0x100 | CRACK | 8 | ssss | dummy, dummy, dummy, dummy |
| xgiri | 0x100 | XLINE | 12 |  |  |
| xgiri | 0x101 | NEGAPOSI | 12 |  |  |

Oddities:

- `42hevi` NEGAPOSI does nothing: its code (`screenNegativeWipe`, a negative that grows down from the
  top) is still in the program, but nothing calls it.
- `icerance` lists RESET_TARGET_POS, which its program does not handle.
- `tekken` and `wipeoff` CRACK have labels for four arguments, but a size without arguments.
- LUSTER and ENVMAP do nothing in all seven effects that have them (etrap, hinsi, lasdes4, stdmag0, stdtech0,
  stdtech1, unico).
