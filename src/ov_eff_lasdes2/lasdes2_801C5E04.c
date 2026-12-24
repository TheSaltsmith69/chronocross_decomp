#include "common.h"

typedef struct { s16 x, y, w, h; } Rc_h5E04;
typedef struct { u8 pad0[0x22]; s16 h22; u8 pad24[6]; s16 h2A; u8 pad2C[0x52]; u16 h7E; } Ob_h5E04;
typedef struct { s32 w0; s16 h4; s16 h6; union { s32 w8; s16 h8; u8 b8[8]; s16 h[8]; } u; } Arg_h5E04;
typedef struct { s16 h0; u16 h2; union { s32 w4; s16 h[2]; } u; s16 h8; s16 hA; Ob_h5E04 **wC; s16 h10; s16 h12; s16 h14; } Tk_h5E04;
typedef struct { u8 pad[8]; s32 w8; } Cf_h5E04;
typedef struct { s32 w0; s32 w4; } Nd_h5E04;
extern Cf_h5E04 *D_8006AF4C_h5E04 asm("D_8006AF4C");
extern s32 D_800B61EC_h5E04[] asm("D_800B61EC");
extern Rc_h5E04 D_801CA674_h5E04[] asm("D_801CA674");
extern u8 *D_1F800014_h5E04 asm("D_1F800014");
extern s32 D_8007EDFC_h5E04 asm("D_8007EDFC");
extern u8 D_801CA8EC_h5E04[] asm("D_801CA8EC");
extern s32 D_801CA8E4_h5E04 asm("D_801CA8E4");
extern s32 D_801CA670_h5E04 asm("D_801CA670");
extern s32 D_801CA66C_h5E04 asm("D_801CA66C");
extern Nd_h5E04 *func_8004227C_h5E04(s32, s32, s32) asm("func_8004227C");
extern s32 func_80041F6C_h5E04(Nd_h5E04 *) asm("func_80041F6C");
extern Nd_h5E04 *func_80041F0C_h5E04(s32, s32) asm("func_80041F0C");
extern s32 func_80031074_h5E04(s32, s32) asm("func_80031074");
extern void func_80096178_h5E04(s32, s32 *) asm("func_80096178");
extern void func_80096180_h5E04(s32) asm("func_80096180");
extern void func_801C6580_h5E04(s32, s32, s32, s32, s32) asm("func_801C6580");
extern void SetDrawMove_h5E04(u8 *, Rc_h5E04 *, s32, s32) asm("SetDrawMove");
extern void AddPrim_h5E04(s32, u8 *) asm("AddPrim");
extern Ob_h5E04 **func_800309D0_h5E04(s32) asm("func_800309D0");
extern Tk_h5E04 *func_8003C630_h5E04(s32, void (*)()) asm("func_8003C630");
extern void LoadImage_h5E04(Rc_h5E04 *, u8 *) asm("LoadImage");
extern void ClearImage_h5E04(Rc_h5E04 *, s32, s32, s32) asm("ClearImage");
extern void func_800962E0_h5E04(Ob_h5E04 *, s32, s32) asm("func_800962E0");
extern void func_800962C4_h5E04(Ob_h5E04 *, s32, s32) asm("func_800962C4");
extern void func_8009635C_h5E04(Ob_h5E04 *, s32, s32) asm("func_8009635C");
extern void func_8002C9C0_h5E04(void (*)()) asm("func_8002C9C0");
extern void func_8003D504_h5E04(s32) asm("func_8003D504");
extern void func_8001AA14_h5E04(s32) asm("func_8001AA14");
extern s32 func_8001AAB8_h5E04(void) asm("func_8001AAB8");
extern void func_8001AA64_h5E04(void) asm("func_8001AA64");
extern s32 func_8003D8F4_h5E04(s32, s32, s32) asm("func_8003D8F4");
extern s32 func_8002CEB4_h5E04(s32, Arg_h5E04 *) asm("func_8002CEB4");
extern void func_801C66C4_h5E04() asm("func_801C66C4");
extern void func_801C6920_h5E04() asm("func_801C6920");
extern void func_801C6898_h5E04() asm("func_801C6898");
extern void func_801C6818_h5E04() asm("func_801C6818");
extern void func_801C63B0_h5E04() asm("func_801C63B0");
extern void func_801C69C0_h5E04() asm("func_801C69C0");
extern void func_801C6B0C_h5E04(void) asm("func_801C6B0C");
extern void func_801C7C64_h5E04(void) asm("func_801C7C64");
extern void func_801C8128_h5E04(void) asm("func_801C8128");
s32 func_801C5E04(s32 mode, Arg_h5E04 *a) {
    s32 ret;

    switch (mode) {
    case 0x10E:
        func_80096178_h5E04(func_80041F6C_h5E04(func_8004227C_h5E04(0x14, 0, D_8006AF4C_h5E04->w8 & 0x3F)), D_800B61EC_h5E04);
        break;
    case 0x10F:
        func_80096180_h5E04(func_80041F6C_h5E04(func_8004227C_h5E04(0x14, 0, D_8006AF4C_h5E04->w8 & 0x3F)));
        break;
    case 0x10D:
        func_801C6580_h5E04(a->u.b8[1], a->u.b8[2], a->u.b8[3], a->u.b8[0], a->h4);
        break;
    case 0x10C: {
            Rc_h5E04 r = D_801CA674_h5E04[a->u.h8];
            u8 *p = D_1F800014_h5E04;
            D_1F800014_h5E04 = p + 0x18;
            SetDrawMove_h5E04(p, &r, 0x3C4, 0x32);
            AddPrim_h5E04(D_8007EDFC_h5E04, p);
            break;
        }
    case 0x10B:
        (*func_800309D0_h5E04(0))->h7E &= ~0x800;
        break;
    case 0x109: {
            Tk_h5E04 *t = func_8003C630_h5E04(4, func_801C66C4_h5E04);
            t->h0 = 0;
            t->h2 = a->h4;
            break;
        }
    case 0x10A: {
            Rc_h5E04 r;
            r.x = 0;
            r.y = 0xEF;
            r.w = 0x100;
            r.h = 1;
            LoadImage_h5E04(&r, D_801CA8EC_h5E04);
            break;
        }
    case 0x108:
        func_800962E0_h5E04(*func_800309D0_h5E04(0), a->u.h8, 1);
        break;
    case 0x107:
        func_800962C4_h5E04(*func_800309D0_h5E04(0), a->u.h8, 1);
        break;
    case 0x106: {
            Tk_h5E04 *t = func_8003C630_h5E04(4, func_801C6920_h5E04);
            t->h0 = 0;
            t->h2 = a->h4;
            func_801C6920_h5E04(t);
            break;
        }
    case 0x105: {
            Tk_h5E04 *t = func_8003C630_h5E04(4, func_801C6898_h5E04);
            t->h0 = 0;
            t->h2 = a->h4;
            func_801C6898_h5E04(t);
            break;
        }
    case 0x104: {
            Nd_h5E04 *n = func_80041F0C_h5E04(0xC, a->u.w8);
            if (n != 0) {
                s32 m = func_80031074_h5E04(func_80041F6C_h5E04(n), n->w4);
                if (m != 0) {
                    Rc_h5E04 r;
                    Tk_h5E04 *t;
                    r.x = 0x1C0;
                    r.y = 0x100;
                    r.w = 0x140;
                    r.h = 0xE0;
                    ClearImage_h5E04(&r, 0, 0, 0);
                    func_8002C9C0_h5E04(func_801C6818_h5E04);
                    t = func_8003C630_h5E04(8, func_801C6818_h5E04);
                    t->h0 = 0;
                    t->h2 = a->h4;
                    D_801CA670_h5E04 = 0;
                    t->u.w4 = m;
                    D_801CA66C_h5E04 = 0;
                }
            }
            break;
        }
    case 0x101:
        if (D_801CA8E4_h5E04 != 0) {
            func_8003D504_h5E04(D_801CA8E4_h5E04);
            D_801CA8E4_h5E04 = 0;
        }
        func_8001AA14_h5E04(0x3B);
        func_8003C630_h5E04(0x20, func_801C63B0_h5E04);
        break;
    case 0x103:
        if (D_801CA8E4_h5E04 != 0) {
            func_8003D504_h5E04(D_801CA8E4_h5E04);
            D_801CA8E4_h5E04 = 0;
        }
        func_8001AA14_h5E04(a->u.h8);
        while (func_8001AAB8_h5E04() == 0);
    case 0x102:
        func_8001AA64_h5E04();
        if (D_801CA8E4_h5E04 == 0) {
            D_801CA8E4_h5E04 = func_8003D8F4_h5E04(0x8120, 1, 1);
        }
        break;
    case 0x100: {
            Ob_h5E04 **o = func_800309D0_h5E04(0);
            Tk_h5E04 *t = func_8003C630_h5E04(0x18, func_801C69C0_h5E04);
            t->h0 = 0;
            t->h2 = a->h4;
            t->wC = o;
            t->u.h[0] = a->u.h8;
            t->u.h[1] = a->u.h[1];
            t->h8 = a->u.h[2];
            t->hA = a->u.b8[6];
            t->h10 = a->u.b8[7];
            t->h12 = a->u.h[4];
            t->h14 = a->u.h[5];
            break;
        }
    case 0x59: {
            Ob_h5E04 **o = func_800309D0_h5E04(a->u.h[1]);
            if (o != 0) {
                Ob_h5E04 *q = *o;
                q->h22 = a->u.h[2];
                q->h2A = a->u.h[3] + 0x40;
                func_8009635C_h5E04(*o, a->u.h8, 0x20);
            }
            break;
        }
    case 0:
        func_801C6B0C_h5E04();
        break;
    case 1:
        func_801C7C64_h5E04();
        break;
    case 2:
        func_801C8128_h5E04();
        ret = func_8002CEB4_h5E04(2, a);
        break;
    default:
        ret = func_8002CEB4_h5E04(mode, a);
        break;
    }
    return ret;
}

s32 func_8001AAB8_b163() asm("func_8001AAB8");
s32 func_80033F20_b163(s32) asm("func_80033F20");

void func_801C63B0(s32 arg0) {
    if (func_8001AAB8_b163() != 0) {
        func_80033F20_b163(arg0);
    }
}

typedef struct { u8 r, g, b, c; } Cl_h63E4;
typedef struct { s32 w0; s16 h4, h6; Cl_h63E4 a, b; } Tk_h63E4;
extern s16 D_1F800010_h63E4 asm("D_1F800010");
extern Cl_h63E4 D_801CA8DC_h63E4 asm("D_801CA8DC");
extern void func_80033F20_h63E4(Tk_h63E4 *) asm("func_80033F20");
/* Blend the screen colour from a to b over h6 ticks. */
void func_801C63E4(Tk_h63E4 *t) {
    Cl_h63E4 c;

    if (D_1F800010_h63E4 != 0) {
        if (t->h6 != 0) {
            c.r = t->a.r + (t->b.r - t->a.r) * t->h4 / t->h6;
            c.g = t->a.g + (t->b.g - t->a.g) * t->h4 / t->h6;
            c.b = t->a.b + (t->b.b - t->a.b) * t->h4 / t->h6;
        }
        t->h4 += D_1F800010_h63E4;
        if (t->h6 < t->h4) {
            c = t->b;
            func_80033F20_h63E4(t);
        }
        D_801CA8DC_h63E4 = c;
    }
}

/* near-twin of func_8002E284 (0 immediates changed) */
u8 *f_3C630_a_b5(s32, void *) asm("func_8003C630");
void func_801C63E4_b5(void) asm("func_801C63E4");
void func_801C6518(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 *p = f_3C630_a_b5(0x10, func_801C63E4_b5);
    *(u16 *)(p + 4) = 0;
    p[0xC] = arg0;
    p[0xD] = arg1;
    p[0xE] = arg2;
    *(u16 *)(p + 6) = arg4;
}

typedef struct { u8 r, g, b, a; } C2C334_h6580;
extern C2C334_h6580 D_801CA8DC_h6580 asm("D_801CA8DC");
extern u8 D_801CA8E0_h6580 asm("D_801CA8E0");
void f_2C1C8_h6580(void *) asm("func_801C63E4");
u8 *f_3BE00_h6580(u8 *, void (*)(void *)) asm("func_8003BE00");
u8 *f_2E284_h6580(s32, s32, s32, s32, s32) asm("func_801C6518");
void f_33F20_h6580(void *) asm("func_80033F20");
void func_801C6580(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 *p = NULL;
again:
    while ((p = f_3BE00_h6580(p, f_2C1C8_h6580)) != NULL) {
        if (*(u32 *)p & 1) {
            f_33F20_h6580(p);
            goto again;
        }
    }
    if (D_801CA8DC_h6580.r == arg0 && D_801CA8DC_h6580.g == arg1 && D_801CA8DC_h6580.b == arg2 &&
        (D_801CA8E0_h6580 == arg3 || arg3 == -1)) {
        return;
    }
    p = f_2E284_h6580(arg0, arg1, arg2, arg3, arg4);
    *(u32 *)p |= 1;
    *(C2C334_h6580 *)(p + 8) = D_801CA8DC_h6580;
    if (arg3 != -1) {
        D_801CA8E0_h6580 = arg3;
    }
    f_2C1C8_h6580(p);
}

typedef struct { s16 x, y, w, h; } Rect_h66C4;
extern u16 D_1F800010_h66C4 asm("D_1F800010");
extern u16 D_801CA8EC_h66C4[] asm("D_801CA8EC");
extern u16 D_801CAAEC_h66C4[] asm("D_801CAAEC");
void func_80033F20_h66C4(s16 *) asm("func_80033F20");
void LoadImage_h66C4(Rect_h66C4 *, u16 *) asm("LoadImage");
#define gte_lddp_h66C4(r0) __asm__ volatile ("addu $12, %0, $0; mtc2 $12, $8" : : "r"(r0) : "$12")
#define gte_ldlvl_h66C4(r0) __asm__ volatile ("addu $12, %0, $0; lwc2 $9, 0($12); lwc2 $10, 4($12); lwc2 $11, 8($12)" : : "r"(r0) : "$12")
#define gte_gpf12_h66C4() __asm__ volatile ("nop; nop; gpf 1")
#define gte_stlvl_h66C4(r0) __asm__ volatile ("addu $12, %0, $0; swc2 $9, 0($12); swc2 $10, 4($12); swc2 $11, 8($12)" : : "r"(r0) : "$12", "memory")
/* Fades the 256-colour palette towards black as the timer runs out, then uploads it to VRAM. */
void func_801C66C4(s16 *obj) {
    s32 c[3];
    Rect_h66C4 rect;
    s32 level;
    s16 t;
    u16 *src;
    u16 *dst;
    s32 i;

    t = obj[0] += D_1F800010_h66C4;
    if (obj[1] < t) {
        level = 0;
        func_80033F20_h66C4(obj);
    } else {
        level = 0x100 - (t << 8) / obj[1];
    }
    src = D_801CA8EC_h66C4;
    dst = D_801CAAEC_h66C4;
    gte_lddp_h66C4(level << 4);
    i = 0;
    do {
        c[0] = *src & 0x1F;
        c[1] = *src & 0x3E0;
        c[2] = *src & 0x7C00;
        gte_ldlvl_h66C4(c);
        gte_gpf12_h66C4();
        gte_stlvl_h66C4(c);
        i++;
        src++;
        *dst++ = ((u16)c[0] & 0x1F) | ((u16)c[1] & 0x3E0) | ((u16)c[2] & 0x7C00) | 0x8000;
    } while (i != 0x100);
    rect.x = 0;
    rect.y = 0xEF;
    rect.w = 0x100;
    rect.h = 1;
    LoadImage_h66C4(&rect, D_801CAAEC_h66C4);
}

typedef struct { s16 t, max; s32 x4; } S6818_h6818;
extern s32 D_801CA668_h6818 asm("D_801CA668");
extern s32 D_801CA670_h6818 asm("D_801CA670");
extern s16 D_1F800010_h6818 asm("D_1F800010");
extern void func_80033F20_h6818() asm("func_80033F20");
void func_801C6818(S6818_h6818 *a0) {
    D_801CA668_h6818 = a0->x4;
    a0->t += D_1F800010_h6818;
    if (a0->t > a0->max) {
        D_801CA670_h6818 = 0x80;
        func_80033F20_h6818(a0);
    } else {
        D_801CA670_h6818 = (a0->t << 7) / a0->max;
    }
}

typedef struct { s16 t, max; s32 x4; } S6898_h6898;
typedef struct { u8 pad[0x18]; s32 x18; } T6898_h6898;
extern T6898_h6898 *D_801CA668_h6898 asm("D_801CA668");
extern s32 D_801CA670_h6898 asm("D_801CA670");
extern s16 D_1F800010_h6898 asm("D_1F800010");
extern void func_80033F20_h6898() asm("func_80033F20");
extern void func_80032D78_h6898() asm("func_80032D78");
void func_801C6898(S6898_h6898 *a0) {
    a0->t += D_1F800010_h6898;
    if (a0->t > a0->max) {
        D_801CA670_h6898 = 0;
        func_80033F20_h6898(a0);
        func_80032D78_h6898(D_801CA668_h6898->x18);
    } else {
        D_801CA670_h6898 = 0x80 - (a0->t << 7) / a0->max;
    }
}

typedef struct { s16 t, max; s32 x4; } S6920_h6920;
typedef struct { u8 pad[0x18]; s32 x18; } T6920_h6920;
extern T6920_h6920 *D_801CA668_h6920 asm("D_801CA668");
extern T6920_h6920 *D_8006B210_h6920 asm("D_8006B210");
extern s32 D_801CA66C_h6920 asm("D_801CA66C");
extern s16 D_1F800010_h6920 asm("D_1F800010");
extern void func_80033F20_h6920() asm("func_80033F20");
extern void func_80032D78_h6920() asm("func_80032D78");
void func_801C6920(S6920_h6920 *a0) {
    a0->t += D_1F800010_h6920;
    if (a0->t > a0->max) {
        D_801CA66C_h6920 = 0xFF;
        func_80033F20_h6920(a0);
        if (D_801CA668_h6920 != 0 && D_8006B210_h6920 != D_801CA668_h6920) {
            func_80032D78_h6920(D_8006B210_h6920->x18);
        }
    } else {
        D_801CA66C_h6920 = (a0->t * 255) / a0->max;
    }
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x46]; u16 h76; u8 p6[6]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; u8 p5[0x96]; u16 h146; } Kz_h69C0;
typedef struct { Kz_h69C0 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h69C0;
typedef struct { s16 h0, h2, h4, h6, h8, hA; Ac_h69C0 *wC; s16 h10, h12, h14; } Tk_h69C0;
extern s16 D_1F800010_h69C0 asm("D_1F800010");
extern Ac_h69C0 *D_801CA6AC_h69C0 asm("D_801CA6AC");
extern Ac_h69C0 *D_801CA6B0_h69C0 asm("D_801CA6B0");
extern void func_80033F20_h69C0(Tk_h69C0 *) asm("func_80033F20");
extern void func_80096888_h69C0(Kz_h69C0 *) asm("func_80096888");
extern void func_80094140_h69C0(Kz_h69C0 *) asm("func_80094140");
extern void func_80094318_h69C0(Kz_h69C0 *) asm("func_80094318");
extern void func_801C8708_h69C0(Kz_h69C0 *, s32, s32, s32, s32, s32, s32, s32) asm("func_801C8708");
void func_801C69C0(Tk_h69C0 *t) {
    Kz_h69C0 *k = t->wC->m;
    s32 n;

    k->h7E |= 0x800;
    t->h0 += D_1F800010_h69C0;
    if (t->h2 < t->h0) {
        func_80033F20_h69C0(t);
    } else {
        n = t->h4 * t->h0 / t->h2;
        func_80096888_h69C0(k);
        func_80094140_h69C0(k);
        func_80094318_h69C0(k);
        func_801C8708_h69C0(k, n + t->h6, t->h6, t->h8, t->hA, t->h10, t->h12, t->h14);
    }
    if (D_801CA6AC_h69C0 != 0) {
        D_801CA6AC_h69C0->h8 += D_1F800010_h69C0;
    }
    if (D_801CA6B0_h69C0 != 0) {
        D_801CA6B0_h69C0->h8 += D_1F800010_h69C0;
    }
}

typedef struct { s16 x, y, w, h; } Rc_h6B0C;
typedef struct { u8 p[0x7E]; u16 h7E; u8 p1[0xC6]; s16 h146; } Kz_h6B0C;
typedef struct { Kz_h6B0C *m; } Ac_h6B0C;
extern Ac_h6B0C *func_80030934_h6B0C(s32) asm("func_80030934");
extern Ac_h6B0C *func_800309D0_h6B0C(s32) asm("func_800309D0");
extern void func_80029C68_h6B0C(void *) asm("func_80029C68");
extern void func_8002E5B8_h6B0C() asm("func_8002E5B8");
extern s32 func_80041F0C_h6B0C(s32, s32) asm("func_80041F0C");
extern s32 func_80041F6C_h6B0C(s32) asm("func_80041F6C");
extern void StoreImage_h6B0C(Rc_h6B0C *, void *) asm("StoreImage");
extern s32 func_8003D8F4_h6B0C(s32, s32, s32) asm("func_8003D8F4");
extern u8 D_801CA6B4_h6B0C[] asm("D_801CA6B4");
extern s32 D_801CA6AC_h6B0C asm("D_801CA6AC");
extern s32 D_801CA6B0_h6B0C asm("D_801CA6B0");
extern u8 D_801CA8EC_h6B0C[] asm("D_801CA8EC");
extern s32 D_801CA8E4_h6B0C asm("D_801CA8E4");
extern u8 D_801CA8E8_h6B0C asm("D_801CA8E8");
extern u8 D_8006B440_h6B0C asm("D_8006B440");
extern u8 D_8006B43E_h6B0C asm("D_8006B43E");
void func_801C6B0C(void) {
    Rc_h6B0C r;
    Rc_h6B0C unused;
    s32 i = 0;
    s32 e;
    Ac_h6B0C *ac;

    while ((ac = func_80030934_h6B0C(i++)) != 0) {
        ac->m->h7E |= 1;
    }
    func_80029C68_h6B0C(D_801CA6B4_h6B0C);
    func_8002E5B8_h6B0C();
    e = func_80041F0C_h6B0C(0xA, 0x3065696B);
    if (e != 0) {
        D_801CA6AC_h6B0C = func_80041F6C_h6B0C(e);
    }
    e = func_80041F0C_h6B0C(0xA, 0x3165696B);
    if (e != 0) {
        D_801CA6B0_h6B0C = func_80041F6C_h6B0C(e);
    }
    func_800309D0_h6B0C(0)->m->h146 = 8;
    r.x = 0;
    r.y = 0xEF;
    r.w = 0x100;
    r.h = 1;
    StoreImage_h6B0C(&r, D_801CA8EC_h6B0C);
    D_801CA8E4_h6B0C = func_8003D8F4_h6B0C(0x8120, 1, 1);
    D_801CA8E8_h6B0C = D_8006B440_h6B0C;
    D_8006B43E_h6B0C = 0;
    D_8006B440_h6B0C = 0;
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x46]; u16 h76; u8 p6[6]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; u8 p5[0x96]; u16 h146; } Kz_h6C30;
typedef struct { Kz_h6C30 *m; s16 h4, h6, h8, hA, hC, hE; u8 p10[4]; u32 w14; } Ac_h6C30;
extern Ac_h6C30 *func_80030934_h6C30(s32) asm("func_80030934");
extern void func_80096888_h6C30(Kz_h6C30 *) asm("func_80096888");
extern void func_80094140_h6C30(Kz_h6C30 *) asm("func_80094140");
extern void func_80094318_h6C30(Kz_h6C30 *) asm("func_80094318");
extern Kz_h6C30 *D_8006B480_h6C30 asm("D_8006B480");
extern void func_8009B1A0_h6C30(Kz_h6C30 *) asm("func_8009B1A0");
extern void func_80096354_h6C30(Kz_h6C30 *, s16) asm("func_80096354");
extern u16 D_1F800010_h6C30 asm("D_1F800010");
extern void func_800B42B8_h6C30(Kz_h6C30 *) asm("func_800B42B8");
void func_801C6C30(void) {
    Ac_h6C30 *ac;
    Kz_h6C30 *k;
    s32 i;

    i = 0;
    while ((ac = func_80030934_h6C30(i++)) != 0) {
        if (!(ac->m->h7E & 0x800) && ((ac->w14 >> 1) & 1)) {
            func_80096888_h6C30(ac->m);
        }
    }
    i = 0;
    while ((ac = func_80030934_h6C30(i++)) != 0) {
        if (!(ac->m->h7E & 0x800) && ((ac->w14 >> 1) & 1)) {
            func_80094140_h6C30(ac->m);
        }
    }
    i = 0;
    while ((ac = func_80030934_h6C30(i++)) != 0) {
        if (!(ac->m->h7E & 0x800) && ((ac->w14 >> 1) & 1)) {
            func_80094318_h6C30(ac->m);
        }
    }
    k = D_8006B480_h6C30;
    if (k != 0) {
        func_8009B1A0_h6C30(k);
        func_80096354_h6C30(D_8006B480_h6C30, D_1F800010_h6C30 * D_8006B480_h6C30->h2A);
        if (!(k->h7E & 1)) {
            func_80096888_h6C30(D_8006B480_h6C30);
            func_80094140_h6C30(D_8006B480_h6C30);
            func_80094318_h6C30(D_8006B480_h6C30);
            func_800B42B8_h6C30(D_8006B480_h6C30);
        }
    }
}

#define gte_ldv3_h6DF8(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12); lwc2 $2, 0($13); lwc2 $3, 4($13); lwc2 $4, 0($14); lwc2 $5, 4($14)" : : : "$12", "$13", "$14", "$15"); }
#define gte_rtpt_h6DF8() __asm__ volatile ("nop; nop; rtpt")
#define gte_stsxy3_h6DF8(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $12, 0($12); swc2 $13, 0($13); swc2 $14, 0($14)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stflg_h6DF8(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("cfc2 $13, $31; nop; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
typedef struct { s16 x, y, z, w; } Sv_h6DF8;
typedef struct { s16 x, y; } Xy_h6DF8;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h6DF8;
typedef struct { u8 p[0x18]; s32 x18, y1C, z20; } Bn_h6DF8;
typedef struct { u8 p[0x7E]; u16 h7E; u8 p0[4]; s32 x84, y88, z8C; u8 p1[0x14]; Sv_h6DF8 hA4; u8 p2[8]; Bn_h6DF8 *wB4; u8 p3[0x12C]; Sv_h6DF8 lo, hi; } Kz_h6DF8;
typedef struct { Kz_h6DF8 *w0; u8 p[0x10]; u32 w14; } En_h6DF8;
extern Mt_h6DF8 D_8006B3C0_h6DF8 asm("D_8006B3C0");
extern Mt_h6DF8 *D_800A1274_h6DF8 asm("D_800A1274");
extern s32 D_8007EE0C_h6DF8 asm("D_8007EE0C");
extern Kz_h6DF8 *D_8006B480_h6DF8 asm("D_8006B480");
extern En_h6DF8 *func_80030934_h6DF8(s32) asm("func_80030934");
extern void RotMatrix_h6DF8(Sv_h6DF8 *, Mt_h6DF8 *) asm("RotMatrix");
extern void CompMatrix_h6DF8(Mt_h6DF8 *, Mt_h6DF8 *, Mt_h6DF8 *) asm("CompMatrix");
extern void SetRotMatrix_h6DF8(Mt_h6DF8 *) asm("SetRotMatrix");
extern void SetTransMatrix_h6DF8(Mt_h6DF8 *) asm("SetTransMatrix");
extern void func_8009950C_h6DF8(Kz_h6DF8 *, s32) asm("func_8009950C");
extern void func_80094118_h6DF8(Kz_h6DF8 *, s32) asm("func_80094118");
extern void func_801C6DF8_h6DF8(void) asm("func_801C6DF8");
void func_801C6DF8_h6DF8(void) {
    Kz_h6DF8 *list[16];
    Mt_h6DF8 m;
    s32 pad[4];
    Sv_h6DF8 v[3];
    s32 pad2[18];
    Xy_h6DF8 sxy[3];
    s32 pad3[8];
    s32 flg;
    s32 i, j, k;
    s16 cnt;
    En_h6DF8 *e;
    Kz_h6DF8 *o;

    i = 0;
    cnt = 0;
    while ((e = func_80030934_h6DF8(i++)) != 0) {
        if (!((e->w14 >> 1) & 1)) continue;
        o = e->w0;
        if (o->h7E & 0x800) continue;
        D_8006B3C0_h6DF8.t[0] = o->wB4->x18;
        D_8006B3C0_h6DF8.t[1] = 0;
        D_8006B3C0_h6DF8.t[2] = o->wB4->z20;
        RotMatrix_h6DF8(&o->hA4, &m);
        m.t[0] = o->x84 >> 12;
        m.t[1] = o->y88 >> 12;
        m.t[2] = o->z8C >> 12;
        CompMatrix_h6DF8(&m, &D_8006B3C0_h6DF8, &m);
        CompMatrix_h6DF8(D_800A1274_h6DF8, &m, &m);
        SetRotMatrix_h6DF8(&m);
        SetTransMatrix_h6DF8(&m);
        for (j = 0; j != 4; j++) {
            switch (j) {
            case 0:
                v[0].x = o->hi.x;
                v[0].y = 0;
                v[0].z = o->lo.z;
                v[1].x = o->lo.x;
                v[1].y = 0;
                v[1].z = o->lo.z;
                v[2].x = o->hi.x;
                v[2].y = 0;
                v[2].z = o->hi.z;
                break;
            case 1:
                v[0].x = o->lo.x;
                v[0].y = 0;
                v[0].z = o->hi.z;
                v[1].x = o->hi.x;
                v[1].y = o->lo.y;
                v[1].z = o->hi.z;
                v[2].x = o->lo.x;
                v[2].y = o->lo.y;
                v[2].z = o->hi.z;
                break;
            case 2:
                v[0].x = o->hi.x;
                v[0].y = o->lo.y;
                v[0].z = o->lo.z;
                v[1].x = o->lo.x;
                v[1].y = o->lo.y;
                v[1].z = o->lo.z;
                v[2].x = 0;
                v[2].y = o->lo.y / 2;
                v[2].z = 0;
                break;
            case 3:
                v[0].x = o->hi.x;
                v[0].y = o->lo.y / 2;
                v[0].z = 0;
                v[1].x = o->lo.x;
                v[1].y = o->lo.y / 2;
                v[1].z = 0;
                v[2].x = 0;
                v[2].y = o->lo.y / 2;
                v[2].z = o->lo.z;
                break;
            }
            gte_ldv3_h6DF8(&v[0], &v[1], &v[2]);
            gte_rtpt_h6DF8();
            gte_stsxy3_h6DF8(&sxy[0], &sxy[1], &sxy[2]);
            gte_stflg_h6DF8(&flg);
            if (flg & 0x40000000) continue;
            for (k = 0; k != 3; k++) {
                if ((sxy[k].x > -0x20 && sxy[k].x < 0x160) && (sxy[k].y > -0x20 && sxy[k].y < 0x100)) {
                    list[cnt++] = o;
                    goto next;
                }
            }
        }
    next:;
    }
    for (i = 0; i != cnt; i++) {
        func_8009950C_h6DF8(list[i], D_8007EE0C_h6DF8);
    }
    for (i = 0; i != cnt; i++) {
        o = list[i];
        o->h7E &= 0xFFFE;
        func_80094118_h6DF8(o, D_8007EE0C_h6DF8);
        o->h7E |= 1;
    }
    if (D_8006B480_h6DF8 != 0) {
        func_80094118_h6DF8(D_8006B480_h6DF8, D_8007EE0C_h6DF8);
    }
}

s32 func_801C72A8(u8 *arg0) {
    s32 var_v0;
    s32 var_v1;

    var_v0 = *(s32 *)(arg0 + 0x10);
    if (var_v0 <= 0) {
        var_v1 = 0;
        if (var_v0 != 0) {
            do {
                var_v0 = *(s32 *)var_v0; /* m2c-fix */
                var_v1 += 1;
            } while (var_v0 != 0);
        }
        var_v0 = var_v1;
    }
    return var_v0;
}

typedef struct { s16 x, y, z, w; } Sv_h72DC;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h72DC;
typedef struct { s32 x, y, z, w; } Vc_h72DC;
extern Sv_h72DC D_8006B21C_h72DC asm("D_8006B21C");
extern Sv_h72DC D_8006B214_h72DC asm("D_8006B214");
extern Sv_h72DC D_8006B224_h72DC asm("D_8006B224");
extern u16 D_8006B22C_h72DC asm("D_8006B22C");
extern Mt_h72DC *D_8007ED6C_h72DC asm("D_8007ED6C");
extern s32 func_80027684_h72DC(s32, s32) asm("func_80027684");
extern void RotMatrix_h72DC(Sv_h72DC *, Mt_h72DC *) asm("RotMatrix");
extern void ApplyMatrixSV_h72DC(Mt_h72DC *, Sv_h72DC *, Sv_h72DC *) asm("ApplyMatrixSV");
extern void func_8003276C_h72DC(Mt_h72DC *, Sv_h72DC *, Sv_h72DC *, Sv_h72DC *) asm("func_8003276C");
/* Rebuild the view matrix with the camera rolled by D_8006B22C_h72DC. */
void func_801C72DC(void) {
    Sv_h72DC up;
    Sv_h72DC r;
    Vc_h72DC d;
    Mt_h72DC m;

    d.x = D_8006B21C_h72DC.x - D_8006B214_h72DC.x;
    d.y = D_8006B21C_h72DC.y - D_8006B214_h72DC.y;
    d.z = D_8006B21C_h72DC.z - D_8006B214_h72DC.z;
    r.y = func_80027684_h72DC(-d.x, -d.z);
    r.x = 0;
    r.z = D_8006B22C_h72DC << 2;
    RotMatrix_h72DC(&r, &m);
    up.x = 0;
    up.y = 0x1000;
    up.z = 0;
    ApplyMatrixSV_h72DC(&m, &up, &D_8006B224_h72DC);
    func_8003276C_h72DC(&m, &D_8006B214_h72DC, &D_8006B21C_h72DC, &D_8006B224_h72DC);
    *D_8007ED6C_h72DC = m;
}

typedef struct { s16 x, y, z, w; } S4_h7408;
typedef struct { s32 x, y, z, w; } V4_h7408;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h7408;
typedef struct { u32 f0 : 1, f1 : 3, f4 : 1, f5 : 1, f6 : 1, f7 : 25; s16 h4, h6, h8, hA; u8 bC, bD, bE, bF; s32 w10; s16 h14[4]; } Cm_h7408;
typedef struct { s32 w0; Cm_h7408 *w4; s32 w8, wC, w10; s16 h14, h16; s32 w18; Mt_h7408 m; } Sc_h7408;
typedef struct { u8 p[0x1F4]; s16 h1F4; } Ob_h7408;
extern void func_801C7408_h7408(Sc_h7408 *) asm("func_801C7408");
extern s32 func_801C72A8_h7408(Cm_h7408 *) asm("func_801C72A8");
extern void func_800314D4_h7408(void *, s32 *, s32 *, s32 *, s32, s32, s32) asm("func_800314D4");
extern Ob_h7408 *func_800321B8_h7408(Mt_h7408 *, s32, s32, s32, s32, s32) asm("func_800321B8");
extern void ScaleMatrix_h7408(Mt_h7408 *, V4_h7408 *) asm("ScaleMatrix");
extern s32 func_8002B1CC_h7408(s32, s32) asm("func_8002B1CC");
extern void func_8002E948_h7408(s32, u16, S4_h7408 *) asm("func_8002E948");
extern void ApplyMatrixSV_h7408(Mt_h7408 *, S4_h7408 *, S4_h7408 *) asm("ApplyMatrixSV");
extern void func_80032EB4_h7408(S4_h7408 *, S4_h7408 *, s32) asm("func_80032EB4");
extern S4_h7408 D_8006B214_h7408 asm("D_8006B214");
extern S4_h7408 D_8006B21C_h7408 asm("D_8006B21C");
extern u16 D_8006B22C_h7408 asm("D_8006B22C");
extern void Square0_h7408(V4_h7408 *, V4_h7408 *) asm("Square0");
extern s32 SquareRoot0_h7408(s32) asm("SquareRoot0");
extern s32 func_80027684_h7408(s32, s32) asm("func_80027684");
extern s32 func_80025114_h7408(s32) asm("func_80025114");
extern s32 func_80025044_h7408(s32) asm("func_80025044");
extern void func_800267A4_h7408(s32) asm("func_800267A4");
extern void func_801C72DC_h7408(void) asm("func_801C72DC");
extern Mt_h7408 D_8007ED70_h7408 asm("D_8007ED70");
extern s8 D_8006B3EF_h7408 asm("D_8006B3EF");
extern u8 D_8006B3F4_h7408 asm("D_8006B3F4");
extern void func_8003F884_h7408(s32 *, s32) asm("func_8003F884");
extern void func_8002FE30_h7408(char *, s32 *) asm("func_8002FE30");
extern char D_801CA4E4_h7408[] asm("D_801CA4E4");
extern u8 D_8006B238_h7408 asm("D_8006B238");
extern void func_8003D504_h7408(s32) asm("func_8003D504");
void func_801C7408_h7408(Sc_h7408 *s) {
    Cm_h7408 *c = s->w4;
    S4_h7408 v;
    V4_h7408 d, e;
    S4_h7408 q;
    s32 tmp[2];
    Ob_h7408 *o;
    s32 t, a;

    if (s->w8 == 0) {
        if (c->w10 < 0) {
            func_800314D4_h7408((void *)c->w10, &s->w8, &s->wC, &s->w10, c->h8, func_801C72A8_h7408(c), 1);
        } else {
            func_800314D4_h7408(c->h14, &s->w8, &s->wC, &s->w10, c->h8, func_801C72A8_h7408(c), 0);
        }
    }
    if (c->f0) {
        o = func_800321B8_h7408(&s->m, c->bC, c->bD, c->bE, c->bF, 0);
        if (c->f5 && o != 0) {
            d.x = o->h1F4;
            d.y = o->h1F4;
            d.z = o->h1F4;
            ScaleMatrix_h7408(&s->m, &d);
        }
    }
    t = func_8002B1CC_h7408(s->h14, c->h6);
    func_8002E948_h7408(s->w8, t, &v);
    ApplyMatrixSV_h7408(&s->m, &v, &v);
    v.x += s->m.t[0];
    v.y += s->m.t[1];
    v.z += s->m.t[2];
    func_80032EB4_h7408(&D_8006B214_h7408, &v, c->hA);
    if (c->f6) {
        d.x = D_8006B214_h7408.x;
        d.y = 0;
        d.z = D_8006B214_h7408.z;
        Square0_h7408(&d, &e);
        if (SquareRoot0_h7408(e.x + e.z) > 0x1800) {
            a = func_80027684_h7408(D_8006B214_h7408.z, D_8006B214_h7408.x);
            D_8006B214_h7408.x = func_80025114_h7408(a) * 0x1800 / 0x1000;
            D_8006B214_h7408.z = func_80025044_h7408(a) * 0x1800 / 0x1000;
        }
    }
    func_8002E948_h7408(s->wC, t, &v);
    ApplyMatrixSV_h7408(&s->m, &v, &v);
    v.x += s->m.t[0];
    v.y += s->m.t[1];
    v.z += s->m.t[2];
    func_80032EB4_h7408(&D_8006B21C_h7408, &v, c->hA);
    func_8002E948_h7408(s->w10, t, &v);
    func_800267A4_h7408(v.x);
    D_8006B22C_h7408 = v.y;
    if (!c->f4 && c->bC != 0) {
        if (D_8006B214_h7408.y > 0) {
            D_8006B214_h7408.y = 0;
        }
    }
    func_801C72DC_h7408();
    if (!c->f4 && c->bC != 0) {
        q.x = D_8006B214_h7408.x;
        q.y = D_8006B214_h7408.y;
        q.z = D_8006B214_h7408.z;
        q.y = 0;
        ApplyMatrixSV_h7408(&D_8007ED70_h7408, &q, &q);
        q.x += D_8007ED70_h7408.t[0];
        q.y += D_8007ED70_h7408.t[1];
        q.z += D_8007ED70_h7408.t[2];
        if (q.y < 0x100) {
            D_8007ED70_h7408.t[1] += 0x100;
            D_8007ED70_h7408.t[1] -= q.y;
        }
    }
    if (D_8006B3EF_h7408 != 0 && D_8006B3F4_h7408 != 0) {
        func_8003F884_h7408(tmp, 8);
        tmp[0] = s->w18;
        func_8002FE30_h7408(D_801CA4E4_h7408, tmp);
    }
    if (D_8006B238_h7408 == 0) {
        if (s->w8 != 0) {
            func_8003D504_h7408(s->w8);
            s->w8 = 0;
        }
        if (s->wC != 0) {
            func_8003D504_h7408(s->wC);
            s->wC = 0;
        }
        if (s->w10 != 0) {
            func_8003D504_h7408(s->w10);
            s->w10 = 0;
        }
    }
}

typedef struct { s16 x, y, w, h; } Rc_h78BC;
typedef struct { u8 p[3]; u8 n; u32 c[2]; } Dr_h78BC;
typedef struct { u32 tag; u8 r, g, b, code; s16 x, y, w, h; } Tl_h78BC;
typedef struct { Rc_h78BC disp; Rc_h78BC screen; u8 p[4]; } De_h78BC;
extern u8 *D_1F800014_h78BC asm("D_1F800014");
extern u32 *D_8007EE0C_h78BC asm("D_8007EE0C");
extern u32 *D_8007EDFC_h78BC asm("D_8007EDFC");
extern void AddPrim_h78BC(void *, void *) asm("AddPrim");
extern void GetDispEnv_h78BC(De_h78BC *) asm("GetDispEnv");
extern void SetDrawMove_h78BC(void *, Rc_h78BC *, s32, s32) asm("SetDrawMove");
extern void func_80011694_h78BC(void *) asm("func_80011694");
/* Copy the shown frame aside, then clear the screen to black. */
void func_801C78BC(void) {
    Rc_h78BC r;
    De_h78BC d;
    Dr_h78BC *p;
    void *q;
    Tl_h78BC *t;

    p = (Dr_h78BC *)D_1F800014_h78BC;
    D_1F800014_h78BC += 0xC;
    p->n = 2;
    p->c[0] = 0xE6000000;
    p->c[1] = 0;
    AddPrim_h78BC(D_8007EE0C_h78BC, p);
    GetDispEnv_h78BC(&d);
    r = d.disp;
    q = D_1F800014_h78BC;
    D_1F800014_h78BC += 0x18;
    SetDrawMove_h78BC(q, &r, 0x1C0, 0x100);
    AddPrim_h78BC(D_8007EE0C_h78BC, q);
    p = (Dr_h78BC *)D_1F800014_h78BC;
    D_1F800014_h78BC += 0xC;
    p->n = 2;
    p->c[0] = 0xE6000001;
    p->c[1] = 0;
    AddPrim_h78BC(D_8007EE0C_h78BC, p);
    t = (Tl_h78BC *)D_1F800014_h78BC;
    D_1F800014_h78BC += 0x10;
    func_80011694_h78BC(t);
    t->r = t->g = t->b = 0;
    t->x = 0;
    t->y = 0;
    t->w = 0x140;
    t->h = 0xE0;
    AddPrim_h78BC(D_8007EDFC_h78BC + 3, t);
}

typedef struct { s16 x, y, w, h; } Rc_h79EC;
typedef struct { u8 t0, t1, t2, len, r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } F4_h79EC;
extern u8 *D_1F800014_h79EC asm("D_1F800014");
extern void func_80011574_h79EC(void *) asm("func_80011574");
extern void func_800114A4_h79EC(void *, s32) asm("func_800114A4");
extern u16 GetTPage_h79EC(s32, s32, s32, s32) asm("GetTPage");
extern void AddPrim_h79EC(void *, void *) asm("AddPrim");
extern u8 *D_1F80000C_h79EC asm("D_1F80000C");
extern u8 D_801CA670_h79EC asm("D_801CA670");
extern u8 *D_8007EE0C_h79EC asm("D_8007EE0C");
void func_801C79EC(void) {
    Rc_h79EC r;
    s32 pad[10];
    s32 n, w, h, m;
    s32 i, j;

    r.x = 0x1C0;
    r.y = 0x100;
    r.w = 0x140;
    r.h = 0xE0;
    w = 0x140;
    h = 0xE0;
    m = 0xE0;
    n = 0x40;
    if (D_1F800014_h79EC + w / n * sizeof(F4_h79EC) >= D_1F80000C_h79EC) {
        return;
    }
    for (i = 0; i < w / n; i++) {
        for (j = 0; j < h / m; j++) {
            s32 x, y;
            F4_h79EC *p = (F4_h79EC *)D_1F800014_h79EC;
            D_1F800014_h79EC = (u8 *)(p + 1);
            x = i * n;
            y = j * m;
            func_80011574_h79EC(p);
            func_800114A4_h79EC(p, 0);
p->r0 = D_801CA670_h79EC;
p->g0 = D_801CA670_h79EC;
p->b0 = D_801CA670_h79EC;
p->code |= 2;
            p->u0 = (r.x + x) & 0x3F;
            p->v0 = r.y + y;
            p->u1 = ((r.x + x) & 0x3F) + n;
            p->v1 = r.y + y;
            p->u2 = (r.x + x) & 0x3F;
            p->v2 = r.y + y + m;
            p->u3 = ((r.x + x) & 0x3F) + n;
            p->v3 = r.y + y + m;
            p->x0 = x;
            p->y0 = y;
            p->x1 = x + n;
            p->y1 = y;
            p->x2 = x;
            p->y2 = y + m;
            p->x3 = x + n;
            p->y3 = y + m;
            p->tpage = GetTPage_h79EC(2, 1, r.x + x, r.y);
            AddPrim_h79EC(D_8007EE0C_h79EC, p);
        }
    }
}

typedef struct { u8 p[0x70]; u32 ot[0x1000]; u8 p1[0x20]; } Db_h7C64;
typedef struct Ev_h7C64 { u32 next : 16, mid : 15, used : 1; u32 w4; void (*fn_h7C64)(void *); u8 data[4]; } Ev_h7C64;
typedef struct { u32 tag; u8 r, g, b, code; s16 x, y, w, h; } Tl_h7C64;
typedef struct Tk_h7C64 { struct Tk_h7C64 *next; } Tk_h7C64;
extern void func_801C7C64_h7C64(void) asm("func_801C7C64");
extern Tk_h7C64 *D_801CA668_h7C64 asm("D_801CA668");
extern s16 D_1F800010_h7C64 asm("D_1F800010");
extern Tk_h7C64 *D_8006B210_h7C64 asm("D_8006B210");
extern u8 D_8006B43C_h7C64 asm("D_8006B43C");
extern Db_h7C64 *D_801CA8E4_h7C64 asm("D_801CA8E4");
extern u32 *D_8007EE0C_h7C64 asm("D_8007EE0C");
extern u32 *D_8007EDFC_h7C64 asm("D_8007EDFC");
extern u32 *D_801CA850_h7C64 asm("D_801CA850");
extern u32 *D_801CA854_h7C64 asm("D_801CA854");
extern Db_h7C64 *D_801CA84C_h7C64 asm("D_801CA84C");
extern void func_800307F8_h7C64(u32 *) asm("func_800307F8");
extern void ClearOTagR_h7C64(u32 *, s32) asm("ClearOTagR");
extern void func_801C6C30_h7C64(void) asm("func_801C6C30");
extern s32 D_1F800008_h7C64 asm("D_1F800008");
extern void func_801C6DF8_h7C64(void) asm("func_801C6DF8");
extern Tl_h7C64 *D_1F800014_h7C64 asm("D_1F800014");
extern void func_80011694_h7C64(Tl_h7C64 *) asm("func_80011694");
extern void func_80011474_h7C64(Tl_h7C64 *, s32) asm("func_80011474");
extern u8 D_801CA66C_h7C64 asm("D_801CA66C");
extern void AddPrim_h7C64(u32 *, void *) asm("AddPrim");
extern u8 D_8006B410_h7C64[] asm("D_8006B410");
extern void func_8003CCF8_h7C64(u32 *, u8 *) asm("func_8003CCF8");
extern void func_801C79EC_h7C64(void) asm("func_801C79EC");
extern u32 D_801CA8DC_h7C64 asm("D_801CA8DC");
extern u8 D_801CA8E0_h7C64 asm("D_801CA8E0");
extern void func_8003C354_h7C64(u32 *, s32, u32 *) asm("func_8003C354");
extern void DrawOTag_h7C64(u32 *) asm("DrawOTag");
extern void func_8009C718_h7C64(void) asm("func_8009C718");
extern void func_801C7408_h7C64(Tk_h7C64 *) asm("func_801C7408");
extern void func_801C78BC_h7C64(void) asm("func_801C78BC");
#define BEGIN_FRAME \
    D_1F800010_h7C64 = 0; \
    D_801CA850_h7C64 = D_8007EE0C_h7C64; \
    D_801CA854_h7C64 = D_8007EDFC_h7C64; \
    D_801CA84C_h7C64 = &D_801CA8E4_h7C64[D_8006B43C_h7C64]; \
    D_8007EDFC_h7C64 = D_8007EE0C_h7C64 = D_801CA84C_h7C64->ot; \
    func_800307F8_h7C64(&D_801CA84C_h7C64->ot[2]); \
    ClearOTagR_h7C64(D_8007EE0C_h7C64, 0x1000)
#define RUN_FRAME \
    func_801C6C30_h7C64(); \
    if (D_1F800008_h7C64 != 0) { \
        e = (Ev_h7C64 *)(D_1F800008_h7C64 + 4); \
        while (e->next != 0) { \
            nx = (Ev_h7C64 *)(e->next * 4 + D_1F800008_h7C64); \
            if (e->used) { \
                e->fn_h7C64(e->data); \
            } \
            e = nx; \
        } \
    } \
    func_801C6DF8_h7C64(); \
    t = D_1F800014_h7C64; \
    D_1F800014_h7C64 = t + 1; \
    func_80011694_h7C64(t); \
    func_80011474_h7C64(t, 1); \
    t->r = t->g = t->b = D_801CA66C_h7C64; \
    t->x = 0; \
    t->y = 0; \
    t->w = 0x140; \
    t->h = 0xE0; \
    AddPrim_h7C64(D_8007EE0C_h7C64 + 2, t); \
    func_8003CCF8_h7C64(D_8007EE0C_h7C64 + 2, D_8006B410_h7C64); \
    func_801C79EC_h7C64(); \
    ot = D_8007EE0C_h7C64; \
    if (D_801CA8DC_h7C64 & 0xFFFFFF) { \
        func_8003C354_h7C64(&D_801CA8DC_h7C64, D_801CA8E0_h7C64, ot); \
    } \
    DrawOTag_h7C64(D_8007EE0C_h7C64 + 0xFFF)
#define END_FRAME \
    D_1F800010_h7C64 = save; \
    D_8007EE0C_h7C64 = D_801CA850_h7C64; \
    D_8007EDFC_h7C64 = D_801CA854_h7C64
void func_801C7C64_h7C64(void) {
    s32 save = D_1F800010_h7C64;
    Tk_h7C64 *a = D_801CA668_h7C64;
    Tk_h7C64 *p, *x;
    u32 *ot;
    Ev_h7C64 *e, *nx;
    Tl_h7C64 *t;

    if (a != 0) {
        p = D_8006B210_h7C64;
        if (p != 0 && p != a) {
            x = a;
            while (p != 0) {
                if (p == x) {
                    goto found;
                }
                p = p->next;
            }
        }
        D_801CA668_h7C64 = 0;
        BEGIN_FRAME;
        RUN_FRAME;
        END_FRAME;
        func_8009C718_h7C64();
        func_801C6C30_h7C64();
        func_801C6DF8_h7C64();
        return;
found:
        BEGIN_FRAME;
        func_8009C718_h7C64();
        RUN_FRAME;
        END_FRAME;
        func_801C7408_h7C64(D_801CA668_h7C64);
        func_8009C718_h7C64();
        func_801C6C30_h7C64();
        func_801C6DF8_h7C64();
        func_801C78BC_h7C64();
    } else {
        func_8009C718_h7C64();
        func_801C6C30_h7C64();
        func_801C6DF8_h7C64();
        {
        u32 *o2 = D_8007EE0C_h7C64;
        if (D_801CA8DC_h7C64 & 0xFFFFFF) {
            func_8003C354_h7C64(&D_801CA8DC_h7C64, D_801CA8E0_h7C64, o2);
        }
        }
    }
}

s32 func_80029C94_b165(s32 *) asm("func_80029C94");
u8 **func_80030934_b165(s32) asm("func_80030934");
s32 func_8003D504_b165(s32) asm("func_8003D504");
extern s8 D_8006B43E_b165 asm("D_8006B43E");
extern u8 D_8006B440_b165 asm("D_8006B440");
extern s32 D_801CA6B4_b165 asm("D_801CA6B4");
extern s32 D_801CA8E4_b165 asm("D_801CA8E4");
extern u8 D_801CA8E8_b165 asm("D_801CA8E8");

void func_801C8128(void) {
    s32 temp_a0;
    s32 var_s0;
    u8 *temp_v1;
    u8 **temp_v0;

    var_s0 = 0;
loop_1:
    temp_a0 = var_s0;
    var_s0 += 1;
    temp_v0 = func_80030934_b165(temp_a0);
    if (temp_v0 != NULL) {
        temp_v1 = *temp_v0;
        *(u16 *)(temp_v1 + 0x7E) = (u16) (*(u16 *)(temp_v1 + 0x7E) & 0xFFFE);
        goto loop_1;
    }
    func_80029C94_b165(&D_801CA6B4_b165);
    if (D_801CA8E4_b165 != 0) {
        func_8003D504_b165(D_801CA8E4_b165);
        D_801CA8E4_b165 = 0;
    }
    D_8006B43E_b165 = 1;
    D_8006B440_b165 = D_801CA8E8_b165;
}

typedef struct { s16 vx, vy, vz, pad; } SV_h638C_h81BC;
typedef struct { SV_h638C_h81BC v[4]; u8 uv[8]; u16 tpage, clut, clut2; u8 quad; } Def_h638C_h81BC;
typedef struct { u8 pad[0x1C]; Def_h638C_h81BC *def; u8 pad2[0x74 - 0x20]; u32 col; u8 pad3[6]; s16 zofs; } Obj_h638C_h81BC;
typedef struct { u32 tag; u32 col; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; } Ft3_h638C_h81BC;
typedef struct { u32 tag; u32 col; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } Ft4_h638C_h81BC;
extern u8 *D_1F800014_h81BC asm("D_1F800014");
extern u8 *D_1F80000C_h81BC asm("D_1F80000C");
extern u8 D_8006B3EE_h81BC asm("D_8006B3EE");
extern u32 *D_8007EE0C_h81BC asm("D_8007EE0C");
u8 func_80037E68_h81BC(Obj_h638C_h81BC *) asm("func_80037E68");
void func_80011574_h81BC(void *) asm("func_80011574");
void func_800114F4_h81BC(void *) asm("func_800114F4");
void func_80011474_h81BC(void *, s32) asm("func_80011474");
void func_800114A4_h81BC(void *, s32) asm("func_800114A4");
void AddPrim_h638C_h81BC(void *, void *) asm("AddPrim");
#define gte_ldv3_h638C_h81BC(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12); lwc2 $2, 0($13); lwc2 $3, 4($13); lwc2 $4, 0($14); lwc2 $5, 4($14)" : : : "$12", "$13", "$14", "$15"); }
#define gte_ldv0_h638C_h81BC(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12)" : : : "$12", "$13", "$14", "$15"); }
#define gte_rtpt_h638C_h81BC() __asm__ volatile ("nop; nop; rtpt")
#define gte_rtps_h638C_h81BC() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy3_h638C_h81BC(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $12, 0($12); swc2 $13, 0($13); swc2 $14, 0($14)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stsxy_h638C_h81BC(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $14, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stflg_h638C_h81BC(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("cfc2 $13, $31; nop; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stszotz_h638C_h81BC(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("mfc2 $13, $19; nop; sra $13, $13, 2; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
typedef struct { u32 addr : 24; u32 len : 8; } Tag_h638C_h81BC;
/* Draw one textured triangle or quad twice: additive first, then a subtractive copy with its own clut. */
void func_801C81BC(Obj_h638C_h81BC *obj) {
    s32 flag, otz;
    Def_h638C_h81BC *def;
    u32 *ot;

    if (func_80037E68_h81BC(obj)) {
        return;
    }
    def = obj->def;
    if (def->quad) {
        Ft4_h638C_h81BC *p, *q;

        p = (Ft4_h638C_h81BC *)D_1F800014_h81BC;
        D_1F800014_h81BC += sizeof(Ft4_h638C_h81BC);
        if (D_1F80000C_h81BC < D_1F800014_h81BC) {
            D_1F800014_h81BC = (u8 *)p;
            return;
        }
        p->col = obj->col;
        func_80011574_h81BC(p);
        func_80011474_h81BC(p, 1);
        func_800114A4_h81BC(p, 0);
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
        gte_ldv3_h638C_h81BC(&def->v[0], &def->v[1], &def->v[2]);
        gte_rtpt_h638C_h81BC();
        gte_stsxy3_h638C_h81BC(&p->x0, &p->x1, &p->x2);
        gte_ldv0_h638C_h81BC(&def->v[3]);
        gte_rtps_h638C_h81BC();
        gte_stsxy_h638C_h81BC(&p->x3);
        gte_stflg_h638C_h81BC(&flag);
        if (flag < 0) {
            D_1F800014_h81BC -= sizeof(Ft4_h638C_h81BC);
            return;
        }
        p->tpage = (p->tpage & 0xFF9F) | 0x20;
        gte_stszotz_h638C_h81BC(&otz);
        otz >>= D_8006B3EE_h81BC;
        otz += obj->zofs;
        if (otz < 0) {
            otz = 0;
        }
        ((Tag_h638C_h81BC *)p)->addr = ((Tag_h638C_h81BC *)&D_8007EE0C_h81BC[otz])->addr;
        ((Tag_h638C_h81BC *)&D_8007EE0C_h81BC[otz])->addr = (u32)p;
        q = (Ft4_h638C_h81BC *)D_1F800014_h81BC;
        D_1F800014_h81BC += sizeof(Ft4_h638C_h81BC);
        *q = *p;
        q->tpage = (q->tpage & 0xFF9F) | 0x40;
        q->clut = def->clut2;
        AddPrim_h638C_h81BC(&D_8007EE0C_h81BC[otz], q);
    } else {
        Ft3_h638C_h81BC *p, *q;

        p = (Ft3_h638C_h81BC *)D_1F800014_h81BC;
        D_1F800014_h81BC += sizeof(Ft3_h638C_h81BC);
        if (D_1F80000C_h81BC < D_1F800014_h81BC) {
            D_1F800014_h81BC = (u8 *)p;
            return;
        }
        p->col = obj->col;
        func_800114F4_h81BC(p);
        func_80011474_h81BC(p, 1);
        func_800114A4_h81BC(p, 0);
        p->clut = def->clut;
        p->tpage = def->tpage;
        p->u0 = def->uv[0];
        p->u1 = def->uv[2];
        p->u2 = def->uv[4];
        p->v0 = def->uv[1];
        p->v1 = def->uv[3];
        p->v2 = def->uv[5];
        p->tpage = (p->tpage & 0xFF9F) | 0x20;
        gte_ldv3_h638C_h81BC(&def->v[0], &def->v[1], &def->v[2]);
        gte_rtpt_h638C_h81BC();
        gte_stsxy3_h638C_h81BC(&p->x0, &p->x1, &p->x2);
        gte_stflg_h638C_h81BC(&flag);
        if (flag < 0) {
            D_1F800014_h81BC -= sizeof(Ft3_h638C_h81BC);
            return;
        }
        gte_stszotz_h638C_h81BC(&otz);
        otz >>= D_8006B3EE_h81BC;
        otz += obj->zofs;
        if (otz < 0) {
            otz = 0;
        }
        ((Tag_h638C_h81BC *)p)->addr = ((Tag_h638C_h81BC *)&D_8007EE0C_h81BC[otz])->addr;
        ((Tag_h638C_h81BC *)&D_8007EE0C_h81BC[otz])->addr = (u32)p;
        q = (Ft3_h638C_h81BC *)D_1F800014_h81BC;
        D_1F800014_h81BC += sizeof(Ft3_h638C_h81BC);
        *q = *p;
        q->tpage = (q->tpage & 0xFF9F) | 0x40;
        q->clut = def->clut2;
        AddPrim_h638C_h81BC(&D_8007EE0C_h81BC[otz], q);
    }
}

#define gte_ldv3_h8708(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12); lwc2 $2, 0($13); lwc2 $3, 4($13); lwc2 $4, 0($14); lwc2 $5, 4($14)" : : : "$12", "$13", "$14", "$15"); }
#define gte_rtpt_h8708() __asm__ volatile ("nop; nop; rtpt")
#define gte_stflg_h8708(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("cfc2 $13, $31; nop; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_nclip_h8708() __asm__ volatile ("nop; nop; nclip")
#define gte_stopz_h8708(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $24, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stsxy3_h8708(r0, r1, r2) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $13, %0, $0" : : "r"(r1) : "$12", "$13", "$14", "$15"); __asm__ volatile ("addu $14, %0, $0" : : "r"(r2) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $12, 0($12); swc2 $13, 0($13); swc2 $14, 0($14)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_stszotz_h8708(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("mfc2 $13, $19; nop; sra $13, $13, 2; sw $13, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_ldv0_h8708(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $0, 0($12); lwc2 $1, 4($12)" : : : "$12", "$13", "$14", "$15"); }
#define gte_rtps_h8708() __asm__ volatile ("nop; nop; rtps")
#define gte_stsxy_h8708(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $14, 0($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
#define gte_avsz4_h8708() __asm__ volatile ("nop; nop; avsz4")
typedef struct { s16 vx, vy, vz, pad; } Sv_h8708;
typedef struct { s32 vx, vy, vz, pad; } Vc_h8708;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h8708;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; s16 x1, y1; s16 x2, y2; s16 x3, y3; } F4_h8708;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; u8 r1, g1, b1, p1; s16 x1, y1; u8 u1, v1; u16 tpage; u8 r2, g2, b2, p2; s16 x2, y2; u8 u2, v2; u16 p3; u8 r3, g3, b3, p4; s16 x3, y3; u8 u3, v3; u16 p5; } Gt_h8708;
typedef struct { u8 u0, v0, u1, v1, u2, v2; s16 i2, i0, i1; } T3_h8708;
typedef struct { u32 c; s16 i0, i1, i2, i3; } T4_h8708;
typedef struct { u8 u0, v0, u1, v1, u2, v2, u3, v3; s16 i0, i1, i2, i3; } T5_h8708;
typedef struct { u8 p[4]; s32 *w4; } Md_h8708;
typedef struct { Md_h8708 *w0; u8 p[0x28]; u8 r2C, g2D, b2E; u8 p2F[5]; struct { u8 p[3], b3; } r34[16]; u16 h74, h76, h78, h7A, h7C, h7E; u8 p80[4]; s32 x84, x88, x8C; u8 p90[0x14]; s16 hA4[4]; u8 pAC[0x116]; s16 h1C2; } Ob_h8708;
extern s32 D_800A125C_h8708 asm("D_800A125C");
extern Sv_h8708 *D_800A123C_h8708 asm("D_800A123C");
extern s32 D_800A1204_h8708 asm("D_800A1204");
extern u32 *D_8007EE0C_h8708 asm("D_8007EE0C");
extern Mt_h8708 *D_8007ED6C_h8708 asm("D_8007ED6C");
extern u8 *D_1F800014_h8708 asm("D_1F800014");
extern Sv_h8708 *func_8003D8F4_h8708(s32, s32, s32) asm("func_8003D8F4");
extern void func_8003D504_h8708(Sv_h8708 *) asm("func_8003D504");
extern void func_80098BFC_h8708(Ob_h8708 *, Sv_h8708 **) asm("func_80098BFC");
extern void func_80031AC0_h8708(Mt_h8708 *, s32, s32) asm("func_80031AC0");
extern void SetRotMatrix_h8708(Mt_h8708 *) asm("SetRotMatrix");
extern void SetTransMatrix_h8708(Mt_h8708 *) asm("SetTransMatrix");
extern void func_8009583C_h8708(Ob_h8708 *, s32, u32 **) asm("func_8009583C");
extern void func_80011534_h8708(void *) asm("func_80011534");
extern void func_800114D4_h8708(void *) asm("func_800114D4");
extern void func_80011554_h8708(void *) asm("func_80011554");
extern void func_800115B4_h8708(void *) asm("func_800115B4");
extern void func_80011474_h8708(void *, s32) asm("func_80011474");
extern void func_800114A4_h8708(void *, s32) asm("func_800114A4");
extern void Square0_h8708(Vc_h8708 *, Vc_h8708 *) asm("Square0");
extern s32 SquareRoot0_h8708(s32) asm("SquareRoot0");
extern void AddPrim_h8708(void *, void *) asm("AddPrim");
extern s32 rand_h8708(void) asm("rand");
typedef struct { s32 x, y, z; } Lo_h8708;
extern s32 func_80026404_h8708(Mt_h8708 *, Vc_h8708 *) asm("func_80026404");
extern s32 RotMatrix_h8708(void *, Mt_h8708 *) asm("RotMatrix");
extern s32 CompMatrix_h8708(Mt_h8708 *, Mt_h8708 *, Mt_h8708 *) asm("CompMatrix");
extern s16 D_1F800010_h8708 asm("D_1F800010");
extern Lo_h8708 *func_8003B2B0_h8708(s32) asm("func_8003B2B0");
extern Lo_h8708 *func_80034024_h8708(s32) asm("func_80034024");
typedef struct { u32 w[10]; } G3_h8708;
typedef struct { u32 w[13]; } G4_h8708;
extern s32 D_801CA6AC_h8708 asm("D_801CA6AC");
extern s32 D_801CA6B0_h8708 asm("D_801CA6B0");
/* Draw a model with every vertex shaded by its distance, and leave particles where it starts to fade. */
void func_801C8708(Ob_h8708 *o, s32 near, s32 range, s32 yofs, s32 rate, s32 odds, s32 dz, s32 dx) {
    Sv_h8708 buf[32];
    Mt_h8708 m; /* not used in this version */
    Vc_h8708 d, c, d2;
    u32 *hdr;
    s32 flg, opz;
    u32 otz;
    s32 opz2;
    s32 i;
    s32 tp, cl, num;
    Sv_h8708 *pts;
    s32 cnt;
    u8 cr, cg, cb;
    u32 *p;
    u32 j;
    u8 semi;
    s32 n, r, k;
    u8 part;
    Sv_h8708 *v0, *v1, *v2, *v3, *t;
    Gt_h8708 *pk;
    s32 l;
    F4_h8708 *pf;
    T3_h8708 *q3;
    T4_h8708 *q4;

    pts = func_8003D8F4_h8708(D_800A125C_h8708 * 8, 1, 1);
    o->h7E |= 1;
    func_80098BFC_h8708(o, &D_800A123C_h8708);
    d.vx = o->x84 >> 12;
    d.vy = o->x88 >> 12;
    d.vz = o->x8C >> 12;
    c.vx = d.vx;
    c.vy = d.vy;
    c.vz = d.vz;
    c.vy += yofs;
    c.vx += dx;
    c.vz += dz;
    SetRotMatrix_h8708(D_8007ED6C_h8708);
    SetTransMatrix_h8708(D_8007ED6C_h8708);
    cnt = 0;
    num = *o->w0->w4;
    cr = o->r2C;
    cg = o->g2D;
    cb = o->b2E;
    i = 0;
    if (num > 0) {
        do {
            semi = o->r34[i].b3 & 2;
            tp = o->h74;
            tp |= (o->r34[i].b3 & 0xC) << 3;
            cl = o->h76;
            func_8009583C_h8708(o, i, &hdr);
            p = hdr + 1;
            for (j = 0; j < *hdr; j++) {
                n = *p >> 16;
                r = 0;
                switch (*p & 0xFF) {
                case 0x24: /* textured triangles */
                    p++;
                    q3 = (T3_h8708 *)*p++;
                    if (!(o->r34[i].b3 & 1)) {
                        while (--n != -1) {
                            pk = (void *)D_1F800014_h8708;
                            D_1F800014_h8708 += 0x28;
                            func_80011534_h8708(pk);
                            if (q3->i0 >= 0) {
                                v0 = &D_800A123C_h8708[(q3->i0 >> 1) / 8];
                            } else {
                                v0 = &buf[(r + (q3->i0 >> 1) / 8) & 0x1F];
                            }
                            r++;
                            r &= 0x1F;
                            if (q3->i1 >= 0) {
                                v1 = &D_800A123C_h8708[(q3->i1 >> 1) / 8];
                            } else {
                                v1 = &buf[(r + (q3->i1 >> 1) / 8) & 0x1F];
                            }
                            r++;
                            r &= 0x1F;
                            if (q3->i2 >= 0) {
                                v2 = &D_800A123C_h8708[q3->i2 / 8];
                            } else {
                                v2 = &buf[(r + q3->i2 / 8) & 0x1F];
                            }
                            r += 2;
                            r &= 0x1F;
                            gte_ldv3_h8708(v0, v1, v2);
                            gte_rtpt_h8708();
                            gte_stflg_h8708(&flg);
                            gte_nclip_h8708();
                            gte_stopz_h8708(&opz);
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
                                gte_stsxy3_h8708(&pk->x0, &pk->x1, &pk->x2);
                                gte_stszotz_h8708(&otz);
                                otz >>= D_800A1204_h8708;
                                d.vx = v0->vx - c.vx;
                                d.vy = v0->vy - c.vy;
                                d.vz = v0->vz - c.vz;
                                Square0_h8708(&d, &d);
                                k = SquareRoot0_h8708(d.vx + d.vy + d.vz) - near;
                                part = 0;
                                if (k < 0) {
                                    k += range;
                                    if (k < 0) {
                                        k = 0;
                                    }
                                    pk->r0 = k * cr / range;
                                    pk->g0 = k * cg / range;
                                    pk->b0 = k * cb / range;
                                    part = 1;
                                } else {
                                    pk->r0 = cr;
                                    pk->g0 = cg;
                                    pk->b0 = cb;
                                }
                                d.vx = v1->vx - c.vx;
                                d.vy = v1->vy - c.vy;
                                d.vz = v1->vz - c.vz;
                                Square0_h8708(&d, &d);
                                k = SquareRoot0_h8708(d.vx + d.vy + d.vz) - near;
                                part = 0;
                                if (k < 0) {
                                    k += range;
                                    if (k < 0) {
                                        k = 0;
                                    }
                                    pk->r1 = k * cr / range;
                                    pk->g1 = k * cg / range;
                                    pk->b1 = k * cb / range;
                                    part = 1;
                                } else {
                                    pk->r1 = cr;
                                    pk->g1 = cg;
                                    pk->b1 = cb;
                                }
                                d.vx = v2->vx - c.vx;
                                d.vy = v2->vy - c.vy;
                                d.vz = v2->vz - c.vz;
                                Square0_h8708(&d, &d);
                                k = SquareRoot0_h8708(d.vx + d.vy + d.vz) - near;
                                part = 0;
                                if (k < 0) {
                                    k += range;
                                    if (k < 0) {
                                        k = 0;
                                    }
                                    pk->r2 = k * cr / range;
                                    pk->g2 = k * cg / range;
                                    pk->b2 = k * cb / range;
                                    part = 1;
                                } else {
                                    pk->r2 = cr;
                                    pk->g2 = cg;
                                    pk->b2 = cb;
                                }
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
                                    if (part == 0) {
                                        if (semi != 0) {
                                            func_80011474_h8708(pk, 1);
                                        }
                                        AddPrim_h8708(&D_8007EE0C_h8708[otz], pk);
                                    } else {
                                        func_80011474_h8708(pk, 1);
                                        AddPrim_h8708(&D_8007EE0C_h8708[otz], pk);
                                        if (pk->r0 < 0x30) {
                                            t = &pts[cnt];
                                            t->vx = 0;
                                            t->vy = 0;
                                            t->vz = 0;
                                            t->vx += v0->vx;
                                            t->vy += v0->vy;
                                            t->vz += v0->vz;
                                            t->vx += v1->vx;
                                            t->vy += v1->vy;
                                            t->vz += v1->vz;
                                            t->vx += v2->vx;
                                            t->vy += v2->vy;
                                            t->vz += v2->vz;
                                            cnt++;
                                            t->vx /= 3;
                                            t->vy /= 3;
                                            t->vz /= 3;
                                        }
                                    }
                                }
                            }
                            q3++;
                        }
                    }
                    break;
                case 0x20: /* flat triangles */
                    p++;
                    q4 = (T4_h8708 *)*p++;
                    if (!(o->r34[i].b3 & 1)) {
                        while (--n != -1) {
                            pf = (void *)D_1F800014_h8708;
                            D_1F800014_h8708 += 0x14;
                            func_800114D4_h8708(pf);
                            func_80011474_h8708(pf, 0);
                            func_800114A4_h8708(pf, 1);
                            if (q4->i0 >= 0) {
                                v0 = &D_800A123C_h8708[q4->i0 / 8];
                            } else {
                                v0 = &buf[(r + (q4->i0 >> 1) / 8) & 0x1F];
                            }
                            r++;
                            r &= 0x1F;
                            if (q4->i1 >= 0) {
                                v1 = &D_800A123C_h8708[q4->i1 / 8];
                            } else {
                                v1 = &buf[(r + (q4->i1 >> 1) / 8) & 0x1F];
                            }
                            r++;
                            r &= 0x1F;
                            if (q4->i2 >= 0) {
                                v2 = &D_800A123C_h8708[q4->i2 / 8];
                            } else {
                                v2 = &buf[(r + q4->i2 / 8) & 0x1F];
                            }
                            r += 2;
                            r &= 0x1F;
                            gte_ldv3_h8708(v0, v1, v2);
                            gte_rtpt_h8708();
                            gte_stflg_h8708(&flg);
                            gte_nclip_h8708();
                            gte_stopz_h8708(&opz);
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
                                gte_stsxy3_h8708(&pf->x0, &pf->x1, &pf->x2);
                                gte_stszotz_h8708(&otz);
                                otz >>= D_800A1204_h8708;
                                AddPrim_h8708(&D_8007EE0C_h8708[otz], pf);
                            }
                            q4++;
                        }
                    }
                    break;
                case 0x28: /* flat quads */
                    p++;
                    q4 = (T4_h8708 *)*p++;
                    if (!(o->r34[i].b3 & 1)) {
                        while (--n != -1) {
                            if (q4->i0 >= 0) {
                                v0 = &D_800A123C_h8708[q4->i0 / 8];
                            } else {
                                v0 = &buf[(r + q4->i0 / 8) & 0x1F];
                            }
                            r++;
                            r &= 0x1F;
                            if (q4->i1 >= 0) {
                                v1 = &D_800A123C_h8708[q4->i1 / 8];
                            } else {
                                v1 = &buf[(r + q4->i1 / 8) & 0x1F];
                            }
                            r++;
                            r &= 0x1F;
                            if (q4->i2 >= 0) {
                                v2 = &D_800A123C_h8708[q4->i2 / 8];
                            } else {
                                v2 = &buf[(r + q4->i2 / 8) & 0x1F];
                            }
                            r++;
                            r &= 0x1F;
                            if (q4->i3 >= 0) {
                                v3 = &D_800A123C_h8708[q4->i3 / 8];
                            } else {
                                v3 = &buf[(r + q4->i3 / 8) & 0x1F];
                            }
                            r++;
                            r &= 0x1F;
                            pf = (void *)D_1F800014_h8708;
                            D_1F800014_h8708 += 0x18;
                            func_80011554_h8708(pf);
                            func_80011474_h8708(pf, 0);
                            func_800114A4_h8708(pf, 1);
                            gte_ldv3_h8708(v0, v1, v2);
                            gte_rtpt_h8708();
                            gte_stflg_h8708(&flg);
                            gte_nclip_h8708();
                            gte_stopz_h8708(&opz);
                            gte_stsxy3_h8708(&pf->x0, &pf->x1, &pf->x2);
                            gte_ldv0_h8708(v3);
                            gte_rtps_h8708();
                            gte_nclip_h8708();
                            gte_stopz_h8708(&opz2);
                            gte_stsxy_h8708(&pf->x3);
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
                                gte_avsz4_h8708();
                                gte_stszotz_h8708(&otz);
                                otz >>= D_800A1204_h8708;
                                AddPrim_h8708(&D_8007EE0C_h8708[otz], pf);
                            }
                            q4++;
                        }
                    }
                    break;
                case 0x2C: /* textured quads */
                    {
                        T5_h8708 *q5;
                        p++;
                        q5 = (T5_h8708 *)*p++;
                        if (!(o->r34[i].b3 & 1)) {
                            while (--n != -1) {
                                if (q5->i0 >= 0) {
                                    v0 = &D_800A123C_h8708[(q5->i0 >> 1) / 8];
                                } else {
                                    v0 = &buf[(r + (q5->i0 >> 1) / 8) & 0x1F];
                                }
                                r++;
                                r &= 0x1F;
                                if (q5->i1 >= 0) {
                                    v1 = &D_800A123C_h8708[(q5->i1 >> 1) / 8];
                                } else {
                                    v1 = &buf[(r + (q5->i1 >> 1) / 8) & 0x1F];
                                }
                                r++;
                                r &= 0x1F;
                                if (q5->i2 >= 0) {
                                    v2 = &D_800A123C_h8708[q5->i2 / 8];
                                } else {
                                    v2 = &buf[(r + q5->i2 / 8) & 0x1F];
                                }
                                r++;
                                r &= 0x1F;
                                if (q5->i3 >= 0) {
                                    v3 = &D_800A123C_h8708[q5->i3 / 8];
                                } else {
                                    v3 = &buf[(r + q5->i3 / 8) & 0x1F];
                                }
                                r++;
                                r &= 0x1F;
                                pk = (void *)D_1F800014_h8708;
                                D_1F800014_h8708 += 0x34;
                                func_800115B4_h8708(pk);
                                gte_ldv3_h8708(v0, v1, v2);
                                gte_rtpt_h8708();
                                gte_stflg_h8708(&flg);
                                gte_nclip_h8708();
                                gte_stopz_h8708(&opz);
                                gte_stsxy3_h8708(&pk->x0, &pk->x1, &pk->x2);
                                gte_ldv0_h8708(v3);
                                gte_rtps_h8708();
                                gte_nclip_h8708();
                                gte_stopz_h8708(&opz2);
                                gte_stsxy_h8708(&pk->x3);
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
                                    gte_avsz4_h8708();
                                    gte_stszotz_h8708(&otz);
                                    otz >>= D_800A1204_h8708;
                                    d2.vx = v0->vx - c.vx;
                                    d2.vy = v0->vy - c.vy;
                                    d2.vz = v0->vz - c.vz;
                                    Square0_h8708(&d2, &d2);
                                    k = SquareRoot0_h8708(d2.vx + d2.vy + d2.vz) - near;
                                    part = 0;
                                    if (k < 0) {
                                        k += range;
                                        if (k < 0) {
                                            k = 0;
                                        }
                                        pk->r0 = k * cr / range;
                                        pk->g0 = k * cg / range;
                                        pk->b0 = k * cb / range;
                                        part = 1;
                                    } else {
                                        pk->r0 = cr;
                                        pk->g0 = cg;
                                        pk->b0 = cb;
                                    }
                                    d2.vx = v1->vx - c.vx;
                                    d2.vy = v1->vy - c.vy;
                                    d2.vz = v1->vz - c.vz;
                                    Square0_h8708(&d2, &d2);
                                    k = SquareRoot0_h8708(d2.vx + d2.vy + d2.vz) - near;
                                    part = 0;
                                    if (k < 0) {
                                        k += range;
                                        if (k < 0) {
                                            k = 0;
                                        }
                                        pk->r1 = k * cr / range;
                                        pk->g1 = k * cg / range;
                                        pk->b1 = k * cb / range;
                                        part = 1;
                                    } else {
                                        pk->r1 = cr;
                                        pk->g1 = cg;
                                        pk->b1 = cb;
                                    }
                                    d2.vx = v2->vx - c.vx;
                                    d2.vy = v2->vy - c.vy;
                                    d2.vz = v2->vz - c.vz;
                                    Square0_h8708(&d2, &d2);
                                    k = SquareRoot0_h8708(d2.vx + d2.vy + d2.vz) - near;
                                    part = 0;
                                    if (k < 0) {
                                        k += range;
                                        if (k < 0) {
                                            k = 0;
                                        }
                                        pk->r2 = k * cr / range;
                                        pk->g2 = k * cg / range;
                                        pk->b2 = k * cb / range;
                                        part = 1;
                                    } else {
                                        pk->r2 = cr;
                                        pk->g2 = cg;
                                        pk->b2 = cb;
                                    }
                                    d2.vx = v3->vx - c.vx;
                                    d2.vy = v3->vy - c.vy;
                                    d2.vz = v3->vz - c.vz;
                                    Square0_h8708(&d2, &d2);
                                    k = SquareRoot0_h8708(d2.vx + d2.vy + d2.vz) - near;
                                    part = 0;
                                    if (k < 0) {
                                        k += range;
                                        if (k < 0) {
                                            k = 0;
                                        }
                                        pk->r3 = k * cr / range;
                                        pk->g3 = k * cg / range;
                                        pk->b3 = k * cb / range;
                                        part = 1;
                                    } else {
                                        pk->r3 = cr;
                                        pk->g3 = cg;
                                        pk->b3 = cb;
                                    }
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
                                        if (part == 0) {
                                            if (semi != 0) {
                                                func_80011474_h8708(pk, 1);
                                            }
                                            AddPrim_h8708(&D_8007EE0C_h8708[otz], pk);
                                        } else {
                                            func_80011474_h8708(pk, 1);
                                            AddPrim_h8708(&D_8007EE0C_h8708[otz], pk);
                                            if (pk->r0 < 0x30) {
                                                t = &pts[cnt];
                                                t->vx = 0;
                                                t->vy = 0;
                                                t->vz = 0;
                                                t->vx += v0->vx;
                                                t->vy += v0->vy;
                                                t->vz += v0->vz;
                                                t->vx += v1->vx;
                                                t->vy += v1->vy;
                                                t->vz += v1->vz;
                                                t->vx += v2->vx;
                                                t->vy += v2->vy;
                                                t->vz += v2->vz;
                                                t->vx += v3->vx;
                                                t->vy += v3->vy;
                                                t->vz += v3->vz;
                                                cnt++;
                                                t->vx /= 4;
                                                t->vy /= 4;
                                                t->vz /= 4;
                                            }
                                        }
                                    }
                                }
                                q5++;
                            }
                        }
                    }
                    break;
                }
            }
            i++;
        } while (i < num);
    }
    if (D_801CA6AC_h8708 != 0) {
        for (l = 0; l != rate * D_1F800010_h8708; l++) {
            k = rand_h8708() % cnt;
            if (cnt != 0) {
                Lo_h8708 *e;
                t = &pts[k];
                e = func_80034024_h8708(D_801CA6AC_h8708);
                if (e != 0) {
                    e->x = t->vx << 16;
                    e->y = t->vy << 16;
                    e->z = t->vz << 16;
                }
                if (D_801CA6B0_h8708 != 0) {
                    if (rand_h8708() % (odds + 1) == 0) {
                        e = func_80034024_h8708(D_801CA6B0_h8708);
                        if (e != 0) {
                            e->x = t->vx << 16;
                            e->y = t->vy << 16;
                            e->z = t->vz << 16;
                        }
                    }
                }
            }
        }
    }
    func_8003D504_h8708(pts);
}
