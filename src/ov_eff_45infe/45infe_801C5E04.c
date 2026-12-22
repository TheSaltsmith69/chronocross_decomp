#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b0_b704(s32, s32) asm("func_8002CEB4");
void func_801CB108_b0_b0_1C60F4_b704(void) asm("func_801C60F4");
void func_801CAEC8_b0_b0_1C5EF8_b704(s32) asm("func_801C5EF8");
void func_801CB008_b0_b0_1C5F54_b704(s32) asm("func_801C5F54");
void func_801CB0C0_b0_b0_1C6000_b704(s32) asm("func_801C6000");
void func_801CB134_b0_b0_1C6190_b704(void) asm("func_801C6190");
void func_801CB4CC_b0_b0_1C626C_b704(void) asm("func_801C626C");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CB108_b0_b0_1C60F4_b704();
        break;
    case 0x180:
        func_801CAEC8_b0_b0_1C5EF8_b704(arg1);
        break;
    case 0x181:
        func_801CB008_b0_b0_1C5F54_b704(arg1);
        break;
    case 0x182:
        func_801CB0C0_b0_b0_1C6000_b704(arg1);
        break;
    case 1:
        func_801CB134_b0_b0_1C6190_b704();
        break;
    case 2:
        func_801CB4CC_b0_b0_1C626C_b704();
        ret = func_8002CEB4_b0_b0_b704(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b0_b704(mode, arg1);
        break;
    }
    return ret;
}

INCLUDE_ASM("asm/ov_eff_45infe/nonmatchings/45infe_801C5E04", func_801C5EF8);

extern s32 *D_801C6A40_h5F54 asm("D_801C6A40");
extern s32 *func_80030934_h5F54() asm("func_80030934");
extern s32 *func_800309D0_h5F54() asm("func_800309D0");
extern s32 D_801C6A18_h5F54 asm("D_801C6A18");
extern s32 D_801C6A4C_h5F54 asm("D_801C6A4C");
extern s32 D_801C6A44_h5F54 asm("D_801C6A44");
extern s32 D_801C6A48_h5F54 asm("D_801C6A48");
extern void func_80096190_h5F54() asm("func_80096190");
void func_801C5F54(s16 *a0) {
    s32 i = 0;
    s32 q;
    while ((D_801C6A40_h5F54 = func_80030934_h5F54(i)) != 0) {
        q = *D_801C6A40_h5F54;
        if (D_801C6A40_h5F54 != func_800309D0_h5F54(0)) {
            func_80096190_h5F54(q, 1);
        }
        i++;
    }
    D_801C6A18_h5F54 = 0x181;
    D_801C6A4C_h5F54 = 0;
    D_801C6A44_h5F54 = -a0[4];
    D_801C6A48_h5F54 = a0[2];
}

INCLUDE_ASM("asm/ov_eff_45infe/nonmatchings/45infe_801C5E04", func_801C6000);

typedef struct { s32 x, y, z, w; } V60F4_h60F4;
typedef struct { s16 x, y, z, w; } H60F4_h60F4;
typedef struct { u8 pad[0x84]; V60F4_h60F4 v; u8 pad2[0x10]; H60F4_h60F4 h; } S60F4_h60F4;
extern S60F4_h60F4 **D_801C6A40_h60F4 asm("D_801C6A40");
extern S60F4_h60F4 **func_800309D0_h60F4() asm("func_800309D0");
extern V60F4_h60F4 D_801C6A2C_h60F4 asm("D_801C6A2C");
extern s32 D_801C6A14_h60F4 asm("D_801C6A14");
extern u8 D_801C69B4_h60F4[] asm("D_801C69B4");
extern void func_80029C68_h60F4() asm("func_80029C68");
extern void func_8002E5B8_h60F4() asm("func_8002E5B8");
void func_801C60F4(void) {
    S60F4_h60F4 **p = func_800309D0_h60F4(0);
    D_801C6A40_h60F4 = p;
    D_801C6A2C_h60F4 = (*p)->v;
    D_801C6A14_h60F4 = 0;
    D_801C6A2C_h60F4.x >>= 12;
    D_801C6A2C_h60F4.y >>= 12;
    D_801C6A2C_h60F4.z >>= 12;
    func_80029C68_h60F4(D_801C69B4_h60F4);
    func_8002E5B8_h60F4();
}

extern s32 *D_801C6A40_h6190 asm("D_801C6A40");
extern s32 *func_800309D0_h6190() asm("func_800309D0");
extern s32 D_801C6A18_h6190 asm("D_801C6A18");
extern s32 D_801C6A4C_h6190 asm("D_801C6A4C");
extern s32 D_8007ED6C_h6190 asm("D_8007ED6C");
extern s32 D_8007EE0C_h6190 asm("D_8007EE0C");
extern s32 D_800A1274_h6190 asm("D_800A1274");
extern s32 D_800A1258_h6190 asm("D_800A1258");
extern s16 D_1F800010_h6190 asm("D_1F800010");
extern void func_800961A4_h6190() asm("func_800961A4");
extern void func_80096354_h6190() asm("func_80096354");
extern void func_80096888_h6190() asm("func_80096888");
extern void func_801C68EC_h6190() asm("func_801C68EC");
extern void func_80096190_h6190() asm("func_80096190");
void func_801C6190(void) {
    s32 *p = func_800309D0_h6190(0);
    s32 q = *p;
    s32 t;
    D_801C6A40_h6190 = p;
    func_800961A4_h6190(q, 1);
    switch (D_801C6A18_h6190) {
    case 0x181:
        t = 0;
    case 0x180:
        D_801C6A4C_h6190 += D_1F800010_h6190;
        func_800961A4_h6190(q, 1);
        D_800A1274_h6190 = D_8007ED6C_h6190;
        t = D_1F800010_h6190;
        func_80096354_h6190(q, (s16)(t * 64));
        func_80096888_h6190(q);
        D_800A1258_h6190 = 0;
        func_801C68EC_h6190(q, D_8007EE0C_h6190);
        func_80096190_h6190(q, 1);
        break;
    case 0x182:
        break;
    }
}

s32 func_80029C94_b99(s32 *) asm("func_80029C94");
extern s32 D_801C69B4_b99 asm("D_801C69B4");

void func_801C626C(void) {
    func_80029C94_b99(&D_801C69B4_b99);
}

INCLUDE_ASM("asm/ov_eff_45infe/nonmatchings/45infe_801C5E04", func_801C6290);

INCLUDE_ASM("asm/ov_eff_45infe/nonmatchings/45infe_801C5E04", func_801C63D8);

s32 func_80094140_b3(s32) asm("func_80094140");
s32 SetRotMatrix_b3(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b3(s32) asm("SetTransMatrix");
s32 func_80094318_b3(s32) asm("func_80094318");
s32 func_8009CDDC_b3(s32, s32) asm("func_8009CDDC");
s32 func_801C63D8_b3(s32, s32, s32) asm("func_801C63D8");
extern s32 D_800A123C_b3 asm("D_800A123C");
extern s32 D_800A1240_b3 asm("D_800A1240");
extern s32 D_800A1274_b3 asm("D_800A1274");

void func_801C68EC(s32 arg0, s32 arg1) {
    s32 temp_s0;
    s32 temp_s2;

    temp_s0 = D_800A123C_b3;
    temp_s2 = D_800A1240_b3;
    func_80094140_b3(arg0);
    func_80094318_b3(arg0);
    func_801C63D8_b3(arg0, temp_s0, temp_s2);
    SetRotMatrix_b3(D_800A1274_b3);
    SetTransMatrix_b3(D_800A1274_b3);
    func_8009CDDC_b3(arg0, arg1);
}
