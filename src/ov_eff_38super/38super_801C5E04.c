#include "common.h"

typedef union { s32 w[6]; s16 h[12]; u16 u[12]; u8 b[24]; } Ev_h5E04;
typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; s16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x4E]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; } Kz_h5E04;
typedef struct { Kz_h5E04 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h5E04;
typedef struct { u16 h0, h2; s32 w4, w8, wC; Kz_h5E04 *w10; } Tk_h5E04;
extern s32 func_8002CEB4_h5E04(s32, Ev_h5E04 *) asm("func_8002CEB4");
extern void func_801C661C_h5E04() asm("func_801C661C");
extern void func_801C6660_h5E04() asm("func_801C6660");
extern void func_801C6668_h5E04() asm("func_801C6668");
extern Ac_h5E04 *func_800309D0_h5E04(s32) asm("func_800309D0");
extern Tk_h5E04 *func_8003C630_h5E04(s32, void *) asm("func_8003C630");
extern void func_801C6134_h5E04() asm("func_801C6134");
/* Effect message handler. */
s32 func_801C5E04(s32 mode, Ev_h5E04 *a) {
    s32 ret;
    Ev_h5E04 *e = a;
    Ac_h5E04 *ac;
    Tk_h5E04 *t;
    s32 i;

    switch (mode) {
    case 0x100:
        i = 0;
        while ((ac = func_800309D0_h5E04(i++)) != 0) {
            t = func_8003C630_h5E04(0x14, func_801C6134_h5E04);
            t->h0 = 0;
            t->h2 = e->u[2];
            t->w10 = ac->m;
            t->w4 = e->h[4];
        }
        break;
    case 0:
        func_801C661C_h5E04();
        break;
    case 1:
        func_801C6660_h5E04();
        break;
    case 2:
        func_801C6668_h5E04();
        ret = func_8002CEB4_h5E04(2, a);
        break;
    default:
        ret = func_8002CEB4_h5E04(mode, a);
        break;
    }
    return ret;
}

s32 func_80095928_b0(s32, s32) asm("func_80095928");
s32 func_80025044_b0(s32) asm("func_80025044");
extern s32 D_8007EE10_b0 asm("D_8007EE10");
extern s16 *D_800A123C_b0 asm("D_800A123C");
void func_801C5F04(s32 arg0)
{
  s32 sp10;
  s32 temp_v0;
  s16 *var_s0;
  s16 *var_s1;
  s32 var_s2;
  func_80095928_b0(arg0, (s32) (&sp10));
  var_s1 = D_800A123C_b0;
  var_s2 = 0;
  if (sp10 != 0)
  {
    do
    {
      var_s2 += 1;
      var_s0 = (void *) (2 + ((s32) var_s1));
      temp_v0 = *var_s1;
      *var_s0 = ((u16) (*var_s0)) + (func_80025044_b0((temp_v0 * 0x10) + (D_8007EE10_b0 * 8)) >> 6);
      var_s1 = (void *) (8 + ((s32) var_s1));
      var_s0 += 8;
    }
    while (var_s2 != sp10);
  }
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x44]; u16 h74, h76; u8 p6[2]; u16 h7A; u8 p7[2]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE, hB0; } Kz_h5F9C;
typedef struct { s16 x, y, z, w; } Sv_h5F9C;
typedef struct { s32 x, y, z, w; } V4_h5F9C;
extern s32 D_800A123C_h5F9C asm("D_800A123C");
extern s32 D_800A126C_h5F9C asm("D_800A126C");
extern s32 D_800A1270_h5F9C asm("D_800A1270");
extern s32 D_800A1240_h5F9C asm("D_800A1240");
extern s32 D_800A1224_h5F9C asm("D_800A1224");
extern s32 D_800A122C_h5F9C asm("D_800A122C");
extern void func_8009789C_h5F9C(Kz_h5F9C *, s32, V4_h5F9C *) asm("func_8009789C");
extern void func_80021C38_h5F9C(Sv_h5F9C *, s32) asm("func_80021C38");
extern s32 func_8009580C_h5F9C(s32) asm("func_8009580C");
extern void func_80020E94_h5F9C(Kz_h5F9C *, s32, s32) asm("func_80020E94");
extern void func_80098BFC_h5F9C(Kz_h5F9C *, s32 *) asm("func_80098BFC");
extern void func_80097918_h5F9C(Kz_h5F9C *, void *, void *) asm("func_80097918");
extern void func_801C5F04_h5F9C(Kz_h5F9C *) asm("func_801C5F04");
extern void *D_800A1274_h5F9C asm("D_800A1274");
extern void SetRotMatrix_h5F9C(void *) asm("SetRotMatrix");
extern void SetTransMatrix_h5F9C(void *) asm("SetTransMatrix");
extern void func_8009CDDC_h5F9C(Kz_h5F9C *, s32) asm("func_8009CDDC");
extern void func_800AB82C_h5F9C(Kz_h5F9C *, s32) asm("func_800AB82C");
void func_801C5F9C(Kz_h5F9C *k, s32 ot) {
    V4_h5F9C v;
    Sv_h5F9C s;
    s32 i, n;
    u8 f;

    D_800A1270_h5F9C = D_800A126C_h5F9C = D_800A123C_h5F9C;
    D_800A122C_h5F9C = D_800A1224_h5F9C = D_800A1240_h5F9C;
    if (!(k->h7E & 1)) {
        func_8009789C_h5F9C(k, 9, &v);
        s.x = v.x;
        s.y = v.y;
        s.z = v.z;
        func_80021C38_h5F9C(&s, 0);
        if (k->h7E & 0x160) {
            func_80020E94_h5F9C(k, D_800A1270_h5F9C, D_800A122C_h5F9C);
        } else {
            n = func_8009580C_h5F9C(*(s32 *)k);
            for (i = 0, f = 0; i < n; i++) {
                f |= ((u8 *)k)[i * 4 + 0x37];
            }
            if (f & 0x60) {
                func_80020E94_h5F9C(k, D_800A1270_h5F9C, D_800A122C_h5F9C);
            } else {
                func_80098BFC_h5F9C(k, &D_800A1270_h5F9C);
            }
        }
        func_80097918_h5F9C(k, (u8 *)k + 0x1E4, (u8 *)k + 0x1EC);
        func_801C5F04_h5F9C(k);
        SetRotMatrix_h5F9C(D_800A1274_h5F9C);
        SetTransMatrix_h5F9C(D_800A1274_h5F9C);
        func_8009CDDC_h5F9C(k, ot);
        if (k->h7E & 0x200) {
            func_800AB82C_h5F9C(k, ot);
        }
    }
}

typedef struct { s16 x, y, z, w; } Sv_h6134;
typedef struct { s16 x, y, z; } S3_h6134;
typedef struct { s32 x, y, z, w; } V4_h6134;
typedef struct { s32 w0; u8 p[0x7A]; u16 h7E; u8 p1[0x164]; u8 b1E4[8], b1EC[8]; } Kz_h6134;
typedef struct { s16 h0, h2; s32 w4, w8, wC; Kz_h6134 *w10; } Tk_h6134;
extern void func_801C6134_h6134(Tk_h6134 *) asm("func_801C6134");
extern s16 D_1F800010_h6134 asm("D_1F800010");
extern void func_80094140_h6134(Kz_h6134 *) asm("func_80094140");
extern void func_80094318_h6134(Kz_h6134 *) asm("func_80094318");
extern void func_80095928_h6134(Kz_h6134 *, s32 *) asm("func_80095928");
extern void func_80033F20_h6134(Tk_h6134 *) asm("func_80033F20");
extern void func_80096888_h6134(Kz_h6134 *) asm("func_80096888");
extern s32 func_80025114_h6134(s32) asm("func_80025114");
extern void func_800B63B4_h6134(Kz_h6134 *, s32) asm("func_800B63B4");
extern void Square0_h6134(V4_h6134 *, V4_h6134 *) asm("Square0");
extern s32 SquareRoot0_h6134(s32) asm("SquareRoot0");
extern S3_h6134 D_801C66DC_h6134 asm("D_801C66DC");
extern s32 D_8007EE0C_h6134 asm("D_8007EE0C");
extern Sv_h6134 *D_800A123C_h6134 asm("D_800A123C");
extern Sv_h6134 *D_800A126C_h6134 asm("D_800A126C");
extern Sv_h6134 *D_800A1270_h6134 asm("D_800A1270");
extern s32 D_800A1240_h6134 asm("D_800A1240");
extern s32 D_800A1224_h6134 asm("D_800A1224");
extern s32 D_800A122C_h6134 asm("D_800A122C");
extern void *D_800A1274_h6134 asm("D_800A1274");
extern void SetRotMatrix_h6134(void *) asm("SetRotMatrix");
extern void SetTransMatrix_h6134(void *) asm("SetTransMatrix");
extern void func_8009789C_h6134(Kz_h6134 *, s32, V4_h6134 *) asm("func_8009789C");
extern void func_80021C38_h6134(Sv_h6134 *, s32) asm("func_80021C38");
extern s32 func_8009580C_h6134(s32) asm("func_8009580C");
extern void func_80020E94_h6134(Kz_h6134 *, Sv_h6134 *, s32) asm("func_80020E94");
extern void func_80098BFC_h6134(Kz_h6134 *, Sv_h6134 **) asm("func_80098BFC");
extern void func_80097918_h6134(Kz_h6134 *, void *, void *) asm("func_80097918");
void func_801C6134_h6134(Tk_h6134 *t) {
    V4_h6134 b, a, v;
    Sv_h6134 s;
    V4_h6134 b2, a2;
    s32 n, n2;
    s32 i, j, m, thr, d, e, lo, hi, cnt, ang;
    u8 f;
    Sv_h6134 *p, *p2;
    Kz_h6134 *k = t->w10;

    if (t->h0 == 0) {
        lo = 0x7FFF;
        hi = 0;
        func_80094140_h6134(k);
        func_80094318_h6134(k);
        D_800A1270_h6134 = D_800A126C_h6134 = D_800A123C_h6134;
        D_800A122C_h6134 = D_800A1224_h6134 = D_800A1240_h6134;
        func_80095928_h6134(k, &n);
        p = D_800A123C_h6134;
        for (i = 0; i != n; i++, p++) {
            a.x = p->x - D_801C66DC_h6134.x;
            a.y = p->y - D_801C66DC_h6134.y;
            a.z = p->z - D_801C66DC_h6134.z;
            Square0_h6134(&a, &b);
            d = SquareRoot0_h6134(b.x + b.y + b.z);
            if (d < lo) {
                lo = d;
            }
            if (hi < d) {
                hi = d;
            }
        }
        t->wC = lo;
        t->w8 = hi + (hi - lo) / 16;
    }
    t->h0 += D_1F800010_h6134;
    if (t->h2 < t->h0) {
        func_80033F20_h6134(t);
        return;
    }
    func_80096888_h6134(k);
    func_80094140_h6134(k);
    func_80094318_h6134(k);
    D_800A1270_h6134 = D_800A126C_h6134 = D_800A123C_h6134;
    D_800A122C_h6134 = D_800A1224_h6134 = D_800A1240_h6134;
    func_8009789C_h6134(k, 9, &v);
    s.x = v.x;
    s.y = v.y;
    s.z = v.z;
    func_80021C38_h6134(&s, 0);
    if (k->h7E & 0x160) {
        func_80020E94_h6134(k, D_800A1270_h6134, D_800A122C_h6134);
    } else {
        cnt = func_8009580C_h6134(k->w0);
        for (f = 0, m = 0; m < cnt; m++) {
            f |= ((u8 *)k)[m * 4 + 0x37];
        }
        if (f & 0x60) {
            func_80020E94_h6134(k, D_800A1270_h6134, D_800A122C_h6134);
        } else {
            func_80098BFC_h6134(k, &D_800A1270_h6134);
        }
    }
    func_80097918_h6134(k, k->b1E4, k->b1EC);
    thr = t->wC + (t->w8 - t->wC) * t->h0 / t->h2;
    func_80095928_h6134(k, &n2);
    p2 = D_800A123C_h6134;
    for (j = 0; j != n2; j++, p2++) {
        a2.x = p2->x - D_801C66DC_h6134.x;
        a2.y = p2->y - D_801C66DC_h6134.y;
        a2.z = p2->z - D_801C66DC_h6134.z;
        Square0_h6134(&a2, &b2);
        e = SquareRoot0_h6134(b2.x + b2.y + b2.z);
        if (e < thr) {
            s32 w = t->wC, h = t->h2, u, x0;

            u = e - w;
            u *= h;
            u /= t->w8 - w;
            x0 = t->h0 - u;
            h -= u;
            x0 <<= 10;
            ang = x0 / h + 0x400;
            p2->x += a2.x * func_80025114_h6134(ang) / 4096;
            p2->y += a2.y * func_80025114_h6134(ang) / 4096;
            p2->z += a2.z * func_80025114_h6134(ang) / 4096;
        }
    }
    SetRotMatrix_h6134(D_800A1274_h6134);
    SetTransMatrix_h6134(D_800A1274_h6134);
    func_800B63B4_h6134(k, D_8007EE0C_h6134);
    k->h7E |= 1;
}

s32 func_80029C68_b85(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b85() asm("func_8002E5B8");
extern s32 D_801C66AC_b85 asm("D_801C66AC");
extern s32 D_801C66DC_b85 asm("D_801C66DC");

void func_801C661C(void) {
    func_80029C68_b85(&D_801C66AC_b85);
    func_8002E5B8_b85();
    *(s16 *)(u8 *)(&D_801C66DC_b85) = 0;
    *(s16 *)((u8 *)(&D_801C66DC_b85) + 2) = -0x6C0;
    *(s16 *)((u8 *)(&D_801C66DC_b85) + 4) = 0;
}

void func_801C6660(void) {
}

s32 func_80029C94_b86(s32 *) asm("func_80029C94");
extern s32 D_801C66AC_b86 asm("D_801C66AC");

void func_801C6668(void) {
    func_80029C94_b86(&D_801C66AC_b86);
}
