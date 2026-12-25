#include "effect.h"

typedef struct {
    s16 t, dur;
    s32 far, near;
    Actor *obj;
    s16 amp, k;
} Wk;

extern Resource *D_801C68C4;
extern s32 D_801C68C8;
extern s32 D_801C68CC;
extern u8 D_801C68D0[];
extern SVECTOR D_801C6900;
extern BattleChar D_801C6910[];
extern BattleChar D_801C6C10[];
extern BattleChar *(*D_801C6F10)(s32);
extern BattleChar *(*D_801C6F14)(s32);

BattleChar *func_801C5EB0(s32 index);
BattleChar *func_801C5F1C(s32 index);
void func_801C5F88(void);
void func_801C61FC(void);
void func_801C6204(s32 arg0, EffectMsg *arg1);
void func_801C629C(Wk *wk);
void func_801C6830(void);

/* Effect entry: mode 0/1/2 run hooks, 0x100 runs the effect, anything else goes to the default
 * handler. Modes 0, 1 and 0x100 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case 0x100:
        func_801C6204(mode, arg1);
        break;
    case 0:
        func_801C5F88();
        break;
    case 1:
        func_801C61FC();
        break;
    case 2:
        func_801C6830();
        ret = func_8002CEB4(2, arg1);
        break;
    default:
        ret = func_8002CEB4(mode, arg1);
        break;
    }
    return ret;
}

BattleChar *func_801C5EB0(s32 index) {
    D_8006B479 = 1;
    if (index < 0) {
        return func_800A9E48();
    }
    if (index >= D_801C68C8) {
        return 0;
    }
    return &D_801C6910[index];
}

BattleChar *func_801C5F1C(s32 index) {
    D_8006B479 = 1;
    if (index < 0) {
        return func_800A9E24();
    }
    if (index >= D_801C68CC) {
        return 0;
    }
    return &D_801C6C10[index];
}

void func_801C5F88(void) {
    SVECTOR p;
    s32 un[6];
    VECTOR d, sq;
    MATRIX e;
    s32 best, i, n;
    Resource *h;
    BattleChar *o, *near;

    best = 0x7FFF;
    func_80031AC0(&e, 0x19, 0);
    D_801C68CC = 0;
    p.vx = e.t[0];
    p.vy = e.t[1];
    p.vz = e.t[2];
    D_801C6F14 = D_8006B1F8;
    D_801C6F10 = D_8006B1FC;
    while (func_800309D0(D_801C68CC) != 0) {
        D_801C6C10[D_801C68CC] = *func_800309D0(D_801C68CC);
        D_801C68CC++;
    }
    i = 0;
    while ((o = func_80030934(i++)) != 0) {
        d.vx = p.vx - o->pos.vx;
        d.vy = p.vy - o->pos.vy;
        d.vz = p.vz - o->pos.vz;
        Square0(&d, &sq);
        n = SquareRoot0(sq.vx + sq.vy + sq.vz);
        if (n < best) {
            best = n;
            near = o;
        }
    }
    D_801C68C8 = 1;
    D_801C6910[0] = *near;
    func_800308F8(func_801C5F1C);
    func_80030904(func_801C5EB0);
    h = func_80041F0C(0x25, 0x706D6F63);
    if (h != 0) {
        D_801C68C4 = func_80033974(func_80041F6C(h), 0);
        func_80041AEC(D_801C68C4);
        func_80042004(D_801C68C4);
        func_80041FD4(D_801C68C4);
        func_80042214(D_801C68C4);
    }
    func_80029C68(D_801C68D0);
    func_8002E5B8();
}

void func_801C61FC(void) {
}

void func_801C6204(s32 arg0, EffectMsg *arg1)
{
  Resource *temp_s1;
  Wk *temp_v0;
  temp_s1 = func_8004227C(0x14, 0, (D_8006AF4C->flags) & 0x3F);
  temp_v0 = func_8003C630(0x14, func_801C629C);
  temp_v0->t = 0;
  temp_v0->dur = (u16) (arg1->u[2]);
  temp_v0->obj = func_80041F6C(temp_s1);
  temp_v0->amp = (u16) (arg1->u[4]);
  temp_v0->k = (u16) (arg1->u[5]);
  func_8002A228(0x70617274);
}

void func_801C629C(Wk *wk) {
    VECTOR sq0, d0, vec;
    SVECTOR sv;
    VECTOR sq, d;
    s32 n0, n1, lim, k;
    Actor *obj = wk->obj;
    SVECTOR *v;
    s32 i, r, amp, a, w, ang, half, c;

    if (wk->t == 0) {
        s32 min = 0x7FFF;
        s32 max = 0;
        s32 i;
        SVECTOR *v;

        actorBoneMatrices(obj);
        actorWorldMatrices(obj);
        D_800A1270 = D_800A126C = D_800A123C;
        D_800A122C = D_800A1224 = D_800A1240;
        actorCountVerts(obj, &n0);
        v = D_800A123C;
        for (i = 0; i != n0; i++, v++) {
            d0.vx = v->vx - D_801C6900.vx;
            d0.vy = v->vy - D_801C6900.vy;
            d0.vz = v->vz - D_801C6900.vz;
            Square0(&d0, &sq0);
            r = SquareRoot0(sq0.vx + sq0.vy + sq0.vz);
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
    wk->t += D_1F800010;
    if (wk->t > wk->dur) {
        obj->pos.vx = D_801C6900.vx << 12;
        obj->pos.vy = D_801C6900.vy << 12;
        obj->pos.vz = D_801C6900.vz << 12;
        func_80033F20(wk);
        return;
    }
    actorSetMotionSpeed(obj, D_1F800010 << 6);
    actorUpdateMotion(obj);
    actorBoneMatrices(obj);
    actorWorldMatrices(obj);
    D_800A1270 = D_800A126C = D_800A123C;
    D_800A122C = D_800A1224 = D_800A1240;
    actorGetPointPos(obj, 9, &vec);
    sv.vx = vec.vx;
    sv.vy = vec.vy;
    sv.vz = vec.vz;
    func_80021C38(&sv, 0);
    if (obj->flags & 0x160) {
        func_80020E94(obj, D_800A1270, D_800A122C);
    } else {
        s16 f;
        s32 cnt = actorFileCountMeshes(obj->model);

        f = 0;

        for (a = 0; a < cnt; a++) {
            f |= (&obj->colors[0].cd)[a * 4];
        }
        if (f & 0x60) {
            func_80020E94(obj, D_800A1270, D_800A122C);
        } else {
            actorTransformVerts(obj, &D_800A1270);
        }
    }
    actorGetBox(obj, &obj->min, &obj->max);
    actorCountVerts(obj, &n1);
    amp = wk->amp;
    v = D_800A123C;
    lim = (amp + amp / 2) * wk->t / wk->dur - (amp + amp / 2) + (obj->pos.vy >> 12) + amp / 2;
    k = wk->k;
    for (i = 0; i != n1; i++, v++) {
        d.vx = v->vx - D_801C6900.vx;
        d.vy = v->vy - D_801C6900.vy;
        d.vz = v->vz - D_801C6900.vz;
        Square0(&d, &sq);
        SquareRoot0(sq.vx + sq.vy + sq.vz);
        if (v->vy < lim) {
            a = (v->vy + amp + (obj->pos.vy >> 12)) * wk->dur / (amp + amp / 2);
            w = wk->t - a;
            c = wk->dur - a;
            w = (w << 10) / c;
            ang = w + 0x400;
            v->vx += d.vx * func_80025114(ang) / 4096;
            v->vy += d.vy * func_80025114(ang) / 4096 + func_80025114(w * 2 + 0x400) * k / 4096;
            v->vz += d.vz * func_80025114(ang) / 4096;
        }
    }
    SetRotMatrix(D_800A1274);
    SetTransMatrix(D_800A1274);
    actorDrawMeshes(obj, D_8007EE0C);
    obj->flags |= 1;
}

void func_801C6830(void) {
    func_80029C94(D_801C68D0);
    if (D_801C68C4 != 0) {
        func_80041C0C(D_801C68C4);
        func_8003D504(D_801C68C4);
        D_801C68C4 = 0;
    }
    func_800308F8(D_801C6F14);
    func_80030904(D_801C6F10);
}
