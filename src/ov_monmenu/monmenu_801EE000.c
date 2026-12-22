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

INCLUDE_ASM("asm/ov_monmenu/nonmatchings/monmenu_801EE000", func_801EED80);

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

INCLUDE_ASM("asm/ov_monmenu/nonmatchings/monmenu_801EE000", func_801F002C);

s32 func_80044924_b72(s32) asm("func_80044924");
s32 func_8004582C_b72(s32) asm("func_8004582C");

s32 func_801F0258(s32 arg0) {
    func_8004582C_b72(0xE);
    return func_80044924_b72((arg0 * 3) + 0xC3) <= 0xFFFF;
}

INCLUDE_ASM("asm/ov_monmenu/nonmatchings/monmenu_801EE000", func_801F029C);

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

INCLUDE_ASM("asm/ov_monmenu/nonmatchings/monmenu_801EE000", func_801F07BC);
