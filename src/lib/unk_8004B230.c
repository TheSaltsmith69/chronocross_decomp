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

INCLUDE_ASM("asm/nonmatchings/lib/unk_8004B230", func_8004B4B4);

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
