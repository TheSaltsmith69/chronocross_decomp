#include "common.h"

s32 TestEvent_b39(s32) asm("TestEvent");
extern s32 D_801F4B80_b39 asm("D_801F4B80");
extern s32 D_801F4B84_b39 asm("D_801F4B84");
extern s32 D_801F4B88_b39 asm("D_801F4B88");
extern s32 D_801F4B8C_b39 asm("D_801F4B8C");

void func_801EEC00(void) {
    TestEvent_b39(D_801F4B80_b39);
    TestEvent_b39(D_801F4B84_b39);
    TestEvent_b39(D_801F4B88_b39);
    TestEvent_b39(D_801F4B8C_b39);
}

extern s32 D_801F3CA8_hEC58 asm("D_801F3CA8");
extern s32 func_801EEAA8_hEC58(void) asm("func_801EEAA8");
extern void func_801EEC00_hEC58(void) asm("func_801EEC00");
extern s32 D_801F3CB0_hEC58 asm("D_801F3CB0");
extern void _card_clear_hEC58(s32) asm("_card_clear");
extern void func_801EEB68_hEC58(void) asm("func_801EEB68");
s32 func_801EEC58(s32 a, s32 *b, s32 *c) {
    s32 r = 0;
    s32 k;

loop:
    {
        if (D_801F3CA8_hEC58 == 0) {
            return 0;
        }
        if (D_801F3CA8_hEC58 == 1) {
            s32 t = func_801EEAA8_hEC58();
            r = 1;
            switch (t) {
            case -1:
                r = 0;
                break;
            case 0:
                k = 0;
                break;
            case 1:
                k = 2;
                break;
            case 2:
                k = 1;
                break;
            case 3:
                func_801EEC00_hEC58();
                k = 3;
                _card_clear_hEC58(D_801F3CB0_hEC58 << 4);
                func_801EEB68_hEC58();
                break;
            }
        } else if (D_801F3CA8_hEC58 == 2) {
            s32 t = func_801EEAA8_hEC58();
            r = 1;
            switch (t) {
            case -1:
                r = 0;
                break;
            case 0:
                k = 0;
                break;
            case 2:
                k = 1;
                break;
            case 3:
                k = 4;
                break;
            case 1:
                k = 2;
                break;
            }
        } else if (D_801F3CA8_hEC58 == 3) {
            s32 t = func_801EEAA8_hEC58();
            r = 1;
            switch (t) {
            case -1:
                r = 0;
                break;
            case 0:
                k = 0;
                break;
            case 2:
                k = 1;
                break;
            case 3:
                k = 4;
                break;
            case 1:
                k = 2;
                break;
            }
        } else if (D_801F3CA8_hEC58 == 4) {
            s32 t = func_801EEAA8_hEC58();
            r = 1;
            switch (t) {
            case -1:
                r = 0;
                break;
            case 0:
                k = 0;
                break;
            case 2:
                k = 1;
                break;
            case 3:
                k = 4;
                break;
            case 1:
                k = 2;
                break;
            }
        }
        if (c != 0) {
            *c = k;
        }
        if (b != 0) {
            *b = D_801F3CA8_hEC58;
        }
    }
    if (a == 0 && r == 0) {
        goto loop;
    }
    if (r != 0) {
        D_801F3CA8_hEC58 = 0;
    }
    return r;
}

extern s32 D_801F3CA8_hEE38 asm("D_801F3CA8");
s32 func_80018D44_hEE38(s32) asm("func_80018D44");
void func_801EEAE8_hEE38() asm("func_801EEAE8");
s32 func_801EEE38(s32 a) {
    s32 r;


    if (D_801F3CA8_hEE38 != 0) {
        return 0;
    }

    func_801EEAE8_hEE38();

    r = func_80018D44_hEE38(a);
    if (r != 0) {
        do { D_801F3CA8_hEE38 = 1; } while (0);
    }
    return r;
}

extern s32 D_801F3CA8_hEE98 asm("D_801F3CA8");
s32 func_80018D54_hEE98(s32) asm("func_80018D54");
void func_801EEAE8_hEE98() asm("func_801EEAE8");
s32 func_801EEE98(s32 a) {
    s32 r;
    s32 k;
    if (D_801F3CA8_hEE98 != 0) return 0;
    k = 2;
    func_801EEAE8_hEE98();
    do { r = func_80018D54_hEE98(a); } while (0);
    if (r != 0) {
        do { D_801F3CA8_hEE98 = k; } while (0);
    }
    return r;
}

extern s32 D_801F3CA8_hmEEF8 asm("D_801F3CA8"); extern char D_801F3110_hmEEF8[] asm("D_801F3110");
s32 func_80029684_hmEEF8() asm("func_80029684"); char *strcat_hmEEF8(char *, char *) asm("strcat"); s32 firstfile_hmEEF8(char *, u8 *) asm("firstfile"); u8 *nextfile_hmEEF8(u8 *) asm("nextfile");
s32 func_801EEEF8(s32 a0, s32 a1, u8 *d, s32 *a3) { char buf[0x88]; s32 i, n; if (D_801F3CA8_hmEEF8 != 0) return -1; func_80029684_hmEEF8(buf, "bu%d%d:", (a0 >> 4) & 0xF, a0 & 0xF); strcat_hmEEF8(buf, D_801F3110_hmEEF8); n = 0; for (i = 2; i != -1; i--) { if (firstfile_hmEEF8(buf, d) == (s32)d) { do { n++; d += 0x28; } while (nextfile_hmEEF8(d) == d); break; } n = 0; } *a3 = n; return 0; }

extern s32 D_801F3CA8_o asm("D_801F3CA8");
extern s32 D_801F4668_o asm("D_801F4668");
extern char D_801F3114_o[] asm("D_801F3114");
s32 sprintf_o(char *, char *, ...) asm("func_80029684");
s32 open_o(char *, s32) asm("open");
s32 lseek_o(s32, s32, s32) asm("lseek");
s32 write_o(s32, void *, s32) asm("write");
void func_801EEAE8_o(void) asm("func_801EEAE8");
void func_801EEC00_o(void) asm("func_801EEC00");

/* Start an asynchronous memory-card write of `size` bytes at `offset` in file `name` on card
 * `port` (high nibble = port, low = slot). Returns 0 once queued, -1 if busy or on error. */
s32 func_801EEFD4(s32 port, char *name, void *buf, s32 offset, s32 size) {
    char path[32];
    s32 fd;
    s32 ret;

    if (D_801F3CA8_o != 0) {
        return -1;
    }
    sprintf_o(path, D_801F3114_o, (port >> 4) & 0xF, port & 0xF, name);
    D_801F4668_o = 0;
    fd = open_o(path, 0x8002);
    if (fd != -1) {
        lseek_o(fd, offset, 0);
        D_801F4668_o = fd;
        func_801EEAE8_o();
        func_801EEC00_o();
        ret = write_o(fd, buf, size);
        if (ret != -1) {
            ret = 0;
            D_801F3CA8_o = 4;
        }
    } else {
        ret = -1;
    }
    return ret;
}

/* near-twin of func_801EEFD4 (2 immediates changed) */
extern s32 D_801F3CA8_o_b747 asm("D_801F3CA8");
extern s32 D_801F4668_o_b747 asm("D_801F4668");
extern char D_801F3114_o_b747[] asm("D_801F3114");
s32 sprintf_o_b747(char *, char *, ...) asm("func_80029684");
s32 open_o_b747(char *, s32) asm("open");
s32 lseek_o_b747(s32, s32, s32) asm("lseek");
s32 write_o_read_b747(s32, void *, s32) asm("read");
void func_801EEAE8_o_b747(void) asm("func_801EEAE8");
void func_801EEC00_o_b747(void) asm("func_801EEC00");
/* Start an asynchronous memory-card read of `size` bytes at `offset` in file `name` on card
 * `port` (high nibble = port, low = slot). Returns 0 once queued, -1 if busy or on error. */
s32 func_801EF0CC(s32 port, char *name, void *buf, s32 offset, s32 size) {
    char path[32];
    s32 fd;
    s32 ret;

    if (D_801F3CA8_o_b747 != 0) {
        return -1;
    }
    sprintf_o_b747(path, D_801F3114_o_b747, (port >> 4) & 0xF, port & 0xF, name);
    D_801F4668_o_b747 = 0;
    fd = open_o_b747(path, 0x8001);
    if (fd != -1) {
        lseek_o_b747(fd, offset, 0);
        D_801F4668_o_b747 = fd;
        func_801EEAE8_o_b747();
        func_801EEC00_o_b747();
        ret = write_o_read_b747(fd, buf, size);
        if (ret != -1) {
            ret = 0;
            D_801F3CA8_o_b747 = 3;
        }
    } else {
        ret = -1;
    }
    return ret;
}

s32 close_b40(s32) asm("close");
extern s32 D_801F4668_b40 asm("D_801F4668");

void func_801EF1C4(void) {
    if (D_801F4668_b40 != 0) {
        close_b40(D_801F4668_b40);
    }
    D_801F4668_b40 = 0;
}

extern char D_801F3114_hmF1FC[] asm("D_801F3114"); s32 func_80029684_hmF1FC() asm("func_80029684"); s32 open_hmF1FC(char *, s32) asm("open"); s32 close_hmF1FC(s32) asm("close");
s32 func_801EF1FC(s32 a0, s32 a1, s32 a2) { char buf[0x20]; s32 fd; func_80029684_hmF1FC(buf, D_801F3114_hmF1FC, (a0 >> 4) & 0xF, a0 & 0xF, a1); fd = open_hmF1FC(buf, (a2 << 16) | 0x200); if (fd == -1) return -1; close_hmF1FC(fd); return 0; }

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801EEC00", D_801F3110);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801EEC00", D_801F3114);

typedef struct { u8 b[0x80]; } B80_hF26C;
typedef enum { EV0, EV1, EV2, EV3, EV4 } Ev_hF26C;
extern void func_801EF1C4_hF26C(void) asm("func_801EF1C4");
extern void func_801F1188_hF26C(void) asm("func_801F1188");
extern void func_801F1B44_hF26C(void) asm("func_801F1B44");
extern s32 func_801EF0CC_hF26C(s32, char *, void *, s32, s32) asm("func_801EF0CC");
extern s32 func_801EEFD4_hF26C(s32, char *, void *, s32, s32) asm("func_801EEFD4");
extern s32 D_801F3CA4_hF26C asm("D_801F3CA4");
extern s32 D_801F3CAC_hF26C asm("D_801F3CAC");
extern s32 D_801F3CB0_hF26C asm("D_801F3CB0");
extern s32 D_801F3CB8_hF26C asm("D_801F3CB8");
extern s32 D_801F3CBC_hF26C[] asm("D_801F3CBC");
extern s32 D_801F3CC4_hF26C asm("D_801F3CC4");
extern s32 D_801F3CC8_hF26C asm("D_801F3CC8");
extern s32 D_801F3CCC_hF26C asm("D_801F3CCC");
extern s32 *D_801F3CD0_hF26C asm("D_801F3CD0");
extern s32 D_801F44CC_hF26C asm("D_801F44CC");
extern s32 D_801F44E0_hF26C asm("D_801F44E0");
extern u8 *D_801F44E4_hF26C asm("D_801F44E4");
extern u8 D_801F44E8_hF26C[] asm("D_801F44E8");
extern char D_801F46A0_hF26C[] asm("D_801F46A0");
extern s32 D_801F4B90_hF26C asm("D_801F4B90");
extern s32 D_801F4B94_hF26C asm("D_801F4B94");
/* Memory card event handler: op is the running operation, ev the event that arrived. */
void func_801EF26C(s32 op, s32 ev) {
    s32 i;

    switch (op) {
    case 1:
        D_801F3CA4_hF26C = 0;
        switch ((Ev_hF26C)ev) {
        case 0:
            D_801F44E0_hF26C = 0;
            D_801F3CBC_hF26C[D_801F3CB0_hF26C] |= 1;
            D_801F3CC4_hF26C = 0;
            break;
        case 1:
            D_801F3CBC_hF26C[D_801F3CB0_hF26C] = 0;
            D_801F3CC4_hF26C++;
            break;
        case 2:
            D_801F3CBC_hF26C[D_801F3CB0_hF26C] = 0;
            D_801F3CC4_hF26C++;
            break;
        case 3:
            D_801F3CBC_hF26C[D_801F3CB0_hF26C] = 1;
            break;
        }
        break;
    case 2:
        switch ((Ev_hF26C)ev) {
        case 0:
            D_801F3CBC_hF26C[D_801F3CB0_hF26C] |= 2;
            if (D_801F3CBC_hF26C[D_801F3CB0_hF26C] & 2) {
                D_801F3CBC_hF26C[D_801F3CB0_hF26C] |= 4;
            }
            D_801F44E0_hF26C = 0;
            break;
        case 1:
            D_801F3CBC_hF26C[D_801F3CB0_hF26C] = 0;
            break;
        case 2:
            D_801F3CBC_hF26C[D_801F3CB0_hF26C] = 0;
            break;
        case 4:
            D_801F3CBC_hF26C[D_801F3CB0_hF26C] |= 8;
            break;
        }
        D_801F3CA4_hF26C = 0;
        break;
    case 3:
        func_801EF1C4_hF26C();
        if ((u32)ev < 4) {
            if (ev == 0) {
                D_801F3CB8_hF26C = 10;
                if (D_801F3CCC_hF26C) {
                    func_801F1188_hF26C();
                    func_801F1B44_hF26C();
                    D_801F3CCC_hF26C = 0;
                }
                *(B80_hF26C *)(D_801F44E4_hF26C + D_801F44E0_hF26C * 0x180) = *(B80_hF26C *)D_801F44E8_hF26C;
                D_801F3CA4_hF26C = 0;
                D_801F44E0_hF26C++;
                break;
                }
        }
        if (D_801F3CB8_hF26C != 0 && D_801F3CCC_hF26C != 0) {
            func_801EF0CC_hF26C(D_801F3CB0_hF26C << 4, D_801F46A0_hF26C, D_801F3CD0_hF26C, 0, 0x2000);
            D_801F3CB8_hF26C--;
        } else {
            func_801F1B44_hF26C();
            D_801F44E0_hF26C = 0;
            D_801F3CCC_hF26C = 0;
            D_801F3CA4_hF26C = 0;
            D_801F3CBC_hF26C[D_801F3CB0_hF26C] = 0;
        }
        break;
    case 4:
        if (ev == 0) {
            func_801EF1C4_hF26C();
            if (D_801F3CC8_hF26C < 2) {
                D_801F3CB8_hF26C = 10;
                if (D_801F4B90_hF26C < 0x1E00) {
                    D_801F44CC_hF26C = 0x200;
                } else {
                    D_801F44CC_hF26C = 0x80;
                }
                func_801EEFD4_hF26C(D_801F3CB0_hF26C << 4, D_801F46A0_hF26C, &D_801F3CD0_hF26C[D_801F4B90_hF26C / 4], D_801F4B90_hF26C + 0x180, D_801F44CC_hF26C);
                D_801F4B94_hF26C = D_801F4B90_hF26C;
                D_801F4B90_hF26C += D_801F44CC_hF26C;
                if (D_801F4B90_hF26C > 0x1E00) {
                    D_801F3CC8_hF26C = 2;
                } else {
                    D_801F3CC8_hF26C = 1;
                }
            } else {
                D_801F3CA4_hF26C = 0;
                D_801F3CAC_hF26C = 0;
                D_801F3CBC_hF26C[D_801F3CB0_hF26C] = 0;
                func_801F1B44_hF26C();
                D_801F3CC8_hF26C = 0;
            }
        } else {
            func_801EF1C4_hF26C();
            if (D_801F3CB8_hF26C != 0) {
                D_801F3CB8_hF26C--;
                
                if (D_801F3CC8_hF26C > 0) {
                    for (i = 9; i != -1; i--) {
                        if (func_801EEFD4_hF26C(D_801F3CB0_hF26C << 4, D_801F46A0_hF26C, &D_801F3CD0_hF26C[D_801F4B94_hF26C / 4], D_801F4B94_hF26C + 0x180, D_801F44CC_hF26C) == 0) break;
                    }
                } else {
                    for (i = 9; i != -1; i--) {
                        if (func_801EEFD4_hF26C(D_801F3CB0_hF26C << 4, D_801F46A0_hF26C, D_801F44E8_hF26C, 0, 0x180) != 0) break;
                    }
                }
                if (i != 0) break;
            }
            D_801F3CAC_hF26C = 3;
            D_801F3CA4_hF26C = 0;
            func_801F1B44_hF26C();
        }
        break;
    case 5:
    case 6:
        break;
    }
}

typedef struct { u8 p[0x50]; } Rw_hF820;
extern u8 D_8006B43F_hF820 asm("D_8006B43F");
extern Rw_hF820 D_801F46D0_hF820[] asm("D_801F46D0");
extern s32 D_801F3CBC_hF820[] asm("D_801F3CBC");
extern s32 D_801F3CA4_hF820 asm("D_801F3CA4");
extern s32 D_801F3CB0_hF820 asm("D_801F3CB0");
extern s32 D_801F44E0_hF820 asm("D_801F44E0");
extern s32 D_801F3D30_hF820 asm("D_801F3D30");
extern void func_80022964_hF820(void) asm("func_80022964");
extern s32 OpenEvent_hF820(u32, s32, s32, void *) asm("OpenEvent");
extern void func_801EEA68_hF820() asm("func_801EEA68");
extern void func_801EEA78_hF820() asm("func_801EEA78");
extern void func_801EEA98_hF820() asm("func_801EEA98");
extern void func_801EEA88_hF820() asm("func_801EEA88");
extern s32 D_801F468C_hF820 asm("D_801F468C");
extern s32 D_801F4690_hF820 asm("D_801F4690");
extern s32 D_801F4694_hF820 asm("D_801F4694");
extern s32 D_801F4698_hF820 asm("D_801F4698");
extern s32 D_801F4B80_hF820 asm("D_801F4B80");
extern s32 D_801F4B84_hF820 asm("D_801F4B84");
extern s32 D_801F4B88_hF820 asm("D_801F4B88");
extern s32 D_801F4B8C_hF820 asm("D_801F4B8C");
extern void EnableEvent_hF820(s32) asm("EnableEvent");
extern void func_80022974_hF820(void) asm("func_80022974");
extern void func_801EEAE8_hF820(void) asm("func_801EEAE8");
void func_801EF820(void) {
    s32 i;

    D_8006B43F_hF820 = 0;
    for (i = 14; i >= 0; i--) {
        D_801F46D0_hF820[i].p[0] = 0;
    }
    D_801F3CBC_hF820[1] = 0;
    D_801F3CA4_hF820 = 0;
    D_801F3CB0_hF820 = 0;
    D_801F44E0_hF820 = 0;
    D_801F3CBC_hF820[0] = 0;
    D_801F3D30_hF820 = 0;
    func_80022964_hF820();
    D_801F468C_hF820 = OpenEvent_hF820(0xF4000001, 4, 0x1000, func_801EEA68_hF820);
    D_801F4690_hF820 = OpenEvent_hF820(0xF4000001, 0x8000, 0x1000, func_801EEA78_hF820);
    D_801F4694_hF820 = OpenEvent_hF820(0xF4000001, 0x100, 0x1000, func_801EEA98_hF820);
    D_801F4698_hF820 = OpenEvent_hF820(0xF4000001, 0x2000, 0x1000, func_801EEA88_hF820);
    D_801F4B80_hF820 = OpenEvent_hF820(0xF0000011, 4, 0x2000, 0);
    D_801F4B84_hF820 = OpenEvent_hF820(0xF0000011, 0x8000, 0x2000, 0);
    D_801F4B88_hF820 = OpenEvent_hF820(0xF0000011, 0x100, 0x2000, 0);
    D_801F4B8C_hF820 = OpenEvent_hF820(0xF0000011, 0x2000, 0x2000, 0);
    EnableEvent_hF820(D_801F468C_hF820);
    EnableEvent_hF820(D_801F4690_hF820);
    EnableEvent_hF820(D_801F4694_hF820);
    EnableEvent_hF820(D_801F4698_hF820);
    EnableEvent_hF820(D_801F4B80_hF820);
    EnableEvent_hF820(D_801F4B84_hF820);
    EnableEvent_hF820(D_801F4B88_hF820);
    EnableEvent_hF820(D_801F4B8C_hF820);
    func_80022974_hF820();
    func_801EEAE8_hF820();
}

s32 CloseEvent_b41(s32) asm("CloseEvent");
s32 func_80022964_b41() asm("func_80022964");
s32 func_80022974_b41() asm("func_80022974");
extern s8 D_8006B43F_b41 asm("D_8006B43F");
extern s32 D_801F468C_b41 asm("D_801F468C");
extern s32 D_801F4690_b41 asm("D_801F4690");
extern s32 D_801F4694_b41 asm("D_801F4694");
extern s32 D_801F4698_b41 asm("D_801F4698");
extern s32 D_801F4B80_b41 asm("D_801F4B80");
extern s32 D_801F4B84_b41 asm("D_801F4B84");
extern s32 D_801F4B88_b41 asm("D_801F4B88");
extern s32 D_801F4B8C_b41 asm("D_801F4B8C");

void func_801EFA44(void) {
    func_80022964_b41();
    CloseEvent_b41(D_801F468C_b41);
    CloseEvent_b41(D_801F4690_b41);
    CloseEvent_b41(D_801F4694_b41);
    CloseEvent_b41(D_801F4698_b41);
    CloseEvent_b41(D_801F4B80_b41);
    CloseEvent_b41(D_801F4B84_b41);
    CloseEvent_b41(D_801F4B88_b41);
    CloseEvent_b41(D_801F4B8C_b41);
    func_80022974_b41();
    D_8006B43F_b41 = 1;
}

s32 func_801EEE38_b42(s32) asm("func_801EEE38");
extern s32 D_801F3CA4_b42 asm("D_801F3CA4");
extern s32 D_801F3CB0_b42 asm("D_801F3CB0");

void func_801EFAF4(void) {
    if ((D_801F3CA4_b42 == 0) && (func_801EEE38_b42(D_801F3CB0_b42 * 0x10) != 0)) {
        D_801F3CA4_b42 = 7;
    }
}

extern s32 D_801F3CA4_hmFB3C asm("D_801F3CA4"); extern s32 D_801F3CB0_hmFB3C asm("D_801F3CB0"); extern s32 D_801F3CBC_hmFB3C[] asm("D_801F3CBC"); s32 func_801EEE98_hmFB3C(s32) asm("func_801EEE98");
void func_801EFB3C(void) { if (D_801F3CA4_hmFB3C == 0 && (D_801F3CBC_hmFB3C[D_801F3CB0_hmFB3C] & 1) && !(D_801F3CBC_hmFB3C[D_801F3CB0_hmFB3C] & 4) && func_801EEE98_hmFB3C(D_801F3CB0_hmFB3C << 4)) D_801F3CA4_hmFB3C = 1; }

typedef struct { u8 p[0x18]; s32 w18; u8 p1[12]; } It_hFBB0;
extern s32 D_801F3CA4_hFBB0 asm("D_801F3CA4");
extern s32 D_801F3CB0_hFBB0 asm("D_801F3CB0");
extern s32 D_801F3CBC_hFBB0[] asm("D_801F3CBC");
extern u8 D_801F3110_hFBB0[] asm("D_801F3110");
extern s32 D_801F4680_hFBB0[] asm("D_801F4680");
extern It_hFBB0 D_801F46D0_hFBB0[][2] asm("D_801F46D0");
extern void func_801EEEF8_hFBB0(s32, void *, It_hFBB0 *, s32 *) asm("func_801EEEF8");
extern void func_80029684_hFBB0(char *, char *, s32) asm("func_80029684");
extern s32 D_801F46C8_hFBB0[] asm("D_801F46C8");
extern s32 D_801F4B98_hFBB0[][2] asm("D_801F4B98");
void func_801EFBB0(void) {
    char s[16];
    It_hFBB0 b[15];
    s32 n;
    s32 i = 0;
    s32 j;

    if (D_801F3CA4_hFBB0 == 0 && (D_801F3CBC_hFBB0[D_801F3CB0_hFBB0] & 4) && !(D_801F3CBC_hFBB0[D_801F3CB0_hFBB0] & 0x10)) {
        D_801F4680_hFBB0[D_801F3CB0_hFBB0] = 0;
        func_801EEEF8_hFBB0(D_801F3CB0_hFBB0 << 4, D_801F3110_hFBB0, b, &n);
        D_801F4680_hFBB0[D_801F3CB0_hFBB0] = n;
        for (; i < D_801F4680_hFBB0[D_801F3CB0_hFBB0]; i++) {
            D_801F46D0_hFBB0[i][D_801F3CB0_hFBB0] = b[i];
        }
        func_80029684_hFBB0(s, "%2d", D_801F4680_hFBB0[D_801F3CB0_hFBB0]);
        D_801F46C8_hFBB0[D_801F3CB0_hFBB0] = 0;
        for (i = 0; i < D_801F4680_hFBB0[D_801F3CB0_hFBB0]; i++) {
            s32 m = D_801F46D0_hFBB0[i][D_801F3CB0_hFBB0].w18 / 8192;
            for (j = 0; j < m; j++) {
                D_801F4B98_hFBB0[D_801F46C8_hFBB0[D_801F3CB0_hFBB0]][D_801F3CB0_hFBB0] = i;
                D_801F46C8_hFBB0[D_801F3CB0_hFBB0]++;
            }
        }
        D_801F3CBC_hFBB0[D_801F3CB0_hFBB0] |= 0x10;
    }
}

extern s32 D_801F3CBC_hFE24[] asm("D_801F3CBC");
extern s32 D_801F3CB0_hFE24 asm("D_801F3CB0");
extern s32 D_801F3CA4_hFE24 asm("D_801F3CA4");
extern s32 D_801F44E0_hFE24 asm("D_801F44E0");
extern char D_801F46D0_hFE24[][2][40] asm("D_801F46D0");
extern u8 D_801F44E8_hFE24[] asm("D_801F44E8");
extern s32 func_801EF0CC_hFE24(s32, char *, void *, s32, s32) asm("func_801EF0CC");
void func_801EFE24(void) {
    s32 v = D_801F3CBC_hFE24[D_801F3CB0_hFE24];

    if (!(v & 0x20) && D_801F3CA4_hFE24 == 0 && (v & 0x10)) {
loop:
        {
            if (D_801F44E0_hFE24 >= 0xF) {
                D_801F44E0_hFE24 = 0;
                D_801F3CA4_hFE24 = 0;
                D_801F3CBC_hFE24[D_801F3CB0_hFE24] |= 0x20;
                return;
            }
            if (func_801EF0CC_hFE24(D_801F3CB0_hFE24 << 4, D_801F46D0_hFE24[D_801F44E0_hFE24][D_801F3CB0_hFE24], D_801F44E8_hFE24, 0, 0x80) != 0) {
                D_801F44E0_hFE24++;
                goto loop;
            }
            D_801F3CA4_hFE24 = 4;
        }
    }
}

extern s32 D_801F3CBC_hFF3C[] asm("D_801F3CBC");
extern s32 D_801F3CB0_hFF3C asm("D_801F3CB0");
extern s32 D_801F3CA4_hFF3C asm("D_801F3CA4");
extern s32 D_801F3C94_hFF3C asm("D_801F3C94");
extern void *D_801F3CD0_hFF3C asm("D_801F3CD0");
extern s32 D_801F3CB8_hFF3C asm("D_801F3CB8");
extern s32 D_801F3CCC_hFF3C asm("D_801F3CCC");
extern char D_801F46A0_hFF3C[] asm("D_801F46A0");
extern char D_801F46D0_hFF3C[][2][40] asm("D_801F46D0");
extern void *func_8003D8F4_hFF3C(s32, s32, s32) asm("func_8003D8F4");
extern s32 func_801EF0CC_hFF3C(s32, char *, void *, s32, s32) asm("func_801EF0CC");
extern char *strcpy_hFF3C(char *, char *) asm("strcpy");
void func_801EFF3C(s32 a) {
    D_801F3C94_hFF3C = 0;
    if (D_801F3CA4_hFF3C == 0 && (D_801F3CBC_hFF3C[D_801F3CB0_hFF3C] & 0x10)) {
        D_801F3CD0_hFF3C = func_8003D8F4_hFF3C(0x2000, 0, 6);
        D_801F3CB8_hFF3C = 3;
        D_801F3CCC_hFF3C = 1;
        strcpy_hFF3C(D_801F46A0_hFF3C, D_801F46D0_hFF3C[a][D_801F3CB0_hFF3C]);
        func_801EF0CC_hFF3C(D_801F3CB0_hFF3C << 4, D_801F46D0_hFF3C[a][D_801F3CB0_hFF3C], D_801F3CD0_hFF3C, 0, 0x2000);
        D_801F3CA4_hFF3C = 6;
    }
}

typedef struct { u8 b[0x80]; } B80_h0058;
typedef struct { u16 h0; u8 b2, b3; u8 t4[0x40]; u8 b44[0xC]; u16 h50; u8 b52, b53, b54, b55; u8 b56[0xAA]; B80_h0058 im; } Hd_h0058;
typedef struct { u8 p[0x2310]; u16 h2310[0x3F]; u16 h238E; u8 p1[0xA50]; s32 w2DE0; u8 b2DE4[4]; u8 b2DE8[0x2C4]; s16 h30AC; } Sa_h0058;
extern s32 D_801F3CA4_h0058 asm("D_801F3CA4");
extern s32 D_801F3CB0_h0058 asm("D_801F3CB0");
extern s32 D_801F3CBC_h0058[] asm("D_801F3CBC");
extern char D_801F46A0_h0058[] asm("D_801F46A0");
extern char *strcat_h0058(char *, char *) asm("strcat");
extern void func_80029684_h0058(char *, char *, ...) asm("func_80029684");
extern Hd_h0058 D_801F44E8_h0058 asm("D_801F44E8");
extern char D_801F3CD4_h0058[][5] asm("D_801F3CD4");
extern void *memset_h0058(void *, s32, s32) asm("memset");
extern s32 func_80041F0C_h0058(s32, s32) asm("func_80041F0C");
extern B80_h0058 *func_80041F6C_h0058(s32) asm("func_80041F6C");
extern u8 D_801F450C_h0058[] asm("D_801F450C");
extern void func_801EE910_h0058(void *) asm("func_801EE910");
extern Sa_h0058 D_8006EBC8_h0058 asm("D_8006EBC8");
extern void func_801EE9EC_h0058(s32, s32) asm("func_801EE9EC");
extern s32 func_801D8E10_h0058(s32) asm("func_801D8E10");
extern s32 D_8006B488_h0058 asm("D_8006B488");
extern void func_801EE930_h0058(void *) asm("func_801EE930");
extern void func_801D937C_h0058(s32, void *, void *) asm("func_801D937C");
extern s32 func_801EF1FC_h0058(s32, char *, s32) asm("func_801EF1FC");
extern void func_801F05AC_h0058(void) asm("func_801F05AC");
extern s32 D_801F4B90_h0058 asm("D_801F4B90");
extern s32 func_801EEFD4_h0058(s32, char *, void *, s32, s32) asm("func_801EEFD4");
extern s32 D_801F3CAC_h0058 asm("D_801F3CAC");
extern s32 D_801F3CC8_h0058 asm("D_801F3CC8");
extern s32 D_801F3CB4_h0058 asm("D_801F3CB4");
extern s32 D_801F3CB8_h0058 asm("D_801F3CB8");
extern void func_801F1B44_h0058(void) asm("func_801F1B44");
void func_801F0058(s32 a, s32 b) {
    u8 pad[16];
    char buf[8];
    s32 i, r;
    B80_h0058 *im;

    if (D_801F3CA4_h0058 == 0 && (D_801F3CBC_h0058[D_801F3CB0_h0058] & 0x10)) {
        strcpy(D_801F46A0_h0058, "BASLUSP01041");
        strcat_h0058(D_801F46A0_h0058, "USCHRO\0"); /* FAKE: the \0 keeps gcc from sharing func_801EB1B8's "USCHRO" */
        func_80029684_h0058(buf, "%02d", a);
        strcat_h0058(D_801F46A0_h0058, buf);
        D_801F44E8_h0058.h0 = 0x4353;
        D_801F44E8_h0058.b2 = 0x11;
        D_801F44E8_h0058.b3 = 1;
        strcpy(D_801F44E8_h0058.t4, "\202\142\202\147\202\161\202\156\202\155\202\156\201\100\202\142\202\161\202\156\202\162\202\162\201\100");
        strcat_h0058(D_801F44E8_h0058.t4, D_801F3CD4_h0058[a]);
        D_801F44E8_h0058.t4[30] = 0;
        D_801F44E8_h0058.t4[31] = 0;
        memset_h0058(D_801F44E8_h0058.b44, 0, 0xC);
        memset_h0058(D_801F44E8_h0058.b56, 0, 0xA);
        D_801F44E8_h0058.h50 = 1;
        D_801F44E8_h0058.b52 = 'C';
        D_801F44E8_h0058.b53 = 'R';
        D_801F44E8_h0058.b54 = 'D';
        D_801F44E8_h0058.b55 = '0';
        r = func_80041F0C_h0058(7, 0x7762 + (((a + 1) / 10 + '0') << 16) + (((a + 1) % 10 + '0') << 24));
        if (r != 0) {
            __builtin_memcpy(&D_801F44E8_h0058.im, func_80041F6C_h0058(r), 0x80);
        }
        func_801EE910_h0058(D_801F450C_h0058);
        for (i = 0; i < 12; i++) {
            func_801EE9EC_h0058(D_8006EBC8_h0058.b2DE8[i], 8);
        }
        for (i = 0; i < 3; i++) {
            func_801EE9EC_h0058(D_8006EBC8_h0058.b2DE4[i] != 0xFF ? func_801D8E10_h0058(D_8006EBC8_h0058.b2DE4[i]) : 0xFF, 8);
        }
        func_801EE9EC_h0058(D_8006B488_h0058, 0x20);
        func_801EE9EC_h0058(D_8006EBC8_h0058.w2DE0, 0x20);
        func_801EE9EC_h0058(D_8006EBC8_h0058.h30AC < 100 ? D_8006EBC8_h0058.h30AC : 99, 8);
        func_801EE9EC_h0058(D_8006EBC8_h0058.h2310[0], 0x10);
        func_801EE9EC_h0058(D_8006EBC8_h0058.h238E, 2);
        func_801EE930_h0058(D_801F450C_h0058);
        func_801D937C_h0058(a, D_801F450C_h0058 + 0x5C, D_801F450C_h0058 + 0x3C);
        if (b == 0) {
            i = 3;
            do {
                r = func_801EF1FC_h0058(D_801F3CB0_h0058 * 16, D_801F46A0_h0058, 1);
                if (r == 0) {
                    break;
                }
                if (r == 2) {
                    i--;
                } else if (r == 7) {
                    D_801F3CAC_h0058 = 1;
                    D_801F3CA4_h0058 = 0;
                    func_801F1B44_h0058();
                    return;
                } else if (r != 0) {
                    D_801F3CAC_h0058 = 10;
                    D_801F3CA4_h0058 = 0;
                    D_801F3CBC_h0058[0] = 0;
                    func_801F1B44_h0058();
                    return;
                }
            } while (i != 0);
        }
        func_801F05AC_h0058();
        D_801F4B90_h0058 = 0;
        if (func_801EEFD4_h0058(D_801F3CB0_h0058 * 16, D_801F46A0_h0058, &D_801F44E8_h0058, 0, 0x180) != 0) {
            D_801F3CAC_h0058 = 3;
            D_801F3CA4_h0058 = 0;
            D_801F3CBC_h0058[0] = 0;
            func_801F1B44_h0058();
        } else {
            D_801F3CA4_h0058 = 3;
            D_801F3CC8_h0058 = 0;
            D_801F3CB4_h0058 = 0;
            D_801F3CB8_h0058 = 10;
        }
    } else {
        func_801F1B44_h0058();
        D_801F3CAC_h0058 = 10;
    }
}

/* stray byte after the title string in the original rodata */
const u8 D_801F317B = 0x0D;

s32 func_801F057C(u8 *arg0, s32 arg1)
{
  s32 var_v1;
  s32 var_a2;
  u8 *var_v0;
  var_v1 = 0;
  var_a2 = 0;
  if (arg1 > 0)
  {
    var_v0 = arg0;
    do
    {
      var_v0 = arg0 + var_v1;
      var_v1 += 1;
      var_a2 += *var_v0;
    }
    while (var_v1 < arg1);
  }
  return var_a2;
}

s32 func_801F057C_b3(s32, s32) asm("func_801F057C");
extern s32 D_801F3CD0_m2c_b3 asm("D_801F3CD0");
extern s32 D_801F44E8_b3 asm("D_801F44E8");
void func_801F05AC(void)
{
  s32 temp_s0;
  s32 temp_s1;
  temp_s1 = D_801F3CD0_m2c_b3;
  temp_s0 = func_801F057C_b3(temp_s1, 0x1E78);
 do { } while (0);
  *((s32 *) (temp_s1 + 0x1E7C)) = (s32) (temp_s0 + func_801F057C_b3((s32) (&D_801F44E8_b3), 0x180));
  *((s32 *) (temp_s1 + 0x1E78)) = 0x106;
}

typedef struct { u8 pad0[0x2]; u8 b2; u8 pad1[0x13]; s16 h16; u8 b18; u8 b19; u8 b1A; u8 b1B; u8 b1C; u8 b1D; u8 pad2[0x2]; u16 h20; u16 h22; u16 h24; u16 h26; u16 h28; u8 pad3[0x3]; u8 b2D; u8 pad4[0x12]; u16 h40[0x30]; u8 pad5[0x8]; u8 bA8; u8 pad6[0x7]; u8 bB0; u8 pad7[0x7]; s16 hB8; u8 pad8[0x2]; s16 hBC; s16 hBE; u8 bC0; u8 bC1; u8 bC2; u8 bC3; u8 bC4; u8 bC5; u8 bC6; u8 bC7; u8 bC8; u8 bC9; u8 bCA; u8 bCB; } Cv_h0608;
typedef union { Cv_h0608 c[1]; struct { u8 pad0[0x1]; u8 b1; u8 pad1[0x2243]; u8 b2245; u8 pad2[0xca]; u16 h2310[0xB8]; u16 h2480[3]; u8 pad3[0x28a]; s32 w2710; s32 w2714; u16 h2718[0x180]; u8 b2A18[0x180]; u16 h2B98[0xC0]; u8 b2D18[0xC0]; s32 w2DD8; s32 w2DDC; s32 w2DE0; u8 b2DE4[4]; u8 pad4[0x2c0]; s32 w30A8; u8 b30AC; u8 pad5[0x1]; u8 b30AE; u8 pad6[0x1]; s32 w30B0; u16 h30B4[0x160]; u8 pad7[0x420]; s32 w3794; s32 w3798; s32 w379C; s32 w37A0; u8 pad8[0x18]; s32 w37BC; s32 w37C0; u16 h37C4; u8 pad9[0x2]; s32 w37C8; s32 w37CC; } s_h0608; } Sv_h0608;
typedef struct { s32 w0; s32 w4; u16 h8[0x200]; s32 w408; s32 w40C; s32 w410; s32 w414; s32 w418; u8 b41C[4]; s32 w420; u8 b424; u8 b425; u8 pad0[0x2]; u8 b428[4]; } Gb_h0608;
extern u8 D_8006B43D_h0608 asm("D_8006B43D");
extern Sv_h0608 D_8006EBC8_h0608 asm("D_8006EBC8");
extern Gb_h0608 *D_801F3CD0_h0608 asm("D_801F3CD0");
extern u16 D_801F4054_h0608 asm("D_801F4054");
extern u16 D_801F4056_h0608 asm("D_801F4054+2");
extern u16 D_801F4058_h0608 asm("D_801F4058");
extern s32 D_8006B488_h0608 asm("D_8006B488");
extern u32 D_801F44C8_h0608 asm("D_801F44C8");
extern u8 D_800719B0_h0608[] asm("D_800719B0");
extern s32 D_800641A4_h0608 asm("D_800641A4");
extern s32 D_800641A8_h0608 asm("D_800641A8");
extern s32 D_800641AC_h0608 asm("D_800641AC");
extern s32 D_800641B0_h0608 asm("D_800641B0");
extern void *func_8003D8F4_h0608(s32, s32, s32) asm("func_8003D8F4");
extern void func_801EE910_h0608(void *) asm("func_801EE910");
extern void func_801EE9EC_h0608(s32, s32) asm("func_801EE9EC");
extern void func_801EE930_h0608(void *) asm("func_801EE930");
extern s32 func_800DCA94_h0608(s32, s32) asm("func_800DCA94");
s32 func_801F0608(void) {
    s32 i;
    s32 j;
    u32 v;
    s32 size;
    u8 *p;

    if (D_8006B43D_h0608 != 0) {
        D_8006EBC8_h0608.s_h0608.w30B0 |= 0x400;
    } else {
        D_8006EBC8_h0608.s_h0608.w30B0 &= ~0x400;
    }
    D_801F3CD0_h0608 = func_8003D8F4_h0608(0x1E80, 0, 6);
    if (D_8006EBC8_h0608.s_h0608.h2480[0] != 0) {
        D_8006EBC8_h0608.c[D_8006EBC8_h0608.s_h0608.b2DE4[0]].b2D = D_801F4054_h0608;
        D_8006EBC8_h0608.c[D_8006EBC8_h0608.s_h0608.b2DE4[1]].b2D = D_801F4056_h0608;
        D_8006EBC8_h0608.c[D_8006EBC8_h0608.s_h0608.b2DE4[2]].b2D = D_801F4058_h0608;
    }
    D_801F3CD0_h0608->w0 = D_8006EBC8_h0608.s_h0608.w2710;
    D_801F3CD0_h0608->w4 = D_8006EBC8_h0608.s_h0608.w2714;
    for (i = 0; i < 0x200; i++) {
        D_801F3CD0_h0608->h8[i] = D_8006EBC8_h0608.s_h0608.h2310[i];
    }
    D_801F3CD0_h0608->w408 = D_8006B488_h0608;
    D_801F3CD0_h0608->w40C = D_8006EBC8_h0608.s_h0608.w2DE0;
    D_801F3CD0_h0608->w410 = D_8006EBC8_h0608.s_h0608.w2DD8;
    D_801F3CD0_h0608->w414 = D_8006EBC8_h0608.s_h0608.w2DDC;
    D_801F3CD0_h0608->w418 = D_8006EBC8_h0608.s_h0608.w30A8;
    for (i = 0; i < 4; i++) {
        D_801F3CD0_h0608->b41C[i] = D_8006EBC8_h0608.s_h0608.b2DE4[i];
    }
    D_801F3CD0_h0608->w420 = D_8006EBC8_h0608.s_h0608.w30B0;
    D_801F3CD0_h0608->b424 = D_8006EBC8_h0608.s_h0608.b30AC;
    D_801F3CD0_h0608->b425 = D_8006EBC8_h0608.s_h0608.b30AE;
    func_801EE910_h0608(D_801F3CD0_h0608->b428);
    for (i = 0; i < 0x180; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.s_h0608.h2718[i], 9);
    }
    for (i = 0; i < 0x180; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.s_h0608.b2A18[i], 7);
    }
    for (i = 0; i < 0xc0; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.s_h0608.h2B98[i], 9);
    }
    for (i = 0; i < 0xc0; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.s_h0608.b2D18[i], 7);
    }
    for (i = 0; i < 0x2C; i++) {
        for (j = 0; j < 0x30; j++) {
            func_801EE9EC_h0608(func_800DCA94_h0608(i, j), 3);
        }
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].bB0, 8);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].b2, 8);
    }
    for (i = 0; i < 0x2C; i++) {
        for (j = 0; j < 0x30; j++) {
            func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].h40[j], 9);
        }
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].b18, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].bC0, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].bC1, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].b1A, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].bC2, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].bC3, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].b19, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].bC4, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].bC5, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].b1B, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].bC6, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].bC7, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].b1C, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].bC8, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].bC9, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].b1D, 7);
    }
    for (i = 0; i < 0x2C; i++) {
        for (j = 0; j < 8; j++) {
            func_801EE9EC_h0608(D_8006EBC8_h0608.s_h0608.h30B4[i * 8 + j], 10);
        }
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].hB8, 10);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].h16, 10);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].hBC, 10);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].h20, 9);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].h22, 9);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].h24, 9);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].h26, 9);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].h28, 9);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].b2D, 9);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].hBE, 10);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].bCA, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].bCB, 7);
    }
    for (i = 0; i < 0x2C; i++) {
        p = &D_800719B0_h0608[i * 16];
        for (j = 0; j < 6; j++) {
            v = *p++;
            if (v >= 0xF8) {
                v = (v - 0xF7) << 8;
                v |= *p++;
            }
            func_801EE9EC_h0608(v, 11);
        }
    }
    func_801EE9EC_h0608(D_8006EBC8_h0608.s_h0608.w3794, 0x20);
    func_801EE9EC_h0608(D_8006EBC8_h0608.s_h0608.w3798, 0x20);
    func_801EE9EC_h0608(D_8006EBC8_h0608.s_h0608.w379C, 0x20);
    func_801EE9EC_h0608(D_8006EBC8_h0608.s_h0608.w37A0, 0x20);
    func_801EE9EC_h0608(D_800641A4_h0608, 0x20);
    func_801EE9EC_h0608(D_800641A8_h0608, 0x20);
    func_801EE9EC_h0608(D_800641AC_h0608, 0x20);
    func_801EE9EC_h0608(D_800641B0_h0608, 0x20);
    func_801EE9EC_h0608(D_8006EBC8_h0608.s_h0608.w37BC, 0x20);
    func_801EE9EC_h0608(D_8006EBC8_h0608.s_h0608.w37C0, 0x20);
    for (i = 0; i < 0x2c; i++) {
        func_801EE9EC_h0608(D_8006EBC8_h0608.c[i].bA8, 8);
    }
    func_801EE9EC_h0608(D_8006EBC8_h0608.s_h0608.h37C4, 0x10);
    func_801EE9EC_h0608(D_8006EBC8_h0608.s_h0608.b1, 0x8);
    func_801EE9EC_h0608(D_8006EBC8_h0608.s_h0608.b2245, 0x8);
    func_801EE9EC_h0608(D_8006EBC8_h0608.s_h0608.w37C8, 0x20);
    func_801EE9EC_h0608(D_8006EBC8_h0608.s_h0608.w37CC, 0x20);
    size = ((D_801F44C8_h0608 + 4) >> 3) + 0x5A7;
    func_801EE930_h0608(D_801F3CD0_h0608->b428);
    if (D_8006EBC8_h0608.s_h0608.h2480[0] != 0) {
        D_801F4054_h0608 = D_8006EBC8_h0608.c[D_8006EBC8_h0608.s_h0608.b2DE4[0]].b2D;
        D_8006EBC8_h0608.c[D_8006EBC8_h0608.s_h0608.b2DE4[0]].b2D = D_8006EBC8_h0608.s_h0608.h2480[0];
        D_801F4056_h0608 = D_8006EBC8_h0608.c[D_8006EBC8_h0608.s_h0608.b2DE4[1]].b2D;
        D_8006EBC8_h0608.c[D_8006EBC8_h0608.s_h0608.b2DE4[1]].b2D = D_8006EBC8_h0608.s_h0608.h2480[1];
        D_801F4058_h0608 = D_8006EBC8_h0608.c[D_8006EBC8_h0608.s_h0608.b2DE4[2]].b2D;
        D_8006EBC8_h0608.c[D_8006EBC8_h0608.s_h0608.b2DE4[2]].b2D = D_8006EBC8_h0608.s_h0608.h2480[2];
    }
    return size;
}

typedef struct { u8 pad[0x30]; u16 a[8]; u8 pad2[0xB0 - 0x40]; } SB0_10D4;
typedef struct { u8 pad[0x30]; u16 a[8]; u8 pad2[0xCC - 0x40]; } SCC_10D4;
extern SCC_10D4 D_8006EBC8_hm10D4[] asm("D_8006EBC8");
void func_8004582C_hm10D4(s32) asm("func_8004582C"); s32 func_80044924_hm10D4(s32) asm("func_80044924"); s32 func_8003D8F4_hm10D4(s32, s32, s32) asm("func_8003D8F4"); void func_80045F14_hm10D4(s32, s32, s32) asm("func_80045F14"); void func_80044EE0_hm10D4(s32) asm("func_80044EE0"); void func_8003D504_hm10D4(s32) asm("func_8003D504");
void func_801F10D4(void) { s32 h; s32 i, j; func_8004582C_hm10D4(6); h = func_8003D8F4_hm10D4(func_80044924_hm10D4(0x7D), 0, 6); func_80045F14_hm10D4(0x7D, h, 0); func_80044EE0_hm10D4(0); for (i = 0; i < 0x2C; i++) { for (j = 0; j < 8; j++) { D_8006EBC8_hm10D4[i].a[j] = ((SB0_10D4 *)h)[i].a[j]; } } func_8003D504_hm10D4(h); }

typedef struct { s32 w0, w4; u16 h8[0x200]; s32 w408, w40C, w410, w414, w418; u8 b41C[4]; s32 w420; u8 b424, b425, b426, b427; u8 b428[0x1A50]; s32 w1E78, w1E7C; } Sv_h1188;
typedef struct { u8 b0, b1, b2; u8 p0[0x13]; u16 h16; u8 b18, b19, b1A, b1B, b1C, b1D; u8 p1[2]; u16 h20, h22, h24, h26, h28; u8 p2[3]; u8 b2D; u8 p3[0x12]; u16 h40[0x30]; u8 p4[8]; s32 wA8, wAC, wB0, wB4; u16 hB8, hBA, hBC, hBE; u8 bC0, bC1, bC2, bC3, bC4, bC5, bC6, bC7, bC8, bC9, bCA, bCB; } Cc_h1188;
typedef struct { Cc_h1188 c[44]; u16 h2310[0x200]; s32 w2710, w2714; u16 h2718[0x180]; u8 b2A18[0x180]; u16 h2B98[0xC0]; u8 b2D18[0xC0]; s32 w2DD8, w2DDC, w2DE0; u8 b2DE4[4]; u8 p0[0x2C0]; s32 w30A8; u16 h30AC, h30AE; s32 w30B0; u16 h30B4[44 * 8]; u8 p1[0x420]; s32 w3794, w3798, w379C, w37A0; u8 p2[0x18]; s32 w37BC, w37C0, w37C4, w37C8, w37CC; } Gg_h1188;
extern Sv_h1188 *D_801F3CD0_h1188 asm("D_801F3CD0");
extern s32 func_801F057C_h1188(void *, s32) asm("func_801F057C");
extern s32 D_801F3C94_h1188 asm("D_801F3C94");
extern void func_801F10D4_h1188(void) asm("func_801F10D4");
extern Gg_h1188 D_8006EBC8_h1188 asm("D_8006EBC8");
extern s32 D_8006B488_h1188 asm("D_8006B488");
extern void func_801EE910_h1188(void *) asm("func_801EE910");
extern s32 func_801EE950_h1188(s32) asm("func_801EE950");
extern void func_800DCADC_h1188(s32, s32, s32) asm("func_800DCADC");
extern u8 D_800719B0_h1188[][16] asm("D_800719B0");
extern void func_801E02F4_h1188(s32) asm("func_801E02F4");
extern s32 D_800641A4_h1188 asm("D_800641A4");
extern s32 D_800641A8_h1188 asm("D_800641A8");
extern s32 D_800641AC_h1188 asm("D_800641AC");
extern s32 D_800641B0_h1188 asm("D_800641B0");
extern u16 D_8007238C_h1188 asm("D_8007238C");
extern void func_801EE930_h1188(void *) asm("func_801EE930");
extern u16 D_80070F1C_h1188 asm("D_80070F1C");
extern s32 D_8007E7A4_h1188 asm("D_8007E7A4");
extern void func_800DC324_h1188(s32) asm("func_800DC324");
void func_801F1188(void) {
    s32 i, j, sum;
    u32 v;
    Sv_h1188 *base = D_801F3CD0_h1188;
    Sv_h1188 *p;
    s32 ver;
    u8 *s;

    p = (Sv_h1188 *)((u8 *)base + 0x180);
    D_801F3CD0_h1188 = p;
    ver = *(s32 *)((u8 *)p + 0x1E78);
    sum = func_801F057C_h1188(p, 0x1E78);
    if (ver >= 0x103) {
        sum += func_801F057C_h1188(base, 0x180);
    }
    if (sum != p->w1E7C) {
        D_801F3C94_h1188 = 2;
        D_801F3CD0_h1188 = base;
        return;
    }
    D_801F3C94_h1188 = 1;
    func_801F10D4_h1188();
    D_8006EBC8_h1188.w2710 = D_801F3CD0_h1188->w0;
    D_8006EBC8_h1188.w2714 = D_801F3CD0_h1188->w4;
    for (i = 0; i < 0x200; i++) {
        D_8006EBC8_h1188.h2310[i] = D_801F3CD0_h1188->h8[i];
    }
    D_8006B488_h1188 = D_801F3CD0_h1188->w408;
    D_8006EBC8_h1188.w2DE0 = D_801F3CD0_h1188->w40C;
    D_8006EBC8_h1188.w2DD8 = D_801F3CD0_h1188->w410;
    D_8006EBC8_h1188.w2DDC = D_801F3CD0_h1188->w414;
    D_8006EBC8_h1188.w30A8 = D_801F3CD0_h1188->w418;
    for (i = 0; i < 4; i++) {
        D_8006EBC8_h1188.b2DE4[i] = D_801F3CD0_h1188->b41C[i];
    }
    D_8006EBC8_h1188.w30B0 = D_801F3CD0_h1188->w420;
    D_8006EBC8_h1188.h30AC = D_801F3CD0_h1188->b424;
    D_8006EBC8_h1188.h30AE = D_801F3CD0_h1188->b425;
    func_801EE910_h1188(D_801F3CD0_h1188->b428);
    for (i = 0; i < 0x180; i++) {
        D_8006EBC8_h1188.h2718[i] = func_801EE950_h1188(9);
    }
    for (i = 0; i < 0x180; i++) {
        D_8006EBC8_h1188.b2A18[i] = func_801EE950_h1188(7);
    }
    for (i = 0; i < 0xC0; i++) {
        D_8006EBC8_h1188.h2B98[i] = func_801EE950_h1188(9);
    }
    for (i = 0; i < 0xC0; i++) {
        D_8006EBC8_h1188.b2D18[i] = func_801EE950_h1188(7);
    }
    for (i = 0; i < 44; i++) {
        for (j = 0; j < 0x30; j++) {
            func_800DCADC_h1188(i, j, func_801EE950_h1188(3));
        }
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].wB0 = func_801EE950_h1188(8) & 0xFF;
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].b2 = func_801EE950_h1188(8);
    }
    for (i = 0; i < 44; i++) {
        for (j = 0; j < 0x30; j++) {
            D_8006EBC8_h1188.c[i].h40[j] = func_801EE950_h1188(9);
        }
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].b18 = func_801EE950_h1188(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].bC0 = func_801EE950_h1188(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].bC1 = func_801EE950_h1188(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].b1A = func_801EE950_h1188(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].bC2 = func_801EE950_h1188(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].bC3 = func_801EE950_h1188(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].b19 = func_801EE950_h1188(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].bC4 = func_801EE950_h1188(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].bC5 = func_801EE950_h1188(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].b1B = func_801EE950_h1188(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].bC6 = func_801EE950_h1188(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].bC7 = func_801EE950_h1188(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].b1C = func_801EE950_h1188(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].bC8 = func_801EE950_h1188(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].bC9 = func_801EE950_h1188(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].b1D = func_801EE950_h1188(7);
    }
    for (i = 0; i < 44; i++) {
        for (j = 0; j < 8; j++) {
            D_8006EBC8_h1188.h30B4[i * 8 + j] = func_801EE950_h1188(10);
        }
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].hB8 = func_801EE950_h1188(10);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].h16 = func_801EE950_h1188(10);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].hBC = func_801EE950_h1188(10);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].h20 = func_801EE950_h1188(9);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].h22 = func_801EE950_h1188(9);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].h24 = func_801EE950_h1188(9);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].h26 = func_801EE950_h1188(9);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].h28 = func_801EE950_h1188(9);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].b2D = func_801EE950_h1188(9);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].hBE = func_801EE950_h1188(10);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].bCA = func_801EE950_h1188(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8_h1188.c[i].bCB = func_801EE950_h1188(7);
    }
    for (i = 0; i < 44; i++) {
        s = D_800719B0_h1188[i];
        for (j = 0; j < 6; j++) {
            v = func_801EE950_h1188(11);
            do {
                if (v & 0x700) {
                    *s++ = ((v & 0x700) >> 8) + 0xF7;
                }
            } while (0);
            *s++ = v;
        }
        *s = 0;
    }
    for (i = 0; i < 44; i++) {
        func_801E02F4_h1188(i);
    }
    D_8006EBC8_h1188.w3794 = func_801EE950_h1188(0x20);
    D_8006EBC8_h1188.w3798 = func_801EE950_h1188(0x20);
    D_8006EBC8_h1188.w379C = func_801EE950_h1188(0x20);
    D_8006EBC8_h1188.w37A0 = func_801EE950_h1188(0x20);
    D_800641A4_h1188 = func_801EE950_h1188(0x20);
    D_800641A8_h1188 = func_801EE950_h1188(0x20);
    D_800641AC_h1188 = func_801EE950_h1188(0x20);
    D_800641B0_h1188 = func_801EE950_h1188(0x20);
    if (ver >= 0x101) {
        D_8006EBC8_h1188.w37BC = func_801EE950_h1188(0x20);
        D_8006EBC8_h1188.w37C0 = func_801EE950_h1188(0x20);
    }
    if (ver >= 0x102) {
        for (i = 0; i < 44; i++) {
            D_8006EBC8_h1188.c[i].wA8 = func_801EE950_h1188(8) & 0xFF;
        }
    }
    if (ver >= 0x104) {
        D_8007238C_h1188 = func_801EE950_h1188(0x10);
    } else {
        D_8007238C_h1188 = 0xFF;
    }
    if (ver >= 0x105) {
        D_8006EBC8_h1188.c[0].b1 = func_801EE950_h1188(8);
        D_8006EBC8_h1188.c[43].b1 = func_801EE950_h1188(8);
    } else {
        D_8006EBC8_h1188.c[0].b1 = 8;
        D_8006EBC8_h1188.c[43].b1 = 8;
    }
    if (ver >= 0x106) {
        D_8006EBC8_h1188.w37C8 = func_801EE950_h1188(0x20);
        D_8006EBC8_h1188.w37CC = func_801EE950_h1188(0x20);
    } else {
        D_8006EBC8_h1188.w37C8 = D_8006EBC8_h1188.w37CC = 0;
    }
    func_801EE930_h1188(D_801F3CD0_h1188->b428);
    D_8007E7A4_h1188 = D_80070F1C_h1188;
    func_800DC324_h1188(1);
    D_801F3CD0_h1188 = base;
}

/* twin of func_800AA1CC */
extern s32 D_801F3CD0;
void func_8003D504(s32);
void func_801F1B44(void) {
    if (D_801F3CD0) {
        func_8003D504(D_801F3CD0);
        D_801F3CD0 = 0;
    }
}
