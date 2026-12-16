#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
/* Effect entry: mode 0 and 1 run the start/end hooks; any other mode goes to the default handler.
 * Modes 0 and 1 return `ret` without setting it (the original returns whatever is in $s0). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0:
        func_801C7894();
        break;
    case 1:
        func_801C7BC8();
        break;
    case 2:
        func_801C850C();
        ret = func_8002CEB4(2, arg1);
        break;
    default:
        ret = func_8002CEB4(mode, arg1);
        break;
    }
    return ret;
}

INCLUDE_ASM("asm/ov_eff_11boru/nonmatchings/11boru_801C5E04", func_801C5E9C);

INCLUDE_ASM("asm/ov_eff_11boru/nonmatchings/11boru_801C5E04", func_801C5FDC);

INCLUDE_ASM("asm/ov_eff_11boru/nonmatchings/11boru_801C5E04", func_801C6294);

INCLUDE_ASM("asm/ov_eff_11boru/nonmatchings/11boru_801C5E04", func_801C6548);

INCLUDE_ASM("asm/ov_eff_11boru/nonmatchings/11boru_801C5E04", func_801C6884);

INCLUDE_ASM("asm/ov_eff_11boru/nonmatchings/11boru_801C5E04", func_801C6B40);

/* near-twin of func_801C6E98 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vert_cent;
typedef struct { u8 pad0[4]; Vert_cent *verts; u8 pad8[0xC]; u16 count; } Mesh_cent;
void *memset_c_b0_b701(void *, s32, s32) asm("memset");
/* Centre of a mesh's vertices: the average of their x, y and z. */
void func_801C6E88(Mesh_cent *mesh, s32 *out) {
    s32 sum[4];
    Vert_cent *v;
    s32 i;

    memset_c_b0_b701(sum, 0, sizeof(sum));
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

INCLUDE_ASM("asm/ov_eff_11boru/nonmatchings/11boru_801C5E04", func_801C6F94);

INCLUDE_ASM("asm/ov_eff_11boru/nonmatchings/11boru_801C5E04", func_801C7178);

INCLUDE_ASM("asm/ov_eff_11boru/nonmatchings/11boru_801C5E04", func_801C7894);

INCLUDE_ASM("asm/ov_eff_11boru/nonmatchings/11boru_801C5E04", func_801C7BC8);

INCLUDE_ASM("asm/ov_eff_11boru/nonmatchings/11boru_801C5E04", func_801C850C);
