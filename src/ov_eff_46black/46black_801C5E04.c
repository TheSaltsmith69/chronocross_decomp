#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C8DCC, see
 * docs/effect_commands.md). */
enum {
    EFC_TARGET_START = 0x180,   /* s ROLL, s WAIT, s FRAME, s DUMMY */
    EFC_BG_START = 0x181,       /* s ROLL, s WAIT, s FRAME, s DUMMY */
    EFC_EF_END = 0x182,
};

typedef struct {
    CVECTOR c;
    s32 uv0, uv1;
    u16 uv2, i0, i1, i2;
} Fc;
typedef struct {
    u16 uv0, clut, uv1, tpage, uv2, uv3;
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    CVECTOR c3;
} Fc3;
typedef struct {
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    s32 uv0, uv1;
    u16 uv2, i0, i1, i2;
} Fc2;
typedef struct {
    SVECTOR *w0;
    Fc *w4;
    Fc3 *w8;
    s32 wC;
    u16 h10, h12;
    u8 b14, b15, b16, b17;
    u8 pad18[0x4];
    s16 h1C;
    u16 h1E;
    Fc2 *w20;
} Dw;
typedef struct {
    Actor *x0;
    u8 pad4[0x10];
    u32 a : 8;
    u32 b : 1;
} S65B8;
typedef struct {
    s32 w0;
    SVECTOR *w4;
    u8 pad8[0xC];
    u16 h14;
} Md;
typedef struct {
    u32 tag;
    CVECTOR c0;
    s16 x0, y0;
    u16 uv0, clut;
    s16 x1, y1;
    u16 uv1, tpage;
    s16 x2, y2;
    u16 uv2, pad;
} Pk;
typedef struct {
    u8 pad0[0x3];
    u8 len;
    CVECTOR c0;
    s16 x0, y0;
    u16 uv0, clut;
    CVECTOR c1;
    s16 x1, y1;
    u16 uv1, tpage;
    CVECTOR c2;
    s16 x2, y2, uv2, pad;
} Pk2;
typedef struct {
    u8 pad0[0x3];
    u8 len;
    CVECTOR c0;
    s16 x0, y0;
    u16 uv0, clut;
    CVECTOR c1;
    s16 x1, y1;
    u16 uv1, tpage;
    CVECTOR c2;
    s16 x2, y2, uv2, pad;
} Pk3;
typedef struct {
    u8 pad0[0x3];
    u8 len;
    CVECTOR c0;
    s16 x0, y0;
    u16 uv0, clut;
    CVECTOR c1;
    s16 x1, y1;
    u16 uv1, tpage;
    CVECTOR c2;
    s16 x2, y2, uv2, pad;
} Pk4;
typedef struct {
    u8 pad0[0x3];
    u8 len;
    CVECTOR c0;
    s16 x0, y0;
    u16 uv0, clut;
    CVECTOR c1;
    s16 x1, y1;
    u16 uv1, tpage;
    CVECTOR c2;
    s16 x2, y2;
    u16 uv2, pad;
    CVECTOR c3;
    s16 x3, y3;
    u16 uv3, pad3;
} Pk5;
typedef struct {
    u8 pad0[0x3];
    u8 len;
    CVECTOR c0;
    s16 x0, y0;
    u16 uv0, clut;
    CVECTOR c1;
    s16 x1, y1;
    u16 uv1, tpage;
    CVECTOR c2;
    s16 x2, y2;
    u16 uv2, pad;
    CVECTOR c3;
    s16 x3, y3;
    u16 uv3, pad3;
} Pk6;

extern u8 D_8006B30C;
extern s32 D_800A1204;
extern s32 D_800A1258;
extern u8 D_801C8DA4[];
extern MATRIX D_801C8DAC;
extern u8 D_801C8DCC[];
extern s32 D_801C8E2C;
extern s32 D_801C8E38;
extern s32 D_801C8E3C;
extern s32 D_801C8E40;
extern s32 D_801C8E44;
extern s32 D_801C8E48;
extern s32 D_801C8E4C;
extern s32 D_801C8E50;
extern s32 D_801C8E54;
extern s32 D_801C8E58;
extern s32 D_801C8E5C;
extern s32 D_801C8E60;
extern BattleChar *D_801C8E9C;
extern Dw *D_801C8EA4;
extern s16 D_801C8EAC;
extern s16 D_801C8EAE;
extern s16 D_801C8EB0;
extern s32 D_801C8EB4;
void DpqColor(CVECTOR *, s32, CVECTOR *);
void ReadRotMatrix(MATRIX *);
void matrixInverse(MATRIX *, MATRIX *);
void modelDrawFog(Md *, s32);
s32 fighterDrawParts(s32, s32);
void programFrame(void);

void commandTargetStart(EffectMsg *a);
void commandBgStart(EffectMsg *a0);
void commandEfEnd();
void particleDrawSwirling(u8 *arg0);
void programStart(void);
void programEnd(void);
void swirlVertex(SVECTOR *o, SVECTOR *v, s32 t);
void swirlGroundVertex(SVECTOR *o, SVECTOR *v, s32 t);
void actorSkinWeighted(Actor *md, SVECTOR *out, CVECTOR *no);
void actorDrawSkinned(Actor *arg0, u32 *arg1);
void modelDrawSwirling(Md *o, u32 *a);
void swirlGroundDraw(Dw *p, s32 ot);
void swirlGroundDrawFT3(SVECTOR *vt, u16 cnt, Fc *f, s32 *ot);
void swirlGroundDrawFogGT3(SVECTOR *vt, u16 cnt, Fc2 *f, s32 *ot);
void swirlGroundDrawFogFT3(SVECTOR *vt, u16 cnt, Fc *f, s32 *ot);
void swirlGroundDrawGT3(SVECTOR *vt, u16 cnt, Fc2 *f, s32 *ot);
void swirlGroundDrawCells(Fc3 *fc, s32 *ot, SVECTOR *r);
void swirlGroundDrawFogCells(Fc3 *fc, s32 *ot, SVECTOR *r);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_TARGET_START/EFC_BG_START/EFC_EF_END run the
 * effects, others go to the default handler. Modes 0, EFC_TARGET_START, EFC_BG_START, EFC_EF_END, 1 return `ret` unset
 * (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_TARGET_START:
        commandTargetStart(arg1);
        break;
    case EFC_BG_START:
        commandBgStart(arg1);
        break;
    case EFC_EF_END:
        commandEfEnd(arg1);
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        ret = effectCommand(2, arg1);
        break;
    default:
        ret = effectCommand(mode, arg1);
        break;
    }
    return ret;
}

void commandTargetStart(EffectMsg *a) {
    s32 i;

    D_801C8E44 = 1;
    D_801C8E3C = 0x28;
    D_801C8E4C = a->h[4];
    D_801C8E50 = a->h[5];
    D_801C8E54 = a->h[6];
    i = 0;
    while ((D_801C8E9C = lookupTarget(i)) != 0) {
        BattleChar *p = lookupTarget(i);
        Actor *m = p->actor;

        i++;
        D_801C8E9C = p;
        actorStartMotion(m, 5, 0x1E);
    }
}

void commandBgStart(EffectMsg *a0) {
    D_801C8E48 = 1;
    D_801C8E40 = 0;
    D_801C8E58 = a0->h[4];
    D_801C8E5C = a0->h[5];
    D_801C8E60 = a0->h[6];
}

void commandEfEnd() {
    Resource *e = 0;
    Particle *o, *q;

    D_801C8E44 = 0;
    D_801C8E48 = 0;
    D_801C8E3C = 0;
    D_801C8E40 = 0;
    while ((e = resourceFindNext(e, 0xA, 0x7261656E)) != 0) {
        o = genNextParticle(0, e);
        if (o != 0 && (o->res->flags & 0x3F) == 0xE) {
            taskSetDraw(o, particleDrawModel);
        }
    }
    while ((e = resourceFindNext(e, 0xA, 0x726166)) != 0) {
        q = 0;
        while ((q = genNextParticle(q, e)) != 0) {
            if ((q->res->flags & 0x3F) == 0xE) {
                taskSetDraw(q, particleDrawModel);
            }
        }
    }
}

/* Sync the object's sprite with it: angle, semi-transparency mode (low 3 bits of the flags at
 * +0x88, 0 = opaque) and position, then submit it. Skipped while particleSetGte is busy. */
void particleDrawSwirling(u8 *arg0) {
    u8 *obj;
    u8 busy;
    Md *spr;

    busy = particleSetGte((Particle *)arg0);
    obj = arg0;
    spr = resourceData((Resource *)*(s32 *)(obj + 0x1C));
    if (busy == 0) {
        *(u16 *)((u8 *)spr + 0x26) = *(u16 *)(obj + 0x7E);
        if (*(s32 *)(obj + 0x88) & 7) {
            *(u16 *)((u8 *)spr + 0x1A) |= 2;
            *(u16 *)((u8 *)spr + 0x20) |= 0x62;
            *(u16 *)((u8 *)spr + 0x20) |= ((*(obj + 0x88) & 7) - 1) << 5;
        } else {
            *(u16 *)((u8 *)spr + 0x1A) &= ~2;
            *(u16 *)((u8 *)spr + 0x20) &= ~2;
        }
        *(s32 *)((u8 *)spr + 0x1C) = *(s32 *)(obj + 0x74);
        modelDrawSwirling(spr, D_8007EE0C);
    }
}

void programStart(void) {
    Resource *e;
    Particle *t;
    s32 i;

    D_801C8E2C = 0;
    e = 0;
    while ((e = resourceFindNext(e, 0x13, 0)) != 0) {
        D_801C8EA4 = resourceData(e);
        D_801C8EA4->h12 = 1;
        D_801C8EA4->h1C = 0x64;
    }
    while ((e = resourceFindNext(e, 0xA, 0x7261656E)) != 0) {
        t = 0;
        while ((t = genNextParticle(t, e)) != 0) {
            if ((t->res->flags & 0x3F) == 0xE) {
                taskSetDraw(t, particleDrawSwirling);
            }
        }
    }
    while ((e = resourceFindNext(e, 0xA, 0x726166)) != 0) {
        t = 0;
        while ((t = genNextParticle(t, e)) != 0) {
            if ((t->res->flags & 0x3F) == 0xE) {
                taskSetDraw(t, particleDrawSwirling);
            }
        }
    }
    i = 0;
    while ((D_801C8E9C = lookupTarget(i)) != 0) {
        D_801C8E9C = lookupTarget(i);
        actorSetFlags(D_801C8E9C->actor, ACTOR_HIDDEN);
        i++;
    }
    toolsAddCommands(D_801C8DCC);
    effectScriptStart();
}

void programFrame(void) {
    s32 i;
    s32 o;
    s32 dt;

    D_801C8E2C += dt = D_1F800010;
    if (D_801C8E44 != 0) {
        D_801C8E3C += dt;
    }
    if (D_801C8E48 != 0) {
        D_801C8E40 += dt;
    }
    D_801C8E38 += dt;
    SetRotMatrix(D_8007ED6C);
    SetTransMatrix(D_8007ED6C);
    swirlGroundDraw(D_801C8EA4, (s32)D_8007EE0C + 0x640);
    D_801C8E9C = lookupTarget(0);
    if (D_801C8E9C->h18 & 0x8000) {
        i = 0;
        for (;;) {
            o = (s32)lookupTarget(i);
            D_801C8E9C = (BattleChar *)o;
            if (o == 0) {
                break;
            }
        o = *(s32 *)o;
        actorClearFlags((Actor *)o, ACTOR_HIDDEN);
            i++;
        D_800A1274 = D_8007ED6C;
        actorSetMotionSpeed((Actor *)o, (D_1F800010 << 22) >> 16);
        actorUpdateMotion((Actor *)o);
        D_800A1258 = 0;
        actorDrawSkinned((Actor *)o, D_8007EE0C);
        actorSetFlags((Actor *)o, ACTOR_HIDDEN);
        }
    } else {
        i = 0;
        for (;;) {
            o = (s32)lookupChar(i);
            D_801C8E9C = (BattleChar *)o;
            if (o == 0) {
                break;
            }
            if (!(((BattleChar *)o)->h18 & 0x8000) && !((((BattleChar *)o)->w14 >> 8) & 1)) {
        o = *(s32 *)o;
        actorClearFlags((Actor *)o, ACTOR_HIDDEN);
        D_800A1274 = D_8007ED6C;
        actorSetMotionSpeed((Actor *)o, (D_1F800010 << 22) >> 16);
        actorUpdateMotion((Actor *)o);
        D_800A1258 = 0;
        actorDrawSkinned((Actor *)o, D_8007EE0C);
        actorSetFlags((Actor *)o, ACTOR_HIDDEN);
            }
            i++;
        }
    }
    if (D_8006B3F4 != 0) {
        dbgPrintf(D_801C8DA4, D_801C8E38);
    }
}

void programEnd(void) {
    s32 i = 0;
    S65B8 *p;
    D_801C8EA4->h12 = 0;
    while ((p = (S65B8 *)(D_801C8E9C = lookupChar(i))) != 0) {
        if (p->b == 0) {
            actorClearFlags(p->x0, ACTOR_HIDDEN);
        }
        i++;
    }
    toolsRemoveCommands(D_801C8DCC);
}

void swirlVertex(SVECTOR *o, SVECTOR *v, s32 t) {
    SVECTOR d;
    VECTOR e;
    s32 k, n;

    n = SquareRoot0(v->vx * v->vx + v->vy * v->vy + v->vz * v->vz);
    d.vx = -v->vx;
    d.vy = -0xC8 - v->vy;
    d.vz = -v->vz;
    k = t - (n >> D_801C8E50);
    if (k < 0) {
        k = 0;
    }
    if (k <= D_801C8E54) {
        e.vx = v->vx + d.vx / D_801C8E54 * k;
        e.vy = v->vy + d.vy / D_801C8E54 * k;
        e.vz = v->vz + d.vz / D_801C8E54 * k;
        o->vx = (e.vz * rsin(k << D_801C8E4C) >> 12) + (e.vx * rcos(k << D_801C8E4C) >> 12);
        o->vy = e.vy;
        o->vz = (e.vz * rcos(k << D_801C8E4C) >> 12) - (e.vx * rsin(k << D_801C8E4C) >> 12);
    } else {
        o->vx = 0;
        o->vy = -0xC8;
        o->vz = 0;
    }
}

void swirlGroundVertex(SVECTOR *o, SVECTOR *v, s32 t) {
    SVECTOR d;
    VECTOR e;
    s32 k, n;

    n = SquareRoot0(v->vx * v->vx + v->vy * v->vy + v->vz * v->vz);
    d.vx = -v->vx;
    d.vy = -0xC8 - v->vy;
    d.vz = -v->vz;
    k = t - (n >> D_801C8E5C);
    if (k < 0) {
        k = 0;
    }
    if (k <= D_801C8E60) {
        e.vx = v->vx + d.vx / D_801C8E60 * k;
        e.vy = v->vy + d.vy / D_801C8E60 * k;
        e.vz = v->vz + d.vz / D_801C8E60 * k;
        o->vx = (e.vz * rsin(k << D_801C8E58) >> 12) + (e.vx * rcos(k << D_801C8E58) >> 12);
        o->vy = e.vy;
        o->vz = (e.vz * rcos(k << D_801C8E58) >> 12) - (e.vx * rsin(k << D_801C8E58) >> 12);
    } else {
        o->vx = 0;
        o->vy = -0xC8;
        o->vz = 0;
    }
}

#define gte_rtv0() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 3, 0")

#define gte_stlv_sv(r0) __asm__ volatile ("mfc2 $12, $25; mfc2 $13, $26; mfc2 $14, $27; sh $12, 0(%0); sh $13, 2(%0); sh $14, 4(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")

#define gte_rt() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 0, 0")

#define gte_SetRotMatrix(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")

#define gte_SetTransMatrix(r0) __asm__ volatile ("lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" : : "r"(r0) : "$12", "$13", "$14")

void actorSkinWeighted(Actor *md, SVECTOR *out, CVECTOR *no) {
    SVECTOR pad;
    CVECTOR c;
    SVECTOR v, a, b;
    s32 pad2[4];
    MATRIX m0, m1;
    s32 *q = md->model->meshes;
    s32 n = *q++;
    Bone *bn = md->bones;
    s32 *s, *e;
    CVECTOR *nrm;
    SVECTOR *vt;
    s32 cnt, k, k2, w, w2, h1, h2;
    MATRIX *m;

    while (--n != -1) {
        e = (s32 *)*q++;
        nrm = (CVECTOR *)e[2];
        cnt = e[3];
        vt = (SVECTOR *)e[4];
        s = e + 5;
        while (--cnt != -1) {
            k = *s++;
            m = &bn[k >> 16].world;
            k &= 0xFFFF;
            SetRotMatrix(m);
            SetTransMatrix(m);
            do {
            c = *nrm;
            v.vx = (s8)c.r << 5;
            v.vy = (s8)c.g << 5;
            v.vz = (s8)c.b << 5;
            gte_ldv0(&v);
            gte_rtv0();
            gte_stlv_sv(&v);
            nrm++;
            c.r = (u16)v.vx >> 5;
            c.g = (u16)v.vy >> 5;
            c.b = (u16)v.vz >> 5;
            *no++ = c;
            gte_ldv0(vt);
            gte_rt();
            vt++;
            gte_stlv_sv(out);
            swirlVertex(out, out, D_801C8E3C);
            out++;
            } while (--k != 0);
        }
        cnt = *s++;
        vt = (SVECTOR *)*s++;
        while (--cnt != -1) {
            k2 = *s++;
            w = *s++;
            w2 = *s++;
            h1 = w >> 16;
            w &= 0xFFFF;
            h2 = w2 >> 16;
            w2 &= 0xFFFF;
            m0 = bn[w2].world;
            m1 = bn[w].world;
            do {
            gte_SetRotMatrix(&m0);
            gte_SetTransMatrix(&m0);
            c = *nrm;
            v.vx = (s8)c.r << 5;
            v.vy = (s8)c.g << 5;
            v.vz = (s8)c.b << 5;
            gte_ldv0(&v);
            gte_rtv0();
            gte_stlv_sv(&v);
            nrm += 2;
            c.r = (u16)v.vx >> 5;
            c.g = (u16)v.vy >> 5;
            c.b = (u16)v.vz >> 5;
            *no++ = c;
            gte_ldv0(vt);
            gte_rt();
            vt++;
            gte_stlv_sv(&a);
            gte_SetRotMatrix(&m1);
            gte_SetTransMatrix(&m1);
            gte_ldv0(vt);
            gte_rt();
            vt++;
            gte_stlv_sv(&b);
            LoadAverageShort12(&a, &b, h2, h1, out);
            swirlVertex(out, out, D_801C8E3C);
            out++;
            } while (--k2 != 0);
        }
    }
}

void actorDrawSkinned(Actor *arg0, u32 *arg1) {
    SVECTOR *temp_s0;
    s32 temp_s1;

    temp_s0 = D_800A123C;
    temp_s1 = (s32)D_800A1240;
    actorBoneMatrices(arg0);
    actorWorldMatrices(arg0);
    actorSkinWeighted(arg0, temp_s0, (CVECTOR *)temp_s1);
    SetRotMatrix(D_800A1274);
    SetTransMatrix(D_800A1274);
    if (D_8006B30C == 0) {
        actorDrawMeshes(arg0, arg1);
        return;
    }
    fighterDrawParts((s32)arg0, (s32)arg1);
}

void modelDrawSwirling(Md *o, u32 *a) {
    SVECTOR *old = o->w4;
    SVECTOR *buf = memAlloc(0x3E80, 1, 6);
    SVECTOR pad;
    MATRIX m0, m1;
    MATRIX m2 = D_801C8DAC;
    SVECTOR v, pad2;
    SVECTOR *s, *d;
    s32 n;

    ReadRotMatrix(&m0);
    matrixInverse(D_8007ED6C, &m1);
    m1.t[0] = 0;
    m1.t[1] = 0;
    m1.t[2] = 0;
    m2.t[0] = -D_8007ED6C->t[0];
    m2.t[1] = -D_8007ED6C->t[1];
    m2.t[2] = -D_8007ED6C->t[2];
    CompMatrix(&m1, &m2, &m1);
    CompMatrix(&m1, &m0, &m0);
    SetRotMatrix(&m0);
    SetTransMatrix(&m0);
    d = buf;
    s = old;
    for (n = o->h14; n != 0; n--) {
        gte_ldv0(s);
        gte_rt();
        gte_stlv_sv(&v);
        swirlGroundVertex(d, &v, D_801C8E40);
        s++;
        d++;
    }
    o->w4 = buf;
    SetRotMatrix(D_8007ED6C);
    SetTransMatrix(D_8007ED6C);
    if (D_8006B30C == 0) {
        modelDrawNormal((Model *)o, a);
    } else {
        modelDrawFog(o, (s32)a);
    }
    o->w4 = old;
    memFree(buf);
}

void swirlGroundDraw(Dw *p, s32 ot) {
    SVECTOR z;
    CVECTOR c;

    memset(&z, 0, 8);
    D_801C8EB0 = 0;
    D_801C8EAE = p->h12 & 2;
    c.r = p->b16;
    c.g = p->b15;
    c.b = p->b14;
    D_801C8EAC = 0x64;
    D_801C8EB4 = *(s32 *)&c;
    if (D_8006B30C == 0) {
        swirlGroundDrawFT3(p->w0, p->h10, p->w4, (s32 *)ot);
        swirlGroundDrawCells(p->w8, (s32 *)ot, &z);
        swirlGroundDrawGT3(p->w0, p->h1E, p->w20, (s32 *)ot);
    } else {
        swirlGroundDrawFogFT3(p->w0, p->h10, p->w4, (s32 *)ot);
        swirlGroundDrawFogCells(p->w8, (s32 *)ot, &z);
        swirlGroundDrawFogGT3(p->w0, p->h1E, p->w20, (s32 *)ot);
    }
}

#define gte_stflg(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")

#define gte_nclip() __asm__ volatile ("nop; nop; nclip")

#define gte_stopz(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")

#define gte_stsxy3_g3(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 16(%0); swc2 $14, 24(%0)" : : "r"(r0) : "memory")

#define gte_avsz3() __asm__ volatile ("nop; nop; avsz3")

#define gte_stotz(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")

void swirlGroundDrawFT3(SVECTOR *vt, u16 cnt, Fc *f, s32 *ot) {
    s32 *a;
    CVECTOR c;
    SVECTOR v0, v1, v2;
    s32 pad[12];
    s32 flg, otz, dp;
    Pk *p = (Pk *)D_1F800014;
    s16 ofs = (u16)D_801C8EAC;
    u16 semi = (u16)D_801C8EAE;
    u16 abr = (u16)D_801C8EB0;
    u32 col = D_801C8EB4;
    s32 n = cnt;

    for (; n != 0; n--, f++) {
        v0 = vt[f->i1];
        v1 = vt[f->i2];
        v2 = vt[f->i0];
        swirlGroundVertex(&v0, &v0, D_801C8E40);
        swirlGroundVertex(&v1, &v1, D_801C8E40);
        swirlGroundVertex(&v2, &v2, D_801C8E40);
        gte_ldv3(&v0, &v1, &v2);
        gte_rtpt();
        gte_stflg(&flg);
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0) continue;
        if (flg < 0) continue;
        gte_stsxy3_g3(p);
        gte_avsz3();
        ((u8 *)p)[3] = 7;
        gte_stotz(&otz);
        otz >>= D_800A1204;
        if (otz >> (0xE - D_800A1204)) continue;
        *(s32 *)&p->uv0 = f->uv0;
        *(s32 *)&p->uv1 = f->uv1;
        p->uv2 = f->uv2;
        c.r = (((col >> 16) & 0xFF) * f->c.r) >> 7;
        c.g = (((col >> 8) & 0xFF) * f->c.g) >> 7;
        c.b = ((col & 0xFF) * f->c.b) >> 7;
        p->c0 = c;
        ((u8 *)p)[3] = 7;
        p->c0.cd = 0x24;
        if (semi) {
            SetSemiTrans(p, 1);
        }
        p->tpage &= 0xFF9F; p->tpage |= abr;
        p->tag = ((ot + otz)[ofs] & 0xFFFFFF) | 0x7000000;
        (ot + otz)[ofs] = (u32)p & 0xFFFFFF;
        p++;
    }
    D_1F800014 = (u8 *)p;
}

#define gte_stdp(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")

void swirlGroundDrawFogGT3(SVECTOR *vt, u16 cnt, Fc2 *f, s32 *ot) {
    CVECTOR c0, c1, c2;
    SVECTOR v0, v1, v2;
    s32 pad[12];
    u32 t;
    s32 flg, otz, dp;
    Pk2 *p = (Pk2 *)D_1F800014;
    s16 ofs = (u16)D_801C8EAC;
    u16 semi = (u16)D_801C8EAE;
    u16 abr = (u16)D_801C8EB0;
    u32 col = D_801C8EB4;
    s32 n = cnt;

    for (; n != 0; n--, f++) {
        v0 = vt[f->i1];
        v1 = vt[f->i2];
        v2 = vt[f->i0];
        swirlGroundVertex(&v0, &v0, D_801C8E40);
        swirlGroundVertex(&v1, &v1, D_801C8E40);
        swirlGroundVertex(&v2, &v2, D_801C8E40);
        gte_ldv3(&v0, &v1, &v2);
        gte_rtpt();
        gte_stflg(&flg);
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0) continue;
        if (flg < 0) continue;
        gte_stsxy3_gt3(p);
        gte_avsz3();
        p->len = 7;
        gte_stotz(&otz);
        otz >>= D_800A1204;
        if (otz >> (0xE - D_800A1204)) continue;
        *(s32 *)&p->uv0 = f->uv0;
        *(s32 *)&p->uv1 = f->uv1;
        *(u16 *)&p->uv2 = f->uv2;
        c0.r = (((col >> 16) & 0xFF) * f->c0.r) >> 7;
        c0.g = (((col >> 8) & 0xFF) * f->c0.g) >> 7;
        c0.b = ((col & 0xFF) * f->c0.b) >> 7;
        c1.r = (((col >> 16) & 0xFF) * f->c1.r) >> 7;
        c1.g = (((col >> 8) & 0xFF) * f->c1.g) >> 7;
        c1.b = ((col & 0xFF) * f->c1.b) >> 7;
        c2.r = (((col >> 16) & 0xFF) * f->c2.r) >> 7;
        c2.g = (((col >> 8) & 0xFF) * f->c2.g) >> 7;
        c2.b = ((col & 0xFF) * f->c2.b) >> 7;
        gte_stdp(&dp);
        DpqColor(&c0, dp, &p->c0);
        DpqColor(&c1, dp, &p->c1);
        DpqColor(&c2, dp, &p->c2);
        p->len = 9;
        p->c0.cd = 0x34;
        AddPrim(ot + otz + ofs, p);
        if (semi) {
            SetSemiTrans(p, 1);
        }
        p->tpage &= 0xFF9F; p->tpage |= abr;
        p++;
    }
    D_1F800014 = (u8 *)p;
}

void swirlGroundDrawFogFT3(SVECTOR *vt, u16 cnt, Fc *f, s32 *ot) {
    CVECTOR c;
    SVECTOR v0, v1, v2;
    s32 pad[12];

    s32 flg, otz, dp;
    Pk3 *p = (Pk3 *)D_1F800014;
    s16 ofs = (u16)D_801C8EAC;
    u16 semi = (u16)D_801C8EAE;
    u16 abr = (u16)D_801C8EB0;
    u32 col = D_801C8EB4;
    s32 n = cnt;
    s32 y;

    for (; n != 0; n--, f++) {
        v0 = vt[f->i1];
        v1 = vt[f->i2];
        v2 = vt[f->i0];
        swirlGroundVertex(&v0, &v0, D_801C8E40);
        swirlGroundVertex(&v1, &v1, D_801C8E40);
        swirlGroundVertex(&v2, &v2, D_801C8E40);
        gte_ldv3(&v0, &v1, &v2);
        gte_rtpt();
        gte_stflg(&flg);
        __asm__ ("" : : "g"(y)); /* FAKE: unused stack slot */
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0) continue;
        if (flg < 0) continue;
        gte_stsxy3_gt3(p);
        gte_avsz3();
        p->len = 7;
        gte_stotz(&otz);
        otz >>= D_800A1204;
        if (otz >> (0xE - D_800A1204)) continue;
        c.r = (((col >> 16) & 0xFF) * f->c.r) >> 7;
        c.g = (((col >> 8) & 0xFF) * f->c.g) >> 7;
        c.b = ((col & 0xFF) * f->c.b) >> 7;
        gte_stdp(&dp);
        DpqColor(&c, dp, &p->c0);
        DpqColor(&c, dp, &p->c1);
        DpqColor(&c, dp, &p->c2);
        *(s32 *)&p->uv0 = f->uv0;
        *(s32 *)&p->uv1 = f->uv1;
        *(u16 *)&p->uv2 = f->uv2;
        p->len = 9;
        p->c0.cd = 0x34;
        AddPrim(ot + otz + ofs, p);
        if (semi) {
            SetSemiTrans(p, 1);
        }
        p->tpage &= 0xFF9F; p->tpage |= abr;
        p++;
    }
    D_1F800014 = (u8 *)p;
}

void swirlGroundDrawGT3(SVECTOR *vt, u16 cnt, Fc2 *f, s32 *ot) {
    CVECTOR c0, c1, c2;
    SVECTOR v0, v1, v2;
    s32 pad[12];
    u32 t;
    s32 flg, otz, dp;
    Pk4 *p = (Pk4 *)D_1F800014;
    s16 ofs = (u16)D_801C8EAC;
    u16 semi = (u16)D_801C8EAE;
    u16 abr = (u16)D_801C8EB0;
    u32 col = D_801C8EB4;
    s32 n = cnt;

    for (; n != 0; n--, f++) {
        v0 = vt[f->i1];
        v1 = vt[f->i2];
        v2 = vt[f->i0];
        swirlGroundVertex(&v0, &v0, D_801C8E40);
        swirlGroundVertex(&v1, &v1, D_801C8E40);
        swirlGroundVertex(&v2, &v2, D_801C8E40);
        gte_ldv3(&v0, &v1, &v2);
        gte_rtpt();
        gte_stflg(&flg);
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0) continue;
        if (flg < 0) continue;
        gte_stsxy3_gt3(p);
        gte_avsz3();
        p->len = 7;
        gte_stotz(&otz);
        otz >>= D_800A1204;
        if (otz >> (0xE - D_800A1204)) continue;
        *(s32 *)&p->uv0 = f->uv0;
        *(s32 *)&p->uv1 = f->uv1;
        *(u16 *)&p->uv2 = f->uv2;
        c0.r = (((col >> 16) & 0xFF) * f->c0.r) >> 7;
        c0.g = (((col >> 8) & 0xFF) * f->c0.g) >> 7;
        c0.b = ((col & 0xFF) * f->c0.b) >> 7;
        c1.r = (((col >> 16) & 0xFF) * f->c1.r) >> 7;
        c1.g = (((col >> 8) & 0xFF) * f->c1.g) >> 7;
        c1.b = ((col & 0xFF) * f->c1.b) >> 7;
        c2.r = (((col >> 16) & 0xFF) * f->c2.r) >> 7;
        c2.g = (((col >> 8) & 0xFF) * f->c2.g) >> 7;
        c2.b = ((col & 0xFF) * f->c2.b) >> 7;
        p->c0 = c0;
        p->c1 = c1;
        p->c2 = c2;
        p->len = 9;
        p->c0.cd = 0x34;
        AddPrim(ot + otz + ofs, p);
        if (semi) {
            SetSemiTrans(p, 1);
        }
        p->tpage &= 0xFF9F; p->tpage |= abr;
        p++;
    }
    D_1F800014 = (u8 *)p;
}

#define gte_stsxy3(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")

void swirlGroundDrawCells(Fc3 *fc, s32 *ot, SVECTOR *r) {
    SVECTOR v0, v1, v2, v3;
    CVECTOR c0, c1, c2, c3;
    s32 flg, otz;
    s32 x, y;
    s32 i = 0;
    s16 ofs = (u16)D_801C8EAC;
    u16 semi = (u16)D_801C8EAE;
    u16 abr = (u16)D_801C8EB0;
    u32 col = D_801C8EB4;
    Pk5 *p = (Pk5 *)D_1F800014;
    Fc3 *f;

    y = 0x1400;
    while (y > -0x1400) {
    x = -0x1400;
    
    do {
        if (x >= r->vx && x < r->vz && y <= r->vy && y > r->pad) goto skip;
        v0.vx = x;
        v0.vz = y;
        v1.vx = x + 0x400;
        v1.vz = y;
        v2.vx = x;
        v2.vz = y - 0x400;
        v3.vx = x + 0x400;
        v3.vz = y - 0x400;
        v0.vy = 0;
        v1.vy = 0;
        v2.vy = 0;
        v3.vy = 0;
        swirlGroundVertex(&v0, &v0, D_801C8E40);
        swirlGroundVertex(&v1, &v1, D_801C8E40);
        swirlGroundVertex(&v2, &v2, D_801C8E40);
        swirlGroundVertex(&v3, &v3, D_801C8E40);
        gte_ldv3(&v0, &v1, &v2);
        gte_rtpt();
        gte_stflg(&flg);
        if (flg < 0) goto skip;
        gte_stsxy3(&p->x0, &p->x1, &p->x2);
        gte_ldv0(&v3);
        gte_rtps();
        gte_stsxy(&p->x3);
        if (p->x0 < 0 && p->x1 < 0 && p->x2 < 0 && p->x3 < 0) goto skip;
        if (p->y0 < 0 && p->y1 < 0 && p->y2 < 0 && p->y3 < 0) goto skip;
        gte_avsz3();
        gte_stotz(&otz);
        otz >>= D_800A1204;
        if (otz >> (0xE - D_800A1204)) goto skip;
        f = &fc[i];
        *(s32 *)&p->uv0 = *(s32 *)&f->uv0;
        *(s32 *)&p->uv1 = *(s32 *)&f->uv1;
        p->uv2 = f->uv2;
        p->uv3 = f->uv3;
        c0.r = (((col >> 16) & 0xFF) * f->c0.r) >> 7;
        c0.g = (((col >> 8) & 0xFF) * f->c0.g) >> 7;
        c0.b = ((col & 0xFF) * f->c0.b) >> 7;
        c1.r = (((col >> 16) & 0xFF) * f->c1.r) >> 7;
        c1.g = (((col >> 8) & 0xFF) * f->c1.g) >> 7;
        c1.b = ((col & 0xFF) * f->c1.b) >> 7;
        c2.r = (((col >> 16) & 0xFF) * f->c2.r) >> 7;
        c2.g = (((col >> 8) & 0xFF) * f->c2.g) >> 7;
        c2.b = ((col & 0xFF) * f->c2.b) >> 7;
        c3.r = (((col >> 16) & 0xFF) * f->c3.r) >> 7;
        c3.g = (((col >> 8) & 0xFF) * f->c3.g) >> 7;
        c3.b = ((col & 0xFF) * f->c3.b) >> 7;
        p->c0 = c0;
        p->c1 = c1;
        p->c2 = c2;
        p->c3 = c3;
        p->len = 0xC;
        p->c0.cd = 0x3C;
        AddPrim(ot + otz + ofs, p);
        if (semi) {
            SetSemiTrans(p, 1);
        }
        p->tpage &= 0xFF9F; p->tpage |= abr;
        p++;
    skip:
    x += 0x400;
    i++;
    } while (x < 0x1400);
    y -= 0x400;
    }
    {
    u8 **pp = &D_1F800014;
    __asm__ (""); /* FAKE: keeps the address load apart from the store */
    *pp = (u8 *)p;
    }
}

void swirlGroundDrawFogCells(Fc3 *fc, s32 *ot, SVECTOR *r) {
    SVECTOR v0, v1, v2, v3;
    CVECTOR c0, c1, c2, c3;
    s32 flg, dp0, dp1, dp2, otz, dp3;
    s32 x, y;
    s32 i = 0;
    s16 ofs = (u16)D_801C8EAC;
    u16 semi = (u16)D_801C8EAE;
    u16 abr = (u16)D_801C8EB0;
    u32 col = D_801C8EB4;
    Pk6 *p = (Pk6 *)D_1F800014;
    Fc3 *f;
    v0.vy = 0;
    v1.vy = 0;
    v2.vy = 0;
    v3.vy = 0;

    y = 0x1400;
    while (y > -0x1400) {
    x = -0x1400;
    
    do {
        if (x >= r->vx && x < r->vz && y <= r->vy && y > r->pad) goto skip;
        v0.vx = x;
        v0.vz = y;
        v1.vx = x + 0x400;
        v1.vz = y;
        v2.vx = x;
        v2.vz = y - 0x400;
        v3.vx = x + 0x400;
        v3.vz = y - 0x400;
        v0.vy = 0;
        v1.vy = 0;
        v2.vy = 0;
        v3.vy = 0;
        swirlGroundVertex(&v0, &v0, D_801C8E40);
        swirlGroundVertex(&v1, &v1, D_801C8E40);
        swirlGroundVertex(&v2, &v2, D_801C8E40);
        swirlGroundVertex(&v3, &v3, D_801C8E40);
        gte_ldv0(&v0);
        gte_rtps();
        gte_stflg(&flg);
        if (flg & 0x80000000) goto skip;
        gte_stdp(&dp0);
        gte_ldv0(&v1);
        gte_rtps();
        gte_stflg(&flg);
        if (flg & 0x80000000) goto skip;
        gte_stdp(&dp1);
        gte_ldv0(&v2);
        gte_rtps();
        gte_stflg(&flg);
        if (flg & 0x80000000) goto skip;
        gte_stdp(&dp2);
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0) goto skip;
        gte_stsxy3(&p->x0, &p->x1, &p->x2);
        gte_ldv0(&v3);
        gte_rtps();
        gte_stdp(&dp3);
        gte_stsxy(&p->x3);
        if (p->x0 < 0 && p->x1 < 0 && p->x2 < 0 && p->x3 < 0) goto skip;
        if (p->y0 < 0 && p->y1 < 0 && p->y2 < 0 && p->y3 < 0) goto skip;
        gte_avsz3();
        gte_stotz(&otz);
        otz >>= D_800A1204;
        if (otz >> (0xE - D_800A1204)) goto skip;
        f = &fc[i];
        c0.r = (((col >> 16) & 0xFF) * f->c0.r) >> 7;
        c0.g = (((col >> 8) & 0xFF) * f->c0.g) >> 7;
        c0.b = ((col & 0xFF) * f->c0.b) >> 7;
        c1.r = (((col >> 16) & 0xFF) * f->c1.r) >> 7;
        c1.g = (((col >> 8) & 0xFF) * f->c1.g) >> 7;
        c1.b = ((col & 0xFF) * f->c1.b) >> 7;
        c2.r = (((col >> 16) & 0xFF) * f->c2.r) >> 7;
        c2.g = (((col >> 8) & 0xFF) * f->c2.g) >> 7;
        c2.b = ((col & 0xFF) * f->c2.b) >> 7;
        c3.r = (((col >> 16) & 0xFF) * f->c3.r) >> 7;
        c3.g = (((col >> 8) & 0xFF) * f->c3.g) >> 7;
        c3.b = ((col & 0xFF) * f->c3.b) >> 7;
        DpqColor(&c0, dp0, &p->c0);
        DpqColor(&c1, dp1, &p->c1);
        DpqColor(&c2, dp2, &p->c2);
        DpqColor(&c3, dp3, &p->c3);
        *(s32 *)&p->uv0 = *(s32 *)&f->uv0;
        *(s32 *)&p->uv1 = *(s32 *)&f->uv1;
        p->uv2 = f->uv2;
        p->uv3 = f->uv3;
        p->tpage = f->tpage;
        p->clut = f->clut;
        p->len = 0xC;
        p->c0.cd = 0x3C;
        AddPrim(ot + otz + ofs, p);
        if (semi) {
            SetSemiTrans(p, 1);
        }
        p->tpage &= 0xFF9F; p->tpage |= abr;
        p++;
    skip:
    x += 0x400;
    i++;
    } while (x < 0x1400);
    y -= 0x400;
    }
    {
    u8 **pp = &D_1F800014;
    { s32 fk; __asm__ ("" : : "g"(fk)); } /* FAKE: keeps the address load apart from the store */
    *pp = (u8 *)p;
    }
}
