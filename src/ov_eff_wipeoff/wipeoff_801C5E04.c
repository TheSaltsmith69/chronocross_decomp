#include "common.h"

s32 func_8002CEB4_b1(s32, s32) asm("func_8002CEB4");
void func_801C7B6C_b1(void) asm("func_801C7B6C");
void func_801C7E8C_b1(void) asm("func_801C7E8C");
void func_801C7F9C_b1(void) asm("func_801C7F9C");
void func_801C79E8_b1(s32) asm("func_801C79E8");

/* Effect entry: mode 0/1/2 run hooks, 0x100 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x100 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0x100:
        func_801C79E8_b1(arg1);
        break;
    case 0:
        func_801C7B6C_b1();
        break;
    case 1:
        func_801C7E8C_b1();
        break;
    case 2:
        func_801C7F9C_b1();
        ret = func_8002CEB4_b1(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b1(mode, arg1);
        break;
    }
    return ret;
}

INCLUDE_ASM("asm/ov_eff_wipeoff/nonmatchings/wipeoff_801C5E04", func_801C5EAC);

INCLUDE_ASM("asm/ov_eff_wipeoff/nonmatchings/wipeoff_801C5E04", func_801C5FEC);

INCLUDE_ASM("asm/ov_eff_wipeoff/nonmatchings/wipeoff_801C5E04", func_801C62A4);

INCLUDE_ASM("asm/ov_eff_wipeoff/nonmatchings/wipeoff_801C5E04", func_801C6558);

INCLUDE_ASM("asm/ov_eff_wipeoff/nonmatchings/wipeoff_801C5E04", func_801C6894);

INCLUDE_ASM("asm/ov_eff_wipeoff/nonmatchings/wipeoff_801C5E04", func_801C6B50);

typedef struct { s16 x, y, z, pad; } Vert_cent;
typedef struct { u8 pad0[4]; Vert_cent *verts; u8 pad8[0xC]; u16 count; } Mesh_cent;
void *memset_c_b0(void *, s32, s32) asm("memset");

/* Centre of a mesh's vertices: the average of their x, y and z. */
void func_801C6E98(Mesh_cent *mesh, s32 *out) {
    s32 sum[4];
    Vert_cent *v;
    s32 i;

    memset_c_b0(sum, 0, sizeof(sum));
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

INCLUDE_ASM("asm/ov_eff_wipeoff/nonmatchings/wipeoff_801C5E04", func_801C6FA4);

INCLUDE_ASM("asm/ov_eff_wipeoff/nonmatchings/wipeoff_801C5E04", func_801C7188);

INCLUDE_ASM("asm/ov_eff_wipeoff/nonmatchings/wipeoff_801C5E04", func_801C75BC);

INCLUDE_ASM("asm/ov_eff_wipeoff/nonmatchings/wipeoff_801C5E04", func_801C78DC);

INCLUDE_ASM("asm/ov_eff_wipeoff/nonmatchings/wipeoff_801C5E04", func_801C79E8);

INCLUDE_ASM("asm/ov_eff_wipeoff/nonmatchings/wipeoff_801C5E04", func_801C7B6C);

INCLUDE_ASM("asm/ov_eff_wipeoff/nonmatchings/wipeoff_801C5E04", func_801C7E8C);

s32 func_80029C94_b227(s32 *) asm("func_80029C94");
extern s32 D_801C803C_b227 asm("D_801C803C");

void func_801C7F9C(void) {
    func_80029C94_b227(&D_801C803C_b227);
}
