#include "common.h"
#include "game.h"

/* Files from the disc, or from the PC of a developer. Compiled without optimization. */

/* Commands for the drive that are sent one after the other. */
enum {
    CMD_RESTART = 1,     /* if it fails, start again with the first one of the list */
    CMD_LID = 2,         /* an open lid counts as a failure */
    CMD_READY_ON = 4,    /* it is done: data can come again (the callback from gCdReadyFunc) */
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

extern CdCmdList gCdCommands;          /* commands */
extern CdCmdList gCdRetryCommands;          /* those after an error */
extern CdCmdList *gCdList;         /* the list that is running */
extern void *gCdReadyFunc;              /* callback that is switched off now */
extern s32 gCdCommandsRun;                /* 1: commands are running */
extern s32 gCdTryAgain, gCdRetryCalls;    /* 1: try again after so many calls of filesLoading */
extern u32 gCdErrors;                /* errors in a row */

extern u8 *gDiscFiles;                /* the DiscSetup: the table of the files, ... */
extern u16 *gDiscDirectories;               /* ... of the directories: number of the first file, ... */
extern s32 gDiscPcNames;                /* ... the names on the PC, 0: read from the disc */
extern s32 gDiscFilesSector, gDiscDirectoriesSector;    /* their sectors, ... */
extern s32 gDiscFilesSize, gDiscDirectoriesSize;    /* ... sizes */
extern u16 gDiscFormat;                /* format of the table */
extern s32 gFilesSource;                /* 1: from the disc, 0: from the PC, -1: from the disc, tables not loaded */
extern s32 gDirectory, gDirectoryFirst;    /* the directory, its first file */

/* What is loading. */
extern s32 gFilesLeft;                /* files that are left */
extern s32 gCdBytesLeft;                /* bytes of this one that are left */
extern s32 gLoadFile;                /* its number */
extern s32 gCdSector;                /* the next sector, ... */
extern u8 gCdSectorPos[4];              /* ... as minute, second, sector */
extern u8 *gLoadDst;                /* where it goes */
extern s32 gLoadHow;                /* how */
extern s32 gLoadStop;                /* 1: stop it */
extern s32 gCdSectorStart[3];             /* start of a sector: its place, the subheader */
extern u8 gCdSectorRest[SECTOR];         /* what nobody needs */
extern s32 gPcFile;                /* the file on the PC, -1: none */
/* Some files: */
extern FileLoad *gLoadList;          /* the list, ... */
extern s32 gLoadIndex;                /* ... place in it (with a SectorBuffer: the next entry) */
extern s32 gLoadDirectoryFirst;                /* first file of the directory */
extern s32 gFilesToRead;                /* files that are left to read */
extern s32 gCdSkips;                /* 1: skip sectors until the next file */
extern s32 gCdMostSkipped;                /* so many sectors are skipped at most, else seek */
/* The SectorBuffer: */
extern SectorBuffer *gSectorBuffer;
extern SectorEntry *gSectorEntries;
extern s32 gSectorCount;                /* its entries */
extern s32 gSectorNumber;                /* number for the next sector that is read, ... */
extern s32 gSectorArrived;                /* ... that has arrived, ... */
extern s32 gSectorGiven;                /* ... that is given out */
extern s16 gMovieSector;                /* the next sector of the picture of a movie */

/* Counters. */
extern s32 gCdCommandsSent, gCdCommandsFailed, gCdCommandsDone;    /* commands: sent, failed, done */
extern s32 gCdSectorsAll, gCdSectorsGood, gCdSectorsWrong;    /* sectors: all, good, from a wrong place */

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
void PCinit(void);
void *memAllocTop();                  /* get memory (size, 0, kind) */
void memFree2(void *);                /* free */

/* Start: disc says where the tables of the files are. */
void discInit(DiscSetup *disc) {
    *(DiscSetup *)&gDiscFiles = *disc;
    if (gDiscPcNames == 0 || gDiscPcNames == -1) {
        while (CdInit() == 0) {}
        CdSetDebug(0);
        CdDataCallback(0);
        CdSyncCallback(0);
        CdReadyCallback(0);
        gCdCommandsRun = 0;
        CdControlF(CdlStandby, 0);
        discSetMode(CdlModeSpeed | CdlModeSize1);
        filesWait(0);
        VSync(3);
    } else {
        PCinit();
    }
    gCdMostSkipped = 0x10;
    gCdCommandsRun = 0;
    gFilesLeft = 0;
    gCdBytesLeft = 0;
    gSectorBuffer = 0;
    gPcFile = -1;
    gFilesSource = 0;
    if (gDiscPcNames == 0) {
        gFilesSource = 1;
        sectorsLoad(gDiscFilesSector, gDiscFiles, gDiscFilesSize, 0);
        filesWait(0);
        sectorsLoad(gDiscDirectoriesSector, gDiscDirectories, gDiscDirectoriesSize, 0);
        filesWait(0);
    }
    if (gDiscPcNames == -1) {
        gFilesSource = -1;
        gDiscPcNames = 0;
    }
}

/* Stop loading and wait; the drive reads with double speed after that, ... */
void discStop(void) {
    s32 unused;
    s32 i;
    u8 buf[4];
    filesCancel(0);
    filesWait(0);
    if (gDiscPcNames == 0) {
        for (i = 0; i < 4; i++) {
            buf[i] = 0;
        }
        buf[0] = CdlModeSpeed | CdlModeSize1;
        cdListBegin(&gCdCommands, 1);
        cdListAdd(&gCdCommands, CdlPause, 0, 0);
        cdListAdd(&gCdCommands, CdlSetmode, buf, 0);
        cdListAdd(&gCdCommands, CdlPause, 0, 0);
        cdListSend(&gCdCommands);
        filesWait(0);
        VSync(3);
        CdDataCallback(0);
        CdSyncCallback(0);
        CdReadyCallback(0);
    }
    gFilesLeft = 0;
    gCdBytesLeft = 0;
    gCdCommandsRun = 0;
}

/* ... with single speed, and it stops. */
void discStopSlow(void) {
    s32 unused;
    s32 i;
    u8 buf[4];
    filesCancel(0);
    filesWait(0);
    if (gDiscPcNames == 0) {
        for (i = 0; i < 4; i++) {
            buf[i] = 0;
        }
        buf[0] = CdlModeSpeed;
        cdListBegin(&gCdCommands, 1);
        cdListAdd(&gCdCommands, CdlStop, 0, 0);
        cdListAdd(&gCdCommands, CdlSetmode, buf, 0);
        cdListAdd(&gCdCommands, CdlStop, 0, 0);
        cdListSend(&gCdCommands);
        filesWait(0);
        VSync(3);
        CdDataCallback(0);
        CdSyncCallback(0);
        CdReadyCallback(0);
        VSync(3);
    }
    gFilesLeft = 0;
    gCdBytesLeft = 0;
    gCdCommandsRun = 0;
}

/* First sector of file n of the disc. */
s32 discFileSector(s32 n) {
    s32 ret;
    s32 *fat2;
    FatEntry *fat1;
    switch (gDiscFormat) {
    case 0:
        ret = ((gDiscFiles + n * 7)[2] << 16) + ((gDiscFiles + n * 7)[1] << 8) + (gDiscFiles + n * 7)[0];
        break;
    case 1:
        fat1 = (FatEntry *)gDiscFiles;
        ret = fat1[n].sector;
        break;
    case 2:
        fat2 = (s32 *)gDiscFiles;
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
    switch (gDiscFormat) {
    case 0:
        ret = ((gDiscFiles + n * 7)[6] << 24) + ((gDiscFiles + n * 7)[5] << 16) +
              ((gDiscFiles + n * 7)[4] << 8) + (gDiscFiles + n * 7)[3];
        break;
    case 1:
        fat1 = (FatEntry *)gDiscFiles;
        ret = fat1[n].size;
        break;
    case 2:
        fat2 = (u32 *)gDiscFiles;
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
    return discFileSector(gDirectoryFirst + file);
}

/* Size of a file of the directory; on a developer's machine that of the file on the PC, if there is one. */
s32 fileSize(s32 file) {
    s32 size;
    s32 pcFile;
    size = 0;
    if (gDiscPcNames != 0) {
        pcFile = PCopen(fileNameOnPc(file), 0, 0);
        if (pcFile != -1) {
            size = PClseek(pcFile, 0, 2);
            PCclose(pcFile);
        }
    }
    if (size == 0) {
        size = discFileSize(gDirectoryFirst + file);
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
    if (gDiscPcNames != 0) {
        return ((char (*)[64])gDiscPcNames)[gDirectoryFirst + file];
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
    cdListBegin(&gCdCommands, 1);
    cdListAdd(&gCdCommands, CdlSetmode, buf, 0);
    cdListAdd(&gCdCommands, CdlPause, 0, 0);
    cdListSend(&gCdCommands);
}

/* Move there when everything is loaded; 0: only pause. */
void discSeek(s32 sector) {
    u8 pos[4];
    filesWait(0);
    cdListBegin(&gCdCommands, 1);
    if (sector != 0) {
        CdIntToPos(sector, pos);
        cdListAdd(&gCdCommands, CdlSetloc, pos, 0);
        cdListAdd(&gCdCommands, CdlSeekL, 0, CMD_RESTART);
    } else {
        cdListAdd(&gCdCommands, CdlPause, 0, 0);
    }
    cdListSend(&gCdCommands);
}

/* The same without waiting. */
void discSeekNoWait(s32 sector) {
    u8 pos[4];
    cdListBegin(&gCdCommands, 1);
    if (sector != 0) {
        CdIntToPos(sector, pos);
        cdListAdd(&gCdCommands, CdlSetloc, pos, 0);
        cdListAdd(&gCdCommands, CdlSeekL, 0, CMD_RESTART);
    } else {
        cdListAdd(&gCdCommands, CdlPause, 0, 0);
    }
    cdListSend(&gCdCommands);
}

/* 1: files come from the disc. */
s32 filesFromDisc(void) {
    return gFilesSource;
}

/* How many files are still loading, or 1 while the drive is busy. After an error this is what tries again: it
 * has to be called again and again. */
s32 filesLoading(void) {
    s32 ret;
    ret = gFilesLeft;
    if (gCdTryAgain != 0) {
        if (gCdRetryCalls != 0) {
            gCdRetryCalls--;
        } else {
            cdListGoOn(0);
        }
    } else {
        gCdRetryCalls = 0;
    }
    if (ret == 0) {
        if (gDiscPcNames == 0) {
            if (CdDataSync(1) != 0) {
                ret = 1;
            }
        }
        if (gCdCommandsRun != 0) {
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
    CdCmd *entry;
    if (list->count < list->max) {
        entry = &list->cmds[list->count];
        entry->cmd = cmd;
        entry->flags = flags;
        if (param != 0) {
            entry->hasParam = 1;
            entry->param = *(s32 *)param;
        } else {
            entry->hasParam = 0;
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
    gCdList = list;
    return cdListNext(list);
}

/* Send the next one; -1: that was the last. */
s32 cdListNext(CdCmdList *list) {
    if (list->next < list->count) {
        gCdCommandsRun = 1;
        gCdCommandsSent++;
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
    gCdTryAgain = 1;
    if (gCdList->cmds[gCdList->next - 1].flags & CMD_RESTART) {
        gCdList->next = 0;
    } else if (gCdList->next != 0) {
        gCdList->next--;
    }
    if (what != 0) {
        gCdRetryCommands.parent = gCdList;
        gCdList = &gCdRetryCommands;
        cdListBegin(gCdList, 0);
        switch (what) {
        case 1:
            cdListAdd(gCdList, CdlNop, 0, CMD_LID);
            cdListAdd(gCdList, CdlGetTN, 0, CMD_RESTART);
            break;
        case 2:
            gCdReadyFunc = (void *)CdReadyCallback(0);
            cdListAdd(gCdList, CdlNop, 0, CMD_LID);
            cdListAdd(gCdList, CdlGetTN, 0, CMD_RESTART);
            cdListAdd(gCdList, CdlPause, 0, CMD_READY_ON | CMD_RESTART);
            break;
        case 3:
            gCdReadyFunc = (void *)CdReadyCallback(0);
            cdListAdd(gCdList, CdlNop, 0, CMD_LID);
            cdListAdd(gCdList, CdlGetTN, 0, CMD_RESTART);
            cdListAdd(gCdList, CdlPause, 0, CMD_RESTART);
            cdListAdd(gCdList, CdlStop, 0, CMD_RESTART);
            cdListAdd(gCdList, CdlPause, 0, CMD_READY_ON | CMD_RESTART);
            break;
        }
    }
}

/* Try again after an error. */
void cdListGoOn(s32 unused) {
    gCdTryAgain = 0;
    cdListNext(gCdList);
}

/* A command is done (callback). */
void cdCommandDone(u8 status, u8 *result) {
    s32 err;
    err = 0;
    if (status != CdlComplete) {
        err = 1;
    }
    if ((*result & CdlStatShellOpen) && (gCdList->cmds[gCdList->next - 1].flags & CMD_LID)) {
        err = 1;
    }
    if (err) {
        gCdCommandsFailed++;
        if (gCdList->cmds[gCdList->next - 1].flags & CMD_READY_OFF) {
            gCdReadyFunc = (void *)CdReadyCallback(0);
        }
        cdListRetry(gCdList->onError);
    } else {
        gCdCommandsDone++;
        if (gCdList->cmds[gCdList->next - 1].flags & CMD_READY_ON) {
            CdReadyCallback(gCdReadyFunc);
        }
        if (cdListNext(gCdList) != 0) {
            if (gCdList->onError != 0) {
                CdSyncCallback(0);
                gCdCommandsRun = 0;
            } else {
                gCdList = gCdList->parent;
                cdListNext(gCdList);
            }
        }
    }
}

/* File numbers count from this directory now. */
s32 fileSetDirectory(s32 dir) {
    if (1) {
        gDirectoryFirst = gDiscDirectories[dir];
        gDirectory = dir;
    } else {
        gDirectoryFirst = 0;
        return -1;
    }
    return gDirectoryFirst;
}

/* The directory that is in use. */
s32 fileGetDirectory(void) {
    return gDirectory;
}

/* Stop loading. */
void filesCancel(void) {
    s32 i;
    s32 ret;
    gLoadStop = 1;
    if (gDiscPcNames != 0) {
        gCdBytesLeft = 0;
        gFilesLeft = 0;
        if (gPcFile != -1) {
            for (i = 0; i < 4; i++) {
                ret = PCclose(gPcFile);
                if (ret == 0) {
                    break;
                }
            }
            gPcFile = -1;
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
    s32 pcFile;
    if (gDiscPcNames != 0) {
        for (i = 0; i < 4; i++) {
            pcFile = PCopen(fileNameOnPc(file), 0, 0);
            if (pcFile != -1) {
                break;
            }
            pcErrorBar(i, 0xFF, 0, 0);
        }
        if (gLoadDst != 0) {
            for (i = 0; i < 4; i++) {
                ret = PCread(pcFile, gLoadDst, gCdBytesLeft);
                if (ret != 0) {
                    break;
                }
                pcErrorBar(i, 0, 0xFF, 0);
            }
        }
        i = 0;
        while (i < 4) {
            ret = PCclose(pcFile);
            if (ret == 0) {
                break;
            }
            pcErrorBar(i, 0, 0, 0xFF);
            i++;
        }
        gCdBytesLeft = 0;
        gFilesLeft--;
    }
}

/* Set the variables for one file, or for a list of them. */
void fileLoadPrepare(s32 sector, s32 size, void *dst, FileLoad *list) {
    s32 i;
    for (i = 0; i < 3; i++) {
        gCdSectorStart[i] = 0;
    }
    gCdTryAgain = 0;
    gCdRetryCalls = 0;
    gLoadStop = 0;
    gCdSkips = 0;
    gLoadIndex = 0;
    gLoadList = list;
    if (list != 0) {
        gLoadFile = gLoadList[gLoadIndex].file;
        gLoadDst = gLoadList[gLoadIndex].dst;
        gCdSector = fileSector(gLoadFile);
        gCdBytesLeft = fileSize(gLoadFile);
    } else {
        gLoadDst = dst;
        gCdSector = sector;
        gCdBytesLeft = size;
    }
    CdIntToPos(gCdSector, gCdSectorPos);
    gCdErrors = 0;
}

/* Load sectors; from the disc only (without a result otherwise). */
s32 sectorsLoad(s32 sector, void *dst, s32 size, s32 how) {
    if (gDiscPcNames != 0) {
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
    gLoadDirectoryFirst = gDirectoryFirst;
    fileLoadPrepare(fileSector(file), fileSize(file), dst, 0);
    return fileLoadStart(file, dst, how);
}

/* Start to load the file for which the variables have been set. */
s32 fileLoadStart(s32 file, void *dst, s32 how) {
    s32 i;
    gLoadHow = how;
    gLoadFile = file;
    gFilesLeft = 1;
    if (how & 0x100) {
        sectorBufferUse(dst);
        sectorBufferClear();
        if (gDiscPcNames != 0) {
            for (i = 0; i < 4; i++) {
                gPcFile = PCopen(fileNameOnPc(file), 0, 0);
                if (gPcFile != -1) {
                    break;
                }
                pcErrorBar(i, 0xFF, 0, 0);
            }
            return 0;
        }
        CdDataCallback(cdSectorArrived);
        CdReadyCallback(cdSectorToBuffer);
        cdListBegin(&gCdCommands, 2);
        cdListAdd(&gCdCommands, CdlSetloc, gCdSectorPos, 0);
        cdListAdd(&gCdCommands, CdlReadN, 0, CMD_RESTART);
        cdListSend(&gCdCommands);
        return 0;
    }
    if (how & 0x200) {
        gLoadHow = (how & 0xFDFF) | 0xA0;
        gMovieSector = 0;
        sectorBufferUse(dst);
        sectorBufferClear();
        if (gDiscPcNames != 0) {
            for (i = 0; i < 4; i++) {
                gPcFile = PCopen(fileNameOnPc(file), 0, 0);
                if (gPcFile != -1) {
                    break;
                }
                pcErrorBar(i, 0xFF, 0, 0);
            }
            return 0;
        }
        return 0;
    }
    if (gDiscPcNames != 0) {
        pcFileLoad(file);
        return 0;
    }
    CdDataCallback(0);
    CdReadyCallback(cdSectorToFile);
    cdListBegin(&gCdCommands, 2);
    cdListAdd(&gCdCommands, CdlSetloc, gCdSectorPos, 0);
    cdListAdd(&gCdCommands, CdlReadN, 0, CMD_RESTART);
    cdListSend(&gCdCommands);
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
    gLoadDirectoryFirst = gDirectoryFirst;
    fileLoadPrepare(0, 0, 0, list);
    gLoadHow = how;
    gFilesLeft = n;
    gFilesToRead = n;
    if (gDiscPcNames != 0) {
        for (i = 0; i < n; i++) {
            pos = gLoadList[i].file;
            gLoadDst = gLoadList[i].dst;
            gCdBytesLeft = fileSize(pos);
            pcFileLoad(pos);
        }
        return 0;
    }
    CdDataCallback(cdListSectorArrived);
    CdReadyCallback(cdSectorToList);
    cdListBegin(&gCdCommands, 2);
    cdListAdd(&gCdCommands, CdlSetloc, gCdSectorPos, 0);
    cdListAdd(&gCdCommands, CdlReadN, 0, CMD_RESTART);
    cdListSend(&gCdCommands);
    return 0;
}

/* A sector has come (callback): one file. */
void cdSectorToFile(u8 status, u8 *result) {
    gCdSectorsAll++;
    if (status == CdlDataReady) {
        if (gLoadStop != 0) {
            goto done;
        }
        if (gCdBytesLeft >= SECTOR) {
            CdGetSector(gCdSectorStart, 3);
            CdGetSector(gLoadDst, SECTOR / 4);
        } else if (gCdBytesLeft > 0) {
            CdGetSector(gCdSectorStart, 3);
            CdGetSector(gLoadDst, (gCdBytesLeft + 3) / 4);
            CdGetSector(gCdSectorRest, SECTOR / 4 - (gCdBytesLeft + 3) / 4);
        }
        if (CdPosToInt((u8 *)gCdSectorStart) != gCdSector) {
            gCdSectorsWrong++;
            goto retry;
        }
        gCdSectorsGood++;
        gLoadDst += SECTOR;
        gCdBytesLeft -= SECTOR;
        gCdSector++;
        if (gCdBytesLeft <= 0) {
        done:
            CdReadyCallback(0);
            gCdBytesLeft = 0;
            discSeekNoWait(0);
            gFilesLeft = 0;
            return;
        }
    } else {
    retry:
        gCdErrors++;
        gCdList->next = 1;
        CdIntToPos(gCdSector, gCdSectorPos);
        gCdList->cmds[0].param = *(s32 *)gCdSectorPos;
        CdSyncCallback(cdCommandDone);
        if (gCdErrors < 4) {
            cdListRetry(gCdList->onError);
        } else {
            gCdRetryCalls = 0x1E;
            gCdErrors = 0;
            cdListRetry(3);
        }
    }
}

/* ... into a SectorBuffer. If it has no free place, the drive has to read this sector again later. */
void cdSectorToBuffer(u8 status, u8 *result) {
    s32 i;
    u16 *ent;
    s32 idx;
    gCdSectorsAll++;
    if (status == CdlDataReady) {
        if (gLoadStop != 0) {
            CdReadyCallback(0);
            CdDataCallback(0);
            gCdBytesLeft = 0;
            discSeekNoWait(0);
            gFilesLeft = 0;
            return;
        }
        if (gCdBytesLeft > 0) {
            for (i = 0; i < (u32)gSectorCount; i++) {
                ent = gSectorEntries[gLoadIndex];
                idx = gLoadIndex;
                gLoadIndex++;
                if (gLoadIndex >= (u32)gSectorCount) {
                    gLoadIndex = 0;
                }
                if (ent[SECTOR_STATE] == 0) {
                    break;
                }
            }
            if (ent[SECTOR_STATE] == 0) {
                CdGetSector(gCdSectorStart, 3);
                if (CdPosToInt((u8 *)gCdSectorStart) != gCdSector) {
                    gCdSectorsWrong++;
                    CdGetSector(gCdSectorRest, SECTOR / 4);
                    goto retry;
                }
                gCdBytesLeft -= SECTOR;
                ent[SECTOR_NUMBER] = gSectorNumber;
                ent[SECTOR_STATE] = 1;
                gSectorNumber++;
                CdGetSector(gLoadDst + idx * SECTOR, SECTOR / 4);
                gCdSectorsGood++;
                gCdSector++;
            } else {
                goto retry;
            }
        }
        if (gCdBytesLeft <= 0) {
            CdReadyCallback(0);
            gCdBytesLeft = 0;
            discSeekNoWait(0);
            return;
        }
    } else {
        gCdErrors++;
    retry:
        gCdList->next = 1;
        CdIntToPos(gCdSector, gCdSectorPos);
        gCdList->cmds[0].param = *(s32 *)gCdSectorPos;
        CdSyncCallback(cdCommandDone);
        if (gCdErrors < 4) {
            cdListRetry(gCdList->onError);
        } else {
            gCdRetryCalls = 0x1E;
            gCdErrors = 0;
            cdListRetry(3);
        }
    }
}

/* ... a list of files. If the next one is close, the sectors between are read and dropped, that is faster than a seek. */
void cdSectorToList(u8 status, u8 *result) {
    s32 pos;
    u32 start;
    gCdSectorsAll++;
    if (status == CdlDataReady) {
        if (gLoadStop != 0) {
            CdReadyCallback(0);
            CdDataCallback(0);
            gCdBytesLeft = 0;
            discSeekNoWait(0);
            gFilesToRead = 0;
            gFilesLeft = 0;
            return;
        }
        if (gCdSkips == 0) {
            if (gCdBytesLeft >= SECTOR) {
                CdGetSector(gCdSectorStart, 3);
                CdGetSector(gLoadDst, SECTOR / 4);
            } else if (gCdBytesLeft > 0) {
                CdGetSector(gCdSectorStart, 3);
                CdGetSector(gLoadDst, (gCdBytesLeft + 3) / 4);
                CdGetSector(gCdSectorRest, SECTOR / 4 - (gCdBytesLeft + 3) / 4);
            }
            if (CdPosToInt((u8 *)gCdSectorStart) != gCdSector) {
                gCdSectorsWrong++;
                goto retry;
            }
        }
        gCdSectorsGood++;
        gLoadDst += SECTOR;
        gCdBytesLeft -= SECTOR;
        gCdSector++;
        if (gCdBytesLeft <= 0) {
            gLoadIndex++;
            pos = gLoadList[gLoadIndex].file;
            gLoadDst = gLoadList[gLoadIndex].dst;
            if (pos >= 0 && gLoadDst != 0) {
                start = discFileSector(gLoadDirectoryFirst + pos);
                gCdBytesLeft = discFileSize(gLoadDirectoryFirst + pos);
                if (start > gCdSector && gCdSector + gCdMostSkipped >= start) {
                    gCdSkips = 1;
                    gCdBytesLeft = (gCdSector - start) * SECTOR;
                    gLoadIndex--;
                } else if (start == gCdSector) {
                    gCdSkips = 0;
                    gFilesToRead--;
                } else {
                    gCdSkips = 0;
                    gCdSector = start;
                    CdIntToPos(gCdSector, gCdSectorPos);
                    gCdReadyFunc = (void *)CdReadyCallback(0);
                    CdSyncCallback(cdCommandDone);
                    cdListBegin(&gCdCommands, 2);
                    cdListAdd(&gCdCommands, CdlPause, 0, CMD_READY_ON | CMD_RESTART);
                    cdListAdd(&gCdCommands, CdlSetloc, gCdSectorPos, 0);
                    cdListAdd(&gCdCommands, CdlReadN, 0, CMD_RESTART);
                    cdListSend(&gCdCommands);
                    gFilesToRead--;
                }
            } else {
                gCdBytesLeft = 0;
                CdReadyCallback(0);
                discSeekNoWait(0);
                gFilesToRead = 0;
                gFilesLeft = 0;
            }
        }
    } else {
    retry:
        gCdErrors++;
        gCdList->next = 1;
        CdIntToPos(gCdSector, gCdSectorPos);
        gCdList->cmds[0].param = *(s32 *)gCdSectorPos;
        CdSyncCallback(cdCommandDone);
        if (gCdErrors < 4) {
            cdListRetry(gCdList->onError);
        } else {
            gCdRetryCalls = 0x1E;
            gCdErrors = 0;
            cdListRetry(3);
        }
    }
}

/* The data of a sector is in its SectorBuffer (callback of the DMA). */
void cdSectorArrived(u8 status, s32 result) {
    s16 i;
    u16 *entry;
    s32 unused;
    entry = gSectorEntries[0];
    for (i = 0; i < (u32)gSectorCount; i++) {
        if (entry[SECTOR_STATE] == 1 && entry[SECTOR_NUMBER] == gSectorArrived) {
            break;
        }
        entry += 4;
    }
    if (i == gSectorCount) {
        return;
    }
    gSectorArrived++;
    entry[SECTOR_STATE] = 3;
    if (gCdBytesLeft <= 0 && gFilesLeft < 2) {
        CdDataCallback(0);
        gFilesLeft = 0;
    }
}

/* The same for a list of files. */
void cdListSectorArrived(u8 status, s32 result) {
    gFilesLeft = gFilesToRead;
}

/* Use this SectorBuffer, ... */
SectorBuffer *sectorBufferUse(SectorBuffer *buffer) {
    s32 n;
    SectorBuffer *sectors;
    gSectorBuffer = buffer;
    sectors = gSectorBuffer;
    n = sectors->count;
    if (n == 0) {
        return 0;
    }
    gLoadDst = (u8 *)sectors + n * 8 + DATA_OFFSET;
    gSectorEntries = sectors->entries;
    gSectorCount = n;
    gSectorNumber = 0;
    gSectorArrived = 0;
    gSectorGiven = 0;
    return sectors;
}

/* ... all of it is free. */
s32 sectorBufferClear(void) {
    s32 i;
    s32 n;
    SectorBuffer *buffer;
    u16 *ent;
    if (gSectorBuffer == 0) {
        return -1;
    }
    buffer = gSectorBuffer;
    n = buffer->count;
    ent = buffer->entries[0];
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
    SectorBuffer *buffer;
    u8 *data;
    u16 *ent;
    s32 idx;
    if (gSectorBuffer == 0) {
        return 0;
    }
    buffer = gSectorBuffer;
    n = buffer->count;
    data = (u8 *)buffer + n * 8 + DATA_OFFSET;
    ent = buffer->entries[0];
    if (gDiscPcNames != 0) {
        if (gPcFile != -1 && gFilesLeft > 0) {
            for (i = 0; i < (u32)gSectorCount; i++) {
                ent = gSectorEntries[gLoadIndex];
                idx = gLoadIndex;
                gLoadIndex++;
                if (gLoadIndex >= (u32)gSectorCount) {
                    gLoadIndex = 0;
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
                ret = PCread(gPcFile, data, SECTOR);
                if (ret != 0) {
                    break;
                }
                pcErrorBar(i, 0, 0xFF, 0);
            }
            gCdBytesLeft -= SECTOR;
            if (gCdBytesLeft <= 0) {
                gCdBytesLeft = 0;
                for (i = 0; i < 4; i++) {
                    ret = PCclose(gPcFile);
                    if (ret == 0) {
                        break;
                    }
                    pcErrorBar(i, 0, 0, 0xFF);
                }
                gPcFile = -1;
                gFilesLeft = 0;
            }
            return data;
        } else {
            return 0;
        }
    } else {
        for (i = 0; i < n; i++) {
            if (ent[SECTOR_STATE] == 3 && ent[SECTOR_NUMBER] == gSectorGiven) {
                break;
            }
            ent += 4;
        }
        if (i == n) {
            return 0;
        }
    }
    gSectorGiven++;
    return data + i * SECTOR;
}

/* Done with it. */
u16 sectorFree(u8 *piece) {
    u32 idx;
    s32 n;
    SectorBuffer *buffer;
    u8 *data;
    u16 *ent;
    u16 ret;
    if (gSectorBuffer == 0) {
        return 0;
    }
    if (piece == 0) {
        return 0;
    }
    buffer = gSectorBuffer;
    n = buffer->count;
    data = (u8 *)buffer + n * 8 + DATA_OFFSET;
    ent = buffer->entries[0];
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
        ent = gSectorEntries[first];
        if (ent[SECTOR_STATE] != state) {
            return 1;
        }
        first++;
        if ((u32)first > gSectorCount) {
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
    ent = gSectorEntries[i];
    n = ent[SECTOR_LENGTH];
    if (n + i < (u32)gSectorCount) {
        ent2 = gSectorEntries[(n + i)];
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
extern SectorHeader *gMovieHeaders;      /* the headers of the picture, ... */
extern u8 *gMovieData;                /* ... its data */
extern s16 gMovieSectors, gMoviePicture;    /* how many it has, its number */

/* The next picture of a movie; 1: it is not there yet. The headers of its sectors come first, then the data without
 * gaps. From the disc: another part of the program fills the buffer. */
s32 movieNextPicture(u8 **dataOut, SectorHeader **headerOut) {
    s32 i;
    s32 n;
    SectorBuffer *buffer;
    u8 *data;
    u16 *ent;
    SectorHeader *hdr;
    s32 rem;
    u16 *sectorEntry;
    if (gSectorBuffer == 0) {
        return 1;
    }
    buffer = gSectorBuffer;
    n = buffer->count;
    data = (u8 *)buffer + n * 8 + DATA_OFFSET;
    ent = buffer->entries[0];
    if (gDiscPcNames != 0 && gPcFile != -1 && gFilesLeft > 0) {
        if (gMovieSector == 0) {
            i = 0;
            while (i < (u32)gSectorCount) {
                sectorEntry = gSectorEntries[i];
                if (sectorEntry[SECTOR_STATE] == 0) {
                    break;
                }
                i += sectorEntry[SECTOR_LENGTH];
            }
            if (i < (u32)gSectorCount) {
                if (gLoadHow & 8) {
                    PCread(gPcFile, gCdSectorRest, 8);
                    if (gCdSectorRest[0] == 1) {
                        PClseek(gPcFile, 0x918, 1);
                        goto end;
                    }
                }
                gMovieHeaders = (SectorHeader *)&data[i * SECTOR];
                hdr = gMovieHeaders;
                PCread(gPcFile, (u8 *)hdr, 0x20);
                gMovieSectors = hdr->nsectors;
                gMoviePicture = hdr->frame;
                if (sectorEntry[SECTOR_LENGTH] < gMovieSectors) {
                    if (gLoadHow & 8) {
                        PClseek(gPcFile, -0x28, 1);
                    } else {
                        PClseek(gPcFile, -0x20, 1);
                    }
                    goto end;
                }
                sectorEntry[SECTOR_NUMBER] = gSectorNumber;
                sectorEntry[SECTOR_STATE] = 3;
                rem = sectorEntry[SECTOR_LENGTH] - gMovieSectors;
                if (rem >= 3) {
                    sectorEntry[SECTOR_LENGTH] = gMovieSectors + 1;
                    sectorEntry[(gMovieSectors + 1) * 4 + SECTOR_LENGTH] = rem - 1;
                    sectorEntry[(gMovieSectors + 1) * 4 + SECTOR_STATE] = 0;
                    sectorsJoinFree(gMovieSectors + 1);
                }
                gSectorNumber++;
                gMovieData = data + i * SECTOR + gMovieSectors * 32;
                PCread(gPcFile, gMovieData, (SECTOR - 0x20));
                if (gLoadHow & 8) {
                    PClseek(gPcFile, 0x118, 1);
                }
                gCdBytesLeft -= SECTOR;
                gLoadIndex = i;
                gMovieSector++;
            }
        } else {
            if (gLoadHow & 8) {
                PCread(gPcFile, gCdSectorRest, 8);
                if (gCdSectorRest[0] == 1) {
                    PClseek(gPcFile, 0x918, 1);
                    goto end;
                }
            }
            gLoadIndex++;
            sectorEntry = gSectorEntries[gLoadIndex];
            sectorEntry[SECTOR_NUMBER] = gSectorNumber;
            sectorEntry[SECTOR_STATE] = 3;
            gSectorNumber++;
            hdr = &gMovieHeaders[gMovieSector];
            PCread(gPcFile, (u8 *)hdr, 0x20);
            PCread(gPcFile, gMovieData + gMovieSector * (SECTOR - 0x20), (SECTOR - 0x20));
            if (gLoadHow & 8) {
                PClseek(gPcFile, 0x118, 1);
            }
            gCdBytesLeft -= SECTOR;
            gMovieSector++;
            if (gMovieSector >= gMovieSectors) {
                gMovieSector = 0;
            }
        }
    }
end:
    *headerOut = 0;
    for (i = 0; i < n; i++) {
        if (ent[SECTOR_STATE] == 3 && ent[SECTOR_NUMBER] == gSectorGiven) {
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
    gSectorGiven += hdr->nsectors;
    return 0;
}

/* Done with it. */
u16 moviePictureFree(u8 *picture) {
    s32 k;
    u32 idx;
    s32 n;
    SectorBuffer *buffer;
    u8 *data;
    u16 *ent;
    u16 ret;
    SectorHeader *hdr;
    if (gSectorBuffer == 0) {
        return 1;
    }
    if (picture == 0) {
        return 0;
    }
    buffer = gSectorBuffer;
    n = buffer->count;
    data = (u8 *)buffer + n * 8 + DATA_OFFSET;
    ent = buffer->entries[0];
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
    s32 pcFile;
    s32 size;
    s32 i;
    s32 ret;
    for (i = 0; i < 4; i++) {
        pcFile = PCopen(name, 0, 0);
        if (pcFile != -1) {
            break;
        }
    }
    if (pcFile == -1) {
        buf = 0;
    } else {
        size = PClseek(pcFile, 0, 2);
        if (sizeOut != 0) {
            *sizeOut = size;
        }
        PClseek(pcFile, 0, 0);
        buf = memAllocTop(size, 0);
        ret = 0;
        if (buf != 0) {
            for (i = 0; i < 4; i++) {
                ret = PCread(pcFile, buf, size);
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
            ret = PCclose(pcFile);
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
extern s16 gPictureHow, gPictureClutHow;    /* the way to place a picture; the colors */
extern u16 gPictureX, gPictureY, gPictureClutX, gPictureClutY;    /* ... and where */
extern s32 gPicturesLeft;                /* pictures that are left */
extern u16 gPieceX, gPieceY, gPieceWidth;    /* the next piece: x, y, width; ... */
extern u16 *gPieceHeights;               /* ... heights, one piece per sector */
extern s32 gPiecesLeft;                /* pieces that are left, 0: the next picture starts */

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
    gLoadDirectoryFirst = gDirectoryFirst;
    fileLoadPrepare(fileSector(file), fileSize(file), buffer, 0);
    gLoadHow = how;
    gLoadFile = file;
    gFilesLeft = 1;
    sectorBufferUse(buffer);
    sectorBufferClear();
    gPictureHow = picHow;
    gPictureX = x;
    gPictureY = y;
    gPictureClutHow = clutHow;
    gPictureClutX = clutX;
    gPictureClutY = clutY;
    gPicturesLeft = 0;
    gPieceX = 0;
    gPieceY = 0;
    gPieceWidth = 0;
    gPieceHeights = 0;
    gPiecesLeft = 0;
    if (gDiscPcNames != 0) {
        name = fileNameOnPc(file);
        for (i = 0; i < 4; i++) {
            gPcFile = PCopen(name, 0, 0);
            if (gPcFile != -1) {
                break;
            }
            pcErrorBar(i, 0xFF, 0, 0);
        }
        {
            while (1) {
                imagesSectorFromPc(0, 0);
                imagesSectorArrived(0, 0);
                if (gFilesLeft <= 0) {
                    break;
                }
            }
        }
        {
            for (i = 0; i < 4; i++) {
                i = PCclose(gPcFile);    /* bug: -1 starts the loop again, for ever */
                if (i == 0) {
                    break;
                }
                pcErrorBar(i, 0, 0, 0xFF);
            }
        }
        if (i != 0) {
            return -6;
        }
        gFilesLeft = 0;
        gCdBytesLeft = 0;
        return 0;
    }
    CdDataCallback(imagesSectorArrived);
    CdReadyCallback(cdSectorToBuffer);
    cdListBegin(&gCdCommands, 2);
    cdListAdd(&gCdCommands, CdlSetloc, gCdSectorPos, 0);
    cdListAdd(&gCdCommands, CdlReadN, 0, CMD_RESTART);
    cdListSend(&gCdCommands);
    return 0;
}

/* A sector has arrived (callback): 0x1200: start of a picture, 0x1201: of colors; the ones after it are its pieces. */
void imagesSectorArrived(u8 status, u8 *result) {
    s32 i;
    u16 *entry;
    s32 tag;
    u8 *ptr;
    u16 *hdr;
    RECT rect;
    entry = gSectorEntries[0];
    for (i = 0; i < (u32)gSectorCount; i++) {
        if (entry[SECTOR_STATE] == 1 && entry[SECTOR_NUMBER] == gSectorArrived) {
            break;
        }
        entry += 4;
    }
    if (i == gSectorCount) {
        return;
    }
    gSectorArrived++;
    entry[SECTOR_STATE] = 2;
    ptr = &gLoadDst[i * SECTOR];
    if (gPiecesLeft == 0) {
        tag = *((s32 *)ptr)++;
        hdr = (u16 *)ptr;
        if (tag != 0x1200 && tag != 0x1201) {
            goto stop;
        }
        if (tag == 0x1200) {
            switch (gPictureHow) {
            case 1:
                gPieceX = gPictureX + hdr[2];
                gPieceY = gPictureY + hdr[3];
                break;
            case 2:
                gPieceX = gPictureX + hdr[0] + hdr[2];
                gPieceY = gPictureY + hdr[1] + hdr[3];
                break;
            default:
                gPieceX = hdr[0] + hdr[2];
                gPieceY = hdr[1] + hdr[3];
                break;
            }
        }
        if (tag == 0x1201) {
            switch (gPictureClutHow) {
            case 1:
                gPieceX = gPictureClutX + hdr[2];
                gPieceY = gPictureClutY + hdr[3];
                break;
            case 2:
                gPieceX = gPictureClutX + hdr[0] + hdr[2];
                gPieceY = gPictureClutY + hdr[1] + hdr[3];
                break;
            default:
                gPieceX = hdr[0] + hdr[2];
                gPieceY = hdr[1] + hdr[3];
                break;
            }
        }
        ptr += 8;
        hdr = (u16 *)ptr;
        gPieceWidth = hdr[0];
        ptr += 8;
        if (gPicturesLeft == 0) {
            gPicturesLeft = *(s32 *)ptr;
        }
        ptr += 4;
        gPiecesLeft = *((s32 *)ptr)++;
        gPieceHeights = (u16 *)ptr;
        return;
    }
    rect.x = gPieceX;
    rect.y = gPieceY;
    rect.w = gPieceWidth;
    rect.h = *gPieceHeights;
    LoadImage(&rect, (u32 *)ptr);
    gPieceY += *gPieceHeights++;
    gPiecesLeft--;
    if (gPiecesLeft <= 0) {
        gPiecesLeft = 0;
        gPicturesLeft--;
        for (i = 0; i < (u32)gSectorCount; i++) {
            gSectorEntries[i][SECTOR_STATE] = 0;
            gSectorEntries[i][SECTOR_NUMBER] = 0;
        }
        if (gPicturesLeft <= 0) {
        stop:
            CdDataCallback(0);
            gFilesLeft = 0;
            return;
        }
    }
    entry[SECTOR_STATE] = 0;
}

/* The next sector, from the PC. */
void imagesSectorFromPc(u8 status, u8 *result) {
    s16 i;
    u16 *ent;
    s32 idx;
    s32 ret;
    if (gCdBytesLeft > 0) {
        for (i = 0; i < (u32)gSectorCount; i++) {
            ent = gSectorEntries[gLoadIndex];
            idx = gLoadIndex;
            gLoadIndex++;
            if (gLoadIndex >= (u32)gSectorCount) {
                gLoadIndex = 0;
            }
            if (ent[SECTOR_STATE] == 0) {
                break;
            }
        }
        if (ent[SECTOR_STATE] == 0) {
            gCdBytesLeft -= SECTOR;
            ent[SECTOR_NUMBER] = gSectorNumber;
            ent[SECTOR_STATE] = 1;
            gSectorNumber++;
            for (i = 0; i < 4; i++) {
                ret = PCread(gPcFile, gLoadDst + idx * SECTOR, SECTOR);
                if (ret != 0) {
                    break;
                }
                pcErrorBar(i, 0, 0xFF, 0);
            }
            gCdSectorsGood++;
            gCdSector++;
        }
    }
    if (gCdBytesLeft <= 0) {
        gCdBytesLeft = 0;
        return;
    }
}
