#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C8018, see
 * docs/effect_commands.md). */
enum {
    EFC_NEGAPOSI = 0x100,
    EFC_TARGET_LUSTER = 0x101,   /* s syuuki_x, s syuuki_y, s syuuki_z, s sinpuku, s vtx_syuuki */
};

typedef struct {
    u16 h0, h2;
    SVECTOR a;
    SVECTOR b;
    u16 h14, h16;
} Tk;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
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
} FT4;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
} F4;
typedef struct {
    u8 t[3];
    u8 len;
    u32 code[2];
} Stp;
typedef struct {
    s32 w0, w4, w8;
} El;
typedef struct {
    s32 w0, w4, w8;
    u8 padC[0x10];
    El *w1C;
    u8 pad20[0x30];
    s16 h50;
    u8 pad52[0x16];
    s16 h68, h6A, h6C;
} Ob;
typedef struct {
    s16 h0, h2;
    u16 h4, h6;
} Op;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
} F4_2;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    u8 r2, g2, b2, p2;
    s16 x2, y2;
    u8 u2, v2;
    u16 p3;
    u8 r3, g3, b3, p4;
    s16 x3, y3;
    u8 u3, v3;
    u16 p5;
} Gt;
typedef struct {
    u8 u0, v0, u1, v1, u2, v2;
    s16 i2, i0, i1;
} T3;
typedef struct {
    u32 c;
    s16 i0, i1, i2, i3;
} T4;
typedef struct {
    u8 u0, v0, u1, v1, u2, v2, u3, v3;
    s16 i0, i1, i2, i3;
} T5;
typedef struct {
    u32 w[10];
} G3;

extern s32 D_800A1204;
extern CVECTOR *D_801C8000;
extern SVECTOR *D_801C8004;
extern Actor *D_801C8008;
extern s32 D_801C800C;
extern s32 D_801C8010;
extern s32 D_801C8014;
extern u8 D_801C8018[];
extern SVECTOR D_801C8060;
extern SVECTOR D_801C8068;

void screenNegative(s32 arg0, EffectMsg *arg1);
void screenNegativeTask(s16 *a0);
void wobbleChangeTask(Tk *t);
void particleLightVerts(Ob *o);
void programStart(void);
void programFrame(void);
void programEnd(void);
void actorDrawWobbling(Actor *o);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *a) {
    s32 ret;
    Tk *t;

    switch (mode) {
    case EFC_TARGET_LUSTER:
        taskEndAllOf(wobbleChangeTask);
        t = taskAllocMust(0x18, wobbleChangeTask);
        t->h0 = 0;
        t->h2 = a->u[2];
        t->h14 = *(u16 *)&D_801C8010;
        t->h16 = a->u[7];
        t->a.vx = D_801C8060.vx;
        t->a.vy = D_801C8060.vy;
        t->a.vz = D_801C8060.vz;
        t->b.vx = a->u[4];
        t->b.vy = a->u[5];
        t->b.vz = a->u[6];
        break;
    case EFC_NEGAPOSI:
        screenNegative(mode, a);
        break;
    case 0:
        programStart();
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        ret = effectCommand(2, a);
        break;
    default:
        ret = effectCommand(mode, a);
        break;
    }
    return ret;
}

void screenNegative(s32 arg0, EffectMsg *arg1)
{
  *(u16 *)taskAllocMust(4, screenNegativeTask) = arg1->u[2];
}

/* Show the screen as a photographic negative for a number of frames: copy it aside in five strips, then draw a
 * white rectangle and subtract the copy. */
void screenNegativeTask(s16 *a0) {
    DISPENV env;
    RECT rc;
    FT4 *p;
    F4 *f;
    DR_MOVE *m;
    u32 *ot;
    s32 i;

    ot = D_8007EE0C;
    GetDispEnv(&env);
    a0[0] -= D_1F800010;
    if (a0[0] < 0) {
        taskFree(a0);
        return;
    }
    for (i = 4; i >= 0; i--) {
        p = (FT4 *)D_1F800014;
        D_1F800014 += sizeof(FT4);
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
        f = (F4 *)D_1F800014;
        D_1F800014 += sizeof(F4);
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
            Stp *s = (Stp *)D_1F800014;
            D_1F800014 += sizeof(Stp);
            s->len = 2;
            s->code[0] = 0xE6000000;
            s->code[1] = 0;
            AddPrim(ot, s);
        }
        rc = env.disp;
        rc.w = 64;
        rc.x += i * 64;
        m = (DR_MOVE *)D_1F800014;
        D_1F800014 += 0x18;
        SetDrawMove(m, &rc, 0x1C0, 0x100);
        AddPrim(ot, m);
        {
            Stp *s = (Stp *)D_1F800014;
            D_1F800014 += sizeof(Stp);
            s->len = 2;
            s->code[0] = 0xE6000001;
            s->code[1] = 0;
            AddPrim(ot, s);
        }
    }
}

/* Change how strongly the model wobbles. */
void wobbleChangeTask(Tk *t) {
    SVECTOR v;
    s32 s;

    if (D_1F800010 != 0) {
        if ((s16)t->h2 != 0) {
            v.vx = t->a.vx + (t->b.vx - t->a.vx) * (s16)t->h0 / (s16)t->h2;
            v.vy = t->a.vy + (t->b.vy - t->a.vy) * (s16)t->h0 / (s16)t->h2;
            v.vz = t->a.vz + (t->b.vz - t->a.vz) * (s16)t->h0 / (s16)t->h2;
            s = (s16)t->h14 + ((s16)t->h16 - (s16)t->h14) * (s16)t->h0 / (s16)t->h2;
        }
        t->h0 += D_1F800010;
        if ((s16)t->h2 < (s16)t->h0) {
            v = t->b;
            s = (s16)t->h16;
            taskFree(t);
        }
        D_801C8010 = s;
        D_801C8060.vx = v.vx;
        D_801C8060.vy = v.vy;
        D_801C8060.vz = v.vz;
    }
}

void particleLightVerts(Ob *o) {
    u8 unused[0x20];
    SVECTOR v;
    VECTOR a, b;
    SVECTOR *s;
    s32 i, d, c;
    s32 q;
    s32 r;

    v.vx = o->w0 >> 16;
    v.vy = o->w4 >> 16;
    v.vz = o->w8 >> 16;
    r = (s16)(o->h50 / 6);
    q = -0x80;
    for (i = 0; i != D_801C800C; i++) {
        s = &D_801C8004[i];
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
            if (c < D_801C8000[i].r) {
                D_801C8000[i].r = (o->h68 >> 4) * c / 128;
                D_801C8000[i].g = (o->h6A >> 4) * c / 128;
                d = (o->h6C >> 4) * c;
                D_801C8000[i].b = d / 128;
            }
        }
    }
    if ((o->w1C->w8 & 0x3F) == 3) {
        particleDrawPictures((Particle *)o);
    }
}

void programStart(void) {
    CVECTOR *p;
    Resource *e;
    Op *o;
    s32 i, n;
    u32 f;

    toolsAddCommands(D_801C8018);
    effectScriptStart();
    D_801C8008 = lookupTarget(0)->actor;
    actorCountVerts(D_801C8008, &D_801C800C);
    D_801C8000 = memAlloc((D_801C800C + 0x14) * 4, 1, 1);
    D_801C8004 = memAlloc((D_801C800C + 0x14) * 8, 1, 1);
    i = 0;
    p = D_801C8000;
    D_801C8008->flags |= 1;
    for (; i != D_801C800C;) {
        i++;
        p->r = 0x80;
        p->g = 0x80;
        p->b = 0x80;
        p++;
    }
    f = (u32)particleLightVerts;
    e = 0;
    n = D_8006AF4C->flags & 0x3F;
    while ((e = fileFindNextResource(e, 0xA, 0, n)) != 0) {
        if ((e->name & 0xFFFFFF) == 0x2D2D2D) {
            o = particleFindCommand(((ParticleGen *)resourceData(e))->script, 0x48);
            if (o != 0) {
                o->h4 = f;
                o->h6 = f >> 16;
            }
        }
    }
}

void programFrame(void) {
    s32 x, y, z, i;
    u32 *p;
    u32 c;

    D_801C8008->flags &= 0xFFFE;
    actorSetMotionSpeed(D_801C8008, (u16)D_1F800010 * (u16)D_801C8008->h2A);
    actorUpdateMotion(D_801C8008);
    actorBoneMatrices(D_801C8008);
    actorWorldMatrices(D_801C8008);
    actorDrawWobbling(D_801C8008);
    D_801C8008->flags |= 1;
    x = (u16)D_801C8060.vx * (u16)D_1F800010;
    y = (u16)D_801C8060.vy * (u16)D_1F800010;
    z = (u16)D_801C8060.vz * (u16)D_1F800010;
    D_801C8068.vx += x;
    D_801C8068.vy += y;
    D_801C8068.vz += z;
    p = (u32 *)D_801C8000;
    c = D_801C8008->color.r + (D_801C8008->color.g << 8) + (D_801C8008->color.b << 16);
    for (i = 0; i != D_801C800C; ) {
        i++;
        *p++ = c;
    }
}

void programEnd(void) {
    if (D_801C8000 != 0) {
        memFree(D_801C8000);
    }
    if (D_801C8004 != 0) {
        memFree(D_801C8004);
    }
    toolsRemoveCommands(D_801C8018);
    D_801C8008->flags = (u16) (D_801C8008->flags & 0xFFFE);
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

/* Draw a model from the vertex list D_801C8004, which can wobble, with the vertex colours from D_801C8000. */
void actorDrawWobbling(Actor *o) {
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
    Gt *pk, *pk2;
    F4_2 *pf;
    T3 *q3;
    T4 *q4;
    T5 *q5;

    SetRotMatrix(D_800A1274);
    SetTransMatrix(D_800A1274);
    old = D_800A123C;
    D_800A123C = D_801C8004;
    D_800A126C = D_801C8004;
    D_800A1270 = D_801C8004;
    actorTransformVerts(o, &D_800A123C);
    gte_lddp_t(D_801C8010);
    if ((D_801C8060.vx | D_801C8060.vy | D_801C8060.vz) != 0) {
        t = D_800A123C;
        for (k = 0; k != D_801C800C; k++) {
            w.vx = rsin(D_801C8068.vx + (t->vx << D_801C8014));
            w.vy = rsin(D_801C8068.vy + (t->vz << D_801C8014));
            w.vz = rsin(D_801C8068.vz + (t->vx << D_801C8014));
            gte_ldlvl_t(&w);
            gte_gpf12();
            gte_stlvl_t(&w);
            t->vx += w.vx;
            t->vy += w.vy;
            t->vz += w.vz;
            t++;
        }
    }
    SetRotMatrix(D_800A1274);
    SetTransMatrix(D_800A1274);
    num = *o->model->meshes;
    tp = o->tpage;
    cl = o->clut;
    i = 0;
    if (num > 0) {
        do {
            actorMeshPrims(o, i, &hdr);
            p = hdr + 1;
            for (j = 0; j < *hdr; j++) {
                n = *p >> 16;
                r = 0;
                switch (*p & 0xFF) {
                case 0x24: /* textured triangles */
                    p++;
                    q3 = (T3 *)*p++;
                    while (--n != -1) {
                        pk = (void *)D_1F800014;
                        D_1F800014 += 0x28;
                        SetPolyGT3(pk);
                        if (q3->i0 >= 0) {
                            v0 = &D_801C8004[(q3->i0 >> 1) / 8];
                            D_801C8004[(q3->i0 >> 1) / 8].pad = (q3->i0 >> 1) / 8;
                        } else {
                            v0 = &buf[(r + (q3->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q3->i1 >= 0) {
                            v1 = &D_801C8004[(q3->i1 >> 1) / 8];
                            D_801C8004[(q3->i1 >> 1) / 8].pad = (q3->i1 >> 1) / 8;
                        } else {
                            v1 = &buf[(r + (q3->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q3->i2 >= 0) {
                            v2 = &D_801C8004[q3->i2 / 8];
                            D_801C8004[q3->i2 / 8].pad = q3->i2 / 8;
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
                            otz >>= D_800A1204;
                            pk->r0 = D_801C8000[v0->pad].r;
                            pk->g0 = D_801C8000[v0->pad].g;
                            pk->b0 = D_801C8000[v0->pad].b;
                            pk->r1 = D_801C8000[v1->pad].r;
                            pk->g1 = D_801C8000[v1->pad].g;
                            pk->b1 = D_801C8000[v1->pad].b;
                            pk->r2 = D_801C8000[v2->pad].r;
                            pk->g2 = D_801C8000[v2->pad].g;
                            pk->b2 = D_801C8000[v2->pad].b;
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
                                    AddPrim(&D_8007EE0C[otz], pk);
                                } else {
                                    SetSemiTrans(pk, 1);
                                    pk2 = (void *)D_1F800014;
                                    D_1F800014 += 0x34;
                                    *(G3 *)pk2 = *(G3 *)pk;
                                    pk2->tpage = (pk2->tpage & 0xFF9F) | 0x40;
                                    pk2->clut = o->whiteClut;
                                    AddPrim(&D_8007EE0C[otz], pk);
                                    AddPrim(&D_8007EE0C[otz], pk2);
                                }
                            }
                        }
                        q3++;
                    }
                    break;
                case 0x20: /* flat triangles */
                    p++;
                    q4 = (T4 *)*p++;
                    while (--n != -1) {
                        pf = (void *)D_1F800014;
                        D_1F800014 += 0x14;
                        SetPolyF3(pf);
                        SetSemiTrans(pf, 0);
                        SetShadeTex(pf, 1);
                        if (q4->i0 >= 0) {
                            v0 = &D_801C8004[q4->i0 / 8];
                            D_801C8004[q4->i0 / 8].pad = q4->i0 / 8;
                        } else {
                            v0 = &buf[(r + q4->i0 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i1 >= 0) {
                            v1 = &D_801C8004[q4->i1 / 8];
                            D_801C8004[q4->i1 / 8].pad = q4->i1 / 8;
                        } else {
                            v1 = &buf[(r + q4->i1 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i2 >= 0) {
                            v2 = &D_801C8004[q4->i2 / 8];
                            D_801C8004[q4->i2 / 8].pad = q4->i2 / 8;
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
                            otz >>= D_800A1204;
                            AddPrim(&D_8007EE0C[otz], pf);
                        }
                        q4++;
                    }
                    break;
                case 0x28: /* flat quads */
                    n -= 2;
                    p++;
                    q4 = (T4 *)*p++;
                    while (--n != -1) {
                        if (q4->i0 >= 0) {
                            v0 = &D_801C8004[q4->i0 / 8];
                            D_801C8004[q4->i0 / 8].pad = q4->i0 / 8;
                        } else {
                            v0 = &buf[(r + q4->i0 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i1 >= 0) {
                            v1 = &D_801C8004[q4->i1 / 8];
                            D_801C8004[q4->i1 / 8].pad = q4->i1 / 8;
                        } else {
                            v1 = &buf[(r + q4->i1 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i2 >= 0) {
                            v2 = &D_801C8004[q4->i2 / 8];
                            D_801C8004[q4->i2 / 8].pad = q4->i2 / 8;
                        } else {
                            v2 = &buf[(r + q4->i2 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i3 >= 0) {
                            v3 = &D_801C8004[q4->i3 / 8];
                            D_801C8004[q4->i3 / 8].pad = q4->i3 / 8;
                        } else {
                            v3 = &buf[(r + q4->i3 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        pf = (void *)D_1F800014;
                        D_1F800014 += 0x18;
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
                            otz >>= D_800A1204;
                            AddPrim(&D_8007EE0C[otz], pf);
                        }
                        q4++;
                    }
                    break;
                case 0x2C: /* textured quads */
                    n -= 2;
                    p++;
                    q5 = (T5 *)*p++;
                    while (--n != -1) {
                        if (q5->i0 >= 0) {
                            v0 = &D_801C8004[(q5->i0 >> 1) / 8];
                            D_801C8004[(q5->i0 >> 1) / 8].pad = (q5->i0 >> 1) / 8;
                        } else {
                            v0 = &buf[(r + (q5->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i1 >= 0) {
                            v1 = &D_801C8004[(q5->i1 >> 1) / 8];
                            D_801C8004[(q5->i1 >> 1) / 8].pad = (q5->i1 >> 1) / 8;
                        } else {
                            v1 = &buf[(r + (q5->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i2 >= 0) {
                            v2 = &D_801C8004[q5->i2 / 8];
                            D_801C8004[q5->i2 / 8].pad = q5->i2 / 8;
                        } else {
                            v2 = &buf[(r + q5->i2 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i3 >= 0) {
                            v3 = &D_801C8004[q5->i3 / 8];
                            D_801C8004[q5->i3 / 8].pad = q5->i3 / 8;
                        } else {
                            v3 = &buf[(r + q5->i3 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        pk = (void *)D_1F800014;
                        D_1F800014 += 0x34;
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
                            otz >>= D_800A1204;
                            pk->r0 = D_801C8000[v0->pad].r;
                            pk->g0 = D_801C8000[v0->pad].g;
                            pk->b0 = D_801C8000[v0->pad].b;
                            pk->r1 = D_801C8000[v1->pad].r;
                            pk->g1 = D_801C8000[v1->pad].g;
                            pk->b1 = D_801C8000[v1->pad].b;
                            pk->r2 = D_801C8000[v2->pad].r;
                            pk->g2 = D_801C8000[v2->pad].g;
                            pk->b2 = D_801C8000[v2->pad].b;
                            pk->r3 = D_801C8000[v3->pad].r;
                            pk->g3 = D_801C8000[v3->pad].g;
                            pk->b3 = D_801C8000[v3->pad].b;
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
                                    AddPrim(&D_8007EE0C[otz], pk);
                                } else {
                                    SetSemiTrans(pk, 1);
                                    pk2 = (void *)D_1F800014;
                                    D_1F800014 += 0x34;
                                    *pk2 = *pk;
                                    pk2->tpage = (pk2->tpage & 0xFF9F) | 0x40;
                                    pk2->clut = o->whiteClut;
                                    AddPrim(&D_8007EE0C[otz], pk);
                                    AddPrim(&D_8007EE0C[otz], pk2);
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
    D_800A123C = old;
}
