#include "common.h"
#include "ov_battle/battle_800A3E3C.h"

typedef struct { s32 x, y, z, w; } V4_hA9DC;
typedef struct { s16 x, y, z, w; } Sv_hA9DC;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hA9DC;
extern void VectorNormal_hA9DC(V4_hA9DC *, V4_hA9DC *) asm("VectorNormal");
extern void Square0_hA9DC(V4_hA9DC *, V4_hA9DC *) asm("Square0");
extern s32 SquareRoot0_hA9DC(s32) asm("SquareRoot0");
extern int abs2_hA9DC(int) asm("abs2");
void func_800AA9DC(Sv_hA9DC *a, Sv_hA9DC *b, Sv_hA9DC *o) {
    V4_hA9DC d, e;
    s32 r;

    d.x = b->x - a->x;
    d.y = b->y - a->y;
    d.z = b->z - a->z;
    if ((__builtin_abs(d.x) > 0x4000) | (__builtin_abs(d.y) > 0x4000) | (__builtin_abs(d.z) > 0x4000)) {
        d.x = 0;
        d.y = 0x1000;
        d.z = 0;
    }
    VectorNormal_hA9DC(&d, &e);
    d.y = 0;
    Square0_hA9DC(&d, &d);
    r = SquareRoot0_hA9DC(d.x + d.z);
    if (e.y > 0) {
        if (r > 0x20) {
            r = b->y * r / (a->y - b->y);
            if (r > 0xC00) {
                r = 0xC00;
            }
        } else {
            r = 0;
        }
    } else {
        r = 0xC00;
    }
    o->x = b->x + (e.x * r >> 12);
    o->y = 0;
    o->z = b->z + (e.z * r >> 12);
}

#define gte_ldv3_hAB98(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_hAB98() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_hAB98(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_stsxy3_hAB98(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_stsz3_hAB98(r0, r1, r2) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 0(%1); swc2 $19, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
typedef struct { u32 addr : 24, len : 8; } Tg_hAB98;
typedef struct { s16 x, y, z, w; } Sv_hAB98;
typedef struct { s32 x, y, z, w; } Vc_hAB98;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hAB98;
typedef struct { u8 r, g, b, c; } Col_hAB98;
#define addp_hAB98(ot, p) __asm__ volatile ("lw $12, 0(%0); lui $13, 0x0600; or $12, $12, $13; lui $13, 0x00FF; ori $13, $13, 0xFFFF; and $13, %1, $13; sw $13, 0(%0); sw $12, 0(%1)" : : "r"(ot), "r"(p) : "$12", "$13", "memory")
typedef struct { u8 p[0x50]; s32 w50; } O2_hAB98;
typedef struct { u8 p[0x88]; s32 w88; u8 q[0x28]; O2_hAB98 *wB4; } Ob_hAB98;
typedef struct { u32 tag; u32 c0; s32 x0; u32 c1; s32 x1; u32 c2; s32 x2; union { u32 tag; struct { u8 p[3], len; } s; } t; u32 code; } Pk_hAB98;
extern u8 *D_1F800014_hAB98 asm("D_1F800014");
extern u8 *D_1F80000C_hAB98 asm("D_1F80000C");
extern s32 D_800A1204_hAB98 asm("D_800A1204");
extern s32 D_800A32F0_hAB98 asm("D_800A32F0");
void func_800AAB98(Ob_hAB98 *ob, u32 *ot, Sv_hAB98 *vt, Sv_hAB98 *q) {
    Sv_hAB98 a, b;
    s32 w[16];
    s32 flg, z0, z1, z2;
    Pk_hAB98 *p = (Pk_hAB98 *)D_1F800014_hAB98;
    s32 sh = D_800A1204_hAB98;
    s32 lim = (1 << (0xE - sh)) - 1;
    s32 i, j, t, c, z, s, m;
    u32 *o;

    if ((u8 *)(p + 4) < D_1F80000C_hAB98) {
        i = (ob->w88 >> 12) + ob->wB4->w50;
        if (i < 0) {
            c = D_800A32F0_hAB98 - -i * D_800A32F0_hAB98 / 1024;
            if (c < 8) c = 8;
        } else {
            c = D_800A32F0_hAB98;
        }
        c |= (c << 16) | (c << 8);
        t = 0;
        for (i = 0; i < 5; i++) {
            s = 0x1000 - t;
            w[i * 3] = (s * s * 8) >> 12;
            w[i * 3 + 1] = ((s * t) >> 8) + 0x8000;
            w[i * 3 + 2] = (t * t * 8) >> 12;
            t += 0x400;
        }
        b.x = (q[0].x * w[0] + q[1].x * w[1] + q[2].x * w[2]) >> 16;
        b.y = 0;
        b.z = (q[0].z * w[0] + q[1].z * w[1] + q[2].z * w[2]) >> 16;
        for (j = 0; j < 4; j++) {
            a = b;
            b.x = (q[0].x * w[(j + 1) * 3] + q[1].x * w[(j + 1) * 3 + 1] + q[2].x * w[(j + 1) * 3 + 2]) >> 16;
            b.y = 0;
            b.z = (q[0].z * w[(j + 1) * 3] + q[1].z * w[(j + 1) * 3 + 1] + q[2].z * w[(j + 1) * 3 + 2]) >> 16;
            gte_ldv3_hAB98(vt, &a, &b);
            gte_rtpt_hAB98();
            gte_stflg_hAB98(&flg);
            if (flg < 0) continue;
            gte_stsxy3_hAB98(&p->x0, &p->x1, &p->x2);
            gte_stsz3_hAB98(&z0, &z1, &z2);
            m = z1;
            if (z0 < m) m = z0;
            z0 = m;
            z = z2;
            if (m < z) z = m;
            z >>= sh + 2;
            z += 0x19;
            if (z > lim) z = lim;
            o = &ot[z];
            p->c0 = c | 0x32000000;
            p->c1 = 0;
            p->c2 = 0;
            addp_hAB98(o, p);
            p->t.s.len = 1;
            p->code = 0xE1000240;
            ((Tg_hAB98 *)&p->t)->addr = ((Tg_hAB98 *)o)->addr;
            ((Tg_hAB98 *)o)->addr = (u32)&p->t;
            p++;
        }
        D_1F800014_hAB98 = (u8 *)p;
    }
}

#define gte_ldv3_hB030(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_hB030() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_hB030(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_stsxy0_hB030(r0) __asm__ volatile ("swc2 $12, 0(%0)" : : "r"(r0) : "memory")
#define gte_ldv0_hB030(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_hB030() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy3_hB030(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_avsz4_hB030() __asm__ volatile ("nop; nop; avsz4")
#define gte_stotz_hB030(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_hB030;
#define addp8_hB030(ot, p) __asm__ volatile ("lw $12, 0(%0); lui $13, 0x0800; or $12, $12, $13; lui $13, 0x00FF; ori $13, $13, 0xFFFF; and $13, %1, $13; sw $13, 0(%0); sw $12, 0(%1)" : : "r"(ot), "r"(p) : "$12", "$13", "memory")
#define addp6_hB030(ot, p) __asm__ volatile ("lw $12, 0(%0); lui $13, 0x0600; or $12, $12, $13; lui $13, 0x00FF; ori $13, $13, 0xFFFF; and $13, %1, $13; sw $13, 0(%0); sw $12, 0(%1)" : : "r"(ot), "r"(p) : "$12", "$13", "memory")
typedef struct { u32 addr : 24, len : 8; } Tg_hB030;
typedef struct { u8 p[0x50]; s32 w50; } O2_hB030;
typedef struct { u8 p[0x88]; s32 w88; u8 q[0x28]; O2_hB030 *wB4; } Ob_hB030;
typedef struct { union { u32 tag; struct { u8 p[3], len; } s; } t; u32 code; } Dr_hB030;
typedef struct { u32 tag; u32 c0; s32 x0; u32 c1; s32 x1; u32 c2; s32 x2; Dr_hB030 d; } G3_hB030;
typedef struct { u32 tag; u32 c0; s32 x0; u32 c1; s32 x1; u32 c2; s32 x2; u32 c3; s32 x3; Dr_hB030 d; } G4_hB030;
extern u8 * D_1F800014_hB030 asm("D_1F800014");
extern u8 * D_1F80000C_hB030 asm("D_1F80000C");
extern s32 D_800A1204_hB030 asm("D_800A1204");
extern s32 D_800A32F0_hB030 asm("D_800A32F0");
void func_800AB030(Ob_hB030 *ob, u32 *ot, Sv_hB030 *vt, Sv_hB030 *q) {
    s32 col[4];
    Sv_hB030 pt[7];
    Sv_hB030 a, b, da, db;
    s32 w[16];
    s32 flg, sxy, flg2, z;
    G3_hB030 *p = (G3_hB030 *)D_1F800014_hB030;
    s32 sh = D_800A1204_hB030;
    s32 lim = (1 << (0xE - sh)) - 1;
    s32 i, j, t, c, s, r, k, n;
    Dr_hB030 *d;
    G4_hB030 *g;

    if ((u8 *)p + 0x2A0 < D_1F80000C_hB030) {
        i = (ob->w88 >> 12) + ob->wB4->w50;
        if (i < 0) {
            c = D_800A32F0_hB030 - -i * D_800A32F0_hB030 / 1024;
            if (c < 8) c = 8;
        } else {
            c = D_800A32F0_hB030;
        }
        r = c / 4;
        c |= (c << 16) | (c << 8);
        col[0] = (r * 3) | ((r * 3) << 8) | ((r * 3) << 16);
        col[1] = (r * 2) | ((r * 2) << 8) | ((r * 2) << 16);
        col[2] = r | (r << 8) | (r << 16);
        col[3] = 0;
        t = 0;
        for (i = 0; i < 5; i++) {
            s = 0x1000 - t;
            w[i * 3] = (s * s * 8) >> 12;
            w[i * 3 + 1] = ((s * t) >> 8) + 0x8000;
            w[i * 3 + 2] = (t * t * 8) >> 12;
            t += 0x400;
        }
        b.x = (q[0].x * w[0] + q[1].x * w[1] + q[2].x * w[2]) >> 16;
        b.y = 0;
        b.z = (q[0].z * w[0] + q[1].z * w[1] + q[2].z * w[2]) >> 16;
        for (j = 0; j < 4; j++) {
            i = j + 1;
            k = i * 3;
            a = b;
            b.x = (q[0].x * w[k] + q[1].x * w[k + 1] + q[2].x * w[k + 2]) >> 16;
            b.y = 0;
            b.z = (q[0].z * w[k] + q[1].z * w[k + 1] + q[2].z * w[k + 2]) >> 16;
            da.x = (a.x - vt->x) / 4;
            da.z = (a.z - vt->z) / 4;
            db.x = (b.x - vt->x) / 4;
            db.z = (b.z - vt->z) / 4;
            for (i = 1, n = 1; i < 4; i++, n += 2) {
                pt[n].x = vt->x + da.x * i;
                pt[n].z = vt->z + da.z * i;
                pt[n].y = 0;
                pt[n + 1].x = vt->x + db.x * i;
                pt[n + 1].z = vt->z + db.z * i;
                pt[n + 1].y = 0;
            }
            g = (G4_hB030 *)p;
            for (i = 0; i < 3; i++) {
                gte_ldv3_hB030(&pt[i * 2 + 1], &pt[i * 2 + 2], &pt[i * 2 + 3]);
                gte_rtpt_hB030();
                gte_stflg_hB030(&flg);
                gte_stsxy0_hB030(&sxy);
                gte_ldv0_hB030(&pt[i * 2 + 4]);
                gte_rtps_hB030();
                gte_stflg_hB030(&flg2);
                flg |= flg2;
                if (flg < 0) continue;
                gte_stsxy3_hB030(&g->x1, &g->x2, &g->x3);
                gte_avsz4_hB030();
                gte_stotz_hB030(&z);
                z >>= sh;
                if (z > lim) z = lim;
                g->c0 = col[i] | 0x3A000000;
                g->c1 = col[i];
                g->c2 = g->c3 = col[i + 1];
                __asm__ (""); /* FAKE: scheduling barrier */
                g->x0 = sxy;
                __asm__ (""); /* FAKE: scheduling barrier */
                addp8_hB030(&ot[z], g);
                d = &g->d;
                d->t.s.len = 1;
                d->code = 0xE1000240;
                ((Tg_hB030 *)d)->addr = ((Tg_hB030 *)&ot[z])->addr;
                ((Tg_hB030 *)&ot[z])->addr = (u32)d;
                g++;
            }
            p = (G3_hB030 *)g;
            gte_ldv3_hB030(vt, &pt[1], &pt[2]);
            gte_rtpt_hB030();
            gte_stflg_hB030(&flg);
            if (flg < 0) continue;
            gte_stsxy3_hB030(&p->x0, &p->x1, &p->x2);
            gte_avsz4_hB030();
            gte_stotz_hB030(&z);
            z >>= sh;
            if (z > lim) z = lim;
            p->c0 = c | 0x32000000;
            p->c1 = col[0];
            p->c2 = col[0];
            __asm__ (""); /* FAKE: scheduling barrier */
            addp6_hB030(&ot[z], p);
            d = &p->d;
                d->t.s.len = 1;
            d->code = 0xE1000240;
            ((Tg_hB030 *)d)->addr = ((Tg_hB030 *)&ot[z])->addr;
            ((Tg_hB030 *)&ot[z])->addr = (u32)d;
            p++;
        }
        D_1F800014_hB030 = (u8 *)p;
    }
}

#define gte_ldv0_hB82C(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rt_hB82C() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 0, 0")
typedef struct { s16 x, y, z, w; } Sv_hB82C;
typedef struct { s32 x, y, z, w; } Vc_hB82C;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hB82C;
#define stlvsv_hB82C(r0) __asm__ volatile ("mfc2 $12, $25; mfc2 $13, $26; mfc2 $14, $27; andi $12, $12, 0xFFFF; sll $13, $13, 16; or $12, $12, $13; sw $12, 0(%0); sh $14, 4(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")
typedef struct { u8 p[0x18]; Vc_hB82C t; u8 q[0x10]; Vc_hB82C v38; } B4_hB82C;
typedef struct { u8 p[0x84]; Vc_hB82C pos; u8 q[0x10]; Sv_hB82C rot; u8 r[8]; B4_hB82C *b4; u8 s[0x12C]; s16 x0, y0, z0, w0, x1, y1, z1, w1; } Ob_hB82C;
extern u8 D_800A32E8_hB82C[] asm("D_800A32E8");
extern u8 D_800D869C_hB82C[] asm("D_800D869C");
extern Mt_hB82C *D_800A1274_hB82C asm("D_800A1274");
extern void func_800AA9DC_hB82C(u8 *, Sv_hB82C *, Sv_hB82C *) asm("func_800AA9DC");
extern void RotMatrix_hB82C(Sv_hB82C *, Mt_hB82C *) asm("RotMatrix");
extern void SetRotMatrix_hB82C(Mt_hB82C *) asm("SetRotMatrix");
extern void SetTransMatrix_hB82C(Mt_hB82C *) asm("SetTransMatrix");
extern void CompMatrix_hB82C(Mt_hB82C *, Mt_hB82C *, Mt_hB82C *) asm("CompMatrix");
extern s32 SquareRoot0_hB82C(s32) asm("SquareRoot0");
extern void func_800AAB98_hB82C(Ob_hB82C *, void *, Sv_hB82C *, Sv_hB82C *) asm("func_800AAB98");
extern void func_800AB030_hB82C(Ob_hB82C *, void *, Sv_hB82C *, Sv_hB82C *) asm("func_800AB030");
void func_800AB82C(Ob_hB82C *o, void *ot) {
    Mt_hB82C m0, m1;
    Sv_hB82C s;
    Sv_hB82C v[5];
    Sv_hB82C c;
    Sv_hB82C d[3];
    Sv_hB82C lo, hi;
    s32 i, n, f, max, r, k;

    lo.x = o->x0 - 0x80;
    lo.z = o->z0 - 0x80;
    lo.y = o->y0;
    hi.x = o->x1 + 0x80;
    hi.z = o->z1 + 0x80;
    hi.y = o->y1;
    v[1].x = lo.x;
    v[1].z = hi.z;
    v[2].x = lo.x;
    v[2].z = lo.z;
    v[3].x = hi.x;
    v[3].z = lo.z;
    v[4].x = hi.x;
    v[4].z = hi.z;
    v[1].y = v[2].y = v[3].y = v[4].y = c.y = c.x = c.z = 0;
    s.x = o->b4->v38.x;
    s.z = o->b4->v38.z;
    s.y = lo.y;
    func_800AA9DC_hB82C(D_800A32E8_hB82C, &s, &v[0]);
    v[0].y = 0;
    v[0].x -= o->pos.x >> 12;
    v[0].z -= o->pos.z >> 12;
    s.x = -o->rot.x;
    s.y = -o->rot.y;
    s.z = -o->rot.z;
    RotMatrix_hB82C(&s, &m0);
    m0.t[0] = -o->b4->t.x;
    m0.t[1] = 0;
    m0.t[2] = -o->b4->t.z;
    SetRotMatrix_hB82C(&m0);
    SetTransMatrix_hB82C(&m0);
    gte_ldv0_hB82C(&v[0]);
    gte_rt_hB82C();
    stlvsv_hB82C(&v[0]);
    f = v[0].x < lo.x;
    if (hi.x < v[0].x) f |= 2;
    if (v[0].z < lo.z) f |= 4;
    if (hi.z < v[0].z) f |= 8;
    f <<= 3;
    s.x = s.z = s.y = 0;
    RotMatrix_hB82C(&s, &m1);
    m1.t[0] = o->b4->t.x;
    m1.t[1] = 0;
    m1.t[2] = o->b4->t.z;
    RotMatrix_hB82C(&o->rot, &m0);
    m0.t[0] = o->pos.x >> 12;
    m0.t[1] = 0;
    m0.t[2] = o->pos.z >> 12;
    CompMatrix_hB82C(&m0, &m1, &m0);
    CompMatrix_hB82C(D_800A1274_hB82C, &m0, &m0);
    SetRotMatrix_hB82C(&m0);
    SetTransMatrix_hB82C(&m0);
    max = 0;
    n = D_800D869C_hB82C[f + 7];
    for (i = 0; i < n; i++) {
        d[0] = v[D_800D869C_hB82C[f + i]];
        d[0].x -= c.x;
        d[0].z -= c.z;
        r = SquareRoot0_hB82C(d[0].x * d[0].x + d[0].z * d[0].z);
        if (max < r) max = r;
    }
    n = D_800D869C_hB82C[f + 7];
    for (i = 0; i < n; i++) {
        k = f + i;
        d[0] = v[D_800D869C_hB82C[k]];
        d[1] = v[D_800D869C_hB82C[k + 1]];
        d[2] = v[D_800D869C_hB82C[k + 2]];
        if (max < 0x400) {
            func_800AAB98_hB82C(o, ot, &c, d);
        } else {
            func_800AB030_hB82C(o, ot, &c, d);
        }
    }
}

s32 func_800ABCEC(u8 *p) {
    *(s32 *)(p + 0x108) += 2;
    return 0;
}

extern u8 D_8009DC00[];
void func_80096178(u8 *, u8 *);
void func_80096190(s32, s32);
s32 func_800ABD04(u8 *p) {
    u8 *q = *(u8 **)(p + 0x108);
    func_80096178(p, D_8009DC00);
    func_80096190((s32)p, *(s16 *)(q + 2));
    return 2;
}

void func_80096180(s32);
void func_800961A4(s32, s32);
s32 func_800ABD4C(s32 a0) {
    func_80096180(a0);
    func_800961A4(a0, 0x1C);
    return 1;
}

void func_800ABD80(void) {
}

INCLUDE_RODATA("asm/ov_battle/nonmatchings/battle_800AA9DC", D_800A3308);

void func_800AC0F8();
void func_800ABD80_a(char *, s32) asm("func_800ABD80");
void func_800ABD88(u8 *a0, s32 a1) {
    u8 *p = 0;
    while ((p = func_8009CB34(p, func_800AC0F8)) != 0) {
        u8 *n = *(u8 **)(p + 4);
        if (*(u8 **)(p + 0xC) == a0) {
            func_800ABD80_a("Move", a1);
            func_8009CA60(p);
            p = n;
        }
    }
}

void func_800AD880();
void func_800ABD80_a(char *, s32) asm("func_800ABD80");
void func_800ABE24(u8 *a0, s32 a1) {
    u8 *p = 0;
    while ((p = func_8009CB34(p, func_800AD880)) != 0) {
        if (*(u8 **)(p + 0xC) == a0) {
            func_800ABD80_a("Hop", a1);
        }
    }
}

void func_800AC944();
void func_800ABD80_a(char *, s32) asm("func_800ABD80");
void func_800ABEB0(u8 *a0, s32 a1) {
    u8 *p = 0;
    while ((p = func_8009CB34(p, func_800AC944)) != 0) {
        u8 *n = *(u8 **)(p + 4);
        if (*(u8 **)(p + 0xC) == a0) {
            func_800ABD80_a("OvalMove", a1);
            func_8009CA60(p);
            p = n;
        }
    }
}

void func_800AE31C();
void func_800ABD80_a(char *, s32) asm("func_800ABD80");
void func_800ABF4C(u8 *a0, s32 a1) {
    u8 *p = 0;
    while ((p = func_8009CB34(p, func_800AE31C)) != 0) {
        u8 *n = *(u8 **)(p + 4);
        if (*(u8 **)(p + 0xC) == a0) {
            func_800ABD80_a("Rotation", a1);
            func_8009CA60(p);
            p = n;
        }
    }
}

u8 *func_800ABFE8(u8 *a0, s32 *a1, s32 a2) {
    u8 *t = func_8009C9F4(a0, func_800AC0F8);
    *(u8 **)(t + 0xC) = a0;
    *(s32 *)(t + 0x10) = a2;
    *(s32 *)(a0 + 0x94) = (a1[0] - *(s32 *)(a0 + 0x84)) / a2;
    *(s32 *)(a0 + 0x9C) = (a1[2] - *(s32 *)(a0 + 0x8C)) / a2;
    *(s32 *)(a0 + 0x98) = (a1[1] - *(s32 *)(a0 + 0x88)) / a2;
    return t;
}

void func_800AC0F8(u8 *a0) {
    s32 n = *(s32 *)(a0 + 0x10);
    s32 d = D_1F800010;
    u8 *o = *(u8 **)(a0 + 0xC);
    if (d < n) n = d;
    *(s32 *)(o + 0x84) += *(s32 *)(o + 0x94) * n;
    *(s32 *)(o + 0x88) += *(s32 *)(o + 0x98) * n;
    *(s32 *)(o + 0x8C) += *(s32 *)(o + 0x9C) * n;
    if ((*(s32 *)(a0 + 0x10) -= d) <= 0) {
        *(s32 *)(o + 0x84) = *(s16 *)(a0 + 0x14) << 12;
        *(s32 *)(o + 0x88) = *(s16 *)(a0 + 0x16) << 12;
        *(s32 *)(o + 0x8C) = *(s16 *)(a0 + 0x18) << 12;
        *(s32 *)(o + 0x94) = *(s32 *)(o + 0x98) = *(s32 *)(o + 0x9C) = 0;
        func_8009CA60(a0);
    }
}

typedef struct { s16 h[4]; } S1D8;
void func_800AC1D8(u8 *o, s32 a1, s16 *v) {
    s32 n = a1 + *(s16 *)(o + 0x110);
    *(s16 *)(o + 0x144) = a1;
    if (n > 0) {
        u8 *t = func_8009C9F4(o, func_800AC0F8);
        *(u8 **)(t + 0xC) = o;
        *(s32 *)(t + 0x10) = n;
        *(S1D8 *)(t + 0x14) = *(S1D8 *)v;
        if (*(s16 *)(o + 0x110) < 0) {
            n = -*(s16 *)(o + 0x110);
            *(s32 *)(o + 0x84) += *(s32 *)(o + 0x94) * n;
            *(s32 *)(o + 0x88) += *(s32 *)(o + 0x98) * n;
            *(s32 *)(o + 0x8C) += *(s32 *)(o + 0x9C) * n;
        }
    } else {
        *(s32 *)(o + 0x84) = v[0] << 12;
        *(s32 *)(o + 0x88) = v[1] << 12;
        *(s32 *)(o + 0x8C) = v[2] << 12;
        *(s32 *)(o + 0x94) = *(s32 *)(o + 0x98) = *(s32 *)(o + 0x9C) = 0;
    }
}

void func_80029D9C(void);
void func_8009AC54_j(u8 *, u8 *, s32 *, s32 *, s32) asm("func_8009AC54");
typedef struct { s32 x, y, z, pad; } VC2F4;
s32 func_800AC2F4(u8 *a0) {
    char *s = "MoveT";
    u8 *q = *(u8 **)(a0 + 0x108);
    s32 id = *(s16 *)(q + 2);
    s32 n = *(s16 *)(q + 4);
    u8 **o;
    u8 *e;
    s32 k;
    s16 t[3];
    VC2F4 v;
    s32 m;
    func_800ABD88(a0, (s32)s);
    func_800ABE24(a0, (s32)s);
    func_800ABEB0(a0, (s32)s);
    o = func_800309D0(id);
    if (!o) func_80029D9C();
    e = *o;
    func_8009AC54_j(a0, e, &v.x, &m, 0xF);
    t[0] = (*(s32 *)(a0 + 0x84) + v.x * m) >> 12;
    t[1] = (*(s32 *)(a0 + 0x88) + v.y * m) >> 12;
    t[2] = (*(s32 *)(a0 + 0x8C) + v.z * m) >> 12;
    k = m / n;
    *(s32 *)(a0 + 0x94) = v.x * k;
    *(s32 *)(a0 + 0x98) = v.y * k;
    m = k;
    *(s32 *)(a0 + 0x9C) = v.z * k;
    func_800AC1D8(a0, n, t);
    return 3;
}

void func_80029D9C(void);
void func_8009AC54_k(u8 *, u8 *, s32 *, s32 *, s32) asm("func_8009AC54");
typedef struct { s32 x, y, z, pad; } VC484;
s32 func_800AC484(u8 *a0) {
    char *s = "MoveS";
    u8 *q = *(u8 **)(a0 + 0x108);
    s32 id = *(s16 *)(q + 2);
    s32 n = *(s16 *)(q + 4);
    u8 **o;
    u8 *e;
    s16 t[3];
    VC484 v;
    s32 m;
    func_800ABD88(a0, (s32)s);
    func_800ABE24(a0, (s32)s);
    func_800ABEB0(a0, (s32)s);
    o = func_800309D0(id);
    if (!o) func_80029D9C();
    e = *o;
    func_8009AC54_k(a0, e, &v.x, &m, 0xF);
    t[0] = (*(s32 *)(a0 + 0x84) + v.x * m) >> 12;
    t[1] = (*(s32 *)(a0 + 0x88) + v.y * m) >> 12;
    t[2] = (*(s32 *)(a0 + 0x8C) + v.z * m) >> 12;
    *(s32 *)(a0 + 0x94) = v.x * n;
    *(s32 *)(a0 + 0x98) = v.y * n;
    *(s32 *)(a0 + 0x9C) = v.z * n;
    func_800AC1D8(a0, m / n, t);
    return 3;
}

typedef struct { s16 x, y, z; } P3_hC60C;
typedef struct { u8 p[0x84]; s32 x, y, z, w; s32 dx, dy, dz; u8 p2[0x68]; s16 *task; } Ac_hC60C;
s16 *func_8009AAE0_hC60C(Ac_hC60C *, s32) asm("func_8009AAE0");
void func_800ABD88_hC60C(Ac_hC60C *, char *) asm("func_800ABD88");
void func_800ABE24_hC60C(Ac_hC60C *, char *) asm("func_800ABE24");
void func_800ABEB0_hC60C(Ac_hC60C *, char *) asm("func_800ABEB0");
void func_800AC1D8_hC60C(Ac_hC60C *, s32, P3_hC60C *) asm("func_800AC1D8");
s32 func_800AC60C(Ac_hC60C *o) {
    P3_hC60C v;
    s16 *t = o->task;
    s16 *p = func_8009AAE0_hC60C(o, t[1]);
    s16 n = t[2];

    func_800ABD88_hC60C(o, "PosMoveT");
    func_800ABE24_hC60C(o, "PosMoveT");
    func_800ABEB0_hC60C(o, "PosMoveT");
    v.x = p[0];
    v.z = p[1];
    v.y = p[2];
    o->dx = ((v.x << 12) - o->x) / n;
    o->dy = ((v.y << 12) - o->y) / n;
    o->dz = ((v.z << 12) - o->z) / n;
    func_800AC1D8_hC60C(o, n, &v);
    return 3;
}

void func_800AC1D8(u8 *o, s32 a1, s16 *v);
s32 func_800AC788(u8 *a0) {
    char *s = "VecMoveT";
    u8 *q = *(u8 **)(a0 + 0x108);
    s16 *v;
    s16 m, n;
    s16 t[3];
    func_800ABD88(a0, (s32)s);
    func_800ABE24(a0, (s32)s);
    func_800ABEB0(a0, (s32)s);
    v = func_8009AAE0(a0, *(s16 *)(q + 2));
    m = *(s16 *)(q + 6);
    *(s32 *)(a0 + 0x94) = v[0] * m;
    *(s32 *)(a0 + 0x98) = v[2] * m;
    *(s32 *)(a0 + 0x9C) = v[1] * m;
    n = *(s16 *)(q + 4);
    t[0] = (*(s32 *)(a0 + 0x84) + *(s32 *)(a0 + 0x94) * n) >> 12;
    t[1] = (*(s32 *)(a0 + 0x88) + *(s32 *)(a0 + 0x98) * n) >> 12;
    t[2] = (*(s32 *)(a0 + 0x8C) + *(s32 *)(a0 + 0x9C) * n) >> 12;
    func_800AC1D8(a0, n, t);
    return 4;
}

s32 func_800AC8A4(void) {
    return 5;
}

typedef struct { s32 x, y, z; } VECAC8;
void VectorNormal_(VECAC8 *, VECAC8 *) asm("VectorNormal");
s32 func_800AC8AC(u8 *p) {
    VECAC8 v;
    s16 *d = func_8009AAE0(p, *(s16 *)(*(u8 **)(p + 0x108) + 2));
    v.x = *(s32 *)(p + 0x94) >> 8;
    v.y = *(s32 *)(p + 0x98) >> 8;
    v.z = *(s32 *)(p + 0x9C) >> 8;
    VectorNormal_(&v, &v);
    d[0] = v.x;
    d[2] = v.y;
    d[1] = v.z;
    return 2;
}

s32 func_800AC93C(void) {
    return 2;
}

typedef struct { s32 x, y, z, w; } V4_hC944;
typedef struct { u8 p[0x84]; V4_hC944 v84, v94; u8 p1[2]; s16 hA6; } Kz_hC944;
typedef struct Nq_hC944 { struct Nq_hC944 *w0, *w4; s32 w8; Kz_hC944 *wC; s16 h10, h12, h14, h16; u16 h18; s16 h1A; u16 *w1C; V4_hC944 v20; } Nq_hC944;
extern s16 D_1F800010_hC944 asm("D_1F800010");
extern void func_8009AF54_hC944(s32, s32, s32, s16, V4_hC944 *) asm("func_8009AF54");
extern void VectorNormal_hC944(V4_hC944 *, V4_hC944 *) asm("VectorNormal");
extern s32 func_80027684_hC944(s32, s32) asm("func_80027684");
void func_800AC944(Nq_hC944 *n) {
    V4_hC944 v, w;
    Kz_hC944 *k = n->wC;
    s16 t;
    s32 d;

    t = n->h10;
    if (n->h10 > D_1F800010_hC944) {
        t = D_1F800010_hC944;
    }
    d = n->h1A * t;
    n->h18 += d;
    func_8009AF54_hC944(n->h14, n->h16, n->h12, n->h18, &v);
    w.x = v.z + n->v20.x;
    w.y = v.y;
    w.z = v.x + n->v20.z;
    v.x = (w.x - k->v84.x) >> 8;
    v.y = 0;
    v.z = (w.z - k->v84.z) >> 8;
    VectorNormal_hC944(&v, &v);
    k->v94 = v;
    k->hA6 = -func_80027684_hC944(v.x, -v.z);
    k->v84 = w;
    *n->w1C = n->h18;
    n->h10 -= D_1F800010_hC944;
    if (n->h10 <= 0) {
        func_8009CA60(n);
        k->v94.z = 0;
        k->v94.y = 0;
        k->v94.x = 0;
    }
}

typedef struct { s32 x, y, z, w; } Vc_hCADC;
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } Mx_hCADC;
typedef struct { s16 h0, h2, h4, h6, h8, hA, hC, hE; } Ev_hCADC;
typedef struct { u8 p[0x84]; Vc_hCADC v84; u8 p1[0x74]; Ev_hCADC *w108; s32 w10C; s16 h110; u8 p2[0x32]; s16 h144; } Ob_hCADC;
typedef struct { Ob_hCADC *w0; } Rf_hCADC;
typedef struct { u8 p[0xC]; Ob_hCADC *wC; s16 h10, h12, h14, h16, h18, h1A; s16 *w1C; Vc_hCADC v20; } Nd_hCADC;
extern char D_800A3364_hCADC[] asm("D_800A3364");
extern char D_800A3394_hCADC[] asm("D_800A3394");
extern s32 D_800A0F00_hCADC[] asm("D_800A0F00");
extern void func_800ABD88_hCADC(Ob_hCADC *, char *) asm("func_800ABD88");
extern void func_800ABE24_hCADC(Ob_hCADC *, char *) asm("func_800ABE24");
extern void func_800ABEB0_hCADC(Ob_hCADC *, char *) asm("func_800ABEB0");
extern void func_800ABF4C_hCADC(Ob_hCADC *, char *) asm("func_800ABF4C");
extern Rf_hCADC *func_8003099C_hCADC(s32) asm("func_8003099C");
extern Rf_hCADC *func_800309D0_hCADC(s32) asm("func_800309D0");
extern void func_80029DD8_hCADC(char *, char *, s32) asm("func_80029DD8");
extern void func_8009AD74_hCADC(Ob_hCADC *, Ob_hCADC *, Vc_hCADC *, s32) asm("func_8009AD74");
extern void func_80031AC0_hCADC(Mx_hCADC *, s32, s32) asm("func_80031AC0");
extern void func_8009AE10_hCADC(Ob_hCADC *, s32, Vc_hCADC *) asm("func_8009AE10");
extern void func_8009AB28_hCADC(Vc_hCADC *, Vc_hCADC *, Vc_hCADC *, u32 *) asm("func_8009AB28");
extern s32 func_80027684_hCADC(s32, s32) asm("func_80027684");
extern s16 *func_8009AAE0_hCADC(Ob_hCADC *, s32) asm("func_8009AAE0");
extern Nd_hCADC *func_8009C9F4_hCADC(Ob_hCADC *, void *) asm("func_8009C9F4");
extern s32 func_800AC944_hCADC(void) asm("func_800AC944");
s32 abs(s32);
s32 func_800ACADC(Ob_hCADC *p) {
    Vc_hCADC v;
    Vc_hCADC d;
    Vc_hCADC c;
    Mx_hCADC m;
    u32 len;
    Ev_hCADC *e = p->w108;
    Rf_hCADC *o;
    Ob_hCADC *q;
    Nd_hCADC *k;
    s32 ang, s;
    u32 r;

    func_800ABD88_hCADC(p, "OvalMoveS");
    func_800ABE24_hCADC(p, "OvalMoveS");
    func_800ABEB0_hCADC(p, "OvalMoveS");
    func_800ABF4C_hCADC(p, "OvalMoveS");
    if (e->h2 == 0) {
        o = func_8003099C_hCADC(e->h4);
    } else {
        o = func_800309D0_hCADC(e->h4);
    }
    if (o == 0) {
        func_80029DD8_hCADC(D_800A3364_hCADC, D_800A3394_hCADC, D_800A0F00_hCADC[e->h2]);
    }
    q = o->w0;
    switch (e->h6) {
    case 5:
        func_8009AD74_hCADC(p, q, &v, 0xF);
        break;
    case 6:
        func_80031AC0_hCADC(&m, 4, 0);
        v.x = m.t[0] << 12;
        v.y = m.t[1] << 12;
        v.z = m.t[2] << 12;
        break;
    default:
        func_8009AE10_hCADC(q, e->h6, &v);
        break;
    }
    v.y = 0;
    func_8009AB28_hCADC(&p->v84, &v, &d, &len);
    ang = -func_80027684_hCADC(d.x, -d.z);
    r = len * e->h8 >> 12;
    c.x = p->v84.x + d.x * (len >> 1);
    c.y = p->v84.y;
    c.z = p->v84.z + d.z * (len >> 1);
    s = *func_8009AAE0_hCADC(p, e->hE) / abs(e->hA);
    k = func_8009C9F4_hCADC(p, func_800AC944_hCADC);
    k->wC = p;
    k->h10 = p->h110 + s;
    k->h12 = ang;
    k->h16 = (s32)r / 2;
    k->h14 = len >> 1;
    k->h1A = e->hA;
    k->h18 = e->hA * abs(p->h110);
    k->w1C = func_8009AAE0_hCADC(p, e->hC);
    k->v20 = c;
    p->h144 = s;
    return 8;
}

INCLUDE_RODATA("asm/ov_battle/nonmatchings/battle_800AA9DC", D_800A3364);

INCLUDE_RODATA("asm/ov_battle/nonmatchings/battle_800AA9DC", D_800A3394);

void *func_800B54D0(u8 *);
s32 func_800ACDB0(u8 *a0) {
    s16 *d = func_8009AAE0(a0, *(s16 *)(*(u8 **)(a0 + 0x108) + 2));
    u8 *s = func_800B54D0(a0);
    if (s == 0) {
        func_80029DD8(D_800A3364, "kz_GetStandPos()", D_800A0F08);
    }
    d[0] = *(s16 *)(s + 4);
    d[1] = *(s16 *)(s + 8);
    d[2] = *(s16 *)(s + 6);
    return 2;
}

u8 **func_8003099C_g(s32) asm("func_8003099C");
extern s32 D_800A0F00_g[] asm("D_800A0F00");
void func_8009AD74_g(u8 *, u8 *, s32 *, s32) asm("func_8009AD74");
void func_8009AE10_g(u8 *, s32, s32 *) asm("func_8009AE10");
void func_80031AC0_g(s32 *, s32, s32) asm("func_80031AC0");
typedef struct { s32 x, y, z, pad; } VCE44;
s32 func_800ACE44(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    u8 **o;
    u8 *e;
    s16 *r;
    VCE44 v;
    s32 b[8];
    if (q[1] == 0) o = func_8003099C_g(q[2]);
    else o = func_800309D0(q[2]);
    if (!o) func_80029DD8(D_800A3364, "kz_GetPos()", D_800A0F00_g[q[1]]);
    e = *o;
    r = func_8009AAE0(a0, q[4]);
    switch (q[3]) {
    case 5:
        func_8009AD74_g(a0, e, &v.x, 0xF);
        break;
    case 6:
        func_80031AC0_g(b, 4, 0);
        v.x = b[5] << 12;
        v.y = b[6] << 12;
        v.z = b[7] << 12;
        break;
    default:
        func_8009AE10_g(e, q[3], &v.x);
        break;
    }
    r[0] = v.x >> 12;
    r[1] = v.z >> 12;
    r[2] = v.y >> 12;
    return 5;
}

s32 func_800ACFB0(u8 *p) {
    s16 *r = func_8009AAE0(p, *(s16 *)(*(u8 **)(p + 0x108) + 2));
    *(s32 *)(p + 0x84) = r[0] << 12;
    *(s32 *)(p + 0x8C) = r[1] << 12;
    *(s32 *)(p + 0x88) = r[2] << 12;
    return 2;
}

u8 **func_8003099C_e(s32) asm("func_8003099C");
extern s32 D_800A0F00_e[] asm("D_800A0F00");
void func_8009AC54_e(u8 *, u8 *, s32 *, s32 *, s32) asm("func_8009AC54");
typedef struct { s32 x, y, z, pad; } VD018;
s32 func_800AD018(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    u8 **o;
    u8 *e;
    s16 *r;
    VD018 v;
    s32 m;
    if (q[1] == 0) o = func_8003099C_e(q[2]);
    else o = func_800309D0(q[2]);
    if (!o) func_80029DD8(D_800A3364, "kz_GetApproachPos()", D_800A0F00_e[q[1]]);
    e = *o;
    r = func_8009AAE0(a0, q[3]);
    func_8009AC54_e(a0, e, &v.x, &m, 0xF);
    r[0] = (*(s32 *)(a0 + 0x84) + v.x * m) >> 12;
    r[1] = (*(s32 *)(a0 + 0x8C) + v.z * m) >> 12;
    r[2] = (*(s32 *)(a0 + 0x88) + v.y * m) >> 12;
    return 4;
}

u8 **func_8003099C_f(s32) asm("func_8003099C");
extern s32 D_800A0F00_f[] asm("D_800A0F00");
void func_8009AC54_f(u8 *, u8 *, s32 *, s32 *, s32) asm("func_8009AC54");
typedef struct { s32 x, y, z, pad; } VD150;
s32 func_800AD150(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    u8 **o;
    u8 *e;
    s16 *r;
    VD150 v;
    s32 m;
    if (q[1] == 0) o = func_8003099C_f(q[2]);
    else o = func_800309D0(q[2]);
    if (!o) func_80029DD8(D_800A3364, "kz_GetApproachPos2()", D_800A0F00_f[q[1]]);
    e = *o;
    r = func_8009AAE0(a0, q[3]);
    func_8009AC54_f(a0, e, &v.x, &m, q[4]);
    r[0] = (*(s32 *)(a0 + 0x84) + v.x * m) >> 12;
    r[1] = (*(s32 *)(a0 + 0x8C) + v.z * m) >> 12;
    r[2] = (*(s32 *)(a0 + 0x88) + v.y * m) >> 12;
    return 5;
}

extern s32 D_800A0F00[];
u8 **func_8003099C_d(s32) asm("func_8003099C");
void func_8009789C(s32, s32, s32);
typedef struct { s32 x, y, z, pad; } VD288;
s32 func_800AD288(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    u8 **o;
    s16 *r;
    VD288 v;
    if (q[1] == 0) o = func_8003099C_d(q[2]);
    else o = func_800309D0(q[2]);
    if (!o) func_80029DD8(D_800A3364, "kz_GetELPos()", D_800A0F00[q[1]]);
    r = func_8009AAE0(a0, q[4]);
    func_8009789C((s32)*o, q[3], (s32)&v);
    r[0] = v.x;
    r[1] = v.z;
    r[2] = v.y;
    return 5;
}

typedef struct { s32 x, y, z, w; } V4_hD36C;
typedef struct { s16 x, y, z, w; } Sv_hD36C;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hD36C;
typedef struct { u8 p[0x48]; s16 h48; u8 p1[0x1A]; struct { u8 p[0x10]; s32 w10; } *w64; } Kb_hD36C;
typedef struct Nq_hD36C { struct Nq_hD36C *w0, *w4; s32 w8; u8 p[0x78]; V4_hD36C v84, v94; s16 hA4, hA6, hA8; u8 p2[0xA]; Kb_hD36C *wB4; u8 p3[0x50]; s16 *w108; s32 w10C; s16 h110; } Ow_hD36C;
typedef struct { Ow_hD36C *m; } Ac_hD36C;
extern Ac_hD36C *func_8003099C_hD36C(s32) asm("func_8003099C");
extern Ac_hD36C *func_800309D0_hD36C(s32) asm("func_800309D0");
extern Ac_hD36C *func_80030934_hD36C(s32) asm("func_80030934");
extern u8 D_800A3364_hD36C[] asm("D_800A3364");
extern s32 D_800A0F00_hD36C[] asm("D_800A0F00");
extern void func_80029DD8_hD36C() asm("func_80029DD8");
extern s16 *func_8009AAE0_hD36C(Ow_hD36C *, s32) asm("func_8009AAE0");
extern void func_8009AB28_hD36C(V4_hD36C *, V4_hD36C *, V4_hD36C *, s32 *) asm("func_8009AB28");
extern s32 func_80027684_hD36C(s32, s32) asm("func_80027684");
extern void func_8009AD74_hD36C(Ow_hD36C *, Ow_hD36C *, V4_hD36C *, s32) asm("func_8009AD74");
extern void func_80031AC0_hD36C(Mt_hD36C *, s32, s32) asm("func_80031AC0");
extern void func_8009AE10_hD36C(Ow_hD36C *, s32, V4_hD36C *) asm("func_8009AE10");
s32 func_800AD36C(Ow_hD36C *n) {
    V4_hD36C a, b, c;
    Mt_hD36C m;
    s32 d;
    s16 *p = n->w108;
    s16 *q;
    Ac_hD36C *o;
    Ow_hD36C *k;

    if (p[1] == 0) {
        o = func_8003099C_hD36C(p[2]);
    } else {
        o = func_800309D0_hD36C(p[2]);
    }
    if (!o) {
        func_80029DD8_hD36C(D_800A3364_hD36C, "kz_GetRaitoPos()", D_800A0F00_hD36C[p[1]]);
    }
    k = o->m;
    q = func_8009AAE0_hD36C(n, p[4]);
    switch (p[3]) {
    case 5:
        func_8009AD74_hD36C(n, k, &b, 0xF);
        break;
    case 6:
        func_80031AC0_hD36C(&m, 4, 0);
        b.x = m.t[0] << 12;
        b.y = m.t[1] << 12;
        b.z = m.t[2] << 12;
        break;
    default:
        func_8009AE10_hD36C(k, p[3], &b);
        break;
    }
    a = n->v84;
    func_8009AB28_hD36C(&a, &b, &c, &d);
    d = d * p[5] / 4096;
    q[0] = (a.x + c.x * d) >> 12;
    q[1] = (a.z + c.z * d) >> 12;
    q[2] = (a.y + c.y * d) >> 12;
    return 6;
}

u8 **func_8003099C_h(s32) asm("func_8003099C");
extern s32 D_800A0F00_h[] asm("D_800A0F00");
s32 func_80025044(s16);
s32 func_80025114(s16);
typedef struct { s32 x, y, z, pad; } VD564;
s32 func_800AD564(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    u8 **o;
    u8 *e;
    s16 *a;
    s16 *r;
    s32 len;
    VD564 v;
    if (q[1] == 0) o = func_8003099C_h(q[2]);
    else o = func_800309D0(q[2]);
    if (!o) func_80029DD8(D_800A3364, "kz_GetLenPos()", D_800A0F00_h[q[2]]);
    e = *o;
    a = func_8009AAE0(a0, q[3]);
    r = func_8009AAE0(a0, q[5]);
    len = q[4];
    v = *(VD564 *)(e + 0x84);
    r[0] = (v.x + -func_80025044(a[0]) * len) >> 12;
    r[1] = (v.z + -func_80025114(a[0]) * len) >> 12;
    r[2] = v.y >> 12;
    return 6;
}

typedef struct { s32 x, y, z, w; } V4_hD6A8;
typedef struct { s16 x, y, z, w; } Sv_hD6A8;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hD6A8;
typedef struct { u8 p[0x48]; s16 h48; u8 p1[0x1A]; struct { u8 p[0x10]; s32 w10; } *w64; } Kb_hD6A8;
typedef struct Nq_hD6A8 { struct Nq_hD6A8 *w0, *w4; s32 w8; u8 p[0x78]; V4_hD6A8 v84, v94; s16 hA4, hA6, hA8; u8 p2[0xA]; Kb_hD6A8 *wB4; u8 p3[0x50]; s16 *w108; s32 w10C; s16 h110; } Ow_hD6A8;
typedef struct { Ow_hD6A8 *m; } Ac_hD6A8;
extern Ac_hD6A8 *func_8003099C_hD6A8(s32) asm("func_8003099C");
extern Ac_hD6A8 *func_800309D0_hD6A8(s32) asm("func_800309D0");
extern Ac_hD6A8 *func_80030934_hD6A8(s32) asm("func_80030934");
extern u8 D_800A3364_hD6A8[] asm("D_800A3364");
extern s32 D_800A0F00_hD6A8[] asm("D_800A0F00");
extern void func_80029DD8_hD6A8() asm("func_80029DD8");
extern s16 *func_8009AAE0_hD6A8(Ow_hD6A8 *, s32) asm("func_8009AAE0");
extern void func_8009AB28_hD6A8(V4_hD6A8 *, V4_hD6A8 *, V4_hD6A8 *, s32 *) asm("func_8009AB28");
extern s32 func_80027684_hD6A8(s32, s32) asm("func_80027684");
extern void func_8009789C_hD6A8(Ow_hD6A8 *, s32, V4_hD6A8 *) asm("func_8009789C");
extern void RotMatrixZYX_hD6A8(Sv_hD6A8 *, Mt_hD6A8 *) asm("RotMatrixZYX");
extern void ApplyMatrixLV_hD6A8(Mt_hD6A8 *, V4_hD6A8 *, V4_hD6A8 *) asm("ApplyMatrixLV");
s32 func_800AD6A8(Ow_hD6A8 *n) {
    V4_hD6A8 d, v;
    Sv_hD6A8 r;
    Mt_hD6A8 m, m2;
    s32 l;
    s16 *p = n->w108;
    s16 *q;
    Ac_hD6A8 *o = 0;
    s16 t;

    t = p[1];
    switch (p[1]) {
    case 0:
        o = func_8003099C_hD6A8(p[2]);
        break;
    case 1:
        o = func_800309D0_hD6A8(p[2]);
        break;
    case 2:
        o = func_80030934_hD6A8(p[2]);
        break;
    }
    if (!o) {
        func_80029DD8_hD6A8(D_800A3364_hD6A8, "kz_GetKabuShockPos()", D_800A0F00_hD6A8[t]);
    }
    func_8009789C_hD6A8(o->m, p[3], &v);
    v.x <<= 12;
    v.y <<= 12;
    v.z <<= 12;
    func_8009AB28_hD6A8(&v, &n->v84, &d, &l);
    r.y = func_80027684_hD6A8(-d.x, -d.z);
    r.x = 0x2AA;
    r.z = 0;
    RotMatrixZYX_hD6A8(&r, &m);
    d.x = 0;
    d.y = 0;
    d.z = -0x1000;
    ApplyMatrixLV_hD6A8(&m, &d, &d);
    q = func_8009AAE0_hD6A8(n, p[4]);
    q[0] = d.x + (v.x >> 12);
    q[1] = d.z + (v.z >> 12);
    q[2] = d.y + (v.y >> 12);
    return 5;
}

void func_800AD880(u8 *a0) {
    s16 n = *(s16 *)(a0 + 0x10);
    u8 *o = *(u8 **)(a0 + 0xC);
    u8 *p = a0;
    s32 i;
    if (D_1F800010 < n) n = D_1F800010;
    if (n > 0) {
        *(s32 *)(o + 0x84) += *(s32 *)(o + 0x94) * n;
        *(s32 *)(o + 0x8C) += *(s32 *)(o + 0x9C) * n;
        if (*(s16 *)(a0 + 0x12) == 0) {
            *(s16 *)(a0 + 0x12) += 1;
            *(s32 *)(o + 0x88) -= *(s32 *)(o + 0x98) / 2;
        }
        i = n;
        do {
            *(s32 *)(o + 0x88) += *(s32 *)(o + 0x98);
            *(s32 *)(o + 0x98) += *(s32 *)(p + 0x14);
        } while (--i != 0);
    }
    if ((*(s16 *)(p + 0x10) -= D_1F800010) <= 0) {
        *(s32 *)(o + 0x84) = *(s16 *)(p + 0x18) << 12;
        *(s32 *)(o + 0x88) = *(s16 *)(p + 0x1A) << 12;
        *(s32 *)(o + 0x8C) = *(s16 *)(p + 0x1C) << 12;
        *(s32 *)(o + 0x94) = *(s32 *)(o + 0x98) = *(s32 *)(o + 0x9C) = 0;
        func_8009CA60(a0);
    }
}

extern char D_800A343C[];
void func_800AD880();
u8 *func_800AD9D0(u8 *a0, s32 *a1, s32 *a2, s32 a3, s32 a4) {
    s32 h;
    s32 vx, vy, vz, dy, hh;
    u8 *t;
    func_800ABD88(a0, (s32)D_800A343C);
    func_800ABE24(a0, (s32)D_800A343C);
    func_800ABEB0(a0, (s32)D_800A343C);
    vx = (a1[0] - *(s32 *)(a0 + 0x84)) / a3;
    vy = (a1[1] - *(s32 *)(a0 + 0x88)) / a3;
    *(s32 *)(a0 + 0x94) = vx;
    vz = (a1[2] - *(s32 *)(a0 + 0x8C)) / a3;
    h = a3 / 2;
    vy -= a4 * h;
    dy = vy * h;
    hh = h * h;
    *(s32 *)(a0 + 0x98) = vy;
    *(s32 *)(a0 + 0x9C) = vz;
    a2[0] = *(s32 *)(a0 + 0x84) + *(s32 *)(a0 + 0x94) * h;
    a2[2] = *(s32 *)(a0 + 0x8C) + *(s32 *)(a0 + 0x9C) * h;
    a2[1] = *(s32 *)(a0 + 0x88) + (dy + a4 / 2 * hh);
    t = func_8009C9F4(a0, func_800AD880);
    *(u8 **)(t + 0xC) = a0;
    *(s16 *)(t + 0x10) = a3;
    *(s16 *)(t + 0x12) = 0;
    *(s16 *)(t + 0x18) = a1[0] >> 12;
    *(s16 *)(t + 0x1A) = a1[1] >> 12;
    *(s16 *)(t + 0x1C) = a1[2] >> 12;
    *(s32 *)(t + 0x14) = a4;
    return t;
}

extern char D_800A343C[];
void func_800AD880();
void func_800ADBEC_m(u8 *a0, s32 *a1, s32 a2) asm("func_800ADBEC");
void func_800ADBEC_m(u8 *a0, s32 *a1, s32 a2) {
    s32 vx, g, vz;
    u8 *t;
    func_800ABD88(a0, (s32)D_800A343C);
    func_800ABE24(a0, (s32)D_800A343C);
    func_800ABEB0(a0, (s32)D_800A343C);
    vx = (a1[0] - *(s32 *)(a0 + 0x84)) / a2;
    g = -((a1[1] - *(s32 *)(a0 + 0x88)) * 2) / (a2 * a2);
    *(s32 *)(a0 + 0x94) = vx;
    vz = (a1[2] - *(s32 *)(a0 + 0x8C)) / a2;
    *(s32 *)(a0 + 0x98) = -(g * a2);
    *(s32 *)(a0 + 0x9C) = vz;
    t = func_8009C9F4(a0, func_800AD880);
    *(u8 **)(t + 0xC) = a0;
    *(s16 *)(t + 0x10) = a2;
    *(s16 *)(t + 0x12) = 0;
    *(s16 *)(t + 0x18) = a1[0] >> 12;
    *(s16 *)(t + 0x1A) = a1[1] >> 12;
    *(s16 *)(t + 0x1C) = a1[2] >> 12;
    *(s32 *)(t + 0x14) = g;
}

extern char D_800A343C[];
void func_800AD880();
void func_800ADD8C_m(u8 *a0, s32 *a1, s32 a2) asm("func_800ADD8C");
void func_800ADD8C_m(u8 *a0, s32 *a1, s32 a2) {
    s32 vx, g, vz;
    u8 *t;
    func_800ABD88(a0, (s32)D_800A343C);
    func_800ABE24(a0, (s32)D_800A343C);
    func_800ABEB0(a0, (s32)D_800A343C);
    g = a1[1];
    *(s32 *)(a0 + 0x94) = (a1[0] - *(s32 *)(a0 + 0x84)) / a2;
    vz = (a1[2] - *(s32 *)(a0 + 0x8C)) / a2;
    g = ((g - *(s32 *)(a0 + 0x88)) * 2) / (a2 * a2);
    *(s32 *)(a0 + 0x98) = 0;
    *(s32 *)(a0 + 0x9C) = vz;
    t = func_8009C9F4(a0, func_800AD880);
    *(u8 **)(t + 0xC) = a0;
    *(s16 *)(t + 0x10) = a2;
    *(s16 *)(t + 0x12) = 0;
    *(s16 *)(t + 0x18) = a1[0] >> 12;
    *(s16 *)(t + 0x1A) = a1[1] >> 12;
    *(s16 *)(t + 0x1C) = a1[2] >> 12;
    *(s32 *)(t + 0x14) = g;
}

void func_800ADF14(u8 *o, u8 *t) {
    if (*(s16 *)(t + 0x10) > 0) {
        s32 h = *(s16 *)(o + 0x110);
        if (h < 0) {
            s32 n = -h;
            *(s32 *)(o + 0x84) += *(s32 *)(o + 0x94) * n;
            *(s32 *)(o + 0x8C) += *(s32 *)(o + 0x9C) * n;
            *(s16 *)(t + 0x12) += 1;
            *(s32 *)(o + 0x88) -= *(s32 *)(o + 0x98) / 2;
            while (n != 0) {
                *(s32 *)(o + 0x88) += *(s32 *)(o + 0x98);
                *(s32 *)(o + 0x98) += *(s32 *)(t + 0x14);
                n--;
            }
        }
    } else {
        *(s32 *)(o + 0x84) = *(s16 *)(t + 0x18) << 12;
        *(s32 *)(o + 0x88) = *(s16 *)(t + 0x1A) << 12;
        *(s32 *)(o + 0x8C) = *(s16 *)(t + 0x1C) << 12;
        *(s32 *)(o + 0x94) = *(s32 *)(o + 0x98) = *(s32 *)(o + 0x9C) = 0;
        func_8009CA60(t);
    }
}

u8 *func_800AD9D0(u8 *, s32 *, s32 *, s32, s32);
void func_800ADF14(u8 *, u8 *);
s32 func_800AE02C(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    s16 *s = func_8009AAE0(a0, q[1]);
    s16 *d;
    u8 *r;
    s32 in[4];
    s32 out[4];
    d = func_8009AAE0(a0, q[2]);
    in[0] = s[0] << 12;
    in[2] = s[1] << 12;
    in[1] = s[2] << 12;
    r = func_800AD9D0(a0, in, out, q[3], 0x9CCC);
    *(u16 *)(r + 0x10) += *(u16 *)(a0 + 0x110);
    d[0] = out[0] >> 12;
    d[1] = out[2] >> 12;
    d[2] = out[1] >> 12;
    func_800ADF14(a0, r);
    *(s16 *)(a0 + 0x144) = q[3];
    return 4;
}

typedef struct { s32 x, y, z; } V3AE;
s16 *func_8009AAE0(u8 *, s32);
u8 *func_800ADBEC(u8 *, V3AE *, s32);
void func_800ADF14(u8 *, u8 *);
s32 func_800AE11C(u8 *p) {
    s16 *q = *(s16 **)(p + 0x108);
    s16 *r = func_8009AAE0(p, q[1]);
    V3AE v;
    u8 *o;
    v.x = r[0] << 12;
    v.z = r[1] << 12;
    v.y = r[2] << 12;
    o = func_800ADBEC(p, &v, q[2]);
    *(u16 *)(o + 0x10) += *(u16 *)(p + 0x110);
    func_800ADF14(p, o);
    *(s16 *)(p + 0x144) = q[2];
    return 3;
}

typedef struct { s32 x, y, z; } V3AE1;
s16 *func_8009AAE0(u8 *, s32);
u8 *func_800ADD8C(u8 *, V3AE1 *, s32);
void func_800ADF14(u8 *, u8 *);
s32 func_800AE1C0(u8 *p) {
    s16 *q = *(s16 **)(p + 0x108);
    s16 *r = func_8009AAE0(p, q[1]);
    V3AE1 v;
    u8 *o;
    v.x = r[0] << 12;
    v.z = r[1] << 12;
    v.y = r[2] << 12;
    o = func_800ADD8C(p, &v, q[2]);
    *(u16 *)(o + 0x10) += *(u16 *)(p + 0x110);
    func_800ADF14(p, o);
    *(s16 *)(p + 0x144) = q[2];
    return 3;
}

s32 func_800AE264(u8 *p) {
    u16 *d = (u16 *)func_8009AAE0(p, *(s16 *)(*(u8 **)(p + 0x108) + 2));
    d[0] = *(u16 *)(p + 0xA4);
    d[1] = *(u16 *)(p + 0xA8);
    d[2] = *(u16 *)(p + 0xA6);
    return 2;
}

s32 func_800AE2C0(u8 *p) {
    u16 *d = (u16 *)func_8009AAE0(p, *(s16 *)(*(u8 **)(p + 0x108) + 2));
    *(u16 *)(p + 0xA4) = d[0];
    *(u16 *)(p + 0xA8) = d[1];
    *(u16 *)(p + 0xA6) = d[2];
    return 2;
}

void func_800AE31C(u8 *a0) {
    s32 n = *(s32 *)(a0 + 0x10);
    s32 d = D_1F800010;
    u8 *o = *(u8 **)(a0 + 0xC);
    if (d < n) n = d;
    *(s32 *)(a0 + 0x24) += *(s32 *)(a0 + 0x14) * n;
    *(s32 *)(a0 + 0x28) += *(s32 *)(a0 + 0x18) * n;
    *(s32 *)(a0 + 0x2C) += *(s32 *)(a0 + 0x1C) * n;
    *(s16 *)(o + 0xA4) = (*(s32 *)(a0 + 0x24) >> 12) & 0xFFF;
    *(s16 *)(o + 0xA6) = (*(s32 *)(a0 + 0x28) >> 12) & 0xFFF;
    *(s16 *)(o + 0xA8) = (*(s32 *)(a0 + 0x2C) >> 12) & 0xFFF;
    if ((*(s32 *)(a0 + 0x10) -= n) <= 0) func_8009CA60(a0);
}

INCLUDE_RODATA("asm/ov_battle/nonmatchings/battle_800AA9DC", D_800A343C);

typedef struct { s16 x, y, z, pad; } SVAE3;
typedef struct { s32 x, y, z, pad; } VAE3;
s32 func_8009A9C0(u8 *, SVAE3 *, SVAE3 *);
s32 func_800AE3FC(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    s32 n = q[2];
    s16 *r;
    SVAE3 in;
    SVAE3 out;
    VAE3 v;
    u8 *t;
    s32 h;
    func_800ABF4C(a0, (s32)"Rot");
    r = func_8009AAE0(a0, q[1]);
    in.x = r[0] & 0xFFF;
    in.z = r[1] & 0xFFF;
    in.y = r[2] & 0xFFF;
    func_8009A9C0(a0 + 0xA4, &in, &out);
    v.x = (out.x << 12) / n;
    v.z = (out.z << 12) / n;
    v.y = (out.y << 12) / n;
    t = func_8009C9F4(a0, func_800AE31C);
    *(u8 **)(t + 0xC) = a0;
    *(s32 *)(t + 0x10) = n + *(s16 *)(a0 + 0x110);
    *(s32 *)(t + 0x14) = v.x;
    *(s32 *)(t + 0x18) = v.y;
    *(s32 *)(t + 0x1C) = v.z;
    *(s32 *)(t + 0x24) = *(s16 *)(a0 + 0xA4) << 12;
    *(s32 *)(t + 0x28) = *(s16 *)(a0 + 0xA6) << 12;
    *(s32 *)(t + 0x2C) = *(s16 *)(a0 + 0xA8) << 12;
    if (*(s16 *)(a0 + 0x110) < 0) {
        h = *(s16 *)(a0 + 0x110);
        *(s32 *)(t + 0x24) += *(s32 *)(t + 0x14) * (h >= 0 ? h : -h);
        h = *(s16 *)(a0 + 0x110);
        *(s32 *)(t + 0x28) += *(s32 *)(t + 0x18) * (h >= 0 ? h : -h);
        h = *(s16 *)(a0 + 0x110);
        *(s32 *)(t + 0x2C) += *(s32 *)(t + 0x1C) * (h >= 0 ? h : -h);
        *(s16 *)(a0 + 0xA4) = (*(s32 *)(t + 0x24) >> 12) & 0xFFF;
        *(s16 *)(a0 + 0xA6) = (*(s32 *)(t + 0x28) >> 12) & 0xFFF;
        *(s16 *)(a0 + 0xA8) = (*(s32 *)(t + 0x2C) >> 12) & 0xFFF;
    }
    return 3;
}

void func_800AE674(u8 *a0) {
    u8 *o = a0;
    u8 *t = *(u8 **)(a0 + 0xC);
    s32 n;
    s32 k;
    if (*(s16 *)(a0 + 0x10) == 0) {
        n = D_1F800010;
    } else {
        s16 m = *(s16 *)(a0 + 0x10);
        if (D_1F800010 < *(s16 *)(a0 + 0x10)) m = D_1F800010;
        n = m;
    }
    *(s32 *)(o + 0x24) += *(s32 *)(o + 0x14) * n;
    *(s32 *)(o + 0x28) += *(s32 *)(o + 0x18) * n;
    *(s32 *)(o + 0x2C) += *(s32 *)(o + 0x1C) * n;
    k = *(s16 *)(o + 0x12) * 0x6C;
    *(s16 *)(k + *(s32 *)(t + 0xB4) + 0x44) = (*(s32 *)(o + 0x24) >> 12) & 0xFFF;
    *(s16 *)(k + *(s32 *)(t + 0xB4) + 0x46) = (*(s32 *)(o + 0x28) >> 12) & 0xFFF;
    *(s16 *)(k + *(s32 *)(t + 0xB4) + 0x48) = (*(s32 *)(o + 0x2C) >> 12) & 0xFFF;
    if (*(s16 *)(o + 0x10) != 0) {
        *(s16 *)(o + 0x10) -= n;
        if (*(s16 *)(o + 0x10) <= 0) func_8009CA60(a0);
    }
}

typedef struct { s16 x, y, z, w; } Sv_hE7B0;
typedef struct { s32 x, y, z, w; } Vc_hE7B0;
typedef struct { u8 p[0x44]; Sv_hE7B0 v44; u8 p1[0x20]; } Pt_hE7B0;
typedef struct { s16 h0, h2, h4, h6; } Ev_hE7B0;
typedef struct { u8 p[0xB4]; Pt_hE7B0 *wB4; u8 p1[0x50]; Ev_hE7B0 *w108; } Ob_hE7B0;
typedef struct Nd_hE7B0 { s32 w0; struct Nd_hE7B0 *w4; s32 w8; Ob_hE7B0 *wC; s16 h10, h12; s32 w14, w18, w1C, w20, w24, w28, w2C; } Nd_hE7B0;
extern Nd_hE7B0 *func_8009CB34_hE7B0(Nd_hE7B0 *, void *) asm("func_8009CB34");
extern void func_8009CA60_hE7B0(Nd_hE7B0 *) asm("func_8009CA60");
extern u16 *func_8009AAE0_hE7B0(Ob_hE7B0 *, s32) asm("func_8009AAE0");
extern void func_8009A9C0_hE7B0(Sv_hE7B0 *, Sv_hE7B0 *, Sv_hE7B0 *) asm("func_8009A9C0");
extern Nd_hE7B0 *func_8009C9F4_hE7B0(Ob_hE7B0 *, void *) asm("func_8009C9F4");
extern s32 func_800AE674_hE7B0(void) asm("func_800AE674");
s32 func_800AE7B0(Ob_hE7B0 *p) {
    Sv_hE7B0 r;
    Sv_hE7B0 o;
    Vc_hE7B0 v;
    Ev_hE7B0 *e;
    Nd_hE7B0 *n, *pv, *k;
    s32 id, t;
    u16 *w;

    n = 0;
    e = p->w108;
    id = e->h2;
    t = e->h6;
    while ((n = func_8009CB34_hE7B0(n, func_800AE674_hE7B0)) != 0) {
        pv = n->w4;
        if (n->wC == p && n->h12 == id) {
            func_8009CA60_hE7B0(n);
            n = pv;
        }
    }
    w = func_8009AAE0_hE7B0(p, e->h4);
    r.x = w[0] & 0xFFF;
    r.z = w[1] & 0xFFF;
    r.y = w[2] & 0xFFF;
    if (t != 0) {
        func_8009A9C0_hE7B0(&p->wB4[id].v44, &r, &o);
        v.x = (o.x << 12) / t;
        v.z = (o.z << 12) / t;
        v.y = (o.y << 12) / t;
        k = func_8009C9F4_hE7B0(p, func_800AE674_hE7B0);
        k->wC = p;
        k->h10 = t;
        k->h12 = id;
        k->w14 = v.x;
        k->w18 = v.y;
        k->w1C = v.z;
        k->w24 = p->wB4[id].v44.x << 12;
        k->w28 = p->wB4[id].v44.y << 12;
        k->w2C = p->wB4[id].v44.z << 12;
    } else {
        p->wB4[id].v44 = r;
    }
    return 4;
}

s32 func_800AEA48(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    s32 j = q[1];
    u8 *p = 0;
    s16 *r;
    u8 *t;
    while ((p = func_8009CB34(p, func_800AE674)) != 0) {
        u8 *n = *(u8 **)(p + 4);
        if (*(u8 **)(p + 0xC) == a0 && *(s16 *)(p + 0x12) == j) {
            func_8009CA60(p);
            p = n;
        }
    }
    r = func_8009AAE0(a0, q[2]);
    t = func_8009C9F4(a0, func_800AE674);
    *(u8 **)(t + 0xC) = a0;
    *(s16 *)(t + 0x10) = 0;
    *(s16 *)(t + 0x12) = j;
    *(s32 *)(t + 0x14) = r[0] << 12;
    *(s32 *)(t + 0x18) = r[2] << 12;
    *(s32 *)(t + 0x1C) = r[1] << 12;
    *(s32 *)(t + 0x24) = *(s16 *)(j * 0x6C + *(s32 *)(a0 + 0xB4) + 0x44) << 12;
    *(s32 *)(t + 0x28) = *(s16 *)(j * 0x6C + *(s32 *)(a0 + 0xB4) + 0x46) << 12;
    *(s32 *)(t + 0x2C) = *(s16 *)(j * 0x6C + *(s32 *)(a0 + 0xB4) + 0x48) << 12;
    return 3;
}

typedef struct { u8 p[0x10]; s32 w10; } Q1_hEB98;
typedef struct { u8 p[0x48]; s16 h48; u8 p1[0x1A]; Q1_hEB98 *w64; } Pt_hEB98;
typedef struct { u8 p[0xB4]; Pt_hEB98 *wB4; } Ob_hEB98;
typedef struct { u8 p[0xC]; Ob_hEB98 *wC; s16 h10, h12, h14, h16; } Nd_hEB98;
extern s16 D_1F800010_hEB98 asm("D_1F800010");
extern void func_8009CA60_hEB98(Nd_hEB98 *) asm("func_8009CA60");
void func_800AEB98(Nd_hEB98 *n) {
    s32 d;
    Ob_hEB98 *o = n->wC;
    s16 t = n->h10;

    if (D_1F800010_hEB98 < n->h10) {
        t = D_1F800010_hEB98;
    }
    d = n->h16 * t;
    o->wB4->h48 += d;
    n->h10 -= D_1F800010_hEB98;
    if (n->h10 <= 0) {
        o->wB4->h48 = n->h14;
        if (n->h12 != 0) {
            o->wB4->w64->w10 &= ~1;
        }
        func_8009CA60_hEB98(n);
    }
}

typedef struct { s32 x, y, z, w; } V4_hEC64;
typedef struct { s16 x, y, z, w; } Sv_hEC64;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hEC64;
typedef struct { u8 p[0x48]; s16 h48; u8 p1[0x1A]; struct { u8 p[0x10]; s32 w10; } *w64; } Kb_hEC64;
typedef struct Nq_hEC64 { struct Nq_hEC64 *w0, *w4; s32 w8; u8 p[0x78]; V4_hEC64 v84, v94; s16 hA4, hA6, hA8; u8 p2[0xA]; Kb_hEC64 *wB4; u8 p3[0x50]; s16 *w108; s32 w10C; s16 h110; } Ow_hEC64;
typedef struct { u8 p[0xC]; Ow_hEC64 *wC; s16 h10, h12, h14, h16; } Nx_hEC64;
extern void func_800AEC64_hEC64(Ow_hEC64 *, s16, s16, s16) asm("func_800AEC64");
extern Nx_hEC64 *func_8009C9F4_hEC64(Ow_hEC64 *, void *) asm("func_8009C9F4");
extern void func_800AEB98_hEC64() asm("func_800AEB98");
void func_800AEC64_hEC64(Ow_hEC64 *n, s16 a, s16 b, s16 c) {
    s32 t = a + n->h110;
    Nx_hEC64 *q;

    if (t > 0) {
        q = func_8009C9F4_hEC64(n, func_800AEB98_hEC64);
        q->wC = n;
        q->h10 = t;
        q->h12 = c;
        q->h14 = b;
        q->h16 = (b - n->wB4->h48) / a;
        if (n->h110 < 0) {
            t = -n->h110;
            n->wB4->h48 += q->h16 * t;
        }
    } else {
        n->wB4->h48 = b;
        if (c != 0) {
            n->wB4->w64->w10 &= ~1;
        }
    }
}

void *func_8009CB34(void *, void *);
void func_8009CA60(void *);
void func_800AEB98();
void func_800AED98(u8 *a0) {
    u8 *p = 0;
    while ((p = func_8009CB34(p, func_800AEB98)) != 0) {
        u8 *n = *(u8 **)(p + 4);
        if (*(u8 **)(p + 0xC) == a0) {
            func_8009CA60(p);
            p = n;
        }
    }
}

typedef struct { s32 x, y, z, w; } V4_hEE04;
typedef struct { s16 x, y, z, w; } S4_hEE04;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hEE04;
typedef struct { u8 p[0x10]; u32 w10; } Fl_hEE04;
typedef struct { u8 p[0x48]; u16 h48; u8 p1[0x1A]; Fl_hEE04 *w64; } Md_hEE04;
typedef struct { s16 h0, h2, h4, h6, h8; } Cm_hEE04;
typedef struct { u8 p[0xB4]; Md_hEE04 *wB4; u8 p1[0x50]; Cm_hEE04 *w108; u8 p2[0xA2]; u16 h1AE; } Pl_hEE04;
extern void func_800AED98_hEE04(Pl_hEE04 *) asm("func_800AED98");
extern Pl_hEE04 **func_8003099C_hEE04(s32) asm("func_8003099C");
extern Pl_hEE04 **func_800309D0_hEE04(s32) asm("func_800309D0");
extern Pl_hEE04 **func_80030934_hEE04(s32) asm("func_80030934");
extern char *D_800A0F00_hEE04[] asm("D_800A0F00");
extern char D_800A3364_hEE04[] asm("D_800A3364");
extern void func_80029DD8_hEE04() asm("func_80029DD8");
extern void func_8009789C_hEE04(Pl_hEE04 *, s32, V4_hEE04 *) asm("func_8009789C");
extern void func_8009ABAC_hEE04(V4_hEE04 *, V4_hEE04 *, V4_hEE04 *, S4_hEE04 *) asm("func_8009ABAC");
extern s32 func_80027684_hEE04(s32, s32) asm("func_80027684");
extern void RotMatrix_hEE04(S4_hEE04 *, Mt_hEE04 *) asm("RotMatrix");
extern void ApplyMatrixLV_hEE04(Mt_hEE04 *, V4_hEE04 *, V4_hEE04 *) asm("ApplyMatrixLV");
extern void VectorNormal_hEE04(V4_hEE04 *, V4_hEE04 *) asm("VectorNormal");
extern void func_800AEC64_hEE04(Pl_hEE04 *, s32, s16, s32) asm("func_800AEC64");
s32 func_800AEE04(Pl_hEE04 *p) {
    Mt_hEE04 m;
    S4_hEE04 r;
    V4_hEE04 d, a, b;
    S4_hEE04 q;
    Pl_hEE04 **o;
    Cm_hEE04 *c;
    s32 t;

    func_800AED98_hEE04(p);
    c = p->w108;
    o = 0;
    switch (c->h2) {
    case 0:
        o = func_8003099C_hEE04(c->h4);
        break;
    case 1:
        o = func_800309D0_hEE04(c->h4);
        break;
    case 2:
        o = func_80030934_hEE04(c->h4);
        break;
    }
    if (o == 0) {
        func_80029DD8_hEE04(D_800A3364_hEE04, "PitchDown()", D_800A0F00_hEE04[c->h2]);
    }
    {
        Pl_hEE04 *e = *o;
        func_8009789C_hEE04(p, 9, &a);
        func_8009789C_hEE04(e, c->h6, &b);
    }
    a.x <<= 12;
    a.y <<= 12;
    a.z <<= 12;
    b.x <<= 12;
    b.y <<= 12;
    b.z <<= 12;
    func_8009ABAC_hEE04(&a, &b, &d, &q);
    r.y = -func_80027684_hEE04(-d.x, -d.z);
    r.z = 0;
    r.x = 0;
    RotMatrix_hEE04(&r, &m);
    ApplyMatrixLV_hEE04(&m, &d, &d);
    VectorNormal_hEE04(&d, &d);
    t = func_80027684_hEE04(d.z, -d.y);
    p->wB4->w64->w10 |= 1;
    p->h1AE = p->wB4->h48;
    func_800AEC64_hEE04(p, c->h8, t, 0);
    return 5;
}

void func_800AED98(u8 *);
void func_800AEC64(u8 *, s32, s32, s32);
s32 func_800AF024(u8 *p) {
    u8 *q = *(u8 **)(p + 0x108);
    func_800AED98(p);
    func_800AEC64(p, *(s16 *)(q + 2), *(s16 *)(p + 0x1AE), 1);
    return 2;
}

typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hF070;
typedef struct { s16 x, y, z, w; } Sv_hF070;
typedef struct { s32 x, y, z, w; } V4_hF070;
typedef struct { u8 p[0x10]; s32 w10; } M3_hF070;
typedef struct { u8 p[0x48]; u16 h48; u8 p1[0x1A]; M3_hF070 *w64; } M2_hF070;
typedef struct { s16 h0, h2, h4; } Lk_hF070;
typedef struct { u8 p[0xB4]; M2_hF070 *wB4; u8 p1[0x50]; Lk_hF070 *w108; u8 p2[0xA2]; u16 h1AE; } Ow_hF070;
extern void func_800AED98_hF070(Ow_hF070 *) asm("func_800AED98");
extern s16 *func_8009AAE0_hF070(Ow_hF070 *, s32) asm("func_8009AAE0");
extern void func_8009789C_hF070(Ow_hF070 *, s32, V4_hF070 *) asm("func_8009789C");
extern void func_8009ABAC_hF070(V4_hF070 *, V4_hF070 *, V4_hF070 *, Sv_hF070 *) asm("func_8009ABAC");
extern s32 func_80027684_hF070(s32, s32) asm("func_80027684");
extern void RotMatrix_hF070(Sv_hF070 *, Mt_hF070 *) asm("RotMatrix");
extern void ApplyMatrixLV_hF070(Mt_hF070 *, V4_hF070 *, V4_hF070 *) asm("ApplyMatrixLV");
extern void VectorNormal_hF070(V4_hF070 *, V4_hF070 *) asm("VectorNormal");
extern void func_800AEC64_hF070(Ow_hF070 *, s32, s16, s32) asm("func_800AEC64");
s32 func_800AF070(Ow_hF070 *o) {
    Mt_hF070 m;
    Sv_hF070 r;
    V4_hF070 u, v, w;
    Sv_hF070 q;
    Lk_hF070 *l;
    s16 *p;
    s16 t;

    func_800AED98_hF070(o);
    l = o->w108;
    p = func_8009AAE0_hF070(o, l->h2);
    func_8009789C_hF070(o, 9, &v);
    v.x <<= 12;
    v.y <<= 12;
    v.z <<= 12;
    w.x = p[0] << 12;
    w.z = p[1] << 12;
    w.y = p[2] << 12;
    func_8009ABAC_hF070(&v, &w, &u, &q);
    r.y = -func_80027684_hF070(-u.x, -u.z);
    r.z = 0;
    r.x = 0;
    RotMatrix_hF070(&r, &m);
    ApplyMatrixLV_hF070(&m, &u, &u);
    VectorNormal_hF070(&u, &u);
    t = func_80027684_hF070(u.z, -u.y);
    o->wB4->w64->w10 |= 1;
    o->h1AE = o->wB4->h48;
    func_800AEC64_hF070(o, l->h4, t, 0);
    return 3;
}

typedef struct { s32 x, y, z, w; } V4_hF1D8;
typedef struct { s16 x, y, z, w; } Sv_hF1D8;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hF1D8;
typedef struct { u8 p[0x48]; s16 h48; u8 p1[0x1A]; struct { u8 p[0x10]; s32 w10; } *w64; } Kb_hF1D8;
typedef struct Nq_hF1D8 { struct Nq_hF1D8 *w0, *w4; s32 w8; u8 p[0x78]; V4_hF1D8 v84, v94; s16 hA4, hA6, hA8; u8 p2[0xA]; Kb_hF1D8 *wB4; u8 p3[0x50]; s16 *w108; s32 w10C; s16 h110; } Ow_hF1D8;
typedef struct { u8 p[0xC]; Ow_hF1D8 *wC; s32 w10, w14, w18, w1C, w20, w24, w28, w2C; } Nx_hF1D8;
extern Nx_hF1D8 *func_800AF1D8_hF1D8(Ow_hF1D8 *, V4_hF1D8 *, s32) asm("func_800AF1D8");
extern Nx_hF1D8 *func_8009C9F4_hF1D8(Ow_hF1D8 *, void *) asm("func_8009C9F4");
extern void func_800AE31C_hF1D8() asm("func_800AE31C");
extern void func_8009AB28_hF1D8(V4_hF1D8 *, V4_hF1D8 *, V4_hF1D8 *, s32 *) asm("func_8009AB28");
extern s32 func_80027684_hF1D8(s32, s32) asm("func_80027684");
Nx_hF1D8 *func_800AF1D8_hF1D8(Ow_hF1D8 *n, V4_hF1D8 *b, s32 a)
{
  V4_hF1D8 u;
  V4_hF1D8 c;
  s32 d;
  s32 t;
  s32 e;
  Nx_hF1D8 *q;
  func_8009AB28_hF1D8(&n->v84, b, &c, &d);
  d = ((s16) (func_80027684_hF1D8(c.x, c.z) - 0x800)) - (n->hA6 & 0xFFF);
  if (__builtin_abs(d) >= 0x800)
  {
    if (d < 0)
    {
      d += 0x1000;
    }
    else
    {
      d -= 0x1000;
    }
  }
  *((s32 *) (&n->v94.x)) = c.x;
  e = d << 12;
  n->v94.z = c.z;
  t = a + n->h110;
  n->v94.y = 0;
  a = e / a;
  if (t <= 0)
  {
    n->hA6 += d;
    q = 0;
  }
  else
  {
    if (t)
    {
      q = func_8009C9F4_hF1D8(n, func_800AE31C_hF1D8);
      q->wC = n;
      q->w10 = t;
      q->w18 = a;
      t = (q->w1C = 0);
      q->w14 = t;
      q->w28 = n->hA6 << 12;
      q->w24 = (q->w2C = 0);
    }
    else
    {
      q = func_8009C9F4_hF1D8(n, func_800AE31C_hF1D8);
      q->wC = n;
      q->w10 = t;
      q->w18 = a;
      t = (q->w1C = 0);
      q->w14 = t;
      q->w28 = n->hA6 << 12;
      q->w24 = (q->w2C = 0);
    }
    if (n->h110 < 0)
    {
      t = -n->h110;
      q->w24 += q->w14 * t;
      q->w28 += q->w18 * t;
      q->w2C += q->w1C * t;
      n->hA4 = (q->w24 >> 12) & 0xFFF;
      n->hA6 = (q->w28 >> 12) & 0xFFF;
      n->hA8 = (q->w2C >> 12) & 0xFFF;
    }
  }
  return q;
}

void func_800AF1D8_l(u8 *, u8 *, s32) asm("func_800AF1D8");
void func_80029D9C(void);
s32 func_800AF3A8(u8 *p) {
    s16 *q = *(s16 **)(p + 0x108);
    s32 a = q[1];
    s32 b = q[2];
    char *s = "Look";
    u8 **o;
    func_800ABD88(p, (s32)s);
    func_800ABE24(p, (s32)s);
    func_800ABEB0(p, (s32)s);
    func_800ABF4C(p, (s32)s);
    o = func_800309D0(a);
    if (!o) func_80029D9C();
    func_800AF1D8_l(p, *o + 0x84, b);
    return 3;
}

typedef struct { s32 x, y, z; } V3AF;
s16 *func_8009AAE0(u8 *, s32);
void func_800AF1D8(u8 *, V3AF *, s32);
s32 func_800AF458(u8 *p) {
    s16 *q = *(s16 **)(p + 0x108);
    char *s = "LookPos";
    s16 *r;
    V3AF v;
    func_800ABEB0(p, (s32)s);
    func_800ABF4C(p, (s32)s);
    r = func_8009AAE0(p, q[1]);
    v.x = r[0] << 12;
    v.y = r[2] << 12;
    v.z = r[1] << 12;
    func_800AF1D8(p, &v, q[2]);
    return 3;
}

typedef struct { s16 x, y, z, w; } Sv0_hF4F4;
typedef struct { u8 p[4]; Sv0_hF4F4 v; } Sv2_hF4F4;
typedef struct { s32 x, y, z, w; } V4_hF4F4;
typedef struct { s16 x, y, z, w; } Sv_hF4F4;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hF4F4;
typedef struct { u8 p[0x48]; s16 h48; u8 p1[0x1A]; struct { u8 p[0x10]; s32 w10; } *w64; } Kb_hF4F4;
typedef struct Nq_hF4F4 { struct Nq_hF4F4 *w0, *w4; s32 w8; u8 p[0x78]; V4_hF4F4 v84, v94; s16 hA4, hA6, hA8; u8 p2[0xA]; Kb_hF4F4 *wB4; u8 p3[0x50]; s16 *w108; s32 w10C; s16 h110; } Ow_hF4F4;
extern s32 func_800AF4F4_hF4F4(Ow_hF4F4 *) asm("func_800AF4F4");
extern void *func_8003099C_hF4F4(s32) asm("func_8003099C");
extern void *func_800309D0_hF4F4(s32) asm("func_800309D0");
extern void *func_80030934_hF4F4(s32) asm("func_80030934");
extern u8 D_800A3364_hF4F4[] asm("D_800A3364");
extern s32 D_800A0F00_hF4F4[] asm("D_800A0F00");
extern void func_80029DD8_hF4F4() asm("func_80029DD8");
extern s16 *func_8009AAE0_hF4F4(Ow_hF4F4 *, s32) asm("func_8009AAE0");
extern void func_8009AB28_hF4F4(V4_hF4F4 *, V4_hF4F4 *, V4_hF4F4 *, s32 *) asm("func_8009AB28");
extern s32 func_80027684_hF4F4(s32, s32) asm("func_80027684");
extern Sv2_hF4F4 *func_800B54D0_hF4F4(Ow_hF4F4 *) asm("func_800B54D0");
extern s32 D_800A0F08_hF4F4 asm("D_800A0F08");
extern void func_800ABD88_hF4F4(Ow_hF4F4 *, char *) asm("func_800ABD88");
extern void func_800ABE24_hF4F4(Ow_hF4F4 *, char *) asm("func_800ABE24");
extern void func_800ABEB0_hF4F4(Ow_hF4F4 *, char *) asm("func_800ABEB0");
extern void func_800AC1D8_hF4F4(Ow_hF4F4 *, s32, Sv0_hF4F4 *) asm("func_800AC1D8");
s32 func_800AF4F4_hF4F4(Ow_hF4F4 *n) {
    Sv0_hF4F4 s;
    V4_hF4F4 d, v;
    s32 r;
    s32 t = n->w108[2];
    Sv2_hF4F4 *o;
    char *nm;

    if (t == 0) {
        t = 1;
        func_80029DD8_hF4F4("kz_RetMoveT()\n  RetMoveT\202\314Freme\203p\203\211\203\201\201[\203^\202\252\202O\202\360\216w\222\350\202\263\202\352\202\304\202\242\202\334\202\267\201B\n");
    }
    nm = "RetMoveT";
    func_800ABD88_hF4F4(n, nm);
    func_800ABE24_hF4F4(n, nm);
    func_800ABEB0_hF4F4(n, nm);
    o = func_800B54D0_hF4F4(n);
    if (!o) {
        func_80029DD8_hF4F4(D_800A3364_hF4F4, "kz_RetMoveT()", D_800A0F08_hF4F4);
    }
    s = o->v;
    v.x = s.x << 12;
    v.y = s.y << 12;
    v.z = s.z << 12;
    func_8009AB28_hF4F4(&n->v84, &v, &d, &r);
    r = r / t;
    n->v94.x = d.x * r;
    n->v94.z = d.z * r;
    n->v94.y = d.y * r;
    func_800AC1D8_hF4F4(n, t, &s);
    return 3;
}

s32 func_800AF688(void) {
    return 3;
}

void func_8009789C(s32, s32, s32);
void func_800AF690(u8 *p) {
    func_8009789C(**(s32 **)(p + 0x10), *(s32 *)(p + 0x14), *(s32 *)(p + 0xC) + 0x1C4);
}

u8 **func_8003099C_i(s32) asm("func_8003099C");
u8 **func_80030934(s32);
extern s32 D_800A0F00_i[] asm("D_800A0F00");
void func_80097D28(u8 *, s32, s32);
void func_800AF690();
s32 func_800AF6C4(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    s16 m = q[1];
    u16 k = q[3];
    u8 **o = 0;
    u8 *p;
    u8 *t;
    switch (m) {
    case 0:
        o = func_8003099C_i(q[2]);
        break;
    case 1:
        o = func_800309D0(q[2]);
        break;
    case 2:
        o = func_80030934(q[2]);
        break;
    }
    if (!o) func_80029DD8(D_800A3364, "kz_FaceLockOn()", D_800A0F00_i[q[1]]);
    func_8009789C((s32)*o, (s16)k, (s32)(a0 + 0x1C4));
    p = 0;
    while ((p = func_8009CB34(p, func_800AF690)) != 0) {
        u8 *n = *(u8 **)(p + 4);
        if (*(u8 **)(p + 0xC) == a0) {
            func_8009CA60(p);
            p = n;
        }
    }
    t = func_8009C9F4(a0, func_800AF690);
    *(u8 **)(t + 0xC) = a0;
    *(u8 ***)(t + 0x10) = o;
    *(s32 *)(t + 0x14) = (s16)k;
    func_80097D28(a0, 0, 0xE00);
    return 4;
}

void func_800AF690();
void func_80097F80(u8 *, s32);
s32 func_800AF83C(u8 *a0) {
    u8 *p = 0;
    while ((p = func_8009CB34(p, func_800AF690)) != 0) {
        u8 *n = *(u8 **)(p + 4);
        if (*(u8 **)(p + 0xC) == a0) {
            func_8009CA60(p);
            p = n;
        }
    }
    func_80097F80(a0, 0);
    return 1;
}

INCLUDE_RODATA("asm/ov_battle/nonmatchings/battle_800AA9DC", D_800A34D4);

typedef struct { s16 vx, vy, vz, pad; } SV_hF8B8;
typedef struct { s32 vx, vy, vz, pad; } V3_hF8B8;
typedef struct { s16 x, y, w, h; } RECT_hF8B8;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_hF8B8;
typedef struct { u8 p0[0x108]; s16 *w108; } Kz_hF8B8;
s16 *func_8009AAE0_hF8B8(Kz_hF8B8 *, s32) asm("func_8009AAE0");
extern char D_800A34D4_hF8B8[] asm("D_800A34D4");
extern char D_800A3508_hF8B8[] asm("D_800A3508");
u16 * func_80030968_hF8B8(Kz_hF8B8 *) asm("func_80030968");
void func_80029DD8_hF8B8(char *, char *, char *) asm("func_80029DD8");
extern s32 D_800A32CC_hF8B8 asm("D_800A32CC");
/* Script op: read the current attack's data. */
s32 func_800AF8B8(Kz_hF8B8 *k) {
    s16 *t = k->w108;
    u16 *p = func_80030968_hF8B8(k);
    s16 *a, *b;

    if (p == 0) {
        func_80029DD8_hF8B8(D_800A34D4_hF8B8, "Kz_GeAttackData()", D_800A3508_hF8B8);
        return 3;
    }
    {
        a = func_8009AAE0_hF8B8(k, t[1]);
        b = func_8009AAE0_hF8B8(k, t[2]);
        *a = p[1];
        *b = D_800A32CC_hF8B8;
    }
    return 3;
}

INCLUDE_RODATA("asm/ov_battle/nonmatchings/battle_800AA9DC", D_800A3508);

typedef struct { u8 b0, b1; } B2_hF954;
typedef struct { u8 p[4]; u8 t[1]; } Hk_hF954;
typedef struct { u8 p[2]; s16 h2; } Cm_hF954;
typedef struct { u8 p[0x108]; Cm_hF954 *w108; } Ac_hF954;
extern Hk_hF954 *func_8009AB14_hF954(Ac_hF954 *) asm("func_8009AB14");
extern Cm_hF954 *func_80030968_hF954(void) asm("func_80030968");
extern s32 D_800A32CC_hF954 asm("D_800A32CC");
extern s32 D_800A32D8_hF954 asm("D_800A32D8");
extern u16 *func_8009AAE0_hF954(Ac_hF954 *, s32) asm("func_8009AAE0");
extern char D_800A34D4_hF954[] asm("D_800A34D4");
extern char D_800A3508_hF954[] asm("D_800A3508");
extern void func_80029DD8_hF954() asm("func_80029DD8");
s32 func_800AF954(Ac_hF954 *a) {
    Cm_hF954 *c = a->w108;
    Hk_hF954 *h = func_8009AB14_hF954(a);
    Cm_hF954 *q = func_80030968_hF954();
    Cm_hF954 *n;
    u8 *e;
    u8 b;

    n = q;
    if (n == 0) {
        func_80029DD8_hF954(D_800A34D4_hF954, "Kz_GetHokanFrame()", D_800A3508_hF954);
        return 2;
    }
    e = &h->t[(((D_800A32CC_hF954 ^ 1) + (D_800A32D8_hF954 + 1) * 2) * 8 + q->h2 * 2 + D_800A32CC_hF954) * 2];
    b = *e;
    *func_8009AAE0_hF954(a, c->h2) = b;
    D_800A32D8_hF954 = n->h2;
    return 2;
}

s32 func_800AFA2C(void) {
    return 1;
}

void *func_800B5624(s32, s32);
extern s32 D_800A0F00[];
s16 *func_8009AAE0(u8 *, s32);
s32 func_800AFA34(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    u8 *s = func_800B5624((s32)a0, q[1]);
    if (s == 0) {
        func_80029DD8(D_800A3364, "kz_GetCommon()", D_800A0F00[q[1]]);
    }
    *func_8009AAE0(a0, q[2]) = *(u16 *)(s + 0x12);
    return 3;
}

void *func_800B5624(s32, s32);
extern s32 D_800A0F00[];
s16 *func_8009AAE0(u8 *, s32);
s32 func_800AFAC8(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    u8 *s = func_800B5624((s32)a0, q[1]);
    if (s == 0) {
        func_80029DD8(D_800A3364, "kz_GetHitType()", D_800A0F00[q[1]]);
    }
    *func_8009AAE0(a0, q[2]) = *(u16 *)(s + 0x10);
    return 3;
}

typedef struct { unsigned b0 : 1; } BF14;
void *func_800B5624(s32, s32);
extern s32 D_800A0F00[];
s16 *func_8009AAE0(u8 *, s32);
s32 func_800AFB5C(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    u8 *s = func_800B5624((s32)a0, q[1]);
    if (s == 0) {
        func_80029DD8(D_800A3364, "kz_GetDeath()", D_800A0F00[q[1]]);
    }
    *func_8009AAE0(a0, q[2]) = ((BF14 *)(s + 0x14))->b0;
    return 3;
}

void *func_800B5624(s32, s32);
extern s32 D_800A0F00[];
s16 *func_8009AAE0(u8 *, s32);
s32 func_800AFBF4(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    u8 *s = func_800B5624((s32)a0, q[1]);
    if (s == 0) {
        func_80029DD8(D_800A3364, "kz_GetStatusL()", D_800A0F00[q[1]]);
    }
    *func_8009AAE0(a0, q[2]) = *(u16 *)(s + 0x14);
    return 3;
}

void *func_800B5624(s32, s32);
extern s32 D_800A0F00[];
s16 *func_8009AAE0(u8 *, s32);
s32 func_800AFC88(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    u8 *s = func_800B5624((s32)a0, q[1]);
    if (s == 0) {
        func_80029DD8(D_800A3364, "kz_GetStatusH()", D_800A0F00[q[1]]);
    }
    *func_8009AAE0(a0, q[2]) = *(u16 *)(s + 0x16);
    return 3;
}

void *func_800B5624(s32, s32);
extern s32 D_800A0F00[];
s16 *func_8009AAE0(u8 *, s32);
s32 func_800AFD1C(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    u8 *s = func_800B5624((s32)a0, q[1]);
    if (s == 0) {
        func_80029DD8(D_800A3364, "kz_GetBtStatus0()", D_800A0F00[q[1]]);
    }
    *func_8009AAE0(a0, q[2]) = *(u16 *)(s + 0x20);
    return 3;
}

void *func_800B5624(s32, s32);
extern s32 D_800A0F00[];
s16 *func_8009AAE0(u8 *, s32);
s32 func_800AFDB0(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    u8 *s = func_800B5624((s32)a0, q[1]);
    if (s == 0) {
        func_80029DD8(D_800A3364, "kz_GetBtStatus1()", D_800A0F00[q[1]]);
    }
    *func_8009AAE0(a0, q[2]) = *(u16 *)(s + 0x22);
    return 3;
}

void *func_800B5624(s32, s32);
extern s32 D_800A0F00[];
s16 *func_8009AAE0(u8 *, s32);
s32 func_800AFE44(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    u8 *s = func_800B5624((s32)a0, q[1]);
    if (s == 0) {
        func_80029DD8(D_800A3364, "kz_GetBtStatus2()", D_800A0F00[q[1]]);
    }
    *func_8009AAE0(a0, q[2]) = *(u16 *)(s + 0x24);
    return 3;
}

void *func_800B5624(s32, s32);
extern s32 D_800A0F00[];
s16 *func_8009AAE0(u8 *, s32);
s32 func_800AFED8(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    u8 *s = func_800B5624((s32)a0, q[1]);
    if (s == 0) {
        func_80029DD8(D_800A3364, "kz_GetBtStatus3()", D_800A0F00[q[1]]);
    }
    *func_8009AAE0(a0, q[2]) = *(u16 *)(s + 0x26);
    return 3;
}

void *func_800B5624(s32, s32);
extern s32 D_800A0F00[];
s16 *func_8009AAE0(u8 *, s32);
s32 func_800AFF6C(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    u8 *s = func_800B5624((s32)a0, q[1]);
    if (s == 0) {
        func_80029DD8(D_800A3364, "kz_GetAttrib()", D_800A0F00[q[1]]);
    }
    *func_8009AAE0(a0, q[2]) = *(u8 *)(s + 0x1B);
    return 3;
}

void *func_800B5624(s32, s32);
extern s32 D_800A0F00[];
s16 *func_8009AAE0(u8 *, s32);
s32 func_800B0000(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    u8 *s = func_800B5624((s32)a0, q[1]);
    if (s == 0) {
        func_80029DD8(D_800A3364, "kz_GetMonBit()", D_800A0F00[q[1]]);
    }
    *func_8009AAE0(a0, q[2]) = *(u16 *)(s + 0x18) >> 15;
    return 3;
}

void *func_800B5624(s32, s32);
extern s32 D_800A0F00[];
s16 *func_8009AAE0(u8 *, s32);
s32 func_800B0098(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    u8 *s = func_800B5624((s32)a0, q[1]);
    if (s == 0) {
        func_80029DD8(D_800A3364, "kz_GetOption()", D_800A0F00[q[1]]);
    }
    *func_8009AAE0(a0, q[2]) = *(u16 *)(s + 0x28);
    return 3;
}

void *func_800B54D0(u8 *);
s32 func_800B012C(u8 *a0) {
    u8 *s0 = func_800B54D0(a0);
    if (s0 == 0) {
        func_80029DD8(D_800A3364, "kz_Erase()", D_800A0F08);
    }
    *(u32 *)(s0 + 0x14) &= ~2;
    return 2;
}

s16 *func_8009AAE0(u8 *, s32);
s32 func_800B0184(u8 *p) {
    s16 *r = func_8009AAE0(p, *(s16 *)(*(u8 **)(p + 0x108) + 2));
    *r = *(u16 *)(p + 0x146);
    return 2;
}

s32 func_800B01C8(u8 *p) {
    *(u16 *)(p + 0x146) = *(u16 *)(*(u8 **)(p + 0x108) + 2);
    return 2;
}

void func_80029DD8_4(char *, char *, s32, u8 *) asm("func_80029DD8");
s16 *func_8009AAE0(u8 *, s32);
s32 func_800B01E4(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    u8 *s = func_800B54D0(a0);
    if (!s) {
        func_80029DD8_4("%s\n  %s\x82\xC5\x8E\xA9\x95\xAA\x82\xCC\x8F\xEE\x95\xF1\x82\xAA\x8C\xA9\x82\xC2\x82\xA9\x82\xE8\x82\xDC\x82\xB9\x82\xF1\x82\xC5\x82\xB5\x82\xBD\x81\x42\n%x\n",
                        "kz_GetModelNum()", D_800A0F08, a0);
    }
    *func_8009AAE0(a0, q[1]) = *(u16 *)(s + 0x18) & 0x7FFF;
    return 2;
}

void *func_800B54D0(u8 *);
s32 func_800B0268(u8 *a0) {
    u8 *q = *(u8 **)(a0 + 0x108);
    u8 *s1 = func_800B54D0(a0);
    if (s1 == 0) {
        func_80029DD8(D_800A3364, "kz_GetPnum()", D_800A0F08);
    }
    *func_8009AAE0(a0, *(s16 *)(q + 2)) = (*(u32 *)(s1 + 0x14) >> 4) & 7;
    return 2;
}

typedef struct { s16 vx, vy, vz, pad; } SV_h02EC;
typedef struct { s32 vx, vy, vz, pad; } V3_h02EC;
typedef struct { s16 x, y, w, h; } RECT_h02EC;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_h02EC;
typedef struct { u8 p0[0x108]; s16 *w108; } Kz_h02EC;
s16 *func_8009AAE0_h02EC(Kz_h02EC *, s32) asm("func_8009AAE0");
extern char D_800A3364_h02EC[] asm("D_800A3364");
Kz_h02EC ** func_800309D0_h02EC(s32) asm("func_800309D0");
void func_80029DD8_h02EC(char *, char *, char *) asm("func_80029DD8");
extern char *D_800A0F04_h02EC asm("D_800A0F04");
/* Script op: number of targets, and which one this model is. */
s32 func_800B02EC(Kz_h02EC *k) {
    s16 *t = k->w108;
    s16 *a, *b;
    Kz_h02EC **p;
    s32 n, me;

    a = func_8009AAE0_h02EC(k, t[1]);
    b = func_8009AAE0_h02EC(k, t[2]);
    n = 0;
    me = -1;

    while (1) {
        p = func_800309D0_h02EC(n);
        if (p == 0) {
            break;
        }
        if (*p == k) {
            me = n;
        }
        n++;
    }
    *a = n;
    *b = me;
    if (me == -1) {
        func_80029DD8_h02EC(D_800A3364_h02EC, "kz_GetNumberTarget()", D_800A0F04_h02EC);
    }
    return 3;
}

void *func_800B54D0(u8 *);
s32 func_800B03B0(u8 *a0) {
    u8 *q = *(u8 **)(a0 + 0x108);
    u8 *s1 = func_800B54D0(a0);
    if (s1 == 0) {
        func_80029DD8(D_800A3364, "kz_CheckEquipGrandorion()", D_800A0F08);
    }
    *func_8009AAE0(a0, *(s16 *)(q + 2)) = (*(u32 *)(s1 + 0x14) >> 13) & 1;
    return 2;
}

void *func_800B54D0(u8 *);
s32 func_800B0434(u8 *a0) {
    u8 *q = *(u8 **)(a0 + 0x108);
    u8 *s1 = func_800B54D0(a0);
    if (s1 == 0) {
        func_80029DD8(D_800A3364, "kz_CheckEquipBraveShield()", D_800A0F08);
    }
    *func_8009AAE0(a0, *(s16 *)(q + 2)) = (*(u32 *)(s1 + 0x14) >> 14) & 1;
    return 2;
}

void *func_800B54D0(u8 *);
s32 func_800B04B8(u8 *a0) {
    u8 *q = *(u8 **)(a0 + 0x108);
    u8 *s1 = func_800B54D0(a0);
    if (s1 == 0) {
        func_80029DD8(D_800A3364, "kz_CheckEquipBraveGoods()", D_800A0F08);
    }
    *func_8009AAE0(a0, *(s16 *)(q + 2)) = (*(u32 *)(s1 + 0x14) >> 15) & 1;
    return 2;
}

void *func_800B5624(s32, s32);
extern s32 D_800A0F00[];
s16 *func_8009AAE0(u8 *, s32);
s32 func_800B053C(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    u8 *s = func_800B5624((s32)a0, q[1]);
    if (s == 0) {
        func_80029DD8(D_800A3364, "kz_GetBeta()", D_800A0F00[q[1]]);
    }
    *func_8009AAE0(a0, q[2]) = *(u16 *)(s + 0x2A);
    return 3;
}

void func_800962C4(u8 *, s32, s32);
void func_800962E0(u8 *, s32, s32);
void func_800B05D0(u8 *a0, s32 a1) {
    s32 n = a1;
    u8 *p = a0;
    u8 *o = *(u8 **)(p + 0xC);
    if (*(s16 *)(p + 0x10) == 0) {
        *(s16 *)(p + 0x10) = 1;
        *(s16 *)(p + 0x12) += *(s16 *)(p + 0x1A);
        func_800962C4(o, *(s16 *)(p + 0x14), 1);
        func_800962E0(o, *(s16 *)(p + 0x16), 1);
    } else {
        *(s16 *)(p + 0x10) = 0;
        *(s16 *)(p + 0x12) += *(s16 *)(p + 0x18);
        func_800962C4(o, *(s16 *)(p + 0x16), 1);
        func_800962E0(o, *(s16 *)(p + 0x14), 1);
    }
    if (*(s16 *)(p + 0x12) < 0) {
        if (n > 0) func_800B05D0(a0, n - 1);
        else if (*(s16 *)(p + 0x10) == 0) *(s16 *)(p + 0x12) = *(s16 *)(p + 0x1A);
        else *(s16 *)(p + 0x12) = *(s16 *)(p + 0x18);
    }
}

extern u16 D_1F800010_u asm("D_1F800010");
void func_800B05D0(u8 *, s32);
void func_800B06D4(u8 *p) {
    s16 v = *(u16 *)(p + 0x12) - D_1F800010_u;
    *(s16 *)(p + 0x12) = v;
    if (v < 0) {
        func_800B05D0(p, 8);
    }
}

s32 func_800B0718(u8 *a0) {
    u8 *q = *(u8 **)(a0 + 0x108);
    u16 x = *(u16 *)(q + 2);
    s16 xs = *(s16 *)(q + 2);
    s32 y = *(u16 *)(q + 4);
    s16 ys = *(s16 *)(q + 4);
    u8 *t = 0;
    u8 *p;
    /* drop any task already running for this actor with the same parameters */
    while ((t = func_8009CB34(t, func_800B06D4))) {
        u8 *nx = *(u8 **)(t + 4);
        p = t;
        if (*(u8 **)(p + 0xC) == a0 && *(s16 *)(p + 0x14) == xs && *(s16 *)(p + 0x16) == ys) {
            func_8009CA60(t);
            t = nx;
        }
    }
    p = func_8009C9F4(a0, func_800B06D4);
    *(u8 **)(p + 0xC) = a0;
    *(s16 *)(p + 0x10) = 0;
    *(s16 *)(p + 0x12) = 0;
    *(s16 *)(p + 0x14) = x;
    *(s16 *)(p + 0x16) = y;
    *(s16 *)(p + 0x18) = *(s16 *)(q + 6);
    *(s16 *)(p + 0x1A) = *(s16 *)(q + 8);
    return 5;
}

void func_800B06D4();
s32 func_800B0828(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    u8 *p = 0;
    while ((p = func_8009CB34(p, func_800B06D4)) != 0) {
        u8 *n = *(u8 **)(p + 4);
        if (*(u8 **)(p + 0xC) == a0 && *(s16 *)(p + 0x14) == q[1] && *(s16 *)(p + 0x16) == q[2]) {
            func_8009CA60(p);
            p = n;
        }
    }
    return 3;
}

typedef struct { u8 pad[0xDA]; struct { s16 h; u8 pad[34]; } e[2]; } SB08C8;
s32 func_800B08C8(SB08C8 *p) {
    s32 i = *(s16 *)(*(u8 **)((u8 *)p + 0x108) + 2);
    if (i < 2) {
        if (i >= 0) {
            p->e[i].h = 0;
            goto end;
        }
    }
    p->e[1].h = 0;
    p->e[0].h = 0;
end:
    return 2;
}

s32 func_800B0910(SB08C8 *p) {
    s32 i = *(s16 *)(*(u8 **)((u8 *)p + 0x108) + 2);
    if (i < 2) {
        if (i >= 0) {
            p->e[i].h = 1;
            goto end;
        }
    }
    p->e[1].h = 1;
    p->e[0].h = 1;
end:
    return 2;
}

void func_800961B8(s32, s32);
s32 func_800B0964(s32 a0) {
    u8 *q = *(u8 **)(a0 + 0x108);
    func_800961B8(a0, *(u16 *)(q + 2) | (*(s16 *)(q + 4) << 16));
    return 3;
}

void func_800961C8(u8 *, s32);
s32 func_800B0998(u8 *p) {
    u8 *q = *(u8 **)(p + 0x108);
    if (*(s16 *)(q + 2)) {
        func_80096190((s32)p, 2);
        func_800961C8(p, *(s16 *)(q + 2) - 1);
    } else {
        func_800961A4((s32)p, 2);
    }
    return 2;
}

s32 func_800B0A08(u8 *p) {
    u8 *q = *(u8 **)(p + 0x108);
    u16 a = *(u16 *)(q + 4);
    *(u16 *)(p + 0x74) = (*(u16 *)(p + 0x74) & 0xFFE0) |
        (((s16)(a & 0x100) >> 4) | ((*(u16 *)(q + 2) & 0x3FF) >> 6) | ((a & 0x200) << 2));
    return 3;
}

s32 func_800B0A50(u8 *p) {
    u8 *q = *(u8 **)(p + 0x108);
    *(u16 *)(p + 0x76) = (*(u16 *)(q + 4) << 6) | ((*(u16 *)(q + 2) >> 4) & 0x3F);
    return 3;
}

void func_80096190(s32, s32);
s32 func_800B0A7C(s32 a0) {
    func_80096190(a0, 0x200);
    return 1;
}

void func_800961A4(s32, s32);
s32 func_800B0A9C(s32 a0) {
    func_800961A4(a0, 0x200);
    return 1;
}

void *func_800B5624(s32, s32);
s32 func_800B0ABC(s32 a0) {
    void *s0 = func_800B5624(a0, 1);
    if (s0 == 0) {
        func_80029DD8(D_800A3364, "kz_CallDamage()", D_800A0F04);
    }
    func_800A9A98(s0);
    return 1;
}

extern char D_800A3364[];
extern s32 D_800A0F04;
s32 func_800B0B10(void) {
    register u8 *p asm("v0"); /* the caller leaves the target record in $v0 */
    u8 *t;

    t = func_800309D0(*(s16 *)(p + 2));
    if (t == 0) {
        func_80029DD8(D_800A3364, "kz_CallDamageTarget()", D_800A0F04);
    }
    func_800A9A98(t);
    return 2;
}

void *func_800B54D0(u8 *);
s32 func_800B0B68(u8 *a0) {
    u8 *s0 = func_800B54D0(a0);
    if (s0 == 0) {
        func_80029DD8(D_800A3364, "kz_ChgEye()", D_800A0F08);
    }
    if ((*(u32 *)(s0 + 0x14) >> 12) & 1) {
        func_800989A4((s32)a0, *(s16 *)(*(u8 **)(a0 + 0x108) + 2));
    }
    return 2;
}

void *func_800B54D0(u8 *);
s32 func_800B0BE8(u8 *a0) {
    u8 *s0 = func_800B54D0(a0);
    if (s0 == 0) {
        func_80029DD8(D_800A3364, "kz_BlinkOn()", D_800A0F08);
    }
    if ((*(u32 *)(s0 + 0x14) >> 12) & 1) {
        func_80096190((s32)a0, 0x400);
    }
    return 1;
}

void func_800989A4(s32, s32);
s32 func_800B0C5C(s32 a0) {
    func_800961A4(a0, 0x400);
    func_800989A4(a0, 0);
    return 1;
}

extern s32 D_800A32F4;
s32 func_8004227C(s32, s32, s32);
void func_80032D40(s32);
s32 func_800B0C94(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    s32 key = q[1] | (q[2] << 16);
    if ((D_800A32F4 & 0xFFFFFF) != (key & 0xFFFFFF)) {
        s32 h = 0;
        u8 *t = *(u8 **)(*(u8 **)a0 + 0x18);
        if (t) {
            h = func_8004227C(0xC, key, *(s32 *)(t + 8) & 0x3F);
        }
        if (h) {
            func_80032D40(h);
        } else {
            func_800329B8(key);
        }
        D_800A32F4 = key;
    }
    return 3;
}

void func_80032D78(s32);
s32 func_800B0D40(void) {
    func_80032D78(0);
    return 1;
}

extern s32 D_800A32DC;
extern u8 *D_800A32D4;
extern u8 *D_8006AF4C;
s32 func_8004227C(s32, s32, s32);
void func_8002A200(u8 *, s32);
void func_8002A228(s32);
s32 func_800B0D60(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    s32 h = 0;
    s32 key = q[1] | (q[2] << 16);
    if ((D_800A32DC & 0xFFFFFF) != (key & 0xFFFFFF)) {
        u8 *t = D_800A32D4;
        if (t || (t = D_8006AF4C)) {
            h = func_8004227C(0x10, key, *(s32 *)(t + 8) & 0x3F);
        }
        if (h) {
            func_8002A200(func_80041F6C_(h), *(s32 *)(h + 4));
        } else {
            func_8002A228(key);
        }
        D_800A32DC = key;
    }
    return 3;
}

extern u8 *D_800A32D4;
extern u8 *D_8006AF4C;
s32 func_8004227C(s32, s32, s32);
void func_8002A200(u8 *, s32);
void func_8002A228(s32);
s32 func_800B0E2C(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    s32 h = 0;
    s32 key = q[1] | (q[2] << 16);
    u8 *t = D_800A32D4;
    if (t || (t = D_8006AF4C)) {
        h = func_8004227C(0x10, key, *(s32 *)(t + 8) & 0x3F);
    }
    if (h) {
        func_8002A200(func_80041F6C_(h), *(s32 *)(h + 4));
    } else {
        func_8002A228(key);
    }
    return 3;
}

extern s32 D_800A32DC;
s32 func_800B0ED0(void) {
    D_800A32DC = 0;
    return 1;
}

typedef struct { s32 x, y, z, w; } V4_h0EE0;
typedef struct { u8 p[0x48]; s16 h48; u8 p1[0x1A]; struct { u8 p[0x10]; s32 w10; } *w64; } Kb_h0EE0;
typedef struct Nq_h0EE0 { struct Nq_h0EE0 *w0, *w4; s32 w8; u8 p[0x78]; V4_h0EE0 v84, v94; s16 hA4, hA6, hA8; u8 p2[0xA]; Kb_h0EE0 *wB4; u8 p3[0x50]; s16 *w108; s32 w10C; s16 h110; } Ow_h0EE0;
typedef struct { u8 r, g, b, c; } Cl_h0EE0;
typedef struct Nv_h0EE0 { u8 p[0xC]; Ow_h0EE0 *wC; s16 h10, h12, h14, h16, h18, h1A, h1C, h1E, h20, h22; Cl_h0EE0 c24; } Nq_h0EE0;
typedef struct { u32 addr : 24; u32 len : 8; } Tg_h0EE0;
typedef struct { u8 p[3]; u8 len; u8 r, g, b, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } F4_h0EE0;
typedef struct { u8 p[3]; u8 len; u32 w4; } Dm_h0EE0;
extern u8 *D_1F800014_h0EE0 asm("D_1F800014");
extern struct { s16 v; } S1F800010_h0EE0 asm("D_1F800010");
extern u32 D_1F80000C_h0EE0 asm("D_1F80000C");
extern u32 *D_8007EE0C_h0EE0 asm("D_8007EE0C");
void func_800B0EE0(Nq_h0EE0 *n) {
    Cl_h0EE0 c;
    s32 x, y, z;
    s32 t;
    F4_h0EE0 *p;
    Dm_h0EE0 *m;
    Nq_h0EE0 *q;
    s32 nw;

    q = n;
    n->h10 = -S1F800010_h0EE0.v + n->h10;
    t = S1F800010_h0EE0.v;
    if (n->h10 <= 0) {
        func_8009CA60(n);
        return;
    }
    x = q->h1C * t;
    y = q->h1E * t;
    z = q->h20 * t;
    q->h14 += x;
    q->h16 += y;
    q->h18 += z;
    c.r = (u16)q->h14 >> 4;
    c.g = (u16)q->h16 >> 4;
    c.b = (u16)q->h18 >> 4;
    p = (F4_h0EE0 *)D_1F800014_h0EE0;
    if ((u32)p + 0x20 < D_1F80000C_h0EE0) {
        D_1F800014_h0EE0 = (u8 *)(p + 1);
        p->x0 = 0;
        p->y0 = 0;
        p->x1 = 0x140;
        p->y1 = 0;
        p->x2 = 0;
        p->y2 = 0xE0;
        p->x3 = 0x140;
        p->y3 = 0xE0;
        *(u32 *)&p->r = *(u32 *)&c;
        p->len = 5;
        p->code = 0x28;
        nw = ((Tg_h0EE0 *)D_8007EE0C_h0EE0)->addr;
        ((Tg_h0EE0 *)p)->addr = nw;
        ((Tg_h0EE0 *)D_8007EE0C_h0EE0)->addr = (u32)p;
        if (q->h12 != 0) {
            p->code |= 2;
            m = (Dm_h0EE0 *)D_1F800014_h0EE0;
            D_1F800014_h0EE0 = (u8 *)(m + 1);
            m->len = 1;
            m->w4 = (((q->h12 - 1) << 5) & 0x9FF) | 0xE1000200;
            ((Tg_h0EE0 *)m)->addr = ((Tg_h0EE0 *)D_8007EE0C_h0EE0)->addr;
            ((Tg_h0EE0 *)D_8007EE0C_h0EE0)->addr = (u32)m;
        }
    }
}

typedef struct { s32 x, y, z, w; } V4_h10D0;
typedef struct { s16 x, y, z, w; } Sv_h10D0;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h10D0;
typedef struct { u8 p[0x48]; s16 h48; u8 p1[0x1A]; struct { u8 p[0x10]; s32 w10; } *w64; } Kb_h10D0;
typedef struct Nq_h10D0 { struct Nq_h10D0 *w0, *w4; s32 w8; u8 p[0x78]; V4_h10D0 v84, v94; s16 hA4, hA6, hA8; u8 p2[0xA]; Kb_h10D0 *wB4; u8 p3[0x50]; s16 *w108; s32 w10C; s16 h110; } Ow_h10D0;
typedef struct { u8 r, g, b, c; } Cl_h10D0;
typedef struct Nv_h10D0 { u8 p[0xC]; Ow_h10D0 *wC; s16 h10, h12, h14, h16, h18, h1A, h1C, h1E, h20, h22; Cl_h10D0 c24; } Nq_h10D0;
extern s32 func_800B10D0_h10D0(Ow_h10D0 *) asm("func_800B10D0");
extern Nq_h10D0 *func_8009C9F4_h10D0(Ow_h10D0 *, void *) asm("func_8009C9F4");
extern void func_800B0EE0_h10D0() asm("func_800B0EE0");
s32 func_800B10D0_h10D0(Ow_h10D0 *n) {
    Cl_h10D0 c, d;
    s16 *p = n->w108;
    s16 t = p[1];
    Nq_h10D0 *q;

    if (t > 0) {
        q = func_8009C9F4_h10D0(n, func_800B0EE0_h10D0);
        q->wC = n;
        q->h10 = t + n->h110;
        q->h12 = p[2];
        *(u32 *)&c = (u16)p[3] | (p[4] << 16);
        *(u32 *)&d = (u16)p[5] | (p[6] << 16);
        q->h14 = c.r << 4;
        q->h16 = c.g << 4;
        q->h18 = c.b << 4;
        q->h1C = ((d.r - c.r) << 4) / t;
        q->h1E = ((d.g - c.g) << 4) / t;
        q->h20 = ((d.b - c.b) << 4) / t;
        q->c24 = d;
        if (n->h110 < 0) {
            q->h14 += q->h1C * -n->h110;
            q->h16 += q->h1E * -n->h110;
            q->h18 += q->h20 * -n->h110;
        }
    }
    return 7;
}

typedef struct { u8 p[0xC]; u32 wC; s16 h10; u8 p1[2]; u8 *w14; } Sc_h12F4;
typedef struct { u8 p[0x2C]; u32 w2C; } Kz_h12F4;
typedef struct { u8 r, g, b, c; } Cl_h12F4;
typedef struct Nq_h12F4 { struct Nq_h12F4 *w0, *w4; s32 w8; Kz_h12F4 *wC; s16 h10, h12, h14, h16, h18, h1A, h1C, h1E, h20, h22; u32 w24; } Nq_h12F4;
extern s16 D_1F800010_h12F4 asm("D_1F800010");
typedef struct { u8 p[0x10]; s16 h10; } Spd_h12F4;
typedef struct { s16 h; } Sph_h12F4;
typedef struct { u32 w; } Spw_h12F4;
void func_800B12F4(Nq_h12F4 *n) {
    Cl_h12F4 c;
    Nq_h12F4 *q = n;
    Kz_h12F4 *k = n->wC;
    s32 x, y, z;
    s16 t = ((s32)n->h10 > (s32)D_1F800010_h12F4) ? D_1F800010_h12F4 : (s32)n->h10;

    x = n->h1C * t;
    y = n->h1E * t;
    z = n->h20 * t;
    n->h14 += x;
    n->h16 += y;
    n->h18 += z;
    if (n->h14 < 0) {
        n->h14 = 0;
    } else if (n->h14 >= 0x1000) {
        n->h14 = 0xFF0;
    }
    if (q->h16 < 0) {
        q->h16 = 0;
    } else if (q->h16 >= 0x1000) {
        q->h16 = 0xFF0;
    }
    if (q->h18 < 0) {
        q->h18 = 0;
    } else if (q->h18 >= 0x1000) {
        q->h18 = 0xFF0;
    }
    c.r = (u16)q->h14 >> 4;
    c.g = (u16)q->h16 >> 4;
    c.b = (u16)q->h18 >> 4;
    c.c = 0;
    *(u32 *)((u8 *)k + 0x2C) = *(u32 *)&c;
    q->h10 -= D_1F800010_h12F4;
    if (q->h10 <= 0) {
        k->w2C = q->w24;
        func_8009CA60(n);
    }
}

typedef struct { u8 r, g, b, c; } Cl_h1460;
typedef struct { u8 p[0x18]; u16 h18, h1A; u8 p1[6]; s16 h22; u8 p2[6]; s16 h2A; u32 w2C; u8 p3[4]; Cl_h1460 c34[0x35]; s16 *w108; s32 w10C; s16 h110; } Ok_h1460;
typedef struct Nq_h1460 { struct Nq_h1460 *w0, *w4; s32 w8; Ok_h1460 *wC; s16 h10, h12, h14, h16, h18, h1A, h1C, h1E, h20, h22; Cl_h1460 c24; } Nq_h1460;
extern s32 func_800B1460_h1460(Ok_h1460 *) asm("func_800B1460");
extern Nq_h1460 *func_8009CB34_h1460(Nq_h1460 *, void *) asm("func_8009CB34");
extern Nq_h1460 *func_8009C9F4_h1460(Ok_h1460 *, void *) asm("func_8009C9F4");
extern void func_8009CA60_h1460(Nq_h1460 *) asm("func_8009CA60");
extern void func_800B12F4_h1460() asm("func_800B12F4");
extern void func_800961B8_h1460(Ok_h1460 *, s32) asm("func_800961B8");
extern void func_80096190_h1460(Ok_h1460 *, s32) asm("func_80096190");
extern void func_800961C8_h1460(Ok_h1460 *, s32) asm("func_800961C8");
extern void func_800961A4_h1460(Ok_h1460 *, s32) asm("func_800961A4");
s32 func_800B1460_h1460(Ok_h1460 *k) {
    Cl_h1460 c, e;
    Nq_h1460 *n, *q, *r;
    s16 *a;
    s32 h;
    s16 t;
    s16 x, y, z;

    r = 0;
    while ((r = func_8009CB34_h1460(r, func_800B12F4_h1460)) != 0) {
        q = r->w4;
        if (r->wC == k) {
            func_8009CA60_h1460(r);
            r = q;
        }
    }
    a = k->w108;
    h = a[1];
    t = a[1];
    if (h > 0) {
        n = func_8009C9F4_h1460(k, func_800B12F4_h1460);
        n->wC = k;
        n->h10 = t;
        n->h12 = a[2];
        *(u32 *)&c = (u16)a[3] | (a[4] << 16);
        *(u32 *)&e = (u16)a[5] | (a[6] << 16);
        n->h14 = c.r << 4;
        n->h16 = c.g << 4;
        n->h18 = c.b << 4;
        n->h1C = ((e.r - c.r) << 4) / h;
        n->h1E = ((e.g - c.g) << 4) / h;
        n->h20 = ((e.b - c.b) << 4) / h;
        n->c24 = e;
        k->w2C = *(u32 *)&c;
        if (k->h110 < 0) {
            if ((s16)(t + k->h110) > 0) {
                s16 m = -k->h110;

                x = n->h1C * m;
                y = n->h1E * m;
                z = n->h20 * m;
                n->h14 += x;
                n->h16 += y;
                n->h18 += z;
                c.r = (u16)n->h14 >> 4;
                c.g = (u16)n->h16 >> 4;
                c.b = (u16)n->h18 >> 4;
                c.c = 0;
                k->w2C = *(u32 *)&c;
                n->h10 -= m;
            } else {
                func_800961B8_h1460(k, (u16)a[5] | (a[6] << 16));
                func_8009CA60_h1460(n);
            }
        }
    } else {
        func_800961B8_h1460(k, (u16)a[5] | (a[6] << 16));
    }
    if (a[2] != 0) {
        func_80096190_h1460(k, 2);
        func_800961C8_h1460(k, a[2] - 1);
    } else {
        func_800961A4_h1460(k, 2);
    }
    return 7;
}

typedef struct { u8 r, g, b, c; } Cl_h1790;
typedef struct { u8 p[0x34]; Cl_h1790 c34[4]; } Kz_h1790;
typedef struct Nq_h1790 { struct Nq_h1790 *w0, *w4; s32 w8; Kz_h1790 *wC; s16 h10, h12, h14, h16, h18, h1A, h1C, h1E, h20, h22; Cl_h1790 c24; } Nq_h1790;
extern s16 D_1F800010_h1790 asm("D_1F800010");
void func_800B1790(Nq_h1790 *n) {
    s32 unused[2];
    Nq_h1790 *q = n;
    Kz_h1790 *k = n->wC;
    s32 x, y, z;
    s16 t = ((s32)n->h10 > (s32)D_1F800010_h1790) ? D_1F800010_h1790 : (s32)n->h10;

    x = n->h1C * t;
    y = n->h1E * t;
    z = n->h20 * t;
    n->h14 += x;
    n->h16 += y;
    n->h18 += z;
    if (n->h14 < 0) {
        n->h14 = 0;
    } else if (n->h14 >= 0x1000) {
        n->h14 = 0xFF0;
    }
    if (q->h16 < 0) {
        q->h16 = 0;
    } else if (q->h16 >= 0x1000) {
        q->h16 = 0xFF0;
    }
    if (q->h18 < 0) {
        q->h18 = 0;
    } else if (q->h18 >= 0x1000) {
        q->h18 = 0xFF0;
    }
    k->c34[q->h12].r = (u16)q->h14 >> 4;
    k->c34[q->h12].g = (u16)q->h16 >> 4;
    k->c34[q->h12].b = (u16)q->h18 >> 4;
    q->h10 -= D_1F800010_h1790;
    if (q->h10 <= 0) {
        k->c34[q->h12].r = q->c24.r;
        k->c34[q->h12].g = q->c24.g;
        k->c34[q->h12].b = q->c24.b;
        func_8009CA60(n);
    }
}

typedef struct { u8 r, g, b, c; } Cl_h1940;
typedef struct { u8 p[0x18]; u16 h18, h1A; u8 p1[6]; s16 h22; u8 p2[6]; s16 h2A; u32 w2C; u8 p3[4]; Cl_h1940 c34[0x35]; s16 *w108; s32 w10C; s16 h110; } Ok_h1940;
typedef struct Nq_h1940 { struct Nq_h1940 *w0, *w4; s32 w8; Ok_h1940 *wC; s16 h10, h12, h14, h16, h18, h1A, h1C, h1E, h20, h22; Cl_h1940 c24; } Nq_h1940;
extern s32 func_800B1940_h1940(Ok_h1940 *) asm("func_800B1940");
extern Nq_h1940 *func_8009CB34_h1940(Nq_h1940 *, void *) asm("func_8009CB34");
extern Nq_h1940 *func_8009C9F4_h1940(Ok_h1940 *, void *) asm("func_8009C9F4");
extern void func_8009CA60_h1940(Nq_h1940 *) asm("func_8009CA60");
extern void func_800B1790_h1940() asm("func_800B1790");
extern void func_800962C4_h1940(Ok_h1940 *, s32, s32) asm("func_800962C4");
extern void func_800962E0_h1940(Ok_h1940 *, s32, s32) asm("func_800962E0");
s32 func_800B1940_h1940(Ok_h1940 *k) {
    Cl_h1940 c, e;
    Nq_h1940 *n, *q, *r;
    s16 *a = k->w108;
    s16 t = a[2];
    s16 i = a[1];
    s32 h = a[1];
    s16 x, y, z;

    r = 0;
    while ((r = func_8009CB34_h1940(r, func_800B1790_h1940)) != 0) {
        q = r->w4;
        n = r;
        if (r->wC == k && r->h12 == h) {
            func_8009CA60_h1940(r);
            r = q;
        }
    }
    *(u32 *)&c = (u16)a[4] | ((u16)a[5] << 16);
    *(u32 *)&e = (u16)a[6] | ((u16)a[7] << 16);
    if (t > 0) {
        n = func_8009C9F4_h1940(k, func_800B1790_h1940);
        n->wC = k;
        n->h10 = t;
        n->h12 = i;
        n->h14 = c.r << 4;
        n->h16 = c.g << 4;
        n->h18 = c.b << 4;
        n->h1C = ((e.r - c.r) << 4) / t;
        n->h1E = ((e.g - c.g) << 4) / t;
        n->h20 = ((e.b - c.b) << 4) / t;
        n->c24 = e;
        k->c34[i].r = c.r;
        k->c34[i].g = c.g;
        k->c34[i].b = c.b;
        if (k->h110 < 0) {
            if ((s16)(t + k->h110) > 0) {
                s16 m = -k->h110;

                x = n->h1C * m;
                y = n->h1E * m;
                z = n->h20 * m;
                n->h14 += x;
                n->h16 += y;
                n->h18 += z;
                c.r = n->h14 >> 4;
                c.g = (u16)n->h16 >> 4;
                c.b = (u16)n->h18 >> 4;
                c.c = 0;
                k->c34[i].r = c.r;
                k->c34[i].g = c.g;
                k->c34[i].b = c.b;
                n->h10 -= m;
            } else {
                k->c34[i].r = e.r;
                k->c34[i].g = e.g;
                k->c34[i].b = e.b;
                func_8009CA60_h1940(n);
            }
        }
    } else {
        k->c34[i].r = e.r;
        k->c34[i].g = e.g;
        k->c34[i].b = e.b;
    }
    if (a[3] != 0) {
        func_800962C4_h1940(k, i, 2);
        func_800962C4_h1940(k, i, (a[3] - 1) << 2);
    } else {
        func_800962E0_h1940(k, i, 2);
    }
    return 8;
}

typedef struct { u8 p[0xC]; u32 wC; s16 h10; u8 p1[2]; u8 *w14; } Sc_h1D0C;
typedef struct { u8 p[0x2C]; u32 w2C; } Kz_h1D0C;
typedef struct { u8 r, g, b, c; } Cl_h1D0C;
typedef struct Nq_h1D0C { struct Nq_h1D0C *w0, *w4; s32 w8; Kz_h1D0C *wC; s16 h10, h12, h14, h16, h18, h1A, h1C, h1E, h20, h22; u32 w24; } Nq_h1D0C;
extern s16 D_1F800010_h1D0C asm("D_1F800010");
extern void func_800961A4_h1D0C(Kz_h1D0C *, s32) asm("func_800961A4");
extern void func_800961C8_h1D0C(Kz_h1D0C *, s32) asm("func_800961C8");
extern void func_80096180_h1D0C(Kz_h1D0C *) asm("func_80096180");
typedef struct { u8 p[0x10]; s16 h10; } Spd_h1D0C;
typedef struct { s16 h; } Sph_h1D0C;
typedef struct { u32 w; } Spw_h1D0C;
void func_800B1D0C(Nq_h1D0C *n) {
    Cl_h1D0C c;
    Nq_h1D0C *q = n;
    Kz_h1D0C *k = n->wC;
    s32 x, y, z;
    s16 t = ((s32)n->h10 > (s32)D_1F800010_h1D0C) ? D_1F800010_h1D0C : (s32)n->h10;

    x = n->h1C * t;
    y = n->h1E * t;
    z = n->h20 * t;
    n->h14 += x;
    n->h16 += y;
    n->h18 += z;
    if (n->h14 < 0) {
        n->h14 = 0;
    } else if (n->h14 >= 0x1000) {
        n->h14 = 0xFF0;
    }
    if (q->h16 < 0) {
        q->h16 = 0;
    } else if (q->h16 >= 0x1000) {
        q->h16 = 0xFF0;
    }
    if (q->h18 < 0) {
        q->h18 = 0;
    } else if (q->h18 >= 0x1000) {
        q->h18 = 0xFF0;
    }
    c.r = (u16)q->h14 >> 4;
    c.g = (u16)q->h16 >> 4;
    c.b = (u16)q->h18 >> 4;
    c.c = 0;
    *(u32 *)((u8 *)k + 0x2C) = *(u32 *)&c;
    q->h10 -= D_1F800010_h1D0C;
    if (q->h10 <= 0) {
        k->w2C = q->w24;
        func_800961A4_h1D0C(k, 2);
        func_800961C8_h1D0C(k, 0);
        func_80096180_h1D0C(k);
        func_8009CA60(n);
    }
}

typedef struct { u8 r, g, b, c; } Cl_h1EA4;
typedef struct { u8 p[0x14]; u32 w14; } Sv2_h1EA4;
typedef struct { u8 p[0x2C]; u32 w2C; u8 p3[0x4A]; s16 h7A; u8 p4[0x8C]; s16 *w108; s32 w10C; s16 h110; } Ok_h1EA4;
typedef struct Nq_h1EA4 { struct Nq_h1EA4 *w0, *w4; s32 w8; Ok_h1EA4 *wC; s16 h10, h12, h14, h16, h18, h1A, h1C, h1E, h20, h22; Cl_h1EA4 c24; } Nq_h1EA4;
extern s32 func_800B1EA4_h1EA4(Ok_h1EA4 *) asm("func_800B1EA4");
extern Nq_h1EA4 *func_8009CB34_h1EA4(Nq_h1EA4 *, void *) asm("func_8009CB34");
extern Nq_h1EA4 *func_8009C9F4_h1EA4(Ok_h1EA4 *, void *) asm("func_8009C9F4");
extern void func_8009CA60_h1EA4(Nq_h1EA4 *) asm("func_8009CA60");
extern void func_800B1D0C_h1EA4() asm("func_800B1D0C");
extern void func_80096190_h1EA4(Ok_h1EA4 *, s32) asm("func_80096190");
extern u8 D_8009EAA8_h1EA4[] asm("D_8009EAA8");
extern void func_80096178_h1EA4(Ok_h1EA4 *, void *) asm("func_80096178");
extern Sv2_h1EA4 *func_800B54D0_h1EA4(Ok_h1EA4 *) asm("func_800B54D0");
extern void func_80029DD8_h1EA4() asm("func_80029DD8");
extern u8 D_800A3364_h1EA4[] asm("D_800A3364");
extern s32 D_800A0F00_h1EA4[] asm("D_800A0F00");
extern void func_800961A4_h1EA4(Ok_h1EA4 *, s32) asm("func_800961A4");
extern void func_800961C8_h1EA4(Ok_h1EA4 *, s32) asm("func_800961C8");
extern void func_80096180_h1EA4(Ok_h1EA4 *) asm("func_80096180");
s32 func_800B1EA4_h1EA4(Ok_h1EA4 *k) {
    Cl_h1EA4 c, e;
    Nq_h1EA4 *n, *q, *r;
    Sv2_h1EA4 *o;
    s32 v;
    s16 *a;
    s16 t;

    r = 0;
    while ((r = func_8009CB34_h1EA4(r, func_800B1D0C_h1EA4)) != 0) {
        q = r->w4;
        if (r->wC == k) {
            func_8009CA60_h1EA4(r);
            r = q;
        }
    }
    a = k->w108;
    t = a[1];
    if (t + k->h110 > 0) {
        n = func_8009C9F4_h1EA4(k, func_800B1D0C_h1EA4);
        n->wC = k;
        n->h10 = t;
        *(u32 *)&c = (u16)a[2] | (a[3] << 16);
        *(u32 *)&e = (u16)a[4] | (a[5] << 16);
        n->h14 = c.r << 4;
        n->h16 = c.g << 4;
        n->h18 = c.b << 4;
        n->h1C = ((e.r - c.r) << 4) / t;
        n->h1E = ((e.g - c.g) << 4) / t;
        n->h20 = ((e.b - c.b) << 4) / t;
        n->c24 = e;
        if (k->h110 < 0) {
            s16 x, y, z;
            s16 m = -k->h110;

            x = n->h1C * m;
            y = n->h1E * m;
            z = n->h20 * m;
            n->h14 += x;
            n->h16 += y;
            n->h18 += z;
            c.r = (u16)n->h14 >> 4;
            c.g = (u16)n->h16 >> 4;
            c.b = (u16)n->h18 >> 4;
            c.c = 0;
        }
        k->w2C = *(u32 *)&c;
        func_80096190_h1EA4(k, 2);
        func_80096178_h1EA4(k, D_8009EAA8_h1EA4);
        o = func_800B54D0_h1EA4(k);
        if (!o) func_80029DD8_h1EA4(D_800A3364_h1EA4, "kz_SoftFadeRGB()", D_800A0F00_h1EA4[a[2]]);
        v = 0x3D40;
        if (!((o->w14 >> 10) & 1)) v = 0x3CC0;
        k->h7A = v;
    } else {
        k->w2C = *(u32 *)&e;
        func_800961A4_h1EA4(k, 2);
        func_800961C8_h1EA4(k, 0);
        func_80096180_h1EA4(k);
    }
    return 6;
}

void func_800B1D0C();
void func_800B21C8(u8 *a0) {
    u8 *p = 0;
    while ((p = func_8009CB34(p, func_800B1D0C)) != 0) {
        u8 *n = *(u8 **)(p + 4);
        if (*(u8 **)(p + 0xC) == a0) {
            *(s32 *)(a0 + 0x2C) = *(s32 *)(p + 0x24);
            func_800961A4((s32)a0, 2);
            func_800961C8(a0, 0);
            func_80096180((s32)a0);
            func_8009CA60(p);
            p = n;
        }
    }
}

extern char D_800A3364_h2268[] asm("D_800A3364");
extern s32 D_800A0F00_h2268[] asm("D_800A0F00");
typedef struct { u8 p[0x1C]; } Lt_h2268;
extern Lt_h2268 D_8007E8A8_h2268[] asm("D_8007E8A8");
extern void **func_800B5550_h2268(void) asm("func_800B5550");
extern void **func_800B55D0_h2268(void) asm("func_800B55D0");
extern void func_80029DD8_h2268(char *, char *, s32) asm("func_80029DD8");
extern void func_8009789C_h2268(void *, s32, Lt_h2268 *) asm("func_8009789C");
s32 func_800B2268(u8 *a0) {
    u8 *q = *(u8 **)(a0 + 0x108);
    void **o;
    if (*(s16 *)(q + 2) == 0) o = func_800B5550_h2268();
    else o = func_800B55D0_h2268();
    if (!o) func_80029DD8_h2268(D_800A3364_h2268, "kz_LightPosEL()", D_800A0F00_h2268[*(s16 *)(q + 2)]);
    {
u16 k = *(u16 *)(q + 4);
u16 i;
i = k & 0xFF;
k >>= 8;
func_8009789C_h2268(*o, k, &D_8007E8A8_h2268[i]);
}
    return 3;
}

typedef struct { s32 a, b, c, pad[4]; } S8007E8A8;
extern S8007E8A8 D_8007E8A8[];
s32 func_800B2320(u8 *p) {
    s16 *q = *(s16 **)(p + 0x108);
    D_8007E8A8[q[1]].a = q[2];
    D_8007E8A8[q[1]].b = q[3];
    D_8007E8A8[q[1]].c = q[4];
    return 5;
}

typedef struct { u8 r, g, b, c; } Cl_h2390;
typedef struct { u8 p[0x18]; u16 h18, h1A; u8 p1[6]; s16 h22; u8 p2[6]; s16 h2A; u32 w2C; u8 p3[4]; Cl_h2390 c34[0x35]; s16 *w108; s32 w10C; s16 h110; } Ok_h2390;
typedef struct { s16 x, y; } V2_h2390;
typedef struct { s32 a, b, c, d; V2_h2390 v; s32 w14, w18; } T25_h2390;
typedef struct { u8 p[0x10]; s16 h10, h12; s32 w14; } Tk_h2390;
typedef struct Nq_h2390 { struct Nq_h2390 *w0, *w4; s32 w8; Ok_h2390 *wC; s16 h10, h12, h14, h16, h18, h1A, h1C, h1E, h20, h22; Cl_h2390 c24; } Nq_h2390;
extern void func_800B2390_h2390(Tk_h2390 *) asm("func_800B2390");
extern void func_8009CA60_h2390() asm("func_8009CA60");
extern s16 D_1F800010_h2390 asm("D_1F800010");
extern s8 D_800A32D0_h2390[] asm("D_800A32D0");
extern T25_h2390 D_8007E8A8_h2390[] asm("D_8007E8A8");
extern void func_80029DD8_h2390(char *) asm("func_80029DD8");
extern s32 *func_8003099C_h2390(s32) asm("func_8003099C");
extern s32 *func_800309D0_h2390(s32) asm("func_800309D0");
extern void func_800961A4_h2390(s32, s32) asm("func_800961A4");
void func_800B2390_h2390(Tk_h2390 *t) {
    s32 i;
    s32 *p;

    if (D_800A32D0_h2390[t->h10] == 1) {
        D_8007E8A8_h2390[t->h10].w14 += t->w14 * D_1F800010_h2390;
        if (D_8007E8A8_h2390[t->h10].w14 < 0) {
            D_8007E8A8_h2390[t->h10].w14 = 0;
        }
        t->h12 -= D_1F800010_h2390;
        if (t->h12 <= 0) {
            func_8009CA60_h2390(t);
            D_800A32D0_h2390[t->h10]--;
            if (D_800A32D0_h2390[t->h10] < 0) {
                func_80029DD8_h2390("Kz_procLight()\012  \220V\202\265\202\242kz_procLight\203v\203\215\203Z\203X\202\252\202\310\202\242\202\314\202\311\215\355\217\234\202\263\202\352\202\334\202\265\202\275\201B\012");
            }
            i = 0;
            while ((p = func_8003099C_h2390(i)) != 0) {
                func_800961A4_h2390(*p, 0x100);
                i++;
            }
            i = 0;
            while ((p = func_800309D0_h2390(i)) != 0) {
                func_800961A4_h2390(*p, 0x100);
                i++;
            }
        }
    } else {
        func_8009CA60_h2390();
        D_800A32D0_h2390[t->h10]--;
        if (D_800A32D0_h2390[t->h10] < 0) {
            func_80029DD8_h2390("Kz_procLight()\012  \220V\202\265\202\242kz_procLight\203v\203\215\203Z\203X\202\252\202\310\202\242\202\314\202\311\215\355\217\234\202\263\202\352\202\334\202\265\202\275\201B\012");
        }
    }
}

typedef struct { s16 x, y; } V2548;
typedef struct { s32 a, b, c, d; V2548 v; s32 w14, w18; } T2548;
extern T2548 D_8007E8A8_t5[] asm("D_8007E8A8");
extern u8 D_800A32D0[];
void func_800B2390();
s32 func_800B2548(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    u16 k = q[1];
    u8 *t;
    s32 i;
    u8 **p;
    *(s32 *)&D_8007E8A8_t5[k].v = (u16)q[2] | (q[3] << 16);
    D_8007E8A8_t5[k].w18 = q[4];
    D_8007E8A8_t5[k].w14 = q[5];
    t = func_8009C9F4(a0, func_800B2390);
    *(u8 **)(t + 0xC) = a0;
    *(u16 *)(t + 0x10) = k;
    *(u16 *)(t + 0x12) = q[7];
    *(s32 *)(t + 0x14) = (q[6] - D_8007E8A8_t5[k].w14) / *(s16 *)(t + 0x12);
    i = 0;
    while ((p = func_8003099C_d(i))) {
        func_80096190((s32)*p, 0x100);
        i++;
    }
    i = 0;
    while ((p = func_800309D0(i))) {
        func_80096190((s32)*p, 0x100);
        i++;
    }
    D_800A32D0[k]++;
    return 8;
}

extern s32 D_800A32FC;
s32 func_800B26A4(void) {
    u8 *p = (u8 *)&D_800A32FC;

    if (p[3] == 0) {
        /* pack three GTE control registers (cfc2 13-15) into one word */
        asm("cfc2 $12, $13\n"
            "cfc2 $13, $14\n"
            "cfc2 $14, $15\n"
            "srl $12, $12, 4\n"
            "sll $13, $13, 4\n"
            "sll $14, $14, 12\n"
            "or $12, $12, $13\n"
            "or $12, $12, $14\n"
            "sw $12, 0(%0)"
            :
            : "r"(p)
            : "$12", "$13", "$14");
        p[3] = 1;
    }
    return 1;
}

#define gte_SetBackColor_h26F0(r, g, b) __asm__ volatile ("sll $12, %0, 4; sll $13, %1, 4; sll $14, %2, 4; ctc2 $12, $13; ctc2 $13, $14; ctc2 $14, $15" : : "r"(r), "r"(g), "r"(b) : "$12", "$13", "$14")
typedef struct { u8 r, g, b, c; } Cv_h26F0;
typedef union { u32 w; Cv_h26F0 c; } Al_h26F0;
extern Cv_h26F0 D_800A32FC_h26F0 asm("D_800A32FC");
s32 func_800B26F0(void) {
    if (D_800A32FC_h26F0.c == 1) {
        volatile Al_h26F0 u;
        u.w = *(u32 *)&D_800A32FC_h26F0;
        gte_SetBackColor_h26F0(u.c.r, u.c.g, u.c.b);
        D_800A32FC_h26F0.c = 0;
    }
    return 1;
}

typedef struct { u8 p[0x10]; s16 h10, h12, h14, h16, h18, h1A, h1C, h1E, h20, h22; u8 b24, b25, b26; } Tk_h2748;
typedef struct { s16 h; } Tm_h2748;
extern Tm_h2748 D_1F800010_h2748 asm("D_1F800010");
extern void SetBackColor_h2748(s32, s32, s32) asm("SetBackColor");
extern void func_8009CA60_h2748(Tk_h2748 *) asm("func_8009CA60");
void func_800B2748(Tk_h2748 *a) {
    s32 d;
    Tk_h2748 *t;
    u16 v;

    t = a; /* FAKE: only steers register allocation */
    v = D_1F800010_h2748.h;
    a->h10 -= v;
    d = (s16)D_1F800010_h2748.h;
    if (a->h10 <= 0) {
        SetBackColor_h2748(a->b24, a->b25, a->b26);
        func_8009CA60_h2748(a);
        return;
    }
    do { /* FAKE: only steers register allocation */
        t = a;
        t->h14 += t->h1C * d;
        t->h16 += t->h1E * d;
        t->h18 += t->h20 * d;
        SetBackColor_h2748(t->h14 >> 4, t->h16 >> 4, t->h18 >> 4);
    } while (0);
}

typedef struct { u8 r, g, b, c; } Cl_h282C;
typedef struct { u8 p[0x18]; u16 h18, h1A; u8 p1[6]; s16 h22; u8 p2[6]; s16 h2A; u32 w2C; u8 p3[4]; Cl_h282C c34[0x35]; s16 *w108; s32 w10C; s16 h110; } Ok_h282C;
typedef struct Nq_h282C { struct Nq_h282C *w0, *w4; s32 w8; Ok_h282C *wC; s16 h10, h12, h14, h16, h18, h1A, h1C, h1E, h20, h22; Cl_h282C c24; } Nq_h282C;
extern s32 func_800B282C_h282C(Ok_h282C *) asm("func_800B282C");
extern Nq_h282C *func_8009CB34_h282C(Nq_h282C *, void *) asm("func_8009CB34");
extern Nq_h282C *func_8009C9F4_h282C(Ok_h282C *, void *) asm("func_8009C9F4");
extern void func_8009CA60_h282C(Nq_h282C *) asm("func_8009CA60");
extern void func_800B2748_h282C() asm("func_800B2748");
extern void SetBackColor_h282C(s32, s32, s32) asm("SetBackColor");
s32 func_800B282C_h282C(Ok_h282C *k) {
    Cl_h282C c, e;
    Nq_h282C *n, *q, *r;
    s16 *a;
    s32 h;
    s16 t;

    r = 0;
    while ((r = func_8009CB34_h282C(r, func_800B2748_h282C)) != 0) {
        q = r->w4;
        if (r->wC == k) {
            func_8009CA60_h282C(r);
            r = q;
        }
    }
    a = k->w108;
    *(u32 *)&e = (u16)a[4] | (a[5] << 16);
    h = a[1];
    t = a[1];
    if (h > 0) {
        n = func_8009C9F4_h282C(k, func_800B2748_h282C);
        n->wC = k;
        n->h10 = t;
        *(u32 *)&c = (u16)a[2] | (a[3] << 16);
        n->h14 = c.r << 4;
        n->h16 = c.g << 4;
        n->h18 = c.b << 4;
        n->h1C = ((e.r - c.r) << 4) / n->h10;
        n->h1E = ((e.g - c.g) << 4) / n->h10;
        n->h20 = ((e.b - c.b) << 4) / n->h10;
        n->c24 = e;
    } else {
        SetBackColor_h282C(e.r, e.g, e.b);
    }
    return 6;
}

INCLUDE_RODATA("asm/ov_battle/nonmatchings/battle_800AA9DC", D_800A3784);

extern char D_800A3784[];
void func_80029DD8_2(char *, char *) asm("func_80029DD8");
s32 func_800B2A3C(u8 *p) {
    s32 i = *(s16 *)(*(u8 **)(p + 0x108) + 2);
    if (i >= *(s16 *)(p + 0x12)) {
        func_80029DD8_2(D_800A3784, "kz_DisElemMotion()");
    }
    *(u32 *)(*(u8 **)(*(u8 **)(p + 0xB4) + i * 0x6C + 0x64) + 0x10) |= 1;
    return 2;
}

s32 func_800B2AD0(u8 *p) {
    s32 i = *(s16 *)(*(u8 **)(p + 0x108) + 2);
    if (i >= *(s16 *)(p + 0x12)) {
        func_80029DD8_2(D_800A3784, "kz_EnaElemMotion()");
    }
    *(u32 *)(*(u8 **)(*(u8 **)(p + 0xB4) + i * 0x6C + 0x64) + 0x10) &= ~1;
    return 2;
}

typedef struct { s16 vx, vy, vz, pad; } SV_h2B64;
typedef struct { u8 p[0xAC]; SV_h2B64 rAC; } Kz_h2B64;
typedef struct { u8 p[0xC]; Kz_h2B64 *k; s32 t; s16 v[4]; SV_h2B64 to; } Tk_h2B64;
extern s16 D_1F800010_h2B64 asm("D_1F800010");
extern void func_8009CA60_h2B64(Tk_h2B64 *) asm("func_8009CA60");
/* Task: rotate a model to its target angle in t ticks. */
void func_800B2B64(Tk_h2B64 *p) {
    s32 n = p->t;
    s32 dt = D_1F800010_h2B64;
    Kz_h2B64 *k = p->k;

    if (dt < n) {
        n = dt;
    }
    k->rAC.vx += p->v[0] * n;
    k->rAC.vy += p->v[1] * n;
    k->rAC.vz += p->v[2] * n;
    p->t -= dt;
    if (p->t <= 0) {
        k->rAC = p->to;
        func_8009CA60_h2B64(p);
    }
}

void func_800B2B64();
s32 func_800B2C2C(u8 *a0) {
    u8 *q = *(u8 **)(a0 + 0x108);
    s32 n = *(s16 *)(q + 8);
    u16 x = *(u16 *)(q + 2);
    u16 y = *(u16 *)(q + 4);
    u16 z = *(u16 *)(q + 6);
    if (n > 0) {
        u8 *t = func_8009C9F4(a0, func_800B2B64);
        s32 h;
        *(u8 **)(t + 0xC) = a0;
        *(s32 *)(t + 0x10) = n;
        *(s16 *)(t + 0x14) = ((s16)x - *(s16 *)(a0 + 0xAC)) / n;
        *(s16 *)(t + 0x16) = ((s16)y - *(s16 *)(a0 + 0xAE)) / n;
        *(s16 *)(t + 0x18) = ((s16)z - *(s16 *)(a0 + 0xB0)) / n;
        *(u16 *)(t + 0x1C) = x;
        *(u16 *)(t + 0x1E) = y;
        *(u16 *)(t + 0x20) = z;
        h = *(s16 *)(a0 + 0x110);
        if (h < 0) {
            n += h;
            if (n > 0) {
                n = -h;
                *(s16 *)(a0 + 0xAC) += *(s16 *)(t + 0x14) * n;
                *(s16 *)(a0 + 0xAE) += *(s16 *)(t + 0x16) * n;
                *(s16 *)(a0 + 0xB0) += *(s16 *)(t + 0x18) * n;
                *(s32 *)(t + 0x10) -= n;
            } else {
                *(u16 *)(a0 + 0xAC) = x;
                *(u16 *)(a0 + 0xAE) = y;
                *(u16 *)(a0 + 0xB0) = z;
                func_8009CA60(t);
            }
        }
    } else {
        *(u16 *)(a0 + 0xAC) = x;
        *(u16 *)(a0 + 0xAE) = y;
        *(u16 *)(a0 + 0xB0) = z;
    }
    return 5;
}

typedef struct { s16 h[4]; } S2E1C;
typedef struct { u8 pad[0x5C]; s16 h5C, h5E, h60; u8 pad2[0x6C - 0x62]; } S2E1Cb;
void func_800B2E1C(u8 *a0) {
    s32 n = *(s32 *)(a0 + 0x10);
    s32 d = D_1F800010;
    u8 *o = *(u8 **)(a0 + 0xC);
    s32 k = *(s16 *)(a0 + 0x1A);
    if (d < n) n = d;
    (*(S2E1Cb **)(o + 0xB4))[k].h5C += *(s16 *)(a0 + 0x14) * n;
    (*(S2E1Cb **)(o + 0xB4))[k].h5E += *(s16 *)(a0 + 0x16) * n;
    (*(S2E1Cb **)(o + 0xB4))[k].h60 += *(s16 *)(a0 + 0x18) * n;
    if ((*(s32 *)(a0 + 0x10) -= d) <= 0) {
        *(S2E1C *)&(*(S2E1Cb **)(o + 0xB4))[k].h5C = *(S2E1C *)(a0 + 0x1C);
        func_8009CA60(a0);
    }
}

void func_800B2E1C();
s32 func_800B2F28(u8 *a0) {
    u8 *q = *(u8 **)(a0 + 0x108);
    s32 n = *(s16 *)(q + 0xA);
    s32 k = *(s16 *)(q + 2);
    u16 x = *(u16 *)(q + 4);
    u16 y = *(u16 *)(q + 6);
    u16 z = *(u16 *)(q + 8);
    if (n > 0) {
        u8 *t = func_8009C9F4(a0, func_800B2E1C);
        s32 h;
        *(u8 **)(t + 0xC) = a0;
        *(s32 *)(t + 0x10) = n;
        *(s16 *)(t + 0x14) = ((s16)x - *(s16 *)(k * 0x6C + *(u8 **)(a0 + 0xB4) + 0x5C)) / n;
        *(s16 *)(t + 0x16) = ((s16)y - *(s16 *)(k * 0x6C + *(u8 **)(a0 + 0xB4) + 0x5E)) / n;
        *(s16 *)(t + 0x18) = ((s16)z - *(s16 *)(k * 0x6C + *(u8 **)(a0 + 0xB4) + 0x60)) / n;
        *(s16 *)(t + 0x1A) = k;
        *(u16 *)(t + 0x1C) = x;
        *(u16 *)(t + 0x1E) = y;
        *(u16 *)(t + 0x20) = z;
        h = *(s16 *)(a0 + 0x110);
        if (h < 0) {
            n += h;
            if (n > 0) {
                n = -h;
                *(s16 *)(k * 0x6C + *(u8 **)(a0 + 0xB4) + 0x5C) += *(s16 *)(t + 0x14) * n;
                *(s16 *)(k * 0x6C + *(u8 **)(a0 + 0xB4) + 0x5E) += *(s16 *)(t + 0x16) * n;
                *(s16 *)(k * 0x6C + *(u8 **)(a0 + 0xB4) + 0x60) += *(s16 *)(t + 0x18) * n;
                *(s32 *)(t + 0x10) -= n;
            } else {
                *(u16 *)(k * 0x6C + *(u8 **)(a0 + 0xB4) + 0x5C) = x;
                *(u16 *)(k * 0x6C + *(u8 **)(a0 + 0xB4) + 0x5E) = y;
                *(u16 *)(k * 0x6C + *(u8 **)(a0 + 0xB4) + 0x60) = z;
                func_8009CA60(t);
            }
        }
    } else {
        *(u16 *)(k * 0x6C + *(u8 **)(a0 + 0xB4) + 0x5C) = x;
        *(u16 *)(k * 0x6C + *(u8 **)(a0 + 0xB4) + 0x5E) = y;
        *(u16 *)(k * 0x6C + *(u8 **)(a0 + 0xB4) + 0x60) = z;
    }
    return 6;
}

s32 func_800B31D0(u8 *p) {
    u8 *r = *(u8 **)(p + 0xB4) + *(s16 *)(*(u8 **)(p + 0x108) + 2) * 0x6C;
    *(s16 *)(r + 0x5C) = *(s16 *)(r + 0x5E) = *(s16 *)(r + 0x60) = 0x1000;
    return 2;
}

typedef struct { s16 x, y, z, pad; } SV3214;
s32 ApplyMatrixSV_q(u8 *, u8 *, SV3214 *) asm("ApplyMatrixSV");
s32 RotTransPers_q(SV3214 *, s32 *, s32 *, s32 *) asm("RotTransPers");
s32 SetRotMatrix(s32);
s32 SetTransMatrix(s32);
s32 func_80097854_q(u8 *, s32, u8 **, u8 **) asm("func_80097854");
extern s32 D_800A1274;
s32 func_800B3214(u8 *a0) {
    SV3214 v;
    u8 *pv;
    u8 *m;
    s32 sx;
    s32 p;
    s32 fl;
    s32 id;
    s32 z;
    s32 x;
    s32 y;
    u8 *e;
    u8 *q = *(u8 **)(a0 + 0x108);

    id = *(s16 *)(q + 2) | (*(s16 *)(q + 4) << 16);
    func_80097854_q(a0, 0x10, &pv, &m);
    ApplyMatrixSV_q(m, pv, &v);
    v.x += *(u16 *)(m + 0x14);
    v.y += *(u16 *)(m + 0x18);
    v.z += *(u16 *)(m + 0x1C);
    SetRotMatrix(D_800A1274);
    SetTransMatrix(D_800A1274);
    z = RotTransPers_q(&v, &sx, &p, &fl);
    sx = (s16)sx - 0xA0;
    if (sx < -0xA0) {
        sx = -0xA0;
    } else if (sx > 0xA0) {
        sx = 0xA0;
    }
    x = sx * 48 / 160 + 0x80;
    if (z >= 0x2000) z = 0x1FFF;
    z = 0x1FFF - z;
    y = (z * 96 >> 13) + 0x20;
    e = 0;
    while ((e = (u8 *)func_8004208C(e, 0x16, 0)) != 0) {
        if (*(s32 *)(e + 4) == id) {
            func_8004A1DC((u8 *)func_80041F6C(e), 0, x, y);
        }
    }
    return 4;
}

s32 func_800B33C0(void) {
    return 3;
}

void func_8004A1DC(u8 *, s32, s32, s32);
s32 func_800B33C8(u8 *p) {
    s16 *q = *(s16 **)(p + 0x108);
    s32 h = 0;
    s32 key = q[1] | (q[2] << 16);
    while ((h = func_8004208C(h, 0x16, 0)) != 0) {
        if (*(s32 *)(h + 4) == key) {
            func_8004A1DC(func_80041F6C_(h), 0, 0x80, *(u16 *)&q[3] & 0x7F);
        }
    }
    return 4;
}

u8 **func_8003099C_(s32) asm("func_8003099C");
void func_80029DD8_1(char *) asm("func_80029DD8");
s32 func_800B3460(u8 *p) {
    u8 **r = func_8003099C_(*(s16 *)(*(u8 **)(p + 0x108) + 2));
    if (r == 0) {
        func_80029DD8_1("\x83\x4C\x83\x83\x83\x58\x83\x5E\x81\x5B\x8E\x77\x92\xE8\x82\xB3\x82\xEA\x82\xC4\x82\xDC\x82\xB9\x82\xF1\x81\x42\n");
    }
    *(u8 **)(*r + 0x10C) = p;
    return 2;
}

void func_80029DD8_1(char *) asm("func_80029DD8");
s32 func_800B34C4(u8 *p) {
    u8 **r = func_800309D0(*(s16 *)(*(u8 **)(p + 0x108) + 2));
    if (r == 0) {
        func_80029DD8_1("\x83\x5E\x81\x5B\x83\x51\x83\x62\x83\x67\x8E\x77\x92\xE8\x82\xB3\x82\xEA\x82\xC4\x82\xDC\x82\xB9\x82\xF1\x81\x42\n");
    }
    *(u8 **)(*r + 0x10C) = p;
    return 2;
}

void *func_800309D0(s32);
s32 func_800B3528(s32 a0) {
    s32 i = 0;
    u8 **r;
    while (1) {
        r = func_800309D0(i);
        i++;
        if (r == 0) {
            break;
        }
        *(s32 *)(*r + 0x10C) = a0;
    }
    return 1;
}

s32 func_800B3574(u8 *p) {
    if (*(s32 *)(p + 0x10C) == 0) {
        return 0;
    }
    *(s32 *)(p + 0x10C) = 0;
    return 1;
}

u8 **func_8003099C_(s32) asm("func_8003099C");
void func_80029DD8_1(char *) asm("func_80029DD8");
extern char D_800A3820[];
s32 func_800B3594(u8 *p) {
    s16 *q = *(s16 **)(p + 0x108);
    u8 **r = func_8003099C_(q[1]);
    s32 d, s;
    if (r == 0) {
        func_80029DD8_1(D_800A3820);
    }
    d = q[3] * 2;
    s = q[2] * 2;
    *(u16 *)(p + d + 0x124) = *(u16 *)(*r + s + 0x124);
    return 4;
}

void func_80029DD8_1(char *) asm("func_80029DD8");
extern char D_800A3840[];
s32 func_800B3614(u8 *p) {
    s16 *q = *(s16 **)(p + 0x108);
    u8 **r = func_800309D0(q[1]);
    s32 d, s;
    if (r == 0) {
        func_80029DD8_1(D_800A3840);
    }
    d = q[3] * 2;
    s = q[2] * 2;
    *(u16 *)(p + d + 0x124) = *(u16 *)(*r + s + 0x124);
    return 4;
}

u8 **func_8003099C_(s32) asm("func_8003099C");
void func_80029DD8_1(char *) asm("func_80029DD8");
extern char D_800A3820[];
s32 func_800B3694(u8 *p) {
    s16 *q = *(s16 **)(p + 0x108);
    u8 **r = func_8003099C_(q[1]);
    s32 d, s;
    if (r == 0) {
        func_80029DD8_1(D_800A3820);
    }
    d = q[2] * 2;
    s = q[3] * 2;
    *(u16 *)(*r + d + 0x124) = *(u16 *)(p + s + 0x124);
    return 4;
}

void func_80029DD8_1(char *) asm("func_80029DD8");
extern char D_800A3840[];
s32 func_800B3714(u8 *p) {
    s16 *q = *(s16 **)(p + 0x108);
    u8 **r = func_800309D0(q[1]);
    s32 d, s;
    if (r == 0) {
        func_80029DD8_1(D_800A3840);
    }
    d = q[2] * 2;
    s = q[3] * 2;
    *(u16 *)(*r + d + 0x124) = *(u16 *)(p + s + 0x124);
    return 4;
}

INCLUDE_RODATA("asm/ov_battle/nonmatchings/battle_800AA9DC", D_800A3820);

INCLUDE_RODATA("asm/ov_battle/nonmatchings/battle_800AA9DC", D_800A3840);

extern s32 D_800D9C70;
void func_800B5710(void);
u8 *func_800B5550_l(u8 *) asm("func_800B5550");
void func_8009B0D8(void *, s32, s32);
extern s32 D_800A0F00[];
s32 func_800B3794(u8 *a0) {
    u8 *s;
    u8 **o;
    if (!D_800D9C70) {
        D_800D9C70 = 1;
        func_800B5710();
    }
    s = func_800B5550_l(a0);
    if (!s) func_80029DD8(D_800A3364, "kz_CallDamTarget()", D_800A0F00[0]);
    o = func_800309D0(*(s16 *)(*(u8 **)(a0 + 0x108) + 2));
    if (!o) func_80029DD8(D_800A3364, "kz_CallDamTarget()", D_800A0F04);
    if (a0 != *o) func_8009B0D8(*o, *(s16 *)(s + 0xC), 7);
    return 2;
}

extern s32 D_800D9C70;
void func_800B5710(void);
u8 *func_800B5550_l(u8 *) asm("func_800B5550");
s32 func_800B3860(u8 *a0) {
    u8 *s;
    s32 i;
    u8 **o;
    if (!D_800D9C70) {
        D_800D9C70 = 1;
        func_800B5710();
    }
    s = func_800B5550_l(a0);
    if (!s) {
        func_80029DD8(D_800A3364, "kz_CallDamTargetAll()", D_800A0F00[0]);
    }
    for (i = 0; (o = func_800309D0(i)) != 0; i++) {
        if (a0 != *o) func_8009B0D8(*o, *(s16 *)(s + 0xC), 7);
    }
    return 1;
}

typedef struct { u8 b[32]; } T3914_h3914;
typedef struct { u8 pad[0x10]; s16 x10, x12, x14, x16; } S3914_h3914;
extern T3914_h3914 D_8007E9E8_h3914[] asm("D_8007E9E8");
extern s16 D_1F800010_h3914 asm("D_1F800010");
extern void func_8002BB1C_h3914() asm("func_8002BB1C");
extern void func_8009CA60_h3914() asm("func_8009CA60");
void func_800B3914(S3914_h3914 *a0) {
    s16 d;
    s32 m;
    func_8002BB1C_h3914(&D_8007E9E8_h3914[a0->x10], 0, a0->x12);
    d = a0->x14;
    if (a0->x14 > D_1F800010_h3914) {
        d = D_1F800010_h3914;
    }
    m = a0->x16 * d;
    a0->x12 += m;
    a0->x14 -= D_1F800010_h3914;
    if (a0->x14 <= 0) {
        func_8009CA60_h3914(a0);
    }
}

void func_800B3914();
s32 func_800B39B4(u8 *a0) {
    s16 *q = *(s16 **)(a0 + 0x108);
    u8 *t = func_8009C9F4(a0, func_800B3914);
    s16 d;
    *(u8 **)(t + 0xC) = a0;
    *(s16 *)(t + 0x10) = q[1];
    *(s16 *)(t + 0x12) = q[2];
    d = q[3];
    *(s16 *)(t + 0x14) = d;
    *(s16 *)(t + 0x16) = *(s16 *)(t + 0x12) / d;
    return 4;
}

typedef struct { s32 x, y, z, pad; } V3A54;
void func_800B3A54(u8 *a0) {
    V3A54 b;
    V3A54 a;
    func_8009789C(*(s32 *)(a0 + 0x10), *(s16 *)(a0 + 0x16), (s32)&a);
    *(s16 *)(a0 + 0x20) = a.x - (*(s32 *)(*(u8 **)(a0 + 0x10) + 0x84) >> 12);
    *(s16 *)(a0 + 0x22) = a.y - (*(s32 *)(*(u8 **)(a0 + 0x10) + 0x88) >> 12);
    *(s16 *)(a0 + 0x24) = a.z - (*(s32 *)(*(u8 **)(a0 + 0x10) + 0x8C) >> 12);
    func_8009789C(*(s32 *)(a0 + 0xC), *(s16 *)(a0 + 0x14), (s32)&b);
    *(s32 *)(*(u8 **)(a0 + 0x10) + 0x84) = (b.x - *(s16 *)(a0 + 0x20)) << 12;
    *(s32 *)(*(u8 **)(a0 + 0x10) + 0x88) = (b.y - *(s16 *)(a0 + 0x22)) << 12;
    *(s32 *)(*(u8 **)(a0 + 0x10) + 0x8C) = (b.z - *(s16 *)(a0 + 0x24)) << 12;
    if (*(s16 *)(a0 + 0x18) != 0) {
        *(s16 *)(a0 + 0x18) -= D_1F800010_u;
        if (*(s16 *)(a0 + 0x18) <= 0) func_8009CA60(a0);
    }
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x44]; u16 h74, h76; u8 p6[2]; u16 h7A; u8 p7[2]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE, hB0; } Kz_h3B64;
typedef struct { Kz_h3B64 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h3B64;
typedef struct { s32 x, y, z, w; } V4_h3B64;
typedef struct { s16 h0, h2, h4; u16 h6; s16 h8; u16 hA, hC, hE, h10; } Lk_h3B64;
typedef struct { u8 p[0x108]; Lk_h3B64 *w108; } Ow_h3B64;
typedef struct Nd { struct Nd *w0, *w4; s32 w8; Ow_h3B64 *wC; Kz_h3B64 *w10; u16 h14, h16, h18, h1A, h1C, h1E, h20, h22, h24; } Nd;
extern Nd *func_8009CB34_h3B64(Nd *, void *) asm("func_8009CB34");
extern void func_800B3A54_h3B64() asm("func_800B3A54");
extern void func_8009CA60_h3B64(Nd *) asm("func_8009CA60");
extern Ac_h3B64 *func_8003099C_h3B64(s32) asm("func_8003099C");
extern Ac_h3B64 *func_800309D0_h3B64(s32) asm("func_800309D0");
extern u8 D_800A3364_h3B64[] asm("D_800A3364");
extern s32 D_800A0F00_h3B64[] asm("D_800A0F00");
extern void func_80029DD8_h3B64() asm("func_80029DD8");
extern void func_8009789C_h3B64(Kz_h3B64 *, s32, V4_h3B64 *) asm("func_8009789C");
extern Nd *func_8009C9F4_h3B64(Ow_h3B64 *, void *) asm("func_8009C9F4");
s32 func_800B3B64(Ow_h3B64 *o) {
    V4_h3B64 v;
    s32 unused[4];
    Lk_h3B64 *l = o->w108;
    Nd *n, *nx;
    Ac_h3B64 *ac;
    Kz_h3B64 *k;

    n = 0;
    while ((n = func_8009CB34_h3B64(n, func_800B3A54_h3B64)) != 0) {
        if (n->wC == o) {
            nx = n->w4;
            func_8009CA60_h3B64(n);
        } else {
            nx = n->w0;
        }
        n = nx;
    }
    if (l->h2 == 0) {
        ac = func_8003099C_h3B64(l->h4);
    } else {
        ac = func_800309D0_h3B64(l->h4);
    }
    if (ac == 0) {
        func_80029DD8_h3B64(D_800A3364_h3B64, "kz_LinkEid()", D_800A0F00_h3B64[l->h2]);
    }
    k = ac->m;
    func_8009789C_h3B64(k, l->h8, &v);
    n = func_8009C9F4_h3B64(o, func_800B3A54_h3B64);
    n->wC = o;
    n->w10 = k;
    n->h14 = l->h6;
    n->h16 = l->h8;
    n->h1A = l->hA;
    n->h1C = l->hC;
    n->h1E = l->hE;
    n->h20 = v.x - (k->x84 >> 12);
    n->h22 = v.y - (k->y84 >> 12);
    n->h24 = v.z - (k->z84 >> 12);
    n->h18 = l->h10;
    return 9;
}

extern u16 D_800D9B20[];
s32 func_800B3D0C(u8 *p) {
    u8 *q = *(u8 **)(p + 0x108);
    D_800D9B20[0] = *(u16 *)(q + 2);
    D_800D9B20[1] = *(u16 *)(q + 4);
    D_800D9B20[2] = *(u16 *)(q + 6);
    D_800D9B20[3] = *(u16 *)(q + 8);
    return 5;
}

extern u16 D_800D9B28[];
s32 func_800B3D4C(u8 *p) {
    u8 *q = *(u8 **)(p + 0x108);
    D_800D9B28[0] = *(u16 *)(q + 2);
    D_800D9B28[1] = *(u16 *)(q + 4);
    D_800D9B28[2] = *(u16 *)(q + 6);
    D_800D9B28[3] = *(u16 *)(q + 8);
    return 5;
}

extern s32 D_800A0F00[];
typedef struct { s16 x, y; } SB30;
extern SB30 D_800D9B30;
void func_80095A50(u8 *, s16 *, s16 *);
s32 func_800B3D8C(u8 *a0) {
    u8 *q = *(u8 **)(a0 + 0x108);
    u8 **o;
    s16 r[2];
    if (*(s16 *)(q + 2) == 0) o = (u8 **)func_8003099C_(*(s16 *)(q + 4));
    else o = func_800309D0(*(s16 *)(q + 4));
    if (!o) func_80029DD8(D_800A3364, "kz_TimRectTo()", D_800A0F00[*(s16 *)(q + 2)]);
    func_80095A50(*o, &r[0], &r[1]);
    D_800D9B30.x = q[6] + r[0];
    D_800D9B30.y = q[7] + r[1];
    return 4;
}
