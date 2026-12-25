#include "common.h"

extern void *_padFuncSendAuto;
extern void *_padFuncIsBusy;
extern void *_padFuncRecvAuto;
s32 _padSendSeqDir();
s32 _padIsBusyDir();
void _padRecvSeqDir();
void _padInitDirSeq(void) {
    _padFuncSendAuto = _padSendSeqDir;
    _padFuncIsBusy = _padIsBusyDir;
    _padFuncRecvAuto = _padRecvSeqDir;
}

typedef struct { u8 b0, m, n, len, b4; } Act_h76B8;
typedef struct Pd_h76B8 { u16 *w0; Act_h76B8 *w4; u8 *w8; struct Pd_h76B8 *wC, *w10; void (*w14)(); s32 (*w18)(); u8 p1C[0xC]; u8 *w28, *w2C, *w30; u8 b34, b35, b36, b37, b38, b39; u8 *w3C; u8 *w40; u8 b44, b45, b46, b47, b48, b49, b4A; s32 w4C; u8 b50; u8 p51[6]; u8 b57[6]; u8 b5D[6]; u8 b63[0x80]; u8 bE3, bE4, bE5; u16 hE6; u8 bE8, bE9, bEA, bEB; u16 hEC, hEE; } Pd_h76B8;
typedef struct { volatile u8 b0, b1, b2, b3; volatile u16 h4, h6, h8, hA, hC, hE; } Sio_h76B8;
extern void (*_padFuncClrInfo_h76B8)(Pd_h76B8 *) asm("_padFuncClrInfo");
extern void _padCmdParaMode_h76B8(Pd_h76B8 *, s32) asm("_padCmdParaMode");
extern void _padSendAtLoadInfo_h76B8(Pd_h76B8 *) asm("_padSendAtLoadInfo");
s32 _padSendSeqDir(Pd_h76B8 *p) {
    if (*p->w3C == 0xF3) {
        if (p->bE8 == 0) {
            _padCmdParaMode_h76B8(p, 0);
            return 0;
        } else if (p->b46 == 0xFF) {
            _padCmdParaMode_h76B8(p, 0);
            return 0;
        }
        if (p->b49 == 2) {
            _padFuncClrInfo_h76B8(p);
        }
    }
    switch (p->b46) {
    case 0:
        return 0;
    case 1:
        _padCmdParaMode_h76B8(p, 1);
        break;
    case 0xFE:
        _padCmdParaMode_h76B8(p, 0);
        break;
    case 0xFF:
        return 0;
    default:
        if (p->w14 != 0) {
            p->w14(p);
        } else {
            _padSendAtLoadInfo_h76B8(p);
        }
        break;
    }
    return 0;
}

typedef struct { u8 b0, m, n, len, b4; } Act_h77C8;
typedef struct Pd_h77C8 { u16 *w0; Act_h77C8 *w4; u8 *w8; struct Pd_h77C8 *wC, *w10; void (*w14)(); s32 (*w18)(); u8 p1C[0xC]; u8 *w28, *w2C, *w30; u8 b34, b35, b36, b37, b38, b39; u8 *w3C; u8 *w40; u8 b44, b45, b46, b47, b48, b49, b4A; s32 w4C; u8 b50; u8 p51[6]; u8 b57[6]; u8 b5D[6]; u8 b63[0x80]; u8 bE3, bE4, bE5; u16 hE6; u8 bE8, bE9, bEA, bEB; u16 hEC, hEE; } Pd_h77C8;
typedef struct { volatile u8 b0, b1, b2, b3; volatile u16 h4, h6, h8, hA, hC, hE; } Sio_h77C8;
extern void (*_padFuncClrInfo_h77C8)() asm("_padFuncClrInfo");
extern s32 _padRecvAtLoadInfo_h77C8(Pd_h77C8 *) asm("_padRecvAtLoadInfo");
void _padRecvSeqDir(Pd_h77C8 *p) {
    s32 old, i, r;
    u8 id;

    id = *p->w3C;
    if ((id & 0xF0) == 0) {
        p->w30[0] = 0xFF;
        p->w30[1] = 0;
        p->bE8 = 0;
        p->b35 = 0;
        _padFuncClrInfo_h77C8();
        return;
    }
    old = p->bE8;
    p->bE8 = id >> 4;
    if (p->bE8 == 0xF) {
        p->bE8 = old;
    } else {
        p->w30[0] = 0;
        p->w30[1] = p->w3C[0];
        p->b35 = p->b44;
        for (i = 2; i < p->b44; i++) {
            p->w30[i] = p->w3C[i];
        }
    }
    if ((p->w3C[1] == 0 && (p->b46 != 1 || p->w14 != 0) && p->b50 == 0) || p->bE8 != old) {
        _padFuncClrInfo_h77C8(p);
    }
    p->b4A = 0;
    if (p->b46 == 0xFF) {
        return;
    }
    if (p->b46 != 0 && p->b37 == 0) {
        return;
    }
    if (p->b46 > 1 && p->b46 < 0xFE && *p->w3C != 0xF3) {
        _padFuncClrInfo_h77C8(p);
        return;
    }
    switch (p->b46) {
    case 0:
        p->b49 = 1;
        p->b46++;
        break;
    case 1:
        p->b47 = 0;
        p->b46++;
        break;
    case 0xFE:
        p->b46 = 0xFF;
        break;
    default:
        if (p->w18 != 0) {
            p->b46 += p->w18(p);
        } else {
            p->b46 += _padRecvAtLoadInfo_h77C8(p);
        }
        break;
    }
}

extern void (*_padFuncClrInfo_s)(u8 *) asm("_padFuncClrInfo");
void _padFailDir(u8 *p) {
    (*(s32 *)(p + 0x4C))++;
    if (p[0x46] != 0) {
        if (p[0x46] == 1) {
            if (p[0x4A] < 0xB) {
                p[0x4A]++;
                return;
            }
            p[0x49] = 2;
            p[0x46] = 0xFF;
            return;
        }
        if (p[0x4A] < 0xB) {
            p[0x4A]++;
            return;
        }
        if (p[0x49] != 0) {
            _padFuncClrInfo_s(p);
        }
    }
    if (**(u8 **)(p + 0x3C) != 0xF3) {
        (*(u8 **)(p + 0x30))[0] = 0xFF;
        (*(u8 **)(p + 0x30))[1] = 0;
        p[0xE8] = 0;
        p[0x35] = 0;
    }
}

s32 _padIsBusyDir(u8 *p) {
    if (*(u16 *)(p + 0xE6) == 0 || p[0x46] != 0xFF) {
        return 1;
    }
    return 0;
}
