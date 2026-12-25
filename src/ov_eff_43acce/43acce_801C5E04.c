#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C65F8, see
 * docs/effect_commands.md). */
enum {
    EFC_HOP = 0x180,      /* s V0, s DMY */
    EFC_SLOWRY = 0x181,   /* s V0, s HIGHT */
    EFC_DROP = 0x182,     /* s V0, s DMY */
    EFC_DEAD = 0x183,
};

extern u8 D_801C65E0[];
extern u8 D_801C65E4[];
extern u8 D_801C65F8[];
extern s32 D_801C6670;
extern s32 D_801C6678;
extern s32 D_801C667C;
extern BattleChar *D_801C6684;
extern s32 D_801C6688;

void commandHop(EffectMsg *a0);
void commandSlowry(EffectMsg *a0);
void commandDrop(EffectMsg *arg0);
void commandDead();
void programStart(void);
void particleRise(Particle *a0);
void gensPlaceAtTarget(void);
void particlesSetRise(void);
void programFrame(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_HOP/EFC_SLOWRY/EFC_DROP/EFC_DEAD run the effects,
 * others go to the default handler. Modes 0, EFC_HOP, EFC_SLOWRY, EFC_DROP, EFC_DEAD, 1 return `ret` unset (the
 * original returns $s1). */
s32 programMain(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_HOP:
        commandHop(arg1);
        break;
    case EFC_SLOWRY:
        commandSlowry(arg1);
        break;
    case EFC_DROP:
        commandDrop(arg1);
        break;
    case EFC_DEAD:
        commandDead(arg1);
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        ret = effectCommand(2, arg1);
        break;
    default:
        ret = effectCommand(mode, arg1);
        break;
    }
    return ret;
}

void commandHop(EffectMsg *a0) {
    VECTOR a, b;
    BattleChar *p;
    Actor *q;
    s32 u;
    D_801C6688 = a0->h[4];
    p = lookupTarget(0);
    q = p->actor;
    D_801C6684 = p;
    actorStartMotion(q, 7, 0x1E);
    a.vx = q->pos.vx;
    a.vy = q->pos.vy;
    a.vz = q->pos.vz;
    b.vx = q->pos.vx;
    b.vy = q->pos.vy + (u << 12);
    b.vz = q->pos.vz;
    D_801C6678 = EFC_HOP;
}

void commandSlowry(EffectMsg *a0) {
    BattleChar *p;
    Actor *q;
    D_801C6678 = EFC_SLOWRY;
    D_801C6688 = -a0->h[4];
    p = lookupTarget(0);
    q = p->actor;
    D_801C6684 = p;
    q->pos.vy = 0xFC471000;
    actorStartMotion(q, 8, 1);
}

void commandDrop(EffectMsg *arg0) {
    D_801C6678 = EFC_DROP;
    D_801C6688 = (s32) -arg0->h[4];
}

void commandDead() {
    Resource *i = 0;
    BattleChar *p = lookupTarget((s32)i);
    Actor *q = p->actor;
    void *r;
    D_801C6684 = p;
    while ((i = resourceFindNext(i, 0x1A, 0x64616564)) != 0) {
        r = resourceData(i);
    }
    scriptSetMore(q, r);
    scriptStart(q, 0x80, 7);
}

void programStart(void) {
    D_801C6670 = 0;
    gensPlaceAtTarget();
    toolsAddCommands(D_801C65F8);
    effectScriptStart();
}

/* A particle that rises as fast as D_801C6688 says. */
void particleRise(Particle *a0) {
    D_801C6684 = lookupTarget(0);
    a0->y -= (D_801C6688 * D_1F800010) << 16;
    particleTask(a0);
}

void gensPlaceAtTarget(void) {
    SVECTOR v;
    BattleChar *p = lookupTarget(0);
    Actor *q = p->actor;
    D_801C6684 = p;
    v.vx = q->pos.vx >> 12;
    v.vy = q->pos.vy >> 12;
    v.vz = q->pos.vz >> 12;
    genSetPos(resourceFind(0xA, 0x2D7A616B), &v);
    genSetPos(resourceFind(0xA, 0x2D313061), &v);
    genSetPos(resourceFind(0xA, 0x2D6D696A), &v);
    v.vy = -0x37F;
    genSetPos(resourceFind(0xA, 0x2D316E72), &v);
    v.vy = -0x5BF;
    genSetPos(resourceFind(0xA, 0x2D306E72), &v);
}

/* Let the particles of three generators rise. Never used. */
void particlesSetRise(void) {
    Resource *e;
    Particle *t;

    e = 0;
    while ((e = resourceFindNext(e, 0xA, 0x2D3333)) != 0) {
        t = 0;
        while ((t = genNextParticle(t, e)) != 0) {
            if ((t->res->flags & 0x3F) == 0xE) {
                taskSetFunc(t, particleRise);
            }
        }
    }
    e = 0;
    while ((e = resourceFindNext(e, 0xA, 0x2D3535)) != 0) {
        t = 0;
        while ((t = genNextParticle(t, e)) != 0) {
            if ((t->res->flags & 0x3F) == 0xE) {
                taskSetFunc(t, particleRise);
            }
        }
    }
    e = 0;
    while ((e = resourceFindNext(e, 0xA, 0x2D3939)) != 0) {
        t = 0;
        while ((t = genNextParticle(t, e)) != 0) {
            if ((t->res->flags & 0x3F) == 0xE) {
                taskSetFunc(t, particleRise);
            }
        }
    }
}

void programFrame(void) {
    Actor *k;

    D_801C6684 = lookupTarget(0);
    k = D_801C6684->actor;
    switch (D_801C6678) {
    case EFC_HOP:
        D_801C667C += D_1F800010;
        k->pos.vy -= D_801C6688 * D_1F800010 << 12;
        if (k->pos.vy > 0) {
            k->pos.vy = 0;
            D_801C6688 = 0;
        } else {
            D_801C6688 -= D_1F800010 * 5;
        }
        break;
    case EFC_SLOWRY:
        k->pos.vy -= D_801C6688 * D_1F800010 << 12;
        break;
    case EFC_DROP:
        k->pos.vy -= D_801C6688 * D_1F800010 << 12;
        if (k->pos.vy > 0) {
            k->pos.vy = 0;
            D_801C6688 = 0;
        } else {
            D_801C6688 -= D_1F800010 * 10;
        }
        break;
    }
    if (D_8006B3F4 != 0) {
        dbgPrintf(D_801C65E0, D_801C6688);
        dbgPrintf(D_801C65E0, k->pos.vy >> 12);
        dbgPrintf(D_801C65E4, k->pos.vx >> 12, k->pos.vy >> 12, k->pos.vz >> 12);
    }
}

void programEnd(void) {
    Actor *temp_a1;
    BattleChar *temp_v0;

    temp_v0 = lookupTarget(0);
    temp_a1 = temp_v0->actor;
    D_801C6684 = temp_v0;
    temp_a1->pos.vy = 0;
    toolsRemoveCommands(D_801C65F8);
}
