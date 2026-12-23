#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b3_b710(s32, s32) asm("func_8002CEB4");
void func_801C6534_b3_1C6144_b710(void) asm("func_801C6144");
void func_801C7A54_b3_1C7608_b710(void) asm("func_801C7608");
void func_801C7CF8_b3_1C7828_b710(void) asm("func_801C7828");
void func_801C5ECC_b3_b710(s32) asm("func_801C5ECC");
void func_801C6000_b3_1C6004_b710(s32) asm("func_801C6004");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181 run the effects, anything else goes to the
 * default handler. Modes 0, 1, 0x180 and 0x181 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0x180:
        func_801C5ECC_b3_b710(arg1);
        break;
    case 0x181:
        func_801C6000_b3_1C6004_b710(arg1);
        break;
    case 0:
        func_801C6534_b3_1C6144_b710();
        break;
    case 1:
        func_801C7A54_b3_1C7608_b710();
        break;
    case 2:
        func_801C7CF8_b3_1C7828_b710();
        ret = func_8002CEB4_b3_b710(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b3_b710(mode, arg1);
        break;
    }
    return ret;
}

typedef struct { s16 m[3][3]; s32 t[3]; } Mtx_h5ECC;
typedef struct {
    s32 y;
    s32 a;
    s32 x;
    s32 e, b, c, d;
    u8 pad[0x3FC - 0x1C];
} Part_h5ECC;
s32 *func_8003099C_h5ECC(s32) asm("func_8003099C");
void func_80094140_h5ECC(s32) asm("func_80094140");
void func_80094318_h5ECC(s32) asm("func_80094318");
void func_8009789C_h5ECC(s32, s32, Mtx_h5ECC *) asm("func_8009789C");
void func_801C6DE8_h5ECC(s32, Mtx_h5ECC *) asm("func_801C6DE8");
extern s32 D_801C79C0_h5ECC asm("D_801C79C0");
extern s32 *D_801C79C4_h5ECC asm("D_801C79C4");
extern Part_h5ECC D_801C7A08_h5ECC[] asm("D_801C7A08");
extern s32 D_801CC9B8_h5ECC[] asm("D_801CC9B8");
/* Set up the particle group named by the effect's slot: record its count, fetch the
 * camera, build the group matrix, then reset and place each of its particles. */
void func_801C5ECC(u8 *eff) {
    Mtx_h5ECC m;
    s32 slot;
    s32 cam;
    s32 *p;
    s32 i;

    slot = *(s16 *)(eff + 8);
    D_801CC9B8_h5ECC[slot] = D_801C79C0_h5ECC;
    p = func_8003099C_h5ECC(0);
    cam = *p;
    D_801C79C4_h5ECC = p;
    func_80094140_h5ECC(cam);
    func_80094318_h5ECC(cam);
    func_8009789C_h5ECC(cam, D_801C7A08_h5ECC[slot].y, &m);
    for (i = 0; i < D_801CC9B8_h5ECC[slot]; i++) {
        Part_h5ECC *pt = &D_801C7A08_h5ECC[slot * 6 + i];
        pt->a = 0;
        pt->x = *(s16 *)(eff + 4);
        pt->b = 0;
        pt->c = 0;
        pt->d = 0;
        pt->y = *(s16 *)(eff + 0xC);
        func_801C6DE8_h5ECC(slot * 6 + i, &m);
    }
}

typedef struct { s16 h0, h2, h4, h6, h8, hA, hC, hE, h10; } Pa_h6004;
typedef struct { s32 w0, w4, w8, wC, w10, w14, w18; u8 p[0x3E0]; } Rg_h6004;
extern s32 D_801CC9B8_h6004[] asm("D_801CC9B8");
extern Rg_h6004 D_801C7A08_h6004[] asm("D_801C7A08");
extern s32 D_801C79F8_h6004 asm("D_801C79F8");
extern s32 rand_h6004() asm("rand");
extern void func_801C6E38_h6004(s32) asm("func_801C6E38");
void func_801C6004(Pa_h6004 *a) {
    s32 i, t;
    Pa_h6004 *q;
    q = a;
    t = q->h8;

    for (i = 0; i < D_801CC9B8_h6004[t]; i++) {
        s32 e;
        s32 n = t * 6 + i;
        Rg_h6004 *p = &D_801C7A08_h6004[n];

        p->w10 = q->hC;
        p->w14 = q->hA - rand_h6004() % 20;
        p->w0 = q->h10;
        e = q->hE;
        p->wC = 0;
        p->w18 = e;
        if (e != 0) {
            D_801C79F8_h6004 = q->h4;
            func_801C6E38_h6004(n);
        }
    }
}

typedef struct { s32 x0; u8 pad[8]; s16 xC; u8 pad2[0xC]; u8 x1A; } O6144_h6144;
extern O6144_h6144 *D_801C79C4_h6144 asm("D_801C79C4");
extern O6144_h6144 *func_8003099C_h6144() asm("func_8003099C");
extern O6144_h6144 *func_800309D0_h6144() asm("func_800309D0");
extern s32 D_801C7914_h6144 asm("D_801C7914");
extern s32 D_801C7998_h6144 asm("D_801C7998");
extern s32 D_801C79A8_h6144[] asm("D_801C79A8");
extern s32 D_801C79C0_h6144 asm("D_801C79C0");
extern s32 D_801CC9B8_h6144[] asm("D_801CC9B8");
extern u8 D_801C78CC_h6144[] asm("D_801C78CC");
extern void func_80029C68_h6144() asm("func_80029C68");
extern void func_8002E5B8_h6144() asm("func_8002E5B8");
extern void func_8009B0D8_h6144() asm("func_8009B0D8");
extern void func_801C750C_h6144() asm("func_801C750C");
void func_801C6144(void) {
    s32 i;
    O6144_h6144 *p, *q;
    D_801C7914_h6144 = 0;
    p = func_8003099C_h6144(0);
    D_801C79C4_h6144 = p;
    D_801C7998_h6144 = p->x0;
    i = 0;
    while ((D_801C79C4_h6144 = func_800309D0_h6144(i)) != 0) {
        D_801C79A8_h6144[i] = D_801C79C4_h6144->x0;
        i++;
    }
    D_801C79C0_h6144 = i;
    for (i = 0x13; i >= 0; i--) {
        D_801CC9B8_h6144[i] = 0;
    }
    func_80029C68_h6144(D_801C78CC_h6144);
    func_8002E5B8_h6144();
    q = func_8003099C_h6144(0);
    D_801C79C4_h6144 = q;
    q->xC = 0x80;
    func_8009B0D8_h6144(q->x0, 0x80, q->x1A);
}

void func_801C622C(u8 *arg0)
{
  s32 var_v1;
  u8 *var_a0;
  var_v1 = 0;
  do
  {
    *((s16 *) ((char *) (arg0) + var_v1 * 0x10)) = 0;
    *((s16 *) (((char *) (arg0) + var_v1 * 0x10) + 2)) = 0;
    *((s16 *) (((char *) (arg0) + var_v1 * 0x10) + 4)) = 0;
    *((s16 *) (((char *) (arg0) + var_v1 * 0x10) + 8)) = 0;
    *((s16 *) (((char *) (arg0) + var_v1 * 0x10) + 0xA)) = 0;
    *((s16 *) (((char *) (arg0) + var_v1 * 0x10) + 0xC)) = 0;
    var_v1 += 1;
  }
  while (var_v1 < 0x3C);
}

/* near-twin of func_801C66A8 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vec_d;
typedef struct { Vec_d p; u8 pad8[8]; } Node_d;
/* Squared length of the segment from node N-1 to node N; -1 for the first node. */
s32 func_801C6260(Node_d *nodes, s32 n) {
    Vec_d d;

    if (n == 0) {
        return -1;
    }
    d.x = nodes[n - 1].p.x - nodes[n].p.x;
    d.y = nodes[n - 1].p.y - nodes[n].p.y;
    d.z = nodes[n - 1].p.z - nodes[n].p.z;
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

s32 func_801C62FC(u8 *arg0, s32 arg1) {
    s16 v[4];
    u8 *a;

    a = (u8 *)(arg1 * 16 + (s32)arg0);
    arg0 = a + 0x10;
    v[0] = *(u16 *)arg0 - *(u16 *)a;
    v[1] = *(u16 *)(arg0 + 2) - *(u16 *)(a + 2);
    v[2] = *(u16 *)(arg0 + 4) - *(u16 *)(a + 4);
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

s32 func_801C6260_b31(s32, s32) asm("func_801C6260");
s32 func_801C6388(s32 arg0, s32 arg1, s32 arg2) {
    if (arg2 == 0) {
        return -1;
    }
    return func_801C6260_b31(arg0, arg2) >= arg1;
}

/* near-twin of func_801C6530 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_n4;
typedef struct { SVec_n4 p; u8 pad[8]; } Node_n4;
s32 func_801C63C8_n4_1C6260_b702(Node_n4 *, s32) asm("func_801C6260");
s32 SquareRoot0_n4_b702(s32) asm("SquareRoot0");
/* Pulls node i to exactly `len` away from node i - 1, along the line between them; -1 for the
   first node (otherwise no return value, as in the original). */
s32 func_801C63C8(Node_n4 *nodes, s32 len, s32 i) {
    SVec_n4 b;
    SVec_n4 a;
    SVec_n4 d;
    s32 scale;

    if (i == 0) {
        return -1;
    }
    a = nodes[i].p;
    b = nodes[i - 1].p;
    d.vx = a.vx - b.vx;
    d.vy = a.vy - b.vy;
    d.vz = a.vz - b.vz;
    scale = (len << 12) / SquareRoot0_n4_b702(func_801C63C8_n4_1C6260_b702(nodes, i));
    d.vx = (d.vx * scale) >> 12;
    d.vy = (d.vy * scale) >> 12;
    d.vz = (d.vz * scale) >> 12;
    nodes[i].p.vx = b.vx + d.vx;
    nodes[i].p.vy = b.vy + d.vy;
    nodes[i].p.vz = b.vz + d.vz;
}

/* near-twin of func_801C6678 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_m4;
typedef struct { SVec_m4 p; u8 pad[8]; } Node_m4;
s32 func_801C6464_m4_1C62FC_b704(Node_m4 *, s32) asm("func_801C62FC");
s32 SquareRoot0_m4_b704(s32) asm("SquareRoot0");
/* Pulls node i to exactly `len` away from node i + 1, along the line between them. */
void func_801C6510(Node_m4 *nodes, s32 len, s32 i) {
    SVec_m4 b;
    SVec_m4 a;
    SVec_m4 d;
    s32 scale;

    a = nodes[i].p;
    b = nodes[i + 1].p;
    d.vx = a.vx - b.vx;
    d.vy = a.vy - b.vy;
    d.vz = a.vz - b.vz;
    scale = (len << 12) / SquareRoot0_m4_b704(func_801C6464_m4_1C62FC_b704(nodes, i));
    d.vx = (d.vx * scale) >> 12;
    d.vy = (d.vy * scale) >> 12;
    d.vz = (d.vz * scale) >> 12;
    nodes[i].p.vx = b.vx + d.vx;
    nodes[i].p.vy = b.vy + d.vy;
    nodes[i].p.vz = b.vz + d.vz;
}

/* near-twin of func_801C6744 (1 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vec_m3;
typedef struct { Vec_m3 p; Vec_m3 v; } Part_m3;
extern s16 D_1F800010_m3_b705 asm("D_1F800010");
extern Vec_m3 D_801CCB3C_m3_1CCA08_b705 asm("D_801CCA08");
void func_801C63A4_m3_1C63C8_b705(Part_m3 *, s32, s32) asm("func_801C63C8");
/* Particle step: head snaps to ORIGIN, the rest move by their velocity plus gravity, then update. */
void func_801C6648(Part_m3 *parts, s32 arg1, s32 grav, Vec_m3 *origin) {
    Vec_m3 d;
    s32 i;

    d.x = D_801CCB3C_m3_1CCA08_b705.x - origin->x;
    d.y = D_801CCB3C_m3_1CCA08_b705.y - origin->y;
    d.z = D_801CCB3C_m3_1CCA08_b705.z - origin->z;
    parts->p = *origin;
    for (i = 1; i < 0x3C; i++) {
        parts[i].p.y += grav * D_1F800010_m3_b705;
        parts[i].p.x += parts[i].v.x;
        parts[i].p.y += parts[i].v.y;
        parts[i].p.z += parts[i].v.z;
        func_801C63A4_m3_1C63C8_b705(parts, arg1, i);
    }
}

typedef struct { s16 x, y, z, w; } Sv_h6768;
typedef struct { u16 x, y, z, w; u16 p[4]; } Pt_h6768;
typedef struct { u16 x, y, z, w; } Su_h6768;
typedef struct { s32 x, y, z; } V3_h6768;
extern Su_h6768 D_801CCA08_h6768 asm("D_801CCA08");
extern V3_h6768 D_801C79E8_h6768 asm("D_801C79E8");
extern s16 D_1F800010_h6768 asm("D_1F800010");
extern void func_801C63C8_h6768(Pt_h6768 *, s32, s32) asm("func_801C63C8");
void func_801C6768(Pt_h6768 *a, s32 b, s32 c, Su_h6768 *src) {
    Su_h6768 v;
    s32 i;

    v.x = D_801CCA08_h6768.x - src->x;
    v.y = D_801CCA08_h6768.y - src->y;
    v.z = D_801CCA08_h6768.z - src->z;
    *(Su_h6768 *)a = *src;
    for (i = 1; i < 0x3B; i++) {
        s32 dt = D_1F800010_h6768;
        s32 d5 = dt * 5;

        a[i].y += c * dt;
        a[i].x += D_801C79E8_h6768.x * i * d5 >> 24;
        a[i].y += D_801C79E8_h6768.y * i * d5 >> 24;
        a[i].z += D_801C79E8_h6768.z * i * d5 >> 24;
        func_801C63C8_h6768(a, b, i);
    }
}

/* near-twin of func_801C6864 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vec_t;
extern Vec_t D_801CCB3C_b1_1CCA08_b700 asm("D_801CCA08");
void func_801C64EC_t_b1_1C6510_b700(Vec_t *, s32, s32) asm("func_801C6510");
/* Particle trail: particles 58..1 follow the one before them, then the head moves to ORIGIN. */
void func_801C68F8(Vec_t *parts, s32 arg1, s32 arg2, Vec_t *origin) {
    Vec_t d;
    s32 i;

    d.x = D_801CCB3C_b1_1CCA08_b700.x - origin->x;
    d.y = D_801CCB3C_b1_1CCA08_b700.y - origin->y;
    d.z = D_801CCB3C_b1_1CCA08_b700.z - origin->z;
    for (i = 0x3A; i > 0; i--) {
        func_801C64EC_t_b1_1C6510_b700(parts, arg1, i);
    }
    *parts = *origin;
}

/* near-twin of func_801C691C (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vec_n3;
typedef struct { Vec_n3 p; Vec_n3 v; } Part_n3;
extern s16 D_1F800010_n3_b710 asm("D_1F800010");
extern Vec_n3 D_801CCB3C_n3_1CCA08_b710 asm("D_801CCA08");
void func_801C64EC_n3_1C6510_b710(Part_n3 *, s32, s32) asm("func_801C6510");
/* Particle step, tail first: each particle moves by its velocity plus gravity, then the head
   snaps to ORIGIN. */
void func_801C69B0(Part_n3 *parts, s32 arg1, s32 grav, Vec_n3 *origin) {
    Vec_n3 d;
    s32 i;

    d.x = D_801CCB3C_n3_1CCA08_b710.x - origin->x;
    d.y = D_801CCB3C_n3_1CCA08_b710.y - origin->y;
    d.z = D_801CCB3C_n3_1CCA08_b710.z - origin->z;
    for (i = 0x3A; i >= 0; i--) {
        parts[i].p.y += grav * D_1F800010_n3_b710;
        parts[i].p.x += parts[i].v.x;
        parts[i].p.y += parts[i].v.y;
        parts[i].p.z += parts[i].v.z;
        func_801C64EC_n3_1C6510_b710(parts, arg1, i);
    }
    parts[0x3B].p = *origin;
}

typedef struct { s32 x, y, z; } V3_h6AD8;
typedef struct { s16 x, y, z, w; s32 p[2]; } Pt_h6AD8;
extern s16 D_1F800010_h6AD8 asm("D_1F800010");
extern s32 func_801C6510_h6AD8(Pt_h6AD8 *, s32, s32) asm("func_801C6510");
void func_801C6AD8(Pt_h6AD8 *p, s32 b, s32 c, V3_h6AD8 *v) {
    s32 i, t, u;

    p[59].y += c * D_1F800010_h6AD8;
    p[59].x += v->x * D_1F800010_h6AD8;
    p[59].z += v->z * D_1F800010_h6AD8;
    for (i = 58; i >= 0; i--) {
        t = c * D_1F800010_h6AD8;
        p[i].y += t / 5;
        func_801C6510_h6AD8(p, b, i);
    }
}

typedef struct { s16 x, y, z, w; s32 q[2]; } Pt_h6BEC;
typedef struct { u8 p[3]; u8 len; u8 r0, g0, b0, code; s32 xy0; u8 r1, g1, b1, p1; s32 xy1; } Ln_h6BEC;
typedef struct { u8 p[3]; u8 len; u32 c; } Dm_h6BEC;
extern s32 rand_h6BEC(void) asm("rand");
extern void *D_8007ED6C_h6BEC asm("D_8007ED6C");
extern void SetRotMatrix_h6BEC(void *) asm("SetRotMatrix");
extern void SetTransMatrix_h6BEC(void *) asm("SetTransMatrix");
extern s32 RotTransPers_h6BEC(Pt_h6BEC *, s32 *, s32 *, s32 *) asm("RotTransPers");
extern s32 D_800A1204_h6BEC asm("D_800A1204");
extern void func_80011474_h6BEC(void *, s32) asm("func_80011474");
extern void AddPrim_h6BEC(s32 *, void *) asm("AddPrim");
typedef struct { u8 p[0x14]; u8 *w14; } Sp_h6BEC;
#define D_1F800014 (sp->w14)
void func_801C6BEC(Pt_h6BEC *a, s32 *ot) {
    s32 p, flag;
    s32 dir, cnt, i, mx;
    Sp_h6BEC *sp;
    u32 v, old, z;
    Ln_h6BEC *l;
    Dm_h6BEC *d;

    cnt = 0;
    dir = 1;
    v = (rand_h6BEC() % 10) * 10 + 0x500;
    SetRotMatrix_h6BEC(D_8007ED6C_h6BEC);
    SetTransMatrix_h6BEC(D_8007ED6C_h6BEC);
    mx = 12;
    i = 0;
    sp = (Sp_h6BEC *)0x1F800000;
    for (; i < 0x3B; i++, cnt++) {
        old = v;
        if (dir) {
            v -= 0x40;
        } else {
            v += 0x40;
        }
        if (cnt > mx) {
            if (dir == 0) {
                dir = 1;
            } else {
                dir = 0;
            }
            cnt = 0;
        }
        l = (Ln_h6BEC *)D_1F800014;
        D_1F800014 = (u8 *)(l + 1);
        z = (u32)(RotTransPers_h6BEC(&a[i], &l->xy0, &p, &flag) + RotTransPers_h6BEC(&a[i + 1], &l->xy1, &p, &flag)) >> 1;
        z >>= D_800A1204_h6BEC;
        l->len = 4;
        l->code = 0x50;
        l->r0 = old >> 4;
        l->g0 = old >> 4;
        l->b0 = old >> 4;
        l->r1 = v >> 4;
        l->g1 = v >> 4;
        l->b1 = v >> 4;
        func_80011474_h6BEC(l, 1);
        AddPrim_h6BEC(&ot[z], l);
        d = (Dm_h6BEC *)D_1F800014;
        D_1F800014 = (u8 *)(d + 1);
        d->len = 1;
        d->c = 0xE1000220;
        AddPrim_h6BEC(&ot[z], d);
    }
}

extern s32 D_801C7A08_b20 asm("D_801C7A08");
void func_801C6DE8(s32 arg0, u8 *arg1)
{
  s32 var_a0;
  s32 var_a2;
  u8 *temp_v1;
  s32 *__base_D_801C7A08;
  var_a2 = 0;
  __base_D_801C7A08 = &D_801C7A08_b20;
  var_a0 = arg0 * 0x3FC;
  do
  {
    temp_v1 = (void *) var_a0;
    temp_v1 = (void *) (((char *) temp_v1) + ((s32) __base_D_801C7A08));
    *((u16 *) (temp_v1 + 0x3C)) = (u16) (*((u16 *) arg1));
    *((u16 *) (temp_v1 + 0x3E)) = (u16) (*((u16 *) (arg1 + 4)));
    *((u16 *) (temp_v1 + 0x40)) = (u16) (*((u16 *) (arg1 + 8)));
    var_a0 += 0x10;
    var_a2 += 1;
  }
  while (var_a2 < 0x3C);
}

typedef struct { s16 x, y, z, w; } S4_h6E38;
typedef struct { s32 x, y, z, w; } V4_h6E38;
typedef struct { u8 p[0xC]; s32 wC, w10; u8 p1[8]; S4_h6E38 v1C; s32 w24, w28, w2C, w30, w34, w38; u8 p2[0x3FC - 0x3C]; } Sk_h6E38;
extern s32 D_801C79A8_h6E38[] asm("D_801C79A8");
extern void func_80094140_h6E38(s32) asm("func_80094140");
extern void func_80094318_h6E38(s32) asm("func_80094318");
extern void func_8009789C_h6E38(s32, s32, V4_h6E38 *) asm("func_8009789C");
extern s32 D_801C7998_h6E38 asm("D_801C7998");
extern s32 D_801C79F8_h6E38 asm("D_801C79F8");
extern Sk_h6E38 D_801C7A08_h6E38[] asm("D_801C7A08");
extern s32 SquareRoot0_h6E38(s32) asm("SquareRoot0");
void func_801C6E38(s32 i) {
    S4_h6E38 a, b;
    s32 unused[6];
    V4_h6E38 v;
    s32 r;

    func_80094140_h6E38(D_801C79A8_h6E38[i]);
    func_80094318_h6E38(D_801C79A8_h6E38[i]);
    func_8009789C_h6E38(D_801C79A8_h6E38[i], 0x10, &v);
    a.x = v.x;
    a.y = v.y;
    a.z = v.z;
    func_80094140_h6E38(D_801C7998_h6E38);
    func_80094318_h6E38(D_801C7998_h6E38);
    func_8009789C_h6E38(D_801C7998_h6E38, 7, &v);
    b.x = v.x;
    b.y = v.y;
    b.z = v.z;
    D_801C7A08_h6E38[i].w24 = ((a.x - b.x) << 12) / D_801C79F8_h6E38;
    D_801C7A08_h6E38[i].w28 = ((a.y - b.y) << 12) / D_801C79F8_h6E38;
    D_801C7A08_h6E38[i].w2C = ((a.z - b.z) << 12) / D_801C79F8_h6E38;
    D_801C7A08_h6E38[i].v1C = b;
    r = SquareRoot0_h6E38((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) + (a.z - b.z) * (a.z - b.z));
    D_801C7A08_h6E38[i].wC = 0;
    D_801C7A08_h6E38[i].w34 = 1;
    D_801C7A08_h6E38[i].w10 = r / 120;
    D_801C7A08_h6E38[i].w38 = (r - D_801C79F8_h6E38) / (D_801C79F8_h6E38 * D_801C79F8_h6E38);
}

typedef struct { s16 x, y, z, w; } S4_h704C;
typedef struct { s32 x, y, z, w; } V4_h704C;
typedef struct { s32 w0, w4, w8, wC, w10, w14, w18; S4_h704C s1C; V4_h704C v24; u8 p[8]; V4_h704C v3C; u8 p1[0x3B0]; } El_h704C;
extern s16 D_1F800010_h704C asm("D_1F800010");
extern El_h704C D_801C7A08_h704C[] asm("D_801C7A08");
extern V4_h704C D_801C79E8_h704C asm("D_801C79E8");
extern void func_801C6768_h704C(V4_h704C *, s32, s32, S4_h704C *) asm("func_801C6768");
extern void func_801C68F8_h704C(V4_h704C *, s32, s32, S4_h704C *) asm("func_801C68F8");
extern s16 D_800A1288_h704C asm("D_800A1288");
extern void func_801C7314_h704C(s32) asm("func_801C7314");
extern s32 D_801C79A8_h704C[] asm("D_801C79A8");
extern void func_80094140_h704C(s32) asm("func_80094140");
extern void func_80094318_h704C(s32) asm("func_80094318");
extern void func_8009789C_h704C(s32, s32, V4_h704C *) asm("func_8009789C");
s32 func_801C704C(s32 k) {
    S4_h704C s;
    s32 unused[4];
    V4_h704C v;
    s32 m, t;

    if (D_801C7A08_h704C[k].wC < 16) {
        D_801C7A08_h704C[k].wC += D_1F800010_h704C;
        D_801C79E8_h704C = D_801C7A08_h704C[k].v24;
        m = D_1F800010_h704C * 200;
        D_801C7A08_h704C[k].v24.x += D_801C7A08_h704C[k].v24.x * m >> 12;
        D_801C7A08_h704C[k].v24.y += D_801C7A08_h704C[k].v24.y * m >> 12;
        D_801C7A08_h704C[k].v24.z += D_801C7A08_h704C[k].v24.z * m >> 12;
        t = D_801C7A08_h704C[k].wC;
        s.x = D_801C7A08_h704C[k].s1C.x + (D_801C7A08_h704C[k].v24.x * t >> 12);
        s.y = D_801C7A08_h704C[k].s1C.y + (D_801C7A08_h704C[k].v24.y * t >> 12);
        s.z = D_801C7A08_h704C[k].s1C.z + (D_801C7A08_h704C[k].v24.z * t >> 12);
        D_801C7A08_h704C[k].w14 = 0;
        func_801C6768_h704C(&D_801C7A08_h704C[k].v3C, D_801C7A08_h704C[k].w10, 0, &s);
        return 0;
    }
    if (D_800A1288_h704C != 0) {
        func_801C7314_h704C(k);
    }
    D_801C7A08_h704C[k].wC += D_1F800010_h704C;
    func_80094140_h704C(D_801C79A8_h704C[k]);
    func_80094318_h704C(D_801C79A8_h704C[k]);
    func_8009789C_h704C(D_801C79A8_h704C[k], 0x10, &v);
    s.x = v.x;
    s.y = v.y;
    s.z = v.z;
    func_801C6768_h704C(&D_801C7A08_h704C[k].v3C, D_801C7A08_h704C[k].w10, D_801C7A08_h704C[k].w14, &s);
    func_801C68F8_h704C(&D_801C7A08_h704C[k].v3C, D_801C7A08_h704C[k].w10, D_801C7A08_h704C[k].w14, &s);
    return 1;
}

u8 *func_80030814_b21(s32, s32) asm("func_80030814");
u8 *func_80041F6C_b21() asm("func_80041F6C");
void func_801C7288(s32 arg0, const u8 *arg1)
{
  u8 *temp_v0;
  temp_v0 = func_80030814_b21(*((s32 *) (((u8 *) func_80041F6C_b21(arg0, arg1)) + 0x14)), 0xA);
  *((u16 *) (temp_v0 + 2)) = (u16) (*((u16 *) arg1));
  *((u16 *) (temp_v0 + 4)) = (u16) (*((u16 *) (arg1 + 2)));
  *((u16 *) (temp_v0 + 6)) = (u16) (*((u16 *) (arg1 + 4)));
}

u8 *func_80030814_b22(s32, s32) asm("func_80030814");
u8 *func_80041F6C_b22() asm("func_80041F6C");
void func_801C72DC(s32 arg0, s32 arg1)
{
  *((s8 *) (((u8 *) func_80030814_b22(*((s32 *) (((u8 *) func_80041F6C_b22(arg0, arg1)) + 0x14)), 0x39)) + 2)) = (s8) (arg1 + 0xD);
}

typedef struct { s16 x, y, z, w; } Sv_h7314;
typedef struct { u8 p[0x3C]; Sv_h7314 t; u8 p1[0x3A8]; Sv_h7314 p2; u8 p3[8]; } El_h7314;
typedef struct { u8 p[0xE]; s16 hE; } Bn_h7314;
typedef struct { s32 w0, w4; } Hd_h7314;
extern El_h7314 D_801C7A08_h7314[] asm("D_801C7A08");
extern s32 D_801C7958_h7314[] asm("D_801C7958");
extern s16 D_1F800010_h7314 asm("D_1F800010");
extern s32 D_801C7940_h7314[] asm("D_801C7940");
extern Hd_h7314 *func_80041F0C_h7314(s32, s32) asm("func_80041F0C");
extern Hd_h7314 *func_8002AAAC_h7314(Hd_h7314 *, s32) asm("func_8002AAAC");
extern Bn_h7314 *func_80041F6C_h7314(Hd_h7314 *) asm("func_80041F6C");
extern void func_8002AD1C_h7314(Bn_h7314 *, s32, s32) asm("func_8002AD1C");
extern void func_8002A200_h7314(Bn_h7314 *, s32) asm("func_8002A200");
extern s32 D_801C79C0_h7314 asm("D_801C79C0");
extern s16 D_800A1288_h7314 asm("D_800A1288");
extern void func_801C7288_h7314(Hd_h7314 *, Sv_h7314 *) asm("func_801C7288");
extern void func_8003B490_h7314(Hd_h7314 *, Sv_h7314 *) asm("func_8003B490");
extern void func_8003B2B0_h7314(Bn_h7314 *) asm("func_8003B2B0");
void func_801C7314(s32 a) {
    Sv_h7314 p, t, o, d;
    Hd_h7314 *h, *s;
    Bn_h7314 *q;
    s32 i;

    p.x = D_801C7A08_h7314[a].p2.x;
    p.y = D_801C7A08_h7314[a].p2.y;
    p.z = D_801C7A08_h7314[a].p2.z;
    t.x = D_801C7A08_h7314[a].t.x;
    t.y = D_801C7A08_h7314[a].t.y;
    t.z = D_801C7A08_h7314[a].t.z;
    d.x = ((t.x - p.x) << 5) / 40;
    d.y = ((t.y - p.y) << 5) / 40;
    d.z = ((t.z - p.z) << 5) / 40;
    o.x = p.x + ((d.x * D_801C7958_h7314[a]) >> 5);
    o.y = p.y + ((d.y * D_801C7958_h7314[a]) >> 5);
    o.z = p.z + ((d.z * D_801C7958_h7314[a]) >> 5);
    D_801C7958_h7314[a] += D_1F800010_h7314;
    if (D_801C7958_h7314[a] > 40 && D_801C7940_h7314[a] < 2) {
        h = func_80041F0C_h7314(0x10, 0x31746968);
        if (a != 0) {
            s = func_8002AAAC_h7314(h, 1);
            func_8002AD1C_h7314(func_80041F6C_h7314(s), 0, a);
            func_8002A200_h7314(func_80041F6C_h7314(s), h->w4);
        } else {
            func_8002A200_h7314(func_80041F6C_h7314(h), h->w4);
        }
        if (a == D_801C79C0_h7314 - 1) {
            D_800A1288_h7314 = 0;
        }
        D_801C7940_h7314[a] = 2;
    }
    if (D_801C7940_h7314[a] == 0) {
        h = func_80041F0C_h7314(0xA, 0x30303074);
        func_801C7288_h7314(h, &d);
        func_8003B490_h7314(h, &p);
        if (h != 0) {
            q = func_80041F6C_h7314(h);
            for (i = 0; i < q->hE; i++) {
                func_8003B2B0_h7314(q);
            }
        }
        D_801C7940_h7314[a] = 1;
    }
}

typedef struct { s16 x, y, z, w; } S4_h7608;
typedef struct { s32 x, y, z, w; } V4_h7608;
typedef struct { s32 w0, w4, w8, wC, w10, w14, w18; u8 p[0x20]; V4_h7608 v3C; u8 p1[0x3A0]; S4_h7608 s3EC; u8 p2[8]; } El_h7608;
extern s16 D_1F800010_h7608 asm("D_1F800010");
extern s32 D_801C7914_h7608 asm("D_801C7914");
extern s32 D_801CC9B8_h7608[] asm("D_801CC9B8");
extern El_h7608 D_801C7A08_h7608[] asm("D_801C7A08");
extern s32 D_801C7998_h7608 asm("D_801C7998");
extern void func_80094140_h7608(s32) asm("func_80094140");
extern void func_80094318_h7608(s32) asm("func_80094318");
extern void func_8009789C_h7608(s32, s32, V4_h7608 *) asm("func_8009789C");
extern V4_h7608 D_801C7988_h7608 asm("D_801C7988");
extern s32 D_8007EE0C_h7608 asm("D_8007EE0C");
extern void func_801C69B0_h7608(V4_h7608 *, s32, s32, S4_h7608 *) asm("func_801C69B0");
extern void func_801C704C_h7608(s32) asm("func_801C704C");
extern void func_801C6BEC_h7608(V4_h7608 *, s32) asm("func_801C6BEC");
void func_801C7608(void) {
    S4_h7608 s;
    s32 unused[4];
    V4_h7608 v;
    s32 i, j, k;

    D_801C7914_h7608 += D_1F800010_h7608;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < D_801CC9B8_h7608[i]; j++) {
            k = i * 6 + j;
            D_801C7A08_h7608[k].w4 += D_1F800010_h7608;
            if (D_801C7A08_h7608[k].w8 < D_801C7A08_h7608[k].w4) {
                D_801CC9B8_h7608[i] = 0;
            }
            func_80094140_h7608(D_801C7998_h7608);
            func_80094318_h7608(D_801C7998_h7608);
            func_8009789C_h7608(D_801C7998_h7608, D_801C7A08_h7608[k].w0, &v);
            s.x = v.x;
            s.y = v.y;
            s.z = v.z;
            switch (D_801C7A08_h7608[k].w18) {
            case 0:
                func_801C69B0_h7608(&D_801C7A08_h7608[k].v3C, D_801C7A08_h7608[k].w10, D_801C7A08_h7608[k].w14, &s);
                break;
            case 1:
                D_801C7A08_h7608[k].s3EC = s;
                func_801C704C_h7608(k);
                break;
            }
            func_801C6BEC_h7608(&D_801C7A08_h7608[k].v3C, D_8007EE0C_h7608);
        }
    }
    if (D_1F800010_h7608 != 0) {
        D_801C7988_h7608 = v;
    }
}

s32 func_80029C94_b203(s32 *) asm("func_80029C94");
extern s32 D_801C78CC_b203 asm("D_801C78CC");

void func_801C7828(void) {
    func_80029C94_b203(&D_801C78CC_b203);
}
