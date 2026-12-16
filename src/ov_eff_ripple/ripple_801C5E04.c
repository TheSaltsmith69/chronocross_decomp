#include "common.h"

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C5E04);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C88DC);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C88FC);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8908);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8914);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8918);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8924);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8928);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", jtbl_801C8934);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", jtbl_801C894C);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8968);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8988);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C89E8);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C89F0);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C89F4);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C89FC);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A00);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A04);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A08);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A0C);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A14);

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C5EF8);

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C6038);

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C62F0);

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C65A4);

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C68E0);

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C6B9C);

/* near-twin of func_801C6E98 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vert_cent;
typedef struct { u8 pad0[4]; Vert_cent *verts; u8 pad8[0xC]; u16 count; } Mesh_cent;
void *memset_c_b0_b705(void *, s32, s32) asm("memset");
/* Centre of a mesh's vertices: the average of their x, y and z. */
void func_801C6EE4(Mesh_cent *mesh, s32 *out) {
    s32 sum[4];
    Vert_cent *v;
    s32 i;

    memset_c_b0_b705(sum, 0, sizeof(sum));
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

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C6FF0);

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C71D4);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A1C);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A20);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A24);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A30);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A34);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A38);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A3C);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A40);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A88);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A90);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8A98);

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C7268);

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C74CC);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8AB8);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8ABC);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8AC8);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8ACC);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8AD8);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8B88);

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C7580);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8B98);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8B9C);

INCLUDE_RODATA("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", D_801C8BB8);

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C7818);

extern s32 D_801C8A14_b26 asm("D_801C8A14");
extern s32 D_801C8BB8_b26 asm("D_801C8BB8");
void func_801C791C(void)
{
  s32 var_a0;
  s32 var_a1;
  s32 var_a2;
  s32 var_a3;
  s32 var_t0;
  s32 var_v1;
  s32 *temp;
  var_t0 = 0;
  do
  {
    var_a2 = 0;
    var_a1 = 0;
    loop_2:
    var_a0 = 0;
    var_v1 = var_a1;
    loop_3:
    temp = (void *)((var_v1 + (var_t0 * 0x1104))); temp = (void *)((char *)temp + (s32)((&D_801C8BB8_b26)));
    *temp = 0;
    var_a0 += 1;
    var_v1 += 4;
    if (var_a0 < 0x21)
    {
      goto loop_3;
    }
    var_a2 += 1;
    var_a1 += 0x84;
    if (var_a2 < 0x21)
    {
      goto loop_2;
    }
    var_t0 += 1;
  }
  while (var_t0 < 2);
  D_801C8A14_b26 = 0;
}

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C7984);

extern u8 *D_801C8A34_b191 asm("D_801C8A34");

void func_801C82DC(void) {
    *(s16 *)(D_801C8A34_b191 + 0x12) = 0;
}

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C82EC);

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C8474);

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C8528);

INCLUDE_ASM("asm/ov_eff_ripple/nonmatchings/ripple_801C5E04", func_801C854C);
