#include "pad.h"

extern void bzero(void *, s32);
void PadInitDirect(u8 *a, u8 *b) {
    s32 i, j;
    PadPort *p;
    gPadIsOn = 0;
    gPadActsAllowed = 0;
    _padInitDirSeq();
    p = gPadPorts;
    gPadStepFail = _padNextPortDir;
    _padFuncClrInfo = _padClearInfoDir;
    _padFuncGetTxd = _padGetTxdDir;
    _padFuncCurrLimit = _padCurrLimitDir;
    _padFuncPort2Info = _padInfoToPortDir;
    _padFuncInfoOfPort = _padPortToInfoDir;
    _padInfoDir = p;
    _padFuncClrCmd = _padClearCmdDir;
    bzero(p, 0x1E0);
    p[0].buffer = a;
    p[1].buffer = b;
    for (i = 0; i < 2; i++, p++) {
        u8 *q;
        p->slots = 0;
        p->plug = p;
        p->buffer[0] = 0xFF;
        p->buffer[1] = 0;
        p->received = &gPadReceived[i * 0x23];
        p->sent = &gPadSent[i * 0x23];
        q = p->actAlign;
        for (j = 5; j >= 0; j--) {
            *q++ = 0xFF;
        }
    }
    if (a && b) { /* FAKE: both branches the same; keeps a and b out of $s0 */
    _padSetVsyncParam();
    gPadIsOn = 1;
    } else {
    _padSetVsyncParam();
    gPadIsOn = 1;
    }
}

void _padClearInfoDir(PadPort *arg0) {
    s32 fill;
    s32 i;
    u8 *p;
    if (arg0->state != 0) {
        p = arg0->actAlign;
        fill = 0xFF;
        i = 5;
        arg0->state = 0;
        arg0->step = 0;
        arg0->modeId = 0;
        arg0->send = 0;
        arg0->receive = 0;
        arg0->nmodes = 0;
        arg0->mode = 0;
        arg0->modeId = 0;
        arg0->nacts = 0;
        arg0->ncombs = 0;
        arg0->modes = 0;
        arg0->acts = 0;
        arg0->combs = 0;
        do {
            *p = fill;
            i -= 1;
            p += 1;
        } while (i >= 0);
    }
}

void _padNextPortDir(s32 r) {
    s32 t;
    PadPort *q;

    do {
        q = &gPadPorts[_padSioChan];
        if (r != -9) {
            if (r == 0) {
                gPadRetries[_padSioChan] = 0;
            } else {
                _padFailDir(q, r);
                _padClearCmdDir(q);
            }
        }
        gPadStep = 0;
        gPadSioRegs->control = 0;
        _padSioChan++;
        t = gPadLastPort < _padSioChan ? 1 : _padInitSioMode(&gPadPorts[_padSioChan]);
        r = 0xFFFF;
    } while (t == 0);
}

void _padClearCmdDir(PadPort *p) {
    u8 v = p->command;
    p->command = 0;
    p->lastCommand = v;
}

s32 _padGetTxdDir(PadPort *p) {
    s32 i = p->nsent - 3;
    switch (p->command) {
    case 0:
        if (i < 6 && p->actAllowed[i] == 0) {
            return 0;
        }
        return i < p->nactData ? p->actData[i] : 0;
    case PAD_SET_ALIGN:
        return i < p->ndata ? p->data[i] : 0xFF;
    default:
        return i < p->ndata ? p->data[i] : 0;
    }
}

void _padCurrLimitDir(PadPort *p) {
    s32 i, j, n, hit, mask, t;
    u8 *a, *b;

    bzero(p->actAllowed, 6);
    if (p->modeId != 0 && p->actData != 0) {
        n = p->nactData < 7 ? p->nactData : 6;
        for (i = 0; i < p->nacts; i++) {
            hit = 0;
            mask = p->acts[i].size != 0 ? 0xFF : 1;
            a = p->actAlign;
            b = p->actData;
            for (j = 0; j < n; a++, j++, b++) {
                if (*a == i && (*b & mask)) {
                    hit = 1;
                    break;
                }
            }
            if (hit) {
                t = gPadCurrentUsed + p->acts[i].current;
                if (t < 0x3D) {
                    gPadCurrentUsed = t;
                } else {
                    hit = 0;
                }
            }
            if (hit) {
                a = p->actAlign;
                b = p->actAllowed;
                for (j = 0; j < n; j++, b++) {
                    if (*a++ == i) {
                        *b = 1;
                    }
                }
            }
        }
    } else if ((p->type == 4 || p->type == 5 || p->type == 7) && p->modeId == 0 && p->nactData >= 2) {
        if ((p->actData[0] & 0xC0) == 0x40 && (p->actData[1] & 1) && gPadCurrentUsed + 10 < 0x3D) {
            p->actAllowed[0] = p->actAllowed[1] = 1;
            gPadCurrentUsed += 10;
        }
    } else if (p->type == 3) {
        p->actAllowed[0] = 1;
    } else if (p->modeId == 0) {
        for (j = 0; j < 6; j++) {
            p->actAllowed[j] = 1;
        }
    }
}

s32 _padInfoToPortDir(PadPort *p) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (p == &gPadPorts[i]) {
            return (i + 1) * 0x10;
        }
    }
    return 0xFF;
}

PadPort *_padPortToInfoDir(s32 port) {
    PadPort *p = gPadPorts;
    if (port & 0xF0) {
        p++;
    }
    return p;
}
