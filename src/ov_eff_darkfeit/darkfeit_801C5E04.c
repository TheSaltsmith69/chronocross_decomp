#include "common.h"

INCLUDE_ASM("asm/ov_eff_darkfeit/nonmatchings/darkfeit_801C5E04", func_801C5E04);

/* twin of func_801C65D4 */
u16 *func_8003C630_b13_b17(s32, s32 *) asm("func_8003C630");
void func_801C6610_b13_1C604C_b17() asm("func_801C604C");
void func_801C6010(s32 arg0, u8 *arg1)
{
  *func_8003C630_b13_b17(4, func_801C6610_b13_1C604C_b17) = *((u16 *) (arg1 + 4));
}

INCLUDE_ASM("asm/ov_eff_darkfeit/nonmatchings/darkfeit_801C5E04", func_801C604C);

INCLUDE_ASM("asm/ov_eff_darkfeit/nonmatchings/darkfeit_801C5E04", func_801C62B8);

typedef struct { s16 x, y, w, h; } Rect_e3;
extern u8 D_801C8C40_e3[] asm("D_801C8C40");
extern s32 D_801C8C38_e3 asm("D_801C8C38");
extern s32 D_801C8C3C_e3 asm("D_801C8C3C");
extern u16 D_801C8D38_e3[] asm("D_801C8D38");
void func_80029C68_e3(u8 *) asm("func_80029C68");
void func_8002E5B8_e3(void) asm("func_8002E5B8");
s32 func_80041F0C_e3(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_e3(s32) asm("func_80041F6C");
u8 **func_800309D0_e3(s32) asm("func_800309D0");
void StoreImage_e3(Rect_e3 *, u16 *) asm("StoreImage");

/* Effect setup: loads the "kie0"/"kie1" resources and saves the palette row from VRAM. */
void func_801C6388(void) {
    Rect_e3 rect;
    s32 res;

    func_80029C68_e3(D_801C8C40_e3);
    func_8002E5B8_e3();
    res = func_80041F0C_e3(10, 0x3065696B);
    if (res != 0) {
        D_801C8C38_e3 = func_80041F6C_e3(res);
    }
    res = func_80041F0C_e3(10, 0x3165696B);
    if (res != 0) {
        D_801C8C3C_e3 = func_80041F6C_e3(res);
    }
    *(s16 *)(*func_800309D0_e3(0) + 0x146) = 8;
    rect.x = 0;
    rect.y = 0xEF;
    rect.w = 0x100;
    rect.h = 1;
    StoreImage_e3(&rect, D_801C8D38_e3);
}

void func_801C6444(void) {
}

typedef struct { s16 x, y, w, h; } Rect_d3;
extern u16 D_1F800010_d3 asm("D_1F800010");
extern u16 D_801C8D38_d3[] asm("D_801C8D38");
extern u16 D_801C8F38_d3[] asm("D_801C8F38");
void func_80033F20_d3(s16 *) asm("func_80033F20");
void LoadImage_d3(Rect_d3 *, u16 *) asm("LoadImage");

#define gte_lddp_d3(r0) __asm__ volatile ("addu $12, %0, $0; mtc2 $12, $8" : : "r"(r0) : "$12")
#define gte_ldlvl_d3(r0) __asm__ volatile ("addu $12, %0, $0; lwc2 $9, 0($12); lwc2 $10, 4($12); lwc2 $11, 8($12)" : : "r"(r0) : "$12")
#define gte_gpf12_d3() __asm__ volatile ("nop; nop; gpf 1")
#define gte_stlvl_d3(r0) __asm__ volatile ("addu $12, %0, $0; swc2 $9, 0($12); swc2 $10, 4($12); swc2 $11, 8($12)" : : "r"(r0) : "$12", "memory")

/* Fades the 256-colour palette towards black as the timer runs out, then uploads it to VRAM. */
void func_801C644C(s16 *obj) {
    s32 c[3];
    Rect_d3 rect;
    s32 level;
    s16 t;
    u16 *src;
    u16 *dst;
    s32 i;

    t = obj[0] += D_1F800010_d3;
    if (obj[1] < t) {
        level = 0;
        func_80033F20_d3(obj);
    } else {
        level = 0x100 - (t << 8) / obj[1];
    }
    src = D_801C8D38_d3;
    dst = D_801C8F38_d3;
    gte_lddp_d3(level << 4);
    i = 0;
    do {
        c[0] = *src & 0x1F;
        c[1] = *src & 0x3E0;
        c[2] = *src & 0x7C00;
        gte_ldlvl_d3(c);
        gte_gpf12_d3();
        gte_stlvl_d3(c);
        i++;
        src++;
        *dst++ = ((u16)c[0] & 0x1F) | ((u16)c[1] & 0x3E0) | ((u16)c[2] & 0x7C00) | 0x8000;
    } while (i != 0x100);
    rect.x = 0;
    rect.y = 0xEF;
    rect.w = 0x100;
    rect.h = 1;
    LoadImage_d3(&rect, D_801C8F38_d3);
}

s32 func_80029C94_b108(s32 *) asm("func_80029C94");
extern s32 D_801C8C40_b108 asm("D_801C8C40");

void func_801C65A0(void) {
    func_80029C94_b108(&D_801C8C40_b108);
}

INCLUDE_ASM("asm/ov_eff_darkfeit/nonmatchings/darkfeit_801C5E04", func_801C65C4);

INCLUDE_ASM("asm/ov_eff_darkfeit/nonmatchings/darkfeit_801C5E04", func_801C6B30);
