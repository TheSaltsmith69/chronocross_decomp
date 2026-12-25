#include "common.h"
#include "game.h"

/* Files from the disc, or from the PC of a developer. Compiled without optimization. */

/* Commands for the drive that are sent one after the other. */
enum {
    CMD_RESTART = 1,     /* if it fails, start again with the first one of the list */
    CMD_LID = 2,         /* an open lid counts as a failure */
    CMD_READY_ON = 4,    /* it is done: data can come again (the callback from D_8008781C) */
    CMD_READY_OFF = 8    /* it has failed: no data until then */
};
typedef struct {
    u8 cmd;              /* CdlSetloc, ... */
    u8 hasParam;
    u16 flags;           /* CMD_* */
    s32 param;           /* its 4 bytes */
} CdCmd;

typedef struct CdCmdList {
    u8 next;             /* the next command to send */
    u8 onError;          /* what to do first if one fails, see cdListRetry. 0: this is such a list itself, ... */
    u8 count;
    u8 max;
    CdCmd cmds[8];
    struct CdCmdList *parent;   /* ... it goes on with this one */
} CdCmdList;

/* Of the fat, format 1. */
typedef struct { s32 sector, size; } FatEntry;

#define SECTOR 0x800
#define DATA_OFFSET 0x24    /* of a SectorBuffer, after the entries */

extern CdCmdList D_80087830;          /* commands */
extern CdCmdList D_800878A0;          /* those after an error */
extern CdCmdList *D_80087978;         /* the list that is running */
extern void *D_8008781C;              /* callback that is switched off now */
extern s32 D_8008793C;                /* 1: commands are running */
extern s32 D_80087908, D_80087948;    /* 1: try again after so many calls of filesLoading */
extern u32 D_80087944;                /* errors in a row */

extern u8 *D_80087950;                /* the DiscSetup: the table of the files, ... */
extern u16 *D_80087954;               /* ... of the directories: number of the first file, ... */
extern s32 D_80087958;                /* ... the names on the PC, 0: read from the disc */
extern s32 D_80087960, D_80087964;    /* their sectors, ... */
extern s32 D_8008796C, D_80087970;    /* ... sizes */
extern u16 D_80087974;                /* format of the table */
extern s32 D_80087898;                /* 1: from the disc, 0: from the PC, -1: from the disc, tables not loaded */
extern s32 D_80087878, D_8008787C;    /* the directory, its first file */

/* What is loading. */
extern s32 D_800878F0;                /* files that are left */
extern s32 D_800878F4;                /* bytes of this one that are left */
extern s32 D_80087930;                /* its number */
extern s32 D_80087904;                /* the next sector, ... */
extern u8 D_80087920[4];              /* ... as minute, second, sector */
extern u8 *D_8008792C;                /* where it goes */
extern s32 D_800878E8;                /* how */
extern s32 D_80087928;                /* 1: stop it */
extern s32 D_80087810[3];             /* start of a sector: its place, the subheader */
extern u8 D_80087010[SECTOR];         /* what nobody needs */
extern s32 D_8006B4CC;                /* the file on the PC, -1: none */
/* Some files: */
extern FileLoad *D_800878FC;          /* the list, ... */
extern s32 D_800878EC;                /* ... place in it (with a SectorBuffer: the next entry) */
extern s32 D_800878F8;                /* first file of the directory */
extern s32 D_8008791C;                /* files that are left to read */
extern s32 D_80087910;                /* 1: skip sectors until the next file */
extern s32 D_80087884;                /* so many sectors are skipped at most, else seek */
/* The SectorBuffer: */
extern SectorBuffer *D_80087828;
extern SectorEntry *D_80087880;
extern s32 D_80087940;                /* its entries */
extern s32 D_80087938;                /* number for the next sector that is read, ... */
extern s32 D_80087900;                /* ... that has arrived, ... */
extern s32 D_8008789C;                /* ... that is given out */
extern s16 D_80087924;                /* the next sector of the picture of a movie */

/* Counters. */
extern s32 D_8006B4B4, D_8006B4B8, D_8006B4BC;    /* commands: sent, failed, done */
extern s32 D_8006B4C0, D_8006B4C4, D_8006B4C8;    /* sectors: all, good, from a wrong place */

void cdListBegin(CdCmdList *, u8 onError);
s32 cdListAdd(CdCmdList *, u8 cmd, u8 *param, u8 flags);
s32 cdListSend(CdCmdList *);
s32 cdListNext(CdCmdList *);
void cdListRetry(s32);
void cdListGoOn(s32);
void cdCommandDone(u8, u8 *);
void filesCancel();
s32 discFileSector(s32);
s32 discFileSize(s32);
s32 fileSector(s32 file);
void discSetMode(s32 mode);
void discSeekNoWait(s32 sector);
s32 fileLoadStart(s32 file, void *dst, s32 how);
void fileLoadPrepare(s32 sector, s32 size, void *dst, FileLoad *list);
void cdSectorToFile(u8, u8 *);
void cdSectorToBuffer(u8, u8 *);
void cdSectorToList(u8, u8 *);
void cdSectorArrived(u8, s32);
void cdListSectorArrived(u8, s32);
SectorBuffer *sectorBufferUse(SectorBuffer *);
s32 sectorBufferClear(void);
void imagesSectorArrived(u8, u8 *);
void imagesSectorFromPc(u8, u8 *);
void func_80028648(void);             /* PCinit */
void *memAllocTop();                  /* get memory (size, 0, kind) */
void memFree2(void *);                /* free */

/* Start: disc says where the tables of the files are. */
void discInit(DiscSetup *disc) {
    *(DiscSetup *)&D_80087950 = *disc;
    if (D_80087958 == 0 || D_80087958 == -1) {
        while (CdInit() == 0) {}
        CdSetDebug(0);
        CdDataCallback(0);
        CdSyncCallback(0);
        CdReadyCallback(0);
        D_8008793C = 0;
        CdControlF(CdlStandby, 0);
        discSetMode(CdlModeSpeed | CdlModeSize1);
        filesWait(0);
        VSync(3);
    } else {
        func_80028648();
    }
    D_80087884 = 0x10;
    D_8008793C = 0;
    D_800878F0 = 0;
    D_800878F4 = 0;
    D_80087828 = 0;
    D_8006B4CC = -1;
    D_80087898 = 0;
    if (D_80087958 == 0) {
        D_80087898 = 1;
        sectorsLoad(D_80087960, D_80087950, D_8008796C, 0);
        filesWait(0);
        sectorsLoad(D_80087964, D_80087954, D_80087970, 0);
        filesWait(0);
    }
    if (D_80087958 == -1) {
        D_80087898 = -1;
        D_80087958 = 0;
    }
}

/* Stop loading and wait; the drive reads with double speed after that, ... */
void discStop(void) {
    s32 unused;
    s32 i;
    u8 buf[4];
    filesCancel(0);
    filesWait(0);
    if (D_80087958 == 0) {
        for (i = 0; i < 4; i++) {
            buf[i] = 0;
        }
        buf[0] = CdlModeSpeed | CdlModeSize1;
        cdListBegin(&D_80087830, 1);
        cdListAdd(&D_80087830, CdlPause, 0, 0);
        cdListAdd(&D_80087830, CdlSetmode, buf, 0);
        cdListAdd(&D_80087830, CdlPause, 0, 0);
        cdListSend(&D_80087830);
        filesWait(0);
        VSync(3);
        CdDataCallback(0);
        CdSyncCallback(0);
        CdReadyCallback(0);
    }
    D_800878F0 = 0;
    D_800878F4 = 0;
    D_8008793C = 0;
}

/* ... with single speed, and it stops. */
void discStopSlow(void) {
    s32 unused;
    s32 i;
    u8 buf[4];
    filesCancel(0);
    filesWait(0);
    if (D_80087958 == 0) {
        for (i = 0; i < 4; i++) {
            buf[i] = 0;
        }
        buf[0] = CdlModeSpeed;
        cdListBegin(&D_80087830, 1);
        cdListAdd(&D_80087830, CdlStop, 0, 0);
        cdListAdd(&D_80087830, CdlSetmode, buf, 0);
        cdListAdd(&D_80087830, CdlStop, 0, 0);
        cdListSend(&D_80087830);
        filesWait(0);
        VSync(3);
        CdDataCallback(0);
        CdSyncCallback(0);
        CdReadyCallback(0);
        VSync(3);
    }
    D_800878F0 = 0;
    D_800878F4 = 0;
    D_8008793C = 0;
}

/* First sector of file n of the disc. */
s32 discFileSector(s32 n) {
    s32 ret;
    s32 *fat2;
    FatEntry *fat1;
    switch (D_80087974) {
    case 0:
        ret = ((D_80087950 + n * 7)[2] << 16) + ((D_80087950 + n * 7)[1] << 8) + (D_80087950 + n * 7)[0];
        break;
    case 1:
        fat1 = (FatEntry *)D_80087950;
        ret = fat1[n].sector;
        break;
    case 2:
        fat2 = (s32 *)D_80087950;
        ret = fat2[n] & 0x7FFFFF;
        break;
    }
    return ret;
}

/* Its size. In format 2 this comes from the start of the next one: bits 0 to 22: sector, 23: there is no
 * such file, 24 to 31: how much of the last sector is not used, in 8 bytes. */
s32 discFileSize(s32 n) {
    s32 ret;
    s32 unused;
    u32 *fat2;
    FatEntry *fat1;
    switch (D_80087974) {
    case 0:
        ret = ((D_80087950 + n * 7)[6] << 24) + ((D_80087950 + n * 7)[5] << 16) +
              ((D_80087950 + n * 7)[4] << 8) + (D_80087950 + n * 7)[3];
        break;
    case 1:
        fat1 = (FatEntry *)D_80087950;
        ret = fat1[n].size;
        break;
    case 2:
        fat2 = (u32 *)D_80087950;
        if (fat2[n] & 0x800000) {
            ret = 0;
        } else {
            ret = ((fat2[n + 1] & 0x7FFFFF) - (fat2[n] & 0x7FFFFF)) * SECTOR - ((fat2[n] >> 24) & 0xFF) * 8;
        }
        break;
    }
    return ret;
}

/* First sector of a file of the directory. */
s32 fileSector(s32 file) {
    return discFileSector(D_8008787C + file);
}

/* Size of a file of the directory; on a developer's machine that of the file on the PC, if there is one. */
s32 fileSize(s32 file) {
    s32 size;
    s32 fd;
    size = 0;
    if (D_80087958 != 0) {
        fd = PCopen(fileNameOnPc(file), 0, 0);
        if (fd != -1) {
            size = PClseek(fd, 0, 2);
            func_80028614(fd);
        }
    }
    if (size == 0) {
        size = discFileSize(D_8008787C + file);
    }
    return size;
}

/* A negative size (format 0 or 1) without the sign; 0 for the others. */
s16 fileSizeNegative(s32 file) {
    s32 size;
    size = fileSize(file);
    if (size < 0) {
        return -size;
    } else {
        return 0;
    }
}

/* Name of a file on the PC; 0 if it comes from the disc. */
char *fileNameOnPc(s32 file) {
    if (D_80087958 != 0) {
        return ((char (*)[64])D_80087958)[D_8008787C + file];
    } else {
        return 0;
    }
}

/* CdlSetmode, then pause. */
void discSetMode(s32 mode) {
    s32 i;
    u8 buf[4];
    for (i = 0; i < 4; i++) {
        buf[i] = 0;
    }
    buf[0] = mode;
    filesWait(0);
    cdListBegin(&D_80087830, 1);
    cdListAdd(&D_80087830, CdlSetmode, buf, 0);
    cdListAdd(&D_80087830, CdlPause, 0, 0);
    cdListSend(&D_80087830);
}

/* Move there when everything is loaded; 0: only pause. */
void discSeek(s32 sector) {
    u8 pos[4];
    filesWait(0);
    cdListBegin(&D_80087830, 1);
    if (sector != 0) {
        CdIntToPos(sector, pos);
        cdListAdd(&D_80087830, CdlSetloc, pos, 0);
        cdListAdd(&D_80087830, CdlSeekL, 0, CMD_RESTART);
    } else {
        cdListAdd(&D_80087830, CdlPause, 0, 0);
    }
    cdListSend(&D_80087830);
}

/* The same without waiting. */
void discSeekNoWait(s32 sector) {
    u8 pos[4];
    cdListBegin(&D_80087830, 1);
    if (sector != 0) {
        CdIntToPos(sector, pos);
        cdListAdd(&D_80087830, CdlSetloc, pos, 0);
        cdListAdd(&D_80087830, CdlSeekL, 0, CMD_RESTART);
    } else {
        cdListAdd(&D_80087830, CdlPause, 0, 0);
    }
    cdListSend(&D_80087830);
}

/* 1: files come from the disc. */
s32 filesFromDisc(void) {
    return D_80087898;
}

/* How many files are still loading, or 1 while the drive is busy. After an error this is what tries again: it
 * has to be called again and again. */
s32 filesLoading(void) {
    s32 ret;
    ret = D_800878F0;
    if (D_80087908 != 0) {
        if (D_80087948 != 0) {
            D_80087948--;
        } else {
            cdListGoOn(0);
        }
    } else {
        D_80087948 = 0;
    }
    if (ret == 0) {
        if (D_80087958 == 0) {
            if (CdDataSync(1) != 0) {
                ret = 1;
            }
        }
        if (D_8008793C != 0) {
            ret = 1;
        }
    }
    return ret;
}

/* 0: wait until everything is loaded. */
s32 filesWait(s32 how) {
    switch (how) {
    case 0: {
        while (filesLoading() > 0) {}
        break;
    }
    default:
        break;
    }
    return filesLoading();
}

/* Start a list of commands, ... */
void cdListBegin(CdCmdList *list, u8 onError) {
    list->next = 0;
    list->onError = onError;
    list->count = 0;
    list->max = 8;
}

/* ... add one, ... */
s32 cdListAdd(CdCmdList *list, u8 cmd, u8 *param, u8 flags) {
    CdCmd *e;
    if (list->count < list->max) {
        e = &list->cmds[list->count];
        e->cmd = cmd;
        e->flags = flags;
        if (param != 0) {
            e->hasParam = 1;
            e->param = *(s32 *)param;
        } else {
            e->hasParam = 0;
        }
        list->count++;
        return 0;
    } else {
        return -1;
    }
}

/* ... and send them. */
s32 cdListSend(CdCmdList *list) {
    CdSyncCallback(cdCommandDone);
    D_80087978 = list;
    return cdListNext(list);
}

/* Send the next one; -1: that was the last. */
s32 cdListNext(CdCmdList *list) {
    if (list->next < list->count) {
        D_8008793C = 1;
        D_8006B4B4++;
        list->next++;
        if (list->cmds[list->next - 1].hasParam != 0) {
            CdControlF(list->cmds[list->next - 1].cmd, (u8 *)&list->cmds[list->next - 1].param);
        } else {
            CdControlF(list->cmds[list->next - 1].cmd, 0);
        }
        return 0;
    } else {
        return -1;
    }
}

/* A command has failed. Do these first: 1: look at the state of the drive and the disc, 2: and pause, 3: and stop the
 * motor. Then it goes on with the list. filesLoading starts it. */
void cdListRetry(s32 what) {
    D_80087908 = 1;
    if (D_80087978->cmds[D_80087978->next - 1].flags & CMD_RESTART) {
        D_80087978->next = 0;
    } else if (D_80087978->next != 0) {
        D_80087978->next--;
    }
    if (what != 0) {
        D_800878A0.parent = D_80087978;
        D_80087978 = &D_800878A0;
        cdListBegin(D_80087978, 0);
        switch (what) {
        case 1:
            cdListAdd(D_80087978, CdlNop, 0, CMD_LID);
            cdListAdd(D_80087978, CdlGetTN, 0, CMD_RESTART);
            break;
        case 2:
            D_8008781C = (void *)CdReadyCallback(0);
            cdListAdd(D_80087978, CdlNop, 0, CMD_LID);
            cdListAdd(D_80087978, CdlGetTN, 0, CMD_RESTART);
            cdListAdd(D_80087978, CdlPause, 0, CMD_READY_ON | CMD_RESTART);
            break;
        case 3:
            D_8008781C = (void *)CdReadyCallback(0);
            cdListAdd(D_80087978, CdlNop, 0, CMD_LID);
            cdListAdd(D_80087978, CdlGetTN, 0, CMD_RESTART);
            cdListAdd(D_80087978, CdlPause, 0, CMD_RESTART);
            cdListAdd(D_80087978, CdlStop, 0, CMD_RESTART);
            cdListAdd(D_80087978, CdlPause, 0, CMD_READY_ON | CMD_RESTART);
            break;
        }
    }
}

/* Try again after an error. */
void cdListGoOn(s32 arg0) {
    D_80087908 = 0;
    cdListNext(D_80087978);
}

/* A command is done (callback). */
void cdCommandDone(u8 status, u8 *result) {
    s32 err;
    err = 0;
    if (status != CdlComplete) {
        err = 1;
    }
    if ((*result & CdlStatShellOpen) && (D_80087978->cmds[D_80087978->next - 1].flags & CMD_LID)) {
        err = 1;
    }
    if (err) {
        D_8006B4B8++;
        if (D_80087978->cmds[D_80087978->next - 1].flags & CMD_READY_OFF) {
            D_8008781C = (void *)CdReadyCallback(0);
        }
        cdListRetry(D_80087978->onError);
    } else {
        D_8006B4BC++;
        if (D_80087978->cmds[D_80087978->next - 1].flags & CMD_READY_ON) {
            CdReadyCallback(D_8008781C);
        }
        if (cdListNext(D_80087978) != 0) {
            if (D_80087978->onError != 0) {
                CdSyncCallback(0);
                D_8008793C = 0;
            } else {
                D_80087978 = D_80087978->parent;
                cdListNext(D_80087978);
            }
        }
    }
}

/* File numbers count from this directory now. */
s32 fileSetDirectory(s32 dir) {
    if (1) {
        D_8008787C = D_80087954[dir];
        D_80087878 = dir;
    } else {
        D_8008787C = 0;
        return -1;
    }
    return D_8008787C;
}

/* The directory that is in use. */
s32 fileGetDirectory(void) {
    return D_80087878;
}

/* Stop loading. */
void filesCancel(void) {
    s32 i;
    s32 ret;
    D_80087928 = 1;
    if (D_80087958 != 0) {
        D_800878F4 = 0;
        D_800878F0 = 0;
        if (D_8006B4CC != -1) {
            for (i = 0; i < 4; i++) {
                ret = func_80028614(D_8006B4CC);
                if (ret == 0) {
                    break;
                }
            }
            D_8006B4CC = -1;
        }
    }
}

/* For the developers: something did not work for the (n + 1)th time. Each time gives a bar on the screen: red: open a
 * file, green: read it, blue: close it. The fourth one is white and everything stops. */
void pcErrorBar(s32 n, s32 r, s32 g, s32 b) {
    RECT rect;
    rect.x = n * 10 + 10;
    rect.y = 0;
    rect.w = 8;
    rect.h = 0x1C0;
    if (n + 1 >= 4) {
        r = 0xFF;
        g = 0xFF;
        b = 0xFF;
    }
    ClearImage(&rect, (u8)r, (u8)g, (u8)b);
    DrawSync(0);
    if (n + 1 >= 4) {
        while (1) {}
    }
}

/* Load a file from the PC. */
void pcFileLoad(s32 file) {
    s32 i;
    s32 ret;
    s32 fd;
    if (D_80087958 != 0) {
        for (i = 0; i < 4; i++) {
            fd = PCopen(fileNameOnPc(file), 0, 0);
            if (fd != -1) {
                break;
            }
            pcErrorBar(i, 0xFF, 0, 0);
        }
        if (D_8008792C != 0) {
            for (i = 0; i < 4; i++) {
                ret = PCread(fd, D_8008792C, D_800878F4);
                if (ret != 0) {
                    break;
                }
                pcErrorBar(i, 0, 0xFF, 0);
            }
        }
        i = 0;
        while (i < 4) {
            ret = func_80028614(fd);
            if (ret == 0) {
                break;
            }
            pcErrorBar(i, 0, 0, 0xFF);
            i++;
        }
        D_800878F4 = 0;
        D_800878F0--;
    }
}

/* Set the variables for one file, or for a list of them. */
void fileLoadPrepare(s32 sector, s32 size, void *dst, FileLoad *list) {
    s32 i;
    for (i = 0; i < 3; i++) {
        D_80087810[i] = 0;
    }
    D_80087908 = 0;
    D_80087948 = 0;
    D_80087928 = 0;
    D_80087910 = 0;
    D_800878EC = 0;
    D_800878FC = list;
    if (list != 0) {
        D_80087930 = D_800878FC[D_800878EC].file;
        D_8008792C = D_800878FC[D_800878EC].dst;
        D_80087904 = fileSector(D_80087930);
        D_800878F4 = fileSize(D_80087930);
    } else {
        D_8008792C = dst;
        D_80087904 = sector;
        D_800878F4 = size;
    }
    CdIntToPos(D_80087904, D_80087920);
    D_80087944 = 0;
}

/* Load sectors; from the disc only (without a result otherwise). */
s32 sectorsLoad(s32 sector, void *dst, s32 size, s32 how) {
    if (D_80087958 != 0) {
        return;
    }
    filesWait(0);
    fileLoadPrepare(sector, size, dst, 0);
    return fileLoadStart(0, dst, how);
}

/* Load a file. how: 0x100: dst is a SectorBuffer, sectorNext gives the data; 0x200: a movie. -3: it is empty. */
s32 fileLoad(s32 file, void *dst, s32 how) {
    if (file < 0 || fileSize(file) <= 0 || dst == 0) {
        return -3;
    }
    filesWait(0);
    D_800878F8 = D_8008787C;
    fileLoadPrepare(fileSector(file), fileSize(file), dst, 0);
    return fileLoadStart(file, dst, how);
}

/* Start to load the file for which the variables have been set. */
s32 fileLoadStart(s32 file, void *dst, s32 how) {
    s32 i;
    D_800878E8 = how;
    D_80087930 = file;
    D_800878F0 = 1;
    if (how & 0x100) {
        sectorBufferUse(dst);
        sectorBufferClear();
        if (D_80087958 != 0) {
            for (i = 0; i < 4; i++) {
                D_8006B4CC = PCopen(fileNameOnPc(file), 0, 0);
                if (D_8006B4CC != -1) {
                    break;
                }
                pcErrorBar(i, 0xFF, 0, 0);
            }
            return 0;
        }
        CdDataCallback(cdSectorArrived);
        CdReadyCallback(cdSectorToBuffer);
        cdListBegin(&D_80087830, 2);
        cdListAdd(&D_80087830, CdlSetloc, D_80087920, 0);
        cdListAdd(&D_80087830, CdlReadN, 0, CMD_RESTART);
        cdListSend(&D_80087830);
        return 0;
    }
    if (how & 0x200) {
        D_800878E8 = (how & 0xFDFF) | 0xA0;
        D_80087924 = 0;
        sectorBufferUse(dst);
        sectorBufferClear();
        if (D_80087958 != 0) {
            for (i = 0; i < 4; i++) {
                D_8006B4CC = PCopen(fileNameOnPc(file), 0, 0);
                if (D_8006B4CC != -1) {
                    break;
                }
                pcErrorBar(i, 0xFF, 0, 0);
            }
            return 0;
        }
        return 0;
    }
    if (D_80087958 != 0) {
        pcFileLoad(file);
        return 0;
    }
    CdDataCallback(0);
    CdReadyCallback(cdSectorToFile);
    cdListBegin(&D_80087830, 2);
    cdListAdd(&D_80087830, CdlSetloc, D_80087920, 0);
    cdListAdd(&D_80087830, CdlReadN, 0, CMD_RESTART);
    cdListSend(&D_80087830);
    return 0;
}

/* Sort a list by file number, so that the drive goes in one direction; returns how many there are. */
s32 fileListSort(FileLoad *list) {
    s32 i;
    s32 j;
    s32 min;
    s32 n;
    u32 minfile;
    u8 *tmp;
    if (list == 0) {
        return 0;
    }
    n = 0;
    while (list[n].dst != 0) {
        n++;
    }
    if (n == 0) {
        return 0;
    }
    i = 0;
    while (i < n - 1) {
        minfile = list[i].file;
        min = i;
        for (j = i + 1; j < n; j++) {
            if (list[j].file < minfile) {
                min = j;
                minfile = list[j].file;
            }
        }
        minfile = list[i].file;
        tmp = list[i].dst;
        list[i].file = list[min].file;
        list[i].dst = list[min].dst;
        list[min].file = minfile;
        list[min].dst = tmp;
        i++;
    }
    return n;
}

/* Load all files of a list. */
s32 fileListLoad(FileLoad *list, s32 how) {
    s32 n;
    s32 i;
    s32 pos;
    n = fileListSort(list);
    if (n == 0) {
        return -3;
    }
    filesWait(0);
    D_800878F8 = D_8008787C;
    fileLoadPrepare(0, 0, 0, list);
    D_800878E8 = how;
    D_800878F0 = n;
    D_8008791C = n;
    if (D_80087958 != 0) {
        for (i = 0; i < n; i++) {
            pos = D_800878FC[i].file;
            D_8008792C = D_800878FC[i].dst;
            D_800878F4 = fileSize(pos);
            pcFileLoad(pos);
        }
        return 0;
    }
    CdDataCallback(cdListSectorArrived);
    CdReadyCallback(cdSectorToList);
    cdListBegin(&D_80087830, 2);
    cdListAdd(&D_80087830, CdlSetloc, D_80087920, 0);
    cdListAdd(&D_80087830, CdlReadN, 0, CMD_RESTART);
    cdListSend(&D_80087830);
    return 0;
}

/* A sector has come (callback): one file. */
void cdSectorToFile(u8 status, u8 *result) {
    D_8006B4C0++;
    if (status == CdlDataReady) {
        if (D_80087928 != 0) {
            goto done;
        }
        if (D_800878F4 >= SECTOR) {
            CdGetSector(D_80087810, 3);
            CdGetSector(D_8008792C, SECTOR / 4);
        } else if (D_800878F4 > 0) {
            CdGetSector(D_80087810, 3);
            CdGetSector(D_8008792C, (D_800878F4 + 3) / 4);
            CdGetSector(D_80087010, SECTOR / 4 - (D_800878F4 + 3) / 4);
        }
        if (CdPosToInt((u8 *)D_80087810) != D_80087904) {
            D_8006B4C8++;
            goto retry;
        }
        D_8006B4C4++;
        D_8008792C += SECTOR;
        D_800878F4 -= SECTOR;
        D_80087904++;
        if (D_800878F4 <= 0) {
        done:
            CdReadyCallback(0);
            D_800878F4 = 0;
            discSeekNoWait(0);
            D_800878F0 = 0;
            return;
        }
    } else {
    retry:
        D_80087944++;
        D_80087978->next = 1;
        CdIntToPos(D_80087904, D_80087920);
        D_80087978->cmds[0].param = *(s32 *)D_80087920;
        CdSyncCallback(cdCommandDone);
        if (D_80087944 < 4) {
            cdListRetry(D_80087978->onError);
        } else {
            D_80087948 = 0x1E;
            D_80087944 = 0;
            cdListRetry(3);
        }
    }
}

/* ... into a SectorBuffer. If it has no free place, the drive has to read this sector again later. */
void cdSectorToBuffer(u8 status, u8 *result) {
    s32 i;
    u16 *ent;
    s32 idx;
    D_8006B4C0++;
    if (status == CdlDataReady) {
        if (D_80087928 != 0) {
            CdReadyCallback(0);
            CdDataCallback(0);
            D_800878F4 = 0;
            discSeekNoWait(0);
            D_800878F0 = 0;
            return;
        }
        if (D_800878F4 > 0) {
            for (i = 0; i < (u32)D_80087940; i++) {
                ent = D_80087880[D_800878EC];
                idx = D_800878EC;
                D_800878EC++;
                if (D_800878EC >= (u32)D_80087940) {
                    D_800878EC = 0;
                }
                if (ent[SECTOR_STATE] == 0) {
                    break;
                }
            }
            if (ent[SECTOR_STATE] == 0) {
                CdGetSector(D_80087810, 3);
                if (CdPosToInt((u8 *)D_80087810) != D_80087904) {
                    D_8006B4C8++;
                    CdGetSector(D_80087010, SECTOR / 4);
                    goto retry;
                }
                D_800878F4 -= SECTOR;
                ent[SECTOR_NUMBER] = D_80087938;
                ent[SECTOR_STATE] = 1;
                D_80087938++;
                CdGetSector(D_8008792C + idx * SECTOR, SECTOR / 4);
                D_8006B4C4++;
                D_80087904++;
            } else {
                goto retry;
            }
        }
        if (D_800878F4 <= 0) {
            CdReadyCallback(0);
            D_800878F4 = 0;
            discSeekNoWait(0);
            return;
        }
    } else {
        D_80087944++;
    retry:
        D_80087978->next = 1;
        CdIntToPos(D_80087904, D_80087920);
        D_80087978->cmds[0].param = *(s32 *)D_80087920;
        CdSyncCallback(cdCommandDone);
        if (D_80087944 < 4) {
            cdListRetry(D_80087978->onError);
        } else {
            D_80087948 = 0x1E;
            D_80087944 = 0;
            cdListRetry(3);
        }
    }
}

/* ... a list of files. If the next one is close, the sectors between are read and dropped, that is faster than a seek. */
void cdSectorToList(u8 status, u8 *result) {
    s32 pos;
    u32 start;
    D_8006B4C0++;
    if (status == CdlDataReady) {
        if (D_80087928 != 0) {
            CdReadyCallback(0);
            CdDataCallback(0);
            D_800878F4 = 0;
            discSeekNoWait(0);
            D_8008791C = 0;
            D_800878F0 = 0;
            return;
        }
        if (D_80087910 == 0) {
            if (D_800878F4 >= SECTOR) {
                CdGetSector(D_80087810, 3);
                CdGetSector(D_8008792C, SECTOR / 4);
            } else if (D_800878F4 > 0) {
                CdGetSector(D_80087810, 3);
                CdGetSector(D_8008792C, (D_800878F4 + 3) / 4);
                CdGetSector(D_80087010, SECTOR / 4 - (D_800878F4 + 3) / 4);
            }
            if (CdPosToInt((u8 *)D_80087810) != D_80087904) {
                D_8006B4C8++;
                goto retry;
            }
        }
        D_8006B4C4++;
        D_8008792C += SECTOR;
        D_800878F4 -= SECTOR;
        D_80087904++;
        if (D_800878F4 <= 0) {
            D_800878EC++;
            pos = D_800878FC[D_800878EC].file;
            D_8008792C = D_800878FC[D_800878EC].dst;
            if (pos >= 0 && D_8008792C != 0) {
                start = discFileSector(D_800878F8 + pos);
                D_800878F4 = discFileSize(D_800878F8 + pos);
                if (start > D_80087904 && D_80087904 + D_80087884 >= start) {
                    D_80087910 = 1;
                    D_800878F4 = (D_80087904 - start) * SECTOR;
                    D_800878EC--;
                } else if (start == D_80087904) {
                    D_80087910 = 0;
                    D_8008791C--;
                } else {
                    D_80087910 = 0;
                    D_80087904 = start;
                    CdIntToPos(D_80087904, D_80087920);
                    D_8008781C = (void *)CdReadyCallback(0);
                    CdSyncCallback(cdCommandDone);
                    cdListBegin(&D_80087830, 2);
                    cdListAdd(&D_80087830, CdlPause, 0, CMD_READY_ON | CMD_RESTART);
                    cdListAdd(&D_80087830, CdlSetloc, D_80087920, 0);
                    cdListAdd(&D_80087830, CdlReadN, 0, CMD_RESTART);
                    cdListSend(&D_80087830);
                    D_8008791C--;
                }
            } else {
                D_800878F4 = 0;
                CdReadyCallback(0);
                discSeekNoWait(0);
                D_8008791C = 0;
                D_800878F0 = 0;
            }
        }
    } else {
    retry:
        D_80087944++;
        D_80087978->next = 1;
        CdIntToPos(D_80087904, D_80087920);
        D_80087978->cmds[0].param = *(s32 *)D_80087920;
        CdSyncCallback(cdCommandDone);
        if (D_80087944 < 4) {
            cdListRetry(D_80087978->onError);
        } else {
            D_80087948 = 0x1E;
            D_80087944 = 0;
            cdListRetry(3);
        }
    }
}

/* The data of a sector is in its SectorBuffer (callback of the DMA). */
void cdSectorArrived(u8 status, s32 result) {
    s16 i;
    u16 *p;
    s32 unused;
    p = D_80087880[0];
    for (i = 0; i < (u32)D_80087940; i++) {
        if (p[SECTOR_STATE] == 1 && p[SECTOR_NUMBER] == D_80087900) {
            break;
        }
        p += 4;
    }
    if (i == D_80087940) {
        return;
    }
    D_80087900++;
    p[SECTOR_STATE] = 3;
    if (D_800878F4 <= 0 && D_800878F0 < 2) {
        CdDataCallback(0);
        D_800878F0 = 0;
    }
}

/* The same for a list of files. */
void cdListSectorArrived(u8 status, s32 result) {
    D_800878F0 = D_8008791C;
}

/* Use this SectorBuffer, ... */
SectorBuffer *sectorBufferUse(SectorBuffer *buffer) {
    s32 n;
    SectorBuffer *p;
    D_80087828 = buffer;
    p = D_80087828;
    n = p->count;
    if (n == 0) {
        return 0;
    }
    D_8008792C = (u8 *)p + n * 8 + DATA_OFFSET;
    D_80087880 = p->entries;
    D_80087940 = n;
    D_80087938 = 0;
    D_80087900 = 0;
    D_8008789C = 0;
    return p;
}

/* ... all of it is free. */
s32 sectorBufferClear(void) {
    s32 i;
    s32 n;
    SectorBuffer *p;
    u16 *ent;
    if (D_80087828 == 0) {
        return -1;
    }
    p = D_80087828;
    n = p->count;
    ent = p->entries[0];
    for (i = 0; i < n; i++) {
        ent[i * 4] = 0;
        ent[i * 4 + SECTOR_NUMBER] = 0;
        ent[i * 4 + SECTOR_LENGTH] = 0;
        ent[i * 4 + 3] = 0;
    }
    ent[SECTOR_LENGTH] = n;
    return n;
}

/* The next sector, 0: it is not there yet. From the PC it is read here. */
u8 *sectorNext(void) {
    s32 i;
    s32 ret;
    s32 n;
    SectorBuffer *p;
    u8 *data;
    u16 *ent;
    s32 idx;
    if (D_80087828 == 0) {
        return 0;
    }
    p = D_80087828;
    n = p->count;
    data = (u8 *)p + n * 8 + DATA_OFFSET;
    ent = p->entries[0];
    if (D_80087958 != 0) {
        if (D_8006B4CC != -1 && D_800878F0 > 0) {
            for (i = 0; i < (u32)D_80087940; i++) {
                ent = D_80087880[D_800878EC];
                idx = D_800878EC;
                D_800878EC++;
                if (D_800878EC >= (u32)D_80087940) {
                    D_800878EC = 0;
                }
                if (ent[SECTOR_STATE] == 0) {
                    break;
                }
            }
            if (ent[SECTOR_STATE] != 0) {
                return 0;
            }
            ent[SECTOR_STATE] = 3;
            data += idx * SECTOR;
            for (i = 0; i < 4; i++) {
                ret = PCread(D_8006B4CC, data, SECTOR);
                if (ret != 0) {
                    break;
                }
                pcErrorBar(i, 0, 0xFF, 0);
            }
            D_800878F4 -= SECTOR;
            if (D_800878F4 <= 0) {
                D_800878F4 = 0;
                for (i = 0; i < 4; i++) {
                    ret = func_80028614(D_8006B4CC);
                    if (ret == 0) {
                        break;
                    }
                    pcErrorBar(i, 0, 0, 0xFF);
                }
                D_8006B4CC = -1;
                D_800878F0 = 0;
            }
            return data;
        } else {
            return 0;
        }
    } else {
        for (i = 0; i < n; i++) {
            if (ent[SECTOR_STATE] == 3 && ent[SECTOR_NUMBER] == D_8008789C) {
                break;
            }
            ent += 4;
        }
        if (i == n) {
            return 0;
        }
    }
    D_8008789C++;
    return data + i * SECTOR;
}

/* Done with it. */
u16 sectorFree(u8 *piece) {
    u32 idx;
    s32 n;
    SectorBuffer *p;
    u8 *data;
    u16 *ent;
    u16 ret;
    if (D_80087828 == 0) {
        return 0;
    }
    if (piece == 0) {
        return 0;
    }
    p = D_80087828;
    n = p->count;
    data = (u8 *)p + n * 8 + DATA_OFFSET;
    ent = p->entries[0];
    idx = (u32)(piece - data) >> 11;
    ret = ent[idx * 4];
    ent[idx * 4] = 0;
    return ret;
}

/* 1: not all of these n sectors have this state. */
s32 sectorsDiffer(s32 first, s32 n, s32 state) {
    s32 i;
    u16 *ent;
    for (i = 0; i < n; i++) {
        ent = D_80087880[first];
        if (ent[SECTOR_STATE] != state) {
            return 1;
        }
        first++;
        if ((u32)first > D_80087940) {
            return 1;
        }
    }
    return 0;
}

/* Join free sectors with the free ones after them. */
void sectorsJoinFree(s32 i) {
    u16 *ent;
    u16 *ent2;
    s16 n;
    ent = D_80087880[i];
    n = ent[SECTOR_LENGTH];
    if (n + i < (u32)D_80087940) {
        ent2 = D_80087880[(n + i)];
        if (ent2[SECTOR_STATE] == 0) {
            ent[SECTOR_LENGTH] = ent[SECTOR_LENGTH] + ent2[SECTOR_LENGTH];
        }
    }
}

/* At the start of each sector of a movie (StHEADER). */
typedef struct {
    u16 id, type;
    u16 sector, nsectors;
    u16 frame;           /* and the next two bytes */
    u8 pA[0x16];
} SectorHeader;
extern SectorHeader *D_8008790C;      /* the headers of the picture, ... */
extern u8 *D_80087820;                /* ... its data */
extern s16 D_80087936, D_80087934;    /* how many it has, its number */

/* The next picture of a movie; 1: it is not there yet. The headers of its sectors come first, then the data without
 * gaps. From the disc: another part of the program fills the buffer. */
s32 movieNextPicture(u8 **dataOut, SectorHeader **headerOut) {
    s32 i;
    s32 n;
    SectorBuffer *p;
    u8 *data;
    u16 *ent;
    SectorHeader *hdr;
    s32 rem;
    u16 *e;
    if (D_80087828 == 0) {
        return 1;
    }
    p = D_80087828;
    n = p->count;
    data = (u8 *)p + n * 8 + DATA_OFFSET;
    ent = p->entries[0];
    if (D_80087958 != 0 && D_8006B4CC != -1 && D_800878F0 > 0) {
        if (D_80087924 == 0) {
            i = 0;
            while (i < (u32)D_80087940) {
                e = D_80087880[i];
                if (e[SECTOR_STATE] == 0) {
                    break;
                }
                i += e[SECTOR_LENGTH];
            }
            if (i < (u32)D_80087940) {
                if (D_800878E8 & 8) {
                    PCread(D_8006B4CC, D_80087010, 8);
                    if (D_80087010[0] == 1) {
                        PClseek(D_8006B4CC, 0x918, 1);
                        goto end;
                    }
                }
                D_8008790C = (SectorHeader *)&data[i * SECTOR];
                hdr = D_8008790C;
                PCread(D_8006B4CC, (u8 *)hdr, 0x20);
                D_80087936 = hdr->nsectors;
                D_80087934 = hdr->frame;
                if (e[SECTOR_LENGTH] < D_80087936) {
                    if (D_800878E8 & 8) {
                        PClseek(D_8006B4CC, -0x28, 1);
                    } else {
                        PClseek(D_8006B4CC, -0x20, 1);
                    }
                    goto end;
                }
                e[SECTOR_NUMBER] = D_80087938;
                e[SECTOR_STATE] = 3;
                rem = e[SECTOR_LENGTH] - D_80087936;
                if (rem >= 3) {
                    e[SECTOR_LENGTH] = D_80087936 + 1;
                    e[(D_80087936 + 1) * 4 + SECTOR_LENGTH] = rem - 1;
                    e[(D_80087936 + 1) * 4 + SECTOR_STATE] = 0;
                    sectorsJoinFree(D_80087936 + 1);
                }
                D_80087938++;
                D_80087820 = data + i * SECTOR + D_80087936 * 32;
                PCread(D_8006B4CC, D_80087820, (SECTOR - 0x20));
                if (D_800878E8 & 8) {
                    PClseek(D_8006B4CC, 0x118, 1);
                }
                D_800878F4 -= SECTOR;
                D_800878EC = i;
                D_80087924++;
            }
        } else {
            if (D_800878E8 & 8) {
                PCread(D_8006B4CC, D_80087010, 8);
                if (D_80087010[0] == 1) {
                    PClseek(D_8006B4CC, 0x918, 1);
                    goto end;
                }
            }
            D_800878EC++;
            e = D_80087880[D_800878EC];
            e[SECTOR_NUMBER] = D_80087938;
            e[SECTOR_STATE] = 3;
            D_80087938++;
            hdr = &D_8008790C[D_80087924];
            PCread(D_8006B4CC, (u8 *)hdr, 0x20);
            PCread(D_8006B4CC, D_80087820 + D_80087924 * (SECTOR - 0x20), (SECTOR - 0x20));
            if (D_800878E8 & 8) {
                PClseek(D_8006B4CC, 0x118, 1);
            }
            D_800878F4 -= SECTOR;
            D_80087924++;
            if (D_80087924 >= D_80087936) {
                D_80087924 = 0;
            }
        }
    }
end:
    *headerOut = 0;
    for (i = 0; i < n; i++) {
        if (ent[SECTOR_STATE] == 3 && ent[SECTOR_NUMBER] == D_8008789C) {
            break;
        }
        ent += 4;
    }
    if (i == n) {
        return 1;
    }
    hdr = (SectorHeader *)&data[i * SECTOR];
    *headerOut = hdr;
    *dataOut = data + i * SECTOR + hdr->nsectors * 32;
    if (sectorsDiffer(i, hdr->nsectors, 3) != 0) {
        return 1;
    }
    D_8008789C += hdr->nsectors;
    return 0;
}

/* Done with it. */
u16 moviePictureFree(u8 *picture) {
    s32 k;
    u32 idx;
    s32 n;
    SectorBuffer *p;
    u8 *data;
    u16 *ent;
    u16 ret;
    SectorHeader *hdr;
    if (D_80087828 == 0) {
        return 1;
    }
    if (picture == 0) {
        return 0;
    }
    p = D_80087828;
    n = p->count;
    data = (u8 *)p + n * 8 + DATA_OFFSET;
    ent = p->entries[0];
    idx = (u32)(picture - data) >> 11;
    hdr = (SectorHeader *)picture;
    ret = ent[idx * 4];
    for (k = hdr->nsectors; k > 0; k--) {
        ent[(idx + k - 1) * 4] = 0;
    }
    sectorsJoinFree(idx);
    return ret;
}

/* Memory for a SectorBuffer.
 * bug: memAllocTop has a third parameter, whose memory it is; it gets what is left in $a2. */
SectorBuffer *sectorBufferAlloc(s32 sectors, s32 unused) {
    SectorBuffer *buffer;
    if (sectors <= 0) {
        return 0;
    }
    buffer = memAllocTop(sectors * 0x808 + DATA_OFFSET, unused);
    if (buffer == 0) {
        return 0;
    }
    buffer->count = sectors;
    return buffer;
}

/* Read a whole file from the PC; 0: it did not work. */
void *pcFileRead(char *name, s32 *sizeOut) {
    void *buf;
    s32 fd;
    s32 size;
    s32 i;
    s32 ret;
    for (i = 0; i < 4; i++) {
        fd = PCopen(name, 0, 0);
        if (fd != -1) {
            break;
        }
    }
    if (fd == -1) {
        buf = 0;
    } else {
        size = PClseek(fd, 0, 2);
        if (sizeOut != 0) {
            *sizeOut = size;
        }
        PClseek(fd, 0, 0);
        buf = memAllocTop(size, 0);
        ret = 0;
        if (buf != 0) {
            for (i = 0; i < 4; i++) {
                ret = PCread(fd, buf, size);
                if (ret != 0) {
                    break;
                }
            }
        }
        if (ret == 0) {
            if (buf != 0) {
                memFree2(buf);
            }
            buf = 0;
        }
        ret = 1;
        for (i = 0; i < 4; i++) {
            ret = func_80028614(fd);
            if (ret == 0) {
                break;
            }
        }
        if (ret != 0) {
            if (buf != 0) {
                memFree2(buf);
            }
            buf = 0;
        }
    }
    return buf;
}

/* A file with pictures that goes to the VRAM while it is loading, see imagesLoad: */
extern s16 D_80087826, D_80087894;    /* the way to place a picture; the colors */
extern u16 D_8008788C, D_8008788E, D_80087888, D_8008788A;    /* ... and where */
extern s32 D_8008782C;                /* pictures that are left */
extern u16 D_80087890, D_80087892, D_80087824;    /* the next piece: x, y, width; ... */
extern u16 *D_80087918;               /* ... heights, one piece per sector */
extern s32 D_80087914;                /* pieces that are left, 0: the next picture starts */

/* Load a file with pictures; each sector goes to the VRAM when it comes. picHow and clutHow: see imagesLoad.
 * -3: nothing to do, -6: the file on the PC cannot be closed (bug: this never comes, see below). */
s32 imagesLoadFile(s32 file, SectorBuffer *buffer, s32 how, s16 picHow, s16 x, s16 y, s16 clutHow, s16 clutX,
                  s16 clutY) {
    s16 i;
    char *name;
    if (file < 0 || fileSize(file) <= 0 || buffer == 0 || (u32)buffer->count < 2) {
        return -3;
    }
    filesWait(0);
    D_800878F8 = D_8008787C;
    fileLoadPrepare(fileSector(file), fileSize(file), buffer, 0);
    D_800878E8 = how;
    D_80087930 = file;
    D_800878F0 = 1;
    sectorBufferUse(buffer);
    sectorBufferClear();
    D_80087826 = picHow;
    D_8008788C = x;
    D_8008788E = y;
    D_80087894 = clutHow;
    D_80087888 = clutX;
    D_8008788A = clutY;
    D_8008782C = 0;
    D_80087890 = 0;
    D_80087892 = 0;
    D_80087824 = 0;
    D_80087918 = 0;
    D_80087914 = 0;
    if (D_80087958 != 0) {
        name = fileNameOnPc(file);
        for (i = 0; i < 4; i++) {
            D_8006B4CC = PCopen(name, 0, 0);
            if (D_8006B4CC != -1) {
                break;
            }
            pcErrorBar(i, 0xFF, 0, 0);
        }
        {
            while (1) {
                imagesSectorFromPc(0, 0);
                imagesSectorArrived(0, 0);
                if (D_800878F0 <= 0) {
                    break;
                }
            }
        }
        {
            for (i = 0; i < 4; i++) {
                i = func_80028614(D_8006B4CC);    /* bug: -1 starts the loop again, for ever */
                if (i == 0) {
                    break;
                }
                pcErrorBar(i, 0, 0, 0xFF);
            }
        }
        if (i != 0) {
            return -6;
        }
        D_800878F0 = 0;
        D_800878F4 = 0;
        return 0;
    }
    CdDataCallback(imagesSectorArrived);
    CdReadyCallback(cdSectorToBuffer);
    cdListBegin(&D_80087830, 2);
    cdListAdd(&D_80087830, CdlSetloc, D_80087920, 0);
    cdListAdd(&D_80087830, CdlReadN, 0, CMD_RESTART);
    cdListSend(&D_80087830);
    return 0;
}

/* A sector has arrived (callback): 0x1200: start of a picture, 0x1201: of colors; the ones after it are its pieces. */
void imagesSectorArrived(u8 status, u8 *result) {
    s32 i;
    u16 *e;
    s32 tag;
    u8 *ptr;
    u16 *hdr;
    RECT rect;
    e = D_80087880[0];
    for (i = 0; i < (u32)D_80087940; i++) {
        if (e[SECTOR_STATE] == 1 && e[SECTOR_NUMBER] == D_80087900) {
            break;
        }
        e += 4;
    }
    if (i == D_80087940) {
        return;
    }
    D_80087900++;
    e[SECTOR_STATE] = 2;
    ptr = &D_8008792C[i * SECTOR];
    if (D_80087914 == 0) {
        tag = *((s32 *)ptr)++;
        hdr = (u16 *)ptr;
        if (tag != 0x1200 && tag != 0x1201) {
            goto stop;
        }
        if (tag == 0x1200) {
            switch (D_80087826) {
            case 1:
                D_80087890 = D_8008788C + hdr[2];
                D_80087892 = D_8008788E + hdr[3];
                break;
            case 2:
                D_80087890 = D_8008788C + hdr[0] + hdr[2];
                D_80087892 = D_8008788E + hdr[1] + hdr[3];
                break;
            default:
                D_80087890 = hdr[0] + hdr[2];
                D_80087892 = hdr[1] + hdr[3];
                break;
            }
        }
        if (tag == 0x1201) {
            switch (D_80087894) {
            case 1:
                D_80087890 = D_80087888 + hdr[2];
                D_80087892 = D_8008788A + hdr[3];
                break;
            case 2:
                D_80087890 = D_80087888 + hdr[0] + hdr[2];
                D_80087892 = D_8008788A + hdr[1] + hdr[3];
                break;
            default:
                D_80087890 = hdr[0] + hdr[2];
                D_80087892 = hdr[1] + hdr[3];
                break;
            }
        }
        ptr += 8;
        hdr = (u16 *)ptr;
        D_80087824 = hdr[0];
        ptr += 8;
        if (D_8008782C == 0) {
            D_8008782C = *(s32 *)ptr;
        }
        ptr += 4;
        D_80087914 = *((s32 *)ptr)++;
        D_80087918 = (u16 *)ptr;
        return;
    }
    rect.x = D_80087890;
    rect.y = D_80087892;
    rect.w = D_80087824;
    rect.h = *D_80087918;
    LoadImage(&rect, (u32 *)ptr);
    D_80087892 += *D_80087918++;
    D_80087914--;
    if (D_80087914 <= 0) {
        D_80087914 = 0;
        D_8008782C--;
        for (i = 0; i < (u32)D_80087940; i++) {
            D_80087880[i][SECTOR_STATE] = 0;
            D_80087880[i][SECTOR_NUMBER] = 0;
        }
        if (D_8008782C <= 0) {
        stop:
            CdDataCallback(0);
            D_800878F0 = 0;
            return;
        }
    }
    e[SECTOR_STATE] = 0;
}

/* The next sector, from the PC. */
void imagesSectorFromPc(u8 status, u8 *result) {
    s16 i;
    u16 *ent;
    s32 idx;
    s32 ret;
    if (D_800878F4 > 0) {
        for (i = 0; i < (u32)D_80087940; i++) {
            ent = D_80087880[D_800878EC];
            idx = D_800878EC;
            D_800878EC++;
            if (D_800878EC >= (u32)D_80087940) {
                D_800878EC = 0;
            }
            if (ent[SECTOR_STATE] == 0) {
                break;
            }
        }
        if (ent[SECTOR_STATE] == 0) {
            D_800878F4 -= SECTOR;
            ent[SECTOR_NUMBER] = D_80087938;
            ent[SECTOR_STATE] = 1;
            D_80087938++;
            for (i = 0; i < 4; i++) {
                ret = PCread(D_8006B4CC, D_8008792C + idx * SECTOR, SECTOR);
                if (ret != 0) {
                    break;
                }
                pcErrorBar(i, 0, 0xFF, 0);
            }
            D_8006B4C4++;
            D_80087904++;
        }
    }
    if (D_800878F4 <= 0) {
        D_800878F4 = 0;
        return;
    }
}
