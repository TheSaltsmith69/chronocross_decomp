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

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C5EF8);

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

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C5FD4);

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

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C61D0);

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

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C7024);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C722C);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C7338);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C76A0);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C7AB8);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C7E14);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C8230);

INCLUDE_ASM("asm/ov_eff_46black/nonmatchings/46black_801C5E04", func_801C8770);
