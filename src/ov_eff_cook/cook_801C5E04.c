#include "effect.h"

typedef struct {
    s16 t, dur;
    s32 far, near;
    Actor *obj;
    s16 amp, k;
} Wk;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} FT4;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
} F4;
typedef struct {
    u8 t[3];
    u8 len;
    u32 code[2];
} Stp;

extern u8 D_801C68CC[];
extern SVECTOR D_801C6914;

void func_801C5ECC(u8 *arg0);
void func_801C5EF0(void);
void func_801C5FC0(void);
void func_801C5FC8(s32 arg0, EffectMsg *arg1);
void func_801C6040(Wk *wk);
void func_801C65D4(s32 arg0, EffectMsg *arg1);
void func_801C6610(s16 *a0);
void func_801C687C(void);

/* Effect entry point: dispatches setup, start/end hooks and script commands. */
s32 func_801C5E04(s32 mode, EffectMsg *arg1) {
    s32 ret;

    switch (mode) {
    case 0x101:
        func_801C65D4(mode, arg1);
        break;
    case 0x100:
        func_801C5FC8(mode, arg1);
        break;
    case 0:
        func_801C5EF0();
        break;
    case 1:
        func_801C5FC0();
        break;
    case 2:
        func_801C687C();
        ret = func_8002CEB4(2, arg1);
        break;
    default:
        ret = func_8002CEB4(mode, arg1);
        break;
    }
    return ret;
}

void func_801C5ECC(u8 *arg0) {
    s32 t;

    t = *(s16 *)(arg0 + 2);
    D_801C6914.vx = t;
    t = *(s16 *)(arg0 + 6);
    D_801C6914.vy = t;
    t = *(s16 *)(arg0 + 0xA);
    D_801C6914.vz = t;
}

void func_801C5EF0(void) {
    s32 i;
    u32 f;
    u16 *p;
    BattleChar *a;

    func_80029C68(D_801C68CC);
    func_8002E5B8();
    func_800B4058(1);
    func_800B417C();
    if (func_80041F0C(0x1A, 0x6E69616D) != 0) {
        i = 0;
        while ((a = func_8003099C(i)) != 0) {
            a->hC = 0x80;
            scriptStart(a->actor, 0x80, a->b1A);
            i++;
        }
    }
    f = (u32)func_801C5ECC;
    p = func_80030814(((ParticleGen *)func_80041F6C(func_80041F0C(10, 0x746F7073)))->script, 0x48);
    if (p != 0) {
        p[2] = f;
        p[3] = f >> 16;
    }
}

void func_801C5FC0(void) {
}

void func_801C5FC8(s32 arg0, EffectMsg *arg1)
{
  Wk *temp_v0;
  Actor *temp_v0_2;
  temp_v0 = func_8003C630(0x14, func_801C6040);
  temp_v0->t = 0;
  temp_v0->dur = (u16) (arg1->u[2]);
  temp_v0_2 = func_800309D0(0)->actor;
  temp_v0->obj = temp_v0_2;
  temp_v0->amp = (s16) (-((s16) (*((u16 *) ((u8 *)temp_v0_2 + 0x1C2)))));
  temp_v0->k = (u16) (arg1->u[4]);
}

void func_801C6040(Wk *wk) {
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
            d0.vx = v->vx - D_801C6914.vx;
            d0.vy = v->vy - D_801C6914.vy;
            d0.vz = v->vz - D_801C6914.vz;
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
        obj->pos.vx = D_801C6914.vx << 12;
        obj->pos.vy = D_801C6914.vy << 12;
        obj->pos.vz = D_801C6914.vz << 12;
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
    lim = (amp + amp / 2) * wk->t / wk->dur - (amp + amp / 2) - (obj->pos.vy >> 12) + amp / 2;
    k = wk->k;
    for (i = 0; i != n1; i++, v++) {
        d.vx = v->vx - D_801C6914.vx;
        d.vy = v->vy - D_801C6914.vy;
        d.vz = v->vz - D_801C6914.vz;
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

void func_801C65D4(s32 arg0, EffectMsg *arg1)
{
  *(u16 *)func_8003C630(4, func_801C6610) = arg1->u[2];
}

void func_801C6610(s16 *a0) {
    DISPENV env;
    RECT rc;
    FT4 *p;
    F4 *f;
    DR_MOVE *m;
    u32 *ot;
    s32 i;

    ot = D_8007EE0C;
    GetDispEnv(&env);
    a0[0] -= D_1F800010;
    if (a0[0] < 0) {
        func_80033F20(a0);
        return;
    }
    for (i = 4; i >= 0; i--) {
        p = (FT4 *)D_1F800014;
        D_1F800014 += sizeof(FT4);
        func_80011574(p);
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
        p->tpage = GetTPage(2, 2, 0x1C0, 0x100);
        AddPrim(ot, p);
        f = (F4 *)D_1F800014;
        D_1F800014 += sizeof(F4);
        func_80011554(f);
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
        AddPrim(ot, f);
        {
            Stp *s = (Stp *)D_1F800014;
            D_1F800014 += sizeof(Stp);
            s->len = 2;
            s->code[0] = 0xE6000000;
            s->code[1] = 0;
            AddPrim(ot, s);
        }
        rc = env.disp;
        rc.w = 64;
        rc.x += i * 64;
        m = (DR_MOVE *)D_1F800014;
        D_1F800014 += 0x18;
        SetDrawMove(m, &rc, 0x1C0, 0x100);
        AddPrim(ot, m);
        {
            Stp *s = (Stp *)D_1F800014;
            D_1F800014 += sizeof(Stp);
            s->len = 2;
            s->code[0] = 0xE6000001;
            s->code[1] = 0;
            AddPrim(ot, s);
        }
    }
}

void func_801C687C(void) {
    func_80029C94(D_801C68CC);
    func_800B409C();
}
