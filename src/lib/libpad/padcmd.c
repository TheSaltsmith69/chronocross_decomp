#include "pad.h"

void _padSetAct(PadPort *p, u8 *act, s32 len) {
    p->actData = act;
    p->nactData = len;
}

void _padSetCmd(PadPort *p, s32 cmd, u8 *buf, s32 len) {
    p->command = cmd;
    p->data = buf;
    p->ndata = len;
}

void _padSendAtLoadInfo(PadPort *p) {
    switch (p->step) {
    case 2:
        _padCmdStatus(p);
        break;
    case 3:
        _padCmdMode(p, p->mode);
        break;
    case 4:
        _padCmdComb(p, p->number);
        break;
    }
}

s32 _padRecvAtLoadInfo(PadPort *p) {
    u16 v;
    s32 n;

    switch (p->step) {
    case 2:
        if (p->received[7] != 0) {
            return 0;
        }
        if (p->nmodes == p->received[3] && p->mode == p->received[4] && p->nacts == p->received[5] && p->ncombs == p->received[6]) {
            p->check = 0;
        } else {
            p->check = 0xFFFF;
        }
        p->nmodes = p->received[3];
        p->mode = p->received[4];
        p->modeId = 0;
        p->nacts = p->received[5];
        p->ncombs = p->received[6];
        p->combsSize = 0;
        if (p->check != 0) {
            return 0;
        }
        p->unusedEB = 0;
        break;
    case 3:
        if (p->received[2] != 0) {
            goto zero;
        }
        if (p->received[3] != 0) {
            goto zero;
        }
        p->modeId = v = p->received[5] + (p->received[4] << 8);
        if (p->check != v) {
            p->check = v;
        zero:
            return 0;
        }
        p->check = 0xFFFF;
        p->unusedEB = 0;
        p->number = 0;
        break;
    case 4:
        if (p->received[2] != 0) {
            goto zero;
        }
        if (p->received[3] != 0) {
            goto zero;
        }
        n = p->combsSize;
        n += 8;
        n += (p->received[4] + 3) & 0x1FC;
        p->combsSize = n;
        if (++p->number < p->ncombs) {
            goto zero;
        }
        if (_padGetActSize(p) > 0x80) {
            _padFuncClrInfo(p);
            p->step = 0xFE;
            p->state = 2;
            goto zero;
        }
        if (p->check != p->combsSize) {
            p->check = p->combsSize;
            p->number = 0;
            p->combsSize = 0;
            return 0;
        }
        p->check = 0;
        p->unusedEB = 0;
        p->step = 0xFF;
        _padLoadActInfo(p, (s32)p->info);
        p->step = 2;
        goto zero;
    }
    return 1;
}

s32 _padGetActSize(PadPort *p) {
    s32 a = ((p->nmodes + 1) >> 1) << 2;
    s32 b = ((p->nacts * 5 + 3) & 0xFFC) + 4;
    return a + b + p->combsSize;
}

s32 _padLoadActInfo(PadPort *p, s32 n) {
    s32 a;
    if (n == 0 || p->acts != 0 || _padFuncIsBusy(p) != 0) {
        return 0;
    }
    a = ((n + 3) >> 2) * 4;
    p->state = 4;
    p->modes = (u16 *)a;
    p->step = 1;
    p->number = 0;
    p->send = _padSendActInfo;
    p->receive = _padRecvActInfo;
    a += ((p->nmodes + 1) >> 1) * 4;
    p->acts = (PadAct *)a;
    a += (p->nacts * 5 + 3) & 0xFFC;
    p->combs = (PadComb *)a;
    return 1;
}

void _padSendActInfo(PadPort *p) {
    switch (p->step) {
    case 2:
        _padCmdMode(p, p->number);
        break;
    case 3:
        _padCmdAct(p, p->number);
        break;
    case 4:
        if (p->nleft == 0) {
            _padCmdComb(p, p->number);
        } else {
            _padCmdCombMore(p);
        }
        break;
    }
}

s32 _padRecvActInfo(PadPort *p) {
    PadAct *a;
    PadComb *q;
    u8 *s;
    s32 n;

    switch (p->step) {
    case 2:
        if (p->received[2] != 0 || p->received[3] != 0) {
            return 0;
        }
        p->modes[p->number] = p->received[5] + (p->received[4] << 8);
        if (p->check != p->modes[p->number]) {
            p->check = p->modes[p->number];
            return 0;
        }
        p->check = 0;
        p->unusedEB = 0;
        p->number++;
        if (p->number < p->nmodes) {
            return 0;
        }
        p->number = 0;
        break;
    case 3:
        if (p->received[2] != 0 || p->received[3] != 0) {
            return 0;
        }
        a = &p->acts[p->number];
        if (a->func == p->received[4] && a->sub == low7(((volatile u8 *)p->received)[5]) && a->size == p->received[6] && a->current == p->received[7] && a->isMore == bit7(p->received[5])) {
            p->check = 0;
        } else {
            p->check = 0xFFFF;
        }
        a->func = p->received[4];
        a->sub = low7(p->received[5]);
        a->size = p->received[6];
        a->current = p->received[7];
        a->isMore = bit7(p->received[5]);
        if (p->check != 0) {
            return 0;
        }
        p->unusedEB = 0;
        p->number++;
        if (p->number < p->nacts) {
            return 0;
        }
        p->number = 0;
        p->nleft = 0;
        break;
    case 4:
        if (p->received[2] != 0) {
            p->nleft = 0;
            return 0;
        }
        q = p->combs + p->number;
        if (p->nleft == 0) {
            n = 3;
            q->n = p->nleft = p->received[4];
            s = p->received + 5;
            if (p->number == 0) {
                gPadActPointer = q->acts = (u8 *)(p->combs + p->ncombs);
            } else {
                gPadActPointer = q->acts = q[-1].acts + ((q[-1].n + 3) & 0x1FC);
            }
        } else {
            n = 5;
            s = p->received + 3;
        }
        for (n--; n != -1; n--) {
            if (p->nleft == 0) {
                break;
            }
            if (gPadActPointer >= &p->nmodes) {
                p->number = 0;
                p->nleft = 0;
                return 0;
            }
            if (*gPadActPointer != *s) {
                p->check = 0xFFFF;
            }
            *gPadActPointer++ = *s++;
            p->nleft--;
        }
        if (p->nleft != 0) {
            return 0;
        }
        if (p->check != 0) {
            p->check = 0;
            p->nleft = 0;
            return 0;
        }
        p->number++;
        if (p->number >= p->ncombs) {
            p->state = 6;
            p->step = 0xFE;
            p->unusedEB = 0;
            return 0;
        }
        p->nleft = 0;
        p->unusedEB = 0;
        return 0;
    }
    return 1;
}

s32 _padSetActAlign(PadPort *p, void *data) {
    if (_padFuncIsBusy(p) != 0) {
        return 0;
    }
    p->step = 1;
    p->send = _padSendActAlign;
    p->newAlign = data;
    p->receive = _padRecvActAlign;
    return 1;
}

void _padSendActAlign(PadPort *p) {
    p->command = PAD_SET_ALIGN;
    p->ndata = 6;
    p->data = p->newAlign;
}

s32 _padRecvActAlign(PadPort *p) {
    s32 i, j, n, k;
    u8 *q;
    for (i = 0; i < p->nacts; i++) {
        q = p->newAlign;
        k = 0;
        for (j = 5; j >= 0; j--) {
            if (*q++ == i) {
                k++;
            }
        }
        n = p->acts[i].size;
        q = p->newAlign;
        if (n == 0) {
            n = 1;
        }
        for (j = 0; j < 6; j++) {
            if (*q++ == i) {
                if (k < n) {
                    p->actAlign[j] = 0xFF;
                    k--;
                } else {
                    p->actAlign[j] = i;
                }
            }
        }
    }
    p->step = 0xFE;
    return 0;
}

s32 _padSetMainMode(p, mode, lock) PadPort *p; u8 mode; u8 lock; {
    if (_padFuncIsBusy(p) != 0) {
        return 0;
    }
    p->step = 1;
    p->send = _padSendMainMode;
    p->receive = _padRecvMainMode;
    p->mainMode = mode;
    p->lock = lock;
    p->sameMode = mode == p->mode;
    return 1;
}

void _padSendMainMode(PadPort *arg0)
{
  unsigned int new_var;
  u8 temp_v1;
  temp_v1 = arg0->step;
  switch (temp_v1)
  {
    case 2:
      new_var = arg0->step;
      arg0->command = PAD_SET_MAIN_MODE;
      arg0->data = &arg0->mainMode;
      arg0->ndata = new_var;
      return;

    case 3:
      arg0->command = PAD_SET_ALIGN;
      arg0->data = arg0->actAlign;
      arg0->ndata = 6U;
      return;

  }

}

s32 _padRecvMainMode(PadPort *p) {
    if (p->sameMode != 0) {
        if (p->step == 2) {
            return 1;
        }
        p->step = 0xFE;
    } else {
        _padFuncClrInfo();
    }
    return 0;
}

void _padCmdParaMode(PadPort *p, s32 mode) {
    p->command = PAD_CONFIG;
    p->data = &p->param;
    p->param = mode;
    p->ndata = 1;
}

void _padCmdStatus(PadPort *p) {
    p->command = PAD_STATUS;
    p->data = 0;
    p->ndata = 0;
}

void _padCmdMode(PadPort *p, s32 mode) {
    p->command = PAD_MODE_ID;
    p->data = &p->param;
    p->param = mode;
    p->ndata = 1;
}

void _padCmdAct(PadPort *p, s32 mode) {
    p->command = PAD_ACT_INFO;
    p->data = &p->param;
    p->param = mode;
    p->ndata = 1;
}

void _padCmdComb(PadPort *p, s32 mode) {
    p->command = PAD_COMB_INFO;
    p->data = &p->param;
    p->param = mode;
    p->ndata = 1;
}

void _padCmdCombMore(PadPort *p) {
    p->command = PAD_COMB_MORE;
    p->data = 0;
    p->ndata = 0;
}
