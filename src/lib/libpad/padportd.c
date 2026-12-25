#include "common.h"

typedef struct Pd_hrect { u8 p[0xC]; s32 wC; struct Pd_hrect *w10; u8 p14[0x1C]; u8 *w30; u8 p34[8]; u8 *w3C, *w40; u8 p44[0x19]; u8 b5D[6]; u8 p63[0x8D]; } Pd_hrect;
extern s32 gPadIsOn_hrect asm("gPadIsOn");
extern s32 gPadActsAllowed_hrect asm("gPadActsAllowed");
extern void _padInitDirSeq_hrect(void) asm("_padInitDirSeq");
extern Pd_hrect gPadPorts_hrect[] asm("gPadPorts");
extern void _padNextPortDir_hrect(void) asm("_padNextPortDir");
extern void _padClearInfoDir_hrect(void) asm("_padClearInfoDir");
extern void _padGetTxdDir_hrect(void) asm("_padGetTxdDir");
extern void _padCurrLimitDir_hrect(void) asm("_padCurrLimitDir");
extern void _padInfoToPortDir_hrect(void) asm("_padInfoToPortDir");
extern void _padPortToInfoDir_hrect(void) asm("_padPortToInfoDir");
extern void _padClearCmdDir_hrect(void) asm("_padClearCmdDir");
extern void *gPadStepFail_hrect asm("gPadStepFail");
extern void *_padFuncClrInfo_hrect asm("_padFuncClrInfo");
extern void *_padFuncGetTxd_hrect asm("_padFuncGetTxd");
extern void *_padFuncCurrLimit_hrect asm("_padFuncCurrLimit");
extern void *_padFuncPort2Info_hrect asm("_padFuncPort2Info");
extern void *_padFuncInfoOfPort_hrect asm("_padFuncInfoOfPort");
extern void *_padFuncClrCmd_hrect asm("_padFuncClrCmd");
extern Pd_hrect *_padInfoDir_hrect asm("_padInfoDir");
extern void bzero_hrect(void *, s32) asm("bzero");
extern u8 gPadSent_hrect[] asm("gPadSent");
extern u8 gPadReceived_hrect[] asm("gPadReceived");
extern void _padSetVsyncParam_hrect(void) asm("_padSetVsyncParam");
void PadInitDirect(u8 *a, u8 *b) {
    s32 i, j;
    Pd_hrect *p;
    gPadIsOn_hrect = 0;
    gPadActsAllowed_hrect = 0;
    _padInitDirSeq_hrect();
    p = gPadPorts_hrect;
    gPadStepFail_hrect = _padNextPortDir_hrect;
    _padFuncClrInfo_hrect = _padClearInfoDir_hrect;
    _padFuncGetTxd_hrect = _padGetTxdDir_hrect;
    _padFuncCurrLimit_hrect = _padCurrLimitDir_hrect;
    _padFuncPort2Info_hrect = _padInfoToPortDir_hrect;
    _padFuncInfoOfPort_hrect = _padPortToInfoDir_hrect;
    _padInfoDir_hrect = p;
    _padFuncClrCmd_hrect = _padClearCmdDir_hrect;
    bzero_hrect(p, 0x1E0);
    p[0].w30 = a;
    p[1].w30 = b;
    for (i = 0; i < 2; i++, p++) {
        u8 *q;
        p->wC = 0;
        p->w10 = p;
        p->w30[0] = 0xFF;
        p->w30[1] = 0;
        p->w3C = &gPadReceived_hrect[i * 0x23];
        p->w40 = &gPadSent_hrect[i * 0x23];
        q = p->b5D;
        for (j = 5; j >= 0; j--) {
            *q++ = 0xFF;
        }
    }
    if (a && b) { /* FAKE: both branches the same; keeps a and b out of $s0 */
    _padSetVsyncParam_hrect();
    gPadIsOn_hrect = 1;
    } else {
    _padSetVsyncParam_hrect();
    gPadIsOn_hrect = 1;
    }
}

void _padClearInfoDir(u8 *arg0) {
    s32 fill;
    s32 i;
    u8 *p;
    if (arg0[0x49] != 0) {
        p = arg0 + 0x5D;
        fill = 0xFF;
        i = 5;
        arg0[0x49] = 0;
        arg0[0x46] = 0;
        *(s16 *)(arg0 + 0xE6) = 0;
        *(s32 *)(arg0 + 0x14) = 0;
        *(s32 *)(arg0 + 0x18) = 0;
        arg0[0xE3] = 0;
        arg0[0xE4] = 0;
        *(s16 *)(arg0 + 0xE6) = 0;
        arg0[0xE9] = 0;
        arg0[0xEA] = 0;
        *(s32 *)arg0 = 0;
        *(s32 *)(arg0 + 4) = 0;
        *(s32 *)(arg0 + 8) = 0;
        do {
            *p = fill;
            i -= 1;
            p += 1;
        } while (i >= 0);
    }
}

typedef struct { u8 b0, m, n, len, b4; } Act_h71EC;
typedef struct Pd_h71EC { u16 *w0; Act_h71EC *w4; u8 *w8; struct Pd_h71EC *wC, *w10; void (*w14)(); s32 (*w18)(); u8 p1C[0xC]; u8 *w28, *w2C, *w30; u8 b34, b35, b36, b37, b38, b39; u8 *w3C; u8 *w40; u8 b44, b45, b46, b47, b48, b49, b4A; s32 w4C; u8 b50; u8 p51[6]; u8 b57[6]; u8 b5D[6]; u8 b63[0x80]; u8 bE3, bE4, bE5; u16 hE6; u8 bE8, bE9, bEA, bEB; u16 hEC, hEE; } Pd_h71EC;
typedef struct { volatile u8 b0, b1, b2, b3; volatile u16 h4, h6, h8, hA, hC, hE; } Sio_h71EC;
extern Pd_h71EC gPadPorts_h71EC[] asm("gPadPorts");
extern s32 gPadRetries_h71EC[] asm("gPadRetries");
extern s32 _padSioChan_h71EC asm("_padSioChan");
extern s32 gPadStep_h71EC asm("gPadStep");
extern s32 gPadLastPort_h71EC asm("gPadLastPort");
extern Sio_h71EC *gPadSioRegs_h71EC asm("gPadSioRegs");
extern void _padFailDir_h71EC(Pd_h71EC *, s32) asm("_padFailDir");
extern void _padClearCmdDir_h71EC(Pd_h71EC *) asm("_padClearCmdDir");
extern s32 _padInitSioMode_h71EC(Pd_h71EC *) asm("_padInitSioMode");
void _padNextPortDir(s32 r) {
    s32 t;
    Pd_h71EC *q;

    do {
        q = &gPadPorts_h71EC[_padSioChan_h71EC];
        if (r != -9) {
            if (r == 0) {
                gPadRetries_h71EC[_padSioChan_h71EC] = 0;
            } else {
                _padFailDir_h71EC(q, r);
                _padClearCmdDir_h71EC(q);
            }
        }
        gPadStep_h71EC = 0;
        gPadSioRegs_h71EC->hA = 0;
        _padSioChan_h71EC++;
        t = gPadLastPort_h71EC < _padSioChan_h71EC ? 1 : _padInitSioMode_h71EC(&gPadPorts_h71EC[_padSioChan_h71EC]);
        r = 0xFFFF;
    } while (t == 0);
}

void _padClearCmdDir(u8 *p) {
    u8 v = p[0x37];
    p[0x37] = 0;
    p[0x38] = v;
}

typedef struct { u8 p0[0x28]; u8 *w28, *w2C; s32 w30; u8 b34, b35, b36, b37; u8 p38[0xD]; u8 b45; u8 p46[0x11]; u8 b57[6]; } Pd_h72F0;

s32 _padGetTxdDir(Pd_h72F0 *p) {
    s32 i = p->b45 - 3;
    switch (p->b37) {
    case 0:
        if (i < 6 && p->b57[i] == 0) {
            return 0;
        }
        return i < p->b34 ? p->w28[i] : 0;
    case 0x4D:
        return i < p->b36 ? p->w2C[i] : 0xFF;
    default:
        return i < p->b36 ? p->w2C[i] : 0;
    }
}

typedef struct { u8 b0, m, n, len, b4; } Act_h73AC;
typedef struct Pd_h73AC { u16 *w0; Act_h73AC *w4; u8 *w8; struct Pd_h73AC *wC, *w10; void (*w14)(); s32 (*w18)(); u8 p1C[0xC]; u8 *w28, *w2C, *w30; u8 b34, b35, b36, b37, b38, b39; u8 *w3C; u8 *w40; u8 b44, b45, b46, b47, b48, b49, b4A; s32 w4C; u8 b50; u8 p51[6]; u8 b57[6]; u8 b5D[6]; u8 b63[0x80]; u8 bE3, bE4, bE5; u16 hE6; u8 bE8, bE9, bEA, bEB; u16 hEC, hEE; } Pd_h73AC;
typedef struct { volatile u8 b0, b1, b2, b3; volatile u16 h4, h6, h8, hA, hC, hE; } Sio_h73AC;
extern void bzero_h73AC(void *, s32) asm("bzero");
extern s32 gPadCurrentUsed_h73AC asm("gPadCurrentUsed");
void _padCurrLimitDir(Pd_h73AC *p) {
    s32 i, j, n, hit, mask, t;
    u8 *a, *b;

    bzero_h73AC(p->b57, 6);
    if (p->hE6 != 0 && p->w28 != 0) {
        n = p->b34 < 7 ? p->b34 : 6;
        for (i = 0; i < p->bE9; i++) {
            hit = 0;
            mask = p->w4[i].n != 0 ? 0xFF : 1;
            a = p->b5D;
            b = p->w28;
            for (j = 0; j < n; a++, j++, b++) {
                if (*a == i && (*b & mask)) {
                    hit = 1;
                    break;
                }
            }
            if (hit) {
                t = gPadCurrentUsed_h73AC + p->w4[i].len;
                if (t < 0x3D) {
                    gPadCurrentUsed_h73AC = t;
                } else {
                    hit = 0;
                }
            }
            if (hit) {
                a = p->b5D;
                b = p->b57;
                for (j = 0; j < n; j++, b++) {
                    if (*a++ == i) {
                        *b = 1;
                    }
                }
            }
        }
    } else if ((p->bE8 == 4 || p->bE8 == 5 || p->bE8 == 7) && p->hE6 == 0 && p->b34 >= 2) {
        if ((p->w28[0] & 0xC0) == 0x40 && (p->w28[1] & 1) && gPadCurrentUsed_h73AC + 10 < 0x3D) {
            p->b57[0] = p->b57[1] = 1;
            gPadCurrentUsed_h73AC += 10;
        }
    } else if (p->bE8 == 3) {
        p->b57[0] = 1;
    } else if (p->hE6 == 0) {
        for (j = 0; j < 6; j++) {
            p->b57[j] = 1;
        }
    }
}

extern u8 gPadPorts[];
s32 _padInfoToPortDir(u8 *p) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (p == gPadPorts + i * 0xF0) {
            return (i + 1) * 0x10;
        }
    }
    return 0xFF;
}

extern u8 gPadPorts[];
u8 *_padPortToInfoDir(s32 port) {
    u8 *p = gPadPorts;
    if (port & 0xF0) {
        p += 0xF0;
    }
    return p;
}
