#include "common.h"

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C5E04);

/* near-twin of func_801C6E98 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vert_cent;
typedef struct { u8 pad0[4]; Vert_cent *verts; u8 pad8[0xC]; u16 count; } Mesh_cent;
void *memset_c_b0_b700(void *, s32, s32) asm("memset");
/* Centre of a mesh's vertices: the average of their x, y and z. */
void func_801C5F28(Mesh_cent *mesh, s32 *out) {
    s32 sum[4];
    Vert_cent *v;
    s32 i;

    memset_c_b0_b700(sum, 0, sizeof(sum));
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

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C6034);

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C6218);

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C6358);

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C6610);

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C68C4);

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C6C00);

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C6EBC);

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C7204);

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C7538);

extern s32 D_801C8B80_b24 asm("D_801C8B80");
extern s32 D_801C8B84_b24 asm("D_801C8B84");
extern s32 D_801C8BD0_b24 asm("D_801C8BD0");
extern s32 D_801C8BD4_b24 asm("D_801C8BD4");
extern s32 D_801C8BD8_b24 asm("D_801C8BD8");
extern s32 D_801C8BDC_b24 asm("D_801C8BDC");
void func_801C7764(u8 *arg0) {
    u8 unused[16];

    D_801C8B80_b24 = 1;
    D_801C8B84_b24 = 1;
    D_801C8BD0_b24 = *(s16 *)(arg0 + 8);
    D_801C8BD4_b24 = *(s16 *)(arg0 + 0xA);
    D_801C8BD8_b24 = *(s16 *)(arg0 + 0xC);
    D_801C8BDC_b24 = *(s16 *)(arg0 + 0xE);
}

extern s32 D_801C8B84_b192 asm("D_801C8B84");

void func_801C77B4(void) {
    D_801C8B84_b192 = 0;
}

s32 func_80096190_b193(s32, s32) asm("func_80096190");
extern s32 D_801C8B80_b193 asm("D_801C8B80");
extern s32 D_801C8BE8_b193 asm("D_801C8BE8");

void func_801C77C0(void) {
    func_80096190_b193(D_801C8BE8_b193, 1);
    D_801C8B80_b193 = 0;
}

s32 func_8003D8F4_b2(s32, s32, s32) asm("func_8003D8F4");
s32 func_80044924_b2(s32) asm("func_80044924");
s32 func_80045F14_b2(s32, s32, s32) asm("func_80045F14");
extern s32 D_801C8B88_b2 asm("D_801C8B88");
extern s32 D_801C8B90_b2 asm("D_801C8B90");
extern s32 D_801C8FD8_b2[] asm("D_801C8FD8");
void func_801C77EC(void)
{
  s32 temp_v0;
  temp_v0 = func_8003D8F4_b2(func_80044924_b2(D_801C8B90_b2 + 0x2D), 0, 6);
  D_801C8FD8_b2[D_801C8B90_b2] = temp_v0;
  func_80045F14_b2(D_801C8B90_b2 + 0x2D, temp_v0, 0);
  D_801C8B88_b2 = 1;
}

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C785C);

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C798C);

s32 func_80029C94_b27(s32 *) asm("func_80029C94");
s32 func_8003D504_b27(s32) asm("func_8003D504");
extern s32 D_801C8ADC_b27 asm("D_801C8ADC");
extern u8 *D_801C8BF4_b27 asm("D_801C8BF4");
extern s32 D_801C8FD8_b27 asm("D_801C8FD8");
void func_801C8048(void)
{
  s32 temp_a0;
  s32 var_s1;
  s32 *var_s0;
  var_s1 = 0;
  *((s16 *) (D_801C8BF4_b27 + 0x12)) = 0;
  var_s0 = &D_801C8FD8_b27;
  do
  {
    temp_a0 = *var_s0;
    if (temp_a0 != 0)
    {
      func_8003D504_b27(temp_a0);
    }
    var_s1 += 1;
    var_s0 += 1;
  }
  while (var_s1 < 3);
  func_80029C94_b27(&D_801C8ADC_b27);
}

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C80B8);

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C81C8);

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C837C);

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C8588);

INCLUDE_ASM("asm/ov_eff_saraman/nonmatchings/saraman_801C5E04", func_801C87B0);
