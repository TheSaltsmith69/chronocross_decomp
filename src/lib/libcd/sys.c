#include "common.h"

extern u8 CD_status;
s32 CdStatus(void) {
    return CD_status;
}

extern u8 CD_mode;
s32 CdMode(void) {
    return CD_mode;
}

extern u8 CD_com;
s32 CdLastCom(void) {
    return CD_com;
}

extern u8 CD_pos[];
u8 *CdLastPos(void) {
    return CD_pos;
}

extern void CD_initintr_heset(void) asm("CD_initintr");
extern s32 CD_init_heset(void) asm("CD_init");
extern s32 CD_initvol_heset(void) asm("CD_initvol");
s32 CdReset(s32 mode) {
    if (mode == 2) {
        CD_initintr_heset();
        return 1;
    }
    if (CD_init_heset() != 0) {
        return 0;
    }
    if (mode == 1) {
        if (CD_initvol_heset() != 0) {
            return 0;
        }
    }
    return 1;
}

void CD_flush(void);
void CdFlush(void) {
    CD_flush();
}

extern s32 CD_debug;
s32 CdSetDebug(s32 level) {
    s32 old = CD_debug;
    CD_debug = level;
    return old;
}

extern char *CD_comstr[];
extern char gCdNoneText[];
char *CdComstr(u8 com) {
    if (com >= 0x1C) {
        return gCdNoneText;
    }
    return CD_comstr[com];
}

extern char *CD_intstr[];
char *CdIntstr(u8 intr) {
    if (intr >= 7) {
        return gCdNoneText;
    }
    return CD_intstr[intr];
}

s32 CD_sync(s32, u8 *);
s32 CdSync(s32 mode, u8 *result) {
    return CD_sync(mode, result);
}

s32 CD_ready(s32, u8 *);
s32 CdReady(s32 mode, u8 *result) {
    return CD_ready(mode, result);
}

extern s32 CD_cbsync;
s32 CdSyncCallback(s32 func) {
    s32 old = CD_cbsync;
    CD_cbsync = func;
    return old;
}

extern s32 CD_cbready;
s32 CdReadyCallback(s32 func) {
    s32 old = CD_cbready;
    CD_cbready = func;
    return old;
}

extern void (*CD_cbsync_htrol)() asm("CD_cbsync");
extern s32 gCdNeedsParam_htrol[] asm("gCdNeedsParam");
extern u8 CD_status_htrol asm("CD_status");
extern s32 CD_cw_htrol(u8, u8 *, u8 *, s32) asm("CD_cw");
extern s32 CD_sync_htrol(s32, u8 *) asm("CD_sync");
static __inline__ s32 ctl_CdControl(u8 com, u8 *param, u8 *result, s32 mode) {
    void (*old)() = CD_cbsync_htrol;
    s32 i;
    for (i = 3; i != -1; i--) {
        CD_cbsync_htrol = 0;
        if (com != 1 && (CD_status_htrol & 0x10)) {
            CD_cw_htrol(1, 0, 0, 0);
        }
        if (param && gCdNeedsParam_htrol[com]) {
            if (CD_cw_htrol(2, param, result, 0)) {
                continue;
            }
        }
        CD_cbsync_htrol = old;
        if (CD_cw_htrol(com, param, result, 0) == 0) {
            return 0;
        }
    }
    CD_cbsync_htrol = old;
    return -1;
}
s32 CdControl(u8 com, u8 *param, u8 *result) {
    return ctl_CdControl(com, param, result, 0) + 1;
}

extern void (*CD_cbsync_hrolF)() asm("CD_cbsync");
extern s32 gCdNeedsParam_hrolF[] asm("gCdNeedsParam");
extern u8 CD_status_hrolF asm("CD_status");
extern s32 CD_cw_hrolF(u8, u8 *, u8 *, s32) asm("CD_cw");
extern s32 CD_sync_hrolF(s32, u8 *) asm("CD_sync");
static __inline__ s32 ctl_CdControlF(u8 com, u8 *param, u8 *result, s32 mode) {
    void (*old)() = CD_cbsync_hrolF;
    s32 i;
    for (i = 3; i != -1; i--) {
        CD_cbsync_hrolF = 0;
        if (com != 1 && (CD_status_hrolF & 0x10)) {
            CD_cw_hrolF(1, 0, 0, 0);
        }
        if (param && gCdNeedsParam_hrolF[com]) {
            if (CD_cw_hrolF(2, param, 0, 0)) {
                continue;
            }
        }
        CD_cbsync_hrolF = old;
        if (CD_cw_hrolF(com, param, 0, 1) == 0) {
            return 0;
        }
    }
    CD_cbsync_hrolF = old;
    return -1;
}
s32 CdControlF(u8 com, u8 *param, u8 *result) {
    return ctl_CdControlF(com, param, result, 1) + 1;
}

extern void (*CD_cbsync_hrolB)() asm("CD_cbsync");
extern s32 gCdNeedsParam_hrolB[] asm("gCdNeedsParam");
extern u8 CD_status_hrolB asm("CD_status");
extern s32 CD_cw_hrolB(u8, u8 *, u8 *, s32) asm("CD_cw");
extern s32 CD_sync_hrolB(s32, u8 *) asm("CD_sync");
static __inline__ s32 ctl_CdControlB(u8 com, u8 *param, u8 *result, s32 mode) {
    void (*old)() = CD_cbsync_hrolB;
    s32 i;
    for (i = 3; i != -1; i--) {
        CD_cbsync_hrolB = 0;
        if (com != 1 && (CD_status_hrolB & 0x10)) {
            CD_cw_hrolB(1, 0, 0, 0);
        }
        if (param && gCdNeedsParam_hrolB[com]) {
            if (CD_cw_hrolB(2, param, result, 0)) {
                continue;
            }
        }
        CD_cbsync_hrolB = old;
        if (CD_cw_hrolB(com, param, result, 0) == 0) {
            return 0;
        }
    }
    CD_cbsync_hrolB = old;
    return -1;
}
s32 CdControlB(u8 com, u8 *param, u8 *result) {
    return ctl_CdControlB(com, param, result, 0) == 0 ? CD_sync_hrolB(0, result) == 2 : 0;
}

void CD_vol(void *);
s32 CdMix(void *vol) {
    CD_vol(vol);
    return 1;
}

s32 CD_getsector(void *, s32);
s32 CdGetSector(void *madr, s32 size) {
    return CD_getsector(madr, size) == 0;
}

s32 CD_getsector2(void *, s32);
s32 CdGetSector2(void *madr, s32 size) {
    return CD_getsector2(madr, size) == 0;
}

void DMACallback(s32, void (*)(void));
void CdDataCallback(void (*func)(void)) {
    DMACallback(3, func);
}

s32 CD_datasync(s32);
s32 CdDataSync(s32 mode) {
    return CD_datasync(mode);
}
