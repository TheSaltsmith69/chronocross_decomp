#include "common.h"

typedef struct { u32 w0, w4; u32 f0 : 6, f6 : 1, f7 : 1, f8 : 6, f14 : 18; } Hd_h5E04;
typedef struct Nd_h5E04 { struct Nd_h5E04 *next; u32 w4; } Nd_h5E04;
typedef struct { u8 p[4]; u8 b4; } Ob_h5E04;
extern s32 func_801C5E04_h5E04(s32, s32) asm("func_801C5E04");
extern u8 D_801C69AC_h5E04 asm("D_801C69AC");
extern s32 D_801C69B0_h5E04 asm("D_801C69B0");
extern s16 D_801C69B4_h5E04[] asm("D_801C69B4");
extern Hd_h5E04 *D_801C6A48_h5E04 asm("D_801C6A48");
extern s32 D_801C6A70_h5E04 asm("D_801C6A70");
extern Hd_h5E04 *D_800DDEE8_h5E04 asm("D_800DDEE8");
extern Nd_h5E04 *D_801C6A10_h5E04 asm("D_801C6A10");
extern Hd_h5E04 *D_801C69A4_h5E04 asm("D_801C69A4");
extern Ob_h5E04 *D_801C6A20_h5E04[] asm("D_801C6A20");
extern void func_8004582C_h5E04(s32) asm("func_8004582C");
extern void func_80045F14_h5E04(s32, Hd_h5E04 *, s32) asm("func_80045F14");
extern void func_80044EE0_h5E04(s32) asm("func_80044EE0");
extern void func_80041C0C_h5E04(Hd_h5E04 *) asm("func_80041C0C");
extern void func_8003D504_h5E04(Hd_h5E04 *) asm("func_8003D504");
extern s32 func_8003DC64_h5E04(Hd_h5E04 *) asm("func_8003DC64");
extern Hd_h5E04 *func_8003D070_h5E04(s32, Hd_h5E04 *) asm("func_8003D070");
extern void func_80041AEC_h5E04(Hd_h5E04 *) asm("func_80041AEC");
extern void func_801C6554_h5E04(Hd_h5E04 *) asm("func_801C6554");
extern void func_801C62A8_h5E04(Hd_h5E04 *) asm("func_801C62A8");
extern void memcpy_h5E04(Hd_h5E04 *, Hd_h5E04 *, s32) asm("memcpy");
extern void func_80042004_h5E04(Hd_h5E04 *) asm("func_80042004");
extern void func_80041FD4_h5E04(Hd_h5E04 *) asm("func_80041FD4");
extern s32 func_80041F6C_h5E04(void *) asm("func_80041F6C");
extern void func_8008EBEC_h5E04(s32) asm("func_8008EBEC");
extern s32 func_8008ED38_h5E04(s32, s32, s32) asm("func_8008ED38");
extern s32 func_800A80B8_h5E04(s32, s32) asm("func_800A80B8");
extern Hd_h5E04 *func_800420FC_h5E04(s32, u32, s32) asm("func_800420FC");
extern void func_8008EEC8_h5E04(s32) asm("func_8008EEC8");
extern void func_80042214_h5E04(Hd_h5E04 *) asm("func_80042214");
extern Ob_h5E04 *func_8004227C_h5E04(s32, s32, s32) asm("func_8004227C");
extern void func_8004A1DC_h5E04(s32, s32, s32, s32) asm("func_8004A1DC");
extern Ob_h5E04 *func_800422E8_h5E04(Ob_h5E04 *, s32, s32, s32) asm("func_800422E8");
extern void func_80032D40_h5E04(Ob_h5E04 *) asm("func_80032D40");
extern void func_8002A228_h5E04(s32) asm("func_8002A228");
extern void func_8003F884_h5E04(Hd_h5E04 *, s32) asm("func_8003F884");
extern void func_80041F94_h5E04(Hd_h5E04 *) asm("func_80041F94");
extern void func_80041EB4_h5E04(Hd_h5E04 *, s32) asm("func_80041EB4");
extern s32 func_8002CEB4_h5E04(s32, s32) asm("func_8002CEB4");
extern void func_801C65BC_h5E04(void) asm("func_801C65BC");
extern void func_801C6728_h5E04(void) asm("func_801C6728");
extern void func_801C6784_h5E04(void) asm("func_801C6784");
extern s32 rand_h5E04(void) asm("rand");
s32 func_801C5E04_h5E04(s32 a, s32 b) {
    s32 ret;
    s32 n, m, o, cnt, n2;
    Hd_h5E04 *h, *h1;
    Ob_h5E04 *q;

    switch (a) {
    case 0x100:
        func_8004582C_h5E04(6);
        func_80045F14_h5E04(D_801C69B4_h5E04[D_801C6A70_h5E04++ % 9] + 0x12, D_801C6A48_h5E04, 0);
        D_801C69AC_h5E04 = 1;
        break;
    case 0x101:
        if (D_801C69AC_h5E04 == 0) {
            break;
        }
        D_801C69AC_h5E04 = 0;
        func_80044EE0_h5E04(0);
        func_80041C0C_h5E04(D_800DDEE8_h5E04);
        func_8003D504_h5E04(D_800DDEE8_h5E04);
        D_801C6A10_h5E04 = (Nd_h5E04 *)((u8 *)D_800DDEE8_h5E04 - 8);
        D_801C6A10_h5E04 = D_801C6A10_h5E04->next;
        n = func_8003DC64_h5E04(D_801C6A48_h5E04);
        func_8003D504_h5E04(D_801C6A48_h5E04);
        func_8003D070_h5E04(n, D_801C6A48_h5E04);
        func_80041AEC_h5E04(D_801C6A48_h5E04);
        func_801C6554_h5E04(D_801C6A48_h5E04);
        func_801C62A8_h5E04(D_801C6A48_h5E04);
        func_80041C0C_h5E04(D_801C6A48_h5E04);
        m = func_8003DC64_h5E04(D_801C6A48_h5E04);
        func_8003D070_h5E04(m, D_800DDEE8_h5E04);
        memcpy_h5E04(D_800DDEE8_h5E04, D_801C6A48_h5E04, m);
        func_8003D504_h5E04(D_801C6A48_h5E04);
        func_8003D070_h5E04(n, D_801C6A48_h5E04);
        func_80041AEC_h5E04(D_800DDEE8_h5E04);
        func_80042004_h5E04(D_800DDEE8_h5E04);
        func_80041FD4_h5E04(D_800DDEE8_h5E04);
        if (D_801C69A4_h5E04 != 0) {
            func_8008EBEC_h5E04(func_80041F6C_h5E04(D_801C69A4_h5E04));
            o = func_8008ED38_h5E04(func_80041F6C_h5E04(D_801C69A4_h5E04), 0, 1);
            h1 = func_800420FC_h5E04(0x13, D_801C69A4_h5E04->w4, func_800A80B8_h5E04(o, 0));
            h1->f8 = D_800DDEE8_h5E04->f0;
            func_8008EEC8_h5E04(o);
            func_8003D504_h5E04(D_801C69A4_h5E04);
        }
        func_80042214_h5E04(D_800DDEE8_h5E04);
        if (D_801C69B0_h5E04 < 5) {
            q = func_8004227C_h5E04(0x16, 0, D_800DDEE8_h5E04->f0);
            if (q != 0) {
                func_8004A1DC_h5E04(func_80041F6C_h5E04(q), 0x100, 0x80, 0x7F);
            }
            q = 0;
            cnt = 0;
            while ((q = func_800422E8_h5E04(q, 0xC, 0, D_800DDEE8_h5E04->f0)) != 0) {
                if (q->b4 == 0x69) {
                    D_801C6A20_h5E04[cnt] = q;
                    cnt++;
                }
            }
            if (cnt != 0) {
                func_80032D40_h5E04(D_801C6A20_h5E04[rand_h5E04() % cnt]);
            }
        }
        if (D_801C69B0_h5E04++ < 5) {
            func_8002A228_h5E04(0x6179696D);
        }
        h = (Hd_h5E04 *)((((D_801C6A10_h5E04->w4 & 0x1FFFFF) << 2) | 0x80000000) + 8);
        n2 = func_8003DC64_h5E04(h);
        if ((u32)n2 >= 0x11) {
            h = func_8003D070_h5E04(n2, h);
            func_8003F884_h5E04(h, 0xC);
            func_80041F94_h5E04(h);
            h->w4 = 0x6C6C6966;
            h->f0 = 7;
            h->f7 = 1;
            func_80041EB4_h5E04(h, 0);
            h->f8 = D_800DDEE8_h5E04->f0;
        }
        break;
    case 0:
        func_801C65BC_h5E04();
        break;
    case 1:
        func_801C6728_h5E04();
        break;
    case 2:
        func_801C6784_h5E04();
        ret = func_8002CEB4_h5E04(2, b);
        break;
    default:
        ret = func_8002CEB4_h5E04(a, b);
        break;
    }
    return ret;
}

typedef struct { s32 w0, w4; union { struct { u32 k : 6; u32 n : 8; u32 sz : 17; u32 f31 : 1; } a; struct { u32 k : 6; u32 b : 2; u32 pk : 6; u32 r : 18; } b; } u; s32 o[1]; } Nh_h62A8;
typedef struct { s32 w0, w4, w8; } Hd_h62A8;
extern void *func_8003D8F4_h62A8(s32, s32, s32) asm("func_8003D8F4");
extern void memcpy_h62A8(void *, void *, s32) asm("memcpy");
extern void func_80040928_h62A8(Nh_h62A8 *) asm("func_80040928");
extern u8 D_8006B3F4_h62A8 asm("D_8006B3F4");
extern Hd_h62A8 *func_80041F6C_h62A8(Nh_h62A8 *) asm("func_80041F6C");
extern void *func_80029B50_h62A8(s32) asm("func_80029B50");
extern Nh_h62A8 *D_8006B490_h62A8 asm("D_8006B490");
extern void func_8003D370_h62A8(Nh_h62A8 *, s32) asm("func_8003D370");
extern Hd_h62A8 *func_8008ED38_h62A8(Hd_h62A8 *, s32, s32) asm("func_8008ED38");
extern s32 func_800A80B8_h62A8(Hd_h62A8 *, s32) asm("func_800A80B8");
extern Nh_h62A8 *func_800420FC_h62A8(s32, s32, s32) asm("func_800420FC");
extern void func_8008EEC8_h62A8(Hd_h62A8 *) asm("func_8008EEC8");
extern void func_8003D504_h62A8(void *) asm("func_8003D504");

extern Nh_h62A8 *D_801C69A4_h62A8 asm("D_801C69A4");
extern s32 DrawSync_h62A8(s32) asm("DrawSync");
extern s32 func_80041EB4_h62A8(Nh_h62A8 *, Nh_h62A8 *) asm("func_80041EB4");
static __inline__ s32 hsz_h62A8(Hd_h62A8 *o) { if (o->w4 & 8) { return ((Hd_h62A8 *)((s32)o + o->w8))->w8 + o->w8 + 8; } return o->w8 + 8; }
void func_801C62A8(Nh_h62A8 *a) {
    Nh_h62A8 *l = 0;
    Nh_h62A8 *r = 0;
    Nh_h62A8 *p, *q, *t;
    Hd_h62A8 *o;
    u8 k2;
    s32 i, n, sz, len;
    Nh_h62A8 *e;
    Hd_h62A8 *o2;
    s32 *op;

    DrawSync_h62A8(0);
    n = a->u.a.n;
    op = &a->o[n - 1];
    for (i = n; i != 0; i--) {
        p = (Nh_h62A8 *)(*op-- + (s32)a);
        if (p->u.a.k == 0x12) {
            r = D_801C69A4_h62A8 = func_8003D8F4_h62A8(p->u.a.sz * 4 + 0xC, 1, 1);
            memcpy_h62A8(r, p, p->u.a.sz * 4 + 0xC);
        }
        if (p->u.a.k == 4 || p->u.a.k == 0x12 || p->u.a.k == 5) {
            func_80040928_h62A8(p);
            l = p;
            if (D_8006B3F4_h62A8 != 0 && (k2 = l->u.a.k) == 4) {
                o = func_80041F6C_h62A8(l);
                len = hsz_h62A8(o) + 0xC;
                q = func_80029B50_h62A8(len);
                memcpy_h62A8(q, p, len);
                func_80041EB4_h62A8(q, a);
            }
        } else {
            n = i;
            break;
        }
    }
    a->u.a.n = n;
    if (l != 0) {
        func_8003D370_h62A8(a, (s32)l - (s32)a);
    }
}

typedef struct { s32 w0, w4, w8; } A_h64AC;
extern void *func_80041F6C_h64AC(void *) asm("func_80041F6C");
extern void func_80033530_h64AC(void *) asm("func_80033530");
extern void func_8004AC00_h64AC(void *, s32) asm("func_8004AC00");
extern void func_8003332C_h64AC(void *, s32, s32, s32, s32, s32, s32) asm("func_8003332C");
void func_801C64AC(A_h64AC *a) {
    switch (a->w8 & 0x3F) {
    case 4:
        func_80033530_h64AC(func_80041F6C_h64AC(a));
        break;
    case 5:
        func_8004AC00_h64AC(func_80041F6C_h64AC(a), 1);
        break;
    case 8:
        func_8003332C_h64AC(func_80041F6C_h64AC(a), 0, 0, 0, 0, 0, 0);
        break;
    case 0:
    case 1:
    case 0x24:
        break;
    }
}

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6978);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6984);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6988);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6994);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6998);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C69A4);

const s32 D_801C69AC = 0;
const s32 D_801C69B0 = 0;
const s16 D_801C69B4[10] = {0xD, 0xE, 0xF, 0x16, 0x17, 0x1F, 0x27, 0x3F, 0x40, 0};

s32 func_801C64AC_b174(u8 *) asm("func_801C64AC");
extern u8 *D_8006B490_b174 asm("D_8006B490");

void func_801C6554(u8 *arg0) {
    u8 *var_s0;

    var_s0 = D_8006B490_b174;
    if (var_s0 != NULL) {
        do {
            if ((((u32) *(u32 *)(var_s0 + 8) >> 8) & 0x3F) == (*(s32 *)(arg0 + 8) & 0x3F)) {
                func_801C64AC_b174(var_s0);
            }
            var_s0 = *(u8 **)var_s0;
        } while (var_s0 != NULL);
    }
}

extern s32 D_801C69C8_h65BC[] asm("D_801C69C8");
extern u8 D_8006B43E_h65BC asm("D_8006B43E");
extern u8 D_8006B394_h65BC asm("D_8006B394");
extern u8 *D_801C6A40_h65BC asm("D_801C6A40");
extern s32 DrawSync_h65BC(s32) asm("DrawSync");
extern s32 VSync_h65BC(s32) asm("VSync");
extern s32 D_801C6A50_h65BC asm("D_801C6A50");
extern s32 D_801C6A54_h65BC asm("D_801C6A54");
extern s32 D_801C6A48_h65BC[2] asm("D_801C6A48");
extern s32 D_801C6A60_h65BC[2] asm("D_801C6A60");
extern s32 D_801C6A58_h65BC asm("D_801C6A58");
extern s32 D_801C6A5C_h65BC asm("D_801C6A5C");
extern u8 D_801C6A68_h65BC asm("D_801C6A68");
extern u8 volatile D_8006B440_h65BC asm("D_8006B440");
extern s32 D_8007EE28_h65BC asm("D_8007EE28");
extern s32 volatile D_8007EE1C_h65BC asm("D_8007EE1C");
extern void func_8003CC2C_h65BC(s32) asm("func_8003CC2C");
extern u8 *D_8007EE20_h65BC[2] asm("D_8007EE20");
extern s32 D_8007EE30_h65BC[2] asm("D_8007EE30");
extern u8 *D_8007EE38_h65BC asm("D_8007EE38");
extern u8 *D_1F800014_h65BC asm("D_1F800014");
extern u8 *D_1F80000C_h65BC asm("D_1F80000C");
extern void func_80029C68_h65BC(void *) asm("func_80029C68");
extern void func_8002E5B8_h65BC() asm("func_8002E5B8");
extern void func_8002B41C_h65BC() asm("func_8002B41C");
extern s32 rand_h65BC() asm("rand");
extern s32 D_801C6A70_h65BC asm("D_801C6A70");
extern s32 func_8003D9E0_h65BC() asm("func_8003D9E0");
extern u8 *func_8003D8F4_h65BC(s32, s32, s32) asm("func_8003D8F4");
extern s32 D_801C6A6C_h65BC asm("D_801C6A6C");
extern s32 D_8006B3FC_h65BC asm("D_8006B3FC");
void func_801C65BC(void) {
    s32 n, f, q;
    u8 b;
    s32 unused[2];

    func_80029C68_h65BC(D_801C69C8_h65BC);
    func_8002E5B8_h65BC();
    func_8002B41C_h65BC();
    D_8006B43E_h65BC = 0;
    D_801C6A70_h65BC = rand_h65BC();
    D_8006B394_h65BC = 1;
    n = func_8003D9E0_h65BC() & ~7;
    D_801C6A40_h65BC = func_8003D8F4_h65BC(n, 1, 1);
    DrawSync_h65BC(0);
    VSync_h65BC(0);
    n >>= 1;
    b = D_8006B440_h65BC;
    D_8006B440_h65BC = 0;
    f = D_8007EE1C_h65BC;
    q = D_8007EE28_h65BC;
    D_8007EE1C_h65BC = n;
    D_801C6A50_h65BC = (s32)D_1F800014_h65BC;
    D_801C6A54_h65BC = (s32)D_1F80000C_h65BC;
    D_801C6A48_h65BC[0] = (s32)D_8007EE20_h65BC[0];
    D_801C6A48_h65BC[1] = (s32)D_8007EE20_h65BC[1];
    D_801C6A60_h65BC[0] = D_8007EE30_h65BC[0];
    D_801C6A60_h65BC[1] = D_8007EE30_h65BC[1];
    D_801C6A58_h65BC = (s32)D_8007EE38_h65BC;
    D_801C6A5C_h65BC = f;
    D_801C6A68_h65BC = b;
    D_801C6A6C_h65BC = q;
    D_8007EE20_h65BC[0] = D_801C6A40_h65BC;
    D_8007EE20_h65BC[1] = D_801C6A40_h65BC + n;
    D_1F800014_h65BC = D_801C6A40_h65BC;
    D_8007EE38_h65BC = D_801C6A40_h65BC;
    D_1F80000C_h65BC = D_801C6A40_h65BC + n - D_8006B3FC_h65BC - 0x800;
    func_8003CC2C_h65BC(q);
}

s32 func_8002A040_b175(s32) asm("func_8002A040");
s32 func_8002B434_b175(s32) asm("func_8002B434");
extern s32 D_8006AF34_b175 asm("D_8006AF34");
extern s32 D_8007EE28_b175 asm("D_8007EE28");
extern s32 D_801C6A6C_b175 asm("D_801C6A6C");

void func_801C6728(void) {
    if (!(func_8002A040_b175(0) & 0xFF) && (D_8006AF34_b175 == 1) && (D_8007EE28_b175 != D_801C6A6C_b175)) {
        func_8002B434_b175(D_8007EE28_b175);
    }
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x44]; u16 h74, h76; u8 p6[2]; u16 h7A; u8 p7[2]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE, hB0; } Kz_h6784;
typedef struct { Kz_h6784 *m; s16 h4, h6, h8, hA, hC, hE; s16 h10, h12; u32 w14; u16 h18; u8 b1A, b1B; } Ac_h6784;
extern s32 D_801C69C8_h6784[] asm("D_801C69C8");
extern u8 D_8006B43E_h6784 asm("D_8006B43E");
extern u8 D_8006B394_h6784 asm("D_8006B394");
extern u8 *D_801C6A40_h6784 asm("D_801C6A40");
extern s32 DrawSync_h6784(s32) asm("DrawSync");
extern s32 VSync_h6784(s32) asm("VSync");
extern s32 D_801C6A50_h6784 asm("D_801C6A50");
extern s32 D_801C6A54_h6784 asm("D_801C6A54");
extern s32 D_801C6A48_h6784[2] asm("D_801C6A48");
extern s32 D_801C6A60_h6784[2] asm("D_801C6A60");
extern s32 D_801C6A58_h6784 asm("D_801C6A58");
extern s32 D_801C6A5C_h6784 asm("D_801C6A5C");
extern u8 D_801C6A68_h6784 asm("D_801C6A68");
extern u8 D_8006B440_h6784 asm("D_8006B440");
extern s32 D_8007EE28_h6784 asm("D_8007EE28");
extern s32 D_8007EE1C_h6784 asm("D_8007EE1C");
extern void func_8003CC2C_h6784(s32) asm("func_8003CC2C");
extern s32 D_8007EE20_h6784[2] asm("D_8007EE20");
extern s32 D_8007EE30_h6784[2] asm("D_8007EE30");
extern s32 D_8007EE38_h6784 asm("D_8007EE38");
extern s32 D_1F800014_h6784 asm("D_1F800014");
extern s32 D_1F80000C_h6784 asm("D_1F80000C");
extern void func_80029C94_h6784(void *) asm("func_80029C94");
extern void func_8003D504_h6784(void *) asm("func_8003D504");
extern Ac_h6784 *func_80030934_h6784(s32) asm("func_80030934");
extern void func_800961A4_h6784(Kz_h6784 *, s32) asm("func_800961A4");
extern void func_8002E430_h6784(s32, s32, s32, s32, s32) asm("func_8002E430");
void func_801C6784(void) {
    Ac_h6784 *ac;
    Kz_h6784 *k;
    s32 i;

    func_80029C94_h6784(D_801C69C8_h6784);
    DrawSync_h6784(0);
    VSync_h6784(2);
    func_8003D504_h6784(D_801C6A40_h6784);
    D_1F800014_h6784 = D_801C6A50_h6784;
    D_1F80000C_h6784 = D_801C6A54_h6784;
    D_8007EE20_h6784[0] = D_801C6A48_h6784[0];
    D_8007EE20_h6784[1] = D_801C6A48_h6784[1];
    D_8007EE30_h6784[0] = D_801C6A60_h6784[0];
    D_8007EE30_h6784[1] = D_801C6A60_h6784[1];
    D_8007EE38_h6784 = D_801C6A58_h6784;
    D_8007EE1C_h6784 = D_801C6A5C_h6784;
    D_8006B440_h6784 = D_801C6A68_h6784;
    func_8003CC2C_h6784(D_8007EE28_h6784);
    DrawSync_h6784(0);
    VSync_h6784(2);
    D_8006B394_h6784 = 0;
    i = 0;
    while ((ac = func_80030934_h6784(i++)) != 0) {
        k = ac->m;
        if (!((ac->w14 >> 8) & 1)) {
            func_800961A4_h6784(k, 1);
        }
    }
    func_8002E430_h6784(0, 0, 0, 2, 0x3C);
    D_8006B43E_h6784 = 1;
}

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C69C8);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A10);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A20);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A40);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A48);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A50);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A54);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A58);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A5C);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A60);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A68);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A6C);

INCLUDE_RODATA("asm/ov_eff_miyademo/nonmatchings/miyademo_801C5E04", D_801C6A70);
