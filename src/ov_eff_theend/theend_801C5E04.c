#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_ripple_b701(s32, s32) asm("func_8002CEB4");
void func_801C7580_ripple_1C7910_b701(void) asm("func_801C7910");
void func_801C7268_ripple_1C780C_b701(s32) asm("func_801C780C");
void func_801C7818_ripple_1C7680_b701(s32) asm("func_801C7680");
void func_801C791C_ripple_1C76A4_b701(s32) asm("func_801C76A4");
void func_801C7984_ripple_1C7ADC_b701(void) asm("func_801C7ADC");
void func_801C82DC_ripple_1C7D64_b701(void) asm("func_801C7D64");
/* Effect entry: modes 0/1 and 0x180-0x182 run hooks, 2 runs a hook then the default handler,
 * anything else goes to the default handler. The hook modes return `ret` unset (the original
 * returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C7580_ripple_1C7910_b701();
        break;
    case 0x182:
        func_801C7268_ripple_1C780C_b701(arg1);
        break;
    case 0x180:
        func_801C7818_ripple_1C7680_b701(arg1);
        break;
    case 0x181:
        func_801C791C_ripple_1C76A4_b701(arg1);
        break;
    case 1:
        func_801C7984_ripple_1C7ADC_b701();
        break;
    case 2:
        func_801C82DC_ripple_1C7D64_b701();
        ret = func_8002CEB4_ripple_b701(2, arg1);
        break;
    default:
        ret = func_8002CEB4_ripple_b701(mode, arg1);
        break;
    }
    return ret;
}

s32 func_8003D504_b219(u8 *) asm("func_8003D504");

void func_801C5EF8(u8 *arg0) {
    func_8003D504_b219(*(u8 **)(arg0 + 4));
    func_8003D504_b219(arg0);
}

/* near-twin of func_801C7458 (0 immediates changed) */
typedef struct { s16 vx, vy, vz; } SVec3_d6;
s32 rcos_d6_b701(s32) asm("func_80025114");
s32 rsin_d6_b701(s32) asm("func_80025044");
/* Rotate point p about center c by angle around one axis (0 = X, 1 = Y, 2 = Z). */
void func_801C5F2C(SVec3_d6 *p, SVec3_d6 *c, s16 angle, s16 axis) {
    SVec3_d6 d;

    d.vx = p->vx - c->vx;
    d.vy = p->vy - c->vy;
    d.vz = p->vz - c->vz;
    switch (axis) {
    case 0:
        p->vy = (d.vy * rcos_d6_b701(angle) - d.vz * rsin_d6_b701(angle)) >> 12;
        p->vz = (d.vy * rsin_d6_b701(angle) + d.vz * rcos_d6_b701(angle)) >> 12;
        p->vx = d.vx;
        break;
    case 1:
        p->vx = (d.vz * rsin_d6_b701(angle) + d.vx * rcos_d6_b701(angle)) >> 12;
        p->vz = (d.vz * rcos_d6_b701(angle) - d.vx * rsin_d6_b701(angle)) >> 12;
        p->vy = d.vy;
        break;
    case 2:
        p->vx = (d.vx * rcos_d6_b701(angle) - d.vy * rsin_d6_b701(angle)) >> 12;
        p->vy = (d.vx * rsin_d6_b701(angle) + d.vy * rcos_d6_b701(angle)) >> 12;
        p->vz = d.vz;
        break;
    }
    p->vx += c->vx;
    p->vy += c->vy;
    p->vz += c->vz;
}

typedef struct { s16 x, y, z; } S3_h61C8;
typedef struct { u16 x, y, z; } U3_h61C8;
typedef struct { u8 p[0x10]; S3_h61C8 v0; s16 h16; S3_h61C8 v1; s16 h1E; S3_h61C8 v2; s16 h26; S3_h61C8 v3; s16 h2E; u8 p1[0xC]; u16 h3C, h3E; U3_h61C8 vel; s16 h46; S3_h61C8 acc; s16 h4E; } Tr_h61C8;
typedef struct { u32 n; Tr_h61C8 *t; } Hd_h61C8;
extern void func_801C61C8_h61C8(Hd_h61C8 *, s32, s32, s32) asm("func_801C61C8");
extern s16 D_1F800010_h61C8 asm("D_1F800010");
extern s32 func_801C5F2C_h61C8(S3_h61C8 *, S3_h61C8 *, s16, s16) asm("func_801C5F2C");
extern void func_801C66AC_h61C8(Hd_h61C8 *, Tr_h61C8 *, s32) asm("func_801C66AC");
extern void func_801C6800_h61C8(Hd_h61C8 *, Tr_h61C8 *, s32) asm("func_801C6800");
void func_801C61C8_h61C8(Hd_h61C8 *h, s32 a, s32 g, s32 a3) {
    S3_h61C8 d, c;
    Tr_h61C8 *t = h->t;
    u32 i;

    for (i = 0; i < h->n; i++) {
        t->h1E += D_1F800010_h61C8;
        if (t->h1E > t->h3C) {
            if (t->h3E + t->h3C < t->h1E) {
                goto next;
            }
            d.x = D_1F800010_h61C8 * ((s16)t->vel.x >> 4);
            d.y = D_1F800010_h61C8 * ((s16)t->vel.y >> 4);
            d.z = D_1F800010_h61C8 * ((s16)t->vel.z >> 4);
            t->vel.x += t->acc.x * D_1F800010_h61C8;
            t->vel.y += t->acc.y * D_1F800010_h61C8;
            t->vel.z += t->acc.z * D_1F800010_h61C8;
            t->v0.x += d.x;
            t->v0.y += d.y;
            t->v0.z += d.z;
            t->v1.x += d.x;
            t->v1.y += d.y;
            t->v1.z += d.z;
            t->v2.x += d.x;
            t->v2.y += d.y;
            t->v2.z += d.z;
            c.x = t->v0.x + t->v1.x + t->v2.x;
            c.y = t->v0.y + t->v1.y + t->v2.y;
            c.z = t->v0.z + t->v1.z + t->v2.z;
            if (t->h46 == 3) {
                c.x /= 3;
                c.y /= 3;
                c.z /= 3;
                func_801C5F2C_h61C8(&t->v0, &c, D_1F800010_h61C8 * 50, t->h26);
                func_801C5F2C_h61C8(&t->v1, &c, D_1F800010_h61C8 * 50, t->h26);
                func_801C5F2C_h61C8(&t->v2, &c, D_1F800010_h61C8 * 50, t->h26);
            } else {
                t->v3.x += d.x;
                t->v3.y += d.y;
                t->v3.z += d.z;
                c.x += t->v3.x;
                c.y += t->v3.y;
                c.z += t->v3.z;
                c.x >>= 2;
                c.y >>= 2;
                c.z >>= 2;
                func_801C5F2C_h61C8(&t->v0, &c, D_1F800010_h61C8 * 50, t->h26);
                func_801C5F2C_h61C8(&t->v1, &c, D_1F800010_h61C8 * 50, t->h26);
                func_801C5F2C_h61C8(&t->v2, &c, D_1F800010_h61C8 * 50, t->h26);
                func_801C5F2C_h61C8(&t->v3, &c, D_1F800010_h61C8 * 50, t->h26);
            }
        }
        if (t->h46 == 3) {
            func_801C66AC_h61C8(h, t, a3);
        } else {
            func_801C6800_h61C8(h, t, a3);
        }
next:
        t++;
    }
}

#define gte_ldv3_h66AC(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h66AC() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h66AC(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_stsxy3_h66AC(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_avsz3_h66AC() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h66AC(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stdp_h66AC(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
typedef struct { u8 r, g, b, c; } Col_h66AC;
typedef struct { s16 x, y, z, w; } Sv_h66AC;
typedef struct { Col_h66AC c[4]; Sv_h66AC v[4]; u32 uv0, uv1; u16 uv2, uv3; } Sh_h66AC;
typedef struct { u8 p[3]; u8 len; Col_h66AC c0; s32 x0; u32 uv0; Col_h66AC c1; s32 x1; u32 uv1; Col_h66AC c2; s32 x2; u16 uv2, p2; Col_h66AC c3; s32 x3; u16 uv3, p3; } Pk_h66AC;
extern u8 *D_1F800014_h66AC asm("D_1F800014");
extern s32 D_800A1204_h66AC asm("D_800A1204");
extern void AddPrim_h66AC(s32 *, void *) asm("AddPrim");
extern void DpqColor_h66AC(Col_h66AC *, s32, Col_h66AC *) asm("DpqColor");
void func_801C66AC(s32 a, Sh_h66AC *s, s32 *ot) {
    s32 flg, otz, dp;
    Pk_h66AC *p = (Pk_h66AC *)D_1F800014_h66AC;

    D_1F800014_h66AC += 0x28;
    gte_ldv3_h66AC(&s->v[0], &s->v[1], &s->v[2]);
    gte_rtpt_h66AC();
    gte_stflg_h66AC(&flg);
    if (flg >= 0) {
        gte_stsxy3_h66AC(&p->x0, &p->x1, &p->x2);
        gte_avsz3_h66AC();
        gte_stotz_h66AC(&otz);
        do { otz >>= D_800A1204_h66AC; } while (0);
        p->uv0 = s->uv0;
        p->uv1 = s->uv1;
        p->uv2 = s->uv2;
        gte_stdp_h66AC(&dp);
        DpqColor_h66AC(&s->c[0], dp, &p->c0);
        DpqColor_h66AC(&s->c[1], dp, &p->c1);
        DpqColor_h66AC(&s->c[2], dp, &p->c2);
        p->len = 9;
        p->c0.c = 0x34;
        AddPrim_h66AC(&ot[otz], p);
    }
}

#define gte_ldv3_h6800(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h6800() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h6800(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_stsxy3_h6800(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_ldv0_h6800(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h6800() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy_h6800(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_avsz4_h6800() __asm__ volatile ("nop; nop; avsz4")
#define gte_stotz_h6800(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { u8 r, g, b, c; } Col_h6800;
typedef struct { s16 x, y, z, w; } Sv_h6800;
typedef struct { Col_h6800 c[4]; Sv_h6800 v[4]; u32 uv0, uv1; u16 uv2, uv3; } Sh_h6800;
typedef struct { u8 p[3]; u8 len; Col_h6800 c0; s32 x0; u32 uv0; Col_h6800 c1; s32 x1; u32 uv1; Col_h6800 c2; s32 x2; u16 uv2, p2; Col_h6800 c3; s32 x3; u16 uv3, p3; } Pk_h6800;
extern u8 *D_1F800014_h6800 asm("D_1F800014");
extern s32 D_800A1204_h6800 asm("D_800A1204");
extern void AddPrim_h6800(s32 *, void *) asm("AddPrim");
extern void DpqColor_h6800(Col_h6800 *, s32, Col_h6800 *) asm("DpqColor");
void func_801C6800(s32 a, Sh_h6800 *s, s32 *ot) {
    s32 flg, otz;
    Pk_h6800 *p = (Pk_h6800 *)D_1F800014_h6800;

    D_1F800014_h6800 += 0x34;
    gte_ldv3_h6800(&s->v[0], &s->v[1], &s->v[2]);
    gte_rtpt_h6800();
    gte_stflg_h6800(&flg);
    if (flg >= 0) {
        gte_stsxy3_h6800(&p->x0, &p->x1, &p->x2);
        gte_ldv0_h6800(&s->v[3]);
        gte_rtps_h6800();
        gte_stsxy_h6800(&p->x3);
        gte_avsz4_h6800();
        gte_stotz_h6800(&otz);
        do { otz >>= D_800A1204_h6800; } while (0);
        p->uv0 = s->uv0;
        p->uv1 = s->uv1;
        p->uv2 = s->uv2;
        p->uv3 = s->uv3;
        p->c0 = s->c[0];
        p->c1 = s->c[1];
        p->c2 = s->c[2];
        p->c3 = s->c[3];
        p->len = 0xC;
        p->c0.c = 0x3C;
        AddPrim_h6800(&ot[otz], p);
    }
}

extern s32 D_801C7E70_h6980 asm("D_801C7E70");
extern s32 D_801C7E68_h6980 asm("D_801C7E68");
s32 func_801C6980(void) {
    s32 r = D_801C7E70_h6980;
    D_801C7E68_h6980++;
    D_801C7E70_h6980 = r + 0x50;
    return r;
}

void *func_8003D8F4_b0(s32, s32, s32) asm("func_8003D8F4");
void func_801C6A24_b0(s32) asm("func_801C6A24");
extern s32 D_801C7E68_b0 asm("D_801C7E68");
extern void *D_801C7E6C_b0 asm("D_801C7E6C");
extern void *D_801C7E70_b0 asm("D_801C7E70");
typedef struct { s32 n; void *buf; } H_l; H_l *func_801C69A4(s32 arg0, s32 arg1) { H_l *p = func_8003D8F4_b0(0x10, arg1, 6); p->buf = func_8003D8F4_b0(0xBB80, arg1, 6); D_801C7E68_b0 = 0; D_801C7E6C_b0 = p; D_801C7E70_b0 = p->buf; func_801C6A24_b0(arg0); p->n = D_801C7E68_b0; return p; }

void memset_t(void *, s32, s32) asm("memset");
void func_801C6ADC_t(s32, s32, s32) asm("func_801C6ADC");
void func_801C6E54_t(s32, s32, s32) asm("func_801C6E54");
void func_801C71F8_t(s32, void *) asm("func_801C71F8");
typedef struct { u8 a, b, c, d; } C4_t;
extern s16 D_801C7E84_t asm("D_801C7E84");
extern s16 D_801C7E86_t asm("D_801C7E86");
extern s16 D_801C7E88_t asm("D_801C7E88");
extern C4_t D_801C7E8C_t asm("D_801C7E8C");
void func_801C6A24(u8 *p) { u8 buf[8]; u8 c[4]; u16 f; memset_t(buf, 0, 8); f = *(u16 *)(p + 0x12); if (!(f & 1)) { D_801C7E86_t = f & 2; D_801C7E88_t = 0; c[0] = p[0x14]; c[1] = p[0x15]; c[2] = p[0x16]; D_801C7E84_t = 100; { s32 x = *(s32 *)p; s32 y = *(u16 *)(p + 0x10); s32 z = *(s32 *)(p + 4); *(s32 *)&D_801C7E8C_t = *(s32 *)c; func_801C6ADC_t(x, y, z); } func_801C6E54_t(*(s32 *)p, *(u16 *)(p + 0x1E), *(s32 *)(p + 0x20)); func_801C71F8_t(*(s32 *)(p + 8), buf); } }

typedef struct { s16 x, y, z, p; } SV_h6ADC;
typedef struct { u8 r, g, b, c; } CV_h6ADC;
typedef struct { CV_h6ADC c[3]; s32 wC; SV_h6ADC v[3]; u8 p28[8]; s32 w30, w34; s16 h38, h3A, h3C, h3E; SV_h6ADC d, n; } Pt_h6ADC;
typedef struct { s32 w0, w4, w8; u16 hC, hE, h10, h12; } En_h6ADC;
extern void func_801C6ADC_h6ADC(SV_h6ADC *, u16, En_h6ADC *) asm("func_801C6ADC");
extern s32 D_801C7E8C_h6ADC asm("D_801C7E8C");
extern SV_h6ADC D_801C7E5C_h6ADC asm("D_801C7E5C");
extern s32 D_801C7E64_h6ADC asm("D_801C7E64");
extern Pt_h6ADC *func_801C6980_h6ADC(void) asm("func_801C6980");
extern void func_8001C244_h6ADC(CV_h6ADC *, s32 *, En_h6ADC *) asm("func_8001C244");
extern void VectorNormalSS_h6ADC(SV_h6ADC *, SV_h6ADC *) asm("VectorNormalSS");
extern s32 rand_h6ADC(void) asm("rand");
void func_801C6ADC_h6ADC(SV_h6ADC *vv, u16 n, En_h6ADC *e) {
    CV_h6ADC c;
    SV_h6ADC m;
    SV_h6ADC v[3];
    s32 un[12];
    s32 col = D_801C7E8C_h6ADC;
    s32 i, z, t;
    Pt_h6ADC *p;
    s32 x1, x3;
    u16 x2;

    i = n;
    if (i != 0) do {
        p = func_801C6980_h6ADC();
        v[0] = vv[e->h10];
        v[1] = vv[e->h12];
        v[2] = vv[e->hE];
        p->v[0] = v[0];
        p->v[1] = v[1];
        p->v[2] = v[2];
        p->d.p = 3;
        p->w30 = e->w4;
        p->w34 = e->w8;
        p->h38 = e->hC;
        func_8001C244_h6ADC(&c, &col, e);
        p->c[0] = c;
        p->c[1] = c;
        p->c[2] = c;
        m.x = (v[0].x + v[1].x + v[2].x) / 3;
        m.y = (v[0].y + v[1].y + v[2].y) / 3;
        m.z = (v[0].z + v[1].z + v[2].z) / 3;
        p->d.x = (D_801C7E5C_h6ADC.x - m.x) / D_801C7E64_h6ADC * 16;
        p->d.y = (D_801C7E5C_h6ADC.y - m.y) / D_801C7E64_h6ADC * 16;
        p->d.z = (D_801C7E5C_h6ADC.z - m.z) / D_801C7E64_h6ADC * 16;
        VectorNormalSS_h6ADC(&p->d, &p->n);
        p->n.x >>= 8;
        p->n.y >>= 8;
        p->n.z >>= 8;
        t = 0x1C49 - m.x;
        z = m.z >> 2;
        x1 = (u32)(z >= 0 ? t - z : t + z) >> 6;
        x2 = D_801C7E64_h6ADC;
        p->h3C = x1;
        p->h3E = x2;
        x3 = rand_h6ADC();
        i--;
        p->v[1].p = 0;
        p->v[2].p = x3 % 3;
        e++;
    } while (i != 0);
}

typedef struct { s16 x, y, z, p; } SV_h6E54;
typedef struct { u8 r, g, b, c; } CV_h6E54;
typedef struct { CV_h6E54 c[3]; s32 wC; SV_h6E54 v[3]; u8 p28[8]; s32 w30, w34; s16 h38, h3A, h3C, h3E; SV_h6E54 d, n; } Pt_h6E54;
typedef struct { CV_h6E54 c[3]; s32 w4, w8; u16 hC, hE, h10, h12; } En_h6E54;
extern void func_801C6E54_h6E54(SV_h6E54 *, u16, En_h6E54 *) asm("func_801C6E54");
extern s32 D_801C7E8C_h6E54 asm("D_801C7E8C");
extern SV_h6E54 D_801C7E5C_h6E54 asm("D_801C7E5C");
extern s32 D_801C7E64_h6E54 asm("D_801C7E64");
extern Pt_h6E54 *func_801C6980_h6E54(void) asm("func_801C6980");
extern void func_8001C244_h6E54(CV_h6E54 *, s32 *, CV_h6E54 *) asm("func_8001C244");
extern void VectorNormalSS_h6E54(SV_h6E54 *, SV_h6E54 *) asm("VectorNormalSS");
extern s32 rand_h6E54(void) asm("rand");
void func_801C6E54_h6E54(SV_h6E54 *vv, u16 n, En_h6E54 *e) {
    CV_h6E54 c, c1, c2;
    SV_h6E54 m;
    SV_h6E54 v[3];
    s32 un[12];
    s32 col = D_801C7E8C_h6E54;
    s32 i, z, t;
    Pt_h6E54 *p;
    s32 x1, x3;
    u16 x2;

    i = n;
    if (i != 0) do {
        p = func_801C6980_h6E54();
        v[0] = vv[e->h10];
        v[1] = vv[e->h12];
        v[2] = vv[e->hE];
        p->v[0] = v[0];
        p->v[1] = v[1];
        p->v[2] = v[2];
        p->d.p = 3;
        p->w30 = e->w4;
        p->w34 = e->w8;
        p->h38 = e->hC;
        func_8001C244_h6E54(&c, &col, &e->c[0]);
        func_8001C244_h6E54(&c1, &col, &e->c[1]);
        func_8001C244_h6E54(&c2, &col, &e->c[2]);
        p->c[0] = c;
        p->c[1] = c1;
        p->c[2] = c2;
        m.x = (v[0].x + v[1].x + v[2].x) / 3;
        m.y = (v[0].y + v[1].y + v[2].y) / 3;
        m.z = (v[0].z + v[1].z + v[2].z) / 3;
        p->d.x = (D_801C7E5C_h6E54.x - m.x) / D_801C7E64_h6E54 * 16;
        p->d.y = (D_801C7E5C_h6E54.y - m.y) / D_801C7E64_h6E54 * 16;
        p->d.z = (D_801C7E5C_h6E54.z - m.z) / D_801C7E64_h6E54 * 16;
        VectorNormalSS_h6E54(&p->d, &p->n);
        p->n.x >>= 8;
        p->n.y >>= 8;
        p->n.z >>= 8;
        t = 0x1C49 - m.x;
        z = m.z >> 2;
        x1 = (u32)(z >= 0 ? t - z : t + z) >> 6;
        x2 = D_801C7E64_h6E54;
        p->h3C = x1;
        p->h3E = x2;
        x3 = rand_h6E54();
        i--;
        e++;
        p->v[1].p = 0;
        p->v[2].p = x3 % 3;
    } while (i != 0);
}

typedef struct { s16 x, y, z, p; } SV_h71F8;
typedef struct { u8 r, g, b, c; } CV_h71F8;
typedef struct { CV_h71F8 c[3]; s32 wC; SV_h71F8 v[3]; u8 p28[8]; union { s32 w; u16 h[2]; } u30, u34; u16 h38, h3A; s16 h3C, h3E; SV_h71F8 d, n; } Pt_h71F8;
typedef struct { union { s32 w; u16 h[2]; } u0, u4; u16 h8, hA; CV_h71F8 c[4]; } En_h71F8;
extern s32 D_801C7E8C_h71F8 asm("D_801C7E8C");
extern SV_h71F8 D_801C7E5C_h71F8 asm("D_801C7E5C");
extern s32 D_801C7E64_h71F8 asm("D_801C7E64");
extern Pt_h71F8 *func_801C6980_h71F8(void) asm("func_801C6980");
extern void func_8001C244_h71F8(CV_h71F8 *, s32 *, CV_h71F8 *) asm("func_8001C244");
extern void VectorNormalSS_h71F8(SV_h71F8 *, SV_h71F8 *) asm("VectorNormalSS");
extern s32 rand_h71F8(void) asm("rand");
void func_801C71F8(En_h71F8 *a) {
    SV_h71F8 v[4];
    CV_h71F8 c0, c1, c2, c3;
    SV_h71F8 m;
    s32 col = D_801C7E8C_h71F8;
    s32 x, z, j, n, t, zz, s, k, r;
    En_h71F8 *e;
    SV_h71F8 *dd;
    Pt_h71F8 *p;

    v[0].y = 0;
    v[1].y = 0;
    v[2].y = 0;
    v[3].y = 0;
    dd = &D_801C7E5C_h71F8;
    k = 0x1C49;
    n = 0;
    for (z = 0x1400; z >= -0x13FF; z -= 0x400) {
        for (x = -0x1400, zz = z >> 2; x < 0x1400; x += 0x400, n++) {
            e = &a[n];
            v[0].x = x;
            v[0].z = z;
            v[1].x = x + 0x400;
            v[1].z = z;
            v[2].x = x;
            v[2].z = z - 0x400;
            v[3].x = x + 0x400;
            v[3].z = z - 0x400;
            func_8001C244_h71F8(&c0, &col, &e->c[0]);
            func_8001C244_h71F8(&c1, &col, &e->c[1]);
            func_8001C244_h71F8(&c2, &col, &e->c[2]);
            func_8001C244_h71F8(&c3, &col, &e->c[3]);
            t = k - x;
            for (j = 0; j < 2; j++) {
                s = (t + zz) >> 6;
                p = func_801C6980_h71F8();
                if (j == 0) {
                    p->v[0] = v[0];
                    p->v[1] = v[1];
                    p->v[2] = v[2];
                    p->u30.w = e->u0.w;
                    p->u34.w = e->u4.w;
                    p->h38 = e->h8;
                    p->c[0] = c0;
                    p->c[1] = c1;
                    p->c[2] = c2;
                } else {
                    p->v[0] = v[1];
                    p->v[1] = v[2];
                    p->v[2] = v[3];
                    p->u30.h[0] = e->u4.h[0];
                    p->u34.h[0] = e->h8;
                    p->h38 = e->hA;
                    p->c[0] = c1;
                    p->c[1] = c2;
                    p->c[2] = c3;
                }
                p->d.p = 3;
                p->u30.h[1] = e->u0.h[1];
                p->u34.h[1] = e->u4.h[1];
                m.x = (v[0].x + v[1].x + v[2].x + v[3].x) >> 2;
                m.y = (v[0].y + v[1].y + v[2].y + v[3].y) >> 2;
                m.z = (v[0].z + v[1].z + v[2].z + v[3].z) >> 2;
                p->d.x = (D_801C7E5C_h71F8.x - m.x) / D_801C7E64_h71F8 * 16;
                p->d.y = (dd->y - m.y) / D_801C7E64_h71F8 * 16;
                p->d.z = (dd->z - m.z) / D_801C7E64_h71F8 * 16;
                VectorNormalSS_h71F8(&p->d, &p->n);
                p->n.x >>= 8;
                p->n.y >>= 8;
                p->n.z >>= 8;
                if (zz >= 0) {
                    p->h3C = (t - zz) >> 6;
                } else {
                    p->h3C = s;
                }
                p->h3E = D_801C7E64_h71F8;
                r = rand_h71F8();
                p->v[1].p = 0;
                p->v[2].p = r % 3;
            }
        }
    }
}

extern s32 D_801C7E5C_b220 asm("D_801C7E5C");

void func_801C7680(u8 *arg0) {
    *(u16 *)(u8 *)(&D_801C7E5C_b220) = (u16) *(u16 *)(arg0 + 8);
    *(u16 *)((u8 *)(&D_801C7E5C_b220) + 2) = (u16) *(u16 *)(arg0 + 0xA);
    *(u16 *)((u8 *)(&D_801C7E5C_b220) + 4) = (u16) *(u16 *)(arg0 + 0xC);
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x46]; u16 h76; u8 p6[6]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; u8 p5[0x96]; u16 h146; } Kz_h76A4;
typedef struct { Kz_h76A4 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h76A4;
typedef struct { s16 x, y, z, w; } Sv_h76A4;
typedef struct { s32 x, y, z, w; } V4_h76A4;
typedef struct { s16 h0, h2, h4; } Tk_h76A4;
extern s32 D_801C7FD8_h76A4 asm("D_801C7FD8");
extern s32 D_801C7E58_h76A4 asm("D_801C7E58");
extern s32 D_801C7FD0_h76A4 asm("D_801C7FD0");
extern s32 D_801C7FCC_h76A4 asm("D_801C7FCC");
extern s32 D_801C7E64_h76A4 asm("D_801C7E64");
extern s32 func_801C69A4_h76A4(s32, s32) asm("func_801C69A4");
extern Sv_h76A4 D_801C7E5C_h76A4 asm("D_801C7E5C");
extern Sv_h76A4 D_801C7F7C_h76A4[] asm("D_801C7F7C");
extern s32 D_801C7FAC_h76A4[] asm("D_801C7FAC");
extern Kz_h76A4 *D_801C7E9C_h76A4[] asm("D_801C7E9C");
extern s32 D_801C7FD4_h76A4 asm("D_801C7FD4");
extern Ac_h76A4 *D_801C7FC4_h76A4 asm("D_801C7FC4");
extern V4_h76A4 D_801C7EBC_h76A4[] asm("D_801C7EBC");
extern Ac_h76A4 *func_800309D0_h76A4(s32) asm("func_800309D0");
void func_801C76A4(Tk_h76A4 *a) {
    s32 i;

    i = 0;
    D_801C7E58_h76A4 = 0x181;
    D_801C7FD0_h76A4 = 0;
    D_801C7FCC_h76A4 = a->h4;
    D_801C7E64_h76A4 = a->h4;
    D_801C7FD4_h76A4 = func_801C69A4_h76A4(D_801C7FD8_h76A4, 0);
    while ((D_801C7FC4_h76A4 = func_800309D0_h76A4(i)) != 0) {
        D_801C7E9C_h76A4[i] = D_801C7FC4_h76A4->m;
        D_801C7FAC_h76A4[i] = (0x1C49 - (D_801C7E9C_h76A4[i]->x84 >> 12)) >> 6;
        D_801C7F7C_h76A4[i].x = (D_801C7E5C_h76A4.x - (D_801C7EBC_h76A4[i].x >> 12)) / D_801C7E64_h76A4;
        D_801C7F7C_h76A4[i].y = (D_801C7E5C_h76A4.y - (D_801C7EBC_h76A4[i].y >> 12)) / D_801C7E64_h76A4;
        D_801C7F7C_h76A4[i].z = (D_801C7E5C_h76A4.z - (D_801C7EBC_h76A4[i].z >> 12)) / D_801C7E64_h76A4;
        i++;
    }
}

typedef union { s32 w[6]; s16 h[12]; u16 u[12]; u8 b[24]; } Ev_h780C;
typedef struct { s16 x, y, z, w; } Sv_h780C;
typedef struct { s32 x, y, z, w; } Vc_h780C;
typedef struct { u8 p[0x84]; Vc_h780C v84; u8 p1[0x10]; Sv_h780C vA4; } Kz_h780C;
typedef struct { Kz_h780C *m; } Ac_h780C;
typedef struct { u8 p[0x12]; s16 h12; } Q_h780C;
extern Ac_h780C *D_801C7FC4_h780C asm("D_801C7FC4");
extern Ac_h780C *func_800309D0_h780C(s32) asm("func_800309D0");
extern Kz_h780C *D_801C7E9C_h780C[] asm("D_801C7E9C");
extern Vc_h780C D_801C7EBC_h780C[] asm("D_801C7EBC");
extern Sv_h780C D_801C7F1C_h780C[] asm("D_801C7F1C");
extern s32 D_801C7E58_h780C asm("D_801C7E58");
extern Q_h780C *D_801C7FD8_h780C asm("D_801C7FD8");
extern s32 D_801C7FD0_h780C asm("D_801C7FD0");
extern s32 D_801C7FCC_h780C asm("D_801C7FCC");
/* Start: put every model at its place on the end screen. */
void func_801C780C(Ev_h780C *e) {
    s32 i = 0;

    while ((D_801C7FC4_h780C = func_800309D0_h780C(i)) != 0) {
        D_801C7E9C_h780C[i] = D_801C7FC4_h780C->m;
        D_801C7E9C_h780C[i]->v84 = D_801C7EBC_h780C[i];
        D_801C7E9C_h780C[i]->vA4 = D_801C7F1C_h780C[i];
        i++;
    }
    D_801C7E58_h780C = 0x182;
    D_801C7FD0_h780C = 0;
    D_801C7FD8_h780C->h12 = 0;
    D_801C7FCC_h780C = e->h[2];
}

typedef struct { s32 x, y, z, w; } V4_h7910;
typedef struct { s16 x, y, z, w; } S4_h7910;
typedef struct { u8 p[0x84]; V4_h7910 v84; u8 p1[0x10]; S4_h7910 vA4; } Ob_h7910;
typedef struct { Ob_h7910 *w0; } Ac_h7910;
extern Ac_h7910 *func_800309D0_h7910(s32) asm("func_800309D0");
extern Ac_h7910 *D_801C7FC4_h7910 asm("D_801C7FC4");
extern Ob_h7910 *D_801C7E9C_h7910[] asm("D_801C7E9C");
extern V4_h7910 D_801C7EBC_h7910[] asm("D_801C7EBC");
extern S4_h7910 D_801C7F1C_h7910[] asm("D_801C7F1C");
extern S4_h7910 D_801C7F4C_h7910[] asm("D_801C7F4C");
extern s32 rand_h7910(void) asm("rand");
extern s32 D_801C7E54_h7910 asm("D_801C7E54");
extern s32 D_801C7E58_h7910 asm("D_801C7E58");
extern s32 D_801C7FD0_h7910 asm("D_801C7FD0");
extern s32 D_801C7FCC_h7910 asm("D_801C7FCC");
extern s32 func_80041F0C_h7910(s32, s32) asm("func_80041F0C");
extern s32 func_80041F6C_h7910(s32) asm("func_80041F6C");
extern s32 D_801C7FD8_h7910 asm("D_801C7FD8");
extern u8 D_801C7DF4_h7910[] asm("D_801C7DF4");
extern void func_80029C68_h7910(void *) asm("func_80029C68");
extern void func_8002E5B8_h7910(void) asm("func_8002E5B8");
void func_801C7910(void) {
    s32 i;

    for (i = 0; (D_801C7FC4_h7910 = func_800309D0_h7910(i)) != 0; i++) {
        D_801C7E9C_h7910[i] = D_801C7FC4_h7910->w0;
        D_801C7EBC_h7910[i] = D_801C7E9C_h7910[i]->v84;
        D_801C7F1C_h7910[i] = D_801C7E9C_h7910[i]->vA4;
        D_801C7F4C_h7910[i].x = rand_h7910() % 40;
        D_801C7F4C_h7910[i].y = rand_h7910() % 40;
        D_801C7F4C_h7910[i].z = rand_h7910() % 40;
    }
    D_801C7E54_h7910 = 0;
    D_801C7E58_h7910 = 0;
    D_801C7FD0_h7910 = 0;
    D_801C7FCC_h7910 = 0;
    D_801C7FD8_h7910 = func_80041F6C_h7910(func_80041F0C_h7910(0x13, 0));
    func_80029C68_h7910(D_801C7DF4_h7910);
    func_8002E5B8_h7910();
}

typedef struct { s16 x, y, z, w; } S4_h7ADC;
typedef struct { u8 p[0x84]; s32 w84, w88, w8C; u8 p1[0x14]; u16 hA4, hA6, hA8; } Mo_h7ADC;
typedef struct { Mo_h7ADC *w0; } Ac_h7ADC;
typedef struct { u8 p[8]; s32 w8; u8 p1[6]; s16 h12; } Pk_h7ADC;
extern s32 D_801C7E58_h7ADC asm("D_801C7E58");
extern s16 D_1F800010_h7ADC asm("D_1F800010");
extern s32 D_801C7FD0_h7ADC asm("D_801C7FD0");
extern s32 D_8007ED6C_h7ADC asm("D_8007ED6C");
extern void SetRotMatrix_h7ADC(s32) asm("SetRotMatrix");
extern void SetTransMatrix_h7ADC(s32) asm("SetTransMatrix");
extern Pk_h7ADC *D_801C7FD4_h7ADC asm("D_801C7FD4");
extern s32 D_8007EE0C_h7ADC asm("D_8007EE0C");
extern void func_801C61C8_h7ADC(Pk_h7ADC *, s32, s32, s32) asm("func_801C61C8");
extern Mo_h7ADC *D_801C7E9C_h7ADC[] asm("D_801C7E9C");
extern S4_h7ADC D_801C7F7C_h7ADC[] asm("D_801C7F7C");
extern Pk_h7ADC *D_801C7FD8_h7ADC asm("D_801C7FD8");
extern Ac_h7ADC *func_800309D0_h7ADC(s32) asm("func_800309D0");
extern Ac_h7ADC *D_801C7FC4_h7ADC asm("D_801C7FC4");
extern s32 D_801C7FAC_h7ADC[] asm("D_801C7FAC");
extern s32 D_801C7FCC_h7ADC asm("D_801C7FCC");
extern S4_h7ADC D_801C7F4C_h7ADC[] asm("D_801C7F4C");
void func_801C7ADC(void) {
    s32 i;
    Ac_h7ADC *c;

    if (D_801C7E58_h7ADC == 0x181) {
        i = 0;
        D_801C7FD0_h7ADC += D_1F800010_h7ADC;
        SetRotMatrix_h7ADC(D_8007ED6C_h7ADC);
        SetTransMatrix_h7ADC(D_8007ED6C_h7ADC);
        D_801C7FD4_h7ADC->w8 = 0x808080;
        func_801C61C8_h7ADC(D_801C7FD4_h7ADC, i, i, D_8007EE0C_h7ADC);
        D_801C7FD8_h7ADC->h12 = 1;
        for (;; i++) {
            c = func_800309D0_h7ADC(i);
            D_801C7FC4_h7ADC = c;
            if (c == 0) {
                break;
            }
            D_801C7E9C_h7ADC[i] = c->w0;
            if (D_801C7FAC_h7ADC[i] < D_801C7FD0_h7ADC) {
                if (D_801C7FD0_h7ADC < D_801C7FCC_h7ADC + D_801C7FAC_h7ADC[i]) {
                    D_801C7E9C_h7ADC[i]->w84 += D_801C7F7C_h7ADC[i].x * D_1F800010_h7ADC << 12;
                    D_801C7E9C_h7ADC[i]->w88 += D_801C7F7C_h7ADC[i].y * D_1F800010_h7ADC << 12;
                    D_801C7E9C_h7ADC[i]->w8C += D_801C7F7C_h7ADC[i].z * D_1F800010_h7ADC << 12;
                    D_801C7E9C_h7ADC[i]->hA4 += D_801C7F4C_h7ADC[i].x * D_1F800010_h7ADC;
                    D_801C7E9C_h7ADC[i]->hA6 += D_801C7F4C_h7ADC[i].y * D_1F800010_h7ADC;
                    D_801C7E9C_h7ADC[i]->hA8 += D_801C7F4C_h7ADC[i].z * D_1F800010_h7ADC;
                }
            } else if (D_801C7FAC_h7ADC[i] < D_801C7FD0_h7ADC - 0x32) {
                D_801C7E9C_h7ADC[i]->w84 += D_801C7F7C_h7ADC[i].x * D_1F800010_h7ADC << 10;
                D_801C7E9C_h7ADC[i]->w8C += D_801C7F7C_h7ADC[i].z * D_1F800010_h7ADC << 10;
            }
        }
    }
}

s32 func_80029C94_b221(s32 *) asm("func_80029C94");
s32 func_801C5EF8_b221(s32) asm("func_801C5EF8");
extern s32 D_801C7DF4_b221 asm("D_801C7DF4");
extern s32 D_801C7FD4_b221 asm("D_801C7FD4");
extern u8 *D_801C7FD8_b221 asm("D_801C7FD8");

void func_801C7D64(void) {
    func_801C5EF8_b221(D_801C7FD4_b221);
    *(s16 *)(D_801C7FD8_b221 + 0x12) = 0;
    func_80029C94_b221(&D_801C7DF4_b221);
}
