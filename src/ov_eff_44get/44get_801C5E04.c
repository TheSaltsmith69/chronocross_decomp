#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b0_b703(s32, s32) asm("func_8002CEB4");
void func_801CB108_b0_b0_1C5F7C_b703(void) asm("func_801C5F7C");
void func_801CAEC8_b0_b0_1C5EF8_b703(s32) asm("func_801C5EF8");
void func_801CB008_b0_b0_1C5F20_b703(s32) asm("func_801C5F20");
void func_801CB0C0_b0_b0_1C5F60_b703(s32) asm("func_801C5F60");
void func_801CB134_b0_b0_1C5FC0_b703(void) asm("func_801C5FC0");
void func_801CB4CC_b0_b0_1C632C_b703(void) asm("func_801C632C");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CB108_b0_b0_1C5F7C_b703();
        break;
    case 0x180:
        func_801CAEC8_b0_b0_1C5EF8_b703(arg1);
        break;
    case 0x181:
        func_801CB008_b0_b0_1C5F20_b703(arg1);
        break;
    case 0x182:
        func_801CB0C0_b0_b0_1C5F60_b703(arg1);
        break;
    case 1:
        func_801CB134_b0_b0_1C5FC0_b703();
        break;
    case 2:
        func_801CB4CC_b0_b0_1C632C_b703();
        ret = func_8002CEB4_b0_b0_b703(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b0_b703(mode, arg1);
        break;
    }
    return ret;
}

extern s32 D_801C6A84_b95 asm("D_801C6A84");
extern s32 D_801C6A88_b95 asm("D_801C6A88");
extern s32 D_801C6AA0_b95 asm("D_801C6AA0");

void func_801C5EF8(u8 *arg0) {
    D_801C6A88_b95 = 0x180;
    D_801C6AA0_b95 = (s32) *(s16 *)(arg0 + 8);
    D_801C6A84_b95 = (s32) *(s16 *)(arg0 + 4);
}

extern s32 D_801C6A78_b96 asm("D_801C6A78");
extern s32 D_801C6A7C_b96 asm("D_801C6A7C");
extern s32 D_801C6A80_b96 asm("D_801C6A80");
extern s32 D_801C6A84_b96 asm("D_801C6A84");
extern s32 D_801C6A88_b96 asm("D_801C6A88");

void func_801C5F20(u8 *arg0) {
    D_801C6A88_b96 = 0x181;
    D_801C6A80_b96 = (s32) *(s16 *)(arg0 + 0xE);
    D_801C6A78_b96 = (s32) *(s16 *)(arg0 + 0xC);
    D_801C6A7C_b96 = (s32) *(s16 *)(arg0 + 0x10);
    D_801C6A84_b96 = (s32) *(s16 *)(arg0 + 4);
}

extern s32 D_801C6A84_b97 asm("D_801C6A84");
extern s32 D_801C6A88_b97 asm("D_801C6A88");

void func_801C5F60(u8 *arg0) {
    D_801C6A88_b97 = 0x182;
    D_801C6A84_b97 = (s32) *(s16 *)(arg0 + 4);
}

s32 func_80029C68_b98(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b98() asm("func_8002E5B8");
extern s32 D_801C6A0C_b98 asm("D_801C6A0C");
extern s32 D_801C6A6C_b98 asm("D_801C6A6C");
extern s32 D_801C6A70_b98 asm("D_801C6A70");
extern s32 D_801C6A74_b98 asm("D_801C6A74");

void func_801C5F7C(void) {
    D_801C6A6C_b98 = 0;
    D_801C6A70_b98 = 0;
    D_801C6A74_b98 = 0;
    func_80029C68_b98(&D_801C6A0C_b98);
    func_8002E5B8_b98();
}

INCLUDE_ASM("asm/ov_eff_44get/nonmatchings/44get_801C5E04", func_801C5FC0);

typedef struct { u8 pad[0x2A]; s16 h; } S632C_h632C;
extern S632C_h632C **D_801C6A94_h632C asm("D_801C6A94");
extern u8 D_801C6A0C_h632C[] asm("D_801C6A0C");
extern s16 D_1F800010_h632C asm("D_1F800010");
extern S632C_h632C **func_800309D0_h632C() asm("func_800309D0");
extern void func_80096354_h632C() asm("func_80096354");
extern void func_80029C94_h632C() asm("func_80029C94");
void func_801C632C(void) {
    S632C_h632C **p = func_800309D0_h632C(0);
    S632C_h632C *q = *p;
    s32 t;
    D_801C6A94_h632C = p;
    t = D_1F800010_h632C;
    q->h = 0x40;
    func_80096354_h632C(q, (s16)(t * 64));
    func_80029C94_h632C(D_801C6A0C_h632C);
}

extern s32 D_801C6A80_h6380 asm("D_801C6A80");
extern s32 D_801C6A70_h6380 asm("D_801C6A70");
extern s32 D_801C6A78_h6380 asm("D_801C6A78");
extern s32 func_80025044_h6380() asm("func_80025044");
void func_801C6380(s16 *a0, s16 *a1) {
    s32 s = D_801C6A80_h6380;
    s32 *q = &D_801C6A70_h6380;
    s32 *r = &D_801C6A78_h6380;
    a1[0] = a0[0] + ((func_80025044_h6380(*q + (a0[1] << s)) * *r) >> 12);
    a1[1] = a0[1];
    a1[2] = a0[2];
}

INCLUDE_ASM("asm/ov_eff_44get/nonmatchings/44get_801C5E04", func_801C6410);

s32 func_80094140_b4(s32) asm("func_80094140");
s32 SetRotMatrix_b4(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b4(s32) asm("SetTransMatrix");
s32 func_80094318_b4(s32) asm("func_80094318");
s32 func_8009CDDC_b4(s32, s32) asm("func_8009CDDC");
s32 func_801C6410_b4(s32, s32, s32) asm("func_801C6410");
extern s32 D_800A123C_b4 asm("D_800A123C");
extern s32 D_800A1240_b4 asm("D_800A1240");
extern s32 D_800A1274_b4 asm("D_800A1274");

void func_801C6924(s32 arg0, s32 arg1) {
    s32 temp_s0;
    s32 temp_s2;

    temp_s0 = D_800A123C_b4;
    temp_s2 = D_800A1240_b4;
    func_80094140_b4(arg0);
    func_80094318_b4(arg0);
    func_801C6410_b4(arg0, temp_s0, temp_s2);
    SetRotMatrix_b4(D_800A1274_b4);
    SetTransMatrix_b4(D_800A1274_b4);
    func_8009CDDC_b4(arg0, arg1);
}
