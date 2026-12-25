#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_NEGAPOSI = 0x100,
    EFC_ENBOS = 0x101,      /* ccc: rgb */
};

typedef struct {
    u16 time, duration;
    CVECTOR from;
    CVECTOR to;
    BattleChar *target;   /* 0x0C */
} SkyFade;

extern u8 gEffectCommands[];

void colorFadeTask(SkyFade *fade);
void programStart(void);
void programFrame(void);
void screenNegative(s32 mode, EffectMsg *msg);
void screenNegativeTask(s16 *task);
void programEnd(void);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;
    SkyFade *t;
    BattleChar *who;
    Actor *actor;

    switch (mode) {
    case EFC_ENBOS:
        t = taskAllocMust(0x10, colorFadeTask);
        t->time = 0;
        t->duration = msg->u[2];
        t->to.r = msg->b[8];
        t->to.g = msg->b[9];
        t->to.b = msg->b[10];
        who = lookupCaster(-1);
        t->target = who;
        actor = who->actor;
        t->from.r = actor->color.r;
        t->from.g = actor->color.g;
        t->from.b = actor->color.b;
        colorFadeTask(t);
        break;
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

/* Task: fade the color of an actor to another one. */
void colorFadeTask(SkyFade *fade) {
    CVECTOR c;
    Actor *actor;
    if (gFrames != 0) {
        actor = fade->target->actor;
        if ((s16)fade->duration != 0) {
            c.r = fade->from.r + (fade->to.r - fade->from.r) * (s16)fade->time / (s16)fade->duration;
            c.g = fade->from.g + (fade->to.g - fade->from.g) * (s16)fade->time / (s16)fade->duration;
            c.b = fade->from.b + (fade->to.b - fade->from.b) * (s16)fade->time / (s16)fade->duration;
        }
        fade->time += gFrames;
        if ((s16)fade->duration < (s16)fade->time) {
            c = fade->to;
            taskFree(fade);
        }
        actor->color.r = c.r;
        actor->color.g = c.g;
        actor->color.b = c.b;
    }
}

/* Start: get memory for the trails; "act0" or "act1", by a flag of the caster, stands for the caster; start the
 * scripts. */
void programStart(void) {
    Resource *res;
    Actor *actor;
    BattleChar *caster;
    s32 i;

    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    trailsAlloc(1);
    trailsClear();
    resourceFind(0x1A, 0x627573);
    if (!((lookupCaster(0)->flags >> 13) & 1)) {
        res = resourceFind(0x14, 0x30746361);
        if (res != 0) {
            actor = resourceData(res);
            actorSetTexture(actor, 1, 0, 0x1C0, 0x100);
            actorSetClut(actor, 0x100, 0xE2);
            scriptStart(actor, 0, 0);
            gActorMadeLast = actor;
            otherCasterSet(actor, 0);
        }
    } else {
        res = resourceFind(0x14, 0x31746361);
        if (res != 0) {
            actor = resourceData(res);
            actorSetTexture(actor, 1, 0, 0x200, 0x100);
            actorSetClut(actor, 0x100, 0xE3);
            scriptStart(actor, 0, 0);
            gActorMadeLast = actor;
            otherCasterSet(actor, 0);
        }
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

/* Empty except for an unused buffer; the dead test keeps the delay slot filled. */
void programFrame(void) {
    u8 unused[0x68];
    s32 a = 1;
    long long c = a;

    if (c) {
    }
}

/* Command NEGAPOSI: show the screen in negative for some frames. */
void screenNegative(s32 mode, EffectMsg *msg) {
    *(u16 *)taskAllocMust(4, screenNegativeTask) = msg->u[2];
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
        gPacket += 0x18;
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

/* End: take the commands away and give back the memory of the trails. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
    trailsFree();
}
