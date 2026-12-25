#include "pad.h"

void _padInitDirSeq(void) {
    _padFuncSendAuto = _padSendSeqDir;
    _padFuncIsBusy = _padIsBusyDir;
    _padFuncRecvAuto = _padRecvSeqDir;
}

s32 _padSendSeqDir(PadPort *p) {
    if (*p->received == 0xF3) {
        if (p->type == 0) {
            _padCmdParaMode(p, 0);
            return 0;
        } else if (p->step == 0xFF) {
            _padCmdParaMode(p, 0);
            return 0;
        }
        if (p->state == 2) {
            _padFuncClrInfo(p);
        }
    }
    switch (p->step) {
    case 0:
        return 0;
    case 1:
        _padCmdParaMode(p, 1);
        break;
    case 0xFE:
        _padCmdParaMode(p, 0);
        break;
    case 0xFF:
        return 0;
    default:
        if (p->send != 0) {
            p->send(p);
        } else {
            _padSendAtLoadInfo(p);
        }
        break;
    }
    return 0;
}

void _padRecvSeqDir(PadPort *p) {
    s32 old, i, r;
    u8 id;

    id = *p->received;
    if ((id & 0xF0) == 0) {
        p->buffer[0] = 0xFF;
        p->buffer[1] = 0;
        p->type = 0;
        p->nbuffer = 0;
        _padFuncClrInfo();
        return;
    }
    old = p->type;
    p->type = id >> 4;
    if (p->type == 0xF) {
        p->type = old;
    } else {
        p->buffer[0] = 0;
        p->buffer[1] = p->received[0];
        p->nbuffer = p->nreceived;
        for (i = 2; i < p->nreceived; i++) {
            p->buffer[i] = p->received[i];
        }
    }
    if ((p->received[1] == 0 && (p->step != 1 || p->send != 0) && p->neverSet == 0) || p->type != old) {
        _padFuncClrInfo(p);
    }
    p->tries = 0;
    if (p->step == 0xFF) {
        return;
    }
    if (p->step != 0 && p->command == 0) {
        return;
    }
    if (p->step > 1 && p->step < 0xFE && *p->received != 0xF3) {
        _padFuncClrInfo(p);
        return;
    }
    switch (p->step) {
    case 0:
        p->state = 1;
        p->step++;
        break;
    case 1:
        p->number = 0;
        p->step++;
        break;
    case 0xFE:
        p->step = 0xFF;
        break;
    default:
        if (p->receive != 0) {
            p->step += p->receive(p);
        } else {
            p->step += _padRecvAtLoadInfo(p);
        }
        break;
    }
}

void _padFailDir(PadPort *p) {
    p->nfails++;
    if (p->step != 0) {
        if (p->step == 1) {
            if (p->tries < 0xB) {
                p->tries++;
                return;
            }
            p->state = 2;
            p->step = 0xFF;
            return;
        }
        if (p->tries < 0xB) {
            p->tries++;
            return;
        }
        if (p->state != 0) {
            _padFuncClrInfo(p);
        }
    }
    if (*p->received != 0xF3) {
        p->buffer[0] = 0xFF;
        p->buffer[1] = 0;
        p->type = 0;
        p->nbuffer = 0;
    }
}

s32 _padIsBusyDir(PadPort *p) {
    if (p->modeId == 0 || p->step != 0xFF) {
        return 1;
    }
    return 0;
}
