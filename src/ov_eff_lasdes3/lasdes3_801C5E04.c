#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (D_801C8DFC, see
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
    s16 h0, h2, h4, h6, h8, hA;
    BattleChar *wC;
    s16 h10, h12, h14;
} S632C;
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
    SVECTOR v[4];
    u8 uv[8];
    u16 tpage, clut, clut2;
    u8 quad;
} Def;
typedef struct {
    u8 pad0[0x1C];
    Def *def;
    u8 pad20[0x54];
    u32 col;
    u8 pad78[0x6];
    s16 zofs;
} Obj;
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
} Ft3;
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
} Ft4;
typedef struct {
    u32 addr : 24;
    u32 len : 8;
} Tag;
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
    SVECTOR v[4];
    u8 u0, v0, u1, v1, u2, v2, u3, v3;
    u16 tpage, clut, clut2;
    u8 quad, used;
} Sh;
typedef struct {
    s32 x, y, z, wC, w10, w14, w18;
    Sh *w1C;
} Lo;
typedef struct {
    u32 w[10];
} G3;

extern u8 D_8006B3EE;
extern s32 D_800A1204;
extern s32 D_800A125C;
extern s32 D_801C8DF0;
extern s32 D_801C8DF4;
extern s32 D_801C8DF8;
extern u8 D_801C8DFC[];
extern u8 D_801C8EBC[];
extern s32 D_801C8F3C[];
extern u16 D_801C913C[];
void SetPolyFT3(void *);
Lo *particleMakeAll(s32);

void screenNegative(s32 arg0, EffectMsg *arg1);
void screenNegativeTask(s16 *a0);
void dissolveTask(S632C *a0);
void programStart(void);
void programFrame(void);
void paletteFadeTask(S632C *obj);
void programEnd(void);
void particleDrawTwice(Obj *obj);
void dissolveDraw(Actor *o, s32 near, s32 range, s32 yofs, s32 rate, s32 odds, s32 dz, s32 dx);

s32 programMain(s32 msg, EffectMsg *a) {
    s32 res;
    RECT r;
    BattleChar *o, *o2;
    Actor *q;
    S632C *t, *t2;

    switch (msg) {
    case EFC_KIE1_LIFE:
        D_801C8DF0 = a->h[4];
        break;
    case EFC_SHOW_ENVELOP:
        actorClearMeshFlags(lookupTarget(0)->actor, a->h[4], 1);
        break;
    case EFC_HIDE_ENVELOP:
        actorSetMeshFlags(lookupTarget(0)->actor, a->h[4], 1);
        break;
    case EFC_NEGAPOSI:
        screenNegative(0x101, a);
        break;
    case EFC_ENVMAP_FADEOUT:
        t = taskAllocMust(4, paletteFadeTask);
        t->h0 = 0;
        t->h2 = a->u[2];
        break;
    case EFC_ENVMAP_FADEOUT_RESET:
        r.x = 0;
        r.y = 0xEF;
        r.w = 0x100;
        r.h = 1;
        LoadImage(&r, D_801C8F3C);
        break;
    case EFC_TARGET_CRASH:
        o = lookupTarget(0);
        t2 = taskAllocMust(0x18, dissolveTask);
        t2->h0 = 0;
        t2->h2 = a->u[2];
        t2->wC = o;
        t2->h4 = a->h[4];
        t2->h6 = a->h[5];
        t2->h8 = a->h[6];
        t2->hA = a->b[14];
        t2->h10 = a->b[15];
        t2->h12 = a->h[8];
        t2->h14 = a->h[9];
        break;
    case 0x59:
        o2 = lookupTarget(a->h[5]);
        if (o2 != 0) {
            q = o2->actor;
            q->loop = a->h[6];
            q->h2A = *(s16 *)&a->b[14] + 0x40;
            actorStartMotion(o2->actor, a->h[4], 0x20);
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
        res = effectCommand(2, a);
        break;
    default:
        res = effectCommand(msg, a);
        break;
    }
    return res;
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

/* Dissolve a model over time. */
void dissolveTask(S632C *a0) {
    Actor *q = a0->wC->actor;
    s32 s;
    a0->h0 += D_1F800010;
    if (a0->h2 < a0->h0) {
        taskFree(a0);
    } else {
        s = a0->h4 * a0->h0 / a0->h2;
        actorUpdateMotion(q);
        actorBoneMatrices(q);
        actorWorldMatrices(q);
        dissolveDraw(q, s + a0->h6, a0->h6, a0->h8, a0->hA, a0->h10, a0->h12, a0->h14);
    }
}

/* Effect setup: loads the "kie0"/"kie1" resources and saves the palette row from VRAM. */
void programStart(void) {
    RECT rect;
    Resource *res;

    toolsAddCommands(D_801C8DFC);
    effectScriptStart();
    res = resourceFind(10, 0x3065696B);
    if (res != 0) {
        D_801C8DF4 = (s32)resourceData(res);
    }
    res = resourceFind(10, 0x3165696B);
    if (res != 0) {
        D_801C8DF8 = (s32)resourceData(res);
    }
    lookupTarget(0)->actor->h146 = 8;
    rect.x = 0;
    rect.y = 0xEF;
    rect.w = 0x100;
    rect.h = 1;
    StoreImage(&rect, D_801C8F3C);
}

void programFrame(void) {
}

#define gte_lddp_t(r0) __asm__ volatile ("addu $12, %0, $0; mtc2 $12, $8" : : "r"(r0) : "$12")

#define gte_ldlvl_t(r0) __asm__ volatile ("addu $12, %0, $0; lwc2 $9, 0($12); lwc2 $10, 4($12); lwc2 $11, 8($12)" : : "r"(r0) : "$12")

#define gte_gpf12() __asm__ volatile ("nop; nop; gpf 1")

#define gte_stlvl_t(r0) __asm__ volatile ("addu $12, %0, $0; swc2 $9, 0($12); swc2 $10, 4($12); swc2 $11, 8($12)" : : "r"(r0) : "$12", "memory")

/* Fades the 256-colour palette towards black as the timer runs out, then uploads it to VRAM. */
void paletteFadeTask(S632C *obj) {
    s32 c[3];
    RECT rect;
    s32 level;
    s16 t;
    u16 *src;
    u16 *dst;
    s32 i;

    t = obj->h0 += D_1F800010;
    if (obj->h2 < t) {
        level = 0;
        taskFree(obj);
    } else {
        level = 0x100 - (t << 8) / obj->h2;
    }
    src = (u16 *)D_801C8F3C;
    dst = D_801C913C;
    gte_lddp_t(level << 4);
    i = 0;
    do {
        c[0] = *src & 0x1F;
        c[1] = *src & 0x3E0;
        c[2] = *src & 0x7C00;
        gte_ldlvl_t(c);
        gte_gpf12();
        gte_stlvl_t(c);
        i++;
        src++;
        *dst++ = ((u16)c[0] & 0x1F) | ((u16)c[1] & 0x3E0) | ((u16)c[2] & 0x7C00) | 0x8000;
    } while (i != 0x100);
    rect.x = 0;
    rect.y = 0xEF;
    rect.w = 0x100;
    rect.h = 1;
    LoadImage(&rect, D_801C913C);
}

void programEnd(void) {
    toolsRemoveCommands(D_801C8DFC);
}

#define gte_ldv3_t(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12); lwc2 $2, 0($13); lwc2 $3, 4($13); lwc2 $4, 0($14); lwc2 $5, 4($14)" : : : "$12", "$13", "$14", "$15"); }

#define gte_ldv0_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12)" : : : "$12", "$13", "$14", "$15"); }

#define gte_stsxy3_t(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $12, 0($12); swc2 $13, 0($13); swc2 $14, 0($14)" : : : "$12", "$13", "$14", "$15", "memory"); }

#define gte_stsxy_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $14, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }

#define gte_stflg_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("cfc2 $13, $31; nop; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }

#define gte_stszotz_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("mfc2 $13, $19; nop; sra $13, $13, 2; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }

/* Draw one textured triangle or quad twice: additive first, then a subtractive copy with its own clut. */
void particleDrawTwice(Obj *obj) {
    s32 flag, otz;
    Def *def;
    u32 *ot;

    if ((u8)particleSetGte((Particle *)obj)) {
        return;
    }
    def = obj->def;
    if (def->quad) {
        Ft4 *p, *q;

        p = (Ft4 *)D_1F800014;
        D_1F800014 += sizeof(Ft4);
        if (D_1F80000C < D_1F800014) {
            D_1F800014 = (u8 *)p;
            return;
        }
        p->col = obj->col;
        SetPolyFT4(p);
        SetSemiTrans(p, 1);
        SetShadeTex(p, 0);
        p->clut = def->clut;
        p->tpage = def->tpage;
        p->u0 = def->uv[0];
        p->u1 = def->uv[2];
        p->u2 = def->uv[4];
        p->u3 = def->uv[6];
        p->v0 = def->uv[1];
        p->v1 = def->uv[3];
        p->v2 = def->uv[5];
        p->v3 = def->uv[7];
        gte_ldv3_t(&def->v[0], &def->v[1], &def->v[2]);
        gte_rtpt();
        gte_stsxy3_t(&p->x0, &p->x1, &p->x2);
        gte_ldv0_t(&def->v[3]);
        gte_rtps();
        gte_stsxy_t(&p->x3);
        gte_stflg_t(&flag);
        if (flag < 0) {
            D_1F800014 -= sizeof(Ft4);
            return;
        }
        p->tpage = (p->tpage & 0xFF9F) | 0x20;
        gte_stszotz_t(&otz);
        otz >>= D_8006B3EE;
        otz += obj->zofs;
        if (otz < 0) {
            otz = 0;
        }
        ((Tag *)p)->addr = ((Tag *)&D_8007EE0C[otz])->addr;
        ((Tag *)&D_8007EE0C[otz])->addr = (u32)p;
        q = (Ft4 *)D_1F800014;
        D_1F800014 += sizeof(Ft4);
        if (D_1F80000C < D_1F800014) {
            D_1F800014 = (u8 *)q;
            return;
        }
        *q = *p;
        q->tpage = (q->tpage & 0xFF9F) | 0x40;
        q->clut = def->clut2;
        AddPrim(&D_8007EE0C[otz], q);
    } else {
        Ft3 *p, *q;

        p = (Ft3 *)D_1F800014;
        D_1F800014 += sizeof(Ft3);
        if (D_1F80000C < D_1F800014) {
            D_1F800014 = (u8 *)p;
            return;
        }
        p->col = obj->col;
        SetPolyFT3(p);
        SetSemiTrans(p, 1);
        SetShadeTex(p, 0);
        p->clut = def->clut;
        p->tpage = def->tpage;
        p->u0 = def->uv[0];
        p->u1 = def->uv[2];
        p->u2 = def->uv[4];
        p->v0 = def->uv[1];
        p->v1 = def->uv[3];
        p->v2 = def->uv[5];
        p->tpage = (p->tpage & 0xFF9F) | 0x20;
        gte_ldv3_t(&def->v[0], &def->v[1], &def->v[2]);
        gte_rtpt();
        gte_stsxy3_t(&p->x0, &p->x1, &p->x2);
        gte_stflg_t(&flag);
        if (flag < 0) {
            D_1F800014 -= sizeof(Ft3);
            return;
        }
        gte_stszotz_t(&otz);
        otz >>= D_8006B3EE;
        otz += obj->zofs;
        if (otz < 0) {
            otz = 0;
        }
        ((Tag *)p)->addr = ((Tag *)&D_8007EE0C[otz])->addr;
        ((Tag *)&D_8007EE0C[otz])->addr = (u32)p;
        q = (Ft3 *)D_1F800014;
        D_1F800014 += sizeof(Ft3);
        if (D_1F80000C < D_1F800014) {
            D_1F800014 = (u8 *)q;
            return;
        }
        *q = *p;
        q->tpage = (q->tpage & 0xFF9F) | 0x40;
        q->clut = def->clut2;
        AddPrim(&D_8007EE0C[otz], q);
    }
}

#define gte_nclip() __asm__ volatile ("nop; nop; nclip")

#define gte_stopz_t(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $24, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }

#define gte_avsz4() __asm__ volatile ("nop; nop; avsz4")

/* Draw a model with every vertex shaded by its distance, and leave particles where it starts to fade. */
void dissolveDraw(Actor *o, s32 near, s32 range, s32 yofs, s32 rate, s32 odds, s32 dz, s32 dx) {
    SVECTOR buf[32];
    MATRIX m; /* not used in this version */
    VECTOR d, c, org, d2;
    u32 *hdr;
    s32 flg, opz;
    u32 otz;
    s32 opz2;
    s32 i;
    s32 tp, cl, num;
    Sh *pts;
    s32 cnt;
    u32 *p;
    u32 j;
    u8 semi;
    s32 n, r, k;
    SVECTOR *v0, *v1, *v2, *v3;
    Gt *pk, *pk2;
    s32 l;
    Lo *e;
    Sh *s, *h;
    F4_2 *pf;
    T3 *q3;
    T4 *q4;
    T5 *q5;

    pts = memAlloc(D_800A125C * 16, 1, 1);
    o->flags |= 1;
    actorTransformVerts(o, &D_800A123C);
    d.vx = o->pos.vx >> 12;
    d.vy = o->pos.vy >> 12;
    d.vz = o->pos.vz >> 12;
    c.vx = d.vx;
    c.vy = d.vy;
    c.vz = d.vz;
    org.vx = d.vx;
    org.vy = d.vy;
    org.vz = d.vz;
    c.vy += yofs;
    c.vx += dx;
    c.vz += dz;
    SetRotMatrix(D_8007ED6C);
    SetTransMatrix(D_8007ED6C);
    cnt = 0;
    num = *o->model->meshes;
    i = 0;
    if (num > 0) {
        do {
            semi = o->colors[i].cd & 2;
            tp = o->tpage;
            tp |= (o->colors[i].cd & 0xC) << 3;
            cl = o->clut;
            actorMeshPrims(o, i, &hdr);
            p = hdr + 1;
            for (j = 0; j < *hdr; j++) {
                n = *p >> 16;
                r = 0;
                switch (*p & 0xFF) {
                case 0x24: /* textured triangles */
                    p++;
                    q3 = (T3 *)*p++;
                    while (n-- > 0) {
                        pk = (void *)D_1F800014;
                        D_1F800014 += 0x28;
                        if (D_1F80000C < D_1F800014) {
                            D_1F800014 = (void *)pk;
                            pk = (void *)&D_801C8EBC;
                        }
                        SetPolyGT3(pk);
                        if (q3->i0 >= 0) {
                            v0 = &D_800A123C[(q3->i0 >> 1) / 8];
                        } else {
                            v0 = &buf[(r + (q3->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q3->i1 >= 0) {
                            v1 = &D_800A123C[(q3->i1 >> 1) / 8];
                        } else {
                            v1 = &buf[(r + (q3->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q3->i2 >= 0) {
                            v2 = &D_800A123C[q3->i2 / 8];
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
                            otz >>= D_800A1204;
                            d.vx = v0->vx - c.vx;
                            d.vy = v0->vy - c.vy;
                            d.vz = v0->vz - c.vz;
                            Square0(&d, &d);
                            k = SquareRoot0(d.vx + d.vy + d.vz) - near;
                            if (k < 0) {
                                k += range;
                                if (k < 0) {
                                    k = 0;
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
                                if (k < 0) {
                                    k = 0;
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
                                if (k < 0) {
                                    k = 0;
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
                            if (pk->r0 != 0 || pk->r1 != 0 || pk->r2 != 0) {
                                if (pk->r0 == 0x80 && pk->r1 == 0x80 && pk->r2 == 0x80) {
                                    if (semi != 0) {
                                        SetSemiTrans(pk, 1);
                                    }
                                    if (pk != (void *)&D_801C8EBC) {
                                        AddPrim(&D_8007EE0C[otz], pk);
                                    }
                                } else {
                                    SetSemiTrans(pk, 1);
                                    pk2 = (void *)D_1F800014;
                                    D_1F800014 += 0x34;
                                    if (D_1F80000C < D_1F800014) {
                                        D_1F800014 = (void *)pk2;
                                        pk2 = (void *)&D_801C8EBC;
                                    }
                                    *(G3 *)pk2 = *(G3 *)pk;
                                    pk2->tpage = (pk2->tpage & 0xFF9F) | 0x40;
                                    pk2->clut = o->whiteClut;
                                    if (pk != (void *)&D_801C8EBC) {
                                        AddPrim(&D_8007EE0C[otz], pk);
                                    }
                                    if (pk2 != (void *)&D_801C8EBC) {
                                        AddPrim(&D_8007EE0C[otz], pk2);
                                    }
                                    if (pk->r0 < 0x40) {
                                        do { /* FAKE: the loop depth decides two registers */
                                            Sh *h = &pts[cnt++];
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
                                            h->tpage = pk->tpage;
                                            h->clut = pk->clut;
                                            h->clut2 = o->whiteClut;
                                            h->u0 = q3->u0;
                                            h->u1 = q3->u1;
                                            h->u2 = q3->u2;
                                            h->v0 = q3->v0;
                                            h->v1 = q3->v1;
                                            h->v2 = q3->v2;
                                            h->used = 0;
                                        } while (0);
                                    }
                                }
                            }
                        }
                        q3++;
                    }
                    break;
                case 0x20: /* flat triangles */
                    p++;
                    q4 = (T4 *)*p++;
                    while (n-- > 0) {
                        pf = (void *)D_1F800014;
                        D_1F800014 += 0x14;
                        if (D_1F80000C < D_1F800014) {
                            D_1F800014 = (void *)pf;
                            pf = (void *)&D_801C8EBC;
                        }
                        SetPolyF3(pf);
                        SetSemiTrans(pf, 0);
                        SetShadeTex(pf, 1);
                        if (q4->i0 >= 0) {
                            v0 = &D_800A123C[q4->i0 / 8];
                        } else {
                            v0 = &buf[(r + (q4->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i1 >= 0) {
                            v1 = &D_800A123C[q4->i1 / 8];
                        } else {
                            v1 = &buf[(r + (q4->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i2 >= 0) {
                            v2 = &D_800A123C[q4->i2 / 8];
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
                            otz >>= D_800A1204;
                            if (pf != (void *)&D_801C8EBC) {
                                AddPrim(&D_8007EE0C[otz], pf);
                            }
                        }
                        q4++;
                    }
                    break;
                case 0x28: /* flat quads */
                    p++;
                    q4 = (T4 *)*p++;
                    while (n-- > 0) {
                        if (q4->i0 >= 0) {
                            v0 = &D_800A123C[q4->i0 / 8];
                        } else {
                            v0 = &buf[(r + q4->i0 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i1 >= 0) {
                            v1 = &D_800A123C[q4->i1 / 8];
                        } else {
                            v1 = &buf[(r + q4->i1 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i2 >= 0) {
                            v2 = &D_800A123C[q4->i2 / 8];
                        } else {
                            v2 = &buf[(r + q4->i2 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q4->i3 >= 0) {
                            v3 = &D_800A123C[q4->i3 / 8];
                        } else {
                            v3 = &buf[(r + q4->i3 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        pf = (void *)D_1F800014;
                        D_1F800014 += 0x18;
                        if (D_1F80000C < D_1F800014) {
                            D_1F800014 = (void *)pf;
                            pf = (void *)&D_801C8EBC;
                        }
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
                            otz >>= D_800A1204;
                            if (pf != (void *)&D_801C8EBC) {
                                AddPrim(&D_8007EE0C[otz], pf);
                            }
                        }
                        q4++;
                    }
                    break;
                case 0x2C: /* textured quads */
                    p++;
                    q5 = (T5 *)*p++;
                    while (n-- > 0) {
                        if (q5->i0 >= 0) {
                            v0 = &D_800A123C[(q5->i0 >> 1) / 8];
                        } else {
                            v0 = &buf[(r + (q5->i0 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i1 >= 0) {
                            v1 = &D_800A123C[(q5->i1 >> 1) / 8];
                        } else {
                            v1 = &buf[(r + (q5->i1 >> 1) / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i2 >= 0) {
                            v2 = &D_800A123C[q5->i2 / 8];
                        } else {
                            v2 = &buf[(r + q5->i2 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        if (q5->i3 >= 0) {
                            v3 = &D_800A123C[q5->i3 / 8];
                        } else {
                            v3 = &buf[(r + q5->i3 / 8) & 0x1F];
                        }
                        r++;
                        r &= 0x1F;
                        pk = (void *)D_1F800014;
                        D_1F800014 += 0x34;
                        if (D_1F80000C < D_1F800014) {
                            D_1F800014 = (void *)pk;
                            pk = (void *)&D_801C8EBC;
                        }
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
                            otz >>= D_800A1204;
                            d2.vx = v0->vx - c.vx;
                            d2.vy = v0->vy - c.vy;
                            d2.vz = v0->vz - c.vz;
                            Square0(&d2, &d2);
                            k = SquareRoot0(d2.vx + d2.vy + d2.vz) - near;
                            if (k < 0) {
                                k += range;
                                if (k < 0) {
                                    k = 0;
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
                                if (k < 0) {
                                    k = 0;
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
                                if (k < 0) {
                                    k = 0;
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
                                if (k < 0) {
                                    k = 0;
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
                            if (pk->r0 != 0 || pk->r1 != 0 || pk->r2 != 0 || pk->r3 != 0) {
                                if (pk->r0 == 0x80 && pk->r1 == 0x80 && pk->r2 == 0x80 && pk->r3 == 0x80) {
                                    if (semi != 0) {
                                        SetSemiTrans(pk, 1);
                                    }
                                    if (pk != (void *)&D_801C8EBC) {
                                        AddPrim(&D_8007EE0C[otz], pk);
                                    }
                                } else {
                                    SetSemiTrans(pk, 1);
                                    pk2 = (void *)D_1F800014;
                                    D_1F800014 += 0x34;
                                    if (D_1F80000C < D_1F800014) {
                                        D_1F800014 = (void *)pk2;
                                        pk2 = (void *)&D_801C8EBC;
                                    }
                                    *pk2 = *pk;
                                    pk2->tpage = (pk2->tpage & 0xFF9F) | 0x40;
                                    pk2->clut = o->whiteClut;
                                    if (pk != (void *)&D_801C8EBC) {
                                        AddPrim(&D_8007EE0C[otz], pk);
                                    }
                                    if (pk2 != (void *)&D_801C8EBC) {
                                        AddPrim(&D_8007EE0C[otz], pk2);
                                    }
                                    if (pk->r0 < 0x40) {
                                        do { /* FAKE: the loop depth decides two registers */
                                            Sh *h = &pts[cnt++];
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
                                            h->tpage = pk->tpage;
                                            h->clut = pk->clut;
                                            h->clut2 = o->whiteClut;
                                            h->quad = 1;
                                            h->u0 = q5->u0;
                                            h->u1 = q5->u1;
                                            h->u2 = q5->u2;
                                            h->u3 = q5->u3;
                                            h->v0 = q5->v0;
                                            h->v1 = q5->v1;
                                            h->v2 = q5->v2;
                                            h->v3 = q5->v3;
                                            h->used = 0;
                                        } while (0);
                                    }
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
    if (D_1F800010 != 0 && D_801C8DF4 != 0) {
        for (l = 0; l != rate * D_1F800010; l++) {
            s32 n;
            n = rand() % cnt;
            if (cnt != 0) {
                s = &pts[n];
                if (s->used == 0) {
                    e = particleMakeAll(D_801C8DF4);
                    if (e != 0) {
                        s32 size;
                        Lo *e2;
                        size = ((u16 *)e)[-6] * 4 + (s32)D_1F800008 - (s32)e;
                        e2 = taskAlloc(size + sizeof(Sh), particleTask);
                        if (e2 == 0) {
                            taskFree(e);
                            break;
                        }
                        memcpy(e2, e, size);
                        taskFree(e);
                        e = e2;
                        e->w1C = (Sh *)((u8 *)e + size);
                        d2.vx = 0;
                        d2.vy = 0;
                        d2.vz = 0;
                        if (s->quad != 0) {
                            d2.vx += s->v[0].vx;
                            d2.vy += s->v[0].vy;
                            d2.vz += s->v[0].vz;
                            d2.vx += s->v[1].vx;
                            d2.vy += s->v[1].vy;
                            d2.vz += s->v[1].vz;
                            d2.vx += s->v[2].vx;
                            d2.vy += s->v[2].vy;
                            d2.vz += s->v[2].vz;
                            d2.vx += s->v[3].vx;
                            d2.vy += s->v[3].vy;
                            d2.vz += s->v[3].vz;
                            d2.vx /= 4;
                            d2.vy /= 4;
                            d2.vz /= 4;
                        } else {
                            d2.vx += s->v[0].vx;
                            d2.vy += s->v[0].vy;
                            d2.vz += s->v[0].vz;
                            d2.vx += s->v[1].vx;
                            d2.vy += s->v[1].vy;
                            d2.vz += s->v[1].vz;
                            d2.vx += s->v[2].vx;
                            d2.vy += s->v[2].vy;
                            d2.vz += s->v[2].vz;
                            d2.vx /= 3;
                            d2.vy /= 3;
                            d2.vz /= 3;
                        }
                        s->v[0].vx -= d2.vx;
                        s->v[0].vy -= d2.vy;
                        s->v[0].vz -= d2.vz;
                        s->v[1].vx -= d2.vx;
                        s->v[1].vy -= d2.vy;
                        s->v[1].vz -= d2.vz;
                        s->v[2].vx -= d2.vx;
                        s->v[2].vy -= d2.vy;
                        s->v[2].vz -= d2.vz;
                        s->v[3].vx -= d2.vx;
                        s->v[3].vy -= d2.vy;
                        s->v[3].vz -= d2.vz;
                        s->used = 1;
                        *e->w1C = *s;
                        e->x = d2.vx << 16;
                        e->y = d2.vy << 16;
                        e->z = d2.vz << 16;
                        e->w10 = (org.vx - d2.vx) << (16 - D_1F800000);
                        e->w18 = (org.vz - d2.vz) << (16 - D_1F800000);
                        e->w10 /= D_801C8DF0;
                        e->w18 /= D_801C8DF0;
                        taskSetDraw(e, particleDrawTwice);
                        if (D_801C8DF8 != 0 && rand() % (odds + 1) == 0) {
                            e = particleMakeAll(D_801C8DF8);
                            if (e != 0) {
                                e->x = d2.vx << 16;
                                e->y = d2.vy << 16;
                                e->z = d2.vz << 16;
                            }
                        }
                    }
                }
            }
        }
    }
    memFree(pts);
}
