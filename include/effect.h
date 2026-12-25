/* What the battle effect programs (src/ov_eff_*) share besides engine.h: battle ground,
 * fades, functions of the battle overlay. */
#ifndef EFFECT_H
#define EFFECT_H

#include "engine.h"

/* Battle ground (resource type 0x13): a grid of textured cells, 10 per row, 0x400 units wide. */
typedef struct {
    u8 uv0[2];
    u16 clut;
    u8 uv1[2];
    u16 tpage;
    u8 uv2[2], uv3[2];
    CVECTOR c[4];
} GroundCell;
typedef struct {
    SVECTOR *verts;
    void *prims4;     /* what is not in the grid: ModelFT3 */
    GroundCell *cells;
    u16 nverts, nfaces;
    u16 nprims4;
    u16 flags;        /* 1: hidden, 2: half transparent, 0x8000: cut each cell into four strips */
    CVECTOR color;
    u8 pad18[4];
    s16 depth;        /* 0x1C */
    u16 nprims20;
    void *prims20;    /* ModelGT3 */
} Ground;

/* Tasks that fade a character's colour or scale from one value to another. */
typedef struct {
    s16 time, duration;
    CVECTOR from, to;
    BattleChar *target;
} ColorFade;
typedef struct {
    s16 time, duration;
    s16 from, to;
    BattleChar *target;
} ScaleFade;

extern Resource *gGroundFile; /* file of the battle ground */

/* battle overlay */
void groundDrawWithHole(Ground *ground, u32 *ot, s16 *);
BattleChar *otherTarget(void);
BattleChar *otherCaster(void);
void otherCasterSet(Actor *, s32);
void shadowDraw(Actor *, u32 *ot);
void trailsAlloc(s32);
void trailsFree(void);
void trailsClear(void);
void fighterReplace(void);
void fighterReplaceLoad(void);
void partyTakeAway(u8 n);
void partyLoadAgain(void);

#endif
