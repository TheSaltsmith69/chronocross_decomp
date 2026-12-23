#include "common.h"
#include "sound.h"

typedef struct { u8 pad[0x7E]; u16 h7E; u8 pad80[0x110 - 0x80]; s32 w110; s32 w114; } S4DE10;
u16 func_8004DE10(s32 arg0, S4DE10 *arg1) {
    if ((arg0 & 0x20) && (u32)(arg1->h7E - 0x20) < 0x40) {
        arg1->w110 += 0x30000;
        arg1->w114 += 0x30000;
        arg1->h7E += 0x20;
    }
    return arg1->h7E;
}

typedef struct { u8 pad[0x7E]; u16 h7E; u8 pad80[0x110 - 0x80]; s32 w110; s32 w114; } S4DE64;
u16 func_8004DE64(s32 arg0, S4DE64 *arg1) {
    if ((arg0 & 0x20) && (u32)(arg1->h7E - 0x20) < 0x40) {
        arg1->w110 -= 0x30000;
        arg1->w114 -= 0x30000;
        arg1->h7E -= 0x20;
    }
    return arg1->h7E;
}

typedef struct { u8 p[8]; u32 w8, wC; } Mq_hDEB8;
typedef struct { u8 p[0x108]; s32 w108; u8 p1[0x18]; } Vq_hDEB8;
extern Mq_hDEB8 *D_8008ABF8_hDEB8 asm("D_8008ABF8");
extern Mq_hDEB8 *D_8008BE50_hDEB8 asm("D_8008BE50");
extern Vq_hDEB8 *D_8008ABF4_hDEB8 asm("D_8008ABF4");
extern Mq_hDEB8 D_8008BEB0_hDEB8 asm("D_8008BEB0");
/* Free the hardware voices that only the paused song still holds. */
void func_8004DEB8(void) {
    u32 m, r, v, x, b, k;
    s32 i, n;
    Vq_hDEB8 *e;

    i = (s32)D_8008ABF8_hDEB8;
    if (i == 0) {
        return;
    }
    m = (u32)D_8008BE50_hDEB8;
    x = ((Mq_hDEB8 *)m)->w8;
    v = ((Mq_hDEB8 *)m)->wC;
    k = x & v;
    b = ((Mq_hDEB8 *)i)->w8 & ((Mq_hDEB8 *)i)->wC;
    m = ((Mq_hDEB8 *)i)->wC;
    i = ~k | b;
    m = ~(m & i);
    m &= v;
    m &= 0xFFFFFF;
    r = 0;
    for (i = 0; m != 0; i++) {
        if (m & (1 << i)) {
            n = 0x20;
            e = D_8008ABF4_hDEB8;
            do {
                if (e->w108 == i) {
                    e->w108 = 0x18;
                    r |= 1 << i;
                }
                e++;
            } while (--n != 0);
            m &= ~(1 << i);
        }
    }
    D_8008BEB0_hDEB8.wC = r | D_8008BEB0_hDEB8.wC;
}

s32 func_8004DF98(u32 *arg0) {
    s32 n = 0;
    u32 m = 1;
    if (arg0[1] != 0) {
        u32 v = arg0[1];
        do {
            if (v & m) {
                n++;
            }
            m <<= 1;
        } while (m != 0 && m <= v);
    }
    return n;
}

void f_53E84_e(void *, s32) asm("func_80053E84");
void func_8004DFDC(u8 *arg0, s32 arg1) {
    *(u16 *)(arg0 + 0x96) = 0x6E00;
    *(s32 *)(arg0 + 0x5C) = 0x32000000;
    *(s32 *)(arg0 + 0x0) = arg1;
    *(u16 *)(arg0 + 0xF6) = 0;
    *(u16 *)(arg0 + 0xF8) = 0;
    *(u16 *)(arg0 + 0xAE) = 0;
    *(s32 *)(arg0 + 0x30) = 0;
    *(u16 *)(arg0 + 0xFC) = 0;
    *(u16 *)(arg0 + 0xA6) = 0;
    *(u16 *)(arg0 + 0xEA) = 0;
    *(u16 *)(arg0 + 0xE8) = 0;
    *(u16 *)(arg0 + 0x9C) = 0;
    *(s32 *)(arg0 + 0x68) = 0;
    *(u16 *)(arg0 + 0xE6) = 0;
    *(u16 *)(arg0 + 0xE4) = 0;
    *(s32 *)(arg0 + 0x34) = 0;
    *(u16 *)(arg0 + 0x104) = 0;
    *(u16 *)(arg0 + 0xB0) = 0;
    *(u16 *)(arg0 + 0x84) = 0xFFFF;
    *(u16 *)(arg0 + 0x11E) = 0;
    *(u16 *)(arg0 + 0xDA) = 0;
    *(u16 *)(arg0 + 0xCE) = 0;
    *(u16 *)(arg0 + 0xBE) = 0;
    *(u16 *)(arg0 + 0xDC) = 0;
    *(u16 *)(arg0 + 0xD0) = 0;
    *(u16 *)(arg0 + 0xC0) = 0;
    *(u16 *)(arg0 + 0xD4) = 0;
    *(u16 *)(arg0 + 0xC8) = 0;
    *(u16 *)(arg0 + 0xB6) = 0;
    *(u16 *)(arg0 + 0xE2) = 0;
    *(u16 *)(arg0 + 0xE0) = 0;
    f_53E84_e(arg0, 0);
}

u32 func_8004E084(u8 *arg0, u32 arg1) {
    u32 i;
    u32 r;
    i = 0;
    r = 0;
    for (; i < 32; i++, arg0 += 0x124) {
        if (arg1 & (1 << i)) {
            u32 v = *(u32 *)(arg0 + 0x108);
            if (v < 24) {
                r |= 1 << v;
            }
        }
    }
    return r;
}

typedef struct { u8 * w0; u8 _1[0x2C]; u32 w30; u32 w34; u8 _3[0x24]; u32 w5C; u8 _4[0x8]; u32 w68; u8 _5[0xE]; u16 h7A; u16 h7C; u8 _7[0x18]; u16 h96; u8 _8[0x4]; u16 h9C; u16 h9E; u16 hA0; u16 hA2; u16 hA4; u16 hA6; u8 _14[0x6]; u16 hAE; u16 hB0; u8 _16[0x4]; u16 hB6; u8 _17[0x6]; u16 hBE; u16 hC0; u8 _19[0x6]; u16 hC8; u8 _20[0x4]; u16 hCE; u16 hD0; u8 _22[0x2]; u16 hD4; u8 _23[0x4]; u16 hDA; u16 hDC; u8 _25[0x2]; u16 hE0; u16 hE2; u16 hE4; u16 hE6; u16 hE8; u16 hEA; u8 _31[0x4]; u16 hF0; u8 _32[0x4]; u16 hF6; u16 hF8; u8 _34[0x2]; u16 hFC; u8 _35[0x6]; u16 h104; u8 _36[0x2]; u32 w108; u32 w10C; u8 _38[0xC]; u16 h11C; u8 _e[0x6]; } Vc_hE0D0;
typedef struct { u32 w0; u32 w4; u32 w8; u32 wC; u32 w10; u32 w14; u32 w18; u32 w1C; u32 w20; u32 w24; u8 _10[0x4]; u32 w2C; void * w30; u8 * w34; u8 * w38; u32 w3C; u32 w40; u32 w44; u32 w48; u32 w4C; u32 w50; u8 _20[0x16]; u16 h6A; u16 h6C; u8 _22[0x2]; u16 h70; u8 _23[0x4]; u16 h76; u16 h78; u16 h7A; u16 h7C; } Gc_hE0D0;
typedef struct { u8 p[0x20]; u32 w20, w24, w28, w2C; s32 w30, w34; u8 p1[8]; u16 h40[1]; } Sq_hE0D0;
typedef struct { s32 w0, w4; } Pq_hE0D0;
extern void func_8004E0D0_hE0D0(Sq_hE0D0 *, u32) asm("func_8004E0D0");
extern Gc_hE0D0 *D_8008BE50_hE0D0 asm("D_8008BE50");
extern Pq_hE0D0 *D_8008ABF8_hE0D0 asm("D_8008ABF8");
extern s32 D_8008ABF4_hE0D0 asm("D_8008ABF4");
extern u32 func_8004E084_hE0D0(s32, s32) asm("func_8004E084");
extern u32 D_8008BEB0_hE0D0[] asm("D_8008BEB0");
extern u32 D_8008E3B4_hE0D0 asm("D_8008E3B4");
extern u32 D_8008E404_hE0D0 asm("D_8008E404");
extern Vc_hE0D0 D_80087980_hE0D0[] asm("D_80087980");
extern u8 D_8006B5D4_hE0D0[] asm("D_8006B5D4");
extern s32 D_80089E3C_hE0D0 asm("D_80089E3C");
extern void func_80053E84_hE0D0(Vc_hE0D0 *, s32) asm("func_80053E84");
extern u32 D_8008E398_hE0D0[] asm("D_8008E398");
void func_8004E0D0_hE0D0(Sq_hE0D0 *s, u32 msk) {
    Sq_hE0D0 *p = s;
    u32 act, bit, k;
    u8 *t, *y;
    s32 x, w, m;
    u16 *q;
    Vc_hE0D0 *v;
    u32 n;

    D_8008BE50_hE0D0->w30 = s;
    act = s->w20;
    if (D_8008ABF8_hE0D0) bit = func_8004E084_hE0D0(D_8008ABF4_hE0D0, D_8008ABF8_hE0D0->w4);
    else bit = 0;
    m = 0xFFFFFF;
    D_8008BEB0_hE0D0[3] |= ~bit & (~(D_8008BEB0_hE0D0[0] | D_8008E3B4_hE0D0) & m);
    D_8008BE50_hE0D0->w1C = 0;
    D_8008BE50_hE0D0->w18 = 0;
    if (D_8008E404_hE0D0 & 1) {
        D_8008BE50_hE0D0->w4 = 0;
        D_8008BE50_hE0D0->w20 |= act & msk;
    } else {
        D_8008BE50_hE0D0->w20 = 0;
        D_8008BE50_hE0D0->w4 |= act & msk;
    }
    D_8008BE50_hE0D0->w8 = p->w24;
    D_8008BE50_hE0D0->wC = p->w28;
    D_8008BE50_hE0D0->w0 &= ~0x33;
    x = p->w30;
    t = 0;
    y = (u8 *)p + (x + 0x30);
    if (x) t = y;
    D_8008BE50_hE0D0->w34 = t;
    x = p->w34;
    t = 0;
    y = (u8 *)p + (x + 0x34);
    if (x) t = y;
    D_8008BE50_hE0D0->w38 = t;
    D_8008BE50_hE0D0->w3C = 0;
    bit = D_80089E3C_hE0D0 = 1;
    n = 0;
    v = D_80087980_hE0D0;
    q = s->h40;
    for (; n < 0x20; n++) {
        if (act & bit & msk) {
            k = 4;
            v->w0 = (u8 *)q + *q;
            q++;
            if (D_8008E404_hE0D0 & 0x100) k = 0x1E4;
            v->h7C = 2; v->h96 = 0x7F00; v->w5C = 0x3FFF0000; v->hF0 = 0x4000; v->h7A = k; v->hF8 = 0; v->hF6 = 0; v->hAE = 0; v->w30 = 0; v->hFC = 0; v->hA6 = 0; v->hEA = 0; v->hE8 = 0; v->hA2 = 0x8000; v->hA4 = 0; v->hAE = 0; v->hA0 = 0; v->h9C = 0; v->w68 = 0; v->h9E = 0; v->hE6 = 0; v->hB0 = 0; v->h104 = 0; v->hE4 = 0; v->w34 = ((D_8008BE50_hE0D0->wC & bit) == 0) << 6; v->hDA = 0; v->hCE = 0; v->hBE = 0; v->hDC = 0; v->hD0 = 0; v->hC0 = 0; v->hD4 = 0; v->hC8 = 0; v->hB6 = 0; v->hE2 = 0; v->hE0 = 0;
            func_80053E84_hE0D0(v, 0);
        } else {
            if ((act & bit) && !(bit & msk)) q++;
            v->h7A = 3;
            v->h7C = 1;
            v->w0 = D_8006B5D4_hE0D0;
            v->w10C |= 0x4400;
            v->h11C = (v->h11C & 0xFFE0) | 5;
        }
        v->w108 = 0x18;
        act &= ~bit;
        v++;
        bit <<= 1;
    }
    D_8008BE50_hE0D0->w24 = 0xFFFF0000;
    D_8008BE50_hE0D0->w2C = 1;
    D_8008BE50_hE0D0->h6C = 0;
    D_8008BE50_hE0D0->w4C = 0;
    D_8008BE50_hE0D0->h6A = 0;
    D_8008BE50_hE0D0->w50 = 0;
    D_8008E398_hE0D0[2] = 0;
    D_8008BE50_hE0D0->h7A = 0;
    D_8008BE50_hE0D0->h78 = 0;
    D_8008BE50_hE0D0->h76 = 0;
    D_8008BE50_hE0D0->h7C = 0;
    D_8008BE50_hE0D0->w40 = 0;
    D_8008BE50_hE0D0->w44 = 0;
    D_8008BE50_hE0D0->w48 = 0;
    D_8008BE50_hE0D0->h70 = 0;
    D_8008BE50_hE0D0->w14 = 0;
    D_8008BE50_hE0D0->w10 = 0;
    D_8008E398_hE0D0[2] |= 0x100;
}

extern u8 D_8006B5D4_z5[] asm("D_8006B5D4");
extern u8 *D_8008E408_z5[] asm("D_8008E408");
void f_4BF5C_z5(s32, s32, s32) asm("func_8004BF5C");
void func_8004E464(u8 *arg0, u8 *arg1, u32 arg2) {
    if (*(s32 *)(arg0 + 4) != 0 && (arg2 == 0 || arg2 == *(u16 *)(arg0 + 0x6E))) {
        u32 i;
        u8 **s;
        *(s32 *)(arg0 + 0x1C) = -1;
        for (i = 32; i != 0; i--) {
            *(u16 *)(arg1 + 0x7A) = 3;
            *(u16 *)(arg1 + 0x7C) = 1;
            *(void **)arg1 = D_8006B5D4_z5;
            arg1 += 0x124;
        }
        *(u16 *)(arg0 + 0x6E) = 0;
        *(s32 *)(arg0 + 0x14) = 0;
        *(s32 *)(arg0 + 0x10) = 0;
        s = D_8008E408_z5;
        for (i = 0; i < 24; i++, s++) {
            if (*s == arg0) {
                *s = NULL;
                f_4BF5C_z5(i, 5, 3);
            }
        }
    }
}

typedef struct {
    u8 pad0[0x28];
    s32 unk28;
    u8 pad2C[8];
    u32 unk34;
    u8 pad38[0x18];
    s32 unk50;
    u8 pad54[0x18];
    s32 unk6C;
    u8 pad70[0xB4];
} C8004E538;
extern C8004E538 D_80089E40_c[] asm("D_80089E40");
void func_80053EBC();
extern s32 D_8008BEB0[];
void func_8004E538(s32 id, s32 flags) {
    u32 bit = 0x1000;
    C8004E538 *ch = D_80089E40_c;
    u32 mask = D_8008BEB0[0] | D_8008BEB0[4];
    u32 i;
    s32 max;
    if (flags & 0x0FFFFFFF) {
        for (i = 0; i < 12; i++, ch++, bit <<= 1) {
            if ((mask & bit) && (ch->unk28 & flags)) {
                if (ch->unk34 & 0x100000) {
                ch->unk34 |= 0x200000;
            } else {
                D_8008BEB0[3] |= bit;
                func_80053EBC(ch, bit);
                ch->unk34 = 0;
            }
            }
        }
    } else if (flags < 0) {
        ch = &D_80089E40_c[id];
        bit <<= id;
        if (mask & bit) {
            func_8004E538(ch->unk50, 0);
        }
        bit <<= 1;
        ch++;
        if (mask & bit) {
            func_8004E538(ch->unk50, 0);
        }
        return;
    } else if (flags & 0x40000000) {
        for (i = 0; i < 12; i++, ch++, bit <<= 1) {
            if (ch->unk28 != 0) {
                mask &= ~bit;
            }
        }
        ch = D_80089E40_c;
        bit = 0x1000;
        max = 0;
        for (i = 0; i < 12; i++, ch++, bit <<= 1) {
            if ((mask & bit) && max < ch->unk6C) {
                max = ch->unk6C;
            }
        }
        ch = D_80089E40_c;
        bit = 0x1000;
        for (i = 0; i < 12; i++, ch++, bit <<= 1) {
            if ((mask & bit) && max == ch->unk6C) {
                if (ch->unk34 & 0x100000) {
                ch->unk34 |= 0x200000;
            } else {
                D_8008BEB0[3] |= bit;
                func_80053EBC(ch, bit);
                ch->unk34 = 0;
            }
            }
        }
    } else {
        for (i = 0; i < 12; i++, ch++, bit <<= 1) {
            if (mask & bit) {
                if (id == -1) {
                    if (ch->unk50 < 0) {
                        if (ch->unk34 & 0x100000) {
                ch->unk34 |= 0x200000;
            } else {
                D_8008BEB0[3] |= bit;
                func_80053EBC(ch, bit);
                ch->unk34 = 0;
            }
                    }
                } else if (ch->unk50 == id) {
                    if (ch->unk34 & 0x100000) {
                ch->unk34 |= 0x200000;
            } else {
                D_8008BEB0[3] |= bit;
                func_80053EBC(ch, bit);
                ch->unk34 = 0;
            }
                }
            }
        }
    }
    D_8008E398[2] |= 0x110;
}

typedef struct { u8 p[0x28]; u32 w28; u8 p1[0x24]; s32 w50, w54, w58; u8 p2[0x10]; s32 w6C; u8 p3[8]; u16 h78, h7A, h7C, h7E, h80, h82; u8 p4[0x16]; u16 h9A, h9C, h9E, hA0, hA2, hA4; u8 p5[0x4A]; u16 hF0; u8 p6[0x16]; s32 w108; u8 p7[0x18]; } Tr_hE898;
typedef struct { s32 w0; u32 w4; s32 w8; u8 bC, bD; } Cm_hE898;
typedef struct { u32 w0, w4, w8, wC, w10, w14, w18, w1C, w20, w24; } Fg_hE898;
extern s32 D_8008E408_hE898[] asm("D_8008E408");
extern Fg_hE898 D_8008BEB0_hE898 asm("D_8008BEB0");
extern Tr_hE898 D_80089E40_hE898[] asm("D_80089E40");
extern s32 D_8008E404_hE898 asm("D_8008E404");
extern void func_8004DFDC_hE898(Tr_hE898 *, s32) asm("func_8004DFDC");
extern void func_8004BF5C_hE898(s32, s32, s32) asm("func_8004BF5C");
void func_8004E898(Tr_hE898 *o, Cm_hE898 *a, u32 m, s32 b) {
    Tr_hE898 *t;
    u32 i;

    o->w50 = a->w0;
    o->w28 = a->w4;
    o->h80 = *(u8 *)&a->w8 << 8;
    o->hA2 = 0x8000;
    o->h82 = 0;
    o->hA4 = 0;
    o->hF0 = (*(u16 *)&a->bC & 0x7F) << 8;
    o->hA0 = 0;
    o->h7A = 2;
    o->h7C = 1;
    o->h78 = 1;
    o->w6C = -2;
    o->w54 = 0;
    o->h9A = 0;
    func_8004DFDC_hE898(o, b);
    D_8008E408_hE898[o->w108] = 0;
    func_8004BF5C_hE898(o->w108, 5, 3);
    D_8008BEB0_hE898.w0 |= m;
    D_8008BEB0_hE898.wC |= m;
    m = ~m;
    D_8008BEB0_hE898.w4 &= m;
    D_8008BEB0_hE898.w8 &= m;
    D_8008BEB0_hE898.w1C &= m;
    D_8008BEB0_hE898.w20 &= m;
    D_8008BEB0_hE898.w24 &= m;
    if (D_8008E404_hE898 & 2) {
        m = 0x1000;
        o = D_80089E40_hE898;
        for (i = 12; i != 0; i--, o++, m <<= 1) {
            u32 f = D_8008BEB0_hE898.w0;

            if ((f & m) && !(o->w28 & 0x2000000)) {
                D_8008BEB0_hE898.w0 = f & ~m;
                D_8008BEB0_hE898.w10 |= m;
            }
        }
    }
}

extern u8 *D_8008BE50_y asm("D_8008BE50");
void func_8004EA34(u8 *arg0, u32 arg1) {
    u32 i;
    u8 *cur;
    u32 k;
    if (arg1 < 24) {
        for (i = 0, k = 24, cur = D_8008BE50_y; i < 32; i++, arg0 += 0x124) {
            if (*(u32 *)(arg0 + 0x108) == arg1) {
                *(u32 *)(arg0 + 0x108) = k;
                *(u32 *)(cur + 0x14) &= ~(1 << i);
            }
        }
    }
}

typedef struct { u8 p[0x34]; u32 w34; u8 p1[0xD0]; s32 w108; u8 p2[0x18]; } Vc_hEA90;
typedef struct { u32 w0, w4, w8, wC, w10; } T5_hEA90;
extern Vc_hEA90 D_80089E40_hEA90[] asm("D_80089E40");
extern T5_hEA90 D_8008BEB0_hEA90 asm("D_8008BEB0");
extern T5_hEA90 D_8008E3A8_hEA90 asm("D_8008E3A8");
extern T5_hEA90 D_8008E398_hEA90 asm("D_8008E398");
extern void func_8004E538_hEA90(s32, s32) asm("func_8004E538");
extern void func_8004E898_hEA90(Vc_hEA90 *, s32 *, u32, s32) asm("func_8004E898");
extern u8 D_80087980_hEA90[] asm("D_80087980");
extern void func_8004EA34_hEA90(u8 *, s32) asm("func_8004EA34");
void func_8004EA90(s32 *a, s32 b, s32 c, s32 d) {
    Vc_hEA90 *p;
    u32 bit, m;
    s32 i;

    if (b == 0 && c == 0) {
        return;
    }
    if (d == 0 && a[1] != 0) {
        func_8004E538_hEA90(0, a[1]);
    }
    do {
        p = &D_80089E40_hEA90[11];
        bit = 0x800000;
        m = D_8008BEB0_hEA90.w0 | D_8008BEB0_hEA90.w10 | D_8008E3A8_hEA90.wC;
        if (b != 0 && c != 0) {
            p--;
            bit = 0x400000;
            i = 11;
            while (1) {
                if (!(m & (bit | (bit << 1)))) {
                    break;
                }
                i--;
                p--;
                bit >>= 1;
                if (i == 0) {
                    goto none;
                }
            }
        } else {
            i = 12;
        lp:
            if (m & bit) {
                i--;
                p--;
                bit >>= 1;
                if (i != 0) {
                    goto lp;
                }
            }
        }
        if (i == 0) {
        none:
            func_8004E538_hEA90(0, 0x40000000);
            if (m == (D_8008BEB0_hEA90.w0 | D_8008BEB0_hEA90.w10 | D_8008E3A8_hEA90.wC)) {
                return;
            }
        }
    } while (i == 0);
    if (b != 0) {
        func_8004E898_hEA90(p, a, bit, b);
        func_8004EA34_hEA90(D_80087980_hEA90, p->w108);
    }
    if (c != 0) {
        if (b != 0) {
            p++;
            bit <<= 1;
        }
        func_8004E898_hEA90(p, a, bit, c);
        func_8004EA34_hEA90(D_80087980_hEA90, p->w108);
        if (b != 0) {
            p->w34 |= 0x10000;
        }
    }
    D_8008E398_hEA90.w8 |= 0x110;
}

extern u16 *D_8008BE1C_p asm("D_8008BE1C");
extern s32 D_8008BE28_w asm("D_8008BE28");
#define LK(i) (D_8008BE1C_p[i] != 0xFFFF ? D_8008BE28_w + D_8008BE1C_p[i] : 0)
void func_8004EC88(s32 *arg0, s32 *arg1, u32 arg2) {
    arg2 &= 0x3FF;
    arg2 <<= 1;
    *arg0 = LK(arg2);
    arg2++;
    *arg1 = LK(arg2);
}

void func_8004ED00(s32 *arg0, Unk80051F24 *ch) {
    u32 mask;
    s32 bit;
    if (arg0[1] != 0) {
        mask = arg0[1];
        bit = 1;
        do {
            if (mask & bit) {
                ch->unk10C |= 3;
                mask ^= bit;
            }
            ch++;
            bit <<= 1;
        } while (mask != 0);
    }
}

typedef struct { u8 pad[0x10C]; u32 unk10C; u8 pad2[0x124 - 0x110]; } S4ED48;
extern S4ED48 D_80089E40_s[] asm("D_80089E40");
extern u32 D_8008BEB0_w asm("D_8008BEB0");
void func_8004ED48(void) {
    u32 m;
    u32 bit;
    S4ED48 *p;
    if (D_8008BEB0_w != 0) {
        m = D_8008BEB0_w;
        bit = 0x1000;
        p = D_80089E40_s;
        do {
            if (m & bit) {
                m ^= bit;
                p->unk10C |= 3;
            }
            p++;
            bit <<= 1;
        } while (m != 0);
    }
}

typedef struct { s32 w0; s32 w4; s32 w8; s32 wC; s32 w10; s32 w14; s32 w18; s32 pad1C[0x17]; s16 h78; u16 h7A; u16 h7C; s16 h7E; s32 pad80[0x22]; s32 w108; s32 w10C; s32 pad110[5]; } Ch_hED9C;
typedef struct { s32 w0, w4, w8, wC, w10, w14, w18, w1C, w20, w24, w28, w2C, w30, w34, w38; } Cur_hED9C;
typedef struct { s32 w0, w4, w8, wC; } W4_hED9C;
extern W4_hED9C *D_8008ABF8_hED9C asm("D_8008ABF8");
extern s32 D_8008ABF4_hED9C asm("D_8008ABF4");
extern Cur_hED9C *D_8008BE50_hED9C asm("D_8008BE50");
extern u8 D_8008AD48_hED9C[] asm("D_8008AD48");
extern u8 D_8008BF08_hED9C[] asm("D_8008BF08");
extern Ch_hED9C D_80087980_hED9C[] asm("D_80087980");
extern u8 D_8006B5D4_hED9C[] asm("D_8006B5D4");
extern W4_hED9C D_8008E398_hED9C asm("D_8008E398");
extern W4_hED9C D_8008BEB0_hED9C asm("D_8008BEB0");
extern struct { s16 v; } D_8008ADB6_hED9C asm("D_8008ADB6");
extern struct { s32 v; } D_8008E3B4_hED9C asm("D_8008E3B4");
extern s32 D_8008E404_hED9C asm("D_8008E404");
extern void func_80051F44_hED9C(void *, void *, u32) asm("func_80051F44");
extern void func_80051FC4_hED9C(void *, void *, u32) asm("func_80051FC4");
extern void func_8004DE10_hED9C(s32, Ch_hED9C *) asm("func_8004DE10");
extern s32 func_8004E084_hED9C(s32, s32) asm("func_8004E084");
void func_8004ED9C(s32 base, s32 restore) {
    Ch_hED9C *s;
    u8 *dflt;
    s32 i, old, active, k;
    s32 mask;
    Cur_hED9C *p, *r;
    W4_hED9C *q;

    if (restore == 0) {
        func_80051F44_hED9C(D_8008AD48_hED9C, D_8008BE50_hED9C, 0x80);
        func_80051F44_hED9C(D_8008BF08_hED9C, D_80087980_hED9C, 0x2480);
    } else {
        func_80051FC4_hED9C(D_8008AD48_hED9C, D_8008BE50_hED9C, 0x80);
        func_80051FC4_hED9C(D_8008BF08_hED9C, D_80087980_hED9C, 0x2480);
    }
    s = D_80087980_hED9C;
    i = 0x20;
    mask = 1;
    do { /* FAKE: only steers the instruction order */
        p = D_8008BE50_hED9C;
    } while (0);
    dflt = D_8006B5D4_hED9C;
    do { /* FAKE: only steers the instruction order */
        old = p->w30;
        p->w0 &= ~0x30;
        p->w30 = base;
        p->w10 = 0;
        D_8008E398_hED9C.w8 |= 0x90;
        base -= old;
    } while (0);
    active = p->w4;
    p->w34 += base;
    p->w38 += base;
    p->w10 = p->w14;
    do {
        if (active & mask) {
            s->w0 += base;
            s->w18 += base;
            s->w4 += base;
            s->w8 += base;
            s->wC += base;
            s->w10 += base;
            s->h7A += 2;
            s->h7C += 2;
            s->w10C |= 0x1FF93;
            func_8004DE10_hED9C(D_8008BE50_hED9C->w0, s);
        } else {
            s->h7A = 4;
            s->h7C = 2;
            s->w0 = (s32)dflt;
        }
        s->w108 = 0x18;
        i--;
        s++;
        mask <<= 1;
    } while (i != 0);
    if (D_8008ABF8_hED9C != 0) {
        active = func_8004E084_hED9C(D_8008ABF4_hED9C, D_8008ABF8_hED9C->w4 & D_8008ABF8_hED9C->w8);
    } else {
        active = 0;
    }
    k = 0xFFFFFF;
    r = D_8008BE50_hED9C;
    r->w1C = 0;
    D_8008ADB6_hED9C.v = 0;
    q = &D_8008BEB0_hED9C;
    q->wC |= ~active & (~(q->w0 | D_8008E3B4_hED9C.v) & k);
    D_8008E398_hED9C.w8 |= 0x100;
    if (D_8008E404_hED9C & 1) {
        r->w20 = r->w4;
        r->w4 = 0;
    }
}

extern Unk80051F24 D_8008AD48;
void func_8004ED9C(s32, s32);
void func_8004E0D0(s32, s32);
void func_8004F04C(s32 *arg0) {
    if (D_8008AD48.unk6E != 0 && D_8008AD48.unk6E == arg0[2]) {
        func_8004ED9C(arg0[0], 0);
    } else {
        func_8004E0D0(arg0[0], -1);
        D_8008BE50->unk6E = arg0[2];
    }
}

typedef struct { u8 pad[0x6E]; u16 h6E; } S4F0C8;
extern S4F0C8 D_8008AD48_s asm("D_8008AD48");
extern S4F0C8 *D_8008BE50_m asm("D_8008BE50");
void f_4ED9C_a(s32, s32) asm("func_8004ED9C");
void f_4E0D0_a(s32, s32) asm("func_8004E0D0");
void func_8004F0C8(s32 *arg0) {
    if (D_8008AD48_s.h6E != 0 && D_8008AD48_s.h6E == arg0[2]) {
        f_4ED9C_a(arg0[0], 0);
    } else {
        f_4E0D0_a(arg0[0], arg0[3]);
        D_8008BE50_m->h6E = arg0[2];
    }
}

typedef struct { s32 w0, w4; } H_hF148;
typedef struct { H_hF148 *w0; u8 p[0x10]; u32 w14, w18; } Sq_hF148;
typedef struct { u8 p[0x124]; } Ch_hF148;
extern H_hF148 *D_8008BE50_hF148 asm("D_8008BE50");
extern Sq_hF148 D_8008AD48_hF148 asm("D_8008AD48");
extern Ch_hF148 D_80087980_hF148[] asm("D_80087980");
extern Ch_hF148 D_8008BF08_hF148[] asm("D_8008BF08");
extern void func_80051F44_hF148(void *, void *, s32) asm("func_80051F44");
extern void func_8004DE64_hF148(void *, void *) asm("func_8004DE64");
void func_8004F148(void) {
    if (D_8008BE50_hF148->w4 != 0) {
        u32 i;
        Ch_hF148 *c;

        func_80051F44_hF148(D_8008BE50_hF148, &D_8008AD48_hF148, 0x80);
        func_80051F44_hF148(D_80087980_hF148, D_8008BF08_hF148, 0x2480);
        for (i = 0, c = D_8008BF08_hF148; i < 32u; i++, c++) {
            func_8004DE64_hF148(D_8008AD48_hF148.w0, c);
        }
        D_8008AD48_hF148.w14 &= ~D_8008AD48_hF148.w18;
    }
}

extern u8 *D_8008BE50_z6 asm("D_8008BE50");
extern u8 *D_8008ABF8_z6 asm("D_8008ABF8");
extern u8 *D_8008ABF4_z6 asm("D_8008ABF4");
extern u8 D_8008AD48_z6[] asm("D_8008AD48");
extern u8 D_8008BF08_z6[] asm("D_8008BF08");
extern u8 D_80087980_z6[] asm("D_80087980");
void f_51F44_z6(void *, void *, s32) asm("func_80051F44");
void f_4E0D0_z6(s32, s32) asm("func_8004E0D0");
void f_4DEB8_z6(void) asm("func_8004DEB8");
void func_8004F1F0(s32 *arg0) {
    u8 *b = D_8008BE50_z6;
    s32 v;
    if (*(s32 *)(b + 4) != 0) {
        if (D_8008ABF8_z6 == NULL || *(u16 *)(D_8008ABF8_z6 + 0x6E) == 0) {
            D_8008ABF8_z6 = D_8008AD48_z6;
            D_8008ABF4_z6 = D_8008BF08_z6;
            f_51F44_z6(b, D_8008AD48_z6, 0x80);
            f_51F44_z6(D_80087980_z6, D_8008ABF4_z6, 0x2480);
        }
    }
    f_4E0D0_z6(arg0[0], -1);
    {
        u8 *c = D_8008BE50_z6;
        *(s32 *)(c + 0x54) = (arg0[4] & 0x7F) << 16;
        *(u16 *)(c + 0x5C) = 0;
        *(u16 *)(c + 0x6E) = arg0[2];
    }
    f_4DEB8_z6();
}

typedef struct { u8 p[4]; s32 w4; u8 p1[0x4C]; s32 w54; u32 w58; u16 h5C; u8 p2[0x10]; u16 h6E; } Mu_hF2B8;
typedef struct { s32 w0, w4, w8; } T3_hF2B8;
extern Mu_hF2B8 D_8008AD48_hF2B8 asm("D_8008AD48");
extern Mu_hF2B8 *D_8008ABF8_hF2B8 asm("D_8008ABF8");
extern u8 *D_8008ABF4_hF2B8 asm("D_8008ABF4");
extern u8 D_8008BF08_hF2B8[] asm("D_8008BF08");
extern Mu_hF2B8 *D_8008BE50_hF2B8 asm("D_8008BE50");
extern void func_8004ED9C_hF2B8(s32, s32) asm("func_8004ED9C");
extern void func_80051F44_hF2B8(void *, void *, s32) asm("func_80051F44");
extern u8 D_80087980_hF2B8[] asm("D_80087980");
extern void func_8004E0D0_hF2B8(s32, s32) asm("func_8004E0D0");
extern T3_hF2B8 D_8008BE58_hF2B8 asm("D_8008BE58");
extern T3_hF2B8 D_8008E398_hF2B8 asm("D_8008E398");
extern void func_8004DEB8_hF2B8(void) asm("func_8004DEB8");
void func_8004F2B8(s32 *a) {
    if (D_8008AD48_hF2B8.h6E != 0 && D_8008AD48_hF2B8.h6E == a[2]) {
        func_8004ED9C_hF2B8(a[0], 1);
        D_8008ABF8_hF2B8 = &D_8008AD48_hF2B8;
        D_8008ABF4_hF2B8 = D_8008BF08_hF2B8;
    } else {
        if (D_8008BE50_hF2B8->w4 != 0 && (D_8008ABF8_hF2B8 == 0 || D_8008ABF8_hF2B8->h6E == 0)) {
            D_8008ABF8_hF2B8 = &D_8008AD48_hF2B8;
            D_8008ABF4_hF2B8 = D_8008BF08_hF2B8;
            func_80051F44_hF2B8(D_8008BE50_hF2B8, &D_8008AD48_hF2B8, 0x80);
            func_80051F44_hF2B8(D_80087980_hF2B8, D_8008ABF4_hF2B8, 0x2480);
        }
        func_8004E0D0_hF2B8(a[0], -1);
        D_8008BE50_hF2B8->h6E = a[2];
    }
    if (D_8008ABF8_hF2B8 != 0) {
        s32 n = a[4];
        s32 t = (s32)0xFF808000 / n;

        D_8008BE58_hF2B8.w0 = 0x7F8000;
        D_8008BE58_hF2B8.w8 = n;
        D_8008BE58_hF2B8.w4 = t;
        D_8008E398_hF2B8.w4 |= 0x100;
    }
    D_8008BE50_hF2B8->w54 = 0;
    D_8008BE50_hF2B8->h5C = a[4];
    D_8008BE50_hF2B8->w58 = (u32)(((a[5] & 0x7F) | 0x8000) << 16) / (u32)a[4];
    func_8004DEB8_hF2B8();
}

void f_4F04C_a(void *) asm("func_8004F04C");
extern s32 D_8008BE18_w asm("D_8008BE18");
void func_8004F484(s32 *arg0) {
    s32 r;
    f_4F04C_a(arg0);
    if (arg0[3] == 0) {
        r = 0;
    } else {
        r = arg0[3] - 1;
    }
    D_8008BE18_w = r;
}

void f_4EA90_a(void *, s32, s32, s32) asm("func_8004EA90");
void func_8004F4C4(s32 *arg0) {
    s32 a = arg0[0];
    s32 b = arg0[1];
    arg0[0] = 0x400;
    arg0[1] = 0x1000000;
    arg0[2] = 0x80;
    arg0[3] = 0x7F;
    arg0[4] = 0;
    f_4EA90_a(arg0, a, b, 0);
}

extern u16 *D_8008E388_z6 asm("D_8008E388");
void f_4EA90_z6(s32 *, s32, s32, s32) asm("func_8004EA90");
void f_4EC88_z6(s32 *, s32 *, s32) asm("func_8004EC88");
void func_8004F510(s32 *arg0) {
    s32 a;
    s32 b;
    u32 n = D_8008E388_z6[arg0[0]];
    s32 i;
    arg0[1] = 0x2000000;
    arg0[2] = 0x80;
    arg0[3] = 0x7F;
    arg0[4] = 0;
    f_4EC88_z6(&a, &b, arg0[0]);
    f_4EA90_z6(arg0, a, b, 0);
    if (n != 0) {
        i = 1;
        do {
            f_4EC88_z6(&a, &b, arg0[0] + i);
            n--;
            f_4EA90_z6(arg0, a, b, 1);
            i++;
        } while (n != 0);
    }
}

extern u16 *D_8008E388_z8 asm("D_8008E388");
void f_4EA90_z8(s32 *, s32, s32, s32) asm("func_8004EA90");
void f_4EC88_z8(s32 *, s32 *, s32) asm("func_8004EC88");
void func_8004F5D8(s32 *arg0) {
    s32 a;
    s32 b;
    u32 n = D_8008E388_z8[arg0[0]];
    s32 i;
    arg0[4] = 0;
    f_4EC88_z8(&a, &b, arg0[0]);
    f_4EA90_z8(arg0, a, b, 0);
    if (n != 0) {
        i = 1;
        do {
            f_4EC88_z8(&a, &b, arg0[0] + i);
            n--;
            f_4EA90_z8(arg0, a, b, 1);
            i++;
        } while (n != 0);
    }
}

void f_4EA90_y1(s32 *, u8 *, u8 *, s32) asm("func_8004EA90");
void func_8004F688(s32 *arg0) {
    u8 *h = (u8 *)arg0[0];
    s32 *tbl;
    s32 n;
    u8 *base;
    u16 *p;
    u8 *a;
    u8 *b;
    arg0[4] = 0;
    tbl = (s32 *)(h + 0x10);
    n = *(s32 *)(h + 4);
    base = (u8 *)tbl + n * 4;
    p = (u16 *)(base + *(s32 *)(h + 0x10));
    if (*p != 0xFFFF) {
        a = (u8 *)(*p + (s32)p) + 4;
    } else {
        a = NULL;
    }
    p++;
    if (*p != 0xFFFF) {
        b = (u8 *)(*p + (s32)p) + 2;
    } else {
        b = NULL;
    }
    f_4EA90_y1(arg0, a, b, 0);
    for (n--; n != 0; n--) {
        tbl++;
        p = (u16 *)(base + *tbl);
        if (*p != 0xFFFF) {
            a = (u8 *)(*p + (s32)p) + 4;
        } else {
            a = NULL;
        }
        p++;
        if (*p != 0xFFFF) {
            b = (u8 *)(*p + (s32)p) + 2;
        } else {
            b = NULL;
        }
        f_4EA90_y1(arg0, a, b, 1);
    }
}

void func_8004E538(s32, s32);
void func_8004F7A8(s32 *arg0) {
    func_8004E538(arg0[0], arg0[1]);
}

extern u8 *D_8008BE50_z8 asm("D_8008BE50");
extern u8 D_80087980_z8[] asm("D_80087980");
extern u8 *D_8008ABF8_z8 asm("D_8008ABF8");
extern void *D_8008ABF4_z8 asm("D_8008ABF4");
void f_4ED00_z8(void *, void *) asm("func_8004ED00");
void func_8004F7D4(u32 *arg0) {
    u32 v = arg0[0];
    u8 *b;
    if (v == 0 || v == *(u16 *)(D_8008BE50_z8 + 0x6E)) {
        *(s32 *)(D_8008BE50_z8 + 0x54) = (arg0[1] & 0x7F) << 16;
        *(u16 *)(D_8008BE50_z8 + 0x5C) = 0;
        f_4ED00_z8(D_8008BE50_z8, D_80087980_z8);
    } else {
        b = D_8008ABF8_z8;
        if (b != NULL && v != 0 && v == *(u16 *)(b + 0x6E)) {
            s32 t;
            void *c = D_8008ABF4_z8;
            t = (arg0[1] & 0x7F) << 16;
            *(u16 *)(b + 0x5C) = 0;
            *(s32 *)(b + 0x54) = t;
            f_4ED00_z8(b, c);
        }
    }
}

extern Unk80051F24 *D_8008ABF8;
extern u8 *D_8008ABF4;
extern u8 D_80087980[];
void func_8004F888(s32 *arg) {
    s32 n = 1;
    Unk80051F24 *ch;
    s32 v;
    s32 cur;
    if (arg[1] != 0) {
        n = arg[1];
    }
    v = ((arg[2] & 0x7F) << 16) | 0x8000;
    arg = (s32 *)arg[0];
    if (arg == 0 || (s32)arg == D_8008BE50->unk6E) {
        cur = D_8008BE50->unk54;
        cur &= 0xFFFF0000;
        cur |= 0x8000;
        v -= cur;
        v /= n;
        D_8008BE50->unk5C = n;
        D_8008BE50->unk54 = cur;
        D_8008BE50->unk58 = v;
        func_8004ED00(D_8008BE50, D_80087980);
    } else {
        ch = D_8008ABF8;
        if (ch != NULL && arg != 0 && (s32)arg == ch->unk6E) {
            cur = ch->unk54;
            cur &= 0xFFFF0000;
            cur |= 0x8000;
            v -= cur;
            v /= n;
            ch->unk5C = n;
            ch->unk54 = cur;
            ch->unk58 = v;
            func_8004ED00(ch, D_8008ABF4);
        }
    }
}

extern Unk80051F24 *D_8008ABF8;
extern u8 *D_8008ABF4;
extern u8 D_80087980[];

void func_8004F9C4(s32 *arg) {
    s32 n = 1;
    Unk80051F24 *ch;
    u8 *tbl;
    s32 v;
    if (arg[1] != 0) {
        n = arg[1];
    }
    if (arg[0] == 0 || arg[0] == D_8008BE50->unk6E) {
        ch = D_8008BE50;
        tbl = D_80087980;
    } else if (D_8008ABF8 != NULL && arg[0] != 0 && arg[0] == D_8008ABF8->unk6E) {
        ch = D_8008ABF8;
        tbl = D_8008ABF4;
    } else {
        return;
    }
    v = ((arg[2] & 0x7F) << 16) | 0x8000;
    ch->unk54 = v;
    ch->unk58 = ((((arg[3] & 0x7F) << 16) | 0x8000) - v) / n;
    ch->unk5C = n;
    func_8004ED00(ch, tbl);
}

void func_8004FAC4(u32 *arg0) {
    u32 v = arg0[0];
    u8 *b;
    if (v == 0 || v == *(u16 *)(D_8008BE50_z8 + 0x6E)) {
        *(s32 *)(D_8008BE50_z8 + 0x60) = (arg0[1] & 0x7F) << 16;
        *(u16 *)(D_8008BE50_z8 + 0x68) = 0;
        f_4ED00_z8(D_8008BE50_z8, D_80087980_z8);
    } else {
        b = D_8008ABF8_z8;
        if (b != NULL && v != 0 && v == *(u16 *)(b + 0x6E)) {
            s32 t;
            void *c = D_8008ABF4_z8;
            t = (arg0[1] & 0x7F) << 16;
            *(u16 *)(b + 0x68) = 0;
            *(s32 *)(b + 0x60) = t;
            f_4ED00_z8(b, c);
        }
    }
}

typedef struct { u8 p[0x60]; s32 w60, w64; u16 h68; u8 p1[4]; u16 h6E; } Mu_hFB78;
extern Mu_hFB78 *D_8008BE50_hFB78 asm("D_8008BE50");
extern Mu_hFB78 *D_8008ABF8_hFB78 asm("D_8008ABF8");
extern u8 D_80087980_hFB78[] asm("D_80087980");
extern u8 *D_8008ABF4_hFB78 asm("D_8008ABF4");
extern void func_8004ED00_hFB78(Mu_hFB78 *, u8 *) asm("func_8004ED00");
void func_8004FB78(s32 *a) {
    s32 t = 1;
    s32 v;
    Mu_hFB78 *p;
    u8 *c;

    if (a[1] != 0) {
{
        v = a[1];
        t = v;
}
    }
    v = (a[2] & 0x7F) << 16;
    if (a[0] == 0 || a[0] == D_8008BE50_hFB78->h6E) {
        p = D_8008BE50_hFB78;
        v -= p->w60;
v /= t;
        p->w64 = v;
p->h68 = t;
        func_8004ED00_hFB78(p, D_80087980_hFB78);
    } else {
        p = D_8008ABF8_hFB78;
        if (p != 0 && a[0] != 0 && a[0] == p->h6E) {
            v -= p->w60;
v /= t;
                p->w64 = v;
p->h68 = t;
            func_8004ED00_hFB78(p, D_8008ABF4_hFB78);
        }
    }
}

extern s16 D_8008BE6C_h asm("D_8008BE6C");
extern s32 D_8008BF00_w asm("D_8008BF00");
void f_51F24_v(void) asm("func_80051F24");
void func_8004FC98(u16 *arg0) {
    D_8008BE6C_h = 0;
    D_8008BF00_w = *arg0 << 16;
    f_51F24_v();
}

extern s16 D_8008BE6C_x asm("D_8008BE6C");
extern s32 D_8008BE68_x asm("D_8008BE68");
extern s32 D_8008BF00_x asm("D_8008BF00");
void func_8004FCCC(s32 *arg0) {
    s32 d = 1;
    s32 q;
    if (arg0[0] != 0) {
        d = arg0[0];
    }
    q = ((*(u16 *)(arg0 + 1) << 16) - D_8008BF00_x) / d;
    D_8008BE6C_x = d;
    D_8008BE68_x = q;
}

void func_8004FD34(s32 *arg0) {
    s32 d = 1;
    s32 t;
    s32 q;
    if (arg0[0] != 0) {
        d = arg0[0];
    }
    q = ((*(u16 *)(arg0 + 2) << 16) - (t = *(u16 *)(arg0 + 1) << 16)) / d;
    D_8008BE6C_x = d;
    D_8008BF00_x = t;
    D_8008BE68_x = q;
}

typedef struct {
    u8 pad0[0x28];
    u32 w28;
    u8 pad2C[0x50 - 0x2C];
    s32 w50;
    u8 pad54[0xA0 - 0x54];
    s16 hA0;
    u8 padA2[0xF0 - 0xA2];
    s16 hF0;
    u8 padF2[0x10C - 0xF2];
    u32 w10C;
    u8 pad110[0x124 - 0x110];
} S4FDA4;
extern S4FDA4 D_80089E40_z3[] asm("D_80089E40");
extern u32 D_8008BEB0_z3[] asm("D_8008BEB0");
void func_8004FDA4(s32 *arg0) {
    S4FDA4 *p = D_80089E40_z3;
    u32 m = D_8008BEB0_z3[0];
    u32 bit = 0x1000;
    u32 i;
    if (arg0[1] != 0) {
        for (i = 0; i < 12; i++, p++, bit <<= 1) {
            if ((m & bit) && (p->w28 & arg0[1])) {
                s32 v = *(u16 *)(arg0 + 2);
                u32 w = p->w10C;
                p->hA0 = 0;
                p->hF0 = (v & 0x7F) << 8;
                p->w10C = w | 3;
            }
        }
    } else {
        for (i = 0; i < 12; i++, p++, bit <<= 1) {
            if ((m & bit) && p->w50 == arg0[0]) {
                s32 v = *(u16 *)(arg0 + 2);
                u32 w = p->w10C;
                p->hA0 = 0;
                p->hF0 = (v & 0x7F) << 8;
                p->w10C = w | 3;
            }
        }
    }
}

typedef struct { u8 p[0x28]; u32 w28; u8 p1[0x24]; s32 w50; u8 p2[0x2C]; s16 h80, h82; u8 p3[0x1C]; s16 hA0; u8 p4[0x4C]; s16 hEE, hF0, hF2; u8 p5[0x30]; } Vc_hFE8C;
extern Vc_hFE8C D_80089E40_hFE8C[] asm("D_80089E40");
extern u32 D_8008BEB0_hFE8C asm("D_8008BEB0");
void func_8004FE8C(s32 *a) {
    Vc_hFE8C *p = D_80089E40_hFE8C;
    u32 bit = 0x1000;
    u32 m = D_8008BEB0_hFE8C;
    u32 i;
    s16 t;

    if (a[1] != 0) {
        for (i = 0; i < 12; i++, p++, bit <<= 1) {
            if ((m & bit) && (p->w28 & a[1])) {
                t = 1;
                if (a[2] != 0) {
                    t = a[2];
                }
                p->hF2 = (s16)(((a[3] & 0x7F) << 8) - p->hF0) / t;
                p->hA0 = t;
            }
        }
    } else {
        for (i = 0; i < 12; i++, p++, bit <<= 1) {
            if ((m & bit) && p->w50 == a[0]) {
                t = 1;
                if (a[2] != 0) {
                    t = a[2];
                }
                p->hF2 = (s16)(((a[3] & 0x7F) << 8) - p->hF0) / t;
                p->hA0 = t;
            }
        }
    }
}

typedef struct {
    u8 pad0[0x28];
    u32 unk28;
    u8 pad2C[0xA0 - 0x2C];
    s16 unkA0;
    u8 padA2[0xF0 - 0xA2];
    s16 unkF0;
    u8 padF2[0x10C - 0xF2];
    u32 unk10C;
    u8 pad110[0x124 - 0x110];
} S5000C;
extern S5000C D_80089E40_x[] asm("D_80089E40");
extern u32 D_8008BEB0_e asm("D_8008BEB0");
void func_8005000C(u16 *arg0) {
    u32 bit = 0x1000;
    u32 m = D_8008BEB0_e;
    u32 i;
    S5000C *p = D_80089E40_x;
    for (i = 0; i < 12; i++, p++, bit <<= 1) {
        if ((m & bit) && !(p->unk28 & 0x2000000)) {
            p->unkF0 = (*arg0 & 0x7F) << 8;
            p->unkA0 = 0;
            p->unk10C |= 3;
        }
    }
}

extern s32 D_8008BEB0[];
extern Unk80051F24 D_80089E40[];

void func_80050088(s32 *arg0) {
    u32 mask = 0x1000;
    s32 active = D_8008BEB0[0];
    u32 i;
    Unk80051F24 *ch = D_80089E40;
    s16 n;
    for (i = 0; i < 12; i++, ch++, mask <<= 1) {
        if ((active & mask) && !(ch->unk28 & 0x2000000)) {
            n = 1;
            if (arg0[0] != 0) {
                n = arg0[0];
            }
            ch->unkF2 = (s16)(((((u16 *)arg0)[2] & 0x7F) << 8) - ch->unkF0) / n;
            ch->unkA0 = n;
        }
    }
}

typedef struct {
    u8 pad0[0x28];
    u32 w28;
    u8 pad2C[0x50 - 0x2C];
    s32 w50;
    s32 w54;
    u8 pad58[0x80 - 0x58];
    s16 h80;
    s16 h82;
    u8 pad84[0x9A - 0x84];
    s16 h9A;
    u8 pad9C[0x10C - 0x9C];
    u32 w10C;
    u8 pad110[0x124 - 0x110];
} S50150;
extern u32 D_8008BEB0_z4[] asm("D_8008BEB0");
extern S50150 D_80089E40_z4[] asm("D_80089E40");
void func_80050150(s32 *arg0) {
    S50150 *p = D_80089E40_z4;
    u32 m = D_8008BEB0_z4[0];
    u32 bit = 0x1000;
    u32 i;
    if (arg0[1] != 0) {
        for (i = 0; i < 12; i++, p++, bit <<= 1) {
            if ((m & bit) && (p->w28 & arg0[1])) {
                s32 v = ((u8 *)arg0)[8];
                u32 w = p->w10C;
                p->h82 = 0;
                p->h80 = v << 8;
                p->w10C = w | 3;
            }
        }
    } else {
        for (i = 0; i < 12; i++, p++, bit <<= 1) {
            if ((m & bit) && p->w50 == arg0[0]) {
                s32 v = ((u8 *)arg0)[8];
                u32 w = p->w10C;
                p->h82 = 0;
                p->h80 = v << 8;
                p->w10C = w | 3;
            }
        }
    }
}

typedef struct { u8 p[0x28]; u32 w28; u8 p1[0x24]; s32 w50; u8 p2[0x2C]; s16 h80, h82; u8 p3[0x1C]; s16 hA0; u8 p4[0x4C]; s16 hEE, hF0, hF2; u8 p5[0x30]; } Vc_h0230;
extern Vc_h0230 D_80089E40_h0230[] asm("D_80089E40");
extern u32 D_8008BEB0_h0230 asm("D_8008BEB0");
void func_80050230(s32 *a) {
    Vc_h0230 *p = D_80089E40_h0230;
    u32 bit = 0x1000;
    u32 m = D_8008BEB0_h0230;
    u32 i;
    s16 t;

    if (a[1] != 0) {
        for (i = 0; i < 12; i++, p++, bit <<= 1) {
            if ((m & bit) && (p->w28 & a[1])) {
                t = 1;
                if (a[2] != 0) {
                    t = a[2];
                }
                p->hEE = (s16)((((u8 *)a)[12] << 8) - p->h80) / t;
                p->h82 = t;
            }
        }
    } else {
        for (i = 0; i < 12; i++, p++, bit <<= 1) {
            if ((m & bit) && p->w50 == a[0]) {
                t = 1;
                if (a[2] != 0) {
                    t = a[2];
                }
                p->hEE = (s16)((((u8 *)a)[12] << 8) - p->h80) / t;
                p->h82 = t;
            }
        }
    }
}

typedef struct {
    u8 pad0[0x28];
    u32 unk28;
    u8 pad2C[0x80 - 0x2C];
    s16 unk80;
    s16 unk82;
    u8 pad84[0x10C - 0x84];
    u32 unk10C;
    u8 pad110[0x124 - 0x110];
} S503A8;
extern S503A8 D_80089E40_w[] asm("D_80089E40");
extern u32 D_8008BEB0_d asm("D_8008BEB0");
void func_800503A8(u8 *arg0) {
    u32 bit = 0x1000;
    u32 m = D_8008BEB0_d;
    u32 i;
    S503A8 *p = D_80089E40_w;
    for (i = 0; i < 12; i++, p++, bit <<= 1) {
        if ((m & bit) && !(p->unk28 & 0x2000000)) {
            p->unk80 = *arg0 << 8;
            p->unk82 = 0;
            p->unk10C |= 3;
        }
    }
}

typedef struct { u8 p[0x28]; s32 w28; u8 p1[0x28]; u16 h54, h56; s32 w58; u8 p2[0x24]; u16 h80; s16 h82; u8 p3[0x16]; s16 h9A; u8 p4[0x52]; s16 hEE; u8 p5[0x34]; } Ch_h0420;
typedef struct { s32 w0; u8 b4; } Ar_h0420;
extern s32 D_8008BEB0_h0420 asm("D_8008BEB0");
extern Ch_h0420 D_80089E40_h0420[] asm("D_80089E40");
void func_80050420(Ar_h0420 *a) {
    s32 bit = 0x1000;
    s32 on = D_8008BEB0_h0420;
    u32 i;
    Ch_h0420 *c;

    for (i = 0, c = D_80089E40_h0420; i < 12; i++, c++, bit <<= 1) {
        if ((on & bit) && !(c->w28 & 0x2000000)) {
            s16 k = a->w0 != 0 ? a->w0 : 1;
            s16 t = (a->b4 << 8) - c->h80;

            t /= k;
            c->hEE = t;
            c->h82 = k;
        }
    }
}

void func_800504E4(s32 *arg0) {
    S50150 *p = D_80089E40_z4;
    u32 m = D_8008BEB0_z4[0];
    u32 bit = 0x1000;
    u32 i;
    if (arg0[1] != 0) {
        for (i = 0; i < 12; i++, p++, bit <<= 1) {
            if ((m & bit) && (p->w28 & arg0[1])) {
                s32 v = ((u8 *)arg0)[8];
                u32 w = p->w10C;
                p->h9A = 0;
                p->w54 = v << 8;
                p->w10C = w | 0x10;
            }
        }
    } else {
        for (i = 0; i < 12; i++, p++, bit <<= 1) {
            if ((m & bit) && p->w50 == arg0[0]) {
                s32 v = ((u8 *)arg0)[8];
                u32 w = p->w10C;
                p->h9A = 0;
                p->w54 = v << 8;
                p->w10C = w | 0x10;
            }
        }
    }
}

typedef struct { u8 p[0x28]; u32 w28; u8 p1[0x24]; s32 w50, w54, w58; u8 p2[0x10]; s32 w6C; u8 p3[8]; u16 h78, h7A, h7C, h7E, h80, h82; u8 p4[0x16]; u16 h9A, h9C, h9E, hA0, hA2, hA4; u8 p5[0x4A]; u16 hF0; u8 p6[0x16]; s32 w108; u8 p7[0x18]; } Tr_h05C4;
typedef struct { s32 w0; u32 w4; s32 w8; u8 bC, bD; } Cm_h05C4;
typedef struct { u32 w0, w4, w8, wC, w10, w14, w18, w1C, w20, w24; } Fg_h05C4;
extern Tr_h05C4 D_80089E40_h05C4[] asm("D_80089E40");
extern u32 D_8008BEB0_h05C4 asm("D_8008BEB0");
void func_800505C4(Cm_h05C4 *a) {
    Tr_h05C4 *t = D_80089E40_h05C4;
    u32 f = D_8008BEB0_h05C4;
    u32 m = 0x1000;
    u32 i;
    s16 n, q;

    if (a->w4 != 0) {
        for (i = 0; i < 12; i++, t++, m <<= 1) {
            if (f & m) {
                if (t->w28 & a->w4) {
                    n = 1;
                    if (a->w8 != 0) {
                        n = a->w8;
                    }
                    t->w58 = (s16)((s16)((a->bC << 8) - t->w54) / n);
                    t->h9A = n;
                }
            }
        }
    } else {
        for (i = 0; i < 12; i++, t++, m <<= 1) {
            if (f & m) {
                if (t->w50 == a->w0) {
                    n = 1;
                    if (a->w8 != 0) {
                        n = a->w8;
                    }
                    t->w58 = (s16)((s16)((a->bC << 8) - t->w54) / n);
                    t->h9A = n;
                }
            }
        }
    }
}

typedef struct {
    u8 pad0[0x28];
    u32 unk28;
    u8 pad2C[0x54 - 0x2C];
    s32 unk54;
    u8 pad58[0x9A - 0x58];
    s16 unk9A;
    u8 pad9C[0x10C - 0x9C];
    u32 unk10C;
    u8 pad110[0x124 - 0x110];
} S5074C;
extern S5074C D_80089E40_t[] asm("D_80089E40");
void func_8005074C(u8 *arg0) {
    s32 i;
    S5074C *p = D_80089E40_t;
    for (i = 12; i != 0; i--, p++) {
        if (!(p->unk28 & 0x2000000)) {
            p->unk54 = *arg0 << 8;
            p->unk9A = 0;
            p->unk10C |= 0x10;
        }
    }
}

typedef struct { u8 p[0x28]; s32 w28; u8 p1[0x28]; u16 h54, h56; s32 w58; u8 p2[0x24]; u16 h80; s16 h82; u8 p3[0x16]; s16 h9A; u8 p4[0x52]; s16 hEE; u8 p5[0x34]; } Ch_h07A4;
typedef struct { s32 w0; u8 b4; } Ar_h07A4;
extern s32 D_8008BEB0_h07A4 asm("D_8008BEB0");
extern Ch_h07A4 D_80089E40_h07A4[] asm("D_80089E40");
void func_800507A4(Ar_h07A4 *a) {
    s32 bit = 0x1000;
    s32 on = D_8008BEB0_h07A4;
    u32 i;
    Ch_h07A4 *c = D_80089E40_h07A4;

    for (i = 0; i < 12; i++, c++, bit <<= 1) {
        if ((on & bit) && !(c->w28 & 0x2000000)) {
            s16 k = a->w0 != 0 ? a->w0 : 1;
            s16 t = (a->b4 << 8) - c->h54;

            c->w58 = (s16)(t / k);
            c->h9A = k;
        }
    }
}

extern s16 D_8008ADCA_t asm("D_8008ADCA");
extern s32 D_8008E394_t asm("D_8008E394");
void func_80050870(s8 *arg0) {
    s32 v = *arg0;
    D_8008ADCA_t = 0;
    D_8008E394_t = v << 16;
}

extern s16 D_8008ADCA_x asm("D_8008ADCA");
extern s32 D_8008AD44_x asm("D_8008AD44");
extern s32 D_8008E394_x asm("D_8008E394");
void func_8005088C(s32 *arg0) {
    s32 d = 1;
    s32 q;
    if (arg0[0] != 0) {
        d = arg0[0];
    }
    q = ((*(s8 *)(arg0 + 1) << 16) - D_8008E394_x) / d;
    D_8008ADCA_x = d;
    D_8008AD44_x = q;
}

void func_800508F4(s32 *arg0) {
    s32 d = 1;
    s32 t;
    s32 q;
    if (arg0[1] != 0) {
        d = arg0[0];
    }
    t = *(s8 *)(arg0 + 1) << 16;
    D_8008E394_x = t;
    q = ((*(s8 *)(arg0 + 2) << 16) - t) / d;
    D_8008ADCA_x = d;
    D_8008AD44_x = q;
}

extern s16 D_8008ADC8_t asm("D_8008ADC8");
extern s32 D_8008E390_t asm("D_8008E390");
void func_80050968(s8 *arg0) {
    s32 v = *arg0;
    D_8008ADC8_t = 0;
    D_8008E390_t = v << 16;
}

extern s16 D_8008ADC8_x asm("D_8008ADC8");
extern s32 D_8008AD40_x asm("D_8008AD40");
extern s32 D_8008E390_x asm("D_8008E390");
void func_80050984(s32 *arg0) {
    s32 d = 1;
    s32 q;
    if (arg0[0] != 0) {
        d = arg0[0];
    }
    q = ((*(s8 *)(arg0 + 1) << 16) - D_8008E390_x) / d;
    D_8008ADC8_x = d;
    D_8008AD40_x = q;
}

void func_800509EC(s32 *arg0) {
    s32 d = 1;
    s32 t;
    s32 q;
    if (arg0[1] != 0) {
        d = arg0[0];
    }
    t = *(s8 *)(arg0 + 1) << 16;
    D_8008E390_x = t;
    q = ((*(s8 *)(arg0 + 2) << 16) - t) / d;
    D_8008ADC8_x = d;
    D_8008AD40_x = q;
}

void f_4E464_a(void *, void *, s32) asm("func_8004E464");
extern u8 D_80087980_u[] asm("D_80087980");
extern void *D_8008BE50_q asm("D_8008BE50");
extern void *D_8008ABF8_q asm("D_8008ABF8");
extern void *D_8008ABF4_q asm("D_8008ABF4");
void func_80050A60(void) {
    f_4E464_a(D_8008BE50_q, D_80087980_u, 0);
    if (D_8008ABF8_q != NULL) {
        f_4E464_a(D_8008ABF8_q, D_8008ABF4_q, 0);
    }
}

void func_80050AB0(s32 *arg0) {
    f_4E464_a(D_8008BE50_q, D_80087980_u, *arg0);
    if (D_8008ABF8_q != NULL && *arg0 != 0) {
        f_4E464_a(D_8008ABF8_q, D_8008ABF4_q, *arg0);
    }
}

extern u32 D_8008BEB0_z5[] asm("D_8008BEB0");
extern u32 D_8008E398_z5[] asm("D_8008E398");
void f_53EBC_z5(void *, u32) asm("func_80053EBC");
void func_80050B18(void) {
    S503A8 *p = D_80089E40_w;
    u32 bit = 0x1000;
    u32 i;
    for (i = 0; i < 12; i++, p++, bit <<= 1) {
        if ((D_8008BEB0_z5[0] & bit) && !(p->unk28 & 0x2000000)) {
            D_8008BEB0_z5[3] |= bit;
            f_53EBC_z5(p, bit);
            *(u32 *)((u8 *)p + 0x34) = 0;
        }
    }
    D_8008E398_z5[2] |= 0x110;
}

void f_4ED00_a(void *, void *) asm("func_8004ED00");
void func_8004ED48(void);
extern s32 D_8008E39C_w asm("D_8008E39C");
void func_80050BF4(void) {
    D_8008E39C_w = 1;
    f_4ED00_a(D_8008BE50_q, D_80087980_u);
    if (D_8008ABF8_q != NULL) {
        f_4ED00_a(D_8008ABF8_q, D_8008ABF4_q);
    }
    func_8004ED48();
}

void func_80050C54(void) {
    D_8008E39C_w = 2;
    f_4ED00_a(D_8008BE50_q, D_80087980_u);
    if (D_8008ABF8_q != NULL) {
        f_4ED00_a(D_8008ABF8_q, D_8008ABF4_q);
    }
    func_8004ED48();
}

typedef struct { u8 pad[0x10C]; u32 unk10C; u8 pad2[0x124 - 0x110]; } S50CB4;
extern S50CB4 D_80087980_s[] asm("D_80087980");
extern s32 D_8008BF04_w asm("D_8008BF04");
void func_80050CB4(s32 *arg0) {
    u32 i;
    S50CB4 *p;
    D_8008BF04_w = *arg0;
    for (i = 0, p = D_80087980_s; i < 32; i++, p++) {
        p->unk10C |= 3;
    }
}

extern u8 *D_8008BE50_u asm("D_8008BE50");
void func_80050CF4(u16 *arg0) {
    *(u16 *)(D_8008BE50_u + 0x70) = *arg0;
}

extern u8 *D_8008BE50_z2 asm("D_8008BE50");
extern u32 D_8008BEB0_z2[] asm("D_8008BEB0");
extern u32 D_8008E3B4_z2 asm("D_8008E3B4");
extern u32 D_8008E404_z2 asm("D_8008E404");
void f_4BDE0_z2(s32, s32, s32, s32) asm("func_8004BDE0");
void f_4BE28_z2(s32, s32) asm("func_8004BE28");
void f_4BEA8_z2(s32, s32, s32) asm("func_8004BEA8");
void f_4BF28_z2(s32, s32, s32) asm("func_8004BF28");
void func_80050D08(void) {
    if (*(s32 *)(D_8008BE50_z2 + 4) != 0) {
        u32 m = ~(D_8008BEB0_z2[0] | D_8008E3B4_z2) & 0xFFFFFF;
        if (m != 0) {
            u32 bit = 1;
            s32 i = 0;
            do {
                if (m & bit) {
                    f_4BDE0_z2(i, 0, 0, 0);
                    f_4BE28_z2(i, 0);
                    f_4BEA8_z2(i, 0x7F, 1);
                    f_4BF28_z2(i, 0x7F, 3);
                    m &= ~bit;
                }
                bit <<= 1;
                i++;
            } while (m != 0);
        }
        {
            u8 *b = D_8008BE50_z2;
            u32 t = *(u32 *)(b + 4);
            *(u32 *)(b + 4) = 0;
            *(u32 *)(b + 0x20) = t;
        }
    }
    D_8008E404_z2 |= 1;
}

extern S503A8 D_80087980_r[] asm("D_80087980");
extern u32 D_8008E398_s[] asm("D_8008E398");
extern u32 D_8008E404_s asm("D_8008E404");
void func_80050DF8(void) {
    u32 m;
    u32 bit;
    S503A8 *p;
    if (*(u32 *)(D_8008BE50_q + 0x20) != 0) {
        m = *(u32 *)(D_8008BE50_q + 0x20);
        bit = 1;
        p = D_80087980_r;
        do {
            if (m & bit) {
                m &= ~bit;
                p->unk10C |= 0x2B13;
            }
            bit <<= 1;
            p++;
        } while (m != 0);
        {
            u8 *b = D_8008BE50_q;
            u32 t = *(u32 *)(b + 0x20);
            *(u32 *)(b + 0x20) = 0;
            *(u32 *)(b + 4) = t;
        }
        D_8008E398_s[2] |= 0x100;
    }
    D_8008E404_s &= ~1;
}

void func_80050E94(void) {
    u32 m;
    if (D_8008BEB0_z2[0] != 0) {
        u32 bit;
        u32 i;
        S503A8 *p;
        s32 ch;
        m = D_8008BEB0_z2[0];
        p = D_80089E40_w;
        bit = 0x1000;
        for (i = 0; i < 12; i++, p++, bit <<= 1) {
            if ((m & bit) && (p->unk28 & 0x2000000)) {
                m &= ~bit;
            }
        }
        bit = 0x1000;
        ch = 12;
        D_8008BEB0_z2[4] = m;
        D_8008BEB0_z2[0] &= ~m;
        while (m != 0) {
            if (m & bit) {
                f_4BDE0_z2(ch, 0, 0, 0);
                f_4BE28_z2(ch, 0);
                f_4BEA8_z2(ch, 0x7F, 1);
                f_4BF28_z2(ch, 0x7F, 3);
                m &= ~bit;
            }
            bit <<= 1;
            ch++;
        }
    }
    D_8008E404_z2 |= 2;
}

extern u32 D_8008BEC0_r asm("D_8008BEC0");
extern u32 D_8008BEB0_r[] asm("D_8008BEB0");
extern u32 D_8008E398_r[] asm("D_8008E398");
extern u32 D_8008E404_r asm("D_8008E404");
void func_80050FB0(void *arg0) {
    u32 m;
    u32 bit;
    S503A8 *p;
    if (D_8008BEC0_r != 0) {
        m = D_8008BEC0_r;
        bit = 0x1000;
        p = D_80089E40_w;
        do {
            if (m & bit) {
                m &= ~bit;
                p->unk10C |= 0x2B13;
            }
            bit <<= 1;
            p++;
        } while (m != 0);
        m = D_8008BEB0_r[4];
        D_8008BEB0_r[4] = 0;
        D_8008BEB0_r[0] |= m;
        D_8008E398_r[2] |= 0x100;
    }
    D_8008E404_r &= ~2;
}

extern s32 D_8008E3A8_a[] asm("D_8008E3A8");
void f_4BE28_a(s32, s32) asm("func_8004BE28");
void f_4BDE0_a(s32, s32, s32, s32) asm("func_8004BDE0");
void func_80051044(void) {
    s32 *s = D_8008E3A8_a;
    if (s[3] != 0) {
        f_4BE28_a(s[4], 0);
        f_4BE28_a(s[4] + 1, 0);
        f_4BDE0_a(s[4], 0, 0, 0);
        f_4BDE0_a(s[4] + 1, 0, 0, 0);
    }
}

void func_800510C0(void) {
    s32 *s = D_8008E3A8_a;
    if (s[3] != 0) {
        s32 v;
        f_4BE28_a(s[4], s[22]);
        f_4BE28_a(s[4] + 1, s[22]);
        v = (s[16] << 15) >> 16;
        f_4BDE0_a(s[4], v, 0, 0);
        f_4BDE0_a(s[4] + 1, 0, v, 0);
    }
}

extern s32 D_80089E08[];
extern Unk80051F24 D_80089E40[];
extern s32 D_8008BEB0[];
void func_80050088(s32 *);
void func_80051154(s32 *arg0) {
    u32 i;
    for (i = 0; i < 12; i++) {
        D_80089E08[i] = (s16)D_80089E40[i].unkF0 >> 8;
    }
    arg0[1] = 0;
    func_80050088(arg0);
    if (D_8008BEB0[0] != 0) {
        D_8008E398[0] |= 0x10000;
    }
}

extern s32 D_80089E08[];
extern Unk80051F24 D_80089E40[];
extern s32 D_8008BEB0[];

void func_800511D0(s32 *arg0) {
    u32 mask;
    s32 active;
    u32 i;
    Unk80051F24 *ch;
    s32 *p;
    s16 n;
    D_8008E398[0] &= ~0x10000;
    if (D_8008BEB0[4] != 0) {
        D_8008E398[0] &= ~0x10000;
        func_80050FB0(arg0);
        mask = 0x1000;
        ch = D_80089E40;
        n = 1;
        active = D_8008BEB0[0];
        if (arg0[0] != 0) {
            n = arg0[0];
        }
        for (i = 0; i < 12; i++, ch++, mask <<= 1) {
            if ((active & mask) && !(ch->unk28 & 0x2000000)) {
                ch->unkF2 = (s16)((D_80089E08[i] << 8) + 0x80) / n;
                ch->unkF0 = 0;
                ch->unkA0 = n;
            }
        }
    }
}

void func_800512F4(void) {
}

void func_80051F14(s32 *);
void SpuSetReverb(s32);
void SpuSetReverbModeType(s32);
void func_800512FC(s32 arg0) {
    s32 mode;
    func_80051F14(&mode);
    if (mode != arg0) {
        SpuSetReverb(0);
        SpuSetReverbModeType(arg0 | 0x100);
        SpuSetReverb(1);
    }
}

typedef struct { s32 unk0, unk4, unk8, unkC, unk10, unk14; } A8005134C;
typedef struct { u8 pad0[4]; u16 unk4; u8 pad6[2]; u16 unk8; } P8005134C;
extern s32 D_8006B4E0;
extern A8005134C D_8008BDD0;
extern s32 D_8008BEE0[];
extern s32 D_8008E404;
extern void (*D_8006C16C[])(A8005134C *);
int DisableEvent();
int EnableEvent();
s32 func_8004B280();
s32 func_8005134C(u32 cmd) {
    s32 ret = 0;
    P8005134C *p;
    s32 v;
    A8005134C *a;
    s32 *q;
    DisableEvent(D_8006B4E0);
    cmd &= 0xFF;
    a = &D_8008BDD0;
    switch (cmd) {
    case 0x01:
        D_8008E404 ^= 0x100;
        break;
    case 0x10:
    case 0x12:
    case 0x14:
    case 0x19:
    case 0x1A:
        q = D_8008BEE0;
        if (func_8004B280(q[0]) == 0) {
            ret = q[0];
            if (D_8008BE50->unk6E != ((P8005134C *)ret)->unk4 || (D_8008ABF8 != NULL && D_8008ABF8->unk6E != D_8008BE50->unk6E)) {
                if (cmd != 0x19) {
                    func_800512FC(((P8005134C *)ret)->unk8);
                }
                a->unk0 = ret;
                a->unk8 = ((P8005134C *)ret)->unk4;
                switch (cmd) {
                case 0x14:
                    a->unkC = q[1] != 0 ? q[1] | 1 : -1;
                    break;
                case 0x12:
                    a->unkC = q[1];
                    break;
                case 0x19:
                    a->unk10 = q[1];
                    break;
                case 0x1A:
                    a->unk10 = q[1];
                    a->unk14 = q[2];
                    break;
                }
                ret = ((P8005134C *)ret)->unk4;
            } else {
                cmd = 0;
                ret = 0;
            }
        } else {
            cmd = 0;
            ret = -1;
        }
        break;
    case 0xD8:
        a->unk0 = D_8008BEE0[0];
        D_8006C16C[0xD0](a);
        cmd = 0xD4;
        break;
    case 0xD9:
        a->unk0 = D_8008BEE0[0];
        a->unk4 = D_8008BEE0[1];
        D_8006C16C[0xD1](a);
        cmd = 0xD5;
        break;
    case 0xDA:
        a->unk0 = D_8008BEE0[0];
        a->unk4 = D_8008BEE0[1];
        a->unk8 = D_8008BEE0[2];
        D_8006C16C[0xD2](a);
        cmd = 0xD6;
        break;
    case 0x99:
        D_8006C16C[0x9B](a);
        D_8006C16C[0x9D](a);
        cmd = 0x9F;
        break;
    case 0x98:
        D_8006C16C[0x9A](a);
        D_8006C16C[0x9C](a);
        cmd = 0x9E;
        break;
    default:
        a->unk0 = D_8008BEE0[0];
        a->unk4 = D_8008BEE0[1];
        a->unk8 = D_8008BEE0[2];
        a->unkC = D_8008BEE0[3];
        a->unk10 = D_8008BEE0[4];
        a->unk14 = D_8008BEE0[5];
        break;
    }
    D_8006C16C[cmd](a);
    EnableEvent(D_8006B4E0);
    return ret;
}
