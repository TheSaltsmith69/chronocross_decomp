#include "common.h"

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C5E04);

s32 func_8001AAB8_b163() asm("func_8001AAB8");
s32 func_80033F20_b163(s32) asm("func_80033F20");

void func_801C63B0(s32 arg0) {
    if (func_8001AAB8_b163() != 0) {
        func_80033F20_b163(arg0);
    }
}

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C63E4);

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

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C69C0);

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C6B0C);

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C6C30);

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C6DF8);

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

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C72DC);

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C7408);

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C78BC);

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C79EC);

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C7C64);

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

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C81BC);

INCLUDE_ASM("asm/ov_eff_lasdes2/nonmatchings/lasdes2_801C5E04", func_801C8708);
