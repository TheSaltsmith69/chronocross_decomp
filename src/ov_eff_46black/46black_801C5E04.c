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

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C6370);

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

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C663C);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C6848);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C6A54);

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

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C7338);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C76A0);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C7AB8);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C7E14);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C8230);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C8770);
