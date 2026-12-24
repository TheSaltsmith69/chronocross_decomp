#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
    u8 unk18;
    u8 unk19;
    u8 unk1A;
    u8 unk1B;
    u8 unk1C;
    u8 unk1D;
} Unk8002BC2C;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_8002B070;

void func_8002B070(SVECTOR_8002B070 *v, s32 n, SVECTOR_8002B070 *center, SVECTOR_8002B070 *max, SVECTOR_8002B070 *min) {
    s32 i;
    max->vx = max->vy = max->vz = -0x7FFF;
    min->vx = min->vy = min->vz = 0x7FFF;
    for (i = 0; i != n; i++) {
        if (max->vx < v[i].vx) {
            max->vx = v[i].vx;
        }
        if (max->vy < v[i].vy) {
            max->vy = v[i].vy;
        }
        if (max->vz < v[i].vz) {
            max->vz = v[i].vz;
        }
        if (min->vx > v[i].vx) {
            min->vx = v[i].vx;
        }
        if (min->vy > v[i].vy) {
            min->vy = v[i].vy;
        }
        if (min->vz > v[i].vz) {
            min->vz = v[i].vz;
        }
    }
    center->vx = (max->vx + min->vx) / 2;
    center->vy = (max->vy + min->vy) / 2;
    center->vz = (max->vz + min->vz) / 2;
}

s32 func_80025044(s32);
s32 func_80025114(s32);

s32 func_8002B1CC(s32 a, s32 mode) {
    s32 v;
    if ((a >> 12) & 1) {
        a = 0x1000 - (a & 0xFFF);
    } else {
        a &= 0xFFF;
    }
    switch (mode) {
    case 1:
        v = func_80025044(a / 4);
        break;
    case 2:
        v = 0x1000 - func_80025114(a / 4);
        break;
    case 3:
        if (a > 0x800) {
            v = 0x1000 - (func_80025044(a / 2) >> 1);
        } else {
            v = func_80025044(a / 2) >> 1;
        }
        break;
    case 4:
        v = 0x800 - func_80025114(a / 2) / 2;
        break;
    case 0:
    default:
        v = a;
        break;
    }
    return v;
}

void *f_29B50_a(s32) asm("func_80029B50");
void f_3F884_a(void *, s32) asm("func_8003F884");
void f_41F94_a(void *) asm("func_80041F94");
s32 f_29D44_a(s32, s32) asm("func_80029D44");
void f_41EB4_a(void *, s32) asm("func_80041EB4");
void f_40DD0_a(void *) asm("func_80040DD0");
extern s32 D_803DE7B4_w asm("D_803DE7B4");
typedef struct {
    s32 unk0;
    s32 unk4;
    u32 lo : 6;
    u32 rest : 26;
} Bf2B2D0;
Bf2B2D0 *func_8002B2D0(void) {
    Bf2B2D0 *p = f_29B50_a(0x20);
    f_3F884_a(p, 0x20);
    f_41F94_a(p);
    p->lo = 0x11;
    p->unk4 = f_29D44_a(0x11, 0);
    f_41EB4_a(p, D_803DE7B4_w);
    f_40DD0_a(p);
    return p;
}

INCLUDE_RODATA("asm/nonmatchings/game/unk_8002B070", D_80062B04);

s32 func_800AA698_b27() asm("func_800AA698");
s32 func_800B5C9C_b27() asm("func_800B5C9C");
extern s32 D_8006AF34_m2c_b27 asm("D_8006AF34");
extern s8 D_8006AF38_m2c_b27 asm("D_8006AF38");
extern s32 (*D_8006AF3C_m2c)() asm("D_8006AF3C");

void func_8002B34C(s32 arg0, s8 *arg1, s32 arg2) {
    if (D_8006AF34_m2c_b27 != 0) {
        func_80029DD8("Action\x92\x86\x82\xC9" "ActionStart\x82\xA9\x82\xAF\x82\xBF\x82\xE1\x82\xA2\x82\xAF\x82\xDC\x82\xB9\x82\xF1", arg1, arg2);
        return;
    }
    D_8006AF38_m2c_b27 = 1;
    func_800AA698_b27();
    func_800B5C9C_b27();
    D_8006AF38_m2c_b27 = 0;
    if ((D_8006AF34_m2c_b27 == 0) && (D_8006AF3C_m2c != NULL)) {
        D_8006AF3C_m2c();
    }
}

extern s32 D_8006AF3C_t asm("D_8006AF3C");
void func_8002B3D4(s32 arg0) {
    D_8006AF3C_t = arg0;
}

void f_B5864_t(void) asm("func_800B5864");
void func_8002B3E0(void) {
    f_B5864_t();
}

extern u8 D_8006AF2C;
extern s32 D_8006AF34;
extern s32 D_8006AF30;
void func_8002B400(void) {
    D_8006AF2C = 0;
    D_8006AF34 = 0;
    D_8006AF30 = 0;
}

extern s32 D_8006AF34_t asm("D_8006AF34");
void func_8002B41C(void) {
    D_8006AF34_t++;
}

extern s32 D_8006AF34_w asm("D_8006AF34");
extern u8 D_8006AF2C_b asm("D_8006AF2C");
extern char D_80062B04_s[] asm("D_80062B04");
void f_29DD8_a(char *) asm("func_80029DD8");
void func_8002B434(void) {
    s32 v = D_8006AF34_w - 1;
    D_8006AF34_w = v;
    if (v == 0) {
        D_8006AF2C_b = 1;
    } else if (v < 0) {
        f_29DD8_a(D_80062B04_s);
    }
}

extern u8 D_8006B479_b asm("D_8006B479");
void f_2C130_a(void) asm("func_8002C130");
void f_AA94C_a(void) asm("func_800AA94C");
void f_B6188_a(void) asm("func_800B6188");
void func_8002B484(void) {
    if (D_8006B479_b == 0) {
        f_2C130_a();
    } else {
        f_AA94C_a();
        f_B6188_a();
    }
}

extern u8 D_8006AF2C;
extern s32 D_8006AF34;
extern u8 D_8006AF38;
extern void (*D_8006AF3C)(void);

void func_8002B4C8(void) {
    s32 i;
    s32 *p;
    s32 q;
    if (D_8006AF2C != 0 && D_8006AF34 == 0) {
        i = 0;
        if (*(s16 *)func_80030968() == 1) {
            while ((p = (s32 *)func_80030934(i)) != NULL) {
                q = p[0];
                if ((p[5] & 1) && *(s32 *)(q + 0x108) != 0) {
                    return;
                }
                i++;
            }
        } else {
            while ((p = (s32 *)func_80030934(i)) != NULL) {
                if (*(s32 *)(p[0] + 0x108) != 0) {
                    return;
                }
                i++;
            }
        }
        if (D_8006AF38 == 0 && D_8006AF3C != NULL) {
            D_8006AF3C();
            D_8006AF2C = 0;
        }
    }
}

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Unk803D2A68;
extern u8 D_8006B3F4;
extern u8 D_8007EAA8[];
extern u8 D_8007E9E8[];
extern u32 D_8006B3E8;
extern u8 D_8006AF44[];
extern s16 D_8007EE08[];
extern Unk803D2A68 D_803D2A68[];
extern s16 D_803D2A58[];
extern s32 D_803D2A5C;

void func_8002B5C0(void) {
    s32 i;
    if (D_8006B3F4 != 0) {
        func_803153EC(D_8007EAA8, D_8007EAA8 + 0x24);
    } else {
        PadInitDirect(D_8007EAA8, D_8007EAA8 + 0x24);
    }
    D_8006B3E8 = 0;
    D_8007EAA8[0] = 0xFF;
    D_8007EAA8[0x24] = 0xFF;
    D_8007E9E8[0x15] = 0;
    D_8007E9E8[0x35] = 0;
    PadSetAct(0, D_8007E9E8 + 0x1A, 2);
    PadStartCom();
    PadSetActAlign(0, D_8006AF44);
    D_8007EE08[0] = 0;
    D_8007EE08[1] = 0;
    if (D_8006B3F4 != 0) {
        for (i = 0; i < 16; i++) {
            D_803D2A68[i].unk0 = -1;
            D_803D2A68[i].unk4 = 0;
            D_803D2A68[i].unk8 = 0;
        }
        D_803D2A58[1] = 0;
        D_803D2A58[0] = 0;
        D_803D2A5C = 0;
    }
}

typedef struct { s32 w0, w4, w8, wC; } L4_hB6C0;
typedef struct { u8 b0, b1, b2[2][8], b12[0x12]; } Pd_hB6C0;
typedef struct { u16 h0, h2; u8 p[0x1C]; } Kp_hB6C0;
extern s32 D_8007EAF0_hB6C0 asm("D_8007EAF0");
extern s32 D_8007EAF4_hB6C0 asm("D_8007EAF4");
extern u8 D_8006B3F7_hB6C0 asm("D_8006B3F7");
extern s32 D_803486F8_hB6C0 asm("D_803486F8");
extern u8 D_80350714_hB6C0 asm("D_80350714");
extern s32 D_80350710_hB6C0 asm("D_80350710");
extern Kp_hB6C0 D_8007E9E8_hB6C0[] asm("D_8007E9E8");
extern s32 D_8006AF40_hB6C0 asm("D_8006AF40");
extern void func_80338C80_hB6C0(void) asm("func_80338C80");
extern Pd_hB6C0 D_8007EAA8_hB6C0[] asm("D_8007EAA8");
extern void func_8002B8C0_hB6C0(void *, Kp_hB6C0 *, s32) asm("func_8002B8C0");
extern u8 D_8006B3F4_hB6C0 asm("D_8006B3F4");
extern s32 D_803D2A5C_hB6C0 asm("D_803D2A5C");
extern L4_hB6C0 D_803D2A68_hB6C0[] asm("D_803D2A68");
extern s16 D_8007EE08_hB6C0[] asm("D_8007EE08");
extern void func_80022508_hB6C0(void) asm("func_80022508");
void func_8002B6C0(void) {
    s32 i, k;
    u8 *q;

    D_8007EAF0_hB6C0 = 1;
    D_8007EAF4_hB6C0++;
    if (D_8006B3F7_hB6C0 == 0) {
        if (D_803486F8_hB6C0 == 0) {
            if (D_8007E9E8_hB6C0[D_8006AF40_hB6C0].h2 & 1) {
                D_80350714_hB6C0 = D_80350714_hB6C0 == 0;
            }
        }
        if (D_80350714_hB6C0 != 0 && D_80350710_hB6C0 != 0) {
            func_80338C80_hB6C0();
        }
    }
    for (i = 0; i != 2; i++) {
        k = 0;
        if (i == 1) {
            k = D_8006AF40_hB6C0;
        }
        if (D_8007EAA8_hB6C0[i].b0 == 0 && (D_8007EAA8_hB6C0[i].b1 >> 4) == 8 && i == 0) {
            q = D_8007EAA8_hB6C0[0].b2[0];
            for (; i != 2; i++, q += 8) {
                k = 0;
                if (i == 1) {
                    k = D_8006AF40_hB6C0;
                }
                func_8002B8C0_hB6C0(q, &D_8007E9E8_hB6C0[k], i);
            }
            break;
        }
        func_8002B8C0_hB6C0(&D_8007EAA8_hB6C0[i], &D_8007E9E8_hB6C0[k], i << 4);
    }
    if (D_8006B3F4_hB6C0 != 0) {
        D_803D2A5C_hB6C0 = (D_803D2A5C_hB6C0 + 1) & 0xF;
        D_803D2A68_hB6C0[D_803D2A5C_hB6C0].wC = 0;
    }
    D_8007EAA8_hB6C0[0].b0 = 0xFF;
    D_8007EAA8_hB6C0[1].b0 = 0xFF;
    D_8007EE08_hB6C0[0] = 0;
    D_8007EE08_hB6C0[1] = 0;
    func_80022508_hB6C0();
}

typedef struct { u8 b0, b1; u16 h2; u8 b4, b5, b6, b7; } In_hB8C0;
typedef struct { u8 p[8]; s16 h8; u8 p1[0xA]; u8 b14, b15, b16, b17, b18, b19, b1A, b1B, b1C, b1D; } Pd_hB8C0;
extern u8 D_8006AF44_hB8C0[] asm("D_8006AF44");
extern u8 D_8006B479_hB8C0 asm("D_8006B479");
extern u8 D_8006B3F9_hB8C0 asm("D_8006B3F9");
extern s32 PadGetState_hB8C0(s32) asm("PadGetState");
extern s32 PadInfoAct_hB8C0(s32, s32, s32) asm("PadInfoAct");
extern s32 PadSetActAlign_hB8C0(s32, u8 *) asm("PadSetActAlign");
extern s32 func_80022474_hB8C0(s32) asm("func_80022474");
extern void func_80022510_hB8C0(Pd_hB8C0 *) asm("func_80022510");
extern void func_8002BB7C_hB8C0(Pd_hB8C0 *, s32) asm("func_8002BB7C");
extern void func_8002BC2C_hB8C0(Pd_hB8C0 *) asm("func_8002BC2C");
void func_8002B8C0(In_hB8C0 *in, Pd_hB8C0 *p, s32 port) {
    s32 st;
    u16 r;
    u16 k;
    u32 kind;
    s32 a;

    if (in->b0 == 0) {
        kind = in->b1 >> 4;
        st = PadGetState_hB8C0(port);
        if (st < 2) {
            p->b15 = 0;
        }
        if (p->b15 == 0) {
            if (PadInfoAct_hB8C0(port, -1, 1) == 0) {
                if (st == 2) {
                    p->b15 = 1;
                }
            } else if (st == 6 && PadSetActAlign_hB8C0(port, D_8006AF44_hB8C0) != 0) {
                p->b15 = 1;
            }
        }
        p->b1A = p->b1C;
        p->b1B = p->b1D;
        p->b1C = 0;
        p->b1D = 0;
        p->b19 = 0;
        p->b18 = 0;
        p->b17 = 0;
        p->b16 = 0;
        if (p->b15 != 0) {
            switch (kind) {
            case 7: {
                    u32 h;

                    p->b14 = 1;
                    h = in->h2;
                    p->b16 = in->b4;
                    p->b17 = in->b5;
                    p->b18 = in->b6;
                    p->b19 = in->b7;
                    r = ~((h >> 8) | ((h & 0xFF) << 8));
                    func_80022510_hB8C0(p);
                    k = r;
                    if (p->b18 < 0x40) {
                        k = r | 0x8000;
                    }
                    if (p->b18 > 0xC0) {
                        k |= 0x2000;
                    }
                    if (p->b19 < 0x40) {
                        k |= 0x1000;
                    }
                    if (p->b19 > 0xC0) {
                        k |= 0x4000;
                    }
                    a = k << 16;
                    a >>= 16;
                    p->h8 = k;
                    break;
                }
            case 4: {
                    u32 h;

                    p->b14 = 0;
                    h = in->h2;
                    k = ~((h >> 8) | ((h & 0xFF) << 8));
                    a = k << 16;
                    a >>= 16;
                    p->h8 = k;
                    break;
                }
            default:
                return;
            }
            r = func_80022474_hB8C0(a);
            k = r;
            if (D_8006B479_hB8C0 == 0 && D_8006B3F9_hB8C0 != 0) {
                if (r & 8) {
                    k = r | func_80022474_hB8C0(0x40);
                }
                if (k & 4) {
                    k |= func_80022474_hB8C0(0x20);
                }
            }
            func_8002BB7C_hB8C0(p, k & 0xFFFF);
            return;
        }
    }
    func_8002BC2C_hB8C0(p);
}

extern u8 D_8006B43D;
extern s16 D_1F800010;
void func_8002BB1C(Unk8002BC2C *arg0, s32 arg1, s32 arg2) {
    s32 a = arg0->unk1C;
    s32 b = arg0->unk1D;
    if (D_8006B43D != 0 && D_1F800010 != 0) {
        a += arg1;
        if (a != 0) {
            a = 1;
        }
        b += arg2;
        arg0->unk1C = a;
        if ((u32)b > 0xFF) {
            b = 0xFF;
        }
        arg0->unk1D = b;
    }
}

extern u8 D_8006B43D_t asm("D_8006B43D");
void func_8002BB70(u8 arg0) {
    D_8006B43D_t = arg0;
}

typedef struct { u16 cur; volatile u16 trig; u16 rel; u16 rep; s32 x8; u32 hold; s32 time; } Pad_hBB7C;
extern s32 D_8007EAF4_hBB7C asm("D_8007EAF4");
extern s32 D_8007EAF0_hBB7C asm("D_8007EAF0");
extern s32 D_8006B3E8_hBB7C asm("D_8006B3E8");
extern u32 D_8006B3E4_hBB7C asm("D_8006B3E4");
/* Update a button word: pressed, released, and auto-repeat bits. */
void func_8002BB7C(Pad_hBB7C *p, s32 now) {
    s32 t = p->cur;
    u16 old = t;
    do { /* FAKE: only steers register allocation */
        t = now & ~t;
    } while (0);
    p->cur = now;
    p->trig = t;
    p->rep = t;
    p->rel = old & ~now;
    p->time = D_8007EAF4_hBB7C;
    if (p->trig != 0 || p->rel != 0) {
        p->hold = 0;
    } else {
        p->hold += D_8007EAF0_hBB7C;
    }
    if (p->hold > D_8006B3E4_hBB7C && !(p->hold & D_8006B3E8_hBB7C)) {
        p->rep = p->cur;
    }
}

void func_8002BC2C(Unk8002BC2C *arg0) {
    arg0->unk1C = 0;
    arg0->unk1D = 0;
    arg0->unk1A = 0;
    arg0->unk1B = 0;
    arg0->unk19 = 0;
    arg0->unk18 = 0;
    arg0->unk17 = 0;
    arg0->unk16 = 0;
    arg0->unk14 = 0;
    arg0->unk10 = 0;
    arg0->unkC = 0;
    arg0->unk0 = 0;
    arg0->unk4 = 0;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
}

extern u8 D_8007EAF8_t asm("D_8007EAF8");
extern u8 D_8006AF50_t asm("D_8006AF50");
void func_8002BC6C(void) {
    if (D_8007EAF8_t == 0) {
        D_8006AF50_t = 1;
    }
}

extern s16 D_8007EE80_hBC90 asm("D_8007EE80");
extern s16 D_8006B474_hBC90 asm("D_8006B474");
extern s32 func_80044DD4_hBC90() asm("func_80044DD4");
extern void func_8004582C_hBC90(s32) asm("func_8004582C");
extern s32 DrawSync_hBC90(s32) asm("DrawSync");
extern void *D_8006AF58_hBC90 asm("D_8006AF58");
extern void func_8003D504_hBC90(void *) asm("func_8003D504");
extern void func_80032DD0_hBC90() asm("func_80032DD0");
extern s32 func_80044924_hBC90(s32) asm("func_80044924");
extern void func_8003DB78_hBC90(char *) asm("func_8003DB78");
extern void *func_8003D8F4_hBC90(s32, s32, s32) asm("func_8003D8F4");
extern void func_80045F14_hBC90(s32, void *, s32) asm("func_80045F14");
extern void *D_8006AF4C_hBC90 asm("D_8006AF4C");
extern u8 D_8006B3F5_hBC90 asm("D_8006B3F5");
extern void func_80029CEC_hBC90(void *, s32, s16) asm("func_80029CEC");
void func_8002BC90(void) {
    static const char prd[8] = "prd";
    s32 n = D_8007EE80_hBC90;
    s32 a, f;
    void *p;

loop:
    if (D_8006B474_hBC90 != 0 && func_80044DD4_hBC90() == 0) {
        func_8004582C_hBC90(0xB);
        switch (D_8006B474_hBC90) {
        case 1:
            DrawSync_hBC90(0);
            if (D_8006AF58_hBC90 != 0) {
                func_8003D504_hBC90(D_8006AF58_hBC90);
            }
            D_8006AF58_hBC90 = 0;
            D_8006B474_hBC90++;
            goto loop;
        case 2:
            func_80032DD0_hBC90();
            f = n + 2;
            a = func_80044924_hBC90(f);
            func_8003DB78_hBC90((char *)prd);
            p = func_8003D8F4_hBC90(a, 0, 1);
            func_80045F14_hBC90(f, p, 0);
            D_8006AF4C_hBC90 = p;
            D_8006B474_hBC90++;
            goto loop;
        case 3:
            if (D_8006B3F5_hBC90 == 0) {
                if (D_8006AF4C_hBC90 != 0) {
                    func_80029CEC_hBC90(D_8006AF4C_hBC90, 0xB, n + 2);
                }
            }
            func_80045F14_hBC90(n + 3, (void *)0x801C5E00, 0);
            D_8006B474_hBC90++;
            goto loop;
        case 4:
            D_8006B474_hBC90 = 0;
            break;
        }
    }
}

extern s16 D_8006B474;
extern s16 D_8007EE80;
extern u8 D_8006AF50;
extern s32 D_8006AF4C;
extern u8 D_8007EAF8;
extern s32 D_8006AF54;
void func_8002BE30(void) {
    D_8006B474 = 0;
    D_8007EE80 = 0;
    D_8006AF50 = 0;
    D_8006AF4C = 0;
    D_8007EAF8 = 0;
    D_8006AF54 = 0;
}

void func_8002BE64(void) {
    if (D_8007EAF8) {
        ((void (*)(s32, s32))0x801C5E04)(1, 0);
    }
}

void *f_4208C_c(void *, s32, s32) asm("func_8004208C");
void f_3B8C8_c(void *) asm("func_8003B8C8");
void f_3BEC4_c(void *, s32) asm("func_8003BEC4");
void *f_41F6C_cc(void *) asm("func_80041F6C");
s16 *f_30814_c(s32, s32) asm("func_80030814");
void func_8002BE9C(void) {
    void *p = NULL;
    while ((p = f_4208C_c(p, 10, 0)) != NULL) {
        s32 *q = f_41F6C_cc(p);
        if (f_30814_c(q[5], 5)[6] == 0x15) {
            f_3B8C8_c(p);
            f_3BEC4_c(q, 1);
        }
    }
}

void func_8002BF30(void) {
    void *p = NULL;
    while ((p = f_4208C_c(p, 10, 0)) != NULL) {
        s32 *q = f_41F6C_cc(p);
        if (f_30814_c(q[5], 5)[6] == 0x15) {
            f_3B8C8_c(p);
            f_3BEC4_c(q, 0);
        }
    }
}

typedef struct { u8 p[0x1FC]; s32 w1FC; } Kz_hBFC4;
typedef struct { Kz_hBFC4 *m; } Ac_hBFC4;
extern s32 D_8006AF4C_hBFC4 asm("D_8006AF4C");
extern s32 D_8006AF54_hBFC4 asm("D_8006AF54");
extern s16 D_8006B230_hBFC4 asm("D_8006B230");
extern void func_8004A628_hBFC4(s32, s32, s32, s32) asm("func_8004A628");
extern void func_8003C9C8_hBFC4(s32, s32, s32) asm("func_8003C9C8");
extern void func_8003C988_hBFC4(s32, s32, s32) asm("func_8003C988");
extern void func_80032D78_hBFC4(s32) asm("func_80032D78");
extern void func_80029F58_hBFC4(s32) asm("func_80029F58");
extern void func_80041C0C_hBFC4(s32) asm("func_80041C0C");
extern void func_8003D504_hBFC4(s32) asm("func_8003D504");
extern void func_80032DD0_hBFC4() asm("func_80032DD0");
extern Ac_hBFC4 *func_80030934_hBFC4(s32) asm("func_80030934");
extern void func_800957BC_hBFC4(Kz_hBFC4 *) asm("func_800957BC");
extern s32 D_800D9AE8_hBFC4 asm("D_800D9AE8");
extern s32 D_800D9AB8_hBFC4 asm("D_800D9AB8");
extern void func_80041AEC_hBFC4(s32) asm("func_80041AEC");
extern void func_80042004_hBFC4(s32) asm("func_80042004");
extern void func_80041FD4_hBFC4(s32) asm("func_80041FD4");
extern void func_80042214_hBFC4(s32) asm("func_80042214");
extern void func_8003FA64_hBFC4() asm("func_8003FA64");
extern u8 D_8007EAF8_hBFC4 asm("D_8007EAF8");
extern u8 D_8006B238_hBFC4 asm("D_8006B238");
extern void func_8002BE9C_hBFC4() asm("func_8002BE9C");
void func_8002BFC4(void) {
    void (*f)(s32, s32) = (void (*)(s32, s32))0x801C5E04;
    s32 h = D_8006AF4C_hBFC4;
    s32 i;
    Ac_hBFC4 *ac;

    func_8004A628_hBFC4(0, 0x100, 0x3C, 0);
    func_8003C9C8_hBFC4(0x80, 0x80, 0x80);
    func_8003C988_hBFC4(0x4000, 0x5000, D_8006B230_hBFC4);
    func_80032D78_hBFC4(0);
    func_80029F58_hBFC4(0);
    if (D_8006AF54_hBFC4 != 0) {
        func_80032D78_hBFC4(0);
        func_80041C0C_hBFC4(D_8006AF54_hBFC4);
        func_8003D504_hBFC4(D_8006AF54_hBFC4);
        func_80032DD0_hBFC4();
        D_8006AF54_hBFC4 = 0;
    }
    if (D_8006AF4C_hBFC4 != 0) {
        i = 0;
        while ((ac = func_80030934_hBFC4(i)) != 0) {
            if (ac->m->w1FC != 0) {
                func_800957BC_hBFC4(ac->m);
            }
            i++;
        }
        D_800D9AE8_hBFC4 = 0;
        D_800D9AB8_hBFC4 = 0;
        func_80041AEC_hBFC4(h);
        func_80042004_hBFC4(h);
        func_80041FD4_hBFC4(h);
        func_80042214_hBFC4(h);
        func_8003FA64_hBFC4();
        D_8007EAF8_hBFC4 = 1;
        D_8006B238_hBFC4 = 1;
        f(0, 0);
        func_8002BE9C_hBFC4();
    }
}

extern void *D_8006AF4C_p asm("D_8006AF4C");
extern u8 D_8006B238_b asm("D_8006B238");
extern s16 D_800D8688_h asm("D_800D8688");
extern u8 D_8007EAF8_b asm("D_8007EAF8");
void f_2E238_a(s32, s32) asm("func_8002E238");
void f_41C0C_a(void *) asm("func_80041C0C");
void f_3D504_h(void *) asm("func_8003D504");
void f_2BF30_a(void) asm("func_8002BF30");
void func_8002C130(void) {
    if (D_8006AF4C_p != NULL) {
        f_2E238_a(2, 0);
        f_41C0C_a(D_8006AF4C_p);
        f_3D504_h(D_8006AF4C_p);
        D_8006AF4C_p = NULL;
        f_3D504_h((void *)0x801C5E00);
        D_8006B238_b = 0;
        D_800D8688_h = 100;
    }
    D_8007EAF8_b = 0;
    f_2BF30_a();
}

extern s32 D_8006AF60_t asm("D_8006AF60");
void func_8002C1B0(s32 arg0) {
    D_8006AF60_t = arg0;
}

void func_8002C1BC(void) {
    D_8006AF60_t = 0;
}

typedef struct { u8 r, g, b, c; } Cl_hC1C8;
typedef struct { s32 w0; s16 h4, h6; Cl_hC1C8 a, b; } Tk_hC1C8;
extern s16 D_1F800010_hC1C8 asm("D_1F800010");
extern Cl_hC1C8 D_8007EDF0_hC1C8 asm("D_8007EDF0");
extern Cl_hC1C8 D_8007EDEC_hC1C8 asm("D_8007EDEC");
extern void func_80033F20_hC1C8(Tk_hC1C8 *) asm("func_80033F20");
void func_8002C1C8(Tk_hC1C8 *t) {
    Cl_hC1C8 c;
    s16 dt = D_1F800010_hC1C8;

    if (dt != 0) {
        if (t->h6 != 0) {
            c.r = t->a.r + (t->b.r - t->a.r) * t->h4 / t->h6;
            c.g = t->a.g + (t->b.g - t->a.g) * t->h4 / t->h6;
            c.b = t->a.b + (t->b.b - t->a.b) * t->h4 / t->h6;
        }
        t->h4 += dt;
        if (t->h6 < t->h4) {
            c = t->b;
            func_80033F20_hC1C8(t);
        }
        if (t->w0 & 1) {
            D_8007EDF0_hC1C8 = c;
        } else {
            D_8007EDEC_hC1C8 = c;
        }
    }
}

typedef struct { u8 r, g, b, a; } C2C334;
typedef struct { s16 cur; s16 total; C2C334 from; C2C334 to; } F2C334;
extern s16 D_1F800010_y1 asm("D_1F800010");
void f_33F20_y1(void *) asm("func_80033F20");
void f_3C304_y1(s32, s32, s32) asm("func_8003C304");
void func_8002C334(F2C334 *arg0) {
    C2C334 c;
    if (D_1F800010_y1 != 0) {
        if (arg0->total != 0) {
            c.r = arg0->from.r + (arg0->to.r - arg0->from.r) * arg0->cur / arg0->total;
            c.g = arg0->from.g + (arg0->to.g - arg0->from.g) * arg0->cur / arg0->total;
            c.b = arg0->from.b + (arg0->to.b - arg0->from.b) * arg0->cur / arg0->total;
        }
        arg0->cur += D_1F800010_y1;
        if (arg0->total < arg0->cur) {
            c = arg0->to;
            f_33F20_y1(arg0);
        }
        f_3C304_y1(c.r, c.g, c.b);
    }
}

typedef struct { u8 r, g, b, c; } Cl_h2460;
typedef struct { s16 h0, h2; Cl_h2460 a, b; s16 hC, hE, h10, h12; } Fd_h2460;
extern s16 D_1F800010_h2460 asm("D_1F800010");
extern s16 D_8006B230_h2460 asm("D_8006B230");
extern void func_80033F20_h2460(Fd_h2460 *) asm("func_80033F20");
extern void func_8003C988_h2460(s32, s32, s32) asm("func_8003C988");
extern void func_8003C9C8_h2460(u8, u8, u8) asm("func_8003C9C8");
void func_8002C460(Fd_h2460 *f) {
    Cl_h2460 c;
    s32 x, y;
    s32 u, t, w, w2, p, q;
    s16 d = D_1F800010_h2460;

    if (d != 0) {
        if (f->h2 != 0) {
            u = (f->b.r - f->a.r) * f->h0;
            c.r = f->a.r + u / f->h2;
            u = (f->b.g - f->a.g) * f->h0;
            c.g = f->a.g + u / f->h2;
            u = (f->b.b - f->a.b) * f->h0;
            c.b = f->a.b + u / f->h2;
            p = f->hC;
            w = f->hE - p;
            t = w * f->h0;
            x = p + t / f->h2;
            q = f->h10;
            w2 = f->h12 - q;
            t = w2 * f->h0;
            y = q + t / f->h2;
            do {
                if (w2) u = 1; /* FAKE: leaves no code, decides registers */
            } while (0);
        }
        f->h0 += d;
        if (f->h2 < f->h0) {
            c = f->b;
            x = f->hE;
            y = f->h12;
            func_80033F20_h2460(f);
        }
        func_8003C988_h2460(x, y, D_8006B230_h2460);
        func_8003C9C8_h2460(c.r, c.g, c.b);
    }
}

typedef struct { s16 x, y, z, p; } SV_hC60C;
typedef struct { s16 x, y; } XY_hC60C;
typedef struct { u8 r, g, b, c; } CV_hC60C;
typedef struct { s16 t, n; CV_hC60C c0, c1; SV_hC60C a0, a1, b0, b1; XY_hC60C d0, d1; } Fd_hC60C;
extern s16 D_1F800010_hC60C asm("D_1F800010");
extern CV_hC60C D_8006B46C_hC60C asm("D_8006B46C");
extern SV_hC60C D_8006B464_hC60C asm("D_8006B464");
extern SV_hC60C D_8006B45C_hC60C asm("D_8006B45C");
extern XY_hC60C D_8006B470_hC60C asm("D_8006B470");
extern void func_80033F20_hC60C(Fd_hC60C *) asm("func_80033F20");
#define IP(o, a, b) o = a + (b - a) * p->t / p->n
void func_8002C60C(Fd_hC60C *p) {
    CV_hC60C c;
    SV_hC60C b, a;
    XY_hC60C d;
    s16 dt = D_1F800010_hC60C;

    if (dt != 0) {
        if (p->n != 0) {
            IP(c.r, p->c0.r, p->c1.r);
            IP(c.g, p->c0.g, p->c1.g);
            IP(c.b, p->c0.g, p->c1.g);
            IP(a.x, p->a0.x, p->a1.x);
            IP(a.y, p->a0.y, p->a1.y);
            IP(a.z, p->a0.z, p->a1.z);
            IP(b.x, p->b0.x, p->b1.x);
            IP(b.y, p->b0.y, p->b1.y);
            IP(b.z, p->b0.z, p->b1.z);
            IP(d.x, p->d0.x, p->d1.x);
            IP(d.y, p->d0.y, p->d1.y);
        }
        p->t += dt;
        if (p->t > p->n) {
            c = p->c1;
            a = p->a1;
            b = p->b1;
            d = p->d1;
            func_80033F20_hC60C(p);
        }
        D_8006B46C_hC60C = c;
        D_8006B464_hC60C = b;
        D_8006B45C_hC60C = a;
        D_8006B470_hC60C = d;
    }
}

void *f_3BE00_a(void *, s32) asm("func_8003BE00");
void f_33F20_b(void *) asm("func_80033F20");
void func_8002C9C0(s32 arg0) {
    void *p = NULL;
    while ((p = f_3BE00_a(p, arg0)) != NULL) {
        f_33F20_b(p);
    }
}

void *f_4208C_a(void *, s32, s32) asm("func_8004208C");
void f_3B8C8_a(void *) asm("func_8003B8C8");
void f_3BEC4_a(void *, s32) asm("func_8003BEC4");
void *f_41F6C_ca(void *) asm("func_80041F6C");
void func_8002CA14(s32 arg0) {
    void *p = NULL;
    while ((p = f_4208C_a(p, 10, arg0)) != NULL) {
        f_3B8C8_a(p);
        f_3BEC4_a(f_41F6C_ca(p), 1);
    }
}

void *f_4208C_b(void *, s32, s32) asm("func_8004208C");
void f_3BEC4_b(void *, s32) asm("func_8003BEC4");
void *f_41F6C_cb(void *) asm("func_80041F6C");
void func_8002CA80(s32 arg0) {
    void *p = NULL;
    while ((p = f_4208C_b(p, 10, arg0)) != NULL) {
        s16 *q = f_41F6C_cb(p);
        if (q[3] == 0) {
            f_3BEC4_b(q, 0);
        }
    }
}

void f_2CA14_t(s32) asm("func_8002CA14");
void f_2CA80_t(s32) asm("func_8002CA80");
void func_8002CAF4(void) {
    f_2CA14_t(0x7261656E);
}

void func_8002CB18(void) {
    f_2CA14_t(0x726166);
}

void func_8002CB3C(void) {
    f_2CA14_t(0x676E6972);
}

void func_8002CB60(void) {
    f_2CA14_t(0x666F6F72);
}

void func_8002CB84(void) {
    f_2CA80_t(0x676E6972);
}

void func_8002CBA8(void) {
    f_2CA80_t(0x7261656E);
}

void func_8002CBCC(void) {
    f_2CA80_t(0x726166);
}

void func_8002CBF0(void) {
    f_2CA80_t(0x666F6F72);
}

typedef struct { s16 cur; s16 total; s16 from; s16 to; } F2CC14;
extern s16 D_800D8688_y2 asm("D_800D8688");
void func_8002CC14(F2CC14 *arg0) {
    s16 v;
    if (D_1F800010_y1 != 0) {
        if (arg0->total != 0) {
            v = arg0->from + (arg0->to - arg0->from) * arg0->cur / arg0->total;
        }
        arg0->cur += D_1F800010_y1;
        if (arg0->total < arg0->cur) {
            v = arg0->to;
            f_33F20_y1(arg0);
        }
        D_800D8688_y2 = v;
    }
}

extern void *D_8006AF58_p asm("D_8006AF58");
void f_3D504_c(void *) asm("func_8003D504");
void f_33F20_c(void *) asm("func_80033F20");
void f_2B434_c(void) asm("func_8002B434");
void func_8002CCC0(void *arg0) {
    if (D_8006AF58_p != NULL) {
        f_3D504_c(D_8006AF58_p);
    }
    D_8006AF58_p = NULL;
    f_33F20_c(arg0);
    f_2B434_c();
}

s32 f_44DD4_a(void *) asm("func_80044DD4");
extern void *D_8006AF58_r asm("D_8006AF58");
void f_3332C_a(void *, s32, s32, s32, s32, s32, s32) asm("func_8003332C");
void f_3B134_a(void *, void *) asm("func_8003B134");
void func_8002CCC0(void *);
void func_8002CD14(void *arg0) {
    if (f_44DD4_a(arg0) == 0) {
        f_3332C_a(D_8006AF58_r, 0, 0, 0, 0, 0, 0);
        f_3B134_a(arg0, func_8002CCC0);
    }
}

typedef struct { s16 cur; s16 total; C2C334 from; C2C334 to; u8 **obj; } F2CD70;
void func_8002CD70(F2CD70 *arg0) {
    C2C334 c;
    u8 *o;
    if (D_1F800010_y1 != 0) {
        o = *arg0->obj;
        if (arg0->total != 0) {
            c.r = arg0->from.r + (arg0->to.r - arg0->from.r) * arg0->cur / arg0->total;
            c.g = arg0->from.g + (arg0->to.g - arg0->from.g) * arg0->cur / arg0->total;
            c.b = arg0->from.b + (arg0->to.b - arg0->from.b) * arg0->cur / arg0->total;
        }
        arg0->cur += D_1F800010_y1;
        if (arg0->total < arg0->cur) {
            c = arg0->to;
            f_33F20_y1(arg0);
        }
        o[0x2C] = c.r;
        o[0x2D] = c.g;
        o[0x2E] = c.b;
    }
}

typedef union { u8 b[0x1C]; s16 h[14]; s32 w[7]; } Cm_hCEB4;
typedef struct { u8 r, g, b, c; } Cv_hCEB4;
typedef struct { s16 x, y, z, p; } Sv_hCEB4;
typedef struct { s16 x, y; } Xy_hCEB4;
typedef struct { s16 t, n; Cv_hCEB4 c0, c1; Sv_hCEB4 a0, a1, b0, b1; Xy_hCEB4 d0, d1; } Bl_hCEB4;
typedef struct { s16 t, n; Cv_hCEB4 c0, c1; s16 a0, a1, b0, b1; } Fg_hCEB4;
typedef struct { s16 t, n, a, b; } Rg_hCEB4;
typedef struct { u8 p[0x1A]; s16 h1A, h1C, h1E, h20, h22, h24; } Ts_hCEB4;
typedef struct { u8 p0[0x22]; s16 h22; u8 p1[8]; Cv_hCEB4 c2C; u8 p2[0x4E]; u16 h7E; u8 p3[4]; s32 w84; u8 p4[0x1E]; s16 hA6; } Mo_hCEB4;
typedef struct { Mo_hCEB4 *m; u8 p[8]; s16 hC; u8 q[6]; u32 w14; u16 h18; u8 b1A; } Ac_hCEB4;
typedef struct { s16 t, n; Cv_hCEB4 c0, c1; Ac_hCEB4 *o; } Tc_hCEB4;
typedef struct { u8 p[0x1C]; s16 h1C; } Sc_hCEB4;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hCEB4;
extern Ts_hCEB4 *D_8006AEE8_hCEB4 asm("D_8006AEE8");
extern Ac_hCEB4 *func_800309D0_hCEB4(s32) asm("func_800309D0");
extern Ac_hCEB4 *func_8003099C_hCEB4(s32) asm("func_8003099C");
extern Ac_hCEB4 *func_80030934_hCEB4(s32) asm("func_80030934");
extern s32 *func_80041F0C_hCEB4(s32, s32) asm("func_80041F0C");
extern s32 *func_8002AAAC_hCEB4(s32 *, s32) asm("func_8002AAAC");
extern s32 func_80041F6C_hCEB4(s32 *) asm("func_80041F6C");
extern void func_8002AD1C_hCEB4(s32, s32, s32) asm("func_8002AD1C");
extern Sc_hCEB4 *func_8002A1DC_hCEB4(s32, s32) asm("func_8002A1DC");
extern void func_8002A0A8_hCEB4(void) asm("func_8002A0A8");
extern s32 *func_8002AC64_hCEB4(s32 *, s32, s32) asm("func_8002AC64");
extern void func_8003B594_hCEB4(s32 *) asm("func_8003B594");
extern u8 D_8006B455_hCEB4 asm("D_8006B455");
extern void func_8009B0D8_hCEB4(Mo_hCEB4 *, s32, s32) asm("func_8009B0D8");
extern void func_8002CC14_hCEB4(Rg_hCEB4 *) asm("func_8002CC14");
extern void func_8002CD14_hCEB4(void *) asm("func_8002CD14");
extern void func_8002C334_hCEB4(Fg_hCEB4 *) asm("func_8002C334");
extern void func_8002C460_hCEB4(Fg_hCEB4 *) asm("func_8002C460");
extern void func_8002C60C_hCEB4(Bl_hCEB4 *) asm("func_8002C60C");
extern void func_8002CD70_hCEB4(Tc_hCEB4 *) asm("func_8002CD70");
extern void func_8002C9C0_hCEB4(void *) asm("func_8002C9C0");
extern void *func_8003C630_hCEB4(s32, void *) asm("func_8003C630");
extern s16 D_800D8688_hCEB4 asm("D_800D8688");
extern void func_8004582C_hCEB4(s32) asm("func_8004582C");
extern s32 func_80044924_hCEB4(s32) asm("func_80044924");
extern s32 func_8003D8F4_hCEB4(s32, s32, s32) asm("func_8003D8F4");
extern void func_80045F14_hCEB4(s32, s32, s32) asm("func_80045F14");
extern s32 D_8006AF58_hCEB4 asm("D_8006AF58");
extern void func_8002B41C_hCEB4(void) asm("func_8002B41C");
extern u8 D_8006AF5C_hCEB4 asm("D_8006AF5C");
extern Cv_hCEB4 D_8006B308_hCEB4 asm("D_8006B308");
extern void func_80021C0C_hCEB4(s32) asm("func_80021C0C");
extern void func_80096190_hCEB4(Mo_hCEB4 *, s32) asm("func_80096190");
extern void func_800961A4_hCEB4(Mo_hCEB4 *, s32) asm("func_800961A4");
extern void func_80096180_hCEB4(Mo_hCEB4 *) asm("func_80096180");
extern u8 D_8006B47C_hCEB4 asm("D_8006B47C");
extern u8 D_8006B47B_hCEB4 asm("D_8006B47B");
extern void func_8009567C_hCEB4(Mo_hCEB4 *, s32) asm("func_8009567C");
extern void func_800957BC_hCEB4(Mo_hCEB4 *) asm("func_800957BC");
extern void func_800A9A98_hCEB4(Ac_hCEB4 *) asm("func_800A9A98");
extern void func_800A9AE4_hCEB4(Ac_hCEB4 *) asm("func_800A9AE4");
extern void func_8009635C_hCEB4(Mo_hCEB4 *, s32, s32) asm("func_8009635C");
extern void func_8004A87C_hCEB4(s32, s32, s32) asm("func_8004A87C");
extern void func_8002CBA8_hCEB4(void) asm("func_8002CBA8");
extern void func_8002CBCC_hCEB4(void) asm("func_8002CBCC");
extern void func_8002CBF0_hCEB4(void) asm("func_8002CBF0");
extern void func_8002CB84_hCEB4(void) asm("func_8002CB84");
extern void func_8002CAF4_hCEB4(void) asm("func_8002CAF4");
extern void func_8002CB18_hCEB4(void) asm("func_8002CB18");
extern void func_8002CB60_hCEB4(void) asm("func_8002CB60");
extern void func_8002CB3C_hCEB4(void) asm("func_8002CB3C");
extern void func_8002BC6C_hCEB4(void) asm("func_8002BC6C");
extern void func_8003F9D8_hCEB4(s32, s32, s32) asm("func_8003F9D8");
extern void func_8003BC80_hCEB4(s32) asm("func_8003BC80");
extern u8 D_8006B454_hCEB4 asm("D_8006B454");
extern Sv_hCEB4 D_8006B45C_hCEB4 asm("D_8006B45C");
extern Sv_hCEB4 D_8006B464_hCEB4 asm("D_8006B464");
extern Cv_hCEB4 D_8006B46C_hCEB4 asm("D_8006B46C");
extern Xy_hCEB4 D_8006B470_hCEB4 asm("D_8006B470");
extern u8 D_8006B478_hCEB4 asm("D_8006B478");
extern u8 D_800D8698_hCEB4 asm("D_800D8698");
extern void func_800A9D9C_hCEB4(void) asm("func_800A9D9C");
extern void func_800A9D10_hCEB4(void) asm("func_800A9D10");
extern s16 D_8007EDE8_hCEB4 asm("D_8007EDE8");
extern Cv_hCEB4 D_8007EDE4_hCEB4 asm("D_8007EDE4");
extern s16 D_8007EDE2_hCEB4 asm("D_8007EDE2");
extern void func_8002E2EC_hCEB4(s32, s32, s32, s32, s32) asm("func_8002E2EC");
extern void func_8002E430_hCEB4(s32, s32, s32, s32, s32) asm("func_8002E430");
extern s32 D_8006AF30_hCEB4 asm("D_8006AF30");
extern void func_8004A1DC_hCEB4(s32, s32, s32, s32) asm("func_8004A1DC");
extern void func_8004A18C_hCEB4(s32, s32, s32, s32) asm("func_8004A18C");
extern void func_8003AFE4_hCEB4(s32) asm("func_8003AFE4");
extern void func_8003B8C8_hCEB4(s32 *) asm("func_8003B8C8");
extern Sv_hCEB4 D_8006AF0C_hCEB4 asm("D_8006AF0C");
extern Mt_hCEB4 D_8006AEEC_hCEB4 asm("D_8006AEEC");
extern void SetColorMatrix_hCEB4(Mt_hCEB4 *) asm("SetColorMatrix");
extern void func_800329B8_hCEB4(s32) asm("func_800329B8");
extern void (*D_8006AF60_hCEB4)(s32, void *) asm("D_8006AF60");
/* Run one command of a battle effect script (docs/effect_commands.md names the codes). */
void func_8002CEB4(s32 cmd, void *p0) {
    Cm_hCEB4 *c = p0;
    s16 *arg = p0;
    Ts_hCEB4 *t = D_8006AEE8_hCEB4;
    Ac_hCEB4 *w;
    s32 i;

    switch (cmd) {
    case 2:
        break;
    case 0x76: /* FACE_DIRECTION_RESET */
        i = 0;
        while ((w = func_800309D0_hCEB4(i)) != 0) {
            if (w->m->w84 > 0) {
                w->m->hA6 = 0x400;
            } else {
                w->m->hA6 = -0x400;
            }
            i++;
        }
        i = 0;
        while ((w = func_8003099C_hCEB4(i)) != 0) {
            if (w->m->w84 > 0) {
                w->m->hA6 = 0x400;
            } else {
                w->m->hA6 = -0x400;
            }
            i++;
        }
        break;
    case 0x2F: /* scheduler */
        if (t->h1A != 0) {
            s32 *p = func_8002AAAC_hCEB4(func_80041F0C_hCEB4(0x10, c->w[3]), 1);

            func_8002AD1C_hCEB4(func_80041F6C_hCEB4(p), 0, t->h1A);
            func_8002A1DC_hCEB4(func_80041F6C_hCEB4(p), p[1])->h1C = t->h1A;
            func_8002A0A8_hCEB4();
        } else if (t->h1C != 0) {
            s32 *p = func_8002AAAC_hCEB4(func_80041F0C_hCEB4(0x10, c->w[3]), 1);

            func_8002AD1C_hCEB4(func_80041F6C_hCEB4(p), 0, t->h1C);
            func_8002A1DC_hCEB4(func_80041F6C_hCEB4(p), c->w[3])->h1C = t->h1C;
            func_8002A0A8_hCEB4();
        } else {
            func_8002A1DC_hCEB4(func_80041F6C_hCEB4(func_80041F0C_hCEB4(0x10, c->w[3])), c->w[3])->h1C = t->h1A;
            func_8002A0A8_hCEB4();
        }
        break;
    case 0x22: /* SCH_END */
        if (t->h1A != 0) {
            if (c->w[2] == 0) {
                c->w[2] = (s32)func_80041F0C_hCEB4(0xA, c->w[3]);
                if (c->w[2] == 0) {
                    break;
                }
            }
            func_8003B594_hCEB4(func_8002AC64_hCEB4((s32 *)c->w[2], 0, t->h1A));
        } else {
            if (c->w[2] == 0) {
                c->w[2] = (s32)func_80041F0C_hCEB4(0xA, c->w[3]);
                if (c->w[2] == 0) {
                    break;
                }
            }
            func_8003B594_hCEB4((s32 *)c->w[2]);
        }
        break;
    case 0x73: /* BOSS_MODE */
        D_8006B455_hCEB4 = 1;
        break;
    case 0x46: /* TARGET_SEQ */
        w = func_800309D0_hCEB4(c->h[5] + t->h1A);
        if (w != 0) {
            w->hC = c->h[4] + 0x80;
            func_8009B0D8_hCEB4(w->m, c->h[4] + 0x80, 7);
        }
        break;
    case 0x6D: { /* RING_OT */
            Rg_hCEB4 *p;

            func_8002C9C0_hCEB4(func_8002CC14_hCEB4);
            p = func_8003C630_hCEB4(8, func_8002CC14_hCEB4);
            p->t = 0;
            p->n = c->h[2];
            p->b = c->h[4];
            p->a = D_800D8688_hCEB4;
            func_8002CC14_hCEB4(p);
            break;
        }
    case 0x6E: { /* RING_OT_DEFAULT */
            Rg_hCEB4 *p;

            func_8002C9C0_hCEB4(func_8002CC14_hCEB4);
            p = func_8003C630_hCEB4(8, func_8002CC14_hCEB4);
            p->t = 0;
            p->n = c->h[2];
            p->a = D_800D8688_hCEB4;
            p->b = 100;
            func_8002CC14_hCEB4(p);
            break;
        }
    case 0x29: /* VIB_L */
        if (t->h22 != 0) {
            t->h1E += t->h20 * t->h22;
            if (t->h1E < 0) {
                t->h1E = 0;
            }
        }
        if (arg[2] != 0) {
            t->h20 = ((c->h[4] << 7) - t->h1E) / arg[2];
            t->h22 = arg[2];
        } else {
            t->h20 = c->h[4] << 7;
            t->h22 = 0;
        }
        break;
    case 0x28: /* VIB_R */
        t->h24 = arg[2];
        break;
    case 0x6A: /* JOUTYU_RELOAD */
        func_8002C9C0_hCEB4(func_8002CD14_hCEB4);
        func_8003C630_hCEB4(0, func_8002CD14_hCEB4);
        func_8004582C_hCEB4(0xB);
        D_8006AF58_hCEB4 = func_8003D8F4_hCEB4(func_80044924_hCEB4(3), 1, 1);
        func_80045F14_hCEB4(3, D_8006AF58_hCEB4, 0);
        func_8002B41C_hCEB4();
        D_8006AF5C_hCEB4 = 1;
        break;
    case 0x65: { /* AMBIENT_LIGHT */
            Fg_hCEB4 *p;

            func_8002C9C0_hCEB4(func_8002C334_hCEB4);
            p = func_8003C630_hCEB4(0xC, func_8002C334_hCEB4);
            p->t = 0;
            p->n = c->h[2];
            p->c1.r = c->b[8];
            p->c1.g = c->b[9];
            p->c1.b = c->b[10];
            p->c0 = D_8006B308_hCEB4;
            func_8002C334_hCEB4(p);
            break;
        }
    case 0x66: /* LIGHT_CLEAR */
        func_80021C0C_hCEB4(0);
        func_80021C0C_hCEB4(1);
        func_80021C0C_hCEB4(2);
        break;
    case 0x68: /* ACTOR_LIGHT_ON */
        i = 0;
        while ((w = func_80030934_hCEB4(i)) != 0) {
            func_80096190_hCEB4(w->m, 0x100);
            i++;
        }
        break;
    case 0x69: /* ACTOR_LIGHT_OFF */
        i = 0;
        while ((w = func_80030934_hCEB4(i)) != 0) {
            func_800961A4_hCEB4(w->m, 0x100);
            i++;
        }
        break;
    case 0x61: /* TARGET_LIGHT_ON */
        i = 0;
        while ((w = func_800309D0_hCEB4(i)) != 0) {
            func_80096190_hCEB4(w->m, 0x100);
            i++;
        }
        break;
    case 0x62: /* TARGET_LIGHT_OFF */
        i = 0;
        while ((w = func_800309D0_hCEB4(i)) != 0) {
            func_800961A4_hCEB4(w->m, 0x100);
            i++;
        }
        break;
    case 0x63: /* CASTER_LIGHT_ON */
        i = 0;
        while ((w = func_8003099C_hCEB4(i)) != 0) {
            func_80096190_hCEB4(w->m, 0x100);
            i++;
        }
        break;
    case 0x64: /* CASTER_LIGHT_OFF */
        i = 0;
        while ((w = func_8003099C_hCEB4(i)) != 0) {
            func_800961A4_hCEB4(w->m, 0x100);
            i++;
        }
        break;
    case 0x56: /* OLD-SLOW */
        if (c->h[5] == 0) {
            D_8006B47C_hCEB4 = c->b[8];
            break;
        }
    case 0x79: /* NEW_SLOW */
        D_8006B47B_hCEB4 = c->b[8];
        break;
    case 0x49: /* ACTOR_FOG_OFF */
        i = 0;
        while ((w = func_80030934_hCEB4(i)) != 0) {
            func_80096180_hCEB4(w->m);
            i++;
        }
        break;
    case 0x4B: /* CASTER_FOG_OFF */
        i = 0;
        while ((w = func_8003099C_hCEB4(i)) != 0) {
            func_80096180_hCEB4(w->m);
            i++;
        }
        break;
    case 0x4A: /* TARGET_FOG_OFF */
        i = 0;
        while ((w = func_800309D0_hCEB4(i)) != 0) {
            func_80096180_hCEB4(w->m);
            i++;
        }
        break;
    case 0x6F: /* TARGET_FREEZE */
        w = func_800309D0_hCEB4(c->h[4]);
        if (w != 0) {
            func_8009567C_hCEB4(w->m, 1);
        }
        break;
    case 0x77: /* CASTER_FREEZE */
        w = func_8003099C_hCEB4(c->h[4]);
        if (w != 0) {
            func_8009567C_hCEB4(w->m, 1);
        }
        break;
    case 0x78: /* CASTER_UNFREEZE */
        w = func_8003099C_hCEB4(c->h[4]);
        if (w != 0) {
            func_800957BC_hCEB4(w->m);
        }
        break;
    case 0x70: /* TARGET_UNFREEZE */
        w = func_800309D0_hCEB4(c->h[4]);
        if (w != 0) {
            func_800957BC_hCEB4(w->m);
        }
        break;
    case 0x71: /* ALL_TARGET_FREEZE */
        i = 0;
        while ((w = func_800309D0_hCEB4(i++)) != 0) {
            func_8009567C_hCEB4(w->m, 1);
        }
        break;
    case 0x74: /* ALL_TARGET_SHADOW_OFF */
        i = 0;
        while ((w = func_800309D0_hCEB4(i++)) != 0) {
            w->m->h7E &= ~0x200;
        }
        break;
    case 0x75: /* ALL_TARGET_SHADOW_ON */
        i = 0;
        while ((w = func_800309D0_hCEB4(i++)) != 0) {
            w->m->h7E |= 0x200;
        }
        break;
    case 0x72: /* ALL_TARGET_UNFREEZE */
        i = 0;
        while ((w = func_800309D0_hCEB4(i++)) != 0) {
            func_800957BC_hCEB4(w->m);
        }
        break;
    case 0x47: /* DAM_VALUE */
        w = func_800309D0_hCEB4(c->h[4]);
        if (w != 0) {
            func_800A9A98_hCEB4(w);
        }
        break;
    case 0x48: /* DAM_VALUE_ALL */
        i = 0;
        while ((w = func_800309D0_hCEB4(i)) != 0) {
            func_800A9A98_hCEB4(w);
            i++;
        }
        break;
    case 0x43: /* CASTER_ALL_SEQ */
        i = 0;
        while ((w = func_8003099C_hCEB4(i)) != 0) {
            w->hC = c->h[4] + 0x80;
            func_8009B0D8_hCEB4(w->m, c->h[4] + 0x80, w->b1A);
            i++;
        }
        break;
    case 0x44: /* TARGET_ALL_SEQ */
        i = 0;
        while ((w = func_800309D0_hCEB4(i)) != 0) {
            w->hC = c->h[4] + 0x80;
            func_8009B0D8_hCEB4(w->m, c->h[4] + 0x80, 7);
            i++;
        }
        break;
    case 0x45: /* CASTER_SEQ */
        w = func_8003099C_hCEB4(c->h[5]);
        if (w != 0) {
            w->hC = c->h[4] + 0x80;
            func_8009B0D8_hCEB4(w->m, c->h[4] + 0x80, w->b1A);
        }
        break;
    case 0x4F: /* CASTER_SYS_SEQ */
        w = func_8003099C_hCEB4(c->h[5]);
        if (w != 0) {
            w->hC = c->h[4];
            func_8009B0D8_hCEB4(w->m, c->h[4], w->b1A);
        }
        break;
    case 0x57: /* TARGET_SYS_SEQ */
        w = func_800309D0_hCEB4(c->h[5]);
        if (w != 0) {
            w->hC = c->h[4];
            func_8009B0D8_hCEB4(w->m, c->h[4], 0);
        }
        break;
    case 0x59: /* TARGET_MOTION */
        w = func_800309D0_hCEB4(c->h[5]);
        if (w != 0) {
            w->m->h22 = c->h[6];
            func_8009635C_hCEB4(w->m, c->h[4], 0x20);
        }
        break;
    case 0x54: /* MUSIC_VOL */
        func_8004A87C_hCEB4(0, c->h[2], c->h[4]);
        break;
    case 0x26: /* BG_ON */
        func_8002CBA8_hCEB4();
        func_8002CBCC_hCEB4();
        func_8002CBF0_hCEB4();
    case 0x3A: /* BG_RING_ON */
        func_8002CB84_hCEB4();
        break;
    case 0x27: /* BG_OFF */
        func_8002CAF4_hCEB4();
        func_8002CB18_hCEB4();
        func_8002CB60_hCEB4();
    case 0x3B: /* BG_RING_OFF */
        func_8002CB3C_hCEB4();
        break;
    case 0x36: /* BG_FAR_ON */
        func_8002CBCC_hCEB4();
        break;
    case 0x37: /* BG_FAR_OFF */
        func_8002CB18_hCEB4();
        break;
    case 0x38: /* BG_NEAR_ON */
        func_8002CBA8_hCEB4();
        break;
    case 0x39: /* BG_NEAR_OFF */
        func_8002CAF4_hCEB4();
        break;
    case 0x3C: /* BG_ROOF_ON */
        func_8002CBF0_hCEB4();
        break;
    case 0x3D: /* BG_ROOF_OFF */
        func_8002CB60_hCEB4();
        break;
    case 0x41: /* FIRE_MAGIC */
        func_8002BC6C_hCEB4();
        break;
    case 0x2E: /* shake */
        func_8003F9D8_hCEB4(c->b[8], c->b[9], c->h[2]);
        break;
    case 0x24: /* FOG_ON */
        func_8003BC80_hCEB4(1);
        break;
    case 0x6C: /* MAJI_FOG_OFF */
        func_8003BC80_hCEB4(0);
        break;
    case 0x3E: /* BLUR_ON */
        D_8006B454_hCEB4 = 1;
        D_8006B45C_hCEB4.x = 0;
        D_8006B45C_hCEB4.y = 0;
        D_8006B45C_hCEB4.z = 0;
        D_8006B464_hCEB4.x = 0;
        D_8006B464_hCEB4.y = 0;
        D_8006B464_hCEB4.z = 0;
        D_8006B46C_hCEB4.r = 0x80;
        D_8006B46C_hCEB4.g = 0x80;
        D_8006B46C_hCEB4.b = 0x80;
        D_8006B478_hCEB4 = 0;
        D_8006B470_hCEB4.x = 0;
        D_8006B470_hCEB4.y = 0;
        break;
    case 0x5F: /* BG_DECORE_ON */
        if (D_800D8698_hCEB4 != 0) {
            func_800A9D9C_hCEB4();
        }
        break;
    case 0x60: /* BG_DECORE_OFF */
        if (D_800D8698_hCEB4 != 0) {
            func_800A9D10_hCEB4();
        }
        break;
    case 0x3F: /* BLUR_OFF */
        D_8006B454_hCEB4 = 0;
        break;
    case 0x2D: { /* fog */
            Fg_hCEB4 *p;

            func_8002C9C0_hCEB4(func_8002C460_hCEB4);
            p = func_8003C630_hCEB4(0x14, func_8002C460_hCEB4);
            p->t = 0;
            p->n = c->h[2];
            p->c0 = D_8007EDE4_hCEB4;
            p->a0 = D_8007EDE8_hCEB4;
            p->a1 = c->h[4];
            p->b0 = D_8007EDE2_hCEB4;
            p->b1 = c->h[5];
            p->c1.r = c->b[12];
            p->c1.g = c->b[13];
            p->c1.b = c->b[14];
            func_8002C460_hCEB4(p);
            break;
        }
    case 0x40: { /* BLUR */
            Bl_hCEB4 *p;

            func_8002C9C0_hCEB4(func_8002C60C_hCEB4);
            p = func_8003C630_hCEB4(0x34, func_8002C60C_hCEB4);
            p->t = 0;
            p->n = c->h[2];
            p->c0 = D_8006B46C_hCEB4;
            p->c1 = *(Cv_hCEB4 *)&c->b[0x18];
            p->a0.x = D_8006B45C_hCEB4.x;
            p->a0.y = D_8006B45C_hCEB4.y;
            p->a0.z = D_8006B45C_hCEB4.z;
            p->a1.x = c->h[4];
            p->a1.y = c->h[5];
            p->a1.z = c->h[6];
            p->b0.x = D_8006B464_hCEB4.x;
            p->b0.y = D_8006B464_hCEB4.y;
            p->b0.z = D_8006B464_hCEB4.z;
            p->b1.x = c->h[7];
            p->b1.y = c->h[8];
            p->b1.z = c->h[9];
            p->d1.x = c->h[10];
            p->d1.y = c->h[11];
            p->d0.x = D_8006B470_hCEB4.x;
            p->d0.y = D_8006B470_hCEB4.y;
            D_8006B478_hCEB4 = c->b[0x1B];
            func_8002C60C_hCEB4(p);
            break;
        }
    case 0x7B: /* DONT_VOLUME_RESET */
        D_800D8698_hCEB4 = 1;
        break;
    case 0x2B: /* flash_mask0 */
    case 0x2C: /* flash_mask1 */
        if (cmd == 0x2C) {
            func_8002E2EC_hCEB4(c->b[9], c->b[10], c->b[11], c->b[8], c->h[2]);
        } else {
            func_8002E430_hCEB4(c->b[9], c->b[10], c->b[11], c->b[8], c->h[2]);
        }
        break;
    case 0x52: /* SUB_SEMA */
        D_8006AF30_hCEB4++;
        break;
    case 0x53: /* ADD_SEMA */
        func_8002B41C_hCEB4();
        break;
    case 0x4C: /* SEP */
        c->w[2] = (s32)func_80041F0C_hCEB4(0x16, c->w[3]);
        if (c->w[2] != 0) {
            func_8004A1DC_hCEB4(func_80041F6C_hCEB4((s32 *)c->w[2]), c->w[5], c->h[9], c->h[8]);
        }
        break;
    case 0x51: /* SYS_SE */
        func_8004A18C_hCEB4(c->h[4], c->w[3], c->b[11], c->b[10]);
        break;
    case 0x31: { /* ACTOR_OFF */
            Ac_hCEB4 *a;
            Mo_hCEB4 *m;

            i = 0;
            while ((a = func_80030934_hCEB4(i++)) != 0) {
                m = a->m;
                if (!((a->w14 >> 8) & 1)) {
                    func_80096190_hCEB4(m, 1);
                }
            }
            break;
        }
    case 0x30: { /* ACTOR_ON */
            Ac_hCEB4 *a;
            Mo_hCEB4 *m;

            i = 0;
            while ((a = func_80030934_hCEB4(i++)) != 0) {
                m = a->m;
                if (!((a->w14 >> 8) & 1)) {
                    func_800961A4_hCEB4(m, 1);
                }
            }
            break;
        }
    case 0x35: { /* ENEMY_OFF */
            s32 k;
            Ac_hCEB4 *a;
            Mo_hCEB4 *m;

            k = 0;
            while ((a = func_80030934_hCEB4(k++)) != 0) {
                m = a->m;
                if (!((a->w14 >> 8) & 1)) {
                    if (func_8003099C_hCEB4(0)->h18 & 0x8000) {
                        if (!(a->h18 & 0x8000)) {
                            func_80096190_hCEB4(m, 1);
                        }
                    } else {
                        if (a->h18 & 0x8000) {
                            func_80096190_hCEB4(m, 1);
                        }
                    }
                }
            }
            break;
        }
    case 0x34: { /* ENEMY_ON */
            s32 k;
            Ac_hCEB4 *a;
            Mo_hCEB4 *m;

            k = 0;
            while ((a = func_80030934_hCEB4(k++)) != 0) {
                m = a->m;
                if (!((a->w14 >> 8) & 1)) {
                    if (func_8003099C_hCEB4(0)->h18 & 0x8000) {
                        if (!(a->h18 & 0x8000)) {
                            func_800961A4_hCEB4(m, 1);
                        }
                    } else {
                        if (a->h18 & 0x8000) {
                            func_800961A4_hCEB4(m, 1);
                        }
                    }
                }
            }
            break;
        }
    case 0x58: { /* TARGET_COLOR */
            Tc_hCEB4 *p;
            Mo_hCEB4 *m;

            p = func_8003C630_hCEB4(0x10, func_8002CD70_hCEB4);
            p->t = 0;
            p->n = c->h[2];
            p->c1.r = c->b[8];
            p->c1.g = c->b[9];
            p->c1.b = c->b[10];
            p->o = func_800309D0_hCEB4(c->b[11] + t->h1A);
            m = p->o->m;
            p->c0.r = m->c2C.r;
            p->c0.g = m->c2C.g;
            p->c0.b = m->c2C.b;
            func_8002CD70_hCEB4(p);
            break;
        }
    case 0x55: /* KILL_GENERATER */
        if (c->w[2] != 0) {
            func_8003AFE4_hCEB4(c->w[2]);
        }
        break;
    case 0x5A: /* DELETE_GENERATER */
        if (c->w[2] != 0) {
            s32 *p = func_80041F0C_hCEB4(0xA, c->w[2]);

            if (p != 0) {
                func_8003B8C8_hCEB4(p);
            }
        }
        break;
    case 0x5C: { /* TARGET_OFF */
            Ac_hCEB4 *a;

            i = 0;
            while ((a = func_800309D0_hCEB4(i++)) != 0) {
                func_80096190_hCEB4(a->m, 1);
            }
            break;
        }
    case 0x6B: /* CASTER_VALUE */
        func_800A9AE4_hCEB4(func_8003099C_hCEB4(0));
        break;
    case 0x5B: { /* TARGET_ON */
            Ac_hCEB4 *a;

            i = 0;
            while ((a = func_800309D0_hCEB4(i++)) != 0) {
                func_800961A4_hCEB4(a->m, 1);
            }
            break;
        }
    case 0x5E: { /* CASTER_OFF */
            Ac_hCEB4 *a;

            i = 0;
            while ((a = func_8003099C_hCEB4(i++)) != 0) {
                func_80096190_hCEB4(a->m, 1);
            }
            break;
        }
    case 0x5D: { /* CASTER_ON */
            Ac_hCEB4 *a;

            i = 0;
            while ((a = func_8003099C_hCEB4(i++)) != 0) {
                func_800961A4_hCEB4(a->m, 1);
            }
            break;
        }
    case 0x33: { /* TEAMMAIT_OFF */
            s32 k;
            Ac_hCEB4 *a;
            Mo_hCEB4 *m;

            k = 0;
            while ((a = func_80030934_hCEB4(k++)) != 0) {
                m = a->m;
                if (!((a->w14 >> 8) & 1)) {
                    if (func_8003099C_hCEB4(0)->h18 & 0x8000) {
                        if (a->h18 & 0x8000) {
                            func_80096190_hCEB4(m, 1);
                        }
                    } else {
                        if (!(a->h18 & 0x8000)) {
                            func_80096190_hCEB4(m, 1);
                        }
                    }
                }
            }
            break;
        }
    case 0x32: { /* TEAMMAIT_ON */
            s32 k;
            Ac_hCEB4 *a;
            Mo_hCEB4 *m;

            k = 0;
            while ((a = func_80030934_hCEB4(k++)) != 0) {
                m = a->m;
                if (!((a->w14 >> 8) & 1)) {
                    if (func_8003099C_hCEB4(0)->h18 & 0x8000) {
                        if (a->h18 & 0x8000) {
                            func_800961A4_hCEB4(m, 1);
                        }
                    } else {
                        if (!(a->h18 & 0x8000)) {
                            func_800961A4_hCEB4(m, 1);
                        }
                    }
                }
            }
            break;
        }
    case 0x2A: {
            s32 *p = func_80041F0C_hCEB4(0x11, c->w[3]);

            if (p != 0) {
                s16 *q = (s16 *)func_80041F6C_hCEB4(p);

                D_8006AF0C_hCEB4.x = q[0];
                D_8006AF0C_hCEB4.y = q[1];
                D_8006AF0C_hCEB4.z = q[2];
                D_8006AEEC_hCEB4.m[0][0] = q[3];
                D_8006AEEC_hCEB4.m[1][0] = q[4];
                D_8006AEEC_hCEB4.m[2][0] = q[5];
                SetColorMatrix_hCEB4(&D_8006AEEC_hCEB4);
            }
            break;
        }
    case 0x23: /* GEN */
        func_800329B8_hCEB4(c->w[3]);
        break;
    case 0x25: /* FOG_OFF(mukou) */
        break;
    default:
        if (D_8006AF60_hCEB4 != 0) {
            D_8006AF60_hCEB4(cmd, p0);
        }
        break;
    }
}

extern u8 D_8007EAF8_hE238 asm("D_8007EAF8");
extern s32 D_8006AEE8_hE238 asm("D_8006AEE8");
extern s32 func_8002CEB4_hE238() asm("func_8002CEB4");
s32 func_8002E238() {
s32 (*g)() = (s32 (*)())0x801C5E04;
s32 r;
if (D_8007EAF8_hE238) {
r = g();
D_8006AEE8_hE238 = 0;
return r;
}
r = func_8002CEB4_hE238();
D_8006AEE8_hE238 = 0;
return r;
}

u8 *f_3C630_a(s32, void *) asm("func_8003C630");
void func_8002C1C8();
void func_8002E284(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 *p = f_3C630_a(0x10, func_8002C1C8);
    *(u16 *)(p + 4) = 0;
    p[0xC] = arg0;
    p[0xD] = arg1;
    p[0xE] = arg2;
    *(u16 *)(p + 6) = arg4;
}

extern C2C334 D_8007EDF0_y3 asm("D_8007EDF0");
extern u8 D_8007EDE1_y3 asm("D_8007EDE1");
extern C2C334 D_8007EDEC_y3 asm("D_8007EDEC");
extern u8 D_8007EDE0_y3 asm("D_8007EDE0");
void f_2C1C8_y3(void *) asm("func_8002C1C8");
u8 *f_3BE00_y3(u8 *, void (*)(void *)) asm("func_8003BE00");
u8 *f_2E284_y3(s32, s32, s32, s32, s32) asm("func_8002E284");
void f_33F20_y3(void *) asm("func_80033F20");
void func_8002E2EC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 *p = NULL;
again:
    while ((p = f_3BE00_y3(p, f_2C1C8_y3)) != NULL) {
        if (*(u32 *)p & 1) {
            f_33F20_y3(p);
            goto again;
        }
    }
    if (D_8007EDF0_y3.r == arg0 && D_8007EDF0_y3.g == arg1 && D_8007EDF0_y3.b == arg2 &&
        (D_8007EDE1_y3 == arg3 || arg3 == -1)) {
        return;
    }
    p = f_2E284_y3(arg0, arg1, arg2, arg3, arg4);
    *(u32 *)p |= 1;
    *(C2C334 *)(p + 8) = D_8007EDF0_y3;
    if (arg3 != -1) {
        D_8007EDE1_y3 = arg3;
    }
    f_2C1C8_y3(p);
}

void func_8002E430(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 *p = NULL;
again:
    while ((p = f_3BE00_y3(p, f_2C1C8_y3)) != NULL) {
        if (!(*(u32 *)p & 1)) {
            f_33F20_y3(p);
            goto again;
        }
    }
    if (D_8007EDEC_y3.r == arg0 && D_8007EDEC_y3.g == arg1 && D_8007EDEC_y3.b == arg2 &&
        (D_8007EDE0_y3 == arg3 || arg3 == -1)) {
        return;
    }
    p = f_2E284_y3(arg0, arg1, arg2, arg3, arg4);
    *(u32 *)p &= ~1;
    *(C2C334 *)(p + 8) = D_8007EDEC_y3;
    if (arg3 != -1) {
        D_8007EDE0_y3 = arg3;
    }
    f_2C1C8_y3(p);
}

u8 f_2A040_a(s32) asm("func_8002A040");
void f_2B434_a(void) asm("func_8002B434");
void f_33F20_a(s32) asm("func_80033F20");
void func_8002E574(s32 arg0) {
    if (f_2A040_a(0) == 0) {
        f_2B434_a();
        f_33F20_a(arg0);
    }
}

s32 *f_3099C_e(s32) asm("func_8003099C");
s32 *f_309D0_e(s32) asm("func_800309D0");
s32 f_41F0C_e(s32, s32) asm("func_80041F0C");
void f_2A228_e(s32) asm("func_8002A228");
void f_2B41C_e(void) asm("func_8002B41C");
void *f_3C630_e(s32, void *) asm("func_8003C630");
void f_2E574_e(void *) asm("func_8002E574");
void func_8002E5B8(void) {
    s32 *a = f_3099C_e(0);
    s32 *b = f_309D0_e(0);
    s32 name;
    if (*a == *b && f_41F0C_e(0x10, 0x6E776F) != 0) {
        name = 0x6E776F;
    } else if (f_41F0C_e(0x10, 0x6E69616D) != 0) {
        name = 0x6E69616D;
    } else {
        return;
    }
    f_2A228_e(name);
    f_2B41C_e();
    f_2E574_e(f_3C630_e(8, f_2E574_e));
}

extern void func_8002C130_hE660() asm("func_8002C130");
extern void func_8004582C_hE660(s32) asm("func_8004582C");
extern s32 func_80044924_hE660(s32) asm("func_80044924");
extern void func_8003DB78_hE660(const char *) asm("func_8003DB78");
extern void func_8003D070_hE660(s32, u32) asm("func_8003D070");
extern s32 func_80048B44_hE660(s32, s32) asm("func_80048B44");
extern void func_80048E6C_hE660(s32, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_80048E6C");
extern u8 D_8006AF50_hE660 asm("D_8006AF50");
extern s16 D_8007EE80_hE660 asm("D_8007EE80");
extern s16 D_8006B474_hE660 asm("D_8006B474");
extern s32 D_8006AF58_hE660 asm("D_8006AF58");
static const char prog_hE660[8] = "prog";
/* Load overlay n's program, and its sound bank if it has one. */
void func_8002E660(s32 n) {
    s32 k, r, m, b;

    func_8002C130_hE660();
    D_8006AF50_hE660 = 0;
    func_8004582C_hE660(0xB);
    b = n * 3;
    k = b + 1;
    D_8007EE80_hE660 = k;
    if (func_80044924_hE660(b + 3) < 0x40 || func_80044924_hE660(b + 4) == 0) {
        k = 1;
    }
    func_8003DB78_hE660(prog_hE660);
    func_8003D070_hE660(func_80044924_hE660(k + 3), 0x801C5E00);
    D_8006B474_hE660 = 2;
    m = k + 1;
    if (func_80044924_hE660(m) > 0x100) {
        r = func_80048B44_hE660(0x20, 0);
        D_8006AF58_hE660 = r;
        func_80048E6C_hE660(m, r, 0, 0, 0, 0, 0, 0, 0);
        D_8006B474_hE660 = 1;
    }
}

typedef struct { s16 x, y, z; u16 w; } Su_hE768;
typedef struct { s32 x, y, z, w; } V4_hE768;
typedef struct { s32 n; s32 w4, w8; Su_hE768 c; Su_hE768 v[2]; } Ls_hE768;
extern void Square0_hE768(V4_hE768 *, V4_hE768 *) asm("Square0");
extern s32 SquareRoot0_hE768(s32) asm("SquareRoot0");
/* Path length, plus each point's position along it (0x1000 = end). */
void func_8002E768(Ls_hE768 *l) {
    V4_hE768 a, b, c, d;
    s32 m = l->n - 1;
    s32 tot = 0;
    s32 sum, i;
    s32 t;
    Su_hE768 *p, *q;

    if (m <= 0) {
        if (m == 0) {
            l->v[0].w = 0;
            l->c = l->v[1];
        }
    } else {
        p = &l->v[0];
        p->w = 0;
        q = &l->v[1];
        for (i = 0; i != m; i++) {
a.x = q->x - p->x;
a.y = q->y - p->y;
a.z = q->z - p->z;
Square0_hE768(&a, &b);
            t = SquareRoot0_hE768(b.x + b.y + b.z);
            tot += t;
            p = q;
            q = p + 1;
        }
    }
    if (m > 0) {
do {
do {
        sum = 0;
} while (0);
} while (0);
        p = &l->v[0];
        q = &l->v[1];
        for (i = 0; i != m; i++) {
            if (tot == 0) {
                q->w = 0;
                if (i + 1 == m) {
                    q->w = 0x1000;
                }
            } else {
c.x = q->x - p->x;
c.y = q->y - p->y;
c.z = q->z - p->z;
Square0_hE768(&c, &d);
sum += SquareRoot0_hE768(d.x + d.y + d.z);
t = (sum << 12) / tot;
q->w = t;
            }
            p = q;
            q = p + 1;
        }
        l->c = *p;
    }
    l->w4 = tot;
}

typedef struct { s16 x, y, z; u16 w; } Su_hE948;
typedef struct { s32 x, y, z, w; } V4_hE948;
typedef struct { s32 n; s32 w4, w8; Su_hE948 c; Su_hE948 v[2]; } Ls_hE948;
void func_8002E948(Ls_hE948 *l, u16 t, Su_hE948 *o) {
    V4_hE948 v;
    s32 m = l->n - 1;
    u32 k = t;
    s32 i;
    Su_hE948 *p, *q;

    if (m <= 0) {
        o->x = l->v[0].x;
        o->y = l->v[0].y;
        o->z = l->v[0].z;
        return;
    }
    p = &l->v[0];
    q = &l->v[1];
    for (i = 0; i != m; i++) {
        if (k < q->w) {
            if (q->w != p->w) {
                v.x = q->x - p->x;
                v.y = q->y - p->y;
                v.z = q->z - p->z;
                v.x *= k - p->w;
                v.y *= k - p->w;
                v.z *= k - p->w;
                v.x /= q->w - p->w;
                v.y /= q->w - p->w;
                v.z /= q->w - p->w;
                v.x += p->x;
                v.y += p->y;
                v.z += p->z;
                o->x = v.x;
                o->y = v.y;
                o->z = v.z;
                return;
            }
    o->x = p->x;
    o->y = p->y;
    o->z = p->z;
            return;
        }
        p = q;
        q = p + 1;
    }
    o->x = p->x;
    o->y = p->y;
    o->z = p->z;
}

typedef struct { s16 x, y, z; u16 w; } Su_hEB28;
typedef struct { s32 n; s32 w4, w8; Su_hEB28 c; Su_hEB28 v[1]; } Ls_hEB28;
extern void *func_8003D8F4_hEB28(s32, s32, s32) asm("func_8003D8F4");
extern void func_80029D9C_hEB28() asm("func_80029D9C");
extern void *memcpy_hEB28(void *, void *, s32) asm("memcpy");
extern void func_8003D504_hEB28(void *) asm("func_8003D504");
/* Drop repeated points from a path; returns the new count when it changed. */
s32 func_8002EB28(Ls_hEB28 *l) {
    Su_hEB28 *buf, *d, *s, *q;
    s32 i, m, c;

    m = l->n - 1;
    if (m > 0) {
        buf = func_8003D8F4_hEB28(l->n * 8, 1, 1);
        d = buf;
        s = &l->v[0];
        q = &l->v[1];
        *d = *s;
        c = 1;
        for (i = 0; i != m; i++) {
            if (q->x != d->x || q->y != d->y || q->z != d->z) {
                if (s->x != d->x || s->y != d->y || s->z != d->z || s->w != d->w) {
                    d++;
                    *d = *s;
                    c++;
                }
                d++;
                *d = *q;
                c++;
            }
            s = q;
            q++;
        }
        if (l->n < c) {
            func_80029D9C_hEB28();
        }
        memcpy_hEB28(l->v, buf, c * 8);
        func_8003D504_hEB28(buf);
        if (l->n != c) {
            l->n = c;
            return c;
        }
    }
    return 0;
}

typedef struct { s16 x, y, z; u16 w; } Su_hED00;
typedef struct Ln { struct Ln *w0; s16 h4, h6, h8; } Ln;
typedef struct { u8 p[0x30]; Ln *w30; } Ob_hED00;
typedef struct { s32 n; } Ls_hED00;
extern void *func_8003D8F4_hED00(s32, s32, s32) asm("func_8003D8F4");
extern void func_8002EF9C_hED00() asm("func_8002EF9C");
extern void func_8002F078_hED00(s32, Su_hED00 *, void *, Ls_hED00 *) asm("func_8002F078");
extern void func_8002E768_hED00(Ls_hED00 *) asm("func_8002E768");
extern void func_8003D504_hED00(void *) asm("func_8003D504");
static inline s32 cnt_hED00(Ob_hED00 *o) {
    Ln *p = o->w30;
    s32 n = 0;

    while (p != 0) {
        p = p->w0;
        n++;
    }
    return n;
}
Ls_hED00 *func_8002ED00(Ob_hED00 *o) {
    Ls_hED00 *b;
    Su_hED00 *v;
    Ln *p;
    s32 n, k, i;
    Su_hED00 *d;

    k = cnt_hED00(o);
    if (k < 5) {
        k = 5;
    }
    b = func_8003D8F4_hED00(k * 0x80 + 0x1C, 0, 1);
    b->n = 0;
    n = cnt_hED00(o);
    k = n;
    if (k < 5) {
        k = 5;
    }
    v = func_8003D8F4_hED00(k * 0x10, 0, 1);
    d = v;
    p = o->w30;
    for (i = 0; i != n; i++, d++) {
        d->x = p->h4;
        d->y = p->h6;
        d->z = p->h8;
        p = p->w0;
    }
    func_8002F078_hED00(n, v, func_8002EF9C_hED00, b);
    b->n++;
    func_8002E768_hED00(b);
    func_8003D504_hED00(v);
    return b;
}

void *f_41F6C_e(void *) asm("func_80041F6C");
void f_3D504_e(void *) asm("func_8003D504");
void func_8002EE4C(void *arg0) {
    u32 *p = f_41F6C_e(arg0);
    if ((p[8] >> 5) & 1) {
        if (p[11] != 0) {
            f_3D504_e((void *)p[11]);
        }
    }
}

typedef struct { s16 x, y, z, w; } Sv_hEEA0;
typedef struct { s32 *next; u16 h4, h6, h8; } Nd_hEEA0;
typedef struct { u8 p[0x30]; Nd_hEEA0 *w30; } Ow_hEEA0;
extern Sv_hEEA0 *func_8003D8F4_hEEA0(s32, s32, s32) asm("func_8003D8F4");
extern void func_8002F078_hEEA0(s32, Sv_hEEA0 *, void *, s32 *) asm("func_8002F078");
extern void func_8002EF9C_hEEA0() asm("func_8002EF9C");
extern void func_8002E768_hEEA0(s32 *) asm("func_8002E768");
extern void func_8003D504_hEEA0(Sv_hEEA0 *) asm("func_8003D504");
static inline s32 cnt_hEEA0(Ow_hEEA0 *a) {
    s32 n = 0;
    Nd_hEEA0 *p = a->w30;

    while (p != 0) {
        n++;
        p = (Nd_hEEA0 *)p->next;
    }
    return n;
}
void func_8002EEA0(Ow_hEEA0 *a, s32 *b) {
    Nd_hEEA0 *p, *o;
    Sv_hEEA0 *v, *q;
    s32 n;
    s32 i, m;

    n = cnt_hEEA0(a);
    m = n;
    if (m < 5) {
        n = 5;
    }
    v = func_8003D8F4_hEEA0(n * 16, 0, 1);
    q = v;
    o = a->w30;
    for (i = 0; i != m; i++) {
        q->x = o->h4;
        q->y = o->h6;
        q->z = o->h8;
        q++;
        o = (Nd_hEEA0 *)o->next;
    }
    func_8002F078_hEEA0(m, v, func_8002EF9C_hEEA0, b);
    (*b)++;
    func_8002E768_hEEA0(b);
    func_8003D504_hEEA0(v);
}

typedef struct {
    s32 vx, vy, vz, pad;
} VEC_8002EF9C;
typedef struct {
    s16 vx, vy, vz, pad;
} SVEC_8002EF9C;

void func_8002EF9C(VEC_8002EF9C *a, VEC_8002EF9C *b, s32 *cnt) {
    SVEC_8002EF9C *dst = (SVEC_8002EF9C *)((u8 *)cnt + (*cnt * 8 + 0x14));
    s32 i;
    if (*cnt == 0) {
        dst->vx = a->vx;
        dst->vy = a->vy;
        dst->vz = a->vz;
        dst++;
        dst->vx = b->vx;
        dst->vy = b->vy;
        dst->vz = b->vz;
        (*cnt)++;
    } else {
        for (i = 0; i != 2; i++) {
            (*cnt)++;
            dst++;
            dst->vx = a->vx;
            dst->vy = a->vy;
            dst->vz = a->vz;
            a = b;
        }
    }
}

void func_8002F05C(u8 *arg0) {
    *(u8 **)(arg0 + 0x2C) = arg0 + *(s32 *)(arg0 + 0x30) * 8 + 0x34;
}

typedef struct { s16 vx, vy, vz, pad; } SV_F078;
typedef struct { s32 x, y, z, pad; } V_F078;
extern s32 D_8007EB00;
void func_8002F53C(s32, s32, SV_F078 *, V_F078 *);
void func_8002F078(s32 n, SV_F078 *p, void (*cb)(V_F078 *, V_F078 *, s32), s32 arg) {
    V_F078 a;
    V_F078 b;
    s32 pad[2];
    s32 i;
    s32 k;
    D_8007EB00 = 0;
    if (n < 5) {
        if (n < 3) {
            if (n < 2) {
                return;
            }
            a.x = p[0].vx;
            a.y = p[0].vy;
            a.z = p[0].vz;
            b.x = p[1].vx;
            b.y = p[1].vy;
            b.z = p[1].vz;
            cb(&a, &b, arg);
            return;
        }
        switch (n) {
        case 3:
            p[3].vx = p[2].vx;
            p[3].vy = p[2].vy;
            p[3].vz = p[2].vz;
            p[4].vx = p[2].vx;
            p[4].vy = p[2].vy;
            p[4].vz = p[2].vz;
            break;
        case 4:
            p[4].vx = p[3].vx;
            p[4].vy = p[3].vy;
            p[4].vz = p[3].vz;
            break;
        }
        n = 5;
    }
    k = 0;
    func_8002F53C(0, 0, &p[k], &a);
    for (i = 1; i != 8; i++) {
        if (i & 1) {
            func_8002F53C(0, i, &p[k], &b);
            cb(&a, &b, arg);
        } else {
            func_8002F53C(0, i, &p[k], &a);
            cb(&b, &a, arg);
        }
    }
    if (n >= 6) {
        k = 1;
        func_8002F53C(1, 0, &p[k], &a);
        cb(&b, &a, arg);
        for (i = 1; i != 8; i++) {
            if (i & 1) {
                func_8002F53C(1, i, &p[k], &b);
                cb(&a, &b, arg);
            } else {
                func_8002F53C(1, i, &p[k], &a);
                cb(&b, &a, arg);
            }
        }
    }
    for (k = 2; k < n - 5; k++) {
        func_8002F53C(2, 0, &p[k], &a);
        cb(&b, &a, arg);
        for (i = 1; i != 8; i++) {
            if (i & 1) {
                func_8002F53C(2, i, &p[k], &b);
                cb(&a, &b, arg);
            } else {
                func_8002F53C(2, i, &p[k], &a);
                cb(&b, &a, arg);
            }
        }
    }
    if (n >= 7) {
        k = n - 5;
        func_8002F53C(3, 0, &p[k], &a);
        cb(&b, &a, arg);
        for (i = 1; i != 8; i++) {
            if (i & 1) {
                func_8002F53C(3, i, &p[k], &b);
                cb(&a, &b, arg);
            } else {
                func_8002F53C(3, i, &p[k], &a);
                cb(&b, &a, arg);
            }
        }
    }
    k = n - 4;
    func_8002F53C(4, 0, &p[k], &a);
    cb(&b, &a, arg);
    for (i = 1; i != 8; i++) {
        if (i & 1) {
            func_8002F53C(4, i, &p[k], &b);
            cb(&a, &b, arg);
        } else {
            func_8002F53C(4, i, &p[k], &a);
            cb(&b, &a, arg);
        }
    }
    if (n >= 5) {
        a.x = p[n - 1].vx;
        a.y = p[n - 1].vy;
        a.z = p[n - 1].vz;
        cb(&b, &a, arg);
    }
}

#define gte_lddp_hF53C(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("mtc2 $12, $8" : : : "$12", "$13", "$14", "$15"); }
#define gte_ldlvl_hF53C(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("lwc2 $9, 0($12); lwc2 $10, 4($12); lwc2 $11, 8($12)" : : : "$12", "$13", "$14", "$15"); }
#define gte_gpf12_hF53C() __asm__ volatile ("nop; nop; gpf 1")
#define gte_stlvl_hF53C(r0) { __asm__ volatile ("addu $12, %0, $0" : : "r"(r0) : "$12", "$13", "$14", "$15"); __asm__ volatile ("swc2 $9, 0($12); swc2 $10, 4($12); swc2 $11, 8($12)" : : : "$12", "$13", "$14", "$15", "memory"); }
typedef struct { s16 x, y, z, w; } Sv_hF53C;
typedef struct { s32 x, y, z, w; } Vc_hF53C;
typedef struct { s16 m[3][3]; s32 t[3]; } Mt_hF53C;
typedef struct { u8 r, g, b, c; } Col_hF53C;
typedef struct { s32 a[4]; } A4_hF53C;
extern A4_hF53C *D_8006B1E4_hF53C asm("D_8006B1E4");
extern void func_8002F53C_hF53C(s32, s32, Sv_hF53C *, Vc_hF53C *) asm("func_8002F53C");
void func_8002F53C_hF53C(s32 i, s32 j, Sv_hF53C *s, Vc_hF53C *o) {
    Vc_hF53C v;

    gte_lddp_hF53C(D_8006B1E4_hF53C[i * 8 + j].a[0]);
    v.x = s[0].x;
    v.y = s[0].y;
    v.z = s[0].z;
    v.x >>= 1;
    v.y >>= 1;
    v.z >>= 1;
    gte_ldlvl_hF53C(&v);
    gte_gpf12_hF53C();
    gte_stlvl_hF53C(o);
    gte_lddp_hF53C(D_8006B1E4_hF53C[i * 8 + j].a[1]);
    v.x = s[1].x;
    v.y = s[1].y;
    v.z = s[1].z;
    v.x >>= 1;
    v.y >>= 1;
    v.z >>= 1;
    gte_ldlvl_hF53C(&v);
    gte_gpf12_hF53C();
    gte_stlvl_hF53C(&v);
    o->x += v.x;
    o->y += v.y;
    o->z += v.z;
    gte_lddp_hF53C(D_8006B1E4_hF53C[i * 8 + j].a[2]);
    v.x = s[2].x;
    v.y = s[2].y;
    v.z = s[2].z;
    v.x >>= 1;
    v.y >>= 1;
    v.z >>= 1;
    gte_ldlvl_hF53C(&v);
    gte_gpf12_hF53C();
    gte_stlvl_hF53C(&v);
    o->x += v.x;
    o->y += v.y;
    o->z += v.z;
    gte_lddp_hF53C(D_8006B1E4_hF53C[i * 8 + j].a[3]);
    v.x = s[3].x;
    v.y = s[3].y;
    v.z = s[3].z;
    v.x >>= 1;
    v.y >>= 1;
    v.z >>= 1;
    gte_ldlvl_hF53C(&v);
    gte_gpf12_hF53C();
    gte_stlvl_hF53C(&v);
    o->x += v.x;
    o->y += v.y;
    o->z += v.z;
    o->x >>= 1;
    o->y >>= 1;
    o->z >>= 1;
}
