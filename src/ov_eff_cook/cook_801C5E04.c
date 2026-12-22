#include "common.h"

extern void func_801C5FC8_h5E04() asm("func_801C5FC8");
extern s32 func_8002CEB4_h5E04(s32, u8 *) asm("func_8002CEB4");
extern void func_801C65D4_h5E04() asm("func_801C65D4");
extern void func_801C5EF0_h5E04() asm("func_801C5EF0");
extern void func_801C5FC0_h5E04() asm("func_801C5FC0");
extern void func_801C687C_h5E04() asm("func_801C687C");
/* Effect entry point: dispatches setup, start/end hooks and script commands. */
s32 func_801C5E04(s32 mode, u8 *arg1) {
    s32 ret;

    switch (mode) {
    case 0x101:
        func_801C65D4_h5E04(mode, arg1);
        break;
    case 0x100:
        func_801C5FC8_h5E04(mode, arg1);
        break;
    case 0:
        func_801C5EF0_h5E04();
        break;
    case 1:
        func_801C5FC0_h5E04();
        break;
    case 2:
        func_801C687C_h5E04();
        ret = func_8002CEB4_h5E04(2, arg1);
        break;
    default:
        ret = func_8002CEB4_h5E04(mode, arg1);
        break;
    }
    return ret;
}

/* twin of func_801C5ECC */
extern s16 D_801C6914_b3_b2[] asm("D_801C6914");
void func_801C5ECC(u8 *arg0) {
    s32 t;

    t = *(s16 *)(arg0 + 2);
    D_801C6914_b3_b2[0] = t;
    t = *(s16 *)(arg0 + 6);
    D_801C6914_b3_b2[1] = t;
    t = *(s16 *)(arg0 + 0xA);
    D_801C6914_b3_b2[2] = t;
}

typedef struct { u8 p[0x14]; void *w14; } Ow_h5EF0;
typedef struct { s32 *m; u8 p[8]; s16 hC; u8 p2[0xC]; u8 b1A; } Ac_h5EF0;
extern char D_801C68CC_h5EF0[] asm("D_801C68CC");
extern void func_80029C68_h5EF0(char *) asm("func_80029C68");
extern void func_8002E5B8_h5EF0() asm("func_8002E5B8");
extern s32 func_80041F0C_h5EF0(s32, u32) asm("func_80041F0C");
extern Ow_h5EF0 *func_80041F6C_h5EF0(s32) asm("func_80041F6C");
extern u16 *func_80030814_h5EF0(void *, s32) asm("func_80030814");
extern void func_801C5ECC_h5EF0() asm("func_801C5ECC");
extern void func_800B4058_h5EF0(s32) asm("func_800B4058");
extern void func_800B417C_h5EF0() asm("func_800B417C");
extern Ac_h5EF0 *func_8003099C_h5EF0(s32) asm("func_8003099C");
extern void func_8009B0D8_h5EF0(s32 *, s32, s32) asm("func_8009B0D8");
void func_801C5EF0(void) {
    s32 i;
    u32 f;
    u16 *p;
    Ac_h5EF0 *a;

    func_80029C68_h5EF0(D_801C68CC_h5EF0);
    func_8002E5B8_h5EF0();
    func_800B4058_h5EF0(1);
    func_800B417C_h5EF0();
    if (func_80041F0C_h5EF0(0x1A, 0x6E69616D) != 0) {
        i = 0;
        while ((a = func_8003099C_h5EF0(i)) != 0) {
            a->hC = 0x80;
            func_8009B0D8_h5EF0(a->m, 0x80, a->b1A);
            i++;
        }
    }
    f = (u32)func_801C5ECC_h5EF0;
    p = func_80030814_h5EF0(func_80041F6C_h5EF0(func_80041F0C_h5EF0(10, 0x746F7073))->w14, 0x48);
    if (p != 0) {
        p[2] = f;
        p[3] = f >> 16;
    }
}

void func_801C5FC0(void) {
}

/* twin of func_801C5FC8 */
u8 **func_800309D0_b8_b14(s32) asm("func_800309D0");
u8 *func_8003C630_b8_b14(s32, s32 *) asm("func_8003C630");
void func_801C6040_b8_b14() asm("func_801C6040");
void func_801C5FC8(s32 arg0, u8 *arg1)
{
  u8 *temp_v0;
  u8 *temp_v0_2;
  temp_v0 = func_8003C630_b8_b14(0x14, func_801C6040_b8_b14);
  *((s16 *) temp_v0) = 0;
  *((u16 *) (temp_v0 + 2)) = (u16) (*((u16 *) (arg1 + 4)));
  temp_v0_2 = *func_800309D0_b8_b14(0);
  *((u8 **) (temp_v0 + 0xC)) = temp_v0_2;
  *((s16 *) (temp_v0 + 0x10)) = (s16) (-((s16) (*((u16 *) (temp_v0_2 + 0x1C2)))));
  *((u16 *) (temp_v0 + 0x12)) = (u16) (*((u16 *) (arg1 + 8)));
}

typedef struct { s16 vx, vy, vz, pad; } SV_h6040;
typedef struct { s32 vx, vy, vz, pad; } VV_h6040;
typedef struct { s32 id; u8 p4[0x33]; u8 b37; u8 p38[0x7E - 0x38]; u16 h7E; s32 p80; s32 x, y, z; u8 p90[0x1E4 - 0x90]; u8 p1E4[8]; u8 p1EC[8]; } Obj_h6040;
typedef struct { s16 t, dur; s32 far, near; Obj_h6040 *obj; s16 amp, k; } Wk_h6040;
extern SV_h6040 D_801C6914_h6040 asm("D_801C6914");
extern s16 D_1F800010_h6040 asm("D_1F800010");
extern SV_h6040 *D_800A123C_h6040 asm("D_800A123C");
extern SV_h6040 *D_800A126C_h6040 asm("D_800A126C");
extern SV_h6040 *D_800A1270_h6040 asm("D_800A1270");
extern SV_h6040 *D_800A1240_h6040 asm("D_800A1240");
extern SV_h6040 *D_800A1224_h6040 asm("D_800A1224");
extern SV_h6040 *D_800A122C_h6040 asm("D_800A122C");
extern void *D_800A1274_h6040 asm("D_800A1274");
extern void *D_8007EE0C_h6040 asm("D_8007EE0C");
void func_80094140_h6040() asm("func_80094140");
void func_80094318_h6040() asm("func_80094318");
void func_80095928_h6040() asm("func_80095928");
void Square0_h6040() asm("Square0");
void func_80033F20_h6040() asm("func_80033F20");
void func_80096888_h6040() asm("func_80096888");
void func_8009789C_h6040() asm("func_8009789C");
void func_80021C38_h6040() asm("func_80021C38");
void func_80020E94_h6040() asm("func_80020E94");
void func_80098BFC_h6040() asm("func_80098BFC");
void func_80097918_h6040() asm("func_80097918");
void SetRotMatrix_h6040() asm("SetRotMatrix");
void SetTransMatrix_h6040() asm("SetTransMatrix");
void func_8009CDDC_h6040() asm("func_8009CDDC");
void func_80096354_h6040(Obj_h6040 *, s16) asm("func_80096354");
s32 SquareRoot0_h6040(s32) asm("SquareRoot0");
s32 func_8009580C_h6040(s32) asm("func_8009580C");
s32 func_80025114_h6040(s32) asm("func_80025114");
void func_801C6040(Wk_h6040 *wk) {
    VV_h6040 sq0, d0, vec;
    SV_h6040 sv;
    VV_h6040 sq, d;
    s32 n0, n1, lim, k;
    Obj_h6040 *obj = wk->obj;
    SV_h6040 *v;
    s32 i, r, amp, a, w, ang, half, c;

    if (wk->t == 0) {
        s32 min = 0x7FFF;
        s32 max = 0;
        s32 i;
        SV_h6040 *v;

        func_80094140_h6040(obj);
        func_80094318_h6040(obj);
        D_800A1270_h6040 = D_800A126C_h6040 = D_800A123C_h6040;
        D_800A122C_h6040 = D_800A1224_h6040 = D_800A1240_h6040;
        func_80095928_h6040(obj, &n0);
        v = D_800A123C_h6040;
        for (i = 0; i != n0; i++, v++) {
            d0.vx = v->vx - D_801C6914_h6040.vx;
            d0.vy = v->vy - D_801C6914_h6040.vy;
            d0.vz = v->vz - D_801C6914_h6040.vz;
            Square0_h6040(&d0, &sq0);
            r = SquareRoot0_h6040(sq0.vx + sq0.vy + sq0.vz);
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
    wk->t += D_1F800010_h6040;
    if (wk->t > wk->dur) {
        obj->x = D_801C6914_h6040.vx << 12;
        obj->y = D_801C6914_h6040.vy << 12;
        obj->z = D_801C6914_h6040.vz << 12;
        func_80033F20_h6040(wk);
        return;
    }
    func_80096354_h6040(obj, D_1F800010_h6040 << 6);
    func_80096888_h6040(obj);
    func_80094140_h6040(obj);
    func_80094318_h6040(obj);
    D_800A1270_h6040 = D_800A126C_h6040 = D_800A123C_h6040;
    D_800A122C_h6040 = D_800A1224_h6040 = D_800A1240_h6040;
    func_8009789C_h6040(obj, 9, &vec);
    sv.vx = vec.vx;
    sv.vy = vec.vy;
    sv.vz = vec.vz;
    func_80021C38_h6040(&sv, 0);
    if (obj->h7E & 0x160) {
        func_80020E94_h6040(obj, D_800A1270_h6040, D_800A122C_h6040);
    } else {
        s16 f;
        s32 cnt = func_8009580C_h6040(obj->id);

        f = 0;

        for (a = 0; a < cnt; a++) {
            f |= (&obj->b37)[a * 4];
        }
        if (f & 0x60) {
            func_80020E94_h6040(obj, D_800A1270_h6040, D_800A122C_h6040);
        } else {
            func_80098BFC_h6040(obj, &D_800A1270_h6040);
        }
    }
    func_80097918_h6040(obj, obj->p1E4, obj->p1EC);
    func_80095928_h6040(obj, &n1);
    amp = wk->amp;
    v = D_800A123C_h6040;
    lim = (amp + amp / 2) * wk->t / wk->dur - (amp + amp / 2) - (obj->y >> 12) + amp / 2;
    k = wk->k;
    for (i = 0; i != n1; i++, v++) {
        d.vx = v->vx - D_801C6914_h6040.vx;
        d.vy = v->vy - D_801C6914_h6040.vy;
        d.vz = v->vz - D_801C6914_h6040.vz;
        Square0_h6040(&d, &sq);
        SquareRoot0_h6040(sq.vx + sq.vy + sq.vz);
        if (v->vy < lim) {
            a = (v->vy + amp + (obj->y >> 12)) * wk->dur / (amp + amp / 2);
            w = wk->t - a;
            c = wk->dur - a;
            w = (w << 10) / c;
            ang = w + 0x400;
            v->vx += d.vx * func_80025114_h6040(ang) / 4096;
            v->vy += d.vy * func_80025114_h6040(ang) / 4096 + func_80025114_h6040(w * 2 + 0x400) * k / 4096;
            v->vz += d.vz * func_80025114_h6040(ang) / 4096;
        }
    }
    SetRotMatrix_h6040(D_800A1274_h6040);
    SetTransMatrix_h6040(D_800A1274_h6040);
    func_8009CDDC_h6040(obj, D_8007EE0C_h6040);
    obj->h7E |= 1;
}

/* twin of func_801C65D4 */
u16 *func_8003C630_b13_b23(s32, s32 *) asm("func_8003C630");
void func_801C6610_b13_b23() asm("func_801C6610");
void func_801C65D4(s32 arg0, u8 *arg1)
{
  *func_8003C630_b13_b23(4, func_801C6610_b13_b23) = *((u16 *) (arg1 + 4));
}

typedef struct { s16 x, y, w, h; } Rect_h5FDC_h6610;
typedef struct { Rect_h5FDC_h6610 disp, screen; u8 isinter, isrgb24, pad0, pad1; } DispEnv_h5FDC_h6610;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; s16 x1, y1; u8 u1, v1; u16 tpage; s16 x2, y2; u8 u2, v2; u16 pad1; s16 x3, y3; u8 u3, v3; u16 pad2; } FT4_h5FDC_h6610;
typedef struct { u32 tag; u8 r0, g0, b0, code; s16 x0, y0, x1, y1, x2, y2, x3, y3; } F4_h5FDC_h6610;
typedef struct { u8 t[3]; u8 len; u32 code[2]; } Stp_h5FDC_h6610;
extern s32 D_8007EE0C_h6610 asm("D_8007EE0C");
extern u16 D_1F800010_h6610 asm("D_1F800010");
extern u8 *D_1F800014_h6610 asm("D_1F800014");
void GetDispEnv_h5FDC_h6610(DispEnv_h5FDC_h6610 *) asm("GetDispEnv");
void func_80033F20_h6610(s16 *) asm("func_80033F20");
void func_80011574_h6610(void *) asm("func_80011574");
void func_80011554_h6610(void *) asm("func_80011554");
s32 GetTPage_h5FDC_h6610(s32, s32, s32, s32) asm("GetTPage");
void AddPrim_h5FDC_h6610(s32, void *) asm("AddPrim");
void SetDrawMove_h5FDC_h6610(void *, Rect_h5FDC_h6610 *, s32, s32) asm("SetDrawMove");
void func_801C6610(s16 *a0) {
    DispEnv_h5FDC_h6610 env;
    Rect_h5FDC_h6610 rc;
    FT4_h5FDC_h6610 *p;
    F4_h5FDC_h6610 *f;
    void *m;
    s32 ot;
    s32 i;

    ot = D_8007EE0C_h6610;
    GetDispEnv_h5FDC_h6610(&env);
    a0[0] -= D_1F800010_h6610;
    if (a0[0] < 0) {
        func_80033F20_h6610(a0);
        return;
    }
    for (i = 4; i >= 0; i--) {
        p = (FT4_h5FDC_h6610 *)D_1F800014_h6610;
        D_1F800014_h6610 += sizeof(FT4_h5FDC_h6610);
        func_80011574_h6610(p);
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->code |= 2;
        p->u0 = 0;
        p->v0 = 0;
        p->u1 = 64;
        p->v1 = 0;
        p->u2 = 0;
        p->v2 = env.disp.h;
        p->u3 = 64;
        p->v3 = env.disp.h;
        p->x0 = i * 64;
        p->y0 = 0;
        p->x1 = i * 64 + 64;
        p->y1 = 0;
        p->x2 = i * 64;
        p->y2 = env.disp.h;
        p->x3 = i * 64 + 64;
        p->y3 = env.disp.h;
        p->tpage = GetTPage_h5FDC_h6610(2, 2, 0x1C0, 0x100);
        AddPrim_h5FDC_h6610(ot, p);
        f = (F4_h5FDC_h6610 *)D_1F800014_h6610;
        D_1F800014_h6610 += sizeof(F4_h5FDC_h6610);
        func_80011554_h6610(f);
        f->r0 = 0xFF;
        f->g0 = 0xFF;
        f->b0 = 0xFF;
        f->x0 = i * 64;
        f->y0 = 0;
        f->x1 = i * 64 + 64;
        f->y1 = 0;
        f->x2 = i * 64;
        f->y2 = env.disp.h;
        f->x3 = i * 64 + 64;
        f->y3 = env.disp.h;
        AddPrim_h5FDC_h6610(ot, f);
        {
            Stp_h5FDC_h6610 *s = (Stp_h5FDC_h6610 *)D_1F800014_h6610;
            D_1F800014_h6610 += sizeof(Stp_h5FDC_h6610);
            s->len = 2;
            s->code[0] = 0xE6000000;
            s->code[1] = 0;
            AddPrim_h5FDC_h6610(ot, s);
        }
        rc = env.disp;
        rc.w = 64;
        rc.x += i * 64;
        m = D_1F800014_h6610;
        D_1F800014_h6610 += 0x18;
        SetDrawMove_h5FDC_h6610(m, &rc, 0x1C0, 0x100);
        AddPrim_h5FDC_h6610(ot, m);
        {
            Stp_h5FDC_h6610 *s = (Stp_h5FDC_h6610 *)D_1F800014_h6610;
            D_1F800014_h6610 += sizeof(Stp_h5FDC_h6610);
            s->len = 2;
            s->code[0] = 0xE6000001;
            s->code[1] = 0;
            AddPrim_h5FDC_h6610(ot, s);
        }
    }
}

s32 func_80029C94_b106(s32 *) asm("func_80029C94");
s32 func_800B409C_b106() asm("func_800B409C");
extern s32 D_801C68CC_b106 asm("D_801C68CC");

void func_801C687C(void) {
    func_80029C94_b106(&D_801C68CC_b106);
    func_800B409C_b106();
}
