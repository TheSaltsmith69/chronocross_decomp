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

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C6000);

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

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C6A44);

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C6B58);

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

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C702C);

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C7280);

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

INCLUDE_ASM("asm/ov_eff_malchera/nonmatchings/malchera_801C5E04", func_801C75F4);
