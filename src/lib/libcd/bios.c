#include "common.h"

typedef struct {
    u8 sync, ready, c;
} CdlIntr;

extern volatile CdlIntr Intr asm("D_8006455C");
extern s32 alarm_time asm("D_8007E998");
extern s32 alarm_count asm("D_8007E99C");
extern char *alarm_name[] asm("D_8007E9A0"); /* an array or struct member: a plain variable is loaded differently */
extern u8 sync_result[] asm("D_8007E980");
extern u8 ready_result[] asm("D_8007E988");
extern u8 data_result[] asm("D_8007E990");
extern void (*CD_cbsync)() asm("D_80064280");
extern void (*CD_cbready)() asm("D_80064284");
extern s32 CD_debug asm("D_80064288");
extern s32 CD_status asm("D_8006428C");
extern s32 CD_status1 asm("D_80064290");
extern s32 CD_nopen asm("D_80064294");
extern u8 CD_pos[] asm("D_80064298");
extern u8 CD_mode asm("D_8006429C");
extern u8 CD_com asm("D_8006429D");
extern char *CD_comstr[] asm("D_800642A4");
extern char *CD_intstr[] asm("D_80064324");
extern s32 D_80064344[];
extern s32 D_800643C4[];
extern s32 D_80064444[];
extern s32 D_800644C4[];
extern volatile u8 *D_80064544;
extern volatile u8 *D_80064548;
extern volatile u8 *D_8006454C;
extern volatile u8 *D_80064550;
extern volatile u32 *D_80064554;
extern char D_80064560[];
extern volatile u32 *D_80064588;

s32 VSync(s32);
s32 CheckCallback();
s32 ResetCallback();
s32 InterruptCallback(s32, void *);
s32 puts(char *);
s32 func_80043B28(); /* printf */
void CD_flush();
void func_80024DD4(void);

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
        func_80043B28("%s:(%s) Sync=%s, Ready=%s\n", alarm_name[0], CD_comstr[CD_com], CD_intstr[Intr.sync],
                      CD_intstr[Intr.ready]);
        CD_flush();
        return -1;
    }
    return 0;
}

s32 func_80023744(void) {
    volatile u8 r;
    volatile u8 res[8];
    s32 i, j;
    s32 err = 0;

    *D_80064544 = 1;
    r = *D_80064550 & 7;
    if (r == 0) {
        return 0;
    }
    while (r != (*D_80064550 & 7)) {
        r = *D_80064550 & 7;
    }
    for (i = 0; i < 8; i++) {
        if (!(*D_80064544 & 0x20)) {
            break;
        }
        res[i] = *D_80064548;
    }
    for (j = i; j < 8; j++) {
        res[j] = 0;
    }
    *D_80064544 = 1;
    *D_80064550 = 7;
    *D_8006454C = 7;
    if (r != 3 || D_80064444[CD_com]) {
        if (!(CD_status & 0x10) && (res[0] & 0x10)) {
            CD_nopen++;
        }
        CD_status = res[0];
        CD_status1 = res[1];
        err = CD_status & 0x1D;
    }
    if (r == 5) {
        if (CD_debug > 2) {
            func_80043B28("DiskError: ");
            if (CD_debug > 2) {
                func_80043B28("com=%s,code=(%02x:%02x)\n", CD_comstr[CD_com], CD_status, CD_status1);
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
        if (D_80064344[CD_com]) {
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
        *D_80064544 = 0;
        *D_80064550 = 0;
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
        func_80043B28("(%d)\n\0\0\0" /* FAKE: zero word before the jump table */, r);
        return 0;
    }
}

static __inline__ void callback(void) {
    u8 r;
    s32 i;

    if (CheckCallback()) {
        r = *D_80064544 & 3;
        while ((i = func_80023744()) != 0) {
            if ((i & 4) && CD_cbready) {
                CD_cbready(Intr.ready, ready_result);
            }
            if ((i & 2) && CD_cbsync) {
                CD_cbsync(Intr.sync, sync_result);
            }
        }
        *D_80064544 = r;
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
        func_80043B28("%s...\n", CD_comstr[com]);
    }
    if (D_800644C4[com] && p == 0) {
        if (CD_debug > 0) {
            func_80043B28("%s: no param\n", CD_comstr[com]);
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
    if (D_800643C4[com]) {
        Intr.ready = 0;
    }
    *D_80064544 = 0;
    for (i = 0; i < D_800643C4[com + 64]; i++) {
        *D_8006454C = p[i];
    }
    CD_com = com;
    *D_80064548 = com;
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

extern s8 *D_80064544_b7 asm("D_80064544");
extern u8 *D_80064548_b7 asm("D_80064548");
extern u8 *D_8006454C_b7 asm("D_8006454C");
extern u8 *D_80064550_b7 asm("D_80064550");

s32 CD_vol(u8 *arg0) {
    *D_80064544_b7 = 2;
    *D_8006454C_b7 = *(u8 *)arg0;
    *D_80064550_b7 = *(u8 *)(arg0 + 1);
    *D_80064544_b7 = 3;
    *D_80064548_b7 = *(u8 *)(arg0 + 2);
    *D_8006454C_b7 = *(u8 *)(arg0 + 3);
    *D_80064550_b7 = 0x20;
    return 0;
}

__inline__ void CD_flush(void) {
    *D_80064544 = 1;
    while (*D_80064550 & 7) {
        *D_80064544 = 1;
        *D_80064550 = 7;
        *D_8006454C = 7;
    }
    Intr.ready = Intr.c = 0;
    Intr.sync = 2;
    *D_80064544 = 0;
    *D_80064550 = 0;
    *D_80064554 = 0x1325;
}

typedef struct { u8 p[0x180]; u16 h180, h182; u8 p1[0x26]; u16 h1AA; u8 p2[4]; u16 h1B0, h1B2; u8 p3[4]; u16 h1B8, h1BA; } Sp_htvol;
extern volatile u8 *D_80064544_htvol asm("D_80064544");
extern volatile u8 *D_80064550_htvol asm("D_80064550");
extern volatile u8 *D_8006454C_htvol asm("D_8006454C");
extern volatile u8 *D_80064548_htvol asm("D_80064548");
extern volatile u32 *D_80064554_htvol asm("D_80064554");
extern volatile u32 *D_80064578_htvol asm("D_80064578");
extern volatile u32 *D_8006457C_htvol asm("D_8006457C");
extern volatile u32 *D_80064580_htvol asm("D_80064580");
extern volatile u32 *D_80064584_htvol asm("D_80064584");
extern volatile u32 *D_80064588_htvol asm("D_80064588");
extern volatile Sp_htvol *D_80064558_htvol asm("D_80064558");
s32 CD_initvol(void) {
    u8 v[4];

    if (D_80064558_htvol->h1B8 == 0 && D_80064558_htvol->h1BA == 0) {
        D_80064558_htvol->h180 = 0x3FFF;
        D_80064558_htvol->h182 = 0x3FFF;
    }
    D_80064558_htvol->h1B0 = 0x3FFF;
    D_80064558_htvol->h1B2 = 0x3FFF;
    D_80064558_htvol->h1AA = 0xC001;
    v[0] = v[2] = 0x80;
    v[1] = v[3] = 0;
    *D_80064544_htvol = 2;
    *D_8006454C_htvol = v[0];
    *D_80064550_htvol = v[1];
    *D_80064544_htvol = 3;
    *D_80064548_htvol = v[2];
    *D_8006454C_htvol = v[3];
    *D_80064550_htvol = 0x20;
    return 0;
}

__inline__ void CD_initintr(void) {
    CD_cbready = 0;
    CD_cbsync = 0;
    CD_status1 = 0;
    CD_status = 0;
    ResetCallback();
    InterruptCallback(2, func_80024DD4);
}

s32 CD_init(void) {
    puts("CD_init:");
    func_80043B28("addr=%08x\n", D_80064560);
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
        if (!(*D_80064588 & 0x1000000)) {
            return 0;
        }
        if (mode) {
            return 1;
        }
    }
}

const s32 bios_rodata_pad[3] = {0};

extern volatile u8 *D_80064544_hctor asm("D_80064544");
extern volatile u8 *D_80064550_hctor asm("D_80064550");
extern volatile u8 *D_8006454C_hctor asm("D_8006454C");
extern volatile u8 *D_80064548_hctor asm("D_80064548");
extern volatile u32 *D_80064554_hctor asm("D_80064554");
extern volatile u32 *D_80064578_hctor asm("D_80064578");
extern volatile u32 *D_8006457C_hctor asm("D_8006457C");
extern volatile u32 *D_80064580_hctor asm("D_80064580");
extern volatile u32 *D_80064584_hctor asm("D_80064584");
extern volatile u32 *D_80064588_hctor asm("D_80064588");
s32 CD_getsector(u32 a, u32 n) {
    *D_80064544_hctor = 0;
    *D_80064550_hctor = 0x80;
    *D_80064578_hctor = 0x20943;
    *D_80064554_hctor = 0x1323;
    *D_8006457C_hctor |= 0x8000;
    *D_80064580_hctor = a;
    *D_80064584_hctor = n | 0x10000;
    while (!(*D_80064544_hctor & 0x40)) {
    }
    *D_80064588_hctor = 0x11000000;
    while (*D_80064588_hctor & 0x01000000) {
    }
    *D_80064554_hctor = 0x1325;
    return 0;
}

extern volatile u8 *D_80064544_htor2 asm("D_80064544");
extern volatile u8 *D_80064550_htor2 asm("D_80064550");
extern volatile u8 *D_8006454C_htor2 asm("D_8006454C");
extern volatile u8 *D_80064548_htor2 asm("D_80064548");
extern volatile u32 *D_80064554_htor2 asm("D_80064554");
extern volatile u32 *D_80064578_htor2 asm("D_80064578");
extern volatile u32 *D_8006457C_htor2 asm("D_8006457C");
extern volatile u32 *D_80064580_htor2 asm("D_80064580");
extern volatile u32 *D_80064584_htor2 asm("D_80064584");
extern volatile u32 *D_80064588_htor2 asm("D_80064588");
s32 CD_getsector2(u32 a, u32 n) {
    volatile u32 t;

    *D_80064544_htor2 = 0;
    *D_80064550_htor2 = 0x80;
    *D_80064578_htor2 = 0x21020843;
    *D_80064554_htor2 = 0x1325;
    *D_8006457C_htor2 |= 0x8000;
    *D_80064580_htor2 = a;
    *D_80064584_htor2 = n | 0x10000;
    while (!(*D_80064544_htor2 & 0x40)) {
    }
    *D_80064588_htor2 = 0x11400100;
    t = *D_80064588_htor2;
    return 0;
}

extern s32 D_80064528_b9 asm("D_80064528");

void CD_set_test_parmnum(s32 arg0) {
    D_80064528_b9 = arg0;
}

typedef void (*F_64284_h4DD4)(u8, u8 *);
typedef void (*F_64280_h4DD4)(u8, u8 *);
extern volatile u8 *D_80064544_h4DD4 asm("D_80064544");
extern s32 func_80023744_h4DD4(void) asm("func_80023744");
extern F_64284_h4DD4 D_80064284_h4DD4 asm("D_80064284");
extern F_64280_h4DD4 D_80064280_h4DD4 asm("D_80064280");
typedef struct { volatile u8 sync, ready, c; } Intr_h4DD4;
extern Intr_h4DD4 D_8006455C_h4DD4 asm("D_8006455C");
extern u8 D_8007E988_h4DD4[] asm("D_8007E988");
extern u8 D_8007E980_h4DD4[] asm("D_8007E980");
void func_80024DD4(void) {
    u8 a = *D_80064544_h4DD4 & 3;
    s32 r;

    while ((r = func_80023744_h4DD4()) != 0) {
        if ((r & 4) && D_80064284_h4DD4 != 0) {
            D_80064284_h4DD4(D_8006455C_h4DD4.ready, D_8007E988_h4DD4);
        }
        if ((r & 2) && D_80064280_h4DD4 != 0) {
            D_80064280_h4DD4(D_8006455C_h4DD4.sync, D_8007E980_h4DD4);
        }
    }
    *D_80064544_h4DD4 = a;
}
asm("nop\nnop");
