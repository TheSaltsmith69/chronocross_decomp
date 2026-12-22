#include "common.h"

s32 func_8002CEB4_b3(s32, s32) asm("func_8002CEB4");
void func_801C6534_b3(void) asm("func_801C6534");
void func_801C7A54_b3(void) asm("func_801C7A54");
void func_801C7CF8_b3(void) asm("func_801C7CF8");
void func_801C5ECC_b3(s32) asm("func_801C5ECC");
void func_801C6000_b3(s32) asm("func_801C6000");

/* Effect entry: mode 0/1/2 run hooks, 0x180/0x181 run the effects, anything else goes to the
 * default handler. Modes 0, 1, 0x180 and 0x181 return `ret` unset (the original returns $s1). */
s32 func_801C5E04(s32 mode, s32 arg1) {
    s32 ret;

    switch (mode) {
    case 0x180:
        func_801C5ECC_b3(arg1);
        break;
    case 0x181:
        func_801C6000_b3(arg1);
        break;
    case 0:
        func_801C6534_b3();
        break;
    case 1:
        func_801C7A54_b3();
        break;
    case 2:
        func_801C7CF8_b3();
        ret = func_8002CEB4_b3(2, arg1);
        break;
    default:
        ret = func_8002CEB4_b3(mode, arg1);
        break;
    }
    return ret;
}

typedef struct { s16 m[3][3]; s32 t[3]; } Mtx_m6;
typedef struct {
    s32 y;
    s32 a;
    s32 x;
    s32 b, c, d;
    u8 pad[0x3F8 - 0x18];
} Part_m6;
s32 *func_8003099C_m6(s32) asm("func_8003099C");
void func_80094140_m6(s32) asm("func_80094140");
void func_80094318_m6(s32) asm("func_80094318");
void func_8009789C_m6(s32, s32, Mtx_m6 *) asm("func_8009789C");
void func_801C7770_m6(s32, Mtx_m6 *) asm("func_801C7770");
extern s32 *D_801C7E50_m6 asm("D_801C7E50");
extern Part_m6 D_801C7E84_m6[] asm("D_801C7E84");
extern s32 D_801CCDE4_m6[] asm("D_801CCDE4");

/* Set up the particle group named by the effect's slot: record its count, fetch the
 * camera, build the group matrix, then reset and place each of its particles. */
void func_801C5ECC(u8 *eff) {
    Mtx_m6 m;
    s32 slot;
    s32 cam;
    s32 *p;
    s32 i;

    slot = *(s16 *)(eff + 8);
    D_801CCDE4_m6[slot] = *(s16 *)(eff + 0xA);
    p = func_8003099C_m6(0);
    cam = *p;
    D_801C7E50_m6 = p;
    func_80094140_m6(cam);
    func_80094318_m6(cam);
    func_8009789C_m6(cam, D_801C7E84_m6[slot].y, &m);
    for (i = 0; i < D_801CCDE4_m6[slot]; i++) {
        Part_m6 *pt = &D_801C7E84_m6[slot * 6 + i];
        pt->a = 0;
        pt->x = *(s16 *)(eff + 4);
        pt->b = 0;
        pt->c = 0;
        pt->d = 0;
        pt->y = *(s16 *)(eff + 0xC);
        func_801C7770_m6(slot * 6 + i, &m);
    }
}

typedef struct { s16 x, y, z, w; } S4_h6000;
typedef struct { s32 x, y, z, w; } V4_h6000;
typedef struct { s32 w0; u8 p[8]; s32 wC, w10, w14; u8 p1[0x20]; S4_h6000 s38; u8 p2[0x3B8]; } En_h6000;
typedef struct { s16 h0, h2, h4, h6, h8, hA, hC, hE, h10; } Ev_h6000;
typedef struct { s32 w0; } Ho_h6000;
extern s32 D_801CCDE4_h6000[] asm("D_801CCDE4");
extern En_h6000 D_801C7E84_h6000[] asm("D_801C7E84");
extern s32 rand_h6000(void) asm("rand");
extern s32 D_801C7E74_h6000 asm("D_801C7E74");
extern s32 D_801C7E78_h6000 asm("D_801C7E78");
extern Ho_h6000 *func_8003099C_h6000(s32) asm("func_8003099C");
extern void func_8009789C_h6000(s32, s32, V4_h6000 *) asm("func_8009789C");
extern Ho_h6000 *D_801C7E50_h6000 asm("D_801C7E50");
extern V4_h6000 D_801CCE44_h6000 asm("D_801CCE44");
void func_801C6000(Ev_h6000 *e)
{
  V4_h6000 a;
  V4_h6000 d;
  S4_h6000 b;
  V4_h6000 c;
  s32 k = e->h8;
  s32 i;
  for (i = 0; i < D_801CCDE4_h6000[k]; i++)
  {
    s32 n = (k * 6) + i;
    if (e->hC > 0)
    {
      if (e)
      {
        D_801C7E84_h6000[n].wC = e->hC;
      }
      else
      {
        D_801C7E84_h6000[n].wC = e->hC;
      }
    }
    D_801C7E84_h6000[n].w10 = e->hA - (rand_h6000() % 20);
    D_801C7E84_h6000[n].w0 = e->h10;
    D_801C7E84_h6000[n].w14 = e->hE;
  }

  D_801C7E74_h6000 = 0;
  D_801C7E78_h6000 = e->h4;
  if (e->hE == 1)
  {
    D_801C7E50_h6000 = func_8003099C_h6000(-1);
    func_8009789C_h6000(D_801C7E50_h6000->w0, 0x10, &a);
    b = D_801C7E84_h6000[0].s38;
    D_801CCE44_h6000.x = a.x - b.x;
    D_801CCE44_h6000.y = a.y - b.y;
    D_801CCE44_h6000.z = a.z - b.z;
    D_801CCE44_h6000.x /= D_801C7E78_h6000;
    D_801CCE44_h6000.y /= D_801C7E78_h6000;
    D_801CCE44_h6000.z /= D_801C7E78_h6000;
    D_801C7E50_h6000 = func_8003099C_h6000(0);
    func_8009789C_h6000(D_801C7E50_h6000->w0, e->h10, &c);
    d.x = a.x - c.x;
    d.y = a.y - c.y;
    d.z = a.z - c.z;
  }
}

typedef struct { s32 w0, w4, w8, wC; } Ch_h6254;
typedef struct { u32 a : 6, b : 1, c : 1, d : 24; } Bf_h6254;
typedef struct { s32 w0, w4; Ch_h6254 *w8; } Hn_h6254;
typedef struct { u8 p[0x7E]; u16 h7E; } Mo_h6254;
typedef struct { Mo_h6254 *w0; u8 p[8]; s16 hC; s16 hE, h10; u8 p1[8]; u8 b1A; } Ob_h6254;
extern Ob_h6254 *D_801C7E50_h6254 asm("D_801C7E50");
extern char D_801C7D8C_h6254[] asm("D_801C7D8C");
extern s32 D_8006AF4C_h6254 asm("D_8006AF4C");
extern s32 func_80044DD4_h6254(void) asm("func_80044DD4");
extern void func_8003332C_h6254(Ch_h6254 *, s32, s32, s32, s32, s32, s32) asm("func_8003332C");
extern void DrawSync_h6254(s32) asm("DrawSync");
extern void func_8003D504_h6254(Ch_h6254 *) asm("func_8003D504");
extern void func_8004582C_h6254(s32) asm("func_8004582C");
extern s32 func_80044924_h6254(s32) asm("func_80044924");
extern void func_8003DB78_h6254(char *) asm("func_8003DB78");
extern Ch_h6254 *func_8003D8F4_h6254(s32, s32, s32) asm("func_8003D8F4");
extern void func_80045F14_h6254(s32, Ch_h6254 *, s32) asm("func_80045F14");
extern void func_8003F884_h6254(Ch_h6254 *, s32) asm("func_8003F884");
extern void func_80041F94_h6254(Ch_h6254 *) asm("func_80041F94");
extern void func_80041EB4_h6254(Ch_h6254 *, s32) asm("func_80041EB4");
extern void func_80040DD0_h6254(Ch_h6254 *) asm("func_80040DD0");
extern void func_800413F8_h6254(Ch_h6254 *) asm("func_800413F8");
extern Ch_h6254 *func_80041F0C_h6254(s32, s32) asm("func_80041F0C");
extern Mo_h6254 *func_80041F6C_h6254(Ch_h6254 *) asm("func_80041F6C");
extern void func_8009B098_h6254(Mo_h6254 *, Mo_h6254 *) asm("func_8009B098");
extern void func_8009B0D8_h6254(Mo_h6254 *, s32, s32) asm("func_8009B0D8");
extern void func_8002E5B8_h6254(void) asm("func_8002E5B8");
extern Ob_h6254 *func_8003099C_h6254(s32) asm("func_8003099C");
extern Ob_h6254 *func_800309D0_h6254(s32) asm("func_800309D0");
extern void func_8002A228_h6254(s32) asm("func_8002A228");
extern void func_80033F20_h6254(Hn_h6254 *) asm("func_80033F20");
extern void func_8002B434_h6254(void) asm("func_8002B434");
void func_801C6254(Hn_h6254 *p) {
    Ch_h6254 *q;
    Mo_h6254 *m;
    Ob_h6254 *o;
    s32 n, i, fl;

    if (func_80044DD4_h6254() == 0) {
        if (p->w4 == 0) {
            if (D_801C7E50_h6254->h10 != 2) {
                func_8003332C_h6254(p->w8, 1, 0x1C0, 0x100, 1, 0x100, 0xEE);
                DrawSync_h6254(0);
            }
            func_8003D504_h6254(p->w8);
            p->w4++;
            func_8004582C_h6254(0xE);
            n = func_80044924_h6254(p->w0 + 3);
            func_8003DB78_h6254(D_801C7D8C_h6254);
            p->w8 = func_8003D8F4_h6254(n + 0x10, 1, 6);
            func_80045F14_h6254(p->w0 + 3, p->w8 + 1, 0);
        } else {
            q = p->w8;
            func_8003F884_h6254(q, 0x10);
            func_80041F94_h6254(q);
            ((Bf_h6254 *)&q->w8)->a = 0xB;
            q->w4 = 0x30746361;
            ((Bf_h6254 *)&q->w8)->c = 1;
            func_80041EB4_h6254(q, D_8006AF4C_h6254);
            q->wC = (s32)(q + 1);
            func_80040DD0_h6254(q);
            func_800413F8_h6254(q);
            q = func_80041F0C_h6254(0x14, 0x30746361);
            if (q != 0) {
                m = func_80041F6C_h6254(q);
                m->h7E |= 1;
                q = func_80041F0C_h6254(0x1A, 0x30746361);
                if (q != 0) {
                    func_8009B098_h6254(m, func_80041F6C_h6254(q));
                    func_8009B0D8_h6254(m, 0x80, 0);
                }
            }
            func_8002E5B8_h6254();
            q = func_80041F0C_h6254(0x1A, 0x6E69616D);
            if (q != 0) {
                i = 0;
                while ((o = func_8003099C_h6254(i)) != 0) {
                    o->hC = 0x80;
                    func_8009B098_h6254(o->w0, func_80041F6C_h6254(q));
                    func_8009B0D8_h6254(o->w0, o->hC, o->b1A);
                    i++;
                }
                i = 0;
                while ((o = func_800309D0_h6254(i)) != 0) {
                    o->hC = 0x80;
                    func_8009B098_h6254(o->w0, func_80041F6C_h6254(q));
                    i++;
                }
            }
            func_8002A228_h6254(0x656E696C);
            func_80033F20_h6254(p);
            func_8002B434_h6254();
            D_801C7E50_h6254 = func_8003099C_h6254(0);
            if (D_801C7E50_h6254->h10 == 2) {
                func_8002A228_h6254(0x3273696D);
            }
        }
    }
}

typedef struct { u8 p[0x22]; s16 h22; u8 p1[6]; u16 h2A; u8 b2C, b2D, b2E, b2F; u8 p2[0x46]; u16 h76; u8 p6[6]; u16 h7E; u8 p3[4]; s32 x84, y84, z84; u8 p4[0x14]; u16 hA4, hA6, hA8, hAA, hAC, hAE; u8 p5[0x96]; u16 h146; } Kz_h6534;
typedef struct { Kz_h6534 *m; s16 h4, h6, h8, hA, hC, hE; } Ac_h6534;
typedef struct { s32 w0, w4; void *w8; } Tk_h6534;
typedef struct { s16 h0, h2; } Oa_h6534;
extern void func_801C6254_h6534() asm("func_801C6254");
extern void func_8002C9C0_h6534(void *) asm("func_8002C9C0");
extern Tk_h6534 *func_8003C630_h6534(s32, void *) asm("func_8003C630");
extern Oa_h6534 *func_80030968_h6534() asm("func_80030968");
extern void func_8004582C_h6534(s32) asm("func_8004582C");
extern void func_8002B41C_h6534() asm("func_8002B41C");
extern s32 func_80044924_h6534(s32) asm("func_80044924");
extern void func_8003DB78_h6534(void *) asm("func_8003DB78");
extern void *func_8003D8F4_h6534(s32, s32, s32) asm("func_8003D8F4");
extern void func_80045F14_h6534(s32, void *, s32) asm("func_80045F14");
extern u8 D_801C7D98_h6534[] asm("D_801C7D98");
extern u8 D_801C7DA4_h6534[] asm("D_801C7DA4");
extern void func_80029C68_h6534(void *) asm("func_80029C68");
extern s32 D_801C7DEC_h6534 asm("D_801C7DEC");
extern Ac_h6534 *func_8003099C_h6534(s32) asm("func_8003099C");
extern Ac_h6534 *func_800309D0_h6534(s32) asm("func_800309D0");
extern Ac_h6534 *D_801C7E50_h6534 asm("D_801C7E50");
extern Kz_h6534 *D_801C7E24_h6534 asm("D_801C7E24");
extern Kz_h6534 *D_801C7E34_h6534[] asm("D_801C7E34");
extern s32 D_801C7E4C_h6534 asm("D_801C7E4C");
extern s32 D_801CCDE4_h6534[] asm("D_801CCDE4");
void func_801C6534(void) {
    Tk_h6534 *t;
    s32 n, i;

    func_8002C9C0_h6534(func_801C6254_h6534);
    t = func_8003C630_h6534(0xC, func_801C6254_h6534);
    t->w4 = 0;
    t->w0 = func_80030968_h6534()->h2 * 3;
    func_8004582C_h6534(0xE);
    func_8002B41C_h6534();
    n = func_80044924_h6534(t->w0 + 2);
    func_8003DB78_h6534(D_801C7D98_h6534);
    t->w8 = func_8003D8F4_h6534(n, 1, 6);
    func_80045F14_h6534(t->w0 + 2, t->w8, 0);
    func_80029C68_h6534(D_801C7DA4_h6534);
    i = 0;
    D_801C7DEC_h6534 = 0;
    D_801C7E50_h6534 = func_8003099C_h6534(0);
    D_801C7E24_h6534 = D_801C7E50_h6534->m;
    while ((D_801C7E50_h6534 = func_800309D0_h6534(i)) != 0) {
        D_801C7E34_h6534[i] = D_801C7E50_h6534->m;
        i++;
    }
    D_801C7E4C_h6534 = i;
    for (i = 0x13; i >= 0; i--) {
        D_801CCDE4_h6534[i] = 0;
    }
}

void func_801C6674(u8 *arg0)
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

typedef struct { s16 x, y, z, pad; } Vec_d;
typedef struct { Vec_d p; u8 pad8[8]; } Node_d;

/* Squared length of the segment from node N-1 to node N; -1 for the first node. */
s32 func_801C66A8(Node_d *nodes, s32 n) {
    Vec_d d;

    if (n == 0) {
        return -1;
    }
    d.x = nodes[n - 1].p.x - nodes[n].p.x;
    d.y = nodes[n - 1].p.y - nodes[n].p.y;
    d.z = nodes[n - 1].p.z - nodes[n].p.z;
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

s32 func_801C6744(u8 *arg0, s32 arg1) {
    s16 v[4];
    u8 *a;

    a = (u8 *)(arg1 * 16 + (s32)arg0);
    arg0 = a + 0x10;
    v[0] = *(u16 *)arg0 - *(u16 *)a;
    v[1] = *(u16 *)(arg0 + 2) - *(u16 *)(a + 2);
    v[2] = *(u16 *)(arg0 + 4) - *(u16 *)(a + 4);
    return v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
}

s32 func_801C66A8_b33(s32, s32) asm("func_801C66A8");
s32 func_801C67D0(s32 arg0, s32 arg1, s32 arg2) {
    if (arg2 == 0) {
        return -1;
    }
    return func_801C66A8_b33(arg0, arg2) >= arg1;
}

/* near-twin of func_801C6530 (0 immediates changed) */
typedef struct { s16 vx, vy, vz, pad; } SVec_n4;
typedef struct { SVec_n4 p; u8 pad[8]; } Node_n4;
s32 func_801C63C8_n4_1C66A8_b708(Node_n4 *, s32) asm("func_801C66A8");
s32 SquareRoot0_n4_b708(s32) asm("SquareRoot0");
/* Pulls node i to exactly `len` away from node i - 1, along the line between them; -1 for the
   first node (otherwise no return value, as in the original). */
s32 func_801C6810(Node_n4 *nodes, s32 len, s32 i) {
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
    scale = (len << 12) / SquareRoot0_n4_b708(func_801C63C8_n4_1C66A8_b708(nodes, i));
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
s32 func_801C6464_m4_1C6744_b718(Node_m4 *, s32) asm("func_801C6744");
s32 SquareRoot0_m4_b718(s32) asm("SquareRoot0");
/* Pulls node i to exactly `len` away from node i + 1, along the line between them. */
void func_801C6958(Node_m4 *nodes, s32 len, s32 i) {
    SVec_m4 b;
    SVec_m4 a;
    SVec_m4 d;
    s32 scale;

    a = nodes[i].p;
    b = nodes[i + 1].p;
    d.vx = a.vx - b.vx;
    d.vy = a.vy - b.vy;
    d.vz = a.vz - b.vz;
    scale = (len << 12) / SquareRoot0_m4_b718(func_801C6464_m4_1C6744_b718(nodes, i));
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
extern s16 D_1F800010_m3_b719 asm("D_1F800010");
extern Vec_m3 D_801CCB3C_m3_1CCE34_b719 asm("D_801CCE34");
void func_801C63A4_m3_1C6810_b719(Part_m3 *, s32, s32) asm("func_801C6810");
/* Particle step: head snaps to ORIGIN, the rest move by their velocity plus gravity, then update. */
void func_801C6A90(Part_m3 *parts, s32 arg1, s32 grav, Vec_m3 *origin) {
    Vec_m3 d;
    s32 i;

    d.x = D_801CCB3C_m3_1CCE34_b719.x - origin->x;
    d.y = D_801CCB3C_m3_1CCE34_b719.y - origin->y;
    d.z = D_801CCB3C_m3_1CCE34_b719.z - origin->z;
    parts->p = *origin;
    for (i = 1; i < 0x3C; i++) {
        parts[i].p.y += grav * D_1F800010_m3_b719;
        parts[i].p.x += parts[i].v.x;
        parts[i].p.y += parts[i].v.y;
        parts[i].p.z += parts[i].v.z;
        func_801C63A4_m3_1C6810_b719(parts, arg1, i);
    }
}

typedef struct { s16 x, y, z, pad; } Vec_h6BB0;
typedef struct { Vec_h6BB0 p; Vec_h6BB0 v; } Part_h6BB0;
extern s16 D_1F800010_h6BB0 asm("D_1F800010");
extern Vec_h6BB0 D_801CCE34_h6BB0 asm("D_801CCE34");
void func_801C6810_h6BB0(Part_h6BB0 *, s32, s32) asm("func_801C6810");
/* Particle step: head snaps to ORIGIN, the rest move by their velocity plus gravity, then update. */
void func_801C6BB0(Part_h6BB0 *parts, s32 arg1, s32 grav, Vec_h6BB0 *origin) {
    Vec_h6BB0 d;
    s32 i;

    d.x = D_801CCE34_h6BB0.x - origin->x;
    d.y = D_801CCE34_h6BB0.y - origin->y;
    d.z = D_801CCE34_h6BB0.z - origin->z;
    parts->p = *origin;
    for (i = 1; i < 0x3B; i++) {
        parts[i].p.y += grav * D_1F800010_h6BB0;
        parts[i].p.x += parts[i].v.x;
        parts[i].p.y += parts[i].v.y;
        parts[i].p.z += parts[i].v.z;
        func_801C6810_h6BB0(parts, arg1, i);
    }
}

/* near-twin of func_801C6864 (0 immediates changed) */
typedef struct { s16 x, y, z, pad; } Vec_t;
extern Vec_t D_801CCB3C_b1_1CCE34_b702 asm("D_801CCE34");
void func_801C64EC_t_b1_1C6958_b702(Vec_t *, s32, s32) asm("func_801C6958");
/* Particle trail: particles 58..1 follow the one before them, then the head moves to ORIGIN. */
void func_801C6CD0(Vec_t *parts, s32 arg1, s32 arg2, Vec_t *origin) {
    Vec_t d;
    s32 i;

    d.x = D_801CCB3C_b1_1CCE34_b702.x - origin->x;
    d.y = D_801CCB3C_b1_1CCE34_b702.y - origin->y;
    d.z = D_801CCB3C_b1_1CCE34_b702.z - origin->z;
    for (i = 0x3A; i > 0; i--) {
        func_801C64EC_t_b1_1C6958_b702(parts, arg1, i);
    }
    *parts = *origin;
}

typedef struct { s16 vx, vy, vz, pad; } SVec_r6;
typedef struct { u16 vx, vy, vz, pad; } UVec_r6;
typedef struct { SVec_r6 pos; UVec_r6 vel; } RopePt_r6;
void func_801C6958_r6(RopePt_r6 *, s32, s32) asm("func_801C6958");
extern SVec_r6 D_801CCE34_r6 asm("D_801CCE34");
extern s16 D_1F800010_r6 asm("D_1F800010");

/* Step the rope: integrate each point (gravity on Y), let func_801C6958 apply the
 * link constraints, recompute velocities from the move, then pin the end point. */
void func_801C6D88(RopePt_r6 *pts, s32 arg1, s32 gravity, SVec_r6 *anchor) {
    SVec_r6 d;
    SVec_r6 old;
    RopePt_r6 *p;
    s32 i;
    s16 dt;
    s32 dx, dy, vy, dz;
    u16 g;

    d.vx = D_801CCE34_r6.vx - anchor->vx;
    d.vy = D_801CCE34_r6.vy - anchor->vy;
    d.vz = D_801CCE34_r6.vz - anchor->vz;
    for (i = 58; i >= 0; i--) {
        p = &pts[i];
        old = p->pos;
        dy = gravity * D_1F800010_r6;
        g = D_1F800010_r6;
        dx = p->vel.vx * g;
        dz = p->vel.vz * g;
        vy = p->vel.vy * g;
        p->pos.vy += dy;
        p->pos.vx += dx;
        p->pos.vz += dz;
        p->pos.vy += vy;
        func_801C6958_r6(pts, arg1, i);
        dt = D_1F800010_r6;
        if (dt != 0) {
            p->vel.vx = (p->pos.vx - old.vx) / dt >> 1;
            p->vel.vy = (p->pos.vy - old.vy) / dt >> 1;
            p->vel.vz = (p->pos.vz - old.vz) / dt >> 1;
        }
    }
    pts[59].pos = *anchor;
}

typedef struct { s16 x, y, z, w; } S4_h6F74;
typedef struct { S4_h6F74 p; s16 vx, vy, vz, vw; } Sg_h6F74;
extern S4_h6F74 D_801CCE34_h6F74 asm("D_801CCE34");
extern s16 D_1F800010_h6F74 asm("D_1F800010");
extern void func_801C6958_h6F74(Sg_h6F74 *, s32, s32) asm("func_801C6958");
extern void func_801C6810_h6F74(Sg_h6F74 *, s32, s32) asm("func_801C6810");
void func_801C6F74(Sg_h6F74 *a, s32 b, s32 c, S4_h6F74 *d) {
    S4_h6F74 v;
    S4_h6F74 o;
    s32 i;

    v.x = D_801CCE34_h6F74.x - d->x;
    v.y = D_801CCE34_h6F74.y - d->y;
    v.z = D_801CCE34_h6F74.z - d->z;
    for (i = 0x3A; i >= 0; i--) {
        o = a[i].p;
        if (i == 0) {
            a->p.y += c * D_1F800010_h6F74 * 10;
        } else {
            a[i].p.y += c * D_1F800010_h6F74;
        }
        a[i].p.x += a[i].vx * D_1F800010_h6F74;
        a[i].p.y += a[i].vy * D_1F800010_h6F74;
        a[i].p.z += a[i].vz * D_1F800010_h6F74;
        if (a[i].p.y >= 0) {
            a[i].p.y = 0;
        }
        func_801C6958_h6F74(a, b, i);
        if (D_1F800010_h6F74 != 0) {
            if (i != 0) {
                a[i].vx = (a[i].p.x - o.x) / D_1F800010_h6F74 >> 1;
                a[i].vy = (a[i].p.y - o.y) / D_1F800010_h6F74 >> 1;
                a[i].vz = (a[i].p.z - o.z) / D_1F800010_h6F74 >> 1;
            } else {
                a->vx = (a->p.x - o.x) / D_1F800010_h6F74 * 3 >> 2;
                a->vy = (a->p.y - o.y) / D_1F800010_h6F74 * 3 >> 2;
                a->vz = (a->p.z - o.z) / D_1F800010_h6F74 * 3 >> 2;
            }
        }
    }
    a[0x3B].p = *d;
    for (i = 1; i < 0x3A; i++) {
        func_801C6810_h6F74(a, b, i);
    }
}

typedef struct { s16 x, y, z, w; } S4_h7254;
typedef struct { S4_h7254 p; s16 vx, vy, vz, vw; } Sg_h7254;
typedef struct { s32 x, y, z, w; } V4_h7254;
typedef struct { s32 *w0; } Ac_h7254;
extern s32 D_801C7E74_h7254 asm("D_801C7E74");
extern s32 D_801C7E78_h7254 asm("D_801C7E78");
extern V4_h7254 D_801CCE44_h7254 asm("D_801CCE44");
extern Ac_h7254 *func_8003099C_h7254(s32) asm("func_8003099C");
extern Ac_h7254 *D_801C7E50_h7254 asm("D_801C7E50");
extern void func_8009789C_h7254(s32 *, s32, V4_h7254 *) asm("func_8009789C");
extern s16 D_1F800010_h7254 asm("D_1F800010");
extern void func_801C6958_h7254(Sg_h7254 *, s32, s32) asm("func_801C6958");
extern void func_801C6810_h7254(Sg_h7254 *, s32, s32) asm("func_801C6810");
void func_801C7254(Sg_h7254 *a, s32 b, s32 c, S4_h7254 *d) {
    V4_h7254 q;
    S4_h7254 o;
    s32 i;

    a[0x3B].p = *d;
    if (D_801C7E74_h7254 < D_801C7E78_h7254) {
        a->p.y += D_801CCE44_h7254.y * D_1F800010_h7254;
        a->p.x += D_801CCE44_h7254.x * D_1F800010_h7254;
        a->p.z += D_801CCE44_h7254.z * D_1F800010_h7254;
    } else {
        D_801C7E50_h7254 = func_8003099C_h7254(-1);
        func_8009789C_h7254(D_801C7E50_h7254->w0, 0x10, &q);
        a->p.x = q.x;
        a->p.y = q.y;
        a->p.z = q.z;
    }
    for (i = 1; i < 0x3A; i++) {
        o = a[i].p;
        a[i].p.y += c * D_1F800010_h7254;
        a[i].p.x += a[i].vx * D_1F800010_h7254;
        a[i].p.z += a[i].vz * D_1F800010_h7254;
        a[i].p.y += a[i].vy * D_1F800010_h7254;
        func_801C6810_h7254(a, b, i);
        if (D_1F800010_h7254 != 0) {
            a[i].vx = (a[i].p.x - o.x) / D_1F800010_h7254 >> 1;
            a[i].vy = (a[i].p.y - o.y) / D_1F800010_h7254 >> 1;
            a[i].vz = (a[i].p.z - o.z) / D_1F800010_h7254 >> 1;
        }
    }
    for (i = 0x3A; i > 0; i--) {
        o = a[i].p;
        a[i].p.y += c * D_1F800010_h7254;
        a[i].p.x += a[i].vx * D_1F800010_h7254;
        a[i].p.z += a[i].vz * D_1F800010_h7254;
        a[i].p.y += a[i].vy * D_1F800010_h7254;
        func_801C6958_h7254(a, b, i);
    }
}

typedef struct { s16 x, y, z, w; s32 q[2]; } Pt_h7574;
typedef struct { u8 p[3]; u8 len; u8 r0, g0, b0, code; s32 xy0; u8 r1, g1, b1, p1; s32 xy1; } Ln_h7574;
typedef struct { u8 p[3]; u8 len; u32 c; } Dm_h7574;
extern s32 rand_h7574(void) asm("rand");
extern void *D_8007ED6C_h7574 asm("D_8007ED6C");
extern void SetRotMatrix_h7574(void *) asm("SetRotMatrix");
extern void SetTransMatrix_h7574(void *) asm("SetTransMatrix");
extern s32 RotTransPers_h7574(Pt_h7574 *, s32 *, s32 *, s32 *) asm("RotTransPers");
extern s32 D_800A1204_h7574 asm("D_800A1204");
extern void func_80011474_h7574(void *, s32) asm("func_80011474");
extern void AddPrim_h7574(s32 *, void *) asm("AddPrim");
typedef struct { u8 p[0x14]; u8 *w14; } Sp_h7574;
#define D_1F800014 (sp->w14)
void func_801C7574(Pt_h7574 *a, s32 *ot) {
    s32 p, flag;
    s32 dir, cnt, i, mx;
    Sp_h7574 *sp;
    u32 v, old, z;
    Ln_h7574 *l;
    Dm_h7574 *d;

    cnt = 0;
    dir = 1;
    v = (rand_h7574() % 10) * 10 + 0x300;
    SetRotMatrix_h7574(D_8007ED6C_h7574);
    SetTransMatrix_h7574(D_8007ED6C_h7574);
    mx = 12;
    i = 0;
    sp = (Sp_h7574 *)0x1F800000;
    for (; i < 0x3B; i++, cnt++) {
        old = v;
        if (dir) {
            v -= 0x15;
        } else {
            v += 0x15;
        }
        if (cnt > mx) {
            if (dir == 0) {
                dir = 1;
            } else {
                dir = 0;
            }
            cnt = 0;
        }
        l = (Ln_h7574 *)D_1F800014;
        D_1F800014 = (u8 *)(l + 1);
        z = (u32)(RotTransPers_h7574(&a[i], &l->xy0, &p, &flag) + RotTransPers_h7574(&a[i + 1], &l->xy1, &p, &flag)) >> 1;
        z >>= D_800A1204_h7574;
        l->len = 4;
        l->code = 0x50;
        l->r0 = old >> 4;
        l->g0 = old >> 4;
        l->b0 = old >> 4;
        l->r1 = v >> 4;
        l->g1 = v >> 4;
        l->b1 = v >> 4;
        func_80011474_h7574(l, 3);
        AddPrim_h7574(&ot[z], l);
        d = (Dm_h7574 *)D_1F800014;
        D_1F800014 = (u8 *)(d + 1);
        d->len = 1;
        d->c = 0xE1000220;
        AddPrim_h7574(&ot[z], d);
    }
}

extern u8 D_801C7E84_b25[] asm("D_801C7E84");
void func_801C7770(s32 arg0, u8 *arg1) {
    s32 i;
    u8 *base;
    s32 o;
    u8 *e;

    i = 0;
    base = D_801C7E84_b25;
    o = arg0 * 0x3F8;
    do {
        e = (u8 *)o + (s32)base;
        *(u16 *)(e + 0x38) = *(u16 *)arg1;
        *(u16 *)(e + 0x3A) = *(u16 *)(arg1 + 4);
        *(u16 *)(e + 0x3C) = *(u16 *)(arg1 + 8);
        *(s16 *)(e + 0x40) = 0;
        *(s16 *)(e + 0x42) = 0;
        *(s16 *)(e + 0x44) = 0;
        o += 0x10;
        i++;
    } while (i < 0x3C);
}

typedef struct { s16 vx, vy, vz, pad; } SVec_w6;
typedef struct { s32 vx, vy, vz, pad; } Vec_w6;
typedef struct { SVec_w6 pos; s32 pad[2]; } Trail_w6;
typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x10];
    SVec_w6 pos;
    s32 vx, vy, vz;
    s32 pad2C;
    s32 active;
    s32 life;
    Trail_w6 trail[60];
} Beam_w6;
void func_80094140_w6(s32) asm("func_80094140");
void func_80094318_w6(s32) asm("func_80094318");
void func_8009789C_w6(s32, s32, Vec_w6 *) asm("func_8009789C");
s32 SquareRoot0(s32);
extern s32 D_801C7DF4;
extern s32 D_801C7E24;
extern s32 D_801C7E34_w6[] asm("D_801C7E34");
extern Beam_w6 D_801C7E84_w6[] asm("D_801C7E84");

/* Launch beam `slot`: start at joint 7 of model D_801C7E24, aim at joint 16 of the
 * slot's model over 700 steps, fill its trail with the start point and set its life. */
void func_801C77CC(s32 slot) {
    SVec_w6 to;
    SVec_w6 from;
    u8 unused[24];
    Vec_w6 v;
    s32 dx, dy, dz;
    s32 dist;
    s32 i;

    func_80094140_w6(D_801C7E34_w6[slot]);
    func_80094318_w6(D_801C7E34_w6[slot]);
    func_8009789C_w6(D_801C7E34_w6[slot], 16, &v);
    to.vx = v.vx;
    to.vy = v.vy;
    to.vz = v.vz;
    func_80094140_w6(D_801C7E24);
    func_80094318_w6(D_801C7E24);
    func_8009789C_w6(D_801C7E24, 7, &v);
    from.vx = v.vx;
    from.vy = v.vy;
    from.vz = v.vz;
    D_801C7E84_w6[slot].vx = ((to.vx - from.vx) << 12) / 700;
    D_801C7E84_w6[slot].vy = ((to.vy - from.vy) << 12) / 700;
    D_801C7E84_w6[slot].vz = ((to.vz - from.vz) << 12) / 700;
    D_801C7E84_w6[slot].pos = from;
    dx = to.vx - from.vx;
    dy = to.vy - from.vy;
    dz = to.vz - from.vz;
    dist = SquareRoot0(dx * dx + dy * dy + dz * dz);
    D_801C7DF4 = dist / 120;
    for (i = 0; i < 60; i++) {
        D_801C7E84_w6[slot].trail[i].pos = from;
    }
    D_801C7E84_w6[slot].f4 = 0;
    D_801C7E84_w6[slot].active = 1;
    D_801C7E84_w6[slot].life = (dist - 100) / 10000;
}

typedef struct { s16 x, y, z, w; } S4_h7A54;
typedef struct { s32 x, y, z, w; } V4_h7A54;
typedef struct { u8 p[0x7E]; u16 h7E; u8 p1[0x164]; s32 w1E4[2]; s32 w1EC; } Mo_h7A54;
typedef struct { Mo_h7A54 *w0; u8 p[0xC]; s16 h10; } Ac_h7A54;
typedef struct { s32 w0, w4, w8, wC, w10, w14; u8 p[0x20]; u8 a38[0x3C0]; } En_h7A54;
extern s32 D_801C7DEC_h7A54 asm("D_801C7DEC");
extern s16 D_1F800010_h7A54 asm("D_1F800010");
extern Ac_h7A54 *func_8003099C_h7A54(s32) asm("func_8003099C");
extern Ac_h7A54 *D_801C7E50_h7A54 asm("D_801C7E50");
extern void func_80096888_h7A54(Mo_h7A54 *) asm("func_80096888");
extern void func_80094140_h7A54(Mo_h7A54 *) asm("func_80094140");
extern void func_80094318_h7A54(Mo_h7A54 *) asm("func_80094318");
extern void func_80097918_h7A54(Mo_h7A54 *, void *, void *) asm("func_80097918");
extern s32 D_801CCDE4_h7A54[] asm("D_801CCDE4");
extern En_h7A54 D_801C7E84_h7A54[] asm("D_801C7E84");
extern Mo_h7A54 *D_801C7E24_h7A54 asm("D_801C7E24");
extern void func_8009789C_h7A54(Mo_h7A54 *, s32, V4_h7A54 *) asm("func_8009789C");
extern void func_801C6D88_h7A54(void *, s32, s32, S4_h7A54 *) asm("func_801C6D88");
extern s32 D_801C7E74_h7A54 asm("D_801C7E74");
extern void func_801C7254_h7A54(void *, s32, s32, S4_h7A54 *) asm("func_801C7254");
extern void func_801C7574_h7A54(void *, s32) asm("func_801C7574");
extern s32 D_8007EE0C_h7A54 asm("D_8007EE0C");
extern V4_h7A54 D_801C7E14_h7A54 asm("D_801C7E14");
void func_801C7A54(void) {
    S4_h7A54 v;
    u8 pad[16];
    V4_h7A54 q;
    Mo_h7A54 *o;
    Ac_h7A54 *r;
    s32 i, j;

    D_801C7DEC_h7A54 += D_1F800010_h7A54;
    r = func_8003099C_h7A54(-1);
    D_801C7E50_h7A54 = r;
    if (r != 0) {
        o = r->w0;
        if (o->h7E != 0) {
            func_80096888_h7A54(o);
            func_80094140_h7A54(o);
            func_80094318_h7A54(o);
            func_80097918_h7A54(o, o->w1E4, &o->w1EC);
        }
    }
    D_801C7E50_h7A54 = func_8003099C_h7A54(0);
    if (D_801C7E50_h7A54->h10 == 2) {
        o->h7E = 1;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < D_801CCDE4_h7A54[i]; j++) {
            s32 k = i * 6 + j;
            D_801C7E84_h7A54[k].w4 += D_1F800010_h7A54;
            if (D_801C7E84_h7A54[k].w4 > D_801C7E84_h7A54[k].w8) {
                D_801CCDE4_h7A54[i] = 0;
            }
            func_80094140_h7A54(D_801C7E24_h7A54);
            func_80094318_h7A54(D_801C7E24_h7A54);
            func_8009789C_h7A54(D_801C7E24_h7A54, D_801C7E84_h7A54[k].w0, &q);
            v.x = q.x;
            v.y = q.y;
            v.z = q.z;
            switch (D_801C7E84_h7A54[k].w14) {
            case 0:
                func_801C6D88_h7A54(D_801C7E84_h7A54[k].a38, D_801C7E84_h7A54[k].wC, D_801C7E84_h7A54[k].w10, &v);
                break;
            case 1:
                D_801C7E74_h7A54 += D_1F800010_h7A54;
                func_801C7254_h7A54(D_801C7E84_h7A54[k].a38, D_801C7E84_h7A54[k].wC, D_801C7E84_h7A54[k].w10, &v);
                break;
            }
            func_801C7574_h7A54(D_801C7E84_h7A54[k].a38, D_8007EE0C_h7A54);
        }
    }
    if (D_1F800010_h7A54 != 0) {
        D_801C7E14_h7A54 = q;
    }
}

s32 func_80029C94_b188(s32 *) asm("func_80029C94");
extern s32 D_801C7DA4_b188 asm("D_801C7DA4");

void func_801C7CF8(void) {
    func_80029C94_b188(&D_801C7DA4_b188);
}
