#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_XLINE = 0x100,
    EFC_NEGAPOSI = 0x101,
};

typedef struct {
    u8 pad0[0x84];
    VECTOR v;
} ActorPlace;

extern u8 gEffectCommands[];

void particleAimAtCaster(Particle *particle);
void programStart(void);
void programFrame(void);
void screenNegative(s32 mode, EffectMsg *msg);
void screenNegativeTask(s16 *task);
void programEnd(void);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;
    Resource *res;

    switch (mode) {
    case EFC_NEGAPOSI:
        screenNegative(mode, msg);
        break;
    case EFC_XLINE:
        res = resourceFind(0xA, 0x306E6573);
        if (res != 0) {
            genMakeParticle(resourceData(res));
            genMakeParticle(resourceData(res));
        }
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

/* Point the particle at a caster and stretch it to reach. Never used. */
void particleAimAtCaster(Particle *particle) {
    VECTOR v, w;
    ActorPlace *place;
    s32 length;
    if (lookupCaster(particle->number) != 0) {
        v.vx = (place->v.vx >> 12) - (particle->x >> 16);
        v.vy = (place->v.vy >> 12) - (particle->y >> 16);
        v.vz = (place->v.vz >> 12) - (particle->z >> 16);
        Square0(&v, &w);
        length = SquareRoot0(w.vx + w.vz);
        particle->rotY = -ratan2(v.vz, v.vx);
        particle->scaleZ = length;
    }
    particleTask(particle);
}

/* Start: add the commands, get memory for the trails, start the script and let all casters play the script "main", if
 * there is one. */
void programStart(void) {
    BattleChar *caster;
    s32 i;

    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    trailsAlloc(1);
    trailsClear();
    if (resourceFind(0x1A, 0x6E69616D) != 0) { /* "main" */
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
