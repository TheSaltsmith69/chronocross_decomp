#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_NEGAPOSI = 0x100,
    EFC_TARGET_LUSTER = 0x101,   /* s syuuki_x, s syuuki_y, s syuuki_z, s sinpuku, s vtx_syuuki */
};

typedef struct {
    u16 time, duration;
    SVECTOR speedFrom;
    SVECTOR speedTo;
    u16 sizeFrom, sizeTo;    /* 0x14 */
} WobbleChange;
typedef struct {
    s32 next, name, flags;
} ResourceName;
typedef struct {
    s32 x, y, z;
    u8 padC[0x10];
    ResourceName *res;              /* 0x1C */
    u8 pad20[0x30];
    s16 scaleX;           /* 0x50 */
    u8 pad52[0x16];
    s16 colorR, colorG, colorB; /* 0x68 */
} LightParticle;
typedef struct {
    s16 code, pad2;
    u16 funcLow, funcHigh;
} CallCommand;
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
    u32 w[10];
} WordsGT3;

extern s32 gDepthShift;
extern CVECTOR *gVertColors;
extern SVECTOR *gWobbleVerts;
extern Actor *gTargetActor;
extern s32 gVertCount;
extern s32 gWobbleSize;
extern s32 gWobbleShift;
extern u8 gEffectCommands[];
extern SVECTOR gWobbleSpeed;
extern SVECTOR gWobbleAngles;

void screenNegative(s32 mode, EffectMsg *msg);
void screenNegativeTask(s16 *task);
void wobbleChangeTask(WobbleChange *t);
void particleLightVerts(LightParticle *light);
void programStart(void);
void programFrame(void);
void programEnd(void);
void actorDrawWobbling(Actor *actor);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;
    WobbleChange *t;

    switch (mode) {
    case EFC_TARGET_LUSTER:
        taskEndAllOf(wobbleChangeTask);
        t = taskAllocMust(0x18, wobbleChangeTask);
        t->time = 0;
        t->duration = msg->u[2];
        t->sizeFrom = *(u16 *)&gWobbleSize;
        t->sizeTo = msg->u[7];
        t->speedFrom.vx = gWobbleSpeed.vx;
        t->speedFrom.vy = gWobbleSpeed.vy;
        t->speedFrom.vz = gWobbleSpeed.vz;
        t->speedTo.vx = msg->u[4];
        t->speedTo.vy = msg->u[5];
        t->speedTo.vz = msg->u[6];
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

/* Change how strongly the model wobbles. */
void wobbleChangeTask(WobbleChange *t) {
    SVECTOR v;
    s32 wobbleSize;

    if (gFrames != 0) {
        if ((s16)t->duration != 0) {
            v.vx = t->speedFrom.vx + (t->speedTo.vx - t->speedFrom.vx) * (s16)t->time / (s16)t->duration;
            v.vy = t->speedFrom.vy + (t->speedTo.vy - t->speedFrom.vy) * (s16)t->time / (s16)t->duration;
            v.vz = t->speedFrom.vz + (t->speedTo.vz - t->speedFrom.vz) * (s16)t->time / (s16)t->duration;
            wobbleSize = (s16)t->sizeFrom + ((s16)t->sizeTo - (s16)t->sizeFrom) * (s16)t->time / (s16)t->duration;
        }
        t->time += gFrames;
        if ((s16)t->duration < (s16)t->time) {
            v = t->speedTo;
            wobbleSize = (s16)t->sizeTo;
            taskFree(t);
        }
        gWobbleSize = wobbleSize;
        gWobbleSpeed.vx = v.vx;
        gWobbleSpeed.vy = v.vy;
        gWobbleSpeed.vz = v.vz;
    }
}

/* Draw function of the light: brighten the vertices of the target near its edge. */
void particleLightVerts(LightParticle *light) {
    u8 unused[0x20];
    SVECTOR v;
    VECTOR delta, b;
    SVECTOR *wobbleVert;
    s32 i, distance, brightness;
    s32 slope;
    s32 r;

    v.vx = light->x >> 16;
    v.vy = light->y >> 16;
    v.vz = light->z >> 16;
    r = (s16)(light->scaleX / 6);
    slope = -0x80;
    for (i = 0; i != gVertCount; i++) {
        wobbleVert = &gWobbleVerts[i];
        delta.vx = wobbleVert->vx - v.vx;
        delta.vz = wobbleVert->vz - v.vz;
        delta.vy = wobbleVert->vy - v.vy;
        Square0(&delta, &b);
        distance = SquareRoot0(b.vx + b.vz + b.vy) - r;
        if (distance < 0) {
            distance = -distance;
            distance = distance * slope;
            distance /= r;
            brightness = distance + 0x80;
            if (brightness < gVertColors[i].r) {
                gVertColors[i].r = (light->colorR >> 4) * brightness / 128;
                gVertColors[i].g = (light->colorG >> 4) * brightness / 128;
                distance = (light->colorB >> 4) * brightness;
                gVertColors[i].b = distance / 128;
            }
        }
    }
    if ((light->res->flags & 0x3F) == 3) {
        particleDrawPictures((Particle *)light);
    }
}

/* Start: get memory for the vertices of the target and their colors, hide it, because this effect draws it itself, and
 * let the particles called "---" light it up. */
void programStart(void) {
    CVECTOR *vertColor;
    Resource *res;
    CallCommand *command;
    s32 i, n;
    u32 verts;

    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    gTargetActor = lookupTarget(0)->actor;
    actorCountVerts(gTargetActor, &gVertCount);
    gVertColors = memAlloc((gVertCount + 0x14) * 4, 1, 1);
    gWobbleVerts = memAlloc((gVertCount + 0x14) * 8, 1, 1);
    i = 0;
    vertColor = gVertColors;
    gTargetActor->flags |= 1;
    for (; i != gVertCount;) {
        i++;
        vertColor->r = 0x80;
        vertColor->g = 0x80;
        vertColor->b = 0x80;
        vertColor++;
    }
    verts = (u32)particleLightVerts;
    res = 0;
    n = gEffectFile->flags & 0x3F;
    while ((res = fileFindNextResource(res, 0xA, 0, n)) != 0) {
        if ((res->name & 0xFFFFFF) == 0x2D2D2D) {
            command = particleFindCommand(((ParticleGen *)resourceData(res))->script, 0x48);
            if (command != 0) {
                command->funcLow = verts;
                command->funcHigh = verts >> 16;
            }
        }
    }
}

/* Every frame: draw the target with its wobbling, lit vertices in place of the usual drawing, then reset their colors.
 * */
void programFrame(void) {
    s32 x, y, z, i;
    u32 *vertColor;
    u32 colorWord;

    gTargetActor->flags &= 0xFFFE;
    actorSetMotionSpeed(gTargetActor, (u16)gFrames * (u16)gTargetActor->scriptSpeed);
    actorUpdateMotion(gTargetActor);
    actorBoneMatrices(gTargetActor);
    actorWorldMatrices(gTargetActor);
    actorDrawWobbling(gTargetActor);
    gTargetActor->flags |= 1;
    x = (u16)gWobbleSpeed.vx * (u16)gFrames;
    y = (u16)gWobbleSpeed.vy * (u16)gFrames;
    z = (u16)gWobbleSpeed.vz * (u16)gFrames;
    gWobbleAngles.vx += x;
    gWobbleAngles.vy += y;
    gWobbleAngles.vz += z;
    vertColor = (u32 *)gVertColors;
    colorWord = gTargetActor->color.r + (gTargetActor->color.g << 8) + (gTargetActor->color.b << 16);
    for (i = 0; i != gVertCount; ) {
        i++;
        *vertColor++ = colorWord;
    }
}

/* End: give back the memory and show the target again. */
void programEnd(void) {
    if (gVertColors != 0) {
        memFree(gVertColors);
    }
    if (gWobbleVerts != 0) {
        memFree(gWobbleVerts);
    }
    toolsRemoveCommands(gEffectCommands);
    gTargetActor->flags = (u16) (gTargetActor->flags & 0xFFFE);
}

#define gte_lddp_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("mtc2 $12, $8" : : : "$12", "$13", "$14", "$15"); }

#define gte_ldlvl_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $9, 0($12); lwc2 $10, 4($12); lwc2 $11, 8($12)" : : : "$12", "$13", "$14", "$15"); }

#define gte_gpf12() __asm__ volatile ("nop; nop; gpf 1")

#define gte_stlvl_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $9, 0($12); swc2 $10, 4($12); swc2 $11, 8($12)" : : : "$12", "$13", "$14", "$15", "memory"); }

#define gte_ldv3_t(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12); lwc2 $2, 0($13); lwc2 $3, 4($13); lwc2 $4, 0($14); lwc2 $5, 4($14)" : : : "$12", "$13", "$14", "$15"); }

#define gte_stflg_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("cfc2 $13, $31; nop; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }

#define gte_nclip() __asm__ volatile ("nop; nop; nclip")

#define gte_stopz_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $24, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }

#define gte_stsxy3_t(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $12, 0($12); swc2 $13, 0($13); swc2 $14, 0($14)" : : : "$12", "$13", "$14", "$15", "memory"); }

#define gte_stszotz_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("mfc2 $13, $19; nop; sra $13, $13, 2; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }

#define gte_ldv0_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12)" : : : "$12", "$13", "$14", "$15"); }

#define gte_stsxy_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $14, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }

#define gte_avsz4() __asm__ volatile ("nop; nop; avsz4")

/* Draw a model from the vertex list gWobbleVerts, which can wobble, with the vertex colours from gVertColors. */
void actorDrawWobbling(Actor *actor) {
    SVECTOR buf[32];
    MATRIX matrix; /* not used in this version */
    VECTOR place, center, wobble, delta;
    u32 *hdr;
    s32 flg, opz;
    u32 otz;
    s32 opz2;
    s32 i;
    s32 tpage, clut, num;
    SVECTOR *old;
    u32 *words;
    u32 j;
    s32 n, r, k;
    SVECTOR *v0, *v1, *v2, *v3, *t;
    POLY_GT4 *poly, *polyCopy;
    POLY_F4 *flat;
    FaceT3 *face3;
    FaceF4 *face4;
    FaceT4 *faceT4;

    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    old = gVertBuffer;
    gVertBuffer = gWobbleVerts;
    gVertsDrawn = gWobbleVerts;
    gVertsOut = gWobbleVerts;
    actorTransformVerts(actor, &gVertBuffer);
    gte_lddp_t(gWobbleSize);
    if ((gWobbleSpeed.vx | gWobbleSpeed.vy | gWobbleSpeed.vz) != 0) {
        t = gVertBuffer;
        for (k = 0; k != gVertCount; k++) {
            wobble.vx = rsin(gWobbleAngles.vx + (t->vx << gWobbleShift));
            wobble.vy = rsin(gWobbleAngles.vy + (t->vz << gWobbleShift));
            wobble.vz = rsin(gWobbleAngles.vz + (t->vx << gWobbleShift));
            gte_ldlvl_t(&wobble);
            gte_gpf12();
            gte_stlvl_t(&wobble);
            t->vx += wobble.vx;
            t->vy += wobble.vy;
            t->vz += wobble.vz;
            t++;
        }
    }
    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    num = *actor->model->meshes;
    tpage = actor->tpage;
    clut = actor->clut;
    i = 0;
    if (num > 0) {
        do {
            actorMeshPrims(actor, i, &hdr);
            words = hdr + 1;
            for (j = 0; j < *hdr; j++) {
                n = *words >> 16;
                r = 0;
                switch (*words & 0xFF) {
                case 0x24: /* textured triangles */
                    words++;
                    face3 = (FaceT3 *)*words++;
                    while (--n != -1) {
                        poly = (void *)gPacket;
                        gPacket += 0x28;
                        SetPolyGT3(poly);
                        if (face3->i0 >= 0) {
                            v0 = &gWobbleVerts[(face3->i0 >> 1) / 8];
                            gWobbleVerts[(face3->i0 >> 1) / 8].pad = (face3->i0 >> 1) / 8;
                        } else {
                            v0 = &buf[(r + (face3->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (face3->i1 >= 0) {
                            v1 = &gWobbleVerts[(face3->i1 >> 1) / 8];
                            gWobbleVerts[(face3->i1 >> 1) / 8].pad = (face3->i1 >> 1) / 8;
                        } else {
                            v1 = &buf[(r + (face3->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (face3->i2 >= 0) {
                            v2 = &gWobbleVerts[face3->i2 / 8];
                            gWobbleVerts[face3->i2 / 8].pad = face3->i2 / 8;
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
                        (buf + ((r - 4) & 0x1F))->pad = v0->pad;
                        (buf + ((r - 3) & 0x1F))->vx = v1->vx;
                        (buf + ((r - 3) & 0x1F))->vy = v1->vy;
                        (buf + ((r - 3) & 0x1F))->vz = v1->vz;
                        (buf + ((r - 3) & 0x1F))->pad = v1->pad;
                        (buf + ((r - 2) & 0x1F))->vx = v2->vx;
                        (buf + ((r - 2) & 0x1F))->vy = v2->vy;
                        (buf + ((r - 2) & 0x1F))->vz = v2->vz;
                        (buf + ((r - 2) & 0x1F))->pad = v2->pad;
                        if (opz > 0 && flg >= 0) {
                            gte_stsxy3_t(&poly->x0, &poly->x1, &poly->x2);
                            gte_stszotz_t(&otz);
                            otz >>= gDepthShift;
                            poly->r0 = gVertColors[v0->pad].r;
                            poly->g0 = gVertColors[v0->pad].g;
                            poly->b0 = gVertColors[v0->pad].b;
                            poly->r1 = gVertColors[v1->pad].r;
                            poly->g1 = gVertColors[v1->pad].g;
                            poly->b1 = gVertColors[v1->pad].b;
                            poly->r2 = gVertColors[v2->pad].r;
                            poly->g2 = gVertColors[v2->pad].g;
                            poly->b2 = gVertColors[v2->pad].b;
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
                                if (poly->r0 == 0x80) {
                                    AddPrim(&gOt[otz], poly);
                                } else {
                                    SetSemiTrans(poly, 1);
                                    polyCopy = (void *)gPacket;
                                    gPacket += 0x34;
                                    *(WordsGT3 *)polyCopy = *(WordsGT3 *)poly;
                                    polyCopy->tpage = (polyCopy->tpage & 0xFF9F) | 0x40;
                                    polyCopy->clut = actor->whiteClut;
                                    AddPrim(&gOt[otz], poly);
                                    AddPrim(&gOt[otz], polyCopy);
                                }
                            }
                        }
                        face3++;
                    }
                    break;
                case 0x20: /* flat triangles */
                    words++;
                    face4 = (FaceF4 *)*words++;
                    while (--n != -1) {
                        flat = (void *)gPacket;
                        gPacket += 0x14;
                        SetPolyF3(flat);
                        SetSemiTrans(flat, 0);
                        SetShadeTex(flat, 1);
                        if (face4->i0 >= 0) {
                            v0 = &gWobbleVerts[face4->i0 / 8];
                            gWobbleVerts[face4->i0 / 8].pad = face4->i0 / 8;
                        } else {
                            v0 = &buf[(r + face4->i0 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (face4->i1 >= 0) {
                            v1 = &gWobbleVerts[face4->i1 / 8];
                            gWobbleVerts[face4->i1 / 8].pad = face4->i1 / 8;
                        } else {
                            v1 = &buf[(r + face4->i1 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (face4->i2 >= 0) {
                            v2 = &gWobbleVerts[face4->i2 / 8];
                            gWobbleVerts[face4->i2 / 8].pad = face4->i2 / 8;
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
                        (buf + ((r - 4) & 0x1F))->pad = v0->pad;
                        (buf + ((r - 3) & 0x1F))->vx = v1->vx;
                        (buf + ((r - 3) & 0x1F))->vy = v1->vy;
                        (buf + ((r - 3) & 0x1F))->vz = v1->vz;
                        (buf + ((r - 3) & 0x1F))->pad = v1->pad;
                        (buf + ((r - 2) & 0x1F))->vx = v2->vx;
                        (buf + ((r - 2) & 0x1F))->vy = v2->vy;
                        (buf + ((r - 2) & 0x1F))->vz = v2->vz;
                        (buf + ((r - 2) & 0x1F))->pad = v2->pad;
                        if (opz > 0 && flg >= 0) {
                            gte_stsxy3_t(&flat->x0, &flat->x1, &flat->x2);
                            gte_stszotz_t(&otz);
                            otz >>= gDepthShift;
                            AddPrim(&gOt[otz], flat);
                        }
                        face4++;
                    }
                    break;
                case 0x28: /* flat quads */
                    n -= 2;
                    words++;
                    face4 = (FaceF4 *)*words++;
                    while (--n != -1) {
                        if (face4->i0 >= 0) {
                            v0 = &gWobbleVerts[face4->i0 / 8];
                            gWobbleVerts[face4->i0 / 8].pad = face4->i0 / 8;
                        } else {
                            v0 = &buf[(r + face4->i0 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (face4->i1 >= 0) {
                            v1 = &gWobbleVerts[face4->i1 / 8];
                            gWobbleVerts[face4->i1 / 8].pad = face4->i1 / 8;
                        } else {
                            v1 = &buf[(r + face4->i1 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (face4->i2 >= 0) {
                            v2 = &gWobbleVerts[face4->i2 / 8];
                            gWobbleVerts[face4->i2 / 8].pad = face4->i2 / 8;
                        } else {
                            v2 = &buf[(r + face4->i2 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (face4->i3 >= 0) {
                            v3 = &gWobbleVerts[face4->i3 / 8];
                            gWobbleVerts[face4->i3 / 8].pad = face4->i3 / 8;
                        } else {
                            v3 = &buf[(r + face4->i3 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        flat = (void *)gPacket;
                        gPacket += 0x18;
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
                        (buf + ((r - 4) & 0x1F))->pad = v0->pad;
                        (buf + ((r - 3) & 0x1F))->vx = v1->vx;
                        (buf + ((r - 3) & 0x1F))->vy = v1->vy;
                        (buf + ((r - 3) & 0x1F))->vz = v1->vz;
                        (buf + ((r - 3) & 0x1F))->pad = v1->pad;
                        (buf + ((r - 2) & 0x1F))->vx = v2->vx;
                        (buf + ((r - 2) & 0x1F))->vy = v2->vy;
                        (buf + ((r - 2) & 0x1F))->vz = v2->vz;
                        (buf + ((r - 2) & 0x1F))->pad = v2->pad;
                        (buf + ((r - 1) & 0x1F))->vx = v3->vx;
                        (buf + ((r - 1) & 0x1F))->vy = v3->vy;
                        (buf + ((r - 1) & 0x1F))->vz = v3->vz;
                        (buf + ((r - 1) & 0x1F))->pad = v3->pad;
                        if ((opz > 0 || opz2 <= 0) && flg >= 0) {
                            gte_avsz4();
                            gte_stszotz_t(&otz);
                            otz >>= gDepthShift;
                            AddPrim(&gOt[otz], flat);
                        }
                        face4++;
                    }
                    break;
                case 0x2C: /* textured quads */
                    n -= 2;
                    words++;
                    faceT4 = (FaceT4 *)*words++;
                    while (--n != -1) {
                        if (faceT4->i0 >= 0) {
                            v0 = &gWobbleVerts[(faceT4->i0 >> 1) / 8];
                            gWobbleVerts[(faceT4->i0 >> 1) / 8].pad = (faceT4->i0 >> 1) / 8;
                        } else {
                            v0 = &buf[(r + (faceT4->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (faceT4->i1 >= 0) {
                            v1 = &gWobbleVerts[(faceT4->i1 >> 1) / 8];
                            gWobbleVerts[(faceT4->i1 >> 1) / 8].pad = (faceT4->i1 >> 1) / 8;
                        } else {
                            v1 = &buf[(r + (faceT4->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (faceT4->i2 >= 0) {
                            v2 = &gWobbleVerts[faceT4->i2 / 8];
                            gWobbleVerts[faceT4->i2 / 8].pad = faceT4->i2 / 8;
                        } else {
                            v2 = &buf[(r + faceT4->i2 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (faceT4->i3 >= 0) {
                            v3 = &gWobbleVerts[faceT4->i3 / 8];
                            gWobbleVerts[faceT4->i3 / 8].pad = faceT4->i3 / 8;
                        } else {
                            v3 = &buf[(r + faceT4->i3 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        poly = (void *)gPacket;
                        gPacket += 0x34;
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
                        (buf + ((r - 4) & 0x1F))->pad = v0->pad;
                        (buf + ((r - 3) & 0x1F))->vx = v1->vx;
                        (buf + ((r - 3) & 0x1F))->vy = v1->vy;
                        (buf + ((r - 3) & 0x1F))->vz = v1->vz;
                        (buf + ((r - 3) & 0x1F))->pad = v1->pad;
                        (buf + ((r - 2) & 0x1F))->vx = v2->vx;
                        (buf + ((r - 2) & 0x1F))->vy = v2->vy;
                        (buf + ((r - 2) & 0x1F))->vz = v2->vz;
                        (buf + ((r - 2) & 0x1F))->pad = v2->pad;
                        (buf + ((r - 1) & 0x1F))->vx = v3->vx;
                        (buf + ((r - 1) & 0x1F))->vy = v3->vy;
                        (buf + ((r - 1) & 0x1F))->vz = v3->vz;
                        (buf + ((r - 1) & 0x1F))->pad = v3->pad;
                        if ((opz > 0 || opz2 <= 0) && flg >= 0) {
                            gte_avsz4();
                            gte_stszotz_t(&otz);
                            otz >>= gDepthShift;
                            poly->r0 = gVertColors[v0->pad].r;
                            poly->g0 = gVertColors[v0->pad].g;
                            poly->b0 = gVertColors[v0->pad].b;
                            poly->r1 = gVertColors[v1->pad].r;
                            poly->g1 = gVertColors[v1->pad].g;
                            poly->b1 = gVertColors[v1->pad].b;
                            poly->r2 = gVertColors[v2->pad].r;
                            poly->g2 = gVertColors[v2->pad].g;
                            poly->b2 = gVertColors[v2->pad].b;
                            poly->r3 = gVertColors[v3->pad].r;
                            poly->g3 = gVertColors[v3->pad].g;
                            poly->b3 = gVertColors[v3->pad].b;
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
                                if (poly->r0 == 0x80) {
                                    AddPrim(&gOt[otz], poly);
                                } else {
                                    SetSemiTrans(poly, 1);
                                    polyCopy = (void *)gPacket;
                                    gPacket += 0x34;
                                    *polyCopy = *poly;
                                    polyCopy->tpage = (polyCopy->tpage & 0xFF9F) | 0x40;
                                    polyCopy->clut = actor->whiteClut;
                                    AddPrim(&gOt[otz], poly);
                                    AddPrim(&gOt[otz], polyCopy);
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
    gVertBuffer = old;
}
