#include "common.h"

extern s32 D_80063FBC_heCom asm("D_80063FBC");
extern s32 D_80063FB8_heCom asm("D_80063FB8");
extern s32 D_80063FA0_heCom asm("D_80063FA0");
extern s32 D_8006E7E0_heCom[] asm("D_8006E7E0");
extern void (*_padFuncClrInfo_heCom)(u8 *) asm("_padFuncClrInfo");
extern u8 *D_80063F9C_heCom asm("D_80063F9C");
s32 PadEnableCom(s32 m) {
    s32 old = (D_80063FBC_heCom << 1) | (D_80063FB8_heCom == 0);
    if (old == m) {
        return old;
    }
    {
        D_80063FA0_heCom = 0;
        if (m & 1) {
            D_80063FB8_heCom = 0;
            if (D_8006E7E0_heCom[0] >= 0x96) {
                _padFuncClrInfo_heCom(D_80063F9C_heCom);
            }
            D_8006E7E0_heCom[0] = 0;
        } else {
            D_80063FB8_heCom = 1;
        }
        if (m & 2) {
            D_80063FBC_heCom = 1;
            if (D_8006E7E0_heCom[1] >= 0x96) {
                _padFuncClrInfo_heCom(D_80063F9C_heCom + 0xF0);
            }
            D_8006E7E0_heCom[1] = 0;
        } else {
            D_80063FBC_heCom = 0;
        }
        D_80063FA0_heCom = 1;
    }
    return old;
}

typedef struct {
    s32 unk0;
    void (*unk4)();
    void (*unk8)();
    s32 unkC;
} PadIntRP_v;
extern PadIntRP_v D_8006E7D0_v asm("D_8006E7D0");
void _padVblankCheck_v() asm("_padVblankCheck");
void _padVblank_v() asm("_padVblank");
void _padSetVsyncParam(void) {
    D_8006E7D0_v.unk4 = _padVblank_v;
    D_8006E7D0_v.unk8 = _padVblankCheck_v;
    D_8006E7D0_v.unk0 = 0;
    D_8006E7D0_v.unkC = 0;
}

s32 _padVblankCheck_b0(void);

extern volatile u32 *D_80063FC8_p asm("D_80063FC8");
extern void (*D_80063F90_p)(void) asm("D_80063F90");
s32 _padVblankCheck(void) {
    volatile u32 *r = D_80063FC8_p;
    if (!(r[1] & 1)) {
        return 0;
    }
    if (!(r[0] & 1)) {
        return 0;
    }
    if (D_80063F90_p != 0) {
        D_80063F90_p();
    }
    return 1;
}

typedef struct { u8 p[0xA]; volatile u16 hA, hC, hE; } Sio_h6400;
typedef void (*Fp_h6400)(s32);
typedef struct { u8 b[0xF0]; } Pd_h6400;
extern volatile Sio_h6400 *padSioRegs_h6400 asm("padSioRegs");
extern s32 D_80063FB8_h6400 asm("D_80063FB8");
extern s32 D_80063FD0_h6400 asm("D_80063FD0");
extern s32 D_8006E7E0_h6400 asm("D_8006E7E0");
extern s32 D_8006E7E4_h6400 asm("D_8006E7E4");
extern s32 D_80063FBC_h6400 asm("D_80063FBC");
extern s32 D_80063FA0_h6400 asm("D_80063FA0");
extern Pd_h6400 *D_80063F9C_h6400 asm("D_80063F9C");
extern s32 D_80063FAC_h6400 asm("D_80063FAC");
extern s32 _padSioChan_h6400 asm("_padSioChan");
extern s32 _padInitSioMode_h6400(Pd_h6400 *) asm("_padInitSioMode");
extern Fp_h6400 D_80063F68_h6400 asm("D_80063F68");
extern s32 D_80063FB0_h6400 asm("D_80063FB0");
extern void _padRunStep_h6400(Pd_h6400 *) asm("_padRunStep");
s32 _padVblank(void) {
    if (padSioRegs_h6400->hA & 2) {
        padSioRegs_h6400->hA = 0;
    } else {
        D_80063FD0_h6400 = 1;
        if (D_80063FB8_h6400 != 0) {
            s32 *p = &D_8006E7E0_h6400;

            if (*p < 0x96) {
                (*p)++;
            }
        }
        if (D_80063FBC_h6400 == 0) {
            s32 *p = &D_8006E7E4_h6400;

            if (*p < 0x96) {
                (*p)++;
            }
        }
        if (D_80063FA0_h6400 != 0 && D_80063FB8_h6400 <= D_80063FBC_h6400) {
            D_80063FAC_h6400 = 0;
            _padSioChan_h6400 = D_80063FB8_h6400;
            if (_padInitSioMode_h6400(&D_80063F9C_h6400[D_80063FB8_h6400]) == 0) {
                D_80063F68_h6400(0xFFFF);
            }
            D_80063FB0_h6400 = 0;
            while (_padSioChan_h6400 <= D_80063FBC_h6400) {
                _padRunStep_h6400(&D_80063F9C_h6400[_padSioChan_h6400]);
            }
            padSioRegs_h6400->hE = 0x88;
        }
    }
    return 0;
}

extern s32 D_80063FD0;
s32 _padChkVsync(void) {
    s32 old = D_80063FD0;
    D_80063FD0 = 0;
    return old;
}

typedef struct { s32 a, b; } Two_h65A4;
extern s32 D_80063FA0_h65A4 asm("D_80063FA0");
extern s32 EnterCriticalSection_h65A4(void) asm("EnterCriticalSection");
extern s32 ExitCriticalSection_h65A4(void) asm("ExitCriticalSection");
extern s32 SysDeqIntRP_h65A4(s32, void *) asm("SysDeqIntRP");
extern s32 SysEnqIntRP_h65A4(s32, void *) asm("SysEnqIntRP");
extern s32 ChangeClearRCnt_h65A4(s32, s32) asm("ChangeClearRCnt");
extern s32 D_8006E7D0_h65A4[] asm("D_8006E7D0");
extern volatile s32 *D_80063FC8_h65A4 asm("D_80063FC8");
extern Two_h65A4 D_8006E7E0_h65A4 asm("D_8006E7E0");
extern void (*_padFuncClrInfo_h65A4)(u8 *) asm("_padFuncClrInfo");
extern u8 *D_80063F9C_h65A4 asm("D_80063F9C");
void _padStartCom(void) {
    volatile s32 *r;
    D_80063FA0_h65A4 = 0;
    EnterCriticalSection_h65A4();
    SysDeqIntRP_h65A4(2, D_8006E7D0_h65A4);
    SysEnqIntRP_h65A4(2, D_8006E7D0_h65A4);
    r = D_80063FC8_h65A4;
    r[0] = ~1;
    r[1] |= 1;
    ChangeClearRCnt_h65A4(3, 0);
    ExitCriticalSection_h65A4();
    _padFuncClrInfo_h65A4(D_80063F9C_h65A4);
    _padFuncClrInfo_h65A4(D_80063F9C_h65A4 + 0xF0);
    D_8006E7E0_h65A4.a = D_8006E7E0_h65A4.b = 0;
    D_80063FA0_h65A4 = 1;
}

extern u8 D_8006E7D0[];
s32 EnterCriticalSection_p(void) asm("EnterCriticalSection");
s32 ExitCriticalSection_p(void) asm("ExitCriticalSection");
s32 ChangeClearRCnt_p(s32, s32) asm("ChangeClearRCnt");
s32 SysDeqIntRP_p(s32, void *) asm("SysDeqIntRP");
void _padStopCom(void) {
    EnterCriticalSection_p();
    ChangeClearRCnt_p(3, 1);
    SysDeqIntRP_p(2, D_8006E7D0);
    ExitCriticalSection_p();
}

typedef struct { u8 b0, m, n, len, b4; } Act_hMode;
typedef struct { u8 len; u8 *ptr; } Aln_hMode;
typedef struct Pd_hMode { u16 *w0; Act_hMode *w4; u8 *w8; struct Pd_hMode *wC; u8 p10[0x27]; u8 b37; s32 w38; volatile u8 *w3C; u8 *w40; volatile u8 b44, b45; u8 b46, b47, b48, b49, b4A[6]; u8 b50; u8 p51[0x12]; u8 b63[0x80]; u8 bE3, bE4, bE5; u16 hE6; u8 bE8, bE9, bEA, bEB; u16 hEC, hEE; } Pd_hMode;
typedef struct { volatile u8 b0, b1, b2, b3; volatile u16 h4, h6, h8, hA, hC, hE; } Sio_hMode;
typedef struct { volatile s32 s, m; } Irq_hMode;
extern Sio_hMode *padSioRegs_hMode asm("padSioRegs");
extern Irq_hMode *D_80063FC8_hMode asm("D_80063FC8");
extern s32 D_80063FAC_hMode asm("D_80063FAC");
extern s32 _padSioChan_hMode asm("_padSioChan");
extern s32 D_80063FC0_hMode[] asm("D_80063FC0");
extern Pd_hMode *D_80063F9C_hMode asm("D_80063F9C");
extern s32 D_80063F30_hMode asm("D_80063F30");
extern Sio_hMode *D_80063F34_hMode asm("D_80063F34");
extern s32 D_80063F3C_hMode asm("D_80063F3C");
extern u32 D_8006EA60_hMode asm("D_8006EA60");
extern u32 D_8006EA64_hMode asm("D_8006EA64");
extern u8 *D_8006E7C0_hMode asm("D_8006E7C0");
extern s32 (*D_80063F68_hMode)(s32) asm("D_80063F68");
extern void (*_padFuncClrInfo_hMode)(Pd_hMode *) asm("_padFuncClrInfo");
extern s32 (*D_80063F70_hMode)(Pd_hMode *, s32) asm("D_80063F70");
extern void (*D_80063F74_hMode)(Pd_hMode *) asm("D_80063F74");
extern void (*D_80063F88_hMode)(Pd_hMode *) asm("D_80063F88");
extern void (*D_80063F8C_hMode)(Pd_hMode *) asm("D_80063F8C");
extern s32 _padGetActSize_hMode(Pd_hMode *) asm("_padGetActSize");
extern void _padLoadActInfo_hMode(Pd_hMode *, void *) asm("_padLoadActInfo");
extern void setRC2wait_hMode(s32) asm("setRC2wait");
extern s32 chkRC2wait_hMode(void) asm("chkRC2wait");
extern s32 _padWaitAck_hMode(void) asm("_padWaitAck");
extern void _padWaitRXready_hMode(void) asm("_padWaitRXready");
extern s32 _padExchangeHead_hMode(Pd_hMode *, s32) asm("_padExchangeHead");
extern s32 _padExchangeData_hMode(Pd_hMode *, s32) asm("_padExchangeData");
s32 _padInitSioMode(Pd_hMode *p) {
    volatile u8 *q;
    s32 t;

    padSioRegs_hMode->hA = 0x40;
    padSioRegs_hMode->hA = 0;
    padSioRegs_hMode->h8 = 0xD;
    padSioRegs_hMode->hE = 0x88;
    setRC2wait_hMode(p->bE8 == 8 ? 0x50 : 0x91);
    padSioRegs_hMode->hA = _padSioChan_hMode ? 0x3003 : 0x1003;
    if (D_80063FC0_hMode[_padSioChan_hMode] >= 0) {
        while (D_80063FC0_hMode[_padSioChan_hMode] > 0) {
            D_80063FC0_hMode[_padSioChan_hMode]--;
            D_80063F88_hMode(p->wC + D_80063FC0_hMode[_padSioChan_hMode]);
        }
        if (D_80063FC0_hMode[_padSioChan_hMode] == 0) {
            D_80063FC0_hMode[_padSioChan_hMode] = -1;
            D_80063F88_hMode(p);
            D_80063F8C_hMode(p);
        }
    }
    if (padSioRegs_hMode->h4 & 0x200) {
        padSioRegs_hMode->hA |= 0x10;
        if (padSioRegs_hMode->h4 & 0x200) {
            while (!chkRC2wait_hMode()) {
            }
            padSioRegs_hMode->b0 = 1;
            setRC2wait_hMode(0x7D0);
            if (_padWaitAck_hMode() == 0) {
                return 0;
            }
            _padWaitRXready_hMode();
            t = padSioRegs_hMode->b0;
            setRC2wait_hMode(0x1AE);
            while (!(D_80063FC8_hMode->s & 0x80)) {
                if (chkRC2wait_hMode()) {
                    return 0;
                }
            }
            padSioRegs_hMode->b0 = 0x42;
            setRC2wait_hMode(0x3C);
            if (_padWaitAck_hMode() == 0) {
                return 0;
            }
            _padWaitRXready_hMode();
            t = padSioRegs_hMode->b0;
            setRC2wait_hMode(0x1AE);
            while (!(D_80063FC8_hMode->s & 0x80)) {
                if (chkRC2wait_hMode()) {
                    return 0;
                }
            }
            padSioRegs_hMode->b0 = 1;
            setRC2wait_hMode(0x3C);
            if (_padWaitAck_hMode() == 0) {
                return 0;
            }
            _padWaitRXready_hMode();
            t = padSioRegs_hMode->b0;
            return 0;
        }
        D_80063FC8_hMode->s = ~0x80;
    }
    if (p->b50 != 0 && p->b37 != 0) {
        return 0;
    }
    return 1;
}

typedef struct { u8 p[0x3C]; u8 *w3C; } Pd_h69E8;
extern s32 D_80063FAC_h69E8 asm("D_80063FAC");
extern s32 (*D_80063F40_h69E8[])(Pd_h69E8 *) asm("D_80063F40");
extern void setRC2wait_h69E8(s32) asm("setRC2wait");
extern s32 _padWaitAck_h69E8(void) asm("_padWaitAck");
extern void (*D_80063F68_h69E8)(s32) asm("D_80063F68");
void _padRunStep(Pd_h69E8 *p) {
    s32 r = D_80063F40_h69E8[D_80063FAC_h69E8++](p);
    if (r >= 0) {
        if (D_80063FAC_h69E8 != 0) {
            if (D_80063FAC_h69E8 != 3 || *p->w3C != 0x80) {
                setRC2wait_h69E8(0x3C);
                if (_padWaitAck_h69E8() == 0) {
                    D_80063F68_h69E8(-3);
                }
            }
        }
        if (D_80063FAC_h69E8 >= 5) {
            D_80063FAC_h69E8--;
        }
    } else {
        D_80063F68_h69E8(r);
    }
}

typedef struct { u8 b0, m, n, len, b4; } Act_h6AD8;
typedef struct { u8 len; u8 *ptr; } Aln_h6AD8;
typedef struct Pd_h6AD8 { u16 *w0; Act_h6AD8 *w4; u8 *w8; struct Pd_h6AD8 *wC; u8 p10[0x27]; u8 b37; s32 w38; u8 *w3C; u8 *w40; u8 b44; u8 b45, b46, b47, b48, b49, b4A[6]; u8 b50; u8 p51[0x12]; u8 b63[0x80]; u8 bE3, bE4, bE5; u16 hE6; u8 bE8, bE9, bEA, bEB; u16 hEC, hEE; } Pd_h6AD8;
typedef struct { volatile u8 b0, b1, b2, b3; volatile u16 h4, h6, h8, hA, hC, hE; } Sio_h6AD8;
typedef struct { volatile s32 s, m; } Irq_h6AD8;
extern Sio_h6AD8 *padSioRegs_h6AD8 asm("padSioRegs");
extern Irq_h6AD8 *D_80063FC8_h6AD8 asm("D_80063FC8");
extern s32 D_80063FAC_h6AD8 asm("D_80063FAC");
extern s32 _padSioChan_h6AD8 asm("_padSioChan");
extern s32 D_80063FC0_h6AD8[] asm("D_80063FC0");
extern Pd_h6AD8 *D_80063F9C_h6AD8 asm("D_80063F9C");
extern s32 D_80063F30_h6AD8 asm("D_80063F30");
extern Sio_h6AD8 *D_80063F34_h6AD8 asm("D_80063F34");
extern s32 D_80063F3C_h6AD8 asm("D_80063F3C");
extern u32 D_8006EA60_h6AD8 asm("D_8006EA60");
extern u32 D_8006EA64_h6AD8 asm("D_8006EA64");
extern u8 *D_8006E7C0_h6AD8 asm("D_8006E7C0");
extern s32 (*D_80063F68_h6AD8)(s32) asm("D_80063F68");
extern void (*_padFuncClrInfo_h6AD8)(Pd_h6AD8 *) asm("_padFuncClrInfo");
extern s32 (*D_80063F70_h6AD8)(Pd_h6AD8 *, s32) asm("D_80063F70");
extern void (*D_80063F74_h6AD8)(Pd_h6AD8 *) asm("D_80063F74");
extern void (*D_80063F88_h6AD8)(Pd_h6AD8 *) asm("D_80063F88");
extern void (*D_80063F8C_h6AD8)(Pd_h6AD8 *) asm("D_80063F8C");
extern s32 _padGetActSize_h6AD8(Pd_h6AD8 *) asm("_padGetActSize");
extern void _padLoadActInfo_h6AD8(Pd_h6AD8 *, void *) asm("_padLoadActInfo");
extern void setRC2wait_h6AD8(s32) asm("setRC2wait");
extern s32 chkRC2wait_h6AD8(void) asm("chkRC2wait");
extern s32 _padWaitAck_h6AD8(void) asm("_padWaitAck");
extern void _padWaitRXready_h6AD8(void) asm("_padWaitRXready");
extern s32 _padExchangeHead_h6AD8(Pd_h6AD8 *, s32) asm("_padExchangeHead");
static __inline__ void rcset_h6AD8(s32 a) {
    D_8006EA64_h6AD8 = a;
    D_8006EA60_h6AD8 = *(volatile u16 *)0x1F801120;
}
static __inline__ s32 hi_h6AD8(s32 x) { return x >> 4; }
#define RCCHK_h6AD8(bad) {     u32 v = *(volatile u16 *)0x1F801120;     if (v < D_8006EA60_h6AD8) {         if (*(volatile u16 *)0x1F801128 != 0) {             v += *(volatile u16 *)0x1F801128;         } else {             v += 0x10000;         }     }     if (*(volatile u16 *)0x1F801124 & 0x200) {         if (!((v - D_8006EA60_h6AD8) < D_8006EA64_h6AD8)) bad;     } else {         if (!(((v - D_8006EA60_h6AD8) >> 3) < D_8006EA64_h6AD8)) bad;     } }
s32 _padExchangeData(Pd_h6AD8 *p, s32 c) {
    s32 d;
    s32 baud;

    if (c < 0) {
        d = padSioRegs_h6AD8->b0;
        p->b44 = 0xFF;
        p->b45 = 1;
        *p->w40 = ~c;
        if (!(padSioRegs_h6AD8->h4 & 1)) {
            do { } while (!(padSioRegs_h6AD8->h4 & 1));
        }
        while (!chkRC2wait_h6AD8()) {
        }
        padSioRegs_h6AD8->b0 = ~c;
    } else {
    baud = 0x88;
    if (hi_h6AD8(*p->w3C) == 8 && p->b44 > 8) {
        baud = 0x22;
    }
    rcset_h6AD8(0x1AE);
    if (!(padSioRegs_h6AD8->h4 & 2)) {
            do { } while (!(padSioRegs_h6AD8->h4 & 2));
    }
    d = padSioRegs_h6AD8->b0;
    padSioRegs_h6AD8->hE = baud;
    while (!(D_80063FC8_h6AD8->s & 0x80)) {
        if (chkRC2wait_h6AD8()) {
            return -0x14;
        }
    }
    padSioRegs_h6AD8->b0 = c;
    if (baud == 0x22) {
        D_80063FC8_h6AD8->s = ~0x80;
        padSioRegs_h6AD8->hA |= 0x10;
    }
    p->b45++;
    p->w3C[p->b44] = d;
    p->b44++;
    }
    return d;
}

typedef struct { u8 b0, m, n, len, b4; } Act_h6CE8;
typedef struct { u8 len; u8 *ptr; } Aln_h6CE8;
typedef struct Pd_h6CE8 { u16 *w0; Act_h6CE8 *w4; u8 *w8; struct Pd_h6CE8 *wC; u8 p10[0x27]; u8 b37; s32 w38; u8 *w3C; u8 *w40; u8 b44; u8 b45, b46, b47, b48, b49, b4A[6]; u8 b50; u8 p51[0x12]; u8 b63[0x80]; u8 bE3, bE4, bE5; u16 hE6; u8 bE8, bE9, bEA, bEB; u16 hEC, hEE; } Pd_h6CE8;
typedef struct { volatile u8 b0, b1, b2, b3; volatile u16 h4, h6, h8, hA, hC, hE; } Sio_h6CE8;
typedef struct { volatile s32 s, m; } Irq_h6CE8;
extern Sio_h6CE8 *padSioRegs_h6CE8 asm("padSioRegs");
extern Irq_h6CE8 *D_80063FC8_h6CE8 asm("D_80063FC8");
extern s32 D_80063FAC_h6CE8 asm("D_80063FAC");
extern s32 _padSioChan_h6CE8 asm("_padSioChan");
extern s32 D_80063FC0_h6CE8[] asm("D_80063FC0");
extern Pd_h6CE8 *D_80063F9C_h6CE8 asm("D_80063F9C");
extern s32 D_80063F30_h6CE8 asm("D_80063F30");
extern Sio_h6CE8 *D_80063F34_h6CE8 asm("D_80063F34");
extern s32 D_80063F3C_h6CE8 asm("D_80063F3C");
extern u32 D_8006EA60_h6CE8 asm("D_8006EA60");
extern u32 D_8006EA64_h6CE8 asm("D_8006EA64");
extern u8 *D_8006E7C0_h6CE8 asm("D_8006E7C0");
extern s32 (*D_80063F68_h6CE8)(s32) asm("D_80063F68");
extern void (*_padFuncClrInfo_h6CE8)(Pd_h6CE8 *) asm("_padFuncClrInfo");
extern s32 (*D_80063F70_h6CE8)(Pd_h6CE8 *, s32) asm("D_80063F70");
extern void (*D_80063F74_h6CE8)(Pd_h6CE8 *) asm("D_80063F74");
extern void (*D_80063F88_h6CE8)(Pd_h6CE8 *) asm("D_80063F88");
extern void (*D_80063F8C_h6CE8)(Pd_h6CE8 *) asm("D_80063F8C");
extern s32 _padGetActSize_h6CE8(Pd_h6CE8 *) asm("_padGetActSize");
extern void _padLoadActInfo_h6CE8(Pd_h6CE8 *, void *) asm("_padLoadActInfo");
extern void setRC2wait_h6CE8(s32) asm("setRC2wait");
extern s32 chkRC2wait_h6CE8(void) asm("chkRC2wait");
extern s32 _padWaitAck_h6CE8(void) asm("_padWaitAck");
extern void _padWaitRXready_h6CE8(void) asm("_padWaitRXready");
extern s32 _padExchangeData_h6CE8(Pd_h6CE8 *, s32) asm("_padExchangeData");
static __inline__ void rcset_h6CE8(s32 a) {
    D_8006EA64_h6CE8 = a;
    D_8006EA60_h6CE8 = *(volatile u16 *)0x1F801120;
}
static __inline__ s32 hi_h6CE8(s32 x) { return x >> 4; }
#define RCCHK_h6CE8(bad) {     u32 v = *(volatile u16 *)0x1F801120;     if (v < D_8006EA60_h6CE8) {         if (*(volatile u16 *)0x1F801128 != 0) {             v += *(volatile u16 *)0x1F801128;         } else {             v += 0x10000;         }     }     if (*(volatile u16 *)0x1F801124 & 0x200) {         if (!((v - D_8006EA60_h6CE8) < D_8006EA64_h6CE8)) bad;     } else {         if (!(((v - D_8006EA60_h6CE8) >> 3) < D_8006EA64_h6CE8)) bad;     } }
s32 _padExchangeHead(Pd_h6CE8 *p, s32 c) {
    s32 d;
    s32 baud;

    baud = 0x88;
    if (hi_h6CE8(*p->w3C) == 8 && p->b44 > 8) {
        baud = 0x22;
    }
    while (!(padSioRegs_h6CE8->h4 & 2)) {
    }
    setRC2wait_h6CE8(0x190);
    d = padSioRegs_h6CE8->b0;
    if (p->b44 != 0) {
        padSioRegs_h6CE8->hE = baud;
    } else if (d >> 4 != 8) {
        padSioRegs_h6CE8->hE = baud;
    } else {
        padSioRegs_h6CE8->hE = 0x22;
    }
    while (!(D_80063FC8_h6CE8->s & 0x80)) {
        RCCHK_h6CE8(return -2);
    }
    if (p->bE8 != 8 && D_80063FAC_h6CE8 == 2) {
        setRC2wait_h6CE8(0x3C);
        while (!chkRC2wait_h6CE8()) {
        }
    }
    padSioRegs_h6CE8->b0 = c;
    if (D_80063FAC_h6CE8 == 3 && d == 0x80) {
        D_80063FC8_h6CE8->s = ~0x80;
        padSioRegs_h6CE8->hA |= 0x10;
    }
    p->b45++;
    if (p->b44 != 0xFF) {
        p->w3C[p->b44] = d;
    }
    p->b44++;
    return d;
}

typedef struct { u8 b0, m, n, len, b4; } Act_h6F60;
typedef struct { u8 len; u8 *ptr; } Aln_h6F60;
typedef struct Pd_h6F60 { u16 *w0; Act_h6F60 *w4; u8 *w8; struct Pd_h6F60 *wC; u8 p10[0x27]; u8 b37; s32 w38; volatile u8 *w3C; u8 *w40; volatile u8 b44, b45; u8 b46, b47, b48, b49, b4A[6]; u8 b50; u8 p51[0x12]; u8 b63[0x80]; u8 bE3, bE4, bE5; u16 hE6; u8 bE8, bE9, bEA, bEB; u16 hEC, hEE; } Pd_h6F60;
typedef struct { volatile u8 b0, b1, b2, b3; volatile u16 h4, h6, h8, hA, hC, hE; } Sio_h6F60;
typedef struct { volatile s32 s, m; } Irq_h6F60;
extern Sio_h6F60 *padSioRegs_h6F60 asm("padSioRegs");
extern Irq_h6F60 *D_80063FC8_h6F60 asm("D_80063FC8");
extern s32 D_80063FAC_h6F60 asm("D_80063FAC");
extern s32 _padSioChan_h6F60 asm("_padSioChan");
extern s32 D_80063FC0_h6F60[] asm("D_80063FC0");
extern Pd_h6F60 *D_80063F9C_h6F60 asm("D_80063F9C");
extern s32 D_80063F30_h6F60 asm("D_80063F30");
extern Sio_h6F60 *D_80063F34_h6F60 asm("D_80063F34");
extern s32 D_80063F3C_h6F60 asm("D_80063F3C");
extern u32 D_8006EA60_h6F60 asm("D_8006EA60");
extern u32 D_8006EA64_h6F60 asm("D_8006EA64");
extern u8 *D_8006E7C0_h6F60 asm("D_8006E7C0");
extern s32 (*D_80063F68_h6F60)(s32) asm("D_80063F68");
extern void (*_padFuncClrInfo_h6F60)(Pd_h6F60 *) asm("_padFuncClrInfo");
extern s32 (*D_80063F70_h6F60)(Pd_h6F60 *, s32) asm("D_80063F70");
extern void (*D_80063F74_h6F60)(Pd_h6F60 *) asm("D_80063F74");
extern void (*D_80063F88_h6F60)(Pd_h6F60 *) asm("D_80063F88");
extern void (*D_80063F8C_h6F60)(Pd_h6F60 *) asm("D_80063F8C");
extern s32 _padGetActSize_h6F60(Pd_h6F60 *) asm("_padGetActSize");
extern void _padLoadActInfo_h6F60(Pd_h6F60 *, void *) asm("_padLoadActInfo");
extern void setRC2wait_h6F60(s32) asm("setRC2wait");
extern s32 chkRC2wait_h6F60(void) asm("chkRC2wait");
extern void _padWaitRXready_h6F60(void) asm("_padWaitRXready");
extern s32 _padExchangeHead_h6F60(Pd_h6F60 *, s32) asm("_padExchangeHead");
extern s32 _padExchangeData_h6F60(Pd_h6F60 *, s32) asm("_padExchangeData");
s32 _padWaitAck(void) {
    D_80063FC8_h6F60->s = ~0x80;
    if (padSioRegs_h6F60->h4 & 0x80) {
        do {
            if (chkRC2wait_h6F60()) {
                return 0;
            }
        } while (padSioRegs_h6F60->h4 & 0x80);
    }
    padSioRegs_h6F60->hA |= 0x10;
    return 1;
}

extern volatile u16 *padSioRegs;
void _padWaitRXready(void) {
    while (!(padSioRegs[2] & 2)) {
    }
}
