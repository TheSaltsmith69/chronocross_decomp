#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_HOP = 0x180,      /* s V0, s DMY */
    EFC_SLOWRY = 0x181,   /* s V0, s HIGHT */
    EFC_DROP = 0x182,     /* s V0, s DMY */
    EFC_DEAD = 0x183,
};

extern u8 gDbgNumberFormat[];
extern u8 gDbgPlaceFormat[];
extern u8 gEffectCommands[];
extern s32 gUnused6670;
extern s32 gCommandNow; /* the command that is running, 0: none */
extern s32 gUnusedHopTime;
extern BattleChar *gWho; /* the character being worked on */
extern s32 gRiseSpeed;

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
    gRiseSpeed = a0->h[4];
    p = lookupTarget(0);
    q = p->actor;
    gWho = p;
    actorStartMotion(q, 7, 0x1E);
    a.vx = q->pos.vx;
    a.vy = q->pos.vy;
    a.vz = q->pos.vz;
    b.vx = q->pos.vx;
    b.vy = q->pos.vy + (u << 12);
    b.vz = q->pos.vz;
    gCommandNow = EFC_HOP;
}

void commandSlowry(EffectMsg *a0) {
    BattleChar *p;
    Actor *q;
    gCommandNow = EFC_SLOWRY;
    gRiseSpeed = -a0->h[4];
    p = lookupTarget(0);
    q = p->actor;
    gWho = p;
    q->pos.vy = 0xFC471000;
    actorStartMotion(q, 8, 1);
}

void commandDrop(EffectMsg *arg0) {
    gCommandNow = EFC_DROP;
    gRiseSpeed = (s32) -arg0->h[4];
}

void commandDead() {
    Resource *i = 0;
    BattleChar *p = lookupTarget((s32)i);
    Actor *q = p->actor;
    void *r;
    gWho = p;
    while ((i = resourceFindNext(i, 0x1A, 0x64616564)) != 0) {
        r = resourceData(i);
    }
    scriptSetMore(q, r);
    scriptStart(q, 0x80, 7);
}

void programStart(void) {
    gUnused6670 = 0;
    gensPlaceAtTarget();
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

/* A particle that rises as fast as gRiseSpeed says. */
void particleRise(Particle *a0) {
    gWho = lookupTarget(0);
    a0->y -= (gRiseSpeed * gFrames) << 16;
    particleTask(a0);
}

void gensPlaceAtTarget(void) {
    SVECTOR v;
    BattleChar *p = lookupTarget(0);
    Actor *q = p->actor;
    gWho = p;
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

    gWho = lookupTarget(0);
    k = gWho->actor;
    switch (gCommandNow) {
    case EFC_HOP:
        gUnusedHopTime += gFrames;
        k->pos.vy -= gRiseSpeed * gFrames << 12;
        if (k->pos.vy > 0) {
            k->pos.vy = 0;
            gRiseSpeed = 0;
        } else {
            gRiseSpeed -= gFrames * 5;
        }
        break;
    case EFC_SLOWRY:
        k->pos.vy -= gRiseSpeed * gFrames << 12;
        break;
    case EFC_DROP:
        k->pos.vy -= gRiseSpeed * gFrames << 12;
        if (k->pos.vy > 0) {
            k->pos.vy = 0;
            gRiseSpeed = 0;
        } else {
            gRiseSpeed -= gFrames * 10;
        }
        break;
    }
    if (gDevMachine != 0) {
        dbgPrintf(gDbgNumberFormat, gRiseSpeed);
        dbgPrintf(gDbgNumberFormat, k->pos.vy >> 12);
        dbgPrintf(gDbgPlaceFormat, k->pos.vx >> 12, k->pos.vy >> 12, k->pos.vz >> 12);
    }
}

void programEnd(void) {
    Actor *temp_a1;
    BattleChar *temp_v0;

    temp_v0 = lookupTarget(0);
    temp_a1 = temp_v0->actor;
    gWho = temp_v0;
    temp_a1->pos.vy = 0;
    toolsRemoveCommands(gEffectCommands);
}
