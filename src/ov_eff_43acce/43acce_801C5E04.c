#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b1_b702(s32, s32) asm("func_8002CEB4");
void func_801CB49C_b0_b1_1C60BC_b702(void) asm("func_801C60BC");
void func_801CB178_b0_b1_1C5F10_b702(s32) asm("func_801C5F10");
void func_801CB19C_b0_b1_1C5FB0_b702(s32) asm("func_801C5FB0");
void func_801CB1C0_b0_b1_1C6010_b702(s32) asm("func_801C6010");
void func_801CB1E0_b0_b1_1C6030_b702(s32) asm("func_801C6030");
void func_801CB624_b0_b1_1C63C8_b702(void) asm("func_801C63C8");
void func_801CB8A0_b0_b1_1C656C_b702(void) asm("func_801C656C");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182/0x183 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 0x183, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CB49C_b0_b1_1C60BC_b702();
        break;
    case 0x180:
        func_801CB178_b0_b1_1C5F10_b702(arg1);
        break;
    case 0x181:
        func_801CB19C_b0_b1_1C5FB0_b702(arg1);
        break;
    case 0x182:
        func_801CB1C0_b0_b1_1C6010_b702(arg1);
        break;
    case 0x183:
        func_801CB1E0_b0_b1_1C6030_b702(arg1);
        break;
    case 1:
        func_801CB624_b0_b1_1C63C8_b702();
        break;
    case 2:
        func_801CB8A0_b0_b1_1C656C_b702();
        ret = func_8002CEB4_b0_b1_b702(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b1_b702(mode, arg1);
        break;
    }
    return ret;
}

typedef struct { s32 x, y, z, pad; } V5F10_h5F10;
typedef struct { u8 pad[0x84]; s32 x, y, z; } S5F10_h5F10;
extern S5F10_h5F10 **D_801C6684_h5F10 asm("D_801C6684");
extern s32 D_801C6678_h5F10 asm("D_801C6678");
extern s32 D_801C6688_h5F10 asm("D_801C6688");
extern S5F10_h5F10 **func_800309D0_h5F10() asm("func_800309D0");
extern void func_8009635C_h5F10() asm("func_8009635C");
void func_801C5F10(s16 *a0) {
    V5F10_h5F10 a, b;
    S5F10_h5F10 **p;
    S5F10_h5F10 *q;
    s32 u;
    D_801C6688_h5F10 = a0[4];
    p = func_800309D0_h5F10(0);
    q = *p;
    D_801C6684_h5F10 = p;
    func_8009635C_h5F10(q, 7, 0x1E);
    a.x = q->x;
    a.y = q->y;
    a.z = q->z;
    b.x = q->x;
    b.y = q->y + (u << 12);
    b.z = q->z;
    D_801C6678_h5F10 = 0x180;
}

typedef struct { u8 pad[0x88]; u32 x88; } S5FB0_h5FB0;
extern S5FB0_h5FB0 **D_801C6684_h5FB0 asm("D_801C6684");
extern s32 D_801C6678_h5FB0 asm("D_801C6678");
extern s32 D_801C6688_h5FB0 asm("D_801C6688");
extern S5FB0_h5FB0 **func_800309D0_h5FB0() asm("func_800309D0");
extern void func_8009635C_h5FB0() asm("func_8009635C");
void func_801C5FB0(s16 *a0) {
    S5FB0_h5FB0 **p;
    S5FB0_h5FB0 *q;
    D_801C6678_h5FB0 = 0x181;
    D_801C6688_h5FB0 = -a0[4];
    p = func_800309D0_h5FB0(0);
    q = *p;
    D_801C6684_h5FB0 = p;
    q->x88 = 0xFC471000;
    func_8009635C_h5FB0(q, 8, 1);
}

extern s32 D_801C6678_b92 asm("D_801C6678");
extern s32 D_801C6688_b92 asm("D_801C6688");

void func_801C6010(u8 *arg0) {
    D_801C6678_b92 = 0x182;
    D_801C6688_b92 = (s32) -*(s16 *)(arg0 + 8);
}

extern s32 *D_801C6684_h6030 asm("D_801C6684");
extern s32 *func_800309D0_h6030() asm("func_800309D0");
extern s32 func_8004208C_h6030() asm("func_8004208C");
extern s32 func_80041F6C_h6030() asm("func_80041F6C");
extern void func_8009B098_h6030() asm("func_8009B098");
extern void func_8009B0D8_h6030() asm("func_8009B0D8");
void func_801C6030(void) {
    s32 i = 0;
    s32 *p = func_800309D0_h6030(i);
    s32 q = *p;
    s32 r;
    D_801C6684_h6030 = p;
    while ((i = func_8004208C_h6030(i, 0x1A, 0x64616564)) != 0) {
        r = func_80041F6C_h6030(i);
    }
    func_8009B098_h6030(q, r);
    func_8009B0D8_h6030(q, 0x80, 7);
}

s32 func_80029C68_b93(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b93() asm("func_8002E5B8");
s32 func_801C6158_b93() asm("func_801C6158");
extern s32 D_801C65F8_b93 asm("D_801C65F8");
extern s32 D_801C6670_b93 asm("D_801C6670");

void func_801C60BC(void) {
    D_801C6670_b93 = 0;
    func_801C6158_b93();
    func_80029C68_b93(&D_801C65F8_b93);
    func_8002E5B8_b93();
}

extern s32 *D_801C6684_h60F4 asm("D_801C6684");
extern s32 D_801C6688_h60F4 asm("D_801C6688");
extern s16 D_1F800010_h60F4 asm("D_1F800010");
extern s32 *func_800309D0_h60F4() asm("func_800309D0");
extern s32 func_80043B30_h60F4() asm("func_80043B30");
void func_801C60F4(s32 *a0) {
    D_801C6684_h60F4 = func_800309D0_h60F4(0);
    a0[1] -= (D_801C6688_h60F4 * D_1F800010_h60F4) << 16;
    func_80043B30_h60F4(a0);
}

typedef struct { s16 x, y, z, w; } H6158_h6158;
typedef struct { u8 pad[0x84]; s32 x, y, z; } S6158_h6158;
extern S6158_h6158 **D_801C6684_h6158 asm("D_801C6684");
extern S6158_h6158 **func_800309D0_h6158() asm("func_800309D0");
extern s32 func_80041F0C_h6158() asm("func_80041F0C");
extern void func_8003B490_h6158() asm("func_8003B490");
void func_801C6158(void) {
    H6158_h6158 v;
    S6158_h6158 **p = func_800309D0_h6158(0);
    S6158_h6158 *q = *p;
    D_801C6684_h6158 = p;
    v.x = q->x >> 12;
    v.y = q->y >> 12;
    v.z = q->z >> 12;
    func_8003B490_h6158(func_80041F0C_h6158(0xA, 0x2D7A616B), &v);
    func_8003B490_h6158(func_80041F0C_h6158(0xA, 0x2D313061), &v);
    func_8003B490_h6158(func_80041F0C_h6158(0xA, 0x2D6D696A), &v);
    v.y = -0x37F;
    func_8003B490_h6158(func_80041F0C_h6158(0xA, 0x2D316E72), &v);
    v.y = -0x5BF;
    func_8003B490_h6158(func_80041F0C_h6158(0xA, 0x2D306E72), &v);
}

typedef struct { s32 w0, w4, w8; } El_h6244;
typedef struct { u8 p[0x1C]; El_h6244 *w1C; } Tt_h6244;
extern El_h6244 *func_8004208C_h6244(El_h6244 *, s32, s32) asm("func_8004208C");
extern Tt_h6244 *func_8003BD34_h6244(Tt_h6244 *, El_h6244 *) asm("func_8003BD34");
extern void func_8003B134_h6244(Tt_h6244 *, void *) asm("func_8003B134");
extern void func_801C60F4_h6244() asm("func_801C60F4");
void func_801C6244(void) {
    El_h6244 *e;
    Tt_h6244 *t;

    e = 0;
    while ((e = func_8004208C_h6244(e, 0xA, 0x2D3333)) != 0) {
        t = 0;
        while ((t = func_8003BD34_h6244(t, e)) != 0) {
            if ((t->w1C->w8 & 0x3F) == 0xE) {
                func_8003B134_h6244(t, func_801C60F4_h6244);
            }
        }
    }
    e = 0;
    while ((e = func_8004208C_h6244(e, 0xA, 0x2D3535)) != 0) {
        t = 0;
        while ((t = func_8003BD34_h6244(t, e)) != 0) {
            if ((t->w1C->w8 & 0x3F) == 0xE) {
                func_8003B134_h6244(t, func_801C60F4_h6244);
            }
        }
    }
    e = 0;
    while ((e = func_8004208C_h6244(e, 0xA, 0x2D3939)) != 0) {
        t = 0;
        while ((t = func_8003BD34_h6244(t, e)) != 0) {
            if ((t->w1C->w8 & 0x3F) == 0xE) {
                func_8003B134_h6244(t, func_801C60F4_h6244);
            }
        }
    }
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x44]; u16 h74, h76; u8 p6[2]; u16 h7A; u8 p7[2]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE, hB0; } Kz_h63C8;
typedef struct { Kz_h63C8 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h63C8;
extern Ac_h63C8 *func_800309D0_h63C8(s32) asm("func_800309D0");
extern Ac_h63C8 *D_801C6684_h63C8 asm("D_801C6684");
extern s32 D_801C6678_h63C8 asm("D_801C6678");
extern s32 D_801C667C_h63C8 asm("D_801C667C");
extern s32 D_801C6688_h63C8 asm("D_801C6688");
extern s16 D_1F800010_h63C8 asm("D_1F800010");
extern u8 D_8006B3F4_h63C8 asm("D_8006B3F4");
extern u8 D_801C65E0_h63C8[] asm("D_801C65E0");
extern u8 D_801C65E4_h63C8[] asm("D_801C65E4");
extern void func_8002FE30_h63C8() asm("func_8002FE30");
void func_801C63C8(void) {
    Kz_h63C8 *k;

    D_801C6684_h63C8 = func_800309D0_h63C8(0);
    k = D_801C6684_h63C8->m;
    switch (D_801C6678_h63C8) {
    case 0x180:
        D_801C667C_h63C8 += D_1F800010_h63C8;
        k->y84 -= D_801C6688_h63C8 * D_1F800010_h63C8 << 12;
        if (k->y84 > 0) {
            k->y84 = 0;
            D_801C6688_h63C8 = 0;
        } else {
            D_801C6688_h63C8 -= D_1F800010_h63C8 * 5;
        }
        break;
    case 0x181:
        k->y84 -= D_801C6688_h63C8 * D_1F800010_h63C8 << 12;
        break;
    case 0x182:
        k->y84 -= D_801C6688_h63C8 * D_1F800010_h63C8 << 12;
        if (k->y84 > 0) {
            k->y84 = 0;
            D_801C6688_h63C8 = 0;
        } else {
            D_801C6688_h63C8 -= D_1F800010_h63C8 * 10;
        }
        break;
    }
    if (D_8006B3F4_h63C8 != 0) {
        func_8002FE30_h63C8(D_801C65E0_h63C8, D_801C6688_h63C8);
        func_8002FE30_h63C8(D_801C65E0_h63C8, k->y84 >> 12);
        func_8002FE30_h63C8(D_801C65E4_h63C8, k->x84 >> 12, k->y84 >> 12, k->z84 >> 12);
    }
}

s32 func_80029C94_b94(s32 *, u8 *) asm("func_80029C94");
u8 **func_800309D0_b94(s32) asm("func_800309D0");
extern s32 D_801C65F8_b94 asm("D_801C65F8");
extern u8 **D_801C6684_b94 asm("D_801C6684");

void func_801C656C(void) {
    u8 *temp_a1;
    u8 **temp_v0;

    temp_v0 = func_800309D0_b94(0);
    temp_a1 = *temp_v0;
    D_801C6684_b94 = temp_v0;
    *(s32 *)(temp_a1 + 0x88) = 0;
    func_80029C94_b94(&D_801C65F8_b94, temp_a1);
}
