#include "common.h"

typedef struct {
    u8 sync, ready, c;
} CdlIntr;

extern volatile CdlIntr Intr;
extern s32 alarm_time;
extern s32 alarm_count;
extern char *alarm_name[]; /* an array or struct member: a plain variable is loaded differently */
extern u8 sync_result[];
extern u8 ready_result[];
extern u8 data_result[];
extern void (*CD_cbsync)();
extern void (*CD_cbready)();
extern s32 CD_debug;
extern s32 CD_status;
extern s32 CD_status1;
extern s32 CD_nopen;
extern u8 CD_pos[];
extern u8 CD_mode;
extern u8 CD_com;
extern char *CD_comstr[];
extern char *CD_intstr[];
extern s32 gCdSetsStatus[];
extern s32 gCdWaitsFirst[];
extern s32 gCdHasComplete[];
extern s32 gCdParamCounts[];
extern volatile u8 *gCdReg0;
extern volatile u8 *gCdReg1;
extern volatile u8 *gCdReg2;
extern volatile u8 *gCdReg3;
extern volatile u32 *gCdDelay;
extern char gCdInitId[];
extern volatile u32 *gCdDmaChcr;

s32 VSync(s32);
s32 CheckCallback();
s32 ResetCallback();
s32 InterruptCallback(s32, void *);
s32 puts(char *);
s32 printfStub(); /* printf */
void CD_flush();
void CD_callback(void);

static __inline__ void copy_result(u8 *d, u8 *s, s32 n) {
    if (d) {
        for (n--; n != -1; n--) {
            *d++ = *s++;
        }
    }
}

static __inline__ void set_alarm(char *name) {
    alarm_time = VSync(-1) + 960;
    alarm_count = 0;
    alarm_name[0] = name;
}

static __inline__ s32 get_alarm(void) {
    if (alarm_time < VSync(-1) || alarm_count++ > 0x3C0000) {
        puts("CD timeout: ");
        printfStub("%s:(%s) Sync=%s, Ready=%s\n", alarm_name[0], CD_comstr[CD_com], CD_intstr[Intr.sync],
                      CD_intstr[Intr.ready]);
        CD_flush();
        return -1;
    }
    return 0;
}

s32 getintr(void) {
    volatile u8 r;
    volatile u8 res[8];
    s32 i, j;
    s32 err = 0;

    *gCdReg0 = 1;
    r = *gCdReg3 & 7;
    if (r == 0) {
        return 0;
    }
    while (r != (*gCdReg3 & 7)) {
        r = *gCdReg3 & 7;
    }
    for (i = 0; i < 8; i++) {
        if (!(*gCdReg0 & 0x20)) {
            break;
        }
        res[i] = *gCdReg1;
    }
    for (j = i; j < 8; j++) {
        res[j] = 0;
    }
    *gCdReg0 = 1;
    *gCdReg3 = 7;
    *gCdReg2 = 7;
    if (r != 3 || gCdHasComplete[CD_com]) {
        if (!(CD_status & 0x10) && (res[0] & 0x10)) {
            CD_nopen++;
        }
        CD_status = res[0];
        CD_status1 = res[1];
        err = CD_status & 0x1D;
    }
    if (r == 5) {
        if (CD_debug > 2) {
            printfStub("DiskError: ");
            if (CD_debug > 2) {
                printfStub("com=%s,code=(%02x:%02x)\n", CD_comstr[CD_com], CD_status, CD_status1);
            }
        }
    }
    switch (r) {
    case 3:
        if (err) {
            Intr.sync = 5;
            copy_result(sync_result, (u8 *)res, 8);
            return 2;
        }
        if (gCdSetsStatus[CD_com]) {
            Intr.sync = 3;
            copy_result(sync_result, (u8 *)res, 8);
            return 1;
        }
        Intr.sync = 2;
        copy_result(sync_result, (u8 *)res, 8);
        return 2;
    case 2:
        Intr.sync = err ? 5 : 2;
        copy_result(sync_result, (u8 *)res, 8);
        return 2;
    case 1:
        if (err && i == 1) {
            err = 0;
        }
        Intr.ready = err ? 5 : 1;
        copy_result(ready_result, (u8 *)res, 8);
        *gCdReg0 = 0;
        *gCdReg3 = 0;
        return 4;
    case 4:
        Intr.ready = Intr.c = 4;
        copy_result(data_result, (u8 *)res, 8);
        copy_result(ready_result, (u8 *)res, 8);
        return 4;
    case 5:
        Intr.sync = Intr.ready = 5;
        copy_result(sync_result, (u8 *)res, 8);
        copy_result(ready_result, (u8 *)res, 8);
        return 6;
    default:
        puts("CDROM: unknown intr");
        printfStub("(%d)\n\0\0\0" /* FAKE: zero word before the jump table */, r);
        return 0;
    }
}

static __inline__ void callback(void) {
    u8 r;
    s32 i;

    if (CheckCallback()) {
        r = *gCdReg0 & 3;
        while ((i = getintr()) != 0) {
            if ((i & 4) && CD_cbready) {
                CD_cbready(Intr.ready, ready_result);
            }
            if ((i & 2) && CD_cbsync) {
                CD_cbsync(Intr.sync, sync_result);
            }
        }
        *gCdReg0 = r;
    }
}

s32 CD_sync(s32 mode, u8 *res) {
    s32 s;

    set_alarm("CD_sync");
    do {
        if (get_alarm()) {
            return -1;
        }
        callback();
        s = Intr.sync;
        if (s == 2 || s == 5) {
            Intr.sync = 2;
            copy_result(res, sync_result, 8);
            return s;
        }
    } while (mode == 0);
    return 0;
}

s32 CD_ready(s32 mode, u8 *res) {
    s32 s;

    set_alarm("CD_ready");
    while (1) {
        if (get_alarm()) {
            return -1;
        }
        callback();
        s = Intr.c;
        if (s) {
            Intr.c = 0;
            copy_result(res, data_result, 8);
            return s;
        }
        s = Intr.ready;
        if (s) {
            Intr.ready = 0;
            copy_result(res, ready_result, 8);
            return s;
        }
        if (mode) {
            return 0;
        }
    }
}

s32 CD_cw(u8 com, u8 *p, u8 *res, s32 async) {
    s32 i;

    if (CD_debug > 1) {
        printfStub("%s...\n", CD_comstr[com]);
    }
    if (gCdParamCounts[com] && p == 0) {
        if (CD_debug > 0) {
            printfStub("%s: no param\n", CD_comstr[com]);
        }
        return -2;
    }
    CD_sync(0, 0);
    if (com == 2) {
        for (i = 0; i < 4; i++) {
            CD_pos[i] = p[i];
        }
    }
    if (com == 14) {
        CD_mode = p[0];
    }
    Intr.sync = 0;
    if (gCdWaitsFirst[com]) {
        Intr.ready = 0;
    }
    *gCdReg0 = 0;
    for (i = 0; i < gCdWaitsFirst[com + 64]; i++) {
        *gCdReg2 = p[i];
    }
    CD_com = com;
    *gCdReg1 = com;
    if (async) {
        return 0;
    }
    set_alarm("CD_cw");
    while (Intr.sync == 0) {
        if (get_alarm()) {
            return -1;
        }
        callback();
    }
    copy_result(res, sync_result, 8);
    return Intr.sync == 5 ? -1 : 0;
}

const char rcsid_bios[] = "$Id: bios.c,v 1.86 1997/03/28 07:42:42 makoto Exp yos $";

extern s8 *gCdReg0_b7 asm("gCdReg0");
extern u8 *gCdReg1_b7 asm("gCdReg1");
extern u8 *gCdReg2_b7 asm("gCdReg2");
extern u8 *gCdReg3_b7 asm("gCdReg3");

s32 CD_vol(u8 *arg0) {
    *gCdReg0_b7 = 2;
    *gCdReg2_b7 = *(u8 *)arg0;
    *gCdReg3_b7 = *(u8 *)(arg0 + 1);
    *gCdReg0_b7 = 3;
    *gCdReg1_b7 = *(u8 *)(arg0 + 2);
    *gCdReg2_b7 = *(u8 *)(arg0 + 3);
    *gCdReg3_b7 = 0x20;
    return 0;
}

__inline__ void CD_flush(void) {
    *gCdReg0 = 1;
    while (*gCdReg3 & 7) {
        *gCdReg0 = 1;
        *gCdReg3 = 7;
        *gCdReg2 = 7;
    }
    Intr.ready = Intr.c = 0;
    Intr.sync = 2;
    *gCdReg0 = 0;
    *gCdReg3 = 0;
    *gCdDelay = 0x1325;
}

typedef struct { u8 p[0x180]; u16 h180, h182; u8 p1[0x26]; u16 h1AA; u8 p2[4]; u16 h1B0, h1B2; u8 p3[4]; u16 h1B8, h1BA; } Sp_htvol;
extern volatile u8 *gCdReg0_htvol asm("gCdReg0");
extern volatile u8 *gCdReg3_htvol asm("gCdReg3");
extern volatile u8 *gCdReg2_htvol asm("gCdReg2");
extern volatile u8 *gCdReg1_htvol asm("gCdReg1");
extern volatile u32 *gCdDelay_htvol asm("gCdDelay");
extern volatile u32 *gCdComDelay_htvol asm("gCdComDelay");
extern volatile u32 *gCdDpcr_htvol asm("gCdDpcr");
extern volatile u32 *gCdDmaMadr_htvol asm("gCdDmaMadr");
extern volatile u32 *gCdDmaBcr_htvol asm("gCdDmaBcr");
extern volatile u32 *gCdDmaChcr_htvol asm("gCdDmaChcr");
extern volatile Sp_htvol *gCdSpuRegs_htvol asm("gCdSpuRegs");
s32 CD_initvol(void) {
    u8 v[4];

    if (gCdSpuRegs_htvol->h1B8 == 0 && gCdSpuRegs_htvol->h1BA == 0) {
        gCdSpuRegs_htvol->h180 = 0x3FFF;
        gCdSpuRegs_htvol->h182 = 0x3FFF;
    }
    gCdSpuRegs_htvol->h1B0 = 0x3FFF;
    gCdSpuRegs_htvol->h1B2 = 0x3FFF;
    gCdSpuRegs_htvol->h1AA = 0xC001;
    v[0] = v[2] = 0x80;
    v[1] = v[3] = 0;
    *gCdReg0_htvol = 2;
    *gCdReg2_htvol = v[0];
    *gCdReg3_htvol = v[1];
    *gCdReg0_htvol = 3;
    *gCdReg1_htvol = v[2];
    *gCdReg2_htvol = v[3];
    *gCdReg3_htvol = 0x20;
    return 0;
}

__inline__ void CD_initintr(void) {
    CD_cbready = 0;
    CD_cbsync = 0;
    CD_status1 = 0;
    CD_status = 0;
    ResetCallback();
    InterruptCallback(2, CD_callback);
}

s32 CD_init(void) {
    puts("CD_init:");
    printfStub("addr=%08x\n", gCdInitId);
    CD_com = 0;
    CD_mode = 0;
    CD_initintr();
    CD_flush();
    CD_cw(1, 0, 0, 0);
    if (CD_status & 0x10) {
        CD_cw(1, 0, 0, 0);
    }
    if (CD_cw(10, 0, 0, 0)) {
        return -1;
    }
    if (CD_cw(12, 0, 0, 0)) {
        return -1;
    }
    if (CD_sync(0, 0) != 2) {
        return -1;
    }
    return 0;
}

s32 CD_datasync(s32 mode) {
    set_alarm("CD_datasync");
    while (1) {
        if (get_alarm()) {
            return -1;
        }
        if (!(*gCdDmaChcr & 0x1000000)) {
            return 0;
        }
        if (mode) {
            return 1;
        }
    }
}

const s32 bios_rodata_pad[3] = {0};

extern volatile u8 *gCdReg0_hctor asm("gCdReg0");
extern volatile u8 *gCdReg3_hctor asm("gCdReg3");
extern volatile u8 *gCdReg2_hctor asm("gCdReg2");
extern volatile u8 *gCdReg1_hctor asm("gCdReg1");
extern volatile u32 *gCdDelay_hctor asm("gCdDelay");
extern volatile u32 *gCdComDelay_hctor asm("gCdComDelay");
extern volatile u32 *gCdDpcr_hctor asm("gCdDpcr");
extern volatile u32 *gCdDmaMadr_hctor asm("gCdDmaMadr");
extern volatile u32 *gCdDmaBcr_hctor asm("gCdDmaBcr");
extern volatile u32 *gCdDmaChcr_hctor asm("gCdDmaChcr");
s32 CD_getsector(u32 a, u32 n) {
    *gCdReg0_hctor = 0;
    *gCdReg3_hctor = 0x80;
    *gCdComDelay_hctor = 0x20943;
    *gCdDelay_hctor = 0x1323;
    *gCdDpcr_hctor |= 0x8000;
    *gCdDmaMadr_hctor = a;
    *gCdDmaBcr_hctor = n | 0x10000;
    while (!(*gCdReg0_hctor & 0x40)) {
    }
    *gCdDmaChcr_hctor = 0x11000000;
    while (*gCdDmaChcr_hctor & 0x01000000) {
    }
    *gCdDelay_hctor = 0x1325;
    return 0;
}

extern volatile u8 *gCdReg0_htor2 asm("gCdReg0");
extern volatile u8 *gCdReg3_htor2 asm("gCdReg3");
extern volatile u8 *gCdReg2_htor2 asm("gCdReg2");
extern volatile u8 *gCdReg1_htor2 asm("gCdReg1");
extern volatile u32 *gCdDelay_htor2 asm("gCdDelay");
extern volatile u32 *gCdComDelay_htor2 asm("gCdComDelay");
extern volatile u32 *gCdDpcr_htor2 asm("gCdDpcr");
extern volatile u32 *gCdDmaMadr_htor2 asm("gCdDmaMadr");
extern volatile u32 *gCdDmaBcr_htor2 asm("gCdDmaBcr");
extern volatile u32 *gCdDmaChcr_htor2 asm("gCdDmaChcr");
s32 CD_getsector2(u32 a, u32 n) {
    volatile u32 t;

    *gCdReg0_htor2 = 0;
    *gCdReg3_htor2 = 0x80;
    *gCdComDelay_htor2 = 0x21020843;
    *gCdDelay_htor2 = 0x1325;
    *gCdDpcr_htor2 |= 0x8000;
    *gCdDmaMadr_htor2 = a;
    *gCdDmaBcr_htor2 = n | 0x10000;
    while (!(*gCdReg0_htor2 & 0x40)) {
    }
    *gCdDmaChcr_htor2 = 0x11400100;
    t = *gCdDmaChcr_htor2;
    return 0;
}

extern s32 gCdTestParams_b9 asm("gCdTestParams");

void CD_set_test_parmnum(s32 arg0) {
    gCdTestParams_b9 = arg0;
}

typedef void (*F_64284_h4DD4)(u8, u8 *);
typedef void (*F_64280_h4DD4)(u8, u8 *);
extern volatile u8 *gCdReg0_h4DD4 asm("gCdReg0");
extern s32 getintr_h4DD4(void) asm("getintr");
extern F_64284_h4DD4 CD_cbready_h4DD4 asm("CD_cbready");
extern F_64280_h4DD4 CD_cbsync_h4DD4 asm("CD_cbsync");
typedef struct { volatile u8 sync, ready, c; } IntrT_h4DD4;
extern IntrT_h4DD4 Intr_h4DD4 asm("Intr");
extern u8 ready_result_h4DD4[] asm("ready_result");
extern u8 sync_result_h4DD4[] asm("sync_result");
void CD_callback(void) {
    u8 a = *gCdReg0_h4DD4 & 3;
    s32 r;

    while ((r = getintr_h4DD4()) != 0) {
        if ((r & 4) && CD_cbready_h4DD4 != 0) {
            CD_cbready_h4DD4(Intr_h4DD4.ready, ready_result_h4DD4);
        }
        if ((r & 2) && CD_cbsync_h4DD4 != 0) {
            CD_cbsync_h4DD4(Intr_h4DD4.sync, sync_result_h4DD4);
        }
    }
    *gCdReg0_h4DD4 = a;
}
asm("nop\nnop");
