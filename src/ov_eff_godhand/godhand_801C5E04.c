#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b1_b703(s32, s32) asm("func_8002CEB4");
void func_801C7B6C_b1_1C71D0_b703(void) asm("func_801C71D0");
void func_801C7E8C_b1_1C723C_b703(void) asm("func_801C723C");
void func_801C7F9C_b1_1C7344_b703(void) asm("func_801C7344");
void func_801C79E8_b1_1C7188_b703(s32) asm("func_801C7188");
/* Effect entry: mode 0/1/2 run hooks, 0x100 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x100 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0x100:
        func_801C79E8_b1_1C7188_b703(arg1);
        break;
    case 0:
        func_801C7B6C_b1_1C71D0_b703();
        break;
    case 1:
        func_801C7E8C_b1_1C723C_b703();
        break;
    case 2:
        func_801C7F9C_b1_1C7344_b703();
        ret = func_8002CEB4_b1_b703(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b1_b703(mode, arg1);
        break;
    }
    return ret;
}

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C5EAC);

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C5FEC);

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C62A4);

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C6558);

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C6894);

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C6B50);

/* near-twin of func_801C6E98 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vert_cent;
typedef struct { u8 pad0[4]; Vert_cent *verts; u8 pad8[0xC]; u16 count; } Mesh_cent;
void *memset_c_b0_b703(void *, s32, s32) asm("memset");
/* Centre of a mesh's vertices: the average of their x, y and z. */
void func_801C6E98(Mesh_cent *mesh, s32 *out) {
    s32 sum[4];
    Vert_cent *v;
    s32 i;

    memset_c_b0_b703(sum, 0, sizeof(sum));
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

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C6FA4);

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C7188);

s32 func_80029C68_b127(s32 *) asm("func_80029C68");
s32 func_8002B41C_b127() asm("func_8002B41C");
s32 func_8002E5B8_b127() asm("func_8002E5B8");
u8 *func_8003099C_b127(s32) asm("func_8003099C");
s32 func_8009B0D8_b127(s32, s32, u8) asm("func_8009B0D8");
extern s32 D_801C7A2C_b127 asm("D_801C7A2C");
extern s32 D_801C7A5C_b127 asm("D_801C7A5C");
extern s32 D_801C7A68_b127 asm("D_801C7A68");
extern u8 *D_801C7ABC_b127 asm("D_801C7ABC");

void func_801C71D0(void) {
    u8 *temp_v0;

    D_801C7A5C_b127 = 0;
    func_80029C68_b127(&D_801C7A2C_b127);
    func_8002E5B8_b127();
    D_801C7A68_b127 = 0;
    temp_v0 = func_8003099C_b127(0);
    D_801C7ABC_b127 = temp_v0;
    *(s16 *)(temp_v0 + 0xC) = 0x80;
    func_8009B0D8_b127(*(s32 *)temp_v0, 0x80, *(u8 *)(temp_v0 + 0x1A));
    func_8002B41C_b127();
}

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C723C);

s32 func_80029C94_b128(s32 *) asm("func_80029C94");
extern s32 D_801C7A2C_b128 asm("D_801C7A2C");

void func_801C7344(void) {
    func_80029C94_b128(&D_801C7A2C_b128);
}

s32 func_80025044_b129(s32) asm("func_80025044");
s32 func_80025114_b129(s32) asm("func_80025114");
extern s32 D_801C7A6C_b129 asm("D_801C7A6C");
extern s32 D_801C7A74_b129 asm("D_801C7A74");
extern s32 D_801C7A7C_b129 asm("D_801C7A7C");

void func_801C7368(u8 *arg0, u8 *arg1) {
    s32 temp_s3;
    s32 temp_s4;

    *(u16 *)arg1 = (u16) *(u16 *)arg0;
    temp_s4 = D_801C7A7C_b129;
    temp_s3 = D_801C7A6C_b129;
    *(s16 *)(arg1 + 2) = (s16) ((u16) *(s16 *)(arg0 + 2) + ((s32) (func_80025044_b129(temp_s3 + (*(s16 *)(arg0 + 2) << temp_s4)) * D_801C7A74_b129) >> 0xC));
    *(s16 *)(arg1 + 4) = (s16) (*(u16 *)(arg0 + 4) + ((s32) (func_80025114_b129(temp_s3 + (*(s16 *)(arg0 + 2) << temp_s4)) * D_801C7A74_b129) >> 0xC));
}

INCLUDE_ASM("asm/ov_eff_godhand/nonmatchings/godhand_801C5E04", func_801C742C);

s32 func_80094140_b6(s32) asm("func_80094140");
s32 SetRotMatrix_b6(s32) asm("SetRotMatrix");
s32 SetTransMatrix_b6(s32) asm("SetTransMatrix");
s32 func_80094318_b6(s32) asm("func_80094318");
s32 func_8009CDDC_b6(s32, s32) asm("func_8009CDDC");
s32 func_801C742C_b6(s32, s32, s32) asm("func_801C742C");
extern s32 D_800A123C_b6 asm("D_800A123C");
extern s32 D_800A1240_b6 asm("D_800A1240");
extern s32 D_800A1274_b6 asm("D_800A1274");

void func_801C7940(s32 arg0, s32 arg1) {
    s32 temp_s0;
    s32 temp_s2;

    temp_s0 = D_800A123C_b6;
    temp_s2 = D_800A1240_b6;
    func_80094140_b6(arg0);
    func_80094318_b6(arg0);
    func_801C742C_b6(arg0, temp_s0, temp_s2);
    SetRotMatrix_b6(D_800A1274_b6);
    SetTransMatrix_b6(D_800A1274_b6);
    func_8009CDDC_b6(arg0, arg1);
}
