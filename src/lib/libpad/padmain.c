#include "pad.h"

s32 PadEnableCom(s32 m) {
    s32 old = (gPadLastPort << 1) | (gPadFirstPort == 0);
    if (old == m) {
        return old;
    }
    {
        gPadIsOn = 0;
        if (m & 1) {
            gPadFirstPort = 0;
            if (gPadVblanks[0] >= 0x96) {
                _padFuncClrInfo(_padInfoDir);
            }
            gPadVblanks[0] = 0;
        } else {
            gPadFirstPort = 1;
        }
        if (m & 2) {
            gPadLastPort = 1;
            if (gPadVblanks[1] >= 0x96) {
                _padFuncClrInfo(_padInfoDir + 1);
            }
            gPadVblanks[1] = 0;
        } else {
            gPadLastPort = 0;
        }
        gPadIsOn = 1;
    }
    return old;
}

void _padSetVsyncParam(void) {
    gPadIntrHandler.func = _padVblank;
    gPadIntrHandler.check = _padVblankCheck;
    gPadIntrHandler.next = 0;
    gPadIntrHandler.pad = 0;
}

s32 _padVblankCheck(void) {
    IrqRegs *r = gPadIrqRegs;
    if (!(r->mask & 1)) {
        return 0;
    }
    if (!(r->status & 1)) {
        return 0;
    }
    if (gPadVblankHook != 0) {
        gPadVblankHook();
    }
    return 1;
}

s32 _padVblank(void) {
    if (padSioRegs->control & 2) {
        padSioRegs->control = 0;
    } else {
        gPadVsyncSeen = 1;
        if (gPadFirstPort != 0) {
            s32 *p = &gPadVblanks[0];

            if (*p < 0x96) {
                (*p)++;
            }
        }
        if (gPadLastPort == 0) {
            s32 *p = &gPadVblanks2;

            if (*p < 0x96) {
                (*p)++;
            }
        }
        if (gPadIsOn != 0 && gPadFirstPort <= gPadLastPort) {
            gPadStep = 0;
            _padSioChan = gPadFirstPort;
            if (_padInitSioMode(&_padInfoDir[gPadFirstPort]) == 0) {
                gPadStepFail(0xFFFF);
            }
            gPadCurrentUsed = 0;
            while (_padSioChan <= gPadLastPort) {
                _padRunStep(&_padInfoDir[_padSioChan]);
            }
            padSioRegs->baud = 0x88;
        }
    }
    return 0;
}

s32 _padChkVsync(void) {
    s32 old = gPadVsyncSeen;
    gPadVsyncSeen = 0;
    return old;
}

extern s32 EnterCriticalSection(void);
extern s32 ExitCriticalSection(void);
extern s32 SysDeqIntRP(s32, void *);
extern s32 SysEnqIntRP(s32, void *);
extern s32 ChangeClearRCnt(s32, s32);
void _padStartCom(void) {
    IrqRegs *r;
    gPadIsOn = 0;
    EnterCriticalSection();
    SysDeqIntRP(2, &gPadIntrHandler);
    SysEnqIntRP(2, &gPadIntrHandler);
    r = gPadIrqRegs;
    r->status = ~1;
    r->mask |= 1;
    ChangeClearRCnt(3, 0);
    ExitCriticalSection();
    _padFuncClrInfo(_padInfoDir);
    _padFuncClrInfo(_padInfoDir + 1);
    gPadVblanks[0] = gPadVblanks[1] = 0;
    gPadIsOn = 1;
}

s32 EnterCriticalSection(void);
s32 ExitCriticalSection(void);
s32 ChangeClearRCnt(s32, s32);
s32 SysDeqIntRP(s32, void *);
void _padStopCom(void) {
    EnterCriticalSection();
    ChangeClearRCnt(3, 1);
    SysDeqIntRP(2, &gPadIntrHandler);
    ExitCriticalSection();
}

s32 _padInitSioMode(PadPort *p) {
    volatile u8 *q;
    s32 t;

    padSioRegs->control = 0x40;
    padSioRegs->control = 0;
    padSioRegs->mode = 0xD;
    padSioRegs->baud = 0x88;
    setRC2wait(p->type == 8 ? 0x50 : 0x91);
    padSioRegs->control = _padSioChan ? 0x3003 : 0x1003;
    if (gPadRetries[_padSioChan] >= 0) {
        while (gPadRetries[_padSioChan] > 0) {
            gPadRetries[_padSioChan]--;
            _padFuncRecvAuto(p->slots + gPadRetries[_padSioChan]);
        }
        if (gPadRetries[_padSioChan] == 0) {
            gPadRetries[_padSioChan] = -1;
            _padFuncRecvAuto(p);
            _padFuncClrCmd(p);
        }
    }
    if (padSioRegs->status & 0x200) {
        padSioRegs->control |= 0x10;
        if (padSioRegs->status & 0x200) {
            while (!chkRC2wait()) {
            }
            padSioRegs->data = 1;
            setRC2wait(0x7D0);
            if (_padWaitAck() == 0) {
                return 0;
            }
            _padWaitRXready();
            t = padSioRegs->data;
            setRC2wait(0x1AE);
            while (!(gPadIrqRegs->status & 0x80)) {
                if (chkRC2wait()) {
                    return 0;
                }
            }
            padSioRegs->data = 0x42;
            setRC2wait(0x3C);
            if (_padWaitAck() == 0) {
                return 0;
            }
            _padWaitRXready();
            t = padSioRegs->data;
            setRC2wait(0x1AE);
            while (!(gPadIrqRegs->status & 0x80)) {
                if (chkRC2wait()) {
                    return 0;
                }
            }
            padSioRegs->data = 1;
            setRC2wait(0x3C);
            if (_padWaitAck() == 0) {
                return 0;
            }
            _padWaitRXready();
            t = padSioRegs->data;
            return 0;
        }
        gPadIrqRegs->status = ~0x80;
    }
    if (p->neverSet != 0 && p->command != 0) {
        return 0;
    }
    return 1;
}

void _padRunStep(PadPort *p) {
    s32 r = gPadSteps[gPadStep++](p);
    if (r >= 0) {
        if (gPadStep != 0) {
            if (gPadStep != 3 || *p->received != 0x80) {
                setRC2wait(0x3C);
                if (_padWaitAck() == 0) {
                    gPadStepFail(-3);
                }
            }
        }
        if (gPadStep >= 5) {
            gPadStep--;
        }
    } else {
        gPadStepFail(r);
    }
}

s32 _padExchangeData(PadPort *p, s32 c) {
    s32 d;
    s32 baud;

    if (c < 0) {
        d = padSioRegs->data;
        p->nreceived = 0xFF;
        p->nsent = 1;
        *p->sent = ~c;
        if (!(padSioRegs->status & 1)) {
            do { } while (!(padSioRegs->status & 1));
        }
        while (!chkRC2wait()) {
        }
        padSioRegs->data = ~c;
    } else {
    baud = 0x88;
    if (high4(*p->received) == 8 && p->nreceived > 8) {
        baud = 0x22;
    }
    timerSet(0x1AE);
    if (!(padSioRegs->status & 2)) {
            do { } while (!(padSioRegs->status & 2));
    }
    d = padSioRegs->data;
    padSioRegs->baud = baud;
    while (!(gPadIrqRegs->status & 0x80)) {
        if (chkRC2wait()) {
            return -0x14;
        }
    }
    padSioRegs->data = c;
    if (baud == 0x22) {
        gPadIrqRegs->status = ~0x80;
        padSioRegs->control |= 0x10;
    }
    p->nsent++;
    p->received[p->nreceived] = d;
    p->nreceived++;
    }
    return d;
}

s32 _padExchangeHead(PadPort *p, s32 c) {
    s32 d;
    s32 baud;

    baud = 0x88;
    if (high4(*p->received) == 8 && p->nreceived > 8) {
        baud = 0x22;
    }
    while (!(padSioRegs->status & 2)) {
    }
    setRC2wait(0x190);
    d = padSioRegs->data;
    if (p->nreceived != 0) {
        padSioRegs->baud = baud;
    } else if (d >> 4 != 8) {
        padSioRegs->baud = baud;
    } else {
        padSioRegs->baud = 0x22;
    }
    while (!(gPadIrqRegs->status & 0x80)) {
        TIMER_CHECK(return -2);
    }
    if (p->type != 8 && gPadStep == 2) {
        setRC2wait(0x3C);
        while (!chkRC2wait()) {
        }
    }
    padSioRegs->data = c;
    if (gPadStep == 3 && d == 0x80) {
        gPadIrqRegs->status = ~0x80;
        padSioRegs->control |= 0x10;
    }
    p->nsent++;
    if (p->nreceived != 0xFF) {
        p->received[p->nreceived] = d;
    }
    p->nreceived++;
    return d;
}

s32 _padWaitAck(void) {
    gPadIrqRegs->status = ~0x80;
    if (padSioRegs->status & 0x80) {
        do {
            if (chkRC2wait()) {
                return 0;
            }
        } while (padSioRegs->status & 0x80);
    }
    padSioRegs->control |= 0x10;
    return 1;
}

void _padWaitRXready(void) {
    while (!(padSioRegs->status & 2)) {
    }
}
