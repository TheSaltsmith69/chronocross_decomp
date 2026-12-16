#include "common.h"

/* near-twin of func_801C5E04 (1 immediates changed) */
s32 func_8002CEB4_b1_b700(s32, s32) asm("func_8002CEB4");
void func_801C7B6C_b1_1C7920_b700(void) asm("func_801C7920");
void func_801C7E8C_b1_1C797C_b700(void) asm("func_801C797C");
void func_801C7F9C_b1_1C8548_b700(void) asm("func_801C8548");
void func_801C79E8_b1_1C7188_b700(s32) asm("func_801C7188");
/* Effect entry: mode 0/1/2 run hooks, 0x100 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x100 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0x180:
        func_801C79E8_b1_1C7188_b700(arg1);
        break;
    case 0:
        func_801C7B6C_b1_1C7920_b700();
        break;
    case 1:
        func_801C7E8C_b1_1C797C_b700();
        break;
    case 2:
        func_801C7F9C_b1_1C8548_b700();
        ret = func_8002CEB4_b1_b700(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b1_b700(mode, arg1);
        break;
    }
    return ret;
}

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8558);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8578);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C857C);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", jtbl_801C8588);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", jtbl_801C85A0);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C85BC);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C85EC);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C85F4);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C85F8);

INCLUDE_ASM("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", func_801C5EAC);

INCLUDE_ASM("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", func_801C5FEC);

INCLUDE_ASM("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", func_801C62A4);

INCLUDE_ASM("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", func_801C6558);

INCLUDE_ASM("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", func_801C6894);

INCLUDE_ASM("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", func_801C6B50);

/* near-twin of func_801C6E98 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vert_cent;
typedef struct { u8 pad0[4]; Vert_cent *verts; u8 pad8[0xC]; u16 count; } Mesh_cent;
void *memset_c_b0_b702(void *, s32, s32) asm("memset");
/* Centre of a mesh's vertices: the average of their x, y and z. */
void func_801C6E98(Mesh_cent *mesh, s32 *out) {
    s32 sum[4];
    Vert_cent *v;
    s32 i;

    memset_c_b0_b702(sum, 0, sizeof(sum));
    v = mesh->verts;
    for (i = 0; i < mesh->count; i++, v++) {
        sum[0] += v->x;
        sum[1] += v->y;
        sum[2] += v->z;
    }
    sum[0] /= mesh->count;
    sum[1] /= mesh->count;
    sum[2] /= mesh->count;
    out[0] = sum[0];
    out[1] = sum[1];
    out[2] = sum[2];
}

INCLUDE_ASM("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", func_801C6FA4);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8604);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8608);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C860C);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8628);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C862C);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8630);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8638);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8640);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8650);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8660);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C86A0);

INCLUDE_ASM("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", func_801C7188);

INCLUDE_ASM("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", func_801C75B0);

s32 func_80029C68_b81(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b81() asm("func_8002E5B8");
s32 func_801C75B0_b81() asm("func_801C75B0");
extern s32 D_801C85BC_b81 asm("D_801C85BC");
extern s32 D_801C85EC_b81 asm("D_801C85EC");
extern s32 D_801C85F4_b81 asm("D_801C85F4");
extern s32 D_801C8630_b81 asm("D_801C8630");
extern s32 D_801C8790_b81 asm("D_801C8790");

void func_801C7920(void) {
    D_801C85EC_b81 = 0;
    D_801C85F4_b81 = 0;
    D_801C8790_b81 = 0;
    *(s16 *)(u8 *)(&D_801C8630_b81) = 0;
    *(s16 *)((u8 *)(&D_801C8630_b81) + 2) = 0;
    *(s16 *)((u8 *)(&D_801C8630_b81) + 4) = 0;
    func_801C75B0_b81();
    func_80029C68_b81(&D_801C85BC_b81);
    func_8002E5B8_b81();
}

INCLUDE_ASM("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", func_801C797C);

extern u8 *D_801C862C_b82 asm("D_801C862C");

void func_801C8548(void) {
    *(s16 *)(D_801C862C_b82 + 0x12) = 0;
}

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C86C0);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C86C4);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C86D0);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C86D4);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C86E0);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C86F0);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8710);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8730);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8770);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8790);

INCLUDE_RODATA("asm/ov_eff_25upli/nonmatchings/25upli_801C5E04", D_801C8794);
