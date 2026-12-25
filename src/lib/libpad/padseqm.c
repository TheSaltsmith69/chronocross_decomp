#include "common.h"

extern void *_padFuncSendAuto;
extern void *_padFuncIsBusy;
extern void *_padFuncRecvAuto;
s32 _padSendSeqMtap();
s32 _padIsBusyMtap();
void _padRecvSeqMtap();
void _padInitMtapSeq(void) {
    _padFuncSendAuto = _padSendSeqMtap;
    _padFuncIsBusy = _padIsBusyMtap;
    _padFuncRecvAuto = _padRecvSeqMtap;
}

typedef struct { u8 b0, m, n, len, b4; } Act_h7B78;
typedef struct Pd_h7B78 { u16 *w0; Act_h7B78 *w4; u8 *w8; struct Pd_h7B78 *wC, *w10; void (*w14)(); s32 (*w18)(); u8 p1C[0xC]; u8 *w28, *w2C, *w30; u8 b34, b35, b36, b37, b38, b39; u8 *w3C; u8 *w40; u8 b44, b45, b46, b47, b48, b49, b4A; s32 w4C; u8 b50; u8 p51[6]; u8 b57[6]; u8 b5D[6]; u8 b63[0x80]; u8 bE3, bE4, bE5; u16 hE6; u8 bE8, bE9, bEA, bEB; u16 hEC, hEE; } Pd_h7B78;
typedef struct { volatile u8 b0, b1, b2, b3; volatile u16 h4, h6, h8, hA, hC, hE; } Sio_h7B78;
extern void (*_padFuncClrInfo_h7B78)(Pd_h7B78 *) asm("_padFuncClrInfo");
extern void _padCmdParaMode_h7B78(Pd_h7B78 *, s32) asm("_padCmdParaMode");
extern void _padSendAtLoadInfo_h7B78(Pd_h7B78 *) asm("_padSendAtLoadInfo");
extern s32 _padSioChan_h7B78 asm("_padSioChan");
extern s32 D_80344520_h7B78[] asm("D_80344520");
s32 _padSendSeqMtap(Pd_h7B78 *p) {
    s32 i;
    Pd_h7B78 *q;

    if (p->wC == 0) {
        if (p->b38 != 0) {
            if (D_80344520_h7B78[_padSioChan_h7B78] != 0 && p->b38 != 0x43) {
                p->b37 = p->b38;
                p->b38 = 0;
            }
            return 0;
        }
        q = p->w10->wC;
        for (i = 0; i < 4; i++, q++) {
            if ((q->b37 == 0x43 || q->b38 == 0x43) && *q->w2C == 1) {
                return 0;
            }
        }
    }
    if (*p->w3C == 0xF3 && (p->bE8 == 0 || (p->b46 == 0xFF && p->b49 != 2))) {
        _padCmdParaMode_h7B78(p, 0);
    } else if (*p->w3C == 0xF3 && p->b49 == 2 && p->bE8 != 8) {
        _padFuncClrInfo_h7B78(p);
    } else {
        switch (p->b46) {
        case 0:
            break;
        case 1:
            _padCmdParaMode_h7B78(p, 1);
            break;
        case 0xFF:
            if (p->bE8 == 8) {
                q = p->wC;
                if (q != 0) {
                    for (i = 0; i < 4; i++, q++) {
                        if (q->b46 == 1) {
                            _padSendSeqMtap(q);
                            return 0;
                        }
                    }
                    return 1;
                }
            }
            break;
        case 0xFE:
            if (p->b49 != 2) {
                _padCmdParaMode_h7B78(p, 0);
            } else {
                p->b37 = 0;
            }
            break;
        default:
            if (p->w14 != 0) {
                p->w14(p);
            } else {
                _padSendAtLoadInfo_h7B78(p);
            }
            break;
        }
    }
    return 0;
}

typedef struct { u8 b0, m, n, len, b4; } Act_h7DE8;
typedef struct Pd_h7DE8 { u16 *w0; Act_h7DE8 *w4; u8 *w8; struct Pd_h7DE8 *wC, *w10; void (*w14)(); s32 (*w18)(); u8 p1C[0xC]; u8 *w28, *w2C, *w30; u8 b34, b35, b36, b37, b38, b39; u8 *w3C; u8 *w40; u8 b44, b45, b46, b47, b48, b49, b4A; s32 w4C; u8 b50; u8 p51[6]; u8 b57[6]; u8 b5D[6]; u8 b63[0x80]; u8 bE3, bE4, bE5; u16 hE6; u8 bE8, bE9, bEA, bEB; u16 hEC, hEE; } Pd_h7DE8;
typedef struct { volatile u8 b0, b1, b2, b3; volatile u16 h4, h6, h8, hA, hC, hE; } Sio_h7DE8;
extern void (*_padFuncClrInfo_h7DE8)(Pd_h7DE8 *) asm("_padFuncClrInfo");
extern void _padFailMtap_h7DE8(Pd_h7DE8 *, s32) asm("_padFailMtap");
extern s32 _padRecvAtLoadInfo_h7DE8(Pd_h7DE8 *) asm("_padRecvAtLoadInfo");
void _padRecvSeqMtap(Pd_h7DE8 *p) {
    s32 old, i, r, id;
    u8 *s, *d;

    s = p->w3C;
    if ((s[0] & 0xF0) == 0) {
        p->w30[0] = 0xFF;
        p->w30[1] = 0;
        p->bE8 = 0;
        p->b35 = 0;
        _padFuncClrInfo_h7DE8(p);
        return;
    }
    if (p != p->w10) {
        if (s[1] != 0 && s[1] != 0x5A) {
            _padFailMtap_h7DE8(p, 0xFF);
            return;
        }
        if (s[0] >> 4 == 8) {
            _padFailMtap_h7DE8(p, 0xFF);
            return;
        }
    }
    id = p->w3C[0] >> 4;
    d = p->w30;
    old = p->bE8;
    if (p->w3C[1] == 0x5A) {
        if (old == 8) {
            *d = 0;
        } else if (id != 0xF) {
            p->bE8 = id;
            s = p->w3C;
            *d++ = 0;
            *d++ = *s++;
            if (p != p->w10) {
                p->b35 = 8;
                s++;
                for (i = 2; i < 8; i++) {
                    *d++ = *s++;
                }
            } else if (id == 8) {
                p->b35 = 2;
            } else {
                p->b35 = p->b44;
                s++;
                for (i = 2; i < p->b35; i++) {
                    *d++ = *s++;
                }
            }
        }
    }
    if ((p->w3C[1] == 0 && (p->b46 != 1 || p->w14 != 0) && p->b50 == 0) || p->bE8 != old) {
        _padFuncClrInfo_h7DE8(p);
    }
    if (p->wC != 0 || p->b37 == 0) {
        p->b4A = 0;
    }
    if (p->b46 == 0xFF) {
        return;
    }
    if (p->b46 > 1 && p->b46 < 0xFE && *p->w3C != 0xF3) {
        _padFuncClrInfo_h7DE8(p);
        return;
    }
    if (p->bE8 == 8) {
        if (p->b46 != 0) {
            p->b46++;
            return;
        }
    } else if (p->b46 != 0) {
        r = p == p->w10 ? p->b37 : p->b38;
        if (r == 0) {
            return;
        }
    }
    switch (p->b46) {
    case 0:
        if (p->wC == 0 && p->b37 != 0) {
            return;
        }
        if (p->bE8 == 8 && p->wC != 0 && *p->wC->w3C == 0xFF) {
            p->b49 = 2;
            p->b46 = 0xFF;
        } else {
            p->b49 = 1;
            p->b46++;
        }
        break;
    case 1:
        p->b47 = 0;
        p->b46++;
        break;
    case 0xFE:
        p->b46++;
        break;
    case 0xFF:
        break;
    default:
        if (p->w18 != 0) {
            p->b46 += p->w18(p);
        } else {
            p->b46 += _padRecvAtLoadInfo_h7DE8(p);
        }
        break;
    }
}

typedef struct { u8 b0, m, n, len, b4; } Act_h81D0;
typedef struct Pd_h81D0 { u16 *w0; Act_h81D0 *w4; u8 *w8; struct Pd_h81D0 *wC, *w10; void (*w14)(); s32 (*w18)(); u8 p1C[0xC]; u8 *w28, *w2C, *w30; u8 b34, b35, b36, b37, b38, b39; u8 *w3C; u8 *w40; u8 b44, b45, b46, b47, b48, b49, b4A; s32 w4C; u8 b50; u8 p51[6]; u8 b57[6]; u8 b5D[6]; u8 b63[0x80]; u8 bE3, bE4, bE5; u16 hE6; u8 bE8, bE9, bEA, bEB; u16 hEC, hEE; } Pd_h81D0;
typedef struct { volatile u8 b0, b1, b2, b3; volatile u16 h4, h6, h8, hA, hC, hE; } Sio_h81D0;
extern void (*_padFuncClrInfo_h81D0)(Pd_h81D0 *) asm("_padFuncClrInfo");
static __inline__ s32 any_h81D0(Pd_h81D0 *q) {
    if (q++->b38 != 0 || q++->b38 != 0 || q++->b38 != 0 || q++->b38 != 0) {
        return 1;
    }
    return 0;
}
void _padFailMtap(Pd_h81D0 *p, s32 m) {
    s32 id, i;
    Pd_h81D0 *q;

    id = *p->w3C >> 4;
    if (p->bE8 != 8 && id == 8 && p == p->w10) {
        p->bE8 = id;
        p->w30[0] = 0xFF;
        p->w30[1] = 0x80;
        p->b35 = 2;
    }
    if (p->bE8 == 8) {
        q = p->wC;
        if (q != 0) {
            for (i = 0; i < 4; i++) {
                _padFailMtap(q++, -1);
            }
        }
    }
    q = p->w10->wC;
    if (p->wC != 0 && p->b37 == 0) {
        if (q++->b38 != 0 || q++->b38 != 0 || q++->b38 != 0 || q++->b38 != 0) {
            if (p->b4A == 0) {
                p->b4A = 1;
            }
            return;
        }
    }
    q = p->w10->wC;
    if (p->wC == 0 && p->b38 == 0) {
        if (p->w10->b37 != 0 || q++->b38 != 0 || q++->b38 != 0 || q++->b38 != 0 || q++->b38 != 0) {
            if (p->b4A == 0) {
                p->b4A = 1;
            }
            return;
        }
    }
    p->w4C++;
    p->b39 = p->b38;
    p->b38 = p->b37;
    p->b37 = 0;
    if (p->b46 != 0) {
        if (p->b46 == 1) {
            if (p->b4A < 0xB && p->bE8 != 8) {
                p->b4A++;
                return;
            }
            if (p->hE6 != 0) {
                if (p->b4A < 0x15) {
                    p->b4A++;
                    return;
                }
                _padFuncClrInfo_h81D0(p);
            }
            p->b49 = 2;
            if (p->bE8 != 8) {
                if (p->wC != 0) {
                    p->b38 = 0;
                    p->b37 = 0;
                }
                p->b46 = 0xFF;
            } else {
                p->b46 = 0xFE;
            }
            return;
        }
        if (p->b4A < 0xB) {
            p->b4A++;
            return;
        }
    }
    if (p->b49 != 0) {
        p->w30[0] = 0xFF;
        p->w30[1] = 0;
        p->bE8 = 0;
        p->b35 = 0;
        _padFuncClrInfo_h81D0(p);
    }
    if (id != 8) {
        if (p->bE8 == 8) {
            p->bE8 = 0;
            p->w30[1] = 0;
        }
    } else if (p->wC != 0) {
        p->bE8 = id;
        p->w30[1] = 0x80;
    }
}

typedef struct Pd_h851C { u8 p[0xC]; struct Pd_h851C *wC, *w10; u8 p1[0x32]; u8 b46; u8 p47[0x9F]; u16 hE6; u8 pE8[8]; } Pd_h851C;

s32 _padIsBusyMtap(Pd_h851C *p) {
    s32 i;
    Pd_h851C *q;
    if (p->hE6 == 0) {
        return 1;
    }
    if (p->wC != 0) {
        if (p->b46 != 0xFF) {
            return 1;
        }
        q = p->w10->wC;
        for (i = 0; i < 4; i++, q++) {
            if (q->b46 != 0xFF && q->b46 != 0) {
                return 1;
            }
        }
        return 0;
    }
    i = 0;
    if (p->w10->b46 != 0xFF || p->b46 != 0xFF) {
        i = 1;
    }
    return i;
}
