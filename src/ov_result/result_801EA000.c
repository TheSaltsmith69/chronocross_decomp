#include "common.h"

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EA000);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EA070);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EA190);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EA4A4);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EA590);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EA610);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EA6F0);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EA7A0);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EAA80);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EAAD0);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EABB0);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EAC70);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EAD30);

typedef union { double d; struct { u32 lo, hi; } w; } UDADA0;
double func_801EADA0(double x) { UDADA0 u; u.d = x; if (u.w.hi == 0 && u.w.lo == 0) return u.d; u.w.hi ^= 0x80000000; return u.d; }
__asm__(".word 0, 0");

/* near-twin of func_801EE2F4 (0 immediates changed) */
s32 func_80041F0C_n6_b708(s32, s32) asm("func_80041F0C");
void func_80041F6C_n6_b708(s32) asm("func_80041F6C");
extern s32 D_8006EB1C_b708 asm("D_8006EB1C");
extern u8 D_801F4D9C_n6_1F279C_b708[] asm("D_801F279C");
/* Read a little-endian word from the table at byte offset `ofs`, open it with mode 3,
 * remember the handle and start it. */
void func_801EADE0(u8 ofs) {
    s32 h;

    h = func_80041F0C_n6_b708(3, D_801F4D9C_n6_1F279C_b708[ofs] + (D_801F4D9C_n6_1F279C_b708[ofs + 1] << 8)
                                + (D_801F4D9C_n6_1F279C_b708[ofs + 2] << 16) + (D_801F4D9C_n6_1F279C_b708[ofs + 3] << 24));
    D_8006EB1C_b708 = h;
    func_80041F6C_n6_b708(h);
}

s32 func_80042928_b49(s16, s16, s32, s32, s32, s32, s32) asm("func_80042928");
extern s32 D_8006EB1C_b49 asm("D_8006EB1C");
extern s32 D_80086FB4_b49 asm("D_80086FB4");

void func_801EAE50(s16 arg0, s16 arg1, s32 arg2, s32 arg3, s32 arg4) {
    func_80042928_b49(arg0, arg1, D_8006EB1C_b49, arg2, D_80086FB4_b49 + 0x70, arg3, arg4);
}

s32 func_80042928_b50(s16, s16, s32, s32, s32, s32, s32) asm("func_80042928");
extern s32 D_8006EB1C_b50 asm("D_8006EB1C");
extern s32 D_80086FB4_b50 asm("D_80086FB4");

void func_801EAEA8(s16 arg0, s16 arg1, s32 arg2) {
    func_80042928_b50(arg0, arg1, D_8006EB1C_b50, arg2, D_80086FB4_b50 + 0x70, 0, 0x80808080);
}

extern s32 D_801F2730_b4 asm("D_801F2730");
s32 func_801EAF00(s32 arg0, s32 arg1)
{
  s32 temp;
  s32 *__base_D_801F2730;
  s32 *temp2;
  __base_D_801F2730 = &D_801F2730_b4;
  temp2 = (void *) ((arg1 & 0xFF) * 2);
  temp2 = (void *) (((char *) temp2) + ((s32) __base_D_801F2730));
  temp = (*temp2) & (arg0 & 0xFFFFu);
  return temp;
}

extern u8 D_801F4FD8_hmAF20[] asm("D_801F4FD8");
void func_801EAF20(u32 a0) { u32 d = 100000000; s32 i; for (i = 0; i < 9; i++) { D_801F4FD8_hmAF20[i] = a0 / d; a0 %= d; d /= 10; } for (i = 1; i < 9; i++) { if (D_801F4FD8_hmAF20[i] != 0) { if (D_801F4FD8_hmAF20[i - 1] == 0) D_801F4FD8_hmAF20[i - 1] = 0xFF; return; } D_801F4FD8_hmAF20[i - 1] = 0xFF; } }

u32 func_801EAFD0(u32 *p) {
    u32 n = p[0];
    u32 i;
    for (i = 0; i < n; i++) {
        p[i + 1] = (u32)p + p[i + 1];
    }
    return n;
}

extern u8 D_8006EB5D_hB008 asm("D_8006EB5D");
extern u8 D_801F2726_hB008 asm("D_801F2726");
extern u8 D_8006EBC1_hB008 asm("D_8006EBC1");
extern u16 D_8006EBBE_hB008 asm("D_8006EBBE");
extern void func_8004A18C_hB008() asm("func_8004A18C");
void func_801EB008(u16 a0) {
    u8 r = 1;
    if (!(D_8006EB5D_hB008 & 1) && D_801F2726_hB008 != 0) {
        if (D_8006EBBE_hB008 == 0x1D8) {
            r = D_8006EBC1_hB008 == 2;
        }
        if (D_8006EBBE_hB008 == 0x1DD) {
            r = 0;
        }
        if (r) {
            func_8004A18C_hB008(a0, 1, 0x80, 0x7F);
        }
    }
}

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EB09C);

extern u8 D_8005783C_r[] asm("D_8005783C");
u8 *func_801EB29C(s32 arg0, s32 arg1) { u8 *base = D_8005783C_r; u8 *t = base + ((s32 *)base)[arg0 + 1]; return t + ((u16 *)t)[arg1]; }

s32 func_8003D8F4_hB2C8(s32, s32, s32) asm("func_8003D8F4");
void func_8003D504_hB2C8(s32) asm("func_8003D504");
extern u8 *D_800723E0_hB2C8 asm("D_800723E0");
void func_801EB2C8(s32 a0, s32 a1, u16 *a2) {
    u8 *buf;
    u8 *p;
    u16 *s;
    s32 i;
    s32 j;
    s32 k;

    k = a0 * 11;
    buf = (u8 *)func_8003D8F4_hB2C8(0x100, 0, 3);
    p = buf;
    s = (u16 *)(D_800723E0_hB2C8 + k * 2);
    for (i = 0; i < 16; i++, s++) {
        for (j = 15; j >= 8; j--) {
            *p++ = (*s >> j) & 1;
        }
        for (j = 7; j >= 0; j--) {
            *p++ = (*s >> j) & 1;
        }
    }
    for (i = 0; i < 11; i++) {
        for (j = 0; j < 16; j++) {
            a2[i * 4 + j / 4] |= buf[i * 16 + j] << ((j % 4) * 4 + a1);
        }
    }
    func_8003D504_hB2C8(buf);
}

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EB414);

void func_801EB414_hmB7EC(s32, s32, s32, s32, u8, s32, u8, s32, s32) asm("func_801EB414");
void func_801EB7EC(s32 a0, s32 a1, s32 a2, s32 a3, u8 a4, s32 a5, u8 a6) { func_801EB414_hmB7EC(a0, a1, a2, a3, a4, a5, a6, 0, 0); }

void func_801EB414_hmB82C(s32, s32, s32, s32, u8, s32, u8, s32, s32) asm("func_801EB414");
void func_801EB82C(s32 a0, s32 a1, s32 a2, s32 a3, u8 a4, s32 a5, u8 a6, s32 a7, s32 a8) { func_801EB414_hmB82C(a0, a1, a2, a3, a4, a5, a6, a7, a8); }

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EB874);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EBBE4);

extern u8 *D_80086FB4_hmBED4 asm("D_80086FB4"); extern u8 D_8007EE88_hmBED4[] asm("D_8007EE88"); extern s32 D_801F299C_hmBED4 asm("D_801F299C"); extern u8 D_8006EB78_hmBED4[] asm("D_8006EB78"); extern u8 *D_8007EE0C_hmBED4 asm("D_8007EE0C"); extern u8 *D_8007EDFC_hmBED4 asm("D_8007EDFC");
void ClearOTagR_hmBED4(u8 *, s32) asm("ClearOTagR"); void func_8003CC2C_hmBED4(s32) asm("func_8003CC2C"); void func_80032FAC_hmBED4(u8 *) asm("func_80032FAC"); void func_800307F8_hmBED4(u8 *) asm("func_800307F8"); void func_8003E444_hmBED4(void) asm("func_8003E444"); void func_801EB09C_hmBED4(s32) asm("func_801EB09C");
void func_801EBED4(void) { D_80086FB4_hmBED4 = (D_80086FB4_hmBED4 == D_8007EE88_hmBED4) ? D_8007EE88_hmBED4 + 0x4090 : D_8007EE88_hmBED4; ClearOTagR_hmBED4(D_80086FB4_hmBED4 + 0x70, 0x1000); ClearOTagR_hmBED4(D_80086FB4_hmBED4 + 0x4070, 8); D_801F299C_hmBED4 = D_801F299C_hmBED4 == 0; func_8003CC2C_hmBED4(D_801F299C_hmBED4); func_80032FAC_hmBED4(D_8006EB78_hmBED4); D_8007EE0C_hmBED4 = D_80086FB4_hmBED4 + 0x70; D_8007EDFC_hmBED4 = D_80086FB4_hmBED4 + 0x70; func_800307F8_hmBED4(D_80086FB4_hmBED4 + 0x78); D_8007EDFC_hmBED4 = D_80086FB4_hmBED4 + 0x4070; func_800307F8_hmBED4(D_80086FB4_hmBED4 + 0x4078); func_8003E444_hmBED4(); func_801EB09C_hmBED4(0); }

s32 DrawOTag_b51(s32) asm("DrawOTag");
s32 DrawSync_b51(s32) asm("DrawSync");
s32 PutDispEnv_b51(s32) asm("PutDispEnv");
s32 PutDrawEnv_b51(s32) asm("PutDrawEnv");
s16 VSync_b51(s32) asm("VSync");
extern s16 D_8007EDF8_b51 asm("D_8007EDF8");
extern s16 D_8007EDFA_b51 asm("D_8007EDFA");
extern s32 D_80086FB4_b51 asm("D_80086FB4");

void func_801EBF9C(void) {
    s16 temp_s0;
    s16 temp_v0;

    temp_s0 = VSync_b51(1);
    DrawSync_b51(0);
    temp_v0 = VSync_b51(1);
    D_8007EDF8_b51 = temp_s0;
    D_8007EDFA_b51 = temp_v0;
    VSync_b51(0);
    PutDispEnv_b51(D_80086FB4_b51 + 0x5C);
    PutDrawEnv_b51(D_80086FB4_b51);
    DrawOTag_b51(D_80086FB4_b51 + 0x406C);
    DrawOTag_b51(D_80086FB4_b51 + 0x408C);
}

typedef struct { s16 x, y, w, h; } RC020;
extern s32 D_8007ED6C_hmC020 asm("D_8007ED6C"); extern u8 D_801F2998_hmC020 asm("D_801F2998");
void ClearImage_hmC020(RC020 *, s32, s32, s32) asm("ClearImage"); void func_801EBED4_hmC020(void) asm("func_801EBED4"); void func_801EBF9C_hmC020(void) asm("func_801EBF9C"); void SetRotMatrix_hmC020(s32) asm("SetRotMatrix"); void SetTransMatrix_hmC020(s32) asm("SetTransMatrix");
void func_801EC020(void) { RC020 r; r.x = 0; r.y = 0; r.w = 0x80; r.h = 0x100; ClearImage_hmC020(&r, 0xFF, 0, 0); D_801F2998_hmC020 = 0; do { func_801EBED4_hmC020(); SetRotMatrix_hmC020(D_8007ED6C_hmC020); SetTransMatrix_hmC020(D_8007ED6C_hmC020); func_801EBF9C_hmC020(); } while (D_801F2998_hmC020 != 5); }

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EC0C4);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EC7E8);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801ECAEC);

s32 func_80044DD4_b52() asm("func_80044DD4");
s32 func_8004582C_b52(s32) asm("func_8004582C");
s32 func_80045F14_b52(s32, s32, s32) asm("func_80045F14");
extern s32 D_80042AE0_b52 asm("D_80042AE0");
extern u8 D_8006EBC0_b52 asm("D_8006EBC0");
extern u8 D_801F27E1_b52 asm("D_801F27E1");

void func_801ECD60(void) {
    if (D_8006EBC0_b52 != 0) {
        func_8004582C_b52(8);
        func_80045F14_b52(2, D_80042AE0_b52, 0);
        do {

        } while (func_80044DD4_b52() != 0);
        D_801F27E1_b52 += 1;
    }
}

extern u8 D_8006EBC0_hCDC0 asm("D_8006EBC0");
extern u8 D_801F27E1_hCDC0 asm("D_801F27E1");
extern s32 func_80044DD4_hCDC0() asm("func_80044DD4");
extern void VSync_hCDC0() asm("VSync");
extern void func_8003FA64_hCDC0() asm("func_8003FA64");
extern void func_8001B13C_hCDC0() asm("func_8001B13C");
void func_801ECDC0(void) {
    if (D_8006EBC0_hCDC0 != 0) {
        switch (D_801F27E1_hCDC0) {
        case 1:
            if (func_80044DD4_hCDC0() == 0) {
                D_801F27E1_hCDC0++;
            }
            break;
        case 2:
            VSync_hCDC0(0);
            func_8003FA64_hCDC0();
            VSync_hCDC0(0);
            func_8001B13C_hCDC0();
            D_801F27E1_hCDC0++;
            break;
        }
    }
}

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 p1; s16 x3, y3; u8 u3, v3; u16 p2; } PFT4_CE54;
extern PFT4_CE54 *D_1F800014_hmCE54 asm("D_1F800014"); extern u8 *D_80086FB4_hmCE54 asm("D_80086FB4");
void AddPrim_hmCE54(void *, void *) asm("AddPrim"); u16 GetTPage_hmCE54(s32, s32, s32, s32) asm("GetTPage"); u16 GetClut_hmCE54(s32, s32) asm("GetClut");
void func_801ECE54(void) { s32 i, j; for (i = 0; i < 8; i++) { s32 ya, xb; j = 0; ya = i << 5; xb = 0x20; for (; j < 10; j++) { PFT4_CE54 *p = D_1F800014_hmCE54; D_1F800014_hmCE54 = p + 1; ((u8 *)p)[3] = 9; p->code = 0x2C; p->r0 = 0x80; p->g0 = 0x80; p->b0 = 0x80; p->clut = GetClut_hmCE54(0x1D0, 0xF1); p->tpage = GetTPage_hmCE54(0, 0, 0x380, 0x110); p->x1 = xb; p->x3 = xb; p->v2 = 0x30; p->v3 = 0x30; p->u0 = 0; p->v0 = 0x10; p->u1 = 0x20; p->v1 = 0x10; p->u2 = 0; p->u3 = 0x20; p->x0 = j << 5; p->y0 = ya; p->y1 = ya; p->x2 = j << 5; p->y2 = (i + 1) << 5; p->y3 = (i + 1) << 5; AddPrim_hmCE54(D_80086FB4_hmCE54 + 0x70, p); xb += 0x20; } } }

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801ECFA4);

s32 func_801EADE0_b53(s32) asm("func_801EADE0");
s32 func_801EAE50_b53(s32, s32, u8, s32, s32) asm("func_801EAE50");
extern u8 D_801F27E6_b53 asm("D_801F27E6");
extern u8 D_801F27E9_b53 asm("D_801F27E9");

void func_801ED0F4(void) {
    if (D_801F27E9_b53 == 0) {
        func_801EADE0_b53(0x24);
        func_801EAE50_b53(0x134, 0x10, D_801F27E6_b53, 2, 0x60606060);
    }
}

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801ED144);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801ED758);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801ED894);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EDA10);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EDAF4);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EDC5C);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EDF44);

s32 func_801EADE0_b54(s32) asm("func_801EADE0");
s32 func_801EAEA8_b54(s32, s16, s32) asm("func_801EAEA8");
s32 func_801ED758_b54() asm("func_801ED758");
s32 func_801ED894_b54() asm("func_801ED894");
s32 func_801EDA10_b54() asm("func_801EDA10");
s32 func_801EDAF4_b54() asm("func_801EDAF4");
s32 func_801EDC5C_b54() asm("func_801EDC5C");
s32 func_801EDF44_b54() asm("func_801EDF44");
extern u8 D_801F2728_b54 asm("D_801F2728");
extern s16 D_801F27E4_b54 asm("D_801F27E4");
extern u8 D_801F27E7_b54 asm("D_801F27E7");

void func_801EE278(void) {
    if (D_801F27E7_b54 != 0) {
        func_801ED758_b54();
    }
    switch (D_801F27E7_b54) {
    case 1:
    case 2:
        if (D_801F2728_b54 == 0) {
            func_801ED894_b54();
        } else {
            func_801EDC5C_b54();
        }
        break;
    case 3:
        func_801EDA10_b54();
        break;
    case 4:
        func_801EDF44_b54();
        break;
    case 5:
        func_801EDAF4_b54();
        break;
    }
    func_801EADE0_b54(0x2C);
    func_801EAEA8_b54(0xB0, D_801F27E4_b54, 3);
}

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EE358);

typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } PF4_E4BC;
typedef struct { u32 tag; u32 code; } DT_E4BC;
typedef struct { u8 pad[0x14]; u8 *prim; } SP_E4BC;
extern u8 *D_80086FB4_hmE4BC asm("D_80086FB4");
void func_801EADE0_hmE4BC(s32) asm("func_801EADE0"); void func_801EAEA8_hmE4BC(s32, s32, s32) asm("func_801EAEA8"); void func_80011554_hmE4BC(void *) asm("func_80011554"); void func_80011474_hmE4BC(void *, s32) asm("func_80011474"); void AddPrim_hmE4BC(void *, void *) asm("AddPrim"); void SetDrawTPage_hmE4BC(void *, s32, s32, s32) asm("SetDrawTPage");
void func_801EE4BC(void) { PF4_E4BC *p; DT_E4BC *t; func_801EADE0_hmE4BC(0x34); func_801EAEA8_hmE4BC(0xA0, 0x70, 1); p = (PF4_E4BC *)((SP_E4BC *)0x1F800000)->prim; ((SP_E4BC *)0x1F800000)->prim = (u8 *)(p + 1); func_80011554_hmE4BC(p); p->x0 = 0; p->y0 = 0; p->x1 = 0x140; p->y1 = 0; p->x2 = 0; p->y2 = 0xE0; p->x3 = 0x140; p->y3 = 0xE0; p->r0 = 0x50; p->g0 = 0x50; p->b0 = 0x50; func_80011474_hmE4BC(p, 1); AddPrim_hmE4BC(D_80086FB4_hmE4BC + 0x70, p); t = (DT_E4BC *)((SP_E4BC *)0x1F800000)->prim; ((SP_E4BC *)0x1F800000)->prim = (u8 *)(t + 1); SetDrawTPage_hmE4BC(t, 0, 0, 0x40); AddPrim_hmE4BC(D_80086FB4_hmE4BC + 0x70, t); }

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EE5A4);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EE800);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EEB0C);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EEEE4);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EF068);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EF538);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EF5F8);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EF96C);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EFB50);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801EFD64);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801F0000);

s32 func_8003D504_b55(s32) asm("func_8003D504");
s32 func_801EE5A4_b55() asm("func_801EE5A4");
s32 func_801EE800_b55() asm("func_801EE800");
s32 func_801F0000_b55() asm("func_801F0000");
extern u8 D_8006EBC1_b55 asm("D_8006EBC1");
extern s32 D_801F2714_b55 asm("D_801F2714");
extern u8 D_801F27E1_b55 asm("D_801F27E1");
extern s32 D_801F5020_b55 asm("D_801F5020");
extern s32 D_801F5024_b55 asm("D_801F5024");
extern s32 D_801F5028_b55 asm("D_801F5028");
extern s32 D_801F5034_b55 asm("D_801F5034");
extern s32 D_801F5038_b55 asm("D_801F5038");
extern u8 D_801F5E93_b55 asm("D_801F5E93");

void func_801F06A4(void) {
    if (D_8006EBC1_b55 == 0) {
        func_801F0000_b55();
        func_801EE5A4_b55();
        if (D_801F5E93_b55 != 0) {
            D_801F2714_b55 = (D_801F2714_b55 * 0x7D) / 100;
        }
        func_801EE800_b55();
    }
    func_8003D504_b55(D_801F5020_b55);
    func_8003D504_b55(D_801F5028_b55);
    func_8003D504_b55(D_801F5024_b55);
    func_8003D504_b55(D_801F5034_b55);
    func_8003D504_b55(D_801F5038_b55);
    D_801F27E1_b55 += 1;
}

typedef struct { u8 pad[0x16]; s16 x16; u8 pad1[0xB0 - 0x18]; s32 xB0; u8 pad2[4]; s16 xB8; u8 pad3[0x438 - 0xBA]; } E0784_h0784;
extern u8 D_801F4FD0_h0784[] asm("D_801F4FD0");
extern u8 D_801F2890_h0784 asm("D_801F2890");
extern E0784_h0784 D_801F29A8_h0784[] asm("D_801F29A8");
s32 func_801F0784(void) {
    s32 r = 1;
    s32 i;
    for (i = 0; i < 3; i++) {
        if (D_801F4FD0_h0784[i] != 0xFF && !(D_801F29A8_h0784[i].xB0 & 0x80) && D_801F29A8_h0784[i].xB8 < D_801F29A8_h0784[i].x16) {
            r = 0;
            D_801F2890_h0784++;
        }
    }
    return r;
}

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801F080C);

extern u8 D_801F2724_hm0BD0 asm("D_801F2724"); extern u16 D_801F5B58_hm0BD0[] asm("D_801F5B58"); extern u16 D_801F5568_hm0BD0[] asm("D_801F5568"); extern u16 D_801F5C88_hm0BD0[] asm("D_801F5C88"); void func_801F080C_hm0BD0(u16 *, u16 *) asm("func_801F080C");
void func_801F0BD0(void) { u8 pad[0x18]; s32 i, j, n = 0; for (i = 0; i < D_801F2724_hm0BD0; i++) { for (j = 0; j < 0x90; j++) { if (D_801F5B58_hm0BD0[j] == D_801F5568_hm0BD0[i]) { D_801F5C88_hm0BD0[j]++; break; } if (D_801F5B58_hm0BD0[j] == 0) { n++; D_801F5B58_hm0BD0[j] = D_801F5568_hm0BD0[i]; D_801F5C88_hm0BD0[j] = 1; break; } } } D_801F2724_hm0BD0 = n; func_801F080C_hm0BD0(D_801F5B58_hm0BD0, D_801F5C88_hm0BD0); }

typedef struct { u8 pad[0x2B98]; u16 a[0xC0]; } S0CA4_h0CA4;
extern S0CA4_h0CA4 D_8006EBC8_h0CA4 asm("D_8006EBC8");
u16 func_801F0CA4(u16 a0) {
    u8 r = 1;
    s32 i;
    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8_h0CA4.a[i] == a0) {
            r = 0;
            break;
        }
    }
    if (r) {
        for (i = 0; i < 0xC0; i++) {
            if (D_8006EBC8_h0CA4.a[i] == 0) {
                D_8006EBC8_h0CA4.a[i] = a0;
                break;
            }
        }
    }
    return i;
}

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801F0D24);

typedef struct { u8 pad[0x16]; s16 x16; u8 pad1[0xB0 - 0x18]; s32 xB0; u8 pad2[4]; s16 xB8; u8 pad3[0x438 - 0xBA]; } E1074_h1074;
extern u8 D_801F4FD0_h1074[] asm("D_801F4FD0");
extern E1074_h1074 D_801F29A8_h1074[] asm("D_801F29A8");
s32 func_801F1074(s32 a0, u8 a1) {
    s32 r = 0;
    E1074_h1074 *p;
    if (D_801F4FD0_h1074[a1] != 0xFF) {
        p = &D_801F29A8_h1074[a1];
        if (!(p->xB0 & 0x80) && p->xB8 < p->x16) {
            p->xB8 += a0;
            r = 1;
            if (p->xB8 >= p->x16) {
                p->xB8 = p->x16;
            }
        }
    }
    return r;
}

typedef struct { u8 pad[0xA]; u8 b; u8 pad2[5]; } S1110;
extern S1110 *D_801F5030_hm1110 asm("D_801F5030"); extern u16 D_801F2894_hm1110[] asm("D_801F2894"); u8 func_801F1074_hm1110(s16, u8) asm("func_801F1074");
void func_801F1110(u16 a0) { S1110 *p; u8 b; s16 v; s32 i; p = &D_801F5030_hm1110[a0]; b = p->b; v = D_801F2894_hm1110[b & 3]; if (b & 0x80) { for (i = 0; i < 3; i++) func_801F1074_hm1110(v, i); } else { for (i = 0; i < 3; i++) { if (func_801F1074_hm1110(v, i)) break; } } }

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801F11C0);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801F1458);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801F15B4);

s32 func_801F06A4_b56() asm("func_801F06A4");
s32 func_801F15B4_b56() asm("func_801F15B4");
extern u8 D_8006EB5D_b56 asm("D_8006EB5D");
extern u8 D_801F2718_b56 asm("D_801F2718");
extern s8 D_801F27E7_b56 asm("D_801F27E7");
extern s8 D_801F2998_b56 asm("D_801F2998");

void func_801F17E4(void) {
    if (D_8006EB5D_b56 & 3) {
        D_801F27E7_b56 = 2;
        return;
    }
    if (D_801F2718_b56 == 1) {
        func_801F06A4_b56();
        D_801F2998_b56 = 0;
        D_801F2718_b56 = 2;
        return;
    }
    func_801F15B4_b56();
}

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801F1858);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801F1900);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801F1AE4);

extern u8 D_801F2727_hm1D00 asm("D_801F2727"); extern u8 D_8006EB5D_hm1D00 asm("D_8006EB5D"); extern s32 D_801F28A4_hm1D00 asm("D_801F28A4"); extern u8 D_801F27E7_hm1D00 asm("D_801F27E7");
void func_801EE4BC_hm1D00(void) asm("func_801EE4BC"); s32 func_801F1AE4_hm1D00(void) asm("func_801F1AE4"); void func_801EE358_hm1D00(void) asm("func_801EE358"); void func_801ED0F4_hm1D00(void) asm("func_801ED0F4"); void func_801ED144_hm1D00(void) asm("func_801ED144"); void func_801EE278_hm1D00(void) asm("func_801EE278"); void func_801ECFA4_hm1D00(void) asm("func_801ECFA4"); void func_801ECE54_hm1D00(void) asm("func_801ECE54");
u8 func_801F1D00(void) { s32 r = 1; if (D_801F2727_hm1D00 != 0) { if (D_8006EB5D_hm1D00 & 3) goto end; func_801EE4BC_hm1D00(); } else { r = func_801F1AE4_hm1D00(); if (!(D_8006EB5D_hm1D00 & 3)) { func_801EE358_hm1D00(); } else if (D_801F28A4_hm1D00 != 0) { D_801F27E7_hm1D00 = 1; D_801F28A4_hm1D00 = 0; } } if (!(D_8006EB5D_hm1D00 & 3)) { func_801ED0F4_hm1D00(); func_801ED144_hm1D00(); func_801EE278_hm1D00(); func_801ECFA4_hm1D00(); func_801ECE54_hm1D00(); } end: return r; }

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801F1DE8);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801F1E5C);

INCLUDE_ASM("asm/ov_result/nonmatchings/result_801EA000", func_801F23F0);

INCLUDE_RODATA("asm/ov_result/nonmatchings/result_801EA000", D_801F2704);
