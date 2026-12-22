#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b0_b712(s32, u8 *) asm("func_8002CEB4");
void func_801C5EB0_b0_b712(void) asm("func_801C5EB0");
void func_801C5F98_b0_1C5F40_b712(void) asm("func_801C5F40");
void func_801C6248_b0_1C6644_b712(void) asm("func_801C6644");
void func_801C5FA0_b0_1C5F48_b712(s32, u8 *) asm("func_801C5F48");
/* Effect entry: mode 0/1/2 run hooks, 0x100 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x100 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, u8 *arg1) {
    s32 ret;

    switch (mode) {
    case 0x100:
        func_801C5FA0_b0_1C5F48_b712(mode, arg1);
        break;
    case 0:
        func_801C5EB0_b0_b712();
        break;
    case 1:
        func_801C5F98_b0_1C5F40_b712();
        break;
    case 2:
        func_801C6248_b0_1C6644_b712();
        ret = func_8002CEB4_b0_b712(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b0_b712(mode, arg1);
        break;
    }
    return ret;
}

s32 func_80029C68_b215(s32 *) asm("func_80029C68");
s32 func_8002E5B8_b215() asm("func_8002E5B8");
s32 func_80033974_b215(s32, s32) asm("func_80033974");
s32 func_80041AEC_b215(s32) asm("func_80041AEC");
s32 func_80041F0C_b215(s32, s32) asm("func_80041F0C");
s32 func_80041F6C_b215(s32) asm("func_80041F6C");
s32 func_80041FD4_b215(s32) asm("func_80041FD4");
s32 func_80042004_b215(s32) asm("func_80042004");
s32 func_80042214_b215(s32) asm("func_80042214");
extern s32 D_801C66B4_b215 asm("D_801C66B4");
extern s32 D_801C66B8_b215 asm("D_801C66B8");

void func_801C5EB0(void) {
    s32 temp_v0;
    s32 temp_v0_2;

    func_80029C68_b215(&D_801C66B8_b215);
    temp_v0 = func_80041F0C_b215(0x25, 0x706D6F63);
    if (temp_v0 != 0) {
        temp_v0_2 = func_80033974_b215(func_80041F6C_b215(temp_v0), 0);
        D_801C66B4_b215 = temp_v0_2;
        func_80041AEC_b215(temp_v0_2);
        func_80042004_b215(D_801C66B4_b215);
        func_80041FD4_b215(D_801C66B4_b215);
        func_80042214_b215(D_801C66B4_b215);
    }
    func_8002E5B8_b215();
}

void func_801C5F40(void) {
}

typedef union { s32 w[6]; s16 h[12]; u16 u[12]; u8 b[24]; } Ev_h5F48;
typedef struct { u16 h0, h2; s32 w4, w8, wC; u16 h10, h12; } Tk_h5F48;
typedef struct { s32 w0, w4, w8; } El_h5F48;
extern El_h5F48 *D_8006AF4C_h5F48 asm("D_8006AF4C");
extern El_h5F48 *func_8004227C_h5F48(s32, s32, s32) asm("func_8004227C");
extern Tk_h5F48 *func_8003C630_h5F48(s32, void *) asm("func_8003C630");
extern void func_801C60B0_h5F48() asm("func_801C60B0");
extern s32 func_80041F6C_h5F48(El_h5F48 *) asm("func_80041F6C");
extern El_h5F48 *func_800422E8_h5F48(El_h5F48 *, s32, s32, s32) asm("func_800422E8");
extern void func_8003B8C8_h5F48(El_h5F48 *) asm("func_8003B8C8");
extern void func_8003BEC4_h5F48(s32, s32) asm("func_8003BEC4");
extern void func_80029F58_h5F48(El_h5F48 *) asm("func_80029F58");
extern void func_80032C5C_h5F48(El_h5F48 *) asm("func_80032C5C");
extern void func_8002A228_h5F48(s32) asm("func_8002A228");
void func_801C5F48(s32 mode, Ev_h5F48 *a) {
    s32 n = D_8006AF4C_h5F48->w8 & 0x3F;
    El_h5F48 *e = func_8004227C_h5F48(0x14, 0, n);
    Tk_h5F48 *t = func_8003C630_h5F48(0x14, func_801C60B0_h5F48);

    t->h0 = 0;
    t->h2 = a->u[2];
    t->wC = func_80041F6C_h5F48(e);
    t->h10 = a->u[4];
    t->h12 = a->u[5];
    e = 0;
    while ((e = func_800422E8_h5F48(e, 0xA, 0, n)) != 0) {
        func_8003B8C8_h5F48(e);
        func_8003BEC4_h5F48(func_80041F6C_h5F48(e), 1);
    }
    e = 0;
    while ((e = func_800422E8_h5F48(e, 0x10, 0, n)) != 0) {
        if (e->w4 != 0x6E69616D) {
            func_80029F58_h5F48(e);
        }
    }
    e = 0;
    while ((e = func_800422E8_h5F48(e, 0xC, 0, n)) != 0) {
        func_80032C5C_h5F48(e);
    }
    func_8002A228_h5F48(0x70617274);
}

typedef struct { s16 vx, vy, vz, pad; } SV_h60B0;
typedef struct { s32 vx, vy, vz, pad; } VV_h60B0;
typedef struct { s32 id; u8 p4[0x33]; u8 b37; u8 p38[0x7E - 0x38]; u16 h7E; s32 p80; s32 x, y, z; u8 p90[0x1E4 - 0x90]; u8 p1E4[8]; u8 p1EC[8]; } Obj_h60B0;
typedef struct { s16 t, dur; s32 far, near; Obj_h60B0 *obj; s16 amp, k; } Wk_h60B0;
extern SV_h60B0 D_801C66E8_h60B0 asm("D_801C66E8");
extern s16 D_1F800010_h60B0 asm("D_1F800010");
extern SV_h60B0 *D_800A123C_h60B0 asm("D_800A123C");
extern SV_h60B0 *D_800A126C_h60B0 asm("D_800A126C");
extern SV_h60B0 *D_800A1270_h60B0 asm("D_800A1270");
extern SV_h60B0 *D_800A1240_h60B0 asm("D_800A1240");
extern SV_h60B0 *D_800A1224_h60B0 asm("D_800A1224");
extern SV_h60B0 *D_800A122C_h60B0 asm("D_800A122C");
extern void *D_800A1274_h60B0 asm("D_800A1274");
extern void *D_8007EE0C_h60B0 asm("D_8007EE0C");
void func_80094140_h60B0() asm("func_80094140");
void func_80094318_h60B0() asm("func_80094318");
void func_80095928_h60B0() asm("func_80095928");
void Square0_h60B0() asm("Square0");
void func_80033F20_h60B0() asm("func_80033F20");
void func_80096888_h60B0() asm("func_80096888");
void func_8009789C_h60B0() asm("func_8009789C");
void func_80021C38_h60B0() asm("func_80021C38");
void func_80020E94_h60B0() asm("func_80020E94");
void func_80098BFC_h60B0() asm("func_80098BFC");
void func_80097918_h60B0() asm("func_80097918");
void SetRotMatrix_h60B0() asm("SetRotMatrix");
void SetTransMatrix_h60B0() asm("SetTransMatrix");
void func_8009CDDC_h60B0() asm("func_8009CDDC");
void func_80096354_h60B0(Obj_h60B0 *, s16) asm("func_80096354");
s32 SquareRoot0_h60B0(s32) asm("SquareRoot0");
s32 func_8009580C_h60B0(s32) asm("func_8009580C");
s32 func_80025114_h60B0(s32) asm("func_80025114");
void func_801C60B0(Wk_h60B0 *wk) {
    VV_h60B0 sq0, d0, vec;
    SV_h60B0 sv;
    VV_h60B0 sq, d;
    s32 n0, n1, lim, k;
    Obj_h60B0 *obj = wk->obj;
    SV_h60B0 *v;
    s32 i, r, amp, a, w, ang, half, c;

    if (wk->t == 0) {
        s32 min = 0x7FFF;
        s32 max = 0;
        s32 i;
        SV_h60B0 *v;

        func_80094140_h60B0(obj);
        func_80094318_h60B0(obj);
        D_800A1270_h60B0 = D_800A126C_h60B0 = D_800A123C_h60B0;
        D_800A122C_h60B0 = D_800A1224_h60B0 = D_800A1240_h60B0;
        func_80095928_h60B0(obj, &n0);
        v = D_800A123C_h60B0;
        for (i = 0; i != n0; i++, v++) {
            d0.vx = v->vx - D_801C66E8_h60B0.vx;
            d0.vy = v->vy - D_801C66E8_h60B0.vy;
            d0.vz = v->vz - D_801C66E8_h60B0.vz;
            Square0_h60B0(&d0, &sq0);
            r = SquareRoot0_h60B0(sq0.vx + sq0.vy + sq0.vz);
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
    wk->t += D_1F800010_h60B0;
    if (wk->t > wk->dur) {
        obj->x = D_801C66E8_h60B0.vx << 12;
        obj->y = D_801C66E8_h60B0.vy << 12;
        obj->z = D_801C66E8_h60B0.vz << 12;
        func_80033F20_h60B0(wk);
        return;
    }
    func_80096354_h60B0(obj, D_1F800010_h60B0 << 5);
    func_80096888_h60B0(obj);
    func_80094140_h60B0(obj);
    func_80094318_h60B0(obj);
    D_800A1270_h60B0 = D_800A126C_h60B0 = D_800A123C_h60B0;
    D_800A122C_h60B0 = D_800A1224_h60B0 = D_800A1240_h60B0;
    func_8009789C_h60B0(obj, 9, &vec);
    sv.vx = vec.vx;
    sv.vy = vec.vy;
    sv.vz = vec.vz;
    func_80021C38_h60B0(&sv, 0);
    if (obj->h7E & 0x160) {
        func_80020E94_h60B0(obj, D_800A1270_h60B0, D_800A122C_h60B0);
    } else {
        s16 f;
        s32 cnt = func_8009580C_h60B0(obj->id);

        f = 0;

        for (a = 0; a < cnt; a++) {
            f |= (&obj->b37)[a * 4];
        }
        if (f & 0x60) {
            func_80020E94_h60B0(obj, D_800A1270_h60B0, D_800A122C_h60B0);
        } else {
            func_80098BFC_h60B0(obj, &D_800A1270_h60B0);
        }
    }
    func_80097918_h60B0(obj, obj->p1E4, obj->p1EC);
    func_80095928_h60B0(obj, &n1);
    amp = wk->amp;
    v = D_800A123C_h60B0;
    lim = (amp + amp / 2) * wk->t / wk->dur - (amp + amp / 2) + (obj->y >> 12) + amp / 2;
    k = wk->k;
    for (i = 0; i != n1; i++, v++) {
        d.vx = v->vx - D_801C66E8_h60B0.vx;
        d.vy = v->vy - D_801C66E8_h60B0.vy;
        d.vz = v->vz - D_801C66E8_h60B0.vz;
        Square0_h60B0(&d, &sq);
        SquareRoot0_h60B0(sq.vx + sq.vy + sq.vz);
        if (v->vy < lim) {
            a = (v->vy + amp + (obj->y >> 12)) * wk->dur / (amp + amp / 2);
            w = wk->t - a;
            c = wk->dur - a;
            w = (w << 10) / c;
            ang = w + 0x400;
            v->vx += d.vx * func_80025114_h60B0(ang) / 4096;
            v->vy += d.vy * func_80025114_h60B0(ang) / 4096 + func_80025114_h60B0(w * 2 + 0x400) * k / 4096;
            v->vz += d.vz * func_80025114_h60B0(ang) / 4096;
        }
    }
    SetRotMatrix_h60B0(D_800A1274_h60B0);
    SetTransMatrix_h60B0(D_800A1274_h60B0);
    func_8009CDDC_h60B0(obj, D_8007EE0C_h60B0);
    obj->h7E |= 1;
}

s32 func_80029C94_b216(s32 *) asm("func_80029C94");
s32 func_8003D504_b216(s32) asm("func_8003D504");
s32 func_80041C0C_b216(s32) asm("func_80041C0C");
extern s32 D_801C66B4_b216 asm("D_801C66B4");
extern s32 D_801C66B8_b216 asm("D_801C66B8");

void func_801C6644(void) {
    if (D_801C66B4_b216 != 0) {
        func_80041C0C_b216(D_801C66B4_b216);
        func_8003D504_b216(D_801C66B4_b216);
        D_801C66B4_b216 = 0;
    }
    func_80029C94_b216(&D_801C66B8_b216);
}
