#include "common.h"

extern s32 (*D_80063F80_r)(u8 *) asm("D_80063F80");
extern s32 D_80063F38;
void _padExchangeData_r(u8 *, s32) asm("_padExchangeData");
void _padStepSelect(u8 *p) {
    s32 r = D_80063F80_r(p);
    u8 *q = *(u8 **)(p + 0x3C);
    D_80063F38 = r;
    *q = 0;
    _padExchangeData_r(p, -2);
}

typedef struct { u8 p[0xC]; s32 wC; u8 p1[0x27]; u8 b37; } Pd_h5C6C;
typedef void (*F_63F98_h5C6C)(void);
typedef void (*F_63F94_h5C6C)(void);
typedef void (*F_63F80_h5C6C)(s32);
extern s32 _padSioChan_h5C6C asm("_padSioChan");
extern s32 D_80063FB8_h5C6C asm("D_80063FB8");
extern s32 D_80063FA4_h5C6C asm("D_80063FA4");
extern F_63F98_h5C6C D_80063F98_h5C6C asm("D_80063F98");
extern F_63F94_h5C6C D_80063F94_h5C6C asm("D_80063F94");
extern s32 D_80063F38_h5C6C asm("D_80063F38");
extern F_63F80_h5C6C D_80063F80_h5C6C asm("D_80063F80");
extern s32 _padExchangeHead_h5C6C(Pd_h5C6C *, s32) asm("_padExchangeHead");
s32 _padStepCommand(Pd_h5C6C *p) {
    if (_padSioChan_h5C6C == D_80063FB8_h5C6C && D_80063FA4_h5C6C != 0) {
        D_80063F98_h5C6C();
        D_80063F94_h5C6C();
    }
    if (D_80063F38_h5C6C != 0) {
        D_80063F80_h5C6C(p->wC);
        D_80063F80_h5C6C(p->wC + 0xF0);
    }
    if (*(volatile u8 *)&p->b37 != 0) {
        return _padExchangeHead_h5C6C(p, p->b37);
    }
    return _padExchangeHead_h5C6C(p, 0x42);
}

extern s32 D_80063F38;
extern void (*D_80063F80_d)(u8 *) asm("D_80063F80");
extern s32 D_80063FB4_d asm("D_80063FB4");
extern s32 D_80063F30_d asm("D_80063F30");
s32 _padExchangeHead_d(u8 *, s32) asm("_padExchangeHead");
s32 _padStepId(u8 *p) {
    s32 r;
    s32 t;
    if (D_80063F38 != 0) {
        D_80063F80_d(*(u8 **)(p + 0xC) + 0x1E0);
        D_80063F80_d(*(u8 **)(p + 0xC) + 0x2D0);
    }
    r = _padExchangeHead_d(p, p[0x37] == 0 ? D_80063FB4_d : 0);
    if (r < 0) {
        return r;
    }
    t = (r & 0xF) * 2;
    D_80063F30_d = t;
    if (t == 0) {
        D_80063F30_d = 0x20;
    }
    return 0;
}

typedef struct { u8 p[0x37]; u8 b37; s32 w38; u8 *w3C; } Pd_h5DF0;
extern s32 D_80063FB4_h5DF0 asm("D_80063FB4");
extern s32 D_80063F3C_h5DF0 asm("D_80063F3C");
extern void (*D_80063F74_h5DF0)(Pd_h5DF0 *) asm("D_80063F74");
extern s32 (*D_80063F70_h5DF0)(Pd_h5DF0 *, s32) asm("D_80063F70");
extern s32 _padExchangeHead_h5DF0(Pd_h5DF0 *, s32) asm("_padExchangeHead");
s32 _padStepReady(Pd_h5DF0 *p) {
    s32 r;
    D_80063F3C_h5DF0 = D_80063FB4_h5DF0 != 0 && *p->w3C >> 4 == 8 && p->b37 == 0;
    if (D_80063F3C_h5DF0 == 0) {
        D_80063F74_h5DF0(p);
    }
    r = _padExchangeHead_h5DF0(p, D_80063F70_h5DF0(p, D_80063F3C_h5DF0) & 0xFF);
    return r == 0x5A || r == 0 || r < 0 ? r : -4;
}

typedef struct { u8 b0, m, n, len, b4; } Act_h5EB4;
typedef struct { u8 len; u8 *ptr; } Aln_h5EB4;
typedef struct Pd_h5EB4 { u16 *w0; Act_h5EB4 *w4; u8 *w8; struct Pd_h5EB4 *wC; u8 p10[0x27]; u8 b37; s32 w38; u8 *w3C; u8 *w40; volatile u8 b44; u8 b45, b46, b47, b48, b49, b4A[6]; u8 b50; u8 p51[0x12]; u8 b63[0x80]; u8 bE3, bE4, bE5; u16 hE6; u8 bE8, bE9, bEA, bEB; u16 hEC, hEE; } Pd_h5EB4;
typedef struct { volatile u8 b0, b1, b2, b3; volatile u16 h4, h6, h8, hA, hC, hE; } Sio_h5EB4;
typedef struct { volatile s32 s, m; } Irq_h5EB4;
extern Sio_h5EB4 *padSioRegs_h5EB4 asm("padSioRegs");
extern Irq_h5EB4 *D_80063FC8_h5EB4 asm("D_80063FC8");
extern s32 D_80063FAC_h5EB4 asm("D_80063FAC");
extern s32 _padSioChan_h5EB4 asm("_padSioChan");
extern s32 D_80063FC0_h5EB4[] asm("D_80063FC0");
extern Pd_h5EB4 *D_80063F9C_h5EB4 asm("D_80063F9C");
extern s32 D_80063F30_h5EB4 asm("D_80063F30");
extern Sio_h5EB4 *D_80063F34_h5EB4 asm("D_80063F34");
extern s32 D_80063F3C_h5EB4 asm("D_80063F3C");
extern u32 D_8006EA60_h5EB4 asm("D_8006EA60");
extern u32 D_8006EA64_h5EB4 asm("D_8006EA64");
extern u8 *D_8006E7C0_h5EB4 asm("D_8006E7C0");
extern s32 (*D_80063F68_h5EB4)(s32) asm("D_80063F68");
extern void (*_padFuncClrInfo_h5EB4)(Pd_h5EB4 *) asm("_padFuncClrInfo");
extern s32 (*D_80063F70_h5EB4)(Pd_h5EB4 *, s32) asm("D_80063F70");
extern void (*D_80063F74_h5EB4)(Pd_h5EB4 *) asm("D_80063F74");
extern void (*D_80063F88_h5EB4)(Pd_h5EB4 *) asm("D_80063F88");
extern void (*D_80063F8C_h5EB4)(Pd_h5EB4 *) asm("D_80063F8C");
extern s32 _padGetActSize_h5EB4(Pd_h5EB4 *) asm("_padGetActSize");
extern void _padLoadActInfo_h5EB4(Pd_h5EB4 *, void *) asm("_padLoadActInfo");
extern void setRC2wait_h5EB4(s32) asm("setRC2wait");
extern s32 chkRC2wait_h5EB4(void) asm("chkRC2wait");
extern s32 _padWaitAck_h5EB4(void) asm("_padWaitAck");
extern void _padWaitRXready_h5EB4(void) asm("_padWaitRXready");
extern s32 _padExchangeHead_h5EB4(Pd_h5EB4 *, s32) asm("_padExchangeHead");
extern s32 _padExchangeData_h5EB4(Pd_h5EB4 *, s32) asm("_padExchangeData");
s32 _padStepData(Pd_h5EB4 *p) {
    s32 i, m, r, n;
    Pd_h5EB4 *q;

    if (D_80063F3C_h5EB4) {
        D_80063F74_h5EB4(p);
    }
    m = D_80063F3C_h5EB4;
    if (m) {
        for (i = -1; i < 4; i++) {
            if (--D_80063F30_h5EB4 <= 0) {
                break;
            }
            if (i >= 0) {
                D_80063F74_h5EB4(p->wC + i);
            }
            r = _padExchangeHead_h5EB4(p, D_80063F70_h5EB4(p, 1) & 0xFF);
            if (r < 0) {
                return r;
            }
            setRC2wait_h5EB4(0x3C);
            if (_padWaitAck_h5EB4() == 0) {
                return -3;
            }
        }
    }
    n = _padSioChan_h5EB4 == 0;
    q = 0;
    while (D_80063F30_h5EB4 >= 2 && D_80063FC0_h5EB4[n] >= 0) {
        if (D_80063FC0_h5EB4[n] > 0) {
            q = D_80063F9C_h5EB4[n].wC + D_80063FC0_h5EB4[n] - 1;
            D_80063F88_h5EB4(q);
        }
        switch (D_80063FC0_h5EB4[n]) {
        case 4:
            D_80063FC0_h5EB4[n] = 3;
            break;
        case 3:
            D_80063F88_h5EB4(q - 1);
            D_80063FC0_h5EB4[n] = 1;
            break;
        case 0:
        case 1:
            q = &D_80063F9C_h5EB4[n];
            D_80063F88_h5EB4(q);
            D_80063F8C_h5EB4(q);
            D_80063FC0_h5EB4[n] = -1;
            break;
        }
        r = _padExchangeData_h5EB4(p, D_80063F70_h5EB4(p, m) & 0xFF);
        if (r < 0) {
            return r;
        }
        setRC2wait_h5EB4(0x3C);
        if (_padWaitAck_h5EB4() == 0) {
            return -3;
        }
        D_80063F30_h5EB4--;
    }
    while (--D_80063F30_h5EB4 > 0) {
        r = _padExchangeData_h5EB4(p, D_80063F70_h5EB4(p, m) & 0xFF);
        if (r < 0) {
            return r;
        }
        if (D_80063F34_h5EB4->hE != 0x22) {
            setRC2wait_h5EB4(0x3C);
            if (_padWaitAck_h5EB4() == 0) {
                return -3;
            }
        }
    }
    _padWaitRXready_h5EB4();
    p->w3C[p->b44++] = D_80063F34_h5EB4->b0;
    D_80063F68_h5EB4(0);
    return 0;
}
__asm__(".word 0, 0, 0");
