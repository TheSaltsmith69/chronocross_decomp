#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b713(s32, u8 *) asm("func_8002CEB4");
void func_801C5EB0_b0_b713(void) asm("func_801C5EB0");
void func_801C5F98_b0_1C5EDC_b713(void) asm("func_801C5EDC");
void func_801C6248_b0_1C6510_b713(void) asm("func_801C6510");
void func_801C5FA0_b0_1C5EE4_b713(s32, u8 *) asm("func_801C5EE4");
/* Effect entry: mode 0/1/2 run hooks, 0x100 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x100 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, u8 *arg1) {
    s32 ret;

    switch (mode) {
    case 0x100:
        func_801C5FA0_b0_1C5EE4_b713(mode, arg1);
        break;
    case 0:
        func_801C5EB0_b0_b713();
        break;
    case 1:
        func_801C5F98_b0_1C5EDC_b713();
        break;
    case 2:
        func_801C6248_b0_1C6510_b713();
        ret = func_8002CEB4_b0_b713(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b713(mode, arg1);
        break;
    }
    return ret;
}

s32 func_80029C68_b217(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b217() asm("func_8002E5B8");
extern s32 D_801C655C_b217 asm("D_801C655C");

void func_801C5EB0(void) {
    func_80029C68_b217(&D_801C655C_b217);
    func_8002E5B8_b217();
}

void func_801C5EDC(void) {
}

s32 func_8002A228_b4(s32) asm("func_8002A228");
u8 *func_8003C630_b4(s32, s32 *) asm("func_8003C630");
s32 func_80041F6C_b4(s32) asm("func_80041F6C");
s32 func_8004227C_b4(s32, s32, s32) asm("func_8004227C");
extern u8 *D_8006AF4C_b4 asm("D_8006AF4C");
void func_801C5F7C_b4() asm("func_801C5F7C");
void func_801C5EE4(s32 arg0, u8 *arg1)
{
  s32 temp_s1;
  u8 *temp_v0;
  temp_s1 = func_8004227C_b4(0x14, 0, (*((s32 *) (D_8006AF4C_b4 + 8))) & 0x3F);
  temp_v0 = func_8003C630_b4(0x14, func_801C5F7C_b4);
  *((s16 *) temp_v0) = 0;
  *((u16 *) (temp_v0 + 2)) = (u16) (*((u16 *) (arg1 + 4)));
  *((s32 *) (temp_v0 + 0xC)) = func_80041F6C_b4(temp_s1);
  *((u16 *) (temp_v0 + 0x10)) = (u16) (*((u16 *) (arg1 + 8)));
  *((u16 *) (temp_v0 + 0x12)) = (u16) (*((u16 *) (arg1 + 0xA)));
  func_8002A228_b4(0x70617274);
}

typedef struct { s16 vx, vy, vz, pad; } SV_h5F7C;
typedef struct { s32 vx, vy, vz, pad; } VV_h5F7C;
typedef struct { s32 id; u8 p4[0x33]; u8 b37; u8 p38[0x7E - 0x38]; u16 h7E; s32 p80; s32 x, y, z; u8 p90[0x1E4 - 0x90]; u8 p1E4[8]; u8 p1EC[8]; } Obj_h5F7C;
typedef struct { s16 t, dur; s32 far, near; Obj_h5F7C *obj; s16 amp, k; } Wk_h5F7C;
extern SV_h5F7C D_801C6554_h5F7C asm("D_801C6554");
extern s16 D_1F800010_h5F7C asm("D_1F800010");
extern SV_h5F7C *D_800A123C_h5F7C asm("D_800A123C");
extern SV_h5F7C *D_800A126C_h5F7C asm("D_800A126C");
extern SV_h5F7C *D_800A1270_h5F7C asm("D_800A1270");
extern SV_h5F7C *D_800A1240_h5F7C asm("D_800A1240");
extern SV_h5F7C *D_800A1224_h5F7C asm("D_800A1224");
extern SV_h5F7C *D_800A122C_h5F7C asm("D_800A122C");
extern void *D_800A1274_h5F7C asm("D_800A1274");
extern void *D_8007EE0C_h5F7C asm("D_8007EE0C");
void func_80094140_h5F7C() asm("func_80094140");
void func_80094318_h5F7C() asm("func_80094318");
void func_80095928_h5F7C() asm("func_80095928");
void Square0_h5F7C() asm("Square0");
void func_80033F20_h5F7C() asm("func_80033F20");
void func_80096888_h5F7C() asm("func_80096888");
void func_8009789C_h5F7C() asm("func_8009789C");
void func_80021C38_h5F7C() asm("func_80021C38");
void func_80020E94_h5F7C() asm("func_80020E94");
void func_80098BFC_h5F7C() asm("func_80098BFC");
void func_80097918_h5F7C() asm("func_80097918");
void SetRotMatrix_h5F7C() asm("SetRotMatrix");
void SetTransMatrix_h5F7C() asm("SetTransMatrix");
void func_8009CDDC_h5F7C() asm("func_8009CDDC");
void func_80096354_h5F7C(Obj_h5F7C *, s16) asm("func_80096354");
s32 SquareRoot0_h5F7C(s32) asm("SquareRoot0");
s32 func_8009580C_h5F7C(s32) asm("func_8009580C");
s32 func_80025114_h5F7C(s32) asm("func_80025114");
void func_801C5F7C(Wk_h5F7C *wk) {
    VV_h5F7C sq0, d0, vec;
    SV_h5F7C sv;
    VV_h5F7C sq, d;
    s32 n0, n1, lim, k;
    Obj_h5F7C *obj = wk->obj;
    SV_h5F7C *v;
    s32 i, r, amp, a, w, ang, half, c;

    if (wk->t == 0) {
        s32 min = 0x7FFF;
        s32 max = 0;
        s32 i;
        SV_h5F7C *v;

        func_80094140_h5F7C(obj);
        func_80094318_h5F7C(obj);
        D_800A1270_h5F7C = D_800A126C_h5F7C = D_800A123C_h5F7C;
        D_800A122C_h5F7C = D_800A1224_h5F7C = D_800A1240_h5F7C;
        func_80095928_h5F7C(obj, &n0);
        v = D_800A123C_h5F7C;
        for (i = 0; i != n0; i++, v++) {
            d0.vx = v->vx - D_801C6554_h5F7C.vx;
            d0.vy = v->vy - D_801C6554_h5F7C.vy;
            d0.vz = v->vz - D_801C6554_h5F7C.vz;
            Square0_h5F7C(&d0, &sq0);
            r = SquareRoot0_h5F7C(sq0.vx + sq0.vy + sq0.vz);
            if (r < min) {
                min = r;
            }
            if (max < r) {
                max = r;
            }
        }
        wk->near = min;
        wk->far = max + (max - min) / 16;
    }
    wk->t += D_1F800010_h5F7C;
    if (wk->t > wk->dur) {
        obj->x = D_801C6554_h5F7C.vx << 12;
        obj->y = D_801C6554_h5F7C.vy << 12;
        obj->z = D_801C6554_h5F7C.vz << 12;
        func_80033F20_h5F7C(wk);
        return;
    }
    func_80096354_h5F7C(obj, D_1F800010_h5F7C << 6);
    func_80096888_h5F7C(obj);
    func_80094140_h5F7C(obj);
    func_80094318_h5F7C(obj);
    D_800A1270_h5F7C = D_800A126C_h5F7C = D_800A123C_h5F7C;
    D_800A122C_h5F7C = D_800A1224_h5F7C = D_800A1240_h5F7C;
    func_8009789C_h5F7C(obj, 9, &vec);
    sv.vx = vec.vx;
    sv.vy = vec.vy;
    sv.vz = vec.vz;
    func_80021C38_h5F7C(&sv, 0);
    if (obj->h7E & 0x160) {
        func_80020E94_h5F7C(obj, D_800A1270_h5F7C, D_800A122C_h5F7C);
    } else {
        s16 f;
        s32 cnt = func_8009580C_h5F7C(obj->id);

        f = 0;

        for (a = 0; a < cnt; a++) {
            f |= (&obj->b37)[a * 4];
        }
        if (f & 0x60) {
            func_80020E94_h5F7C(obj, D_800A1270_h5F7C, D_800A122C_h5F7C);
        } else {
            func_80098BFC_h5F7C(obj, &D_800A1270_h5F7C);
        }
    }
    func_80097918_h5F7C(obj, obj->p1E4, obj->p1EC);
    func_80095928_h5F7C(obj, &n1);
    amp = wk->amp;
    v = D_800A123C_h5F7C;
    lim = (amp + amp / 2) * wk->t / wk->dur - (amp + amp / 2) + (obj->y >> 12) + amp / 2;
    k = wk->k;
    for (i = 0; i != n1; i++, v++) {
        d.vx = v->vx - D_801C6554_h5F7C.vx;
        d.vy = v->vy - D_801C6554_h5F7C.vy;
        d.vz = v->vz - D_801C6554_h5F7C.vz;
        Square0_h5F7C(&d, &sq);
        SquareRoot0_h5F7C(sq.vx + sq.vy + sq.vz);
        if (v->vy < lim) {
            a = (v->vy + amp + (obj->y >> 12)) * wk->dur / (amp + amp / 2);
            w = wk->t - a;
            c = wk->dur - a;
            w = (w << 10) / c;
            ang = w + 0x400;
            v->vx += d.vx * func_80025114_h5F7C(ang) / 4096;
            v->vy += d.vy * func_80025114_h5F7C(ang) / 4096 + func_80025114_h5F7C(w * 2 + 0x400) * k / 4096;
            v->vz += d.vz * func_80025114_h5F7C(ang) / 4096;
        }
    }
    SetRotMatrix_h5F7C(D_800A1274_h5F7C);
    SetTransMatrix_h5F7C(D_800A1274_h5F7C);
    func_8009CDDC_h5F7C(obj, D_8007EE0C_h5F7C);
    obj->h7E |= 1;
}

s32 func_80029C94_b218(s32 *) asm("func_80029C94");
extern s32 D_801C655C_b218 asm("D_801C655C");

void func_801C6510(void) {
    func_80029C94_b218(&D_801C655C_b218);
}
