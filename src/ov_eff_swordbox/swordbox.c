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
} SuckIn;

extern u8 gEffectCommands[];
extern SVECTOR gSuckInPoint; /* where the character is pulled to */

void suckInPointSet(Particle *particle);
void programStart(void);
void programFrame(void);
void suckIn(s32 mode, EffectMsg *msg);
void suckInTask(SuckIn *suck);
void screenNegative(s32 mode, EffectMsg *msg);
void screenNegativeTask(s16 *task);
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
void suckInPointSet(Particle *particle) {
    gSuckInPoint.vx = particle->x >> 16;
    gSuckInPoint.vy = particle->y >> 16;
    gSuckInPoint.vz = particle->z >> 16;
}

/* Start: add the commands, start the scripts and let the particles "spot" say where the target is sucked in. */
void programStart(void) {
    s32 i;
    u32 pointSetter;
    u16 *command;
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
    pointSetter = (u32)suckInPointSet;
    command = particleFindCommand(((ParticleGen *)resourceData(resourceFind(10, 0x746F7073)))->script, 0x48);
    if (command != 0) {
        command[2] = pointSetter;
        command[3] = pointSetter >> 16;
    }
}

/* Nothing to do every frame. */
void programFrame(void) {
}

/* Command BAKYUMU (vacuum): the target is sucked in. */
void suckIn(s32 mode, EffectMsg *msg) {
    SuckIn *task;
    Actor *actor;
    task = taskAllocMust(0x14, suckInTask);
    task->t = 0;
    task->dur = (u16) (msg->u[2]);
    actor = lookupTarget(0)->actor;
    task->obj = actor;
    task->amp = -actor->top;
    task->k = (u16) (msg->u[4]);
}

/* Suck a character into the point gSuckInPoint: a wave runs along the body and pulls the vertices it has passed. */
void suckInTask(SuckIn *suck) {
    VECTOR squares0, delta0, vec;
    SVECTOR place;
    VECTOR squares, delta;
    s32 nverts, nverts2, lim, k;
    Actor *actor = suck->obj;
    SVECTOR *v;
    s32 i, r, amp, part, w, ang, timeLeft;

    if (suck->t == 0) {
        s32 min = 0x7FFF;
        s32 max = 0;
        s32 i;
        SVECTOR *v;

        actorBoneMatrices(actor);
        actorWorldMatrices(actor);
        gVertsOut = gVertsDrawn = gVertBuffer;
        gDepthsOut = gDepthsDrawn = gDepthBuffer;
        actorCountVerts(actor, &nverts);
        v = gVertBuffer;
        for (i = 0; i != nverts; i++, v++) {
            delta0.vx = v->vx - gSuckInPoint.vx;
            delta0.vy = v->vy - gSuckInPoint.vy;
            delta0.vz = v->vz - gSuckInPoint.vz;
            Square0(&delta0, &squares0);
            r = SquareRoot0(squares0.vx + squares0.vy + squares0.vz);
            if (r < min) {
                min = r;
            }
            if (max < r) {
                max = r;
            }
        }
        suck->near = min;
        suck->far = max + (max - min) / 16;
    }
    suck->t += gFrames;
    if (suck->t > suck->dur) {
        actor->pos.vx = gSuckInPoint.vx << 12;
        actor->pos.vy = gSuckInPoint.vy << 12;
        actor->pos.vz = gSuckInPoint.vz << 12;
        taskFree(suck);
        return;
    }
    actorSetMotionSpeed(actor, gFrames << 6);
    actorUpdateMotion(actor);
    actorBoneMatrices(actor);
    actorWorldMatrices(actor);
    gVertsOut = gVertsDrawn = gVertBuffer;
    gDepthsOut = gDepthsDrawn = gDepthBuffer;
    actorGetPointPos(actor, 9, &vec);
    place.vx = vec.vx;
    place.vy = vec.vy;
    place.vz = vec.vz;
    lightsApply(&place, 0);
    if (actor->flags & 0x160) {
        actorSkin(actor, gVertsOut, gDepthsOut);
    } else {
        s16 codes;
        s32 cnt = actorFileCountMeshes(actor->model);

        codes = 0;

        for (part = 0; part < cnt; part++) {
            codes |= (&actor->colors[0].cd)[part * 4];
        }
        if (codes & 0x60) {
            actorSkin(actor, gVertsOut, gDepthsOut);
        } else {
            actorTransformVerts(actor, &gVertsOut);
        }
    }
    actorGetBox(actor, &actor->min, &actor->max);
    actorCountVerts(actor, &nverts2);
    amp = suck->amp;
    v = gVertBuffer;
    lim = (amp + amp / 2) * suck->t / suck->dur - (amp + amp / 2) + (actor->pos.vy >> 12) + amp / 2;
    k = suck->k;
    for (i = 0; i != nverts2; i++, v++) {
        delta.vx = v->vx - gSuckInPoint.vx;
        delta.vy = v->vy - gSuckInPoint.vy;
        delta.vz = v->vz - gSuckInPoint.vz;
        Square0(&delta, &squares);
        SquareRoot0(squares.vx + squares.vy + squares.vz);
        if (v->vy < lim) {
            part = (v->vy + amp + (actor->pos.vy >> 12)) * suck->dur / (amp + amp / 2);
            w = suck->t - part;
            timeLeft = suck->dur - part;
            w = (w << 10) / timeLeft;
            ang = w + 0x400;
            v->vx += delta.vx * rcos(ang) / 4096;
            v->vy += delta.vy * rcos(ang) / 4096 + rcos(w * 2 + 0x400) * k / 4096;
            v->vz += delta.vz * rcos(ang) / 4096;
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
void screenNegativeTask(s16 *task) {
    DISPENV env;
    RECT rect;
    POLY_FT4 *polyTex;
    POLY_F4 *polyFlat;
    DR_MOVE *move;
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
        polyTex = (POLY_FT4 *)gPacket;
        gPacket += sizeof(POLY_FT4);
        SetPolyFT4(polyTex);
        polyTex->r0 = 0x80;
        polyTex->g0 = 0x80;
        polyTex->b0 = 0x80;
        polyTex->code |= 2;
        polyTex->u0 = 0;
        polyTex->v0 = 0;
        polyTex->u1 = 64;
        polyTex->v1 = 0;
        polyTex->u2 = 0;
        polyTex->v2 = env.disp.h;
        polyTex->u3 = 64;
        polyTex->v3 = env.disp.h;
        polyTex->x0 = i * 64;
        polyTex->y0 = 0;
        polyTex->x1 = i * 64 + 64;
        polyTex->y1 = 0;
        polyTex->x2 = i * 64;
        polyTex->y2 = env.disp.h;
        polyTex->x3 = i * 64 + 64;
        polyTex->y3 = env.disp.h;
        polyTex->tpage = GetTPage(2, 2, 0x1C0, 0x100);
        AddPrim(ot, polyTex);
        polyFlat = (POLY_F4 *)gPacket;
        gPacket += sizeof(POLY_F4);
        SetPolyF4(polyFlat);
        polyFlat->r0 = 0xFF;
        polyFlat->g0 = 0xFF;
        polyFlat->b0 = 0xFF;
        polyFlat->x0 = i * 64;
        polyFlat->y0 = 0;
        polyFlat->x1 = i * 64 + 64;
        polyFlat->y1 = 0;
        polyFlat->x2 = i * 64;
        polyFlat->y2 = env.disp.h;
        polyFlat->x3 = i * 64 + 64;
        polyFlat->y3 = env.disp.h;
        AddPrim(ot, polyFlat);
        {
            DR_STP *stp = (DR_STP *)gPacket;
            gPacket += sizeof(DR_STP);
            stp->tag.len = 2;
            stp->code[0] = 0xE6000000;
            stp->code[1] = 0;
            AddPrim(ot, stp);
        }
        rect = env.disp;
        rect.w = 64;
        rect.x += i * 64;
        move = (DR_MOVE *)gPacket;
        gPacket += 0x18;
        SetDrawMove(move, &rect, 0x1C0, 0x100);
        AddPrim(ot, move);
        {
            DR_STP *stp = (DR_STP *)gPacket;
            gPacket += sizeof(DR_STP);
            stp->tag.len = 2;
            stp->code[0] = 0xE6000001;
            stp->code[1] = 0;
            AddPrim(ot, stp);
        }
    }
}

/* End: take the commands away and give back the memory of the trails. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
    trailsFree();
}
