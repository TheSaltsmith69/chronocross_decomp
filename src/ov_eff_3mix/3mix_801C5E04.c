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

typedef struct { s16 vx, vy, vz, pad; } SV_h6190;
typedef struct { s32 vx, vy, vz, pad; } VV_h6190;
typedef struct { s16 m[3][3]; s32 t[3]; } Mx_h6190;
typedef struct { u8 r, g, b, cd; } Co_h6190;
typedef struct { u32 addr : 24; u32 len : 8; } Tag_h6190;
typedef struct { u8 pad[0x84]; s32 x, y, z; u8 pad2[0xA4 - 0x90]; s16 rx, ry, rz; } Obj_h6190;
typedef struct { Obj_h6190 *obj; SV_h6190 dst; } Lk_h6190;
typedef struct { s16 t, dur; u8 pad[0x20]; SV_h6190 rot; Lk_h6190 *lk; } Wk_h6190;
extern s16 D_1F800010_h6190 asm("D_1F800010");
s32 func_80027684_h6190(s32, s32) asm("func_80027684");
void func_80031AC0_h6190() asm("func_80031AC0");
void func_80033F20_h6190() asm("func_80033F20");
void func_801C6190(Wk_h6190 *wk) {
    SV_h6190 cur, pos, rot;
    Mx_h6190 m1, m0;
    SV_h6190 a, b;
    Obj_h6190 *obj;
    Lk_h6190 *lk;
    SV_h6190 *q, *r;

    if (D_1F800010_h6190 != 0) {
        lk = wk->lk;
        obj = lk->obj;
        func_80031AC0_h6190(&m0, 3, 0);
        func_80031AC0_h6190(&m1, 4, 0);
        a.vx = m0.t[0];
        a.vy = m0.t[1];
        a.vz = m0.t[2];
        b.vx = m1.t[0];
        b.vy = m1.t[1];
        b.vz = m1.t[2];
        rot.vy = -func_80027684_h6190(a.vz - (obj->z >> 12), a.vx - (obj->x >> 12)) - 0x400;
        rot.vx = 0;
        rot.vz = 0;
        if (wk->dur != 0) {
        q = &wk->rot;
        r = &rot;
        cur.vx = q->vx + (r->vx - q->vx) * wk->t / wk->dur;
        cur.vy = q->vy + (r->vy - q->vy) * wk->t / wk->dur;
        cur.vz = q->vz + (r->vz - q->vz) * wk->t / wk->dur;
        cur.vx = obj->x >> 12;
        cur.vy = obj->y >> 12;
        cur.vz = obj->z >> 12;
        q = &cur;
        r = &lk->dst;
        pos.vx = q->vx + (r->vx - q->vx) * wk->t / wk->dur;
        pos.vy = q->vy + (r->vy - q->vy) * wk->t / wk->dur;
        pos.vz = q->vz + (r->vz - q->vz) * wk->t / wk->dur;
        }
        wk->t += D_1F800010_h6190;
        if (wk->t > wk->dur) {
            cur = rot;
            pos = lk->dst;
            func_80033F20_h6190(wk);
        }
        obj->x = pos.vx << 12;
        obj->y = pos.vy << 12;
        obj->z = pos.vz << 12;
        obj->ry = cur.vy;
        obj->rx = obj->rz = 0;
    }
}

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
