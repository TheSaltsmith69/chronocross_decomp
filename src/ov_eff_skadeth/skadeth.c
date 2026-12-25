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

/* Dissolve a model over time. */
void dissolveTask(Dissolve *task) {
    Actor *actor = task->target->actor;
    s32 s;
    task->time += gFrames;
    if ((s16)task->duration < (s16)task->time) {
        actor->flags &= 0xFFFE;
        taskFree(task);
    } else {
        s = (s16)task->travel * (s16)task->time / (s16)task->duration;
        actorUpdateMotion(actor);
        actorBoneMatrices(actor);
        actorWorldMatrices(actor);
        dissolveDraw(actor, s + (s16)task->range, (s16)task->range);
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
    MATRIX m;
    VECTOR d, c, d2;
    u32 *hdr;
    s32 flg, opz;
    u32 otz;
    s32 opz2;
    s32 i;
    s32 tp, cl, num;
    SVECTOR *pts;
    s32 cnt;
    u32 *p;
    u32 j;
    s32 n, r, k;
    SVECTOR *v0, *v1, *v2, *v3, *t;
    POLY_GT4 *pk;
    POLY_F4 *pf;
    FaceT3 *q3;
    FaceF4 *q4;
    FaceT4 *q5;

    pts = memAlloc(gMostVerts * 8, 1, 1);
    actor->flags |= 1;
    actorTransformVerts(actor, &gVertBuffer);
    charPlace(&m, 1, 0xB);
    c.vx = m.t[0];
    c.vy = m.t[1];
    c.vz = m.t[2];
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    cnt = 0;
    num = *actor->model->meshes;
    tp = actor->tpage;
    cl = actor->clut;
    i = 0;
    if (num > 0) {
        do { /* FAKE: only steers register allocation */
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
                            v0 = &gVertBuffer[(q3->i0 >> 1) / 8];
                        } else {
                            v0 = &buf[(r + (q3->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q3->i1 >= 0) {
                            v1 = &gVertBuffer[(q3->i1 >> 1) / 8];
                        } else {
                            v1 = &buf[(r + (q3->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q3->i2 >= 0) {
                            v2 = &gVertBuffer[q3->i2 / 8];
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
                        (buf + ((r - 3) & 0x1F))->vx = v1->vx;
                        (buf + ((r - 3) & 0x1F))->vy = v1->vy;
                        (buf + ((r - 3) & 0x1F))->vz = v1->vz;
                        (buf + ((r - 2) & 0x1F))->vx = v2->vx;
                        (buf + ((r - 2) & 0x1F))->vy = v2->vy;
                        (buf + ((r - 2) & 0x1F))->vz = v2->vz;
                        if (opz > 0 && flg >= 0) {
                            gte_stsxy3_t(&pk->x0, &pk->x1, &pk->x2);
                            gte_stszotz_t(&otz);
                            otz >>= gDepthShift;
                            d.vx = v0->vx - c.vx;
                            d.vy = v0->vy - c.vy;
                            d.vz = v0->vz - c.vz;
                            Square0(&d, &d);
                            k = SquareRoot0(d.vx + d.vy + d.vz) - near;
                            if (k < 0) {
                                k += range;
                                if (k < 0x10) {
                                    k = 0x10;
                                }
                                k = (k << 7) / range;
                            } else {
                                k = 0x80;
                            }
                            pk->r0 = k;
                            pk->g0 = k;
                            pk->b0 = k;
                            d.vx = v1->vx - c.vx;
                            d.vy = v1->vy - c.vy;
                            d.vz = v1->vz - c.vz;
                            Square0(&d, &d);
                            k = SquareRoot0(d.vx + d.vy + d.vz) - near;
                            if (k < 0) {
                                k += range;
                                if (k < 0x10) {
                                    k = 0x10;
                                }
                                k = (k << 7) / range;
                            } else {
                                k = 0x80;
                            }
                            pk->r1 = k;
                            pk->g1 = k;
                            pk->b1 = k;
                            d.vx = v2->vx - c.vx;
                            d.vy = v2->vy - c.vy;
                            d.vz = v2->vz - c.vz;
                            Square0(&d, &d);
                            k = SquareRoot0(d.vx + d.vy + d.vz) - near;
                            if (k < 0) {
                                k += range;
                                if (k < 0x10) {
                                    k = 0x10;
                                }
                                k = (k << 7) / range;
                            } else {
                                k = 0x80;
                            }
                            pk->r2 = k;
                            pk->g2 = k;
                            pk->b2 = k;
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
                            if (pk->r0 == 0x80) {
                                AddPrim(&gOt[otz], pk);
                            } else {
                                AddPrim(&gOt[otz], pk);
                                if (pk->r0 < 0x40) {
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
                            v0 = &gVertBuffer[q4->i0 / 8];
                        } else {
                            v0 = &buf[(r + (q4->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i1 >= 0) {
                            v1 = &gVertBuffer[q4->i1 / 8];
                        } else {
                            v1 = &buf[(r + (q4->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i2 >= 0) {
                            v2 = &gVertBuffer[q4->i2 / 8];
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
                        (buf + ((r - 3) & 0x1F))->vx = v1->vx;
                        (buf + ((r - 3) & 0x1F))->vy = v1->vy;
                        (buf + ((r - 3) & 0x1F))->vz = v1->vz;
                        (buf + ((r - 2) & 0x1F))->vx = v2->vx;
                        (buf + ((r - 2) & 0x1F))->vy = v2->vy;
                        (buf + ((r - 2) & 0x1F))->vz = v2->vz;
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
                            v0 = &gVertBuffer[q4->i0 / 8];
                        } else {
                            v0 = &buf[(r + q4->i0 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i1 >= 0) {
                            v1 = &gVertBuffer[q4->i1 / 8];
                        } else {
                            v1 = &buf[(r + q4->i1 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i2 >= 0) {
                            v2 = &gVertBuffer[q4->i2 / 8];
                        } else {
                            v2 = &buf[(r + q4->i2 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i3 >= 0) {
                            v3 = &gVertBuffer[q4->i3 / 8];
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
                            v0 = &gVertBuffer[(q5->i0 >> 1) / 8];
                        } else {
                            v0 = &buf[(r + (q5->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i1 >= 0) {
                            v1 = &gVertBuffer[(q5->i1 >> 1) / 8];
                        } else {
                            v1 = &buf[(r + (q5->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i2 >= 0) {
                            v2 = &gVertBuffer[q5->i2 / 8];
                        } else {
                            v2 = &buf[(r + q5->i2 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i3 >= 0) {
                            v3 = &gVertBuffer[q5->i3 / 8];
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
                            d2.vx = v0->vx - c.vx;
                            d2.vy = v0->vy - c.vy;
                            d2.vz = v0->vz - c.vz;
                            Square0(&d2, &d2);
                            k = SquareRoot0(d2.vx + d2.vy + d2.vz) - near;
                            if (k < 0) {
                                k += range;
                                if (k < 0x10) {
                                    k = 0x10;
                                }
                                k = (k << 7) / range;
                            } else {
                                k = 0x80;
                            }
                            pk->r0 = k;
                            pk->g0 = k;
                            pk->b0 = k;
                            d2.vx = v1->vx - c.vx;
                            d2.vy = v1->vy - c.vy;
                            d2.vz = v1->vz - c.vz;
                            Square0(&d2, &d2);
                            k = SquareRoot0(d2.vx + d2.vy + d2.vz) - near;
                            if (k < 0) {
                                k += range;
                                if (k < 0x10) {
                                    k = 0x10;
                                }
                                k = (k << 7) / range;
                            } else {
                                k = 0x80;
                            }
                            pk->r1 = k;
                            pk->g1 = k;
                            pk->b1 = k;
                            d2.vx = v2->vx - c.vx;
                            d2.vy = v2->vy - c.vy;
                            d2.vz = v2->vz - c.vz;
                            Square0(&d2, &d2);
                            k = SquareRoot0(d2.vx + d2.vy + d2.vz) - near;
                            if (k < 0) {
                                k += range;
                                if (k < 0x10) {
                                    k = 0x10;
                                }
                                k = (k << 7) / range;
                            } else {
                                k = 0x80;
                            }
                            pk->r2 = k;
                            pk->g2 = k;
                            pk->b2 = k;
                            d2.vx = v3->vx - c.vx;
                            d2.vy = v3->vy - c.vy;
                            d2.vz = v3->vz - c.vz;
                            Square0(&d2, &d2);
                            k = SquareRoot0(d2.vx + d2.vy + d2.vz) - near;
                            if (k < 0) {
                                k += range;
                                if (k < 0x10) {
                                    k = 0x10;
                                }
                                k = (k << 7) / range;
                            } else {
                                k = 0x80;
                            }
                            pk->r3 = k;
                            pk->g3 = k;
                            pk->b3 = k;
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
                            if (pk->r0 == 0x80) {
                                AddPrim(&gOt[otz], pk);
                            } else {
                                AddPrim(&gOt[otz], pk);
                                if (pk->r0 < 0x40) {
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
                        q5++;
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
                VECTOR *e;
                t = &pts[k];
                e = genMakeParticle(gDissolveGen);
                e->vx = t->vx << 16;
                e->vy = t->vy << 16;
                e->vz = t->vz << 16;
            }
        }
    }
    memFree(pts);
}

/* Put a particle at the middle of every visible textured polygon of a model. Nothing is drawn. */
void commandTransGenerater(Actor *actor, s32 name) {
    SVECTOR buf[32];
    MATRIX m;
    VECTOR d, c, d2;
    u32 *hdr;
    s32 flg, opz, opz2;
    u32 otz;
    s32 h;
    s32 i;
    s32 num;
    SVECTOR *pts;
    s32 cnt;
    u32 *p;
    u32 j;
    s32 n, r, l;
    SVECTOR *v0, *v1, *v2, *v3, *t;
    VECTOR *e;
    FaceT3 *q3;
    FaceF4 *q4;
    FaceT4 *q5;

    h = (s32)resourceData(resourceFind(0xA, name));
    pts = memAlloc(gMostVerts * 8, 1, 1);
    actor->flags |= 1;
    actorTransformVerts(actor, &gVertBuffer);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    cnt = 0;
    num = *actor->model->meshes;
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
                        if (q3->i0 >= 0) {
                            v0 = &gVertBuffer[(q3->i0 >> 1) / 8];
                        } else {
                            v0 = &buf[(r + (q3->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q3->i1 >= 0) {
                            v1 = &gVertBuffer[(q3->i1 >> 1) / 8];
                        } else {
                            v1 = &buf[(r + (q3->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q3->i2 >= 0) {
                            v2 = &gVertBuffer[q3->i2 / 8];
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
                        q3++;
                    }
                    break;
                case 0x20: /* flat triangles */
                    p++;
                    q4 = (FaceF4 *)*p++;
                    while (--n != -1) {
                        if (q4->i0 >= 0) {
                            v0 = &gVertBuffer[q4->i0 / 8];
                        } else {
                            v0 = &buf[(r + (q4->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i1 >= 0) {
                            v1 = &gVertBuffer[q4->i1 / 8];
                        } else {
                            v1 = &buf[(r + (q4->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i2 >= 0) {
                            v2 = &gVertBuffer[q4->i2 / 8];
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
                        (buf + ((r - 3) & 0x1F))->vx = v1->vx;
                        (buf + ((r - 3) & 0x1F))->vy = v1->vy;
                        (buf + ((r - 3) & 0x1F))->vz = v1->vz;
                        (buf + ((r - 2) & 0x1F))->vx = v2->vx;
                        (buf + ((r - 2) & 0x1F))->vy = v2->vy;
                        (buf + ((r - 2) & 0x1F))->vz = v2->vz;
                        q4++;
                    }
                    break;
                case 0x28: /* flat quads */
                    n -= 2;
                    p++;
                    q4 = (FaceF4 *)*p++;
                    while (--n != -1) {
                        if (q4->i0 >= 0) {
                            v0 = &gVertBuffer[q4->i0 / 8];
                        } else {
                            v0 = &buf[(r + q4->i0 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i1 >= 0) {
                            v1 = &gVertBuffer[q4->i1 / 8];
                        } else {
                            v1 = &buf[(r + q4->i1 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i2 >= 0) {
                            v2 = &gVertBuffer[q4->i2 / 8];
                        } else {
                            v2 = &buf[(r + q4->i2 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i3 >= 0) {
                            v3 = &gVertBuffer[q4->i3 / 8];
                        } else {
                            v3 = &buf[(r + q4->i3 / 8) & 0x1F];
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
                        q4++;
                    }
                    break;
                case 0x2C: /* textured quads */
                    n -= 2;
                    p++;
                    q5 = (FaceT4 *)*p++;
                    while (--n != -1) {
                        if (q5->i0 >= 0) {
                            v0 = &gVertBuffer[(q5->i0 >> 1) / 8];
                        } else {
                            v0 = &buf[(r + (q5->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i1 >= 0) {
                            v1 = &gVertBuffer[(q5->i1 >> 1) / 8];
                        } else {
                            v1 = &buf[(r + (q5->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i2 >= 0) {
                            v2 = &gVertBuffer[q5->i2 / 8];
                        } else {
                            v2 = &buf[(r + q5->i2 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i3 >= 0) {
                            v3 = &gVertBuffer[q5->i3 / 8];
                        } else {
                            v3 = &buf[(r + q5->i3 / 8) & 0x1F];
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
                        q5++;
                    }
                    break;
                }
            }
            i++;
        } while (i < num);
    }
    if (h != 0) {
        for (l = 0; l != cnt; l++) {
            t = &pts[l];
            e = particleMakeAll(h);
            if (e == 0) {
                break;
            }
            e->vx = t->vx << 16;
            e->vy = t->vy << 16;
            e->vz = t->vz << 16;
        }
    }
    memFree(pts);
}
