#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b0_b710(s32, s32) asm("func_8002CEB4");
void func_801CB108_b0_b0_1C5F98_b710(void) asm("func_801C5F98");
void func_801CAEC8_b0_b0_1C5EF8_b710(s32) asm("func_801C5EF8");
void func_801CB008_b0_b0_1C5F50_b710(s32) asm("func_801C5F50");
void func_801CB0C0_b0_b0_1C5F74_b710(s32) asm("func_801C5F74");
void func_801CB134_b0_b0_1C60B0_b710(void) asm("func_801C60B0");
void func_801CB4CC_b0_b0_1C6244_b710(void) asm("func_801C6244");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181/0x182 run the effects, anything else goes to the
 * default handler. Modes 0, 0x180, 0x181, 0x182, 1 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801CB108_b0_b0_1C5F98_b710();
        break;
    case 0x180:
        func_801CAEC8_b0_b0_1C5EF8_b710(arg1);
        break;
    case 0x181:
        func_801CB008_b0_b0_1C5F50_b710(arg1);
        break;
    case 0x182:
        func_801CB0C0_b0_b0_1C5F74_b710(arg1);
        break;
    case 1:
        func_801CB134_b0_b0_1C60B0_b710();
        break;
    case 2:
        func_801CB4CC_b0_b0_1C6244_b710();
        ret = func_8002CEB4_b0_b0_b710(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b0_b710(mode, arg1);
        break;
    }
    return ret;
}

INCLUDE_ASM("asm/ov_eff_mushi/nonmatchings/mushi_801C5E04", func_801C5EF8);

extern s32 D_801C7A3C_b177 asm("D_801C7A3C");
extern s32 D_801C7A44_b177 asm("D_801C7A44");
extern s32 D_801C7A4C_b177 asm("D_801C7A4C");

void func_801C5F50(u8 *arg0) {
    D_801C7A3C_b177 = 0;
    D_801C7A4C_b177 = 1;
    D_801C7A44_b177 = (s32) *(s16 *)(arg0 + 8);
}

extern s32 D_801C7A40_b178 asm("D_801C7A40");
extern s32 D_801C7A48_b178 asm("D_801C7A48");
extern s32 D_801C7A4C_b178 asm("D_801C7A4C");

void func_801C5F74(u8 *arg0) {
    D_801C7A40_b178 = 0;
    D_801C7A4C_b178 = 2;
    D_801C7A48_b178 = (s32) *(s16 *)(arg0 + 8);
}

INCLUDE_ASM("asm/ov_eff_mushi/nonmatchings/mushi_801C5E04", func_801C5F98);

/* near-twin of func_801C608C (0 immediates changed) */
extern s16 D_1F800010_q3_b705 asm("D_1F800010");
extern s32 D_801C77D4_q3_1C7804_b705 asm("D_801C7804");
extern s32 D_801C77D8_q3_1C7808_b705 asm("D_801C7808");
extern s32 D_801C77DC_q3_1C780C_b705 asm("D_801C780C");
extern s32 D_801C77E0_q3_1C7810_b705 asm("D_801C7810");
extern u8 **D_801C77EC_q3_1C781C_b705 asm("D_801C781C");
extern s32 D_801C7A0C_q3_1C7A3C_b705 asm("D_801C7A3C");
extern s32 D_801C7A10_q3_1C7A40_b705 asm("D_801C7A40");
extern s32 D_801C7A14_q3_1C7A44_b705 asm("D_801C7A44");
extern s32 D_801C7A18_q3_1C7A48_b705 asm("D_801C7A48");
extern s32 D_801C7A1C_q3_1C7A4C_b705 asm("D_801C7A4C");
extern s32 D_800A1258_q3_b705 asm("D_800A1258");
extern s32 D_800A1274_q3_b705 asm("D_800A1274");
extern s32 D_8007ED6C_q3_b705 asm("D_8007ED6C");
extern s32 D_8007EE0C_q3_b705 asm("D_8007EE0C");
u8 **func_8003099C_q3_b705(s32) asm("func_8003099C");
void func_800961A4_q3_b705(u8 *, s32) asm("func_800961A4");
void func_80096888_q3_b705(u8 *) asm("func_80096888");
void func_80094140_q3_b705(u8 *) asm("func_80094140");
void func_80094318_q3_b705(u8 *) asm("func_80094318");
void func_800961C8_q3_b705(u8 *, s32) asm("func_800961C8");
void func_801C634C_q3_094118_b705(u8 *, s32) asm("func_80094118");
void func_80096190_q3_b705(u8 *, s32) asm("func_80096190");
/* Per-frame update: advances the timer, moves the actor along the active axis and draws it twice,
   the second time with the effect CLUT. */
void func_801C60B0(void) {
    u8 **h;
    u8 *obj;
    u16 clut;
    u8 unused[8];

    D_801C77D4_q3_1C7804_b705 += D_1F800010_q3_b705;
    h = func_8003099C_q3_b705(0);
    D_801C77EC_q3_1C781C_b705 = h;
    obj = *h;
    if (D_801C77D8_q3_1C7808_b705 == 0x180) {
        D_801C77DC_q3_1C780C_b705 += D_1F800010_q3_b705;
        if (D_801C77E0_q3_1C7810_b705 < D_801C77DC_q3_1C780C_b705) {
            D_801C77D8_q3_1C7808_b705 = 0;
            func_800961A4_q3_b705(obj, 2);
            return;
        }
        if (D_801C7A1C_q3_1C7A4C_b705 == 1) {
            D_801C7A0C_q3_1C7A3C_b705 -= D_801C7A14_q3_1C7A44_b705 * D_1F800010_q3_b705;
        } else if (D_801C7A1C_q3_1C7A4C_b705 == 2) {
            D_801C7A10_q3_1C7A40_b705 += D_801C7A18_q3_1C7A48_b705 * D_1F800010_q3_b705;
        }
        func_800961A4_q3_b705(obj, 1);
        D_800A1258_q3_b705 = 0;
        D_800A1274_q3_b705 = D_8007ED6C_q3_b705;
        func_80096888_q3_b705(obj);
        func_80094140_q3_b705(obj);
        func_80094318_q3_b705(obj);
        func_800961C8_q3_b705(obj, 1);
        func_801C634C_q3_094118_b705(obj, D_8007EE0C_q3_b705);
        clut = *(u16 *)(obj + 0x76);
        *(u16 *)(obj + 0x76) = 0x3B10;
        func_800961C8_q3_b705(obj, 2);
        func_801C634C_q3_094118_b705(obj, D_8007EE0C_q3_b705);
        *(u16 *)(obj + 0x76) = clut;
        func_80096190_q3_b705(obj, 1);
    }
}

s32 func_80029C94_b179(s32 *) asm("func_80029C94");
u8 **func_8003099C_b179(s32) asm("func_8003099C");
s32 func_8009635C_b179(u8 *, s32, s32) asm("func_8009635C");
extern s32 D_801C77A4_b179 asm("D_801C77A4");
extern u8 **D_801C781C_b179 asm("D_801C781C");

void func_801C6244(void) {
    u8 *temp_s0;
    u8 **temp_v0;

    temp_v0 = func_8003099C_b179(0);
    temp_s0 = *temp_v0;
    D_801C781C_b179 = temp_v0;
    func_8009635C_b179(temp_s0, 1, 1);
    *(s16 *)(temp_s0 + 0x22) = 1;
    func_80029C94_b179(&D_801C77A4_b179);
}

extern s32 D_801C7808_w4 asm("D_801C7808");
extern s32 D_801C7A3C_w4 asm("D_801C7A3C");
extern s32 D_801C7A40_w4 asm("D_801C7A40");
extern s32 D_801C7A4C_w4 asm("D_801C7A4C");
extern s32 D_801C7A60_w4 asm("D_801C7A60");

/* Vertex colour for the effect: full brightness unless effect 0x180 hides vertices above the
   current height, or (in phase 2) within a band around the sweep position. */
void func_801C6298(s16 *pos, u8 *out, u8 *in) {
    u8 unused[8];
    s32 scale;
    s32 sweep, z, band, d;

    scale = 0x80;
    if (D_801C7808_w4 == 0x180) {
        scale = (pos[1] <= D_801C7A3C_w4) << 7;
        if (D_801C7A4C_w4 == 2) {
            sweep = D_801C7A60_w4;
            z = pos[2];
            band = D_801C7A40_w4;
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

s32 SetRotMatrix_b16(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b16(s32) asm("SetTransMatrix");
s32 func_80020E94_b16(s32, s32, s32) asm("func_80020E94");
s32 func_80097918_b16(s32, s32, s32) asm("func_80097918");
s32 func_800AB82C_b16(s32, s32) asm("func_800AB82C");
s32 func_801C63FC_b16(s32, s32) asm("func_801C63FC");
extern s32 D_800A123C_b16 asm("D_800A123C");
extern s32 D_800A1240_b16 asm("D_800A1240");
extern s32 D_800A1274_b16 asm("D_800A1274");
void func_801C6370(s32 arg0, s32 arg1)
{
  func_80097918_b16(arg0, arg0 + 0x1E4, arg0 + 0x1EC);
  func_800AB82C_b16(arg0, arg1);
  func_80020E94_b16(arg0, D_800A123C_b16, D_800A1240_b16);
  SetRotMatrix_b16(D_800A1274_b16);
  SetTransMatrix_b16(D_800A1274_b16);
  func_801C63FC_b16(arg0, arg1);
}

INCLUDE_ASM("asm/ov_eff_mushi/nonmatchings/mushi_801C5E04", func_801C63FC);

INCLUDE_ASM("asm/ov_eff_mushi/nonmatchings/mushi_801C5E04", func_801C66B4);

INCLUDE_ASM("asm/ov_eff_mushi/nonmatchings/mushi_801C5E04", func_801C69E4);

INCLUDE_ASM("asm/ov_eff_mushi/nonmatchings/mushi_801C5E04", func_801C6E44);

INCLUDE_ASM("asm/ov_eff_mushi/nonmatchings/mushi_801C5E04", func_801C723C);
