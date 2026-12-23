#include "common.h"

/* near-twin of func_801C5E04 (0 immediates changed) */
s32 func_8002CEB4_b3_b707(s32, s32) asm("func_8002CEB4");
void func_801C6534_b3_1C6118_b707(void) asm("func_801C6118");
void func_801C7A54_b3_1C7280_b707(void) asm("func_801C7280");
void func_801C7CF8_b3_1C74E8_b707(void) asm("func_801C74E8");
void func_801C5ECC_b3_b707(s32) asm("func_801C5ECC");
void func_801C6000_b3_b707(s32) asm("func_801C6000");
/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181 run the effects, anything else goes to the
 * default handler. Modes 0, 1, 0x180 and 0x181 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0x180:
        func_801C5ECC_b3_b707(arg1);
        break;
    case 0x181:
        func_801C6000_b3_b707(arg1);
        break;
    case 0:
        func_801C6534_b3_1C6118_b707();
        break;
    case 1:
        func_801C7A54_b3_1C7280_b707();
        break;
    case 2:
        func_801C7CF8_b3_1C74E8_b707();
        ret = func_8002CEB4_b3_b707(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b3_b707(mode, arg1);
        break;
    }
    return ret;
}

typedef struct { s16 m[3][3]; s32 t[3]; } Mtx_h5ECC;
typedef struct {
    s32 y;
    s32 a;
    s32 x;
    s32 b, c, d;
    u8 pad[0x3F8 - 0x18];
} Part_h5ECC;
s32 *func_8003099C_h5ECC(s32) asm("func_8003099C");
void func_80094140_h5ECC(s32) asm("func_80094140");
void func_80094318_h5ECC(s32) asm("func_80094318");
void func_8009789C_h5ECC(s32, s32, Mtx_h5ECC *) asm("func_8009789C");
void func_801C6D54_h5ECC(s32, Mtx_h5ECC *) asm("func_801C6D54");
extern s32 *D_801C7B68_h5ECC asm("D_801C7B68");
extern Part_h5ECC D_801C7B8C_h5ECC[] asm("D_801C7B8C");
extern s32 D_801CCAEC_h5ECC[] asm("D_801CCAEC");
/* Set up the particle group named by the effect's slot: record its count, fetch the
 * camera, build the group matrix, then reset and place each of its particles. */
void func_801C5ECC(u8 *eff) {
    Mtx_h5ECC m;
    s32 slot;
    s32 cam;
    s32 *p;
    s32 i;

    slot = *(s16 *)(eff + 8);
    D_801CCAEC_h5ECC[slot] = *(s16 *)(eff + 0xA);
    p = func_8003099C_h5ECC(0);
    cam = *p;
    D_801C7B68_h5ECC = p;
    func_80094140_h5ECC(cam);
    func_80094318_h5ECC(cam);
    func_8009789C_h5ECC(cam, D_801C7B8C_h5ECC[slot].y, &m);
    for (i = 0; i < D_801CCAEC_h5ECC[slot]; i++) {
        Part_h5ECC *pt = &D_801C7B8C_h5ECC[slot * 6 + i];
        pt->a = 0;
        pt->x = *(s16 *)(eff + 4);
        pt->b = 0;
        pt->c = 0;
        pt->d = 0;
        pt->y = *(s16 *)(eff + 0xC);
        func_801C6D54_h5ECC(slot * 6 + i, &m);
    }
}

typedef struct { s16 h0, h2, h4, h6, h8, hA, hC, hE, h10; } Pa_h6000;
typedef struct { s32 w0, w4, w8, wC, w10, w14; u8 p[0x3E0]; } Rg_h6000;
extern s32 D_801CCAEC_h6000[] asm("D_801CCAEC");
extern Rg_h6000 D_801C7B8C_h6000[] asm("D_801C7B8C");
extern s32 rand_h6000() asm("rand");
void func_801C6000(Pa_h6000 *a) {
    s32 t = a->h8;
    s32 i;

    for (i = 0; i < D_801CCAEC_h6000[t]; i++) {
        Rg_h6000 *p = &D_801C7B8C_h6000[t * 6 + i];

        p->wC = a->hC;
        p->w10 = a->hA - rand_h6000() % 20;
        p->w0 = a->h10;
        p->w14 = a->hE;
    }
}

typedef struct { s32 x0; u8 pad[8]; s16 xC; u8 pad2[0xC]; u8 x1A; } O6118_h6118;
extern O6118_h6118 *D_801C7B68_h6118 asm("D_801C7B68");
extern O6118_h6118 *func_8003099C_h6118() asm("func_8003099C");
extern O6118_h6118 *func_800309D0_h6118() asm("func_800309D0");
extern s32 D_801C7B04_h6118 asm("D_801C7B04");
extern s32 D_801C7B3C_h6118 asm("D_801C7B3C");
extern s32 D_801C7B4C_h6118[] asm("D_801C7B4C");
extern s32 D_801C7B64_h6118 asm("D_801C7B64");
extern s32 D_801CCAEC_h6118[] asm("D_801CCAEC");
extern u8 D_801C7ABC_h6118[] asm("D_801C7ABC");
extern void func_80029C68_h6118() asm("func_80029C68");
extern void func_8002E5B8_h6118() asm("func_8002E5B8");
extern void func_8009B0D8_h6118() asm("func_8009B0D8");
extern void func_801C750C_h6118() asm("func_801C750C");
void func_801C6118(void) {
    s32 i;
    O6118_h6118 *p, *q;
    D_801C7B04_h6118 = 0;
    p = func_8003099C_h6118(0);
    D_801C7B68_h6118 = p;
    D_801C7B3C_h6118 = p->x0;
    i = 0;
    while ((D_801C7B68_h6118 = func_800309D0_h6118(i)) != 0) {
        D_801C7B4C_h6118[i] = D_801C7B68_h6118->x0;
        i++;
    }
    D_801C7B64_h6118 = i;
    for (i = 0x13; i >= 0; i--) {
        D_801CCAEC_h6118[i] = 0;
    }
    func_80029C68_h6118(D_801C7ABC_h6118);
    func_8002E5B8_h6118();
    q = func_8003099C_h6118(0);
    D_801C7B68_h6118 = q;
    q->xC = 0x80;
    func_8009B0D8_h6118(q->x0, 0x80, q->x1A);
    func_801C750C_h6118();
}

void func_801C6208(u8 *arg0)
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
s32 func_801C623C(Node_d *nodes, s32 n) {
    Vec_d d;

    if (n == 0) {
        return -1;
    }
    d.x = nodes[n - 1].p.x - nodes[n].p.x;
    d.y = nodes[n - 1].p.y - nodes[n].p.y;
    d.z = nodes[n - 1].p.z - nodes[n].p.z;
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

/* twin of func_801C6744 */
s32 func_801C62D8(u8 *arg0, s32 arg1) {
    s16 v[4];
    u8 *a;

    a = (u8 *)(arg1 * 16 + (s32)arg0);
    arg0 = a + 0x10;
    v[0] = *(u16 *)arg0 - *(u16 *)a;
    v[1] = *(u16 *)(arg0 + 2) - *(u16 *)(a + 2);
    v[2] = *(u16 *)(arg0 + 4) - *(u16 *)(a + 4);
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

s32 func_801C623C_b30(s32, s32) asm("func_801C623C");
s32 func_801C6364(s32 arg0, s32 arg1, s32 arg2) {
    if (arg2 == 0) {
        return -1;
    }
    return func_801C623C_b30(arg0, arg2) >= arg1;
}

/* near-twin of func_801C6530 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_n4;
typedef struct { SVec_n4 p; u8 pad[8]; } Node_n4;
s32 func_801C63C8_n4_1C623C_b701(Node_n4 *, s32) asm("func_801C623C");
s32 SquareRoot0_n4_b701(s32) asm("SquareRoot0");
/* Pulls node i to exactly `len` away from node i - 1, along the line between them; -1 for the
   first node (otherwise no return value, as in the original). */
s32 func_801C63A4(Node_n4 *nodes, s32 len, s32 i) {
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
    scale = (len << 12) / SquareRoot0_n4_b701(func_801C63C8_n4_1C623C_b701(nodes, i));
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
s32 func_801C6464_m4_1C62D8_b703(Node_m4 *, s32) asm("func_801C62D8");
s32 SquareRoot0_m4_b703(s32) asm("SquareRoot0");
/* Pulls node i to exactly `len` away from node i + 1, along the line between them. */
void func_801C64EC(Node_m4 *nodes, s32 len, s32 i) {
    SVec_m4 b;
    SVec_m4 a;
    SVec_m4 d;
    s32 scale;

    a = nodes[i].p;
    b = nodes[i + 1].p;
    d.vx = a.vx - b.vx;
    d.vy = a.vy - b.vy;
    d.vz = a.vz - b.vz;
    scale = (len << 12) / SquareRoot0_m4_b703(func_801C6464_m4_1C62D8_b703(nodes, i));
    d.vx = (d.vx * scale) >> 12;
    d.vy = (d.vy * scale) >> 12;
    d.vz = (d.vz * scale) >> 12;
    nodes[i].p.vx = b.vx + d.vx;
    nodes[i].p.vy = b.vy + d.vy;
    nodes[i].p.vz = b.vz + d.vz;
}

typedef struct { s16 x, y, z, pad; } Vec_h6624;
typedef struct { Vec_h6624 p; Vec_h6624 v; } Part_h6624;
extern s16 D_1F800010_h6624 asm("D_1F800010");
extern Vec_h6624 D_801CCB3C_h6624 asm("D_801CCB3C");
void func_801C63A4_h6624(Part_h6624 *, s32, s32) asm("func_801C63A4");
/* Particle step: head snaps to ORIGIN, the rest move by their velocity plus gravity, then update. */
void func_801C6624(Part_h6624 *parts, s32 arg1, s32 grav, Vec_h6624 *origin) {
    Vec_h6624 d;
    s32 i;

    d.x = D_801CCB3C_h6624.x - origin->x;
    d.y = D_801CCB3C_h6624.y - origin->y;
    d.z = D_801CCB3C_h6624.z - origin->z;
    parts->p = *origin;
    for (i = 1; i < 0x3C; i++) {
        parts[i].p.y += grav * D_1F800010_h6624;
        parts[i].p.x += parts[i].v.x;
        parts[i].p.y += parts[i].v.y;
        parts[i].p.z += parts[i].v.z;
        func_801C63A4_h6624(parts, arg1, i);
    }
}

typedef struct { s16 x, y, z, pad; } Vec_m3;
typedef struct { Vec_m3 p; Vec_m3 v; } Part_m3;
extern s16 D_1F800010_m3 asm("D_1F800010");
extern Vec_m3 D_801CCB3C_m3 asm("D_801CCB3C");
void func_801C63A4_m3(Part_m3 *, s32, s32) asm("func_801C63A4");

/* Particle step: head snaps to ORIGIN, the rest move by their velocity plus gravity, then update. */
void func_801C6744(Part_m3 *parts, s32 arg1, s32 grav, Vec_m3 *origin) {
    Vec_m3 d;
    s32 i;

    d.x = D_801CCB3C_m3.x - origin->x;
    d.y = D_801CCB3C_m3.y - origin->y;
    d.z = D_801CCB3C_m3.z - origin->z;
    parts->p = *origin;
    for (i = 1; i < 0x3B; i++) {
        parts[i].p.y += grav * D_1F800010_m3;
        parts[i].p.x += parts[i].v.x;
        parts[i].p.y += parts[i].v.y;
        parts[i].p.z += parts[i].v.z;
        func_801C63A4_m3(parts, arg1, i);
    }
}

typedef struct { s16 x, y, z, pad; } Vec_t;
extern Vec_t D_801CCB3C_b1 asm("D_801CCB3C");
void func_801C64EC_t_b1(Vec_t *, s32, s32) asm("func_801C64EC");

/* Particle trail: particles 58..1 follow the one before them, then the head moves to ORIGIN. */
void func_801C6864(Vec_t *parts, s32 arg1, s32 arg2, Vec_t *origin) {
    Vec_t d;
    s32 i;

    d.x = D_801CCB3C_b1.x - origin->x;
    d.y = D_801CCB3C_b1.y - origin->y;
    d.z = D_801CCB3C_b1.z - origin->z;
    for (i = 0x3A; i > 0; i--) {
        func_801C64EC_t_b1(parts, arg1, i);
    }
    *parts = *origin;
}

typedef struct { s16 x, y, z, pad; } Vec_n3;
typedef struct { Vec_n3 p; Vec_n3 v; } Part_n3;
extern s16 D_1F800010_n3 asm("D_1F800010");
extern Vec_n3 D_801CCB3C_n3 asm("D_801CCB3C");
void func_801C64EC_n3(Part_n3 *, s32, s32) asm("func_801C64EC");

/* Particle step, tail first: each particle moves by its velocity plus gravity, then the head
   snaps to ORIGIN. */
void func_801C691C(Part_n3 *parts, s32 arg1, s32 grav, Vec_n3 *origin) {
    Vec_n3 d;
    s32 i;

    d.x = D_801CCB3C_n3.x - origin->x;
    d.y = D_801CCB3C_n3.y - origin->y;
    d.z = D_801CCB3C_n3.z - origin->z;
    for (i = 0x3A; i >= 0; i--) {
        parts[i].p.y += grav * D_1F800010_n3;
        parts[i].p.x += parts[i].v.x;
        parts[i].p.y += parts[i].v.y;
        parts[i].p.z += parts[i].v.z;
        func_801C64EC_n3(parts, arg1, i);
    }
    parts[0x3B].p = *origin;
}

typedef struct { s32 x, y, z; } V3_h6A44;
typedef struct { s16 x, y, z, w; s32 p[2]; } Pt_h6A44;
extern s16 D_1F800010_h6A44 asm("D_1F800010");
extern s32 func_801C64EC_h6A44(Pt_h6A44 *, s32, s32) asm("func_801C64EC");
void func_801C6A44(Pt_h6A44 *p, s32 b, s32 c, V3_h6A44 *v) {
    s32 i, t, u;

    p[59].y += c * D_1F800010_h6A44;
    p[59].x += v->x * D_1F800010_h6A44;
    p[59].z += v->z * D_1F800010_h6A44;
    for (i = 58; i >= 0; i--) {
        t = c * D_1F800010_h6A44;
        p[i].y += t / 5;
        func_801C64EC_h6A44(p, b, i);
    }
}

typedef struct { s16 x, y, z, w; s32 q[2]; } Pt_h6B58;
typedef struct { u8 p[3]; u8 len; u8 r0, g0, b0, code; s32 xy0; u8 r1, g1, b1, p1; s32 xy1; } Ln_h6B58;
typedef struct { u8 p[3]; u8 len; u32 c; } Dm_h6B58;
extern s32 rand_h6B58(void) asm("rand");
extern void *D_8007ED6C_h6B58 asm("D_8007ED6C");
extern void SetRotMatrix_h6B58(void *) asm("SetRotMatrix");
extern void SetTransMatrix_h6B58(void *) asm("SetTransMatrix");
extern s32 RotTransPers_h6B58(Pt_h6B58 *, s32 *, s32 *, s32 *) asm("RotTransPers");
extern s32 D_800A1204_h6B58 asm("D_800A1204");
extern void func_80011474_h6B58(void *, s32) asm("func_80011474");
extern void AddPrim_h6B58(s32 *, void *) asm("AddPrim");
typedef struct { u8 p[0x14]; u8 *w14; } Sp_h6B58;
#define D_1F800014 (sp->w14)
void func_801C6B58(Pt_h6B58 *a, s32 *ot) {
    s32 p, flag;
    s32 dir, cnt, i, mx;
    Sp_h6B58 *sp;
    u32 v, old, z;
    Ln_h6B58 *l;
    Dm_h6B58 *d;

    cnt = 0;
    dir = 1;
    v = (rand_h6B58() % 10) * 10 + 0x500;
    SetRotMatrix_h6B58(D_8007ED6C_h6B58);
    SetTransMatrix_h6B58(D_8007ED6C_h6B58);
    mx = 12;
    i = 0;
    sp = (Sp_h6B58 *)0x1F800000;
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
        l = (Ln_h6B58 *)D_1F800014;
        D_1F800014 = (u8 *)(l + 1);
        z = (u32)(RotTransPers_h6B58(&a[i], &l->xy0, &p, &flag) + RotTransPers_h6B58(&a[i + 1], &l->xy1, &p, &flag)) >> 1;
        z >>= D_800A1204_h6B58;
        l->len = 4;
        l->code = 0x50;
        l->r0 = old >> 4;
        l->g0 = old >> 4;
        l->b0 = old >> 4;
        l->r1 = v >> 4;
        l->g1 = v >> 4;
        l->b1 = v >> 4;
        func_80011474_h6B58(l, 1);
        AddPrim_h6B58(&ot[z], l);
        d = (Dm_h6B58 *)D_1F800014;
        D_1F800014 = (u8 *)(d + 1);
        d->len = 1;
        d->c = 0xE1000220;
        AddPrim_h6B58(&ot[z], d);
    }
}

extern u8 D_801C7B8C_b19[] asm("D_801C7B8C");
void func_801C6D54(s32 arg0, u8 *arg1) {
    s32 i;
    u8 *base;
    s32 o;
    u8 *e;

    i = 0;
    base = D_801C7B8C_b19;
    o = arg0 * 0x3F8;
    do {
        e = (u8 *)o + (s32)base;
        *(u16 *)(e + 0x38) = *(u16 *)arg1;
        *(u16 *)(e + 0x3A) = *(u16 *)(arg1 + 4);
        *(u16 *)(e + 0x3C) = *(u16 *)(arg1 + 8);
        o += 0x10;
        i++;
    } while (i < 0x3C);
}

typedef struct { s16 vx, vy, vz, pad; } SVec_h6DA4;
typedef struct { s32 vx, vy, vz, pad; } Vec_h6DA4;
typedef struct { SVec_h6DA4 pos; s32 pad[2]; } Trail_h6DA4;
typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x10];
    SVec_h6DA4 pos;
    s32 vx, vy, vz;
    s32 pad2C;
    s32 active;
    s32 life;
    Trail_h6DA4 trail[60];
} Beam_h6DA4;
void func_80094140_h6DA4(s32) asm("func_80094140");
void func_80094318_h6DA4(s32) asm("func_80094318");
void func_8009789C_h6DA4(s32, s32, Vec_h6DA4 *) asm("func_8009789C");
s32 SquareRoot0_h6DA4(s32) asm("SquareRoot0");
extern s32 D_801C7B0C_h6DA4 asm("D_801C7B0C");
extern s32 D_801C7B3C_h6DA4 asm("D_801C7B3C");
extern s32 D_801C7B4C_h6DA4[] asm("D_801C7B4C");
extern Beam_h6DA4 D_801C7B8C_h6DA4[] asm("D_801C7B8C");
/* Launch beam `slot`: start at joint 7 of model D_801C7B3C_h6DA4, aim at joint 16 of the
 * slot's model over 700 steps, fill its trail with the start point and set its life. */
void func_801C6DA4(s32 slot) {
    SVec_h6DA4 to;
    SVec_h6DA4 from;
    u8 unused[24];
    Vec_h6DA4 v;
    s32 dx, dy, dz;
    s32 dist;
    s32 i;

    func_80094140_h6DA4(D_801C7B4C_h6DA4[slot]);
    func_80094318_h6DA4(D_801C7B4C_h6DA4[slot]);
    func_8009789C_h6DA4(D_801C7B4C_h6DA4[slot], 16, &v);
    to.vx = v.vx;
    to.vy = v.vy;
    to.vz = v.vz;
    func_80094140_h6DA4(D_801C7B3C_h6DA4);
    func_80094318_h6DA4(D_801C7B3C_h6DA4);
    func_8009789C_h6DA4(D_801C7B3C_h6DA4, 7, &v);
    from.vx = v.vx;
    from.vy = v.vy;
    from.vz = v.vz;
    D_801C7B8C_h6DA4[slot].vx = ((to.vx - from.vx) << 12) / 700;
    D_801C7B8C_h6DA4[slot].vy = ((to.vy - from.vy) << 12) / 700;
    D_801C7B8C_h6DA4[slot].vz = ((to.vz - from.vz) << 12) / 700;
    D_801C7B8C_h6DA4[slot].pos = from;
    dx = to.vx - from.vx;
    dy = to.vy - from.vy;
    dz = to.vz - from.vz;
    dist = SquareRoot0_h6DA4(dx * dx + dy * dy + dz * dz);
    D_801C7B0C_h6DA4 = dist / 120;
    for (i = 0; i < 60; i++) {
        D_801C7B8C_h6DA4[slot].trail[i].pos = from;
    }
    D_801C7B8C_h6DA4[slot].f4 = 0;
    D_801C7B8C_h6DA4[slot].active = 1;
    D_801C7B8C_h6DA4[slot].life = (dist - 100) / 10000;
}

typedef struct { s16 x, y, z, w; } S4_h702C;
typedef struct { s32 x, y, z, w; } V4_h702C;
typedef struct { s32 w0, w4; u8 p[0x10]; s16 h18, h1A, h1C, h1E; s32 w20, w24, w28; u8 p1[0xC]; S4_h702C w38[0x78]; } En_h702C;
extern En_h702C D_801C7B8C_h702C[] asm("D_801C7B8C");
extern s16 D_1F800010_h702C asm("D_1F800010");
extern s32 D_801C7B10_h702C asm("D_801C7B10");
extern s32 func_80025044_h702C(s32) asm("func_80025044");
extern void func_801C6744_h702C(void *, s32, s32, S4_h702C *) asm("func_801C6744");
extern void func_801C6864_h702C(void *, s32, s32, S4_h702C *) asm("func_801C6864");
extern s32 D_801C7B4C_h702C[] asm("D_801C7B4C");
extern void func_80094140_h702C(s32) asm("func_80094140");
extern void func_80094318_h702C(s32) asm("func_80094318");
extern void func_8009789C_h702C(s32, s32, V4_h702C *) asm("func_8009789C");
extern void func_801C6B58_h702C(void *, s32) asm("func_801C6B58");
extern s32 D_8007EE0C_h702C asm("D_8007EE0C");
s32 func_801C702C(s32 a) {
    S4_h702C v;
    u8 pad[16];
    V4_h702C q;
    s32 r;
    s32 m, t;

    if (D_801C7B8C_h702C[a].w4 < 50) {
        D_801C7B8C_h702C[a].w4 += D_1F800010_h702C;
        m = D_1F800010_h702C * 200;
        D_801C7B8C_h702C[a].w20 += D_801C7B8C_h702C[a].w20 * m >> 12;
        D_801C7B8C_h702C[a].w24 += D_801C7B8C_h702C[a].w24 * m >> 12;
        D_801C7B8C_h702C[a].w28 += D_801C7B8C_h702C[a].w28 * m >> 12;
        t = D_801C7B8C_h702C[a].w4;
        D_801C7B10_h702C = 0;
        v.x = D_801C7B8C_h702C[a].h18 + (D_801C7B8C_h702C[a].w20 * t >> 12);
        v.y = D_801C7B8C_h702C[a].h1A + (D_801C7B8C_h702C[a].w24 * t >> 12);
        v.z = D_801C7B8C_h702C[a].h1C + (D_801C7B8C_h702C[a].w28 * t >> 12);
        if (t < 30) {
            s32 r2 = func_80025044_h702C(t * 68);
            D_801C7B10_h702C = 5;
            v.y -= r2 * 500 >> 12;
        }
        func_801C6744_h702C(D_801C7B8C_h702C[a].w38, 0x14, 0, &v);
        r = 0;
    } else {
        r = 1;
        func_80094140_h702C(D_801C7B4C_h702C[a]);
        func_80094318_h702C(D_801C7B4C_h702C[a]);
        func_8009789C_h702C(D_801C7B4C_h702C[a], 0x10, &q);
        v.x = q.x;
        v.y = q.y;
        v.z = q.z;
        func_801C6744_h702C(D_801C7B8C_h702C[a].w38, 0x14, 0, &v);
        func_801C6864_h702C(D_801C7B8C_h702C[a].w38, 0x14, 0, &v);
    }
    func_801C6B58_h702C(D_801C7B8C_h702C[a].w38, D_8007EE0C_h702C);
    return r;
}

typedef struct { s16 vx, vy, vz, pad; } Sv_h7280;
typedef struct { s32 vx, vy, vz, pad; } Vec_h7280;
typedef struct { Sv_h7280 pos; s32 pad[2]; } Tr_h7280;
typedef struct { s32 f0, f4, f8, fC, f10, f14; u8 p[0x20]; Tr_h7280 trail[60]; } Bm_h7280;
extern s32 D_801C7B04_h7280 asm("D_801C7B04");
extern s16 D_1F800010_h7280 asm("D_1F800010");
extern s32 D_801CCAEC_h7280[] asm("D_801CCAEC");
extern Bm_h7280 D_801C7B8C_h7280[] asm("D_801C7B8C");
extern u8 D_801C7BC4_h7280[] asm("D_801C7BC4");
extern s32 D_801C7B3C_h7280 asm("D_801C7B3C");
extern Vec_h7280 D_801C7B14_h7280 asm("D_801C7B14");
extern Vec_h7280 D_801C7B2C_h7280 asm("D_801C7B2C");
extern s32 D_8007EE0C_h7280 asm("D_8007EE0C");
extern void func_80094140_h7280(s32) asm("func_80094140");
extern void func_80094318_h7280(s32) asm("func_80094318");
extern void func_8009789C_h7280(s32, s32, Vec_h7280 *) asm("func_8009789C");
extern void func_801C691C_h7280(Tr_h7280 *, s32, s32, Sv_h7280 *) asm("func_801C691C");
extern void func_801C6A44_h7280(Tr_h7280 *, s32, s32, Vec_h7280 *) asm("func_801C6A44");
extern void func_801C6B58_h7280(Tr_h7280 *, s32) asm("func_801C6B58");
extern s32 rand_h7280(void) asm("rand");
void func_801C7280(void) {
    Sv_h7280 p;
    s32 unused[4];
    Vec_h7280 v;
    s32 i, j, k;

    D_801C7B04_h7280 += D_1F800010_h7280;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < D_801CCAEC_h7280[i]; j++) {
            k = i * 6 + j;
            D_801C7B8C_h7280[k].f4 += D_1F800010_h7280;
            if (D_801C7B8C_h7280[k].f8 < D_801C7B8C_h7280[k].f4) {
                D_801CCAEC_h7280[i] = 0;
            }
            func_80094140_h7280(D_801C7B3C_h7280);
            func_80094318_h7280(D_801C7B3C_h7280);
            func_8009789C_h7280(D_801C7B3C_h7280, D_801C7B8C_h7280[k].f0, &v);
            p.vx = v.vx;
            p.vy = v.vy;
            p.vz = v.vz;
            switch (D_801C7B8C_h7280[k].f14) {
            case 0:
                func_801C691C_h7280(D_801C7B8C_h7280[k].trail, D_801C7B8C_h7280[k].fC, D_801C7B8C_h7280[k].f10, &p);
                break;
            case 1:
                D_801C7B14_h7280.vx = 0;
                D_801C7B14_h7280.vz = (rand_h7280() % 5 - 2) * 10;
                func_801C6A44_h7280(D_801C7B8C_h7280[k].trail, D_801C7B8C_h7280[k].fC, D_801C7B8C_h7280[k].f10, &D_801C7B14_h7280);
                break;
            }
            func_801C6B58_h7280(D_801C7B8C_h7280[k].trail, D_8007EE0C_h7280);
        }
    }
    if (D_1F800010_h7280 != 0) {
        D_801C7B2C_h7280 = v;
    }
}

s32 func_80029C94_b169(s32 *) asm("func_80029C94");
extern s32 D_801C7ABC_b169 asm("D_801C7ABC");

void func_801C74E8(void) {
    func_80029C94_b169(&D_801C7ABC_b169);
}

typedef struct { s32 t[13]; } T750C_h750C;
typedef struct { u8 pad[0x14]; s32 x14; } S750C_h750C;
extern T750C_h750C D_801C7A88_h750C asm("D_801C7A88");
extern S750C_h750C *func_80041F6C_h750C() asm("func_80041F6C");
extern u16 *func_80030814_h750C() asm("func_80030814");
extern s32 func_8004208C_h750C() asm("func_8004208C");
extern void func_801C75F4_h750C() asm("func_801C75F4");
void func_801C750C(void) {
    s32 r = 0;
    T750C_h750C t = D_801C7A88_h750C;
    s32 i;
    u16 *p;
    u32 fp;
    for (i = 0; i < 13; i++) {
        while ((r = func_8004208C_h750C(r, 0xA, t.t[i])) != 0) {
            fp = (u32)func_801C75F4_h750C;
            p = func_80030814_h750C(func_80041F6C_h750C(r)->x14, 0x48);
            p[2] = fp;
            p[3] = fp >> 16;
        }
    }
}

typedef struct { s16 m[3][3]; s32 t[3]; } Mt_h75F4;
typedef struct { s16 x, y, z, p; } SV_h75F4;
typedef struct { u8 p[0x1C]; s32 w1C; u8 p1[6]; u16 h26; } Mo_h75F4;
typedef struct { u8 p[0x1C]; s32 w1C; u8 p1[0x10]; Mt_h75F4 m30; u8 p2[0x24]; s32 w74; u8 p3[6]; u16 h7E; u8 p4[8]; u32 c0 : 3, c3 : 14, c17 : 1, c18 : 5, c23 : 1, c24 : 5, c29 : 1, c30 : 2; u8 p5[8]; u32 e0 : 9, e9 : 4, e13 : 3, e16 : 1, e17 : 1, e18 : 1, e19 : 13; s32 w98; u16 h9C, h9E; s32 wA0[2]; s32 fa0 : 8, fa8 : 16, fa24 : 8; s32 fb0 : 8, fb8 : 16, fb24 : 8; } Tk_h75F4;
extern void func_801C75F4_h75F4(Tk_h75F4 *) asm("func_801C75F4");
extern u8 func_80037E68_h75F4(Tk_h75F4 *) asm("func_80037E68");
extern Mo_h75F4 *func_80041F6C_h75F4(s32) asm("func_80041F6C");
extern s32 D_800A1204_h75F4 asm("D_800A1204");
extern Mt_h75F4 *D_8007ED6C_h75F4 asm("D_8007ED6C");
extern s32 func_80027684_h75F4(s16, s16) asm("func_80027684");
extern void RotMatrix_h75F4(SV_h75F4 *, Mt_h75F4 *) asm("RotMatrix");
extern void MulMatrix_h75F4(Mt_h75F4 *, Mt_h75F4 *) asm("MulMatrix");
extern void SetMulMatrix_h75F4(Mt_h75F4 *, Mt_h75F4 *) asm("SetMulMatrix");
extern u16 D_1F800010_h75F4 asm("D_1F800010");
extern s32 func_8002B1CC_h75F4(s16, s32) asm("func_8002B1CC");
extern Mt_h75F4 *D_8007E86C_h75F4 asm("D_8007E86C");
extern void PushMatrix_h75F4(void) asm("PushMatrix");
extern Mt_h75F4 D_8006AF0C_h75F4 asm("D_8006AF0C");
extern Mt_h75F4 D_8006AEEC_h75F4 asm("D_8006AEEC");
extern void MulMatrix0_h75F4(Mt_h75F4 *, Mt_h75F4 *, Mt_h75F4 *) asm("MulMatrix0");
extern void SetLightMatrix_h75F4(Mt_h75F4 *) asm("SetLightMatrix");
extern void SetColorMatrix_h75F4(Mt_h75F4 *) asm("SetColorMatrix");
extern void SetBackColor_h75F4(s32, s32, s32) asm("SetBackColor");
extern void PopMatrix_h75F4(void) asm("PopMatrix");
extern u8 D_8006B30C_h75F4 asm("D_8006B30C");
extern s32 D_8007EE0C_h75F4 asm("D_8007EE0C");
extern void func_8001C4A0_h75F4(s32, Mo_h75F4 *, Mo_h75F4 *, s16, s32, s32, s32, s32 *, s32, s32) asm("func_8001C4A0");
extern void func_8008EF24_h75F4(Mo_h75F4 *, s32) asm("func_8008EF24");
extern void func_8008EF68_h75F4(Mo_h75F4 *, s32) asm("func_8008EF68");
extern void func_8008EF38_h75F4(Mo_h75F4 *, s32) asm("func_8008EF38");
extern void func_8008EF80_h75F4(Mo_h75F4 *, void *) asm("func_8008EF80");
extern void func_8008EF88_h75F4(Mo_h75F4 *) asm("func_8008EF88");
extern void func_80090E44_h75F4(Mo_h75F4 *, s32) asm("func_80090E44");
extern u8 D_80092754_h75F4[] asm("D_80092754");
void func_801C75F4_h75F4(Tk_h75F4 *a0) {
    Tk_h75F4 *s;
    Mt_h75F4 mt;
    SV_h75F4 r;
    Mt_h75F4 rm;
    Mt_h75F4 lm;
    s32 fl[2];
    s32 wd, f2;
    u8 c;
    Mo_h75F4 *m, *tex;
    s32 tm;
    u16 old;

    c = func_80037E68_h75F4(a0);
    s = a0;
    m = func_80041F6C_h75F4(s->w1C);
    m->h26 = s->h7E;
    m->w1C = s->w74;
    if (s->c23) {
        old = D_800A1204_h75F4;
        D_800A1204_h75F4 = 0xE;
    }
    if (s->c29) {
        Tk_h75F4 *t;
        tex = 0;
        t = s;
        if (*(s32 *)((u8 *)s + 0x94) & 0x70000) {
            mt = *D_8007ED6C_h75F4;
            if (s->e17) {
                r.x = 0;
                r.y = func_80027684_h75F4(mt.m[2][0], mt.m[2][2]) & 0xFFF;
                r.z = 0;
                RotMatrix_h75F4(&r, &rm);
                MulMatrix_h75F4(&mt, &rm);
            }
            if (s->e16) {
                mt.m[1][0] = 0;
                mt.m[1][1] = 0x1000;
                mt.m[1][2] = 0;
                mt.m[0][1] = 0;
                mt.m[2][1] = 0;
            }
            SetMulMatrix_h75F4(&mt, &s->m30);
        }
        wd = *(s32 *)((u8 *)t + 0x94);
        fl[0] = wd & 0x1FF;
        if (wd & 2) {
            tex = func_80041F6C_h75F4(t->w98);
            if (tex == 0) {
                fl[0] ^= 2;
            }
            t->h9C += t->h9E * D_1F800010_h75F4;
            tm = func_8002B1CC_h75F4(t->h9C, t->e13);
        }
        if (c != 0) {
            return;
        }
        D_8007E86C_h75F4 = &s->m30;
        if (fl[0] & 8) {
            PushMatrix_h75F4();
            MulMatrix0_h75F4(&D_8006AF0C_h75F4, D_8007E86C_h75F4, &lm);
            SetLightMatrix_h75F4(&lm);
            SetColorMatrix_h75F4(&D_8006AEEC_h75F4);
            SetBackColor_h75F4(0x20, 0x20, 0x20);
            PopMatrix_h75F4();
        }
        if (s->c17 && D_8006B30C_h75F4 != 0) {
            fl[0] |= 0x200;
        }
        func_8001C4A0_h75F4(fl[0] | 0x400, m, tex, tm, D_8007EE0C_h75F4, t->fa8, t->fb8, t->wA0, s->c0, s->w74);
    } else {
        if (c != 0) {
            return;
        }
        if (s->c0) {
            func_8008EF24_h75F4(m, 2);
            func_8008EF68_h75F4(m, s->c0 - 1);
        } else {
            func_8008EF38_h75F4(m, 2);
        }
        if (s->c17 && D_8006B30C_h75F4 != 0) {
            func_8008EF80_h75F4(func_80041F6C_h75F4(s->w1C), D_80092754_h75F4);
        } else {
            func_8008EF88_h75F4(func_80041F6C_h75F4(s->w1C));
        }
        func_80090E44_h75F4(m, D_8007EE0C_h75F4);
    }
    if (s->c23) {
        D_800A1204_h75F4 = (s16)old;
    }
}
