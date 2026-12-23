#include "common.h"

typedef struct {
    u8 pad0[0x2DE7];
    u8 unk2DE7;
    u8 pad2DE8[0x30AC - 0x2DE8];
    s16 unk30AC;
    s16 unk30AE;
    s32 unk30B0;
} Unk8006EBC8;
extern Unk8006EBC8 D_8006EBC8;

typedef struct { s32 id; s32 ptr; } P191D4;
extern P191D4 D_8006EA98_z1[] asm("D_8006EA98");
extern s32 D_8006EA88_z1 asm("D_8006EA88");
extern s32 D_8007240C_z1 asm("D_8007240C");
extern s32 D_80072398_z1 asm("D_80072398");
extern u8 D_8006401C_z1 asm("D_8006401C");
void f_4582C_z1(s32) asm("func_8004582C");
s32 f_44924_z1(s32) asm("func_80044924");
void f_3D070_z1(s32, s32) asm("func_8003D070");
s32 f_3D8F4_z1(s32, s32, s32) asm("func_8003D8F4");
void f_46698_z1(void *, s32) asm("func_80046698");
void func_800191D4(void) {
    s32 n;
    s32 v;
    f_4582C_z1(6);
    f_3D070_z1(f_44924_z1(0xC), 0x801EE000);
    D_8006EA88_z1 = f_3D8F4_z1(f_44924_z1(0xB), 1, 3);
    D_8006EA98_z1[0].id = 0xB;
    D_8006EA98_z1[0].ptr = D_8006EA88_z1;
    D_8006EA98_z1[1].id = 0xC;
    D_8006EA98_z1[1].ptr = 0x801EE000;
    n = 0;
    if (D_8006401C_z1 != 0xFF) {
        D_8007240C_z1 = f_3D8F4_z1(f_44924_z1(0xD), 1, 3);
        D_8006EA98_z1[2].id = 0xD;
        D_8006EA98_z1[2].ptr = D_8007240C_z1;
        D_80072398_z1 = f_3D8F4_z1(f_44924_z1(0xE), 1, 3);
        D_8006EA98_z1[3].id = 0xE;
        D_8006EA98_z1[3].ptr = D_80072398_z1;
        n = 2;
    }
    D_8006EA98_z1[n + 2].id = 0;
    D_8006EA98_z1[n + 2].ptr = 0;
    f_46698_z1(D_8006EA98_z1, 0x80);
}

typedef struct { s16 x, y, w, h; } Rc_h92E8;
extern u8 D_8006B479_h92E8 asm("D_8006B479");
extern u8 D_8006EBC0_h92E8 asm("D_8006EBC0");
extern void func_801F2F34_h92E8(void) asm("func_801F2F34");
extern u8 D_8006401C_h92E8 asm("D_8006401C");
extern s32 D_8007240C_h92E8 asm("D_8007240C");
extern void func_8003D504_h92E8(s32) asm("func_8003D504");
extern void func_8004582C_h92E8(s32) asm("func_8004582C");
extern s32 func_80044924_h92E8(s32) asm("func_80044924");
extern s32 func_80042AE0_h92E8 asm("func_80042AE0");
extern void func_8003DB84_h92E8(s32) asm("func_8003DB84");
extern s32 D_8006EA88_h92E8 asm("D_8006EA88");
extern void memmove_h92E8(s32, s32, s32) asm("memmove");
extern u16 D_8006EBBE_h92E8 asm("D_8006EBBE");
extern void func_8003CB78_h92E8(s32, s32) asm("func_8003CB78");
extern s32 D_80064004_h92E8 asm("D_80064004");
extern void func_8003B13C_h92E8(s32, s32) asm("func_8003B13C");
extern s32 VSync_h92E8(s32) asm("VSync");
extern void func_8003FA64_h92E8(void) asm("func_8003FA64");
extern void func_801F2E44_h92E8(void) asm("func_801F2E44");
extern void func_801F2B40_h92E8(void) asm("func_801F2B40");
extern void func_801EE364_h92E8(void) asm("func_801EE364");
extern void func_801F2D90_h92E8(void) asm("func_801F2D90");
extern void func_800AA1CC_h92E8(void) asm("func_800AA1CC");
extern void func_800C4500_h92E8(void) asm("func_800C4500");
extern void func_801F23F0_h92E8(void) asm("func_801F23F0");
extern void ClearImage_h92E8(Rc_h92E8 *, s32, s32, s32) asm("ClearImage");
void func_800192E8(void)
{
  Rc_h92E8 r;
  s32 n;
  s32 k;
  D_8006B479_h92E8 = 1;
  if (D_8006EBC0_h92E8 != 0)
  {
    func_801F2F34_h92E8();
  }
  if (D_8006401C_h92E8 != 0xFF)
  {
    func_8003D504_h92E8(D_8007240C_h92E8);
  }
  func_8004582C_h92E8(6);
  n = func_80044924_h92E8(0xB) + 3;
  n = n & (~3);
  func_8003DB84_h92E8(func_80042AE0_h92E8 + n);
  memmove_h92E8(func_80042AE0_h92E8, D_8006EA88_h92E8, n);
  func_8003D504_h92E8(D_8006EA88_h92E8);
  k = 0x1020;
  if (D_8006EBBE_h92E8 == 0x3CE)
  {
    k = 0x11A0;
  }
  if (D_8006EBBE_h92E8 == 0x4F)
  {
    k = 0x11A0;
  }
  n = k * 40;
  func_8003CB78_h92E8(n, 0);
  D_80064004_h92E8 = 0;
  k = 0xC000;
  if (D_8006EBBE_h92E8 == 0x3D8)
  {
    k = 0x13000;
  }
  if (D_8006EBBE_h92E8 == 0x2F1)
  {
    k = 0x13000;
  }
  if (D_8006EBBE_h92E8 == 0x359)
  {
    k = 0x13000;
  }
  func_8003B13C_h92E8(k, 0);
  VSync_h92E8(0);
  func_8003FA64_h92E8();
  if (D_8006EBC0_h92E8 != 0)
  {
    func_801F2E44_h92E8();
  }
  func_801F2B40_h92E8();
  func_801EE364_h92E8();
  func_801F2D90_h92E8();
  if (D_8006EBC0_h92E8 != 0)
  {
    func_800AA1CC_h92E8();
  }
  func_8003D504_h92E8(0x801EE000);
  func_800C4500_h92E8();
  VSync_h92E8(0);
  func_8003FA64_h92E8();
  func_801F23F0_h92E8();
  r.x = 0;
  r.y = 0;
  r.w = 0x280;
  r.h = 0xF0;
  ClearImage_h92E8(&r, 0, 0, 0);
  VSync_h92E8(0);
  func_8003FA64_h92E8();
  D_8006EBC0_h92E8 = 0;
  func_8003D504_h92E8(0x801EA000);
  VSync_h92E8(0);
  func_8003FA64_h92E8();
  VSync_h92E8(0);
}

typedef struct { u32 lo : 4; u32 hi : 4; u32 rest : 24; } Bf19510;
extern Bf19510 D_8006CE2C_b asm("D_8006CE2C");
void f_192E8_a(void) asm("func_800192E8");
void func_80019510(void) {
    f_192E8_a();
    D_8006CE2C_b.hi = 0xA;
    D_8006CE2C_b.lo = 0xB;
}

typedef struct { u8 d[0x4000]; } B19550;
typedef struct { u32 lo : 4; u32 hi : 4; u32 rest : 24; } W19550;
extern u8 D_8006401C_y2 asm("D_8006401C");
extern B19550 *D_8007240C_y2 asm("D_8007240C");
extern B19550 D_80072680_y2 asm("D_80072680");
extern s32 D_80072398_y2 asm("D_80072398");
extern s32 D_80076684_y2 asm("D_80076684");
extern W19550 D_8006CE2C_y2 asm("D_8006CE2C");
void f_191D4_y2(void) asm("func_800191D4");
s32 f_44DD4_y2(void) asm("func_80044DD4");
void f_4AC00_y2(s32, s32) asm("func_8004AC00");
s32 VSync_y2(s32) asm("VSync");
s32 f_4A030_y2(void *) asm("func_8004A030");
void f_3D504_y2(s32) asm("func_8003D504");
void f_192E8_y2(void) asm("func_800192E8");
void f_4A058_y2(s32) asm("func_8004A058");
void func_80019550(void) {
    D_8006401C_y2 = 0;
    f_191D4_y2();
    while (f_44DD4_y2() != 0) {
    }
    D_80072680_y2 = *D_8007240C_y2;
    f_4AC00_y2(D_80072398_y2, 1);
    VSync_y2(2);
    D_80076684_y2 = f_4A030_y2(&D_80072680_y2);
    f_3D504_y2(D_80072398_y2);
    f_192E8_y2();
    f_4A058_y2(D_80076684_y2);
    D_8006CE2C_y2.hi = 5;
    D_8006CE2C_y2.lo = 0xB;
}

extern u16 D_8006EBB6;
extern u8 D_80064030[];

u16 func_80019690(u16 lo, u16 hi) {
    s32 range;
    if (lo == 0xFFFF) {
        return 0xFFFF;
    }
    if (hi == 0) {
        return 0;
    }
    if (lo == hi) {
        return lo;
    }
    if (hi >= 0x100) {
        range = hi - lo;
        if (range > 0xFFFE) {
            return rand();
        }
        return lo + (u16)rand() % (range + 1);
    }
    if (++D_8006EBB6 >= 0x100) {
        D_8006EBB6 = 0;
    }
    return lo + D_80064030[D_8006EBB6] % (hi - lo + 1);
}

typedef struct {
    s32 count;
    s32 offsets[1];
} Unk8005783C;
extern Unk8005783C D_8005783C;
u8 *func_80019794(s32 arg0, s32 arg1) {
    u8 *p = (u8 *)&D_8005783C + D_8005783C.offsets[arg0];
    return p + ((u16 *)p)[arg1];
}

typedef struct Ent800197C0 {
    u8 pad0[3];
    u8 unk3;
    u8 pad4[0x2C];
    u16 unk30[8];
    u16 unk40[0x30];
    u8 padA0[0x2C];
} Ent800197C0;
typedef struct G800197C0 {
    Ent800197C0 ent[0x2C];
    u8 pad2310[0x30AC - 0x2310];
    s16 n;
    s16 pad30AE;
    s32 pad30B0;
    u16 masks[0x2C][8];
    u8 unk3374[0x420];
} G800197C0;
extern G800197C0 D_8006EBC8_h asm("D_8006EBC8");
extern s32 D_8006EB20[];
extern s32 D_8006EB50;
void func_8004582C(s32);
s32 func_80044924(s32);
s32 func_8003D8F4(s32, s32, s32);
void func_80046698(s32 *, s32);
void func_80044EE0(s32);
void func_8003D504(s32);

void func_800197C0(u8 load) {
    s32 i;
    s32 j;
    s32 b;
    s32 k;
    u8 *data;
    u8 v;
    Ent800197C0 *e;
    u16 *m;
    if (load) {
        func_8004582C(6);
        D_8006EB50 = func_8003D8F4(func_80044924(0x7F), 1, 3);
        D_8006EB20[0] = 0x7F;
        D_8006EB20[1] = D_8006EB50;
        D_8006EB20[2] = 0;
        D_8006EB20[3] = 0;
        func_80046698(D_8006EB20, 0x80);
        func_80044EE0(0);
    }
    for (i = 0; i < 0x2C; i++) {
        e = &D_8006EBC8_h.ent[i];
        m = D_8006EBC8_h.masks[i];
        for (j = 0; j < D_8006EBC8_h.n; j++) {
            v = ((u8 *)D_8006EB50)[e->unk3 + j * 8];
            if (v != 0xFF) {
                m[(u8)(v / 10)] |= 1 << (v % 10);
            }
        }
        for (j = 0; j < 0x30; j++) {
            e->unk40[j] |= 0x4000;
        }
        for (j = 0, k = 0; j < 8; j++) {
            for (b = 0; b < 10; b++) {
                if ((e->unk30[j] >> b) & 1) {
                    if ((m[j] >> b) & 1) {
                        e->unk40[k] &= 0xBFFF;
                    } else {
                        e->unk40[k] |= 0x4000;
                    }
                    k++;
                }
            }
        }
    }
    if (!load) {
        u8 *p;
        u8 c = 0x55;
        i = 0x41F;
        for (p = (u8 *)&D_8006EBC8_h + i; i >= 0; i--) {
            p[0x3374] = c;
            p--;
        }
    } else {
        func_8003D504(D_8006EB50);
    }
}

typedef struct E80019A00 {
    u8 pad0[0x16];
    u16 unk16;
    u8 pad18[0x17];
    u8 unk2F;
    u8 pad30[0x88];
    u16 unkB8;
    u8 padBA[0x12];
} E80019A00;
typedef struct G80019A00 {
    E80019A00 ent[0x2C];
    u16 unk2310[0x204];
    u16 unk2718[0x180];
    u8 unk2A18[0x180];
    u16 unk2B98[0xC0];
    u8 unk2D18[0xC0];
    u8 pad2DD8[8];
    s32 unk2DE0;
    u8 pad2DE4[4];
    u8 names[0x2C][0x10];
    s32 unk30A8;
    u8 pad30AC[8];
    u16 masks[0x2C][8];
    u8 unk3374[0x420];
    u8 pad3794[0x10];
    u8 bits[0x18];
} G80019A00;
extern G80019A00 D_8006EBC8_a asm("D_8006EBC8");
extern s32 D_8006EB48;
extern u16 D_80064020[];
extern s32 D_8006EB54;
extern u8 D_8006EBC0;
extern u8 D_8006EB5D;
extern u8 D_80072410;
extern u8 D_8006EB5C;
extern u16 D_80064130[];
extern s16 D_800712AA;
void bzero(void *, s32);
void *memmove(void *, void *, s32);

void func_80019A00(u8 arg0) {
    s32 i;
    s32 j;
    E80019A00 *e;
    u8 *s;
    u8 *f;
    u8 *p;
    u8 *src = (u8 *)D_8006EB48;
    for (i = 0; i < 0x2C; i++, src += 0xB0) {
        e = &D_8006EBC8_a.ent[i];
        bzero(e, 0xCC);
        memmove(e, src, 0xB0);
        e->unk2F = 1;
        e->unkB8 = e->unk16;
        if (arg0) {
            for (j = 0; j < 0x10; j++) {
                D_8006EBC8_a.names[i][j] = 0;
            }
            s = func_80019794(1, i);
            for (j = 0; j < 0xC; j++) {
                D_8006EBC8_a.names[i][j] = *s;
                if (*s == 0) {
                    break;
                }
                s++;
            }
        }
        for (j = 0; j < 8; j++) {
            D_8006EBC8_a.masks[0][i * 8 + j] = D_80064020[j];
        }
    }
    func_8003D504(D_8006EB48);
    for (i = 0; i < 0x180; i++) {
        D_8006EBC8_a.unk2A18[i] = 0;
        D_8006EBC8_a.unk2718[i] = 0;
    }
    for (i = 0; i < 0xC0; i++) {
        D_8006EBC8_a.unk2D18[i] = 0;
        D_8006EBC8_a.unk2B98[i] = 0;
    }
    {
        u8 *q;
        i = 0x41F;
        for (q = (u8 *)&D_8006EBC8_a + i; i >= 0; i--) {
            q[0x3374] = 0;
            q--;
        }
    }
    i = 0x17;
    p = (u8 *)&D_8006EBC8_a + i;
    f = (u8 *)D_8006EB54;
    D_8006EBC8_a.unk2DE0 = 100;
    D_8006EBC0 = 0;
    D_8006EB5D = 0;
    D_80072410 = 0;
    D_8006EBC8_a.unk30A8 = 0;
    D_8006EB5C = 0;
    for (; i >= 0; i--) {
        p[0x37A4] = 0;
        p--;
    }

    for (i = 0; i < 0xC0; i++) {
        if (f[0xA] & 0x40) {
            D_8006EBC8_a.bits[i / 8] |= 1 << (i % 8);
        }
        f += 0x10;
    }
    for (i = 0; i < 0x18; i++) {
        D_8006EBC8_a.unk2310[i + 0x1E8] = D_80064130[i];
    }
    D_800712AA = 0x3F;
}

extern u32 D_8006EB58;

u32 func_80019CD4(s32 arg0) {
    u32 t = (u16)func_80019690(1, 999);
    u32 m = arg0 * 1000;
    t *= m;
    t /= D_8006EB58;
    t *= 2;
    if (t % 1000000 > 499999) {
        t += 1000000;
    }
    return t / 1000000;
}

typedef struct {
    u8 pad0[0x16];
    s16 unk16;
    u8 unk18;
    u8 unk19;
    u8 unk1A;
    u8 unk1B;
    u8 unk1C;
    u8 unk1D;
    u8 pad1E[0xBC - 0x1E];
    u16 unkBC;
    u16 unkBE;
    u8 unkC0;
    u8 unkC1;
    u8 unkC2;
    u8 unkC3;
    u8 unkC4;
    u8 unkC5;
    u8 unkC6;
    u8 unkC7;
    u8 unkC8;
    u8 unkC9;
    u8 unkCA;
    u8 unkCB;
} Char80019DA0;
extern u32 D_8006EB58;
extern s32 D_8006EB4C;

void func_80019DA0(void) {
    s32 i;
    Char80019DA0 *c;
    u8 *g;
    i = 0;
    c = (Char80019DA0 *)&D_8006EBC8;
    D_8006EB58 = 0x65 - D_8006EBC8.unk30AC;
    for (; i < 44; i++) {
        c = &((Char80019DA0 *)&D_8006EBC8)[i];
        g = (u8 *)D_8006EB4C + i * 8;
        c->unkBC = c->unk16;
        c->unkC0 = c->unk18;
        c->unkC2 = c->unk1A;
        c->unkC4 = c->unk19;
        c->unkC6 = c->unk1B;
        c->unkC8 = c->unk1C;
        c->unkCA = c->unk1D;
        c->unkBE = func_80019CD4(*(u16 *)g - c->unk16) + 2;
        c->unkC1 = func_80019CD4(g[2] - c->unk18);
        c->unkC3 = func_80019CD4(g[4] - c->unk1A);
        c->unkC5 = func_80019CD4(g[3] - c->unk19);
        c->unkC7 = func_80019CD4(g[5] - c->unk1B);
        c->unkC9 = func_80019CD4(g[6] - c->unk1C);
        c->unkCB = func_80019CD4(g[7] - c->unk1D);
    }
}

extern s32 D_8006EB20[];
extern s32 D_8006EB48;
extern s32 D_8006EB4C;
extern s32 D_8006EB50;
extern s32 D_8006EB54;

void func_80019ED8(u16 id) {
    func_8004582C(6);
    D_8006EB48 = func_8003D8F4(func_80044924(id), 1, 3);
    D_8006EB20[0] = id;
    D_8006EB20[1] = D_8006EB48;
    D_8006EB4C = func_8003D8F4(func_80044924(id + 1), 1, 3);
    D_8006EB20[2] = id + 1;
    D_8006EB20[3] = D_8006EB4C;
    D_8006EB50 = func_8003D8F4(func_80044924(id + 2), 1, 3);
    D_8006EB20[4] = id + 2;
    D_8006EB20[5] = D_8006EB50;
    D_8006EB54 = func_8003D8F4(func_80044924(0x8F), 1, 3);
    D_8006EB20[6] = 0x8F;
    D_8006EB20[7] = D_8006EB54;
    D_8006EB20[8] = 0;
    D_8006EB20[9] = 0;
    func_80046698(D_8006EB20, 0x80);
    func_80044EE0(0);
}

extern s32 D_8006EB4C;
extern s32 D_8006EB50;
extern s32 D_8006EB54;

void func_80019FE4(void) {
    func_80019ED8(0x79);
    func_80019A00(1);
    D_8006EBC8.unk30B0 = 2;
    D_8006EBC8.unk30AE = 20;
    D_8006EBC8.unk30AC = 20;
    D_8006EBC8.unk2DE7 = 0xFF;
    func_80019DA0();
    func_800197C0(0);
    func_8003D504(D_8006EB4C);
    func_8003D504(D_8006EB50);
    func_8003D504(D_8006EB54);
}

void f_19ED8_a(s32) asm("func_80019ED8");
void f_19A00_a(s32) asm("func_80019A00");
void f_19DA0_a(void) asm("func_80019DA0");
void f_197C0_a(s32) asm("func_800197C0");
void f_3D504_f(void *) asm("func_8003D504");
typedef struct { u8 pad[0x30AC]; u16 h30AC; u16 h30AE; } S1A06C;
extern S1A06C D_8006EBC8_t asm("D_8006EBC8");
extern void *D_8006EB4C_p asm("D_8006EB4C");
extern void *D_8006EB50_p asm("D_8006EB50");
extern void *D_8006EB54_p asm("D_8006EB54");
void func_8001A06C(void) {
    f_19ED8_a(0x7D);
    f_19A00_a(0);
    D_8006EBC8_t.h30AE = 0;
    D_8006EBC8_t.h30AC = 0;
    f_19DA0_a();
    f_197C0_a(0);
    f_3D504_f(D_8006EB4C_p);
    f_3D504_f(D_8006EB50_p);
    f_3D504_f(D_8006EB54_p);
}

typedef struct {
    s32 unk0;
    s32 unk4;
    s16 unk8;
} Unk80072418;
extern Unk80072418 D_80072418[];
void func_80029D9C(void);
void func_8001A0E0(s32 arg0, s32 arg1, u32 arg2) {
    Unk80072418 *p;
    if (arg2 >= 16) {
        func_80029D9C();
    }
    p = &D_80072418[arg2];
    p->unk0 = arg0;
    p->unk4 = arg1;
    p->unk8 = arg2;
}

INCLUDE_RODATA("asm/nonmatchings/game/unk_800191D4", D_8005783C);

INCLUDE_RODATA("asm/nonmatchings/game/unk_800191D4", D_800622E8);

typedef struct { s32 w0; void (*w4_hA14C)(void); s32 w8; } En_hA14C;
extern void func_8004582C_hA14C(s32) asm("func_8004582C");
extern s32 func_80044924_hA14C(s32) asm("func_80044924");
extern void *func_8003D8F4_hA14C(s32, s32, s32) asm("func_8003D8F4");
extern void func_80045F14_hA14C(s32, void *, s32) asm("func_80045F14");
extern void func_80044EE0_hA14C(s32) asm("func_80044EE0");
extern void func_8004AC00_hA14C(void *, s32) asm("func_8004AC00");
extern void func_8003D504_hA14C(void *) asm("func_8003D504");
extern void func_8003DB78_hA14C(char *) asm("func_8003DB78");
extern void func_80049FD0_hA14C(void *) asm("func_80049FD0");
extern void SpuSetReverb_hA14C(s32) asm("SpuSetReverb");
extern u8 D_8006CE2C_hA14C asm("D_8006CE2C");
extern En_hA14C D_80072418_hA14C[] asm("D_80072418");
extern void func_8003F7D4_hA14C(void) asm("func_8003F7D4");
extern void func_8009C60C_hA14C(void) asm("func_8009C60C");
extern u8 *func_80042AE0_hA14C asm("func_80042AE0");
extern void func_8003DB84_hA14C(u8 *) asm("func_8003DB84");
extern u8 D_8006B3F6_hA14C asm("D_8006B3F6");
extern char *func_80044A88_hA14C(s32) asm("func_80044A88");
extern void strcpy_hA14C(char *, char *) asm("strcpy");
extern s32 PCopen_hA14C(char *, s32, s32) asm("PCopen");
extern s32 func_8033C948_hA14C(s32) asm("func_8033C948");
extern void PCread_hA14C(s32, u8 *, s32) asm("PCread");
extern void func_80028614_hA14C(s32) asm("func_80028614");
extern void func_8003FA64_hA14C(void) asm("func_8003FA64");
void func_8001A14C(void) {
    s32 unused[2];
    char buf[0x40];
    void *p;
    s32 n;
    s32 t;

    func_8004582C_hA14C(8);
    p = func_8003D8F4_hA14C(func_80044924_hA14C(0x13), 0, 1);
    func_80045F14_hA14C(0x13, p, 0);
    func_80044EE0_hA14C(0);
    func_8004AC00_hA14C(p, 1);
    func_8003D504_hA14C(p);
    func_8004582C_hA14C(8);
    n = func_80044924_hA14C(0x14);
    func_8003DB78_hA14C("koukaon");
    p = func_8003D8F4_hA14C(n, 1, 1);
    func_80045F14_hA14C(0x14, p, 0);
    func_80044EE0_hA14C(0);
    func_80049FD0_hA14C(p);
    SpuSetReverb_hA14C(1);
lp:
    {
        En_hA14C *e = &D_80072418_hA14C[D_8006CE2C_hA14C >> 4];
        func_8003F7D4_hA14C();
        func_8009C60C_hA14C();
        func_8004582C_hA14C(8);
        {
        s32 k = D_8006CE2C_hA14C >> 4;
        if (k != 0) {
        if (k < 8) {
t = func_80044924_hA14C(k);
t += 3;
t &= ~3;
func_8003DB84_hA14C(func_80042AE0_hA14C + t);
            if (D_8006B3F6_hA14C != 0) {
                s32 fd;
                strcpy_hA14C(buf, func_80044A88_hA14C(D_8006CE2C_hA14C >> 4));
                fd = PCopen_hA14C(buf, 0, 0);
                PCread_hA14C(fd, func_80042AE0_hA14C, func_8033C948_hA14C(fd));
                func_80028614_hA14C(fd);
            } else {
                t = D_8006CE2C_hA14C >> 4;
func_80045F14_hA14C(t, func_80042AE0_hA14C, 0);
                func_80044EE0_hA14C(0);
            }
        }
        }
        }
        func_8003FA64_hA14C();
        e->w4_hA14C();
    }
    if (D_8006CE2C_hA14C >> 4 != 0) {
        goto lp;
    }
}

typedef struct {
    s16 x, y, w, h;
} RECT_8001A350;
typedef struct {
    s16 v[4];
} Unk80062314;
extern s32 D_80042AE4;
extern Unk80062314 D_80062314;

void func_8001A350(void) {
    RECT_8001A350 r;
    Unk80062314 buf;
    ResetGraph(0);
    VSync(0);
    r.x = 0;
    r.y = 0;
    r.w = 0x400;
    r.h = 0x200;
    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
    VSync(0);
    SetDispMask(0);
    VSync(0);
    if (D_80042AE4 == 0) {
        SsUtReverbOff();
    }
    func_80049F90();
    InitGeom();
    func_8001C12C();
    func_8002B5C0();
    buf = D_80062314;
    func_80029C3C(&buf);
    func_8001C164();
    func_8003D92C(0x80120000, 0xDF000);
}

INCLUDE_RODATA("asm/nonmatchings/game/unk_800191D4", D_80062314);

INCLUDE_RODATA("asm/nonmatchings/game/unk_800191D4", D_8006231C);

INCLUDE_RODATA("asm/nonmatchings/game/unk_800191D4", D_80062324);

INCLUDE_RODATA("asm/nonmatchings/game/unk_800191D4", D_80062338);

INCLUDE_RODATA("asm/nonmatchings/game/unk_800191D4", D_8006234C);

INCLUDE_RODATA("asm/nonmatchings/game/unk_800191D4", D_80062354);

INCLUDE_RODATA("asm/nonmatchings/game/unk_800191D4", D_80062368);

INCLUDE_RODATA("asm/nonmatchings/game/unk_800191D4", D_8006237C);

INCLUDE_RODATA("asm/nonmatchings/game/unk_800191D4", D_80062390);

INCLUDE_RODATA("asm/nonmatchings/game/unk_800191D4", D_800623A4);

INCLUDE_RODATA("asm/nonmatchings/game/unk_800191D4", D_800623A8);

typedef struct {
    s32 w0, w1, w2, w3, w4, w5;
    s16 h;
    s16 pad;
    s32 x;
} Unk80064160;
typedef struct {
    s32 fat;
    s32 fid;
    s32 addr;
    Unk80064160 cfg;
} Args8001A448;
extern char D_8006231C[], D_80062324[], D_80062338[], D_8006234C[], D_80062354[], D_80062368[], D_8006237C[], D_80062390[], D_800623A4[], D_800623A8[];
extern u8 D_8006B3F5;
extern u8 D_8006B47A;
extern Unk80064160 D_80064160;

void func_8001A448(void) {
    Args8001A448 a;
    u8 hdr[0x38];
    s32 fd;
    char *path;
    s32 v;
    if (D_8006B3F5 == 0) {
        func_8003DB78(D_8006231C);
        if (D_8006B47A == 2) {
            a.fat = func_80048C00(D_80062324, 0);
        } else {
            a.fat = func_80048C00(D_80062338, 0);
        }
        func_8003DB78(D_8006234C);
        if (D_8006B47A == 2) {
            a.fid = func_80048C00(D_80062354, 0);
        } else {
            a.fid = func_80048C00(D_80062368, 0);
        }
        a.addr = 0x80780000;
        if (D_8006B47A == 2) {
            fd = PCopen(D_8006237C, 0, 0);
        } else {
            fd = PCopen(D_80062390, 0, 0);
        }
        PCread(fd, 0x80780000, func_8033C948(fd));
        func_80028614(fd);
    } else {
        func_8003DB78(D_800623A4);
        a.fat = func_8003D8F4(0x60E0, 1, 1);
        func_8003DB78(D_800623A8);
        a.fid = func_8003D8F4(0x22, 1, 1);
        a.addr = 0;
    }
    a.cfg.w0 = D_80064160.w0;
    a.cfg.w1 = D_80064160.w1;
    a.cfg.w2 = D_80064160.w2;
    a.cfg.w3 = D_80064160.w3;
    a.cfg.w4 = D_80064160.w4;
    a.cfg.w5 = D_80064160.w5;
    a.cfg.h = D_80064160.h;
    func_80043F90(&a);
    if (D_8006B3F5 != 0) {
        func_80045E78(0x17, hdr, 0x2C, 0);
        func_80044EE0(0);
        if (*(s32 *)(hdr + 0x20) == 0x4F524843 && *(s32 *)(hdr + 0x24) == 0x52434F4E) {
            v = hdr[0];
            if (v == 1) {
                D_8006B47A = v;
            }
            if (v == 2) {
                D_8006B47A = v;
            }
        }
    }
}

typedef struct {
    s16 x, y, w, h;
} RECT_8001;
void func_8003F7D4(void);
void func_800306AC(s32, s32);
void func_8003073C(s32, s32, s32, s32, s32, s32);
void VSyncCallback(void (*)());
void func_8003F414();
extern u8 D_8006B394;
void func_8001A654(void) {
    RECT_8001 unused;
    func_8003F7D4();
    func_800306AC(0x3C0, 0x1F7);
    func_8003073C(0x10, 0x10, 0x140, 0xF0, 0, 0x200);
    VSyncCallback(func_8003F414);
    D_8006B394 = 0;
}
