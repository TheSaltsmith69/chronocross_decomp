#include "menu.h"

/* Memory card, and what a saved game consists of. */

extern char gCardAllFiles[];         /* "*" */
extern char gCardPathFormat[];         /* "bu%d%d:%s" */

/* An entry of file 0x7D. */
typedef struct {
    u8 pad0[0x30];
    u16 gridOpen[8];      /* 0x30 */
    u8 pad40[0x70];
} CharacterBase;

/* Forget the events of the hardware. */
void cardEventsClear(void) {
    TestEvent(gCardHwDone);
    TestEvent(gCardHwError);
    TestEvent(gCardHwTimeout);
    TestEvent(gCardHwNew);
}

/* Is the operation done? noWait 0: wait for it. operation: gets which one it was, result: gets its result
 * (CardResult). It works like MemCardSync of the library, but this is a version of the game's own. */
s32 cardSync(s32 noWait, s32 *operation, s32 *result) {
    s32 r = 0;
    s32 k;

loop:
    {
        if (gCardStep == 0) {
            return 0;
        }
        if (gCardStep == 1) {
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
                _card_clear(gCard << 4);
                cardEventWait();
                break;
            }
        } else if (gCardStep == 2) {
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
        } else if (gCardStep == 3) {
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
        } else if (gCardStep == 4) {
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
        if (result != 0) {
            *result = k;
        }
        if (operation != 0) {
            *operation = gCardStep;
        }
    }
    if (noWait == 0 && r == 0) {
        goto loop;
    }
    if (r != 0) {
        gCardStep = 0;
    }
    return r;
}

/* Ask whether a card is there; the answer comes as an event. */
s32 cardExist(s32 port) {
    s32 r;

    if (gCardStep != 0) {
        return 0;
    }

    cardEventsForget();

    r = _card_info(port);
    if (r != 0) {
        do { gCardStep = 1; } while (0);
    }
    return r;
}

/* Read the file table of a card. */
s32 cardAccept(s32 port) {
    s32 r;
    s32 k;
    if (gCardStep != 0) return 0;
    k = 2;
    cardEventsForget();
    do { r = _card_load(port); } while (0);
    if (r != 0) {
        do { gCardStep = k; } while (0);
    }
    return r;
}

/* List the files that match a name. */
s32 cardGetFiles(s32 port, char *name, DIRENTRY *entry, s32 *count) {
    char buf[0x88];
    s32 i, n;

    if (gCardStep != 0) {
        return -1;
    }
    formatText(buf, "bu%d%d:", (port >> 4) & 0xF, port & 0xF);
    strcat(buf, gCardAllFiles);
    n = 0;
    for (i = 2; i != -1; i--) {
        if (firstfile(buf, entry) == entry) {
            do {
                n++;
                entry++;
            } while (nextfile(entry) == entry);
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
    s32 handle;
    s32 ret;

    if (gCardStep != 0) {
        return -1;
    }
    formatText(path, gCardPathFormat, (port >> 4) & 0xF, port & 0xF, name);
    gCardOpenFile = 0;
    handle = open(path, 0x8002);
    if (handle != -1) {
        lseek(handle, offset, 0);
        gCardOpenFile = handle;
        cardEventsForget();
        cardEventsClear();
        ret = write(handle, buf, size);
        if (ret != -1) {
            ret = 0;
            gCardStep = 4;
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
    s32 handle;
    s32 ret;

    if (gCardStep != 0) {
        return -1;
    }
    formatText(path, gCardPathFormat, (port >> 4) & 0xF, port & 0xF, name);
    gCardOpenFile = 0;
    handle = open(path, 0x8001);
    if (handle != -1) {
        lseek(handle, offset, 0);
        gCardOpenFile = handle;
        cardEventsForget();
        cardEventsClear();
        ret = read(handle, buf, size);
        if (ret != -1) {
            ret = 0;
            gCardStep = 3;
        }
    } else {
        ret = -1;
    }
    return ret;
}

/* Close the open file. */
void cardClose(void) {
    if (gCardOpenFile != 0) {
        close(gCardOpenFile);
    }
    gCardOpenFile = 0;
}

/* Create a file. */
s32 cardCreateFile(s32 port, char *name, s32 blocks) {
    char buf[0x20];
    s32 handle;

    formatText(buf, gCardPathFormat, (port >> 4) & 0xF, port & 0xF, name);
    handle = open(buf, (blocks << 16) | 0x200);
    if (handle == -1) {
        return -1;
    }
    close(handle);
    return 0;
}

INCLUDE_RODATA("asm/ov_menu/nonmatchings/card", gCardAllFiles);

INCLUDE_RODATA("asm/ov_menu/nonmatchings/card", gCardPathFormat);

/* Memory card event handler: op is the running operation, event the event that arrived. */
void cardHandle(s32 op, s32 event) {
    s32 i;

    switch (op) {
    case 1:
        gCardBusyWith = 0;
        switch ((CardResult)event) {
        case CARD_OK:
            gCardHeaderFile = 0;
            gCardStates[gCard] |= 1;
            gCardFailures = 0;
            break;
        case CARD_TIMEOUT:
            gCardStates[gCard] = 0;
            gCardFailures++;
            break;
        case CARD_ERROR:
            gCardStates[gCard] = 0;
            gCardFailures++;
            break;
        case CARD_NEW:
            gCardStates[gCard] = 1;
            break;
        }
        break;
    case 2:
        switch ((CardResult)event) {
        case CARD_OK:
            gCardStates[gCard] |= 2;
            if (gCardStates[gCard] & 2) {
                gCardStates[gCard] |= 4;
            }
            gCardHeaderFile = 0;
            break;
        case CARD_TIMEOUT:
            gCardStates[gCard] = 0;
            break;
        case CARD_ERROR:
            gCardStates[gCard] = 0;
            break;
        case CARD_UNFORMATTED:
            gCardStates[gCard] |= 8;
            break;
        }
        gCardBusyWith = 0;
        break;
    case 3:
        cardClose();
        if ((u32)event < 4) {
            if (event == 0) {
                gCardTriesLeft = 10;
                if (gCardLoadsGame) {
                    saveUnpack();
                    saveFree();
                    gCardLoadsGame = 0;
                }
                *(CardSector *)&gCardHeaders[gCardHeaderFile] = *(CardSector *)&gCardHeader;
                gCardBusyWith = 0;
                gCardHeaderFile++;
                break;
            }
        }
        if (gCardTriesLeft != 0 && gCardLoadsGame != 0) {
            cardReadFile(gCard << 4, gCardFileName, gCardData, 0, 0x2000);
            gCardTriesLeft--;
        } else {
            saveFree();
            gCardHeaderFile = 0;
            gCardLoadsGame = 0;
            gCardBusyWith = 0;
            gCardStates[gCard] = 0;
        }
        break;
    case 4:
        if (event == 0) {
            cardClose();
            if (gCardWriteStep < 2) {
                gCardTriesLeft = 10;
                if (gCardWritten < 0x1E00) {
                    gCardPartSize = 0x200;
                } else {
                    gCardPartSize = 0x80;
                }
                cardWriteFile(gCard << 4, gCardFileName, &((s32 *)gCardData)[gCardWritten / 4], gCardWritten + 0x180, gCardPartSize);
                gCardWrittenBefore = gCardWritten;
                gCardWritten += gCardPartSize;
                if (gCardWritten > 0x1E00) {
                    gCardWriteStep = 2;
                } else {
                    gCardWriteStep = 1;
                }
            } else {
                gCardBusyWith = 0;
                gCardError = 0;
                gCardStates[gCard] = 0;
                saveFree();
                gCardWriteStep = 0;
            }
        } else {
            cardClose();
            if (gCardTriesLeft != 0) {
                gCardTriesLeft--;
                if (gCardWriteStep > 0) {
                    for (i = 9; i != -1; i--) {
                        if (cardWriteFile(gCard << 4, gCardFileName, &((s32 *)gCardData)[gCardWrittenBefore / 4], gCardWrittenBefore + 0x180, gCardPartSize) == 0) break;
                    }
                } else {
                    for (i = 9; i != -1; i--) {
                        if (cardWriteFile(gCard << 4, gCardFileName, &gCardHeader, 0, 0x180) != 0) break;
                    }
                }
                if (i != 0) break;
            }
            gCardError = 3;
            gCardBusyWith = 0;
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

    gResetAllowed = 0;
    for (i = 14; i >= 0; i--) {
        gCardFiles[i][0].name[0] = 0;
    }
    gCardStates[1] = 0;
    gCardBusyWith = 0;
    gCard = 0;
    gCardHeaderFile = 0;
    gCardStates[0] = 0;
    gCardEventsForgotten = 0;
    EnterCriticalSection();
    gCardSwDone = OpenEvent(SwCARD, EvSpIOE, EvMdINTR, cardEventDone);
    gCardSwError = OpenEvent(SwCARD, EvSpERROR, EvMdINTR, cardEventError);
    gCardSwTimeout = OpenEvent(SwCARD, EvSpTIMOUT, EvMdINTR, cardEventTimeout);
    gCardSwNew = OpenEvent(SwCARD, EvSpNEW, EvMdINTR, cardEventNew);
    gCardHwDone = OpenEvent(HwCARD, EvSpIOE, EvMdNOINTR, 0);
    gCardHwError = OpenEvent(HwCARD, EvSpERROR, EvMdNOINTR, 0);
    gCardHwTimeout = OpenEvent(HwCARD, EvSpTIMOUT, EvMdNOINTR, 0);
    gCardHwNew = OpenEvent(HwCARD, EvSpNEW, EvMdNOINTR, 0);
    EnableEvent(gCardSwDone);
    EnableEvent(gCardSwError);
    EnableEvent(gCardSwTimeout);
    EnableEvent(gCardSwNew);
    EnableEvent(gCardHwDone);
    EnableEvent(gCardHwError);
    EnableEvent(gCardHwTimeout);
    EnableEvent(gCardHwNew);
    ExitCriticalSection();
    cardEventsForget();
}

/* Stop using the memory cards. */
void cardStop(void) {
    EnterCriticalSection();
    CloseEvent(gCardSwDone);
    CloseEvent(gCardSwError);
    CloseEvent(gCardSwTimeout);
    CloseEvent(gCardSwNew);
    CloseEvent(gCardHwDone);
    CloseEvent(gCardHwError);
    CloseEvent(gCardHwTimeout);
    CloseEvent(gCardHwNew);
    ExitCriticalSection();
    gResetAllowed = 1;
}

/* Ask whether the card is there. */
void cardCheck(void) {
    if ((gCardBusyWith == 0) && (cardExist(gCard * 0x10) != 0)) {
        gCardBusyWith = 7;
    }
}

/* Read the file table of a card that is there. */
void cardReadTable(void) {
    if (gCardBusyWith == 0 && (gCardStates[gCard] & 1) && !(gCardStates[gCard] & 4) && cardAccept(gCard << 4)) {
        gCardBusyWith = 1;
    }
}

/* List the files of the card and the blocks they use. */
void cardListFiles(void) {
    char pattern[16];
    DIRENTRY b[15];
    s32 n;
    s32 i = 0;
    s32 j;

    if (gCardBusyWith == 0 && (gCardStates[gCard] & 4) && !(gCardStates[gCard] & 0x10)) {
        gCardFileCounts[gCard] = 0;
        cardGetFiles(gCard << 4, gCardAllFiles, b, &n);
        gCardFileCounts[gCard] = n;
        for (; i < gCardFileCounts[gCard]; i++) {
            gCardFiles[i][gCard] = b[i];
        }
        formatText(pattern, "%2d", gCardFileCounts[gCard]);
        gCardBlocksUsed[gCard] = 0;
        for (i = 0; i < gCardFileCounts[gCard]; i++) {
            s32 blocks = gCardFiles[i][gCard].size / 8192;
            for (j = 0; j < blocks; j++) {
                gCardFileOfBlock[gCardBlocksUsed[gCard]][gCard] = i;
                gCardBlocksUsed[gCard]++;
            }
        }
        gCardStates[gCard] |= 0x10;
    }
}

/* Read the header of the next file. */
void cardReadHeader(void) {
    s32 v = gCardStates[gCard];

    if (!(v & 0x20) && gCardBusyWith == 0 && (v & 0x10)) {
loop:
        {
            if (gCardHeaderFile >= 0xF) {
                gCardHeaderFile = 0;
                gCardBusyWith = 0;
                gCardStates[gCard] |= 0x20;
                return;
            }
            if (cardReadFile(gCard << 4, gCardFiles[gCardHeaderFile][gCard].name, &gCardHeader, 0, 0x80) != 0) {
                gCardHeaderFile++;
                goto loop;
            }
            gCardBusyWith = 4;
        }
    }
}

/* Load a file. */
void saveLoad(s32 file) {
    gCardLoadResult = 0;
    if (gCardBusyWith == 0 && (gCardStates[gCard] & 0x10)) {
        gCardData = memAlloc(0x2000, 0, 6);
        gCardTriesLeft = 3;
        gCardLoadsGame = 1;
        strcpy(gCardFileName, gCardFiles[file][gCard].name);
        cardReadFile(gCard << 4, gCardFiles[file][gCard].name, gCardData, 0, 0x2000);
        gCardBusyWith = 6;
    }
}

/* Save as this file; exists: it is on the card already. */
void saveWrite(s32 file, s32 exists) {
    u8 unused[16]; /* FAKE: unused stack slot */
    char buf[8];
    s32 i;
    s32 r;
    Resource *res;

    if (gCardBusyWith == 0 && (gCardStates[gCard] & 0x10)) {
        strcpy(gCardFileName, "BASLUSP01041");
        strcat(gCardFileName, "USCHRO\0"); /* FAKE: the \0 keeps gcc from sharing cardBlockIsOurs's "USCHRO" */
        formatText(buf, "%02d", file);
        strcat(gCardFileName, buf);
        gCardHeader.magic = 0x4353;
        gCardHeader.type = 0x11;
        gCardHeader.blocks = 1;
        strcpy(gCardHeader.title, "\202\142\202\147\202\161\202\156\202\155\202\156\201\100\202\142\202\161\202\156\202\162\202\162\201\100");
        strcat(gCardHeader.title, gCardNumbersSjis[file]);
        gCardHeader.title[30] = 0;
        gCardHeader.title[31] = 0;
        memset(gCardHeader.info20, 0, 0xC);
        memset(gCardHeader.pad56, 0, 0xA);
        gCardHeader.npocketIcons = 1;
        gCardHeader.id[0] = 'C';
        gCardHeader.id[1] = 'R';
        gCardHeader.id[2] = 'D';
        gCardHeader.id[3] = '0';
        res = resourceFind(7, 0x7762 + (((file + 1) / 10 + '0') << 16) + (((file + 1) % 10 + '0') << 24));
        if (res != 0) {
            memcpy(&gCardHeader.image, resourceData(res), 0x80);
        }
        bitsBegin(gCardHeader.info);
        for (i = 0; i < 12; i++) {
            bitsWrite(gSave.names[0].b[i], 8);
        }
        for (i = 0; i < 3; i++) {
            bitsWrite(gSave.party[i] != 0xFF ? menuCharacterOf(gSave.party[i]) : 0xFF, 8);
        }
        bitsWrite(gPlayTime, 0x20);
        bitsWrite(gSave.money, 0x20);
        bitsWrite((s16)gSave.stars < 100 ? (s16)gSave.stars : 99, 8);
        bitsWrite(gSave.story[0], 0x10);
        bitsWrite(gSave.story[0x3F], 2);
        bitsEnd(gCardHeader.info);
        cardReadFileIcon(file, gCardHeader.icon, gCardHeader.clut);
        if (exists == 0) {
            i = 3;
            do {
                r = cardCreateFile(gCard * 16, gCardFileName, 1);
                if (r == 0) {
                    break;
                }
                if (r == 2) {
                    i--;
                } else if (r == 7) {
                    gCardError = 1;
                    gCardBusyWith = 0;
                    saveFree();
                    return;
                } else if (r != 0) {
                    gCardError = 10;
                    gCardBusyWith = 0;
                    gCardStates[0] = 0;
                    saveFree();
                    return;
                }
            } while (i != 0);
        }
        saveSeal();
        gCardWritten = 0;
        if (cardWriteFile(gCard * 16, gCardFileName, &gCardHeader, 0, 0x180) != 0) {
            gCardError = 3;
            gCardBusyWith = 0;
            gCardStates[0] = 0;
            saveFree();
        } else {
            gCardBusyWith = 3;
            gCardWriteStep = 0;
            gCardUnused3CB4 = 0;
            gCardTriesLeft = 10;
        }
    } else {
        saveFree();
        gCardError = 10;
    }
}

/* stray byte after the title string in the original rodata */
const u8 gCardEndByte = 0x0D;

/* Sum of n bytes. */
s32 saveSum(void *data, s32 n) {
    s32 i;
    s32 sum = 0;

    for (i = 0; i < n; i++) {
        sum += ((u8 *)data)[i];
    }
    return sum;
}

/* Put the checksum and the version into the data. */
void saveSeal(void) {
    CardData *data = gCardData;
    s32 sum;

    sum = saveSum(data, 0x1E78);
    sum += saveSum(&gCardHeader, sizeof(CardHeader));
    data->checksum = sum;
    data->version = 0x106;
}

/* Pack the save data into gCardData; returns the size. */
s32 savePack(void) {
    s32 i;
    s32 j;
    u32 v;
    s32 size;
    u8 *letter;

    if (gVibrationOn != 0) {
        gSave.settings |= 0x400;
    } else {
        gSave.settings &= ~0x400;
    }
    gCardData = memAlloc(0x1E80, 0, 6);
    if (gSave.story[0xB8] != 0) {
        gSave.chars[gSave.party[0]].portrait = gRealPortrait0;
        gSave.chars[gSave.party[1]].portrait = gRealPortrait1;
        gSave.chars[gSave.party[2]].portrait = gRealPortrait2;
    }
    gCardData->keyItems0 = gSave.keyItems[0];
    gCardData->keyItems1 = gSave.keyItems[1];
    for (i = 0; i < 0x200; i++) {
        gCardData->story[i] = gSave.story[i];
    }
    gCardData->time = gPlayTime;
    gCardData->money = gSave.money;
    gCardData->recruited[0] = gSave.recruited[0];
    gCardData->recruited[1] = gSave.recruited[1];
    gCardData->growthPoints = gSave.growthPoints;
    for (i = 0; i < 4; i++) {
        gCardData->party[i] = gSave.party[i];
    }
    gCardData->settings = gSave.settings;
    gCardData->stars = gSave.stars;
    gCardData->summonStars = gSave.summonStars;
    bitsBegin(gCardData->bits);
    for (i = 0; i < 0x180; i++) {
        bitsWrite(gSave.items[i], 9);
    }
    for (i = 0; i < 0x180; i++) {
        bitsWrite(gSave.itemCounts[i], 7);
    }
    for (i = 0; i < 0xc0; i++) {
        bitsWrite(gSave.elements[i], 9);
    }
    for (i = 0; i < 0xc0; i++) {
        bitsWrite(gSave.elementCounts[i], 7);
    }
    for (i = 0; i < 0x2C; i++) {
        for (j = 0; j < 0x30; j++) {
            bitsWrite(gridUsesGet(i, j), 3);
        }
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].status & 0xFF, 8);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].unused2, 8);
    }
    for (i = 0; i < 0x2C; i++) {
        for (j = 0; j < 0x30; j++) {
            bitsWrite(gSave.chars[i].grid[j], 9);
        }
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].strength, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].strengthBefore, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].strengthGrowth, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].accuracy, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].accuracyBefore, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].accuracyGrowth, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].resistance, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].resistanceBefore, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].resistanceGrowth, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].agility, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].agilityBefore, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].agilityGrowth, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].magic, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].magicBefore, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].magicGrowth, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].magicResistance, 7);
    }
    for (i = 0; i < 0x2C; i++) {
        for (j = 0; j < 8; j++) {
            bitsWrite(gSave.gridOpen[i * 8 + j], 10);
        }
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].hp, 10);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].maxHp, 10);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].hpBefore, 10);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].weapon, 9);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].armor, 9);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].accessories[0], 9);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].accessories[1], 9);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].accessories[2], 9);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].portrait, 9);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].hpGrowth, 10);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].magicResistanceBefore, 7);
    }
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].magicResistanceGrowth, 7);
    }
    for (i = 0; i < 0x2C; i++) {
        letter = gSave.names[i].b;
        for (j = 0; j < 6; j++) {
            v = *letter++;
            if (v >= 0xF8) {
                v = (v - 0xF7) << 8;
                v |= *letter++;
            }
            bitsWrite(v, 11);
        }
    }
    bitsWrite(gSave.pinned[0], 0x20);
    bitsWrite(gSave.pinned[1], 0x20);
    bitsWrite(gSave.gone[0], 0x20);
    bitsWrite(gSave.gone[1], 0x20);
    bitsWrite(gButtonsField, 0x20);
    bitsWrite(gButtonsFieldMore, 0x20);
    bitsWrite(gButtonsBattle, 0x20);
    bitsWrite(gButtonsBattleMore, 0x20);
    bitsWrite(gSave.oldFriends[0], 0x20);
    bitsWrite(gSave.oldFriends[1], 0x20);
    for (i = 0; i < 0x2c; i++) {
        bitsWrite(gSave.chars[i].itemStatus & 0xFF, 8);
    }
    bitsWrite(gSave.windowPictures, 0x10);
    bitsWrite(gSave.chars[0].element, 0x8);
    bitsWrite(gSave.chars[43].element, 0x8);
    bitsWrite(gSave.lastGame[0], 0x20);
    bitsWrite(gSave.lastGame[1], 0x20);
    size = ((gBitsCount + 4) >> 3) + 0x5A7;
    bitsEnd(gCardData->bits);
    if (gSave.story[0xB8] != 0) {
        gRealPortrait0 = gSave.chars[gSave.party[0]].portrait;
        gSave.chars[gSave.party[0]].portrait = gSave.story[0xB8];
        gRealPortrait1 = gSave.chars[gSave.party[1]].portrait;
        gSave.chars[gSave.party[1]].portrait = gSave.story[0xB9];
        gRealPortrait2 = gSave.chars[gSave.party[2]].portrait;
        gSave.chars[gSave.party[2]].portrait = gSave.story[0xBA];
    }
    return size;
}

/* Set gridOpen of every character from file 0x7D. */
void saveSetGrids(void) {
    CharacterBase *h;
    s32 i, j;

    fileSetDirectory(6);
    h = memAlloc(fileSize(0x7D), 0, 6);
    fileLoad(0x7D, h, 0);
    filesWait(0);
    for (i = 0; i < 0x2C; i++) {
        for (j = 0; j < 8; j++) {
            gSave.chars[i].gridOpen[j] = h[i].gridOpen[j];
        }
    }
    memFree(h);
}

/* Unpack a loaded game into the save data; older versions lack the last parts. */
void saveUnpack(void) {
    s32 i, j, sum;
    u32 v;
    CardFile *base = (CardFile *)gCardData;
    CardData *data;
    s32 ver;
    u8 *letter;

    data = &base->data;
    gCardData = data;
    ver = *(s32 *)((u8 *)data + 0x1E78); /* data->version, which gives other code */
    sum = saveSum(data, 0x1E78);
    if (ver >= 0x103) {
        sum += saveSum(base, 0x180);
    }
    if (sum != data->checksum) {
        gCardLoadResult = 2;
        gCardData = (CardData *)base;
        return;
    }
    gCardLoadResult = 1;
    saveSetGrids();
    gSave.keyItems[0] = gCardData->keyItems0;
    gSave.keyItems[1] = gCardData->keyItems1;
    for (i = 0; i < 0x200; i++) {
        gSave.story[i] = gCardData->story[i];
    }
    gPlayTime = gCardData->time;
    gSave.money = gCardData->money;
    gSave.recruited[0] = gCardData->recruited[0];
    gSave.recruited[1] = gCardData->recruited[1];
    gSave.growthPoints = gCardData->growthPoints;
    for (i = 0; i < 4; i++) {
        gSave.party[i] = gCardData->party[i];
    }
    gSave.settings = gCardData->settings;
    gSave.stars = gCardData->stars;
    gSave.summonStars = gCardData->summonStars;
    bitsBegin(gCardData->bits);
    for (i = 0; i < 0x180; i++) {
        gSave.items[i] = bitsRead(9);
    }
    for (i = 0; i < 0x180; i++) {
        gSave.itemCounts[i] = bitsRead(7);
    }
    for (i = 0; i < 0xC0; i++) {
        gSave.elements[i] = bitsRead(9);
    }
    for (i = 0; i < 0xC0; i++) {
        gSave.elementCounts[i] = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        for (j = 0; j < 0x30; j++) {
            gridUsesSet(i, j, bitsRead(3));
        }
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].status = bitsRead(8) & 0xFF;
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].unused2 = bitsRead(8);
    }
    for (i = 0; i < 44; i++) {
        for (j = 0; j < 0x30; j++) {
            gSave.chars[i].grid[j] = bitsRead(9);
        }
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].strength = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].strengthBefore = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].strengthGrowth = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].accuracy = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].accuracyBefore = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].accuracyGrowth = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].resistance = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].resistanceBefore = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].resistanceGrowth = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].agility = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].agilityBefore = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].agilityGrowth = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].magic = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].magicBefore = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].magicGrowth = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].magicResistance = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        for (j = 0; j < 8; j++) {
            gSave.gridOpen[i * 8 + j] = bitsRead(10);
        }
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].hp = bitsRead(10);
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].maxHp = bitsRead(10);
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].hpBefore = bitsRead(10);
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].weapon = bitsRead(9);
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].armor = bitsRead(9);
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].accessories[0] = bitsRead(9);
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].accessories[1] = bitsRead(9);
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].accessories[2] = bitsRead(9);
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].portrait = bitsRead(9);
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].hpGrowth = bitsRead(10);
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].magicResistanceBefore = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        gSave.chars[i].magicResistanceGrowth = bitsRead(7);
    }
    for (i = 0; i < 44; i++) {
        letter = gSave.names[i].b;
        for (j = 0; j < 6; j++) {
            v = bitsRead(11);
            do {
                if (v & 0x700) {
                    *letter++ = ((v & 0x700) >> 8) + 0xF7;
                }
            } while (0);
            *letter++ = v;
        }
        *letter = 0;
    }
    for (i = 0; i < 44; i++) {
        elemLockPlaces(i);
    }
    gSave.pinned[0] = bitsRead(0x20);
    gSave.pinned[1] = bitsRead(0x20);
    gSave.gone[0] = bitsRead(0x20);
    gSave.gone[1] = bitsRead(0x20);
    gButtonsField = bitsRead(0x20);
    gButtonsFieldMore = bitsRead(0x20);
    gButtonsBattle = bitsRead(0x20);
    gButtonsBattleMore = bitsRead(0x20);
    if (ver >= 0x101) {
        gSave.oldFriends[0] = bitsRead(0x20);
        gSave.oldFriends[1] = bitsRead(0x20);
    }
    if (ver >= 0x102) {
        for (i = 0; i < 44; i++) {
            gSave.chars[i].itemStatus = bitsRead(8) & 0xFF;
        }
    }
    if (ver >= 0x104) {
        gSave.windowPictures = bitsRead(0x10);
    } else {
        gSave.windowPictures = 0xFF;
    }
    if (ver >= 0x105) {
        gSave.chars[0].element = bitsRead(8);
        gSave.chars[43].element = bitsRead(8);
    } else {
        gSave.chars[0].element = 8;
        gSave.chars[43].element = 8;
    }
    if (ver >= 0x106) {
        gSave.lastGame[0] = bitsRead(0x20);
        gSave.lastGame[1] = bitsRead(0x20);
    } else {
        gSave.lastGame[0] = gSave.lastGame[1] = 0;
    }
    bitsEnd(gCardData->bits);
    gWindowFrame = gSave.story[0x22];
    settingsUse(1);
    gCardData = (CardData *)base;
}

/* Free the buffer of the saved game. */
void saveFree(void) {
    if (gCardData) {
        memFree(gCardData);
        gCardData = 0;
    }
}
