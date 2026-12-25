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
void particleLightVerts(LightParticle *o);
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

/* Change how strongly the model wobbles. */
void wobbleChangeTask(WobbleChange *t) {
    SVECTOR v;
    s32 s;

    if (gFrames != 0) {
        if ((s16)t->duration != 0) {
            v.vx = t->speedFrom.vx + (t->speedTo.vx - t->speedFrom.vx) * (s16)t->time / (s16)t->duration;
            v.vy = t->speedFrom.vy + (t->speedTo.vy - t->speedFrom.vy) * (s16)t->time / (s16)t->duration;
            v.vz = t->speedFrom.vz + (t->speedTo.vz - t->speedFrom.vz) * (s16)t->time / (s16)t->duration;
            s = (s16)t->sizeFrom + ((s16)t->sizeTo - (s16)t->sizeFrom) * (s16)t->time / (s16)t->duration;
        }
        t->time += gFrames;
        if ((s16)t->duration < (s16)t->time) {
            v = t->speedTo;
            s = (s16)t->sizeTo;
            taskFree(t);
        }
        gWobbleSize = s;
        gWobbleSpeed.vx = v.vx;
        gWobbleSpeed.vy = v.vy;
        gWobbleSpeed.vz = v.vz;
    }
}

/* Draw function of the light: brighten the vertices of the target near its edge. */
void particleLightVerts(LightParticle *o) {
    u8 unused[0x20];
    SVECTOR v;
    VECTOR a, b;
    SVECTOR *s;
    s32 i, d, c;
    s32 q;
    s32 r;

    v.vx = o->x >> 16;
    v.vy = o->y >> 16;
    v.vz = o->z >> 16;
    r = (s16)(o->scaleX / 6);
    q = -0x80;
    for (i = 0; i != gVertCount; i++) {
        s = &gWobbleVerts[i];
        a.vx = s->vx - v.vx;
        a.vz = s->vz - v.vz;
        a.vy = s->vy - v.vy;
        Square0(&a, &b);
        d = SquareRoot0(b.vx + b.vz + b.vy) - r;
        if (d < 0) {
            d = -d;
            d = d * q;
            d /= r;
            c = d + 0x80;
            if (c < gVertColors[i].r) {
                gVertColors[i].r = (o->colorR >> 4) * c / 128;
                gVertColors[i].g = (o->colorG >> 4) * c / 128;
                d = (o->colorB >> 4) * c;
                gVertColors[i].b = d / 128;
            }
        }
    }
    if ((o->res->flags & 0x3F) == 3) {
        particleDrawPictures((Particle *)o);
    }
}

/* Start: get memory for the vertices of the target and their colors, hide it, because this effect draws it itself, and
 * let the particles called "---" light it up. */
void programStart(void) {
    CVECTOR *p;
    Resource *res;
    CallCommand *o;
    s32 i, n;
    u32 f;

    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    gTargetActor = lookupTarget(0)->actor;
    actorCountVerts(gTargetActor, &gVertCount);
    gVertColors = memAlloc((gVertCount + 0x14) * 4, 1, 1);
    gWobbleVerts = memAlloc((gVertCount + 0x14) * 8, 1, 1);
    i = 0;
    p = gVertColors;
    gTargetActor->flags |= 1;
    for (; i != gVertCount;) {
        i++;
        p->r = 0x80;
        p->g = 0x80;
        p->b = 0x80;
        p++;
    }
    f = (u32)particleLightVerts;
    res = 0;
    n = gEffectFile->flags & 0x3F;
    while ((res = fileFindNextResource(res, 0xA, 0, n)) != 0) {
        if ((res->name & 0xFFFFFF) == 0x2D2D2D) {
            o = particleFindCommand(((ParticleGen *)resourceData(res))->script, 0x48);
            if (o != 0) {
                o->funcLow = f;
                o->funcHigh = f >> 16;
            }
        }
    }
}

/* Every frame: draw the target with its wobbling, lit vertices in place of the usual drawing, then reset their colors.
 * */
void programFrame(void) {
    s32 x, y, z, i;
    u32 *p;
    u32 c;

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
    p = (u32 *)gVertColors;
    c = gTargetActor->color.r + (gTargetActor->color.g << 8) + (gTargetActor->color.b << 16);
    for (i = 0; i != gVertCount; ) {
        i++;
        *p++ = c;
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
    MATRIX m; /* not used in this version */
    VECTOR d, c, w, d2;
    u32 *hdr;
    s32 flg, opz;
    u32 otz;
    s32 opz2;
    s32 i;
    s32 tp, cl, num;
    SVECTOR *old;
    u32 *p;
    u32 j;
    s32 n, r, k;
    SVECTOR *v0, *v1, *v2, *v3, *t;
    POLY_GT4 *pk, *pk2;
    POLY_F4 *pf;
    FaceT3 *q3;
    FaceF4 *q4;
    FaceT4 *q5;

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
            w.vx = rsin(gWobbleAngles.vx + (t->vx << gWobbleShift));
            w.vy = rsin(gWobbleAngles.vy + (t->vz << gWobbleShift));
            w.vz = rsin(gWobbleAngles.vz + (t->vx << gWobbleShift));
            gte_ldlvl_t(&w);
            gte_gpf12();
            gte_stlvl_t(&w);
            t->vx += w.vx;
            t->vy += w.vy;
            t->vz += w.vz;
            t++;
        }
    }
    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    num = *actor->model->meshes;
    tp = actor->tpage;
    cl = actor->clut;
    i = 0;
    if (num > 0) {
        do {
            actorMeshPrims(actor, i, &hdr);
            p = hdr + 1;
            for (j = 0; j < *hdr; j++) {
                n = *p >> 16;
                r = 0;
                switch (*p & 0xFF) {
                case 0x24: /* textured triangles */
                    p++;
                    q3 = (FaceT3 *)*p++;
                    while (--n != -1) {
                        pk = (void *)gPacket;
                        gPacket += 0x28;
                        SetPolyGT3(pk);
                        if (q3->i0 >= 0) {
                            v0 = &gWobbleVerts[(q3->i0 >> 1) / 8];
                            gWobbleVerts[(q3->i0 >> 1) / 8].pad = (q3->i0 >> 1) / 8;
                        } else {
                            v0 = &buf[(r + (q3->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q3->i1 >= 0) {
                            v1 = &gWobbleVerts[(q3->i1 >> 1) / 8];
                            gWobbleVerts[(q3->i1 >> 1) / 8].pad = (q3->i1 >> 1) / 8;
                        } else {
                            v1 = &buf[(r + (q3->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q3->i2 >= 0) {
                            v2 = &gWobbleVerts[q3->i2 / 8];
                            gWobbleVerts[q3->i2 / 8].pad = q3->i2 / 8;
                        } else {
                            v2 = &buf[(r + q3->i2 / 8) & 0x1F];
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
                            gte_stsxy3_t(&pk->x0, &pk->x1, &pk->x2);
                            gte_stszotz_t(&otz);
                            otz >>= gDepthShift;
                            pk->r0 = gVertColors[v0->pad].r;
                            pk->g0 = gVertColors[v0->pad].g;
                            pk->b0 = gVertColors[v0->pad].b;
                            pk->r1 = gVertColors[v1->pad].r;
                            pk->g1 = gVertColors[v1->pad].g;
                            pk->b1 = gVertColors[v1->pad].b;
                            pk->r2 = gVertColors[v2->pad].r;
                            pk->g2 = gVertColors[v2->pad].g;
                            pk->b2 = gVertColors[v2->pad].b;
                            pk->u0 = q3->u0;
                            pk->u1 = q3->u1;
                            pk->u2 = q3->u2;
                            pk->v0 = q3->v0;
                            pk->v1 = q3->v1;
                            pk->v2 = q3->v2;
                            pk->tpage = tp;
                            pk->clut = cl;
                            if (q3->i0 & 1) {
                                pk->clut = cl + 0x40;
                            }
                            if (q3->i1 & 1) {
                                pk->tpage++;
                            }
                            pk->tpage = (pk->tpage & 0xFF9F) | 0x20;
                            if (pk->r0 != 0 || pk->r1 != 0 || pk->r2 != 0) {
                                if (pk->r0 == 0x80) {
                                    AddPrim(&gOt[otz], pk);
                                } else {
                                    SetSemiTrans(pk, 1);
                                    pk2 = (void *)gPacket;
                                    gPacket += 0x34;
                                    *(WordsGT3 *)pk2 = *(WordsGT3 *)pk;
                                    pk2->tpage = (pk2->tpage & 0xFF9F) | 0x40;
                                    pk2->clut = actor->whiteClut;
                                    AddPrim(&gOt[otz], pk);
                                    AddPrim(&gOt[otz], pk2);
                                }
                            }
                        }
                        q3++;
                    }
                    break;
                case 0x20: /* flat triangles */
                    p++;
                    q4 = (FaceF4 *)*p++;
                    while (--n != -1) {
                        pf = (void *)gPacket;
                        gPacket += 0x14;
                        SetPolyF3(pf);
                        SetSemiTrans(pf, 0);
                        SetShadeTex(pf, 1);
                        if (q4->i0 >= 0) {
                            v0 = &gWobbleVerts[q4->i0 / 8];
                            gWobbleVerts[q4->i0 / 8].pad = q4->i0 / 8;
                        } else {
                            v0 = &buf[(r + q4->i0 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i1 >= 0) {
                            v1 = &gWobbleVerts[q4->i1 / 8];
                            gWobbleVerts[q4->i1 / 8].pad = q4->i1 / 8;
                        } else {
                            v1 = &buf[(r + q4->i1 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i2 >= 0) {
                            v2 = &gWobbleVerts[q4->i2 / 8];
                            gWobbleVerts[q4->i2 / 8].pad = q4->i2 / 8;
                        } else {
                            v2 = &buf[(r + q4->i2 / 8) & 0x1F];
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
                            gte_stsxy3_t(&pf->x0, &pf->x1, &pf->x2);
                            gte_stszotz_t(&otz);
                            otz >>= gDepthShift;
                            AddPrim(&gOt[otz], pf);
                        }
                        q4++;
                    }
                    break;
                case 0x28: /* flat quads */
                    n -= 2;
                    p++;
                    q4 = (FaceF4 *)*p++;
                    while (--n != -1) {
                        if (q4->i0 >= 0) {
                            v0 = &gWobbleVerts[q4->i0 / 8];
                            gWobbleVerts[q4->i0 / 8].pad = q4->i0 / 8;
                        } else {
                            v0 = &buf[(r + q4->i0 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i1 >= 0) {
                            v1 = &gWobbleVerts[q4->i1 / 8];
                            gWobbleVerts[q4->i1 / 8].pad = q4->i1 / 8;
                        } else {
                            v1 = &buf[(r + q4->i1 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i2 >= 0) {
                            v2 = &gWobbleVerts[q4->i2 / 8];
                            gWobbleVerts[q4->i2 / 8].pad = q4->i2 / 8;
                        } else {
                            v2 = &buf[(r + q4->i2 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i3 >= 0) {
                            v3 = &gWobbleVerts[q4->i3 / 8];
                            gWobbleVerts[q4->i3 / 8].pad = q4->i3 / 8;
                        } else {
                            v3 = &buf[(r + q4->i3 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        pf = (void *)gPacket;
                        gPacket += 0x18;
                        SetPolyF4(pf);
                        SetSemiTrans(pf, 0);
                        SetShadeTex(pf, 1);
                        gte_ldv3_t(v0, v1, v2);
                        gte_rtpt();
                        gte_stflg_t(&flg);
                        gte_nclip();
                        gte_stopz_t(&opz);
                        gte_stsxy3_t(&pf->x0, &pf->x1, &pf->x2);
                        gte_ldv0_t(v3);
                        gte_rtps();
                        gte_nclip();
                        gte_stopz_t(&opz2);
                        gte_stsxy_t(&pf->x3);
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
                            AddPrim(&gOt[otz], pf);
                        }
                        q4++;
                    }
                    break;
                case 0x2C: /* textured quads */
                    n -= 2;
                    p++;
                    q5 = (FaceT4 *)*p++;
                    while (--n != -1) {
                        if (q5->i0 >= 0) {
                            v0 = &gWobbleVerts[(q5->i0 >> 1) / 8];
                            gWobbleVerts[(q5->i0 >> 1) / 8].pad = (q5->i0 >> 1) / 8;
                        } else {
                            v0 = &buf[(r + (q5->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i1 >= 0) {
                            v1 = &gWobbleVerts[(q5->i1 >> 1) / 8];
                            gWobbleVerts[(q5->i1 >> 1) / 8].pad = (q5->i1 >> 1) / 8;
                        } else {
                            v1 = &buf[(r + (q5->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i2 >= 0) {
                            v2 = &gWobbleVerts[q5->i2 / 8];
                            gWobbleVerts[q5->i2 / 8].pad = q5->i2 / 8;
                        } else {
                            v2 = &buf[(r + q5->i2 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i3 >= 0) {
                            v3 = &gWobbleVerts[q5->i3 / 8];
                            gWobbleVerts[q5->i3 / 8].pad = q5->i3 / 8;
                        } else {
                            v3 = &buf[(r + q5->i3 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        pk = (void *)gPacket;
                        gPacket += 0x34;
                        SetPolyGT4(pk);
                        gte_ldv3_t(v0, v1, v2);
                        gte_rtpt();
                        gte_stflg_t(&flg);
                        gte_nclip();
                        gte_stopz_t(&opz);
                        gte_stsxy3_t(&pk->x0, &pk->x1, &pk->x2);
                        gte_ldv0_t(v3);
                        gte_rtps();
                        gte_nclip();
                        gte_stopz_t(&opz2);
                        gte_stsxy_t(&pk->x3);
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
                            pk->r0 = gVertColors[v0->pad].r;
                            pk->g0 = gVertColors[v0->pad].g;
                            pk->b0 = gVertColors[v0->pad].b;
                            pk->r1 = gVertColors[v1->pad].r;
                            pk->g1 = gVertColors[v1->pad].g;
                            pk->b1 = gVertColors[v1->pad].b;
                            pk->r2 = gVertColors[v2->pad].r;
                            pk->g2 = gVertColors[v2->pad].g;
                            pk->b2 = gVertColors[v2->pad].b;
                            pk->r3 = gVertColors[v3->pad].r;
                            pk->g3 = gVertColors[v3->pad].g;
                            pk->b3 = gVertColors[v3->pad].b;
                            pk->u0 = q5->u0;
                            pk->u1 = q5->u1;
                            pk->u2 = q5->u2;
                            pk->u3 = q5->u3;
                            pk->v0 = q5->v0;
                            pk->v1 = q5->v1;
                            pk->v2 = q5->v2;
                            pk->v3 = q5->v3;
                            pk->tpage = tp;
                            pk->clut = cl;
                            if (q5->i0 & 1) {
                                pk->clut = cl + 0x40;
                            }
                            if (q5->i1 & 1) {
                                pk->tpage++;
                            }
                            pk->tpage = (pk->tpage & 0xFF9F) | 0x20;
                            if (pk->r0 != 0 || pk->r1 != 0 || pk->r2 != 0 || pk->r3 != 0) {
                                if (pk->r0 == 0x80) {
                                    AddPrim(&gOt[otz], pk);
                                } else {
                                    SetSemiTrans(pk, 1);
                                    pk2 = (void *)gPacket;
                                    gPacket += 0x34;
                                    *pk2 = *pk;
                                    pk2->tpage = (pk2->tpage & 0xFF9F) | 0x40;
                                    pk2->clut = actor->whiteClut;
                                    AddPrim(&gOt[otz], pk);
                                    AddPrim(&gOt[otz], pk2);
                                }
                            }
                        }
                        q5++;
                    }
                    break;
                }
            }
            i++;
        } while (i < num);
    }
    gVertBuffer = old;
}
