#include "common.h"

void func_8004B230(s32 *s, s32 *d, s32 add, s32 n) {
    do {
        d[0] = s[0] + add;
        d[1] = s[1] + add;
        d[2] = s[2];
        d[3] = s[3];
        s += 4;
        d += 4;
    } while (--n != 0);
}

s32 func_8004B280(s32 *p) {
    return *p + 0xB0BEB4BF;
}

typedef struct { s32 a; } Uq_hB294;
extern void func_8004BD24_hB294(s32) asm("func_8004BD24");
extern s32 D_8008BE20_hB294 asm("D_8008BE20");
void func_8004B294(void) {
    func_8004BD24_hB294(0);
    D_8008BE20_hB294 = 0;
}

extern volatile s32 D_8008BE20_v asm("D_8008BE20");
void func_8004BD24(void *);
void func_8004B294(void);
void func_8004B2B8(void) {
    D_8008BE20_v = 1;
    func_8004BD24(func_8004B294);
}

extern volatile s32 D_8008BE20_v asm("D_8008BE20");
void func_8004BD24(void *);
void func_8004B294(void);
s32 func_8004BCC4(void *, s32);
void func_8004B2E8(void *addr, s32 size) {
    D_8008BE20_v = 1;
    func_8004BD24(func_8004B294);
    func_8004BCC4(addr, size);
}

void func_8004B2B8(void);
s32 SpuRead(void *, s32);
void func_8004B338(void *addr, s32 size) {
    func_8004B2B8();
    SpuRead(addr, size);
}

void func_8004B374(void) {
    while (D_8008BE20_v == 1) {
    }
}

void func_8004B374(void);

s32 func_8004B280(s32 *p);
s32 func_8004B3F0();
s32 func_8004B3A0(s32 *p, s32 a) {
    if (func_8004B280(p) != 0) {
        return -1;
    }
    func_8004B3F0(p, a, p[6], p[4]);
    return 0;
}

typedef struct { s32 a; } Uq_hB3F0;
typedef struct { s32 a[5], w14, w18, w1C, w20[8]; } Hd_hB3F0;
extern s32 func_8004B280_hB3F0(s32 *) asm("func_8004B280");
extern void func_8004B374_hB3F0(void) asm("func_8004B374");
extern s32 SpuSetTransferStartAddr_hB3F0(s32) asm("SpuSetTransferStartAddr");
extern void func_8004B2E8_hB3F0(void *, s32) asm("func_8004B2E8");
extern void func_8004B230_hB3F0(s32 *, void *, s32, s32) asm("func_8004B230");
extern s32 D_8008BE20_hB3F0 asm("D_8008BE20");
extern s32 D_8008ADD0_hB3F0[][4] asm("D_8008ADD0");
s32 func_8004B3F0(Hd_hB3F0 *p, s32 a, s32 b, s32 c) {
    Hd_hB3F0 *h;

    func_8004B374_hB3F0();
    if (func_8004B280_hB3F0((s32 *)p) == 0) {
        h = p;
        SpuSetTransferStartAddr_hB3F0(c);
        p++;
        func_8004B2E8_hB3F0((u8 *)p + h->w1C * 16, h->w14);
        func_8004B230_hB3F0((s32 *)p, D_8008ADD0_hB3F0[b], c, h->w1C);
        if (a != 0) {
            func_8004B374_hB3F0();
        }
        if (h || p) { /* FAKE: both branches the same; keeps h out of $s0 */
            return 0;
        } else {
            return 0;
        }
    }
    D_8008BE20_hB3F0 = -1;
    return -1;
}

typedef struct { s32 w0, w4, w8, wC, w10, w14, w18, w1C, w20, w24, w28, w2C, w30, w34, w38, w3C, w40, w44, w48, w4C, w50, w54, w58; u16 h5C, h5E; s32 w60, w64; u16 h68, h6A, h6C, h6E, h70, h72, h74, h76, h78, h7A, h7C, h7E; s32 w80, w84; } Aq_hB4B4;
typedef struct { s32 w0, w4, w8, wC, w10, w14, w18, w1C, w20, w24, w28, w2C; } Cq_hB4B4;
typedef struct { s32 w0, w4, w8; } Tri_hB4B4;
typedef struct { u8 p[0x40]; s32 w40, w44, w48; } E3_hB4B4;
typedef struct { u8 p0[0x34]; s32 w34; u8 p38[0x1C]; s32 w54; u8 p58[0x14]; s32 w6C; u8 p70[8]; u16 h78; u8 p7A[0x20]; u16 h9A, h9C, h9E, hA0; u8 pA2[0x4E]; u16 hF0; u8 pF2[0x16]; s32 w108; u8 p10C[0x18]; } Ch_hB4B4;
extern Aq_hB4B4 D_8008ACC0_hB4B4 asm("D_8008ACC0");
extern Aq_hB4B4 D_8008AD48_hB4B4 asm("D_8008AD48");
extern Aq_hB4B4 *D_8008BE50_hB4B4 asm("D_8008BE50");
extern s32 D_8008ABF8_hB4B4 asm("D_8008ABF8");
extern s32 D_8008ABF4_hB4B4 asm("D_8008ABF4");
extern Ch_hB4B4 D_80087980_hB4B4[] asm("D_80087980");
extern Ch_hB4B4 D_80089E40_hB4B4[] asm("D_80089E40");
extern Ch_hB4B4 *D_8008BE2C_hB4B4 asm("D_8008BE2C");
extern s32 D_8008E38C_hB4B4 asm("D_8008E38C");
extern Tri_hB4B4 D_8008E398_hB4B4 asm("D_8008E398");
extern Cq_hB4B4 D_8008BEB0_hB4B4 asm("D_8008BEB0");
extern s32 D_8008BF00_hB4B4 asm("D_8008BF00");
extern u16 D_8008ADC8_hB4B4 asm("D_8008ADC8");
extern s32 D_8008E390_hB4B4 asm("D_8008E390");
extern u16 D_8008ADCA_hB4B4 asm("D_8008ADCA");
extern s32 D_8008E394_hB4B4 asm("D_8008E394");
extern u16 D_8008BE6C_hB4B4 asm("D_8008BE6C");
extern s32 D_8008BE18_hB4B4 asm("D_8008BE18");
extern s32 D_8008BF04_hB4B4 asm("D_8008BF04");
extern s32 D_8008E404_hB4B4 asm("D_8008E404");
extern E3_hB4B4 D_8008E3A8_hB4B4 asm("D_8008E3A8");
extern Tri_hB4B4 D_8008E478_hB4B4 asm("D_8008E478");
extern s32 D_8008BE60_hB4B4 asm("D_8008BE60");
extern Tri_hB4B4 D_80089E00_hB4B4 asm("D_80089E00");
extern s32 D_80089E38_hB4B4 asm("D_80089E38");
extern s32 func_800512FC_hB4B4(u8) asm("func_800512FC");
extern s32 SpuSetReverb_hB4B4(s32) asm("SpuSetReverb");
s32 func_8004B4B4(void) {
    volatile u16 *r = (volatile u16 *)0x1F801DAA;
    u16 i;
    s32 *e;
    u16 *q;
    s32 k;
    Ch_hB4B4 *c, *d;

    k = 0x18;
    D_8008BE50_hB4B4 = &D_8008ACC0_hB4B4;
    D_8008ABF8_hB4B4 = 0;
    c = D_8008BE2C_hB4B4 = D_80087980_hB4B4;
    D_8008ABF4_hB4B4 = 0;
    D_8008E38C_hB4B4 = 0;
    D_8008E398_hB4B4.w0 = 0;
    D_8008E398_hB4B4.w4 = 1;
    D_8008BEB0_hB4B4.w0 = 0;
    D_8008BE50_hB4B4->w4 = 0;
    D_8008BE50_hB4B4->w8 = 0;
    D_8008BE50_hB4B4->h6E = 0;
    D_8008BEB0_hB4B4.w10 = 0;
    D_8008BE50_hB4B4->w20 = 0;
    D_8008BEB0_hB4B4.w2C = 0;
    D_8008AD48_hB4B4.h6E = 0;
    D_8008AD48_hB4B4.w4 = 0;
    D_8008BE50_hB4B4->w54 = 0x7F0000;
    D_8008BE50_hB4B4->w60 = 0x400000;
    D_8008BF00_hB4B4 = 0x7FFF0000;
    D_8008ADC8_hB4B4 = 0;
    D_8008E390_hB4B4 = 0;
    D_8008ADCA_hB4B4 = 0;
    D_8008E394_hB4B4 = 0;
    q = &D_8008BE6C_hB4B4;
    do {} while (0); /* FAKE: keeps the pointer step below this point */
    e = &c->w6C;
    D_8008BE50_hB4B4->h5C = 0;
    D_8008BE50_hB4B4->h68 = 0;
    *q = 0;
    D_8008BEB0_hB4B4.w1C = 0;
    D_8008BE50_hB4B4->w40 = 0;
    D_8008BEB0_hB4B4.w20 = 0;
    D_8008BE50_hB4B4->w44 = 0;
    D_8008BEB0_hB4B4.w24 = 0;
    D_8008BE50_hB4B4->w48 = 0;
    D_8008BE50_hB4B4->h78 = 0;
    D_8008BE50_hB4B4->h76 = 0;
    do { do { i = *r; } while (0); } while (0); /* FAKE: nesting raises the weight of r, so it gets its register first */
    *(u16 *)0x1F801D80 = 0x3FFF;
    *(u16 *)0x1F801D82 = 0x3FFF;
    *(u16 *)0x1F801DB0 = 0x7FFF;
    *(u16 *)0x1F801DB2 = 0x7FFF;
    D_8008BE18_hB4B4 = 0;
    D_8008BF04_hB4B4 = 0;
    D_8008E404_hB4B4 = 0;
    D_8008BE50_hB4B4->h74 = 0;
    D_8008BE50_hB4B4->h7C = 0;
    D_8008E3A8_hB4B4.w40 = 0x7F00;
    D_8008E3A8_hB4B4.w48 = 0;
    D_8008E478_hB4B4.w8 = 0;
    D_8008E478_hB4B4.w4 = 0;
    D_8008E478_hB4B4.w0 = 0;
    D_8008BE60_hB4B4 = 0;
    do { do { do { /* FAKE: same as above */
        *r = (i & 0xFFFA) | 1;
        i = 0;
    } while (0); } while (0); } while (0);
lp:
    i++;
    e[-14] = 0;
    e[39] = k;
    *(u16 *)&e[3] = 0;
    e[0] = 0;
    e += 73;
    if (i & 0x10000) k = 1; /* FAKE: never true, leaves no code, keeps k at the top */
    if (i < 0x20) goto lp;
    d = D_80089E40_hB4B4;
    i = 0xC;
    do {
        d->w34 = 0;
        d->w108 = i;
        i++;
        d->h78 = 1;
        d->w6C = 0;
        d->hF0 = 0x7F00;
        d->hA0 = 0;
        d->h9A = 0;
        d->w54 = 0;
        d->h9E = 0;
        d++;
    } while (i < 0x18);
    D_8008BE50_hB4B4->w1C = 0;
    D_8008BE50_hB4B4->w14 = 0;
    D_8008BE50_hB4B4->w10 = 0;
    D_8008BEB0_hB4B4.w18 = 1;
    D_8008BEB0_hB4B4.w14 = 0x66A80000;
    D_8008BEB0_hB4B4.wC = 0;
    D_8008BEB0_hB4B4.w8 = 0;
    D_8008BEB0_hB4B4.w4 = 0;
    D_8008BE50_hB4B4->w4C = 0x3FFF000;
    D_8008BE50_hB4B4->w50 = 0;
    D_8008BE50_hB4B4->h6A = 0;
    D_8008E398_hB4B4.w8 |= 0x80;
    func_800512FC_hB4B4(4);
    SpuSetReverb_hB4B4(1);
    D_80089E00_hB4B4.w4 = 0;
    D_80089E00_hB4B4.w0 = 0;
    D_80089E38_hB4B4 = 0;
}

s32 EnableEvent_b12(s32) asm("EnableEvent");
s32 OpenEvent_b12(s32, s32, s32, s32 *) asm("OpenEvent");
s32 SetRCnt_b12(s32, s32, s32) asm("SetRCnt");
s32 SpuInitMalloc_b12(s32, s32 *) asm("SpuInitMalloc");
s32 SpuSetIRQ_b12(s32) asm("SpuSetIRQ");
s32 SpuSetIRQCallback_b12(s32) asm("SpuSetIRQCallback");
s32 SpuSetTransferMode_b12(s32) asm("SpuSetTransferMode");
s32 SpuSetTransferStartAddr_b12(s32) asm("SpuSetTransferStartAddr");
s32 SpuStart_b12() asm("SpuStart");
void func_8004B374_b12(void) asm("func_8004B374");
s32 func_8004B4B4_b12() asm("func_8004B4B4");
s32 func_8004B9B8_b12(s32) asm("func_8004B9B8");
extern s32 D_8006B4E0_m2c_b12 asm("D_8006B4E0");
extern s32 D_8006B4FC_m2c_b12 asm("D_8006B4FC");
extern s32 D_8008BDF0_b12 asm("D_8008BDF0");
void func_80052850_b12() asm("func_80052850");

void func_8004B750(void) {
    s32 temp_v0;

    SpuStart_b12();
    SpuInitMalloc_b12(4, &D_8008BDF0_b12);
    SpuSetTransferMode_b12(0);
    SpuSetTransferStartAddr_b12(0x1010);
    func_8004B2E8(&D_8006B4FC_m2c_b12, 0x40);
    func_8004B374_b12();
    func_8004B4B4_b12();
    SpuSetIRQ_b12(0);
    SpuSetIRQCallback_b12(0);
    do {

    } while (SetRCnt_b12(0xF2000002, 0x44E8, 0x1000) == 0);
    do {

    } while (func_8004B9B8_b12(0xF2000002) == 0);
    do {
        temp_v0 = OpenEvent_b12(0xF2000002, 2, 0x1000, func_80052850_b12);
        D_8006B4E0_m2c_b12 = temp_v0;
    } while (temp_v0 == -1);
    do {

    } while (EnableEvent_b12(D_8006B4E0_m2c_b12) == 0);
}

extern s32 D_8008BE20;
extern u8 D_8006B4FC[];
extern s32 D_8006B4E0;
void func_8004B2E8(void *addr, s32 size);
void func_8004B374(void);
s32 func_8004B9E8(u32);
void UnDeliverEvent(u32, s32);
s32 DisableEvent(s32);
s32 CloseEvent(s32);
void func_8004BD70(u32);
void func_8003FC70(void);
void func_8004B840(void) {
    if (D_8008BE20 == 1) {
        func_8004B2E8(D_8006B4FC, 0x40);
        func_8004B374();
    }
    while (func_8004B9E8(0xF2000002) == 0) {
    }
    UnDeliverEvent(0xF2000002, 2);
    while (DisableEvent(D_8006B4E0) == 0) {
    }
    while (CloseEvent(D_8006B4E0) == 0) {
    }
    func_8004BD70(0xFFFFFF);
    func_8003FC70();
}
