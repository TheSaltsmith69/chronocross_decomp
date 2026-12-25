#include "common.h"

extern s32 gPadLastPort_heCom asm("gPadLastPort");
extern s32 gPadFirstPort_heCom asm("gPadFirstPort");
extern s32 gPadIsOn_heCom asm("gPadIsOn");
extern s32 gPadVblanks_heCom[] asm("gPadVblanks");
extern void (*_padFuncClrInfo_heCom)(u8 *) asm("_padFuncClrInfo");
extern u8 *_padInfoDir_heCom asm("_padInfoDir");
s32 PadEnableCom(s32 m) {
    s32 old = (gPadLastPort_heCom << 1) | (gPadFirstPort_heCom == 0);
    if (old == m) {
        return old;
    }
    {
        gPadIsOn_heCom = 0;
        if (m & 1) {
            gPadFirstPort_heCom = 0;
            if (gPadVblanks_heCom[0] >= 0x96) {
                _padFuncClrInfo_heCom(_padInfoDir_heCom);
            }
            gPadVblanks_heCom[0] = 0;
        } else {
            gPadFirstPort_heCom = 1;
        }
        if (m & 2) {
            gPadLastPort_heCom = 1;
            if (gPadVblanks_heCom[1] >= 0x96) {
                _padFuncClrInfo_heCom(_padInfoDir_heCom + 0xF0);
            }
            gPadVblanks_heCom[1] = 0;
        } else {
            gPadLastPort_heCom = 0;
        }
        gPadIsOn_heCom = 1;
    }
    return old;
}

typedef struct {
    s32 unk0;
    void (*unk4)();
    void (*unk8)();
    s32 unkC;
} PadIntRP_v;
extern PadIntRP_v gPadIntrHandler_v asm("gPadIntrHandler");
void _padVblankCheck_v() asm("_padVblankCheck");
void _padVblank_v() asm("_padVblank");
void _padSetVsyncParam(void) {
    gPadIntrHandler_v.unk4 = _padVblank_v;
    gPadIntrHandler_v.unk8 = _padVblankCheck_v;
    gPadIntrHandler_v.unk0 = 0;
    gPadIntrHandler_v.unkC = 0;
}

s32 _padVblankCheck_b0(void);

extern volatile u32 *gPadIrqRegs_p asm("gPadIrqRegs");
extern void (*gPadVblankHook_p)(void) asm("gPadVblankHook");
s32 _padVblankCheck(void) {
    volatile u32 *r = gPadIrqRegs_p;
    if (!(r[1] & 1)) {
        return 0;
    }
    if (!(r[0] & 1)) {
        return 0;
    }
    if (gPadVblankHook_p != 0) {
        gPadVblankHook_p();
    }
    return 1;
}

typedef struct { u8 p[0xA]; volatile u16 hA, hC, hE; } Sio_h6400;
typedef void (*Fp_h6400)(s32);
typedef struct { u8 b[0xF0]; } Pd_h6400;
extern volatile Sio_h6400 *padSioRegs_h6400 asm("padSioRegs");
extern s32 gPadFirstPort_h6400 asm("gPadFirstPort");
extern s32 gPadVsyncSeen_h6400 asm("gPadVsyncSeen");
extern s32 gPadVblanks_h6400 asm("gPadVblanks");
extern s32 gPadVblanks2_h6400 asm("gPadVblanks2");
extern s32 gPadLastPort_h6400 asm("gPadLastPort");
extern s32 gPadIsOn_h6400 asm("gPadIsOn");
extern Pd_h6400 *_padInfoDir_h6400 asm("_padInfoDir");
extern s32 gPadStep_h6400 asm("gPadStep");
extern s32 _padSioChan_h6400 asm("_padSioChan");
extern s32 _padInitSioMode_h6400(Pd_h6400 *) asm("_padInitSioMode");
extern Fp_h6400 gPadStepFail_h6400 asm("gPadStepFail");
extern s32 gPadCurrentUsed_h6400 asm("gPadCurrentUsed");
extern void _padRunStep_h6400(Pd_h6400 *) asm("_padRunStep");
s32 _padVblank(void) {
    if (padSioRegs_h6400->hA & 2) {
        padSioRegs_h6400->hA = 0;
    } else {
        gPadVsyncSeen_h6400 = 1;
        if (gPadFirstPort_h6400 != 0) {
            s32 *p = &gPadVblanks_h6400;

            if (*p < 0x96) {
                (*p)++;
            }
        }
        if (gPadLastPort_h6400 == 0) {
            s32 *p = &gPadVblanks2_h6400;

            if (*p < 0x96) {
                (*p)++;
            }
        }
        if (gPadIsOn_h6400 != 0 && gPadFirstPort_h6400 <= gPadLastPort_h6400) {
            gPadStep_h6400 = 0;
            _padSioChan_h6400 = gPadFirstPort_h6400;
            if (_padInitSioMode_h6400(&_padInfoDir_h6400[gPadFirstPort_h6400]) == 0) {
                gPadStepFail_h6400(0xFFFF);
            }
            gPadCurrentUsed_h6400 = 0;
            while (_padSioChan_h6400 <= gPadLastPort_h6400) {
                _padRunStep_h6400(&_padInfoDir_h6400[_padSioChan_h6400]);
            }
            padSioRegs_h6400->hE = 0x88;
        }
    }
    return 0;
}

extern s32 gPadVsyncSeen;
s32 _padChkVsync(void) {
    s32 old = gPadVsyncSeen;
    gPadVsyncSeen = 0;
    return old;
}

typedef struct { s32 a, b; } Two_h65A4;
extern s32 gPadIsOn_h65A4 asm("gPadIsOn");
extern s32 EnterCriticalSection_h65A4(void) asm("EnterCriticalSection");
extern s32 ExitCriticalSection_h65A4(void) asm("ExitCriticalSection");
extern s32 SysDeqIntRP_h65A4(s32, void *) asm("SysDeqIntRP");
extern s32 SysEnqIntRP_h65A4(s32, void *) asm("SysEnqIntRP");
extern s32 ChangeClearRCnt_h65A4(s32, s32) asm("ChangeClearRCnt");
extern s32 gPadIntrHandler_h65A4[] asm("gPadIntrHandler");
extern volatile s32 *gPadIrqRegs_h65A4 asm("gPadIrqRegs");
extern Two_h65A4 gPadVblanks_h65A4 asm("gPadVblanks");
extern void (*_padFuncClrInfo_h65A4)(u8 *) asm("_padFuncClrInfo");
extern u8 *_padInfoDir_h65A4 asm("_padInfoDir");
void _padStartCom(void) {
    volatile s32 *r;
    gPadIsOn_h65A4 = 0;
    EnterCriticalSection_h65A4();
    SysDeqIntRP_h65A4(2, gPadIntrHandler_h65A4);
    SysEnqIntRP_h65A4(2, gPadIntrHandler_h65A4);
    r = gPadIrqRegs_h65A4;
    r[0] = ~1;
    r[1] |= 1;
    ChangeClearRCnt_h65A4(3, 0);
    ExitCriticalSection_h65A4();
    _padFuncClrInfo_h65A4(_padInfoDir_h65A4);
    _padFuncClrInfo_h65A4(_padInfoDir_h65A4 + 0xF0);
    gPadVblanks_h65A4.a = gPadVblanks_h65A4.b = 0;
    gPadIsOn_h65A4 = 1;
}

extern u8 gPadIntrHandler[];
s32 EnterCriticalSection_p(void) asm("EnterCriticalSection");
s32 ExitCriticalSection_p(void) asm("ExitCriticalSection");
s32 ChangeClearRCnt_p(s32, s32) asm("ChangeClearRCnt");
s32 SysDeqIntRP_p(s32, void *) asm("SysDeqIntRP");
void _padStopCom(void) {
    EnterCriticalSection_p();
    ChangeClearRCnt_p(3, 1);
    SysDeqIntRP_p(2, gPadIntrHandler);
    ExitCriticalSection_p();
}

typedef struct { u8 b0, m, n, len, b4; } Act_hMode;
typedef struct { u8 len; u8 *ptr; } Aln_hMode;
typedef struct Pd_hMode { u16 *w0; Act_hMode *w4; u8 *w8; struct Pd_hMode *wC; u8 p10[0x27]; u8 b37; s32 w38; volatile u8 *w3C; u8 *w40; volatile u8 b44, b45; u8 b46, b47, b48, b49, b4A[6]; u8 b50; u8 p51[0x12]; u8 b63[0x80]; u8 bE3, bE4, bE5; u16 hE6; u8 bE8, bE9, bEA, bEB; u16 hEC, hEE; } Pd_hMode;
typedef struct { volatile u8 b0, b1, b2, b3; volatile u16 h4, h6, h8, hA, hC, hE; } Sio_hMode;
typedef struct { volatile s32 s, m; } Irq_hMode;
extern Sio_hMode *padSioRegs_hMode asm("padSioRegs");
extern Irq_hMode *gPadIrqRegs_hMode asm("gPadIrqRegs");
extern s32 gPadStep_hMode asm("gPadStep");
extern s32 _padSioChan_hMode asm("_padSioChan");
extern s32 gPadRetries_hMode[] asm("gPadRetries");
extern Pd_hMode *_padInfoDir_hMode asm("_padInfoDir");
extern s32 gPadBytesLeft_hMode asm("gPadBytesLeft");
extern Sio_hMode *gPadTimer_hMode asm("gPadTimer");
extern s32 gPadSendsActs_hMode asm("gPadSendsActs");
extern u32 gPadTimerStart_hMode asm("gPadTimerStart");
extern u32 gPadTimerWait_hMode asm("gPadTimerWait");
extern u8 *gPadActPointer_hMode asm("gPadActPointer");
extern s32 (*gPadStepFail_hMode)(s32) asm("gPadStepFail");
extern void (*_padFuncClrInfo_hMode)(Pd_hMode *) asm("_padFuncClrInfo");
extern s32 (*_padFuncGetTxd_hMode)(Pd_hMode *, s32) asm("_padFuncGetTxd");
extern void (*_padFuncCurrLimit_hMode)(Pd_hMode *) asm("_padFuncCurrLimit");
extern void (*_padFuncRecvAuto_hMode)(Pd_hMode *) asm("_padFuncRecvAuto");
extern void (*_padFuncClrCmd_hMode)(Pd_hMode *) asm("_padFuncClrCmd");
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
    if (gPadRetries_hMode[_padSioChan_hMode] >= 0) {
        while (gPadRetries_hMode[_padSioChan_hMode] > 0) {
            gPadRetries_hMode[_padSioChan_hMode]--;
            _padFuncRecvAuto_hMode(p->wC + gPadRetries_hMode[_padSioChan_hMode]);
        }
        if (gPadRetries_hMode[_padSioChan_hMode] == 0) {
            gPadRetries_hMode[_padSioChan_hMode] = -1;
            _padFuncRecvAuto_hMode(p);
            _padFuncClrCmd_hMode(p);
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
            while (!(gPadIrqRegs_hMode->s & 0x80)) {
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
            while (!(gPadIrqRegs_hMode->s & 0x80)) {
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
        gPadIrqRegs_hMode->s = ~0x80;
    }
    if (p->b50 != 0 && p->b37 != 0) {
        return 0;
    }
    return 1;
}

typedef struct { u8 p[0x3C]; u8 *w3C; } Pd_h69E8;
extern s32 gPadStep_h69E8 asm("gPadStep");
extern s32 (*gPadSteps_h69E8[])(Pd_h69E8 *) asm("gPadSteps");
extern void setRC2wait_h69E8(s32) asm("setRC2wait");
extern s32 _padWaitAck_h69E8(void) asm("_padWaitAck");
extern void (*gPadStepFail_h69E8)(s32) asm("gPadStepFail");
void _padRunStep(Pd_h69E8 *p) {
    s32 r = gPadSteps_h69E8[gPadStep_h69E8++](p);
    if (r >= 0) {
        if (gPadStep_h69E8 != 0) {
            if (gPadStep_h69E8 != 3 || *p->w3C != 0x80) {
                setRC2wait_h69E8(0x3C);
                if (_padWaitAck_h69E8() == 0) {
                    gPadStepFail_h69E8(-3);
                }
            }
        }
        if (gPadStep_h69E8 >= 5) {
            gPadStep_h69E8--;
        }
    } else {
        gPadStepFail_h69E8(r);
    }
}

typedef struct { u8 b0, m, n, len, b4; } Act_h6AD8;
typedef struct { u8 len; u8 *ptr; } Aln_h6AD8;
typedef struct Pd_h6AD8 { u16 *w0; Act_h6AD8 *w4; u8 *w8; struct Pd_h6AD8 *wC; u8 p10[0x27]; u8 b37; s32 w38; u8 *w3C; u8 *w40; u8 b44; u8 b45, b46, b47, b48, b49, b4A[6]; u8 b50; u8 p51[0x12]; u8 b63[0x80]; u8 bE3, bE4, bE5; u16 hE6; u8 bE8, bE9, bEA, bEB; u16 hEC, hEE; } Pd_h6AD8;
typedef struct { volatile u8 b0, b1, b2, b3; volatile u16 h4, h6, h8, hA, hC, hE; } Sio_h6AD8;
typedef struct { volatile s32 s, m; } Irq_h6AD8;
extern Sio_h6AD8 *padSioRegs_h6AD8 asm("padSioRegs");
extern Irq_h6AD8 *gPadIrqRegs_h6AD8 asm("gPadIrqRegs");
extern s32 gPadStep_h6AD8 asm("gPadStep");
extern s32 _padSioChan_h6AD8 asm("_padSioChan");
extern s32 gPadRetries_h6AD8[] asm("gPadRetries");
extern Pd_h6AD8 *_padInfoDir_h6AD8 asm("_padInfoDir");
extern s32 gPadBytesLeft_h6AD8 asm("gPadBytesLeft");
extern Sio_h6AD8 *gPadTimer_h6AD8 asm("gPadTimer");
extern s32 gPadSendsActs_h6AD8 asm("gPadSendsActs");
extern u32 gPadTimerStart_h6AD8 asm("gPadTimerStart");
extern u32 gPadTimerWait_h6AD8 asm("gPadTimerWait");
extern u8 *gPadActPointer_h6AD8 asm("gPadActPointer");
extern s32 (*gPadStepFail_h6AD8)(s32) asm("gPadStepFail");
extern void (*_padFuncClrInfo_h6AD8)(Pd_h6AD8 *) asm("_padFuncClrInfo");
extern s32 (*_padFuncGetTxd_h6AD8)(Pd_h6AD8 *, s32) asm("_padFuncGetTxd");
extern void (*_padFuncCurrLimit_h6AD8)(Pd_h6AD8 *) asm("_padFuncCurrLimit");
extern void (*_padFuncRecvAuto_h6AD8)(Pd_h6AD8 *) asm("_padFuncRecvAuto");
extern void (*_padFuncClrCmd_h6AD8)(Pd_h6AD8 *) asm("_padFuncClrCmd");
extern s32 _padGetActSize_h6AD8(Pd_h6AD8 *) asm("_padGetActSize");
extern void _padLoadActInfo_h6AD8(Pd_h6AD8 *, void *) asm("_padLoadActInfo");
extern void setRC2wait_h6AD8(s32) asm("setRC2wait");
extern s32 chkRC2wait_h6AD8(void) asm("chkRC2wait");
extern s32 _padWaitAck_h6AD8(void) asm("_padWaitAck");
extern void _padWaitRXready_h6AD8(void) asm("_padWaitRXready");
extern s32 _padExchangeHead_h6AD8(Pd_h6AD8 *, s32) asm("_padExchangeHead");
static __inline__ void rcset_h6AD8(s32 a) {
    gPadTimerWait_h6AD8 = a;
    gPadTimerStart_h6AD8 = *(volatile u16 *)0x1F801120;
}
static __inline__ s32 hi_h6AD8(s32 x) { return x >> 4; }
#define RCCHK_h6AD8(bad) {     u32 v = *(volatile u16 *)0x1F801120;     if (v < gPadTimerStart_h6AD8) {         if (*(volatile u16 *)0x1F801128 != 0) {             v += *(volatile u16 *)0x1F801128;         } else {             v += 0x10000;         }     }     if (*(volatile u16 *)0x1F801124 & 0x200) {         if (!((v - gPadTimerStart_h6AD8) < gPadTimerWait_h6AD8)) bad;     } else {         if (!(((v - gPadTimerStart_h6AD8) >> 3) < gPadTimerWait_h6AD8)) bad;     } }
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
    while (!(gPadIrqRegs_h6AD8->s & 0x80)) {
        if (chkRC2wait_h6AD8()) {
            return -0x14;
        }
    }
    padSioRegs_h6AD8->b0 = c;
    if (baud == 0x22) {
        gPadIrqRegs_h6AD8->s = ~0x80;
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
extern Irq_h6CE8 *gPadIrqRegs_h6CE8 asm("gPadIrqRegs");
extern s32 gPadStep_h6CE8 asm("gPadStep");
extern s32 _padSioChan_h6CE8 asm("_padSioChan");
extern s32 gPadRetries_h6CE8[] asm("gPadRetries");
extern Pd_h6CE8 *_padInfoDir_h6CE8 asm("_padInfoDir");
extern s32 gPadBytesLeft_h6CE8 asm("gPadBytesLeft");
extern Sio_h6CE8 *gPadTimer_h6CE8 asm("gPadTimer");
extern s32 gPadSendsActs_h6CE8 asm("gPadSendsActs");
extern u32 gPadTimerStart_h6CE8 asm("gPadTimerStart");
extern u32 gPadTimerWait_h6CE8 asm("gPadTimerWait");
extern u8 *gPadActPointer_h6CE8 asm("gPadActPointer");
extern s32 (*gPadStepFail_h6CE8)(s32) asm("gPadStepFail");
extern void (*_padFuncClrInfo_h6CE8)(Pd_h6CE8 *) asm("_padFuncClrInfo");
extern s32 (*_padFuncGetTxd_h6CE8)(Pd_h6CE8 *, s32) asm("_padFuncGetTxd");
extern void (*_padFuncCurrLimit_h6CE8)(Pd_h6CE8 *) asm("_padFuncCurrLimit");
extern void (*_padFuncRecvAuto_h6CE8)(Pd_h6CE8 *) asm("_padFuncRecvAuto");
extern void (*_padFuncClrCmd_h6CE8)(Pd_h6CE8 *) asm("_padFuncClrCmd");
extern s32 _padGetActSize_h6CE8(Pd_h6CE8 *) asm("_padGetActSize");
extern void _padLoadActInfo_h6CE8(Pd_h6CE8 *, void *) asm("_padLoadActInfo");
extern void setRC2wait_h6CE8(s32) asm("setRC2wait");
extern s32 chkRC2wait_h6CE8(void) asm("chkRC2wait");
extern s32 _padWaitAck_h6CE8(void) asm("_padWaitAck");
extern void _padWaitRXready_h6CE8(void) asm("_padWaitRXready");
extern s32 _padExchangeData_h6CE8(Pd_h6CE8 *, s32) asm("_padExchangeData");
static __inline__ void rcset_h6CE8(s32 a) {
    gPadTimerWait_h6CE8 = a;
    gPadTimerStart_h6CE8 = *(volatile u16 *)0x1F801120;
}
static __inline__ s32 hi_h6CE8(s32 x) { return x >> 4; }
#define RCCHK_h6CE8(bad) {     u32 v = *(volatile u16 *)0x1F801120;     if (v < gPadTimerStart_h6CE8) {         if (*(volatile u16 *)0x1F801128 != 0) {             v += *(volatile u16 *)0x1F801128;         } else {             v += 0x10000;         }     }     if (*(volatile u16 *)0x1F801124 & 0x200) {         if (!((v - gPadTimerStart_h6CE8) < gPadTimerWait_h6CE8)) bad;     } else {         if (!(((v - gPadTimerStart_h6CE8) >> 3) < gPadTimerWait_h6CE8)) bad;     } }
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
    while (!(gPadIrqRegs_h6CE8->s & 0x80)) {
        RCCHK_h6CE8(return -2);
    }
    if (p->bE8 != 8 && gPadStep_h6CE8 == 2) {
        setRC2wait_h6CE8(0x3C);
        while (!chkRC2wait_h6CE8()) {
        }
    }
    padSioRegs_h6CE8->b0 = c;
    if (gPadStep_h6CE8 == 3 && d == 0x80) {
        gPadIrqRegs_h6CE8->s = ~0x80;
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
extern Irq_h6F60 *gPadIrqRegs_h6F60 asm("gPadIrqRegs");
extern s32 gPadStep_h6F60 asm("gPadStep");
extern s32 _padSioChan_h6F60 asm("_padSioChan");
extern s32 gPadRetries_h6F60[] asm("gPadRetries");
extern Pd_h6F60 *_padInfoDir_h6F60 asm("_padInfoDir");
extern s32 gPadBytesLeft_h6F60 asm("gPadBytesLeft");
extern Sio_h6F60 *gPadTimer_h6F60 asm("gPadTimer");
extern s32 gPadSendsActs_h6F60 asm("gPadSendsActs");
extern u32 gPadTimerStart_h6F60 asm("gPadTimerStart");
extern u32 gPadTimerWait_h6F60 asm("gPadTimerWait");
extern u8 *gPadActPointer_h6F60 asm("gPadActPointer");
extern s32 (*gPadStepFail_h6F60)(s32) asm("gPadStepFail");
extern void (*_padFuncClrInfo_h6F60)(Pd_h6F60 *) asm("_padFuncClrInfo");
extern s32 (*_padFuncGetTxd_h6F60)(Pd_h6F60 *, s32) asm("_padFuncGetTxd");
extern void (*_padFuncCurrLimit_h6F60)(Pd_h6F60 *) asm("_padFuncCurrLimit");
extern void (*_padFuncRecvAuto_h6F60)(Pd_h6F60 *) asm("_padFuncRecvAuto");
extern void (*_padFuncClrCmd_h6F60)(Pd_h6F60 *) asm("_padFuncClrCmd");
extern s32 _padGetActSize_h6F60(Pd_h6F60 *) asm("_padGetActSize");
extern void _padLoadActInfo_h6F60(Pd_h6F60 *, void *) asm("_padLoadActInfo");
extern void setRC2wait_h6F60(s32) asm("setRC2wait");
extern s32 chkRC2wait_h6F60(void) asm("chkRC2wait");
extern void _padWaitRXready_h6F60(void) asm("_padWaitRXready");
extern s32 _padExchangeHead_h6F60(Pd_h6F60 *, s32) asm("_padExchangeHead");
extern s32 _padExchangeData_h6F60(Pd_h6F60 *, s32) asm("_padExchangeData");
s32 _padWaitAck(void) {
    gPadIrqRegs_h6F60->s = ~0x80;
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
