#include "common.h"

INCLUDE_ASM("asm/nonmatchings/lib/libspu/spu", _spu_init);

INCLUDE_ASM("asm/nonmatchings/lib/libspu/spu", func_80028BB4);

typedef struct { u16 h[0x100]; } Spr_hiDMA;
extern s32 D_8006AE60_hiDMA asm("D_8006AE60");
extern void _spu_Fw1ts_hiDMA(void) asm("_spu_Fw1ts");
extern volatile Spr_hiDMA *D_8006AE10_hiDMA asm("D_8006AE10");
extern void (*volatile D_8006AE48_hiDMA)(void) asm("D_8006AE48");
extern void DeliverEvent_hiDMA(u32, u32) asm("DeliverEvent");
void _spu_FiDMA(void) {
    u32 i;
    if (D_8006AE60_hiDMA == 0) {
        _spu_Fw1ts_hiDMA();
    }
    D_8006AE10_hiDMA->h[0xD5] &= ~0x30;
    i = 0;
    while (D_8006AE10_hiDMA->h[0xD5] & 0x30) {
        if (++i > 0xF00) {
            break;
        }
    }
    if (D_8006AE48_hiDMA != 0) {
        D_8006AE48_hiDMA();
    } else {
        DeliverEvent_hiDMA(0xF0000009, 0x20);
    }
}

typedef struct { u8 p[0x1A6]; u16 h1A6, h1A8, h1AA; } Sp_h_Fr_;
extern volatile Sp_h_Fr_ *D_8006AE10_h_Fr_ asm("D_8006AE10");
extern void _spu_Fw1ts_h_Fr_(void) asm("_spu_Fw1ts");
extern void func_800293E4_h_Fr_(void) asm("func_800293E4");
extern volatile u32 *D_8006AE14_h_Fr_ asm("D_8006AE14");
extern volatile u32 *D_8006AE18_h_Fr_ asm("D_8006AE18");
extern volatile u32 *D_8006AE1C_h_Fr_ asm("D_8006AE1C");
extern s32 D_8006AE60_h_Fr_ asm("D_8006AE60");
void _spu_Fr_(u32 a, u16 b, u32 n) {
    D_8006AE10_h_Fr_->h1A6 = b;
    _spu_Fw1ts_h_Fr_();
    D_8006AE10_h_Fr_->h1AA |= 0x30;
    _spu_Fw1ts_h_Fr_();
    func_800293E4_h_Fr_();
    *D_8006AE14_h_Fr_ = a;
    *D_8006AE18_h_Fr_ = (n << 16) | 0x10;
    D_8006AE60_h_Fr_ = 1;
    *D_8006AE1C_h_Fr_ = 0x01000200;
}

INCLUDE_ASM("asm/nonmatchings/lib/libspu/spu", _spu_t);

extern s32 D_8006AE2C_w asm("D_8006AE2C");
extern u16 D_8006AE28_w asm("D_8006AE28");
extern s32 D_8006AE38;
void _spu_t_w(s32, ...) asm("_spu_t");
void func_80028BB4_w(void *, s32) asm("func_80028BB4");
s32 _spu_Fw(void *addr, s32 size) {
    if (D_8006AE2C_w == 0) {
        _spu_t_w(2, D_8006AE28_w << D_8006AE38);
        _spu_t_w(1);
        _spu_t_w(3, addr, size);
    } else {
        func_80028BB4_w(addr, size);
    }
    return size;
}

extern u16 D_8006AE28_q asm("D_8006AE28");
extern s32 D_8006AE38;
void _spu_t_q(s32, ...) asm("_spu_t");
s32 _spu_Fr(void *addr, s32 size) {
    _spu_t_q(2, D_8006AE28_q << D_8006AE38);
    _spu_t_q(0);
    _spu_t_q(3, addr, size);
    return size;
}

extern u16 *D_8006AE10_n asm("D_8006AE10");
extern s32 D_8006AE38;
void _spu_FsetRXX(s32 reg, u32 val, s32 mode) {
    if (mode == 0) {
        D_8006AE10_n[reg] = val;
    } else {
        D_8006AE10_n[reg] = val >> D_8006AE38;
    }
}

INCLUDE_ASM("asm/nonmatchings/lib/libspu/spu", _spu_FsetRXXa);

extern u16 *D_8006AE10_n asm("D_8006AE10");
extern s32 D_8006AE38;
s32 _spu_FgetRXXa(s32 reg, s32 mode) {
    u16 v = D_8006AE10_n[reg];
    if (mode == -1) {
        return v;
    }
    return v << D_8006AE38;
}

extern u32 *D_8006AE20_r asm("D_8006AE20");
void _spu_FsetPCR(s32 on) {
    *D_8006AE20_r &= 0xFFF8FFFF;
    if (on) {
        *D_8006AE20_r |= 0x30000;
    } else {
        *D_8006AE20_r |= 0x50000;
    }
}

extern volatile u32 *D_8006AE24;
void func_800293BC(void) {
    *D_8006AE24 = (*D_8006AE24 & 0xF0FFFFFF) | 0x20000000;
}

void func_800293E4(void) {
    *D_8006AE24 = (*D_8006AE24 & 0xF0FFFFFF) | 0x22000000;
}

void _spu_Fw1ts(void) {
    volatile s32 i;
    volatile s32 x;

    x = 13;
    for (i = 0; i < 60; i += 1) {
        x = x * 13;
    }
}
