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

INCLUDE_ASM("asm/ov_eff_spark/nonmatchings/spark_801C5E04", func_801C6004);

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

INCLUDE_ASM("asm/ov_eff_spark/nonmatchings/spark_801C5E04", func_801C6768);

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

INCLUDE_ASM("asm/ov_eff_spark/nonmatchings/spark_801C5E04", func_801C6AD8);

INCLUDE_ASM("asm/ov_eff_spark/nonmatchings/spark_801C5E04", func_801C6BEC);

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

INCLUDE_ASM("asm/ov_eff_spark/nonmatchings/spark_801C5E04", func_801C6E38);

INCLUDE_ASM("asm/ov_eff_spark/nonmatchings/spark_801C5E04", func_801C704C);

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

INCLUDE_ASM("asm/ov_eff_spark/nonmatchings/spark_801C5E04", func_801C7314);

INCLUDE_ASM("asm/ov_eff_spark/nonmatchings/spark_801C5E04", func_801C7608);

s32 func_80029C94_b203(s32 *) asm("func_80029C94");
extern s32 D_801C78CC_b203 asm("D_801C78CC");

void func_801C7828(void) {
    func_80029C94_b203(&D_801C78CC_b203);
}
