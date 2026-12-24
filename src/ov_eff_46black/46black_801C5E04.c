#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b0_b705(s32, s32) asm("func_8002CEB4");
void func_801CB108_b0_b0_1C61D0_b705(void) asm("func_801C61D0");
void func_801CAEC8_b0_b0_1C5EF8_b705(s32) asm("func_801C5EF8");
void func_801CB008_b0_b0_1C5F98_b705(s32) asm("func_801C5F98");
void func_801CB0C0_b0_b0_1C5FD4_b705(s32) asm("func_801C5FD4");
void func_801CB134_b0_b0_1C6370_b705(void) asm("func_801C6370");
void func_801CB4CC_b0_b0_1C65B8_b705(void) asm("func_801C65B8");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CB108_b0_b0_1C61D0_b705();
        break;
    case 0x180:
        func_801CAEC8_b0_b0_1C5EF8_b705(arg1);
        break;
    case 0x181:
        func_801CB008_b0_b0_1C5F98_b705(arg1);
        break;
    case 0x182:
        func_801CB0C0_b0_b0_1C5FD4_b705(arg1);
        break;
    case 1:
        func_801CB134_b0_b0_1C6370_b705();
        break;
    case 2:
        func_801CB4CC_b0_b0_1C65B8_b705();
        ret = func_8002CEB4_b0_b0_b705(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b0_b705(mode, arg1);
        break;
    }
    return ret;
}

typedef struct { s32 w0; s16 h4, h6, h8, hA, hC; } A_h5EF8;
extern s32 *D_801C8E9C_h5EF8 asm("D_801C8E9C");
extern s32 D_801C8E44_h5EF8 asm("D_801C8E44");
extern s32 D_801C8E3C_h5EF8 asm("D_801C8E3C");
extern s32 D_801C8E4C_h5EF8 asm("D_801C8E4C");
extern s32 D_801C8E50_h5EF8 asm("D_801C8E50");
extern s32 D_801C8E54_h5EF8 asm("D_801C8E54");
extern s32 *func_800309D0_h5EF8(s32) asm("func_800309D0");
extern void func_8009635C_h5EF8(s32, s32, s32) asm("func_8009635C");
void func_801C5EF8(A_h5EF8 *a) {
    s32 i;

    D_801C8E44_h5EF8 = 1;
    D_801C8E3C_h5EF8 = 0x28;
    D_801C8E4C_h5EF8 = a->h8;
    D_801C8E50_h5EF8 = a->hA;
    D_801C8E54_h5EF8 = a->hC;
    i = 0;
    while ((D_801C8E9C_h5EF8 = func_800309D0_h5EF8(i)) != 0) {
        s32 *p = func_800309D0_h5EF8(i);
        s32 m = *p;

        i++;
        D_801C8E9C_h5EF8 = p;
        func_8009635C_h5EF8(m, 5, 0x1E);
    }
}

extern s32 D_801C8E48_h5F98 asm("D_801C8E48");
extern s32 D_801C8E40_h5F98 asm("D_801C8E40");
extern s32 D_801C8E58_h5F98 asm("D_801C8E58");
extern s32 D_801C8E5C_h5F98 asm("D_801C8E5C");
extern s32 D_801C8E60_h5F98 asm("D_801C8E60");
void func_801C5F98(s16 *a0) {
    D_801C8E48_h5F98 = 1;
    D_801C8E40_h5F98 = 0;
    D_801C8E58_h5F98 = a0[4];
    D_801C8E5C_h5F98 = a0[5];
    D_801C8E60_h5F98 = a0[6];
}

typedef struct { u8 p[8]; s32 w8; } Oi_h5FD4;
typedef struct { u8 p[0x1C]; Oi_h5FD4 *w1C; } Ob_h5FD4;
extern s32 D_801C8E44_h5FD4 asm("D_801C8E44");
extern s32 D_801C8E48_h5FD4 asm("D_801C8E48");
extern s32 D_801C8E3C_h5FD4 asm("D_801C8E3C");
extern s32 D_801C8E40_h5FD4 asm("D_801C8E40");
extern s32 func_8004208C_h5FD4(s32, s32, s32) asm("func_8004208C");
extern Ob_h5FD4 *func_8003BD34_h5FD4(Ob_h5FD4 *, s32) asm("func_8003BD34");
extern void func_8003B12C_h5FD4(Ob_h5FD4 *, void *) asm("func_8003B12C");
extern u8 D_80039038_h5FD4[] asm("D_80039038");
void func_801C5FD4(void) {
    s32 e = 0;
    Ob_h5FD4 *o, *q;

    D_801C8E44_h5FD4 = 0;
    D_801C8E48_h5FD4 = 0;
    D_801C8E3C_h5FD4 = 0;
    D_801C8E40_h5FD4 = 0;
    while ((e = func_8004208C_h5FD4(e, 0xA, 0x7261656E)) != 0) {
        o = func_8003BD34_h5FD4(0, e);
        if (o != 0 && (o->w1C->w8 & 0x3F) == 0xE) {
            func_8003B12C_h5FD4(o, D_80039038_h5FD4);
        }
    }
    while ((e = func_8004208C_h5FD4(e, 0xA, 0x726166)) != 0) {
        q = 0;
        while ((q = func_8003BD34_h5FD4(q, e)) != 0) {
            if ((q->w1C->w8 & 0x3F) == 0xE) {
                func_8003B12C_h5FD4(q, D_80039038_h5FD4);
            }
        }
    }
}

/* near-twin of func_801C6004 (0 immediates changed) */
extern s32 D_8007EE0C_l_b706 asm("D_8007EE0C");
s32 func_80037E68_l_b706(void) asm("func_80037E68");
u8 *func_80041F6C_l_b706(s32) asm("func_80041F6C");
void func_801C5ECC_l_1C7024_b706(u8 *, s32) asm("func_801C7024");
/* Sync the object's sprite with it: angle, semi-transparency mode (low 3 bits of the flags at
 * +0x88, 0 = opaque) and position, then submit it. Skipped while func_80037E68 is busy. */
void func_801C6100(u8 *arg0) {
    u8 *obj;
    u8 busy;
    u8 *spr;

    busy = func_80037E68_l_b706();
    obj = arg0;
    spr = func_80041F6C_l_b706(*(s32 *)(obj + 0x1C));
    if (busy == 0) {
        *(u16 *)(spr + 0x26) = *(u16 *)(obj + 0x7E);
        if (*(s32 *)(obj + 0x88) & 7) {
            *(u16 *)(spr + 0x1A) |= 2;
            *(u16 *)(spr + 0x20) |= 0x62;
            *(u16 *)(spr + 0x20) |= ((*(u8 *)(obj + 0x88) & 7) - 1) << 5;
        } else {
            *(u16 *)(spr + 0x1A) &= ~2;
            *(u16 *)(spr + 0x20) &= ~2;
        }
        *(s32 *)(spr + 0x1C) = *(s32 *)(obj + 0x74);
        func_801C5ECC_l_1C7024_b706(spr, D_8007EE0C_l_b706);
    }
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x44]; u16 h74, h76; u8 p6[2]; u16 h7A; u8 p7[2]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE, hB0; } Kz_h61D0;
typedef struct { Kz_h61D0 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h61D0;
typedef struct { s32 w0, w4, w8; } El_h61D0;
typedef struct { u8 p[0x1C]; El_h61D0 *w1C; } Tt_h61D0;
typedef struct { u8 p[0x12]; s16 h12; u8 p1[8]; s16 h1C; } Tg_h61D0;
extern s32 D_801C8E2C_h61D0 asm("D_801C8E2C");
extern Tg_h61D0 *D_801C8EA4_h61D0 asm("D_801C8EA4");
extern Tg_h61D0 *func_80041F6C_h61D0(El_h61D0 *) asm("func_80041F6C");
extern El_h61D0 *func_8004208C_h61D0(El_h61D0 *, s32, s32) asm("func_8004208C");
extern Tt_h61D0 *func_8003BD34_h61D0(Tt_h61D0 *, El_h61D0 *) asm("func_8003BD34");
extern void func_8003B12C_h61D0(Tt_h61D0 *, void *) asm("func_8003B12C");
extern void func_801C6100_h61D0() asm("func_801C6100");
extern Ac_h61D0 *D_801C8E9C_h61D0 asm("D_801C8E9C");
extern Ac_h61D0 *func_800309D0_h61D0(s32) asm("func_800309D0");
extern void func_80096190_h61D0(Kz_h61D0 *, s32) asm("func_80096190");
extern s32 D_801C8DCC_h61D0[] asm("D_801C8DCC");
extern void func_80029C68_h61D0(void *) asm("func_80029C68");
extern void func_8002E5B8_h61D0() asm("func_8002E5B8");
void func_801C61D0(void) {
    El_h61D0 *e;
    Tt_h61D0 *t;
    s32 i;

    D_801C8E2C_h61D0 = 0;
    e = 0;
    while ((e = func_8004208C_h61D0(e, 0x13, 0)) != 0) {
        D_801C8EA4_h61D0 = func_80041F6C_h61D0(e);
        D_801C8EA4_h61D0->h12 = 1;
        D_801C8EA4_h61D0->h1C = 0x64;
    }
    while ((e = func_8004208C_h61D0(e, 0xA, 0x7261656E)) != 0) {
        t = 0;
        while ((t = func_8003BD34_h61D0(t, e)) != 0) {
            if ((t->w1C->w8 & 0x3F) == 0xE) {
                func_8003B12C_h61D0(t, func_801C6100_h61D0);
            }
        }
    }
    while ((e = func_8004208C_h61D0(e, 0xA, 0x726166)) != 0) {
        t = 0;
        while ((t = func_8003BD34_h61D0(t, e)) != 0) {
            if ((t->w1C->w8 & 0x3F) == 0xE) {
                func_8003B12C_h61D0(t, func_801C6100_h61D0);
            }
        }
    }
    i = 0;
    while ((D_801C8E9C_h61D0 = func_800309D0_h61D0(i)) != 0) {
        D_801C8E9C_h61D0 = func_800309D0_h61D0(i);
        func_80096190_h61D0(D_801C8E9C_h61D0->m, 1);
        i++;
    }
    func_80029C68_h61D0(D_801C8DCC_h61D0);
    func_8002E5B8_h61D0();
}

typedef struct { s32 w0; u8 p[0x10]; u32 w14; u16 h18; } Nd_h6370;
extern void func_801C6370_h6370(void) asm("func_801C6370");
extern s16 D_1F800010_h6370 asm("D_1F800010");
extern s32 D_801C8E2C_h6370 asm("D_801C8E2C");
extern s32 D_801C8E3C_h6370 asm("D_801C8E3C");
extern s32 D_801C8E40_h6370 asm("D_801C8E40");
extern s32 D_801C8E44_h6370 asm("D_801C8E44");
extern s32 D_801C8E48_h6370 asm("D_801C8E48");
extern s32 D_801C8E38_h6370 asm("D_801C8E38");
extern s32 D_8007ED6C_h6370 asm("D_8007ED6C");
extern s32 D_8007EE0C_h6370 asm("D_8007EE0C");
extern s32 D_801C8EA4_h6370 asm("D_801C8EA4");
extern Nd_h6370 *D_801C8E9C_h6370 asm("D_801C8E9C");
extern s32 D_800A1274_h6370 asm("D_800A1274");
extern s32 D_800A1258_h6370 asm("D_800A1258");
extern void SetRotMatrix_h6370(s32) asm("SetRotMatrix");
extern void SetTransMatrix_h6370(s32) asm("SetTransMatrix");
extern void func_801C722C_h6370(s32, s32) asm("func_801C722C");
extern Nd_h6370 *func_800309D0_h6370(s32) asm("func_800309D0");
extern Nd_h6370 *func_80030934_h6370(s32) asm("func_80030934");
extern void func_800961A4_h6370(s32, s32) asm("func_800961A4");
extern void func_80096354_h6370(s32, s32) asm("func_80096354");
extern void func_80096888_h6370(s32) asm("func_80096888");
extern void func_801C6F74_h6370(s32, s32) asm("func_801C6F74");
extern void func_80096190_h6370(s32, s32) asm("func_80096190");
extern u8 D_8006B3F4_h6370 asm("D_8006B3F4");
extern void func_8002FE30_h6370(u8 *, s32) asm("func_8002FE30");
extern u8 D_801C8DA4_h6370[] asm("D_801C8DA4");
void func_801C6370_h6370(void) {
    s32 i;
    s32 o;
    s32 dt;

    D_801C8E2C_h6370 += dt = D_1F800010_h6370;
    if (D_801C8E44_h6370 != 0) {
        D_801C8E3C_h6370 += dt;
    }
    if (D_801C8E48_h6370 != 0) {
        D_801C8E40_h6370 += dt;
    }
    D_801C8E38_h6370 += dt;
    SetRotMatrix_h6370(D_8007ED6C_h6370);
    SetTransMatrix_h6370(D_8007ED6C_h6370);
    func_801C722C_h6370(D_801C8EA4_h6370, D_8007EE0C_h6370 + 0x640);
    D_801C8E9C_h6370 = func_800309D0_h6370(0);
    if (D_801C8E9C_h6370->h18 & 0x8000) {
        i = 0;
        for (;;) {
            o = (s32)func_800309D0_h6370(i);
            D_801C8E9C_h6370 = (Nd_h6370 *)o;
            if (o == 0) {
                break;
            }
        o = *(s32 *)o;
        func_800961A4_h6370(o, 1);
            i++;
        D_800A1274_h6370 = D_8007ED6C_h6370;
        func_80096354_h6370(o, (D_1F800010_h6370 << 22) >> 16);
        func_80096888_h6370(o);
        D_800A1258_h6370 = 0;
        func_801C6F74_h6370(o, D_8007EE0C_h6370);
        func_80096190_h6370(o, 1);
        }
    } else {
        i = 0;
        for (;;) {
            o = (s32)func_80030934_h6370(i);
            D_801C8E9C_h6370 = (Nd_h6370 *)o;
            if (o == 0) {
                break;
            }
            if (!(((Nd_h6370 *)o)->h18 & 0x8000) && !((((Nd_h6370 *)o)->w14 >> 8) & 1)) {
        o = *(s32 *)o;
        func_800961A4_h6370(o, 1);
        D_800A1274_h6370 = D_8007ED6C_h6370;
        func_80096354_h6370(o, (D_1F800010_h6370 << 22) >> 16);
        func_80096888_h6370(o);
        D_800A1258_h6370 = 0;
        func_801C6F74_h6370(o, D_8007EE0C_h6370);
        func_80096190_h6370(o, 1);
            }
            i++;
        }
    }
    if (D_8006B3F4_h6370 != 0) {
        func_8002FE30_h6370(D_801C8DA4_h6370, D_801C8E38_h6370);
    }
}

typedef struct { s32 x0; u8 pad[0x10]; u32 a : 8; u32 b : 1; } S65B8_h65B8;
extern S65B8_h65B8 *D_801C8E9C_h65B8 asm("D_801C8E9C");
extern S65B8_h65B8 *func_80030934_h65B8() asm("func_80030934");
extern s16 *D_801C8EA4_h65B8 asm("D_801C8EA4");
extern u8 D_801C8DCC_h65B8[] asm("D_801C8DCC");
extern void func_800961A4_h65B8() asm("func_800961A4");
extern void func_80029C94_h65B8() asm("func_80029C94");
void func_801C65B8(void) {
    s32 i = 0;
    S65B8_h65B8 *p;
    D_801C8EA4_h65B8[9] = 0;
    while ((p = D_801C8E9C_h65B8 = func_80030934_h65B8(i)) != 0) {
        if (p->b == 0) {
            func_800961A4_h65B8(p->x0, 1);
        }
        i++;
    }
    func_80029C94_h65B8(D_801C8DCC_h65B8);
}

typedef struct { s16 x, y, z, w; } Sv_h663C;
typedef struct { s32 x, y, z, w; } Vc_h663C;
extern s32 SquareRoot0_h663C(s32) asm("SquareRoot0");
extern s32 D_801C8E50_h663C asm("D_801C8E50");
extern s32 D_801C8E54_h663C asm("D_801C8E54");
extern s32 D_801C8E4C_h663C asm("D_801C8E4C");
extern s32 func_80025044_h663C(s32) asm("func_80025044");
extern s32 func_80025114_h663C(s32) asm("func_80025114");
void func_801C663C(Sv_h663C *o, Sv_h663C *v, s32 t) {
    Sv_h663C d;
    Vc_h663C e;
    s32 k, n;

    n = SquareRoot0_h663C(v->x * v->x + v->y * v->y + v->z * v->z);
    d.x = -v->x;
    d.y = -0xC8 - v->y;
    d.z = -v->z;
    k = t - (n >> D_801C8E50_h663C);
    if (k < 0) {
        k = 0;
    }
    if (k <= D_801C8E54_h663C) {
        e.x = v->x + d.x / D_801C8E54_h663C * k;
        e.y = v->y + d.y / D_801C8E54_h663C * k;
        e.z = v->z + d.z / D_801C8E54_h663C * k;
        o->x = (e.z * func_80025044_h663C(k << D_801C8E4C_h663C) >> 12) + (e.x * func_80025114_h663C(k << D_801C8E4C_h663C) >> 12);
        o->y = e.y;
        o->z = (e.z * func_80025114_h663C(k << D_801C8E4C_h663C) >> 12) - (e.x * func_80025044_h663C(k << D_801C8E4C_h663C) >> 12);
    } else {
        o->x = 0;
        o->y = -0xC8;
        o->z = 0;
    }
}

typedef struct { s16 x, y, z, w; } Sv_h6848;
typedef struct { s32 x, y, z, w; } Vc_h6848;
extern s32 SquareRoot0_h6848(s32) asm("SquareRoot0");
extern s32 D_801C8E5C_h6848 asm("D_801C8E5C");
extern s32 D_801C8E60_h6848 asm("D_801C8E60");
extern s32 D_801C8E58_h6848 asm("D_801C8E58");
extern s32 func_80025044_h6848(s32) asm("func_80025044");
extern s32 func_80025114_h6848(s32) asm("func_80025114");
void func_801C6848(Sv_h6848 *o, Sv_h6848 *v, s32 t) {
    Sv_h6848 d;
    Vc_h6848 e;
    s32 k, n;

    n = SquareRoot0_h6848(v->x * v->x + v->y * v->y + v->z * v->z);
    d.x = -v->x;
    d.y = -0xC8 - v->y;
    d.z = -v->z;
    k = t - (n >> D_801C8E5C_h6848);
    if (k < 0) {
        k = 0;
    }
    if (k <= D_801C8E60_h6848) {
        e.x = v->x + d.x / D_801C8E60_h6848 * k;
        e.y = v->y + d.y / D_801C8E60_h6848 * k;
        e.z = v->z + d.z / D_801C8E60_h6848 * k;
        o->x = (e.z * func_80025044_h6848(k << D_801C8E58_h6848) >> 12) + (e.x * func_80025114_h6848(k << D_801C8E58_h6848) >> 12);
        o->y = e.y;
        o->z = (e.z * func_80025114_h6848(k << D_801C8E58_h6848) >> 12) - (e.x * func_80025044_h6848(k << D_801C8E58_h6848) >> 12);
    } else {
        o->x = 0;
        o->y = -0xC8;
        o->z = 0;
    }
}

#define gte_ldv0_h6A54(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtv0_h6A54() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 3, 0")
#define gte_stlv_sv_h6A54(r0) __asm__ volatile ("mfc2 $12, $25; mfc2 $13, $26; mfc2 $14, $27; sh $12, 0(%0); sh $13, 2(%0); sh $14, 4(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")
#define gte_rt_h6A54() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 0, 0")
#define gte_SetRotMatrix_h6A54(r0) __asm__ volatile ("lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" : : "r"(r0) : "$12", "$13", "$14")
#define gte_SetTransMatrix_h6A54(r0) __asm__ volatile ("lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" : : "r"(r0) : "$12", "$13", "$14")
typedef struct { s16 x, y, z, w; } Sv_h6A54;
typedef struct { u8 r, g, b, c; } Col_h6A54;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h6A54;
typedef struct { u8 p[0x24]; Mt_h6A54 m; u8 q[0x28]; } Bn_h6A54;
typedef struct { s32 *w0; s32 *w4; } L_h6A54;
typedef struct { L_h6A54 *w0; u8 p[0xB0]; Bn_h6A54 *wB4; } Md_h6A54;
extern s32 D_801C8E3C_h6A54 asm("D_801C8E3C");
extern void SetRotMatrix_h6A54(Mt_h6A54 *) asm("SetRotMatrix");
extern void SetTransMatrix_h6A54(Mt_h6A54 *) asm("SetTransMatrix");
extern void func_801C663C_h6A54(Sv_h6A54 *, Sv_h6A54 *, s32) asm("func_801C663C");
extern void LoadAverageShort12_h6A54(Sv_h6A54 *, Sv_h6A54 *, s32, s32, Sv_h6A54 *) asm("LoadAverageShort12");
void func_801C6A54(Md_h6A54 *md, Sv_h6A54 *out, Col_h6A54 *no) {
    Sv_h6A54 pad;
    Col_h6A54 c;
    Sv_h6A54 v, a, b;
    s32 pad2[4];
    Mt_h6A54 m0, m1;
    s32 *q = md->w0->w4;
    s32 n = *q++;
    Bn_h6A54 *bn = md->wB4;
    s32 *s, *e;
    Col_h6A54 *nrm;
    Sv_h6A54 *vt;
    s32 cnt, k, k2, w, w2, h1, h2;
    Mt_h6A54 *m;

    while (--n != -1) {
        e = (s32 *)*q++;
        nrm = (Col_h6A54 *)e[2];
        cnt = e[3];
        vt = (Sv_h6A54 *)e[4];
        s = e + 5;
        while (--cnt != -1) {
            k = *s++;
            m = &bn[k >> 16].m;
            k &= 0xFFFF;
            SetRotMatrix_h6A54(m);
            SetTransMatrix_h6A54(m);
            do {
            c = *nrm;
            v.x = (s8)c.r << 5;
            v.y = (s8)c.g << 5;
            v.z = (s8)c.b << 5;
            gte_ldv0_h6A54(&v);
            gte_rtv0_h6A54();
            gte_stlv_sv_h6A54(&v);
            nrm++;
            c.r = (u16)v.x >> 5;
            c.g = (u16)v.y >> 5;
            c.b = (u16)v.z >> 5;
            *no++ = c;
            gte_ldv0_h6A54(vt);
            gte_rt_h6A54();
            vt++;
            gte_stlv_sv_h6A54(out);
            func_801C663C_h6A54(out, out, D_801C8E3C_h6A54);
            out++;
            } while (--k != 0);
        }
        cnt = *s++;
        vt = (Sv_h6A54 *)*s++;
        while (--cnt != -1) {
            k2 = *s++;
            w = *s++;
            w2 = *s++;
            h1 = w >> 16;
            w &= 0xFFFF;
            h2 = w2 >> 16;
            w2 &= 0xFFFF;
            m0 = bn[w2].m;
            m1 = bn[w].m;
            do {
            gte_SetRotMatrix_h6A54(&m0);
            gte_SetTransMatrix_h6A54(&m0);
            c = *nrm;
            v.x = (s8)c.r << 5;
            v.y = (s8)c.g << 5;
            v.z = (s8)c.b << 5;
            gte_ldv0_h6A54(&v);
            gte_rtv0_h6A54();
            gte_stlv_sv_h6A54(&v);
            nrm += 2;
            c.r = (u16)v.x >> 5;
            c.g = (u16)v.y >> 5;
            c.b = (u16)v.z >> 5;
            *no++ = c;
            gte_ldv0_h6A54(vt);
            gte_rt_h6A54();
            vt++;
            gte_stlv_sv_h6A54(&a);
            gte_SetRotMatrix_h6A54(&m1);
            gte_SetTransMatrix_h6A54(&m1);
            gte_ldv0_h6A54(vt);
            gte_rt_h6A54();
            vt++;
            gte_stlv_sv_h6A54(&b);
            LoadAverageShort12_h6A54(&a, &b, h2, h1, out);
            func_801C663C_h6A54(out, out, D_801C8E3C_h6A54);
            out++;
            } while (--k2 != 0);
        }
    }
}

s32 func_80094140_b5(s32) asm("func_80094140");
s32 SetRotMatrix_b5(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b5(s32) asm("SetTransMatrix");
s32 func_80094318_b5(s32) asm("func_80094318");
s32 func_8009CDDC_b5(s32, s32) asm("func_8009CDDC");
s32 func_800B63B4_b5(s32, s32) asm("func_800B63B4");
s32 func_801C6A54_b5(s32, s32, s32) asm("func_801C6A54");
extern u8 D_8006B30C_b5 asm("D_8006B30C");
extern s32 D_800A123C_b5 asm("D_800A123C");
extern s32 D_800A1240_b5 asm("D_800A1240");
extern s32 D_800A1274_b5 asm("D_800A1274");

void func_801C6F74(s32 arg0, s32 arg1) {
    s32 temp_s0;
    s32 temp_s1;

    temp_s0 = D_800A123C_b5;
    temp_s1 = D_800A1240_b5;
    func_80094140_b5(arg0);
    func_80094318_b5(arg0);
    func_801C6A54_b5(arg0, temp_s0, temp_s1);
    SetRotMatrix_b5(D_800A1274_b5);
    SetTransMatrix_b5(D_800A1274_b5);
    if (D_8006B30C_b5 == 0) {
        func_8009CDDC_b5(arg0, arg1);
        return;
    }
    func_800B63B4_b5(arg0, arg1);
}

#define gte_ldv0_h7024(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rt_h7024() __asm__ volatile ("nop; nop; mvmva 1, 0, 0, 0, 0")
#define gte_stlv_sv_h7024(r0) __asm__ volatile ("mfc2 $12, $25; mfc2 $13, $26; mfc2 $14, $27; sh $12, 0(%0); sh $13, 2(%0); sh $14, 4(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")
typedef struct { s16 x, y, z, w; } Sv_h7024;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h7024;
typedef struct { s32 w0; Sv_h7024 *w4; u8 p[0xC]; u16 h14; } Md_h7024;
extern Mt_h7024 D_801C8DAC_h7024 asm("D_801C8DAC");
extern Mt_h7024 *D_8007ED6C_h7024 asm("D_8007ED6C");
extern s32 D_801C8E40_h7024 asm("D_801C8E40");
extern u8 D_8006B30C_h7024 asm("D_8006B30C");
extern Sv_h7024 *func_8003D8F4_h7024(s32, s32, s32) asm("func_8003D8F4");
extern void ReadRotMatrix_h7024(Mt_h7024 *) asm("ReadRotMatrix");
extern void func_800225BC_h7024(Mt_h7024 *, Mt_h7024 *) asm("func_800225BC");
extern void CompMatrix_h7024(Mt_h7024 *, Mt_h7024 *, Mt_h7024 *) asm("CompMatrix");
extern void SetRotMatrix_h7024(Mt_h7024 *) asm("SetRotMatrix");
extern void SetTransMatrix_h7024(Mt_h7024 *) asm("SetTransMatrix");
extern void func_801C6848_h7024(Sv_h7024 *, Sv_h7024 *, s32) asm("func_801C6848");
extern void func_80090E6C_h7024(Md_h7024 *, s32) asm("func_80090E6C");
extern void func_80092754_h7024(Md_h7024 *, s32) asm("func_80092754");
extern void func_8003D504_h7024(Sv_h7024 *) asm("func_8003D504");

void func_801C7024(Md_h7024 *o, s32 a) {
    Sv_h7024 *old = o->w4;
    Sv_h7024 *buf = func_8003D8F4_h7024(0x3E80, 1, 6);
    Sv_h7024 pad;
    Mt_h7024 m0, m1;
    Mt_h7024 m2 = D_801C8DAC_h7024;
    Sv_h7024 v, pad2;
    Sv_h7024 *s, *d;
    s32 n;

    ReadRotMatrix_h7024(&m0);
    func_800225BC_h7024(D_8007ED6C_h7024, &m1);
    m1.t[0] = 0;
    m1.t[1] = 0;
    m1.t[2] = 0;
    m2.t[0] = -D_8007ED6C_h7024->t[0];
    m2.t[1] = -D_8007ED6C_h7024->t[1];
    m2.t[2] = -D_8007ED6C_h7024->t[2];
    CompMatrix_h7024(&m1, &m2, &m1);
    CompMatrix_h7024(&m1, &m0, &m0);
    SetRotMatrix_h7024(&m0);
    SetTransMatrix_h7024(&m0);
    d = buf;
    s = old;
    for (n = o->h14; n != 0; n--) {
        gte_ldv0_h7024(s);
        gte_rt_h7024();
        gte_stlv_sv_h7024(&v);
        func_801C6848_h7024(d, &v, D_801C8E40_h7024);
        s++;
        d++;
    }
    o->w4 = buf;
    SetRotMatrix_h7024(D_8007ED6C_h7024);
    SetTransMatrix_h7024(D_8007ED6C_h7024);
    if (D_8006B30C_h7024 == 0) {
        func_80090E6C_h7024(o, a);
    } else {
        func_80092754_h7024(o, a);
    }
    o->w4 = old;
    func_8003D504_h7024(buf);
}

typedef struct { s16 x, y, z, w; } Sv_h722C;
typedef struct { u8 r, g, b, c; } Cl_h722C;
typedef struct { s32 w0, w4, w8, wC; u16 h10, h12; u8 b14, b15, b16, b17; u8 p[6]; u16 h1E; s32 w20; } Dw_h722C;
extern void *memset_h722C(void *, s32, u32) asm("memset");
extern s16 D_801C8EB0_h722C asm("D_801C8EB0");
extern s16 D_801C8EAE_h722C asm("D_801C8EAE");
extern s16 D_801C8EAC_h722C asm("D_801C8EAC");
extern s32 D_801C8EB4_h722C asm("D_801C8EB4");
extern u8 D_8006B30C_h722C asm("D_8006B30C");
extern void func_801C7338_h722C(s32, u16, s32, s32) asm("func_801C7338");
extern void func_801C8230_h722C(s32, s32, Sv_h722C *) asm("func_801C8230");
extern void func_801C7E14_h722C(s32, u16, s32, s32) asm("func_801C7E14");
extern void func_801C7AB8_h722C(s32, u16, s32, s32) asm("func_801C7AB8");
extern void func_801C8770_h722C(s32, s32, Sv_h722C *) asm("func_801C8770");
extern void func_801C76A0_h722C(s32, u16, s32, s32) asm("func_801C76A0");
void func_801C722C(Dw_h722C *p, s32 ot) {
    Sv_h722C z;
    Cl_h722C c;

    memset_h722C(&z, 0, 8);
    D_801C8EB0_h722C = 0;
    D_801C8EAE_h722C = p->h12 & 2;
    c.r = p->b16;
    c.g = p->b15;
    c.b = p->b14;
    D_801C8EAC_h722C = 0x64;
    D_801C8EB4_h722C = *(s32 *)&c;
    if (D_8006B30C_h722C == 0) {
        func_801C7338_h722C(p->w0, p->h10, p->w4, ot);
        func_801C8230_h722C(p->w8, ot, &z);
        func_801C7E14_h722C(p->w0, p->h1E, p->w20, ot);
    } else {
        func_801C7AB8_h722C(p->w0, p->h10, p->w4, ot);
        func_801C8770_h722C(p->w8, ot, &z);
        func_801C76A0_h722C(p->w0, p->h1E, p->w20, ot);
    }
}

#define gte_ldv3_h7338(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h7338() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h7338(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_h7338() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h7338(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_g3_h7338(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 16(%0); swc2 $14, 24(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_h7338() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h7338(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h7338;
typedef struct { u8 r, g, b, c; } Col_h7338;
extern u8 *D_1F800014_h7338 asm("D_1F800014");
extern s32 D_800A1204_h7338 asm("D_800A1204");
extern s32 D_801C8E40_h7338 asm("D_801C8E40");
extern u16 D_801C8EAC_h7338 asm("D_801C8EAC");
extern u16 D_801C8EAE_h7338 asm("D_801C8EAE");
extern u16 D_801C8EB0_h7338 asm("D_801C8EB0");
extern u32 D_801C8EB4_h7338 asm("D_801C8EB4");
extern void func_801C6848_h7338(Sv_h7338 *, Sv_h7338 *, s32) asm("func_801C6848");
extern void AddPrim_h7338(s32 *, void *) asm("AddPrim");
extern void func_80011474_h7338(void *, s32) asm("func_80011474");
extern void DpqColor_h7338(Col_h7338 *, s32, Col_h7338 *) asm("DpqColor");
typedef struct { Col_h7338 c; s32 uv0, uv1; u16 uv2, i0, i1, i2; } Fc_h7338;
typedef struct { u32 tag; Col_h7338 c0; s16 x0, y0; u16 uv0, clut; s16 x1, y1; u16 uv1, tpage; s16 x2, y2; u16 uv2, pad; } Pk_h7338;
void func_801C7338(Sv_h7338 *vt, u16 cnt, Fc_h7338 *f, s32 *ot) {
    s32 *a;
    Col_h7338 c;
    Sv_h7338 v0, v1, v2;
    s32 pad[12];
    s32 flg, otz, dp;
    Pk_h7338 *p = (Pk_h7338 *)D_1F800014_h7338;
    s16 ofs = D_801C8EAC_h7338;
    u16 semi = D_801C8EAE_h7338;
    u16 abr = D_801C8EB0_h7338;
    u32 col = D_801C8EB4_h7338;
    s32 n = cnt;

    for (; n != 0; n--, f++) {
        v0 = vt[f->i1];
        v1 = vt[f->i2];
        v2 = vt[f->i0];
        func_801C6848_h7338(&v0, &v0, D_801C8E40_h7338);
        func_801C6848_h7338(&v1, &v1, D_801C8E40_h7338);
        func_801C6848_h7338(&v2, &v2, D_801C8E40_h7338);
        gte_ldv3_h7338(&v0, &v1, &v2);
        gte_rtpt_h7338();
        gte_stflg_h7338(&flg);
        gte_nclip_h7338();
        gte_stopz_h7338(&otz);
        if (otz <= 0) continue;
        if (flg < 0) continue;
        gte_stsxy3_g3_h7338(p);
        gte_avsz3_h7338();
        ((u8 *)p)[3] = 7;
        gte_stotz_h7338(&otz);
        otz >>= D_800A1204_h7338;
        if (otz >> (0xE - D_800A1204_h7338)) continue;
        *(s32 *)&p->uv0 = f->uv0;
        *(s32 *)&p->uv1 = f->uv1;
        p->uv2 = f->uv2;
        c.r = (((col >> 16) & 0xFF) * f->c.r) >> 7;
        c.g = (((col >> 8) & 0xFF) * f->c.g) >> 7;
        c.b = ((col & 0xFF) * f->c.b) >> 7;
        p->c0 = c;
        ((u8 *)p)[3] = 7;
        p->c0.c = 0x24;
        if (semi) {
            func_80011474_h7338(p, 1);
        }
        p->tpage &= 0xFF9F; p->tpage |= abr;
        p->tag = ((ot + otz)[ofs] & 0xFFFFFF) | 0x7000000;
        (ot + otz)[ofs] = (u32)p & 0xFFFFFF;
        p++;
    }
    D_1F800014_h7338 = (u8 *)p;
}

#define gte_ldv3_h76A0(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h76A0() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h76A0(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_h76A0() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h76A0(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_gt3_h76A0(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 20(%0); swc2 $14, 32(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_h76A0() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h76A0(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stdp_h76A0(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h76A0;
typedef struct { u8 r, g, b, c; } Col_h76A0;
extern u8 *D_1F800014_h76A0 asm("D_1F800014");
extern s32 D_800A1204_h76A0 asm("D_800A1204");
extern s32 D_801C8E40_h76A0 asm("D_801C8E40");
extern u16 D_801C8EAC_h76A0 asm("D_801C8EAC");
extern u16 D_801C8EAE_h76A0 asm("D_801C8EAE");
extern u16 D_801C8EB0_h76A0 asm("D_801C8EB0");
extern u32 D_801C8EB4_h76A0 asm("D_801C8EB4");
extern void func_801C6848_h76A0(Sv_h76A0 *, Sv_h76A0 *, s32) asm("func_801C6848");
extern void AddPrim_h76A0(s32 *, void *) asm("AddPrim");
extern void func_80011474_h76A0(void *, s32) asm("func_80011474");
extern void DpqColor_h76A0(Col_h76A0 *, s32, Col_h76A0 *) asm("DpqColor");
typedef struct { Col_h76A0 c0, c1, c2; s32 uv0, uv1; u16 uv2, i0, i1, i2; } Fc_h76A0;
typedef struct { u8 p[3]; u8 len; Col_h76A0 c0; s16 x0, y0; u16 uv0, clut; Col_h76A0 c1; s16 x1, y1; u16 uv1, tpage; Col_h76A0 c2; s16 x2, y2; s16 uv2, pad; } Pk_h76A0;
void func_801C76A0(Sv_h76A0 *vt, u16 cnt, Fc_h76A0 *f, s32 *ot) {
    Col_h76A0 c0, c1, c2;
    Sv_h76A0 v0, v1, v2;
    s32 pad[12];
    u32 t;
    s32 flg, otz, dp;
    Pk_h76A0 *p = (Pk_h76A0 *)D_1F800014_h76A0;
    s16 ofs = D_801C8EAC_h76A0;
    u16 semi = D_801C8EAE_h76A0;
    u16 abr = D_801C8EB0_h76A0;
    u32 col = D_801C8EB4_h76A0;
    s32 n = cnt;

    for (; n != 0; n--, f++) {
        v0 = vt[f->i1];
        v1 = vt[f->i2];
        v2 = vt[f->i0];
        func_801C6848_h76A0(&v0, &v0, D_801C8E40_h76A0);
        func_801C6848_h76A0(&v1, &v1, D_801C8E40_h76A0);
        func_801C6848_h76A0(&v2, &v2, D_801C8E40_h76A0);
        gte_ldv3_h76A0(&v0, &v1, &v2);
        gte_rtpt_h76A0();
        gte_stflg_h76A0(&flg);
        gte_nclip_h76A0();
        gte_stopz_h76A0(&otz);
        if (otz <= 0) continue;
        if (flg < 0) continue;
        gte_stsxy3_gt3_h76A0(p);
        gte_avsz3_h76A0();
        p->len = 7;
        gte_stotz_h76A0(&otz);
        otz >>= D_800A1204_h76A0;
        if (otz >> (0xE - D_800A1204_h76A0)) continue;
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
        gte_stdp_h76A0(&dp);
        DpqColor_h76A0(&c0, dp, &p->c0);
        DpqColor_h76A0(&c1, dp, &p->c1);
        DpqColor_h76A0(&c2, dp, &p->c2);
        p->len = 9;
        p->c0.c = 0x34;
        AddPrim_h76A0(ot + otz + ofs, p);
        if (semi) {
            func_80011474_h76A0(p, 1);
        }
        p->tpage &= 0xFF9F; p->tpage |= abr;
        p++;
    }
    D_1F800014_h76A0 = (u8 *)p;
}

#define gte_ldv3_h7AB8(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h7AB8() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h7AB8(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_h7AB8() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h7AB8(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_gt3_h7AB8(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 20(%0); swc2 $14, 32(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_h7AB8() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h7AB8(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
#define gte_stdp_h7AB8(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h7AB8;
typedef struct { u8 r, g, b, c; } Col_h7AB8;
extern u8 *D_1F800014_h7AB8 asm("D_1F800014");
extern s32 D_800A1204_h7AB8 asm("D_800A1204");
extern s32 D_801C8E40_h7AB8 asm("D_801C8E40");
extern u16 D_801C8EAC_h7AB8 asm("D_801C8EAC");
extern u16 D_801C8EAE_h7AB8 asm("D_801C8EAE");
extern u16 D_801C8EB0_h7AB8 asm("D_801C8EB0");
extern u32 D_801C8EB4_h7AB8 asm("D_801C8EB4");
extern void func_801C6848_h7AB8(Sv_h7AB8 *, Sv_h7AB8 *, s32) asm("func_801C6848");
extern void AddPrim_h7AB8(s32 *, void *) asm("AddPrim");
extern void func_80011474_h7AB8(void *, s32) asm("func_80011474");
extern void DpqColor_h7AB8(Col_h7AB8 *, s32, Col_h7AB8 *) asm("DpqColor");
typedef struct { Col_h7AB8 c; s32 uv0, uv1; u16 uv2, i0, i1, i2; } Fc_h7AB8;
typedef struct { u8 p[3]; u8 len; Col_h7AB8 c0; s16 x0, y0; u16 uv0, clut; Col_h7AB8 c1; s16 x1, y1; u16 uv1, tpage; Col_h7AB8 c2; s16 x2, y2; s16 uv2, pad; } Pk_h7AB8;
void func_801C7AB8(Sv_h7AB8 *vt, u16 cnt, Fc_h7AB8 *f, s32 *ot) {
    Col_h7AB8 c;
    Sv_h7AB8 v0, v1, v2;
    s32 pad[12];

    s32 flg, otz, dp;
    Pk_h7AB8 *p = (Pk_h7AB8 *)D_1F800014_h7AB8;
    s16 ofs = D_801C8EAC_h7AB8;
    u16 semi = D_801C8EAE_h7AB8;
    u16 abr = D_801C8EB0_h7AB8;
    u32 col = D_801C8EB4_h7AB8;
    s32 n = cnt;
    s32 y;

    for (; n != 0; n--, f++) {
        v0 = vt[f->i1];
        v1 = vt[f->i2];
        v2 = vt[f->i0];
        func_801C6848_h7AB8(&v0, &v0, D_801C8E40_h7AB8);
        func_801C6848_h7AB8(&v1, &v1, D_801C8E40_h7AB8);
        func_801C6848_h7AB8(&v2, &v2, D_801C8E40_h7AB8);
        gte_ldv3_h7AB8(&v0, &v1, &v2);
        gte_rtpt_h7AB8();
        gte_stflg_h7AB8(&flg);
        __asm__ ("" : : "g"(y)); /* FAKE: unused stack slot */
        gte_nclip_h7AB8();
        gte_stopz_h7AB8(&otz);
        if (otz <= 0) continue;
        if (flg < 0) continue;
        gte_stsxy3_gt3_h7AB8(p);
        gte_avsz3_h7AB8();
        p->len = 7;
        gte_stotz_h7AB8(&otz);
        otz >>= D_800A1204_h7AB8;
        if (otz >> (0xE - D_800A1204_h7AB8)) continue;
        c.r = (((col >> 16) & 0xFF) * f->c.r) >> 7;
        c.g = (((col >> 8) & 0xFF) * f->c.g) >> 7;
        c.b = ((col & 0xFF) * f->c.b) >> 7;
        gte_stdp_h7AB8(&dp);
        DpqColor_h7AB8(&c, dp, &p->c0);
        DpqColor_h7AB8(&c, dp, &p->c1);
        DpqColor_h7AB8(&c, dp, &p->c2);
        *(s32 *)&p->uv0 = f->uv0;
        *(s32 *)&p->uv1 = f->uv1;
        *(u16 *)&p->uv2 = f->uv2;
        p->len = 9;
        p->c0.c = 0x34;
        AddPrim_h7AB8(ot + otz + ofs, p);
        if (semi) {
            func_80011474_h7AB8(p, 1);
        }
        p->tpage &= 0xFF9F; p->tpage |= abr;
        p++;
    }
    D_1F800014_h7AB8 = (u8 *)p;
}

#define gte_ldv3_h7E14(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h7E14() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h7E14(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_nclip_h7E14() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h7E14(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_gt3_h7E14(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 20(%0); swc2 $14, 32(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_h7E14() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h7E14(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h7E14;
typedef struct { u8 r, g, b, c; } Col_h7E14;
extern u8 *D_1F800014_h7E14 asm("D_1F800014");
extern s32 D_800A1204_h7E14 asm("D_800A1204");
extern s32 D_801C8E40_h7E14 asm("D_801C8E40");
extern u16 D_801C8EAC_h7E14 asm("D_801C8EAC");
extern u16 D_801C8EAE_h7E14 asm("D_801C8EAE");
extern u16 D_801C8EB0_h7E14 asm("D_801C8EB0");
extern u32 D_801C8EB4_h7E14 asm("D_801C8EB4");
extern void func_801C6848_h7E14(Sv_h7E14 *, Sv_h7E14 *, s32) asm("func_801C6848");
extern void AddPrim_h7E14(s32 *, void *) asm("AddPrim");
extern void func_80011474_h7E14(void *, s32) asm("func_80011474");
extern void DpqColor_h7E14(Col_h7E14 *, s32, Col_h7E14 *) asm("DpqColor");
typedef struct { Col_h7E14 c0, c1, c2; s32 uv0, uv1; u16 uv2, i0, i1, i2; } Fc_h7E14;
typedef struct { u8 p[3]; u8 len; Col_h7E14 c0; s16 x0, y0; u16 uv0, clut; Col_h7E14 c1; s16 x1, y1; u16 uv1, tpage; Col_h7E14 c2; s16 x2, y2; s16 uv2, pad; } Pk_h7E14;
void func_801C7E14(Sv_h7E14 *vt, u16 cnt, Fc_h7E14 *f, s32 *ot) {
    Col_h7E14 c0, c1, c2;
    Sv_h7E14 v0, v1, v2;
    s32 pad[12];
    u32 t;
    s32 flg, otz, dp;
    Pk_h7E14 *p = (Pk_h7E14 *)D_1F800014_h7E14;
    s16 ofs = D_801C8EAC_h7E14;
    u16 semi = D_801C8EAE_h7E14;
    u16 abr = D_801C8EB0_h7E14;
    u32 col = D_801C8EB4_h7E14;
    s32 n = cnt;

    for (; n != 0; n--, f++) {
        v0 = vt[f->i1];
        v1 = vt[f->i2];
        v2 = vt[f->i0];
        func_801C6848_h7E14(&v0, &v0, D_801C8E40_h7E14);
        func_801C6848_h7E14(&v1, &v1, D_801C8E40_h7E14);
        func_801C6848_h7E14(&v2, &v2, D_801C8E40_h7E14);
        gte_ldv3_h7E14(&v0, &v1, &v2);
        gte_rtpt_h7E14();
        gte_stflg_h7E14(&flg);
        gte_nclip_h7E14();
        gte_stopz_h7E14(&otz);
        if (otz <= 0) continue;
        if (flg < 0) continue;
        gte_stsxy3_gt3_h7E14(p);
        gte_avsz3_h7E14();
        p->len = 7;
        gte_stotz_h7E14(&otz);
        otz >>= D_800A1204_h7E14;
        if (otz >> (0xE - D_800A1204_h7E14)) continue;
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
        p->c0.c = 0x34;
        AddPrim_h7E14(ot + otz + ofs, p);
        if (semi) {
            func_80011474_h7E14(p, 1);
        }
        p->tpage &= 0xFF9F; p->tpage |= abr;
        p++;
    }
    D_1F800014_h7E14 = (u8 *)p;
}

#define gte_ldv3_h8230(r0, r1, r2) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt_h8230() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h8230(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_stsxy3_h8230(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_ldv0_h8230(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h8230() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy_h8230(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_h8230() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h8230(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h8230;
typedef struct { u8 r, g, b, c; } Col_h8230;
extern u8 *D_1F800014_h8230 asm("D_1F800014");
extern s32 D_800A1204_h8230 asm("D_800A1204");
extern s32 D_801C8E40_h8230 asm("D_801C8E40");
extern u16 D_801C8EAC_h8230 asm("D_801C8EAC");
extern u16 D_801C8EAE_h8230 asm("D_801C8EAE");
extern u16 D_801C8EB0_h8230 asm("D_801C8EB0");
extern u32 D_801C8EB4_h8230 asm("D_801C8EB4");
extern void func_801C6848_h8230(Sv_h8230 *, Sv_h8230 *, s32) asm("func_801C6848");
extern void AddPrim_h8230(s32 *, void *) asm("AddPrim");
extern void func_80011474_h8230(void *, s32) asm("func_80011474");
extern void DpqColor_h8230(Col_h8230 *, s32, Col_h8230 *) asm("DpqColor");
typedef struct { u16 uv0, clut, uv1, tpage, uv2, uv3; Col_h8230 c0, c1, c2, c3; } Fc_h8230;
typedef struct { u8 p[3]; u8 len; Col_h8230 c0; s16 x0, y0; u16 uv0, clut; Col_h8230 c1; s16 x1, y1; u16 uv1, tpage; Col_h8230 c2; s16 x2, y2; u16 uv2, pad; Col_h8230 c3; s16 x3, y3; u16 uv3, pad3; } Pk_h8230;
void func_801C8230(Fc_h8230 *fc, s32 *ot, Sv_h8230 *r) {
    Sv_h8230 v0, v1, v2, v3;
    Col_h8230 c0, c1, c2, c3;
    s32 flg, otz;
    s32 x, y;
    s32 i = 0;
    s16 ofs = D_801C8EAC_h8230;
    u16 semi = D_801C8EAE_h8230;
    u16 abr = D_801C8EB0_h8230;
    u32 col = D_801C8EB4_h8230;
    Pk_h8230 *p = (Pk_h8230 *)D_1F800014_h8230;
    Fc_h8230 *f;

    y = 0x1400;
    while (y > -0x1400) {
    x = -0x1400;
    
    do {
        if (x >= r->x && x < r->z && y <= r->y && y > r->w) goto skip;
        v0.x = x;
        v0.z = y;
        v1.x = x + 0x400;
        v1.z = y;
        v2.x = x;
        v2.z = y - 0x400;
        v3.x = x + 0x400;
        v3.z = y - 0x400;
        v0.y = 0;
        v1.y = 0;
        v2.y = 0;
        v3.y = 0;
        func_801C6848_h8230(&v0, &v0, D_801C8E40_h8230);
        func_801C6848_h8230(&v1, &v1, D_801C8E40_h8230);
        func_801C6848_h8230(&v2, &v2, D_801C8E40_h8230);
        func_801C6848_h8230(&v3, &v3, D_801C8E40_h8230);
        gte_ldv3_h8230(&v0, &v1, &v2);
        gte_rtpt_h8230();
        gte_stflg_h8230(&flg);
        if (flg < 0) goto skip;
        gte_stsxy3_h8230(&p->x0, &p->x1, &p->x2);
        gte_ldv0_h8230(&v3);
        gte_rtps_h8230();
        gte_stsxy_h8230(&p->x3);
        if (p->x0 < 0 && p->x1 < 0 && p->x2 < 0 && p->x3 < 0) goto skip;
        if (p->y0 < 0 && p->y1 < 0 && p->y2 < 0 && p->y3 < 0) goto skip;
        gte_avsz3_h8230();
        gte_stotz_h8230(&otz);
        otz >>= D_800A1204_h8230;
        if (otz >> (0xE - D_800A1204_h8230)) goto skip;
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
        p->c0.c = 0x3C;
        AddPrim_h8230(ot + otz + ofs, p);
        if (semi) {
            func_80011474_h8230(p, 1);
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
    u8 **pp = &D_1F800014_h8230;
    __asm__ (""); /* FAKE: keeps the address load apart from the store */
    *pp = (u8 *)p;
    }
}

#define gte_ldv0_h8770(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps_h8770() __asm__ volatile ("nop; nop; rtps")
#define gte_stflg_h8770(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_stdp_h8770(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
#define gte_nclip_h8770() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h8770(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")
#define gte_stsxy3_h8770(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_stsxy_h8770(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_avsz3_h8770() __asm__ volatile ("nop; nop; avsz3")
#define gte_stotz_h8770(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")
typedef struct { s16 x, y, z, w; } Sv_h8770;
typedef struct { u8 r, g, b, c; } Col_h8770;
extern u8 *D_1F800014_h8770 asm("D_1F800014");
extern s32 D_800A1204_h8770 asm("D_800A1204");
extern s32 D_801C8E40_h8770 asm("D_801C8E40");
extern u16 D_801C8EAC_h8770 asm("D_801C8EAC");
extern u16 D_801C8EAE_h8770 asm("D_801C8EAE");
extern u16 D_801C8EB0_h8770 asm("D_801C8EB0");
extern u32 D_801C8EB4_h8770 asm("D_801C8EB4");
extern void func_801C6848_h8770(Sv_h8770 *, Sv_h8770 *, s32) asm("func_801C6848");
extern void AddPrim_h8770(s32 *, void *) asm("AddPrim");
extern void func_80011474_h8770(void *, s32) asm("func_80011474");
extern void DpqColor_h8770(Col_h8770 *, s32, Col_h8770 *) asm("DpqColor");
typedef struct { u16 uv0, clut, uv1, tpage, uv2, uv3; Col_h8770 c0, c1, c2, c3; } Fc_h8770;
typedef struct { u8 p[3]; u8 len; Col_h8770 c0; s16 x0, y0; u16 uv0, clut; Col_h8770 c1; s16 x1, y1; u16 uv1, tpage; Col_h8770 c2; s16 x2, y2; u16 uv2, pad; Col_h8770 c3; s16 x3, y3; u16 uv3, pad3; } Pk_h8770;
void func_801C8770(Fc_h8770 *fc, s32 *ot, Sv_h8770 *r) {
    Sv_h8770 v0, v1, v2, v3;
    Col_h8770 c0, c1, c2, c3;
    s32 flg, dp0, dp1, dp2, otz, dp3;
    s32 x, y;
    s32 i = 0;
    s16 ofs = D_801C8EAC_h8770;
    u16 semi = D_801C8EAE_h8770;
    u16 abr = D_801C8EB0_h8770;
    u32 col = D_801C8EB4_h8770;
    Pk_h8770 *p = (Pk_h8770 *)D_1F800014_h8770;
    Fc_h8770 *f;
    v0.y = 0;
    v1.y = 0;
    v2.y = 0;
    v3.y = 0;

    y = 0x1400;
    while (y > -0x1400) {
    x = -0x1400;
    
    do {
        if (x >= r->x && x < r->z && y <= r->y && y > r->w) goto skip;
        v0.x = x;
        v0.z = y;
        v1.x = x + 0x400;
        v1.z = y;
        v2.x = x;
        v2.z = y - 0x400;
        v3.x = x + 0x400;
        v3.z = y - 0x400;
        v0.y = 0;
        v1.y = 0;
        v2.y = 0;
        v3.y = 0;
        func_801C6848_h8770(&v0, &v0, D_801C8E40_h8770);
        func_801C6848_h8770(&v1, &v1, D_801C8E40_h8770);
        func_801C6848_h8770(&v2, &v2, D_801C8E40_h8770);
        func_801C6848_h8770(&v3, &v3, D_801C8E40_h8770);
        gte_ldv0_h8770(&v0);
        gte_rtps_h8770();
        gte_stflg_h8770(&flg);
        if (flg & 0x80000000) goto skip;
        gte_stdp_h8770(&dp0);
        gte_ldv0_h8770(&v1);
        gte_rtps_h8770();
        gte_stflg_h8770(&flg);
        if (flg & 0x80000000) goto skip;
        gte_stdp_h8770(&dp1);
        gte_ldv0_h8770(&v2);
        gte_rtps_h8770();
        gte_stflg_h8770(&flg);
        if (flg & 0x80000000) goto skip;
        gte_stdp_h8770(&dp2);
        gte_nclip_h8770();
        gte_stopz_h8770(&otz);
        if (otz <= 0) goto skip;
        gte_stsxy3_h8770(&p->x0, &p->x1, &p->x2);
        gte_ldv0_h8770(&v3);
        gte_rtps_h8770();
        gte_stdp_h8770(&dp3);
        gte_stsxy_h8770(&p->x3);
        if (p->x0 < 0 && p->x1 < 0 && p->x2 < 0 && p->x3 < 0) goto skip;
        if (p->y0 < 0 && p->y1 < 0 && p->y2 < 0 && p->y3 < 0) goto skip;
        gte_avsz3_h8770();
        gte_stotz_h8770(&otz);
        otz >>= D_800A1204_h8770;
        if (otz >> (0xE - D_800A1204_h8770)) goto skip;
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
        DpqColor_h8770(&c0, dp0, &p->c0);
        DpqColor_h8770(&c1, dp1, &p->c1);
        DpqColor_h8770(&c2, dp2, &p->c2);
        DpqColor_h8770(&c3, dp3, &p->c3);
        *(s32 *)&p->uv0 = *(s32 *)&f->uv0;
        *(s32 *)&p->uv1 = *(s32 *)&f->uv1;
        p->uv2 = f->uv2;
        p->uv3 = f->uv3;
        p->tpage = f->tpage;
        p->clut = f->clut;
        p->len = 0xC;
        p->c0.c = 0x3C;
        AddPrim_h8770(ot + otz + ofs, p);
        if (semi) {
            func_80011474_h8770(p, 1);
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
    u8 **pp = &D_1F800014_h8770;
    { s32 fk; __asm__ ("" : : "g"(fk)); } /* FAKE: keeps the address load apart from the store */
    *pp = (u8 *)p;
    }
}
