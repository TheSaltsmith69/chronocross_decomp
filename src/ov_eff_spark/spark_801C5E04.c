#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b3_b710(s32, s32) asm("func_8002CEB4");
void func_801C6534_b3_1C6144_b710(void) asm("func_801C6144");
void func_801C7A54_b3_1C7608_b710(void) asm("func_801C7608");
void func_801C7CF8_b3_1C7828_b710(void) asm("func_801C7828");
void func_801C5ECC_b3_b710(s32) asm("func_801C5ECC");
void func_801C6000_b3_1C6004_b710(s32) asm("func_801C6004");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181 run the effects, anything else goes to the
 * default handler. Modes 0, 1, 0x180 and 0x181 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0x180:
        func_801C5ECC_b3_b710(arg1);
        break;
    case 0x181:
        func_801C6000_b3_1C6004_b710(arg1);
        break;
    case 0:
        func_801C6534_b3_1C6144_b710();
        break;
    case 1:
        func_801C7A54_b3_1C7608_b710();
        break;
    case 2:
        func_801C7CF8_b3_1C7828_b710();
        ret = func_8002CEB4_b3_b710(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b3_b710(mode, arg1);
        break;
    }
    return ret;
}

INCLUDE_ASM("asm/ov_eff_spark/nonmatchings/spark_801C5E04", func_801C5ECC);

INCLUDE_ASM("asm/ov_eff_spark/nonmatchings/spark_801C5E04", func_801C6004);

INCLUDE_ASM("asm/ov_eff_spark/nonmatchings/spark_801C5E04", func_801C6144);

void func_801C622C(u8 *arg0)
{
  s32 var_v1;
  u8 *var_a0;
  var_v1 = 0;
  do
  {
    *((s16 *) ((char *) (arg0) + var_v1 * 0x10)) = 0;
    *((s16 *) (((char *) (arg0) + var_v1 * 0x10) + 2)) = 0;
    *((s16 *) (((char *) (arg0) + var_v1 * 0x10) + 4)) = 0;
    *((s16 *) (((char *) (arg0) + var_v1 * 0x10) + 8)) = 0;
    *((s16 *) (((char *) (arg0) + var_v1 * 0x10) + 0xA)) = 0;
    *((s16 *) (((char *) (arg0) + var_v1 * 0x10) + 0xC)) = 0;
    var_v1 += 1;
  }
  while (var_v1 < 0x3C);
}

/* near-twin of func_801C66A8 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vec_d;
typedef struct { Vec_d p; u8 pad8[8]; } Node_d;
/* Squared length of the segment from node N-1 to node N; -1 for the first node. */
s32 func_801C6260(Node_d *nodes, s32 n) {
    Vec_d d;

    if (n == 0) {
        return -1;
    }
    d.x = nodes[n - 1].p.x - nodes[n].p.x;
    d.y = nodes[n - 1].p.y - nodes[n].p.y;
    d.z = nodes[n - 1].p.z - nodes[n].p.z;
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

s32 func_801C62FC(u8 *arg0, s32 arg1) {
    s16 v[4];
    u8 *a;

    a = (u8 *)(arg1 * 16 + (s32)arg0);
    arg0 = a + 0x10;
    v[0] = *(u16 *)arg0 - *(u16 *)a;
    v[1] = *(u16 *)(arg0 + 2) - *(u16 *)(a + 2);
    v[2] = *(u16 *)(arg0 + 4) - *(u16 *)(a + 4);
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

s32 func_801C6260_b31(s32, s32) asm("func_801C6260");
s32 func_801C6388(s32 arg0, s32 arg1, s32 arg2) {
    if (arg2 == 0) {
        return -1;
    }
    return func_801C6260_b31(arg0, arg2) >= arg1;
}

INCLUDE_ASM("asm/ov_eff_spark/nonmatchings/spark_801C5E04", func_801C63C8);

INCLUDE_ASM("asm/ov_eff_spark/nonmatchings/spark_801C5E04", func_801C6510);

INCLUDE_ASM("asm/ov_eff_spark/nonmatchings/spark_801C5E04", func_801C6648);

INCLUDE_ASM("asm/ov_eff_spark/nonmatchings/spark_801C5E04", func_801C6768);

/* near-twin of func_801C6864 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vec_t;
extern Vec_t D_801CCB3C_b1_1CCA08_b700 asm("D_801CCA08");
void func_801C64EC_t_b1_1C6510_b700(Vec_t *, s32, s32) asm("func_801C6510");
/* Particle trail: particles 58..1 follow the one before them, then the head moves to ORIGIN. */
void func_801C68F8(Vec_t *parts, s32 arg1, s32 arg2, Vec_t *origin) {
    Vec_t d;
    s32 i;

    d.x = D_801CCB3C_b1_1CCA08_b700.x - origin->x;
    d.y = D_801CCB3C_b1_1CCA08_b700.y - origin->y;
    d.z = D_801CCB3C_b1_1CCA08_b700.z - origin->z;
    for (i = 0x3A; i > 0; i--) {
        func_801C64EC_t_b1_1C6510_b700(parts, arg1, i);
    }
    *parts = *origin;
}

INCLUDE_ASM("asm/ov_eff_spark/nonmatchings/spark_801C5E04", func_801C69B0);

INCLUDE_ASM("asm/ov_eff_spark/nonmatchings/spark_801C5E04", func_801C6AD8);

INCLUDE_ASM("asm/ov_eff_spark/nonmatchings/spark_801C5E04", func_801C6BEC);

extern s32 D_801C7A08_b20 asm("D_801C7A08");
void func_801C6DE8(s32 arg0, u8 *arg1)
{
  s32 var_a0;
  s32 var_a2;
  u8 *temp_v1;
  s32 *__base_D_801C7A08;
  var_a2 = 0;
  __base_D_801C7A08 = &D_801C7A08_b20;
  var_a0 = arg0 * 0x3FC;
  do
  {
    temp_v1 = (void *) var_a0;
    temp_v1 = (void *) (((char *) temp_v1) + ((s32) __base_D_801C7A08));
    *((u16 *) (temp_v1 + 0x3C)) = (u16) (*((u16 *) arg1));
    *((u16 *) (temp_v1 + 0x3E)) = (u16) (*((u16 *) (arg1 + 4)));
    *((u16 *) (temp_v1 + 0x40)) = (u16) (*((u16 *) (arg1 + 8)));
    var_a0 += 0x10;
    var_a2 += 1;
  }
  while (var_a2 < 0x3C);
}

INCLUDE_ASM("asm/ov_eff_spark/nonmatchings/spark_801C5E04", func_801C6E38);

INCLUDE_ASM("asm/ov_eff_spark/nonmatchings/spark_801C5E04", func_801C704C);

u8 *func_80030814_b21(s32, s32) asm("func_80030814");
u8 *func_80041F6C_b21() asm("func_80041F6C");
void func_801C7288(s32 arg0, const u8 *arg1)
{
  u8 *temp_v0;
  temp_v0 = func_80030814_b21(*((s32 *) (((u8 *) func_80041F6C_b21(arg0, arg1)) + 0x14)), 0xA);
  *((u16 *) (temp_v0 + 2)) = (u16) (*((u16 *) arg1));
  *((u16 *) (temp_v0 + 4)) = (u16) (*((u16 *) (arg1 + 2)));
  *((u16 *) (temp_v0 + 6)) = (u16) (*((u16 *) (arg1 + 4)));
}

u8 *func_80030814_b22(s32, s32) asm("func_80030814");
u8 *func_80041F6C_b22() asm("func_80041F6C");
void func_801C72DC(s32 arg0, s32 arg1)
{
  *((s8 *) (((u8 *) func_80030814_b22(*((s32 *) (((u8 *) func_80041F6C_b22(arg0, arg1)) + 0x14)), 0x39)) + 2)) = (s8) (arg1 + 0xD);
}

INCLUDE_ASM("asm/ov_eff_spark/nonmatchings/spark_801C5E04", func_801C7314);

INCLUDE_ASM("asm/ov_eff_spark/nonmatchings/spark_801C5E04", func_801C7608);

s32 func_80029C94_b203(s32 *) asm("func_80029C94");
extern s32 D_801C78CC_b203 asm("D_801C78CC");

void func_801C7828(void) {
    func_80029C94_b203(&D_801C78CC_b203);
}
