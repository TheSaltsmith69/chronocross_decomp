#include "common.h"

extern u8 CD_status;
extern u8 CD_mode;
extern u8 CD_com;
extern u8 CD_pos[];
extern s32 CD_debug;
extern char *CD_comstr[];
extern char gCdNoneText[];
extern char *CD_intstr[];
extern void (*CD_cbsync)();
extern void (*CD_cbready)();
extern s32 gCdNeedsParam[];
extern s32 CD_cw(u8, u8 *, u8 *, s32);

void CD_initintr(void);
s32 CD_init(void);
s32 CD_initvol(void);
void CD_flush(void);
s32 CD_sync(s32, u8 *);
s32 CD_ready(s32, u8 *);
void CD_vol(void *);
s32 CD_getsector(void *, s32);
s32 CD_getsector2(void *, s32);
void DMACallback(s32, void (*)(void));
s32 CD_datasync(s32);

s32 CdStatus(void) {
    return CD_status;
}

s32 CdMode(void) {
    return CD_mode;
}

s32 CdLastCom(void) {
    return CD_com;
}

u8 *CdLastPos(void) {
    return CD_pos;
}

s32 CdReset(s32 mode) {
    if (mode == 2) {
        CD_initintr();
        return 1;
    }
    if (CD_init() != 0) {
        return 0;
    }
    if (mode == 1) {
        if (CD_initvol() != 0) {
            return 0;
        }
    }
    return 1;
}

void CdFlush(void) {
    CD_flush();
}

s32 CdSetDebug(s32 level) {
    s32 old = CD_debug;
    CD_debug = level;
    return old;
}

char *CdComstr(u8 com) {
    if (com >= 0x1C) {
        return gCdNoneText;
    }
    return CD_comstr[com];
}

char *CdIntstr(u8 intr) {
    if (intr >= 7) {
        return gCdNoneText;
    }
    return CD_intstr[intr];
}

s32 CdSync(s32 mode, u8 *result) {
    return CD_sync(mode, result);
}

s32 CdReady(s32 mode, u8 *result) {
    return CD_ready(mode, result);
}

void (*CdSyncCallback(void (*func)()))() {
    void (*old)() = CD_cbsync;
    CD_cbsync = func;
    return old;
}

void (*CdReadyCallback(void (*func)()))() {
    void (*old)() = CD_cbready;
    CD_cbready = func;
    return old;
}

static __inline__ s32 ctl_CdControl(u8 com, u8 *param, u8 *result, s32 mode) {
    void (*old)() = CD_cbsync;
    s32 i;
    for (i = 3; i != -1; i--) {
        CD_cbsync = 0;
        if (com != 1 && (CD_status & 0x10)) {
            CD_cw(1, 0, 0, 0);
        }
        if (param && gCdNeedsParam[com]) {
            if (CD_cw(2, param, result, 0)) {
                continue;
            }
        }
        CD_cbsync = old;
        if (CD_cw(com, param, result, 0) == 0) {
            return 0;
        }
    }
    CD_cbsync = old;
    return -1;
}

s32 CdControl(u8 com, u8 *param, u8 *result) {
    return ctl_CdControl(com, param, result, 0) + 1;
}

static __inline__ s32 ctl_CdControlF(u8 com, u8 *param, u8 *result, s32 mode) {
    void (*old)() = CD_cbsync;
    s32 i;
    for (i = 3; i != -1; i--) {
        CD_cbsync = 0;
        if (com != 1 && (CD_status & 0x10)) {
            CD_cw(1, 0, 0, 0);
        }
        if (param && gCdNeedsParam[com]) {
            if (CD_cw(2, param, 0, 0)) {
                continue;
            }
        }
        CD_cbsync = old;
        if (CD_cw(com, param, 0, 1) == 0) {
            return 0;
        }
    }
    CD_cbsync = old;
    return -1;
}

s32 CdControlF(u8 com, u8 *param, u8 *result) {
    return ctl_CdControlF(com, param, result, 1) + 1;
}

static __inline__ s32 ctl_CdControlB(u8 com, u8 *param, u8 *result, s32 mode) {
    void (*old)() = CD_cbsync;
    s32 i;
    for (i = 3; i != -1; i--) {
        CD_cbsync = 0;
        if (com != 1 && (CD_status & 0x10)) {
            CD_cw(1, 0, 0, 0);
        }
        if (param && gCdNeedsParam[com]) {
            if (CD_cw(2, param, result, 0)) {
                continue;
            }
        }
        CD_cbsync = old;
        if (CD_cw(com, param, result, 0) == 0) {
            return 0;
        }
    }
    CD_cbsync = old;
    return -1;
}

s32 CdControlB(u8 com, u8 *param, u8 *result) {
    return ctl_CdControlB(com, param, result, 0) == 0 ? CD_sync(0, result) == 2 : 0;
}

s32 CdMix(void *vol) {
    CD_vol(vol);
    return 1;
}

s32 CdGetSector(void *madr, s32 size) {
    return CD_getsector(madr, size) == 0;
}

s32 CdGetSector2(void *madr, s32 size) {
    return CD_getsector2(madr, size) == 0;
}

void CdDataCallback(void (*func)(void)) {
    DMACallback(3, func);
}

s32 CdDataSync(s32 mode) {
    return CD_datasync(mode);
}
