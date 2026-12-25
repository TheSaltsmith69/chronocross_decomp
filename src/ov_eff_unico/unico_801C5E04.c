#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C6214, see
 * docs/effect_commands.md). */
enum {
    EFC_LUSTER = 0x100,   /* s sin-x, s sin-v */
    EFC_ENVMAP = 0x101,
};

extern s32 D_801C620C;
extern s32 D_801C6210;
extern u8 D_801C6214[];
extern BattleChar D_801C625C[];
extern BattleChar D_801C655C[];
extern BattleCharFunc D_801C685C;
extern BattleCharFunc D_801C6860;

BattleChar *replacedCaster(s32 index);
BattleChar *replacedTarget(s32 index);
void programStart(void);
void programFrame(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_LUSTER/EFC_ENVMAP do nothing, others go to the default
 * handler. Modes 0, 1, EFC_LUSTER and EFC_ENVMAP return `ret` unset (the original returns $s0). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        ret = effectCommand(2, msg);
        break;
    case EFC_LUSTER:
    case EFC_ENVMAP:
        break;
    default:
        ret = effectCommand(mode, msg);
        break;
    }
    return ret;
}

/* Used in place of the usual caster finder while the effect runs. */
BattleChar *replacedCaster(s32 index) {
    gProgramKind = 1;
    if (index < 0) {
        return otherCaster();
    }
    if (index >= D_801C620C) {
        return 0;
    }
    return &D_801C625C[index];
}

/* Used in place of the usual target finder while the effect runs. */
BattleChar *replacedTarget(s32 index) {
    gProgramKind = 1;
    if (index < 0) {
        return otherTarget();
    }
    if (index >= D_801C6210) {
        return 0;
    }
    return &D_801C655C[index];
}

void programStart(void) {
    SVECTOR v;
    s32 unused[6];
    VECTOR d, q;
    MATRIX m;
    s32 b = 0x7FFF;
    s32 i, r;
    BattleChar *c, *bc;

    charPlace(&m, 0x19, 0);
    D_801C6210 = 0;
    v.vx = m.t[0];
    v.vy = m.t[1];
    v.vz = m.t[2];
    D_801C6860 = gTargetFinder;
    D_801C685C = gCasterFinder;
    while (lookupTarget(D_801C6210) != 0) {
        D_801C655C[D_801C6210] = *lookupTarget(D_801C6210);
        D_801C6210++;
    }
    i = 0;
    while ((c = lookupChar(i++)) != 0) {
        d.vx = v.vx - c->pos.vx;
        d.vy = v.vy - c->pos.vy;
        d.vz = v.vz - c->pos.vz;
        Square0(&d, &q);
        r = SquareRoot0(q.vx + q.vy + q.vz);
        if (r < b) {
            b = r;
            bc = c;
        }
    }
    D_801C620C = 1;
    D_801C625C[0] = *bc;
    setTargetFinder(replacedTarget);
    setCasterFinder(replacedCaster);
    toolsAddCommands(D_801C6214);
    effectScriptStart();
}

void programFrame(void) {
}

void programEnd(void) {
    toolsRemoveCommands(D_801C6214);
    setTargetFinder(D_801C6860);
    setCasterFinder(D_801C685C);
}
