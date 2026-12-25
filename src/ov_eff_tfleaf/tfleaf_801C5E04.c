#include "effect.h"

typedef struct {
    s16 x0, x2;
    u8 pad4[0x8];
    s32 xC;
    s16 x10, x12;
} S5FE0;
typedef struct {
    s16 t, dur;
    s32 far, near;
    Actor *obj;
    s16 amp, k;
} Wk;

extern Resource *D_801C6644;
extern u8 D_801C6648[];
extern SVECTOR D_801C6678;

void func_801C5EF4(void);
void func_801C5F84(void);
void func_801C5FD8(void);
void func_801C5FE0(s32 a0, EffectMsg *a1);
void func_801C6090(Wk *wk);

/* Effect message handler. */
s32 func_801C5E04(s32 mode, EffectMsg *a) {
    s32 ret;

    switch (mode) {
    case 0x6A:
        if (D_801C6644 != 0) {
            func_80041C0C(D_801C6644);
            func_8003D504(D_801C6644);
            D_801C6644 = 0;
        }
        ret = func_8002CEB4(0x6A, a);
        break;
    case 0x100:
        func_801C5FE0(mode, a);
        break;
    case 0:
        func_801C5EF4();
        break;
    case 1:
        func_801C5FD8();
        break;
    case 2:
        func_801C5F84();
        ret = func_8002CEB4(2, a);
        break;
    default:
        ret = func_8002CEB4(mode, a);
        break;
    }
    return ret;
}

void func_801C5EF4(void) {
    Resource *temp_v0;
    Resource *temp_v0_2;

    func_80029C68(D_801C6648);
    func_8002E5B8();
    temp_v0 = func_80041F0C(0x25, 0x65726874);
    if (temp_v0 != 0) {
        temp_v0_2 = func_80033974(func_80041F6C(temp_v0), 0);
        D_801C6644 = temp_v0_2;
        func_80041AEC(temp_v0_2);
        func_80042004(D_801C6644);
        func_80041FD4(D_801C6644);
        func_80042214(D_801C6644);
    }
}

void func_801C5F84(void) {
    func_80029C94(D_801C6648);
    if (D_801C6644 != 0) {
        func_80041C0C(D_801C6644);
        func_8003D504(D_801C6644);
        D_801C6644 = 0;
    }
}

void func_801C5FD8(void) {
}

void func_801C5FE0(s32 a0, EffectMsg *a1) {
    Resource *r = func_8004227C(0x14, 0, D_8006AF4C->flags & 0x3F);
    S5FE0 *p = func_8003C630(0x14, func_801C6090);
    p->x0 = 0;
    p->x2 = a1->h[2];
    p->xC = (s32)func_80041F6C(r);
    p->x10 = a1->h[4];
    p->x12 = a1->h[5];
    r = func_80041F0C(0xA, 0x32666C77);
    func_8003B8C8(r);
    func_8002A228(0x70617274);
}

void func_801C6090(Wk *wk) {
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
            d0.vx = v->vx - D_801C6678.vx;
            d0.vy = v->vy - D_801C6678.vy;
            d0.vz = v->vz - D_801C6678.vz;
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
        obj->pos.vx = D_801C6678.vx << 12;
        obj->pos.vy = D_801C6678.vy << 12;
        obj->pos.vz = D_801C6678.vz << 12;
        func_80033F20(wk);
        return;
    }
    actorSetMotionSpeed(obj, D_1F800010 << 2);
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
        d.vx = v->vx - D_801C6678.vx;
        d.vy = v->vy - D_801C6678.vy;
        d.vz = v->vz - D_801C6678.vz;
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
