#include "common.h"

INCLUDE_ASM("asm/ov_eff_spark/nonmatchings/spark_801C5E04", func_801C5E04);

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

INCLUDE_ASM("asm/ov_eff_spark/nonmatchings/spark_801C5E04", func_801C6260);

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

INCLUDE_ASM("asm/ov_eff_spark/nonmatchings/spark_801C5E04", func_801C68F8);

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
