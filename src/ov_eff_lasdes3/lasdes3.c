#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_TARGET_CRASH = 0x100,           /* s lenge, s col_lenge, s takasa, c hahen, c random, s zengo, s sayuu */
    EFC_NEGAPOSI = 0x101,
    EFC_ENVMAP_FADEOUT = 0x102,
    EFC_ENVMAP_FADEOUT_RESET = 0x103,
    EFC_HIDE_ENVELOP = 0x104,           /* s envelop num */
    EFC_SHOW_ENVELOP = 0x105,           /* s envelop num */
    EFC_KIE1_LIFE = 0x106,              /* s life */
};

typedef struct {
    s16 time, duration, travel, range, yofs, rate;
    BattleChar *target;   /* 0x0C */
    s16 odds, dz, dx;   /* 0x10 */
} Dissolve;
typedef struct {
    SVECTOR v[4];
    u8 uv[8];
    u16 tpage, clut, clut2;
    u8 quad;
} ShardShape;
typedef struct {
    u8 pad0[0x1C];
    ShardShape *def;
    u8 pad20[0x54];
    u32 col;
    u8 pad78[0x6];
    s16 zofs;
} ShardParticle;
typedef struct {
    u32 tag, col;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
} PolyFT3;
typedef struct {
    u32 tag, col;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} PolyFT4;
typedef struct {
    u8 u0, v0, u1, v1, u2, v2;
    s16 i2, i0, i1;
} FaceT3;
typedef struct {
    u32 c;
    s16 i0, i1, i2, i3;
} FaceF4;
typedef struct {
    u8 u0, v0, u1, v1, u2, v2, u3, v3;
    s16 i0, i1, i2, i3;
} FaceT4;
typedef struct {
    SVECTOR v[4];
    u8 u0, v0, u1, v1, u2, v2, u3, v3;
    u16 tpage, clut, clut2;
    u8 quad, used;
} Shard;
typedef struct {
    s32 x, y, z, gen, vx, vy, vz;
    Shard *shard;            /* 0x1C */
} ShardMover;
typedef struct {
    u32 w[10];
} WordsGT3;

extern u8 gOtShift;
extern s32 gDepthShift;
extern s32 gMostVerts;
extern s32 gVanishFrames;
extern s32 gDissolveGen; /* particles for where the character dissolves */
extern s32 gDissolveGen2;
extern u8 gEffectCommands[];
extern u8 gHiddenPacket[]; /* packets for polygons that are not drawn go here */
extern s32 gPaletteBefore[];
extern u16 gPaletteNow[];
void SetPolyFT3(void *);
ShardMover *particleMakeAll(s32);

void screenNegative(s32 mode, EffectMsg *msg);
void screenNegativeTask(s16 *task);
void dissolveTask(Dissolve *task);
void programStart(void);
void programFrame(void);
void paletteFadeTask(Dissolve *obj);
void programEnd(void);
void particleDrawTwice(ShardParticle *obj);
void dissolveDraw(Actor *actor, s32 near, s32 range, s32 yofs, s32 rate, s32 odds, s32 dz, s32 dx);

/* Effect entry: start, every frame, end and the commands of the effect's script. */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 res;
    RECT r;
    BattleChar *targetWho, *targetWho2;
    Actor *actor;
    Dissolve *t, *dissolve;

    switch (mode) {
    case EFC_KIE1_LIFE:
        gVanishFrames = msg->h[4];
        break;
    case EFC_SHOW_ENVELOP:
        actorClearMeshFlags(lookupTarget(0)->actor, msg->h[4], 1);
        break;
    case EFC_HIDE_ENVELOP:
        actorSetMeshFlags(lookupTarget(0)->actor, msg->h[4], 1);
        break;
    case EFC_NEGAPOSI:
        screenNegative(0x101, msg);
        break;
    case EFC_ENVMAP_FADEOUT:
        t = taskAllocMust(4, paletteFadeTask);
        t->time = 0;
        t->duration = msg->u[2];
        break;
    case EFC_ENVMAP_FADEOUT_RESET:
        r.x = 0;
        r.y = 0xEF;
        r.w = 0x100;
        r.h = 1;
        LoadImage(&r, gPaletteBefore);
        break;
    case EFC_TARGET_CRASH:
        targetWho = lookupTarget(0);
        dissolve = taskAllocMust(0x18, dissolveTask);
        dissolve->time = 0;
        dissolve->duration = msg->u[2];
        dissolve->target = targetWho;
        dissolve->travel = msg->h[4];
        dissolve->range = msg->h[5];
        dissolve->yofs = msg->h[6];
        dissolve->rate = msg->b[14];
        dissolve->odds = msg->b[15];
        dissolve->dz = msg->h[8];
        dissolve->dx = msg->h[9];
        break;
    case 0x59:
        targetWho2 = lookupTarget(msg->h[5]);
        if (targetWho2 != 0) {
            actor = targetWho2->actor;
            actor->loop = msg->h[6];
            actor->scriptSpeed = *(s16 *)&msg->b[14] + 0x40;
            actorStartMotion(targetWho2->actor, msg->h[4], 0x20);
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
        res = effectCommand(2, msg);
        break;
    default:
        res = effectCommand(mode, msg);
        break;
    }
    return res;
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

/* Dissolve a model over time. */
void dissolveTask(Dissolve *task) {
    Actor *actor = task->target->actor;
    s32 traveled;
    task->time += gFrames;
    if (task->duration < task->time) {
        taskFree(task);
    } else {
        traveled = task->travel * task->time / task->duration;
        actorUpdateMotion(actor);
        actorBoneMatrices(actor);
        actorWorldMatrices(actor);
        dissolveDraw(actor, traveled + task->range, task->range, task->yofs, task->rate, task->odds, task->dz, task->dx);
    }
}

/* Effect setup: loads the "kie0"/"kie1" resources and saves the palette row from VRAM. */
void programStart(void) {
    RECT rect;
    Resource *res;

    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    res = resourceFind(10, 0x3065696B);
    if (res != 0) {
        gDissolveGen = (s32)resourceData(res);
    }
    res = resourceFind(10, 0x3165696B);
    if (res != 0) {
        gDissolveGen2 = (s32)resourceData(res);
    }
    lookupTarget(0)->actor->signal = 8;
    rect.x = 0;
    rect.y = 0xEF;
    rect.w = 0x100;
    rect.h = 1;
    StoreImage(&rect, gPaletteBefore);
}

/* Nothing to do every frame. */
void programFrame(void) {
}

#define gte_lddp_t(r0) __asm__ volatile ("addu $12, %0, $0; mtc2 $12, $8" : : "r"(r0) : "$12")

#define gte_ldlvl_t(r0) __asm__ volatile ("addu $12, %0, $0; lwc2 $9, 0($12); lwc2 $10, 4($12); lwc2 $11, 8($12)" : : "r"(r0) : "$12")

#define gte_gpf12() __asm__ volatile ("nop; nop; gpf 1")

#define gte_stlvl_t(r0) __asm__ volatile ("addu $12, %0, $0; swc2 $9, 0($12); swc2 $10, 4($12); swc2 $11, 8($12)" : : "r"(r0) : "$12", "memory")

/* Fades the 256-colour palette towards black as the timer runs out, then uploads it to VRAM. */
void paletteFadeTask(Dissolve *obj) {
    s32 parts[3];
    RECT rect;
    s32 level;
    s16 t;
    u16 *src;
    u16 *dst;
    s32 i;

    t = obj->time += gFrames;
    if (obj->duration < t) {
        level = 0;
        taskFree(obj);
    } else {
        level = 0x100 - (t << 8) / obj->duration;
    }
    src = (u16 *)gPaletteBefore;
    dst = gPaletteNow;
    gte_lddp_t(level << 4);
    i = 0;
    do {
        parts[0] = *src & 0x1F;
        parts[1] = *src & 0x3E0;
        parts[2] = *src & 0x7C00;
        gte_ldlvl_t(parts);
        gte_gpf12();
        gte_stlvl_t(parts);
        i++;
        src++;
        *dst++ = ((u16)parts[0] & 0x1F) | ((u16)parts[1] & 0x3E0) | ((u16)parts[2] & 0x7C00) | 0x8000;
    } while (i != 0x100);
    rect.x = 0;
    rect.y = 0xEF;
    rect.w = 0x100;
    rect.h = 1;
    LoadImage(&rect, gPaletteNow);
}

/* End: take the commands away. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
}

#define gte_ldv3_t(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12); lwc2 $2, 0($13); lwc2 $3, 4($13); lwc2 $4, 0($14); lwc2 $5, 4($14)" : : : "$12", "$13", "$14", "$15"); }

#define gte_ldv0_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12)" : : : "$12", "$13", "$14", "$15"); }

#define gte_stsxy3_t(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $12, 0($12); swc2 $13, 0($13); swc2 $14, 0($14)" : : : "$12", "$13", "$14", "$15", "memory"); }

#define gte_stsxy_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $14, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }

#define gte_stflg_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("cfc2 $13, $31; nop; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }

#define gte_stszotz_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("mfc2 $13, $19; nop; sra $13, $13, 2; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }

/* Draw one textured triangle or quad twice: additive first, then a subtractive copy with its own clut. */
void particleDrawTwice(ShardParticle *obj) {
    s32 flag, otz;
    ShardShape *def;

    if ((u8)particleSetGte((Particle *)obj)) {
        return;
    }
    def = obj->def;
    if (def->quad) {
        PolyFT4 *poly, *polyCopy;

        poly = (PolyFT4 *)gPacket;
        gPacket += sizeof(PolyFT4);
        if (gPacketEnd < gPacket) {
            gPacket = (u8 *)poly;
            return;
        }
        poly->col = obj->col;
        SetPolyFT4(poly);
        SetSemiTrans(poly, 1);
        SetShadeTex(poly, 0);
        poly->clut = def->clut;
        poly->tpage = def->tpage;
        poly->u0 = def->uv[0];
        poly->u1 = def->uv[2];
        poly->u2 = def->uv[4];
        poly->u3 = def->uv[6];
        poly->v0 = def->uv[1];
        poly->v1 = def->uv[3];
        poly->v2 = def->uv[5];
        poly->v3 = def->uv[7];
        gte_ldv3_t(&def->v[0], &def->v[1], &def->v[2]);
        gte_rtpt();
        gte_stsxy3_t(&poly->x0, &poly->x1, &poly->x2);
        gte_ldv0_t(&def->v[3]);
        gte_rtps();
        gte_stsxy_t(&poly->x3);
        gte_stflg_t(&flag);
        if (flag < 0) {
            gPacket -= sizeof(PolyFT4);
            return;
        }
        poly->tpage = (poly->tpage & 0xFF9F) | 0x20;
        gte_stszotz_t(&otz);
        otz >>= gOtShift;
        otz += obj->zofs;
        if (otz < 0) {
            otz = 0;
        }
        ((OT_TAG *)poly)->addr = ((OT_TAG *)&gOt[otz])->addr;
        ((OT_TAG *)&gOt[otz])->addr = (u32)poly;
        polyCopy = (PolyFT4 *)gPacket;
        gPacket += sizeof(PolyFT4);
        if (gPacketEnd < gPacket) {
            gPacket = (u8 *)polyCopy;
            return;
        }
        *polyCopy = *poly;
        polyCopy->tpage = (polyCopy->tpage & 0xFF9F) | 0x40;
        polyCopy->clut = def->clut2;
        AddPrim(&gOt[otz], polyCopy);
    } else {
        PolyFT3 *poly, *polyCopy;

        poly = (PolyFT3 *)gPacket;
        gPacket += sizeof(PolyFT3);
        if (gPacketEnd < gPacket) {
            gPacket = (u8 *)poly;
            return;
        }
        poly->col = obj->col;
        SetPolyFT3(poly);
        SetSemiTrans(poly, 1);
        SetShadeTex(poly, 0);
        poly->clut = def->clut;
        poly->tpage = def->tpage;
        poly->u0 = def->uv[0];
        poly->u1 = def->uv[2];
        poly->u2 = def->uv[4];
        poly->v0 = def->uv[1];
        poly->v1 = def->uv[3];
        poly->v2 = def->uv[5];
        poly->tpage = (poly->tpage & 0xFF9F) | 0x20;
        gte_ldv3_t(&def->v[0], &def->v[1], &def->v[2]);
        gte_rtpt();
        gte_stsxy3_t(&poly->x0, &poly->x1, &poly->x2);
        gte_stflg_t(&flag);
        if (flag < 0) {
            gPacket -= sizeof(PolyFT3);
            return;
        }
        gte_stszotz_t(&otz);
        otz >>= gOtShift;
        otz += obj->zofs;
        if (otz < 0) {
            otz = 0;
        }
        ((OT_TAG *)poly)->addr = ((OT_TAG *)&gOt[otz])->addr;
        ((OT_TAG *)&gOt[otz])->addr = (u32)poly;
        polyCopy = (PolyFT3 *)gPacket;
        gPacket += sizeof(PolyFT3);
        if (gPacketEnd < gPacket) {
            gPacket = (u8 *)polyCopy;
            return;
        }
        *polyCopy = *poly;
        polyCopy->tpage = (polyCopy->tpage & 0xFF9F) | 0x40;
        polyCopy->clut = def->clut2;
        AddPrim(&gOt[otz], polyCopy);
    }
}

#define gte_nclip() __asm__ volatile ("nop; nop; nclip")

#define gte_stopz_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $24, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }

#define gte_avsz4() __asm__ volatile ("nop; nop; avsz4")

/* Draw a model with every vertex shaded by its distance, and leave particles where it starts to fade. */
void dissolveDraw(Actor *actor, s32 near, s32 range, s32 yofs, s32 rate, s32 odds, s32 dz, s32 dx) {
    SVECTOR buf[32];
    MATRIX matrix; /* not used in this version */
    VECTOR place, center, org, delta;
    u32 *hdr;
    s32 flg, opz;
    u32 otz;
    s32 opz2;
    s32 i;
    s32 tpage, clut, num;
    Shard *pts;
    s32 cnt;
    u32 *words;
    u32 j;
    u8 semi;
    s32 n, r, k;
    SVECTOR *v0, *v1, *v2, *v3;
    POLY_GT4 *poly, *polyCopy;
    s32 count;
    ShardMover *made;
    Shard *shard, *h;
    POLY_F4 *flat;
    FaceT3 *face3;
    FaceF4 *face4;
    FaceT4 *faceT4;

    pts = memAlloc(gMostVerts * 16, 1, 1);
    actor->flags |= 1;
    actorTransformVerts(actor, &gVertBuffer);
    place.vx = actor->pos.vx >> 12;
    place.vy = actor->pos.vy >> 12;
    place.vz = actor->pos.vz >> 12;
    center.vx = place.vx;
    center.vy = place.vy;
    center.vz = place.vz;
    org.vx = place.vx;
    org.vy = place.vy;
    org.vz = place.vz;
    center.vy += yofs;
    center.vx += dx;
    center.vz += dz;
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    cnt = 0;
    num = *actor->model->meshes;
    i = 0;
    if (num > 0) {
        do {
            semi = actor->colors[i].cd & 2;
            tpage = actor->tpage;
            tpage |= (actor->colors[i].cd & 0xC) << 3;
            clut = actor->clut;
            actorMeshPrims(actor, i, &hdr);
            words = hdr + 1;
            for (j = 0; j < *hdr; j++) {
                n = *words >> 16;
                r = 0;
                switch (*words & 0xFF) {
                case 0x24: /* textured triangles */
                    words++;
                    face3 = (FaceT3 *)*words++;
                    while (n-- > 0) {
                        poly = (void *)gPacket;
                        gPacket += 0x28;
                        if (gPacketEnd < gPacket) {
                            gPacket = (void *)poly;
                            poly = (void *)&gHiddenPacket;
                        }
                        SetPolyGT3(poly);
                        if (face3->i0 >= 0) {
                            v0 = &gVertBuffer[(face3->i0 >> 1) / 8];
                        } else {
                            v0 = &buf[(r + (face3->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (face3->i1 >= 0) {
                            v1 = &gVertBuffer[(face3->i1 >> 1) / 8];
                        } else {
                            v1 = &buf[(r + (face3->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (face3->i2 >= 0) {
                            v2 = &gVertBuffer[face3->i2 / 8];
                        } else {
                            v2 = &buf[(r + face3->i2 / 8) & 0x1F];
                        }
                        r += 2;
                        r &= 0x1F;
                        gte_ldv3_t(v0, v1, v2);
                        gte_rtpt();
                        gte_stflg_t(&flg);
                        gte_nclip();
                        gte_stopz_t(&opz);
                        (buf + ((r - 4) & 0x1F))->vx = v0->vx;
                        (buf + ((r - 4) & 0x1F))->vy = v0->vy;
                        (buf + ((r - 4) & 0x1F))->vz = v0->vz;
                        (buf + ((r - 3) & 0x1F))->vx = v1->vx;
                        (buf + ((r - 3) & 0x1F))->vy = v1->vy;
                        (buf + ((r - 3) & 0x1F))->vz = v1->vz;
                        (buf + ((r - 2) & 0x1F))->vx = v2->vx;
                        (buf + ((r - 2) & 0x1F))->vy = v2->vy;
                        (buf + ((r - 2) & 0x1F))->vz = v2->vz;
                        if (opz > 0 && flg >= 0) {
                            gte_stsxy3_t(&poly->x0, &poly->x1, &poly->x2);
                            gte_stszotz_t(&otz);
                            otz >>= gDepthShift;
                            place.vx = v0->vx - center.vx;
                            place.vy = v0->vy - center.vy;
                            place.vz = v0->vz - center.vz;
                            Square0(&place, &place);
                            k = SquareRoot0(place.vx + place.vy + place.vz) - near;
                            if (k < 0) {
                                k += range;
                                if (k < 0) {
                                    k = 0;
                                }
                                k = (k << 7) / range;
                            } else {
                                k = 0x80;
                            }
                            poly->r0 = k;
                            poly->g0 = k;
                            poly->b0 = k;
                            place.vx = v1->vx - center.vx;
                            place.vy = v1->vy - center.vy;
                            place.vz = v1->vz - center.vz;
                            Square0(&place, &place);
                            k = SquareRoot0(place.vx + place.vy + place.vz) - near;
                            if (k < 0) {
                                k += range;
                                if (k < 0) {
                                    k = 0;
                                }
                                k = (k << 7) / range;
                            } else {
                                k = 0x80;
                            }
                            poly->r1 = k;
                            poly->g1 = k;
                            poly->b1 = k;
                            place.vx = v2->vx - center.vx;
                            place.vy = v2->vy - center.vy;
                            place.vz = v2->vz - center.vz;
                            Square0(&place, &place);
                            k = SquareRoot0(place.vx + place.vy + place.vz) - near;
                            if (k < 0) {
                                k += range;
                                if (k < 0) {
                                    k = 0;
                                }
                                k = (k << 7) / range;
                            } else {
                                k = 0x80;
                            }
                            poly->r2 = k;
                            poly->g2 = k;
                            poly->b2 = k;
                            poly->u0 = face3->u0;
                            poly->u1 = face3->u1;
                            poly->u2 = face3->u2;
                            poly->v0 = face3->v0;
                            poly->v1 = face3->v1;
                            poly->v2 = face3->v2;
                            poly->tpage = tpage;
                            poly->clut = clut;
                            if (face3->i0 & 1) {
                                poly->clut = clut + 0x40;
                            }
                            if (face3->i1 & 1) {
                                poly->tpage++;
                            }
                            poly->tpage = (poly->tpage & 0xFF9F) | 0x20;
                            if (poly->r0 != 0 || poly->r1 != 0 || poly->r2 != 0) {
                                if (poly->r0 == 0x80 && poly->r1 == 0x80 && poly->r2 == 0x80) {
                                    if (semi != 0) {
                                        SetSemiTrans(poly, 1);
                                    }
                                    if (poly != (void *)&gHiddenPacket) {
                                        AddPrim(&gOt[otz], poly);
                                    }
                                } else {
                                    SetSemiTrans(poly, 1);
                                    polyCopy = (void *)gPacket;
                                    gPacket += 0x34;
                                    if (gPacketEnd < gPacket) {
                                        gPacket = (void *)polyCopy;
                                        polyCopy = (void *)&gHiddenPacket;
                                    }
                                    *(WordsGT3 *)polyCopy = *(WordsGT3 *)poly;
                                    polyCopy->tpage = (polyCopy->tpage & 0xFF9F) | 0x40;
                                    polyCopy->clut = actor->whiteClut;
                                    if (poly != (void *)&gHiddenPacket) {
                                        AddPrim(&gOt[otz], poly);
                                    }
                                    if (polyCopy != (void *)&gHiddenPacket) {
                                        AddPrim(&gOt[otz], polyCopy);
                                    }
                                    if (poly->r0 < 0x40) {
                                        Shard *h = &pts[cnt++];
                                        h->v[0].vx = v0->vx;
                                        h->v[0].vy = v0->vy;
                                        h->v[0].vz = v0->vz;
                                        h->v[1].vx = v1->vx;
                                        h->v[1].vy = v1->vy;
                                        h->v[1].vz = v1->vz;
                                        h->v[2].vx = v2->vx;
                                        h->v[2].vy = v2->vy;
                                        h->v[2].vz = v2->vz;
                                        h->quad = 0;
                                        h->tpage = poly->tpage;
                                        h->clut = poly->clut;
                                        h->clut2 = actor->whiteClut;
                                        h->u0 = face3->u0;
                                        h->u1 = face3->u1;
                                        h->u2 = face3->u2;
                                        h->v0 = face3->v0;
                                        h->v1 = face3->v1;
                                        h->v2 = face3->v2;
                                        h->used = 0;
                                    }
                                }
                            }
                        }
                        face3++;
                    }
                    break;
                case 0x20: /* flat triangles */
                    words++;
                    face4 = (FaceF4 *)*words++;
                    while (n-- > 0) {
                        flat = (void *)gPacket;
                        gPacket += 0x14;
                        if (gPacketEnd < gPacket) {
                            gPacket = (void *)flat;
                            flat = (void *)&gHiddenPacket;
                        }
                        SetPolyF3(flat);
                        SetSemiTrans(flat, 0);
                        SetShadeTex(flat, 1);
                        if (face4->i0 >= 0) {
                            v0 = &gVertBuffer[face4->i0 / 8];
                        } else {
                            v0 = &buf[(r + (face4->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (face4->i1 >= 0) {
                            v1 = &gVertBuffer[face4->i1 / 8];
                        } else {
                            v1 = &buf[(r + (face4->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (face4->i2 >= 0) {
                            v2 = &gVertBuffer[face4->i2 / 8];
                        } else {
                            v2 = &buf[(r + face4->i2 / 8) & 0x1F];
                        }
                        r += 2;
                        r &= 0x1F;
                        gte_ldv3_t(v0, v1, v2);
                        gte_rtpt();
                        gte_stflg_t(&flg);
                        gte_nclip();
                        gte_stopz_t(&opz);
                        (buf + ((r - 4) & 0x1F))->vx = v0->vx;
                        (buf + ((r - 4) & 0x1F))->vy = v0->vy;
                        (buf + ((r - 4) & 0x1F))->vz = v0->vz;
                        (buf + ((r - 3) & 0x1F))->vx = v1->vx;
                        (buf + ((r - 3) & 0x1F))->vy = v1->vy;
                        (buf + ((r - 3) & 0x1F))->vz = v1->vz;
                        (buf + ((r - 2) & 0x1F))->vx = v2->vx;
                        (buf + ((r - 2) & 0x1F))->vy = v2->vy;
                        (buf + ((r - 2) & 0x1F))->vz = v2->vz;
                        if (opz > 0 && flg >= 0) {
                            gte_stsxy3_t(&flat->x0, &flat->x1, &flat->x2);
                            gte_stszotz_t(&otz);
                            otz >>= gDepthShift;
                            if (flat != (void *)&gHiddenPacket) {
                                AddPrim(&gOt[otz], flat);
                            }
                        }
                        face4++;
                    }
                    break;
                case 0x28: /* flat quads */
                    words++;
                    face4 = (FaceF4 *)*words++;
                    while (n-- > 0) {
                        if (face4->i0 >= 0) {
                            v0 = &gVertBuffer[face4->i0 / 8];
                        } else {
                            v0 = &buf[(r + face4->i0 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (face4->i1 >= 0) {
                            v1 = &gVertBuffer[face4->i1 / 8];
                        } else {
                            v1 = &buf[(r + face4->i1 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (face4->i2 >= 0) {
                            v2 = &gVertBuffer[face4->i2 / 8];
                        } else {
                            v2 = &buf[(r + face4->i2 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (face4->i3 >= 0) {
                            v3 = &gVertBuffer[face4->i3 / 8];
                        } else {
                            v3 = &buf[(r + face4->i3 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        flat = (void *)gPacket;
                        gPacket += 0x18;
                        if (gPacketEnd < gPacket) {
                            gPacket = (void *)flat;
                            flat = (void *)&gHiddenPacket;
                        }
                        SetPolyF4(flat);
                        SetSemiTrans(flat, 0);
                        SetShadeTex(flat, 1);
                        gte_ldv3_t(v0, v1, v2);
                        gte_rtpt();
                        gte_stflg_t(&flg);
                        gte_nclip();
                        gte_stopz_t(&opz);
                        gte_stsxy3_t(&flat->x0, &flat->x1, &flat->x2);
                        gte_ldv0_t(v3);
                        gte_rtps();
                        gte_nclip();
                        gte_stopz_t(&opz2);
                        gte_stsxy_t(&flat->x3);
                        (buf + ((r - 4) & 0x1F))->vx = v0->vx;
                        (buf + ((r - 4) & 0x1F))->vy = v0->vy;
                        (buf + ((r - 4) & 0x1F))->vz = v0->vz;
                        (buf + ((r - 3) & 0x1F))->vx = v1->vx;
                        (buf + ((r - 3) & 0x1F))->vy = v1->vy;
                        (buf + ((r - 3) & 0x1F))->vz = v1->vz;
                        (buf + ((r - 2) & 0x1F))->vx = v2->vx;
                        (buf + ((r - 2) & 0x1F))->vy = v2->vy;
                        (buf + ((r - 2) & 0x1F))->vz = v2->vz;
                        (buf + ((r - 1) & 0x1F))->vx = v3->vx;
                        (buf + ((r - 1) & 0x1F))->vy = v3->vy;
                        (buf + ((r - 1) & 0x1F))->vz = v3->vz;
                        if ((opz > 0 || opz2 <= 0) && flg >= 0) {
                            gte_avsz4();
                            gte_stszotz_t(&otz);
                            otz >>= gDepthShift;
                            if (flat != (void *)&gHiddenPacket) {
                                AddPrim(&gOt[otz], flat);
                            }
                        }
                        face4++;
                    }
                    break;
                case 0x2C: /* textured quads */
                    words++;
                    faceT4 = (FaceT4 *)*words++;
                    while (n-- > 0) {
                        if (faceT4->i0 >= 0) {
                            v0 = &gVertBuffer[(faceT4->i0 >> 1) / 8];
                        } else {
                            v0 = &buf[(r + (faceT4->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (faceT4->i1 >= 0) {
                            v1 = &gVertBuffer[(faceT4->i1 >> 1) / 8];
                        } else {
                            v1 = &buf[(r + (faceT4->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (faceT4->i2 >= 0) {
                            v2 = &gVertBuffer[faceT4->i2 / 8];
                        } else {
                            v2 = &buf[(r + faceT4->i2 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (faceT4->i3 >= 0) {
                            v3 = &gVertBuffer[faceT4->i3 / 8];
                        } else {
                            v3 = &buf[(r + faceT4->i3 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        poly = (void *)gPacket;
                        gPacket += 0x34;
                        if (gPacketEnd < gPacket) {
                            gPacket = (void *)poly;
                            poly = (void *)&gHiddenPacket;
                        }
                        SetPolyGT4(poly);
                        gte_ldv3_t(v0, v1, v2);
                        gte_rtpt();
                        gte_stflg_t(&flg);
                        gte_nclip();
                        gte_stopz_t(&opz);
                        gte_stsxy3_t(&poly->x0, &poly->x1, &poly->x2);
                        gte_ldv0_t(v3);
                        gte_rtps();
                        gte_nclip();
                        gte_stopz_t(&opz2);
                        gte_stsxy_t(&poly->x3);
                        (buf + ((r - 4) & 0x1F))->vx = v0->vx;
                        (buf + ((r - 4) & 0x1F))->vy = v0->vy;
                        (buf + ((r - 4) & 0x1F))->vz = v0->vz;
                        (buf + ((r - 3) & 0x1F))->vx = v1->vx;
                        (buf + ((r - 3) & 0x1F))->vy = v1->vy;
                        (buf + ((r - 3) & 0x1F))->vz = v1->vz;
                        (buf + ((r - 2) & 0x1F))->vx = v2->vx;
                        (buf + ((r - 2) & 0x1F))->vy = v2->vy;
                        (buf + ((r - 2) & 0x1F))->vz = v2->vz;
                        (buf + ((r - 1) & 0x1F))->vx = v3->vx;
                        (buf + ((r - 1) & 0x1F))->vy = v3->vy;
                        (buf + ((r - 1) & 0x1F))->vz = v3->vz;
                        if ((opz > 0 || opz2 <= 0) && flg >= 0) {
                            gte_avsz4();
                            gte_stszotz_t(&otz);
                            otz >>= gDepthShift;
                            delta.vx = v0->vx - center.vx;
                            delta.vy = v0->vy - center.vy;
                            delta.vz = v0->vz - center.vz;
                            Square0(&delta, &delta);
                            k = SquareRoot0(delta.vx + delta.vy + delta.vz) - near;
                            if (k < 0) {
                                k += range;
                                if (k < 0) {
                                    k = 0;
                                }
                                k = (k << 7) / range;
                            } else {
                                k = 0x80;
                            }
                            poly->r0 = k;
                            poly->g0 = k;
                            poly->b0 = k;
                            delta.vx = v1->vx - center.vx;
                            delta.vy = v1->vy - center.vy;
                            delta.vz = v1->vz - center.vz;
                            Square0(&delta, &delta);
                            k = SquareRoot0(delta.vx + delta.vy + delta.vz) - near;
                            if (k < 0) {
                                k += range;
                                if (k < 0) {
                                    k = 0;
                                }
                                k = (k << 7) / range;
                            } else {
                                k = 0x80;
                            }
                            poly->r1 = k;
                            poly->g1 = k;
                            poly->b1 = k;
                            delta.vx = v2->vx - center.vx;
                            delta.vy = v2->vy - center.vy;
                            delta.vz = v2->vz - center.vz;
                            Square0(&delta, &delta);
                            k = SquareRoot0(delta.vx + delta.vy + delta.vz) - near;
                            if (k < 0) {
                                k += range;
                                if (k < 0) {
                                    k = 0;
                                }
                                k = (k << 7) / range;
                            } else {
                                k = 0x80;
                            }
                            poly->r2 = k;
                            poly->g2 = k;
                            poly->b2 = k;
                            delta.vx = v3->vx - center.vx;
                            delta.vy = v3->vy - center.vy;
                            delta.vz = v3->vz - center.vz;
                            Square0(&delta, &delta);
                            k = SquareRoot0(delta.vx + delta.vy + delta.vz) - near;
                            if (k < 0) {
                                k += range;
                                if (k < 0) {
                                    k = 0;
                                }
                                k = (k << 7) / range;
                            } else {
                                k = 0x80;
                            }
                            poly->r3 = k;
                            poly->g3 = k;
                            poly->b3 = k;
                            poly->u0 = faceT4->u0;
                            poly->u1 = faceT4->u1;
                            poly->u2 = faceT4->u2;
                            poly->u3 = faceT4->u3;
                            poly->v0 = faceT4->v0;
                            poly->v1 = faceT4->v1;
                            poly->v2 = faceT4->v2;
                            poly->v3 = faceT4->v3;
                            poly->tpage = tpage;
                            poly->clut = clut;
                            if (faceT4->i0 & 1) {
                                poly->clut = clut + 0x40;
                            }
                            if (faceT4->i1 & 1) {
                                poly->tpage++;
                            }
                            poly->tpage = (poly->tpage & 0xFF9F) | 0x20;
                            if (poly->r0 != 0 || poly->r1 != 0 || poly->r2 != 0 || poly->r3 != 0) {
                                if (poly->r0 == 0x80 && poly->r1 == 0x80 && poly->r2 == 0x80 && poly->r3 == 0x80) {
                                    if (semi != 0) {
                                        SetSemiTrans(poly, 1);
                                    }
                                    if (poly != (void *)&gHiddenPacket) {
                                        AddPrim(&gOt[otz], poly);
                                    }
                                } else {
                                    SetSemiTrans(poly, 1);
                                    polyCopy = (void *)gPacket;
                                    gPacket += 0x34;
                                    if (gPacketEnd < gPacket) {
                                        gPacket = (void *)polyCopy;
                                        polyCopy = (void *)&gHiddenPacket;
                                    }
                                    *polyCopy = *poly;
                                    polyCopy->tpage = (polyCopy->tpage & 0xFF9F) | 0x40;
                                    polyCopy->clut = actor->whiteClut;
                                    if (poly != (void *)&gHiddenPacket) {
                                        AddPrim(&gOt[otz], poly);
                                    }
                                    if (polyCopy != (void *)&gHiddenPacket) {
                                        AddPrim(&gOt[otz], polyCopy);
                                    }
                                    if (poly->r0 < 0x40) {
                                        do { /* FAKE: the loop depth decides two registers */
                                            Shard *h = &pts[cnt++];
                                            h->v[0].vx = v0->vx;
                                            h->v[0].vy = v0->vy;
                                            h->v[0].vz = v0->vz;
                                            h->v[1].vx = v1->vx;
                                            h->v[1].vy = v1->vy;
                                            h->v[1].vz = v1->vz;
                                            h->v[2].vx = v2->vx;
                                            h->v[2].vy = v2->vy;
                                            h->v[2].vz = v2->vz;
                                            h->v[3].vx = v3->vx;
                                            h->v[3].vy = v3->vy;
                                            h->v[3].vz = v3->vz;
                                            h->tpage = poly->tpage;
                                            h->clut = poly->clut;
                                            h->clut2 = actor->whiteClut;
                                            h->quad = 1;
                                            h->u0 = faceT4->u0;
                                            h->u1 = faceT4->u1;
                                            h->u2 = faceT4->u2;
                                            h->u3 = faceT4->u3;
                                            h->v0 = faceT4->v0;
                                            h->v1 = faceT4->v1;
                                            h->v2 = faceT4->v2;
                                            h->v3 = faceT4->v3;
                                            h->used = 0;
                                        } while (0);
                                    }
                                }
                            }
                        }
                        faceT4++;
                    }
                    break;
                }
            }
            i++;
        } while (i < num);
    }
    if (gFrames != 0 && gDissolveGen != 0) {
        for (count = 0; count != rate * gFrames; count++) {
            s32 n;
            n = rand() % cnt;
            if (cnt != 0) {
                shard = &pts[n];
                if (shard->used == 0) {
                    made = particleMakeAll(gDissolveGen);
                    if (made != 0) {
                        s32 size;
                        ShardMover *moverCopy;
                        size = ((u16 *)made)[-6] * 4 + (s32)gTaskMemory - (s32)made;
                        moverCopy = taskAlloc(size + sizeof(Shard), particleTask);
                        if (moverCopy == 0) {
                            taskFree(made);
                            break;
                        }
                        memcpy(moverCopy, made, size);
                        taskFree(made);
                        made = moverCopy;
                        made->shard = (Shard *)((u8 *)made + size);
                        delta.vx = 0;
                        delta.vy = 0;
                        delta.vz = 0;
                        if (shard->quad != 0) {
                            delta.vx += shard->v[0].vx;
                            delta.vy += shard->v[0].vy;
                            delta.vz += shard->v[0].vz;
                            delta.vx += shard->v[1].vx;
                            delta.vy += shard->v[1].vy;
                            delta.vz += shard->v[1].vz;
                            delta.vx += shard->v[2].vx;
                            delta.vy += shard->v[2].vy;
                            delta.vz += shard->v[2].vz;
                            delta.vx += shard->v[3].vx;
                            delta.vy += shard->v[3].vy;
                            delta.vz += shard->v[3].vz;
                            delta.vx /= 4;
                            delta.vy /= 4;
                            delta.vz /= 4;
                        } else {
                            delta.vx += shard->v[0].vx;
                            delta.vy += shard->v[0].vy;
                            delta.vz += shard->v[0].vz;
                            delta.vx += shard->v[1].vx;
                            delta.vy += shard->v[1].vy;
                            delta.vz += shard->v[1].vz;
                            delta.vx += shard->v[2].vx;
                            delta.vy += shard->v[2].vy;
                            delta.vz += shard->v[2].vz;
                            delta.vx /= 3;
                            delta.vy /= 3;
                            delta.vz /= 3;
                        }
                        shard->v[0].vx -= delta.vx;
                        shard->v[0].vy -= delta.vy;
                        shard->v[0].vz -= delta.vz;
                        shard->v[1].vx -= delta.vx;
                        shard->v[1].vy -= delta.vy;
                        shard->v[1].vz -= delta.vz;
                        shard->v[2].vx -= delta.vx;
                        shard->v[2].vy -= delta.vy;
                        shard->v[2].vz -= delta.vz;
                        shard->v[3].vx -= delta.vx;
                        shard->v[3].vy -= delta.vy;
                        shard->v[3].vz -= delta.vz;
                        shard->used = 1;
                        *made->shard = *shard;
                        made->x = delta.vx << 16;
                        made->y = delta.vy << 16;
                        made->z = delta.vz << 16;
                        made->vx = (org.vx - delta.vx) << (16 - gGteShift);
                        made->vz = (org.vz - delta.vz) << (16 - gGteShift);
                        made->vx /= gVanishFrames;
                        made->vz /= gVanishFrames;
                        taskSetDraw(made, particleDrawTwice);
                        if (gDissolveGen2 != 0 && rand() % (odds + 1) == 0) {
                            made = particleMakeAll(gDissolveGen2);
                            if (made != 0) {
                                made->x = delta.vx << 16;
                                made->y = delta.vy << 16;
                                made->z = delta.vz << 16;
                            }
                        }
                    }
                }
            }
        }
    }
    memFree(pts);
}
