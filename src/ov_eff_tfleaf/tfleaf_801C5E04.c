#include "common.h"

typedef union { s32 w[6]; s16 h[12]; u16 u[12]; u8 b[24]; } Ev_h5E04;
extern s32 func_8002CEB4_h5E04(s32, Ev_h5E04 *) asm("func_8002CEB4");
extern void func_801C5EF4_h5E04() asm("func_801C5EF4");
extern void func_801C5FD8_h5E04() asm("func_801C5FD8");
extern void func_801C5F84_h5E04() asm("func_801C5F84");
extern void *D_801C6644_h5E04 asm("D_801C6644");
extern void func_80041C0C_h5E04(void *) asm("func_80041C0C");
extern void func_8003D504_h5E04(void *) asm("func_8003D504");
extern void func_801C5FE0_h5E04(s32, Ev_h5E04 *) asm("func_801C5FE0");
/* Effect message handler. */
s32 func_801C5E04(s32 mode, Ev_h5E04 *a) {
    s32 ret;

    switch (mode) {
    case 0x6A:
        if (D_801C6644_h5E04 != 0) {
            func_80041C0C_h5E04(D_801C6644_h5E04);
            func_8003D504_h5E04(D_801C6644_h5E04);
            D_801C6644_h5E04 = 0;
        }
        ret = func_8002CEB4_h5E04(0x6A, a);
        break;
    case 0x100:
        func_801C5FE0_h5E04(mode, a);
        break;
    case 0:
        func_801C5EF4_h5E04();
        break;
    case 1:
        func_801C5FD8_h5E04();
        break;
    case 2:
        func_801C5F84_h5E04();
        ret = func_8002CEB4_h5E04(2, a);
        break;
    default:
        ret = func_8002CEB4_h5E04(mode, a);
        break;
    }
    return ret;
}

s32 func_80029C68_b213(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b213() asm("func_8002E5B8");
s32 func_80033974_b213(s32, s32) asm("func_80033974");
s32 func_80041AEC_b213(s32) asm("func_80041AEC");
s32 func_80041F0C_b213(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_b213(s32) asm("func_80041F6C");
s32 func_80041FD4_b213(s32) asm("func_80041FD4");
s32 func_80042004_b213(s32) asm("func_80042004");
s32 func_80042214_b213(s32) asm("func_80042214");
extern s32 D_801C6644_b213 asm("D_801C6644");
extern s32 D_801C6648_b213 asm("D_801C6648");

void func_801C5EF4(void) {
    s32 temp_v0;
    s32 temp_v0_2;

    func_80029C68_b213(&D_801C6648_b213);
    func_8002E5B8_b213();
    temp_v0 = func_80041F0C_b213(0x25, 0x65726874);
    if (temp_v0 != 0) {
        temp_v0_2 = func_80033974_b213(func_80041F6C_b213(temp_v0), 0);
        D_801C6644_b213 = temp_v0_2;
        func_80041AEC_b213(temp_v0_2);
        func_80042004_b213(D_801C6644_b213);
        func_80041FD4_b213(D_801C6644_b213);
        func_80042214_b213(D_801C6644_b213);
    }
}

s32 func_80029C94_b214(s32 *) asm("func_80029C94");
s32 func_8003D504_b214(s32) asm("func_8003D504");
s32 func_80041C0C_b214(s32) asm("func_80041C0C");
extern s32 D_801C6644_b214 asm("D_801C6644");
extern s32 D_801C6648_b214 asm("D_801C6648");

void func_801C5F84(void) {
    func_80029C94_b214(&D_801C6648_b214);
    if (D_801C6644_b214 != 0) {
        func_80041C0C_b214(D_801C6644_b214);
        func_8003D504_b214(D_801C6644_b214);
        D_801C6644_b214 = 0;
    }
}

void func_801C5FD8(void) {
}

typedef struct { u8 pad[8]; s32 x8; } T5FE0_h5FE0;
typedef struct { s16 x0, x2; u8 pad[8]; s32 xC; s16 x10, x12; } S5FE0_h5FE0;
extern T5FE0_h5FE0 *D_8006AF4C_h5FE0 asm("D_8006AF4C");
extern S5FE0_h5FE0 *func_8003C630_h5FE0() asm("func_8003C630");
extern s32 func_8004227C_h5FE0() asm("func_8004227C");
extern s32 func_80041F6C_h5FE0() asm("func_80041F6C");
extern s32 func_80041F0C_h5FE0() asm("func_80041F0C");
extern void func_801C6090_h5FE0() asm("func_801C6090");
extern void func_8003B8C8_h5FE0() asm("func_8003B8C8");
extern void func_8002A228_h5FE0() asm("func_8002A228");
void func_801C5FE0(s32 a0, s16 *a1) {
    s32 r = func_8004227C_h5FE0(0x14, 0, D_8006AF4C_h5FE0->x8 & 0x3F);
    S5FE0_h5FE0 *p = func_8003C630_h5FE0(0x14, func_801C6090_h5FE0);
    p->x0 = 0;
    p->x2 = a1[2];
    p->xC = func_80041F6C_h5FE0(r);
    p->x10 = a1[4];
    p->x12 = a1[5];
    r = func_80041F0C_h5FE0(0xA, 0x32666C77);
    func_8003B8C8_h5FE0(r);
    func_8002A228_h5FE0(0x70617274);
}

typedef struct { s16 vx, vy, vz, pad; } SV_h6090;
typedef struct { s32 vx, vy, vz, pad; } VV_h6090;
typedef struct { s32 id; u8 p4[0x33]; u8 b37; u8 p38[0x7E - 0x38]; u16 h7E; s32 p80; s32 x, y, z; u8 p90[0x1E4 - 0x90]; u8 p1E4[8]; u8 p1EC[8]; } Obj_h6090;
typedef struct { s16 t, dur; s32 far, near; Obj_h6090 *obj; s16 amp, k; } Wk_h6090;
extern SV_h6090 D_801C6678_h6090 asm("D_801C6678");
extern s16 D_1F800010_h6090 asm("D_1F800010");
extern SV_h6090 *D_800A123C_h6090 asm("D_800A123C");
extern SV_h6090 *D_800A126C_h6090 asm("D_800A126C");
extern SV_h6090 *D_800A1270_h6090 asm("D_800A1270");
extern SV_h6090 *D_800A1240_h6090 asm("D_800A1240");
extern SV_h6090 *D_800A1224_h6090 asm("D_800A1224");
extern SV_h6090 *D_800A122C_h6090 asm("D_800A122C");
extern void *D_800A1274_h6090 asm("D_800A1274");
extern void *D_8007EE0C_h6090 asm("D_8007EE0C");
void func_80094140_h6090() asm("func_80094140");
void func_80094318_h6090() asm("func_80094318");
void func_80095928_h6090() asm("func_80095928");
void Square0_h6090() asm("Square0");
void func_80033F20_h6090() asm("func_80033F20");
void func_80096888_h6090() asm("func_80096888");
void func_8009789C_h6090() asm("func_8009789C");
void func_80021C38_h6090() asm("func_80021C38");
void func_80020E94_h6090() asm("func_80020E94");
void func_80098BFC_h6090() asm("func_80098BFC");
void func_80097918_h6090() asm("func_80097918");
void SetRotMatrix_h6090() asm("SetRotMatrix");
void SetTransMatrix_h6090() asm("SetTransMatrix");
void func_8009CDDC_h6090() asm("func_8009CDDC");
void func_80096354_h6090(Obj_h6090 *, s16) asm("func_80096354");
s32 SquareRoot0_h6090(s32) asm("SquareRoot0");
s32 func_8009580C_h6090(s32) asm("func_8009580C");
s32 func_80025114_h6090(s32) asm("func_80025114");
void func_801C6090(Wk_h6090 *wk) {
    VV_h6090 sq0, d0, vec;
    SV_h6090 sv;
    VV_h6090 sq, d;
    s32 n0, n1, lim, k;
    Obj_h6090 *obj = wk->obj;
    SV_h6090 *v;
    s32 i, r, amp, a, w, ang, half, c;

    if (wk->t == 0) {
        s32 min = 0x7FFF;
        s32 max = 0;
        s32 i;
        SV_h6090 *v;

        func_80094140_h6090(obj);
        func_80094318_h6090(obj);
        D_800A1270_h6090 = D_800A126C_h6090 = D_800A123C_h6090;
        D_800A122C_h6090 = D_800A1224_h6090 = D_800A1240_h6090;
        func_80095928_h6090(obj, &n0);
        v = D_800A123C_h6090;
        for (i = 0; i != n0; i++, v++) {
            d0.vx = v->vx - D_801C6678_h6090.vx;
            d0.vy = v->vy - D_801C6678_h6090.vy;
            d0.vz = v->vz - D_801C6678_h6090.vz;
            Square0_h6090(&d0, &sq0);
            r = SquareRoot0_h6090(sq0.vx + sq0.vy + sq0.vz);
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
    wk->t += D_1F800010_h6090;
    if (wk->t > wk->dur) {
        obj->x = D_801C6678_h6090.vx << 12;
        obj->y = D_801C6678_h6090.vy << 12;
        obj->z = D_801C6678_h6090.vz << 12;
        func_80033F20_h6090(wk);
        return;
    }
    func_80096354_h6090(obj, D_1F800010_h6090 << 2);
    func_80096888_h6090(obj);
    func_80094140_h6090(obj);
    func_80094318_h6090(obj);
    D_800A1270_h6090 = D_800A126C_h6090 = D_800A123C_h6090;
    D_800A122C_h6090 = D_800A1224_h6090 = D_800A1240_h6090;
    func_8009789C_h6090(obj, 9, &vec);
    sv.vx = vec.vx;
    sv.vy = vec.vy;
    sv.vz = vec.vz;
    func_80021C38_h6090(&sv, 0);
    if (obj->h7E & 0x160) {
        func_80020E94_h6090(obj, D_800A1270_h6090, D_800A122C_h6090);
    } else {
        s16 f;
        s32 cnt = func_8009580C_h6090(obj->id);

        f = 0;

        for (a = 0; a < cnt; a++) {
            f |= (&obj->b37)[a * 4];
        }
        if (f & 0x60) {
            func_80020E94_h6090(obj, D_800A1270_h6090, D_800A122C_h6090);
        } else {
            func_80098BFC_h6090(obj, &D_800A1270_h6090);
        }
    }
    func_80097918_h6090(obj, obj->p1E4, obj->p1EC);
    func_80095928_h6090(obj, &n1);
    amp = wk->amp;
    v = D_800A123C_h6090;
    lim = (amp + amp / 2) * wk->t / wk->dur - (amp + amp / 2) + (obj->y >> 12) + amp / 2;
    k = wk->k;
    for (i = 0; i != n1; i++, v++) {
        d.vx = v->vx - D_801C6678_h6090.vx;
        d.vy = v->vy - D_801C6678_h6090.vy;
        d.vz = v->vz - D_801C6678_h6090.vz;
        Square0_h6090(&d, &sq);
        SquareRoot0_h6090(sq.vx + sq.vy + sq.vz);
        if (v->vy < lim) {
            a = (v->vy + amp + (obj->y >> 12)) * wk->dur / (amp + amp / 2);
            w = wk->t - a;
            c = wk->dur - a;
            w = (w << 10) / c;
            ang = w + 0x400;
            v->vx += d.vx * func_80025114_h6090(ang) / 4096;
            v->vy += d.vy * func_80025114_h6090(ang) / 4096 + func_80025114_h6090(w * 2 + 0x400) * k / 4096;
            v->vz += d.vz * func_80025114_h6090(ang) / 4096;
        }
    }
    SetRotMatrix_h6090(D_800A1274_h6090);
    SetTransMatrix_h6090(D_800A1274_h6090);
    func_8009CDDC_h6090(obj, D_8007EE0C_h6090);
    obj->h7E |= 1;
}
