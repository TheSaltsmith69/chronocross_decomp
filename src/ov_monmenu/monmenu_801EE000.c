#include "common.h"

/* a textured quad (PsyQ POLY_FT4) */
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
} PolyFT4;
extern PolyFT4 D_801F1844[];

/* prim i: an 8x8 textured quad at (x, y + 4), texture rows picked by n, added to ot */
void func_801EE000(s32 x, s32 y, u32 *ot, s32 i, s32 n) {
    PolyFT4 *p;
    PolyFT4 *b = D_801F1844;

    p = &b[i];
    y += 4;
    p->x0 = x;
    p->y0 = y;
    p->x1 = x + 8;
    p->y1 = y;
    p->x2 = x;
    p->y2 = y + 8;
    p->x3 = x + 8;
    p->y3 = y + 8;
    p->u0 = 0x80;
    p->v0 = n * 12 - 0x80;
    p->u1 = 0x88;
    p->v1 = n * 12 - 0x80;
    p->u2 = 0x80;
    p->v2 = n * 12 - 0x73;
    p->u3 = 0x88;
    p->v3 = n * 12 - 0x73;
    p->tag = (p->tag & 0xFF000000) | (*ot & 0xFFFFFF);         /* addPrim(ot, p) */
    *ot = (*ot & 0xFF000000) | ((u32)p & 0xFFFFFF);
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; u8 rest[0x10]; } PFT4_E0C0;
extern PFT4_E0C0 D_801F1844_hmE0C0[2] asm("D_801F1844");
void func_80011574_hmE0C0(PFT4_E0C0 *) asm("func_80011574"); u16 GetClut_hmE0C0(s32, s32) asm("GetClut"); u16 GetTPage_hmE0C0(s32, s32, s32, s32) asm("GetTPage");
void func_801EE0C0(void) { PFT4_E0C0 *p = D_801F1844_hmE0C0; func_80011574_hmE0C0(p); p->r0 = 0x80; p->g0 = 0x80; p->b0 = 0x80; p->clut = GetClut_hmE0C0(0x100, 0xF4); p->tpage = GetTPage_hmE0C0(0, 0, 0x3A0, 0x80); p[1] = p[0]; }

extern s32 D_801F1800_hmE168 asm("D_801F1800"); extern s32 D_801F17F4_hmE168[] asm("D_801F17F4"); extern s32 D_801F17FC_hmE168 asm("D_801F17FC"); extern u32 D_801F1804_hmE168[][4] asm("D_801F1804"); void ClearOTag_hmE168(u32 *, s32) asm("ClearOTag");
void func_801EE168(void) { D_801F1800_hmE168 = (D_801F1800_hmE168 + 1) & 1; D_801F17FC_hmE168 = D_801F17F4_hmE168[D_801F1800_hmE168]; ClearOTag_hmE168(D_801F1804_hmE168[D_801F1800_hmE168], 4); }

extern s32 D_801F17FC_b70 asm("D_801F17FC");

s32 func_801EE1C8(s32 arg0) {
    s32 temp_v1;
    s32 var_a0;

    var_a0 = arg0;
    temp_v1 = D_801F17FC_b70;
    if (var_a0 < 0) {
        var_a0 += 3;
    }
    D_801F17FC_b70 = temp_v1 + ((var_a0 >> 2) * 4);
    return temp_v1;
}

extern u16 D_8007E790_hmE1F4[] asm("D_8007E790"); extern u16 D_801F1824_hmE1F4[] asm("D_801F1824");
s32 func_801EE1F4(s32 a0) { s32 i; for (i = 0; i < 9; i++) if (D_8007E790_hmE1F4[i] == a0) return 0; for (i = 0; i < 3; i++) if (D_801F1824_hmE1F4[i] == a0) return 0; return 1; }

INCLUDE_ASM("asm/ov_monmenu/nonmatchings/monmenu_801EE000", func_801EE254);

INCLUDE_ASM("asm/ov_monmenu/nonmatchings/monmenu_801EE000", func_801EEAAC);

typedef struct { u8 p[0x79BC]; s16 h79BC; u16 h79BE; u8 p1[0x10]; s32 w79D0; } Mg_hED80;
extern Mg_hED80 *D_801F1018_hED80 asm("D_801F1018");
extern u16 D_801F1024_hED80[] asm("D_801F1024");
extern u8 D_801F1134_hED80[] asm("D_801F1134");
extern void func_801EE254_hED80(s32, s32, s32, s32) asm("func_801EE254");
extern s32 func_800CF764_hED80(s32, u8) asm("func_800CF764");
extern s32 func_801EEAAC_hED80() asm("func_801EEAAC");
void func_801EED80(void) {
    s32 i;

    func_801EE254_hED80(0x10, 0x80, 0x18, 6);
    for (i = 0; i < 42; i++) {
        D_801F1018_hED80->h79BC = 0x1C;
        D_801F1018_hED80->w79D0 = func_800CF764_hED80(6, D_801F1024_hED80[i * 3]);
        D_801F1134_hED80[i * 3] = func_801EEAAC_hED80();
        D_801F1018_hED80->h79BC = 0x7C;
        D_801F1018_hED80->w79D0 = func_800CF764_hED80(6, D_801F1024_hED80[i * 3 + 1]);
        D_801F1134_hED80[i * 3 + 1] = func_801EEAAC_hED80();
        D_801F1018_hED80->h79BC = 0xDC;
        D_801F1018_hED80->w79D0 = func_800CF764_hED80(6, D_801F1024_hED80[i * 3 + 2]);
        D_801F1134_hED80[i * 3 + 2] = func_801EEAAC_hED80();
        D_801F1018_hED80->h79BE += 13;
    }
}

extern s32 D_8006B3E4_b71 asm("D_8006B3E4");
extern s32 D_8006B3E8_b71 asm("D_8006B3E8");
extern s32 D_800E64EC_b71 asm("D_800E64EC");
extern s32 D_801F1B3C_b71 asm("D_801F1B3C");
extern s32 D_801F1B40_b71 asm("D_801F1B40");
extern s32 D_801F1B44_b71 asm("D_801F1B44");
extern s32 D_801F1B48_b71 asm("D_801F1B48");
extern s32 D_801F1B4C_b71 asm("D_801F1B4C");
extern s32 D_801F1B50_b71 asm("D_801F1B50");
extern s32 D_801F1B54_b71 asm("D_801F1B54");
extern s32 D_801F1B58_b71 asm("D_801F1B58");

void func_801EEEEC(void) {
    D_801F1B58_b71 = 0;
    D_801F1B40_b71 = 0;
    D_801F1B3C_b71 = 0;
    D_801F1B44_b71 = 0;
    D_801F1B48_b71 = 0;
    D_801F1B4C_b71 = 0;
    D_801F1B54_b71 = 0;
    D_801F1B50_b71 = 0;
    D_8006B3E4_b71 = 0x14;
    D_8006B3E8_b71 = 3;
    D_800E64EC_b71 = 0;
}

INCLUDE_ASM("asm/ov_monmenu/nonmatchings/monmenu_801EE000", func_801EEF50);

INCLUDE_ASM("asm/ov_monmenu/nonmatchings/monmenu_801EE000", func_801EF514);

extern s32 func_80044EE0_h002C(s32) asm("func_80044EE0");
extern s32 D_801F1B60_h002C asm("D_801F1B60");
extern s32 D_801F1BC8_h002C asm("D_801F1BC8");
extern void *D_801F1B94_h002C[] asm("D_801F1B94");
extern void *D_801F1B84_h002C[] asm("D_801F1B84");
extern void *D_801F1B74_h002C[] asm("D_801F1B74");
extern u8 D_801F1B64_h002C[] asm("D_801F1B64");
extern u8 D_801F1B68_h002C[] asm("D_801F1B68");
extern void func_8003332C_h002C(void *, s32, s16, s32, s32, s32, s16) asm("func_8003332C");
extern s32 DrawSync_h002C(s32) asm("DrawSync");
extern void func_8003D504_h002C(void *) asm("func_8003D504");
extern void func_80094C38_h002C(void *) asm("func_80094C38");
extern void *func_800954BC_h002C(void *, s32) asm("func_800954BC");
extern void func_800961A4_h002C(void *, s32) asm("func_800961A4");
extern void func_800961E4_h002C(void *, s32, s32, s16, s32) asm("func_800961E4");
extern void func_80096238_h002C(void *, s32, s16) asm("func_80096238");
extern void func_80096120_h002C(void *) asm("func_80096120");
extern void func_80096354_h002C(void *, s32) asm("func_80096354");
extern void func_8009635C_h002C(void *, s32, s32) asm("func_8009635C");
extern void func_80096888_h002C(void *) asm("func_80096888");
void func_801F002C(void) {
    if (func_80044EE0_h002C(1) == 0 && D_801F1B60_h002C != 0) {
        func_80044EE0_h002C(0);
        func_8003332C_h002C(D_801F1B94_h002C[D_801F1BC8_h002C], 1, D_801F1BC8_h002C * 64 + 0x240, 0x100, 1, 0, D_801F1BC8_h002C * 2 + 0xE8);
        DrawSync_h002C(0);
        func_8003D504_h002C(D_801F1B94_h002C[D_801F1BC8_h002C]);
        func_80094C38_h002C(D_801F1B84_h002C[D_801F1BC8_h002C]);
        D_801F1B74_h002C[D_801F1BC8_h002C] = func_800954BC_h002C(D_801F1B84_h002C[D_801F1BC8_h002C], 0);
        func_800961A4_h002C(D_801F1B74_h002C[D_801F1BC8_h002C], 0x200);
        func_800961E4_h002C(D_801F1B74_h002C[D_801F1BC8_h002C], 1, 0, D_801F1BC8_h002C * 64 + 0x240, 0x100);
        func_80096238_h002C(D_801F1B74_h002C[D_801F1BC8_h002C], 0, D_801F1BC8_h002C * 2 + 0xE8);
        func_80096120_h002C(D_801F1B74_h002C[D_801F1BC8_h002C]);
        func_80096354_h002C(D_801F1B74_h002C[D_801F1BC8_h002C], 0x80);
        func_8009635C_h002C(D_801F1B74_h002C[D_801F1BC8_h002C], 1, 0);
        func_80096888_h002C(D_801F1B74_h002C[D_801F1BC8_h002C]);
        D_801F1B64_h002C[D_801F1BC8_h002C] = 1;
        D_801F1B68_h002C[D_801F1BC8_h002C] = 1;
        D_801F1B60_h002C = 0;
    }
}

s32 func_80044924_b72(s32) asm("func_80044924");
s32 func_8004582C_b72(s32) asm("func_8004582C");

s32 func_801F0258(s32 arg0) {
    func_8004582C_b72(0xE);
    return func_80044924_b72((arg0 * 3) + 0xC3) <= 0xFFFF;
}

typedef struct { s16 h0, h2; } H2_h029C;
typedef struct { s32 w0; void *w4; s32 w8; void *wC; s32 w10; s32 w14; } Rq_h029C;
extern u8 D_801F1B64_h029C[] asm("D_801F1B64");
extern s32 D_801F1BC8_h029C asm("D_801F1BC8");
extern void *D_801F1B74_h029C[] asm("D_801F1B74");
extern s32 DrawSync_h029C(s32) asm("DrawSync");
extern void func_80095578_h029C(void *) asm("func_80095578");
extern void func_8004582C_h029C(s32) asm("func_8004582C");
extern u16 D_801F1834_h029C[] asm("D_801F1834");
extern u8 D_801F1024_h029C[][2] asm("D_801F1024");
extern s32 D_801F1BC4_h029C asm("D_801F1BC4");
extern H2_h029C D_801F0C94_h029C[] asm("D_801F0C94");
extern Rq_h029C D_801F1BA4_h029C asm("D_801F1BA4");
extern s32 func_80044924_h029C(s32) asm("func_80044924");
extern void *func_8003D8F4_h029C(s32, s32, s32) asm("func_8003D8F4");
extern void *D_801F1B94_h029C[] asm("D_801F1B94");
extern void *D_801F1B84_h029C[] asm("D_801F1B84");
extern void func_80046698_h029C(Rq_h029C *, s32) asm("func_80046698");
extern s32 D_801F1B60_h029C asm("D_801F1B60");
void func_801F029C(void) {
    s32 n;

    if (D_801F1B64_h029C[D_801F1BC8_h029C] != 0) {
        DrawSync_h029C(0);
        func_80095578_h029C(D_801F1B74_h029C[D_801F1BC8_h029C]);
    }
    func_8004582C_h029C(0xE);
    D_801F1834_h029C[D_801F1BC8_h029C] = D_801F1024_h029C[D_801F1BC4_h029C][0];
    n = D_801F0C94_h029C[D_801F1024_h029C[D_801F1BC4_h029C][0]].h0 * 3;
    D_801F1BA4_h029C.w0 = n + 2;
    D_801F1BA4_h029C.w4 = D_801F1B94_h029C[D_801F1BC8_h029C] = func_8003D8F4_h029C(func_80044924_h029C(n + 2), 1, 2);
    D_801F1BA4_h029C.w8 = n + 3;
    D_801F1BA4_h029C.wC = D_801F1B84_h029C[D_801F1BC8_h029C];
    D_801F1BA4_h029C.w10 = 0;
    D_801F1BA4_h029C.w14 = 0;
    func_80046698_h029C(&D_801F1BA4_h029C, 0);
    D_801F1B60_h029C = 1;
    func_8004582C_h029C(5);
}

extern void func_801F002C_h03F4() asm("func_801F002C");
extern s32 func_80044EE0_h03F4(s32) asm("func_80044EE0");
extern s32 D_801F1B60_h03F4 asm("D_801F1B60");
extern u8 D_801F1B68_h03F4[] asm("D_801F1B68");
extern s32 D_801F1BC4_h03F4 asm("D_801F1BC4");
extern s32 D_801F1BC8_h03F4 asm("D_801F1BC8");
extern u16 D_801F1824_h03F4[] asm("D_801F1824");
extern u16 D_801F182C_h03F4[] asm("D_801F182C");
extern void func_801F029C_h03F4() asm("func_801F029C");
void func_801F03F4(void) {
    s32 i;

    func_801F002C_h03F4();
    if (func_80044EE0_h03F4(1) == 0 && D_801F1B60_h03F4 != 1) {
        for (i = 0; i < 3; i++) {
            s32 v = D_801F1824_h03F4[i];

            if (v != D_801F182C_h03F4[i] && v != 0xFF) {
                func_80044EE0_h03F4(0);
                D_801F1B68_h03F4[i] = 0;
                D_801F1BC4_h03F4 = D_801F182C_h03F4[i] = v;
                D_801F1BC8_h03F4 = i;
                func_801F029C_h03F4();
                break;
            }
        }
    }
}

INCLUDE_ASM("asm/ov_monmenu/nonmatchings/monmenu_801EE000", func_801F04CC);

typedef struct { u32 addr : 24, len : 8; } Ot_h07BC;
typedef struct { Ot_h07BC t; u8 p[64]; } Pk_h07BC;
typedef struct { s16 x, y; } XY_h07BC;
typedef struct { s16 x, y, w, h; } Rc_h07BC;
typedef struct { u8 p[0x5C]; u32 w5C; } Gs_h07BC;
extern void func_801F07BC_h07BC(void) asm("func_801F07BC");
extern void DrawSync_h07BC(s32) asm("DrawSync");
extern s32 VSync_h07BC(s32) asm("VSync");
extern void SetDispMask_h07BC(s32) asm("SetDispMask");
extern void func_8003CCB0_h07BC(void) asm("func_8003CCB0");
extern void func_8003CB78_h07BC(s32, s32) asm("func_8003CB78");
extern s32 D_801F1014_h07BC asm("D_801F1014");
extern s16 D_801F1B5C_h07BC asm("D_801F1B5C");
extern void func_800A5188_h07BC(void) asm("func_800A5188");
extern s32 D_801F1B58_h07BC asm("D_801F1B58");
extern s32 D_801F1B60_h07BC asm("D_801F1B60");
extern Gs_h07BC D_800E3A50_h07BC asm("D_800E3A50");
extern s16 *D_800E39E4_h07BC asm("D_800E39E4");
extern s32 D_801F1BF4_h07BC asm("D_801F1BF4");
extern s32 D_800E3A44_h07BC asm("D_800E3A44");
extern s16 D_801F1834_h07BC[] asm("D_801F1834");
extern u8 D_801F1B64_h07BC[] asm("D_801F1B64");
extern u8 D_801F1B68_h07BC[] asm("D_801F1B68");
extern s32 D_801F1B84_h07BC[] asm("D_801F1B84");
extern s32 func_8003D8F4_h07BC(s32, s32, s32) asm("func_8003D8F4");
extern void func_801EED80_h07BC(void) asm("func_801EED80");
extern void func_801EEEEC_h07BC(void) asm("func_801EEEEC");
extern void func_8003F920_h07BC(s32 *) asm("func_8003F920");
extern void func_8003F8C4_h07BC(s32 *) asm("func_8003F8C4");
extern s32 D_801F1008_h07BC[] asm("D_801F1008");
extern u8 D_800E3A12_h07BC asm("D_800E3A12");
extern void func_80098694_h07BC(s32, s32) asm("func_80098694");
extern void func_800A74F0_h07BC(void) asm("func_800A74F0");
extern void func_800A4DB0_h07BC(void) asm("func_800A4DB0");
extern Pk_h07BC D_801F1904_h07BC[] asm("D_801F1904");
extern u8 *D_80086FB4_h07BC asm("D_80086FB4");
extern void func_801F04CC_h07BC(void) asm("func_801F04CC");
extern void func_800ACACC_h07BC(u8 *) asm("func_800ACACC");
extern volatile u8 D_800E579A_h07BC asm("D_800E579A");
extern void ClearImage_h07BC(void *, s32, s32, s32) asm("ClearImage");
extern void DrawOTag_h07BC(u8 *) asm("DrawOTag");
extern void func_801F03F4_h07BC(void) asm("func_801F03F4");
extern void func_80098720_h07BC(void) asm("func_80098720");
extern s32 D_801F17F4_h07BC[] asm("D_801F17F4");
extern s32 D_801F1018_h07BC asm("D_801F1018");
extern void func_8003D504_h07BC(s32) asm("func_8003D504");
extern void func_80095578_h07BC(s32) asm("func_80095578");
extern s32 D_801F1B74_h07BC[] asm("D_801F1B74");
extern s32 D_8006B3E4_h07BC asm("D_8006B3E4");
extern s32 D_8006B3E8_h07BC asm("D_8006B3E8");
extern void func_800D6900_h07BC(void) asm("func_800D6900");
#define SetSpad_h07BC(addr) __asm__ volatile("addu $8, %0, $0\n\tsw $29, 0($8)\n\taddiu $8, $8, -4\n\taddu $29, $8, $0" : : "r"(addr) : "$8", "memory")
#define ResetSpad_h07BC() __asm__ volatile("addiu $29, $29, 4\n\tlw $29, 0($29)" : : : "memory")
void func_801F07BC_h07BC(void) {
    Rc_h07BC r;
    s32 x, y, i, t;

    DrawSync_h07BC(0);
    VSync_h07BC(0);
    SetDispMask_h07BC(0);
    func_8003CCB0_h07BC();
    func_8003CB78_h07BC(0x14000, 0);
    D_801F1014_h07BC = 0;
    D_801F1B5C_h07BC = 0;
    func_800A5188_h07BC();
    D_801F1B58_h07BC = 0;
    D_801F1B60_h07BC = 0;
    x = D_800E39E4_h07BC[0];
    y = D_800E39E4_h07BC[1];
    D_800E3A50_h07BC.w5C |= 1;
    D_800E3A50_h07BC.w5C &= ~2;
    D_800E39E4_h07BC[0] = 0;
    D_800E39E4_h07BC[1] = 0;
    D_801F1BF4_h07BC = D_800E3A44_h07BC;
    for (i = 0; i < 3; i++) {
        D_801F1834_h07BC[i] = 0;
        D_801F1B64_h07BC[i] = 0;
        D_801F1B68_h07BC[i] = 0;
        D_801F1B84_h07BC[i] = func_8003D8F4_h07BC(0x12000, 0, 2);
    }
    t = VSync_h07BC(-1);
    func_801EED80_h07BC();
    func_801EEEEC_h07BC();
    DrawSync_h07BC(0);
    VSync_h07BC(0);
    func_8003F920_h07BC(D_801F1008_h07BC);
    D_800E3A12_h07BC = 1;
    func_80098694_h07BC(0x1000, 0);
    do {
        func_800A74F0_h07BC();
        func_800A4DB0_h07BC();
        D_801F1904_h07BC[D_800E3A44_h07BC].t.addr = ((Ot_h07BC *)(D_80086FB4_h07BC + 0x4068))->addr;
        ((Ot_h07BC *)(D_80086FB4_h07BC + 0x4068))->addr = (u32)&D_801F1904_h07BC[D_800E3A44_h07BC];
        ((Pk_h07BC *)((u8 *)D_801F1904_h07BC - 0x24))[D_800E3A44_h07BC].t.addr = ((Ot_h07BC *)(D_80086FB4_h07BC + 0x406C))->addr;
        ((Ot_h07BC *)(D_80086FB4_h07BC + 0x406C))->addr = (u32)&((Pk_h07BC *)((u8 *)D_801F1904_h07BC - 0x24))[D_800E3A44_h07BC];
        ((Pk_h07BC *)((u8 *)D_801F1904_h07BC - 0x30))[D_800E3A44_h07BC].t.addr = ((Ot_h07BC *)(D_80086FB4_h07BC + 0x406C))->addr;
        ((Ot_h07BC *)(D_80086FB4_h07BC + 0x406C))->addr = (u32)&((Pk_h07BC *)((u8 *)D_801F1904_h07BC - 0x30))[D_800E3A44_h07BC];
        SetSpad_h07BC(0x1F8003FC);
        func_801F04CC_h07BC();
        func_800ACACC_h07BC(D_80086FB4_h07BC + 0x70);
        ResetSpad_h07BC();
        DrawSync_h07BC(0);
        while (VSync_h07BC(-1) < t + 1) {
        }
        D_800E579A_h07BC = 1;
        VSync_h07BC(0);
        D_801F1B5C_h07BC = 1;
        t = VSync_h07BC(-1);
        ClearImage_h07BC(D_80086FB4_h07BC, 0, 0, 0);
        DrawOTag_h07BC(D_80086FB4_h07BC + 0x406C);
        DrawOTag_h07BC(D_80086FB4_h07BC + 0x408C);
        func_801F03F4_h07BC();
    } while (D_801F1B58_h07BC != 1 || D_801F1B60_h07BC != 0 || D_801F1B68_h07BC[0] != 1 || D_801F1B68_h07BC[1] != 1 || D_801F1B68_h07BC[2] != 1);
    D_800E579A_h07BC = 1;
    D_801F1B5C_h07BC = 0;
    DrawSync_h07BC(0);
    VSync_h07BC(0);
    func_80098720_h07BC();
    D_800E3A12_h07BC = 0;
    func_8003F8C4_h07BC(D_801F1008_h07BC);
    VSync_h07BC(0);
    DrawSync_h07BC(0);
    r.x = 0;
    r.y = 0;
    r.w = 0x280;
    r.h = 0xE0;
    ClearImage_h07BC(&r, 0, 0, 0);
    func_8003D504_h07BC(D_801F17F4_h07BC[0]);
    func_8003D504_h07BC(D_801F17F4_h07BC[1]);
    func_8003D504_h07BC(D_801F1018_h07BC);
    for (i = 0; i < 3; i++) {
        if (D_801F1B64_h07BC[i] != 0) {
            func_80095578_h07BC(D_801F1B74_h07BC[i]);
        }
        func_8003D504_h07BC(D_801F1B84_h07BC[i]);
    }
    D_800E39E4_h07BC[0] = x;
    D_8006B3E8_h07BC = 0;
    D_8006B3E4_h07BC = 0x14;
    D_800E39E4_h07BC[1] = y;
    D_800E3A50_h07BC.w5C &= ~1;
    D_800E3A50_h07BC.w5C |= 2;
    func_800D6900_h07BC();
    func_8003CCB0_h07BC();
    func_8003CB78_h07BC(0x1C000, 0);
}
