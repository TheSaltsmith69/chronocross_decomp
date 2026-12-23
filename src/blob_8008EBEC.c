#include "common.h"

/* Turn the offsets of a model file into pointers (GsMapModelingData). */
void func_8008EBEC(s32 *h) {
    s32 n, cnt, j;
    s32 *p, *q;
    s32 *b;

    b = h;
    if (h[0] < 0) {
        n = h[0] & 0x7FFFFFFF;
        cnt = (s32)(h + 4); /* FAKE: through cnt, only decides the registers */
        p = (s32 *)cnt;
        cnt = n - 1;
        h[0] = n;
        h[2] += (s32)h;
        h[3] += (s32)h;
        for (; cnt != -1; cnt--) {
            *p += (s32)b;
            q = (s32 *)*p;
            p++;
            j = *q;
            j--;
            q++;
            for (; j != -1; j--) {
                q++;
                *q += (s32)b;
                q++;
            }
        }
    }
}

void func_8008EC94(s32 *hdr) {
    s32 n, cnt, lim, lim2;
    s32 *p, *q;
    s32 *base;
    n = hdr[0];
    base = hdr;
    if (n < 0) return;
    p = hdr + 4;
    cnt = n; cnt--;
    hdr[2] -= (s32)hdr;
    hdr[3] -= (s32)hdr;
    if (n != 0) {
        lim = -1;
        do {
            q = (s32 *)*p;
            *p = (s32)q - (s32)base;
            p++;
            n = *q;
            n--;
            q++;
            if (n != lim) {
                lim2 = -1;
                do {
                    q++;
                    *q -= (s32)base;
                    n--;
                    q++;
                } while (n != lim2);
            }
            cnt--;
        } while (cnt != lim);
    }
    hdr[0] |= 0x80000000;
}

typedef struct { s16 x, y, z, pad; } E_hED38;
typedef struct { s32 w0, w4, w8, wC, w10, w14; s16 h18, h1A; s32 w1C; s16 h20, h22, h24, h26; E_hED38 e[6]; s32 p; } O_hED38;
void * func_8003D8F4_hED38(s32, s32, s32) asm("func_8003D8F4");
void func_8008EF88_hED38(O_hED38 *) asm("func_8008EF88");
/* Allocate and set up an object for animation i of a file. */
O_hED38 *func_8008ED38(s32 *h, s32 i, s32 heap) {
    O_hED38 *o = func_8003D8F4_hED38(sizeof(O_hED38), heap, 4);
    s32 j;

    o->w0 = h[i + 4];
    o->w4 = h[2];
    o->wC = h[3];
    o->w14 = h[1];
    o->w8 = 0;
    o->w10 = 0;
    o->h18 = o->h1A = 0;
    o->h24 = o->h26 = 0;
    o->h20 = 0;
    o->w1C = 0x808080;
    for (j = 0; j < 6; j++) {
        o->e[j].x = o->e[j].y = o->e[j].z = 0;
    }
    func_8008EF88_hED38(o);
    return o;
}

typedef struct { s16 x, y, z, pad; } E_hEDF8;
typedef struct { s32 w0, w4, w8, wC, w10, w14; s16 h18, h1A; s32 w1C; s16 h20, h22, h24, h26; E_hEDF8 e[6]; s32 p; } O_hEDF8;
extern char D_8008E4A0_hEDF8[] asm("D_8008E4A0");
void func_80029DD8_hEDF8(char *) asm("func_80029DD8");
void func_8008EF88_hEDF8(O_hEDF8 *) asm("func_8008EF88");
/* Same, in memory the caller owns; returns the end of it. */
O_hEDF8 *func_8008EDF8(s32 *h, s32 i, O_hEDF8 *o, O_hEDF8 *end) {
    s32 j;

    if (end < o + 1) {
        func_80029DD8_hEDF8(D_8008E4A0_hEDF8);
    }
    o->w0 = h[i + 4];
    o->w4 = h[2];
    o->wC = h[3];
    o->w14 = h[1];
    o->w8 = 0;
    o->w10 = 0;
    o->h18 = o->h1A = 0;
    o->h24 = o->h26 = 0;
    o->h20 = 0;
    o->w1C = 0x808080;
    for (j = 0; j < 6; j++) {
        o->e[j].x = o->e[j].y = o->e[j].z = 0;
    }
    func_8008EF88_hEDF8(o);
    return o + 1;
}

s32 func_8003D504_b0(s32) asm("func_8003D504");


void func_8008EEC8(u8 *arg0) {
    u8 *temp_a0;
    u8 *temp_a0_2;

    if (arg0 != NULL) {
        temp_a0 = *(u8 **)(arg0 + 8);
        if (temp_a0 != NULL) {
            func_8003D504_b0(temp_a0);
        }
        temp_a0_2 = *(u8 **)(arg0 + 0x10);
        if (temp_a0_2 != NULL) {
            func_8003D504_b0(temp_a0_2);
        }
        func_8003D504_b0(arg0);
    }
}

void func_8008EF24(u8 *arg0, s32 arg1) {
    *(u16 *)(arg0 + 0x1A) = (u16) (*(u16 *)(arg0 + 0x1A) | arg1);
}

void func_8008EF38(u8 *arg0, s32 arg1) {
    *(u16 *)(arg0 + 0x1A) = (u16) (*(u16 *)(arg0 + 0x1A) & ~arg1);
}

void func_8008EF4C(u8 *arg0, u8 *arg1) {
    memcpy(arg0 + 0x1C, arg1, 4);
}

void func_8008EF68(u8 *arg0, s32 arg1) {
    *(s16 *)(arg0 + 0x20) = (s16) ((arg1 & 3) << 5);
}

void func_8008EF78(u8 *arg0, s16 arg1) {
    *(s16 *)(arg0 + 0x26) = arg1;
}

void func_8008EF80(u8 *arg0, s32 arg1) {
    *(s32 *)(arg0 + 0x58) = arg1;
}

void func_80090E6C();

void func_8008EF88(u8 *arg0) {
    *(s32 **)(arg0 + 0x58) = func_80090E6C;
}

void func_8008EF98(u8 *arg0, s32 *arg1) {
    *arg1 = (s32) *(u16 *)(arg0 + 0x16);
}

void func_8008EFA4(u8 *arg0, s32 *arg1) {
    *arg1 = *(u16 *)(arg0 + 6) * 8;
}

void func_8008EFB8(u8 *arg0, s32 *arg1) {
    *arg1 = (s32) *(u16 *)(arg0 + 0x14);
}

s32 OuterProduct0_b6(s32 *, s32 *, s32 *) asm("OuterProduct0");
s32 VectorNormalS_b6(s32 *, s32) asm("VectorNormalS");
extern s32 D_800A120C_b6 asm("D_800A120C");
s32 func_8008EFC4(s32 p0, s32 p1, s32 p2, s32 sh) {
    s16 *q;
    s32 a[3];
    s32 b[3];
    s32 c[3];
    s32 s;

    q = (s16 *)p0;
    a[0] = ((s16 *)p1)[0] - q[0];
    a[1] = ((s16 *)p1)[1] - q[1];
    a[2] = ((s16 *)p1)[2] - q[2];
    b[0] = ((s16 *)p2)[0] - q[0];
    b[1] = ((s16 *)p2)[1] - q[1];
    b[2] = ((s16 *)p2)[2] - q[2];
    s = D_800A120C_b6;
    OuterProduct0_b6(a, b, c);
    c[0] >>= s;
    c[1] >>= s;
    c[2] >>= s;
    return VectorNormalS_b6(c, sh);
}

void func_8008F1A8_hF0AC() asm("func_8008F1A8");
void func_8008F21C_hF0AC() asm("func_8008F21C");
void func_8008F290_hF0AC() asm("func_8008F290");
void func_8008F304_hF0AC() asm("func_8008F304");
/* Dispatch each primitive block of a list on its polygon type. */
void func_8008F0AC(u32 **list, s32 a, s32 b) {
    u32 *p = *list;
    s32 n = *p++;
    s32 id, cnt;
    void *prim;

    while (--n != -1) {
        id = *p++;
        prim = (void *)*p++;
        cnt = id >> 16;
        switch (id & 0x3C) {
        case 0x20:
            break;
        case 0x24:
            func_8008F1A8_hF0AC(prim, cnt, a, b);
            break;
        case 0x34:
            func_8008F21C_hF0AC(prim, cnt, a, b);
            break;
        case 0x2C:
            func_8008F290_hF0AC(prim, cnt, a, b);
            break;
        case 0x3C:
            func_8008F304_hF0AC(prim, cnt, a, b);
            break;
        }
    }
}

void func_8008F1A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    u32 new_var;
    u32 mask;
    u32 temp_v1_2;
    s32 var_t1;
    u32 temp_a1;
    u32 temp_v1;
    u8 *var_t0;

    var_t1 = arg1;
    mask = 0xFFE0FFFF;
    var_t0 = (u8 *)(arg0 + 8);
    do {
        temp_a1 = *(u32 *)var_t0;
        var_t1 -= 1;
        temp_v1 = temp_a1 >> 16;
        new_var = (temp_v1 << 6) & 0x3C0;
        temp_v1_2 = (temp_v1 << 4) & 0x100;
        new_var += arg2;
        temp_v1_2 += arg3;
        *(u32 *)var_t0 = (temp_a1 & mask) |
            (((((s32)(temp_v1_2 & 0x100) >> 4) | ((s32)(new_var & 0x3FF) >> 6)) |
              ((temp_v1_2 & 0x200) << 2)) << 16);
        var_t0 += 0x14;
    } while (var_t1 != 0);
}

void func_8008F21C(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    u32 mask;
    s32 temp_v1_2;
    int new_var2;
    s32 var_t1;
    u32 temp_a1;
    u32 temp_v1;
    u32 *var_t0;

    var_t1 = arg1;
    mask = 0xFFE0FFFF;
    var_t0 = (u32 *)(arg0 + 0x10);
    do {
        temp_a1 = *var_t0;
        var_t1 -= 1;
        temp_v1 = temp_a1 >> 0x10;
        new_var2 = (temp_v1 << 6) & 0x3C0;
        temp_v1_2 = (temp_v1 * 0x10) & 0x100;
        new_var2 = new_var2 + arg2;
        temp_v1_2 = temp_v1_2 + arg3;
        *var_t0 = (temp_a1 & mask)
            | ((temp_v1_2 & 0x100) >> 4 | (new_var2 & 0x3FF) >> 6
               | (temp_v1_2 & 0x200) * 4) << 0x10;
        var_t0 += 7;
    } while (var_t1 != 0);
}

void func_8008F290(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
  int new_var2;
  s32 temp_v1_2;
  s32 var_t1;
  u32 temp_a1;
  u32 new_var;
  u32 temp_v1;
  unsigned short new_var3;
  u8 *var_t0;
  var_t1 = arg1;
  new_var2 = 0xFFE0FFFF;
  var_t0 = ((u8 *) arg0) + 8;
  do
  {
    temp_a1 = *((u32 *) var_t0);
    var_t1 -= 1;
    temp_v1 = temp_a1 >> 0x10;
    new_var = (temp_v1 << 6) & 0x3C0;
    new_var3 = (temp_v1 * 0x10) & 0x100;
    temp_v1_2 = new_var3 + arg3;
    new_var += arg2;
    *((u32 *) var_t0) = (temp_a1 & new_var2) | ((((((s32) (temp_v1_2 & 0x100)) >> 4) | (((s32) (new_var & 0x3FF)) >> 6)) | ((temp_v1_2 & 0x200) * 4)) << 0x10);
    var_t0 += 0x18;
  }
  while (var_t1 != 0);
}

void func_8008F304(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    u32 mask;
    u32 *var_t0;
    s32 var_t1;
    u32 temp_a1;
    u32 temp_v1;
    s32 temp_a0;
    s32 temp_v1_2;

    var_t1 = arg1;
    mask = 0xFFE0FFFF;
    var_t0 = (u32 *)(arg0 + 0x14);
    do {
        temp_a1 = *var_t0;
        var_t1 -= 1;
        temp_v1 = temp_a1 >> 16;
        temp_a0 = (temp_v1 << 6) & 0x3C0;
        temp_v1_2 = (temp_v1 << 4) & 0x100;
        temp_a0 += arg2;
        temp_v1_2 += arg3;
        *var_t0 = (temp_a1 & mask) | (((((temp_v1_2 & 0x100) >> 4) | ((temp_a0 & 0x3FF) >> 6)) | ((temp_v1_2 & 0x200) << 2)) << 16);
        var_t0 += 9;
    } while (var_t1 != 0);
}

const s32 D_8008E52C = 0; /* aligns the jump table */
void func_8008F474_hF378() asm("func_8008F474");
void func_8008F4AC_hF378() asm("func_8008F4AC");
void func_8008F4E4_hF378() asm("func_8008F4E4");
void func_8008F51C_hF378() asm("func_8008F51C");
/* Dispatch each primitive block of a list on its polygon type. */
void func_8008F378(u32 **list, s32 a, s32 b) {
    u32 *p = *list;
    s32 n = *p++;
    s32 id, cnt;
    void *prim;

    while (--n != -1) {
        id = *p++;
        prim = (void *)*p++;
        cnt = id >> 16;
        switch (id & 0x3C) {
        case 0x20:
            break;
        case 0x24:
            func_8008F474_hF378(prim, cnt, a, b);
            break;
        case 0x34:
            func_8008F4AC_hF378(prim, cnt, a, b);
            break;
        case 0x2C:
            func_8008F4E4_hF378(prim, cnt, a, b);
            break;
        case 0x3C:
            func_8008F51C_hF378(prim, cnt, a, b);
            break;
        }
    }
}

void func_8008F474(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 mask;

    mask = ((arg3 << 6) | ((arg2 >> 4) & 0x3F)) << 16;
    arg0 += 4;
    do {
        arg1 -= 1;
        *(s32 *)arg0 = (s32)(*(u16 *)arg0 | mask);
        arg0 += 20;
    } while (arg1 != 0);
}

void func_8008F4AC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 v;

    arg3 <<= 6;
    arg2 >>= 4;
    arg2 &= 0x3F;
    arg3 |= arg2;
    arg3 <<= 16;
    arg0 += 0xC;
    do {
        v = *(u16 *)arg0;
        arg1--;
        *(u32 *)arg0 = v | arg3;
        arg0 += 0x1C;
    } while (arg1 != 0);
}

void func_8008F4E4(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 tmp;

    arg3 <<= 6;
    arg2 >>= 4;
    arg2 &= 0x3F;
    arg3 |= arg2;
    arg3 <<= 16;
    arg0 += 4;
    do {
        tmp = *(u16 *)arg0;
        arg1 -= 1;
        *(u32 *)arg0 = tmp | arg3;
        arg0 += 0x18;
    } while (arg1 != 0);
}

void func_8008F51C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 var_a1;
    u8 *var_a0;
    s32 mask;

    mask = ((arg3 << 6) | ((arg2 >> 4) & 0x3F)) << 16;
    var_a1 = arg1;
    var_a0 = (u8 *)arg0 + 0x10;
    do {
        var_a1 -= 1;
        *(s32 *)var_a0 = (s32)(*(u16 *)var_a0 | mask);
        var_a0 += 0x24;
    } while (var_a1 != 0);
}

typedef struct { s16 vx, vy, vz, pad; } SV_hF554;
typedef struct { s32 vx, vy, vz, pad; } V3_hF554;
typedef struct { s16 x, y, w, h; } RECT_hF554;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_hF554;
typedef struct { s32 parent; s16 rx, ry, rz, tx, ty, tz; u32 b0 : 1; u32 b1 : 31; } Df_hF554;
typedef struct { u8 p0[0x64]; Df_hF554 *def; u8 p1[4]; } Pt_hF554;
typedef struct { s32 *d; u8 p0[0xC]; s16 h10, h12; u8 p1[6]; u16 h1A; u8 p2[0x5E]; u16 h7A, h7C, h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; SV_hF554 rA4; u8 p5[8]; Pt_hF554 *pt; u8 p6[0x48]; s32 *w100; u8 p7[4]; s16 *w108; u8 p8[0xB0]; u8 b1BC; u8 p9[3]; s16 h1C0; u16 h1C2; s32 v1C4[3]; u8 pA[0x2C]; void *w1FC; } Kz_hF554;
void func_8008F634_hF554(Kz_hF554 *, void *, s32) asm("func_8008F634");
void func_8008F674_hF554(Kz_hF554 *, void *, s32) asm("func_8008F674");
void func_8008F6B4_hF554(Kz_hF554 *, void *, s32) asm("func_8008F6B4");
void func_8008F6FC_hF554(Kz_hF554 *, void *, s32) asm("func_8008F6FC");
/* Keeps the jump table below 8-byte aligned. */
const s32 pad_8008E5A4 = 0;

void func_8008F554(Kz_hF554 *k) {
    s32 *p = k->d;
    s32 n = *p++;

    while (--n != -1) {
        s32 v = *p++;
        void *q = (void *)*p++;
        s32 m = v >> 16;

        switch (v & 0x3C) {
        case 0x20:
            break;
        case 0x24:
            func_8008F634_hF554(k, q, m);
            break;
        case 0x34:
            func_8008F674_hF554(k, q, m);
            break;
        case 0x2C:
            func_8008F6B4_hF554(k, q, m);
            break;
        case 0x3C:
            func_8008F6FC_hF554(k, q, m);
            break;
        }
    }
}

void func_8008F634(u8 *arg0, s32 arg1, s32 arg2)
{
  u8 **new_var;
  s32 var_a2;
  unsigned long temp_a0;
  u8 *var_a1;
  ;
  var_a2 = arg2;
  temp_a0 = *((u16 *) (arg0 + 0x24));
  var_a1 = arg1 + 0xC;
  do
  {
    var_a2 -= 1;
    *((s32 *) ((*(&var_a1)) + (-8))) = (s32) ((*((s32 *) ((*(&var_a1)) + (-8)))) + temp_a0);
    *((s32 *) ((*(&var_a1)) - 4)) = (s32) ((*((s32 *) ((*(&var_a1)) + (-4)))) + temp_a0);
    *((s32 *) (*(&var_a1))) = (s32) ((*((s32 *) (*(&var_a1)))) + temp_a0);
    var_a1 += 0x14;
  }
  while (var_a2 != 0);
}

void func_8008F674(u8 *arg0, s32 arg1, s32 arg2)
{
  s32 var_a2;
  unsigned int temp_a0;
  s32 *new_var2;
  u8 *var_a1;
  u8 **new_var;
  var_a2 = arg2;
  temp_a0 = *((u16 *) (arg0 + 0x24));
  var_a1 = arg1 + 0x14;
  do
  {
    var_a2 -= 1;
    *((s32 *) (var_a1 + (-8))) = (s32) ((*((s32 *) ((*(new_var = &var_a1)) + (-8)))) + temp_a0);
    ;
    *((s32 *) (var_a1 + (-4))) = (s32) ((*((s32 *) (var_a1 + (-4)))) + temp_a0);
    *((s32 *) var_a1) = (s32) ((*((s32 *) var_a1)) + temp_a0);
    var_a1 += 0x1C;
  }
  while (var_a2 != 0);
}

void func_8008F6B4(u32 arg0, s32 arg1, s32 arg2)
{
    u32 var_a3;
    volatile s32 *vp;
    s32 t0, t1, t2;

    arg0 = *(u16 *)(arg0 + 0x24);
    arg1 += 0xC;
    var_a3 = (arg0 << 16) | arg0;
    do {
        arg2 -= 1;
        vp = (volatile s32 *)arg1;
        t0 = vp[-2];
        t1 = vp[0];
        vp[-2] = t0 + arg0;
        t2 = vp[-1];
        vp[0] = t1 + var_a3;
        vp[-1] = t2 + arg0;
        arg1 += 0x18;
    } while (arg2 != 0);
}

void func_8008F6FC(u8 *arg0, s32 arg1, s32 arg2)
{
  u8 **new_var;
  s32 var_a2;
  u16 temp_a0;
  u8 *var_a1;
  var_a2 = arg2;
  temp_a0 = *((u16 *) (arg0 + 0x24));
  var_a1 = arg1 + 0x18;
  do
  {
    var_a2 -= 1;
    *((s32 *) ((*(new_var = &var_a1)) + (-8))) = (s32) ((*((s32 *) (var_a1 + (-8)))) + temp_a0);
    *((s32 *) (var_a1 + (-4))) = (s32) ((*((s32 *) (var_a1 + (-4)))) + temp_a0);
    *((s32 *) var_a1) = (s32) ((*((s32 *) var_a1)) + ((temp_a0 << 0x10) | temp_a0));
    var_a1 += 0x24;
  }
  while (var_a2 != 0);
}

typedef struct { s32 w0, w4; } P2_hF744;
typedef struct { s32 *w0; s32 w4; P2_hF744 *w8; s32 wC; s32 *w10; u16 h14; } Ob_hF744;
extern void func_80029DD8_hF744(char *) asm("func_80029DD8");
extern s32 D_800A1200_hF744 asm("D_800A1200");
extern void func_8008F918_hF744(s32 *, s32 *, P2_hF744 *) asm("func_8008F918");
extern void func_8008FA8C_hF744(s32 *, s32 *, P2_hF744 *) asm("func_8008FA8C");
extern void func_8008FC00_hF744(s32 *, s32 *, P2_hF744 *) asm("func_8008FC00");
extern void func_8008FD74_hF744(s32 *, s32 *, P2_hF744 *) asm("func_8008FD74");
extern void func_8008FEE8_hF744(s32 *, s32 *, P2_hF744 *) asm("func_8008FEE8");
extern void func_800900B0_hF744(s32 *, s32 *, P2_hF744 *) asm("func_800900B0");
extern void func_80090278_hF744(s32 *, s32 *, P2_hF744 *) asm("func_80090278");
extern void func_80090440_hF744(s32 *, s32 *, P2_hF744 *) asm("func_80090440");
const char D_8008E61C_hF744[] = "\203\174\203\212\203\123\203\223\226\100\220\374\202\360\202\334\202\276\213\201\202\337\202\304\202\310\202\242\202\305\202\267\201\102\012";
const char D_8008E640_hF744[] = "\222\270\223\137\226\100\220\374\203\146\201\133\203\136\202\314\203\201\203\202\203\212\202\252\212\155\225\333\202\263\202\352\202\304\202\334\202\271\202\361\201\102\012";
const s32 pad_8008E66C = 0; /* aligns the jump table */
void func_8008F744(Ob_hF744 *a) {
    s32 *s;
    P2_hF744 *n;
    s32 *v = a->w10;
    s32 c;
    s32 k;

    if (v == 0) {
        func_80029DD8_hF744((char *)D_8008E61C_hF744);
        return;
    }
    n = a->w8;
    if (n == 0) {
        func_80029DD8_hF744((char *)D_8008E640_hF744);
        return;
    }
    k = a->h14;
    while ((u32)k-- > 0) {
        n->w4 = 0;
        n->w0 = 0;
        n++;
    }
    D_800A1200_hF744 = 0;
    s = a->w0;
    n = a->w8;
    c = *s++;
    while (--c != -1) {
        switch (*s & 0x3C) {
        case 0x20:
            func_8008F918_hF744(s, v, n);
            break;
        case 0x24:
            func_8008FA8C_hF744(s, v, n);
            break;
        case 0x30:
            func_8008FC00_hF744(s, v, n);
            break;
        case 0x34:
            func_8008FD74_hF744(s, v, n);
            break;
        case 0x28:
            func_8008FEE8_hF744(s, v, n);
            break;
        case 0x2C:
            func_800900B0_hF744(s, v, n);
            break;
        case 0x38:
            func_80090278_hF744(s, v, n);
            break;
        case 0x3C:
            func_80090440_hF744(s, v, n);
            break;
        }
        s += 2;
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_hF918;
typedef struct { s32 vx, vy, vz, pad; } V3_hF918;
typedef struct { s16 x, y, w, h; } RECT_hF918;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_hF918;
typedef struct { u8 p0[4]; s32 w; u16 h; u8 p2[2]; } Fc_hF918;
typedef struct { u16 k, n; Fc_hF918 *f; } Bl_hF918;
extern s32 D_800A1200_hF918 asm("D_800A1200");
void VectorNormalSS_hF918(SV_hF918 *, SV_hF918 *) asm("VectorNormalSS");
/* Add each face normal to its three vertex normals and renormalise them. */
void func_8008F918(Bl_hF918 *bl, SV_hF918 *nrm, SV_hF918 *out) {
    s32 idx = D_800A1200_hF918;
    s32 cnt = bl->n;
    Fc_hF918 *f = bl->f;
    s32 c;
    s32 a, b;

    cnt--;
    while (cnt != -1) {
        a = f->w;
        c = f->h;
        f++;
        b = a >> 16;
        a &= 0xFFFF;
        out[a].vx += nrm[idx].vx;
        out[a].vy += nrm[idx].vy;
        out[a].vz += nrm[idx].vz;
        out[b].vx += nrm[idx].vx;
        out[b].vy += nrm[idx].vy;
        out[b].vz += nrm[idx].vz;
        out[c].vx += nrm[idx].vx;
        out[c].vy += nrm[idx].vy;
        out[c].vz += nrm[idx].vz;
        idx++;
        cnt--;
        VectorNormalSS_hF918(&out[a], &out[a]);
        VectorNormalSS_hF918(&out[b], &out[b]);
        VectorNormalSS_hF918(&out[c], &out[c]);
    }
    D_800A1200_hF918 = idx;
}

typedef struct { s16 vx, vy, vz, pad; } SV_hFA8C;
typedef struct { s32 vx, vy, vz, pad; } V3_hFA8C;
typedef struct { s16 x, y, w, h; } RECT_hFA8C;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_hFA8C;
typedef struct { u8 p0[14]; u16 h; s32 w; } Fc_hFA8C;
typedef struct { u16 k, n; Fc_hFA8C *f; } Bl_hFA8C;
extern s32 D_800A1200_hFA8C asm("D_800A1200");
void VectorNormalSS_hFA8C(SV_hFA8C *, SV_hFA8C *) asm("VectorNormalSS");
/* Add each face normal to its three vertex normals and renormalise them. */
void func_8008FA8C(Bl_hFA8C *bl, SV_hFA8C *nrm, SV_hFA8C *out) {
    s32 idx = D_800A1200_hFA8C;
    s32 cnt = bl->n;
    Fc_hFA8C *f = bl->f;
    s32 c;
    s32 a, b;

    cnt--;
    while (cnt != -1) {
        a = f->w;
        c = f->h;
        f++;
        b = a >> 16;
        a &= 0xFFFF;
        out[a].vx += nrm[idx].vx;
        out[a].vy += nrm[idx].vy;
        out[a].vz += nrm[idx].vz;
        out[b].vx += nrm[idx].vx;
        out[b].vy += nrm[idx].vy;
        out[b].vz += nrm[idx].vz;
        out[c].vx += nrm[idx].vx;
        out[c].vy += nrm[idx].vy;
        out[c].vz += nrm[idx].vz;
        idx++;
        cnt--;
        VectorNormalSS_hFA8C(&out[a], &out[a]);
        VectorNormalSS_hFA8C(&out[b], &out[b]);
        VectorNormalSS_hFA8C(&out[c], &out[c]);
    }
    D_800A1200_hFA8C = idx;
}

typedef struct { s16 vx, vy, vz, pad; } SV_hFC00;
typedef struct { s32 vx, vy, vz, pad; } V3_hFC00;
typedef struct { s16 x, y, w, h; } RECT_hFC00;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_hFC00;
typedef struct { u8 p0[12]; s32 w; u16 h; u8 p2[2]; } Fc_hFC00;
typedef struct { u16 k, n; Fc_hFC00 *f; } Bl_hFC00;
extern s32 D_800A1200_hFC00 asm("D_800A1200");
void VectorNormalSS_hFC00(SV_hFC00 *, SV_hFC00 *) asm("VectorNormalSS");
/* Add each face normal to its three vertex normals and renormalise them. */
void func_8008FC00(Bl_hFC00 *bl, SV_hFC00 *nrm, SV_hFC00 *out) {
    s32 idx = D_800A1200_hFC00;
    s32 cnt = bl->n;
    Fc_hFC00 *f = bl->f;
    s32 c;
    s32 a, b;

    cnt--;
    while (cnt != -1) {
        a = f->w;
        c = f->h;
        f++;
        b = a >> 16;
        a &= 0xFFFF;
        out[a].vx += nrm[idx].vx;
        out[a].vy += nrm[idx].vy;
        out[a].vz += nrm[idx].vz;
        out[b].vx += nrm[idx].vx;
        out[b].vy += nrm[idx].vy;
        out[b].vz += nrm[idx].vz;
        out[c].vx += nrm[idx].vx;
        out[c].vy += nrm[idx].vy;
        out[c].vz += nrm[idx].vz;
        idx++;
        cnt--;
        VectorNormalSS_hFC00(&out[a], &out[a]);
        VectorNormalSS_hFC00(&out[b], &out[b]);
        VectorNormalSS_hFC00(&out[c], &out[c]);
    }
    D_800A1200_hFC00 = idx;
}

typedef struct { s16 vx, vy, vz, pad; } SV_hFD74;
typedef struct { s32 vx, vy, vz, pad; } V3_hFD74;
typedef struct { s16 x, y, w, h; } RECT_hFD74;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_hFD74;
typedef struct { u8 p0[22]; u16 h; s32 w; } Fc_hFD74;
typedef struct { u16 k, n; Fc_hFD74 *f; } Bl_hFD74;
extern s32 D_800A1200_hFD74 asm("D_800A1200");
void VectorNormalSS_hFD74(SV_hFD74 *, SV_hFD74 *) asm("VectorNormalSS");
/* Add each face normal to its three vertex normals and renormalise them. */
void func_8008FD74(Bl_hFD74 *bl, SV_hFD74 *nrm, SV_hFD74 *out) {
    s32 idx = D_800A1200_hFD74;
    s32 cnt = bl->n;
    Fc_hFD74 *f = bl->f;
    s32 c;
    s32 a, b;

    cnt--;
    while (cnt != -1) {
        a = f->w;
        c = f->h;
        f++;
        b = a >> 16;
        a &= 0xFFFF;
        out[a].vx += nrm[idx].vx;
        out[a].vy += nrm[idx].vy;
        out[a].vz += nrm[idx].vz;
        out[b].vx += nrm[idx].vx;
        out[b].vy += nrm[idx].vy;
        out[b].vz += nrm[idx].vz;
        out[c].vx += nrm[idx].vx;
        out[c].vy += nrm[idx].vy;
        out[c].vz += nrm[idx].vz;
        idx++;
        cnt--;
        VectorNormalSS_hFD74(&out[a], &out[a]);
        VectorNormalSS_hFD74(&out[b], &out[b]);
        VectorNormalSS_hFD74(&out[c], &out[c]);
    }
    D_800A1200_hFD74 = idx;
}

typedef struct { s16 vx, vy, vz, pad; } SVec_hFEE8;
typedef struct { u8 pad[4]; s32 i01; s32 i23; } Quad_hFEE8;
typedef struct { u16 unk0; u16 count; Quad_hFEE8 *quads; } Mesh_hFEE8;
extern s32 D_800A1200_hFEE8 asm("D_800A1200");
void VectorNormalSS_hFEE8(SVec_hFEE8 *, SVec_hFEE8 *) asm("VectorNormalSS");
/* Quad version of func_8008F918: adds each face normal to its four vertex normals and renormalises. */
void func_8008FEE8(Mesh_hFEE8 *mesh, SVec_hFEE8 *faceNormals, u32 vertNormals) {
    s32 cursor;
    s32 n;
    Quad_hFEE8 *quad;
    s32 w0;
    s32 w1;
    SVec_hFEE8 *a;
    SVec_hFEE8 *b;
    SVec_hFEE8 *c;
    SVec_hFEE8 *d;

    cursor = D_800A1200_hFEE8;
    n = mesh->count;
    quad = mesh->quads;
    while (--n != -1) {
        w0 = quad->i01;
        w1 = quad->i23;
        quad++;
        a = (SVec_hFEE8 *)((w0 & 0xFFFF) * 8 + vertNormals);
        b = (SVec_hFEE8 *)((w0 >> 16) * 8 + vertNormals);
        c = (SVec_hFEE8 *)((w1 & 0xFFFF) * 8 + vertNormals);
        d = (SVec_hFEE8 *)((w1 >> 16) * 8 + vertNormals);
        a->vx += faceNormals[cursor].vx;
        a->vy += faceNormals[cursor].vy;
        a->vz += faceNormals[cursor].vz;
        b->vx += faceNormals[cursor].vx;
        b->vy += faceNormals[cursor].vy;
        b->vz += faceNormals[cursor].vz;
        c->vx += faceNormals[cursor].vx;
        c->vy += faceNormals[cursor].vy;
        c->vz += faceNormals[cursor].vz;
        d->vx += faceNormals[cursor].vx;
        d->vy += faceNormals[cursor].vy;
        d->vz += faceNormals[cursor].vz;
        cursor++;
        VectorNormalSS_hFEE8(a, a);
        VectorNormalSS_hFEE8(b, b);
        VectorNormalSS_hFEE8(c, c);
        VectorNormalSS_hFEE8(d, d);
    }
    D_800A1200_hFEE8 = cursor;
}

typedef struct { s16 vx, vy, vz, pad; } SVec_h00B0;
typedef struct { u8 pad[0x10]; s32 i01; s32 i23; } Quad_h00B0;
typedef struct { u16 unk0; u16 count; Quad_h00B0 *quads; } Mesh_h00B0;
extern s32 D_800A1200_h00B0 asm("D_800A1200");
void VectorNormalSS_h00B0(SVec_h00B0 *, SVec_h00B0 *) asm("VectorNormalSS");
/* Quad version of func_8008F918: adds each face normal to its four vertex normals and renormalises. */
void func_800900B0(Mesh_h00B0 *mesh, SVec_h00B0 *faceNormals, u32 vertNormals) {
    s32 cursor;
    s32 n;
    Quad_h00B0 *quad;
    s32 w0;
    s32 w1;
    SVec_h00B0 *a;
    SVec_h00B0 *b;
    SVec_h00B0 *c;
    SVec_h00B0 *d;

    cursor = D_800A1200_h00B0;
    n = mesh->count;
    quad = mesh->quads;
    while (--n != -1) {
        w0 = quad->i01;
        w1 = quad->i23;
        quad++;
        a = (SVec_h00B0 *)((w0 & 0xFFFF) * 8 + vertNormals);
        b = (SVec_h00B0 *)((w0 >> 16) * 8 + vertNormals);
        c = (SVec_h00B0 *)((w1 & 0xFFFF) * 8 + vertNormals);
        d = (SVec_h00B0 *)((w1 >> 16) * 8 + vertNormals);
        a->vx += faceNormals[cursor].vx;
        a->vy += faceNormals[cursor].vy;
        a->vz += faceNormals[cursor].vz;
        b->vx += faceNormals[cursor].vx;
        b->vy += faceNormals[cursor].vy;
        b->vz += faceNormals[cursor].vz;
        c->vx += faceNormals[cursor].vx;
        c->vy += faceNormals[cursor].vy;
        c->vz += faceNormals[cursor].vz;
        d->vx += faceNormals[cursor].vx;
        d->vy += faceNormals[cursor].vy;
        d->vz += faceNormals[cursor].vz;
        cursor++;
        VectorNormalSS_h00B0(a, a);
        VectorNormalSS_h00B0(b, b);
        VectorNormalSS_h00B0(c, c);
        VectorNormalSS_h00B0(d, d);
    }
    D_800A1200_h00B0 = cursor;
}

typedef struct { s16 vx, vy, vz, pad; } SVec_n5;
typedef struct { u8 pad[0x10]; s32 i01; s32 i23; } Quad_n5;
typedef struct { u16 unk0; u16 count; Quad_n5 *quads; } Mesh_n5;
extern s32 D_800A1200_n5 asm("D_800A1200");
void VectorNormalSS_n5(SVec_n5 *, SVec_n5 *) asm("VectorNormalSS");

/* Quad version of func_8008F918: adds each face normal to its four vertex normals and renormalises. */
void func_80090278(Mesh_n5 *mesh, SVec_n5 *faceNormals, u32 vertNormals) {
    s32 cursor;
    s32 n;
    Quad_n5 *quad;
    s32 w0;
    s32 w1;
    SVec_n5 *a;
    SVec_n5 *b;
    SVec_n5 *c;
    SVec_n5 *d;

    cursor = D_800A1200_n5;
    n = mesh->count;
    quad = mesh->quads;
    while (--n != -1) {
        w0 = quad->i01;
        w1 = quad->i23;
        quad++;
        a = (SVec_n5 *)((w0 & 0xFFFF) * 8 + vertNormals);
        b = (SVec_n5 *)((w0 >> 16) * 8 + vertNormals);
        c = (SVec_n5 *)((w1 & 0xFFFF) * 8 + vertNormals);
        d = (SVec_n5 *)((w1 >> 16) * 8 + vertNormals);
        a->vx += faceNormals[cursor].vx;
        a->vy += faceNormals[cursor].vy;
        a->vz += faceNormals[cursor].vz;
        b->vx += faceNormals[cursor].vx;
        b->vy += faceNormals[cursor].vy;
        b->vz += faceNormals[cursor].vz;
        c->vx += faceNormals[cursor].vx;
        c->vy += faceNormals[cursor].vy;
        c->vz += faceNormals[cursor].vz;
        d->vx += faceNormals[cursor].vx;
        d->vy += faceNormals[cursor].vy;
        d->vz += faceNormals[cursor].vz;
        cursor++;
        VectorNormalSS_n5(a, a);
        VectorNormalSS_n5(b, b);
        VectorNormalSS_n5(c, c);
        VectorNormalSS_n5(d, d);
    }
    D_800A1200_n5 = cursor;
}

typedef struct { s16 vx, vy, vz, pad; } SVec_h0440;
typedef struct { u8 pad[0x1C]; s32 i01; s32 i23; } Quad_h0440;
typedef struct { u16 unk0; u16 count; Quad_h0440 *quads; } Mesh_h0440;
extern s32 D_800A1200_h0440 asm("D_800A1200");
void VectorNormalSS_h0440(SVec_h0440 *, SVec_h0440 *) asm("VectorNormalSS");
/* Quad version of func_8008F918: adds each face normal to its four vertex normals and renormalises. */
void func_80090440(Mesh_h0440 *mesh, SVec_h0440 *faceNormals, u32 vertNormals) {
    s32 cursor;
    s32 n;
    Quad_h0440 *quad;
    s32 w0;
    s32 w1;
    SVec_h0440 *a;
    SVec_h0440 *b;
    SVec_h0440 *c;
    SVec_h0440 *d;

    cursor = D_800A1200_h0440;
    n = mesh->count;
    quad = mesh->quads;
    while (--n != -1) {
        w0 = quad->i01;
        w1 = quad->i23;
        quad++;
        a = (SVec_h0440 *)((w0 & 0xFFFF) * 8 + vertNormals);
        b = (SVec_h0440 *)((w0 >> 16) * 8 + vertNormals);
        c = (SVec_h0440 *)((w1 & 0xFFFF) * 8 + vertNormals);
        d = (SVec_h0440 *)((w1 >> 16) * 8 + vertNormals);
        a->vx += faceNormals[cursor].vx;
        a->vy += faceNormals[cursor].vy;
        a->vz += faceNormals[cursor].vz;
        b->vx += faceNormals[cursor].vx;
        b->vy += faceNormals[cursor].vy;
        b->vz += faceNormals[cursor].vz;
        c->vx += faceNormals[cursor].vx;
        c->vy += faceNormals[cursor].vy;
        c->vz += faceNormals[cursor].vz;
        d->vx += faceNormals[cursor].vx;
        d->vy += faceNormals[cursor].vy;
        d->vz += faceNormals[cursor].vz;
        cursor++;
        VectorNormalSS_h0440(a, a);
        VectorNormalSS_h0440(b, b);
        VectorNormalSS_h0440(c, c);
        VectorNormalSS_h0440(d, d);
    }
    D_800A1200_h0440 = cursor;
}

s32 f3d8f4_q_b13(s32, s32, s32) asm("func_8003D8F4");
void f29dd8_q_b13(s8 *) asm("func_80029DD8");
void f8f744_q_b13(u8 *) asm("func_8008F744");

void func_80090608(u8 *arg0, s32 arg1)
{
    s32 v0;

    if (*(s32 *)(arg0 + 8) == 0) {
        v0 = f3d8f4_q_b13(*(u16 *)(arg0 + 0x14) * 8, arg1, 4);
        *(s32 *)(arg0 + 8) = v0;
        if (v0 == 0) {
            f29dd8_q_b13("Kz_modelGetNormalPolygon()\n  \x92\xB8\x93_\x96@\x90\xFC\x83""f\x81[\x83^\x82\xCC\x83\x81\x83\x82\x83\x8A\x82\xF0\x8Am\x95\xDB\x82\xC5\x82\xAB\x82\xC8\x82\xA2\x82\xC5\x82\xB7\x81""B\n");
        } else {
            f8f744_q_b13(arg0);
        }
    }
}

s32 func_8008F744_b14(u8 *) asm("func_8008F744");


s32 func_80090668(u8 *arg0, s8 *arg1, u32 arg2)
{
  s32 new_var;
  if ((*((s8 **) (arg0 + 8))) == 0)
  {
    if (arg2 < ((u32) (arg1 + ((*((u16 *) (arg0 + 0x14))) * 8))))
    {
      return new_var = func_80029DD8("Kz_modelSetNormalPolygon()\n  \x92\xB8\x93_\x96@\x90\xFC\x83""f\x81[\x83^\x82\xAA\x93\xFC\x82\xE8\x82\xAB\x82\xE7\x82\xC8\x82\xA2\x82\xC5\x82\xB7\x81""B\n", arg1, (s32) arg2);
    }
    *((s8 **) (arg0 + 8)) = arg1;
    func_8008F744_b14(arg0);
    return (s32) (arg1 + ((*((u16 *) (arg0 + 0x16))) * 8));
  }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h06E8;
typedef struct { s32 vx, vy, vz, pad; } V3_h06E8;
typedef struct { s16 x, y, w, h; } RECT_h06E8;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_h06E8;
typedef struct { s32 parent; s16 rx, ry, rz, tx, ty, tz; u32 b0 : 1; u32 b1 : 31; } Df_h06E8;
typedef struct { u8 p0[0x64]; Df_h06E8 *def; u8 p1[4]; } Pt_h06E8;
typedef struct { s32 *d; u8 p0[0xC]; void *w10; u8 p1[6]; u16 h1A; u8 p2[0x5E]; u16 h7A, h7C, h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; SV_h06E8 rA4; u8 p5[8]; Pt_h06E8 *pt; u8 p6[0x48]; s32 *w100; u8 p7[4]; s16 *w108; u8 p8[0xB0]; u8 b1BC; u8 p9[3]; s16 h1C0; u16 h1C2; s32 v1C4[3]; u8 pA[0x2C]; void *w1FC; } Kz_h06E8;
void func_80029DD8_h06E8(char *) asm("func_80029DD8");
void *func_80090844_h06E8(Kz_h06E8 *, s32 *, void *) asm("func_80090844");
void *func_800908E8_h06E8(Kz_h06E8 *, s32 *, void *) asm("func_800908E8");
void *func_8009098C_h06E8(Kz_h06E8 *, s32 *, void *) asm("func_8009098C");
void *func_80090A30_h06E8(Kz_h06E8 *, s32 *, void *) asm("func_80090A30");
void *func_80090AD4_h06E8(Kz_h06E8 *, s32 *, void *) asm("func_80090AD4");
void *func_80090B78_h06E8(Kz_h06E8 *, s32 *, void *) asm("func_80090B78");
void *func_80090C1C_h06E8(Kz_h06E8 *, s32 *, void *) asm("func_80090C1C");
void *func_80090CC0_h06E8(Kz_h06E8 *, s32 *, void *) asm("func_80090CC0");
/* Kz_modelCalcNormalPolygon: the message says the normal area has not been allocated. */
void func_800906E8(Kz_h06E8 *k) {
    void *nrm;
    s32 *p;
    s32 n;

    if (k->w10 == 0) {
        func_80029DD8_h06E8("Kz_modelCalcNormalPolygon()\n  \226\100\220\374\203\146\201\133\203\136\227\314\210\346\202\252\212\155\225\333\202\263\202\352\202\304\202\334\202\271\202\361\201\102\n");
        return;
    }
    nrm = k->w10;
    p = k->d;
    n = *p++;
    while (--n != -1) {
        switch (*p & 0x3C) {
        case 0x20:
            nrm = func_80090844_h06E8(k, p, nrm);
            break;
        case 0x24:
            nrm = func_800908E8_h06E8(k, p, nrm);
            break;
        case 0x30:
            nrm = func_8009098C_h06E8(k, p, nrm);
            break;
        case 0x34:
            nrm = func_80090A30_h06E8(k, p, nrm);
            break;
        case 0x28:
            nrm = func_80090AD4_h06E8(k, p, nrm);
            break;
        case 0x2C:
            nrm = func_80090B78_h06E8(k, p, nrm);
            break;
        case 0x38:
            nrm = func_80090C1C_h06E8(k, p, nrm);
            break;
        case 0x3C:
            nrm = func_80090CC0_h06E8(k, p, nrm);
            break;
        }
        p += 2;
    }
}

s32 func_8008EFC4(s32, s32, s32, s32);

/* Emits one primitive per triangle of a 12-byte index record (+4: vertex a in the high half and
 * b in the low half, +8: u16 vertex c); vertices are 8 bytes each from obj+4. Returns the next
 * output slot. */
s32 func_80090844(u8 *obj, u8 *list, s32 out) {
    s32 n, verts, lim, tmp, ab, c;
    u8 *p;

    n = *(u16 *)(list + 2);
    tmp = *(s32 *)(list + 4);
    verts = *(s32 *)(obj + 4);
    n--;
    if (n != -1) {
        lim = -1;
        p = (u8 *)tmp + 8;
        do {
            ab = *(s32 *)(p - 4);
            c = *(u16 *)p;
            p += 12;
            n--;
            tmp = ab & 0xFFFF;
            tmp *= 8;
            func_8008EFC4((ab >> 16) * 8 + verts, tmp + verts, c * 8 + verts, out);
            out += 8;
        } while (n != lim);
    }
    return out;
}

s32 func_8008EFC4(s32, s32, s32, s32);

/* As func_80090844 with 20-byte records: +0xE s16 vertex c, +0x10 vertex a/b. */
s32 func_800908E8(u8 *obj, u8 *list, s32 out) {
    s32 n, verts, lim, tmp, ab, c;
    u8 *p, *q;

    n = *(u16 *)(list + 2);
    tmp = *(s32 *)(list + 4);
    verts = *(s32 *)(obj + 4);
    n--;
    if (n != -1) {
        lim = -1;
        p = (u8 *)tmp + 12;
        q = p;
        do {
            ab = *(s32 *)(p + 4);
            c = *(s16 *)(q + 2);
            p += 20;
            q = p;
            n--;
            tmp = ab & 0xFFFF;
            tmp *= 8;
            func_8008EFC4((ab >> 16) * 8 + verts, tmp + verts, c * 8 + verts, out);
            out += 8;
        } while (n != lim);
    }
    return out;
}

s32 func_8008EFC4(s32, s32, s32, s32);

/* As func_80090844 with 20-byte records: +0xC vertex a/b, +0x10 u16 vertex c. */
s32 func_8009098C(u8 *obj, u8 *list, s32 out) {
    s32 n, verts, lim, tmp, ab, c;
    u8 *p;

    n = *(u16 *)(list + 2);
    tmp = *(s32 *)(list + 4);
    verts = *(s32 *)(obj + 4);
    n--;
    if (n != -1) {
        lim = -1;
        p = (u8 *)tmp + 16;
        do {
            ab = *(s32 *)(p - 4);
            c = *(u16 *)p;
            p += 20;
            n--;
            tmp = ab & 0xFFFF;
            tmp *= 8;
            func_8008EFC4((ab >> 16) * 8 + verts, tmp + verts, c * 8 + verts, out);
            out += 8;
        } while (n != lim);
    }
    return out;
}

/* near-twin of func_800908E8 (2 immediates changed) */
s32 func_80090A30(u8 *obj, u8 *list, s32 out) {
    s32 n, verts, lim, tmp, ab, c;
    u8 *p, *q;

    n = *(u16 *)(list + 2);
    tmp = *(s32 *)(list + 4);
    verts = *(s32 *)(obj + 4);
    n--;
    if (n != -1) {
        lim = -1;
        p = (u8 *)tmp + 20;
        q = p;
        do {
            ab = *(s32 *)(p + 4);
            c = *(s16 *)(q + 2);
            p += 28;
            q = p;
            n--;
            tmp = ab & 0xFFFF;
            tmp *= 8;
            func_8008EFC4((ab >> 16) * 8 + verts, tmp + verts, c * 8 + verts, out);
            out += 8;
        } while (n != lim);
    }
    return out;
}

/* near-twin of func_800908E8 (3 immediates changed) */
s32 func_80090AD4(u8 *obj, u8 *list, s32 out) {
    s32 n, verts, lim, tmp, ab, c;
    u8 *p, *q;

    n = *(u16 *)(list + 2);
    tmp = *(s32 *)(list + 4);
    verts = *(s32 *)(obj + 4);
    n--;
    if (n != -1) {
        lim = -1;
        p = (u8 *)tmp + 8;
        q = p;
        do {
            ab = *(s32 *)(p + -4);
            c = *(s16 *)(q + 2);
            p += 12;
            q = p;
            n--;
            tmp = ab & 0xFFFF;
            tmp *= 8;
            func_8008EFC4((ab >> 16) * 8 + verts, tmp + verts, c * 8 + verts, out);
            out += 8;
        } while (n != lim);
    }
    return out;
}

/* near-twin of func_800908E8 (3 immediates changed) */
s32 func_80090B78(u8 *obj, u8 *list, s32 out) {
    s32 n, verts, lim, tmp, ab, c;
    u8 *p, *q;

    n = *(u16 *)(list + 2);
    tmp = *(s32 *)(list + 4);
    verts = *(s32 *)(obj + 4);
    n--;
    if (n != -1) {
        lim = -1;
        p = (u8 *)tmp + 20;
        q = p;
        do {
            ab = *(s32 *)(p + -4);
            c = *(s16 *)(q + 2);
            p += 24;
            q = p;
            n--;
            tmp = ab & 0xFFFF;
            tmp *= 8;
            func_8008EFC4((ab >> 16) * 8 + verts, tmp + verts, c * 8 + verts, out);
            out += 8;
        } while (n != lim);
    }
    return out;
}

/* near-twin of func_800908E8 (3 immediates changed) */
s32 func_80090C1C(u8 *obj, u8 *list, s32 out) {
    s32 n, verts, lim, tmp, ab, c;
    u8 *p, *q;

    n = *(u16 *)(list + 2);
    tmp = *(s32 *)(list + 4);
    verts = *(s32 *)(obj + 4);
    n--;
    if (n != -1) {
        lim = -1;
        p = (u8 *)tmp + 20;
        q = p;
        do {
            ab = *(s32 *)(p + -4);
            c = *(s16 *)(q + 2);
            p += 24;
            q = p;
            n--;
            tmp = ab & 0xFFFF;
            tmp *= 8;
            func_8008EFC4((ab >> 16) * 8 + verts, tmp + verts, c * 8 + verts, out);
            out += 8;
        } while (n != lim);
    }
    return out;
}

/* near-twin of func_800908E8 (3 immediates changed) */
s32 func_80090CC0(u8 *obj, u8 *list, s32 out) {
    s32 n, verts, lim, tmp, ab, c;
    u8 *p, *q;

    n = *(u16 *)(list + 2);
    tmp = *(s32 *)(list + 4);
    verts = *(s32 *)(obj + 4);
    n--;
    if (n != -1) {
        lim = -1;
        p = (u8 *)tmp + 32;
        q = p;
        do {
            ab = *(s32 *)(p + -4);
            c = *(s16 *)(q + 2);
            p += 36;
            q = p;
            n--;
            tmp = ab & 0xFFFF;
            tmp *= 8;
            func_8008EFC4((ab >> 16) * 8 + verts, tmp + verts, c * 8 + verts, out);
            out += 8;
        } while (n != lim);
    }
    return out;
}

s32 func_8003D8F4_b15(s32, s32, s32) asm("func_8003D8F4");

void func_80029DD8_b15(u8 *) asm("func_80029DD8");

s32 func_800906E8_b15(u8 *) asm("func_800906E8");


void func_80090D64(u8 *arg0, s32 arg1)
{
    s32 temp_v0;

    if (*((s32 *)(arg0 + 0x10)) == 0) {
        temp_v0 = func_8003D8F4_b15(*((u16 *)(arg0 + 0x16)) * 8, arg1, 4);
        *((s32 *)(arg0 + 0x10)) = temp_v0;
        if (temp_v0 == 0) {
            func_80029DD8_b15("Kz_modelGetNormalPolygon()\n  \x83|\x83\x8A\x83S\x83\x93\x96@\x90\xFC\x83""f\x81[\x83^\x82\xCC\x83\x81\x83\x82\x83\x8A\x82\xF0\x8Am\x95\xDB\x82\xC5\x82\xAB\x82\xC8\x82\xA2\x82\xC5\x82\xB7\x81""B\n");
        } else {
            func_800906E8_b15(arg0);
        }
    }
}

void func_800906E8_b0(u8 *) asm("func_800906E8");
void func_80029DD8_b0(char *, ...) asm("func_80029DD8");

u8 *func_80090DC4(u8 *arg0, u8 *buf, u32 end)
{
    if (*(u8 **)(arg0 + 0x10) == NULL) {
        if (end < (u32)(buf + *(u16 *)(arg0 + 0x16) * 8)) {
            func_80029DD8_b0("Kz_modelSetNormalPolygon()\n  \x83|\x83\x8A\x83S\x83\x93\x96@\x90\xFC\x83" "f\x81[\x83^\x82\xAA\x93\xFC\x82\xE8\x82\xAB\x82\xE7\x82\xC8\x82\xA2\x82\xC5\x82\xB7\x81" "B\n", buf, end);
        } else {
            *(u8 **)(arg0 + 0x10) = buf;
            func_800906E8_b0(arg0);
            return buf + *(u16 *)(arg0 + 0x16) * 8;
        }
    }
}

/* Calls the handler stored at obj+0x58. */
void func_80090E44(u8 *obj) {
    (*(void (**)(void))(obj + 0x58))();
}

typedef struct { u32 w; s32 p; } En_h0E6C;
typedef struct { s32 *w0; u8 p[0x16]; u16 h1A; } Md_h0E6C;
extern u8 *D_1F800014_h0E6C asm("D_1F800014");
extern u8 *D_1F80000C_h0E6C asm("D_1F80000C");
extern void func_8009107C_h0E6C(Md_h0E6C *, En_h0E6C *, s32 *) asm("func_8009107C");
extern void func_80091590_h0E6C(Md_h0E6C *, En_h0E6C *, s32 *) asm("func_80091590");
extern void func_80091B40_h0E6C(Md_h0E6C *, En_h0E6C *, s32 *) asm("func_80091B40");
extern void func_800920D4_h0E6C(Md_h0E6C *, En_h0E6C *, s32 *) asm("func_800920D4");
extern void func_800912F4_h0E6C(Md_h0E6C *, En_h0E6C *, s32 *) asm("func_800912F4");
extern void func_8009185C_h0E6C(Md_h0E6C *, En_h0E6C *, s32 *) asm("func_8009185C");
extern void func_80091DF0_h0E6C(Md_h0E6C *, En_h0E6C *, s32 *) asm("func_80091DF0");
extern void func_80092404_h0E6C(Md_h0E6C *, En_h0E6C *, s32 *) asm("func_80092404");
/* Draw a model: each entry is a primitive type and a count. */
void func_80090E6C(Md_h0E6C *m, s32 *ot) {
    En_h0E6C *e;
    s32 n;
    s32 k;

    if (m->h1A & 1) {
        return;
    }
    e = (En_h0E6C *)m->w0;
    n = *(s32 *)e;
    e = (En_h0E6C *)((s32 *)e + 1);
    while (--n != -1) {
        k = (s32)e->w >> 16;
        switch (e->w & 0x3C) {
        case 0x20:
            if (D_1F800014_h0E6C + k * 28 < D_1F80000C_h0E6C) {
                func_8009107C_h0E6C(m, e, ot);
            }
            break;
        case 0x30:
            if (D_1F800014_h0E6C + k * 36 < D_1F80000C_h0E6C) {
                func_80091590_h0E6C(m, e, ot);
            }
            break;
        case 0x28:
            if (D_1F800014_h0E6C + k * 32 < D_1F80000C_h0E6C) {
                func_80091B40_h0E6C(m, e, ot);
            }
            break;
        case 0x38:
            if (D_1F800014_h0E6C + k * 44 < D_1F80000C_h0E6C) {
                func_800920D4_h0E6C(m, e, ot);
            }
            break;
        case 0x24:
            func_800912F4_h0E6C(m, e, ot);
            break;
        case 0x34:
            func_8009185C_h0E6C(m, e, ot);
            break;
        case 0x2c:
            func_80091DF0_h0E6C(m, e, ot);
            break;
        case 0x3c:
            func_80092404_h0E6C(m, e, ot);
            break;
        }
        e++;
    }
}

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_8009107C);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_800912F4);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_80091590);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_8009185C);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_80091B40);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_80091DF0);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_800920D4);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_80092404);

typedef struct { u32 w; s32 p; } En_h2754;
typedef struct { s32 *w0; u8 p[0x16]; u16 h1A; } Md_h2754;
extern u8 *D_1F800014_h2754 asm("D_1F800014");
extern u8 *D_1F80000C_h2754 asm("D_1F80000C");
extern void func_80092964_h2754(Md_h2754 *, En_h2754 *, s32 *) asm("func_80092964");
extern void func_80093470_h2754(Md_h2754 *, En_h2754 *, s32 *) asm("func_80093470");
extern void func_80092E9C_h2754(Md_h2754 *, En_h2754 *, s32 *) asm("func_80092E9C");
extern void func_80093A24_h2754(Md_h2754 *, En_h2754 *, s32 *) asm("func_80093A24");
extern void func_80092BE4_h2754(Md_h2754 *, En_h2754 *, s32 *) asm("func_80092BE4");
extern void func_80093170_h2754(Md_h2754 *, En_h2754 *, s32 *) asm("func_80093170");
extern void func_80093728_h2754(Md_h2754 *, En_h2754 *, s32 *) asm("func_80093728");
extern void func_80093DA0_h2754(Md_h2754 *, En_h2754 *, s32 *) asm("func_80093DA0");
/* Draw a model: each entry is a primitive type and a count. */
void func_80092754(Md_h2754 *m, s32 *ot) {
    En_h2754 *e;
    s32 n;
    s32 k;

    if (m->h1A & 1) {
        return;
    }
    e = (En_h2754 *)m->w0;
    n = *(s32 *)e;
    e = (En_h2754 *)((s32 *)e + 1);
    while (--n != -1) {
        k = (s32)e->w >> 16;
        switch (e->w & 0x3C) {
        case 0x20:
            if (D_1F800014_h2754 + k * 28 < D_1F80000C_h2754) {
                func_80092964_h2754(m, e, ot);
            }
            break;
        case 0x28:
            if (D_1F800014_h2754 + k * 32 < D_1F80000C_h2754) {
                func_80093470_h2754(m, e, ot);
            }
            break;
        case 0x30:
            if (D_1F800014_h2754 + k * 36 < D_1F80000C_h2754) {
                func_80092E9C_h2754(m, e, ot);
            }
            break;
        case 0x38:
            if (D_1F800014_h2754 + k * 44 < D_1F80000C_h2754) {
                func_80093A24_h2754(m, e, ot);
            }
            break;
        case 0x24:
            func_80092BE4_h2754(m, e, ot);
            break;
        case 0x34:
            func_80093170_h2754(m, e, ot);
            break;
        case 0x2c:
            func_80093728_h2754(m, e, ot);
            break;
        case 0x3c:
            func_80093DA0_h2754(m, e, ot);
            break;
        }
        e++;
    }
}

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_80092964);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_80092BE4);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_80092E9C);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_80093170);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_80093470);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_80093728);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_80093A24);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_80093DA0);

/* Calls the handler stored at obj+0x1F8. */
void func_80094118(u8 *obj) {
    (*(void (**)(void))(obj + 0x1F8))();
}

typedef struct { s16 vx, vy, vz, pad; } Sv_h4140;
typedef struct { s32 x, y, z, w; } V4_h4140;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h4140;
typedef struct { u8 p[4]; s32 w4, w8; } Bq_h4140;
typedef struct { u8 p[4]; s32 w4; s16 h8, hA, hC, hE; s32 w10; } Bp_h4140;
typedef struct { s32 w0; Mt_h4140 m; u8 p[0x20]; s32 w44, w48, w4C, w50, w54, w58; s16 h5C, h5E, h60, h62; Bp_h4140 *w64; void (*w68_h4140)(); } El_h4140;
typedef struct { u8 p[0x12]; s16 h12; u8 p1[0xA0]; El_h4140 *wB4; } Ob_h4140;
extern void RotMatrixZYX_gte_h4140(Sv_h4140 *, Mt_h4140 *) asm("RotMatrixZYX_gte");
extern void ScaleMatrix_h4140(Mt_h4140 *, V4_h4140 *) asm("ScaleMatrix");
extern void MulMatrix0_h4140(Mt_h4140 *, Mt_h4140 *, Mt_h4140 *) asm("MulMatrix0");
void func_80094140(Ob_h4140 *a) {
    Sv_h4140 v;
    V4_h4140 s;
    Sv_h4140 w;
    Mt_h4140 m, n;
    Bp_h4140 *q;
    s32 y, zz;
    s32 xy, z, xy2, z2;
    El_h4140 *p = a->wB4;
    s32 c = a->h12;
    s32 i = 0;

    do {
        q = p->w64;
        if (!(q->w10 & 1)) {
            xy = q->w4;
            z = *(s32 *)&q->h8;
            xy2 = p->w44;
            z2 = p->w48;
            {
                s32 x = (s16)xy + (s16)xy2;
                v.vx = x;
            }
            v.vy = y = (xy >> 16) + (xy2 >> 16);
            v.vz = zz = (s16)z + (s16)z2;
            RotMatrixZYX_gte_h4140(&v, &p->m);
        tail:
            s.x = p->h5C;
            s.y = p->h5E;
            s.z = p->h60;
            ScaleMatrix_h4140(&p->m, &s);
            p->m.t[0] = q->hA + p->w4C;
            p->m.t[1] = q->hC + p->w50;
            p->m.t[2] = q->hE + p->w54;
        } else if (p->w68_h4140 == 0) {
            xy = q->w4;
            z = *(s32 *)&q->h8;
            xy2 = p->w44;
            z2 = p->w48;
            {
                s32 x = (s16)xy;
                v.vx = x;
            }
            v.vy = xy >> 16;
            v.vz = z;
            w.vx = xy2;
            w.vy = xy2 >> 16;
            w.vz = z2;
            RotMatrixZYX_gte_h4140(&v, &m);
            RotMatrixZYX_gte_h4140(&w, &n);
            MulMatrix0_h4140(&m, &n, &p->m);
            goto tail;
        } else {
            p->w68_h4140(a, p, i);
        }
        p++;
        i++;
    } while (--c != 0);
}

typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h4318;
typedef struct { s32 x, y, z, w; } V4_h4318;
typedef struct { u16 h0, h2; Mt_h4318 m1, m2; u8 p[0x20]; s32 *w64; s32 w68; } El_h4318;
typedef struct { u8 p[0x12]; s16 h12; u8 p1[0x6A]; u16 h7E; u8 p2[4]; s32 w84, w88, w8C; u8 p3[0x14]; s16 hA4[4]; s16 hAC, hAE, hB0, hB2; El_h4318 *wB4; } Ob_h4318;
extern void CompMatrix_h4318(Mt_h4318 *, Mt_h4318 *, Mt_h4318 *) asm("CompMatrix");
extern u8 D_8006B479_h4318 asm("D_8006B479");
extern void RotMatrix_h4318(s16 *, Mt_h4318 *) asm("RotMatrix");
extern void RotMatrixZYX_h4318(s16 *, Mt_h4318 *) asm("RotMatrixZYX");
extern Mt_h4318 *D_800A1258_h4318 asm("D_800A1258");
extern void MulMatrix2_h4318(Mt_h4318 *, Mt_h4318 *) asm("MulMatrix2");
extern void ScaleMatrix_h4318(Mt_h4318 *, V4_h4318 *) asm("ScaleMatrix");
void func_80094318(Ob_h4318 *a) {
    Mt_h4318 m;
    V4_h4318 s;
    El_h4318 *p = a->wB4;
    s32 c = a->h12;
    El_h4318 *q;
    s32 n;

    do {
        n = *p->w64;
        if (n != -1) {
            q = &a->wB4[n];
            if (q->h0 != 0) {
                CompMatrix_h4318(&q->m2, &p->m1, &p->m2);
                p->h0 = p->h2;
                q->h0--;
            } else if (p->h0 != 0) {
                CompMatrix_h4318(&q->m2, &p->m1, &p->m2);
            }
        } else {
            if (D_8006B479_h4318 == 0) {
                RotMatrix_h4318(a->hA4, &m);
            } else {
                RotMatrixZYX_h4318(a->hA4, &m);
            }
            if (D_800A1258_h4318 != 0) {
                MulMatrix2_h4318(D_800A1258_h4318, &m);
            }
            s.x = a->hAC;
            s.y = a->hAE;
            s.z = a->hB0;
            ScaleMatrix_h4318(&m, &s);
            if (a->h7E & 4) {
                m.m[0][0] = -m.m[0][0];
                m.m[0][1] = -m.m[0][1];
                m.m[0][2] = -m.m[0][2];
            }
            if (a->h7E & 8) {
                m.m[1][0] = -m.m[1][0];
                m.m[1][1] = -m.m[1][1];
                m.m[1][2] = -m.m[1][2];
            }
            if (a->h7E & 0x10) {
                m.m[2][0] = -m.m[2][0];
                m.m[2][1] = -m.m[2][1];
                m.m[2][2] = -m.m[2][2];
            }
            m.t[0] = a->w84 >> 12;
            m.t[1] = a->w88 >> 12;
            m.t[2] = a->w8C >> 12;
            CompMatrix_h4318(&m, &p->m1, &p->m2);
        }
        p++;
    } while (--c != 0);
}

typedef struct { s16 vx, vy, vz, pad; } SV_h4558;
typedef struct { s32 vx, vy, vz, pad; } V3_h4558;
typedef struct { s16 x, y, w, h; } RECT_h4558;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_h4558;
typedef struct { s32 parent; s16 rx, ry, rz, tx, ty, tz; u32 b0 : 1; u32 b1 : 31; } Df_h4558;
typedef struct { u8 p0[0x64]; Df_h4558 *def; u8 p1[4]; } Pt_h4558;
typedef struct { s32 *d; u8 p0[0xC]; s16 h10, h12; u8 p1[6]; u16 h1A; u8 p2[0x5E]; u16 h7A, h7C, h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; SV_h4558 rA4; u8 p5[8]; Pt_h4558 *pt; u8 p6[0x48]; s32 *w100; u8 p7[4]; s16 *w108; u8 p8[0xB0]; u8 b1BC; u8 p9[3]; s16 h1C0; u16 h1C2; s32 v1C4[3]; u8 pA[0x2C]; void *w1FC; } Kz_h4558;
void * func_8003D8F4_h4558(s32, s32, s32) asm("func_8003D8F4");
void func_8003D504_h4558(void *) asm("func_8003D504");
void func_8003DB78_h4558(char *) asm("func_8003DB78");
void LoadImage_h4558(RECT_h4558 *, void *) asm("LoadImage");
void StoreImage_h4558(RECT_h4558 *, void *) asm("StoreImage");
void DrawSync_h4558(s32) asm("DrawSync");
void MoveImage_h4558(RECT_h4558 *, s32, s32) asm("MoveImage");
/* List a bone and all its parents. */
s16 *func_80094558(Kz_h4558 *k, s16 i, s16 *out) {
    s16 *l = func_8003D8F4_h4558(k->h12 * 2, 1, 4);
    Pt_h4558 *p;
    s32 n;

    if (l == 0) {
        return 0;
    }
    p = &k->pt[i];
    l[0] = i;
    n = 1;
    while (p->def->parent != -1) {
        l[n] = p->def->parent;
        p = &k->pt[p->def->parent];
        n++;
    }
    *out = n;
    return l;
}

typedef struct { u8 p[0x6C]; } El_h4654;
typedef struct { s32 w0; u32 *w4; u8 p[0xA]; s16 h12; u8 p1[6]; s16 h1A; u8 p2[0x98]; El_h4654 *wB4; } Ob_h4654;
typedef void (*Fn_h4654)(El_h4654 *, u32 *, u32 *, s32, s32, s32, s32);
extern Fn_h4654 D_800A1260_h4654 asm("D_800A1260");
extern void func_80096E38_h4654() asm("func_80096E38");
extern void func_800970FC_h4654() asm("func_800970FC");
void func_80094654(Ob_h4654 *a, s16 b, s16 *c, s16 d) {
    u32 buf[8];
    s16 t[4] = {0, 1, 1, 2};
    u32 *s = a->w4;
    El_h4654 *p = a->wB4;
    s32 i, j, n, k, h;

    n = (a->h12 * 2 + 0x1F) >> 5;
    for (i = 0; i < n; i++) {
        buf[i] = *s++;
    }
    k = 0;
    h = a->h1A;
    D_800A1260_h4654 = (d & 0xFF) == 0 ? (Fn_h4654)func_80096E38_h4654 : (Fn_h4654)func_800970FC_h4654;
    j = b - 1;
    i = 0;
    while (j >= 0) {
        if (i == c[j]) {
            j--;
            D_800A1260_h4654(&p[i], s, buf, i, d, h, k);
        }
        k += t[buf[(i * 2) >> 5] & 3];
        buf[(i * 2) >> 5] >>= 2;
        i++;
    }
}

typedef struct { s16 vx, vy, vz, pad; } Sv_h47E8;
typedef struct { s32 x, y, z, w; } V4_h47E8;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h47E8;
typedef struct { u8 p[4]; s32 w4, w8; } Bq_h47E8;
typedef struct { u8 p[4]; s32 w4; s16 h8, hA, hC, hE; s32 w10; } Bp_h47E8;
typedef struct { s32 w0; Mt_h47E8 m; u8 p[0x20]; s32 w44, w48, w4C, w50, w54, w58; s16 h5C, h5E, h60, h62; Bp_h47E8 *w64; void (*w68_h47E8)(); } El_h47E8;
typedef struct { u8 p[0x12]; s16 h12; u8 p1[0xA0]; El_h47E8 *wB4; } Ob_h47E8;
extern void RotMatrixZYX_gte_h47E8(Sv_h47E8 *, Mt_h47E8 *) asm("RotMatrixZYX_gte");
extern void ScaleMatrix_h47E8(Mt_h47E8 *, V4_h47E8 *) asm("ScaleMatrix");
extern void MulMatrix0_h47E8(Mt_h47E8 *, Mt_h47E8 *, Mt_h47E8 *) asm("MulMatrix0");
void func_800947E8(Ob_h47E8 *a, s16 b, s16 *c) {
    Sv_h47E8 v;
    V4_h47E8 s;
    Bp_h47E8 *q;
    El_h47E8 *p;
    s32 x, y, zz;
    s32 xy, z, xy2, z2;
    s32 i;

    for (i = 0; i < b; i++) {
        p = &a->wB4[c[i]];
        q = p->w64;
        xy = q->w4;
        z = *(s32 *)&q->h8;
        xy2 = p->w44;
        z2 = p->w48;
        v.vx = x = (s16)xy + (s16)xy2;
        v.vy = y = (xy >> 16) + (xy2 >> 16);
        zz = (s16)z + (s16)z2;
        v.vz = zz;
        RotMatrixZYX_gte_h47E8(&v, &p->m);
        s.x = p->h5C;
        s.y = p->h5E;
        s.z = p->h60;
        ScaleMatrix_h47E8(&p->m, &s);
        p->m.t[0] = q->hA + p->w4C;
        p->m.t[1] = q->hC + p->w50;
        p->m.t[2] = q->hE + p->w54;
    }
}

typedef struct { s16 x, y, z, w; } S4_h493C;
typedef struct { s32 x, y, z, w; } V4_h493C;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h493C;
typedef struct { s32 w0; u8 p[0xC]; s32 w10; } Fl_h493C;
typedef struct { s32 w0; Mt_h493C m4; Mt_h493C m24; u8 p[0x20]; Fl_h493C *w64; void *w68; } Nd_h493C;
typedef struct { u8 p[0x7E]; u16 h7E; u8 p1[4]; s32 w84, w88, w8C, w90, w94, w98, w9C, wA0; S4_h493C vA4; S4_h493C vAC; Nd_h493C *wB4; } Ob_h493C;
extern u8 D_8006B479_h493C asm("D_8006B479");
extern void RotMatrix_h493C(S4_h493C *, Mt_h493C *) asm("RotMatrix");
extern void RotMatrixZYX_h493C(S4_h493C *, Mt_h493C *) asm("RotMatrixZYX");
extern Mt_h493C *D_800A1258_h493C asm("D_800A1258");
extern void MulMatrix2_h493C(Mt_h493C *, Mt_h493C *) asm("MulMatrix2");
extern void ScaleMatrix_h493C(Mt_h493C *, V4_h493C *) asm("ScaleMatrix");
extern void CompMatrix_h493C(Mt_h493C *, Mt_h493C *, Mt_h493C *) asm("CompMatrix");
void func_8009493C(Ob_h493C *o, s16 n, s16 *l, s16 t) {
    Mt_h493C m;
    V4_h493C s;
    s32 i;

    for (i = n - 1; i >= 0; i--) {
        Nd_h493C *q = &o->wB4[l[i]];
        s32 k = q->w64->w0;
        if (k != -1) {
            CompMatrix_h493C(&o->wB4[k].m24, &q->m4, &q->m24);
        } else {
            if (D_8006B479_h493C == 0) {
                RotMatrix_h493C(&o->vA4, &m);
            } else {
                RotMatrixZYX_h493C(&o->vA4, &m);
            }
            if (D_800A1258_h493C != 0) {
                MulMatrix2_h493C(D_800A1258_h493C, &m);
            }
            s.x = o->vAC.x;
            s.y = o->vAC.y;
            s.z = o->vAC.z;
            ScaleMatrix_h493C(&m, &s);
            if (o->h7E & 4) {
                m.m[0][0] = -m.m[0][0];
                m.m[0][1] = -m.m[0][1];
                m.m[0][2] = -m.m[0][2];
            }
            if (o->h7E & 8) {
                m.m[1][0] = -m.m[1][0];
                m.m[1][1] = -m.m[1][1];
                m.m[1][2] = -m.m[1][2];
            }
            if (o->h7E & 16) {
                m.m[2][0] = -m.m[2][0];
                m.m[2][1] = -m.m[2][1];
                m.m[2][2] = -m.m[2][2];
            }
            m.t[0] = (o->w84 + o->w94 * t) >> 12;
            m.t[1] = (o->w88 + o->w98 * t) >> 12;
            m.t[2] = (o->w8C + o->w9C * t) >> 12;
            CompMatrix_h493C(&m, &q->m4, &q->m24);
        }
    }
}

void func_80094B90_q_b16(s32 *arg0) asm("func_80094B90");

void func_80094B90_q_b16(s32 *arg0)
{
    s32 base;
    s32 n;
    s32 t;

    base = (s32)arg0;
    n = arg0[0];
    arg0++;
    if (arg0[0] < 0) {
        return;
    }
    n--;
    if (n == -1) {
        return;
    }
    do {
        t = arg0[0];
        if (t != 0) {
            arg0[0] = t + base;
            arg0++;
        }
        n--;
    } while (n != -1);
}

void func_80094BE4(s32 *arg0)
{
  s32 base = (s32)arg0;
  s32 n = arg0[0];
  s32 v;

  arg0 = arg0 + 1;
  if (*arg0 >= 0)
    return;
  while (--n != -1) {
    v = *arg0;
    if (v) {
      *arg0 = v - base;
      arg0++;
    }
  }
}

s32 func_80094B90_b17(s32) asm("func_80094B90");

s32 func_80094D4C_b17(s32) asm("func_80094D4C");

s32 f94f34_q_b17(s32, s32) asm("func_80094F34");
s32 func_800957F8_b17(u8 *) asm("func_800957F8");

s32 f95890_q_b17(u8 *, s32 *) asm("func_80095890");
extern s32 D_800A125C_b17 asm("D_800A125C");


void func_80094C38(u8 *arg0)
{
    s32 local;
    s32 flag;
    s32 t;

    flag = *(s32 *)arg0;
    func_80094B90_b17((s32)arg0);
    flag = flag < 5;
    func_80094D4C_b17(*(s32 *)(arg0 + 4));
    f94f34_q_b17(*(s32 *)(arg0 + 0x10), func_800957F8_b17(arg0));
    if (flag == 0) {
        t = *(s32 *)(arg0 + 0x14);
        if (t != 0) {
            func_80094B90_b17(t);
        }
    }
    f95890_q_b17(arg0, &local);
    if (D_800A125C_b17 < local) {
        D_800A125C_b17 = local;
    }
}

s32 func_80094BE4_b18(u8 *) asm("func_80094BE4");

s32 func_80094E40_b18(s32) asm("func_80094E40");

s32 func_80094FAC_b18(s32, s32) asm("func_80094FAC");


void func_80094CD8(u8 *arg0)
{
  s32 *new_var;
  s32 temp_s0;
  u8 *temp_a0;
  new_var = (s32 *) arg0;
  temp_s0 = *new_var;
  ;
  func_80094E40_b18(*((s32 *) (arg0 + 4)));
  func_80094FAC_b18(*((s32 *) (arg0 + 0x10)), func_800957F8(arg0));
  if ((temp_s0 < 5) == 0)
  {
    temp_a0 = *((u8 **) (arg0 + 0x14));
    if (temp_a0 != 0)
    {
      func_80094BE4_b18(temp_a0);
    }
  }
  func_80094BE4_b18(arg0);
}

/* Turn the offsets in a model file into pointers. */
void func_80094D4C(s32 *p) {
    s32 *h = p;
    s32 base = (s32)p;
    s32 n = *p++;
    s32 c, a, b;

    do {
        *p++ += base;
    } while (--n != 0);
    p += 2;
    n = *h;
    do {
        a = *p + base;
        *p++ = a;
        b = *p + base;
        *p++ = b;
        *p++ += base;
        c = *p++;
        *p++ += b;
        p += c;
        c = *p++;
        *p++ += b;
        p += c * 3;
        c = *p++;
        do {
            p++;
            *p++ += a;
        } while (--c != 0);
    } while (--n != 0);
}

/* Turn the pointers in a model file back into offsets. */
void func_80094E40(s32 *p) {
    s32 *h = p;
    s32 base = (s32)p;
    s32 n = *p++;
    s32 c, a, b;

    do {
        *p++ -= base;
    } while (--n != 0);
    p += 2;
    n = *h;
    do {
        a = p[0];
        b = p[1];
        *p++ = a - base;
        *p++ -= base;
        *p++ -= base;
        c = *p++;
        *p++ -= b;
        p += c;
        c = *p++;
        *p++ -= b;
        p += c * 3;
        c = *p++;
        do {
            p++;
            *p++ -= a;
        } while (--c != 0);
    } while (--n != 0);
}

void f_94F34h_b19(u8 *arg0, s32 arg1) asm("func_80094F34");
void f_94F34h_b19(u8 *arg0, s32 arg1)
{
    s32 base = (s32)arg0;
    s32 count = *(s32 *)arg0;
    s32 block;
    s32 ip;
    s32 inner_count;

    arg0 += 4;
    if (*(s32 *)arg0 < 0) {
        return;
    }
    block = (((arg1 << 1) + 31) >> 5) << 2;

    do {
        *(s32 *)arg0 += base;
        ip = *(s32 *)arg0;
        inner_count = *(s32 *)ip;
        ip += 4;
        ip += block;
        do {
            *(s32 *)ip += *(s32 *)arg0;
            ip += 4;
        } while (--inner_count != 0);
        arg0 += 4;
        count--;
    } while (count != 0);
}

void func_80094FAC(s32 *a0, s32 a1)
{
  s32 base;
  s32 n;
  s32 m;
  s32 i;
  s32 *e;
  s32 *q;

  base = (s32)a0;
  n = *a0;
  a0 += 1;
  i = ((a1 * 2 + 0x1F) >> 5) * 4;
  do {
    e = (s32 *)*a0;
    *a0 = (s32)e - base;
    q = e;
    m = *q;
    q += 1;
    q = (s32 *)((s32)q + i);
    do {
      m -= 1;
      *q -= (s32)e;
      q += 1;
    } while (m);
    a0 += 1;
    n -= 1;
  } while (n);
}

typedef struct { s32 x, y, z, w; } V4_h5014;
typedef struct { s16 x, y, z, w; } S4_h5014;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h5014;
typedef struct { u8 r, g, b, c; } CV_h5014;
typedef struct { s32 w[4]; s32 w10; } Sg_h5014;
typedef struct { s16 h0, h2; Mt_h5014 m4, m24; S4_h5014 s44; V4_h5014 v4C; s16 h5C, h5E, h60; Sg_h5014 *w64; s32 w68; } Jt_h5014;
typedef struct Mo_h5014 { u32 w0; s32 w4; u8 *w8; u8 *wC; s32 w10; struct Mo_h5014 *w14; } Mo_h5014;
typedef struct Ln_h5014 { struct Ln_h5014 *a, *b; s32 c; } Ln_h5014;
typedef struct { s32 w0, w4; V4_h5014 v8; S4_h5014 s18; s16 h20; } Bn_h5014;
typedef struct { Mo_h5014 *w0; s32 w4, w8, wC; s16 h10, h12, h14, h16, h18, h1A, h1C, h1E, h20, h22, h24, h26, h28, h2A; s32 w2C, w30; CV_h5014 c34[16]; s16 h74, h76, h78, h7A, h7C, h7E, h80, h82; V4_h5014 v84, v94; S4_h5014 sA4; s16 hAC, hAE, hB0; Jt_h5014 *wB4; Bn_h5014 bB8[2]; Mo_h5014 *w100; s32 w104, w108, w10C; s16 h110, h112; s32 w114[4]; s16 h124[16]; s16 h144, h146; Ln_h5014 l148[8]; s16 h1A8, h1AA, h1AC; s32 w1B0, w1B4, w1B8; u8 b1BC, b1BD, b1BE, b1BF; s16 h1C0; s32 w1C4, w1C8, w1CC, w1D0, w1D4, w1D8, w1DC; u8 p[0x1C]; s32 w1FC; Jt_h5014 j[1]; } Ob_h5014;
extern void func_80095014_h5014(Mo_h5014 *, Ob_h5014 *) asm("func_80095014");
extern V4_h5014 D_800A0EA8_h5014 asm("D_800A0EA8");
extern S4_h5014 D_800A0EB8_h5014 asm("D_800A0EB8");
extern Mt_h5014 D_800A0EC0_h5014 asm("D_800A0EC0");
extern s32 func_800957F8_h5014(Mo_h5014 *) asm("func_800957F8");
extern s32 func_80097808_h5014(Mo_h5014 *, s32) asm("func_80097808");
extern s32 func_8009580C_h5014(Mo_h5014 *) asm("func_8009580C");
extern void func_8003FB60_h5014(Ob_h5014 *) asm("func_8003FB60");
extern void func_80096180_h5014(Ob_h5014 *) asm("func_80096180");
void func_80095014_h5014(Mo_h5014 *a, Ob_h5014 *b) {
    s32 i, n;
    Jt_h5014 *j;
    Sg_h5014 *s;
    CV_h5014 *c;
    u32 k;
    Mo_h5014 *m;
    Jt_h5014 *jj;

    b->w0 = a;
    b->w4 = b->w8 = 0;
    b->wC = 0;
    b->h10 = 0;
    b->h12 = func_800957F8_h5014(a);
    jj = b->j;
    b->h20 = 0x100;
    b->h22 = 1;
    b->h14 = b->h16 = b->h18 = b->h1A = b->h1C = b->h1E = b->h24 = b->h26 = 0;
    b->h28 = 0;
    b->h2A = 0x40;
    b->w2C = b->w30 = 0x808080;
    b->h74 = b->h76 = b->h7A = 0;
    b->h78 = 0xE00;
    b->h7C = b->h80 = b->h82 = 0;
    b->h7E = 0x200;
    b->v84 = D_800A0EA8_h5014;
    b->v94 = D_800A0EA8_h5014;
    b->sA4 = D_800A0EB8_h5014;
    b->hAC = b->hAE = b->hB0 = 0x1000;
    b->wB4 = jj;
    j = jj;
    s = (Sg_h5014 *)(a->w8 + 4);
    for (i = 0; i < b->h12; i++) {
        j->h0 = 0;
        j->h2 = func_80097808_h5014(a, i);
        j->m4 = D_800A0EC0_h5014;
        j->m24 = D_800A0EC0_h5014;
        j->s44 = D_800A0EB8_h5014;
        j->v4C = D_800A0EA8_h5014;
        j->h5C = j->h5E = j->h60 = 0x1000;
        j->w64 = s;
        j->w68 = 0;
        s->w10 = 0;
        j++;
        s++;
    }
    n = func_8009580C_h5014(a);
    c = (CV_h5014 *)(a->wC + 0x100);
    for (i = 0; i < n; i++) {
        b->c34[i] = *c++;
    }
    k = a->w0;
    m = a->w14;
    if (k >= 5 && m != a) {
        b->w100 = m;
    } else {
        b->w100 = 0;
    }
    b->w104 = b->w108 = b->w10C = 0;
    b->h110 = 0;
    b->h112 = 0;
    for (i = 3; i >= 0; i--) {
        b->w114[i] = 0;
    }
    for (i = 15; i >= 0; i--) {
        b->h124[i] = 0;
    }
    b->h144 = 0;
    b->h146 = 1;
    b->h1A8 = b->h1AA = -1;
    b->h1AC = 0;
    b->w1B0 = b->w1B4 = 0x808080;
    b->w1B8 = 0;
    for (i = 0; i < 8; i++) {
        b->l148[i].a = &b->l148[i];
        b->l148[i].b = &b->l148[i];
        b->l148[i].c = 0;
    }
    b->b1BC = 0;
    b->b1BD = 1;
    b->b1BE = 2;
    b->b1BF = 0;
    for (i = 0; i < 2; i++) {
        b->bB8[i].w0 = 0;
        b->bB8[i].w4 = 0;
        b->bB8[i].v8 = D_800A0EA8_h5014;
        b->bB8[i].s18 = D_800A0EB8_h5014;
        b->bB8[i].h20 = 0;
    }
    b->h1C0 = 0;
    b->w1C4 = 0;
    b->w1C8 = 0;
    b->w1CC = -0x1000;
    b->w1D4 = 0;
    b->w1D8 = 0x1000;
    b->w1DC = 0;
    func_8003FB60_h5014(b);
    func_80096180_h5014(b);
    b->w1FC = 0;
}

s32 func_8003D8F4_b20(s32, s32, s32) asm("func_8003D8F4");

s32 func_80095014_b20(s32, s32) asm("func_80095014");

s32 func_800955AC_b20(s32) asm("func_800955AC");


s32 func_800954BC(s32 arg0, s32 arg1)
{
  s32 temp_v0;
  temp_v0 = func_8003D8F4_b20((func_800957F8() * 0x6C) + 0x200, arg1, 4);
  arg0++;
  arg0--;
  func_80095014_b20(arg0, temp_v0);
  func_800955AC_b20(temp_v0);
  return temp_v0;
}

s32 func_80095014_b21() asm("func_80095014");

s32 func_800955AC_b21(u8 *) asm("func_800955AC");


s32 func_8009552C(u8 *arg1, u8 *arg2) {
    func_80095014_b21(arg1);
    func_800955AC_b21(arg2);
    return *(s32 *)(arg2 + 0xB4) + (*(s16 *)(arg2 + 0x12) * 0x6C);
}

s32 func_8003D504(s32);
s32 func_8009561C(s32);
s32 func_8009BD60();

void func_80095578(s32 arg0) {
    func_8009BD60();
    func_8009561C(arg0);
    func_8003D504(arg0);
}

s32 func_80041AEC_b22(u8 *) asm("func_80041AEC");

s32 func_80042004_b22(u8 *) asm("func_80042004");


void func_800955AC(u8 **arg0) {
    u8 *temp_a0;
    u8 *temp_s0;

    temp_s0 = *arg0;
    if ((u32) *(u32 *)temp_s0 >= 6U) {
        temp_a0 = *(u8 **)(temp_s0 + 0x18);
        if ((temp_a0 != NULL) && !(*(s32 *)(temp_a0 + 8) & 0x3F)) {
            func_80041AEC_b22(temp_a0);
            func_80042004_b22(*(u8 **)(temp_s0 + 0x18));
        }
    }
}

s32 func_80041C0C_b23(u8 *) asm("func_80041C0C");


s32 func_8009561C(s32 arg0) {
    s32 var_v0;
    u8 *temp_a0;
    u8 *temp_a0_2;

    temp_a0 = *(s32 *)arg0; /* m2c-fix */
    var_v0 = (u32) *(u32 *)temp_a0 < 6U;
    if (var_v0 == 0) {
        temp_a0_2 = *(u8 **)(temp_a0 + 0x18);
        if (temp_a0_2 != NULL) {
            var_v0 = *(s32 *)(temp_a0_2 + 8) & 0x3F;
            if (var_v0 != 0) {
                var_v0 = func_80041C0C_b23(temp_a0_2);
            }
        }
    }
    return var_v0;
}

typedef struct { s16 vx, vy, vz, pad; } SV_h567C;
typedef struct { s32 vx, vy, vz, pad; } V3_h567C;
typedef struct { s16 x, y, w, h; } RECT_h567C;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_h567C;
typedef struct { s32 parent; s16 rx, ry, rz, tx, ty, tz; u32 b0 : 1; u32 b1 : 31; } Df_h567C;
typedef struct { u8 p0[0x64]; Df_h567C *def; u8 p1[4]; } Pt_h567C;
typedef struct { s32 *d; u8 p0[0xC]; s16 h10, h12; u8 p1[6]; u16 h1A; u8 p2[0x5E]; u16 h7A, h7C, h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; SV_h567C rA4; u8 p5[8]; Pt_h567C *pt; u8 p6[0x48]; s32 *w100; u8 p7[4]; s16 *w108; u8 p8[0xB0]; u8 b1BC; u8 p9[3]; s16 h1C0; u16 h1C2; s32 v1C4[3]; u8 pA[0x2C]; void *w1FC; } Kz_h567C;
void * func_8003D8F4_h567C(s32, s32, s32) asm("func_8003D8F4");
void func_8003D504_h567C(void *) asm("func_8003D504");
void func_8003DB78_h567C(char *) asm("func_8003DB78");
void LoadImage_h567C(RECT_h567C *, void *) asm("LoadImage");
void StoreImage_h567C(RECT_h567C *, void *) asm("StoreImage");
void DrawSync_h567C(s32) asm("DrawSync");
void MoveImage_h567C(RECT_h567C *, s32, s32) asm("MoveImage");
s32 func_800957F8_h567C(s32 *) asm("func_800957F8");
/* Give a model a second copy of its header and bones, for its shadow. */
void func_8009567C(Kz_h567C *k, s32 heap) {
    s32 n = func_800957F8_h567C(k->d);
    Kz_h567C *s;
    s32 i;

    if (k->w1FC == 0) {
        func_8003DB78_h567C("OBJHEAD SHADOW");
        s = func_8003D8F4_h567C(n * sizeof(Pt_h567C) + sizeof(Kz_h567C), heap, 4);
        *s = *k;
        s->pt = (Pt_h567C *)(s + 1);
        for (i = 0; i < s->h12; i++) {
            s->pt[i] = k->pt[i];
        }
        k->w1FC = s;
    }
}

s32 func_8003D504(s32);

void func_800957BC(u8 *arg0) {
    s32 temp_a0;

    temp_a0 = *(s32 *)(arg0 + 0x1FC);
    if (temp_a0 != 0) {
        func_8003D504(temp_a0);
        *(s32 *)(arg0 + 0x1FC) = 0;
    }
}

s32 func_800957F8(u8 *arg0) {
    return **(s32 **)(arg0 + 8);
}

s32 func_8009580C(u8 *arg0) {
    return **(s32 **)(arg0 + 4);
}

void func_80095820(u8 **arg0, s32 *arg1) {
    *arg1 = **(s32 **)((u8 *)(*arg0) + 0x10);
}

void func_8009583C(u8 **arg0, s32 arg1, u8 **arg2)
{
  s32 *temp_v1_2;
  u8 *new_var;
  u8 *temp_v1;
  new_var = *((u8 **) (((u8 *) ((arg1 * 4) + (*((s32 *) (((u8 *) (*arg0)) + 4))))) + 4));
  temp_v1 = new_var;
  temp_v1_2 = temp_v1 + (((*((s32 *) (temp_v1 + 0xC))) * 4) + 0x14);
  *arg2 = (temp_v1 + (((*((s32 *) (temp_v1 + 0xC))) * 4) + 0x14)) + (((*temp_v1_2) * 0xC) + 8);
}

s32 func_80095890_m_b25(s32 *arg0, s32 *arg1) asm("func_80095890");

s32 func_80095890_m_b25(s32 *arg0, s32 *arg1)
{
    u8 *list;
    u8 *node;
    u8 *q;
    s32 count;
    s32 cnt;
    s32 neg1;

    *arg1 = 0;
    neg1 = -1;
    list = *(u8 **)(arg0 + 1);
    count = *(s32 *)list;
    list += 4;
    do {
        node = *(u8 **)list;
        list += 4;
        cnt = *(s32 *)(node + 0xC);
        cnt--;
        q = node + 0x14;
        if (cnt != neg1) {
            s32 stop = -1;
            do {
                *arg1 += *(u16 *)q;
                q += 4;
                cnt--;
            } while (cnt != stop);
        }
        cnt = *(s32 *)q;
        cnt--;
        q += 8;
        if (cnt != neg1) {
            s32 stop = -1;
            do {
                *arg1 += *(s32 *)q;
                q += 0xC;
                cnt--;
            } while (cnt != stop);
        }
        count--;
    } while (count != 0);
}

s32 func_80095890(s32);

void func_80095928(s32 *arg0) {
    func_80095890(*arg0);
}

typedef struct { s16 vx, vy, vz, pad; } SV_h594C;
typedef struct { s32 vx, vy, vz, pad; } V3_h594C;
typedef struct { s16 x, y, w, h; } RECT_h594C;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_h594C;
typedef struct { s32 parent; s16 rx, ry, rz, tx, ty, tz; u32 b0 : 1; u32 b1 : 31; } Df_h594C;
typedef struct { u8 p0[0x64]; Df_h594C *def; u8 p1[4]; } Pt_h594C;
typedef struct { s32 *d; u8 p0[0xC]; s16 h10, h12; u8 p1[6]; u16 h1A; u8 p2[0x5E]; u16 h7A, h7C, h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; SV_h594C rA4; u8 p5[8]; Pt_h594C *pt; u8 p6[0x48]; s32 *w100; u8 p7[4]; s16 *w108; u8 p8[0xB0]; u8 b1BC; u8 p9[3]; s16 h1C0; u16 h1C2; s32 v1C4[3]; u8 pA[0x2C]; void *w1FC; } Kz_h594C;
void func_8009583C_h594C(Kz_h594C *, s32, s32 **) asm("func_8009583C");
/* Total number of primitives in the model. */
void func_8009594C(Kz_h594C *k, s32 *out) {
    s32 *p;
    s32 i, n, c;

    *out = 0;
    n = *(s32 *)k->d[1];
    i = 0;
    do {
        func_8009583C_h594C(k, i, &p);
        c = *p++;
        do {
            *out += ((u16 *)p++)[1];
            p++;
        } while (--c != 0);
        i++;
    } while (--n != 0);
}

typedef struct { s16 f0, f1, f2, f3; } S8;

void func_80095A08(u8 **arg0, u8 *arg1)
{
    s32 *p;
    p = *(s32 **)(*arg0 + 4);
    p += *p;
    *(S8 *)arg1 = *(S8 *)(p + 1);
}

void func_80095A50(u8 *arg0, s16 *arg1, s16 *arg2) {
    s32 temp_v1;

    temp_v1 = *(u16 *)(arg0 + 0x74) & 0x1F;
    *arg1 = (temp_v1 & 0xF) << 6;
    *arg2 = (temp_v1 >> 4) << 8;
}

void func_80095A78(u8 *arg0, s16 *arg1, s16 *arg2) {
    u16 temp_v1;

    temp_v1 = *(u16 *)(arg0 + 0x76);
    *arg1 = (temp_v1 & 0x3F) * 0x10;
    *arg2 = (s16) ((u32) (temp_v1 & 0x7FFF) >> 6);
}

typedef struct { s16 vx, vy, vz, pad; } SV_h5A9C;
typedef struct { s32 vx, vy, vz, pad; } V3_h5A9C;
typedef struct { s16 x, y, w, h; } RECT_h5A9C;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_h5A9C;
typedef struct { s32 parent; s16 rx, ry, rz, tx, ty, tz; u32 b0 : 1; u32 b1 : 31; } Df_h5A9C;
typedef struct { u8 p0[0x64]; Df_h5A9C *def; u8 p1[4]; } Pt_h5A9C;
typedef struct { s32 *d; u8 p0[0xC]; s16 h10, h12; u8 p1[6]; u16 h1A; u8 p2[0x5E]; u16 h7A, h7C, h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; SV_h5A9C rA4; u8 p5[8]; Pt_h5A9C *pt; u8 p6[0x48]; s32 *w100; u8 p7[4]; s16 *w108; u8 p8[0xB0]; u8 b1BC; u8 p9[3]; s16 h1C0; u16 h1C2; s32 v1C4[3]; u8 pA[0x2C]; void *w1FC; } Kz_h5A9C;
/* 1 or 2, depending on whether any textured primitive has the flag set. */
void func_80095A9C(Kz_h5A9C *k, s32 *out) {
    s32 *nw;
    s32 acc = 0;
    s32 *t = (s32 *)k->d[1];
    s32 n = *t++;

    do {
        s32 *p = (s32 *)*t++;
        s32 c;

        p = (s32 *)((u8 *)p + (p[3] * 4 + 0x14));
        nw = (s32 *)((u8 *)p + (*p * 12 + 8));
        c = *nw++;
        do {
            s32 v = *nw++;
            s32 *q = (s32 *)*nw++;
            s32 m = v >> 16;

            switch (v & 0xFFFF) {
            case 0x24:
                for (; m != 0; m--) {
                    acc |= q[2];
                    q += 3;
                }
                break;
            case 0x2C:
                for (; m != 0; m--) {
                    acc |= q[2];
                    q += 4;
                }
                break;
            }
        } while (--c != 0);
    } while (--n != 0);
    *out = (acc & 1) + 1;
}

void func_80095B88(u16 *arg0, s32 arg1) {
    s32 var_v1;
    u16 temp_v0;
    u16 *var_a0;

    var_a0 = arg0;
    var_v1 = 0;
    if (arg1 > 0) {
        do {
            temp_v0 = *var_a0;
            if (temp_v0 != 0) {
                *var_a0 = temp_v0 | 0x7FFF;
            }
            var_v1 += 1;
            var_a0 += 1;
        } while (var_v1 < arg1);
    }
}

s32 LoadImage_b28(u8 *, s32) asm("LoadImage");

s32 func_80095B88_b28(s32, s32) asm("func_80095B88");


void func_80095BBC(u8 *arg0) {
    if (*(s32 *)(arg0 + 0x10) == 0) {
        *(s32 *)(arg0 + 0x10) = 1;
        func_80095B88_b28(*(s32 *)(arg0 + 0x14), *(s16 *)(arg0 + 0x1E) << 8);
        LoadImage_b28(arg0 + 0x18, *(s32 *)(arg0 + 0x14));
        return;
    }
    func_8003D504(*(s32 *)(arg0 + 0x14));
    func_8009CA60(arg0);
}

typedef struct { s16 vx, vy, vz, pad; } SV_h5C28;
typedef struct { s32 vx, vy, vz, pad; } V3_h5C28;
typedef struct { s16 x, y, w, h; } RECT_h5C28;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_h5C28;
typedef struct { s32 parent; s16 rx, ry, rz, tx, ty, tz; u32 b0 : 1; u32 b1 : 31; } Df_h5C28;
typedef struct { u8 p0[0x64]; Df_h5C28 *def; u8 p1[4]; } Pt_h5C28;
typedef struct { s32 *d; u8 p0[0xC]; s16 h10, h12; u8 p1[6]; u16 h1A; u8 p2[0x5E]; u16 h7A, h7C, h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; SV_h5C28 rA4; u8 p5[8]; Pt_h5C28 *pt; u8 p6[0x48]; s32 *w100; u8 p7[4]; s16 *w108; u8 p8[0xB0]; u8 b1BC; u8 p9[3]; s16 h1C0; u16 h1C2; s32 v1C4[3]; u8 pA[0x2C]; void *w1FC; } Kz_h5C28;
void * func_8003D8F4_h5C28(s32, s32, s32) asm("func_8003D8F4");
void func_8003D504_h5C28(void *) asm("func_8003D504");
void func_8003DB78_h5C28(char *) asm("func_8003DB78");
void LoadImage_h5C28(RECT_h5C28 *, void *) asm("LoadImage");
void StoreImage_h5C28(RECT_h5C28 *, void *) asm("StoreImage");
void DrawSync_h5C28(s32) asm("DrawSync");
void MoveImage_h5C28(RECT_h5C28 *, s32, s32) asm("MoveImage");
typedef struct { u8 p[0xC]; Kz_h5C28 *k; s32 w10; void *buf; s16 x, y, w, h; } Tk_h5C28;
void func_80095A9C_h5C28(Kz_h5C28 *, s32 *) asm("func_80095A9C");
void func_80095A78_h5C28(Kz_h5C28 *, s16 *, s16 *) asm("func_80095A78");
void func_80095B88_h5C28(void *, s32) asm("func_80095B88");
void func_80095BBC_h5C28(void) asm("func_80095BBC");
Tk_h5C28 * func_8009C9F4_h5C28(Kz_h5C28 *, void *) asm("func_8009C9F4");
/* Copy a model's CLUT rows to (x, y), now or from a task. */
void func_80095C28(Kz_h5C28 *k, s32 later, s32 x, s32 y) {
    RECT_h5C28 r;
    s32 n;
    void *buf;

    func_80095A9C_h5C28(k, &n);
    func_80095A78_h5C28(k, &r.x, &r.y);
    r.w = 0x100;
    r.h = n;
    buf = func_8003D8F4_h5C28(n << 9, 1, 4);
    StoreImage_h5C28(&r, buf);
    if (later == 0) {
        DrawSync_h5C28(0);
        func_80095B88_h5C28(buf, n << 8);
        r.x = x;
        r.y = y;
        LoadImage_h5C28(&r, buf);
        DrawSync_h5C28(0);
        func_8003D504_h5C28(buf);
    } else {
        Tk_h5C28 *t = func_8009C9F4_h5C28(k, func_80095BBC_h5C28);

        t->w10 = 0;
        t->k = k;
        t->buf = buf;
        t->x = x;
        t->y = y;
        t->w = 0x100;
        t->h = n;
    }
    k->h7A = (y << 6) | ((x >> 4) & 0x3F);
}

typedef struct { s16 vx, vy, vz, pad; } SV_h5D54;
typedef struct { s32 vx, vy, vz, pad; } V3_h5D54;
typedef struct { s16 x, y, w, h; } RECT_h5D54;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_h5D54;
void * func_8003D8F4_h5D54(s32, s32, s32) asm("func_8003D8F4");
void func_8003D504_h5D54(void *) asm("func_8003D504");
void func_8003DB78_h5D54(char *) asm("func_8003DB78");
void LoadImage_h5D54(RECT_h5D54 *, void *) asm("LoadImage");
void StoreImage_h5D54(RECT_h5D54 *, void *) asm("StoreImage");
void DrawSync_h5D54(s32) asm("DrawSync");
void MoveImage_h5D54(RECT_h5D54 *, s32, s32) asm("MoveImage");
/* Fill two CLUT rows with white (entry 0 clear in the first one). */
void func_80095D54(s32 x, s32 y) {
    RECT_h5D54 r;
    u16 *buf;
    s32 i;
    s32 w;

    r.x = x;
    r.y = y;
    r.w = 0x100;
    r.h = 1;
    buf = func_8003D8F4_h5D54(0x200, 1, 4);
    buf[0] = 0;
    for (i = 1; i < 0x100; i++) {
        buf[i] = 0xFFFF;
    }
    LoadImage_h5D54(&r, buf);
    DrawSync_h5D54(0);
    r.y += 2;
    w = 0xFFFF;
    for (i = 0xFF; i >= 0; i--) {
        buf[i] = w;
    }
    LoadImage_h5D54(&r, buf);
    DrawSync_h5D54(0);
    func_8003D504_h5D54(buf);
}

void func_80095F1C_h5E18(void *, s32, u16) asm("func_80095F1C");
void func_80095F5C_h5E18(void *, s32, u16) asm("func_80095F5C");
/* Walk every primitive block of a model and rebase its 0x24 and 0x2C polygons. */
s32 func_80095E18(s32 model, s32 unused, u32 page) {
    u32 *p = ((u32 **)model)[1];
    s32 n = *p++;
    s32 code = (page & 0xFF) << 8;
    u32 *m, *o;
    s32 cnt, id, num;
    void *prim;

    do {
        o = (u32 *)*p++;
        o = (u32 *)((u8 *)o + (o[3] * 4 + 0x14));
        m = (u32 *)((u8 *)o + (*o * 12 + 8));
        cnt = *m++;
        do {
            id = *m++;
            prim = (void *)*m++;
            num = id >> 16;
            switch (id & 0xFF) {
            case 0x24:
                func_80095F1C_h5E18(prim, num, code);
                break;
            case 0x2C:
                func_80095F5C_h5E18(prim, num, code);
                break;
            }
        } while (--cnt != 0);
    } while (--n != 0);
}

void func_80095F1C(u8 *arg0, s32 arg1, s32 arg2)
{
  s32 temp_a2;
  s32 var_a1;
  u8 *var_a0;
  s32 new_var;
  u8 *var_v1;
  var_a0 = arg0;
  var_a1 = arg1;
  temp_a2 = arg2 & 0xFFFF;
  new_var = (temp_a2 << 16) | temp_a2;
  var_v1 = var_a0 + 4;
  do {
    var_a1 -= 1;
    *(s32 *)var_a0 += new_var;
    var_a0 += 12;
    *(s32 *)var_v1 += temp_a2;
    var_v1 += 12;
  } while (var_a1 != 0);
}

void func_80095F5C(s32 *arg0, s32 arg1, s32 arg2)
{
    s32 lo;
    s32 hi;
    s32 v;
    s32 *p;
    s32 *q;
    s32 n;

    lo = arg2 & 0xFFFF;
    hi = lo << 16;
    v = hi | lo;
    p = arg0;
    q = arg0 + 1;
    n = arg1;
    do
    {
        n--;
        *p += v;
        p += 4;
        *q += v;
        q += 4;
    } while (n != 0);
}

void func_800960A0_h5F9C(void *, s32, u16) asm("func_800960A0");
void func_800960E0_h5F9C(void *, s32, u16) asm("func_800960E0");
/* Walk every primitive block of a model and rebase its 0x24 and 0x2C polygons. */
s32 func_80095F9C(s32 model, s32 unused, u32 page) {
    u32 *p = ((u32 **)model)[1];
    s32 n = *p++;
    s32 code = (page & 0xFF) << 8;
    u32 *m, *o;
    s32 cnt, id, num;
    void *prim;

    do {
        o = (u32 *)*p++;
        o = (u32 *)((u8 *)o + (o[3] * 4 + 0x14));
        m = (u32 *)((u8 *)o + (*o * 12 + 8));
        cnt = *m++;
        do {
            id = *m++;
            prim = (void *)*m++;
            num = id >> 16;
            switch (id & 0xFF) {
            case 0x24:
                func_800960A0_h5F9C(prim, num, code);
                break;
            case 0x2C:
                func_800960E0_h5F9C(prim, num, code);
                break;
            }
        } while (--cnt != 0);
    } while (--n != 0);
}

void func_800960A0(s32 *arg0, s32 arg1, s32 arg2)
{
    s32 new_var;
    s32 temp_a2;
    s32 var_a1;
    s32 *var_a0;
    s32 *var_v1;

    var_a0 = arg0;
    var_a1 = arg1;
    temp_a2 = arg2 & 0xFFFF;
    new_var = (temp_a2 << 16) | temp_a2;
    var_v1 = var_a0 + 1;

    do
    {
        var_a1 -= 1;
        *var_a0 -= new_var;
        var_a0 += 3;
        *var_v1 -= temp_a2;
        var_v1 += 3;
    }
    while (var_a1 != 0);
}

void func_800960E0(s32 *arg0, s32 arg1, s32 arg2)
{
  s32 temp_a2;
  s32 temp_a2_2;
  s32 *var_a0;
  s32 *var_v1;
  var_a0 = arg0;
  temp_a2 = arg2 & 0xFFFF;
  temp_a2_2 = (temp_a2 << 0x10) | temp_a2;
  var_v1 = var_a0 + 1;
  do
  {
    arg1 -= 1;
    *var_a0 -= temp_a2_2;
    var_a0 += 4;
    *var_v1 -= temp_a2_2;
    var_v1 += 4;
  }
  while (arg1 != 0);
}

s32 func_80095E18(s32, s32, u32);

void func_80096120(u8 *arg0) {
    u16 temp_a2;

    temp_a2 = *(u16 *)(arg0 + 0x7C);
    func_80095E18(*(s32 *)arg0, temp_a2 & 0xFF, temp_a2 >> 8);
}

s32 func_80095F9C(s32, s32, u32);

void func_8009614C(u8 *arg0) {
    u16 temp_a2;

    temp_a2 = *(u16 *)(arg0 + 0x7C);
    func_80095F9C(*(s32 *)arg0, temp_a2 & 0xFF, temp_a2 >> 8);
}

void func_80096178(u8 *arg0, s32 arg1) {
    *(s32 *)(arg0 + 0x1F8) = arg1;
}

void func_8009CC0C();

void func_80096180(u8 *arg0) {
    *(s32 **)(arg0 + 0x1F8) = func_8009CC0C;
}

void func_80096190(u8 *arg0, s32 arg1) {
    *(u16 *)(arg0 + 0x7E) = (u16) (*(u16 *)(arg0 + 0x7E) | arg1);
}

void func_800961A4(u8 *arg0, s32 arg1) {
    *(u16 *)(arg0 + 0x7E) = (u16) (*(u16 *)(arg0 + 0x7E) & ~arg1);
}

void func_800961B8(u8 *arg0, s32 arg1) {
    *(s32 *)(arg0 + 0x2C) = arg1;
}

void func_800961C0(u8 *arg0, s32 arg1) {
    *(s32 *)(arg0 + 0x30) = arg1;
}

void func_800961C8(u8 *arg0, s32 arg1) {
    *(u16 *)(arg0 + 0x74) = (u16) ((*(u16 *)(arg0 + 0x74) & 0xFF9F) | ((arg1 & 3) << 5));
}

void func_800961E4(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    *(s16 *)(arg0 + 0x74) = (s16) (((arg1 & 3) << 7) | ((arg2 & 3) << 5) | ((s32) ((arg4 & 0x100) << 0x10) >> 0x14) | ((u32) (arg3 & 0x3FF) >> 6) | ((arg4 & 0x200) * 4));
    *(s16 *)(arg0 + 0x7C) = (s16) ((arg4 & 0xFF) << 8);
}

void func_80096238(u8 *arg0, u32 arg1, s32 arg2) {
    *(s16 *)(arg0 + 0x76) = (s16) ((arg2 << 6) | ((arg1 >> 4) & 0x3F));
}

void func_80096250(u8 *arg0, u32 arg1, s32 arg2) {
    *(s16 *)(arg0 + 0x7A) = (s16) ((arg2 << 6) | ((arg1 >> 4) & 0x3F));
}

void func_80096268(u8 *arg0, s16 arg1) {
    *(s16 *)(arg0 + 0x7C) = arg1;
}

void func_80096270(u8 *arg0, u8 *arg1) {
    *(s32 *)(arg0 + 0x84) = (s32) *(s32 *)arg1;
    *(s32 *)(arg0 + 0x88) = (s32) *(s32 *)(arg1 + 4);
    *(s32 *)(arg0 + 0x8C) = (s32) *(s32 *)(arg1 + 8);
}

void func_80096294(u8 *arg0, u8 *arg1) {
    *(s32 *)(arg0 + 0xA4) = (s32) *(s32 *)arg1;
    *(s32 *)(arg0 + 0xA8) = (s32) *(s32 *)(arg1 + 4);
}

void func_800962AC(u8 *arg0, u8 *arg1) {
    *(s32 *)(arg0 + 0xAC) = (s32) *(s32 *)arg1;
    *(s32 *)(arg0 + 0xB0) = (s32) *(s32 *)(arg1 + 4);
}

void func_800962C4(s32 arg0, s32 arg1, s32 arg2) {
    u8 *temp_a0;

    temp_a0 = arg0 + (arg1 * 4);
    *(u8 *)(temp_a0 + 0x37) = (u8) (*(u8 *)(temp_a0 + 0x37) | arg2);
}

void func_800962E0(s32 arg0, s32 arg1, s32 arg2) {
    u8 *temp_a0;

    temp_a0 = arg0 + (arg1 * 4);
    *(u8 *)(temp_a0 + 0x37) = (u8) (*(u8 *)(temp_a0 + 0x37) & ~arg2);
}

void func_800962FC(u8 *arg0, s32 arg1, s32 arg2) {
    *(s32 *)(arg0 + 0x80) = (s32) ((arg2 << 0x10) | arg1);
}

s32 func_80094140_b34() asm("func_80094140");

s32 func_80094318_b34(u8 *) asm("func_80094318");

s32 func_8009789C_b34(u8 *, s32, s32 *) asm("func_8009789C");


void func_8009630C(u8 *arg0)
{
    s32 tmp[4];
    func_80094140_b34();
    func_80094318_b34(arg0);
    func_8009789C_b34(arg0, 0xE, tmp);
    *(u16 *)(arg0 + 0x1C2) = (u16)tmp[1];
}

void func_80096354(u8 *arg0, s16 arg1) {
    *(s16 *)(arg0 + 0x20) = arg1;
}

typedef struct { u8 p[0x10]; u32 *w10; } Od_h635C;
typedef struct { Od_h635C *w0; u16 *w4, *w8; u32 *wC; u8 p[6]; u16 h16, h18, h1A, h1C, h1E, h20, h22, h24, h26, h28; } Ob_h635C;
extern void func_8002FE30_h635C() asm("func_8002FE30");
extern void func_80096190_h635C(Ob_h635C *, s32) asm("func_80096190");
extern void func_800961A4_h635C(Ob_h635C *, s32) asm("func_800961A4");
void func_8009635C(Ob_h635C *a, s32 b, s32 c) {
    u32 *t;
    s32 n;

    a->w8 = a->w4;
    a->h1C = a->h18;
    a->h1E = a->h1A;
    if (b & 0x80) {
        t = a->wC;
        b -= 0x80;
        if (t != 0) {
            if (b >= *t) {
                func_8002FE30_h635C("Kz_motionSetNumber(): err000 %x\n", b + 0x80);
                return;
            }
        } else {
            func_8002FE30_h635C("Kz_motionSetNumber(): err001\n");
            return;
        }
    } else {
        t = a->w0->w10;
        if (b >= *t) {
            func_8002FE30_h635C("Kz_motionSetNumber(): err002 %x\n");
            return;
        }
    }
    t = (u32 *)t[b + 1];
    n = *(u16 *)t;
    t++;
    a->w4 = (u16 *)t;
    t = (u32 *)(c & 0x1FFF);
    a->h24 = (s32)t;
    a->h26 = 0;
    a->h28 = 0;
    a->h16 = b;
    a->h18 = 0;
    a->h20 = 0;
    a->h1A = n << 8;
    if (c & 0x8000) {
        func_80096190_h635C(a, 0x8000);
    } else {
        func_800961A4_h635C(a, 0x8000);
    }
    func_800961A4_h635C(a, 0x6000);
    func_80096190_h635C(a, c & 0x6000);
}

typedef struct { s16 x, y, z; } S3_h64A8;
void func_800964A8(S3_h64A8 *a, S3_h64A8 *b) {
    S3_h64A8 d;

    d.x = b->x - a->x;
    d.y = b->y - a->y;
    d.z = b->z - a->z;
    if (__builtin_abs(d.x) >= 0x1000) {
        if (__builtin_abs(b->x) >= 0x1000) {
            if (b->x < 0) {
                b->x = -(-b->x & 0xFFF);
            } else {
                b->x = b->x & 0xFFF;
            }
        }
        if (__builtin_abs(a->x) >= 0x1000) {
            if (a->x < 0) {
                a->x = -(-a->x & 0xFFF);
            } else {
                a->x = a->x & 0xFFF;
            }
        }
    }
    if (__builtin_abs(d.y) >= 0x1000) {
        if (__builtin_abs(b->y) >= 0x1000) {
            if (b->y < 0) {
                b->y = -(-b->y & 0xFFF);
            } else {
                b->y = b->y & 0xFFF;
            }
        }
        if (__builtin_abs(a->y) >= 0x1000) {
            if (a->y < 0) {
                a->y = -(-a->y & 0xFFF);
            } else {
                a->y = a->y & 0xFFF;
            }
        }
    }
    if (__builtin_abs(d.z) >= 0x1000) {
        if (__builtin_abs(b->z) >= 0x1000) {
            if (b->z < 0) {
                b->z = -(-b->z & 0xFFF);
            } else {
                b->z = b->z & 0xFFF;
            }
        }
        if (__builtin_abs(a->z) >= 0x1000) {
            if (a->z < 0) {
                a->z = -(-a->z & 0xFFF);
            } else {
                a->z = a->z & 0xFFF;
            }
        }
    }
    d.x = b->x - a->x;
    d.y = b->y - a->y;
    d.z = b->z - a->z;
    if (__builtin_abs(d.x) > 0xC00) {
        if (d.x < 0) {
            b->x += 0x1000;
        } else {
            b->x -= 0x1000;
        }
    }
    if (__builtin_abs(d.y) > 0xC00) {
        if (d.y < 0) {
            b->y += 0x1000;
        } else {
            b->y -= 0x1000;
        }
    }
    if (__builtin_abs(d.z) > 0xC00) {
        if (d.z < 0) {
            b->z += 0x1000;
        } else {
            b->z -= 0x1000;
        }
    }
}

typedef struct { u8 p[0x22]; s16 loop; } A_h67CC;
/* Advance a key-frame time by at most its length; wrap or stop at the ends. */
void func_800967CC(A_h67CC *a, s16 *t, s16 *len, s16 *v) {
    s16 l = *len;
    s16 s = *v;
    s16 d = s;

    if (l < __builtin_abs(s)) {
        if (s > 0) {
            d = l;
        } else {
            d = -l;
        }
    }
    *t += d;
    if (a->loop != 0) {
        if (*t < 0) {
            *t += l;
        } else if (*t >= l) {
            *t -= l;
        }
    } else {
        if (*t < 0) {
            *t = 0;
            *v = 0;
        } else if (*t >= l - 0x100) {
            *t = l - 0x100;
            *v = 0;
        }
    }
}

#define gte_lddp_h6888(r0) __asm__ volatile ("mtc2 %0, $8" : : "r"(r0))
#define gte_ldsv_h6888(r0) __asm__ volatile ("lhu $12, 0(%0); lhu $13, 2(%0); lhu $14, 4(%0); mtc2 $12, $9; mtc2 $13, $10; mtc2 $14, $11" : : "r"(r0) : "$12", "$13", "$14")
#define gte_gpf12_h6888() __asm__ volatile ("nop; nop; gpf 1")
#define gte_gpl12_h6888() __asm__ volatile ("nop; nop; gpl 1")
#define gte_stsv_h6888(r0) __asm__ volatile ("mfc2 $12, $9; mfc2 $13, $10; mfc2 $14, $11; sh $12, 0(%0); sh $13, 2(%0); sh $14, 4(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")
#define gte_ldlvl_h6888(r0) __asm__ volatile ("lwc2 $9, 0(%0); lwc2 $10, 4(%0); lwc2 $11, 8(%0)" : : "r"(r0))
#define gte_stlvl_h6888(r0) __asm__ volatile ("swc2 $9, 0(%0); swc2 $10, 4(%0); swc2 $11, 8(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h6888;
typedef struct { s32 x, y, z, w; } Vc_h6888;
typedef struct { u8 p[0x10]; s32 f; } Od_h6888;
typedef struct { s16 h0, h2; u8 p[0x40]; Sv_h6888 rot; Vc_h6888 pos; u8 q[8]; Od_h6888 *d; u8 r[4]; } Pt_h6888;
typedef struct { s32 w0; s32 *k0, *k1; u8 p0[6]; s16 n; u8 p1[4]; s16 t0, l0, t1, l1, spd, h22, bs, bl; u8 p2[0x56]; u16 fl; u8 p3[0x34]; Pt_h6888 *pt; } A_h6888;
typedef void (*F1_h6888)(Pt_h6888 *, s32 *, u32 *, s32, s32, s32, s32);
typedef void (*F2_h6888)(s32 *, u32 *, s32, s32, s32, s32, Sv_h6888 *, Vc_h6888 *);
extern F1_h6888 D_800A1260_h6888 asm("D_800A1260");
extern F2_h6888 D_800A1264_h6888 asm("D_800A1264");
extern F2_h6888 D_800A1268_h6888 asm("D_800A1268");
extern s16 D_1F800010_h6888 asm("D_1F800010");
extern void func_800967CC_h6888(A_h6888 *, s16 *, s16 *, s16 *) asm("func_800967CC");
extern void func_800964A8_h6888(Sv_h6888 *, Sv_h6888 *) asm("func_800964A8");
extern void func_80096E38_h6888(Pt_h6888 *, s32 *, u32 *, s32, s32, s32, s32) asm("func_80096E38");
extern void func_800970FC_h6888(Pt_h6888 *, s32 *, u32 *, s32, s32, s32, s32) asm("func_800970FC");
extern void func_80096FA4_h6888(s32 *, u32 *, s32, s32, s32, s32, Sv_h6888 *, Vc_h6888 *) asm("func_80096FA4");
extern void func_80097438_h6888(s32 *, u32 *, s32, s32, s32, s32, Sv_h6888 *, Vc_h6888 *) asm("func_80097438");
/* Advance a model's animation and pose every bone, blending two animations when needed. */
void func_80096888(A_h6888 *a) {
    u32 fa[8], fb[8];
    u8 cnt[4] = {0, 1, 1, 2};
    Sv_h6888 sa, sb;
    Vc_h6888 la, lb;
    Pt_h6888 *p;
    s32 n, i, m, dt;
    s32 *k0, *k1;
    s32 n0, n1;
    s32 t0, l0, t1, l1;
    u32 w;

    func_800967CC_h6888(a, &a->t0, &a->l0, &a->spd);
    p = a->pt;
    n = a->n;
    k0 = a->k0;
    k1 = a->k1;
    m = (n * 2 + 31) >> 5;
    for (i = 0; i < m; i++) {
        fa[i] = *k0++;
        fb[i] = *k1++;
    }
    if (a->bs == 0) {
        i = 0;
        n0 = 0;
        t0 = a->t0;
        l0 = a->l0;
        D_800A1260_h6888 = (t0 & 0xFF) == 0 ? func_80096E38_h6888 : func_800970FC_h6888;
        do {
            D_800A1260_h6888(p, k0, fa, i, t0, l0, n0);
            p->h0 = p->h2;
            n0 += cnt[fa[(i * 2) >> 5] & 3];
            fa[(i * 2) >> 5] >>= 2;
            p++;
            i++;
        } while (--n);
    } else {
        if (a->fl & 0x8000) {
            func_800967CC_h6888(a, &a->t1, &a->l1, &a->spd);
        }
        w = a->bl;
        i = 0;
        n0 = n1 = 0;
        t0 = a->t0;
        l0 = a->l0;
        t1 = a->t1;
        l1 = a->l1;
        D_800A1264_h6888 = (t0 & 0xFF) == 0 ? func_80096FA4_h6888 : func_80097438_h6888;
        D_800A1268_h6888 = (t1 & 0xFF) == 0 ? func_80096FA4_h6888 : func_80097438_h6888;
        do {
            D_800A1264_h6888(k0, fa, i, t0, l0, n0, &sa, &la);
            D_800A1268_h6888(k1, fb, i, t1, l1, n1, &sb, &lb);
            if (!(p->d->f & 1)) {
                func_800964A8_h6888(&sb, &sa);
                gte_lddp_h6888(0x1000 - w);
                gte_ldsv_h6888(&sb);
                gte_gpf12_h6888();
                gte_lddp_h6888(w);
                gte_ldsv_h6888(&sa);
                gte_gpl12_h6888();
                gte_stsv_h6888(&p->rot);
            }
            gte_lddp_h6888(0x1000 - w);
            gte_ldlvl_h6888(&lb);
            gte_gpf12_h6888();
            gte_lddp_h6888(w);
            gte_ldlvl_h6888(&la);
            gte_gpl12_h6888();
            gte_stlvl_h6888(&p->pos);
            p->h0 = p->h2;
            n0 += cnt[fa[(i * 2) >> 5] & 3];
            n1 += cnt[fb[(i * 2) >> 5] & 3];
            fa[(i * 2) >> 5] >>= 2;
            fb[(i * 2) >> 5] >>= 2;
            p++;
            i++;
        } while (--n);
        switch ((a->fl & 0x6000) >> 13) {
        case 1:
            for (dt = D_1F800010_h6888; dt != 0; dt--) {
                i = 0x1000 - w;
                if (i < 4) {
                    w = 0x1000;
                } else {
                    w += i / 4;
                }
            }
            break;
        case 0:
            w += 0x1000 / a->bs * D_1F800010_h6888;
            break;
        case 2:
            w += 0x1000 / a->bs * D_1F800010_h6888;
            break;
        case 3:
            w += 0x1000 / a->bs * D_1F800010_h6888;
            break;
        }
        if (w > 0x1000) w = 0x1000;
        if ((w >= 0x1000) & (a->bl >= 0x1000)) a->bs = 0;
        a->bl = w;
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h6E38;
typedef struct { s32 vx, vy, vz, pad; } V3_h6E38;
typedef struct { s16 x, y, w, h; } RECT_h6E38;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_h6E38;
typedef struct { u8 p[0x10]; u32 f; } D_h6E38;
typedef struct { u8 p[0x44]; SV_h6E38 rot; s32 pos[3]; u8 p2[0xC]; D_h6E38 *d; } Pt_h6E38;
/* Load bone i's rotation (unless locked) and position for a key frame. */
void func_80096E38(Pt_h6E38 *p, s16 **key, u32 *bits, s32 i, s32 t, s32 unused, s32 n) {
    s16 *s;

    t >>= 8;
    if (t == 0) {
        s = key[0] + i * 6;
        if (!(p->d->f & 1)) {
            p->rot.vx = s[0];
            p->rot.vy = s[1];
            p->rot.vz = s[2];
        }
        p->pos[0] = s[3];
        p->pos[1] = s[4];
        p->pos[2] = s[5];
        return;
    }
    if (bits[(i * 2) >> 5] & 1) {
        if (!(p->d->f & 1)) {
            s = key[t] + n * 3;
            p->rot.vx = s[0];
            p->rot.vy = s[1];
            p->rot.vz = s[2];
        }
        n++;
    }
    if (bits[(i * 2) >> 5] & 2) {
        s = key[t] + n * 3;
        p->pos[0] = s[0];
        p->pos[1] = s[1];
        p->pos[2] = s[2];
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h6FA4;
typedef struct { s32 vx, vy, vz, pad; } V3_h6FA4;
typedef struct { s16 x, y, w, h; } RECT_h6FA4;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_h6FA4;
/* Fetch bone i's rotation and translation for a key frame (packed: only changed bones are stored). */
void func_80096FA4(s16 **key, u32 *bits, s32 i, s32 t, s32 unused, s32 n, SV_h6FA4 *rot, V3_h6FA4 *tr) {
    s32 f = t >> 8;
    s16 *s;

    if (f == 0) {
        s = key[0] + i * 6;
        rot->vx = s[0];
        rot->vy = s[1];
        rot->vz = s[2];
        tr->vx = s[3];
        tr->vy = s[4];
        tr->vz = s[5];
        return;
    }
    if (bits[(i * 2) >> 5] & 1) {
        s = key[f] + n * 3;
        n++;
    } else {
        s = key[0] + i * 6;
    }
    rot->vx = s[0];
    rot->vy = s[1];
    rot->vz = s[2];
    if (bits[(i * 2) >> 5] & 2) {
        s = key[f] + n * 3;
    } else {
        s = key[0] + i * 6 + 3;
    }
    tr->vx = s[0];
    tr->vy = s[1];
    tr->vz = s[2];
}

#define gte_lddp_h70FC(r0) __asm__ volatile ("mtc2 %0, $8" : : "r"(r0))
#define gte_ldsv_h70FC(r0) __asm__ volatile ("lhu $12, 0(%0); lhu $13, 2(%0); lhu $14, 4(%0); mtc2 $12, $9; mtc2 $13, $10; mtc2 $14, $11" : : "r"(r0) : "$12", "$13", "$14")
#define gte_gpf12_h70FC() __asm__ volatile ("nop; nop; gpf 1")
#define gte_gpl12_h70FC() __asm__ volatile ("nop; nop; gpl 1")
#define gte_stsv_h70FC(r0) __asm__ volatile ("mfc2 $12, $9; mfc2 $13, $10; mfc2 $14, $11; sh $12, 0(%0); sh $13, 2(%0); sh $14, 4(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")
#define gte_ldlvl_h70FC(r0) __asm__ volatile ("lwc2 $9, 0(%0); lwc2 $10, 4(%0); lwc2 $11, 8(%0)" : : "r"(r0))
#define gte_stlvl_h70FC(r0) __asm__ volatile ("swc2 $9, 0(%0); swc2 $10, 4(%0); swc2 $11, 8(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h70FC;
typedef struct { u8 r, g, b, c; } Col_h70FC;
typedef struct { s16 x, y, z; } S3_h70FC;
typedef struct { S3_h70FC p, r; } Kf_h70FC;
typedef struct { s32 x, y, z, w; } Vc_h70FC;
extern void func_800964A8_h70FC(Sv_h70FC *, Sv_h70FC *) asm("func_800964A8");
typedef struct { u8 p[0x10]; s32 w10; } Ob2_h70FC;
typedef struct { u8 p[0x44]; Sv_h70FC v44; Vc_h70FC v4C; u8 p5C[8]; Ob2_h70FC *w64; } Ob_h70FC;
void func_800970FC(Ob_h70FC *o, S3_h70FC **fr, s32 *fl, s32 n, s32 t, s32 nf, s32 k) {
    Sv_h70FC v0, v1;
    Vc_h70FC w0, w1;
    S3_h70FC *a, *b;
    s16 r = (t & 0xFF) << 4;

    t >>= 8;
    if (fl[(n * 2) >> 5] & 1) {
        if (!(o->w64->w10 & 1)) {
            if (t == 0) {
                a = &((Kf_h70FC *)fr[0])[n].p;
            } else {
                a = &fr[t][k];
            }
            if (t + 1 >= nf >> 8) {
                b = &((Kf_h70FC *)fr[0])[n].p;
            } else {
                b = &fr[t + 1][k];
            }
            v0.x = a->x;
            v0.y = a->y;
            v0.z = a->z;
            v1.x = b->x;
            v1.y = b->y;
            v1.z = b->z;
            func_800964A8_h70FC(&v1, &v0);
            gte_lddp_h70FC(0x1000 - r);
            gte_ldsv_h70FC(&v0);
            gte_gpf12_h70FC();
            gte_lddp_h70FC(r);
            gte_ldsv_h70FC(&v1);
            gte_gpl12_h70FC();
            gte_stsv_h70FC(&o->v44);
        }
        k++;
    }
    if (fl[(n * 2) >> 5] & 2) {
        if (t == 0) {
            a = &((Kf_h70FC *)fr[0])[n].r;
        } else {
            a = &fr[t][k];
        }
        if (t + 1 >= nf >> 8) {
            b = &((Kf_h70FC *)fr[0])[n].r;
        } else {
            b = &fr[t + 1][k];
        }
        w0.x = a->x;
        w0.y = a->y;
        w0.z = a->z;
        w1.x = b->x;
        w1.y = b->y;
        w1.z = b->z;
        gte_lddp_h70FC(0x1000 - r);
        gte_ldlvl_h70FC(&w0);
        gte_gpf12_h70FC();
        gte_lddp_h70FC(r);
        gte_ldlvl_h70FC(&w1);
        gte_gpl12_h70FC();
        gte_stlvl_h70FC(&o->v4C);
    }
}

#define gte_lddp_h7438(r0) __asm__ volatile ("mtc2 %0, $8" : : "r"(r0))
#define gte_ldsv_h7438(r0) __asm__ volatile ("lhu $12, 0(%0); lhu $13, 2(%0); lhu $14, 4(%0); mtc2 $12, $9; mtc2 $13, $10; mtc2 $14, $11" : : "r"(r0) : "$12", "$13", "$14")
#define gte_gpf12_h7438() __asm__ volatile ("nop; nop; gpf 1")
#define gte_gpl12_h7438() __asm__ volatile ("nop; nop; gpl 1")
#define gte_stsv_h7438(r0) __asm__ volatile ("mfc2 $12, $9; mfc2 $13, $10; mfc2 $14, $11; sh $12, 0(%0); sh $13, 2(%0); sh $14, 4(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")
#define gte_ldlvl_h7438(r0) __asm__ volatile ("lwc2 $9, 0(%0); lwc2 $10, 4(%0); lwc2 $11, 8(%0)" : : "r"(r0))
#define gte_stlvl_h7438(r0) __asm__ volatile ("swc2 $9, 0(%0); swc2 $10, 4(%0); swc2 $11, 8(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h7438;
typedef struct { u8 r, g, b, c; } Col_h7438;
typedef struct { s16 x, y, z; } S3_h7438;
typedef struct { S3_h7438 p, r; } Kf_h7438;
typedef struct { s32 x, y, z, w; } Vc_h7438;
extern void func_800964A8_h7438(Sv_h7438 *, Sv_h7438 *) asm("func_800964A8");
void func_80097438(S3_h7438 **fr, s32 *fl, s32 n, s32 t, s32 nf, s32 k, Sv_h7438 *o0, Vc_h7438 *o1) {
    Sv_h7438 v0, v1;
    Vc_h7438 w0, w1;
    S3_h7438 *a, *b;
    s16 r = (t & 0xFF) << 4;

    t >>= 8;
    if (fl[(n * 2) >> 5] & 1) {
        if (t == 0) {
            a = &((Kf_h7438 *)fr[0])[n].p;
        } else {
            a = &fr[t][k];
        }
        if (t + 1 >= nf >> 8) {
            b = &((Kf_h7438 *)fr[0])[n].p;
        } else {
            b = &fr[t + 1][k];
        }
        v0.x = a->x;
        v0.y = a->y;
        v0.z = a->z;
        v1.x = b->x;
        v1.y = b->y;
        v1.z = b->z;
        func_800964A8_h7438(&v1, &v0);
        gte_lddp_h7438(0x1000 - r);
        gte_ldsv_h7438(&v0);
        gte_gpf12_h7438();
        gte_lddp_h7438(r);
        gte_ldsv_h7438(&v1);
        gte_gpl12_h7438();
        gte_stsv_h7438(o0);
        k++;
    } else {
        a = &((Kf_h7438 *)fr[0])[n].p;
        o0->x = a->x;
        o0->y = a->y;
        o0->z = a->z;
    }
    if (fl[(n * 2) >> 5] & 2) {
        if (t == 0) {
            a = &((Kf_h7438 *)fr[0])[n].r;
        } else {
            a = &fr[t][k];
        }
        if (t + 1 >= nf >> 8) {
            b = &((Kf_h7438 *)fr[0])[n].r;
        } else {
            b = &fr[t + 1][k];
        }
        w0.x = a->x;
        w0.y = a->y;
        w0.z = a->z;
        w1.x = b->x;
        w1.y = b->y;
        w1.z = b->z;
        gte_lddp_h7438(0x1000 - r);
        gte_ldlvl_h7438(&w0);
        gte_gpf12_h7438();
        gte_lddp_h7438(r);
        gte_ldlvl_h7438(&w1);
        gte_gpl12_h7438();
        gte_stlvl_h7438(o1);
    } else {
        a = &((Kf_h7438 *)fr[0])[n].r;
        o1->x = a->x;
        o1->y = a->y;
        o1->z = a->z;
    }
}

s32 func_80094F34(s32, s16);

void func_800977C4(u8 *arg0, s32 arg1) {
    func_80094F34(arg1, *(s16 *)(arg0 + 0x12));
    *(s32 *)(arg0 + 0xC) = arg1;
}

void func_80097800(u8 *arg0) {
    *(s32 *)(arg0 + 0xC) = 0;
}

s32 func_80097808(u8 *arg0, s32 arg1)
{
  s32 var_a2;
  s32 var_v1;
  u8 *temp_v0;
  u8 *var_a0;
  temp_v0 = *(u8 **)(arg0 + 8);
  var_a0 = temp_v0 + 4;
  var_v1 = *(s32 *)temp_v0;
  var_v1 -= 1;
  var_a2 = 0;
  if (var_v1 != -1) {
    do {
      if (arg1 == *(s32 *)var_a0) {
        var_a2 += 1;
      }
      var_v1 -= 1;
      var_a0 += 20;
    } while (var_v1 != -1);
  }
  return var_a2;
}

void func_80097854(u8 *arg0, s32 arg1, u8 **arg2, s32 *arg3) {
    u8 *temp_v0;

    temp_v0 = *(s32 *)((u8 *)(*(u8 **)arg0) + 0xC) + (arg1 * 8);
    *arg2 = temp_v0;
    *arg3 = *(s32 *)(arg0 + 0xB4) + (*(s16 *)(temp_v0 + 6) * 0x6C) + 0x24;
}

s32 ApplyMatrix_b37(u8 *, s32, u8 *) asm("ApplyMatrix");

void func_80097854_b37(s32, s32, s32 *, u8 **) asm("func_80097854");


void func_8009789C(s32 arg0, s32 arg1, u8 *arg2)
{
  s32 sp10;
  u8 *sp14;
  u8 *new_var;

  func_80097854_b37(arg0, arg1, &sp10, &sp14);
  ApplyMatrix_b37(sp14, sp10, arg2);
  *((s32 *) arg2) = (s32) ((*((s32 *) arg2)) + (*((s32 *) ((new_var = sp14) + 0x14))));
  *((s32 *) (arg2 + 4)) = (s32) ((*((s32 *) (arg2 + 4))) + (*((s32 *) (new_var + 0x18))));
  *((s32 *) (arg2 + 8)) = (s32) ((*((s32 *) (arg2 + 8))) + (*((s32 *) (new_var + 0x1C))));
}

#define gte_ldv0_h7918(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rt_h7918() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 0, 0")
#define gte_stlvnl_h7918(r0) __asm__ volatile ("swc2 $25, 0(%0); swc2 $26, 4(%0); swc2 $27, 8(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h7918;
typedef struct { s32 x, y, z, w; } V4_h7918;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h7918;
typedef struct { u8 p[0x18]; s32 x18, y1C, z20; u8 p1[0x48]; } Bn_h7918;
typedef struct { u8 p0[0x12]; s16 h12; u8 p1[0x70]; s32 x84, y88, z8C; u8 p2[0x14]; u16 hA4, hA6, hA8; u8 p3[0xA]; Bn_h7918 *wB4; } Kz_h7918;
extern void RotMatrix_h7918(Sv_h7918 *, Mt_h7918 *) asm("RotMatrix");
extern void SetRotMatrix_h7918(Mt_h7918 *) asm("SetRotMatrix");
extern void SetTransMatrix_h7918(Mt_h7918 *) asm("SetTransMatrix");

void func_80097918(Kz_h7918 *k, Sv_h7918 *lo, Sv_h7918 *hi) {
    Sv_h7918 a, b, r, v;
    V4_h7918 o;
    Mt_h7918 m;
    s32 pad[16];
    s32 i;

    a.x = a.y = a.z = 0x7FFF;
    b.x = b.y = b.z = -0x8000;
    r.x = -k->hA4;
    r.y = -k->hA6;
    r.z = -k->hA8;
    RotMatrix_h7918(&r, &m);
    m.t[0] = -k->wB4->x18;
    m.t[1] = 0;
    m.t[2] = -k->wB4->z20;
    SetRotMatrix_h7918(&m);
    SetTransMatrix_h7918(&m);
    for (i = 0; i < k->h12; i++) {
        v.x = *(s32 *)((u8 *)&k->wB4[i] + 0x38) - (k->x84 >> 12);
        v.y = *(s32 *)((u8 *)&k->wB4[i] + 0x3C) - (k->y88 >> 12);
        v.z = *(s32 *)((u8 *)&k->wB4[i] + 0x40) - (k->z8C >> 12);
        gte_ldv0_h7918(&v);
        gte_rt_h7918();
        gte_stlvnl_h7918(&o);
        if (o.x < a.x) a.x = o.x;
        if (o.x > b.x) b.x = o.x;
        if (o.y < a.y) a.y = o.y;
        if (o.y > b.y) b.y = o.y;
        if (o.z < a.z) a.z = o.z;
        if (o.z > b.z) b.z = o.z;
    }
    *lo = a;
    *hi = b;
}

typedef struct { s16 vx, vy, vz, pad; } SV_h7B98;
typedef struct { s32 vx, vy, vz, pad; } V3_h7B98;
typedef struct { s16 x, y, w, h; } RECT_h7B98;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_h7B98;
typedef struct { s32 parent; s16 rx, ry, rz, tx, ty, tz; u32 b0 : 1; u32 b1 : 31; } Df_h7B98;
typedef struct { u8 p0[0x64]; Df_h7B98 *def; u8 p1[4]; } Pt_h7B98;
typedef struct { s32 *d; u8 p0[0xC]; s16 h10, h12; u8 p1[6]; u16 h1A; u8 p2[0x5E]; u16 h7A, h7C, h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; SV_h7B98 rA4; u8 p5[8]; Pt_h7B98 *pt; u8 p6[0x48]; s32 *w100; u8 p7[4]; s16 *w108; u8 p8[0xB0]; u8 b1BC; u8 p9[3]; s16 h1C0; u16 h1C2; s32 v1C4[3]; u8 pA[0x2C]; void *w1FC; } Kz_h7B98;
void RotMatrixZYX_gte_h7B98(SV_h7B98 *, MTX_h7B98 *) asm("RotMatrixZYX_gte");
/* Rest-pose matrix of bone i. */
void func_80097B98(Kz_h7B98 *k, s32 i, MTX_h7B98 *m) {
    SV_h7B98 r;

    r.vx = k->pt[i].def->rx;
    r.vy = k->pt[i].def->ry;
    r.vz = k->pt[i].def->rz;
    RotMatrixZYX_gte_h7B98(&r, m);
    m->t[0] = k->pt[i].def->tx;
    m->t[1] = k->pt[i].def->ty;
    m->t[2] = k->pt[i].def->tz;
}

s32 CompMatrix_b38(s32, s32 *, s32) asm("CompMatrix");

void func_80097B98_b38(u8 *, s32, s32 *) asm("func_80097B98");


void func_80097C9C(u8 *arg0, s32 arg1, s32 arg2)
{
  s32 buf[8];
  s32 *new_var2;
  s32 temp_a0;
  func_80097B98_b38(arg0, arg1, buf);
  new_var2 = (s32 *)(arg0 + 0xB4);
  temp_a0 = *new_var2;
  CompMatrix_b38((temp_a0 + ((*(*((s32 **)(((u8 *)((arg1 * 0x6C) + temp_a0)) + 0x64)))) * 0x6C)) + 0x24, buf, arg2);
}

typedef struct { s16 x, y, z, w; } S4_h7D28;
typedef struct { s32 x, y, z, w; } V4_h7D28;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h7D28;
typedef struct { s32 w0; u8 p[0xC]; s32 w10; } Fl_h7D28;
typedef struct { s32 w0; Mt_h7D28 m4; Mt_h7D28 m24; u8 p[0x20]; Fl_h7D28 *w64; void *w68; } Nd_h7D28;
typedef struct { u8 p[0xE]; s16 hE; } H2_h7D28;
typedef struct { u8 p[0xC]; H2_h7D28 *wC; } H1_h7D28;
typedef struct { H1_h7D28 *w0; u8 p[0x74]; u16 h78; u8 p1[0x2A]; S4_h7D28 vA4; S4_h7D28 vAC; Nd_h7D28 *wB4; u8 p2[0x11C]; V4_h7D28 v1D4; } Ob_h7D28;
extern void func_80097C9C_h7D28(Ob_h7D28 *, s32, Mt_h7D28 *) asm("func_80097C9C");
extern void RotMatrix_h7D28(S4_h7D28 *, Mt_h7D28 *) asm("RotMatrix");
extern void MulMatrix2_h7D28(Mt_h7D28 *, Mt_h7D28 *) asm("MulMatrix2");
extern void ApplyMatrixLV_h7D28(Mt_h7D28 *, V4_h7D28 *, V4_h7D28 *) asm("ApplyMatrixLV");
extern void ScaleMatrix_h7D28(Mt_h7D28 *, V4_h7D28 *) asm("ScaleMatrix");
extern void TransposeMatrix_h7D28(Mt_h7D28 *, Mt_h7D28 *) asm("TransposeMatrix");
extern void VectorNormal_h7D28(V4_h7D28 *, V4_h7D28 *) asm("VectorNormal");
extern void func_8009813C_h7D28() asm("func_8009813C");
void func_80097D28(Ob_h7D28 *o, Mt_h7D28 *m, s32 a) {
    s32 unused[2];
    V4_h7D28 s, r, v;
    Mt_h7D28 c, d;
    s32 i;

    if ((u16)(a - 1) < 0xFFF) {
        o->h78 = a;
    }
    i = o->w0->wC->hE;
    if (!(o->wB4[i].w64->w10 & 1)) {
        func_80097C9C_h7D28(o, i, &c);
        v.x = 0;
        v.y = 0;
        v.z = 0x1000;
        RotMatrix_h7D28(&o->vA4, &d);
        if (m != 0) {
            MulMatrix2_h7D28(m, &d);
        }
        ApplyMatrixLV_h7D28(&d, &v, &v);
        s.x = 0x1000000 / o->vAC.x;
        s.y = 0x1000000 / o->vAC.y;
        s.z = 0x1000000 / o->vAC.z;
        ScaleMatrix_h7D28(&c, &s);
        TransposeMatrix_h7D28(&c, &d);
        ApplyMatrixLV_h7D28(&d, &v, &r);
        VectorNormal_h7D28(&r, &r);
        o->v1D4 = r;
        o->wB4[i].w64->w10 |= 1;
        o->wB4[i].w64->w10 &= ~4;
        o->wB4[i].w68 = func_8009813C_h7D28;
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h7F80;
typedef struct { s32 vx, vy, vz, pad; } V3_h7F80;
typedef struct { s16 x, y, w, h; } RECT_h7F80;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_h7F80;
typedef struct { s32 parent; s16 rx, ry, rz, tx, ty, tz; u32 b0 : 1; u32 b1 : 31; } Df_h7F80;
typedef struct { u8 p0[0x64]; Df_h7F80 *def; u8 p1[4]; } Pt_h7F80;
typedef struct { s32 *d; u8 p0[0xC]; s16 h10, h12; u8 p1[6]; u16 h1A; u8 p2[0x5E]; u16 h7A, h7C, h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; SV_h7F80 rA4; u8 p5[8]; Pt_h7F80 *pt; u8 p6[0x48]; s32 *w100; u8 p7[4]; s16 *w108; u8 p8[0xB0]; u8 b1BC; u8 p9[3]; s16 h1C0; u16 h1C2; s32 v1C4[3]; u8 pA[0x2C]; void *w1FC; } Kz_h7F80;
void func_8009789C_h7F80(Kz_h7F80 *, s32, V3_h7F80 *) asm("func_8009789C");
void RotMatrix_h7F80(SV_h7F80 *, MTX_h7F80 *) asm("RotMatrix");
void MulMatrix2_h7F80(MTX_h7F80 *, MTX_h7F80 *) asm("MulMatrix2");
void ApplyMatrixLV_h7F80(MTX_h7F80 *, V3_h7F80 *, V3_h7F80 *) asm("ApplyMatrixLV");
typedef struct { s32 parent; u8 p[0xC]; u32 f; } Dg_h7F80;
/* Point the head target one unit in front of the model. */
void func_80097F80(Kz_h7F80 *k, MTX_h7F80 *m) {
    V3_h7F80 p, v;
    MTX_h7F80 r;
    s32 i = ((s16 *)k->d[3])[7];

    if (k->pt[i].def->b0 == 1) {
        func_8009789C_h7F80(k, 1, &p);
        v.vx = 0;
        v.vy = 0;
        v.vz = -0x1000;
        RotMatrix_h7F80(&k->rA4, &r);
        if (m != 0) {
            MulMatrix2_h7F80(m, &r);
        }
        ApplyMatrixLV_h7F80(&r, &v, &v);
        k->v1C4[0] = p.vx + v.vx;
        k->v1C4[1] = p.vy + v.vy;
        k->v1C4[2] = p.vz + v.vz;
        ((Dg_h7F80 *)k->pt[i].def)->f |= 4;
    }
}

s32 ApplyMatrixLV_b0(s32 *, u8 *, s32 *) asm("ApplyMatrixLV");
s32 RotMatrix_b0(u8 *, s32 *) asm("RotMatrix");
s16 func_80027684_b0(s32, s32) asm("func_80027684");

void func_800980AC(u8 *arg0, u8 *arg1)
{
    s32 m[8];
    s32 v[4];

    *(s16 *)arg1 = -func_80027684_b0(*(s32 *)(arg0 + 8), *(s32 *)(arg0 + 4));
    *(s16 *)(arg1 + 2) = 0;
    *(s16 *)(arg1 + 4) = 0;
    RotMatrix_b0(arg1, m);
    ApplyMatrixLV_b0(m, arg0, v);
    *(s16 *)arg1 = -*(s16 *)arg1;
    *(s16 *)(arg1 + 4) = -func_80027684_b0(v[0], v[1]);
}

typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h813C;
typedef struct { s32 x, y, z, w; } V4_h813C;
typedef struct { s16 x, y, z, w; } S4_h813C;
typedef struct { u8 p[0xA]; s16 hA, hC, hE; u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; } Bn_h813C;
typedef struct { s32 w0; Mt_h813C m4; u8 p[0x40]; Bn_h813C *w64; s32 w68; } Pt_h813C;
typedef struct { u8 p[0x78]; u16 h78; u8 p1[0x32]; s16 hAC, hAE, hB0; u8 p2[2]; Pt_h813C *wB4; u8 p3[0x10C]; V4_h813C v1C4, v1D4; } Ob_h813C;
extern void func_80097C9C_h813C(Ob_h813C *, s32, Mt_h813C *) asm("func_80097C9C");
extern void func_8009789C_h813C(Ob_h813C *, s32, V4_h813C *) asm("func_8009789C");
extern void VectorNormal_h813C(V4_h813C *, V4_h813C *) asm("VectorNormal");
extern void ScaleMatrix_h813C(Mt_h813C *, V4_h813C *) asm("ScaleMatrix");
extern void TransposeMatrix_h813C(Mt_h813C *, Mt_h813C *) asm("TransposeMatrix");
extern void ApplyMatrixLV_h813C(Mt_h813C *, V4_h813C *, V4_h813C *) asm("ApplyMatrixLV");
extern void func_800980AC_h813C(V4_h813C *, S4_h813C *) asm("func_800980AC");
extern void LoadAverage12_h813C(V4_h813C *, V4_h813C *, s32, s32, V4_h813C *) asm("LoadAverage12");
extern void RotMatrix_h813C(S4_h813C *, Mt_h813C *) asm("RotMatrix");
extern void func_80097B98_h813C(Ob_h813C *, s32, Mt_h813C *) asm("func_80097B98");
extern void MulMatrix_h813C(Mt_h813C *, Mt_h813C *) asm("MulMatrix");
extern s16 D_1F800010_h813C asm("D_1F800010");
#define ABS_h813C(n) ((n) < 0 ? -(n) : (n))
/* Let bone i swing after the model's movement. */
void func_8009813C(Ob_h813C *o, s32 unused, s32 i) {
    Mt_h813C m, r;
    V4_h813C d, v, u;
    S4_h813C a, b;
    s32 k = o->h78;
    s32 lo, hi, n;

    func_80097C9C_h813C(o, i, &m);
    func_8009789C_h813C(o, 1, &u);
    u.x -= o->v1C4.x;
    u.y -= o->v1C4.y;
    u.z -= o->v1C4.z;
    VectorNormal_h813C(&u, &u);
    d.x = 0x1000000 / o->hAC;
    d.y = 0x1000000 / o->hAE;
    d.z = 0x1000000 / o->hB0;
    ScaleMatrix_h813C(&m, &d);
    TransposeMatrix_h813C(&m, &r);
    ApplyMatrixLV_h813C(&r, &u, &v);
    VectorNormal_h813C(&v, &v);
    func_800980AC_h813C(&v, &b);
    func_800980AC_h813C(&o->v1D4, &a);
    if (b.z < a.z) {
        lo = b.z;
        hi = a.z;
    } else {
        lo = a.z;
        hi = b.z;
    }
    if (lo < -0x180) {
        lo = -0x180;
    }
    if (hi > 0x200) {
        hi = 0x200;
    }
    n = D_1F800010_h813C;
    u = o->v1D4;
    d = v;
    for (; n != 0; n--) {
        v = d;
        LoadAverage12_h813C(&o->v1D4, &v, k, 0x1000 - k, &v);
        VectorNormal_h813C(&v, &v);
        func_800980AC_h813C(&v, &a);
        if (a.x > 0x200) {
            a.x = 0x200;
        } else if (a.x < -0x200) {
            a.x = -0x200;
        }
        if (a.z > hi) {
            a.z = hi;
        } else if (a.z < lo) {
            a.z = lo;
        }
        RotMatrix_h813C(&a, &r);
        v.x = 0;
        v.y = 0x1000;
        v.z = 0;
        ApplyMatrixLV_h813C(&r, &v, &v);
        VectorNormal_h813C(&v, &v);
        o->v1D4 = v;
    }
    r.t[0] = o->wB4[i].w64->hA;
    r.t[1] = o->wB4[i].w64->hC;
    r.t[2] = o->wB4[i].w64->hE;
    func_80097B98_h813C(o, i, &m);
    MulMatrix_h813C(&r, &m);
    o->wB4[i].m4 = r;
    d.x = v.x - u.x;
    d.y = v.y - u.y;
    d.z = v.z - u.z;
    if (ABS_h813C(d.x) < 0x40 && ABS_h813C(d.z) < 0x40) {
        o->wB4[i].w64->b1 = 0;
        if (o->wB4[i].w64->b2) {
            o->wB4[i].w64->b2 = 0;
            o->wB4[i].w64->b0 = 0;
            o->wB4[i].w68 = 0;
        }
    } else {
        o->wB4[i].w64->b1 = 1;
    }
}

void func_8009868C(void) {
}

void func_8003DB78_h8694(char *) asm("func_8003DB78");
u8 *func_8003D8F4_h8694(s32, s32, s32) asm("func_8003D8F4");
extern u8 *D_800A123C_h8694 asm("D_800A123C");
extern u8 *D_800A1270_h8694 asm("D_800A1270");
extern u8 *D_800A126C_h8694 asm("D_800A126C");
extern u8 *D_800A1240_h8694 asm("D_800A1240");
extern u8 *D_800A122C_h8694 asm("D_800A122C");
extern u8 *D_800A1224_h8694 asm("D_800A1224");
void func_80098694(s32 n, s32 heap) {
    func_8003DB78_h8694("VERTEX BUF");
    {
        u8 **q = &D_800A123C_h8694;
        D_800A1270_h8694 = *q = func_8003D8F4_h8694(n * 8 + n * 4, heap, 4);
    }
    D_800A126C_h8694 = D_800A123C_h8694;
    D_800A1224_h8694 = D_800A122C_h8694 = D_800A1240_h8694 = D_800A123C_h8694 + n * 8;
}

extern s32 D_800A123C_b39 asm("D_800A123C");

extern s32 D_800A126C_b39 asm("D_800A126C");

extern s32 D_800A1270_b39 asm("D_800A1270");


void func_80098720(void) {
    if (D_800A123C_b39 != 0) {
        func_8003D504(D_800A123C_b39);
        D_800A1270_b39 = 0;
        D_800A123C_b39 = 0;
        D_800A126C_b39 = 0;
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h8768;
typedef struct { s32 vx, vy, vz, pad; } V3_h8768;
typedef struct { s16 x, y, w, h; } RECT_h8768;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_h8768;
typedef struct { s32 parent; s16 rx, ry, rz, tx, ty, tz; u32 b0 : 1; u32 b1 : 31; } Df_h8768;
typedef struct { u8 p0[0x64]; Df_h8768 *def; u8 p1[4]; } Pt_h8768;
typedef struct { s32 *d; u8 p0[0xC]; s16 h10, h12; u8 p1[6]; u16 h1A; u8 p2[0x5E]; u16 h7A, h7C, h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; SV_h8768 rA4; u8 p5[8]; Pt_h8768 *pt; u8 p6[0x48]; s32 *w100; u8 p7[4]; s16 *w108; u8 p8[0xB0]; u8 b1BC; u8 p9[3]; s16 h1C0; u16 h1C2; s32 v1C4[3]; u8 pA[0x2C]; void *w1FC; } Kz_h8768;
s32 rand_h8768(void) asm("rand");
void func_800989A4_h8768(Kz_h8768 *, s32) asm("func_800989A4");
extern u16 D_1F800010_h8768 asm("D_1F800010");
/* Blink timer. */
void func_80098768(Kz_h8768 *k) {
    if (k->h7E & 0x400) {
        k->h1C0 -= D_1F800010_h8768;
        if (k->h1C0 <= 0) {
            s32 st;

            if (k->b1BC == 0) {
                k->h1C0 = 6;
                st = 2;
            } else {
                k->h1C0 = (rand_h8768() % 60) * (rand_h8768() % 6 + 4);
                st = 0;
            }
            func_800989A4_h8768(k, st);
        }
    }
}

typedef struct { s16 vx, vy, vz, pad; } SV_h8864;
typedef struct { s32 vx, vy, vz, pad; } V3_h8864;
typedef struct { s16 x, y, w, h; } RECT_h8864;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_h8864;
typedef struct { s32 parent; s16 rx, ry, rz, tx, ty, tz; u32 b0 : 1; u32 b1 : 31; } Df_h8864;
typedef struct { u8 p0[0x64]; Df_h8864 *def; u8 p1[4]; } Pt_h8864;
typedef struct { s32 *d; u8 p0[0xC]; s16 h10, h12; u8 p1[6]; u16 h1A; u8 p2[0x5E]; u16 h7A, h7C, h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; SV_h8864 rA4; u8 p5[8]; Pt_h8864 *pt; u8 p6[0x48]; s32 *w100; u8 p7[4]; s16 *w108; u8 p8[0xB0]; u8 b1BC; u8 p9[3]; s16 h1C0; u16 h1C2; s32 v1C4[3]; u8 pA[0x2C]; void *w1FC; } Kz_h8864;
void * func_8003D8F4_h8864(s32, s32, s32) asm("func_8003D8F4");
void func_8003D504_h8864(void *) asm("func_8003D504");
void func_8003DB78_h8864(char *) asm("func_8003DB78");
void LoadImage_h8864(RECT_h8864 *, void *) asm("LoadImage");
void StoreImage_h8864(RECT_h8864 *, void *) asm("StoreImage");
void DrawSync_h8864(s32) asm("DrawSync");
void MoveImage_h8864(RECT_h8864 *, s32, s32) asm("MoveImage");
void func_80095A50_h8864(Kz_h8864 *, u16 *, u16 *) asm("func_80095A50");
typedef struct { RECT_h8864 r; u8 p[0x10]; } Ey_h8864;
extern Ey_h8864 D_800A0E50_h8864[] asm("D_800A0E50");
/* Copy a model's two eye textures to their work area. */
void func_80098864(Kz_h8864 *k) {
    RECT_h8864 l, r, a, b;
    u16 x, y;
    s32 i;
    u32 uv;

    func_80095A50_h8864(k, &x, &y);
    i = (x >> 6) - 10;
    if (i < 3) {
        uv = ((u32 *)k->w100[1])[0x20];
        l.w = r.w = 0x10;
        l.h = r.h = 0x20;
        l.x = x + ((uv & 0xFF) >> 1);
        l.y = y + ((uv >> 8) & 0xFF);
        r.x = x + ((uv >> 17) & 0x7F);
        r.y = y + (uv >> 24);
        a = D_800A0E50_h8864[i].r;
        b = D_800A0E50_h8864[i].r;
        b.x += 0x10;
        MoveImage_h8864(&l, a.x, a.y);
        DrawSync_h8864(0);
        MoveImage_h8864(&r, b.x, b.y);
        DrawSync_h8864(0);
    }
}

typedef struct { s16 x, y, w, h; } Rc_h89A4;
typedef struct { u32 tag; u32 c[5]; } Dm_h89A4;
typedef struct { Rc_h89A4 r[3]; } Ey_h89A4;
typedef struct { s32 *w0; u8 p[0xB8]; u8 bBC, bBD, bBE, bBF; } Kb_h89A4;
typedef struct { u8 p[0x100]; Kb_h89A4 k; } Kz_h89A4;
typedef struct { u32 addr : 24; u32 len : 8; } Tg_h89A4;
extern Ey_h89A4 D_800A0E50_h89A4[] asm("D_800A0E50");
extern u8 *D_1F800014_h89A4 asm("D_1F800014");
extern u8 *D_1F80000C_h89A4 asm("D_1F80000C");
extern u32 *D_8007EE0C_h89A4 asm("D_8007EE0C");
extern void func_80095A50_h89A4(Kz_h89A4 *, u16 *, u16 *) asm("func_80095A50");
extern void SetDrawMove_h89A4(Dm_h89A4 *, Rc_h89A4 *, s32, s32) asm("SetDrawMove");
void func_800989A4(Kz_h89A4 *k, s32 n) {
    Rc_h89A4 l, r, a, b;
    u16 x, y;
    s32 i, o;
    u32 uv;
    Dm_h89A4 *p;
    Kb_h89A4 *q = &k->k;

    if (q->bBC != n) {
        func_80095A50_h89A4(k, &x, &y);
        i = (x >> 6) - 10;
        uv = ((u32 *)k->k.w0[1])[0x20];
        l.w = r.w = 0x10;
        l.h = r.h = 0x20;
        l.x = x + ((uv & 0xFF) >> 1);
        l.y = y + ((uv >> 8) & 0xFF);
        r.x = x + ((uv >> 17) & 0x7F);
        r.y = y + (uv >> 24);
        a = D_800A0E50_h89A4[i].r[n];
        b = D_800A0E50_h89A4[i].r[n];
        b.x += 0x10;
        p = (Dm_h89A4 *)D_1F800014_h89A4;
        if ((u8 *)(p + 2) < D_1F80000C_h89A4) {
            D_1F800014_h89A4 = (u8 *)(p + 2);
            SetDrawMove_h89A4(p, &a, l.x, l.y);
            SetDrawMove_h89A4(p + 1, &b, r.x, r.y);
            o = 10 - q->bBF;
            if (o < 0) {
                o = 0;
            }
((Tg_h89A4 *)p)->addr = ((Tg_h89A4 *)(D_8007EE0C_h89A4 + o))->addr;
((Tg_h89A4 *)(D_8007EE0C_h89A4 + o))->addr = (u32)p;
((Tg_h89A4 *)(p + 1))->addr = ((Tg_h89A4 *)(D_8007EE0C_h89A4 + o))->addr;
((Tg_h89A4 *)(D_8007EE0C_h89A4 + o))->addr = (u32)(p + 1);
        }
        q->bBC = n;
        q->bBF++;
    }
}

u8 **func_80030934_b40(s32) asm("func_80030934");


void func_80098BC0(void) {
    s32 var_s0;
    u8 **temp_v0;

    var_s0 = 0;
    while ((temp_v0 = func_80030934_b40(var_s0)) != NULL) {
        var_s0 += 1;
        *(s8 *)((u8 *)(*temp_v0) + 0x1BF) = 0;
    }
}

#define gte_SetRotMatrix_h8BFC(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")
#define gte_SetTransMatrix_h8BFC(r0) __asm__ volatile ("lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" : : "r"(r0) : "$12", "$13", "$14")
typedef struct { s16 x, y, z, w; } Sv_h8BFC;
typedef struct { s32 x, y, z, w; } Vc_h8BFC;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h8BFC;
typedef struct { u8 r, g, b, c; } Col_h8BFC;
typedef struct { u8 p[0x24]; Mt_h8BFC m; u8 q[0x28]; } Bn_h8BFC;
typedef struct { s32 *w0; s32 *w4; } L_h8BFC;
typedef struct { L_h8BFC *w0; u8 p[0xB0]; Bn_h8BFC *wB4; } Md_h8BFC;
extern void func_80099004_h8BFC(Sv_h8BFC *, Sv_h8BFC *, s32, s32) asm("func_80099004");
extern void func_80099060_h8BFC(Sv_h8BFC *, Sv_h8BFC *, s16, s16, Sv_h8BFC *, s32) asm("func_80099060");
void func_80098BFC(Md_h8BFC *md, Sv_h8BFC **pp) {
    Sv_h8BFC b0[16], b1[16];
    s32 n;
    s32 *q;
    Sv_h8BFC *out;
    Bn_h8BFC *bn;
    s32 *s, *e;
    Sv_h8BFC *vt;
    s32 cnt, k, w1, w2;
    s16 h1, h2;

    q = md->w0->w4;
    out = *pp;
    n = *q++;
    bn = md->wB4;
    do {
        e = (s32 *)*q++;
        cnt = e[3];
        vt = (Sv_h8BFC *)e[4];
        s = e + 5;
        while (--cnt != -1) {
            w1 = *s++;
            k = w1 & 0xFFFF;
            w1 >>= 16;
            gte_SetRotMatrix_h8BFC(&bn[w1].m);
            gte_SetTransMatrix_h8BFC(&bn[w1].m);
            func_80099004_h8BFC(vt, out, k, 8);
            vt += k;
            out += k;
        }
        cnt = *s++;
        vt = (Sv_h8BFC *)*s++;
        while (--cnt != -1) {
            k = *s++;
            w1 = *s++;
            w2 = *s++;
            h1 = w1 >> 16;
            h2 = w2 >> 16;
            w1 &= 0xFFFF;
            w2 &= 0xFFFF;
            while (k > 0x10) {
                gte_SetRotMatrix_h8BFC(&bn[w2].m);
                gte_SetTransMatrix_h8BFC(&bn[w2].m);
                func_80099004_h8BFC(vt, b1, 0x10, 0x10);
                gte_SetRotMatrix_h8BFC(&bn[w1].m);
                gte_SetTransMatrix_h8BFC(&bn[w1].m);
                func_80099004_h8BFC(vt + 1, b0, 0x10, 0x10);
                func_80099060_h8BFC(b0, b1, h1, h2, out, 0x10);
                vt += 0x20;
                k -= 0x10;
                out += 0x10;
            }
            gte_SetRotMatrix_h8BFC(&bn[w2].m);
            gte_SetTransMatrix_h8BFC(&bn[w2].m);
            func_80099004_h8BFC(vt, b1, k, 0x10);
            gte_SetRotMatrix_h8BFC(&bn[w1].m);
            gte_SetTransMatrix_h8BFC(&bn[w1].m);
            func_80099004_h8BFC(vt + 1, b0, k, 0x10);
            func_80099060_h8BFC(b0, b1, h1, h2, out, k);
            vt += k * 2;
            out += k;
        }
    } while (--n != 0);
}

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_80099004);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_80099060);

void func_80099100(s32 arg0, s32 arg1, s32 arg2) {
    s32 stride;

    *(s32 *)((u8 *)(arg0 + arg2 * (stride = 0x24)) + 0xB8) = arg1;
}

typedef struct { u8 p[8]; void *w8; u8 pp[4]; s32 w10; u8 p1[0x48]; } Pw_h9118;
typedef struct { Pw_h9118 *w0; Pw_h9118 *w4; s32 w8, wC, w10; u8 p[4]; u16 h18, h1A, h1C, h1E, h20, h22; } Ee_h9118;
typedef struct { u16 h0, h2, h4; s16 h6, h8, hA; u16 hC, hE; } Ti_h9118;
typedef struct { u8 p[0x140]; Ti_h9118 e[2]; } Tb_h9118;
typedef struct { u8 p[0xC]; Tb_h9118 *wC; } Hd_h9118;
typedef struct { Hd_h9118 *w0; u8 p[0x7A]; u16 h7E; u8 p1[0x38]; Ee_h9118 e[2]; } Aa_h9118;
extern void func_8008EBEC_h9118(Pw_h9118 *) asm("func_8008EBEC");
extern void func_8008EDF8_h9118(Pw_h9118 *, s32, Pw_h9118 *, s32) asm("func_8008EDF8");
extern void func_80090D64_h9118(Pw_h9118 *, s32) asm("func_80090D64");
extern void func_80090668_h9118(Pw_h9118 *, Pw_h9118 *, s32) asm("func_80090668");
extern void func_80090DC4_h9118(Pw_h9118 *, Pw_h9118 *, s32) asm("func_80090DC4");
extern void func_8003D504_h9118(s32) asm("func_8003D504");
extern void func_8008EF80_h9118(Pw_h9118 *, void (*)()) asm("func_8008EF80");
extern void func_8009FAC0_h9118() asm("func_8009FAC0");
extern void func_80099988_h9118() asm("func_80099988");
extern void func_8009991C_h9118(Aa_h9118 *) asm("func_8009991C");
void func_80099118(Aa_h9118 *a, Pw_h9118 *b, s32 c) {
    Ti_h9118 *q = a->w0->wC->e;
    Pw_h9118 *p;
    s32 i;

    for (i = 0; i < 2; i++, q++) {
        p = a->e[i].w0;
        if (p != 0) {
            func_8008EBEC_h9118(p);
            func_8008EDF8_h9118(p, 0, b, c);
            a->e[i].w4 = b;
            b++;
            if (a->h7E & 0x1000) {
                func_8008EF80_h9118(a->e[i].w4, func_8009FAC0_h9118);
            } else {
                func_8008EF80_h9118(a->e[i].w4, func_80099988_h9118);
            }
        }
        a->e[i].h18 = q->h0;
        a->e[i].h1A = q->h2;
        a->e[i].h1C = q->h4;
        a->e[i].w8 = q->h6 << 12;
        a->e[i].wC = q->h8 << 12;
        a->e[i].w10 = q->hA << 12;
        a->e[i].h20 = q->hC;
        a->e[i].h22 = 0;
    }
    if (p != 0) {
        if (a->h7E & 0x1000) {
            func_80090D64_h9118(a->e[0].w4, 1);
            func_80090668_h9118(a->e[0].w4, b, c);
            func_8003D504_h9118(a->e[0].w4->w10);
            a->e[0].w4->w10 = 0;
            a->e[1].w4->w8 = b;
        } else {
            func_80090DC4_h9118(a->e[0].w4, b, c);
            a->e[1].w4->w10 = (s32)b;
        }
    }
    if (a->h7E & 0x1000) {
        func_8009991C_h9118(a);
    }
}

typedef struct { u8 p[0x10]; s32 w10; } Pw_h92F8;
typedef struct { Pw_h92F8 *w0; Pw_h92F8 *w4; s32 w8, wC, w10; u8 p[4]; u16 h18, h1A, h1C, h1E, h20, h22; } Ee_h92F8;
typedef struct { u16 h0, h2, h4; s16 h6, h8, hA; u16 hC, hE; } Ti_h92F8;
typedef struct { u8 p[0x140]; Ti_h92F8 e[2]; } Tb_h92F8;
typedef struct { u8 p[0xC]; Tb_h92F8 *wC; } Hd_h92F8;
typedef struct { Hd_h92F8 *w0; u8 p[0x7A]; u16 h7E; u8 p1[0x38]; Ee_h92F8 e[2]; } Aa_h92F8;
extern void func_8008EBEC_h92F8(Pw_h92F8 *) asm("func_8008EBEC");
extern void func_8003DB78_h92F8(char *) asm("func_8003DB78");
extern Pw_h92F8 *func_8008ED38_h92F8(Pw_h92F8 *, s32, s32) asm("func_8008ED38");
extern void func_80090D64_h92F8(Pw_h92F8 *, s32) asm("func_80090D64");
extern void func_80090608_h92F8(Pw_h92F8 *, s32) asm("func_80090608");
extern void func_8003D504_h92F8(s32) asm("func_8003D504");
extern void func_8008EF80_h92F8(Pw_h92F8 *, void (*)()) asm("func_8008EF80");
extern void func_8009FAC0_h92F8() asm("func_8009FAC0");
extern void func_80099988_h92F8() asm("func_80099988");
extern void func_8009991C_h92F8(Aa_h92F8 *) asm("func_8009991C");
void func_800992F8(Aa_h92F8 *a, s32 b) {
    Ti_h92F8 *q = a->w0->wC->e;
    Pw_h92F8 *p;
    s32 i;

    for (i = 0; i < 2; i++) {
        p = a->e[i].w0;
        if (p != 0) {
            func_8008EBEC_h92F8(p);
            func_8003DB78_h92F8("WEPON");
            a->e[i].w4 = func_8008ED38_h92F8(p, 0, b);
            if (a->h7E & 0x1000) {
                func_8003DB78_h92F8("WEPON PNORM");
                func_80090D64_h92F8(a->e[i].w4, (b + 1) & 1);
                func_8003DB78_h92F8("WEPON VNORM");
                func_80090608_h92F8(a->e[i].w4, b);
                func_8003D504_h92F8(a->e[i].w4->w10);
                a->e[i].w4->w10 = 0;
                func_8008EF80_h92F8(a->e[i].w4, func_8009FAC0_h92F8);
            } else {
                func_80090D64_h92F8(a->e[i].w4, b);
                func_8008EF80_h92F8(a->e[i].w4, func_80099988_h92F8);
            }
        }
        a->e[i].h18 = q->h0;
        a->e[i].h1A = q->h2;
        a->e[i].h1C = q->h4;
        a->e[i].w8 = q->h6 << 12;
        a->e[i].wC = q->h8 << 12;
        a->e[i].w10 = q->hA << 12;
        a->e[i].h20 = q->hC;
        a->e[i].h22 = 0;
        q++;
    }
    if (a->h7E & 0x1000) {
        func_8009991C_h92F8(a);
    }
}
const char D_8008EA5C[] = "GET_ACTOR";
const char D_8008EA68[] = "GET_TARGET";
const char D_8008EA74[] = "GET_CASTER";
const char D_8008EA80[] = "";

s32 func_8008EEC8_b41(s32) asm("func_8008EEC8");


void func_800994B4(u8 *arg0)
{
  s32 temp_a0;
  s32 var_s1;
  u8 *var_s0;
  var_s1 = 0;
  var_s0 = arg0;
  do
  {
    temp_a0 = *((s32 *) (var_s0 + 0xBC));
    if (temp_a0 != 0)
    {
      func_8008EEC8_b41(temp_a0);
      *((s32 *) (var_s0 + 0xBC)) = 0;
    }
    if (temp_a0)
    {
      var_s1 += 1;
      var_s0 += 0x24;
    }
    else
    {
      var_s1 += 1;
      var_s0 += 0x24;
    }
  }
  while (var_s1 < 2);
}

typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h950C;
typedef struct { s16 x, y, z, w; } Sv_h950C;
typedef struct { s32 x, y, z, w; } Lv_h950C;
typedef struct { u8 p[0x1A]; u16 h1A; u8 p1[4]; u16 h20; } Pm_h950C;
typedef struct { s32 w0; Pm_h950C *w4; s32 w8, wC, w10, w14; Sv_h950C v18; s16 h20; u16 h22; } El_h950C;
typedef struct { u8 p[0x74]; u16 h74; u8 p1[6]; union { u32 w; struct { u16 l, h; } s; } u7C; u8 p2[0x38]; El_h950C eB8[2]; } Ob_h950C;
extern void func_8009950C_h950C(Ob_h950C *, s32) asm("func_8009950C");
extern void RotMatrixZYX_gte_h950C(Sv_h950C *, Mt_h950C *) asm("RotMatrixZYX_gte");
extern void func_80097854_h950C(Ob_h950C *, s32, s16 **, Mt_h950C **) asm("func_80097854");
extern void CompMatrix_h950C(Mt_h950C *, Mt_h950C *, Mt_h950C *) asm("CompMatrix");
extern void SetLightMatrix_h950C(Mt_h950C *) asm("SetLightMatrix");
extern void SetColorMatrix_h950C(Mt_h950C *) asm("SetColorMatrix");
extern void SetBackColor_h950C(s32, s32, s32) asm("SetBackColor");
extern void MulMatrix0_h950C(Mt_h950C *, Mt_h950C *, Mt_h950C *) asm("MulMatrix0");
extern void SetRotMatrix_h950C(Mt_h950C *) asm("SetRotMatrix");
extern void SetTransMatrix_h950C(Mt_h950C *) asm("SetTransMatrix");
extern void VectorNormalSS_h950C(Sv_h950C *, Sv_h950C *) asm("VectorNormalSS");
extern Mt_h950C *D_800A1208_h950C asm("D_800A1208");
extern Sv_h950C D_800A1210_h950C asm("D_800A1210");
extern Sv_h950C D_800A32E8_h950C asm("D_800A32E8");
extern Mt_h950C D_800A11C0_h950C asm("D_800A11C0");
extern Mt_h950C D_800A11E0_h950C asm("D_800A11E0");
extern Mt_h950C *D_800A1274_h950C asm("D_800A1274");
extern Sv_h950C D_800A1218_h950C asm("D_800A1218");
extern void func_8009FAC0_h950C() asm("func_8009FAC0");
extern void func_80099988_h950C() asm("func_80099988");
extern void func_8008EF80_h950C(Pm_h950C *, void *) asm("func_8008EF80");
extern void func_8008EF88_h950C(Pm_h950C *) asm("func_8008EF88");
extern void func_80090E44_h950C(Pm_h950C *, s32) asm("func_80090E44");
void func_8009950C_h950C(Ob_h950C *o, s32 a1) {
    Mt_h950C m1, m2;
    u8 pad[0x20];
    Sv_h950C v;
    Lv_h950C d;
    s16 *t;
    Mt_h950C *m;
    El_h950C *e;
    Pm_h950C *p;
    s32 i, n;
    s32 f, g;

    if (o->u7C.w & 0x8010000) {
        return;
    }
    for (e = o->eB8, i = 2; i != 0; e++, i--) {
        p = e->w4;
        if (p != 0 && e->h22 == 0) {
            RotMatrixZYX_gte_h950C(&e->v18, &m1);
            func_80097854_h950C(o, e->h20, &t, &m);
            m1.t[0] = t[0] + (e->w8 >> 12);
            m1.t[1] = t[1] + (e->wC >> 12);
            m1.t[2] = t[2] + (e->w10 >> 12);
            CompMatrix_h950C(m, &m1, &m2);
            if (!(o->u7C.s.h & 0x1000)) {
                SetLightMatrix_h950C(&m2);
                D_800A1208_h950C = &m2;
                v.x = m2.t[0] - D_800A32E8_h950C.x;
                v.y = m2.t[1] - D_800A32E8_h950C.y;
                v.z = m2.t[2] - D_800A32E8_h950C.z;
                if ((__builtin_abs(v.x) > 0x4000) | (__builtin_abs(v.y) > 0x4000) | (__builtin_abs(v.z) > 0x4000)) {
                    v.x = 0x1000;
                    v.z = 0;
                    v.y = 0;
                }
                VectorNormalSS_h950C(&v, &D_800A1210_h950C);
            } else {
                MulMatrix0_h950C(&m2, &D_800A11C0_h950C, &m1);
                SetLightMatrix_h950C(&m1);
                SetColorMatrix_h950C(&D_800A11E0_h950C);
                SetBackColor_h950C(0xC0, 0xC0, 0xC0);
            }
            CompMatrix_h950C(D_800A1274_h950C, &m2, &m1);
            SetRotMatrix_h950C(&m1);
            SetTransMatrix_h950C(&m1);
            f = p->h1A;
            g = p->h20;
            if (o->u7C.s.h & 2) {
                p->h1A = f | 2;
                p->h20 |= o->h74 & 0x60;
            }
            d.x = __builtin_abs(D_800A1218_h950C.x - m1.t[0]);
            d.y = __builtin_abs(D_800A1218_h950C.y - m1.t[1]);
            d.z = __builtin_abs(D_800A1218_h950C.z - m1.t[2]);
            n = d.x < 0x1000;
            if (d.y < 0x1000) {
                n++;
            }
            if (d.z < 0x1000) {
                n++;
            }
            if (o->u7C.s.h & 0x1000) {
                func_8008EF80_h950C(p, func_8009FAC0_h950C);
            } else if (n == 3) {
                func_8008EF80_h950C(p, func_80099988_h950C);
            } else {
                func_8008EF88_h950C(p);
            }
            func_80090E44_h950C(p, a1);
            p->h20 = g;
            p->h1A = f;
        }
    }
}

s32 ApplyMatrixSV_b1(s32 *, u8 *, s16 *) asm("ApplyMatrixSV");
s32 RotMatrixZYX_gte_b1(u8 *, s32 *) asm("RotMatrixZYX_gte");
extern s16 D_800A11C0_b1[] asm("D_800A11C0");

void func_80099880(u8 *arg0)
{
    s32 m[8];
    u16 x;
    u16 z;

    x = *(u16 *)(arg0 + 0x10) + 0x20;
    z = *(u16 *)(arg0 + 0x14) + 0x40;
    *(u16 *)(arg0 + 0x10) = x;
    *(u16 *)(arg0 + 0x14) = z;
    *(u16 *)(arg0 + 0x10) = x & 0xFFF;
    *(u16 *)(arg0 + 0x14) = z & 0xFFF;
    RotMatrixZYX_gte_b1(arg0 + 0x10, m);
    ApplyMatrixSV_b1(m, arg0 + 0x18, D_800A11C0_b1);
    ApplyMatrixSV_b1(m, arg0 + 0x20, D_800A11C0_b1 + 3);
    ApplyMatrixSV_b1(m, arg0 + 0x28, D_800A11C0_b1 + 6);
}

void func_80099914(void) {
}

void func_80099880_b42() asm("func_80099880");


void func_8009991C(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = func_8009C9F4(arg0, func_80099880_b42);
    *(s16 *)(temp_v0 + 0x1A) = 0x1000;
    *(u8 **)(temp_v0 + 0xC) = arg0;
    *(s16 *)(temp_v0 + 0x14) = 0;
    *(s16 *)(temp_v0 + 0x12) = 0;
    *(s16 *)(temp_v0 + 0x10) = 0;
    *(s16 *)(temp_v0 + 0x18) = 0;
    *(s16 *)(temp_v0 + 0x1C) = 0;
    *(s16 *)(temp_v0 + 0x20) = -0xB50;
    *(s16 *)(temp_v0 + 0x22) = -0xB50;
    *(s16 *)(temp_v0 + 0x24) = 0;
    *(s16 *)(temp_v0 + 0x28) = 0xB50;
    *(s16 *)(temp_v0 + 0x2A) = -0xB50;
    *(s16 *)(temp_v0 + 0x2C) = 0;
}

typedef struct { s16 vx, vy, vz, pad; } SV_h9988;
typedef struct { s32 vx, vy, vz, pad; } V3_h9988;
typedef struct { s16 x, y, w, h; } RECT_h9988;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_h9988;
typedef struct { s32 parent; s16 rx, ry, rz, tx, ty, tz; u32 b0 : 1; u32 b1 : 31; } Df_h9988;
typedef struct { u8 p0[0x64]; Df_h9988 *def; u8 p1[4]; } Pt_h9988;
typedef struct { s32 *d; u8 p0[0xC]; s16 h10, h12; u8 p1[6]; u16 h1A; u8 p2[0x5E]; u16 h7A, h7C, h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; SV_h9988 rA4; u8 p5[8]; Pt_h9988 *pt; u8 p6[0x48]; s32 *w100; u8 p7[4]; s16 *w108; u8 p8[0xB0]; u8 b1BC; u8 p9[3]; s16 h1C0; u16 h1C2; s32 v1C4[3]; u8 pA[0x2C]; void *w1FC; } Kz_h9988;
void func_80099A84_h9988(Kz_h9988 *, u32 *, s32) asm("func_80099A84");
void func_80099FCC_h9988(Kz_h9988 *, u32 *, s32) asm("func_80099FCC");
extern s32 D_800A1278_h9988 asm("D_800A1278");
void func_80099988(Kz_h9988 *k, s32 a) {
    u32 *p;
    s32 n;

    D_800A1278_h9988 = 0;
    if (!(k->h1A & 1)) {
        p = (u32 *)k->d;
        n = *p++;
        while (--n != -1) {
            u32 v = *p;

            switch (v & 0x3C) {
            case 0x34:
                func_80099A84_h9988(k, p, a);
                break;
            case 0x3C:
                func_80099FCC_h9988(k, p, a);
                break;
            }
            p += 2;
            D_800A1278_h9988 += v >> 16;
        }
    }
}

#define gte_ldv3_h9A84(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h9A84() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h9A84(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_h9A84() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h9A84(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_h9A84(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_avsz3_h9A84() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h9A84(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h9A84;
typedef struct { s32 x, y, z, w; } Vc_h9A84;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h9A84;
typedef struct { u8 r, g, b, c; } Col_h9A84;
#define addp_h9A84(ot, p) __asm__ volatile ("lw $12, 0(%0); lui $13, 0x0900; or $12, $12, $13; lui $13, 0x00FF; ori $13, $13, 0xFFFF; and $13, %1, $13; sw $13, 0(%0); sw $12, 0(%1)" : : "r"(ot), "r"(p) : "$12", "$13", "memory")
typedef struct { Col_h9A84 c0, c1, c2; u32 uv0, uv1, i2, i0; } F_h9A84;
typedef struct { u32 tag; Col_h9A84 c0; u32 xy0; u32 uv0; Col_h9A84 c1; u32 xy1; u32 uv1; Col_h9A84 c2; u32 xy2; s16 uv2, p2; } Pk_h9A84;
typedef struct { s32 w0; Sv_h9A84 *v; u8 p[8]; Sv_h9A84 *n; u8 q[6]; u16 h1A; Col_h9A84 c; u16 h20; u8 r[4]; s16 h26; } O_h9A84;
typedef struct { u16 h0, n; F_h9A84 *f; } Gr_h9A84;
extern u8 *D_1F800014_h9A84 asm("D_1F800014");
extern u8 *D_1F80000C_h9A84 asm("D_1F80000C");
extern s32 D_800A1204_h9A84 asm("D_800A1204");
extern s32 D_800A1278_h9A84 asm("D_800A1278");
extern Sv_h9A84 D_800A1210_h9A84 asm("D_800A1210");
extern Sv_h9A84 D_800A1218_h9A84 asm("D_800A1218");
extern s32 func_8009A63C_h9A84(Sv_h9A84 *, Sv_h9A84 *, Sv_h9A84 *, Sv_h9A84 *) asm("func_8009A63C");
void func_80099A84(O_h9A84 *o, F_h9A84 *f, u32 *ot) {
    Col_h9A84 col, c0, c1, c2;
    Sv_h9A84 A, B;
    s32 t, opz, xy0, xy1, xy2, otz;
    s32 abe, tp, zo, lim;
    u16 uv;
    s32 sh, n, k;
    Sv_h9A84 *v, *nr;
    s32 r0, r1, r2;
    u32 i0, i1, i2;
    Pk_h9A84 *p;
    u8 u;

    p = (Pk_h9A84 *)D_1F800014_h9A84;
    A = D_800A1210_h9A84;
    B = D_800A1218_h9A84;
    zo = o->h26;
    sh = D_800A1204_h9A84;
    k = D_800A1278_h9A84;
    lim = (1 << (0xE - sh)) - 1;
    abe = o->h1A & 2;
    tp = o->h20 << 16;
    col = o->c;
    n = ((Gr_h9A84 *)f)->n;
    f = ((Gr_h9A84 *)f)->f;
    v = o->v;
    nr = o->n;
    if ((u8 *)(p + n) < D_1F80000C_h9A84) {
        while (--n != -1) {
            i1 = f->i0;
            i2 = f->i2;
            i0 = i1 & 0xFFFF;
            i1 >>= 16;
            uv = i2;
            i2 >>= 16;
            gte_ldv3_h9A84(&v[i0], &v[i1], &v[i2]);
            gte_rtpt_h9A84();
            gte_stflg_h9A84(&t);
            if (t < 0) goto next;
            gte_nclip_h9A84();
            gte_stopz_h9A84(&opz);
            if (opz <= 0) goto next;
            gte_stsxy3_h9A84(&xy0, &xy1, &xy2);
            gte_avsz3_h9A84();
            t = xy0 & xy1 & xy2;
            t |= t >> 16;
            if (t & 0x8000) goto next;
            gte_stotz_h9A84(&otz);
            otz = (otz >> sh) + zo;
            if (otz > lim) otz = lim;
            else if (otz < 0) otz = 0;
            c2 = f->c2;
            c1 = f->c1;
            c0 = f->c0;
            r0 = func_8009A63C_h9A84(&nr[k], &v[i0], &B, &A);
            r1 = func_8009A63C_h9A84(&nr[k], &v[i1], &B, &A);
            r2 = func_8009A63C_h9A84(&nr[k], &v[i2], &B, &A);
            t = c2.r + r2;
            *(s8 *)&c2.r = t < 0x100 ? t : -1;
            t = c2.g + r2;
            *(s8 *)&c2.g = t < 0x100 ? t : -1;
            t = c2.b + r2;
            *(s8 *)&c2.b = t < 0x100 ? t : -1;
            t = c1.r + r1;
            *(s8 *)&c1.r = t < 0x100 ? t : -1;
            t = c1.g + r1;
            *(s8 *)&c1.g = t < 0x100 ? t : -1;
            t = c1.b + r1;
            *(s8 *)&c1.b = t < 0x100 ? t : -1;
            t = c0.r + r0;
            *(s8 *)&c0.r = t < 0x100 ? t : -1;
            t = c0.g + r0;
            *(s8 *)&c0.g = t < 0x100 ? t : -1;
            t = c0.b + r0;
            *(s8 *)&c0.b = t < 0x100 ? t : -1;
            c0.c |= abe;
            *(s32 *)&p->xy0 = xy0;
            *(s32 *)&p->xy1 = xy1;
            *(s32 *)&p->xy2 = xy2;
            *(s32 *)&p->c0 = *(s32 *)&c0;
            *(s32 *)&p->c1 = *(s32 *)&c1;
            *(s32 *)&p->c2 = *(s32 *)&c2;
            p->uv0 = f->uv0;
            if (abe) p->uv1 = (f->uv1 & 0xFF9FFFFF) | tp;
            else p->uv1 = f->uv1;
            *(u16 *)&p->uv2 = uv;
            addp_h9A84(&ot[otz], p);
            p++;
        next:
            do { /* FAKE: raises the register priority of f */
                f++;
            } while (0);
            k++;
        }
        D_1F800014_h9A84 = (u8 *)p;
    }
}

#define gte_ldv3_h9FCC(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h9FCC() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h9FCC(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_h9FCC() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h9FCC(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_h9FCC(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_ldv0_h9FCC(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h9FCC() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy_h9FCC(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_avsz4_h9FCC() __asm__ volatile ("nop; nop; avsz4")
#define gte_stotz_h9FCC(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h9FCC;
typedef struct { s32 x, y, z, w; } Vc_h9FCC;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h9FCC;
typedef struct { u8 r, g, b, c; } Col_h9FCC;
#define addp_h9FCC(ot, p) __asm__ volatile ("lw $12, 0(%0); lui $13, 0x0C00; or $12, $12, $13; lui $13, 0x00FF; ori $13, $13, 0xFFFF; and $13, %1, $13; sw $13, 0(%0); sw $12, 0(%1)" : : "r"(ot), "r"(p) : "$12", "$13", "memory")
typedef struct { Col_h9FCC c0, c1, c2, c3; u32 uv0, uv1, uv2; u32 i0, i2; } F_h9FCC;
typedef struct { u32 tag; Col_h9FCC c0; u32 xy0; u32 uv0; Col_h9FCC c1; u32 xy1; u32 uv1; Col_h9FCC c2; u32 xy2; s16 uv2, p2; Col_h9FCC c3; u32 xy3; s16 uv3, p3; } Pk_h9FCC;
typedef struct { s32 w0; Sv_h9FCC *v; u8 p[8]; Sv_h9FCC *n; u8 q[6]; u16 h1A; Col_h9FCC c; u16 h20; u8 r[4]; s16 h26; } O_h9FCC;
typedef struct { u16 h0, n; F_h9FCC *f; } Gr_h9FCC;
extern u8 *D_1F800014_h9FCC asm("D_1F800014");
extern u8 *D_1F80000C_h9FCC asm("D_1F80000C");
extern s32 D_800A1204_h9FCC asm("D_800A1204");
extern s32 D_800A1278_h9FCC asm("D_800A1278");
extern Sv_h9FCC D_800A1210_h9FCC asm("D_800A1210");
extern Sv_h9FCC D_800A1218_h9FCC asm("D_800A1218");
extern s32 func_8009A63C_h9FCC(Sv_h9FCC *, Sv_h9FCC *, Sv_h9FCC *, Sv_h9FCC *) asm("func_8009A63C");
void func_80099FCC(O_h9FCC *o, F_h9FCC *f, u32 *ot) {
    Col_h9FCC col, c0, c1, c2, c3;
    Sv_h9FCC A, B;
    s32 t, opz, xy0, xy1, xy2, xy3, otz;
    s32 abe, tp, zo, lim, sh, n, k;
    Sv_h9FCC *v, *nr;
    s32 r0, r1, r2, r3;
    u32 i0, i1, i2, i3;
    Pk_h9FCC *p;
    u8 u;

    p = (Pk_h9FCC *)D_1F800014_h9FCC;
    A = D_800A1210_h9FCC;
    B = D_800A1218_h9FCC;
    zo = o->h26;
    sh = D_800A1204_h9FCC;
    k = D_800A1278_h9FCC;
    lim = (1 << (0xE - sh)) - 1;
    abe = o->h1A & 2;
    tp = o->h20 << 16;
    col = o->c;
    n = ((Gr_h9FCC *)f)->n;
    f = ((Gr_h9FCC *)f)->f;
    v = o->v;
    nr = o->n;
    if ((u8 *)(p + n) < D_1F80000C_h9FCC) {
        while (--n != -1) {
            i1 = f->i0;
            i3 = f->i2;
            i0 = i1 & 0xFFFF;
            i1 >>= 16;
            i2 = i3 & 0xFFFF;
            i3 >>= 16;
            gte_ldv3_h9FCC(&v[i0], &v[i1], &v[i2]);
            gte_rtpt_h9FCC();
            gte_stflg_h9FCC(&t);
            if (t & 0x80000000) goto next;
            gte_nclip_h9FCC();
            gte_stopz_h9FCC(&opz);
            if (opz <= 0) goto next;
            gte_stsxy3_h9FCC(&xy0, &xy1, &xy2);
            gte_ldv0_h9FCC(&v[i3]);
            gte_rtps_h9FCC();
            gte_stflg_h9FCC(&t);
            if (t & 0x80000000) goto next;
            gte_stsxy_h9FCC(&xy3);
            gte_avsz4_h9FCC();
            t = xy0 & xy1 & xy2 & xy3;
            t |= t >> 16;
            if (t & 0x8000) goto next;
            gte_stotz_h9FCC(&otz);
            otz = (otz >> sh) + zo;
            if (otz > lim) otz = lim;
            else if (otz < 0) otz = 0;
            c3 = f->c3;
            c2 = f->c2;
            c1 = f->c1;
            c0 = f->c0;
            r0 = func_8009A63C_h9FCC(&nr[k], &v[i0], &B, &A);
            r1 = func_8009A63C_h9FCC(&nr[k], &v[i1], &B, &A);
            r2 = func_8009A63C_h9FCC(&nr[k], &v[i2], &B, &A);
            r3 = func_8009A63C_h9FCC(&nr[k], &v[i3], &B, &A);
            t = c3.r + r3;
            *(s8 *)&c3.r = t < 0x100 ? t : -1;
            t = c3.g + r3;
            *(s8 *)&c3.g = t < 0x100 ? t : -1;
            t = c3.b + r3;
            *(s8 *)&c3.b = t < 0x100 ? t : -1;
            t = c2.r + r2;
            *(s8 *)&c2.r = t < 0x100 ? t : -1;
            t = c2.g + r2;
            *(s8 *)&c2.g = t < 0x100 ? t : -1;
            t = c2.b + r2;
            *(s8 *)&c2.b = t < 0x100 ? t : -1;
            t = c1.r + r1;
            *(s8 *)&c1.r = t < 0x100 ? t : -1;
            t = c1.g + r1;
            *(s8 *)&c1.g = t < 0x100 ? t : -1;
            t = c1.b + r1;
            *(s8 *)&c1.b = t < 0x100 ? t : -1;
            t = c0.r + r0;
            *(s8 *)&c0.r = t < 0x100 ? t : -1;
            t = c0.g + r0;
            *(s8 *)&c0.g = t < 0x100 ? t : -1;
            t = c0.b + r0;
            *(s8 *)&c0.b = t < 0x100 ? t : -1;
            c0.c |= abe;
            *(s32 *)&p->xy0 = xy0;
            *(s32 *)&p->xy1 = xy1;
            *(s32 *)&p->xy2 = xy2;
            *(s32 *)&p->xy3 = xy3;
            xy0 = f->uv2;
            *(s32 *)&p->c0 = *(s32 *)&c0;
            *(s32 *)&p->c1 = *(s32 *)&c1;
            *(s32 *)&p->c2 = *(s32 *)&c2;
            *(s32 *)&p->c3 = *(s32 *)&c3;
            p->uv0 = f->uv0;
            if (abe) p->uv1 = (f->uv1 & 0xFF9FFFFF) | tp;
            else p->uv1 = f->uv1;
            *(u16 *)&p->uv2 = *(u16 *)&xy0;
            *(u16 *)&p->uv3 = ((u16 *)&xy0)[1];
            addp_h9FCC(&ot[otz], p);
            p++;
        next:
            f++;
            k++;
        }
        D_1F800014_h9FCC = (u8 *)p;
    }
}

#define gte_ldv0_hA63C(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_llv0_hA63C() __asm__ volatile ("nop; nop; mvmva 1, 1, 0, 3, 0")
#define gte_stsv_hA63C(r0) __asm__ volatile ("mfc2 $12, $9; mfc2 $13, $10; mfc2 $14, $11; sh $12, 0(%0); sh $13, 2(%0); sh $14, 4(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")
typedef struct { s16 x, y, z, w; } Sv_hA63C;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hA63C;
extern Mt_hA63C *D_800A1208_hA63C asm("D_800A1208");
extern void VectorNormalSS_hA63C(Sv_hA63C *, Sv_hA63C *) asm("VectorNormalSS");
s32 func_8009A63C(Sv_hA63C *a, Sv_hA63C *b, Sv_hA63C *c, Sv_hA63C *d) {
    Sv_hA63C n, w, e, l, h;
    s32 s, t;

    l.x = -d->x;
    l.y = -d->y;
    l.z = -d->z;
    gte_ldv0_hA63C(a);
    gte_llv0_hA63C();
    gte_stsv_hA63C(&n);
    VectorNormalSS_hA63C(&n, &n);
    gte_ldv0_hA63C(b);
    gte_llv0_hA63C();
    gte_stsv_hA63C(&w);
    w.x += D_800A1208_hA63C->t[0];
    w.y += D_800A1208_hA63C->t[1];
    w.z += D_800A1208_hA63C->t[2];
    e.x = c->x - w.x;
    e.y = c->y - w.y;
    e.z = c->z - w.z;
    VectorNormalSS_hA63C(&e, &e);
    s = (n.x * l.x + n.y * l.y + n.z * l.z) >> 11;
    if (s > 0) {
        h.x = ((s * n.x) >> 12) - l.x;
        h.y = ((s * n.y) >> 12) - l.y;
        h.z = ((s * n.z) >> 12) - l.z;
        VectorNormalSS_hA63C(&h, &h);
        s = (h.x * e.x + h.y * e.y + h.z * e.z) >> 12;
        if (s > 0) {
            s = (s * s) >> 12;
            s = (s * s) >> 12;
            t = s;
            s = (s * s) >> 12;
            s = (s * t) >> 16;
            if (s >= 0x100) {
                s = 0xFF;
            }
            goto end;
        }
    }
    s = 0;
end:
    return s;
}

void func_8009A8BC(s32 arg0, u8 *arg1, u8 *arg2) {
    s32 temp_a0;
    s32 temp_a3;
    s32 temp_v0;
    s32 temp_v1;

    temp_v0 = 0x1000 - arg0;
    temp_a3 = (s32) (temp_v0 * temp_v0 * 8) >> 0xC;
    temp_a0 = ((s32) (temp_v0 * arg0) >> 8) + 0x8000;
    temp_v1 = (s32) (arg0 * arg0 * 8) >> 0xC;
    *(s16 *)arg2 = (s16) ((s32) ((*(s16 *)arg1 * temp_a3) + (*(s16 *)(arg1 + 8) * temp_a0) + (*(s16 *)(arg1 + 0x10) * temp_v1)) >> 0x10);
    *(s16 *)(arg2 + 2) = (s16) ((s32) ((*(s16 *)(arg1 + 2) * temp_a3) + (*(s16 *)(arg1 + 0xA) * temp_a0) + (*(s16 *)(arg1 + 0x12) * temp_v1)) >> 0x10);
    *(s16 *)(arg2 + 4) = (s16) ((s32) ((*(s16 *)(arg1 + 4) * temp_a3) + (*(s16 *)(arg1 + 0xC) * temp_a0) + (*(s16 *)(arg1 + 0x14) * temp_v1)) >> 0x10);
}

typedef struct { s16 vx, vy, vz, pad; } SV_hA9C0;
typedef struct { s32 vx, vy, vz, pad; } V3_hA9C0;
typedef struct { s16 x, y, w, h; } RECT_hA9C0;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_hA9C0;
/* d = b - a, each angle wrapped to the short way round. */
void func_8009A9C0(SV_hA9C0 *a, SV_hA9C0 *b, SV_hA9C0 *d) {
    d->vx = b->vx - a->vx;
    d->vy = b->vy - a->vy;
    d->vz = b->vz - a->vz;
    if (__builtin_abs(d->vx) >= 0x800) {
        if (d->vx < 0) {
            d->vx += 0x1000;
        } else if (d->vx > 0) {
            d->vx -= 0x1000;
        }
    }
    if (__builtin_abs(d->vy) >= 0x800) {
        if (d->vy < 0) {
            d->vy += 0x1000;
        } else if (d->vy > 0) {
            d->vy -= 0x1000;
        }
    }
    if (__builtin_abs(d->vz) >= 0x800) {
        if (d->vz < 0) {
            d->vz += 0x1000;
        } else if (d->vz > 0) {
            d->vz -= 0x1000;
        }
    }
}

extern s32 D_800A1288_b43 asm("D_800A1288");


s16 func_8009AAA4(s32 arg0, s32 arg1) {
    s32 temp_v0;
    s32 addr;

    if (!(arg1 & 0x80)) {
        temp_v0 = arg1 & 0x7F;
        addr = arg0 + temp_v0 * 2;
        return *(s16 *)(addr + 0x124);
    }
    temp_v0 = arg1 & 0x7F;
    return *(s16 *)((u8 *)&D_800A1288_b43 + temp_v0 * 2);
}

extern u8 D_800A1288_b44 asm("D_800A1288");


u8 *func_8009AAE0(u8 *arg0, s32 arg1) {
    if (!(arg1 & 0x80)) {
        return arg0 + ((arg1 & 0x7F) * 2 + 0x124);
    }
    return &D_800A1288_b44 + (arg1 & 0x7F) * 2;
}

s32 func_8009AB14(u8 *arg0) {
    return *(s32 *)(*(u8 **)(arg0 + 0x100) + 4);
}

s32 SquareRoot0_b45(s32) asm("SquareRoot0");

s32 VectorNormal_b45(s32 *, s32) asm("VectorNormal");


void func_8009AB28(u8 *arg0, u8 *arg1, s32 arg2, s32 *arg3)
{
    s32 vec[3];
    s32 dx;
    s32 dy;
    s32 t0;
    s32 t1;

    dx = (((s32 *)arg1)[0] - ((s32 *)arg0)[0]) >> 12;
    t0 = dx * dx;
    vec[0] = dx;
    dy = (((s32 *)(arg1 + 8))[0] - ((s32 *)(arg0 + 8))[0]) >> 12;
    t1 = dy * dy;
    vec[1] = 0;
    vec[2] = dy;
    *arg3 = SquareRoot0_b45(t0 + t1);
    VectorNormal_b45(&vec[0], arg2);
}

typedef struct { s16 vx, vy, vz, pad; } SV_hABAC;
typedef struct { s32 vx, vy, vz, pad; } V3_hABAC;
typedef struct { s16 x, y, w, h; } RECT_hABAC;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_hABAC;
s32 SquareRoot0_hABAC(s32) asm("SquareRoot0");
void VectorNormal_hABAC(V3_hABAC *, V3_hABAC *) asm("VectorNormal");
/* Direction and distance from a to b. */
void func_8009ABAC(V3_hABAC *a, V3_hABAC *b, V3_hABAC *dir, s32 *len) {
    V3_hABAC d;

    d.vx = (b->vx - a->vx) >> 12;
    d.vz = (b->vz - a->vz) >> 12;
    d.vy = (b->vy - a->vy) >> 12;
    *len = SquareRoot0_hABAC(d.vx * d.vx + d.vy * d.vy + d.vz * d.vz);
    VectorNormal_hABAC(&d, dir);
}

typedef struct { s16 vx, vy, vz, pad; } SV_hAC54;
typedef struct { s32 vx, vy, vz, pad; } V3_hAC54;
typedef struct { s16 x, y, w, h; } RECT_hAC54;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_hAC54;
typedef struct { s32 parent; s16 rx, ry, rz, tx, ty, tz; u32 b0 : 1; u32 b1 : 31; } Df_hAC54;
typedef struct { u8 p0[0x64]; Df_hAC54 *def; u8 p1[4]; } Pt_hAC54;
typedef struct { s32 *d; u8 p0[0xC]; s16 h10, h12; u8 p1[6]; u16 h1A; u8 p2[0x5E]; u16 h7A, h7C, h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; SV_hAC54 rA4; u8 p5[8]; Pt_hAC54 *pt; u8 p6[0x48]; s32 *w100; u8 p7[4]; s16 *w108; u8 p8[0xB0]; u8 b1BC; u8 p9[3]; s16 h1C0; u16 h1C2; s32 v1C4[3]; u8 pA[0x2C]; void *w1FC; } Kz_hAC54;
void func_8009AB28_hAC54(s32 *, s32 *, s32, s32 *) asm("func_8009AB28");
void func_8009789C_hAC54(Kz_hAC54 *, s32, V3_hAC54 *) asm("func_8009789C");
s32 SquareRoot0_hAC54(s32) asm("SquareRoot0");
/* Shorten a distance by the two models' reach. */
void func_8009AC54(Kz_hAC54 *a, Kz_hAC54 *b, s32 x, s32 *out, s16 bone) {
    V3_hAC54 p, q;
    s32 r, t, t2;
    V3_hAC54 *d;

    func_8009AB28_hAC54(&a->x84, &b->x84, x, out);
    func_8009789C_hAC54(a, bone, &p);
    func_8009789C_hAC54(b, 0x10, &q);
    p.vx = p.vx - (a->x84 >> 12);
    p.vz = p.vz - (a->z84 >> 12);
    p.vy = 0;
    t = p.vx * p.vx + p.vz * p.vz;
    q.vx = q.vx - (b->x84 >> 12);
    q.vz = q.vz - (b->z84 >> 12);
    q.vy = 0;
    r = SquareRoot0_hAC54(t);
    r += SquareRoot0_hAC54(q.vx * q.vx + q.vz * q.vz);
    *out -= r;
}

void func_8009AC54_b46(s32, s32, s32 *, s32 *, s32) asm("func_8009AC54");


void func_8009AD74(u8 *arg0, u8 *arg1, u8 *arg2, s16 arg3)
{
    s32 out[4];
    s32 val;
    s32 o0;
    s32 v;

    func_8009AC54_b46((s32) arg0, (s32) arg1, out, &val, arg3);
    o0 = out[0];
    v = val;
    *(s32 *) arg2 = *(s32 *)(arg0 + 0x84) + o0 * v;
    *(s32 *)(arg2 + 4) = *(s32 *)(arg0 + 0x88) + out[1] * v;
    *(s32 *)(arg2 + 8) = *(s32 *)(arg0 + 0x8C) + out[2] * v;
}

#define gte_ldv0_hAE10(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rt_hAE10() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 0, 0")
#define gte_stlvnl_hAE10(r0) __asm__ volatile ("swc2 $25, 0(%0); swc2 $26, 4(%0); swc2 $27, 8(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_hAE10;
typedef struct { s32 x, y, z, w; } Lv_hAE10;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hAE10;
typedef struct { u8 p[0x84]; s32 x, y, z; u8 p1[0x14]; Sv_hAE10 rot; u8 p2[0x138]; u16 h1E4, h1E6, h1E8, h1EA, h1EC, h1EE, h1F0; } Ob_hAE10;
extern void RotMatrix_hAE10(Sv_hAE10 *, Mt_hAE10 *) asm("RotMatrix");
extern void SetRotMatrix_hAE10(Mt_hAE10 *) asm("SetRotMatrix");
extern void SetTransMatrix_hAE10(Mt_hAE10 *) asm("SetTransMatrix");
void func_8009AE10(Ob_hAE10 *o, u32 k, Lv_hAE10 *out) {
    Sv_hAE10 v;
    Mt_hAE10 m;
    Lv_hAE10 r;

    switch (k) {
    case 0: v.x = 0; v.y = 0; v.z = 0; break;
    case 1: v.x = o->h1EC; v.y = 0; v.z = 0; break;
    case 2: v.x = o->h1E4; v.y = 0; v.z = 0; break;
    case 3: v.x = 0; v.y = 0; v.z = o->h1E8; break;
    case 4: v.x = 0; v.y = 0; v.z = o->h1F0; break;
    }
    RotMatrix_hAE10(&o->rot, &m);
    m.t[0] = m.t[1] = m.t[2] = 0;
    SetRotMatrix_hAE10(&m);
    SetTransMatrix_hAE10(&m);
    gte_ldv0_hAE10(&v);
    gte_rt_hAE10();
    gte_stlvnl_hAE10(&r);
    out->x = o->x + (r.x << 12);
    out->y = o->y + (r.y << 12);
    out->z = o->z + (r.z << 12);
}

typedef struct { s16 vx, vy, vz, pad; } SV_hAF54;
typedef struct { s32 vx, vy, vz, pad; } V3_hAF54;
typedef struct { s16 x, y, w, h; } RECT_hAF54;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_hAF54;
s32 func_80025114_hAF54(s32) asm("func_80025114");
s32 func_80025044_hAF54(s32) asm("func_80025044");
void func_8009AF54(s32 p, s32 q, s32 a, s32 b, V3_hAF54 *out) {
    s32 z;

    out->vx = p * (func_80025114_hAF54(a) * func_80025114_hAF54(b) >> 12) - q * (func_80025044_hAF54(a) * func_80025044_hAF54(b) >> 12);
    z = p * (func_80025044_hAF54(a) * func_80025114_hAF54(b) >> 12) + q * (func_80025114_hAF54(a) * func_80025044_hAF54(b) >> 12);
    out->vy = 0;
    out->vz = z;
}

s32 func_80094B90(s32);

void func_8009B098(u8 *arg0, s32 arg1) {
    func_80094B90(arg1);
    *(s32 *)(arg0 + 0x104) = arg1;
}

void func_8009B0D0(u8 *arg0) {
    *(s32 *)(arg0 + 0x104) = 0;
}

s32 func_8002FE30(s32, ...);
void func_8009B0D8(u8 *a, s32 arg1, s32 arg2) {
    s32 n0;
    u8 *p;
    s32 base;
    s32 off;

    n0 = arg1;
    if (arg1 < 0x80) {
        p = *(u8 **)(a + 0x100);
    } else {
        p = *(u8 **)(a + 0x104);
        arg1 &= 0x7F;
    }
    if (p == 0) {
        func_8002FE30((s32) "Kz_anmseqSetNubmer(): err000\n");
        return;
    }
    if ((u32) arg1 >= (u32) *(s32 *) p) {
        func_8002FE30((s32) "Kz_anmseqSetNubmer(): err001 %x\n", n0);
        return;
    }
    arg1++;
    base = *(s32 *)(p + arg1 * 4);
    off = *(s16 *)(base + arg2 * 2);
    if (off == 0) {
        func_8002FE30((s32) "Kz_anmseqSetNubmer(): err002 %x %x\n", arg1, arg2);
        return;
    }
    *(s32 *)(a + 0x108) = base + off;
    *(s16 *)(a + 0x110) = 0;
    *(s32 *)(a + 0x10C) = 0;
    *(s16 *)(a + 0x112) = 0;
}

static const char D_8008EB00[] = "";

extern s32 D_800A0F0C_b47 asm("D_800A0F0C");


void func_8009B1A0(s32 arg0) {
    s16 *temp_v1;
    s32 var_a0;
    u8 *temp_s0;

    temp_s0 = arg0 + 0x100;
    var_a0 = 0;
    if (*(s16 **)(temp_s0 + 8) != NULL) {
        do {
            temp_v1 = *(s16 **)(temp_s0 + 8) + var_a0;
            *(s16 **)(temp_s0 + 8) = temp_v1;
            var_a0 = ((s32 (*)()) *(s32 *)((s32)*temp_v1 * 4 + (u32)&D_800A0F0C_b47))(arg0);
        } while (var_a0 != 0);
    }
}

u16 *func_8009AAE0_b48(u8 *, s16) asm("func_8009AAE0");


s32 func_8009B228(u8 *arg0) {
    u8 *temp_s0;

    temp_s0 = *(u8 **)(arg0 + 0x108);
    *func_8009AAE0_b48(arg0, *(s16 *)(temp_s0 + 2)) = *(u16 *)(temp_s0 + 4);
    return 3;
}

u16 *func_8009AAE0_b49(u8 *, s16) asm("func_8009AAE0");


s32 func_8009B268(u8 *arg0)
{
  u16 *temp_s0;
  u8 *temp_s1;
  temp_s1 = *(u8 **)(arg0 + 0x108);
  temp_s0 = func_8009AAE0_b49(arg0, *(s16 *)(temp_s1 + 2));
  *temp_s0 = *func_8009AAE0_b49(arg0, *(s16 *)(temp_s1 + 4));
  return 3;
}

s32 func_8002B434();

s32 func_8009B2C4(u8 *arg0) {
    *(s32 *)(arg0 + 0x108) = 0;
    *(s16 *)(arg0 + 0x110) = 0;
    func_8002B434();
    return 0;
}

extern s32 D_800A32E0;

s32 func_8009B2E8(u8 *arg0) {
    D_800A32E0 = 0;
    *(s32 *)(arg0 + 0x108) = 0;
    *(s16 *)(arg0 + 0x110) = 0;
    return 0;
}

s32 func_8009B300(u8 *arg0) {
    *(s32 *)(arg0 + 0x108) = 0;
    *(s16 *)(arg0 + 0x110) = 0;
    return 0;
}

s32 func_8009B310(s32 arg0) {
    u8 *temp_a0;
    u8 *temp_v1;

    temp_a0 = arg0 + 0x100;
    temp_v1 = *(u8 **)(temp_a0 + 8);
    *(u8 **)(temp_a0 + 8) = (u8 *) (temp_v1 + (*(s16 *)(temp_v1 + 2) * 2));
    return 1;
}

s32 func_8009B338(s32 arg0) {
    u16 temp_v0;
    u8 *temp_a0;
    u8 *temp_v1;

    temp_a0 = arg0 + 0x100;
    temp_v0 = *(u16 *)(temp_a0 + 0x12);
    *(u16 *)(temp_a0 + 0x12) = (u16) (temp_v0 + 1);
    temp_v1 = *(u8 **)(temp_a0 + 8);
    *(u8 **)((u8 *)((temp_a0 + ((s32) (temp_v0 << 0x10) >> 0xE))) + 0x14) = temp_v1;
    *(u8 **)(temp_a0 + 8) = (u8 *) (*(u8 **)(temp_a0 + 8) + (*(s16 *)(temp_v1 + 2) * 2));
    return 1;
}

s32 func_8009B37C(s32 arg0) {
    u16 temp_v0;
    u8 *temp_a0;

    temp_a0 = arg0 + 0x100;
    temp_v0 = *(u16 *)(temp_a0 + 0x12) - 1;
    *(u16 *)(temp_a0 + 0x12) = temp_v0;
    *(s32 *)(temp_a0 + 8) = (s32) *(s32 *)((u8 *)((temp_a0 + ((s32) (temp_v0 << 0x10) >> 0xE))) + 0x14);
    return 2;
}

typedef struct { s16 vx, vy, vz, pad; } SV_hB3B0;
typedef struct { s32 vx, vy, vz, pad; } V3_hB3B0;
typedef struct { s16 x, y, w, h; } RECT_hB3B0;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_hB3B0;
typedef struct { s32 parent; s16 rx, ry, rz, tx, ty, tz; u32 b0 : 1; u32 b1 : 31; } Df_hB3B0;
typedef struct { u8 p0[0x64]; Df_hB3B0 *def; u8 p1[4]; } Pt_hB3B0;
typedef struct { s32 *d; u8 p0[0xC]; s16 h10, h12; u8 p1[6]; u16 h1A; u8 p2[0x5E]; u16 h7A, h7C, h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; SV_hB3B0 rA4; u8 p5[8]; Pt_hB3B0 *pt; u8 p6[0x48]; s32 *w100; u8 p7[4]; s16 *w108; u8 p8[0xB0]; u8 b1BC; u8 p9[3]; s16 h1C0; u16 h1C2; s32 v1C4[3]; u8 pA[0x2C]; void *w1FC; } Kz_hB3B0;
s16 func_8009AAA4_hB3B0(Kz_hB3B0 *, s32) asm("func_8009AAA4");
/* Script op: compare two values; jump when the test fails. */
s32 func_8009B3B0(Kz_hB3B0 *k) {
    s16 *t = k->w108;
    s16 a = func_8009AAA4_hB3B0(k, t[1]);
    s16 b = func_8009AAA4_hB3B0(k, t[2]);
    s32 r;

    switch (t[3]) {
    case 0:
        r = a == b;
        break;
    case 1:
        r = a < b;
        break;
    case 2:
        r = a > b;
        break;
    case 3:
        r = a <= b;
        break;
    case 4:
        r = a >= b;
        break;
    case 5:
        r = a != b;
        break;
    case 6:
        r = (a & b) != 0;
        break;
    }
    if (r == 0) {
        return t[4];
    }
    return 5;
}

/* Pads the jump table above to 8 words. */
const s32 pad_8008EB20 = 0;

extern u8 *D_800A1280;

s32 func_8009B4A4(s32 arg0) {
    u8 *temp_a0;
    u8 *temp_v1;

    temp_a0 = arg0 + 0x100;
    temp_v1 = *(u8 **)(temp_a0 + 8);
    D_800A1280 = temp_v1;
    *(u8 **)(temp_a0 + 8) = (u8 *) (temp_v1 + (*(s16 *)(temp_v1 + 2) * 2));
    return 2;
}

typedef struct { s16 vx, vy, vz, pad; } SV_hB4D0;
typedef struct { s32 vx, vy, vz, pad; } V3_hB4D0;
typedef struct { s16 x, y, w, h; } RECT_hB4D0;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_hB4D0;
typedef struct { s32 parent; s16 rx, ry, rz, tx, ty, tz; u32 b0 : 1; u32 b1 : 31; } Df_hB4D0;
typedef struct { u8 p0[0x64]; Df_hB4D0 *def; u8 p1[4]; } Pt_hB4D0;
typedef struct { s32 *d; u8 p0[0xC]; s16 h10, h12; u8 p1[6]; u16 h1A; u8 p2[0x5E]; u16 h7A, h7C, h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; SV_hB4D0 rA4; u8 p5[8]; Pt_hB4D0 *pt; u8 p6[0x48]; s32 *w100; u8 p7[4]; s16 *w108; u8 p8[0xB0]; u8 b1BC; u8 p9[3]; s16 h1C0; u16 h1C2; s32 v1C4[3]; u8 pA[0x2C]; void *w1FC; } Kz_hB4D0;
s16 func_8009AAA4_hB4D0(Kz_hB4D0 *, s32) asm("func_8009AAA4");
/* Script op: compare two values; skip ahead when the test fails. */
s32 func_8009B4D0(Kz_hB4D0 *k) {
    s16 *t = k->w108;
    s16 a = func_8009AAA4_hB4D0(k, t[1]);
    s16 b = func_8009AAA4_hB4D0(k, t[2]);
    s32 r, v;

    switch (t[3]) {
    case 0:
        r = a == b;
        break;
    case 1:
        r = a < b;
        break;
    case 2:
        r = a > b;
        break;
    case 3:
        r = a <= b;
        break;
    case 4:
        r = a >= b;
        break;
    case 5:
        r = a != b;
        break;
    case 6:
        r = (a & b) != 0;
        break;
    }
    if (r == 0) {
        v = t[4] + 2;
    } else {
        v = 5;
    }
    return v;
}

s32 func_8009B5D0(s32 arg0) {
    u8 *temp_a0;
    u8 *temp_v1;

    temp_a0 = arg0 + 0x100;
    temp_v1 = *(u8 **)(temp_a0 + 8);
    *(u8 **)(temp_a0 + 8) = (u8 *) (temp_v1 + (*(s16 *)(temp_v1 + 2) * 2));
    return 2;
}

s32 func_8009B5F8(void) {
    return 2;
}

s32 func_8009B600(s32 arg0, s32 arg1)
{
  s16 temp_v0;
  int new_var;
  s16 temp_v0_2;
  s32 var_a2;
  u16 temp_v1;
  u8 *temp_a0;
  temp_a0 = arg0 + 0x100;
  temp_v1 = (u16) (*((s16 *) (temp_a0 + 0x10)));
  var_a2 = 0;
  if ((*((s16 *) (temp_a0 + 0x10))) <= 0)
  {
    temp_v0 = temp_v1 + arg1;
    *((s16 *) (temp_a0 + 0x10)) = temp_v0;
    if (arg1 > 0)
    {
      new_var = (temp_v0 << 0x10) < 1;
      var_a2 = new_var;
    }
  }
  else
  {
    temp_v0_2 = temp_v1 - (*((u16 *) 0x1F800010));
    *((s16 *) (temp_a0 + 0x10)) = temp_v0_2;
    if ((temp_v0_2 << 0x10) <= 0)
    {
      var_a2 = 1;
    }
  }
  return var_a2;
}

s32 func_8009B658(u8 *arg0, s32 arg1)
{
  s16 temp_v0;
  s16 temp_v0_2;
  s32 temp_a1;
  s32 var_v1;
  u16 temp_a2;
  u8 *temp_a3;
  temp_a3 = arg0 + 0x100;
  temp_a2 = (u16) (*((s16 *) (temp_a3 + 0x10)));
 do { var_v1 = 0; if ((*((s16 *) (temp_a3 + 0x10))) <= 0) { temp_a1 = ((((((s32) ((*((u16 *) (arg0 + 0x1A))) << 0x10)) >> 0x18) - 1) * 2) * 2) - arg1; if ((temp_a1 << 0x10) > 0) { temp_v0 = temp_a2 + temp_a1; *((s16 *) (temp_a3 + 0x10)) = temp_v0; var_v1 = 1; var_v1 = (temp_v0 << 0x10) < var_v1; } else { goto block_4; } } else { temp_v0_2 = temp_a2 - (*((u16 *) 0x1F800010)); *((s16 *) (temp_a3 + 0x10)) = temp_v0_2; if ((temp_v0_2 << 0x10) <= 0) { block_4: var_v1 = 1; } } return var_v1; } while (0);
}

s32 func_8009B6D0(u8 *arg0, s32 arg1)
{
  s32 var_a2;
  u8 *temp_a3;
  u16 temp_v1;
  s32 temp_a1;
  s32 temp_v0;
  s16 temp_v0_2;
  var_a2 = 0;
  temp_a3 = arg0 + 0x100;
  temp_v1 = (u16) (*((s16 *) (temp_a3 + 0x10)));
  if ((*((s16 *) (temp_a3 + 0x10))) <= 0)
  {
    temp_a1 = (*((u16 *) (arg0 + 0x144))) - arg1;
    if ((temp_a1 << 0x10) > 0)
    {
      temp_v0 = temp_v1 + temp_a1;
      *((s16 *) (temp_a3 + 0x10)) = (s16) temp_v0;
      temp_v0 <<= 16;
      if (temp_v0 < 1)
      {
        var_a2 = 1;
      }
    }
    else
    {
      var_a2 = 1;
    }
  }
  else
  {
    temp_v0_2 = temp_v1 - (*((u16 *) 0x1F800010));
    *((s16 *) (temp_a3 + 0x10)) = temp_v0_2;
    if ((temp_v0_2 << 0x10) <= 0)
    {
      var_a2 = 1;
    }
  }
  return var_a2;
}

s32 func_8009B600_b54(u8 *, s16) asm("func_8009B600");


s32 func_8009B738(u8 *arg0) {
    return (func_8009B600_b54(arg0, *(s16 *)(*(u8 **)(arg0 + 0x108) + 2)) != 0) * 2;
}

u16 *func_8009AAE0_b55(u8 *, s16) asm("func_8009AAE0");

s32 func_8009B600_b55(u8 *, s32) asm("func_8009B600");


s32 func_8009B768(u8 *arg0) {
    return (func_8009B600_b55(arg0, *func_8009AAE0_b55(arg0, *(s16 *)(*(u8 **)(arg0 + 0x108) + 2)) & 0x1FFF) != 0) * 2;
}

s16 *func_80030A04_b56() asm("func_80030A04");

s32 *func_80030A38_b56(s32) asm("func_80030A38");

s32 func_8009B738_b56(u8 *) asm("func_8009B738");

extern s32 D_800A32D8_b56 asm("D_800A32D8");


s32 func_8009B7B4(u8 *arg0) {
    s16 *temp_v0_2;
    s32 temp_v0;
    s32 *temp_v0_3;

    temp_v0_2 = func_80030A04_b56();
    if ((temp_v0_2 != NULL) && (*temp_v0_2 == 1)) {
        temp_v0_3 = func_80030A38_b56(0);
        if ((temp_v0_3 != NULL) && (*temp_v0_3 == arg0)) {
            *(s32 *)(arg0 + 0x108) = 0;
            *(s16 *)(arg0 + 0x110) = 0;
            func_8002B434();
            return 0;
        }
    }
    temp_v0 = func_8009B738_b56(arg0);
    if (temp_v0 == 2) {
        D_800A32D8_b56 = -1;
    }
    return temp_v0;
}

s32 func_8009B84C(s32 arg0) {
    return func_8009B658(arg0, 0) != 0;
}

s32 func_8009B658_b57(u8 *, s16) asm("func_8009B658");


s32 func_8009B86C(u8 *arg0) {
    return (func_8009B658_b57(arg0, *(s16 *)(*(u8 **)(arg0 + 0x108) + 2)) != 0) * 2;
}

s16 *func_80030A04_b58() asm("func_80030A04");

s32 *func_80030A38_b58(s32) asm("func_80030A38");

s32 func_8009B86C_b58(u8 *) asm("func_8009B86C");

extern s32 D_800A32D8_b58 asm("D_800A32D8");


s32 func_8009B89C(u8 *arg0) {
    s16 *temp_v0_2;
    s32 temp_v0;
    s32 *temp_v0_3;

    temp_v0_2 = func_80030A04_b58();
    if ((temp_v0_2 != NULL) && (*temp_v0_2 == 1)) {
        temp_v0_3 = func_80030A38_b58(0);
        if ((temp_v0_3 != NULL) && (*temp_v0_3 == arg0)) {
            *(s32 *)(arg0 + 0x108) = 0;
            *(s16 *)(arg0 + 0x110) = 0;
            func_8002B434();
            return 0;
        }
    }
    temp_v0 = func_8009B86C_b58(arg0);
    if (temp_v0 == 2) {
        D_800A32D8_b58 = -1;
    }
    return temp_v0;
}

s32 func_8009B6D0_b59(u8 *, s16) asm("func_8009B6D0");


s32 func_8009B934(u8 *arg0) {
    return (func_8009B6D0_b59(arg0, *(s16 *)(*(u8 **)(arg0 + 0x108) + 2)) != 0) * 2;
}

extern u8 D_8006B47C;

s32 func_8009B964(u8 *arg0) {
    D_8006B47C = *(u8 *)(*(u8 **)(arg0 + 0x108) + 2);
    return 2;
}

s32 func_8009635C_b60(u8 *, s16, s16) asm("func_8009635C");


s32 func_8009B980(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(arg0 + 0x108);
    func_8009635C_b60(arg0, *(s16 *)(temp_v0 + 2), *(s16 *)(temp_v0 + 4));
    return 3;
}

s32 func_8009635C_b61(u8 *, s16, s16) asm("func_8009635C");

s16 func_8009AAA4_b61(u8 *, s16) asm("func_8009AAA4");


s32 func_8009B9B0(u8 *arg0)
{
  u8 *p;
  s16 r;
  s16 q;

  p = *(u8 **)(arg0 + 0x108);
  r = func_8009AAA4_b61(arg0, *(s16 *)(p + 2));
  q = func_8009AAA4_b61(arg0, *(s16 *)(p + 4));
  func_8009635C_b61(arg0, r, q);
  return 3;
}

s32 func_8009BA18(u8 *arg0) {
    *(u16 *)(arg0 + 0x2A) = (u16) *(u16 *)(*(u8 **)(arg0 + 0x108) + 2);
    return 2;
}

s32 func_8009BA34(u8 *arg0) {
    *(s16 *)(arg0 + 0x22) = 1;
    return 1;
}

s32 func_8009BA44(u8 *arg0) {
    *(s16 *)(arg0 + 0x22) = 0;
    return 1;
}

s32 func_8009BA50(u8 *arg0) {
    func_800961A4(arg0, 1);
    return 1;
}

s32 func_8009BA70(u8 *arg0) {
    func_80096190(arg0, 1);
    return 1;
}

s32 func_8009BA90(u8 *arg0) {
    func_800962E0((s32)arg0, *(s16 *)(*(u8 **)(arg0 + 0x108) + 2), 1);
    return 2;
}

s32 func_8009BABC(u8 *arg0) {
    func_800962C4((s32)arg0, *(s16 *)(*(u8 **)(arg0 + 0x108) + 2), 1);
    return 2;
}

s32 func_8009BAE8(u8 *arg0)
{
  s8 var_v0;
  u32 var_v1;
  u32 *new_var;
  var_v1 = (u32) (*((u8 **) (arg0 + 0x108)));
  if ((*((s16 *) (var_v1 + 4))) == 0)
  {
    var_v1 = *((s16 *) (var_v1 + 2));
    var_v1 = var_v1 << 2;
    var_v1 = ((u32) arg0) + (*(new_var = &var_v1));
    var_v0 = (*((u8 *) (var_v1 + 0x37))) & 0xEF;
  }
  else
  {
    var_v1 = *((s16 *) (var_v1 + 2));
    var_v1 = var_v1 << 2;
    var_v1 = ((u32) arg0) + var_v1;
    var_v0 = (*((u8 *) (var_v1 + 0x37))) | 0x10;
  }
  *((u8 *) (var_v1 + 0x37)) = var_v0;
  return 3;
}

typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hBB44;
typedef struct { s16 x, y, z, w; } Sv_hBB44;
typedef struct { s32 x, y, z, w; } V4_hBB44;
typedef struct { u8 p[0xA4]; s16 hA4, hA6, hA8, hAA, hAC, hAE, hB0; } Kz_hBB44;
typedef struct { u8 p[0xC]; Kz_hBB44 *wC; u8 b10, b11, b12, b13; s16 hv[3]; s16 h1A, h1C, h1E; Mt_hBB44 m; } Lk_hBB44;
extern void RotMatrixZYX_hBB44(Sv_hBB44 *, Mt_hBB44 *) asm("RotMatrixZYX");
extern void MulMatrix_hBB44(Mt_hBB44 *, Mt_hBB44 *) asm("MulMatrix");
extern void ScaleMatrix_hBB44(Mt_hBB44 *, V4_hBB44 *) asm("ScaleMatrix");
extern void ApplyMatrix_hBB44(Mt_hBB44 *, void *, V4_hBB44 *) asm("ApplyMatrix");
void func_8009BB44(Lk_hBB44 *l, void *a, Mt_hBB44 *m)
{
  Lk_hBB44 *new_var;
  Sv_hBB44 r;
  V4_hBB44 v;
  new_var = l;
  switch (new_var->b10 & 0x7F)
  {
    case 0:
      RotMatrixZYX_hBB44((Sv_hBB44 *) new_var->hv, &new_var->m);
      break;

    case 1:
      r.x = new_var->hv[0] + new_var->wC->hA4;
      r.y = new_var->hv[1] + new_var->wC->hA6;
      r.z = new_var->hv[2] + new_var->wC->hA8;
      RotMatrixZYX_hBB44(&r, &new_var->m);
      break;

    case 2:
      RotMatrixZYX_hBB44((Sv_hBB44 *) new_var->hv, &new_var->m);
      MulMatrix_hBB44(&new_var->m, m);
      break;

  }

  v.x = new_var->wC->hAC;
  v.y = new_var->wC->hAE;
  v.z = new_var->wC->hB0;
  ScaleMatrix_hBB44(&new_var->m, &v);
  ApplyMatrix_hBB44(m, a, &v);
  new_var->m.t[0] = (m->t[0] + v.x) + new_var->h1A;
  new_var->m.t[1] = (m->t[1] + v.y) + new_var->h1C;
  new_var->m.t[2] = (m->t[2] + v.z) + new_var->h1E;
}

typedef struct { u8 p[0xC]; s32 a; u8 fl; u8 k; s16 t; } Tk_hBCD8;
extern u16 D_1F800010_hBCD8 asm("D_1F800010");
void func_80097854_hBCD8(s32, s32, s32 *, s32 *) asm("func_80097854");
void func_8009BB44_hBCD8(Tk_hBCD8 *, s32, s32) asm("func_8009BB44");
void func_8009CA60_hBCD8(Tk_hBCD8 *) asm("func_8009CA60");
void func_8009BCD8(Tk_hBCD8 *t) {
    s32 a, b;

    if (t->fl & 0x80) {
        func_80097854_hBCD8(t->a, t->k, &a, &b);
        func_8009BB44_hBCD8(t, a, b);
    }
    if (t->t != 0) {
        t->t -= D_1F800010_hBCD8;
        if (t->t <= 0) {
            func_8009CA60_hBCD8(t);
        }
    }
}

void func_8009BCD8_b64() asm("func_8009BCD8");

u8 *func_8009CB34_b64(u8 *, void *) asm("func_8009CB34");

void func_8009CA60_b64(u8 *) asm("func_8009CA60");


s32 func_8009BD60(s32 arg0)
{
    u8 *temp_s0;
    u8 *temp_v0;
    u8 *var_a0;

    var_a0 = 0;
    do {
      loop_1:
        temp_v0 = func_8009CB34_b64(var_a0, func_8009BCD8_b64);
        var_a0 = temp_v0;
        if (var_a0 != 0) {
            temp_s0 = *(u8 **)(var_a0 + 4);
            if (*(s32 *)(var_a0 + 0xC) == arg0) {
                func_8009CA60_b64(var_a0);
                var_a0 = temp_s0;
            }
            goto loop_1;
        }
    } while (0);
}

typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hBDCC;
typedef struct { s32 w0; u8 p[0xC]; s32 w10; } Fl_hBDCC;
typedef struct { s32 w0; Mt_hBDCC m4; Mt_hBDCC m24; u8 p[0x20]; Fl_hBDCC *w64; void *w68; } Nd_hBDCC;
typedef struct { s16 h0, h2, h4, h6; } Es_hBDCC;
typedef struct { u8 p[0xC]; Es_hBDCC *wC; } Hd_hBDCC;
typedef struct { u8 b0, b1, b2, b3; union { s16 h; u8 b; } h4; s16 h6, h8; u16 hA, hC, hE, h10, h12, h14; } Cm_hBDCC;
typedef struct { Hd_hBDCC *w0; u8 p[0x14]; u16 h18, h1A; u8 p1[0xE]; u16 h2A; u8 p2[0x88]; Nd_hBDCC *wB4; u8 p3[0x50]; Cm_hBDCC *w108; s32 w10C; s16 h110; } Ob_hBDCC;
typedef struct { u8 p[0xC]; Ob_hBDCC *wC; u8 b10, b11; u16 h12, h14, h16, h18, h1A, h1C, h1E; s32 w20; } Tk_hBDCC;
extern void func_80097854_hBDCC(Ob_hBDCC *, s32, Es_hBDCC **, Mt_hBDCC **) asm("func_80097854");
extern s16 *func_80094558_hBDCC(Ob_hBDCC *, s16, s16 *) asm("func_80094558");
extern void func_80094654_hBDCC(Ob_hBDCC *, s16, s16 *, s16) asm("func_80094654");
extern void func_800947E8_hBDCC(Ob_hBDCC *, s16, s16 *) asm("func_800947E8");
extern void func_8009493C_hBDCC(Ob_hBDCC *, s16, s16 *, s16) asm("func_8009493C");
extern u16 D_1F800010_hBDCC asm("D_1F800010");
extern s32 func_8004208C_hBDCC(s32, s32, s32) asm("func_8004208C");
extern Tk_hBDCC *func_8009C9F4_hBDCC(Ob_hBDCC *, void *) asm("func_8009C9F4");
extern void func_8009BCD8_hBDCC() asm("func_8009BCD8");
extern u16 func_8003BEA0_hBDCC(s32) asm("func_8003BEA0");
extern void func_8009BB44_hBDCC(Tk_hBDCC *, Es_hBDCC *, Mt_hBDCC *) asm("func_8009BB44");
extern void func_8003B550_hBDCC(s32, s32 *) asm("func_8003B550");
extern void func_8003B594_hBDCC(s32) asm("func_8003B594");
extern void func_8003D504_hBDCC(void *) asm("func_8003D504");
s32 func_8009BDCC(Ob_hBDCC *o) {
    Es_hBDCC *a;
    Mt_hBDCC *b;
    s16 n;
    Cm_hBDCC *c = o->w108;
    s32 key = c->h6 | (c->h8 << 16);
    s16 *l;
    s32 r;
    Tk_hBDCC *k;

    l = 0;
    if (o->h110 >= 0) {
        func_80097854_hBDCC(o, c->h4.h, &a, &b);
    } else {
        Es_hBDCC *e = o->w0->wC;
        s16 t = o->h18 + (u16)o->h110 * (u16)o->h2A;
        s16 i = e[c->h4.h].h6;
        if (t < 0) {
            t = o->h1A + t;
        }
        l = func_80094558_hBDCC(o, i, &n);
        func_80094654_hBDCC(o, n, l, t);
        func_800947E8_hBDCC(o, n, l);
        func_8009493C_hBDCC(o, n, l, -D_1F800010_hBDCC);
        b = &o->wB4[l[0]].m24;
        a = &e[c->h4.h];
    }
    r = 0;
    while ((r = func_8004208C_hBDCC(r, 10, key)) != 0) {
        k = func_8009C9F4_hBDCC(o, func_8009BCD8_hBDCC);
        k->wC = o;
        k->b10 = c->b2;
        k->b11 = c->h4.b;
        k->h12 = func_8003BEA0_hBDCC(r);
        k->h1A = c->hA;
        k->h1C = c->hC;
        k->h1E = c->hE;
        k->h14 = c->h10;
        k->h16 = c->h12;
        k->h18 = c->h14;
        func_8009BB44_hBDCC(k, a, b);
        func_8003B550_hBDCC(r, &k->w20);
        func_8003B594_hBDCC(r);
    }
    if (l != 0) {
        func_8003D504_hBDCC(l);
    }
    return 11;
}

s32 func_8009C014(void) {
    return 8;
}

u16 *func_8009AAE0_b65(u8 *, s16) asm("func_8009AAE0");


s32 func_8009C01C(u8 *arg0) {
    u16 *temp_v0;
    s16 val;

    val = *(s16 *)(*(u8 **)(arg0 + 0x108) + 2);
    temp_v0 = func_8009AAE0_b65(arg0, val);
    *temp_v0 += 1;
    return 2;
}

u16 *func_8009AAE0_b66(u8 *, s16) asm("func_8009AAE0");


s32 func_8009C05C(u8 *arg0) {
    u16 *temp_v0;

    temp_v0 = func_8009AAE0_b66(arg0, *(s16 *)(*(u8 **)(arg0 + 0x108) + 2));
    *temp_v0 -= 1;
    return 2;
}

u16 *func_8009AAE0_b67(u8 *, s16) asm("func_8009AAE0");


s32 func_8009C09C(u8 *arg0)
{
    u16 *temp_s0;
    u8 *temp_s1;

    temp_s1 = *(u8 **)(arg0 + 0x108);
    temp_s0 = func_8009AAE0_b67(arg0, *(s16 *)(temp_s1 + 2));
    *temp_s0 += *func_8009AAE0_b67(arg0, *(s16 *)(temp_s1 + 4));
    return 3;
}

u16 *func_8009AAE0_b68(s32, s16) asm("func_8009AAE0");


s32 func_8009C100(u8 *arg0)
{
  u16 *temp_s0;
  u8 *temp_s1;
  temp_s1 = *(u8 **)(arg0 + 0x108);
  temp_s0 = func_8009AAE0_b68((s32)arg0, *(s16 *)(temp_s1 + 2));
  *temp_s0 -= *func_8009AAE0_b68((s32)arg0, *(s16 *)(temp_s1 + 4));
  return 3;
}

s16 *func_8009AAE0_b69(u8 *, s16) asm("func_8009AAE0");


s32 func_8009C164(u8 *arg0)
{
    u8 *temp_s1;
    s16 *temp_s0;
    s16 *temp_v0;

    temp_s1 = *(u8 **)(arg0 + 0x108);
    temp_s0 = func_8009AAE0_b69(arg0, *(s16 *)(temp_s1 + 2));
    temp_v0 = func_8009AAE0_b69(arg0, *(s16 *)(temp_s1 + 4));
    *temp_s0 = (s16)((s16)*temp_s0 / (s16)*temp_v0);
    return 3;
}

u16 *func_8009AAE0_b70(u8 *, s16) asm("func_8009AAE0");


s32 func_8009C1F4(u8 *arg0)
{
    u8 *temp_s1;
    u16 *temp_s0;
    u16 *temp_v0;

    temp_s1 = *(u8 **)(arg0 + 0x108);
    temp_s0 = func_8009AAE0_b70(arg0, *(s16 *)(temp_s1 + 2));
    temp_v0 = func_8009AAE0_b70(arg0, *(s16 *)(temp_s1 + 4));
    *temp_s0 *= *temp_v0;
    return 3;
}

s16 *func_8009AAE0_b0(u8 *, s32) asm("func_8009AAE0");
s32 func_8009C25C(u8 *arg0) { u8 *s = *(u8 **)(arg0 + 0x108); s16 *x = func_8009AAE0_b0(arg0, *(s16 *)(s + 2)); *x %= *func_8009AAE0_b0(arg0, *(s16 *)(s + 4)); return 3; }

u16 *func_8009AAE0_b71(s32, s16) asm("func_8009AAE0");


s32 func_8009C2EC(u8 *arg0)
{
  u8 *temp_s1;
  u16 *p1;
  u16 *p2;
  temp_s1 = *(u8 **)(arg0 + 0x108);
  p1 = func_8009AAE0_b71((s32)arg0, *((s16 *)(temp_s1 + 2)));
  p2 = func_8009AAE0_b71((s32)arg0, *((s16 *)(temp_s1 + 4)));
  *p1 &= *p2;
  return 3;
}

u16 *func_8009AAE0_b72(s32, s32) asm("func_8009AAE0");


s32 func_8009C350(u8 *arg0)
{
  u16 *temp_s0;
  u8 *temp_s1;
  temp_s1 = *((u8 **) (arg0 + 0x108));
  temp_s0 = func_8009AAE0_b72((s32) arg0, *((s16 *) (temp_s1 + 2)));
  *temp_s0 |= *func_8009AAE0_b72((s32) arg0, *((s16 *) (temp_s1 + 4)));
  return 3;
}

s16 func_80025044_b73(s32) asm("func_80025044");

s16 *func_8009AAE0_b73(u8 *, s16) asm("func_8009AAE0");


s32 func_8009C3B4(u8 *arg0) {
    s16 *temp_s0_2;
    u8 *temp_s0;

    temp_s0 = *(u8 **)(arg0 + 0x108);
    temp_s0_2 = func_8009AAE0_b73(arg0, *(s16 *)(temp_s0 + 4));
    *temp_s0_2 = func_80025044_b73(*(u16 *)(temp_s0 + 2) & 0xFFF);
    return 3;
}

s16 func_80025114_b74(s32) asm("func_80025114");

s16 *func_8009AAE0_b74(u8 *, s16) asm("func_8009AAE0");


s32 func_8009C3FC(u8 *arg0) {
    s16 *temp_s0_2;
    u8 *temp_s0;

    temp_s0 = *(u8 **)(arg0 + 0x108);
    temp_s0_2 = func_8009AAE0_b74(arg0, *(s16 *)(temp_s0 + 4));
    *temp_s0_2 = func_80025114_b74(*(u16 *)(temp_s0 + 2) & 0xFFF);
    return 3;
}

s16 func_80027684_b75(s16, s16) asm("func_80027684");

u8 *func_8009AAE0_b75(u8 *, s16) asm("func_8009AAE0");


s32 func_8009C444(u8 *arg0) {
    u8 *temp_s0;
    u8 *temp_s0_2;

    temp_s0 = *(u8 **)(arg0 + 0x108);
    temp_s0_2 = func_8009AAE0_b75(arg0, *(s16 *)(temp_s0 + 6));
    *(s16 *)temp_s0_2 = func_80027684_b75(*(s16 *)(temp_s0 + 4), *(s16 *)(temp_s0 + 2));
    return 4;
}

s16 *func_8009AAE0_b76(u8 *, s16) asm("func_8009AAE0");

s32 rand_b76() asm("rand");


s32 func_8009C48C(u8 *arg0) {
    s16 *temp_s1;
    u8 *temp_s0;

    temp_s0 = *(u8 **)(arg0 + 0x108);
    temp_s1 = func_8009AAE0_b76(arg0, *(s16 *)(temp_s0 + 4));
    *temp_s1 = (s16) (rand_b76() % (s16) *(s16 *)(temp_s0 + 2));
    return 3;
}

typedef struct { s16 vx, vy, vz, pad; } SV_hC50C;
typedef struct { s32 vx, vy, vz, pad; } V3_hC50C;
typedef struct { s16 x, y, w, h; } RECT_hC50C;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_hC50C;
typedef struct { u8 p0[0x108]; s16 *w108; } Kz_hC50C;
s16 *func_8009AAE0_hC50C(Kz_hC50C *, s32) asm("func_8009AAE0");
void func_8009AB28_hC50C(V3_hC50C *, V3_hC50C *, V3_hC50C *, s32 *) asm("func_8009AB28");
/* Script op: distance between two (x, z) points. */
s32 func_8009C50C(Kz_hC50C *k) {
    V3_hC50C a, b, d;
    s32 len;
    s16 *t = k->w108;
    s16 *p = func_8009AAE0_hC50C(k, t[1]);
    s16 *q = func_8009AAE0_hC50C(k, t[2]);
    s16 *o = func_8009AAE0_hC50C(k, t[3]);

    a.vx = p[0];
    a.vz = p[1];
    a.vy = 0;
    b.vx = q[0];
    b.vz = q[1];
    b.vy = 0;
    func_8009AB28_hC50C(&a, &b, &d, &len);
    *o = len;
    return 4;
}

s32 func_8009C5C0(void) {
    return 4;
}

s32 func_8009C5C8(void) {
    return 2;
}

s32 func_8002FE30_b77(s32 *, s32) asm("func_8002FE30");

s32 func_8009AAA4_b77(u8 *, s16) asm("func_8009AAA4");


s32 func_8009C5D0(u8 *arg0) {
    func_8002FE30_b77("%3x\n", func_8009AAA4_b77(arg0, *(s16 *)(*(u8 **)(arg0 + 0x108) + 2)));
    return 2;
}

typedef struct { s16 vx, vy, vz, pad; } SV_hC60C;
typedef struct { s32 vx, vy, vz, pad; } V3_hC60C;
typedef struct { s16 x, y, w, h; } RECT_hC60C;
typedef struct { s16 m[3][3]; s32 t[3]; } MTX_hC60C;
extern u8 D_800A32D0_hC60C[4] asm("D_800A32D0");
extern u8 D_800A32FC_hC60C[4] asm("D_800A32FC");
extern SV_hC60C D_800A32E8_hC60C asm("D_800A32E8");
extern SV_hC60C D_800A1210_hC60C asm("D_800A1210");
void func_8009C968_hC60C(void) asm("func_8009C968");
void func_80095D54_hC60C(s32, s32) asm("func_80095D54");
extern s32 D_800A32D4_hC60C asm("D_800A32D4");
extern s32 D_800A32E0_hC60C asm("D_800A32E0");
extern s32 D_800A32CC_hC60C asm("D_800A32CC");
extern s32 D_800A32D8_hC60C asm("D_800A32D8");
extern s32 D_800A32C4_hC60C asm("D_800A32C4");
extern s32 D_800A32F4_hC60C asm("D_800A32F4");
extern s32 D_800A32DC_hC60C asm("D_800A32DC");
extern s32 D_800A32F0_hC60C asm("D_800A32F0");
extern s32 D_800A125C_hC60C asm("D_800A125C");
extern s32 D_800A32F8_hC60C asm("D_800A32F8");
extern s32 D_800A1258_hC60C asm("D_800A1258");
extern u8 D_8006B479_hC60C asm("D_8006B479");
void func_8009C60C(void) {
    s32 i;
    u8 *p;

    func_8009C968_hC60C();
    i = 3;
    p = D_800A32D0_hC60C + i;
    D_800A32D4_hC60C = 0;
    D_800A32E0_hC60C = 0;
    D_800A32CC_hC60C = 1;
    D_800A32D8_hC60C = -1;
    D_800A32C4_hC60C = 0;
    D_800A32F4_hC60C = 0;
    D_800A32DC_hC60C = 0;
    D_800A32FC_hC60C[0] = D_800A32FC_hC60C[1] = D_800A32FC_hC60C[2] = D_800A32FC_hC60C[3] = 0;
    D_800A32E8_hC60C.vx = D_800A32E8_hC60C.vz = 0;
    D_800A32E8_hC60C.vy = -0xC00;
    D_800A32F0_hC60C = 0xFF;
    D_800A125C_hC60C = 0x200;
    D_800A32F8_hC60C = 0;
    D_800A1258_hC60C = 0;
    D_800A1210_hC60C.vx = 0;
    D_800A1210_hC60C.vy = 0x1000;
    D_800A1210_hC60C.vz = 0;
    for (; i >= 0; i--) {
        *p-- = 0;
    }
    if (D_8006B479_hC60C == 1) {
        func_80095D54_hC60C(0, 0xF3);
    }
}

typedef struct { s16 x, y, w, h; } Rc_hC718;
typedef struct { u32 addr : 24, len : 8; } Tg_hC718;
typedef struct { u32 tag, w4, w8; } Dr_hC718;
typedef struct { u8 p[0x18]; u8 b18; u8 p1[0x11]; s16 h2A; } Ob_hC718;
typedef struct { Ob_hC718 *w0; u8 p[0x10]; u32 w14; } Rr_hC718;
extern Dr_hC718 *D_1F800014_hC718 asm("D_1F800014");
extern u32 D_1F80000C_hC718 asm("D_1F80000C");
extern s16 D_1F800010_hC718 asm("D_1F800010");
extern Rc_hC718 D_800A1218_hC718 asm("D_800A1218");
extern Rc_hC718 D_8006B214_hC718 asm("D_8006B214");
extern u32 *D_8007EE0C_hC718 asm("D_8007EE0C");
extern u8 D_8006B479_hC718 asm("D_8006B479");
extern void func_80098BC0_hC718(void) asm("func_80098BC0");
extern void func_8009CB8C_hC718(void) asm("func_8009CB8C");
extern Rr_hC718 *func_80030934_hC718(s32) asm("func_80030934");
extern void func_80096354_hC718(Ob_hC718 *, s16) asm("func_80096354");
extern void func_8009B1A0_hC718(Ob_hC718 *) asm("func_8009B1A0");
extern void func_800B42B8_hC718(Ob_hC718 *) asm("func_800B42B8");
extern void func_80098768_hC718(Ob_hC718 *) asm("func_80098768");
void func_8009C718(void) {
    Dr_hC718 *p;
    s32 i;
    Rr_hC718 *r;
    Ob_hC718 *o;
    s16 x;

    D_800A1218_hC718 = D_8006B214_hC718;
    p = D_1F800014_hC718;
    if ((u32)(p + 1) < D_1F80000C_hC718) {
        D_1F800014_hC718 = p + 1;
        ((u8 *)p)[3] = 2;
        p->w4 = 0xE6000000;
        p->w8 = 0;
        p->tag = (p->tag & 0xFF000000) | (*D_8007EE0C_hC718 & 0xFFFFFF);
        *D_8007EE0C_hC718 = (*D_8007EE0C_hC718 & 0xFF000000) | ((u32)p & 0xFFFFFF);
    }
    if (D_8006B479_hC718 == 1) {
        func_80098BC0_hC718();
    }
    func_8009CB8C_hC718();
    i = 0;
    while ((r = func_80030934_hC718(i)) != 0) {
        o = r->w0;
        if (o != 0) {
            if (o->b18 == 0x80 && D_1F800010_hC718 == 4) {
                func_80096354_hC718(o, (s16)(o->h2A * 2));
            } else {
                func_80096354_hC718(o, D_1F800010_hC718 * o->h2A);
            }
            func_8009B1A0_hC718(o);
        }
        i++;
    }
    i = 0;
    while ((r = func_80030934_hC718(i)) != 0) {
        Ob_hC718 *q = r->w0;
        if (q != 0) {
            func_800B42B8_hC718(q);
        }
        i++;
    }
    if (D_8006B479_hC718 == 1) {
        i = 0;
        while ((r = func_80030934_hC718(i)) != 0) {
            u32 f = (r->w14 >> 12) & 1;
            Ob_hC718 *q = r->w0;
            if (f && q != 0) {
                func_80098768_hC718(q);
            }
            i++;
        }
    }
}

void func_8009C920(u8 **arg0, u8 *arg1) {
    u8 *temp_v1;

    temp_v1 = *arg0;
    *(u8 **)arg1 = temp_v1;
    *arg0 = arg1;
    *(u8 **)(arg1 + 4) = (u8 *) *(u8 **)(temp_v1 + 4);
    *(u8 **)(temp_v1 + 4) = arg1;
}

void func_8009C944(u8 *arg0) {
    u8 *temp_v0;
    u8 **temp_v1;

    temp_v1 = *(u8 ***)(arg0 + 4);
    temp_v0 = *(u8 **)arg0;
    *temp_v1 = temp_v0;
    *(u8 ***)(temp_v0 + 4) = temp_v1;
    *(u8 ***)(arg0 + 4) = NULL;
    *(u8 **)arg0 = NULL;
    *(s32 *)(arg0 + 8) = 0;
}

extern u8 D_800A12A8_b78 asm("D_800A12A8");

extern s32 D_800A32A8_b78 asm("D_800A32A8");

extern u8 *D_800A32B8_b78 asm("D_800A32B8");


void func_8009C968(void)
{
  s32 var_s0;
  u8 *var_a1;
  u8 **new_var2;
  u8 *var_s1;
  u8 **new_var;
  var_s1 = &D_800A12A8_b78;
  var_s0 = 0x7F;
  *((s32 **) ((u8 *) (&D_800A32A8_b78))) = &D_800A32A8_b78;
  *((s32 **) (((u8 *) (&D_800A32A8_b78)) + 4)) = &D_800A32A8_b78;
  *((s32 *) (((u8 *) (&D_800A32A8_b78)) + 8)) = 0;
  *((u8 **) ((u8 *) (&D_800A32B8_b78))) = (u8 *) (&D_800A32B8_b78);
  *((u8 ***) (((u8 *) (&D_800A32B8_b78)) + 4)) = &D_800A32B8_b78;
  *((s32 *) (((u8 *) (&D_800A32B8_b78)) + 8)) = 0;
  var_a1 = &D_800A12A8_b78;
  do
  {
    var_a1 = var_s1;
    var_s1 += 0x40;
    do
    {
      new_var2 = &D_800A32B8_b78;
      new_var = *((u8 ***) (((u8 *) new_var2) + 4));
      var_s0 -= 1;
    }
    while (0);
    func_8009C920(new_var, var_a1);
    var_a1 = var_s1;
  }
  while (var_s0 != (-1));
}

extern u8 **D_800A32AC_b79 asm("D_800A32AC");

extern u8 *D_800A32B8_b79 asm("D_800A32B8");

void func_80029DD8_b79(u8 *) asm("func_80029DD8");
 /* assume varargs/old-style */

u8 *func_8009C9F4(u8 *parent, u8 *fn)
{
    u8 *temp_s0;

    temp_s0 = D_800A32B8_b79;
    if (temp_s0 == &D_800A32B8_b79) {
        func_80029DD8_b79("Kz_porcCreate()\n  \x8B\xF3\x82\xA2\x82\xC4\x82\xE9\x83\x81\x83\x82\x83\x8A\x82\xAA\x82\xC8\x82\xA2\x82\xC5\x82\xB7\x81""B\n");
        return 0;
    }
    func_8009C944(temp_s0);
    func_8009C920(D_800A32AC_b79, temp_s0);
    *(u8 **)(temp_s0 + 8) = fn;
    return temp_s0;
}

extern s32 D_800A32BC;

void func_8009CA60(u8 *task) {
    func_8009C944(task);
    func_8009C920((u8 **)D_800A32BC, task);
    *(s32 *)(task + 8) = 0;
}

extern u8 *D_800A32A8_b80 asm("D_800A32A8");


void func_8009CA98(void) {
    u8 *temp_s0;
    u8 *var_a0;

    var_a0 = D_800A32A8_b80;
    if (var_a0 != &D_800A32A8_b80) {
        do {
            temp_s0 = *(u8 **)var_a0;
            if (*(s32 *)(var_a0 + 8) != 0) {
                func_8009CA60(var_a0);
            }
            var_a0 = temp_s0;
        } while (var_a0 != &D_800A32A8_b80);
    }
}

typedef struct SNode {
    struct SNode *next;
    s32 pad4;
    s32 key;
} SNode;

extern SNode D_800A32A8_node_b81 asm("D_800A32A8");

SNode *func_8009CAF4(s32 arg0)
{
    SNode *node;
    s32 key;
    SNode *next;
    node = D_800A32A8_node_b81.next;
    while (node != &D_800A32A8_node_b81) {
        key = node->key;
        next = node->next;
        if (key == arg0) {
            return node;
        }
        node = next;
    }
    return 0;
}

extern u8 D_800A32A8_b82 asm("D_800A32A8");


u8 *func_8009CB34(u8 *prev, u8 *fn) {
    u8 *p;
    u8 *n;
    s32 f;

    if (prev == 0) {
        p = &D_800A32A8_b82;
    } else {
        p = prev;
    }
    p = *(u8 **)p;
    while (p != &D_800A32A8_b82) {
        f = *(s32 *)(p + 8);
        n = *(u8 **)p;
        if (f == fn) {
            return p;
        }
        p = n;
    }
    return 0;
}

extern u8 *D_800A32A8_b83 asm("D_800A32A8");

extern s32 D_800A32C8_b83 asm("D_800A32C8");


void func_8009CB8C(void) {
    s32 (*temp_v0)(u8 *);
    u8 *temp_s0;
    u8 *var_a0;

    var_a0 = D_800A32A8_b83;
    D_800A32C8_b83 = 0;
    if (var_a0 != &D_800A32A8_b83) {
        do {
            D_800A32C8_b83 += 1;
            temp_v0 = *(s32 (**)(u8 *))(var_a0 + 8);
            temp_s0 = *(u8 **)var_a0;
            if (temp_v0 != NULL) {
                temp_v0(var_a0);
            }
            var_a0 = temp_s0;
        } while (var_a0 != &D_800A32A8_b83);
    }
}

#define gte_SetRotMatrix_hCC0C(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")
#define gte_SetTransMatrix_hCC0C(r0) __asm__ volatile ("lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" : : "r"(r0) : "$12", "$13", "$14")
typedef struct { s32 w0; u8 p0[0x7A]; u16 h7E; } Kz_hCC0C;
typedef struct { s16 x, y, z, w; } Sv_hCC0C;
typedef struct { s32 x, y, z, w; } V4_hCC0C;
extern s32 D_800A123C_hCC0C asm("D_800A123C");
extern s32 D_800A126C_hCC0C asm("D_800A126C");
extern s32 D_800A1270_hCC0C asm("D_800A1270");
extern s32 D_800A1240_hCC0C asm("D_800A1240");
extern s32 D_800A1224_hCC0C asm("D_800A1224");
extern s32 D_800A122C_hCC0C asm("D_800A122C");
extern void func_8009789C_hCC0C(Kz_hCC0C *, s32, V4_hCC0C *) asm("func_8009789C");
extern void func_80021C38_hCC0C(Sv_hCC0C *, s32) asm("func_80021C38");
extern s32 func_8009580C_hCC0C(s32) asm("func_8009580C");
extern void func_80020E94_hCC0C(Kz_hCC0C *, s32, s32) asm("func_80020E94");
extern void func_80098BFC_hCC0C(Kz_hCC0C *, s32 *) asm("func_80098BFC");
extern void func_80097918_hCC0C(Kz_hCC0C *, void *, void *) asm("func_80097918");
extern void *D_800A1274_hCC0C asm("D_800A1274");
extern void func_8009CDDC_hCC0C(Kz_hCC0C *, s32) asm("func_8009CDDC");
extern void func_800AB82C_hCC0C(Kz_hCC0C *, s32) asm("func_800AB82C");

void func_8009CC0C(Kz_hCC0C *k, s32 ot) {
    V4_hCC0C v;
    Sv_hCC0C s;
    s32 i, n;
    u8 f;

    D_800A1270_hCC0C = D_800A126C_hCC0C = D_800A123C_hCC0C;
    D_800A122C_hCC0C = D_800A1224_hCC0C = D_800A1240_hCC0C;
    if (!(k->h7E & 1)) {
        if (k->h7E & 0x160) {
        func_8009789C_hCC0C(k, 9, &v);
        s.x = v.x;
        s.y = v.y;
        s.z = v.z;
        func_80021C38_hCC0C(&s, 0);
        }
        if (k->h7E & 0x160) {
            func_80020E94_hCC0C(k, D_800A1270_hCC0C, D_800A122C_hCC0C);
        } else {
            n = func_8009580C_hCC0C(k->w0);
            for (i = 0, f = 0; i < n; i++) {
                f |= ((u8 *)k)[i * 4 + 0x37];
            }
            if (f & 0x60) {
                func_80020E94_hCC0C(k, D_800A1270_hCC0C, D_800A122C_hCC0C);
            } else {
                func_80098BFC_hCC0C(k, &D_800A1270_hCC0C);
            }
        }
        func_80097918_hCC0C(k, (u8 *)k + 0x1E4, (u8 *)k + 0x1EC);
        gte_SetRotMatrix_hCC0C(D_800A1274_hCC0C);
        gte_SetTransMatrix_hCC0C(D_800A1274_hCC0C);
        func_8009CDDC_hCC0C(k, ot);
        if (k->h7E & 0x200) {
            func_800AB82C_hCC0C(k, ot);
        }
    }
}

typedef struct { u8 r, g, b, cd; } Cv_hCDDC;
typedef struct { s32 **w0; u8 p0[0x28]; u8 b2C, b2D, b2E, b2F; u8 p1[4]; Cv_hCDDC c34[16]; u16 h74; u8 p2[8]; u16 h7E; } Mo_hCDDC;
extern void func_8009583C_hCDDC(Mo_hCDDC *, s32, s32 **) asm("func_8009583C");
extern Cv_hCDDC D_800A1244_hCDDC asm("D_800A1244");
extern u16 D_800A1228_hCDDC asm("D_800A1228");
extern u32 D_1F800014_hCDDC asm("D_1F800014");
extern u32 D_1F80000C_hCDDC asm("D_1F80000C");
extern void func_800205B0_hCDDC(Mo_hCDDC *, s32, s32, s32) asm("func_800205B0");
extern void func_8009D35C_hCDDC(Mo_hCDDC *, s32, s32, s32) asm("func_8009D35C");
extern void func_8009D0EC_hCDDC(Mo_hCDDC *, s32, s32, s32) asm("func_8009D0EC");
extern void func_8002096C_hCDDC(Mo_hCDDC *, s32, s32, s32) asm("func_8002096C");
extern void func_8009D8DC_hCDDC(Mo_hCDDC *, s32, s32, s32) asm("func_8009D8DC");
extern void func_8009D5F0_hCDDC(Mo_hCDDC *, s32, s32, s32) asm("func_8009D5F0");
void func_8009CDDC(Mo_hCDDC *o, s32 ot) {
    Cv_hCDDC c;
    s32 *p;
    s32 i, n, w, a, k;

    for (i = *o->w0[1] - 1; i >= 0; i--) {
        func_8009583C_hCDDC(o, i, &p);
        n = *p++;
        c = o->c34[i];
        D_800A1244_hCDDC.r = o->b2C * c.r / 128;
        D_800A1244_hCDDC.g = o->b2D * c.g / 128;
        D_800A1244_hCDDC.b = o->b2E * c.b / 128;
        D_800A1244_hCDDC.cd = (c.cd | o->h7E) & 2;
        if (o->h7E & 2) {
            D_800A1228_hCDDC = o->h74;
        } else {
            D_800A1228_hCDDC = (o->h74 & 0xFF9F) | ((c.cd & 0xC) << 3);
        }
        if ((c.cd & 1) == 0) {
            do {
                w = *p++;
                a = *p++;
                k = w >> 16;
                w &= 0xFFFF;
                D_800A1244_hCDDC.cd = (c.cd | o->h7E) & 2;
                switch (w) {
                case 0x24:
                    if ((o->h7E & 0x160) || (c.cd & 0x60)) {
                        D_800A1244_hCDDC.cd = c.cd;
                        func_800205B0_hCDDC(o, a, k, ot);
                    } else if (D_1F800014_hCDDC + k * 32 < D_1F80000C_hCDDC) {
                        if (c.cd & 0x10) {
                            func_8009D35C_hCDDC(o, a, k, ot);
                        } else {
                            func_8009D0EC_hCDDC(o, a, k, ot);
                        }
                    }
                    break;
                case 0x2C:
                    if ((o->h7E & 0x160) || (c.cd & 0x60)) {
                        D_800A1244_hCDDC.cd = c.cd;
                        func_8002096C_hCDDC(o, a, k, ot);
                    } else if (D_1F800014_hCDDC + k * 40 < D_1F80000C_hCDDC) {
                        if (c.cd & 0x10) {
                            func_8009D8DC_hCDDC(o, a, k, ot);
                        } else {
                            func_8009D5F0_hCDDC(o, a, k, ot);
                        }
                    }
                    break;
                }
            } while (--n != 0);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_8009D0EC);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_8009D35C);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_8009D5F0);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_8009D8DC);

typedef struct { u8 pad[0x7E]; u16 flags; u8 pad2[0x1E4 - 0x80]; u8 a[8]; u8 b[4]; } Act_hDC00;
extern s32 *D_800A1274_hDC00[1] asm("D_800A1274");
#define gte_SetRotMatrix_hDC00(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")
#define gte_SetTransMatrix_hDC00(r0) __asm__ volatile ("lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" : : "r"(r0) : "$12", "$13", "$14")
extern s32 D_800A1270_hDC00 asm("D_800A1270");
extern s32 D_800A123C_hDC00 asm("D_800A123C");
extern s32 D_800A126C_hDC00 asm("D_800A126C");
void func_80098BFC_hDC00() asm("func_80098BFC");
void func_80097918_hDC00() asm("func_80097918");
void func_8009DCE4_hDC00() asm("func_8009DCE4");
void func_800AB82C_hDC00() asm("func_800AB82C");
/* Set up an actor's matrices and draw it, with its extra pass when flagged. */
void func_8009DC00(Act_hDC00 *a, s32 arg) {
    if (!(a->flags & 1)) {
        D_800A1270_hDC00 = D_800A126C_hDC00 = D_800A123C_hDC00;
        func_80098BFC_hDC00(a, &D_800A1270_hDC00);
        func_80097918_hDC00(a, a->a, a->b);
        gte_SetRotMatrix_hDC00(D_800A1274_hDC00[0]);
        gte_SetTransMatrix_hDC00(D_800A1274_hDC00[0]);
        func_8009DCE4_hDC00(a, arg);
        if (a->flags & 0x200) {
            func_800AB82C_hDC00(a, arg);
        }
    }
}

typedef struct { u8 r, g, b, c; } Cl_hDCE4;
typedef struct { s32 w0; s32 *w4; } Md_hDCE4;
typedef struct { Md_hDCE4 *w0; u8 p[0x28]; u8 b2C, b2D, b2E, b2F; s32 w30; Cl_hDCE4 c34[16]; u16 h74, h76, h78, h7A, h7C, h7E; } Mo_hDCE4;
typedef struct { u8 p[0xC]; u32 wC, w10, w14; } Sc1_hDCE4;
extern u32 D_1F800014_hDCE4 asm("D_1F800014");
extern u32 D_1F80000C_hDCE4 asm("D_1F80000C");
extern void func_8009583C_hDCE4(Mo_hDCE4 *, s32, s32 **) asm("func_8009583C");
extern Cl_hDCE4 D_800A1244_hDCE4 asm("D_800A1244");
extern u16 D_800A1228_hDCE4 asm("D_800A1228");
extern void func_8009E204_hDCE4(Mo_hDCE4 *, s32, s32, s32) asm("func_8009E204");
extern void func_8009DF94_hDCE4(Mo_hDCE4 *, s32, s32, s32) asm("func_8009DF94");
extern void func_8009E784_hDCE4(Mo_hDCE4 *, s32, s32, s32) asm("func_8009E784");
extern void func_8009E498_hDCE4(Mo_hDCE4 *, s32, s32, s32) asm("func_8009E498");
void func_8009DCE4(Mo_hDCE4 *o, s32 ot) {
    Cl_hDCE4 c;
    s32 pad[1];
    s32 *p;
    s32 i, n;

    for (i = *o->w0->w4 - 1; i >= 0; i--) {
        func_8009583C_hDCE4(o, i, &p);
        n = *p++;
        c = o->c34[i];
        D_800A1244_hDCE4.r = o->b2C * c.r / 128;
        D_800A1244_hDCE4.g = o->b2D * c.g / 128;
        D_800A1244_hDCE4.b = o->b2E * c.b / 128;
        D_800A1244_hDCE4.c = (c.c | o->h7E) & 2;
        if (o->h7E & 2) {
            D_800A1228_hDCE4 = o->h74;
        } else {
            D_800A1228_hDCE4 = (o->h74 & 0xFF9F) | ((c.c & 0xC) << 3);
        }
        if (!(c.c & 1)) {
            do {
                s32 w = *p++;
                s32 q = *p++;
                s32 k = w >> 16;
                switch (w & 0xFFFF) {
                case 0x24:
                    if (D_1F800014_hDCE4 + k * 32 < D_1F80000C_hDCE4) {
                        if (c.c & 0x10) {
                            func_8009E204_hDCE4(o, q, k, ot);
                        } else {
                            func_8009DF94_hDCE4(o, q, k, ot);
                        }
                    }
                    break;
                case 0x2C:
                    if (D_1F800014_hDCE4 + k * 40 < D_1F80000C_hDCE4) {
                        if (c.c & 0x10) {
                            func_8009E784_hDCE4(o, q, k, ot);
                        } else {
                            func_8009E498_hDCE4(o, q, k, ot);
                        }
                    }
                    break;
                }
            } while (--n != 0);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_8009DF94);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_8009E204);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_8009E498);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_8009E784);

typedef struct { u8 pad[0x7E]; u16 flags; u8 pad2[0x1E4 - 0x80]; u8 a[8]; u8 b[4]; } Act_hDC00_hEAA8;
extern s32 *D_800A1274_hEAA8[1] asm("D_800A1274");
#define gte_SetRotMatrix_hDC00_hEAA8(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")
#define gte_SetTransMatrix_hDC00_hEAA8(r0) __asm__ volatile ("lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" : : "r"(r0) : "$12", "$13", "$14")
extern s32 D_800A1270_hEAA8 asm("D_800A1270");
extern s32 D_800A123C_hEAA8 asm("D_800A123C");
extern s32 D_800A126C_hEAA8 asm("D_800A126C");
void func_80098BFC_hEAA8() asm("func_80098BFC");
void func_80097918_hEAA8() asm("func_80097918");
void func_8009EB8C_hEAA8() asm("func_8009EB8C");
void func_800AB82C_hEAA8() asm("func_800AB82C");
/* Set up an actor's matrices and draw it, with its extra pass when flagged. */
void func_8009EAA8(Act_hDC00_hEAA8 *a, s32 arg) {
    if (!(a->flags & 1)) {
        D_800A1270_hEAA8 = D_800A126C_hEAA8 = D_800A123C_hEAA8;
        func_80098BFC_hEAA8(a, &D_800A1270_hEAA8);
        func_80097918_hEAA8(a, a->a, a->b);
        gte_SetRotMatrix_hDC00_hEAA8(D_800A1274_hEAA8[0]);
        gte_SetTransMatrix_hDC00_hEAA8(D_800A1274_hEAA8[0]);
        func_8009EB8C_hEAA8(a, arg);
        if (a->flags & 0x200) {
            func_800AB82C_hEAA8(a, arg);
        }
    }
}

typedef struct { u8 r, g, b, c; } Cl_hEB8C;
typedef struct { s32 *w0, *w4; } Hd_hEB8C;
typedef struct { Hd_hEB8C *w0; u8 p[0x28]; u8 b2C, b2D, b2E, b2F; u8 p1[4]; Cl_hEB8C c34[16]; u16 h74; } Ob_hEB8C;
extern void func_8009583C_hEB8C(Ob_hEB8C *, s32, s32 **) asm("func_8009583C");
extern Cl_hEB8C D_800A1244_hEB8C asm("D_800A1244");
extern u16 D_800A1228_hEB8C asm("D_800A1228");
extern u32 D_1F800014_hEB8C asm("D_1F800014");
extern u32 D_1F80000C_hEB8C asm("D_1F80000C");
extern void func_8009F0D0_hEB8C(Ob_hEB8C *, s32, s32, s32) asm("func_8009F0D0");
extern void func_8009EDF8_hEB8C(Ob_hEB8C *, s32, s32, s32) asm("func_8009EDF8");
extern void func_8009F72C_hEB8C(Ob_hEB8C *, s32, s32, s32) asm("func_8009F72C");
extern void func_8009F3D0_hEB8C(Ob_hEB8C *, s32, s32, s32) asm("func_8009F3D0");
void func_8009EB8C(Ob_hEB8C *o, s32 a) {
    Cl_hEB8C c;
    s32 *p;
    s32 i, n;

    for (i = *o->w0->w4 - 1; i >= 0; i--) {
        func_8009583C_hEB8C(o, i, &p);
        n = *p++;
        c = o->c34[i];
        D_800A1244_hEB8C.r = o->b2C * c.r / 128;
        D_800A1244_hEB8C.g = o->b2D * c.g / 128;
        D_800A1244_hEB8C.b = o->b2E * c.b / 128;
        D_800A1244_hEB8C.c = 2;
        D_800A1228_hEB8C = o->h74 & 0xFF9F;
        if (!(c.c & 1)) {
            do {
                s32 t = *p++;
                s32 q = *p++;
                s32 k = t >> 16;
                switch (t & 0xFFFF) {
                case 0x24:
                    if (D_1F800014_hEB8C + k * 64 < D_1F80000C_hEB8C) {
                        if (c.c & 0x10) {
                            func_8009F0D0_hEB8C(o, q, k, a);
                        } else {
                            func_8009EDF8_hEB8C(o, q, k, a);
                        }
                    }
                    break;
                case 0x2C:
                    if (D_1F800014_hEB8C + k * 80 < D_1F80000C_hEB8C) {
                        if (c.c & 0x10) {
                            func_8009F72C_hEB8C(o, q, k, a);
                        } else {
                            func_8009F3D0_hEB8C(o, q, k, a);
                        }
                    }
                    break;
                }
            } while (--n != 0);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_8009EDF8);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_8009F0D0);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_8009F3D0);

INCLUDE_ASM("asm/nonmatchings/blob_8008EBEC", func_8009F72C);

typedef struct { u32 w; s32 p; } En_hFAC0;
typedef struct { s32 *w0; u8 p[0x16]; u16 h1A; } Md_hFAC0;
extern u8 *D_1F800014_hFAC0 asm("D_1F800014");
extern u8 *D_1F80000C_hFAC0 asm("D_1F80000C");
extern s32 D_800A3300_hFAC0 asm("D_800A3300");
extern void func_8009FCE4_hFAC0(Md_hFAC0 *, En_hFAC0 *, s32 *) asm("func_8009FCE4");
extern void func_800A0434_hFAC0(Md_hFAC0 *, En_hFAC0 *, s32 *) asm("func_800A0434");
extern void func_8009FF34_hFAC0(Md_hFAC0 *, En_hFAC0 *, s32 *) asm("func_8009FF34");
extern void func_800A076C_hFAC0(Md_hFAC0 *, En_hFAC0 *, s32 *) asm("func_800A076C");
extern void func_800A01AC_hFAC0(Md_hFAC0 *, En_hFAC0 *, s32 *) asm("func_800A01AC");
extern void func_800A0AD8_hFAC0(Md_hFAC0 *, En_hFAC0 *, s32 *) asm("func_800A0AD8");
/* Draw a model: each entry is a primitive type and a count. */
void func_8009FAC0(Md_hFAC0 *m, s32 *ot) {
    En_hFAC0 *e;
    s32 n;
    u32 k;

    D_800A3300_hFAC0 = 0;
    if (m->h1A & 1) {
        return;
    }
    e = (En_hFAC0 *)m->w0;
    n = *(s32 *)e;
    e = (En_hFAC0 *)((s32 *)e + 1);
    while (--n != -1) {
        k = e->w >> 16;
        switch (e->w & 0x3C) {
        case 0x20:
            if (D_1F800014_hFAC0 + k * 20 < D_1F80000C_hFAC0) {
                func_8009FCE4_hFAC0(m, e, ot);
            }
            break;
        case 0x28:
            if (D_1F800014_hFAC0 + k * 24 < D_1F80000C_hFAC0) {
                func_800A0434_hFAC0(m, e, ot);
            }
            break;
        case 0x24:
            if (D_1F800014_hFAC0 + k * 32 < D_1F80000C_hFAC0) {
                func_8009FF34_hFAC0(m, e, ot);
            }
            break;
        case 0x2c:
            if (D_1F800014_hFAC0 + k * 40 < D_1F80000C_hFAC0) {
                func_800A076C_hFAC0(m, e, ot);
            }
            break;
        case 0x34:
            if (D_1F800014_hFAC0 + k * 40 < D_1F80000C_hFAC0) {
                func_800A01AC_hFAC0(m, e, ot);
            }
            break;
        case 0x3c:
            if (D_1F800014_hFAC0 + k * 52 < D_1F80000C_hFAC0) {
                func_800A0AD8_hFAC0(m, e, ot);
            }
            break;
        }
        e++;
    }
}

#define gte_ldv3_hFCE4(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_hFCE4() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_hFCE4(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_hFCE4() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_hFCE4(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_ldrgb_hFCE4(r0) __asm__ volatile ("lwc2 $6, 0(%0)" : : "r"(r0))
#define gte_ncct_hFCE4() __asm__ volatile ("nop; nop; ncct")
#define gte_strgb3_hFCE4(r0, r1, r2) __asm__ volatile ("swc2 $20, 0(%0); swc2 $21, 0(%1); swc2 $22, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_stsxy3_hFCE4(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_avsz3_hFCE4() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_hFCE4(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_hFCE4;
extern u8 *D_1F800014_hFCE4 asm("D_1F800014");
extern u8 *D_1F80000C_hFCE4 asm("D_1F80000C");
extern s16 D_801F4288_hFCE4 asm("D_801F4288");
extern s32 D_800A1204_hFCE4 asm("D_800A1204");
extern void *D_800A1274_hFCE4 asm("D_800A1274");
extern s32 D_800A3300_hFCE4 asm("D_800A3300");
extern void AddPrim_hFCE4(s32 *, void *) asm("AddPrim");
extern void SetRotMatrix_hFCE4(void *) asm("SetRotMatrix");
extern void SetTransMatrix_hFCE4(void *) asm("SetTransMatrix");
#define addprim_hFCE4(ot, p, len) __asm__ volatile ("lw $12, 0(%0); lui $13, " #len "; or $12, $12, $13; lui $13, 0xFF; ori $13, $13, 0xFFFF; and $13, %1, $13; sw $13, 0(%0); sw $12, 0(%1)" : : "r"(ot), "r"(p) : "$12", "$13", "memory")
typedef struct { u8 r, g, b, c; } Col_hFCE4;
typedef struct { Col_hFCE4 c; u32 i01; u16 i2, p; } Fc_hFCE4;
typedef struct { u32 tag; Col_hFCE4 c0; s32 x0; Col_hFCE4 c1; s32 x1; Col_hFCE4 c2; s32 x2; } Pk_hFCE4;
typedef struct { s32 w0; Sv_hFCE4 *w4, *w8; } Hd_hFCE4;
typedef struct { u16 h0, h2; Fc_hFCE4 *w4; } Md_hFCE4;
void func_8009FCE4(Hd_hFCE4 *h, Md_hFCE4 *m, s32 *ot) {
    Sv_hFCE4 n0, n1, n2;
    s32 flg, opz, otz;
    s32 n = m->h2;
    Fc_hFCE4 *f = m->w4;
    Sv_hFCE4 *vt = h->w4;
    Sv_hFCE4 *nm = h->w8;
    s32 i0, i1, i2;
    Pk_hFCE4 *p;

    for (n = n - 1; n != -1; f++, D_800A3300_hFCE4++, n--) {
        i1 = f->i01 >> 16;
        i0 = f->i01 & 0xFFFF;
        i2 = f->i2;
        gte_ldv3_hFCE4(&vt[i0], &vt[i1], &vt[i2]);
        gte_rtpt_hFCE4();
        gte_stflg_hFCE4(&flg);
        gte_nclip_hFCE4();
        gte_stopz_hFCE4(&opz);
        if (opz <= 0) continue;
        if (flg < 0) continue;
        n0.x = -nm[i0].x;
        n0.y = -nm[i0].y;
        n0.z = -nm[i0].z;
        n1.x = -nm[i1].x;
        n1.y = -nm[i1].y;
        n1.z = -nm[i1].z;
        n2.x = -nm[i2].x;
        n2.y = -nm[i2].y;
        n2.z = -nm[i2].z;
        p = (Pk_hFCE4 *)D_1F800014_hFCE4;
        D_1F800014_hFCE4 = (u8 *)(p + 1);
        gte_ldv3_hFCE4(&n0, &n1, &n2);
        gte_ldrgb_hFCE4(&f->c);
        gte_ncct_hFCE4();
        gte_strgb3_hFCE4(&p->c0, &p->c1, &p->c2);
        p->c0.c = f->c.c | 0x30;
        gte_stsxy3_hFCE4(&p->x0, &p->x1, &p->x2);
        gte_avsz3_hFCE4();
        gte_stotz_hFCE4(&otz);
        otz >>= D_800A1204_hFCE4;
        addprim_hFCE4(&ot[otz], p, 0x600);
    }
}

#define gte_ldv3_hFF34(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_hFF34() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_hFF34(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_hFF34() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_hFF34(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_ldrgb_hFF34(r0) __asm__ volatile ("lwc2 $6, 0(%0)" : : "r"(r0))
#define gte_ncct_hFF34() __asm__ volatile ("nop; nop; ncct")
#define gte_strgb3_hFF34(r0, r1, r2) __asm__ volatile ("swc2 $20, 0(%0); swc2 $21, 0(%1); swc2 $22, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_stsxy3_hFF34(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_avsz3_hFF34() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_hFF34(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_hFF34;
extern u8 *D_1F800014_hFF34 asm("D_1F800014");
extern u8 *D_1F80000C_hFF34 asm("D_1F80000C");
extern s16 D_801F4288_hFF34 asm("D_801F4288");
extern s32 D_800A1204_hFF34 asm("D_800A1204");
extern void *D_800A1274_hFF34 asm("D_800A1274");
extern s32 D_800A3300_hFF34 asm("D_800A3300");
extern void AddPrim_hFF34(s32 *, void *) asm("AddPrim");
extern void SetRotMatrix_hFF34(void *) asm("SetRotMatrix");
extern void SetTransMatrix_hFF34(void *) asm("SetTransMatrix");
#define addprim_hFF34(ot, p, len) __asm__ volatile ("lw $12, 0(%0); lui $13, " #len "; or $12, $12, $13; lui $13, 0xFF; ori $13, $13, 0xFFFF; and $13, %1, $13; sw $13, 0(%0); sw $12, 0(%1)" : : "r"(ot), "r"(p) : "$12", "$13", "memory")
typedef struct { u8 r, g, b, c; } Col_hFF34;
typedef struct { Col_hFF34 c; u32 uv0, uv1; u16 uv2, i2; u32 i01; } Fc_hFF34;
typedef struct { u32 tag; Col_hFF34 c0; s32 x0; u32 uv0; Col_hFF34 c1; s32 x1; u32 uv1; Col_hFF34 c2; s32 x2; u16 uv2, p2; } Pk_hFF34;
typedef struct { s32 w0; Sv_hFF34 *w4, *w8; } Hd_hFF34;
typedef struct { u16 h0, h2; Fc_hFF34 *w4; } Md_hFF34;
void func_8009FF34(Hd_hFF34 *h, Md_hFF34 *m, s32 *ot) {
    Sv_hFF34 n0, n1, n2;
    s32 flg, opz, otz;
    s32 n = m->h2;
    Fc_hFF34 *f = m->w4;
    Sv_hFF34 *vt = h->w4;
    Sv_hFF34 *nm = h->w8;
    s32 i0, i1, i2;
    Pk_hFF34 *p;

    for (n = n - 1; n != -1; f++, D_800A3300_hFF34++, n--) {
        i1 = f->i01 >> 16;
        i0 = f->i01 & 0xFFFF;
        i2 = f->i2;
        gte_ldv3_hFF34(&vt[i0], &vt[i1], &vt[i2]);
        gte_rtpt_hFF34();
        gte_stflg_hFF34(&flg);
        gte_nclip_hFF34();
        gte_stopz_hFF34(&opz);
        if (opz <= 0) continue;
        if (flg < 0) continue;
        n0.x = -nm[i0].x;
        n0.y = -nm[i0].y;
        n0.z = -nm[i0].z;
        n1.x = -nm[i1].x;
        n1.y = -nm[i1].y;
        n1.z = -nm[i1].z;
        n2.x = -nm[i2].x;
        n2.y = -nm[i2].y;
        n2.z = -nm[i2].z;
        p = (Pk_hFF34 *)D_1F800014_hFF34;
        D_1F800014_hFF34 = (u8 *)(p + 1);
        gte_ldv3_hFF34(&n0, &n1, &n2);
        gte_ldrgb_hFF34(&f->c);
        gte_ncct_hFF34();
        gte_strgb3_hFF34(&p->c0, &p->c1, &p->c2);
        gte_stsxy3_hFF34(&p->x0, &p->x1, &p->x2);
        gte_avsz3_hFF34();
        p->c0.c = f->c.c | 0x34;
        p->uv0 = f->uv0;
        p->uv1 = f->uv1;
        p->uv2 = f->uv2;
        gte_stotz_hFF34(&otz);
        otz >>= D_800A1204_hFF34;
        addprim_hFF34(&ot[otz], p, 0x900);
    }
}

#define gte_ldv3_h01AC(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h01AC() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h01AC(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_h01AC() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h01AC(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_ldv0_h01AC(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_ldrgb_h01AC(r0) __asm__ volatile ("lwc2 $6, 0(%0)" : : "r"(r0))
#define gte_nccs_h01AC() __asm__ volatile ("nop; nop; nccs")
#define gte_strgb_h01AC(r0) __asm__ volatile ("swc2 $22, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_h01AC(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_avsz3_h01AC() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h01AC(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h01AC;
extern u8 *D_1F800014_h01AC asm("D_1F800014");
extern u8 *D_1F80000C_h01AC asm("D_1F80000C");
extern s16 D_801F4288_h01AC asm("D_801F4288");
extern s32 D_800A1204_h01AC asm("D_800A1204");
extern void *D_800A1274_h01AC asm("D_800A1274");
extern s32 D_800A3300_h01AC asm("D_800A3300");
extern void AddPrim_h01AC(s32 *, void *) asm("AddPrim");
extern void SetRotMatrix_h01AC(void *) asm("SetRotMatrix");
extern void SetTransMatrix_h01AC(void *) asm("SetTransMatrix");
#define addprim_h01AC(ot, p, len) __asm__ volatile ("lw $12, 0(%0); lui $13, " #len "; or $12, $12, $13; lui $13, 0xFF; ori $13, $13, 0xFFFF; and $13, %1, $13; sw $13, 0(%0); sw $12, 0(%1)" : : "r"(ot), "r"(p) : "$12", "$13", "memory")
typedef struct { u8 r, g, b, c; } Col_h01AC;
typedef struct { Col_h01AC c[3]; u32 uv0, uv1; u16 uv2, i2; u32 i01; } Fc_h01AC;
typedef struct { u32 tag; Col_h01AC c0; s32 x0; u32 uv0; Col_h01AC c1; s32 x1; u32 uv1; Col_h01AC c2; s32 x2; u16 uv2, p2; } Pk_h01AC;
typedef struct { s32 w0; Sv_h01AC *w4, *w8; } Hd_h01AC;
typedef struct { u16 h0, h2; Fc_h01AC *w4; } Md_h01AC;
void func_800A01AC(Hd_h01AC *h, Md_h01AC *m, s32 *ot) {
    Sv_h01AC n0, n1, n2;
    s32 flg, opz, otz;
    s32 n = m->h2;
    Fc_h01AC *f = m->w4;
    Sv_h01AC *vt = h->w4;
    Sv_h01AC *nm = h->w8;
    s32 i0, i1, i2;
    Pk_h01AC *p;

    for (n = n - 1; n != -1; f++, D_800A3300_h01AC++, n--) {
        i1 = f->i01 >> 16;
        i0 = f->i01 & 0xFFFF;
        i2 = f->i2;
        gte_ldv3_h01AC(&vt[i0], &vt[i1], &vt[i2]);
        gte_rtpt_h01AC();
        gte_stflg_h01AC(&flg);
        gte_nclip_h01AC();
        gte_stopz_h01AC(&opz);
        if (opz <= 0) continue;
        if (flg < 0) continue;
        n0.x = -nm[i0].x;
        n0.y = -nm[i0].y;
        n0.z = -nm[i0].z;
        n1.x = -nm[i1].x;
        n1.y = -nm[i1].y;
        n1.z = -nm[i1].z;
        n2.x = -nm[i2].x;
        n2.y = -nm[i2].y;
        n2.z = -nm[i2].z;
        p = (Pk_h01AC *)D_1F800014_h01AC;
        D_1F800014_h01AC = (u8 *)(p + 1);
        gte_ldv0_h01AC(&n0);
        gte_ldrgb_h01AC(&f->c[0]);
        gte_nccs_h01AC();
        gte_strgb_h01AC(&p->c0);
        gte_ldv0_h01AC(&n1);
        gte_ldrgb_h01AC(&f->c[1]);
        gte_nccs_h01AC();
        gte_strgb_h01AC(&p->c1);
        gte_ldv0_h01AC(&n2);
        gte_ldrgb_h01AC(&f->c[2]);
        gte_nccs_h01AC();
        gte_strgb_h01AC(&p->c2);
        gte_stsxy3_h01AC(&p->x0, &p->x1, &p->x2);
        gte_avsz3_h01AC();
        p->uv0 = f->uv0;
        p->uv1 = f->uv1;
        p->uv2 = f->uv2;
        gte_stotz_h01AC(&otz);
        otz >>= D_800A1204_h01AC;
        addprim_h01AC(&ot[otz], p, 0x900);
    }
}

#define gte_ldv3_h0434(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h0434() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h0434(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_h0434() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h0434(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy0_h0434(r0) __asm__ volatile ("swc2 $12, 0(%0)" : : "r"(r0) : "memory")
#define gte_ldv0_h0434(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h0434() __asm__ volatile ("nop; nop; rtps")
#define gte_ldrgb_h0434(r0) __asm__ volatile ("lwc2 $6, 0(%0)" : : "r"(r0))
#define gte_ncct_h0434() __asm__ volatile ("nop; nop; ncct")
#define gte_strgb3_h0434(r0, r1, r2) __asm__ volatile ("swc2 $20, 0(%0); swc2 $21, 0(%1); swc2 $22, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_nccs_h0434() __asm__ volatile ("nop; nop; nccs")
#define gte_strgb_h0434(r0) __asm__ volatile ("swc2 $22, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_h0434(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_avsz4_h0434() __asm__ volatile ("nop; nop; avsz4")
#define gte_stotz_h0434(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h0434;
extern u8 *D_1F800014_h0434 asm("D_1F800014");
extern u8 *D_1F80000C_h0434 asm("D_1F80000C");
extern s16 D_801F4288_h0434 asm("D_801F4288");
extern s32 D_800A1204_h0434 asm("D_800A1204");
extern void *D_800A1274_h0434 asm("D_800A1274");
extern s32 D_800A3300_h0434 asm("D_800A3300");
extern void AddPrim_h0434(s32 *, void *) asm("AddPrim");
extern void SetRotMatrix_h0434(void *) asm("SetRotMatrix");
extern void SetTransMatrix_h0434(void *) asm("SetTransMatrix");
#define addprim_h0434(ot, p, len) __asm__ volatile ("lw $12, 0(%0); lui $13, " #len "; or $12, $12, $13; lui $13, 0xFF; ori $13, $13, 0xFFFF; and $13, %1, $13; sw $13, 0(%0); sw $12, 0(%1)" : : "r"(ot), "r"(p) : "$12", "$13", "memory")
typedef struct { u8 r, g, b, c; } Col_h0434;
typedef struct { Col_h0434 c; u32 i01, i23; } Fc_h0434;
typedef struct { u32 tag; Col_h0434 c0; s32 x0; Col_h0434 c1; s32 x1; Col_h0434 c2; s32 x2; Col_h0434 c3; s32 x3; } Pk_h0434;
typedef struct { s32 w0; Sv_h0434 *w4, *w8; } Hd_h0434;
typedef struct { u16 h0, h2; Fc_h0434 *w4; } Md_h0434;
void func_800A0434(Hd_h0434 *h, Md_h0434 *m, s32 *ot) {
    Sv_h0434 n0, n1, n2, n3;
    u32 flg;
    s32 opz, sxy, opz2, otz;
    s32 n = m->h2;
    Fc_h0434 *f = m->w4;
    Sv_h0434 *vt = h->w4;
    Sv_h0434 *nm = h->w8;
    s32 i0, i1, i2, i3;
    Pk_h0434 *p;

    for (n = n - 1; n != -1; f++, D_800A3300_h0434++, n--) {
        i1 = f->i01 >> 16;
        i1 = f->i01 >> 16;
        i0 = f->i01 & 0xFFFF;
        i3 = f->i23 >> 16;
        i2 = f->i23 & 0xFFFF;
        gte_ldv3_h0434(&vt[i0], &vt[i1], &vt[i2]);
        gte_rtpt_h0434();
        gte_stflg_h0434(&flg);
        gte_nclip_h0434();
        gte_stopz_h0434(&opz);
        if (flg & 0x80000000) continue;
        gte_stsxy0_h0434(&sxy);
        gte_ldv0_h0434(&vt[i3]);
        gte_rtps_h0434();
        gte_stflg_h0434(&flg);
        if (flg & 0x80000000) continue;
        gte_nclip_h0434();
        gte_stopz_h0434(&opz2);
        if (opz <= 0 && opz2 >= 0) continue;
        n0.x = -nm[i0].x;
        n0.y = -nm[i0].y;
        n0.z = -nm[i0].z;
        n1.x = -nm[i1].x;
        n1.y = -nm[i1].y;
        n1.z = -nm[i1].z;
        n2.x = -nm[i2].x;
        n2.y = -nm[i2].y;
        n2.z = -nm[i2].z;
        n3.x = -nm[i3].x;
        n3.y = -nm[i3].y;
        n3.z = -nm[i3].z;
        p = (Pk_h0434 *)D_1F800014_h0434;
        D_1F800014_h0434 = (u8 *)(p + 1);
        gte_ldv3_h0434(&n1, &n2, &n3);
        gte_ldrgb_h0434(&f->c);
        gte_ncct_h0434();
        gte_strgb3_h0434(&p->c1, &p->c2, &p->c3);
        gte_ldv0_h0434(&n0);
        gte_ldrgb_h0434(&f->c);
        gte_nccs_h0434();
        gte_strgb_h0434(&p->c0);
        p->c0.c = f->c.c | 0x38;
        gte_stsxy3_h0434(&p->x1, &p->x2, &p->x3);
        *(s32 *)&p->x0 = sxy;
        gte_avsz4_h0434();
        gte_stotz_h0434(&otz);
        otz >>= D_800A1204_h0434;
        addprim_h0434(&ot[otz], p, 0x800);
    }
}

#define gte_ldv3_h076C(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h076C() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h076C(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_h076C() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h076C(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy0_h076C(r0) __asm__ volatile ("swc2 $12, 0(%0)" : : "r"(r0) : "memory")
#define gte_ldv0_h076C(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h076C() __asm__ volatile ("nop; nop; rtps")
#define gte_ldrgb_h076C(r0) __asm__ volatile ("lwc2 $6, 0(%0)" : : "r"(r0))
#define gte_ncct_h076C() __asm__ volatile ("nop; nop; ncct")
#define gte_strgb3_h076C(r0, r1, r2) __asm__ volatile ("swc2 $20, 0(%0); swc2 $21, 0(%1); swc2 $22, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_nccs_h076C() __asm__ volatile ("nop; nop; nccs")
#define gte_strgb_h076C(r0) __asm__ volatile ("swc2 $22, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_h076C(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_avsz4_h076C() __asm__ volatile ("nop; nop; avsz4")
#define gte_stotz_h076C(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h076C;
extern u8 *D_1F800014_h076C asm("D_1F800014");
extern u8 *D_1F80000C_h076C asm("D_1F80000C");
extern s16 D_801F4288_h076C asm("D_801F4288");
extern s32 D_800A1204_h076C asm("D_800A1204");
extern void *D_800A1274_h076C asm("D_800A1274");
extern s32 D_800A3300_h076C asm("D_800A3300");
extern void AddPrim_h076C(s32 *, void *) asm("AddPrim");
extern void SetRotMatrix_h076C(void *) asm("SetRotMatrix");
extern void SetTransMatrix_h076C(void *) asm("SetTransMatrix");
#define addprim_h076C(ot, p, len) __asm__ volatile ("lw $12, 0(%0); lui $13, " #len "; or $12, $12, $13; lui $13, 0xFF; ori $13, $13, 0xFFFF; and $13, %1, $13; sw $13, 0(%0); sw $12, 0(%1)" : : "r"(ot), "r"(p) : "$12", "$13", "memory")
typedef struct { u8 r, g, b, c; } Col_h076C;
typedef struct { Col_h076C c; u32 uv0, uv1; u16 uv2, uv3; u32 i01, i23; } Fc_h076C;
typedef struct { u32 tag; Col_h076C c0; s32 x0; u32 uv0; Col_h076C c1; s32 x1; u32 uv1; Col_h076C c2; s32 x2; u16 uv2, p2; Col_h076C c3; s32 x3; u16 uv3, p3; } Pk_h076C;
typedef struct { s32 w0; Sv_h076C *w4, *w8; } Hd_h076C;
typedef struct { u16 h0, h2; Fc_h076C *w4; } Md_h076C;
void func_800A076C(Hd_h076C *h, Md_h076C *m, s32 *ot) {
    Sv_h076C n0, n1, n2, n3;
    u32 flg;
    s32 opz, sxy, opz2, otz;
    s32 n = m->h2;
    Fc_h076C *f = m->w4;
    Sv_h076C *vt = h->w4;
    Sv_h076C *nm = h->w8;
    s32 i0, i1, i2, i3;
    Pk_h076C *p;

    for (n = n - 1; n != -1; f++, D_800A3300_h076C++, n--) {
        i1 = f->i01 >> 16;
        i1 = f->i01 >> 16;
        i0 = f->i01 & 0xFFFF;
        i3 = f->i23 >> 16;
        i2 = f->i23 & 0xFFFF;
        gte_ldv3_h076C(&vt[i0], &vt[i1], &vt[i2]);
        gte_rtpt_h076C();
        gte_stflg_h076C(&flg);
        gte_nclip_h076C();
        gte_stopz_h076C(&opz);
        if (flg & 0x80000000) continue;
        gte_stsxy0_h076C(&sxy);
        gte_ldv0_h076C(&vt[i3]);
        gte_rtps_h076C();
        gte_stflg_h076C(&flg);
        if (flg & 0x80000000) continue;
        gte_nclip_h076C();
        gte_stopz_h076C(&opz2);
        if (opz <= 0 && opz2 >= 0) continue;
        n0.x = -nm[i0].x;
        n0.y = -nm[i0].y;
        n0.z = -nm[i0].z;
        n1.x = -nm[i1].x;
        n1.y = -nm[i1].y;
        n1.z = -nm[i1].z;
        n2.x = -nm[i2].x;
        n2.y = -nm[i2].y;
        n2.z = -nm[i2].z;
        n3.x = -nm[i3].x;
        n3.y = -nm[i3].y;
        n3.z = -nm[i3].z;
        p = (Pk_h076C *)D_1F800014_h076C;
        D_1F800014_h076C = (u8 *)(p + 1);
        gte_ldv3_h076C(&n1, &n2, &n3);
        gte_ldrgb_h076C(&f->c);
        gte_ncct_h076C();
        gte_strgb3_h076C(&p->c1, &p->c2, &p->c3);
        gte_ldv0_h076C(&n0);
        gte_ldrgb_h076C(&f->c);
        gte_nccs_h076C();
        gte_strgb_h076C(&p->c0);
        gte_stsxy3_h076C(&p->x1, &p->x2, &p->x3);
        gte_avsz4_h076C();
        p->c0.c = f->c.c | 0x3C;
        *(s32 *)&p->x0 = sxy;
        p->uv0 = f->uv0;
        p->uv1 = f->uv1;
        p->uv2 = f->uv2;
        p->uv3 = f->uv3;
        gte_stotz_h076C(&otz);
        otz >>= D_800A1204_h076C;
        addprim_h076C(&ot[otz], p, 0xC00);
    }
}

#define gte_ldv3_h0AD8(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h0AD8() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h0AD8(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_h0AD8() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h0AD8(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy0_h0AD8(r0) __asm__ volatile ("swc2 $12, 0(%0)" : : "r"(r0) : "memory")
#define gte_ldv0_h0AD8(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h0AD8() __asm__ volatile ("nop; nop; rtps")
#define gte_ldrgb_h0AD8(r0) __asm__ volatile ("lwc2 $6, 0(%0)" : : "r"(r0))
#define gte_nccs_h0AD8() __asm__ volatile ("nop; nop; nccs")
#define gte_strgb_h0AD8(r0) __asm__ volatile ("swc2 $22, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_h0AD8(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_avsz4_h0AD8() __asm__ volatile ("nop; nop; avsz4")
#define gte_stotz_h0AD8(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h0AD8;
extern u8 *D_1F800014_h0AD8 asm("D_1F800014");
extern u8 *D_1F80000C_h0AD8 asm("D_1F80000C");
extern s16 D_801F4288_h0AD8 asm("D_801F4288");
extern s32 D_800A1204_h0AD8 asm("D_800A1204");
extern void *D_800A1274_h0AD8 asm("D_800A1274");
extern s32 D_800A3300_h0AD8 asm("D_800A3300");
extern void AddPrim_h0AD8(s32 *, void *) asm("AddPrim");
extern void SetRotMatrix_h0AD8(void *) asm("SetRotMatrix");
extern void SetTransMatrix_h0AD8(void *) asm("SetTransMatrix");
#define addprim_h0AD8(ot, p, len) __asm__ volatile ("lw $12, 0(%0); lui $13, " #len "; or $12, $12, $13; lui $13, 0xFF; ori $13, $13, 0xFFFF; and $13, %1, $13; sw $13, 0(%0); sw $12, 0(%1)" : : "r"(ot), "r"(p) : "$12", "$13", "memory")
typedef struct { u8 r, g, b, c; } Col_h0AD8;
typedef struct { Col_h0AD8 c[4]; u32 uv0, uv1; u16 uv2, uv3; u32 i01, i23; } Fc_h0AD8;
typedef struct { u32 tag; Col_h0AD8 c0; s32 x0; u32 uv0; Col_h0AD8 c1; s32 x1; u32 uv1; Col_h0AD8 c2; s32 x2; u16 uv2, p2; Col_h0AD8 c3; s32 x3; u16 uv3, p3; } Pk_h0AD8;
typedef struct { s32 w0; Sv_h0AD8 *w4, *w8; } Hd_h0AD8;
typedef struct { u16 h0, h2; Fc_h0AD8 *w4; } Md_h0AD8;
void func_800A0AD8(Hd_h0AD8 *h, Md_h0AD8 *m, s32 *ot) {
    Sv_h0AD8 n0, n1, n2, n3;
    u32 flg;
    s32 opz, sxy, opz2, otz;
    s32 n = m->h2;
    Fc_h0AD8 *f = m->w4;
    Sv_h0AD8 *vt = h->w4;
    Sv_h0AD8 *nm = h->w8;
    s32 i0, i1, i2, i3;
    Pk_h0AD8 *p;

    for (n = n - 1; n != -1; f++, D_800A3300_h0AD8++, n--) {
        i1 = f->i01 >> 16;
        i1 = f->i01 >> 16;
        i0 = f->i01 & 0xFFFF;
        i3 = f->i23 >> 16;
        i2 = f->i23 & 0xFFFF;
        gte_ldv3_h0AD8(&vt[i0], &vt[i1], &vt[i2]);
        gte_rtpt_h0AD8();
        gte_stflg_h0AD8(&flg);
        gte_nclip_h0AD8();
        gte_stopz_h0AD8(&opz);
        if (flg & 0x80000000) continue;
        gte_stsxy0_h0AD8(&sxy);
        gte_ldv0_h0AD8(&vt[i3]);
        gte_rtps_h0AD8();
        gte_stflg_h0AD8(&flg);
        if (flg & 0x80000000) continue;
        gte_nclip_h0AD8();
        gte_stopz_h0AD8(&opz2);
        if (opz <= 0 && opz2 >= 0) continue;
        n0.x = -nm[i0].x;
        n0.y = -nm[i0].y;
        n0.z = -nm[i0].z;
        n1.x = -nm[i1].x;
        n1.y = -nm[i1].y;
        n1.z = -nm[i1].z;
        n2.x = -nm[i2].x;
        n2.y = -nm[i2].y;
        n2.z = -nm[i2].z;
        n3.x = -nm[i3].x;
        n3.y = -nm[i3].y;
        n3.z = -nm[i3].z;
        p = (Pk_h0AD8 *)D_1F800014_h0AD8;
        D_1F800014_h0AD8 = (u8 *)(p + 1);
        gte_ldv0_h0AD8(&n0);
        gte_ldrgb_h0AD8(&f->c[0]);
        gte_nccs_h0AD8();
        gte_strgb_h0AD8(&p->c0);
        gte_ldv0_h0AD8(&n1);
        gte_ldrgb_h0AD8(&f->c[1]);
        gte_nccs_h0AD8();
        gte_strgb_h0AD8(&p->c1);
        gte_ldv0_h0AD8(&n2);
        gte_ldrgb_h0AD8(&f->c[2]);
        gte_nccs_h0AD8();
        gte_strgb_h0AD8(&p->c2);
        gte_ldv0_h0AD8(&n3);
        gte_ldrgb_h0AD8(&f->c[3]);
        gte_nccs_h0AD8();
        gte_strgb_h0AD8(&p->c3);
        gte_stsxy3_h0AD8(&p->x1, &p->x2, &p->x3);
        gte_avsz4_h0AD8();
        *(s32 *)&p->x0 = sxy;
        p->uv0 = f->uv0;
        p->uv1 = f->uv1;
        p->uv2 = f->uv2;
        p->uv3 = f->uv3;
        gte_stotz_h0AD8(&otz);
        otz >>= D_800A1204_h0AD8;
        addprim_h0AD8(&ot[otz], p, 0xC00);
    }
}
