#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b0_b708(s32, s32) asm("func_8002CEB4");
void func_801CB108_b0_b0_1C5F98_b708(void) asm("func_801C5F98");
void func_801CAEC8_b0_b0_1C5EF8_b708(s32) asm("func_801C5EF8");
void func_801CB008_b0_b0_1C5F50_b708(s32) asm("func_801C5F50");
void func_801CB0C0_b0_b0_1C5F74_b708(s32) asm("func_801C5F74");
void func_801CB134_b0_b0_1C608C_b708(void) asm("func_801C608C");
void func_801CB4CC_b0_b0_1C6220_b708(void) asm("func_801C6220");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CB108_b0_b0_1C5F98_b708();
        break;
    case 0x180:
        func_801CAEC8_b0_b0_1C5EF8_b708(arg1);
        break;
    case 0x181:
        func_801CB008_b0_b0_1C5F50_b708(arg1);
        break;
    case 0x182:
        func_801CB0C0_b0_b0_1C5F74_b708(arg1);
        break;
    case 1:
        func_801CB134_b0_b0_1C608C_b708();
        break;
    case 2:
        func_801CB4CC_b0_b0_1C6220_b708();
        ret = func_8002CEB4_b0_b0_b708(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b0_b708(mode, arg1);
        break;
    }
    return ret;
}

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C5EF8);

extern s32 D_801C7A0C_b122 asm("D_801C7A0C");
extern s32 D_801C7A14_b122 asm("D_801C7A14");
extern s32 D_801C7A1C_b122 asm("D_801C7A1C");

void func_801C5F50(u8 *arg0) {
    D_801C7A0C_b122 = 0;
    D_801C7A1C_b122 = 1;
    D_801C7A14_b122 = (s32) *(s16 *)(arg0 + 8);
}

extern s32 D_801C7A10_b123 asm("D_801C7A10");
extern s32 D_801C7A18_b123 asm("D_801C7A18");
extern s32 D_801C7A1C_b123 asm("D_801C7A1C");

void func_801C5F74(u8 *arg0) {
    D_801C7A10_b123 = 0;
    D_801C7A1C_b123 = 2;
    D_801C7A18_b123 = (s32) *(s16 *)(arg0 + 8);
}

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C5F98);

extern s16 D_1F800010_q3 asm("D_1F800010");
extern s32 D_801C77D4_q3 asm("D_801C77D4");
extern s32 D_801C77D8_q3 asm("D_801C77D8");
extern s32 D_801C77DC_q3 asm("D_801C77DC");
extern s32 D_801C77E0_q3 asm("D_801C77E0");
extern u8 **D_801C77EC_q3 asm("D_801C77EC");
extern s32 D_801C7A0C_q3 asm("D_801C7A0C");
extern s32 D_801C7A10_q3 asm("D_801C7A10");
extern s32 D_801C7A14_q3 asm("D_801C7A14");
extern s32 D_801C7A18_q3 asm("D_801C7A18");
extern s32 D_801C7A1C_q3 asm("D_801C7A1C");
extern s32 D_800A1258_q3 asm("D_800A1258");
extern s32 D_800A1274_q3 asm("D_800A1274");
extern s32 D_8007ED6C_q3 asm("D_8007ED6C");
extern s32 D_8007EE0C_q3 asm("D_8007EE0C");
u8 **func_8003099C_q3(s32) asm("func_8003099C");
void func_800961A4_q3(u8 *, s32) asm("func_800961A4");
void func_80096888_q3(u8 *) asm("func_80096888");
void func_80094140_q3(u8 *) asm("func_80094140");
void func_80094318_q3(u8 *) asm("func_80094318");
void func_800961C8_q3(u8 *, s32) asm("func_800961C8");
void func_801C634C_q3(u8 *, s32) asm("func_801C634C");
void func_80096190_q3(u8 *, s32) asm("func_80096190");

/* Per-frame update: advances the timer, moves the actor along the active axis and draws it twice,
   the second time with the effect CLUT. */
void func_801C608C(void) {
    u8 **h;
    u8 *obj;
    u16 clut;
    u8 unused[8];

    D_801C77D4_q3 += D_1F800010_q3;
    h = func_8003099C_q3(0);
    D_801C77EC_q3 = h;
    obj = *h;
    if (D_801C77D8_q3 == 0x180) {
        D_801C77DC_q3 += D_1F800010_q3;
        if (D_801C77E0_q3 < D_801C77DC_q3) {
            D_801C77D8_q3 = 0;
            func_800961A4_q3(obj, 2);
            return;
        }
        if (D_801C7A1C_q3 == 1) {
            D_801C7A0C_q3 -= D_801C7A14_q3 * D_1F800010_q3;
        } else if (D_801C7A1C_q3 == 2) {
            D_801C7A10_q3 += D_801C7A18_q3 * D_1F800010_q3;
        }
        func_800961A4_q3(obj, 1);
        D_800A1258_q3 = 0;
        D_800A1274_q3 = D_8007ED6C_q3;
        func_80096888_q3(obj);
        func_80094140_q3(obj);
        func_80094318_q3(obj);
        func_800961C8_q3(obj, 1);
        func_801C634C_q3(obj, D_8007EE0C_q3);
        clut = *(u16 *)(obj + 0x76);
        *(u16 *)(obj + 0x76) = 0x3B10;
        func_800961C8_q3(obj, 2);
        func_801C634C_q3(obj, D_8007EE0C_q3);
        *(u16 *)(obj + 0x76) = clut;
        func_80096190_q3(obj, 1);
    }
}

s32 func_80029C94_b124(s32 *) asm("func_80029C94");
u8 **func_8003099C_b124(s32) asm("func_8003099C");
s32 func_8009635C_b124(u8 *, s32, s32) asm("func_8009635C");
extern s32 D_801C7774_b124 asm("D_801C7774");
extern u8 **D_801C77EC_b124 asm("D_801C77EC");

void func_801C6220(void) {
    u8 *temp_s0;
    u8 **temp_v0;

    temp_v0 = func_8003099C_b124(0);
    temp_s0 = *temp_v0;
    D_801C77EC_b124 = temp_v0;
    func_8009635C_b124(temp_s0, 1, 1);
    *(s16 *)(temp_s0 + 0x22) = 1;
    func_80029C94_b124(&D_801C7774_b124);
}

/* near-twin of func_801C6298 (0 immediates changed) */
extern s32 D_801C7808_w4_1C77D8_b708 asm("D_801C77D8");
extern s32 D_801C7A3C_w4_1C7A0C_b708 asm("D_801C7A0C");
extern s32 D_801C7A40_w4_1C7A10_b708 asm("D_801C7A10");
extern s32 D_801C7A4C_w4_1C7A1C_b708 asm("D_801C7A1C");
extern s32 D_801C7A60_w4_1C7A30_b708 asm("D_801C7A30");
/* Vertex colour for the effect: full brightness unless effect 0x180 hides vertices above the
   current height, or (in phase 2) within a band around the sweep position. */
void func_801C6274(s16 *pos, u8 *out, u8 *in) {
    u8 unused[8];
    s32 scale;
    s32 sweep, z, band, d;

    scale = 0x80;
    if (D_801C7808_w4_1C77D8_b708 == 0x180) {
        scale = (pos[1] <= D_801C7A3C_w4_1C7A0C_b708) << 7;
        if (D_801C7A4C_w4_1C7A1C_b708 == 2) {
            sweep = D_801C7A60_w4_1C7A30_b708;
            z = pos[2];
            band = D_801C7A40_w4_1C7A10_b708;
            d = sweep - z;
            if ((d < 0 ? z - sweep : d) < band) {
                scale = 0;
            }
        }
    }
    out[0] = (scale * in[0]) >> 7;
    out[1] = (scale * in[1]) >> 7;
    out[2] = (scale * in[2]) >> 7;
}

/* twin of func_801C6370 */
s32 SetRotMatrix_b16_b22(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b16_b22(s32) asm("SetTransMatrix");
s32 func_80020E94_b16_b22(s32, s32, s32) asm("func_80020E94");
s32 func_80097918_b16_b22(s32, s32, s32) asm("func_80097918");
s32 func_800AB82C_b16_b22(s32, s32) asm("func_800AB82C");
s32 func_801C63FC_b16_1C63D8_b22(s32, s32) asm("func_801C63D8");
extern s32 D_800A123C_b16_b22 asm("D_800A123C");
extern s32 D_800A1240_b16_b22 asm("D_800A1240");
extern s32 D_800A1274_b16_b22 asm("D_800A1274");
void func_801C634C(s32 arg0, s32 arg1)
{
  func_80097918_b16_b22(arg0, arg0 + 0x1E4, arg0 + 0x1EC);
  func_800AB82C_b16_b22(arg0, arg1);
  func_80020E94_b16_b22(arg0, D_800A123C_b16_b22, D_800A1240_b16_b22);
  SetRotMatrix_b16_b22(D_800A1274_b16_b22);
  SetTransMatrix_b16_b22(D_800A1274_b16_b22);
  func_801C63FC_b16_1C63D8_b22(arg0, arg1);
}

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C63D8);

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C6690);

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C69C0);

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C6E1C);

INCLUDE_ASM("asm/ov_eff_garadeth/nonmatchings/garadeth_801C5E04", func_801C7214);
