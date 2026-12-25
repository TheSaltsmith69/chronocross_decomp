#ifndef BATTLE_PARTS_H
#define BATTLE_PARTS_H

/* What several of the files next to this one use. */

#define getMark(a, n, v, k) ((void (*)(Actor *, s32, SVECTOR **, void *))actorGetPoint)(a, n, v, k)
extern struct { u8 v; } gStatusRefresh; /* FAKE: as a struct the store stays in another order */

extern TextWindow gTextWindow2; /* FAKE: gTextWindows[1], with its own address */

extern struct {
    BattleScripts *p;
} D_800DDB30_741C asm("gBattleScripts"); /* FAKE: as a struct its address is loaded early */

#endif
