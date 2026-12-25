#include "common.h"

extern void (*CD_cbsync)();
extern void (*CD_cbready)();
extern void (*CD_cbread)();
extern s32 CD_read_dma_mode;
extern s32 printfStub(char *);
extern char gCdInitFailedText[];

s32 cdInitTry(void);
void def_cbsync(void);
void def_cbready(void);
void def_cbread(void);
s32 CD_init(void);
s32 CD_initvol(void);
void DeliverEvent(u32, s32);

s32 CdInit(void) {
    s32 i = 4;
    do {
loop:
    if (cdInitTry() == 1) {
        CD_cbsync = def_cbsync;
        CD_cbready = def_cbready;
        CD_cbread = def_cbread;
        CD_read_dma_mode = 0;
        return 1;
    }
    } while (0);
    switch (--i) {
    default:
        goto loop;
    case -1:
        break;
    }
    printfStub(gCdInitFailedText);
    return 0;
}

s32 cdInitTry(void) {
    if (CD_init() != 0) {
        return 0;
    }
    return CD_initvol() == 0;
}

void def_cbsync(void) {
    DeliverEvent(0xF0000003, 0x20);
}

void def_cbready(void) {
    DeliverEvent(0xF0000003, 0x40);
}

void def_cbread(void) {
    DeliverEvent(0xF0000003, 0x40);
}
