#include "common.h"

extern s32 (*_padFuncSendAuto_r)(u8 *) asm("_padFuncSendAuto");
extern s32 gPadSelectResult;
void _padExchangeData_r(u8 *, s32) asm("_padExchangeData");
void _padStepSelect(u8 *p) {
    s32 r = _padFuncSendAuto_r(p);
    u8 *q = *(u8 **)(p + 0x3C);
    gPadSelectResult = r;
    *q = 0;
    _padExchangeData_r(p, -2);
}

typedef struct { u8 p[0xC]; s32 wC; u8 p1[0x27]; u8 b37; } Pd_h5C6C;
typedef void (*F_63F98_h5C6C)(void);
typedef void (*F_63F94_h5C6C)(void);
typedef void (*F_63F80_h5C6C)(s32);
extern s32 _padSioChan_h5C6C asm("_padSioChan");
extern s32 gPadFirstPort_h5C6C asm("gPadFirstPort");
extern s32 gPadHooksOn_h5C6C asm("gPadHooksOn");
extern F_63F98_h5C6C gPadCommandHook2_h5C6C asm("gPadCommandHook2");
extern F_63F94_h5C6C gPadCommandHook1_h5C6C asm("gPadCommandHook1");
extern s32 gPadSelectResult_h5C6C asm("gPadSelectResult");
extern F_63F80_h5C6C _padFuncSendAuto_h5C6C asm("_padFuncSendAuto");
extern s32 _padExchangeHead_h5C6C(Pd_h5C6C *, s32) asm("_padExchangeHead");
s32 _padStepCommand(Pd_h5C6C *p) {
    if (_padSioChan_h5C6C == gPadFirstPort_h5C6C && gPadHooksOn_h5C6C != 0) {
        gPadCommandHook2_h5C6C();
        gPadCommandHook1_h5C6C();
    }
    if (gPadSelectResult_h5C6C != 0) {
        _padFuncSendAuto_h5C6C(p->wC);
        _padFuncSendAuto_h5C6C(p->wC + 0xF0);
    }
    if (*(volatile u8 *)&p->b37 != 0) {
        return _padExchangeHead_h5C6C(p, p->b37);
    }
    return _padExchangeHead_h5C6C(p, 0x42);
}

extern s32 gPadSelectResult;
extern void (*_padFuncSendAuto_d)(u8 *) asm("_padFuncSendAuto");
extern s32 gPadActsAllowed_d asm("gPadActsAllowed");
extern s32 gPadBytesLeft_d asm("gPadBytesLeft");
s32 _padExchangeHead_d(u8 *, s32) asm("_padExchangeHead");
s32 _padStepId(u8 *p) {
    s32 r;
    s32 t;
    if (gPadSelectResult != 0) {
        _padFuncSendAuto_d(*(u8 **)(p + 0xC) + 0x1E0);
        _padFuncSendAuto_d(*(u8 **)(p + 0xC) + 0x2D0);
    }
    r = _padExchangeHead_d(p, p[0x37] == 0 ? gPadActsAllowed_d : 0);
    if (r < 0) {
        return r;
    }
    t = (r & 0xF) * 2;
    gPadBytesLeft_d = t;
    if (t == 0) {
        gPadBytesLeft_d = 0x20;
    }
    return 0;
}

typedef struct { u8 p[0x37]; u8 b37; s32 w38; u8 *w3C; } Pd_h5DF0;
extern s32 gPadActsAllowed_h5DF0 asm("gPadActsAllowed");
extern s32 gPadSendsActs_h5DF0 asm("gPadSendsActs");
extern void (*_padFuncCurrLimit_h5DF0)(Pd_h5DF0 *) asm("_padFuncCurrLimit");
extern s32 (*_padFuncGetTxd_h5DF0)(Pd_h5DF0 *, s32) asm("_padFuncGetTxd");
extern s32 _padExchangeHead_h5DF0(Pd_h5DF0 *, s32) asm("_padExchangeHead");
s32 _padStepReady(Pd_h5DF0 *p) {
    s32 r;
    gPadSendsActs_h5DF0 = gPadActsAllowed_h5DF0 != 0 && *p->w3C >> 4 == 8 && p->b37 == 0;
    if (gPadSendsActs_h5DF0 == 0) {
        _padFuncCurrLimit_h5DF0(p);
    }
    r = _padExchangeHead_h5DF0(p, _padFuncGetTxd_h5DF0(p, gPadSendsActs_h5DF0) & 0xFF);
    return r == 0x5A || r == 0 || r < 0 ? r : -4;
}

typedef struct { u8 b0, m, n, len, b4; } Act_h5EB4;
typedef struct { u8 len; u8 *ptr; } Aln_h5EB4;
typedef struct Pd_h5EB4 { u16 *w0; Act_h5EB4 *w4; u8 *w8; struct Pd_h5EB4 *wC; u8 p10[0x27]; u8 b37; s32 w38; u8 *w3C; u8 *w40; volatile u8 b44; u8 b45, b46, b47, b48, b49, b4A[6]; u8 b50; u8 p51[0x12]; u8 b63[0x80]; u8 bE3, bE4, bE5; u16 hE6; u8 bE8, bE9, bEA, bEB; u16 hEC, hEE; } Pd_h5EB4;
typedef struct { volatile u8 b0, b1, b2, b3; volatile u16 h4, h6, h8, hA, hC, hE; } Sio_h5EB4;
typedef struct { volatile s32 s, m; } Irq_h5EB4;
extern Sio_h5EB4 *padSioRegs_h5EB4 asm("padSioRegs");
extern Irq_h5EB4 *gPadIrqRegs_h5EB4 asm("gPadIrqRegs");
extern s32 gPadStep_h5EB4 asm("gPadStep");
extern s32 _padSioChan_h5EB4 asm("_padSioChan");
extern s32 gPadRetries_h5EB4[] asm("gPadRetries");
extern Pd_h5EB4 *_padInfoDir_h5EB4 asm("_padInfoDir");
extern s32 gPadBytesLeft_h5EB4 asm("gPadBytesLeft");
extern Sio_h5EB4 *gPadTimer_h5EB4 asm("gPadTimer");
extern s32 gPadSendsActs_h5EB4 asm("gPadSendsActs");
extern u32 gPadTimerStart_h5EB4 asm("gPadTimerStart");
extern u32 gPadTimerWait_h5EB4 asm("gPadTimerWait");
extern u8 *gPadActPointer_h5EB4 asm("gPadActPointer");
extern s32 (*gPadStepFail_h5EB4)(s32) asm("gPadStepFail");
extern void (*_padFuncClrInfo_h5EB4)(Pd_h5EB4 *) asm("_padFuncClrInfo");
extern s32 (*_padFuncGetTxd_h5EB4)(Pd_h5EB4 *, s32) asm("_padFuncGetTxd");
extern void (*_padFuncCurrLimit_h5EB4)(Pd_h5EB4 *) asm("_padFuncCurrLimit");
extern void (*_padFuncRecvAuto_h5EB4)(Pd_h5EB4 *) asm("_padFuncRecvAuto");
extern void (*_padFuncClrCmd_h5EB4)(Pd_h5EB4 *) asm("_padFuncClrCmd");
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

    if (gPadSendsActs_h5EB4) {
        _padFuncCurrLimit_h5EB4(p);
    }
    m = gPadSendsActs_h5EB4;
    if (m) {
        for (i = -1; i < 4; i++) {
            if (--gPadBytesLeft_h5EB4 <= 0) {
                break;
            }
            if (i >= 0) {
                _padFuncCurrLimit_h5EB4(p->wC + i);
            }
            r = _padExchangeHead_h5EB4(p, _padFuncGetTxd_h5EB4(p, 1) & 0xFF);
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
    while (gPadBytesLeft_h5EB4 >= 2 && gPadRetries_h5EB4[n] >= 0) {
        if (gPadRetries_h5EB4[n] > 0) {
            q = _padInfoDir_h5EB4[n].wC + gPadRetries_h5EB4[n] - 1;
            _padFuncRecvAuto_h5EB4(q);
        }
        switch (gPadRetries_h5EB4[n]) {
        case 4:
            gPadRetries_h5EB4[n] = 3;
            break;
        case 3:
            _padFuncRecvAuto_h5EB4(q - 1);
            gPadRetries_h5EB4[n] = 1;
            break;
        case 0:
        case 1:
            q = &_padInfoDir_h5EB4[n];
            _padFuncRecvAuto_h5EB4(q);
            _padFuncClrCmd_h5EB4(q);
            gPadRetries_h5EB4[n] = -1;
            break;
        }
        r = _padExchangeData_h5EB4(p, _padFuncGetTxd_h5EB4(p, m) & 0xFF);
        if (r < 0) {
            return r;
        }
        setRC2wait_h5EB4(0x3C);
        if (_padWaitAck_h5EB4() == 0) {
            return -3;
        }
        gPadBytesLeft_h5EB4--;
    }
    while (--gPadBytesLeft_h5EB4 > 0) {
        r = _padExchangeData_h5EB4(p, _padFuncGetTxd_h5EB4(p, m) & 0xFF);
        if (r < 0) {
            return r;
        }
        if (gPadTimer_h5EB4->hE != 0x22) {
            setRC2wait_h5EB4(0x3C);
            if (_padWaitAck_h5EB4() == 0) {
                return -3;
            }
        }
    }
    _padWaitRXready_h5EB4();
    p->w3C[p->b44++] = gPadTimer_h5EB4->b0;
    gPadStepFail_h5EB4(0);
    return 0;
}
__asm__(".word 0, 0, 0");
