#include "common.h"

INCLUDE_ASM("asm/ov_eff_shock/nonmatchings/shock_801C5E04", func_801C5E04);

s32 func_80029C68_b9(s32 *) asm("func_80029C68");
u8 *func_8003099C_b9(s32) asm("func_8003099C");
s32 func_80041F0C_b9(s32, s32) asm("func_80041F0C");
s32 func_8009B0D8_b9(s32, s32, u8) asm("func_8009B0D8");
s32 func_800B4058_b9(s32) asm("func_800B4058");
s32 func_800B417C_b9() asm("func_800B417C");
extern s32 D_801C6234_b9 asm("D_801C6234");
void func_801C5FB0(void)
{
  s32 var_s0;
  u8 *temp_v0;
  func_80029C68_b9(&D_801C6234_b9);
  func_800B4058_b9(1);
  func_800B417C_b9();
  if (func_80041F0C_b9(0x1A, 0x6E69616D) != 0)
  {
    var_s0 = 0;
    for (;;)
    {
      temp_v0 = func_8003099C_b9(var_s0);
      if (temp_v0 == 0)
      {
        break;
      }
      *((s16 *) (temp_v0 + 0xC)) = 0x80;
      func_8009B0D8_b9(*((s32 *) temp_v0), 0x80, *((u8 *) (temp_v0 + 0x1A)));
      var_s0 += 1;
    }

  }
}

void func_801C6038(void) {
}

typedef struct { u8 pad[4]; s32 x4, x8, xC; u8 pad2[0x6C]; s16 x7C; } T6040_h6040;
typedef struct { s32 x0, x4, x8, xC; } S6040_h6040;
extern s32 *D_1F800008_h6040 asm("D_1F800008");
extern void func_80043B30_h6040() asm("D_80043B30");
extern void func_8003BEC4_h6040() asm("func_8003BEC4");
extern void func_8003C22C_h6040() asm("func_8003C22C");
void func_801C6040(s32 a0) {
    S6040_h6040 *e;
    T6040_h6040 *q;
    func_8003BEC4_h6040(a0, 1);
retry:
    e = (S6040_h6040 *)(D_1F800008_h6040 + 1);
    while (*(u16 *)e != 0) {
        if (e->x0 < 0 && e->x4 == (s32)func_80043B30_h6040) {
            q = (T6040_h6040 *)((u8 *)e + 0xC);
            if (q->xC == a0 && q->x7C != 0) {
                q->x7C = 1;
                e->xC = 0;
                q->x4 = 0;
                q->x8 = 0;
                func_8003C22C_h6040(q);
                goto retry;
            }
        }
        e = (S6040_h6040 *)(*(u16 *)e * 4 + (s32)D_1F800008_h6040);
    }
}

s32 func_8003BEC4_b0(s32, s32) asm("func_8003BEC4");
extern s32 D_80043B30_b0 asm("D_80043B30");
extern u8 *D_1F800008_b0 asm("D_1F800008");
typedef struct { u32 next : 16; u32 prev : 15; u32 used : 1; void *func; s32 pad8; u8 obj[1]; } Blk_l;
void func_801C6108(s32 arg0) { Blk_l *b; u8 *o; u8 *base; func_8003BEC4_b0(arg0, 1); base = D_1F800008_b0; b = (Blk_l *)(base + 4); if (b->next != 0) { void *fn = &D_80043B30_b0; s16 one = 1; s32 bit = 0x40000; u32 base2 = (u32)base; do { if (b->used) { o = b->obj; if (b->func == fn && *(s32 *)(o + 0xC) == arg0 && *(s16 *)(o + 0x7C) != 0) { *(s16 *)(o + 0x7C) = one; *(s32 *)(o + 0x88) |= bit; } } b = (Blk_l *)(b->next * 4 + base2); } while (b->next != 0); } }

s32 func_80029C94_b198(s32 *) asm("func_80029C94");
s32 func_800B409C_b198() asm("func_800B409C");
extern s32 D_801C6234_b198 asm("D_801C6234");

void func_801C61D0(void) {
    func_80029C94_b198(&D_801C6234_b198);
    func_800B409C_b198();
}
