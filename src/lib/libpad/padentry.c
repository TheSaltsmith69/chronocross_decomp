#include "pad.h"

s32 _padSetMainMode(PadPort *, u8, u8);

void PadChkVsync(void) {
    _padChkVsync();
}

void PadStartCom(void) {
    _padStartCom();
}

void PadStopCom(void) {
    _padStopCom();
}

/* 1: there is a multitap. */
s32 PadChkMtap(s32 port) {
    if (gPadActsAllowed != 0) {
        return _padInfoDir[port >> 4].type == 8;
    }
    return 0;
}

/* 0: nothing there, 1: finding out what it is, 2: simple controller, 4: reading about the motors, 6: ready. */
u8 PadGetState(s32 port) {
    PadPort *p = _padFuncInfoOfPort(port);

    if (p->command != 0 || p->lastCommand != 0 || (p != p->plug && p->lastCommand2 != 0) || p->buffer[0] != 0) {
        switch (p->state) {
        case 3:
            return 1;
        case 2:
            return 1;
        case 6:
            return 4;
        }
    }
    return p->state;
}

/* What: 1: type, 2: id of the mode, 3: number of the mode, 4: id of mode idx (-1: how many), 100: how often it did not answer. */
s32 PadInfoMode(s32 port, s32 what, s32 idx) {
    PadPort *p = _padFuncInfoOfPort(port);

    switch (what) {
    case 1:
        return p->type;
    case 2:
        return p->modeId;
    case 3:
        return p->mode;
    case 4:
        if (idx < 0) {
            return p->nmodes;
        }
        if (idx < p->nmodes) {
            return p->modes[idx];
        }
        return 0;
    case 100:
        return p->nfails;
    default:
        return 0;
    }
}

/* About a motor; act -1: how many there are. */
u8 PadInfoAct(s32 port, s32 act, s32 what) {
    PadPort *p = _padFuncInfoOfPort(port);

    if (act < 0) {
        return p->nacts;
    }
    if (act < p->nacts) {
        PadAct *a = &p->acts[act];

        switch (what) {
        case 1:
            return a->func;
        case 2:
            return a->sub;
        case 3:
            return a->size;
        case 4:
            return a->current;
        case 5:
            return a->isMore;
        }
    }
    return 0;
}

/* the object's .rodata is padded to 16 bytes after the jump table */
__asm__(".section .rodata\n\t.word 0, 0, 0\n\t.text");

/* Motor i of a combination; i -1: how many are in it, comb -1: how many there are. */
u8 PadInfoComb(s32 port, s32 comb, s32 i) {
    PadPort *p = _padFuncInfoOfPort(port);

    if (comb < 0) {
        return p->ncombs;
    }
    if (comb < p->ncombs) {
        PadComb *c = &p->combs[comb];

        if (i < 0) {
            return c->n;
        }
        if (i < c->n) {
            return c->acts[i];
        }
        return 0;
    }
    return 0;
}

s32 PadSetActAlign(s32 port, u8 *data) {
    return _padSetActAlign(_padFuncInfoOfPort(port), data);
}

s32 PadSetMainMode(s32 port, s32 mode, s32 lock) {
    return _padSetMainMode(_padFuncInfoOfPort(port), mode, lock);
}

void PadSetAct(s32 port, u8 *data, s32 n) {
    _padSetAct(_padFuncInfoOfPort(port), data, n);
}

/* the original object ends with three words of padding after PadSetAct */
__asm__(".word 0, 0, 0");
