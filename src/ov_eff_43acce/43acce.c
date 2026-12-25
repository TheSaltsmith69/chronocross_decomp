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

void commandHop(EffectMsg *msg);
void commandSlowry(EffectMsg *msg);
void commandDrop(EffectMsg *msg);
void commandDead();
void programStart(void);
void particleRise(Particle *particle);
void gensPlaceAtTarget(void);
void particlesSetRise(void);
void programFrame(void);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_HOP/EFC_SLOWRY/EFC_DROP/EFC_DEAD run the effects,
 * others go to the default handler. Modes 0, EFC_HOP, EFC_SLOWRY, EFC_DROP, EFC_DEAD, 1 return `ret` unset (the
 * original returns $s1). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_HOP:
        commandHop(msg);
        break;
    case EFC_SLOWRY:
        commandSlowry(msg);
        break;
    case EFC_DROP:
        commandDrop(msg);
        break;
    case EFC_DEAD:
        commandDead(msg);
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        ret = effectCommand(2, msg);
        break;
    default:
        ret = effectCommand(mode, msg);
        break;
    }
    return ret;
}

/* Command HOP: the target jumps. */
void commandHop(EffectMsg *msg) {
    VECTOR pos, b;
    BattleChar *target;
    Actor *actor;
    s32 u;
    gRiseSpeed = msg->h[4];
    target = lookupTarget(0);
    actor = target->actor;
    gWho = target;
    actorStartMotion(actor, 7, 0x1E);
    pos.vx = actor->pos.vx;
    pos.vy = actor->pos.vy;
    pos.vz = actor->pos.vz;
    b.vx = actor->pos.vx;
    b.vy = actor->pos.vy + (u << 12);
    b.vz = actor->pos.vz;
    gCommandNow = EFC_HOP;
}

/* Command SLOWRY: the target floats down slowly from high above. */
void commandSlowry(EffectMsg *msg) {
    BattleChar *target;
    Actor *actor;
    gCommandNow = EFC_SLOWRY;
    gRiseSpeed = -msg->h[4];
    target = lookupTarget(0);
    actor = target->actor;
    gWho = target;
    actor->pos.vy = 0xFC471000;
    actorStartMotion(actor, 8, 1);
}

/* Command DROP: the target falls. */
void commandDrop(EffectMsg *msg) {
    gCommandNow = EFC_DROP;
    gRiseSpeed = (s32) -msg->h[4];
}

/* Command DEAD: let the target play the script "dead". */
void commandDead() {
    Resource *res = 0;
    BattleChar *target = lookupTarget((s32)res);
    Actor *actor = target->actor;
    void *r;
    gWho = target;
    while ((res = resourceFindNext(res, 0x1A, 0x64616564)) != 0) {
        r = resourceData(res);
    }
    scriptSetMore(actor, r);
    scriptStart(actor, 0x80, 7);
}

/* Start: put the particles where the target stands, add the commands and start the script. */
void programStart(void) {
    gUnused6670 = 0;
    gensPlaceAtTarget();
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

/* A particle that rises as fast as gRiseSpeed says. */
void particleRise(Particle *particle) {
    gWho = lookupTarget(0);
    particle->y -= (gRiseSpeed * gFrames) << 16;
    particleTask(particle);
}

/* Put the particles of the effect where the target stands, two of them higher. */
void gensPlaceAtTarget(void) {
    SVECTOR v;
    BattleChar *target = lookupTarget(0);
    Actor *actor = target->actor;
    gWho = target;
    v.vx = actor->pos.vx >> 12;
    v.vy = actor->pos.vy >> 12;
    v.vz = actor->pos.vz >> 12;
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
    Resource *res;
    Particle *particle;

    res = 0;
    while ((res = resourceFindNext(res, 0xA, 0x2D3333)) != 0) {
        particle = 0;
        while ((particle = genNextParticle(particle, res)) != 0) {
            if ((particle->res->flags & 0x3F) == 0xE) {
                taskSetFunc(particle, particleRise);
            }
        }
    }
    res = 0;
    while ((res = resourceFindNext(res, 0xA, 0x2D3535)) != 0) {
        particle = 0;
        while ((particle = genNextParticle(particle, res)) != 0) {
            if ((particle->res->flags & 0x3F) == 0xE) {
                taskSetFunc(particle, particleRise);
            }
        }
    }
    res = 0;
    while ((res = resourceFindNext(res, 0xA, 0x2D3939)) != 0) {
        particle = 0;
        while ((particle = genNextParticle(particle, res)) != 0) {
            if ((particle->res->flags & 0x3F) == 0xE) {
                taskSetFunc(particle, particleRise);
            }
        }
    }
}

/* Every frame: move the target up or down, until it is on the ground. Development machines also print its speed and
 * place. */
void programFrame(void) {
    Actor *actor;

    gWho = lookupTarget(0);
    actor = gWho->actor;
    switch (gCommandNow) {
    case EFC_HOP:
        gUnusedHopTime += gFrames;
        actor->pos.vy -= gRiseSpeed * gFrames << 12;
        if (actor->pos.vy > 0) {
            actor->pos.vy = 0;
            gRiseSpeed = 0;
        } else {
            gRiseSpeed -= gFrames * 5;
        }
        break;
    case EFC_SLOWRY:
        actor->pos.vy -= gRiseSpeed * gFrames << 12;
        break;
    case EFC_DROP:
        actor->pos.vy -= gRiseSpeed * gFrames << 12;
        if (actor->pos.vy > 0) {
            actor->pos.vy = 0;
            gRiseSpeed = 0;
        } else {
            gRiseSpeed -= gFrames * 10;
        }
        break;
    }
    if (gDevMachine != 0) {
        dbgPrintf(gDbgNumberFormat, gRiseSpeed);
        dbgPrintf(gDbgNumberFormat, actor->pos.vy >> 12);
        dbgPrintf(gDbgPlaceFormat, actor->pos.vx >> 12, actor->pos.vy >> 12, actor->pos.vz >> 12);
    }
}

/* End: the target stands on the ground. */
void programEnd(void) {
    Actor *actor;
    BattleChar *target;

    target = lookupTarget(0);
    actor = target->actor;
    gWho = target;
    actor->pos.vy = 0;
    toolsRemoveCommands(gEffectCommands);
}
