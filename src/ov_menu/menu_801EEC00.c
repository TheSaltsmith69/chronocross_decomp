#include "menu.h"

/* Memory card, and what a saved game consists of. */

extern char D_801F3110[];         /* "*" */
extern char D_801F3114[];         /* "bu%d%d:%s" */

/* An entry of file 0x7D. */
typedef struct {
    u8 pad0[0x30];
    u16 h30[8];
    u8 pad40[0x70];
} CharacterBase;

/* Forget the events of the hardware. */
void cardEventsClear(void) {
    TestEvent(D_801F4B80);
    TestEvent(D_801F4B84);
    TestEvent(D_801F4B88);
    TestEvent(D_801F4B8C);
}

/* Is the operation done? a = 0: wait for it. b: which operation it was, c: its result (CardResult). It works like
 * MemCardSync of the library, but this is a version of the game's own. */
s32 cardSync(s32 a, s32 *b, s32 *c) {
    s32 r = 0;
    s32 k;

loop:
    {
        if (D_801F3CA8 == 0) {
            return 0;
        }
        if (D_801F3CA8 == 1) {
            s32 t = cardEventGet();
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
                cardEventsClear();
                k = 3;
                _card_clear(D_801F3CB0 << 4);
                cardEventWait();
                break;
            }
        } else if (D_801F3CA8 == 2) {
            s32 t = cardEventGet();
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
        } else if (D_801F3CA8 == 3) {
            s32 t = cardEventGet();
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
        } else if (D_801F3CA8 == 4) {
            s32 t = cardEventGet();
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
            *b = D_801F3CA8;
        }
    }
    if (a == 0 && r == 0) {
        goto loop;
    }
    if (r != 0) {
        D_801F3CA8 = 0;
    }
    return r;
}

/* Ask whether a card is there; the answer comes as an event. */
s32 cardExist(s32 a) {
    s32 r;

    if (D_801F3CA8 != 0) {
        return 0;
    }

    cardEventsForget();

    r = func_80018D44(a);
    if (r != 0) {
        do { D_801F3CA8 = 1; } while (0);
    }
    return r;
}

/* Read the file table of a card. */
s32 cardAccept(s32 a) {
    s32 r;
    s32 k;
    if (D_801F3CA8 != 0) return 0;
    k = 2;
    cardEventsForget();
    do { r = func_80018D54(a); } while (0);
    if (r != 0) {
        do { D_801F3CA8 = k; } while (0);
    }
    return r;
}

/* List the files that match a name. */
s32 cardGetFiles(s32 port, char *name, DIRENTRY *d, s32 *count) {
    char buf[0x88];
    s32 i, n;

    if (D_801F3CA8 != 0) {
        return -1;
    }
    func_80029684(buf, "bu%d%d:", (port >> 4) & 0xF, port & 0xF);
    strcat(buf, D_801F3110);
    n = 0;
    for (i = 2; i != -1; i--) {
        if (firstfile(buf, d) == d) {
            do {
                n++;
                d++;
            } while (nextfile(d) == d);
            break;
        }
        n = 0;
    }
    *count = n;
    return 0;
}

/* Start an asynchronous memory-card write of `size` bytes at `offset` in file `name` on card
 * `port` (high nibble = port, low = slot). Returns 0 once queued, -1 if busy or on error. */
s32 cardWriteFile(s32 port, char *name, void *buf, s32 offset, s32 size) {
    char path[32];
    s32 fd;
    s32 ret;

    if (D_801F3CA8 != 0) {
        return -1;
    }
    func_80029684(path, D_801F3114, (port >> 4) & 0xF, port & 0xF, name);
    D_801F4668 = 0;
    fd = open(path, 0x8002);
    if (fd != -1) {
        lseek(fd, offset, 0);
        D_801F4668 = fd;
        cardEventsForget();
        cardEventsClear();
        ret = write(fd, buf, size);
        if (ret != -1) {
            ret = 0;
            D_801F3CA8 = 4;
        }
    } else {
        ret = -1;
    }
    return ret;
}

/* Start an asynchronous memory-card read of `size` bytes at `offset` in file `name` on card
 * `port` (high nibble = port, low = slot). Returns 0 once queued, -1 if busy or on error. */
s32 cardReadFile(s32 port, char *name, void *buf, s32 offset, s32 size) {
    char path[32];
    s32 fd;
    s32 ret;

    if (D_801F3CA8 != 0) {
        return -1;
    }
    func_80029684(path, D_801F3114, (port >> 4) & 0xF, port & 0xF, name);
    D_801F4668 = 0;
    fd = open(path, 0x8001);
    if (fd != -1) {
        lseek(fd, offset, 0);
        D_801F4668 = fd;
        cardEventsForget();
        cardEventsClear();
        ret = read(fd, buf, size);
        if (ret != -1) {
            ret = 0;
            D_801F3CA8 = 3;
        }
    } else {
        ret = -1;
    }
    return ret;
}

/* Close the open file. */
void cardClose(void) {
    if (D_801F4668 != 0) {
        close(D_801F4668);
    }
    D_801F4668 = 0;
}

/* Create a file. */
s32 cardCreateFile(s32 port, char *name, s32 blocks) {
    char buf[0x20];
    s32 fd;

    func_80029684(buf, D_801F3114, (port >> 4) & 0xF, port & 0xF, name);
    fd = open(buf, (blocks << 16) | 0x200);
    if (fd == -1) {
        return -1;
    }
    close(fd);
    return 0;
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801EEC00", D_801F3110);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/menu_801EEC00", D_801F3114);

/* Memory card event handler: op is the running operation, ev the event that arrived. */
void cardHandle(s32 op, s32 ev) {
    s32 i;

    switch (op) {
    case 1:
        D_801F3CA4 = 0;
        switch ((CardResult)ev) {
        case CARD_OK:
            D_801F44E0 = 0;
            D_801F3CBC[D_801F3CB0] |= 1;
            D_801F3CC4 = 0;
            break;
        case CARD_TIMEOUT:
            D_801F3CBC[D_801F3CB0] = 0;
            D_801F3CC4++;
            break;
        case CARD_ERROR:
            D_801F3CBC[D_801F3CB0] = 0;
            D_801F3CC4++;
            break;
        case CARD_NEW:
            D_801F3CBC[D_801F3CB0] = 1;
            break;
        }
        break;
    case 2:
        switch ((CardResult)ev) {
        case CARD_OK:
            D_801F3CBC[D_801F3CB0] |= 2;
            if (D_801F3CBC[D_801F3CB0] & 2) {
                D_801F3CBC[D_801F3CB0] |= 4;
            }
            D_801F44E0 = 0;
            break;
        case CARD_TIMEOUT:
            D_801F3CBC[D_801F3CB0] = 0;
            break;
        case CARD_ERROR:
            D_801F3CBC[D_801F3CB0] = 0;
            break;
        case CARD_UNFORMATTED:
            D_801F3CBC[D_801F3CB0] |= 8;
            break;
        }
        D_801F3CA4 = 0;
        break;
    case 3:
        cardClose();
        if ((u32)ev < 4) {
            if (ev == 0) {
                D_801F3CB8 = 10;
                if (D_801F3CCC) {
                    saveUnpack();
                    saveFree();
                    D_801F3CCC = 0;
                }
                *(CardSector *)&D_801F44E4[D_801F44E0] = *(CardSector *)&D_801F44E8;
                D_801F3CA4 = 0;
                D_801F44E0++;
                break;
            }
        }
        if (D_801F3CB8 != 0 && D_801F3CCC != 0) {
            cardReadFile(D_801F3CB0 << 4, D_801F46A0, D_801F3CD0, 0, 0x2000);
            D_801F3CB8--;
        } else {
            saveFree();
            D_801F44E0 = 0;
            D_801F3CCC = 0;
            D_801F3CA4 = 0;
            D_801F3CBC[D_801F3CB0] = 0;
        }
        break;
    case 4:
        if (ev == 0) {
            cardClose();
            if (D_801F3CC8 < 2) {
                D_801F3CB8 = 10;
                if (D_801F4B90 < 0x1E00) {
                    D_801F44CC = 0x200;
                } else {
                    D_801F44CC = 0x80;
                }
                cardWriteFile(D_801F3CB0 << 4, D_801F46A0, &((s32 *)D_801F3CD0)[D_801F4B90 / 4], D_801F4B90 + 0x180, D_801F44CC);
                D_801F4B94 = D_801F4B90;
                D_801F4B90 += D_801F44CC;
                if (D_801F4B90 > 0x1E00) {
                    D_801F3CC8 = 2;
                } else {
                    D_801F3CC8 = 1;
                }
            } else {
                D_801F3CA4 = 0;
                D_801F3CAC = 0;
                D_801F3CBC[D_801F3CB0] = 0;
                saveFree();
                D_801F3CC8 = 0;
            }
        } else {
            cardClose();
            if (D_801F3CB8 != 0) {
                D_801F3CB8--;
                if (D_801F3CC8 > 0) {
                    for (i = 9; i != -1; i--) {
                        if (cardWriteFile(D_801F3CB0 << 4, D_801F46A0, &((s32 *)D_801F3CD0)[D_801F4B94 / 4], D_801F4B94 + 0x180, D_801F44CC) == 0) break;
                    }
                } else {
                    for (i = 9; i != -1; i--) {
                        if (cardWriteFile(D_801F3CB0 << 4, D_801F46A0, &D_801F44E8, 0, 0x180) != 0) break;
                    }
                }
                if (i != 0) break;
            }
            D_801F3CAC = 3;
            D_801F3CA4 = 0;
            saveFree();
        }
        break;
    case 5:
    case 6:
        break;
    }
}

/* Start using the memory cards. */
void cardStart(void) {
    s32 i;

    D_8006B43F = 0;
    for (i = 14; i >= 0; i--) {
        D_801F46D0[i][0].name[0] = 0;
    }
    D_801F3CBC[1] = 0;
    D_801F3CA4 = 0;
    D_801F3CB0 = 0;
    D_801F44E0 = 0;
    D_801F3CBC[0] = 0;
    D_801F3D30 = 0;
    func_80022964();
    D_801F468C = OpenEvent(SwCARD, EvSpIOE, EvMdINTR, cardEventDone);
    D_801F4690 = OpenEvent(SwCARD, EvSpERROR, EvMdINTR, cardEventError);
    D_801F4694 = OpenEvent(SwCARD, EvSpTIMOUT, EvMdINTR, cardEventTimeout);
    D_801F4698 = OpenEvent(SwCARD, EvSpNEW, EvMdINTR, cardEventNew);
    D_801F4B80 = OpenEvent(HwCARD, EvSpIOE, EvMdNOINTR, 0);
    D_801F4B84 = OpenEvent(HwCARD, EvSpERROR, EvMdNOINTR, 0);
    D_801F4B88 = OpenEvent(HwCARD, EvSpTIMOUT, EvMdNOINTR, 0);
    D_801F4B8C = OpenEvent(HwCARD, EvSpNEW, EvMdNOINTR, 0);
    EnableEvent(D_801F468C);
    EnableEvent(D_801F4690);
    EnableEvent(D_801F4694);
    EnableEvent(D_801F4698);
    EnableEvent(D_801F4B80);
    EnableEvent(D_801F4B84);
    EnableEvent(D_801F4B88);
    EnableEvent(D_801F4B8C);
    func_80022974();
    cardEventsForget();
}

/* Stop using the memory cards. */
void cardStop(void) {
    func_80022964();
    CloseEvent(D_801F468C);
    CloseEvent(D_801F4690);
    CloseEvent(D_801F4694);
    CloseEvent(D_801F4698);
    CloseEvent(D_801F4B80);
    CloseEvent(D_801F4B84);
    CloseEvent(D_801F4B88);
    CloseEvent(D_801F4B8C);
    func_80022974();
    D_8006B43F = 1;
}

/* Ask whether the card is there. */
void cardCheck(void) {
    if ((D_801F3CA4 == 0) && (cardExist(D_801F3CB0 * 0x10) != 0)) {
        D_801F3CA4 = 7;
    }
}

/* Read the file table of a card that is there. */
void cardReadTable(void) {
    if (D_801F3CA4 == 0 && (D_801F3CBC[D_801F3CB0] & 1) && !(D_801F3CBC[D_801F3CB0] & 4) && cardAccept(D_801F3CB0 << 4)) {
        D_801F3CA4 = 1;
    }
}

/* List the files of the card and the blocks they use. */
void cardListFiles(void) {
    char s[16];
    DIRENTRY b[15];
    s32 n;
    s32 i = 0;
    s32 j;

    if (D_801F3CA4 == 0 && (D_801F3CBC[D_801F3CB0] & 4) && !(D_801F3CBC[D_801F3CB0] & 0x10)) {
        D_801F4680[D_801F3CB0] = 0;
        cardGetFiles(D_801F3CB0 << 4, D_801F3110, b, &n);
        D_801F4680[D_801F3CB0] = n;
        for (; i < D_801F4680[D_801F3CB0]; i++) {
            D_801F46D0[i][D_801F3CB0] = b[i];
        }
        func_80029684(s, "%2d", D_801F4680[D_801F3CB0]);
        D_801F46C8[D_801F3CB0] = 0;
        for (i = 0; i < D_801F4680[D_801F3CB0]; i++) {
            s32 m = D_801F46D0[i][D_801F3CB0].size / 8192;
            for (j = 0; j < m; j++) {
                D_801F4B98[D_801F46C8[D_801F3CB0]][D_801F3CB0] = i;
                D_801F46C8[D_801F3CB0]++;
            }
        }
        D_801F3CBC[D_801F3CB0] |= 0x10;
    }
}

/* Read the header of the next file. */
void cardReadHeader(void) {
    s32 v = D_801F3CBC[D_801F3CB0];

    if (!(v & 0x20) && D_801F3CA4 == 0 && (v & 0x10)) {
loop:
        {
            if (D_801F44E0 >= 0xF) {
                D_801F44E0 = 0;
                D_801F3CA4 = 0;
                D_801F3CBC[D_801F3CB0] |= 0x20;
                return;
            }
            if (cardReadFile(D_801F3CB0 << 4, D_801F46D0[D_801F44E0][D_801F3CB0].name, &D_801F44E8, 0, 0x80) != 0) {
                D_801F44E0++;
                goto loop;
            }
            D_801F3CA4 = 4;
        }
    }
}

/* Load file a. */
void saveLoad(s32 a) {
    D_801F3C94 = 0;
    if (D_801F3CA4 == 0 && (D_801F3CBC[D_801F3CB0] & 0x10)) {
        D_801F3CD0 = func_8003D8F4(0x2000, 0, 6);
        D_801F3CB8 = 3;
        D_801F3CCC = 1;
        strcpy(D_801F46A0, D_801F46D0[a][D_801F3CB0].name);
        cardReadFile(D_801F3CB0 << 4, D_801F46D0[a][D_801F3CB0].name, D_801F3CD0, 0, 0x2000);
        D_801F3CA4 = 6;
    }
}

/* Save as game a; b: the file exists already. */
void saveWrite(s32 a, s32 b) {
    u8 unused[16]; /* FAKE: unused stack slot */
    char buf[8];
    s32 i;
    s32 r;
    Resource *res;

    if (D_801F3CA4 == 0 && (D_801F3CBC[D_801F3CB0] & 0x10)) {
        strcpy(D_801F46A0, "BASLUSP01041");
        strcat(D_801F46A0, "USCHRO\0"); /* FAKE: the \0 keeps gcc from sharing cardBlockIsOurs's "USCHRO" */
        func_80029684(buf, "%02d", a);
        strcat(D_801F46A0, buf);
        D_801F44E8.magic = 0x4353;
        D_801F44E8.type = 0x11;
        D_801F44E8.blocks = 1;
        strcpy(D_801F44E8.title, "\202\142\202\147\202\161\202\156\202\155\202\156\201\100\202\142\202\161\202\156\202\162\202\162\201\100");
        strcat(D_801F44E8.title, D_801F3CD4[a]);
        D_801F44E8.title[30] = 0;
        D_801F44E8.title[31] = 0;
        memset(D_801F44E8.info20, 0, 0xC);
        memset(D_801F44E8.pad56, 0, 0xA);
        D_801F44E8.h50 = 1;
        D_801F44E8.id[0] = 'C';
        D_801F44E8.id[1] = 'R';
        D_801F44E8.id[2] = 'D';
        D_801F44E8.id[3] = '0';
        res = func_80041F0C(7, 0x7762 + (((a + 1) / 10 + '0') << 16) + (((a + 1) % 10 + '0') << 24));
        if (res != 0) {
            memcpy(&D_801F44E8.image, func_80041F6C(res), 0x80);
        }
        bitsBegin(D_801F44E8.info);
        for (i = 0; i < 12; i++) {
            bitsWrite(D_8006EBC8.names[0].b[i], 8);
        }
        for (i = 0; i < 3; i++) {
            bitsWrite(D_8006EBC8.b2DE4[i] != 0xFF ? menuCharacterOf(D_8006EBC8.b2DE4[i]) : 0xFF, 8);
        }
        bitsWrite(D_8006B488, 0x20);
        bitsWrite(D_8006EBC8.money, 0x20);
        bitsWrite((s16)D_8006EBC8.h30AC < 100 ? (s16)D_8006EBC8.h30AC : 99, 8);
        bitsWrite(D_8006EBC8.h2310[0], 0x10);
        bitsWrite(D_8006EBC8.h2310[0x3F], 2);
        bitsEnd(D_801F44E8.info);
        cardReadFileIcon(a, D_801F44E8.icon, D_801F44E8.clut);
        if (b == 0) {
            i = 3;
            do {
                r = cardCreateFile(D_801F3CB0 * 16, D_801F46A0, 1);
                if (r == 0) {
                    break;
                }
                if (r == 2) {
                    i--;
                } else if (r == 7) {
                    D_801F3CAC = 1;
                    D_801F3CA4 = 0;
                    saveFree();
                    return;
                } else if (r != 0) {
                    D_801F3CAC = 10;
                    D_801F3CA4 = 0;
                    D_801F3CBC[0] = 0;
                    saveFree();
                    return;
                }
            } while (i != 0);
        }
        saveSeal();
        D_801F4B90 = 0;
        if (cardWriteFile(D_801F3CB0 * 16, D_801F46A0, &D_801F44E8, 0, 0x180) != 0) {
            D_801F3CAC = 3;
            D_801F3CA4 = 0;
            D_801F3CBC[0] = 0;
            saveFree();
        } else {
            D_801F3CA4 = 3;
            D_801F3CC8 = 0;
            D_801F3CB4 = 0;
            D_801F3CB8 = 10;
        }
    } else {
        saveFree();
        D_801F3CAC = 10;
    }
}

/* stray byte after the title string in the original rodata */
const u8 D_801F317B = 0x0D;

/* Sum of n bytes. */
s32 saveSum(void *p, s32 n) {
    s32 i;
    s32 sum = 0;

    for (i = 0; i < n; i++) {
        sum += ((u8 *)p)[i];
    }
    return sum;
}

/* Put the checksum and the version into the data. */
void saveSeal(void) {
    CardData *p = D_801F3CD0;
    s32 sum;

    sum = saveSum(p, 0x1E78);
    sum += saveSum(&D_801F44E8, sizeof(CardHeader));
    p->checksum = sum;
    p->version = 0x106;
}

/* Pack the save data into D_801F3CD0; returns the size. */
s32 savePack(void) {
    s32 i;
    s32 j;
    u32 v;
    s32 size;
    u8 *p;

    if (D_8006B43D != 0) {
        D_8006EBC8.w30B0 |= 0x400;
    } else {
        D_8006EBC8.w30B0 &= ~0x400;
    }
    D_801F3CD0 = func_8003D8F4(0x1E80, 0, 6);
    if (D_8006EBC8.h2310[0xB8] != 0) {
        D_8006EBC8.chars[D_8006EBC8.b2DE4[0]].portrait = D_801F4054;
        D_8006EBC8.chars[D_8006EBC8.b2DE4[1]].portrait = D_801F4056;
        D_8006EBC8.chars[D_8006EBC8.b2DE4[2]].portrait = D_801F4058;
    }
    D_801F3CD0->w0 = D_8006EBC8.w2710[0];
    D_801F3CD0->w4 = D_8006EBC8.w2710[1];
    for (i = 0; i < 0x200; i++) {
        D_801F3CD0->h8[i] = D_8006EBC8.h2310[i];
    }
    D_801F3CD0->time = D_8006B488;
    D_801F3CD0->money = D_8006EBC8.money;
    D_801F3CD0->recruited[0] = D_8006EBC8.recruited[0];
    D_801F3CD0->recruited[1] = D_8006EBC8.recruited[1];
    D_801F3CD0->w418 = D_8006EBC8.w30A8;
    for (i = 0; i < 4; i++) {
        D_801F3CD0->b41C[i] = D_8006EBC8.b2DE4[i];
    }
    D_801F3CD0->w420 = D_8006EBC8.w30B0;
    D_801F3CD0->b424 = D_8006EBC8.h30AC;
    D_801F3CD0->b425 = D_8006EBC8.h30AE;
    bitsBegin(D_801F3CD0->bits);
    for (i = 0; i < 0x180; i++) {
        bitsWrite(D_8006EBC8.h2718[i], 9);
    }
    for (i = 0; i < 0x180; i++) {
        bitsWrite(D_8006EBC8.b2A18[i], 7);
    }
    for (i = 0; i < 0xc0; i++) {
        bitsWrite(D_8006EBC8.h2B98[i], 9);
    }
    for (i = 0; i < 0xc0; i++) {
        bitsWrite(D_8006EBC8.b2D18[i], 7);
    }
    for (i = 0; i < 0x2C; i++) {
        for (j = 0; j < 0x30; j++) {
            bitsWrite(func_800DCA94(i, j), 3);
        }
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].wB0 & 0xFF, 8);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].b2, 8);
    }
    for (i = 0; i < 0x2C; i++) {
        for (j = 0; j < 0x30; j++) {
            bitsWrite(D_8006EBC8.chars[i].h40[j], 9);
        }
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].b18, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].bC0, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].bC1, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].b1A, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].bC2, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].bC3, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].b19, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].bC4, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].bC5, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].b1B, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].bC6, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].bC7, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].b1C, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].bC8, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].bC9, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].b1D, 7);
    }
    for (i = 0; i < 0x2C; i++) {
        for (j = 0; j < 8; j++) {
            bitsWrite(D_8006EBC8.h30B4[i * 8 + j], 10);
        }
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].hB8, 10);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].h16, 10);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].hBC, 10);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].h20, 9);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].h22, 9);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].h24[0], 9);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].h24[1], 9);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].h24[2], 9);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].portrait, 9);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].hBE, 10);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].bCA, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].bCB, 7);
    }
    for (i = 0; i < 0x2C; i++) {
        p = D_8006EBC8.names[i].b;
        for (j = 0; j < 6; j++) {
            v = *p++;
            if (v >= 0xF8) {
                v = (v - 0xF7) << 8;
                v |= *p++;
            }
            bitsWrite(v, 11);
        }
    }
    bitsWrite(D_8006EBC8.w3794[0], 0x20);
    bitsWrite(D_8006EBC8.w3794[1], 0x20);
    bitsWrite(D_8006EBC8.gone[0], 0x20);
    bitsWrite(D_8006EBC8.gone[1], 0x20);
    bitsWrite(D_800641A4, 0x20);
    bitsWrite(D_800641A8, 0x20);
    bitsWrite(D_800641AC, 0x20);
    bitsWrite(D_800641B0, 0x20);
    bitsWrite(D_8006EBC8.w37BC[0], 0x20);
    bitsWrite(D_8006EBC8.w37BC[1], 0x20);
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(D_8006EBC8.chars[i].wA8 & 0xFF, 8);
    }
    bitsWrite(D_8006EBC8.h37C4, 0x10);
    bitsWrite(D_8006EBC8.chars[0].element, 0x8);
    bitsWrite(D_8006EBC8.chars[43].element, 0x8);
    bitsWrite(D_8006EBC8.w37C8[0], 0x20);
    bitsWrite(D_8006EBC8.w37C8[1], 0x20);
    size = ((D_801F44C8 + 4) >> 3) + 0x5A7;
    bitsEnd(D_801F3CD0->bits);
    if (D_8006EBC8.h2310[0xB8] != 0) {
        D_801F4054 = D_8006EBC8.chars[D_8006EBC8.b2DE4[0]].portrait;
        D_8006EBC8.chars[D_8006EBC8.b2DE4[0]].portrait = D_8006EBC8.h2310[0xB8];
        D_801F4056 = D_8006EBC8.chars[D_8006EBC8.b2DE4[1]].portrait;
        D_8006EBC8.chars[D_8006EBC8.b2DE4[1]].portrait = D_8006EBC8.h2310[0xB9];
        D_801F4058 = D_8006EBC8.chars[D_8006EBC8.b2DE4[2]].portrait;
        D_8006EBC8.chars[D_8006EBC8.b2DE4[2]].portrait = D_8006EBC8.h2310[0xBA];
    }
    return size;
}

/* Set h30 of every character from file 0x7D. */
void saveSetGrids(void) {
    CharacterBase *h;
    s32 i, j;

    func_8004582C(6);
    h = func_8003D8F4(func_80044924(0x7D), 0, 6);
    func_80045F14(0x7D, h, 0);
    func_80044EE0(0);
    for (i = 0; i < 0x2C; i++) {
        for (j = 0; j < 8; j++) {
            D_8006EBC8.chars[i].h30[j] = h[i].h30[j];
        }
    }
    func_8003D504(h);
}

/* Unpack a loaded game into the save data; older versions lack the last parts. */
void saveUnpack(void) {
    s32 i, j, sum;
    u32 v;
    CardFile *base = (CardFile *)D_801F3CD0;
    CardData *p;
    s32 ver;
    u8 *s;

    p = &base->data;
    D_801F3CD0 = p;
    ver = *(s32 *)((u8 *)p + 0x1E78); /* p->version, which gives other code */
    sum = saveSum(p, 0x1E78);
    if (ver >= 0x103) {
        sum += saveSum(base, 0x180);
    }
    if (sum != p->checksum) {
        D_801F3C94 = 2;
        D_801F3CD0 = (CardData *)base;
        return;
    }
    D_801F3C94 = 1;
    saveSetGrids();
    D_8006EBC8.w2710[0] = D_801F3CD0->w0;
    D_8006EBC8.w2710[1] = D_801F3CD0->w4;
    for (i = 0; i < 0x200; i++) {
        D_8006EBC8.h2310[i] = D_801F3CD0->h8[i];
    }
    D_8006B488 = D_801F3CD0->time;
    D_8006EBC8.money = D_801F3CD0->money;
    D_8006EBC8.recruited[0] = D_801F3CD0->recruited[0];
    D_8006EBC8.recruited[1] = D_801F3CD0->recruited[1];
    D_8006EBC8.w30A8 = D_801F3CD0->w418;
    for (i = 0; i < 4; i++) {
        D_8006EBC8.b2DE4[i] = D_801F3CD0->b41C[i];
    }
    D_8006EBC8.w30B0 = D_801F3CD0->w420;
    D_8006EBC8.h30AC = D_801F3CD0->b424;
    D_8006EBC8.h30AE = D_801F3CD0->b425;
    bitsBegin(D_801F3CD0->bits);
    for (i = 0; i < 0x180; i++) {
        D_8006EBC8.h2718[i] = bitsRead(9);
    }
    for (i = 0; i < 0x180; i++) {
        D_8006EBC8.b2A18[i] = bitsRead(7);
    }
    for (i = 0; i < 0xC0; i++) {
        D_8006EBC8.h2B98[i] = bitsRead(9);
    }
    for (i = 0; i < 0xC0; i++) {
        D_8006EBC8.b2D18[i] = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        for (j = 0; j < 0x30; j++) {
            func_800DCADC(i, j, bitsRead(3));
        }
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].wB0 = bitsRead(8) & 0xFF;
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].b2 = bitsRead(8);
    }
    for (i = 0; i < 44; i++) {
        for (j = 0; j < 0x30; j++) {
            D_8006EBC8.chars[i].h40[j] = bitsRead(9);
        }
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].b18 = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].bC0 = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].bC1 = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].b1A = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].bC2 = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].bC3 = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].b19 = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].bC4 = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].bC5 = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].b1B = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].bC6 = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].bC7 = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].b1C = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].bC8 = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].bC9 = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].b1D = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        for (j = 0; j < 8; j++) {
            D_8006EBC8.h30B4[i * 8 + j] = bitsRead(10);
        }
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].hB8 = bitsRead(10);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].h16 = bitsRead(10);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].hBC = bitsRead(10);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].h20 = bitsRead(9);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].h22 = bitsRead(9);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].h24[0] = bitsRead(9);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].h24[1] = bitsRead(9);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].h24[2] = bitsRead(9);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].portrait = bitsRead(9);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].hBE = bitsRead(10);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].bCA = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        D_8006EBC8.chars[i].bCB = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        s = D_8006EBC8.names[i].b;
        for (j = 0; j < 6; j++) {
            v = bitsRead(11);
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
        elemLockPlaces(i);
    }
    D_8006EBC8.w3794[0] = bitsRead(0x20);
    D_8006EBC8.w3794[1] = bitsRead(0x20);
    D_8006EBC8.gone[0] = bitsRead(0x20);
    D_8006EBC8.gone[1] = bitsRead(0x20);
    D_800641A4 = bitsRead(0x20);
    D_800641A8 = bitsRead(0x20);
    D_800641AC = bitsRead(0x20);
    D_800641B0 = bitsRead(0x20);
    if (ver >= 0x101) {
        D_8006EBC8.w37BC[0] = bitsRead(0x20);
        D_8006EBC8.w37BC[1] = bitsRead(0x20);
    }
    if (ver >= 0x102) {
        for (i = 0; i < 44; i++) {
            D_8006EBC8.chars[i].wA8 = bitsRead(8) & 0xFF;
        }
    }
    if (ver >= 0x104) {
        D_8006EBC8.h37C4 = bitsRead(0x10);
    } else {
        D_8006EBC8.h37C4 = 0xFF;
    }
    if (ver >= 0x105) {
        D_8006EBC8.chars[0].element = bitsRead(8);
        D_8006EBC8.chars[43].element = bitsRead(8);
    } else {
        D_8006EBC8.chars[0].element = 8;
        D_8006EBC8.chars[43].element = 8;
    }
    if (ver >= 0x106) {
        D_8006EBC8.w37C8[0] = bitsRead(0x20);
        D_8006EBC8.w37C8[1] = bitsRead(0x20);
    } else {
        D_8006EBC8.w37C8[0] = D_8006EBC8.w37C8[1] = 0;
    }
    bitsEnd(D_801F3CD0->bits);
    D_8007E7A4 = D_8006EBC8.h2310[0x22];
    func_800DC324(1);
    D_801F3CD0 = (CardData *)base;
}

/* Free the buffer of the saved game. */
void saveFree(void) {
    if (D_801F3CD0) {
        func_8003D504(D_801F3CD0);
        D_801F3CD0 = 0;
    }
}
