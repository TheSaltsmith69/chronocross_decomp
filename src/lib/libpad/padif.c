#include "pad.h"

void _padStepSelect(PadPort *p) {
    s32 r = _padFuncSendAuto(p);
    u8 *q = p->received;
    gPadSelectResult = r;
    *q = 0;
    _padExchangeData(p, -2);
}

s32 _padStepCommand(PadPort *p) {
    if (_padSioChan == gPadFirstPort && gPadHooksOn != 0) {
        gPadCommandHook2();
        gPadCommandHook1();
    }
    if (gPadSelectResult != 0) {
        _padFuncSendAuto(p->slots);
        _padFuncSendAuto(p->slots + 1);
    }
    if (*(volatile u8 *)&p->command != 0) {
        return _padExchangeHead(p, p->command);
    }
    return _padExchangeHead(p, 0x42);
}

s32 _padStepId(PadPort *p) {
    s32 r;
    s32 t;
    if (gPadSelectResult != 0) {
        _padFuncSendAuto(p->slots + 2);
        _padFuncSendAuto(p->slots + 3);
    }
    r = _padExchangeHead(p, p->command == 0 ? gPadActsAllowed : 0);
    if (r < 0) {
        return r;
    }
    t = (r & 0xF) * 2;
    gPadBytesLeft = t;
    if (t == 0) {
        gPadBytesLeft = 0x20;
    }
    return 0;
}

s32 _padStepReady(PadPort *p) {
    s32 r;
    gPadSendsActs = gPadActsAllowed != 0 && *p->received >> 4 == 8 && p->command == 0;
    if (gPadSendsActs == 0) {
        _padFuncCurrLimit(p);
    }
    r = _padExchangeHead(p, _padFuncGetTxd(p, gPadSendsActs) & 0xFF);
    return r == 0x5A || r == 0 || r < 0 ? r : -4;
}

s32 _padStepData(PadPort *p) {
    s32 i, m, r, n;
    PadPort *q;

    if (gPadSendsActs) {
        _padFuncCurrLimit(p);
    }
    m = gPadSendsActs;
    if (m) {
        for (i = -1; i < 4; i++) {
            if (--gPadBytesLeft <= 0) {
                break;
            }
            if (i >= 0) {
                _padFuncCurrLimit(p->slots + i);
            }
            r = _padExchangeHead(p, _padFuncGetTxd(p, 1) & 0xFF);
            if (r < 0) {
                return r;
            }
            setRC2wait(0x3C);
            if (_padWaitAck() == 0) {
                return -3;
            }
        }
    }
    n = _padSioChan == 0;
    q = 0;
    while (gPadBytesLeft >= 2 && gPadRetries[n] >= 0) {
        if (gPadRetries[n] > 0) {
            q = _padInfoDir[n].slots + gPadRetries[n] - 1;
            _padFuncRecvAuto(q);
        }
        switch (gPadRetries[n]) {
        case 4:
            gPadRetries[n] = 3;
            break;
        case 3:
            _padFuncRecvAuto(q - 1);
            gPadRetries[n] = 1;
            break;
        case 0:
        case 1:
            q = &_padInfoDir[n];
            _padFuncRecvAuto(q);
            _padFuncClrCmd(q);
            gPadRetries[n] = -1;
            break;
        }
        r = _padExchangeData(p, _padFuncGetTxd(p, m) & 0xFF);
        if (r < 0) {
            return r;
        }
        setRC2wait(0x3C);
        if (_padWaitAck() == 0) {
            return -3;
        }
        gPadBytesLeft--;
    }
    while (--gPadBytesLeft > 0) {
        r = _padExchangeData(p, _padFuncGetTxd(p, m) & 0xFF);
        if (r < 0) {
            return r;
        }
        if (gPadSioRegs2->baud != 0x22) {
            setRC2wait(0x3C);
            if (_padWaitAck() == 0) {
                return -3;
            }
        }
    }
    _padWaitRXready();
    p->received[(*(volatile u8 *)&p->nreceived)++] = gPadSioRegs2->data;
    gPadStepFail(0);
    return 0;
}
__asm__(".word 0, 0, 0");
