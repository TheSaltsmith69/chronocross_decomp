#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_BAKYUMU = 0x100,    /* s houbutu */
    EFC_NEGAPOSI = 0x101,
};

typedef struct {
    s16 t, dur;
    s32 far, near;
    Actor *obj;
    s16 amp, k;
} Wk;

extern u8 gEffectCommands[];
extern SVECTOR gSuckInPoint; /* where the character is pulled to */

void suckInPointSet(u8 *particle);
void programStart(void);
void programFrame(void);
void suckIn(s32 mode, EffectMsg *msg);
void suckInTask(Wk *wk);
void screenNegative(s32 mode, EffectMsg *msg);
void screenNegativeTask(s16 *a0);
void programEnd(void);

/* Effect entry: start, every frame, end and the commands of the effect's script. */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case EFC_NEGAPOSI:
        screenNegative(mode, msg);
        break;
    case EFC_BAKYUMU:
        suckIn(mode, msg);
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

/* Particle callback: the point that the character is sucked into. */
void suckInPointSet(u8 *particle) {
    s32 t;

    t = *(s16 *)(particle + 2);
    gSuckInPoint.vx = t;
    t = *(s16 *)(particle + 6);
    gSuckInPoint.vy = t;
    t = *(s16 *)(particle + 0xA);
    gSuckInPoint.vz = t;
}

/* Start: add the commands, start the scripts and let the particles "spot" say where the target is sucked in. */
void programStart(void) {
    s32 i;
    u32 f;
    u16 *p;
    BattleChar *caster;

    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    trailsAlloc(1);
    trailsClear();
    if (resourceFind(0x1A, 0x6E69616D) != 0) {
        i = 0;
        while ((caster = lookupCaster(i)) != 0) {
            caster->motion = 0x80;
            scriptStart(caster->actor, 0x80, caster->partner);
            i++;
        }
    }
    f = (u32)suckInPointSet;
    p = particleFindCommand(((ParticleGen *)resourceData(resourceFind(10, 0x746F7073)))->script, 0x48);
    if (p != 0) {
        p[2] = f;
        p[3] = f >> 16;
    }
}

/* Nothing to do every frame. */
void programFrame(void) {
}

/* Command BAKYUMU (vacuum): the target is sucked in. */
void suckIn(s32 mode, EffectMsg *msg) {
    Wk *task;
    Actor *actor;
    task = taskAllocMust(0x14, suckInTask);
    task->t = 0;
    task->dur = (u16) (msg->u[2]);
    actor = lookupTarget(0)->actor;
    task->obj = actor;
    task->amp = (s16) (-((s16) (*((u16 *) ((u8 *)actor + 0x1C2)))));
    task->k = (u16) (msg->u[4]);
}

/* Suck a character into the point gSuckInPoint: a wave runs along the body and pulls the vertices it has passed. */
void suckInTask(Wk *wk) {
    VECTOR sq0, d0, vec;
    SVECTOR sv;
    VECTOR sq, d;
    s32 n0, n1, lim, k;
    Actor *actor = wk->obj;
    SVECTOR *v;
    s32 i, r, amp, a, w, ang, half, c;

    if (wk->t == 0) {
        s32 min = 0x7FFF;
        s32 max = 0;
        s32 i;
        SVECTOR *v;

        actorBoneMatrices(actor);
        actorWorldMatrices(actor);
        gVertsOut = gVertsDrawn = gVertBuffer;
        gDepthsOut = gDepthsDrawn = gDepthBuffer;
        actorCountVerts(actor, &n0);
        v = gVertBuffer;
        for (i = 0; i != n0; i++, v++) {
            d0.vx = v->vx - gSuckInPoint.vx;
            d0.vy = v->vy - gSuckInPoint.vy;
            d0.vz = v->vz - gSuckInPoint.vz;
            Square0(&d0, &sq0);
            r = SquareRoot0(sq0.vx + sq0.vy + sq0.vz);
            if (r < min) {
                min = r;
            }
            if (max < r) {
                max = r;
            }
        }
        wk->near = min;
        wk->far = max + (max - min) / 16;
    }
    wk->t += gFrames;
    if (wk->t > wk->dur) {
        actor->pos.vx = gSuckInPoint.vx << 12;
        actor->pos.vy = gSuckInPoint.vy << 12;
        actor->pos.vz = gSuckInPoint.vz << 12;
        taskFree(wk);
        return;
    }
    actorSetMotionSpeed(actor, gFrames << 6);
    actorUpdateMotion(actor);
    actorBoneMatrices(actor);
    actorWorldMatrices(actor);
    gVertsOut = gVertsDrawn = gVertBuffer;
    gDepthsOut = gDepthsDrawn = gDepthBuffer;
    actorGetPointPos(actor, 9, &vec);
    sv.vx = vec.vx;
    sv.vy = vec.vy;
    sv.vz = vec.vz;
    lightsApply(&sv, 0);
    if (actor->flags & 0x160) {
        actorSkin(actor, gVertsOut, gDepthsOut);
    } else {
        s16 f;
        s32 cnt = actorFileCountMeshes(actor->model);

        f = 0;

        for (a = 0; a < cnt; a++) {
            f |= (&actor->colors[0].cd)[a * 4];
        }
        if (f & 0x60) {
            actorSkin(actor, gVertsOut, gDepthsOut);
        } else {
            actorTransformVerts(actor, &gVertsOut);
        }
    }
    actorGetBox(actor, &actor->min, &actor->max);
    actorCountVerts(actor, &n1);
    amp = wk->amp;
    v = gVertBuffer;
    lim = (amp + amp / 2) * wk->t / wk->dur - (amp + amp / 2) + (actor->pos.vy >> 12) + amp / 2;
    k = wk->k;
    for (i = 0; i != n1; i++, v++) {
        d.vx = v->vx - gSuckInPoint.vx;
        d.vy = v->vy - gSuckInPoint.vy;
        d.vz = v->vz - gSuckInPoint.vz;
        Square0(&d, &sq);
        SquareRoot0(sq.vx + sq.vy + sq.vz);
        if (v->vy < lim) {
            a = (v->vy + amp + (actor->pos.vy >> 12)) * wk->dur / (amp + amp / 2);
            w = wk->t - a;
            c = wk->dur - a;
            w = (w << 10) / c;
            ang = w + 0x400;
            v->vx += d.vx * rcos(ang) / 4096;
            v->vy += d.vy * rcos(ang) / 4096 + rcos(w * 2 + 0x400) * k / 4096;
            v->vz += d.vz * rcos(ang) / 4096;
        }
    }
    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    actorDrawMeshes(actor, gOt);
    actor->flags |= 1;
}

/* Command NEGAPOSI: show the screen in negative for some frames. */
void screenNegative(s32 mode, EffectMsg *msg) {
    *(u16 *)taskAllocMust(4, screenNegativeTask) = msg->u[2];
}

/* Show the screen as a photographic negative for a number of frames: copy it aside in five strips, then draw a
 * white rectangle and subtract the copy. */
void screenNegativeTask(s16 *a0) {
    DISPENV env;
    RECT rect;
    POLY_FT4 *p;
    POLY_F4 *f;
    DR_MOVE *m;
    u32 *ot;
    s32 i;

    ot = gOt;
    GetDispEnv(&env);
    a0[0] -= gFrames;
    if (a0[0] < 0) {
        taskFree(a0);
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
