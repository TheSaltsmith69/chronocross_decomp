#include "common.h"

typedef struct { u16 v[24][8]; u16 h180, h182, h184, h186, h188, h18A, h18C, h18E, h190, h192, h194, h196, h198, h19A, h19C, h19E, h1A0, h1A2, h1A4, h1A6, h1A8, h1AA, h1AC, h1AE, h1B0, h1B2, h1B4, h1B6, h1B8, h1BA; } Spu_hinit;
extern volatile Spu_hinit *D_8006AE10_hinit asm("D_8006AE10");
extern volatile u32 *D_8006AE14_hinit asm("D_8006AE14");
extern volatile u32 *D_8006AE18_hinit asm("D_8006AE18");
extern volatile u32 *D_8006AE1C_hinit asm("D_8006AE1C");
extern volatile u32 *D_8006AE20_hinit asm("D_8006AE20");
extern u16 D_8006AE28_hinit asm("D_8006AE28");
extern s32 D_8006AE2C_hinit asm("D_8006AE2C");
extern s32 D_8006AE30_hinit asm("D_8006AE30");
extern s32 D_8006AE34_hinit asm("D_8006AE34");
extern s32 D_8006AE38_hinit asm("D_8006AE38");
extern s32 D_8006AE3C_hinit asm("D_8006AE3C");
extern s32 D_8006AE40_hinit asm("D_8006AE40");
extern s32 D_8006AE44_hinit asm("D_8006AE44");
extern void (*volatile D_8006AE48_hinit)() asm("D_8006AE48");
extern volatile s32 D_8006AE4C_hinit asm("D_8006AE4C");
extern u16 D_8006AE50_hinit[] asm("D_8006AE50");
extern s32 D_8006AE60_hinit asm("D_8006AE60");
extern u32 D_8006AE64_hinit asm("D_8006AE64");
extern u32 D_8006AE68_hinit asm("D_8006AE68");
extern s32 D_8006AE80_hinit[] asm("D_8006AE80");
extern s32 D_8006AD98_hinit asm("D_8006AD98");
extern u8 D_8006C56C_hinit[] asm("D_8006C56C");
extern volatile u16 D_8007E9C8_hinit[] asm("D_8007E9C8");
extern char D_8006283C_hinit[] asm("D_8006283C");
extern char D_8006284C_hinit[] asm("D_8006284C");
extern char D_8006285C_hinit[] asm("D_8006285C");
extern char D_80062870_hinit[] asm("D_80062870");
extern char D_80063B70_hinit[] asm("D_80063B70");
extern char D_80063B80_hinit[] asm("D_80063B80");
extern char D_80063B90_hinit[] asm("D_80063B90");
extern void _spu_Fw1ts_hinit(void) asm("_spu_Fw1ts");
extern void _spu_FsetDelayR_hinit(void) asm("_spu_FsetDelayR");
extern void _spu_FsetDelayW_hinit(void) asm("_spu_FsetDelayW");
extern void _spu_writeByIO_hinit(void *, s32) asm("_spu_writeByIO");
extern s32 _spu_t_hinit(s32, ...) asm("_spu_t");
extern s32 func_80043B28_hinit() asm("printfStub");
extern s32 WaitEvent_hinit(s32) asm("WaitEvent");
extern s32 _SpuIsInAllocateArea__hinit(s32) asm("_SpuIsInAllocateArea_");
s32 _spu_init(s32 mode) {
    u32 i;
    s32 j;

    *D_8006AE20_hinit |= 0xB0000;
    D_8006AE2C_hinit = 0;
    D_8006AE30_hinit = 0;
    D_8006AE28_hinit = 0;
    D_8006AE10_hinit->h180 = 0;
    D_8006AE10_hinit->h182 = 0;
    D_8006AE10_hinit->h1AA = 0;
    _spu_Fw1ts_hinit();
    D_8006AE10_hinit->h180 = 0;
    D_8006AE10_hinit->h182 = 0;
    i = 0;
    while (D_8006AE10_hinit->h1AE & 0x7FF) {
        if (++i > 0xF00) {
            func_80043B28_hinit(D_8006283C_hinit, D_8006284C_hinit);
            break;
        }
    }
    D_8006AE34_hinit = 2;
    D_8006AE38_hinit = 3;
    D_8006AE3C_hinit = 8;
    D_8006AE40_hinit = 7;
    D_8006AE10_hinit->h1AC = 4;
    D_8006AE10_hinit->h184 = 0;
    D_8006AE10_hinit->h186 = 0;
    D_8006AE10_hinit->h18C = 0xFFFF;
    D_8006AE10_hinit->h18E = 0xFFFF;
    D_8006AE10_hinit->h198 = 0;
    D_8006AE10_hinit->h19A = 0;
    for (j = 0; j < 10; j++) {
        D_8007E9C8_hinit[j] = 0;
    }
    if (mode == 0) {
        D_8006AE28_hinit = 0x200;
        D_8006AE10_hinit->h190 = 0;
        D_8006AE10_hinit->h192 = 0;
        D_8006AE10_hinit->h194 = 0;
        D_8006AE10_hinit->h196 = 0;
        D_8006AE10_hinit->h1B0 = 0;
        D_8006AE10_hinit->h1B2 = 0;
        D_8006AE10_hinit->h1B4 = 0;
        D_8006AE10_hinit->h1B6 = 0;
        _spu_writeByIO_hinit(D_8006AE50_hinit, 16);
        for (j = 0; j < 24; j++) {
            D_8006AE10_hinit->v[j][0] = 0;
            D_8006AE10_hinit->v[j][1] = 0;
            D_8006AE10_hinit->v[j][2] = 0x3FFF;
            D_8006AE10_hinit->v[j][3] = 0x200;
            D_8006AE10_hinit->v[j][4] = 0;
            D_8006AE10_hinit->v[j][5] = 0;
        }
        D_8006AE10_hinit->h188 = 0xFFFF;
        D_8006AE10_hinit->h18A = 0xFF;
        _spu_Fw1ts_hinit();
        _spu_Fw1ts_hinit();
        _spu_Fw1ts_hinit();
        _spu_Fw1ts_hinit();
        D_8006AE10_hinit->h18C = 0xFFFF;
        D_8006AE10_hinit->h18E = 0xFF;
        _spu_Fw1ts_hinit();
        _spu_Fw1ts_hinit();
        _spu_Fw1ts_hinit();
        _spu_Fw1ts_hinit();
    }
    D_8006AE44_hinit = 1;
    D_8006AE10_hinit->h1AA = 0xC000;
    D_8006AE48_hinit = 0;
    D_8006AE4C_hinit = 0;
    return 0;
}

typedef struct { u16 v[24][8]; u16 h180, h182, h184, h186, h188, h18A, h18C, h18E, h190, h192, h194, h196, h198, h19A, h19C, h19E, h1A0, h1A2, h1A4, h1A6, h1A8, h1AA, h1AC, h1AE, h1B0, h1B2, h1B4, h1B6, h1B8, h1BA; } Spu_h8BB4;
extern volatile Spu_h8BB4 *D_8006AE10_h8BB4 asm("D_8006AE10");
extern volatile u32 *D_8006AE14_h8BB4 asm("D_8006AE14");
extern volatile u32 *D_8006AE18_h8BB4 asm("D_8006AE18");
extern volatile u32 *D_8006AE1C_h8BB4 asm("D_8006AE1C");
extern volatile u32 *D_8006AE20_h8BB4 asm("D_8006AE20");
extern u16 D_8006AE28_h8BB4 asm("D_8006AE28");
extern s32 D_8006AE2C_h8BB4 asm("D_8006AE2C");
extern s32 D_8006AE30_h8BB4 asm("D_8006AE30");
extern s32 D_8006AE34_h8BB4 asm("D_8006AE34");
extern s32 D_8006AE38_h8BB4 asm("D_8006AE38");
extern s32 D_8006AE3C_h8BB4 asm("D_8006AE3C");
extern s32 D_8006AE40_h8BB4 asm("D_8006AE40");
extern s32 D_8006AE44_h8BB4 asm("D_8006AE44");
extern void (*D_8006AE48_h8BB4)() asm("D_8006AE48");
extern s32 D_8006AE4C_h8BB4 asm("D_8006AE4C");
extern u16 D_8006AE50_h8BB4[] asm("D_8006AE50");
extern s32 D_8006AE60_h8BB4 asm("D_8006AE60");
extern u32 D_8006AE64_h8BB4 asm("D_8006AE64");
extern u32 D_8006AE68_h8BB4 asm("D_8006AE68");
extern s32 D_8006AE80_h8BB4[] asm("D_8006AE80");
extern s32 D_8006AD98_h8BB4 asm("D_8006AD98");
extern u8 D_8006C56C_h8BB4[] asm("D_8006C56C");
extern u16 D_8007E9C8_h8BB4[] asm("D_8007E9C8");
extern char D_8006283C_h8BB4[] asm("D_8006283C");
extern char D_8006284C_h8BB4[] asm("D_8006284C");
extern char D_8006285C_h8BB4[] asm("D_8006285C");
extern char D_80062870_h8BB4[] asm("D_80062870");
extern char D_80063B70_h8BB4[] asm("D_80063B70");
extern char D_80063B80_h8BB4[] asm("D_80063B80");
extern char D_80063B90_h8BB4[] asm("D_80063B90");
extern void _spu_Fw1ts_h8BB4(void) asm("_spu_Fw1ts");
extern void _spu_FsetDelayR_h8BB4(void) asm("_spu_FsetDelayR");
extern void _spu_FsetDelayW_h8BB4(void) asm("_spu_FsetDelayW");
extern s32 _spu_t_h8BB4(s32, ...) asm("_spu_t");
extern s32 printfStub_h8BB4() asm("printfStub");
extern s32 WaitEvent_h8BB4(s32) asm("WaitEvent");
extern s32 _SpuIsInAllocateArea__h8BB4(s32) asm("_SpuIsInAllocateArea_");
void _spu_writeByIO(u16 *p0, u32 n) {
    u32 i;
    s32 j, k;
    u16 c;
    u16 *p = p0;
    u16 st = D_8006AE10_h8BB4->h1AE & 0x7FF;

    D_8006AE10_h8BB4->h1A6 = D_8006AE28_h8BB4;
    _spu_Fw1ts_h8BB4();
    while (n) {
        k = n > 64 ? 64 : n;
        for (j = 0; j < k; j += 2) {
            D_8006AE10_h8BB4->h1A8 = *p++;
        }
        c = D_8006AE10_h8BB4->h1AA;
        c &= ~0x30;
        c |= 0x10;
        D_8006AE10_h8BB4->h1AA = c;
        _spu_Fw1ts_h8BB4();
        i = 0;
        while (D_8006AE10_h8BB4->h1AE & 0x400) {
            if (++i > 0xF00) {
                printfStub_h8BB4(D_8006283C_h8BB4, D_8006285C_h8BB4);
                break;
            }
        }
        _spu_Fw1ts_h8BB4();
        _spu_Fw1ts_h8BB4();
        n -= k;
    }
    c = D_8006AE10_h8BB4->h1AA;
    c &= ~0x30;
    D_8006AE10_h8BB4->h1AA = c;
    i = 0;
    while ((D_8006AE10_h8BB4->h1AE & 0x7FF) != st) {
        if (++i > 0xF00) {
            printfStub_h8BB4(D_8006283C_h8BB4, D_80062870_h8BB4);
            break;
        }
    }
}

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
extern void _spu_FsetDelayR_h_Fr_(void) asm("_spu_FsetDelayR");
extern volatile u32 *D_8006AE14_h_Fr_ asm("D_8006AE14");
extern volatile u32 *D_8006AE18_h_Fr_ asm("D_8006AE18");
extern volatile u32 *D_8006AE1C_h_Fr_ asm("D_8006AE1C");
extern s32 D_8006AE60_h_Fr_ asm("D_8006AE60");
void _spu_Fr_(u32 a, u16 b, u32 n) {
    D_8006AE10_h_Fr_->h1A6 = b;
    _spu_Fw1ts_h_Fr_();
    D_8006AE10_h_Fr_->h1AA |= 0x30;
    _spu_Fw1ts_h_Fr_();
    _spu_FsetDelayR_h_Fr_();
    *D_8006AE14_h_Fr_ = a;
    *D_8006AE18_h_Fr_ = (n << 16) | 0x10;
    D_8006AE60_h_Fr_ = 1;
    *D_8006AE1C_h_Fr_ = 0x01000200;
}

typedef struct { u16 v[24][8]; u16 h180, h182, h184, h186, h188, h18A, h18C, h18E, h190, h192, h194, h196, h198, h19A, h19C, h19E, h1A0, h1A2, h1A4, h1A6, h1A8, h1AA, h1AC, h1AE, h1B0, h1B2, h1B4, h1B6, h1B8, h1BA; } Spu_hpu_t;
extern volatile Spu_hpu_t *D_8006AE10_hpu_t asm("D_8006AE10");
extern volatile u32 *D_8006AE14_hpu_t asm("D_8006AE14");
extern volatile u32 *D_8006AE18_hpu_t asm("D_8006AE18");
extern volatile u32 *D_8006AE1C_hpu_t asm("D_8006AE1C");
extern volatile u32 *D_8006AE20_hpu_t asm("D_8006AE20");
extern u16 D_8006AE28_hpu_t asm("D_8006AE28");
extern s32 D_8006AE2C_hpu_t asm("D_8006AE2C");
extern s32 D_8006AE30_hpu_t asm("D_8006AE30");
extern s32 D_8006AE34_hpu_t asm("D_8006AE34");
extern s32 D_8006AE38_hpu_t asm("D_8006AE38");
extern s32 D_8006AE3C_hpu_t asm("D_8006AE3C");
extern s32 D_8006AE40_hpu_t asm("D_8006AE40");
extern s32 D_8006AE44_hpu_t asm("D_8006AE44");
extern void (*D_8006AE48_hpu_t)() asm("D_8006AE48");
extern s32 D_8006AE4C_hpu_t asm("D_8006AE4C");
extern u16 D_8006AE50_hpu_t[] asm("D_8006AE50");
extern s32 D_8006AE60_hpu_t asm("D_8006AE60");
extern u32 D_8006AE64_hpu_t asm("D_8006AE64");
extern u32 D_8006AE68_hpu_t asm("D_8006AE68");
extern s32 D_8006AE80_hpu_t[] asm("D_8006AE80");
extern s32 D_8006AD98_hpu_t asm("D_8006AD98");
extern u8 D_8006C56C_hpu_t[] asm("D_8006C56C");
extern u16 D_8007E9C8_hpu_t[] asm("D_8007E9C8");
extern char D_8006283C_hpu_t[] asm("D_8006283C");
extern char D_8006284C_hpu_t[] asm("D_8006284C");
extern char D_8006285C_hpu_t[] asm("D_8006285C");
extern char D_80062870_hpu_t[] asm("D_80062870");
extern char D_80063B70_hpu_t[] asm("D_80063B70");
extern char D_80063B80_hpu_t[] asm("D_80063B80");
extern char D_80063B90_hpu_t[] asm("D_80063B90");
extern void _spu_Fw1ts_hpu_t(void) asm("_spu_Fw1ts");
extern void _spu_FsetDelayR_hpu_t(void) asm("_spu_FsetDelayR");
extern void _spu_FsetDelayW_hpu_t(void) asm("_spu_FsetDelayW");
extern void _spu_writeByIO_hpu_t(void *, s32) asm("_spu_writeByIO");
extern s32 func_80043B28_hpu_t() asm("printfStub");
extern s32 WaitEvent_hpu_t(s32) asm("WaitEvent");
extern s32 _SpuIsInAllocateArea__hpu_t(s32) asm("_SpuIsInAllocateArea_");
s32 _spu_t(s32 mode, ...) {
    u32 i;
    u16 ck;
    u32 sz;
    u32 c;
    char *ap = (char *)&mode + 4;
    u32 a;

    switch (mode) {
    case 2:
        a = (ap += 4, *(u32 *)(ap - 4));
        D_8006AE28_hpu_t = a >> D_8006AE38_hpu_t;
        D_8006AE10_hpu_t->h1A6 = D_8006AE28_hpu_t;
        break;
    case 1:
        D_8006AE60_hpu_t = 0;
        i = 0;
        while (D_8006AE10_hpu_t->h1A6 != D_8006AE28_hpu_t) {
            if (++i > 0xF00) {
                return -2;
            }
        }
        D_8006AE10_hpu_t->h1AA = (D_8006AE10_hpu_t->h1AA & ~0x30) | 0x20;
        break;
    case 0:
        D_8006AE60_hpu_t = 1;
        i = 0;
        while (D_8006AE10_hpu_t->h1A6 != D_8006AE28_hpu_t) {
            if (++i > 0xF00) {
                return -2;
            }
        }
        D_8006AE10_hpu_t->h1AA |= 0x30;
        break;
    case 3:
        ck = D_8006AE60_hpu_t == 1 ? 0x30 : 0x20;
        i = 0;
        while ((D_8006AE10_hpu_t->h1AA & 0x30) != (u16)ck) {
            if (++i > 0xF00) {
                return -2;
            }
        }
        if (D_8006AE60_hpu_t == 1) {
            _spu_FsetDelayR_hpu_t();
        } else {
            _spu_FsetDelayW_hpu_t();
        }
        a = (ap += 4, *(u32 *)(ap - 4));
        D_8006AE64_hpu_t = a;
        a = (ap += 4, *(u32 *)(ap - 4));
        D_8006AE68_hpu_t = (a >> 6) + ((a & 0x3F) ? 1 : 0);
        *D_8006AE14_hpu_t = D_8006AE64_hpu_t;
        *D_8006AE18_hpu_t = (D_8006AE68_hpu_t << 16) | 0x10;
        c = 0x01000201;
        if (D_8006AE60_hpu_t == 1) {
            c = 0x01000200;
        }
        *D_8006AE1C_hpu_t = c;
        break;
    }
    return 0;
}

extern s32 D_8006AE2C_w asm("D_8006AE2C");
extern u16 D_8006AE28_w asm("D_8006AE28");
extern s32 D_8006AE38;
void _spu_t_w(s32, ...) asm("_spu_t");
void _spu_writeByIO_w(void *, s32) asm("_spu_writeByIO");
s32 _spu_Fw(void *addr, s32 size) {
    if (D_8006AE2C_w == 0) {
        _spu_t_w(2, D_8006AE28_w << D_8006AE38);
        _spu_t_w(1);
        _spu_t_w(3, addr, size);
    } else {
        _spu_writeByIO_w(addr, size);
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

typedef struct { u16 v[24][8]; u16 h180, h182, h184, h186, h188, h18A, h18C, h18E, h190, h192, h194, h196, h198, h19A, h19C, h19E, h1A0, h1A2, h1A4, h1A6, h1A8, h1AA, h1AC, h1AE, h1B0, h1B2, h1B4, h1B6, h1B8, h1BA; } Spu_hRXXa;
extern volatile Spu_hRXXa *D_8006AE10_hRXXa asm("D_8006AE10");
extern volatile u32 *D_8006AE14_hRXXa asm("D_8006AE14");
extern volatile u32 *D_8006AE18_hRXXa asm("D_8006AE18");
extern volatile u32 *D_8006AE1C_hRXXa asm("D_8006AE1C");
extern volatile u32 *D_8006AE20_hRXXa asm("D_8006AE20");
extern u16 D_8006AE28_hRXXa asm("D_8006AE28");
extern s32 D_8006AE2C_hRXXa asm("D_8006AE2C");
extern s32 D_8006AE30_hRXXa asm("D_8006AE30");
extern s32 D_8006AE34_hRXXa asm("D_8006AE34");
extern s32 D_8006AE38_hRXXa asm("D_8006AE38");
extern s32 D_8006AE3C_hRXXa asm("D_8006AE3C");
extern s32 D_8006AE40_hRXXa asm("D_8006AE40");
extern s32 D_8006AE44_hRXXa asm("D_8006AE44");
extern void (*D_8006AE48_hRXXa)() asm("D_8006AE48");
extern s32 D_8006AE4C_hRXXa asm("D_8006AE4C");
extern u16 D_8006AE50_hRXXa[] asm("D_8006AE50");
extern s32 D_8006AE60_hRXXa asm("D_8006AE60");
extern u32 D_8006AE64_hRXXa asm("D_8006AE64");
extern u32 D_8006AE68_hRXXa asm("D_8006AE68");
extern s32 D_8006AE80_hRXXa[] asm("D_8006AE80");
extern s32 D_8006AD98_hRXXa asm("D_8006AD98");
extern u8 D_8006C56C_hRXXa[] asm("D_8006C56C");
extern u16 D_8007E9C8_hRXXa[] asm("D_8007E9C8");
extern char D_8006283C_hRXXa[] asm("D_8006283C");
extern char D_8006284C_hRXXa[] asm("D_8006284C");
extern char D_8006285C_hRXXa[] asm("D_8006285C");
extern char D_80062870_hRXXa[] asm("D_80062870");
extern char D_80063B70_hRXXa[] asm("D_80063B70");
extern char D_80063B80_hRXXa[] asm("D_80063B80");
extern char D_80063B90_hRXXa[] asm("D_80063B90");
extern void _spu_Fw1ts_hRXXa(void) asm("_spu_Fw1ts");
extern void _spu_FsetDelayR_hRXXa(void) asm("_spu_FsetDelayR");
extern void _spu_FsetDelayW_hRXXa(void) asm("_spu_FsetDelayW");
extern void _spu_writeByIO_hRXXa(void *, s32) asm("_spu_writeByIO");
extern s32 _spu_t_hRXXa(s32, ...) asm("_spu_t");
extern s32 func_80043B28_hRXXa() asm("printfStub");
extern s32 WaitEvent_hRXXa(s32) asm("WaitEvent");
extern s32 _SpuIsInAllocateArea__hRXXa(s32) asm("_SpuIsInAllocateArea_");
s32 _spu_FsetRXXa(s32 reg, u32 val) {
    u32 s; u16 v;

    if (D_8006AE34_hRXXa) {
        if (val % (u32)D_8006AE3C_hRXXa) {
            val += D_8006AE3C_hRXXa;
            val &= ~D_8006AE40_hRXXa;
        }
    }
    v = s = val >> D_8006AE38_hRXXa;
    switch (reg) {
    case -1:
        return v;
    case -2:
        return val;
    default:
        ((volatile u16 *)D_8006AE10_hRXXa)[reg] = s;
        return val;
    }
}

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
void _spu_FsetDelayW(void) {
    *D_8006AE24 = (*D_8006AE24 & 0xF0FFFFFF) | 0x20000000;
}

void _spu_FsetDelayR(void) {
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
