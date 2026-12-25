#include "effect.h"

extern u8 D_801C6104[];
extern BattleChar *D_801C6178;

void func_801C602C(void);
void func_801C60A4(void);
void func_801C60AC(void);

s32 func_801C5E04(s32 k, EffectMsg *e) {
    s32 r;

    switch (k) {
    case 0x100: {
        Actor *m = lookupTarget(0)->actor;

        actorSetMeshFlags(m, 2, 1);
        actorSetMeshFlags(m, 3, 1);
        actorSetMeshFlags(m, 4, 1);
        actorSetMeshFlags(m, 5, 1);
        actorClearMeshFlags(m, 0, 1);
        actorClearMeshFlags(m, 1, 1);
        actorClearMeshFlags(m, 6, 1);
        actorClearMeshFlags(m, 7, 1);
        actorSetFlags(m, ACTOR_SHADOW);
        break;
    }
    case 0x101: {
        Actor *m = lookupTarget(0)->actor;

        actorStartMotion(m, e->h[4], e->h[2]);
        m->loop = 1;
        break;
    }
    case 0x102: {
        Actor *m = lookupTarget(0)->actor;

        actorSetMeshFlags(m, 2, 1);
        actorSetMeshFlags(m, 3, 1);
        actorSetMeshFlags(m, 4, 1);
        actorSetMeshFlags(m, 5, 1);
        actorSetMeshFlags(m, 0, 1);
        actorSetMeshFlags(m, 1, 1);
        actorSetMeshFlags(m, 6, 1);
        actorSetMeshFlags(m, 7, 1);
        break;
    }
    case 0:
        func_801C602C();
        break;
    case 1:
        func_801C60A4();
        break;
    case 2:
        func_801C60AC();
        r = effectCommand(2, e);
        break;
    default:
        r = effectCommand(k, e);
        break;
    }
    return r;
}

void func_801C602C(void) {
    s32 i;
    func_80029C68(D_801C6104);
    effectScriptStart();
    i = 0;
    while ((D_801C6178 = lookupCaster(i)) != 0) {
        i++;
        D_801C6178->hC = 0x80;
        scriptStart(D_801C6178->actor, 0x80, D_801C6178->b1A);
    }
}

void func_801C60A4(void) {
}

void func_801C60AC(void) {
    func_80029C94(D_801C6104);
}
