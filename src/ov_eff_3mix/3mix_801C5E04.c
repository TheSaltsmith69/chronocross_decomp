#include "common.h"

INCLUDE_ASM("asm/ov_eff_3mix/nonmatchings/3mix_801C5E04", func_801C5E04);

/* twin of func_801C5F14 */
s32 func_80029C68_b4_b19(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b4_b19() asm("func_8002E5B8");
u8 *func_8003099C_b4_b19(s32) asm("func_8003099C");
s32 func_80041F0C_b4_b19(s32, s32) asm("func_80041F0C");
s32 func_8009B0D8_b4_b19(s32, s32, u8) asm("func_8009B0D8");
s32 func_800B4058_b4_b19(s32) asm("func_800B4058");
s32 func_800B417C_b4_b19() asm("func_800B417C");
extern s32 D_801C6004_b4_1C6734_b19 asm("D_801C6734");
void func_801C60F8(void)
{
  s32 var_s0;
  u8 *temp_v0;
  func_80029C68_b4_b19(&D_801C6004_b4_1C6734_b19);
  func_8002E5B8_b4_b19();
  func_800B4058_b4_b19(1);
  func_800B417C_b4_b19();
  if (func_80041F0C_b4_b19(0x1A, 0x6E69616D) != 0)
  {
    var_s0 = 0;
    for (;;)
    {
      temp_v0 = func_8003099C_b4_b19(var_s0);
      if (temp_v0 == 0)
      {
        break;
      }
      *((s16 *) (temp_v0 + 0xC)) = 0x80;
      func_8009B0D8_b4_b19(*((s32 *) temp_v0), 0x80, *((u8 *) (temp_v0 + 0x1A)));
      var_s0 += 1;
    }

  }
}

void func_801C6188(void) {
}

INCLUDE_ASM("asm/ov_eff_3mix/nonmatchings/3mix_801C5E04", func_801C6190);

typedef struct {
    s16 t;
    s16 dur;
    s16 pad4[2];
    s16 ang;
    s16 angVel;
    s16 angAcc;
    s16 padE;
    s32 accel;
    s32 vel;
    s32 radius;
    s16 cx;
    s16 pad1E;
    s16 cz;
    s16 pad22;
    s16 rot[3];
    s16 pad2A;
    u8 **model;
} Orbit_x6;
void func_80033F20_x6(Orbit_x6 *) asm("func_80033F20");
s32 rcos_x6(s32) asm("func_80025114");
s32 rsin_x6(s32) asm("func_80025044");
extern s16 D_1F800010_x6 asm("D_1F800010");

/* Orbit task: shrink the radius over the task's lifetime, spin and sink the model for
 * each elapsed tick, then place it on the circle around (cx, cz).
 * Note: with dur == 0 and the task still alive, the original uses r unset (stale $s2). */
void func_801C64C4(Orbit_x6 *o) {
    u8 *m;
    s32 r;
    s32 i;
    s16 n;

    if (D_1F800010_x6 != 0) {
        m = *o->model;
        if (o->dur != 0) {
            r = o->radius - o->radius * o->t / o->dur;
        }
        o->t += D_1F800010_x6;
        if (o->dur < o->t) {
            r = 0;
            func_80033F20_x6(o);
        }
        n = D_1F800010_x6;
        for (i = 0; i != n; i++) {
            o->ang += o->angVel >> 4;
            o->angVel += o->angAcc;
            *(s32 *)(m + 0x88) -= o->vel << 6;
            o->vel += o->accel;
            *(s16 *)(m + 0xA4) += o->rot[0];
            *(s16 *)(m + 0xA6) += o->rot[1];
            *(s16 *)(m + 0xA8) += o->rot[2];
        }
        *(s32 *)(m + 0x84) = r * rcos_x6(o->ang);
        *(s32 *)(m + 0x84) += o->cx << 12;
        *(s32 *)(m + 0x8C) = r * rsin_x6(o->ang);
        *(s32 *)(m + 0x8C) += o->cz << 12;
    }
}

s32 func_80029C94_b87(s32 *) asm("func_80029C94");
s32 func_800B409C_b87() asm("func_800B409C");
extern s32 D_801C6734_b87 asm("D_801C6734");

void func_801C6678(void) {
    func_80029C94_b87(&D_801C6734_b87);
    func_800B409C_b87();
}
