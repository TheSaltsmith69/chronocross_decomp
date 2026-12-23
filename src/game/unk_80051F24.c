#include "common.h"
#include "sound.h"

/* sound system state */
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    u32 unk3C;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    u8 unk4C;
    u8 unk4D;
    u8 pad4E[2];
    s32 unk50;
    s32 unk54;
    s32 unk58;
} Unk8008E3A8;
extern Unk8008E3A8 D_8008E3A8;

extern s16 D_8008BF02_t asm("D_8008BF02");
void func_80051F24(void) {
    s32 v = D_8008BF02_t;
    *(s16 *)0x1F801DB0 = v;
    *(s16 *)0x1F801DB2 = v;
}

void func_80051F44(u32 *src, u32 *dst, u32 n) {
    u32 a, b, c, d;
    n >>= 2;
    while (n >> 2) {
        a = src[0];
        b = src[1];
        c = src[2];
        d = src[3];
        dst[0] = a;
        dst[1] = b;
        dst[2] = c;
        dst[3] = d;
        src += 4;
        dst += 4;
        n -= 4;
    }
    while (n != 0) {
        *dst++ = *src++;
        n--;
    }
}

void func_80051FC4(u32 *arg0, u32 *arg1, u32 arg2) {
    u32 t0, t2, v0, v1;
    arg2 >>= 2;
    for (; arg2 >> 1; arg2 -= 2, arg0 += 2, arg1 += 2) {
        t0 = arg0[0];
        t2 = arg1[0];
        v0 = arg0[1];
        v1 = arg1[1];
        arg1[0] = t0;
        arg1[1] = v0;
        arg0[0] = t2;
        arg0[1] = v1;
    }
    if (arg2) {
        t0 = *arg0;
        t2 = *arg1;
        *arg1 = t0;
        *arg0 = t2;
    }
}

typedef struct {
    u8 pad0[4];
    s32 u4;
    u8 pad8[0x4C];
    s32 u54;
    s32 u58;
    s16 u5C;
    u8 pad5E[2];
    s32 u60;
    s32 u64;
    s16 u68;
} S203C;
typedef struct {
    u8 pad0[0x54];
    s32 u54;
    s32 u58;
    u8 pad5C[0x24];
    u16 u80;
    u16 u82;
    u8 pad84[0x16];
    u16 u9A;
    u8 pad9C[4];
    u16 uA0;
    u8 padA2[0x4C];
    s16 uEE;
    s16 uF0;
    s16 uF2;
    u8 padF4[0x18];
    s32 u10C;
    u8 pad110[0x14];
} C203C;
extern s32 D_8008E38C;
extern s16 D_8008BE6C;
extern s32 D_8008BF00;
extern s32 D_8008BE68;
extern u32 D_8008E39C;
extern s16 D_8006B808;
extern s16 D_8008ADCA;
extern s32 D_8008E394;
extern s32 D_8008AD44;
extern s16 D_8008ADC8;
extern s32 D_8008E390;
extern s32 D_8008AD40;
extern C203C D_80087980_c[] asm("D_80087980");
extern C203C D_80089E40_c[] asm("D_80089E40");
extern S203C *D_8008ABF8_s asm("D_8008ABF8");
extern void *D_8008ABF4_p asm("D_8008ABF4");
extern s32 D_8008BEB0[];
extern s32 D_8008BEE0;
void func_80051F24(void);
void func_8004BDE0(s32, s16, s16, s32);
void func_8004ED00(S203C *, void *);
void func_80050E94(s32 *);
#define CUR203C ((S203C *)D_8008BE50)
void func_8005203C(void) {
    s32 v;
    s32 nv;
    s32 i;
    C203C *p;
    u32 m;
    u32 bit;
    s16 l;
    D_8008E38C = (D_8008E38C + 1) & 0xFF;
    if (D_8008BE6C != 0) {
        D_8008BE6C--;
        D_8008BF00 += D_8008BE68;
        func_80051F24();
    }
    if (D_8008E3A8.unkC != 0 && D_8008E3A8.unk48 != 0) {
        D_8008E3A8.unk48--;
        v = D_8008E3A8.unk40;
        nv = v + D_8008E3A8.unk44;
        if ((nv & 0xFF00) != (v & 0xFF00)) {
            if (D_8008E39C & 2) {
                l = (v * D_8006B808) >> 16;
                func_8004BDE0(D_8008E3A8.unk10, l, l, 0);
                func_8004BDE0(D_8008E3A8.unk10 + 1, l, l, 0);
            } else {
                l = nv >> 1;
                func_8004BDE0(D_8008E3A8.unk10, l, 0, 0);
                func_8004BDE0(D_8008E3A8.unk10 + 1, 0, l, 0);
            }
        }
        D_8008E3A8.unk40 = (u16)nv;
    }
    if (D_8008ADCA != 0) {
        D_8008ADCA--;
        D_8008E394 += D_8008AD44;
    }
    if (D_8008ADC8 != 0) {
        D_8008ADC8--;
        nv = D_8008E390 + D_8008AD40;
        if ((nv & 0xFF0000) != (D_8008E390 & 0xFF0000)) {
            for (bit = 32, p = D_80087980_c; bit != 0; bit--, p++) {
                p->u10C |= 0x10;
            }
        }
        D_8008E390 = nv;
    }
    if (CUR203C->u4 != 0) {
        if (CUR203C->u5C != 0) {
            CUR203C->u5C--;
            nv = CUR203C->u54 + CUR203C->u58;
            if ((nv & 0x7F0000) != (CUR203C->u54 & 0x7F0000)) {
                func_8004ED00(CUR203C, D_80087980_c);
            }
            CUR203C->u54 = nv;
        }
        if (CUR203C->u68 != 0) {
            CUR203C->u68--;
            nv = CUR203C->u60 + CUR203C->u64;
            if ((nv & 0x7F0000) != (CUR203C->u60 & 0x7F0000)) {
                func_8004ED00(CUR203C, D_80087980_c);
            }
            CUR203C->u60 = nv;
        }
    }
    if (D_8008ABF8_s != NULL && D_8008ABF8_s->u4 != 0) {
        if (D_8008ABF8_s->u5C != 0) {
            D_8008ABF8_s->u5C--;
            nv = D_8008ABF8_s->u54 + D_8008ABF8_s->u58;
            if ((nv & 0x7F0000) != (D_8008ABF8_s->u54 & 0x7F0000)) {
                func_8004ED00(D_8008ABF8_s, D_8008ABF4_p);
            }
            D_8008ABF8_s->u54 = nv;
        }
        if (D_8008ABF8_s->u68 != 0) {
            D_8008ABF8_s->u5C--;
            nv = D_8008ABF8_s->u60 + D_8008ABF8_s->u64;
            if ((nv & 0x7F0000) != (D_8008ABF8_s->u60 & 0x7F0000)) {
                func_8004ED00(D_8008ABF8_s, D_8008ABF4_p);
            }
            D_8008ABF8_s->u60 = nv;
        }
    }
    if (D_8008BEB0[0] != 0) {
        m = D_8008BEB0[0];
        p = D_80089E40_c;
        bit = 0x1000;
        do {
            if (m & bit) {
                if (p->uA0 != 0) {
                    p->uA0--;
                    nv = p->uF0 + p->uF2;
                    if ((nv & 0xFF00) != (p->uF0 & 0xFF00)) {
                        p->u10C |= 3;
                    }
                    p->uF0 = nv;
                    if ((D_8008E398[0] & 0x10000) && p->uA0 == 0 && m == bit) {
                        func_80050E94(&D_8008BEE0);
                        D_8008E398[0] &= ~0x10000;
                    }
                }
                if (p->u82 != 0) {
                    p->u82--;
                    nv = p->u80 + p->uEE;
                    if ((nv & 0xFF00) != (p->u80 & 0xFF00)) {
                        p->u10C |= 3;
                    }
                    p->u80 = nv;
                }
                if (p->u9A != 0) {
                    p->u9A--;
                    nv = p->u54 + p->u58;
                    if ((nv & 0xFF00) != (p->u54 & 0xFF00)) {
                        p->u10C |= 0x10;
                    }
                    p->u54 = nv;
                }
                m ^= bit;
            }
            bit <<= 1;
            p++;
        } while (m != 0);
    }
}

typedef struct { u8 p[0x7A]; u16 h7A, h7C; u8 p1[0xA6]; } Tr_h2518;
typedef struct { s32 w0, w4; u8 p[0x14]; s32 w1C, w20, w24, w28, w2C; u8 p1[0x1C]; s32 w4C, w50; u8 p2[0x16]; s16 h6A; u16 h6C; u8 p3[6]; u16 h74, h76, h78, h7A, h7C; } Sq_h2518;
typedef struct { u8 p[0x26]; u16 h26; } Sr_h2518;
typedef struct { s32 w0, w4, w8; } Sg_h2518;
extern Sq_h2518 *D_8008BE50_h2518 asm("D_8008BE50");
extern u8 D_8008E396_h2518 asm("D_8008E396");
extern s32 D_8008E404_h2518 asm("D_8008E404");
extern Sg_h2518 D_8008E398_h2518 asm("D_8008E398");
extern s32 D_8008BE18_h2518 asm("D_8008BE18");
extern void func_800536A4_h2518(Tr_h2518 *, s32) asm("func_800536A4");
extern void func_8004C154_h2518(Tr_h2518 *, s32, s32) asm("func_8004C154");
s32 func_80052518(Tr_h2518 *a, s32 f)
{
  u32 t = ((Sr_h2518 *) D_8008BE50_h2518)->h26;
  u32 c = D_8008E396_h2518;
  u32 v;
  s32 k;
  s32 bit;
  Tr_h2518 *p;
  if (c != 0)
  {
    if (c < 0x80)
    {
      t += (t * c) >> 7;
    }
    else
    {
      t = (t * c) >> 8;
    }
  }
  v = D_8008BE50_h2518->w2C + t;
  D_8008BE50_h2518->w2C = v;
  if ((v & 0xFFFF0000) || (D_8008E404_h2518 & 4))
  {
    D_8008BE50_h2518->w2C = v & 0xFFFF;
    do
    {
      p = a;
      bit = 1;
      k = D_8008BE50_h2518->w4;
      do
      {
        if (k & bit)
        {
          p->h7A--;
          p->h7C--;
          if (p->h7A == 0)
          {
            func_800536A4_h2518(p, bit);
          }
          else
            if (p->h7C == 0)
          {
            D_8008BE50_h2518->w1C |= bit;
          }
          func_8004C154_h2518(p, bit, 0);
          k &= ~bit;
        }
        p++;
        bit <<= 1;
      }
      while (k != 0);
      if (D_8008BE50_h2518->h6C != 0)
      {
        D_8008BE50_h2518->h6C--;
        D_8008BE50_h2518->w24 += D_8008BE50_h2518->w28;
      }
      if (D_8008BE50_h2518->h6A != 0)
      {
        D_8008BE50_h2518->h6A--;
        D_8008BE50_h2518->w4C += D_8008BE50_h2518->w50;
        {
          s32 x = D_8008E398_h2518.w8;
          if (f == 0)
          {
            D_8008E398_h2518.w8 = x | 0x80;
          }
        }
      }
      if (D_8008BE50_h2518->h78 != 0)
      {
        if ((++D_8008BE50_h2518->h7A) == D_8008BE50_h2518->h78)
        {
          D_8008BE50_h2518->h7A = 0;
          if ((++D_8008BE50_h2518->h76) == D_8008BE50_h2518->h74)
          {
            if (D_8008E398_h2518.w8)
            {
              D_8008BE50_h2518->h76 = 0;
              D_8008BE50_h2518->h7C++;
            }
            else
            {
              D_8008BE50_h2518->h76 = 0;
              D_8008BE50_h2518->h7C++;
            }
            if (f != 0)
            {
              break;
            }
            if (D_8008BE18_h2518 != 0)
            {
              D_8008BE18_h2518--;
            }
          }
        }
      }
    }
    while ((f == 0) && (D_8008BE18_h2518 != 0));
  }
  return D_8008BE50_h2518->w4;
}

typedef struct { s32 v; s32 d; s32 n; } S527BC;
typedef struct { u8 *p; s32 w4; u8 pad8[8]; s32 w10; s32 w14; u8 pad18[4]; s32 w1C; u8 pad20[0x6E - 0x20]; u16 h6E; } A527BC;
extern S527BC D_8008BE58_s asm("D_8008BE58");
void f_4ED00_a(void *, s32) asm("func_8004ED00");
void func_800527BC(A527BC *arg0, s32 arg1) {
    S527BC *s = &D_8008BE58_s;
    if (s->n != 0) {
        if (--s->n == 0) {
            s32 t = arg0->w4;
            arg0->h6E = 0;
            arg0->w4 = 0;
            arg0->w10 = 0;
            arg0->w14 = 0;
            arg0->w1C = t;
        } else {
            s32 nv = s->v + s->d;
            if ((nv & 0xFFFF0000) != (s->v & 0xFFFF0000)) {
                f_4ED00_a(arg0, arg1);
            }
            s->v = nv;
        }
    }
}

typedef struct { s32 w0, w4; } Tm_h2850;
typedef struct { u32 w0, w4, w8, wC, w10, w14, w18, w1C, w20; u8 p[0x4A]; u16 h6E; } Sq_h2850;
typedef struct { u32 w0, w4, w8, wC, w10, w14, w18, w1C, w20, w24, w28; u32 w2C; } Se_h2850;
typedef struct { u32 w0, w4, w8; } Sg_h2850;
typedef struct { u8 p[0x28]; u32 w28; u8 p1[0x40]; s32 w6C; u8 p2[0xA]; u16 h7A, h7C; u8 p3[0xA6]; } Vc_h2850;
typedef struct { s32 w0, w4, w8, wC; } Rt_h2850;
extern s32 GetRCnt_h2850(u32) asm("GetRCnt");
extern s32 VSync_h2850(s32) asm("VSync");
extern void func_8004DA38_h2850(void) asm("func_8004DA38");
extern void func_80051F44_h2850(void *, void *, s32) asm("func_80051F44");
extern void func_8004D494_h2850(void) asm("func_8004D494");
extern void func_80052518_h2850(void *, s32) asm("func_80052518");
extern void func_800527BC_h2850(Sq_h2850 *, void *) asm("func_800527BC");
extern void func_800536A4_h2850(Vc_h2850 *, u32) asm("func_800536A4");
extern void func_8004C154_h2850(Vc_h2850 *, u32, s32) asm("func_8004C154");
extern void func_8005203C_h2850(void) asm("func_8005203C");
extern Tm_h2850 D_80089E00_h2850 asm("D_80089E00");
extern u32 D_80089E38_h2850 asm("D_80089E38");
extern Sq_h2850 *D_8008BE50_h2850 asm("D_8008BE50");
extern Se_h2850 D_8008BEB0_h2850 asm("D_8008BEB0");
extern Sq_h2850 *D_8008ABF8_h2850 asm("D_8008ABF8");
extern u16 D_8006B4E8_h2850 asm("D_8006B4E8");
extern u8 D_80087980_h2850[] asm("D_80087980");
extern void *D_8008ABF4_h2850 asm("D_8008ABF4");
extern Sg_h2850 D_8008E398_h2850 asm("D_8008E398");
extern Sq_h2850 D_8008ACC0_h2850 asm("D_8008ACC0");
extern u32 D_8008E404_h2850 asm("D_8008E404");
extern Vc_h2850 D_80089E40_h2850[] asm("D_80089E40");
extern Rt_h2850 D_8006B4EC_h2850 asm("D_8006B4EC");
extern s32 D_8006B4E4_h2850 asm("D_8006B4E4");
/* Sound driver tick: advance the music and the sound effects by the time that has passed. */
s32 func_80052850(void) {
    s32 t, n;
    s32 a, b, c, e;
    u32 step, bit, left;
    Vc_h2850 *v;
    Sq_h2850 *q;

    t = GetRCnt_h2850(0xF2000002);
    D_80089E00_h2850.w4 = D_80089E00_h2850.w0;
    D_80089E00_h2850.w0 = VSync_h2850(-1);
    left = D_80089E00_h2850.w0 - D_80089E00_h2850.w4;
    n = 1;
    if (left != 0) {
        if (left < 9) {
            bit = left * 4;
            if (D_80089E38_h2850 < bit) {
                n += bit - D_80089E38_h2850;
            }
            D_80089E38_h2850 = D_80089E38_h2850 % bit;
        }
    }
    do {
        n--;
        D_80089E38_h2850++;
        D_8006B4E8_h2850++;
        if ((D_8008BE50_h2850->w1C | D_8008BEB0_h2850.wC) || (D_8008ABF8_h2850 && D_8008ABF8_h2850->w1C)) {
            func_8004DA38_h2850();
        }
        if (D_8008ABF8_h2850) {
            if (D_8008ABF8_h2850->w4 == 0) {
                D_8008ABF8_h2850 = 0;
            } else if ((D_8008BE50_h2850->w4 | D_8008BE50_h2850->w20) == 0) {
                func_80051F44_h2850(D_8008ABF8_h2850, D_8008BE50_h2850, 0x80);
                func_80051F44_h2850(D_8008ABF4_h2850, D_80087980_h2850, 0x2480);
                q = D_8008ABF8_h2850;
                D_8008ABF8_h2850 = 0;
                q->h6E = 0;
                q->w4 = 0;
            }
        }
        if ((D_8008E398_h2850.w8 | D_8008BE50_h2850->w14 | D_8008BEB0_h2850.w8) || (D_8008ABF8_h2850 && D_8008ABF8_h2850->w14)) {
            func_8004D494_h2850();
        }
        if (D_8008BE50_h2850->w4) {
            func_80052518_h2850(D_80087980_h2850, 0);
        }
        if (D_8008ABF8_h2850) {
            if (D_8008ABF8_h2850->w4) {
                D_8008BE50_h2850 = D_8008ABF8_h2850;
                func_80052518_h2850(D_8008ABF4_h2850, 1);
                D_8008BE50_h2850 = &D_8008ACC0_h2850;
            }
            if ((D_8008E398_h2850.w4 & 0x100) && !(D_8006B4E8_h2850 & 3)) {
                func_800527BC_h2850(D_8008ABF8_h2850, D_8008ABF4_h2850);
                if (D_8008ABF8_h2850->w4 == 0) {
                    D_8008E398_h2850.w4 &= ~0x100;
                }
            }
        }
        if (D_8008BEB0_h2850.w0) {
            step = D_8008BEB0_h2850.w14 >> 16;
            switch (D_8008BEB0_h2850.w2C) {
            case 1:
                step = D_8008BEB0_h2850.w14 >> 18;
                break;
            case 2:
                step = D_8008BEB0_h2850.w14 >> 17;
                break;
            case 4:
            case 8:
                step <<= 1;
                break;
            }
            left = D_8008BEB0_h2850.w0;
            if (((D_8008BEB0_h2850.w18 += step) & 0xFFFF0000) || (D_8008E404_h2850 & 4)) {
                D_8008BEB0_h2850.w18 &= 0xFFFF;
                bit = 0x1000;
                v = D_80089E40_h2850;
                do {
                    if (left & bit) {
                        if (!(D_8008E404_h2850 & 2) || (v->w28 & 0x2000000)) {
                            v->w6C++;
                            v->h7A--;
                            v->h7C--;
                            if (v->h7A == 0) {
                                func_800536A4_h2850(v, bit);
                            } else if (v->h7C == 0) {
                                D_8008BEB0_h2850.wC |= bit;
                                D_8008BEB0_h2850.w8 &= ~bit;
                            }
                            func_8004C154_h2850(v, bit, 1);
                        }
                        left ^= bit;
                    }
                    v++;
                    bit <<= 1;
                } while (left);
            }
            if (D_8008BEB0_h2850.w2C & 8) {
                left = D_8008BEB0_h2850.w0;
                if (((D_8008BEB0_h2850.w18 += step) & 0xFFFF0000) || (D_8008E404_h2850 & 4)) {
                    D_8008BEB0_h2850.w18 &= 0xFFFF;
                    bit = 0x1000;
                    v = D_80089E40_h2850;
                    do {
                        if (left & bit) {
                            if (!(D_8008E404_h2850 & 2) || (v->w28 & 0x2000000)) {
                                v->w6C++;
                                v->h7A--;
                                v->h7C--;
                                if (v->h7A == 0) {
                                    func_800536A4_h2850(v, bit);
                                } else if (v->h7C == 0) {
                                    D_8008BEB0_h2850.wC |= bit;
                                    D_8008BEB0_h2850.w8 &= ~bit;
                                }
                                func_8004C154_h2850(v, bit, 1);
                            }
                            left ^= bit;
                        }
                        v++;
                        bit <<= 1;
                    } while (left);
                }
            }
        }
        if (!(D_8006B4E8_h2850 & 3)) {
            func_8005203C_h2850();
        }
    } while (n);
    t = GetRCnt_h2850(0xF2000002) - t;
    if (t <= 0) {
        t += 0x44E8;
    }
    e = t;
    a = D_8006B4EC_h2850.w4;
    b = D_8006B4EC_h2850.w8;
    c = D_8006B4EC_h2850.wC;
    D_8006B4EC_h2850.wC = e;
    D_8006B4EC_h2850.w0 = a;
    D_8006B4EC_h2850.w4 = b;
    D_8006B4EC_h2850.w8 = c;
    D_8006B4E4_h2850 = a + b + c + e;
    return t;
}

extern u8 D_8006B53C[];
extern u8 D_8006B59C[];
#define CH_B0(ch) (*(u16 *)&(ch)->padAA[6])
#define CH_14(ch) (*(u8 **)(ch)->pad14)

s32 func_80052E64(Unk80051F24 *ch) {
    u8 *p = ch->unk0;
    s32 d = ch->unkE4;
    u32 op;
    s32 len;

    for (;;) {
        if (*p < 0x9A) {
            if (*p >= 0x8F) {
                CH_B0(ch) &= 0xFFFA;
            }
            return *p;
        }
        if (*p < 0xA0) {
            return 0xA0;
        }
        op = *p;
        len = D_8006B53C[op - 0xA0];
        if (len != 0) {
            p += len;
            continue;
        }
        switch (op) {
        case 0xF0: case 0xF1: case 0xF2: case 0xF3: case 0xF4: case 0xF5:
        case 0xF6: case 0xF7: case 0xF8: case 0xF9: case 0xFA: case 0xFB:
            return 0x83;
        case 0xFC:
            return 0x84;
        case 0xFD:
            return 0x8F;
        case 0xFE:
            p++;
            op = *p;
            len = D_8006B59C[op];
            if (len != 0) {
                p += len;
                continue;
            }
            switch (op) {
            case 8:
            case 9:
                p++;
                if (*p == (u16)ch->unk86[d] + 1) {
                    p++;
                    d--;
                    d &= 3;
                    goto rel;
                }
                p += 3;
                continue;
            case 6:
            case 14:
                p++;
                goto rel;
            case 7:
                p++;
                if (*p++ > *(u16 *)((u8 *)D_8008BE50 + 0x70)) {
                    goto skip;
                }
            rel:
                op = p[0] + (p[1] << 8);
                p += (s16)op;
                continue;
            skip:
                p += 2;
                continue;
            case 15:
                p = CH_14(ch);
                continue;
            }
            continue;
        case 0xC9:
            p++;
            if (*p == (u16)ch->unk86[d] + 1) {
                p++;
                d--;
                d &= 3;
                continue;
            }
            p = ch->unk4[d];
            continue;
        case 0xCB:
        case 0xCD:
        case 0xD1:
        case 0xDB:
            CH_B0(ch) &= 0xFFFA;
            p++;
            continue;
        case 0xCA:
            if (ch->unk34 & 0x200000) {
                goto def;
            }
            p = ch->unk4[d];
            continue;
        default:
        def:
            CH_B0(ch) &= 0xFFFA;
            return 0xA0;
        }
    }
}

extern Unk8008ADD0 D_8008ADD0_g[] asm("D_8008ADD0");

void func_80053078(Unk80051F24 *ch, u32 key) {
    u8 *z;
    Unk8008ADD0 *s;
    s32 flags;
    u32 idx;
    if ((u32)ch->unkFA < key || ch->unkFA == 0xFF) {
        z = ch->unk18;
        while (z[13] != 0 && z[2] < key) {
            z += 8;
        }
    } else if (key < (u32)ch->unkFA) {
        z = ch->unk18;
        while (z[13] != 0 && key >= z[9]) {
            z += 8;
        }
    } else {
        return;
    }
    flags = ch->unk34;
    idx = z[0];
    ch->unk7E = idx;
    s = &D_8008ADD0_g[idx];
    ch->unk110 = s->unk0;
    ch->unk114 = s->unk4;
    if (!(flags & 0x1000000)) {
        ch->unk11A = z[3] << 8;
    } else {
        ch->unk11A &= 0x7F00;
    }
    ch->unk11A |= s->unkC & 0x80FF;
    if (!(flags & 0x8000000)) {
        ch->unk11C &= 0x201F;
        ch->unk11C |= z[4] << 6;
    } else {
        ch->unk11C &= 0x3FDF;
    }
    switch (z[5]) {
    case 3:
        ch->unk11C |= 0x4000;
        break;
    case 5:
        ch->unk11C |= 0x8000;
        break;
    case 7:
        ch->unk11C |= 0xC000;
        break;
    }
    if (!(flags & 0x10000000)) {
        ch->unk11C &= 0xFFE0;
        ch->unk11C |= z[6];
    }
    ch->unk11C |= s->unkE & 0x20;
    ch->unk11E = z[7];
}

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
} Unk800532A0;
extern u32 D_8006B5D8[];

u16 func_800532A0(Unk800532A0 *t, s32 note, u32 vel, s32 *out) {
    s32 i;
    s32 f;
    i = note - t->unkA;
    while (i < 0) {
        i += 12;
    }
    i %= 12;
    if (t->unk8 == 0) {
        f = D_8006B5D8[i] << 8;
    } else if (t->unk8 < 0) {
        f = (D_8006B5D8[i] * (u16)t->unk8) >> 8;
    } else {
        f = (D_8006B5D8[i] * t->unk8) >> 7;
        f += D_8006B5D8[i] << 8;
    }
    vel &= 0xFF;
    if (vel != 0) {
        if (vel < 0x80) {
            *out = (u32)(f * vel) >> 7;
        } else {
            *out = ((u32)(f * vel) >> 8) - f;
        }
    }
    if (note < t->unkA) {
        do {
            *out >>= 1;
            f >>= 1;
            note += 12;
        } while (note < t->unkA);
    } else {
        i = (note - t->unkA) / 12;
        if (i != 0) {
            f <<= i;
            *out <<= i;
        }
    }
    *out >>= 8;
    f >>= 8;
    return f;
}

typedef struct { u8 b0, b1, b2, b3, b4, b5, b6, b7; } In_h3430;
typedef struct { u8 p[0x10]; u32 w10, w14, w18, w1C; u8 p1[0x18]; In_h3430 *w38; u8 p2[8]; u32 w44; } Sg_h3430;
typedef struct { s32 w0, w4, w8; u16 hC, hE; } Dt_h3430;
typedef struct { u8 p[0x34]; u32 w34; u8 p0[0x30]; s32 w68; u8 p1[0x12]; u16 h7E; u8 p2[0x22]; u16 hA2; u8 p3[0x54]; s16 hF8; u8 p4[0x16]; s32 w110, w114; u16 h118, h11A, h11C, h11E; } Vc_h3430;
typedef struct { s32 w0, w4; u32 w8; } Fl_h3430;
extern Sg_h3430 *D_8008BE50_h3430 asm("D_8008BE50");
extern Dt_h3430 D_8008ADD0_h3430[] asm("D_8008ADD0");
extern s32 func_800532A0_h3430(Dt_h3430 *, s32, s32, s32 *) asm("func_800532A0");
extern Fl_h3430 D_8008E398_h3430 asm("D_8008E398");
s32 func_80053430(Vc_h3430 *v, u32 m, s32 n) {
    In_h3430 *p = D_8008BE50_h3430->w38;
    Dt_h3430 *t;
    u32 f;
    s32 r;

    D_8008BE50_h3430->w10 |= m;
    p += n;
    if (D_8008BE50_h3430->w14 & m) {
        D_8008BE50_h3430->w1C |= m;
    }
    t = &D_8008ADD0_h3430[v->h7E = p->b0];
    f = v->w34;
    v->w110 = t->w0;
    v->w114 = t->w4;
    if (!(f & 0x1000000)) {
        v->h11A = p->b2 << 8;
    } else {
        v->h11A &= 0x7F00;
    }
    v->h11A |= t->hC & 0x80FF;
    if (!(f & 0x8000000)) {
        v->h11C &= 0x201F;
        v->h11C |= p->b3 << 6;
    } else {
        v->h11C &= 0x3FDF;
    }
    switch (p->b4) {
    case 3:
        v->h11C |= 0x4000;
        break;
    case 5:
        v->h11C |= 0x8000;
        break;
    case 7:
        v->h11C |= 0xC000;
        break;
    }
    if (!(f & 0x10000000)) {
        v->h11C &= 0xFFE0;
        v->h11C |= p->b5;
    }
    v->h11C |= t->hE & 0x20;
    r = func_800532A0_h3430(t, p->b1, v->hF8, &v->w68);
    v->h11E = p->b6;
    v->hA2 = ((p->b7 & 0x7F) + 0x40) << 8;
    if (p->b7 & 0x80) {
        D_8008BE50_h3430->w44 |= m;
    } else {
        D_8008BE50_h3430->w44 &= ~m;
    }
    D_8008E398_h3430.w8 |= 0x100;
    return r;
}

typedef void (*Fn)();
typedef struct { s32 w0, w4, w8, wC; } Dt_h36A4;
typedef struct { u32 w0, w4, w8, wC; } Kx_h36A4;
typedef struct { u8 p[0x10]; u32 w10, w14, w18, w1C; } Sg_h36A4;
typedef struct {
    u8 *p0; u8 p1[0x18]; s32 w1C, w20; u8 p2[8]; s32 w2C, w30; u32 w34; u8 p3[0x24]; s32 w5C, w60, w64; u32 w68; u8 p4[4]; s32 w70, w74;
    u16 h78, h7A, h7C, h7E; u8 p5[4]; u16 h84; u8 p6[0x16]; u16 h9C, h9E; u8 p7[6]; u16 hA6, hA8, hAA, hAC, hAE, hB0, hB2, hB4, hB6, hB8, hBA, hBC, hBE;
    u16 hC0, hC2, hC4, hC6, hC8, hCA, hCC; u8 p8[0x18]; u16 hE6, hE8; s16 hEA; u8 p9[0xA]; s16 hF6, hF8, hFA, hFC, hFE; u16 h100, h102; u8 pA[4]; u32 w108, w10C;
} Ch_h36A4;
extern Fn D_8006CD9C_h36A4[] asm("D_8006CD9C");
extern Fn D_8006CC1C_h36A4[] asm("D_8006CC1C");
extern Kx_h36A4 D_8008BEB0_h36A4 asm("D_8008BEB0");
extern Sg_h36A4 *D_8008BE50_h36A4 asm("D_8008BE50");
extern u16 D_8006B5BC_h36A4[] asm("D_8006B5BC");
extern Dt_h36A4 D_8008ADD0_h36A4[] asm("D_8008ADD0");
extern u8 D_8006B608_h36A4[] asm("D_8006B608");
extern s32 D_8008E38C_h36A4 asm("D_8008E38C");
extern s32 D_8006C10C_h36A4[] asm("D_8006C10C");
extern s32 func_80052E64_h36A4(Ch_h36A4 *) asm("func_80052E64");
extern s32 func_80053430_h36A4(Ch_h36A4 *, u32, u32) asm("func_80053430");
extern void func_80053078_h36A4(Ch_h36A4 *, u32) asm("func_80053078");
extern s32 func_800532A0_h36A4(Dt_h36A4 *, s32, s32, u32 *) asm("func_800532A0");
void func_800536A4(Ch_h36A4 *ch, u32 mask) {
    u32 op, f;
    u32 tmp;
    u32 r;

    do {
        op = *ch->p0++;
        if (op >= 0xA0) {
            if (op == 0xFE) {
                r = *ch->p0++;
                D_8006CD9C_h36A4[r](ch, mask);
            } else if (op - 0xF0 < 0xE) {
                op = (op - 0xF0) * 11;
                ch->h7A = *ch->p0++;
            } else {
                if (op == 0xFF) {
                    op = 0xA0;
                } else if (op == 0xCA && (ch->w34 & 0x200000)) {
                    op = 0xA0;
                    D_8008BEB0_h36A4.wC |= mask;
                }
                D_8006CC1C_h36A4[op - 0xA0](ch, mask);
            }
        }
        ch->h84++;
    } while (op > 0xA0);
    if (op == 0xA0) {
        if (ch->h78 == 0) {
            D_8008BE50_h36A4->w1C |= mask;
        }
        return;
    }
    r = func_80052E64_h36A4(ch) & 0xFF;
    if (ch->hEA != 0) {
        ch->h7A = ch->h7C = ch->hEA;
    }
    if (ch->h7A != 0) {
        if (r >= 0x8F || (r < 0x84 && !(ch->hB0 & 5))) {
            ch->h7C -= 2;
        }
    } else {
        u16 v;

        v = ch->h7A = D_8006B5BC_h36A4[op % 11];
        if (!((r - 0x84) < 0xB) && !(ch->hB0 & 5)) {
            v -= 2;
        }
        ch->h7C = v;
    }
    if (ch->h78 == 0 && (ch->w34 & 0x40)) {
        ch->h7C = ch->h7A;
    }
    ch->hE8 = ch->h7A;
    ch->w10C |= 0x4000;
    if (op >= 0x8F) {
        if (ch->h78 == 0) {
            D_8008BE50_h36A4->w14 &= ~mask;
            if (ch->w108 < 0x18) {
                D_8008BE50_h36A4->w1C |= mask;
            }
        }
        ch->hAE = 0;
        ch->h100 = 0;
        ch->h102 = 0;
        ch->hB0 &= 0xFFFD;
        return;
    }
    if (op < 0x84) {
        op = op / 11;
        op += ch->hA8 * 12;
        if (ch->w34 & 8) {
            r = func_80053430_h36A4(ch, mask, op);
        } else {
            if (!(ch->hB0 & 2)) {
                if (ch->h78 == 0) {
                    if (ch->w34 & 0x1000) {
                        func_80053078_h36A4(ch, op);
                    }
                    D_8008BE50_h36A4->w10 |= mask;
                    if ((D_8008BE50_h36A4->w14 & mask) && ch->w108 < 0x18) {
                        D_8008BE50_h36A4->w1C |= mask;
                    }
                    if (ch->h9E != 0) {
                        ch->h9C = ch->h9E;
                        ch->w5C = ch->w70;
                        ch->w60 = ch->w74;
                    }
                } else {
                    D_8008BEB0_h36A4.w4 |= mask;
                }
                ch->hA6 = 0;
            }
            if (ch->hAE != 0 && ch->hAC != 0) {
                ch->hAA = ch->hAE;
                ch->hFC = ch->hF6 + op - ch->hAC - ch->hFE;
                ch->hFA = ch->hAC - (ch->hF6 - ch->hFE);
                op = ch->hAC + ch->hFE;
            } else {
                ch->hFA = op;
                op += ch->hF6;
            }
            r = func_800532A0_h36A4(&D_8008ADD0_h36A4[ch->h7E], op, ch->hF8, &ch->w68);
            if (ch->hE6 != 0) {
                tmp = (r * ch->hE6) >> 8;
                tmp *= D_8006B608_h36A4[D_8008E38C_h36A4];
                if (D_8006B608_h36A4[D_8008E38C_h36A4] & 0x80) {
                    tmp >>= 9;
                    r -= tmp;
                } else {
                    tmp >>= 7;
                    r += tmp;
                }
            }
        }
        ch->w2C = r;
        if (ch->h78 == 0) {
            D_8008BE50_h36A4->w14 |= mask;
        } else {
            D_8008BEB0_h36A4.w8 |= mask;
        }
        ch->w10C |= 0x13;
        op = ch->w34;
        if (op & 1) {
            u32 v = (ch->hBE & 0x7F00) >> 8;

            if (!(ch->hBE & 0x8000)) {
                v = (v * ((r * 15) >> 8)) >> 7;
            } else {
                v = (v * r) >> 7;
            }
            ch->hBC = v;
            if (!(ch->hB0 & 2)) {
                ch->w1C = D_8006C10C_h36A4[ch->hBA];
                ch->hB4 = ch->hB2;
                ch->hB8 = 1;
            }
        }
        if ((op & 2) && !(ch->hB0 & 2)) {
            ch->w20 = D_8006C10C_h36A4[ch->hCC];
            ch->hC6 = ch->hC4;
            ch->hCA = 1;
        }
        ch->h100 = 0;
        ch->h102 = 0;
        ch->w30 = 0;
    }
    ch->hB0 = (ch->hB0 & 0xFFFD) | ((ch->hB0 & 1) << 1);
    if (ch->hFC != 0) {
        ch->hFA += ch->hFC;
        r = func_800532A0_h36A4(&D_8008ADD0_h36A4[ch->h7E], ch->hFA + ch->hF6, ch->hF8, &tmp) << 16;
        ch->hA6 = ch->hAA;
        ch->w64 = (s32)(r - ((ch->w2C << 16) + ch->w30)) / ch->hA6;
        ch->hFC = 0;
    }
    ch->hAC = ch->hFA;
    ch->hFE = ch->hF6;
}

s32 func_80053DDC(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 mask = (1 << arg3) - 1;
    s32 v = *arg0 & ~mask;
    arg1 <<= arg3;
    arg3 = arg1 - v;
    arg3 /= arg2;
    *arg0 = v;
    if (arg1 < v) {
        *arg0 = v | mask;
        arg3--;
    } else {
        arg3++;
    }
    return arg3;
}

void func_80053E50(Unk80051F24 *arg0, Unk8008ADD0 *arg1, s32 arg2) {
    arg0->unk110 = arg2;
    arg0->unk114 = arg1->unk4;
    arg0->unk11A = arg1->unkC;
    arg0->unk11C = arg1->unkE;
    arg0->unk10C |= 0x1FF80;
}

extern Unk8008ADD0 D_8008ADD0[];
void func_80053E84(Unk80051F24 *arg0, s32 arg1) {
    Unk8008ADD0 *e;
    arg0->unk7E = arg1;
    e = &D_8008ADD0[arg1];
    func_80053E50(arg0, e, e->unk0);
}

extern u32 D_8008BEB0_c[] asm("D_8008BEB0");
void func_80053EBC(u8 *arg0, u32 arg1) {
    u32 m = ~arg1;
    D_8008BEB0_c[0] &= m;
    D_8008BEB0_c[4] &= m;
    D_8008BEB0_c[7] &= m;
    D_8008BEB0_c[8] &= m;
    D_8008BEB0_c[9] &= m;
    D_8008BEB0_c[1] &= m;
    D_8008BEB0_c[2] &= m;
    *(s32 *)(arg0 + 0x28) = 0;
    *(s32 *)(arg0 + 0x50) = 0;
}

extern u8 *D_8008BE50_z6 asm("D_8008BE50");
extern s32 D_8008BE18_z6 asm("D_8008BE18");
extern u32 D_8008E398_z6[] asm("D_8008E398");
void f_53EBC_z6(void *) asm("func_80053EBC");
void func_80053F28(u8 *arg0, u32 arg1) {
    if (*(u16 *)(arg0 + 0x78) == 0) {
        arg1 = ~arg1;
        if ((*(u32 *)(D_8008BE50_z6 + 4) &= arg1) == 0) {
            D_8008BE18_z6 = 0;
            *(u16 *)(D_8008BE50_z6 + 0x6E) = 0;
            *(u32 *)D_8008BE50_z6 = 0;
        }
        {
            u8 *b = D_8008BE50_z6;
            *(u32 *)(b + 0x14) &= arg1;
            *(u32 *)(b + 0x8) &= arg1;
            *(u32 *)(b + 0xC) &= arg1;
            *(u32 *)(b + 0x40) &= arg1;
            *(u32 *)(b + 0x44) &= arg1;
            *(u32 *)(b + 0x48) &= arg1;
        }
    } else {
        f_53EBC_z6(arg0);
    }
    *(u32 *)(arg0 + 0x34) = 0;
    D_8008E398_z6[2] |= 0x110;
}

void func_80053FFC(Unk80051F24 *arg0) {
    Unk80051F24 *ch = D_8008BE50;
    ch->unk24 = arg0->unk0[0] << 16;
    ch->unk24 |= arg0->unk0[1] << 24;
    arg0->unk0 += 2;
    ch->unk6C = 0;
}

typedef struct { u8 pad[0x24]; s32 w24; s32 w28; u8 pad2[0x6C - 0x2C]; u16 h6C; } S54048;
extern S54048 *D_8008BE50_y2 asm("D_8008BE50");
void func_80054048(u8 **arg0) {
    S54048 *b = D_8008BE50_y2;
    u8 *p;
    s32 v;
    s32 t;
    s32 old;
    b->h6C = v = *(*arg0)++;
    if (v == 0) {
        b->h6C = 0x100;
    }
    p = *arg0;
    t = (p[0] << 16) | (p[1] << 24);
    *arg0 = p + 2;
    old = D_8008BE50_y2->w24 & 0xFFFF0000;
    D_8008BE50_y2->w28 = (t - old) / D_8008BE50_y2->h6C;
    D_8008BE50_y2->w24 = old;
}

void func_800540E8(Unk80051F24 *arg0) {
    Unk80051F24 *cur = D_8008BE50;
    u8 *p = arg0->unk0;
    s32 hi = (s8)p[1];
    s32 lo = p[0];
    arg0->unk0 = p + 2;
    cur->unk6A = 0;
    hi <<= 20;
    lo <<= 12;
    hi |= lo;
    D_8008E398[2] |= 0x80;
    cur->unk4C = hi;
}

typedef struct { u8 pad[0x4C]; s32 w4C; s32 w50; u8 pad2[0x6A - 0x54]; s16 h6A; } S54130;
extern S54130 *D_8008BE50_w asm("D_8008BE50");
void func_80054130(u8 **arg0) {
    S54130 *b = D_8008BE50_w;
    u8 *p;
    s32 t;
    s32 old;
    b->h6A = *(*arg0)++;
    if (b->h6A == 0) {
        b->h6A = 0x100;
    }
    p = *arg0;
    t = ((s8)p[1] << 20) | (p[0] << 12);
    *arg0 = p + 2;
    old = D_8008BE50_w->w4C & ~0xFFF;
    D_8008BE50_w->w50 = (t - old) / D_8008BE50_w->h6A;
    D_8008BE50_w->w4C = old;
}

void func_800541D8(u8 **arg0) {
    u8 *p = *arg0;
    *arg0 = p + (s16)(p[0] | (p[1] << 8));
}

extern u8 *D_8008BE50_r asm("D_8008BE50");
void func_80054204(u8 **arg0) {
    u8 *cur = D_8008BE50_r;
    u8 *p = *arg0;
    s32 v = *p++;
    *arg0 = p;
    if (v <= *(u16 *)(cur + 0x70)) {
        *arg0 = p + (s16)(p[0] | (p[1] << 8));
    } else {
        *arg0 = p + 2;
    }
}

void func_8005425C(u8 *arg0) {
    u8 *p = *(u8 **)arg0;
    s16 off = p[0] | (p[1] << 8);
    *(u8 **)(arg0 + 0x14) = p + 2;
    *(u8 **)arg0 += off;
}

void func_80054294(s32 *arg0) {
    arg0[0] = arg0[5];
}

void func_800542A0(Unk80051F24 *arg0) {
    u8 v = *arg0->unk0++;
    arg0->unk10C |= 3;
    arg0->unk96 = v << 8;
}

typedef struct { u8 *p; u8 pad[0x96 - 4]; u16 h96; u16 h98; u8 pad2[0xEC - 0x9A]; u16 hEC; } S542C8;
void func_800542C8(S542C8 *arg0) {
    s32 q;
    s32 v = *arg0->p++;
    arg0->h98 = v;
    if (v == 0) {
        arg0->h98 = 0x100;
    }
    q = *arg0->p++ << 8;
    q -= (arg0->h96 &= 0x7F00);
    arg0->hEC = q / arg0->h98;
}

void func_8005434C(Unk80051F24 *arg0) {
    s32 v = *((s8 *)arg0->unk0)++;
    arg0->unk9C = 0;
    arg0->unk10C |= 3;
    arg0->unk9E = 0;
    *(s32 *)&arg0->unk5C = v << 23;
}

typedef struct { u8 *p; u8 pad[0x5C - 4]; s32 w5C; s32 w60; u8 pad2[0x9C - 0x64]; u16 h9C; u16 h9E; } S5437C;
void func_8005437C(S5437C *arg0) {
    s32 q;
    s32 v = *arg0->p++;
    arg0->h9C = v;
    if (v == 0) {
        arg0->h9C = 0x100;
    }
    q = *(s8 *)arg0->p++ << 23;
    q -= (arg0->w5C &= 0xFFFF0000);
    arg0->h9E = 0;
    arg0->w60 = q / arg0->h9C;
}

typedef struct { u8 *p; u8 pad[0x70 - 4]; s32 w70; s32 w74; u8 pad2[0x9E - 0x78]; u16 h9E; } S54408;
void func_80054408(S54408 *arg0) {
    s32 q;
    s32 v;
    arg0->w70 = *(s8 *)arg0->p++ << 23;
    v = *arg0->p++;
    arg0->h9E = v;
    if (v == 0) {
        arg0->h9E = 0x100;
    }
    q = *(s8 *)arg0->p++ << 23;
    q -= arg0->w70;
    arg0->w74 = q / arg0->h9E;
}

void func_80054498(u8 *arg0) {
    *(s32 *)(arg0 + 0x34) |= 0x40;
}

void func_800544AC(u8 *arg0) {
    *(s32 *)(arg0 + 0x34) &= ~0x40;
}

void func_800544C0(Unk80051F24 *arg0) {
    s32 v = *arg0->unk0++;
    arg0->unkA4 = 0;
    arg0->unk10C |= 3;
    arg0->unkA2 = ((v + 0x40) & 0xFF) << 8;
}

typedef struct { u8 *p; u8 pad[0xA2 - 4]; u16 hA2; u16 hA4; u8 pad2[0xF4 - 0xA6]; u16 hF4; } S544F4;
void func_800544F4(S544F4 *arg0) {
    s32 q;
    s32 v = *arg0->p++;
    arg0->hA4 = v;
    if (v == 0) {
        arg0->hA4 = 0x100;
    }
    q = ((*arg0->p++ + 0x40) & 0xFF) << 8;
    q -= (arg0->hA2 &= 0xFF00);
    arg0->hF4 = q / arg0->hA4;
}

void func_80054580(Unk80051F24 *arg0) {
    arg0->unkA8 = *arg0->unk0++;
}

void func_8005459C(Unk80051F24 *arg0) {
    arg0->unkA8 = (arg0->unkA8 + 1) & 0xF;
}

void func_800545B4(Unk80051F24 *arg0) {
    arg0->unkA8 = (arg0->unkA8 - 1) & 0xF;
}

extern u8 D_8008ADD0_u[] asm("D_8008ADD0");
void f_53E50_a(void *, void *, s32) asm("func_80053E50");
void func_800545CC(u8 *arg0) {
    s32 v = *(*(u8 **)arg0)++;
    s32 *e = (s32 *)(D_8008ADD0_u + v * 16);
    f_53E50_a(arg0, e, *e);
    *(u16 *)(arg0 + 0x7E) = v;
    *(u16 *)(arg0 + 0x11E) = 0;
    *(u32 *)(arg0 + 0x34) &= 0xE6FFEFF7;
}

void f_53E50_a(void *, void *, s32) asm("func_80053E50");
extern u8 D_8008ADD0_u[] asm("D_8008ADD0");
void func_80054640(u8 *arg0) {
    s32 v = *(*(u8 **)arg0)++;
    f_53E50_a(arg0, D_8008ADD0_u + v * 16, 0x1010);
    *(u16 *)(arg0 + 0x7E) = v;
    *(u16 *)(arg0 + 0x11E) = 0;
    *(u32 *)(arg0 + 0x34) &= 0xE6FFEFF7;
}

void func_800546AC(Unk80051F24 *ch) {
    u8 idx = *ch->unk0++;
    u16 *tbl = (u16 *)D_8008BE50->unk34;
    if (tbl != NULL) {
        if (tbl[idx] > 0x8000) {
            ch->unk34 &= ~0x1000;
            ch->unk11E = 0;
            return;
        }
        ch->unk18 = (u8 *)tbl + tbl[idx] + 0x20;
        ch->unkFA = 0xFF;
        ch->unk34 = (ch->unk34 & 0xE6FFEFF7) | 0x1000;
    }
}

typedef struct { u8 pad[0xC]; u16 hC; u16 hE; } S54740;
extern S54740 D_8008ADD0_s[] asm("D_8008ADD0");
void func_80054740(u8 *arg0) {
    S54740 *t = &D_8008ADD0_s[*(u16 *)(arg0 + 0x7E)];
    u16 e;
    *(u16 *)(arg0 + 0x11A) = t->hC;
    e = t->hE;
    *(u32 *)(arg0 + 0x10C) |= 0xFF00;
    *(u32 *)(arg0 + 0x34) &= 0xE6FFFFFF;
    *(u16 *)(arg0 + 0x11C) = e;
}

void func_80054788(u8 **arg0) {
    *(s16 *)((u8 *)arg0 + 0xF6) = (s8)*(*arg0)++;
}

void func_800547AC(u8 **arg0) {
    *(u16 *)((u8 *)arg0 + 0xF6) += (s8)*(*arg0)++;
}

void func_800547D8(u8 *arg0) {
    s32 v = *(*(u8 **)arg0)++;
    *(u16 *)(arg0 + 0xAA) = v;
    if (v == 0) {
        *(u16 *)(arg0 + 0xAA) = 0x100;
    }
    *(s16 *)(arg0 + 0xFC) = *(*(s8 **)arg0)++;
}

void func_80054820(u8 *arg0) {
    s32 v = *(*(u8 **)arg0)++;
    *(u16 *)(arg0 + 0xAE) = v;
    if (v == 0) {
        *(u16 *)(arg0 + 0xAE) = 0x100;
    }
    *(u16 *)(arg0 + 0xFE) = 0;
    *(u16 *)(arg0 + 0xAC) = 0;
    *(u16 *)(arg0 + 0xB0) = 1;
}

void func_80054858(u8 *arg0) {
    *(s16 *)(arg0 + 0xAE) = 0;
}

void func_80054860(Unk80051F24 *ch) {
    u32 t;
    s32 v;
    ch->unkF8 = (s8)*ch->unk0++;
    t = ch->unk2C * (u8)ch->unkF8;
    if (ch->unkF8 < 0) {
        v = (t >> 8) - ch->unk2C;
    } else {
        v = t >> 7;
    }
    *(s32 *)&ch->pad60[8] = v;
    ch->unk10C |= 0x10;
}

void func_800548C0(u8 *arg0) {
    s32 w = *(s32 *)(arg0 + 0x2C);
    u32 r;
    *(u16 *)(arg0 + 0xF8) += *(*(s8 **)arg0)++;
    r = w * (r = *(u8 *)(arg0 + 0xF8));
    if (*(s16 *)(arg0 + 0xF8) < 0) {
        r = (r >> 8) - w;
    } else {
        r >>= 7;
    }
    *(s32 *)(arg0 + 0x68) = r;
    *(u32 *)(arg0 + 0x10C) |= 0x10;
}

typedef struct { u8 *pc; u8 p[0x18]; s32 w1C, w20; u8 p2[8]; s32 w2C; u8 p3[4]; u32 w34, w38; u8 p4[4]; s32 w40; u8 p5[0x34]; u16 h78; u8 p6[0x38]; u16 hB2, hB4, hB6, hB8, hBA, hBC, hBE, hC0, hC2, hC4, hC6, hC8, hCA, hCC, hCE; } Sn_h4924;
extern s32 D_8006C10C_h4924[] asm("D_8006C10C");
void func_80054924(Sn_h4924 *p) {
    u32 c;
    u32 r, n;
    s32 k;

    p->w34 |= 1;
    if (p->h78 != 0) {
        p->hB2 = 0;
        c = *p->pc++;
        if (c != 0) {
            p->hBE = c << 8;
        }
    } else {
        p->hB2 = *p->pc++;
    }
    p->w38 = *p->pc++ << 10;
    if (p->w38 == 0) {
        p->w38 = 0x40000;
    }
    p->hBA = *p->pc++;
    k = *(u16 *)&p->w2C;
    n = ((u32)(p->hBE & 0x7F00) >> 8);
    if (!(p->hBE & 0x8000)) {
        r = n * ((k * 15) >> 8);
    } else {
        r = n * k;
    }
    p->hBC = r >> 7;
    p->w1C = D_8006C10C_h4924[p->hBA];
    p->hB4 = p->hB2;
    p->hB8 = 1;
    p->hB6 = 0;
}

typedef struct { u8 *pc; u8 p[0x18]; s32 w1C, w20; u8 p2[8]; s32 w2C; u8 p3[4]; u32 w34, w38; u8 p4[4]; s32 w40; u8 p5[0x34]; u16 h78; u8 p6[0x38]; u16 hB2, hB4, hB6, hB8, hBA, hBC, hBE, hC0, hC2, hC4, hC6, hC8, hCA, hCC, hCE; } Sn_h4A24;
void func_80054A24(Sn_h4A24 *p) {
    u16 c;
    s32 k;
    u16 v;
    u32 r, n;

p->hBE = *p->pc++ << 8;
k = p->w2C;
v = p->hBE;
n = (u32)(v & 0x7F00) >> 8;
    if (!(v & 0x8000)) {
        r = n * ((k * 15) >> 8);
    } else {
        r = n * k;
    }
    p->hBC = r >> 7;
}

typedef struct { u8 *p; u8 pad[0xBE - 4]; u16 hBE; u16 hC0; u16 hC2; } S54A84;
void func_80054A84(S54A84 *arg0) {
    s32 q;
    s32 v;
    v = *arg0->p++;
    if (!v) v = 0x100;
    q = (*arg0->p++ << 8) - arg0->hBE;
    arg0->hC0 = v;
    arg0->hC2 = q / v;
}

s32 f_53DDC_a(void *, s32, s32, s32) asm("func_80053DDC");
void func_80054AF0(u8 *arg0) {
    s32 v = *(*(u8 **)arg0)++;
    if (v == 0) {
        v = 0x100;
    }
    *(u16 *)(arg0 + 0xB6) = v;
    *(s32 *)(arg0 + 0x3C) = f_53DDC_a(arg0 + 0x38, *(*(u8 **)arg0)++, v, 10);
}

void func_80054B50(u8 *arg0) {
    *(s32 *)(arg0 + 0x34) &= ~1;
    *(s16 *)(arg0 + 0x100) = 0;
    *(s32 *)(arg0 + 0x10C) |= 0x10;
}

typedef struct { u8 *pc; u8 p[0x1C]; s32 w20; u8 p2[8]; s32 w2C; u8 p3[4]; u32 w34; u8 p4[8]; s32 w40; u8 p5[0x34]; u16 h78; u8 p6[0x42]; u16 hBC, hBE, hC0, hC2, hC4, hC6, hC8, hCA, hCC, hCE; } Sn_h4B74;
extern s32 D_8006C10C_h4B74[] asm("D_8006C10C");
void func_80054B74(Sn_h4B74 *p) {
    u32 c;

    p->w34 |= 2;
    c = *p->pc++;
    if (p->h78 != 0) {
        p->hC4 = 0;
        if (c != 0) {
            p->hCE = (c & 0x7F) << 8;
        }
    } else {
        p->hC4 = c;
    }
    p->w40 = *p->pc++ << 10;
    if (p->w40 == 0) {
        p->w40 = 0x40000;
    }
    p->hCC = *p->pc++;
    p->w20 = D_8006C10C_h4B74[p->hCC];
    p->hC6 = p->hC4;
    p->hCA = 1;
    p->hC8 = 0;
}

void func_80054C2C(u8 **arg0) {
    *(u16 *)((u8 *)arg0 + 0xCE) = (*(*arg0)++ & 0x7F) << 8;
}

typedef struct { u8 *p; u8 pad[0xCE - 4]; u16 hCE; u16 hD0; u16 hD2; } S54C50;
void func_80054C50(S54C50 *arg0) {
    s32 q;
    s32 v;
    v = *arg0->p++;
    if (!v) v = 0x100;
    q = ((*arg0->p++ & 0x7F) << 8) - arg0->hCE;
    arg0->hD0 = v;
    arg0->hD2 = q / v;
}

void func_80054CC0(u8 *arg0) {
    s32 v = *(*(u8 **)arg0)++;
    if (v == 0) {
        v = 0x100;
    }
    *(u16 *)(arg0 + 0xC8) = v;
    *(s32 *)(arg0 + 0x44) = f_53DDC_a(arg0 + 0x40, *(*(u8 **)arg0)++, v, 10);
}

void func_80054D20(u8 *arg0) {
    *(s32 *)(arg0 + 0x34) &= ~2;
    *(s16 *)(arg0 + 0x102) = 0;
    *(s32 *)(arg0 + 0x10C) |= 3;
}

extern s32 D_8006C10C_a[] asm("D_8006C10C");
void func_80054D44(u8 *arg0) {
    s32 v;
    s32 t;
    *(u32 *)(arg0 + 0x34) |= 4;
    v = *(*(u8 **)arg0)++ << 10;
    *(s32 *)(arg0 + 0x48) = v;
    if (v == 0) {
        *(s32 *)(arg0 + 0x48) = 0x40000;
    }
    *(u16 *)(arg0 + 0xD8) = *(*(u8 **)arg0)++;
    t = D_8006C10C_a[*(u16 *)(arg0 + 0xD8)];
    *(u16 *)(arg0 + 0xD6) = 1;
    *(u16 *)(arg0 + 0xD4) = 0;
    *(s32 *)(arg0 + 0x24) = t;
}

void func_80054DB8(u8 **arg0) {
    *(u16 *)((u8 *)arg0 + 0xDA) = *(*arg0)++ << 7;
}

typedef struct { u8 *p; u8 pad[0xDA - 4]; u16 hDA; u16 hDC; u16 hDE; } S54DD8;
void func_80054DD8(S54DD8 *arg0) {
    s32 q;
    s32 v;
    v = *arg0->p++;
    if (!v) v = 0x100;
    q = (*arg0->p++ << 7) - arg0->hDA;
    arg0->hDC = v;
    arg0->hDE = q / v;
}

void func_80054E44(u8 *arg0) {
    s32 v = *(*(u8 **)arg0)++;
    if (v == 0) {
        v = 0x100;
    }
    *(u16 *)(arg0 + 0xD4) = v;
    *(s32 *)(arg0 + 0x4C) = f_53DDC_a(arg0 + 0x48, *(*(u8 **)arg0)++, v, 10);
}

void func_80054EA4(u8 *arg0) {
    *(s32 *)(arg0 + 0x34) &= ~4;
    *(s16 *)(arg0 + 0x104) = 0;
    *(s32 *)(arg0 + 0x10C) |= 3;
}

extern u8 *D_8008BE50_z asm("D_8008BE50");
extern u32 D_8008BEB0_a[] asm("D_8008BEB0");
extern u32 D_8008E398_a[] asm("D_8008E398");
void func_80054EC8(u8 *arg0, u32 arg1) {
    if (*(u16 *)(arg0 + 0x78) == 0) {
        *(u32 *)(D_8008BE50_z + 0x40) |= arg1;
    } else {
        D_8008BEB0_a[7] |= arg1;
    }
    D_8008E398_a[2] |= 0x110;
}

void func_80054F28(u8 *arg0, u32 arg1) {
    if (*(u16 *)(arg0 + 0x78) == 0) {
        *(u32 *)(D_8008BE50_z + 0x40) &= ~arg1;
    } else {
        D_8008BEB0_a[7] &= ~arg1;
    }
    D_8008E398_a[2] |= 0x110;
    *(u16 *)(arg0 + 0xE0) = 0;
}

void func_80054F90(u8 *arg0, u32 arg1) {
    if (*(u16 *)(arg0 + 0x78) == 0) {
        *(u32 *)(D_8008BE50_z + 0x48) |= arg1;
    } else if (*(u32 *)(arg0 + 0x34) & 0x10000) {
        D_8008BEB0_a[9] |= arg1;
    }
    D_8008E398_a[2] |= 0x100;
}

void func_80055004(u8 *arg0, u32 arg1) {
    if (*(u16 *)(arg0 + 0x78) == 0) {
        *(u32 *)(D_8008BE50_z + 0x48) &= ~arg1;
    } else {
        D_8008BEB0_a[9] &= ~arg1;
    }
    D_8008E398_a[2] |= 0x100;
    *(u16 *)(arg0 + 0xE2) = 0;
}

extern s32 D_8008BEB0[];
void func_8005506C(Unk80051F24 *ch, s32 arg1) {
    if ((u16)ch->unk78 == 0) {
        D_8008BE50->unk44 |= arg1;
    } else {
        D_8008BEB0[8] |= arg1;
    }
    D_8008E398[2] |= 0x100;
}

void func_800550CC(u8 *arg0, u32 arg1) {
    if (*(u16 *)(arg0 + 0x78) == 0) {
        *(u32 *)(D_8008BE50_z + 0x44) &= ~arg1;
    } else {
        D_8008BEB0_a[8] &= ~arg1;
    }
    D_8008E398_a[2] |= 0x100;
}

void func_8005512C(u8 *arg0) {
    *(s16 *)(arg0 + 0xB0) = 1;
}

void func_80055138(void) {
}

void func_80055140(u8 *arg0) {
    if (*(u16 *)(arg0 + 0x78) != 0) {
        *(s16 *)(arg0 + 0xB0) = 4;
    }
}

void func_8005515C(void) {
}

extern u16 D_8008BED8_h asm("D_8008BED8");
void func_80055164(u8 *arg0) {
    u32 v = *(*(u8 **)arg0)++;
    if (*(u16 *)(arg0 + 0x78) == 0) {
        if (v & 0xC0) {
            u8 *b = D_8008BE50_z;
            *(u16 *)(b + 0x72) = (*(u16 *)(b + 0x72) + (v & 0x3F)) & 0x3F;
        } else {
            *(u16 *)(D_8008BE50_z + 0x72) = v;
        }
    } else if (v & 0xC0) {
        u16 *h = (u16 *)D_8008BEB0_a;
        h[20] = (h[20] + (v & 0x3F)) & 0x3F;
    } else {
        D_8008BED8_h = v;
    }
    D_8008E398_a[2] |= 0x10;
}

void func_80055200(u8 *arg0) {
    s32 v = *(*(u8 **)arg0)++;
    *(u32 *)(arg0 + 0x10C) |= 0x900;
    *(u32 *)(arg0 + 0x34) |= 0x1000000;
    *(u16 *)(arg0 + 0x11A) = (*(u16 *)(arg0 + 0x11A) & 0x80FF) | (v << 8);
}

void func_80055244(u8 *arg0) {
    u8 *p = *(u8 **)arg0;
    s32 v = *p;
    *(u8 **)arg0 = p + 1;
    *(u32 *)(arg0 + 0x10C) |= 0x1000;
    *(u16 *)(arg0 + 0x11A) = (*(u16 *)(arg0 + 0x11A) & 0xFF0F) | (v << 4);
}

void func_80055278(u8 **arg0) {
    u32 v = *(*arg0)++;
    *(s32 *)((u8 *)arg0 + 0x10C) |= 0x8000;
    *(u16 *)((u8 *)arg0 + 0x11A) = (*(u16 *)((u8 *)arg0 + 0x11A) & 0xFFF0) | v;
}

void func_800552A8(u8 *arg0) {
    s32 v = *(*(u8 **)arg0)++;
    *(u32 *)(arg0 + 0x10C) |= 0x2200;
    *(u32 *)(arg0 + 0x34) |= 0x8000000;
    *(u16 *)(arg0 + 0x11C) = (*(u16 *)(arg0 + 0x11C) & 0xE03F) | (v << 6);
}

void func_800552EC(u8 *arg0) {
    s32 v = *(*(u8 **)arg0)++;
    *(u32 *)(arg0 + 0x10C) |= 0x4400;
    *(u32 *)(arg0 + 0x34) |= 0x10000000;
    *(u16 *)(arg0 + 0x11C) = (*(u16 *)(arg0 + 0x11C) & 0xFFE0) | v;
}

void func_8005532C(u8 *arg0) {
    s32 v = *(*(u8 **)arg0)++;
    *(u16 *)(arg0 + 0x11A) &= 0x7FFF;
    if (v == 5) {
        *(u16 *)(arg0 + 0x11A) |= 0x8000;
    }
    *(u32 *)(arg0 + 0x10C) |= 0x100;
}

void func_80055370(u8 *arg0) {
    u16 v = *(*(u8 **)arg0)++;
    u16 t = *(u16 *)(arg0 + 0x11C) & 0x3FFF;
    *(u16 *)(arg0 + 0x11C) = t;
    switch (v) {
    case 3:
        *(u16 *)(arg0 + 0x11C) = t | 0x4000;
        break;
    case 5:
        *(u16 *)(arg0 + 0x11C) = t | 0x8000;
        break;
    case 7:
        *(u16 *)(arg0 + 0x11C) = t | 0xC000;
        break;
    }
    *(u32 *)(arg0 + 0x10C) |= 0x200;
}

void func_800553E8(u8 *arg0) {
    s32 v = *(*(u8 **)arg0)++;
    *(u16 *)(arg0 + 0x11C) &= 0xFFDF;
    if (v == 7) {
        *(u16 *)(arg0 + 0x11C) |= 0x20;
    }
    *(u32 *)(arg0 + 0x10C) |= 0x400;
}

extern u8 *D_8008BE50_v asm("D_8008BE50");
void func_8005542C(u8 **arg0) {
    *(s32 *)(D_8008BE50_v + 0x3C) = *(*arg0)++;
}

extern u8 *D_8008BE50_t asm("D_8008BE50");
void func_8005544C(void) {
    *(s32 *)(D_8008BE50_t + 0x3C) = 0;
}

void func_8005545C(Unk80051F24 *arg0) {
    arg0->unkE4 = (arg0->unkE4 + 1) & 3;
    arg0->unk4[arg0->unkE4] = arg0->unk0;
    arg0->unk86[arg0->unkE4] = 0;
    arg0->unk8E[arg0->unkE4] = arg0->unk84;
}

void func_800554AC(Unk80051F24 *ch) {
    u32 n = *ch->unk0++;
    if (n == 0) {
        n = 0x100;
    }
    if ((u16)++ch->unk86[ch->unkE4] != n) {
        ch->unk0 = ch->unk4[ch->unkE4];
        ch->unk84 = ch->unk8E[ch->unkE4];
    } else {
        ch->unkE4 = (ch->unkE4 - 1) & 3;
    }
}

typedef struct { s32 w0; s32 w4[0x20]; u16 h84; u16 h86[4]; u16 h8E[0x2B]; u16 hE4; } S55540;
void func_80055540(S55540 *arg0) {
    u8 *p = (u8 *)arg0->w0;
    s32 v = *p++;
    arg0->w0 = (s32)p;
    if (v == 0) {
        v = 0x100;
    }
    if (arg0->h86[arg0->hE4] + 1 != v) {
        arg0->w0 = (s32)(p + 2);
        return;
    }
    arg0->w0 = (s32)(p + (s16)(p[0] | (p[1] << 8)));
}

void func_800555AC(S55540 *arg0) {
    u8 *p = (u8 *)arg0->w0;
    s32 v = *p++;
    arg0->w0 = (s32)p;
    if (v == 0) {
        v = 0x100;
    }
    if (arg0->h86[arg0->hE4] + 1 != v) {
        arg0->w0 = (s32)(p + 2);
        return;
    }
    arg0->w0 = (s32)(p + (s16)(p[0] | (p[1] << 8)));
    arg0->hE4 = (arg0->hE4 - 1) & 3;
}

typedef struct { s32 w0; s32 w4[0x20]; u16 h84; u16 h86[4]; u16 h8E[0x2B]; u16 hE4; } S55628;
void func_80055628(S55628 *arg0) {
    arg0->h86[arg0->hE4]++;
    arg0->w0 = arg0->w4[arg0->hE4];
    arg0->h84 = arg0->h8E[arg0->hE4];
}

void func_8005567C(u8 **arg0) {
    u32 v = *(*arg0)++;
    *(s16 *)((u8 *)arg0 + 0xEA) = 0;
    *(u16 *)((u8 *)arg0 + 0x7C) = v;
    *(u16 *)((u8 *)arg0 + 0x7A) = v;
    *(u16 *)((u8 *)arg0 + 0xE8) = v;
}

void func_800556A4(u8 *arg0) {
    s32 v = *(*(s8 **)arg0)++;
    if (v != 0) {
        v += *(s16 *)(arg0 + 0xE8);
        if (v <= 0) {
            v = 1;
        } else if (v >= 0x100) {
            v = 0xFF;
        }
    }
    *(s16 *)(arg0 + 0xEA) = v;
}

extern u8 *D_8008BE50_p asm("D_8008BE50");
void func_800556EC(u8 *arg0) {
    if (*(s32 *)(D_8008BE50_p + 0x38) != 0) {
        *(u32 *)(arg0 + 0x34) = (*(u32 *)(arg0 + 0x34) & 0xE6FFEFF7) | 8;
    }
}

void func_80055724(u8 *arg0) {
    *(s32 *)(arg0 + 0x34) &= ~8;
    *(s16 *)(arg0 + 0x11E) = 0;
}

extern Unk80051F24 *D_8008BE50;
void func_8005573C(Unk80051F24 *arg0) {
    Unk80051F24 *ch = D_8008BE50;
    ch->unk78 = *arg0->unk0++;
    ch->unk74 = *arg0->unk0++;
    ch->unk7A = 0;
    ch->unk76 = 0;
}

void func_80055774(Unk80051F24 *arg0) {
    Unk80051F24 *ch = D_8008BE50;
    ch->unk7C = *arg0->unk0++;
    ch->unk7C |= *arg0->unk0++ << 8;
}

void f_55278_x(void *, s32) asm("func_80055278");
void func_800557B0(u8 *arg0, s32 arg1) {
    func_80055244(arg0);
    f_55278_x(arg0, arg1);
}

void f_54EC8_a(void *) asm("func_80054EC8");
void func_800557EC(u8 *arg0) {
    s32 v = *(*(u8 **)arg0)++;
    *(u16 *)(arg0 + 0xE0) = v != 0 ? v + 1 : 0x101;
    f_54EC8_a(arg0);
}

void func_80055830(u8 **arg0) {
    u32 v = *(*arg0)++;
    if (v != 0) {
        *(u16 *)((u8 *)arg0 + 0xE0) = v + 1;
    } else {
        *(u16 *)((u8 *)arg0 + 0xE0) = 0x101;
    }
}

void f_54F90_a(void *) asm("func_80054F90");
void func_80055860(u8 *arg0) {
    s32 v = *(*(u8 **)arg0)++;
    *(u16 *)(arg0 + 0xE2) = v != 0 ? v + 1 : 0x101;
    f_54F90_a(arg0);
}

void func_800558A4(u8 **arg0) {
    u32 v = *(*arg0)++;
    if (v != 0) {
        *(u16 *)((u8 *)arg0 + 0xE2) = v + 1;
    } else {
        *(u16 *)((u8 *)arg0 + 0xE2) = 0x101;
    }
}

void func_800558D4(u8 *arg0, u32 arg1) {
    *(u32 *)(arg0 + 0x34) &= ~0x37;
    func_80054F28(arg0, arg1);
    func_80055004(arg0, arg1);
    func_800550CC(arg0, arg1);
    *(u16 *)(arg0 + 0xB0) &= 0xFFFA;
}

void func_8005593C(u8 *arg0) {
    *(s32 *)(arg0 + 0x34) |= 0x10;
}

void func_80055950(u8 *arg0) {
    *(s32 *)(arg0 + 0x34) &= ~0x10;
}

void func_80055964(u8 *arg0) {
    *(s32 *)(arg0 + 0x34) |= 0x20;
}

void func_80055978(u8 *arg0) {
    *(s32 *)(arg0 + 0x34) &= ~0x20;
}

extern s32 D_8008BE30_a[] asm("D_8008BE30");
extern s32 D_80089E3C_w asm("D_80089E3C");
void f_4F5D8_b(s32 *) asm("func_8004F5D8");
void func_8005598C(u8 *arg0) {
    D_8008BE30_a[0] = *(*(u8 **)arg0)++;
    D_8008BE30_a[1] = D_80089E3C_w;
    D_8008BE30_a[2] = *(u16 *)(arg0 + 0xA2) >> 8;
    D_8008BE30_a[3] = *(u16 *)(arg0 + 0x96) >> 8;
    f_4F5D8_b(D_8008BE30_a);
    D_80089E3C_w ^= 3;
}

void func_80055A04(u8 *arg0) {
    *(s32 *)(arg0 + 0x34) |= 0x100000;
}

void func_80055A18(s32 *arg0) {
    arg0[0]++;
}

void func_80055A2C(s32 arg0, s32 arg1) {
    *(s32 *)(D_8008BE50_v + 0x8) |= arg1;
}

void func_80055A4C(s32 arg0, s32 arg1) {
    *(s32 *)(D_8008BE50_v + 0x8) &= ~arg1;
}

void func_80055A6C(u8 **arg0) {
    *(u16 *)((u8 *)arg0 + 0xE6) = *(*arg0)++;
}

void func_80055A88(u8 *arg0) {
    *(s16 *)(arg0 + 0xE6) = 0;
}

void func_80055A90(s32 arg0, s32 arg1) {
    *(s32 *)(D_8008BE50_v + 0x18) |= arg1;
}

void f_53F28_t(void) asm("func_80053F28");
void func_80055AB0(void) {
    f_53F28_t();
}

extern s32 D_8008BEB0[];

void func_80055AD0(void) {
    s32 m;
    if (D_8008E3A8.unkC != 0) {
        SpuSetIRQ(0);
        SpuSetIRQCallback(0);
        func_8004BD70(D_8008E3A8.unkC);
        func_8004BE5C(D_8008E3A8.unk10, 0x1030);
        func_8004BE5C(D_8008E3A8.unk10 + 1, 0x1030);
        m = D_8008E3A8.unkC;
        D_8008E3A8.unkC = 0;
        D_8008BEB0[8] &= ~m;
        D_8008E398[2] |= 0x100;
    }
}

extern s32 D_8008BEB0[];

s32 func_80055B70(void) {
    s32 i;
    u32 mask;
    u32 bits;
    do {
        mask = 0xC00000;
        bits = D_8008BEB0[0] | D_8008BEB0[4];
        for (i = 11; i != 0; i--, mask >>= 1) {
            if (!(bits & mask)) {
                break;
            }
        }
        if (i != 0) {
            return i + 11;
        }
        func_8004E538(0, 0x40000000);
    } while (bits != (D_8008BEB0[0] | D_8008BEB0[4]));
    return -1;
}

extern s16 D_8006B708[];
void func_8004BDE0(s32, s16, s16, s32);
void func_8004BE28(s32, s32);
void func_8004BE40(s32, s32);
void func_8004BE5C(s32, s32);
void func_8004BEA8(s32, s32, s32);
void func_8004BED8(s32, s32);
void func_8004BF00(s32, s32);
void func_8004BF28(s32, s32, s32);
void func_8004BF5C(s32, s32, s32);
void func_80055C00(s32 voice, s32 mode, s32 a2, s32 a3) {
    s16 l;
    s16 r;
    s16 h;
    if (D_8008E398[1] & 2) {
        l = r = (D_8008E3A8.unk40 * D_8006B708[0x80]) >> 16;
    } else if (mode == 1) {
        l = D_8008E3A8.unk40 >> 1;
        r = 0;
    } else if (mode == 2) {
        l = 0;
        r = D_8008E3A8.unk40 >> 1;
    } else if (mode == 3) {
        h = D_8008E3A8.unk40 >> 1;
        l = r = (h >> 1) + (h >> 2);
    } else {
        u32 p = D_8008E3A8.unk4D;
        l = (D_8008E3A8.unk40 * D_8006B708[p]) >> 16;
        p ^= 0xFF;
        r = (D_8008E3A8.unk40 * D_8006B708[p]) >> 16;
    }
    func_8004BDE0(voice, l, r, 0);
    func_8004BE28(voice, D_8008E3A8.unk58);
    func_8004BE40(voice, a2);
    func_8004BE5C(voice, a3);
    func_8004BEA8(voice, 0, 1);
    func_8004BED8(voice, 0xF);
    func_8004BF00(voice, 0xF);
    func_8004BF28(voice, 0x7F, 3);
    func_8004BF5C(voice, 6, 3);
}

void func_80055AD0(void);
void func_80055DBC(void) {
    func_80055AD0();
}

void func_8004BDE0(s32, s16, s16, s32);
void func_80055DDC(s32 *arg0) {
    s32 v = *arg0;
    D_8008E3A8.unk48 = 0;
    D_8008E3A8.unk40 = v;
    if (D_8008E3A8.unkC != 0) {
        func_8004BDE0(D_8008E3A8.unk10, (s16)(v >> 1), 0, 0);
        func_8004BDE0(D_8008E3A8.unk10 + 1, 0, (s16)(D_8008E3A8.unk40 >> 1), 0);
    }
}

void func_80055E4C(s32 *arg0) {
    s16 d;
    if (arg0[0] == 0) {
        d = 1;
    } else {
        d = arg0[0];
    }
    D_8008E3A8.unk44 = (s16)((s16)(arg0[1] - D_8008E3A8.unk40) / d);
    D_8008E3A8.unk48 = d;
}

u32 func_80055ECC(u32 *arg0) {
    D_8008E3A8.unk28++;
    (*arg0)++;
    if (D_8008E3A8.unk3C - 1 < *arg0) {
        *arg0 = 0;
    }
    return *arg0;
}

extern s32 D_8008BEB0[];
extern volatile s32 D_8008BE20;
void func_80056198(void);
void func_8004AFC4(s32, s32);
void func_8004BCC4(s32, s32);

void func_80055F20(void) {
    s32 v;
    s32 *h;
    s32 vol;
    u32 m;
    v = func_80055B70();
    if (v != -1) {
        SpuSetIRQ(0);
        SpuSetIRQCallback(0);
        h = (s32 *)(D_8008E3A8.unk2C + 0x80);
        if (h[10] != 0 && D_8008E3A8.unk48 == 0) {
            vol = D_8008E3A8.unk40;
            D_8008E3A8.unk40 = 0;
            func_8004AFC4(h[10], vol >> 8);
        }
        D_8008E3A8.unk0 = D_8008E3A8.unk2C;
        D_8008E3A8.unk14 = h[4];
        D_8008E3A8.unk18 = h[8];
        D_8008E3A8.unk10 = v;
        D_8008E3A8.unkC = (1 << v) | (1 << (v + 1));
        D_8008E3A8.unk34 = 0;
        func_8004BE5C(v, 0x1030);
        func_8004BE5C(v + 1, 0x1030);
        func_8004BD70(D_8008E3A8.unkC);
        D_8008E3A8.unk8 = h[6];
        D_8008E3A8.unk58 = ((u16 *)h)[14];
        SpuSetTransferMode(0);
        SpuSetTransferStartAddr(0xF100);
        D_8008BE20 = 1;
        func_8004BD24(func_80056198);
        func_8004BCC4(D_8008E3A8.unk0 + 0xD0, 0x2000);
        func_80055ECC((u32 *)&D_8008E3A8.unk34);
        func_80055ECC((u32 *)&D_8008E3A8.unk34);
        D_8008BEB0[8] &= ~D_8008E3A8.unkC;
        D_8008BEB0[9] &= ~D_8008E3A8.unkC;
        D_8008BEB0[7] &= ~D_8008E3A8.unkC;
        D_8008E398[2] |= 0x100;
    }
}

extern volatile s32 D_8008BE20;
void func_800560D0(s32 arg0, s32 addr, void (*cb)()) {
    if (D_8008E3A8.unkC != 0) {
        func_8004BD24(0);
        D_8008BE20 = 0;
        if (D_8008E3A8.unk14 > 0xE60) {
            D_8008E3A8.unk0 += arg0;
            SpuSetIRQCallback(cb);
        } else {
            SpuSetIRQCallback(func_80055AD0);
            addr = 0x1030;
        }
        SpuSetIRQAddr(addr + 8);
        func_8004BD54(D_8008E3A8.unkC);
        SpuSetIRQ(1);
    }
}

void func_80055C00(s32, s32, s32, s32);
void func_800560D0(s32, s32, void (*)());
void func_80056364();
void func_80056198(void) {
    func_80055C00(D_8008E3A8.unk10, 1, 0xF100, 0x10100);
    func_80055C00(D_8008E3A8.unk10 + 1, 2, 0xF900, 0x10900);
    func_800560D0(0x2000, 0x10100, func_80056364);
}

void func_8004B2B8(void);
void func_8004BCC4(s32, s32);

s32 func_80056208(s32 addr, s32 addr2, s32 size, void (*cb)()) {
    s32 *h;
    if (D_8008E3A8.unkC != 0) {
        h = (s32 *)(D_8008E3A8.unk0 + 0x80);
        if (*h == 0x4F414B41) {
            SpuSetIRQ(0);
            SpuSetTransferStartAddr(addr);
            func_8004B2B8();
            func_80055ECC((u32 *)&D_8008E3A8.unk34);
            func_8004BCC4(D_8008E3A8.unk0 + 0xD0, size - 0xD0);
            D_8008E3A8.unk20 = h[1];
            D_8008E3A8.unk18 = h[8];
            if ((u32)h[4] > (u32)h[8]) {
                SpuSetIRQCallback(cb);
                D_8008E3A8.unk0 += size;
                if (D_8008E3A8.unk34 == 0) {
                    D_8008E3A8.unk0 = D_8008E3A8.unk2C;
                }
            } else {
                SpuSetIRQCallback(func_80055AD0);
                addr2 = 0x1030;
                addr = addr2;
            }
            func_8004BE5C(D_8008E3A8.unk10, addr);
            func_8004BE5C(D_8008E3A8.unk10 + 1, addr2);
            SpuSetIRQAddr(addr + 8);
            SpuSetIRQ(1);
        }
    }
    return addr;
}

s32 func_80056208(s32, s32, s32, void (*)());
void func_80056394();
void func_80056364(void) {
    func_80056208(0xF100, 0xF900, 0x1000, func_80056394);
}

void func_80056394(void) {
    func_80056208(0x10100, 0x10900, 0x1000, func_80056364);
}

typedef struct { s32 x0, x4, x8, xC, x10, x14, x18, x1C, x20, x24, x28, x2C, x30, x34, x38; u32 x3C; } S563CC_h63CC;
typedef struct { u32 v; } T563CC_h63CC;
extern S563CC_h63CC D_8008E3A8_h63CC asm("D_8008E3A8");
extern T563CC_h63CC D_8008BEE4_h63CC asm("D_8008BEE4");
extern void func_80055AD0_h63CC() asm("func_80055AD0");
void func_800563CC(s32 *a0) {
    func_80055AD0_h63CC();
    D_8008E3A8_h63CC.x34 = -1;
    D_8008E3A8_h63CC.x20 = 0;
    D_8008E3A8_h63CC.x24 = 0;
    D_8008E3A8_h63CC.x28 = 0;
    D_8008E3A8_h63CC.x38 = 0;
    D_8008E3A8_h63CC.x8 = 0x1000000;
    D_8008E3A8_h63CC.x3C = D_8008BEE4_h63CC.v >> 12;
    D_8008E3A8_h63CC.x2C = a0[0];
    D_8008E3A8_h63CC.x30 = a0[1];
}
