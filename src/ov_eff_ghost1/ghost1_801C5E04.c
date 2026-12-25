#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_NEGAPOSI = 0x100,
};

extern u8 gEffectCommands[];

void programStart(void);
void programFrame(void);
void screenNegative(s32 mode, EffectMsg *msg);
void screenNegativeTask(s16 *task);
void programEnd(void);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_NEGAPOSI runs the effect, others go to the default
 * handler. Modes 0, 1 and EFC_NEGAPOSI return `ret` unset (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case EFC_NEGAPOSI:
        screenNegative(mode, msg);
        break;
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
    default:
        ret = effectCommand(mode, msg);
        break;
    }
    return ret;
}

/* Start: get memory for the trails and the actor "act0" ready; the casters play the script "main". */
void programStart(void) {
    Resource *res;
    s32 i;
    Actor *actor;
    BattleChar *caster;

    toolsAddCommands(gEffectCommands);
    trailsAlloc(1);
    trailsClear();
    res = resourceFind(0x14, 0x30746361);
    if (res != 0) {
        actor = resourceData(res);
        actorSetTexture(actor, 1, 0, 0x1C0, 0x100);
        actorSetClut(actor, 0x100, 0xE2);
        actorSetMotionSpeed(actor, gFrames * actor->scriptSpeed);
        scriptStart(actor, 0, 0);
    }
    if (resourceFind(0x1A, 0x6E69616D) != 0) {
        i = 0;
        while ((caster = lookupCaster(i)) != 0) {
            caster->motion = 0x80;
            scriptStart(caster->actor, 0x80, caster->partner);
            i++;
        }
    }
}

/* Nothing to do every frame. */
void programFrame(void) {
}

/* Command NEGAPOSI: show the screen in negative for some frames. */
void screenNegative(s32 mode, EffectMsg *msg) {
    *(s16 *)taskAllocMust(4, screenNegativeTask) = msg->u[2];
}

/* Show the screen as a photographic negative for a number of frames: copy it aside in five strips, then draw a
 * white rectangle and subtract the copy. */
void screenNegativeTask(s16 *task) {
    DISPENV env;
    RECT rect;
    POLY_FT4 *p;
    POLY_F4 *f;
    DR_MOVE *m;
    u32 *ot;
    s32 i;

    ot = gOt;
    GetDispEnv(&env);
    task[0] -= gFrames;
    if (task[0] < 0) {
        taskFree(task);
        return;
    }
    for (i = 4; i >= 0; i--) {
        p = (POLY_FT4 *)gPacket;
        gPacket += sizeof(POLY_FT4);
        SetPolyFT4(p);
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->code |= 2;
        p->u0 = 0;
        p->v0 = 0;
        p->u1 = 64;
        p->v1 = 0;
        p->u2 = 0;
        p->v2 = env.disp.h;
        p->u3 = 64;
        p->v3 = env.disp.h;
        p->x0 = i * 64;
        p->y0 = 0;
        p->x1 = i * 64 + 64;
        p->y1 = 0;
        p->x2 = i * 64;
        p->y2 = env.disp.h;
        p->x3 = i * 64 + 64;
        p->y3 = env.disp.h;
        p->tpage = GetTPage(2, 2, 0x1C0, 0x100);
        AddPrim(ot, p);
        f = (POLY_F4 *)gPacket;
        gPacket += sizeof(POLY_F4);
        SetPolyF4(f);
        f->r0 = 0xFF;
        f->g0 = 0xFF;
        f->b0 = 0xFF;
        f->x0 = i * 64;
        f->y0 = 0;
        f->x1 = i * 64 + 64;
        f->y1 = 0;
        f->x2 = i * 64;
        f->y2 = env.disp.h;
        f->x3 = i * 64 + 64;
        f->y3 = env.disp.h;
        AddPrim(ot, f);
        {
            DR_STP *s = (DR_STP *)gPacket;
            gPacket += sizeof(DR_STP);
            s->tag.len = 2;
            s->code[0] = 0xE6000000;
            s->code[1] = 0;
            AddPrim(ot, s);
        }
        rect = env.disp;
        rect.w = 64;
        rect.x += i * 64;
        m = (DR_MOVE *)gPacket;
        gPacket += sizeof(DR_MOVE);
        SetDrawMove(m, &rect, 0x1C0, 0x100);
        AddPrim(ot, m);
        {
            DR_STP *s = (DR_STP *)gPacket;
            gPacket += sizeof(DR_STP);
            s->tag.len = 2;
            s->code[0] = 0xE6000001;
            s->code[1] = 0;
            AddPrim(ot, s);
        }
    }
}

typedef struct { void *a, *b; s32 c; } TrailEnds;
typedef struct { u8 pad[0x148]; TrailEnds e[8]; } ActorTrails;

/* End: give back the memory of the trails and unlink the eight entries of the actor made last. */
void programEnd(void) {
    ActorTrails *p = (ActorTrails *)gActorMadeLast;
    s32 i;
    trailsFree();
    for (i = 0; i < 8; i++) {
        p->e[i].a = &p->e[i];
        p->e[i].b = &p->e[i];
        p->e[i].c = 0;
    }
    toolsRemoveCommands(gEffectCommands);
}
