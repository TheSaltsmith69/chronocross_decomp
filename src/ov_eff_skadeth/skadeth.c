#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_TARGET_DISAPPER = 0x100,   /* s lenge, s col_lenge */
    EFC_NEGAPOSI = 0x101,
    EFC_TRANS_GENERATER = 0x102,   /* g generater */
};

typedef struct {
    u16 time, duration, travel, range;
    BattleChar *target;   /* 0x08 */
} Dissolve;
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

extern s32 gDepthShift;
extern s32 gMostVerts;
extern s32 gDissolveGen; /* particles for where the character dissolves */
extern u8 gEffectCommands[];
VECTOR *particleMakeAll(s32);

void screenNegative(s32 mode, EffectMsg *msg);
void screenNegativeTask(s16 *task);
void dissolveTask(Dissolve *task);
void programStart(void);
void programFrame(void);
void programEnd(void);
void dissolveDraw(Actor *actor, s32 near, s32 range);
void commandTransGenerater(Actor *actor, s32 name);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;
    BattleChar *who;
    Dissolve *dissolve;

    switch (mode) {
    case EFC_TRANS_GENERATER:
        commandTransGenerater(lookupCaster(0)->actor, msg->w[2]);
        break;
    case EFC_NEGAPOSI:
        screenNegative(mode, msg);
        break;
    case EFC_TARGET_DISAPPER:
        who = lookupTarget(0);
        dissolve = taskAllocMust(0xC, dissolveTask);
        dissolve->time = 0;
        dissolve->duration = msg->u[2];
        dissolve->target = who;
        dissolve->travel = msg->u[4];
        dissolve->range = msg->u[5];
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

/* Dissolve a model over time. */
void dissolveTask(Dissolve *task) {
    Actor *actor = task->target->actor;
    s32 traveled;
    task->time += gFrames;
    if ((s16)task->duration < (s16)task->time) {
        actor->flags &= 0xFFFE;
        taskFree(task);
    } else {
        traveled = (s16)task->travel * (s16)task->time / (s16)task->duration;
        actorUpdateMotion(actor);
        actorBoneMatrices(actor);
        actorWorldMatrices(actor);
        dissolveDraw(actor, traveled + (s16)task->range, (s16)task->range);
    }
}

/* Start: add the commands, start the script and look up the particles "kie0" for the dissolving. */
void programStart(void) {
    Resource *res;

    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    res = resourceFind(0xA, 0x3065696B);
    if (res != 0) {
        gDissolveGen = (s32)resourceData(res);
    }
}

/* Nothing to do every frame. */
void programFrame(void) {
}

/* End: take the commands away. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
}

#define gte_ldv3_t(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12); lwc2 $2, 0($13); lwc2 $3, 4($13); lwc2 $4, 0($14); lwc2 $5, 4($14)" : : : "$12", "$13", "$14", "$15"); }

#define gte_stflg_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("cfc2 $13, $31; nop; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }

#define gte_nclip() __asm__ volatile ("nop; nop; nclip")

#define gte_stopz_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $24, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }

#define gte_stsxy3_t(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $12, 0($12); swc2 $13, 0($13); swc2 $14, 0($14)" : : : "$12", "$13", "$14", "$15", "memory"); }

#define gte_stszotz_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("mfc2 $13, $19; nop; sra $13, $13, 2; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }

#define gte_ldv0_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12)" : : : "$12", "$13", "$14", "$15"); }

#define gte_stsxy_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $14, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }

#define gte_avsz4() __asm__ volatile ("nop; nop; avsz4")

/* Draw a model with every vertex shaded by its distance, and leave particles where it starts to fade. */
void dissolveDraw(Actor *actor, s32 near, s32 range) {
    SVECTOR buf[32];
    MATRIX matrix;
    VECTOR place, center, delta;
    u32 *hdr;
    s32 flg, opz;
    u32 otz;
    s32 opz2;
    s32 i;
    s32 tpage, clut, num;
    SVECTOR *pts;
    s32 cnt;
    u32 *words;
    u32 j;
    s32 n, r, k;
    SVECTOR *v0, *v1, *v2, *v3, *t;
    POLY_GT4 *poly;
    POLY_F4 *flat;
    FaceT3 *face3;
    FaceF4 *face4;
    FaceT4 *faceT4;

    pts = memAlloc(gMostVerts * 8, 1, 1);
    actor->flags |= 1;
    actorTransformVerts(actor, &gVertBuffer);
    charPlace(&matrix, 1, 0xB);
    center.vx = matrix.t[0];
    center.vy = matrix.t[1];
    center.vz = matrix.t[2];
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    cnt = 0;
    num = *actor->model->meshes;
    tpage = actor->tpage;
    clut = actor->clut;
    i = 0;
    if (num > 0) {
        do { /* FAKE: only steers register allocation */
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
                                if (k < 0x10) {
                                    k = 0x10;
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
                                if (k < 0x10) {
                                    k = 0x10;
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
                                if (k < 0x10) {
                                    k = 0x10;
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
                            if (poly->r0 == 0x80) {
                                AddPrim(&gOt[otz], poly);
                            } else {
                                AddPrim(&gOt[otz], poly);
                                if (poly->r0 < 0x40) {
                                    t = &pts[cnt];
                                    t->vx = 0;
                                    t->vy = 0;
                                    t->vz = 0;
                                    t->vx += v0->vx;
                                    t->vy += v0->vy;
                                    t->vz += v0->vz;
                                    t->vx += v1->vx;
                                    t->vy += v1->vy;
                                    t->vz += v1->vz;
                                    t->vx += v2->vx;
                                    t->vy += v2->vy;
                                    t->vz += v2->vz;
                                    cnt++;
                                    t->vx /= 3;
                                    t->vy /= 3;
                                    t->vz /= 3;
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
                                if (k < 0x10) {
                                    k = 0x10;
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
                                if (k < 0x10) {
                                    k = 0x10;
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
                                if (k < 0x10) {
                                    k = 0x10;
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
                                if (k < 0x10) {
                                    k = 0x10;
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
                            if (poly->r0 == 0x80) {
                                AddPrim(&gOt[otz], poly);
                            } else {
                                AddPrim(&gOt[otz], poly);
                                if (poly->r0 < 0x40) {
                                    t = &pts[cnt];
                                    t->vx = 0;
                                    t->vy = 0;
                                    t->vz = 0;
                                    t->vx += v0->vx;
                                    t->vy += v0->vy;
                                    t->vz += v0->vz;
                                    t->vx += v1->vx;
                                    t->vy += v1->vy;
                                    t->vz += v1->vz;
                                    t->vx += v2->vx;
                                    t->vy += v2->vy;
                                    t->vz += v2->vz;
                                    t->vx += v3->vx;
                                    t->vy += v3->vy;
                                    t->vz += v3->vz;
                                    cnt++;
                                    t->vx /= 4;
                                    t->vy /= 4;
                                    t->vz /= 4;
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
    if (gDissolveGen != 0) {
        for (r = 0; r != 2; r++) {
            k = rand() % cnt;
            if (cnt != 0) {
                VECTOR *made;
                t = &pts[k];
                made = genMakeParticle(gDissolveGen);
                made->vx = t->vx << 16;
                made->vy = t->vy << 16;
                made->vz = t->vz << 16;
            }
        }
    }
    memFree(pts);
}

/* Put a particle at the middle of every visible textured polygon of a model. Nothing is drawn. */
void commandTransGenerater(Actor *actor, s32 name) {
    SVECTOR buf[32];
    MATRIX matrix;
    VECTOR place, center, delta;
    u32 *hdr;
    s32 flg, opz, opz2;
    u32 otz;
    s32 h;
    s32 i;
    s32 num;
    SVECTOR *pts;
    s32 cnt;
    u32 *words;
    u32 j;
    s32 n, r, count;
    SVECTOR *v0, *v1, *v2, *v3, *t;
    VECTOR *made;
    FaceT3 *face3;
    FaceF4 *face4;
    FaceT4 *faceT4;

    h = (s32)resourceData(resourceFind(0xA, name));
    pts = memAlloc(gMostVerts * 8, 1, 1);
    actor->flags |= 1;
    actorTransformVerts(actor, &gVertBuffer);
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    cnt = 0;
    num = *actor->model->meshes;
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
                            t = &pts[cnt];
                            t->vx = 0;
                            t->vy = 0;
                            t->vz = 0;
                            t->vx += v0->vx;
                            t->vy += v0->vy;
                            t->vz += v0->vz;
                            t->vx += v1->vx;
                            t->vy += v1->vy;
                            t->vz += v1->vz;
                            t->vx += v2->vx;
                            t->vy += v2->vy;
                            t->vz += v2->vz;
                            cnt++;
                            t->vx /= 3;
                            t->vy /= 3;
                            t->vz /= 3;
                        }
                        face3++;
                    }
                    break;
                case 0x20: /* flat triangles */
                    words++;
                    face4 = (FaceF4 *)*words++;
                    while (--n != -1) {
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
                        face4++;
                    }
                    break;
                case 0x28: /* flat quads */
                    n -= 2;
                    words++;
                    face4 = (FaceF4 *)*words++;
                    while (--n != -1) {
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
                        gte_ldv3_t(v0, v1, v2);
                        gte_rtpt();
                        gte_stflg_t(&flg);
                        gte_nclip();
                        gte_stopz_t(&opz);
                        gte_ldv0_t(v3);
                        gte_rtps();
                        gte_nclip();
                        gte_stopz_t(&opz2);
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
                        gte_ldv3_t(v0, v1, v2);
                        gte_rtpt();
                        gte_stflg_t(&flg);
                        gte_nclip();
                        gte_stopz_t(&opz);
                        gte_ldv0_t(v3);
                        gte_rtps();
                        gte_nclip();
                        gte_stopz_t(&opz2);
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
                            t = &pts[cnt];
                            t->vx = 0;
                            t->vy = 0;
                            t->vz = 0;
                            t->vx += v0->vx;
                            t->vy += v0->vy;
                            t->vz += v0->vz;
                            t->vx += v1->vx;
                            t->vy += v1->vy;
                            t->vz += v1->vz;
                            t->vx += v2->vx;
                            t->vy += v2->vy;
                            t->vz += v2->vz;
                            t->vx += v3->vx;
                            t->vy += v3->vy;
                            t->vz += v3->vz;
                            cnt++;
                            t->vx /= 4;
                            t->vy /= 4;
                            t->vz /= 4;
                        }
                        faceT4++;
                    }
                    break;
                }
            }
            i++;
        } while (i < num);
    }
    if (h != 0) {
        for (count = 0; count != cnt; count++) {
            t = &pts[count];
            made = particleMakeAll(h);
            if (made == 0) {
                break;
            }
            made->vx = t->vx << 16;
            made->vy = t->vy << 16;
            made->vz = t->vz << 16;
        }
    }
    memFree(pts);
}
