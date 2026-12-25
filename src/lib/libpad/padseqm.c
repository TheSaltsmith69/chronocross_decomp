#include "pad.h"

void _padInitMtapSeq(void) {
    _padFuncSendAuto = _padSendSeqMtap;
    _padFuncIsBusy = _padIsBusyMtap;
    _padFuncRecvAuto = _padRecvSeqMtap;
}

s32 _padSendSeqMtap(PadPort *p) {
    s32 i;
    PadPort *q;

    if (p->slots == 0) {
        if (p->lastCommand != 0) {
            if (D_80344520[_padSioChan] != 0 && p->lastCommand != PAD_CONFIG) {
                p->command = p->lastCommand;
                p->lastCommand = 0;
            }
            return 0;
        }
        q = p->plug->slots;
        for (i = 0; i < 4; i++, q++) {
            if ((q->command == PAD_CONFIG || q->lastCommand == PAD_CONFIG) && *q->data == 1) {
                return 0;
            }
        }
    }
    if (*p->received == 0xF3 && (p->type == 0 || (p->step == 0xFF && p->state != 2))) {
        _padCmdParaMode(p, 0);
    } else if (*p->received == 0xF3 && p->state == 2 && p->type != 8) {
        _padFuncClrInfo(p);
    } else {
        switch (p->step) {
        case 0:
            break;
        case 1:
            _padCmdParaMode(p, 1);
            break;
        case 0xFF:
            if (p->type == 8) {
                q = p->slots;
                if (q != 0) {
                    for (i = 0; i < 4; i++, q++) {
                        if (q->step == 1) {
                            _padSendSeqMtap(q);
                            return 0;
                        }
                    }
                    return 1;
                }
            }
            break;
        case 0xFE:
            if (p->state != 2) {
                _padCmdParaMode(p, 0);
            } else {
                p->command = 0;
            }
            break;
        default:
            if (p->send != 0) {
                p->send(p);
            } else {
                _padSendAtLoadInfo(p);
            }
            break;
        }
    }
    return 0;
}

void _padRecvSeqMtap(PadPort *p) {
    s32 old, i, r, id;
    u8 *s, *d;

    s = p->received;
    if ((s[0] & 0xF0) == 0) {
        p->buffer[0] = 0xFF;
        p->buffer[1] = 0;
        p->type = 0;
        p->nbuffer = 0;
        _padFuncClrInfo(p);
        return;
    }
    if (p != p->plug) {
        if (s[1] != 0 && s[1] != 0x5A) {
            _padFailMtap(p, 0xFF);
            return;
        }
        if (s[0] >> 4 == 8) {
            _padFailMtap(p, 0xFF);
            return;
        }
    }
    id = p->received[0] >> 4;
    d = p->buffer;
    old = p->type;
    if (p->received[1] == 0x5A) {
        if (old == 8) {
            *d = 0;
        } else if (id != 0xF) {
            p->type = id;
            s = p->received;
            *d++ = 0;
            *d++ = *s++;
            if (p != p->plug) {
                p->nbuffer = 8;
                s++;
                for (i = 2; i < 8; i++) {
                    *d++ = *s++;
                }
            } else if (id == 8) {
                p->nbuffer = 2;
            } else {
                p->nbuffer = p->nreceived;
                s++;
                for (i = 2; i < p->nbuffer; i++) {
                    *d++ = *s++;
                }
            }
        }
    }
    if ((p->received[1] == 0 && (p->step != 1 || p->send != 0) && p->neverSet == 0) || p->type != old) {
        _padFuncClrInfo(p);
    }
    if (p->slots != 0 || p->command == 0) {
        p->tries = 0;
    }
    if (p->step == 0xFF) {
        return;
    }
    if (p->step > 1 && p->step < 0xFE && *p->received != 0xF3) {
        _padFuncClrInfo(p);
        return;
    }
    if (p->type == 8) {
        if (p->step != 0) {
            p->step++;
            return;
        }
    } else if (p->step != 0) {
        r = p == p->plug ? p->command : p->lastCommand;
        if (r == 0) {
            return;
        }
    }
    switch (p->step) {
    case 0:
        if (p->slots == 0 && p->command != 0) {
            return;
        }
        if (p->type == 8 && p->slots != 0 && *p->slots->received == 0xFF) {
            p->state = 2;
            p->step = 0xFF;
        } else {
            p->state = 1;
            p->step++;
        }
        break;
    case 1:
        p->number = 0;
        p->step++;
        break;
    case 0xFE:
        p->step++;
        break;
    case 0xFF:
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

void _padFailMtap(PadPort *p, s32 m) {
    s32 id, i;
    PadPort *q;

    id = *p->received >> 4;
    if (p->type != 8 && id == 8 && p == p->plug) {
        p->type = id;
        p->buffer[0] = 0xFF;
        p->buffer[1] = 0x80;
        p->nbuffer = 2;
    }
    if (p->type == 8) {
        q = p->slots;
        if (q != 0) {
            for (i = 0; i < 4; i++) {
                _padFailMtap(q++, -1);
            }
        }
    }
    q = p->plug->slots;
    if (p->slots != 0 && p->command == 0) {
        if (q++->lastCommand != 0 || q++->lastCommand != 0 || q++->lastCommand != 0 || q++->lastCommand != 0) {
            if (p->tries == 0) {
                p->tries = 1;
            }
            return;
        }
    }
    q = p->plug->slots;
    if (p->slots == 0 && p->lastCommand == 0) {
        if (p->plug->command != 0 || q++->lastCommand != 0 || q++->lastCommand != 0 || q++->lastCommand != 0 || q++->lastCommand != 0) {
            if (p->tries == 0) {
                p->tries = 1;
            }
            return;
        }
    }
    p->nfails++;
    p->lastCommand2 = p->lastCommand;
    p->lastCommand = p->command;
    p->command = 0;
    if (p->step != 0) {
        if (p->step == 1) {
            if (p->tries < 0xB && p->type != 8) {
                p->tries++;
                return;
            }
            if (p->modeId != 0) {
                if (p->tries < 0x15) {
                    p->tries++;
                    return;
                }
                _padFuncClrInfo(p);
            }
            p->state = 2;
            if (p->type != 8) {
                if (p->slots != 0) {
                    p->lastCommand = 0;
                    p->command = 0;
                }
                p->step = 0xFF;
            } else {
                p->step = 0xFE;
            }
            return;
        }
        if (p->tries < 0xB) {
            p->tries++;
            return;
        }
    }
    if (p->state != 0) {
        p->buffer[0] = 0xFF;
        p->buffer[1] = 0;
        p->type = 0;
        p->nbuffer = 0;
        _padFuncClrInfo(p);
    }
    if (id != 8) {
        if (p->type == 8) {
            p->type = 0;
            p->buffer[1] = 0;
        }
    } else if (p->slots != 0) {
        p->type = id;
        p->buffer[1] = 0x80;
    }
}

s32 _padIsBusyMtap(PadPort *p) {
    s32 i;
    PadPort *q;
    if (p->modeId == 0) {
        return 1;
    }
    if (p->slots != 0) {
        if (p->step != 0xFF) {
            return 1;
        }
        q = p->plug->slots;
        for (i = 0; i < 4; i++, q++) {
            if (q->step != 0xFF && q->step != 0) {
                return 1;
            }
        }
        return 0;
    }
    i = 0;
    if (p->plug->step != 0xFF || p->step != 0xFF) {
        i = 1;
    }
    return i;
}
