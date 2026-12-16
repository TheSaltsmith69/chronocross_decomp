#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b0_b709(s32, s32) asm("func_8002CEB4");
void func_801CB108_b0_b0_1C622C_b709(void) asm("func_801C622C");
void func_801CAEC8_b0_b0_1C5EF8_b709(s32) asm("func_801C5EF8");
void func_801CB008_b0_b0_1C6038_b709(s32) asm("func_801C6038");
void func_801CB0C0_b0_b0_1C60F0_b709(s32) asm("func_801C60F0");
void func_801CB134_b0_b0_1C633C_b709(void) asm("func_801C633C");
void func_801CB4CC_b0_b0_1C6640_b709(void) asm("func_801C6640");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CB108_b0_b0_1C622C_b709();
        break;
    case 0x180:
        func_801CAEC8_b0_b0_1C5EF8_b709(arg1);
        break;
    case 0x181:
        func_801CB008_b0_b0_1C6038_b709(arg1);
        break;
    case 0x182:
        func_801CB0C0_b0_b0_1C60F0_b709(arg1);
        break;
    case 1:
        func_801CB134_b0_b0_1C633C_b709();
        break;
    case 2:
        func_801CB4CC_b0_b0_1C6640_b709();
        ret = func_8002CEB4_b0_b0_b709(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b0_b709(mode, arg1);
        break;
    }
    return ret;
}

typedef struct { s16 x, y, w, h; } Rect_j3;
extern s32 D_801C7BF8_j3 asm("D_801C7BF8");
extern s32 D_801C7BFC_j3 asm("D_801C7BFC");
extern s32 D_801C7C00_j3 asm("D_801C7C00");
extern u8 **D_801C7C14_j3 asm("D_801C7C14");
extern s32 D_801C7E20_j3[2] asm("D_801C7E20");
extern s32 D_801C7E28_j3[2] asm("D_801C7E28");
extern s32 D_801C7E70_j3 asm("D_801C7E70");
extern s32 D_801C7E74_j3 asm("D_801C7E74");
u8 **func_8003099C_j3(s32) asm("func_8003099C");
void func_8009635C_j3(u8 *, s32, s32) asm("func_8009635C");
void func_800961A4_j3(u8 *, s32) asm("func_800961A4");
s32 func_8003D8F4_j3(s32, s32, s32) asm("func_8003D8F4");
void StoreImage_j3(Rect_j3 *, s32) asm("StoreImage");
void DrawSync_j3(s32) asm("DrawSync");

/* Effect setup: grabs the target actor, then saves its two palette rows from VRAM. */
void func_801C5EF8(u8 *arg0) {
    Rect_j3 rect;
    u8 **h;
    u8 *obj;
    u16 clut;
    s32 i;
    s32 t;

    t = *(s16 *)(arg0 + 4);
    D_801C7BF8_j3 = 0x180;
    D_801C7BFC_j3 = 0;
    D_801C7C00_j3 = t;
    h = func_8003099C_j3(0);
    obj = *h;
    D_801C7C14_j3 = h;
    *(s16 *)(obj + 0x22) = 0;
    func_8009635C_j3(obj, 0x80, 0x1E);
    func_800961A4_j3(obj, 1);
    clut = *(u16 *)(obj + 0x76);
    rect.w = 0x100;
    D_801C7E70_j3 = (clut & 0x3F) << 4;
    D_801C7E74_j3 = clut >> 6;
    rect.x = D_801C7E70_j3;
    rect.y = D_801C7E74_j3;
    rect.h = 1;
    for (i = 0; i < 2; i++) {
        D_801C7E20_j3[i] = func_8003D8F4_j3(0x200, 0, 6);
        D_801C7E28_j3[i] = func_8003D8F4_j3(0x200, 0, 6);
        StoreImage_j3(&rect, D_801C7E20_j3[i]);
        DrawSync_j3(0);
        rect.y++;
    }
}

typedef struct { s16 x, y, w, h; } Rect_k3;
extern s32 D_801C7E20_k3[2] asm("D_801C7E20");
extern s32 D_801C7E28_k3[2] asm("D_801C7E28");
extern u16 D_801C7E70_k3 asm("D_801C7E70");
extern u16 D_801C7E74_k3 asm("D_801C7E74");
void LoadImage_k3(Rect_k3 *, s32) asm("LoadImage");
void DrawSync_k3(s32) asm("DrawSync");
void func_8003D504_k3(s32) asm("func_8003D504");

/* Uploads two palette rows to VRAM, then frees the source buffers. */
void func_801C6038(void) {
    Rect_k3 rect;

    rect.w = 0x100;
    rect.h = 1;
    rect.x = D_801C7E70_k3;
    rect.y = D_801C7E74_k3;
    LoadImage_k3(&rect, D_801C7E20_k3[0]);
    DrawSync_k3(0);
    rect.y++;
    LoadImage_k3(&rect, D_801C7E20_k3[1]);
    DrawSync_k3(0);
    func_8003D504_k3(D_801C7E20_k3[0]);
    func_8003D504_k3(D_801C7E20_k3[1]);
    func_8003D504_k3(D_801C7E28_k3[0]);
    func_8003D504_k3(D_801C7E28_k3[1]);
}

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C60F0);

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C622C);

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C627C);

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C633C);

s32 func_80029C94_b154(s32 *) asm("func_80029C94");
u8 **func_8003099C_b154(s32) asm("func_8003099C");
s32 func_8009635C_b154(u8 *, s32, s32) asm("func_8009635C");
extern s32 D_801C7B94_b154 asm("D_801C7B94");
extern u8 **D_801C7C14_b154 asm("D_801C7C14");

void func_801C6640(void) {
    u8 *temp_s0;
    u8 **temp_v0;

    temp_v0 = func_8003099C_b154(0);
    temp_s0 = *temp_v0;
    D_801C7C14_b154 = temp_v0;
    func_8009635C_b154(temp_s0, 1, 1);
    *(s16 *)(temp_s0 + 0x22) = 1;
    func_80029C94_b154(&D_801C7B94_b154);
}

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C6694);

/* near-twin of func_801C6148 (0 immediates changed) */
extern u8 D_801C7E90_b707[] asm("D_801C7E90");
/* Clear the 2000-byte work buffer, walking it from the end. */
void func_801C67EC(void) {
    s32 i = 1999;
    u8 *p = D_801C7E90_b707 + i;

    do {
        *p = 0;
        i--;
        p--;
    } while (i >= 0);
}

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C6814);

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C68E0);

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C6BB4);

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C6EE4);

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C7280);

INCLUDE_ASM("asm/ov_eff_ki_deth/nonmatchings/ki_deth_801C5E04", func_801C772C);
