#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b714(s32, u8 *) asm("func_8002CEB4");
void func_801C5EB0_b0_1C5F88_b714(void) asm("func_801C5F88");
void func_801C5F98_b0_1C61FC_b714(void) asm("func_801C61FC");
void func_801C6248_b0_1C6830_b714(void) asm("func_801C6830");
void func_801C5FA0_b0_1C6204_b714(s32, u8 *) asm("func_801C6204");
/* Effect entry: mode 0/1/2 run hooks, 0x100 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x100 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, u8 *arg1) {
    s32 ret;

    switch (mode) {
    case 0x100:
        func_801C5FA0_b0_1C6204_b714(mode, arg1);
        break;
    case 0:
        func_801C5EB0_b0_1C5F88_b714();
        break;
    case 1:
        func_801C5F98_b0_1C61FC_b714();
        break;
    case 2:
        func_801C6248_b0_1C6830_b714();
        ret = func_8002CEB4_b0_b714(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b714(mode, arg1);
        break;
    }
    return ret;
}

u8 *func_800A9E48_b2() asm("func_800A9E48");
extern s8 D_8006B479_b2 asm("D_8006B479");
extern s32 D_801C68C8_b2 asm("D_801C68C8");
extern u8 D_801C6910_b2[] asm("D_801C6910");
u8 *func_801C5EB0(s32 arg0)
{
  D_8006B479_b2 = 1;
  if (arg0 < 0)
  {
    return func_800A9E48_b2();
  }
  if (arg0 >= D_801C68C8_b2) {
        return 0;
    }
return (arg0 * 0x30) + (D_801C6910_b2);
}

u8 *func_800A9E24_b6() asm("func_800A9E24");
extern s8 D_8006B479_b6 asm("D_8006B479");
extern s32 D_801C68CC_b6 asm("D_801C68CC");
extern u8 D_801C6C10_b6[] asm("D_801C6C10");
u8 *func_801C5F1C(s32 arg0)
{
  D_8006B479_b6 = 1;
  if (arg0 < 0)
  {
    return func_800A9E24_b6();
  }
  if (arg0 >= D_801C68CC_b6) {
        return 0;
    }
return (arg0 * 0x30) + (D_801C6C10_b6);
}

typedef struct { s16 x, y, z, w; } Sv_h5F88;
typedef struct { s32 x, y, z, w; } Vc_h5F88;
typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } Mx_h5F88;
typedef struct { s32 w0; s16 h4, h6, h8, hA; s32 q[9]; } Ob_h5F88;
extern void *func_80031AC0_h5F88(Mx_h5F88 *, s32, s32) asm("func_80031AC0");
extern s32 D_801C68CC_h5F88 asm("D_801C68CC");
extern s32 D_8006B1F8_h5F88 asm("D_8006B1F8");
extern s32 D_8006B1FC_h5F88 asm("D_8006B1FC");
extern s32 D_801C6F14_h5F88 asm("D_801C6F14");
extern s32 D_801C6F10_h5F88 asm("D_801C6F10");
extern Ob_h5F88 D_801C6C10_h5F88[] asm("D_801C6C10");
extern Ob_h5F88 *func_800309D0_h5F88(s32) asm("func_800309D0");
extern Ob_h5F88 *func_80030934_h5F88(s32) asm("func_80030934");
extern void Square0_h5F88(Vc_h5F88 *, Vc_h5F88 *) asm("Square0");
extern s32 SquareRoot0_h5F88(s32) asm("SquareRoot0");
extern s32 D_801C68C8_h5F88 asm("D_801C68C8");
extern Ob_h5F88 D_801C6910_h5F88 asm("D_801C6910");
extern void func_800308F8_h5F88(void *) asm("func_800308F8");
extern void func_80030904_h5F88(void *) asm("func_80030904");
extern void func_801C5F1C_h5F88(void) asm("func_801C5F1C");
extern void func_801C5EB0_h5F88(void) asm("func_801C5EB0");
extern s32 func_80041F0C_h5F88(s32, s32) asm("func_80041F0C");
extern s32 func_80041F6C_h5F88(s32) asm("func_80041F6C");
extern s32 func_80033974_h5F88(s32, s32) asm("func_80033974");
extern s32 D_801C68C4_h5F88 asm("D_801C68C4");
extern void func_80041AEC_h5F88(s32) asm("func_80041AEC");
extern void func_80042004_h5F88(s32) asm("func_80042004");
extern void func_80041FD4_h5F88(s32) asm("func_80041FD4");
extern void func_80042214_h5F88(s32) asm("func_80042214");
extern void func_80029C68_h5F88(void *) asm("func_80029C68");
extern u8 D_801C68D0_h5F88[] asm("D_801C68D0");
extern void func_8002E5B8_h5F88(void) asm("func_8002E5B8");
void func_801C5F88(void) {
    Sv_h5F88 p;
    s32 un[6];
    Vc_h5F88 d, sq;
    Mx_h5F88 e;
    s32 best, i, n, h;
    Ob_h5F88 *o, *near;

    best = 0x7FFF;
    func_80031AC0_h5F88(&e, 0x19, 0);
    D_801C68CC_h5F88 = 0;
    p.x = e.t[0];
    p.y = e.t[1];
    p.z = e.t[2];
    D_801C6F14_h5F88 = D_8006B1F8_h5F88;
    D_801C6F10_h5F88 = D_8006B1FC_h5F88;
    while (func_800309D0_h5F88(D_801C68CC_h5F88) != 0) {
        D_801C6C10_h5F88[D_801C68CC_h5F88] = *func_800309D0_h5F88(D_801C68CC_h5F88);
        D_801C68CC_h5F88++;
    }
    i = 0;
    while ((o = func_80030934_h5F88(i++)) != 0) {
        d.x = p.x - o->h4;
        d.y = p.y - o->h6;
        d.z = p.z - o->h8;
        Square0_h5F88(&d, &sq);
        n = SquareRoot0_h5F88(sq.x + sq.y + sq.z);
        if (n < best) {
            best = n;
            near = o;
        }
    }
    D_801C68C8_h5F88 = 1;
    D_801C6910_h5F88 = *near;
    func_800308F8_h5F88(func_801C5F1C_h5F88);
    func_80030904_h5F88(func_801C5EB0_h5F88);
    h = func_80041F0C_h5F88(0x25, 0x706D6F63);
    if (h != 0) {
        D_801C68C4_h5F88 = func_80033974_h5F88(func_80041F6C_h5F88(h), 0);
        func_80041AEC_h5F88(D_801C68C4_h5F88);
        func_80042004_h5F88(D_801C68C4_h5F88);
        func_80041FD4_h5F88(D_801C68C4_h5F88);
        func_80042214_h5F88(D_801C68C4_h5F88);
    }
    func_80029C68_h5F88(D_801C68D0_h5F88);
    func_8002E5B8_h5F88();
}

void func_801C61FC(void) {
}

/* twin of func_801C5EE4 */
s32 func_8002A228_b4_b20(s32) asm("func_8002A228");
u8 *func_8003C630_b4_b20(s32, s32 *) asm("func_8003C630");
s32 func_80041F6C_b4_b20(s32) asm("func_80041F6C");
s32 func_8004227C_b4_b20(s32, s32, s32) asm("func_8004227C");
extern u8 *D_8006AF4C_b4_b20 asm("D_8006AF4C");
void func_801C5F7C_b4_1C629C_b20() asm("func_801C629C");
void func_801C6204(s32 arg0, u8 *arg1)
{
  s32 temp_s1;
  u8 *temp_v0;
  temp_s1 = func_8004227C_b4_b20(0x14, 0, (*((s32 *) (D_8006AF4C_b4_b20 + 8))) & 0x3F);
  temp_v0 = func_8003C630_b4_b20(0x14, func_801C5F7C_b4_1C629C_b20);
  *((s16 *) temp_v0) = 0;
  *((u16 *) (temp_v0 + 2)) = (u16) (*((u16 *) (arg1 + 4)));
  *((s32 *) (temp_v0 + 0xC)) = func_80041F6C_b4_b20(temp_s1);
  *((u16 *) (temp_v0 + 0x10)) = (u16) (*((u16 *) (arg1 + 8)));
  *((u16 *) (temp_v0 + 0x12)) = (u16) (*((u16 *) (arg1 + 0xA)));
  func_8002A228_b4_b20(0x70617274);
}

typedef struct { s16 vx, vy, vz, pad; } SV_h629C;
typedef struct { s32 vx, vy, vz, pad; } VV_h629C;
typedef struct { s32 id; u8 p4[0x33]; u8 b37; u8 p38[0x7E - 0x38]; u16 h7E; s32 p80; s32 x, y, z; u8 p90[0x1E4 - 0x90]; u8 p1E4[8]; u8 p1EC[8]; } Obj_h629C;
typedef struct { s16 t, dur; s32 far, near; Obj_h629C *obj; s16 amp, k; } Wk_h629C;
extern SV_h629C D_801C6900_h629C asm("D_801C6900");
extern s16 D_1F800010_h629C asm("D_1F800010");
extern SV_h629C *D_800A123C_h629C asm("D_800A123C");
extern SV_h629C *D_800A126C_h629C asm("D_800A126C");
extern SV_h629C *D_800A1270_h629C asm("D_800A1270");
extern SV_h629C *D_800A1240_h629C asm("D_800A1240");
extern SV_h629C *D_800A1224_h629C asm("D_800A1224");
extern SV_h629C *D_800A122C_h629C asm("D_800A122C");
extern void *D_800A1274_h629C asm("D_800A1274");
extern void *D_8007EE0C_h629C asm("D_8007EE0C");
void func_80094140_h629C() asm("func_80094140");
void func_80094318_h629C() asm("func_80094318");
void func_80095928_h629C() asm("func_80095928");
void Square0_h629C() asm("Square0");
void func_80033F20_h629C() asm("func_80033F20");
void func_80096888_h629C() asm("func_80096888");
void func_8009789C_h629C() asm("func_8009789C");
void func_80021C38_h629C() asm("func_80021C38");
void func_80020E94_h629C() asm("func_80020E94");
void func_80098BFC_h629C() asm("func_80098BFC");
void func_80097918_h629C() asm("func_80097918");
void SetRotMatrix_h629C() asm("SetRotMatrix");
void SetTransMatrix_h629C() asm("SetTransMatrix");
void func_8009CDDC_h629C() asm("func_8009CDDC");
void func_80096354_h629C(Obj_h629C *, s16) asm("func_80096354");
s32 SquareRoot0_h629C(s32) asm("SquareRoot0");
s32 func_8009580C_h629C(s32) asm("func_8009580C");
s32 func_80025114_h629C(s32) asm("func_80025114");
void func_801C629C(Wk_h629C *wk) {
    VV_h629C sq0, d0, vec;
    SV_h629C sv;
    VV_h629C sq, d;
    s32 n0, n1, lim, k;
    Obj_h629C *obj = wk->obj;
    SV_h629C *v;
    s32 i, r, amp, a, w, ang, half, c;

    if (wk->t == 0) {
        s32 min = 0x7FFF;
        s32 max = 0;
        s32 i;
        SV_h629C *v;

        func_80094140_h629C(obj);
        func_80094318_h629C(obj);
        D_800A1270_h629C = D_800A126C_h629C = D_800A123C_h629C;
        D_800A122C_h629C = D_800A1224_h629C = D_800A1240_h629C;
        func_80095928_h629C(obj, &n0);
        v = D_800A123C_h629C;
        for (i = 0; i != n0; i++, v++) {
            d0.vx = v->vx - D_801C6900_h629C.vx;
            d0.vy = v->vy - D_801C6900_h629C.vy;
            d0.vz = v->vz - D_801C6900_h629C.vz;
            Square0_h629C(&d0, &sq0);
            r = SquareRoot0_h629C(sq0.vx + sq0.vy + sq0.vz);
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
    wk->t += D_1F800010_h629C;
    if (wk->t > wk->dur) {
        obj->x = D_801C6900_h629C.vx << 12;
        obj->y = D_801C6900_h629C.vy << 12;
        obj->z = D_801C6900_h629C.vz << 12;
        func_80033F20_h629C(wk);
        return;
    }
    func_80096354_h629C(obj, D_1F800010_h629C << 6);
    func_80096888_h629C(obj);
    func_80094140_h629C(obj);
    func_80094318_h629C(obj);
    D_800A1270_h629C = D_800A126C_h629C = D_800A123C_h629C;
    D_800A122C_h629C = D_800A1224_h629C = D_800A1240_h629C;
    func_8009789C_h629C(obj, 9, &vec);
    sv.vx = vec.vx;
    sv.vy = vec.vy;
    sv.vz = vec.vz;
    func_80021C38_h629C(&sv, 0);
    if (obj->h7E & 0x160) {
        func_80020E94_h629C(obj, D_800A1270_h629C, D_800A122C_h629C);
    } else {
        s16 f;
        s32 cnt = func_8009580C_h629C(obj->id);

        f = 0;

        for (a = 0; a < cnt; a++) {
            f |= (&obj->b37)[a * 4];
        }
        if (f & 0x60) {
            func_80020E94_h629C(obj, D_800A1270_h629C, D_800A122C_h629C);
        } else {
            func_80098BFC_h629C(obj, &D_800A1270_h629C);
        }
    }
    func_80097918_h629C(obj, obj->p1E4, obj->p1EC);
    func_80095928_h629C(obj, &n1);
    amp = wk->amp;
    v = D_800A123C_h629C;
    lim = (amp + amp / 2) * wk->t / wk->dur - (amp + amp / 2) + (obj->y >> 12) + amp / 2;
    k = wk->k;
    for (i = 0; i != n1; i++, v++) {
        d.vx = v->vx - D_801C6900_h629C.vx;
        d.vy = v->vy - D_801C6900_h629C.vy;
        d.vz = v->vz - D_801C6900_h629C.vz;
        Square0_h629C(&d, &sq);
        SquareRoot0_h629C(sq.vx + sq.vy + sq.vz);
        if (v->vy < lim) {
            a = (v->vy + amp + (obj->y >> 12)) * wk->dur / (amp + amp / 2);
            w = wk->t - a;
            c = wk->dur - a;
            w = (w << 10) / c;
            ang = w + 0x400;
            v->vx += d.vx * func_80025114_h629C(ang) / 4096;
            v->vy += d.vy * func_80025114_h629C(ang) / 4096 + func_80025114_h629C(w * 2 + 0x400) * k / 4096;
            v->vz += d.vz * func_80025114_h629C(ang) / 4096;
        }
    }
    SetRotMatrix_h629C(D_800A1274_h629C);
    SetTransMatrix_h629C(D_800A1274_h629C);
    func_8009CDDC_h629C(obj, D_8007EE0C_h629C);
    obj->h7E |= 1;
}

s32 func_80029C94_b224(s32 *) asm("func_80029C94");
s32 func_800308F8_b224(s32) asm("func_800308F8");
s32 func_80030904_b224(s32) asm("func_80030904");
s32 func_8003D504_b224(s32) asm("func_8003D504");
s32 func_80041C0C_b224(s32) asm("func_80041C0C");
extern s32 D_801C68C4_b224 asm("D_801C68C4");
extern s32 D_801C68D0_b224 asm("D_801C68D0");
extern s32 D_801C6F10_b224 asm("D_801C6F10");
extern s32 D_801C6F14_b224 asm("D_801C6F14");

void func_801C6830(void) {
    func_80029C94_b224(&D_801C68D0_b224);
    if (D_801C68C4_b224 != 0) {
        func_80041C0C_b224(D_801C68C4_b224);
        func_8003D504_b224(D_801C68C4_b224);
        D_801C68C4_b224 = 0;
    }
    func_800308F8_b224(D_801C6F14_b224);
    func_80030904_b224(D_801C6F10_b224);
}
