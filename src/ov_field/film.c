#include "field.h"
#include "ov_field/field_parts.h"

/* Movies: reading and unpacking the pictures. */

/* A rectangle that is copied as two words. */
typedef struct { s32 xy, wh; } RectWords;
/* the library in libpress.c */
void DecDCTvlcBuild(void *table);
void DecDCTin(void *codes, s32 mode);
void DecDCTout(void *dots, s32 size);
void DecDCTvlcSize(s32 size);                    /* DecDCTvlcSize2 */
s32 DecDCTvlc(void *picture, void *codes, void *table);   /* DecDCTvlc2 */
extern volatile u32 D_1F801098;                  /* control of the DMA from the MDEC */
/* parts of the developers' tools, not on the disc */
s32 func_8031A4DC(void **data, MovieHeader **header);   /* filmPictureFind and ... */
void func_8031A5D8(void);                              /* filmKeepReading for a movie on the PC */

/* These four do nothing, and nobody calls them. */
void filmEmpty1(void) {
}

/* Does nothing. */
void filmEmpty2(void) {
}

/* Does nothing. */
void filmEmpty3(void) {
}

/* Does nothing. */
void filmEmpty4(void) {
}

/* If the disc has stopped and the movie is not at its end, go on reading. */
void filmKeepReading(void) {
    if (gMovieStream.reading == 0 && CdSync(1, 0) == 2 && gMovieStream.sector < gMovieStream.last) {
        filmReadStart();
    }
}

/* Show lines of the picture that scrolls; the first 60 of the screen stay free. */
void filmScrollDraw(RECT *rect, u8 *dots) {
    s32 y, h;

    y = rect->y;
    if (y < 0x3C) {
        h = (u16)rect->h;
        rect->y = 0x3C;
        h = h - 0x3C;
        h = h + y;
        rect->h = h;
        dots += (0x3C - y) * (0xD8 * 2);
        if ((s16)h <= 0) {
            return;
        }
    }
    rect->y = rect->y - 0x3C;
    LoadImage2(rect, dots);
}

/* In every vertical blank while a movie runs: show the new picture, scroll the picture next to it (movies of kind 3 and 4),
 * give the SPU the next part of the sound, and see that the disc is read. */
void filmVblank(void) {
    s32 i, right;

    if (gFilmVblankRuns == 0) {
        gFilmVblankRuns = 1;
        gFilmFrames++;
        if (gFilmPictureNew != 0) {
            screenBufferSwap();
            if (gFilmSpeed == 2) {
                gDrawBuffers[gBufferIndex].disp.screen.h = 0xD0;
            }
            gDrawBuffers[gBufferIndex].disp.isrgb24 = gFilmShows24Bit & 1;
            gDrawBuffers[gBufferIndex].disp.disp.x = ((gBufferIndex + 1) & 1) * 480;
            PutDispEnv(&gDrawBuffer->disp);
            gFilmPictureNew = 0;
        }
        if (gFilmSpeed == 2) {
            GetDispEnv(&gFilmDispEnv);
            right = gFilmDispEnv.disp.x != 0;
            if (gFilmWaitsForLines == 0) {
                while (IsIdleGPU(1) == -1) {
                }
                if (gFilmTopLine != 0x110) {
                    gFilmScroll1.x = right * 480;
                    gFilmScroll1.w = 0xD8;
                    gFilmScroll1.y = 0x110 - gFilmTopLine;
                    gFilmScroll1.h = gFilmTopLine;
                    filmScrollDraw(&gFilmScroll1, gFilmScrollDots);
                }
                gFilmScroll2.x = right * 480;
                gFilmScroll2.y = 0;
                gFilmScroll2.w = 0xD8;
                gFilmScroll2.h = 0x110 - gFilmTopLine;
                filmScrollDraw(&gFilmScroll2, gFilmScrollDots + gFilmTopLine * (0xD8 * 2));
            }
            if (gFilmWaitsForLines != 0) {
                if (gFilmLinesWaiting >= 5) {
                    gFilmWaitsForLines = 0;
                }
            } else if (gFilmLinesWaiting == 0) {
                gFilmWaitsForLines = 1;
            }
            if ((gFilmFrames & 1) && gFilmWaitsForLines == 0) {
                gFilmLinesWaiting--;
                gFilmTopLine++;
                gFilmLines++;
                if (gFilmTopLine >= 0x110) {
                    gFilmTopLine = 0;
                }
            }
        }
        if (gSoundStream.frame * gFilmSpeed >= (u32)gFilmLast) {
            streamStop();
        } else if (gFilmSoundCount - gSoundStream.frame <= 0) {
            gFilmSoundWaits = 1;
        } else if ((u32)(gFilmSoundCount - gSoundStream.frame) >= 5) {
            gFilmSoundWaits = 0;
        }
        if (gFilmSoundWaits == 0) {
            for (i = 0; i < 8; i++) {
                if (gFilmSoundThere[gFilmSoundNext] != 0) {
                    streamPartLoaded();
                    gFilmSoundThere[gFilmSoundNext] = 0;
                    gFilmSoundNext++;
                    if (gFilmSoundNext >= 8) {
                        gFilmSoundNext = 0;
                    }
                    break;
                }
            }
        }
        gFilmVblankRuns = 0;
    }
    if (gFilmOnDevPc != 0) {
        func_8031A5D8();
    } else if (gFilmNoRestart == 0) {
        for (i = 0; i < 8; i++) {
            filmKeepReading();
        }
    }
}

/* Four pictures are there. */
s32 filmPicturesReady(void) {
    return gFilmBuffers[4].state == 2;
}

/* Stop the disc. */
void filmDiscStop(void) {
    CdSyncCallback(0);
    CdReadyCallback(0);
    CdFlush();
    CdControl(9, 0, 0);
}

/* The MDEC has finished a strip: copy it to the VRAM and take the next one. */
void filmStripDone(void) {
    MovieDecoder *decoder;
    RECT r;

    if (gFilmOnDevPc == 0 && gFilmSectorWaits != 0) {
        filmSectorArrived(0xFF, 0);
        gFilmSectorWaits = 0;
    }
    if (gFilmSpeed == 2) {
        r.x = gMovieDecoder.slice.x + 0xE4;
        r.y = gMovieDecoder.slice.y + 0x50;
        r.w = gMovieDecoder.slice.w;
        r.h = gMovieDecoder.slice.h;
        LoadImage(&r, gMovieDecoder.strip[gMovieDecoder.stripNow]);
    } else {
        LoadImage(&gMovieDecoder.slice, gMovieDecoder.strip[gMovieDecoder.stripNow]);
    }
    decoder = &gMovieDecoder;
    decoder->slice.x += decoder->slice.w;
    decoder->stripNow = 1 - decoder->stripNow;
    if (decoder->slice.x >= decoder->rect[decoder->codesNow].w) {
        gFilmDecodes = 0;
    } else {
        DecDCTout(decoder->strip[decoder->stripNow], (decoder->slice.w * decoder->slice.h) / 2);
    }
}

/* Free the memory of the stream. */
void filmMemFree(void) {
    memFree(gFilmMemory);
    gFilmMemory = 0;
    if (gFilmSoundBuffer != 0) {
        memFree(gFilmSoundBuffer);
    }
}

/* Memory for 8 pictures and 8 parts of the sound. */
void filmMemMake(void) {
    s32 i;
    u8 *place;

    gFilmSoundBuffer = 0;
    gFilmDecodeNext = 0;
    gFilmReadNow = 0;
    gFilmSoundRead = 0;
    gFilmSoundNext = 0;
    gFilmSoundCount = 0;
    gFilmUnused66F0 = 0;
    gFilmUnused66C0 = 0;
    gFilmPictureNew = 0;
    gFilmUnused6680 = 0;
    gFilmSoundBuffer = memAlloc(0x8000, 0, 2);
    streamStart(gFilmSoundBuffer, 0x8000);
    gSoundStream.frame = 0;
    place = memTake(0x20000, 0);
    gFilmMemory = place;
    for (i = 0; i < 8; i++) {
        gFilmSoundThere[i] = 0;
        gFilmBuffers[i].data = (MovieHeader *)place;
        place += 0x4000;
        gFilmBuffers[i].sector = 0;
        gFilmBuffers[i].last = 0xFF;
        gFilmBuffers[i].unused2 = 0;
        gFilmBuffers[i].state = 0;
        gFilmBuffers[i].unused6 = 0;
    }
}

/* Set up the film player. */
void filmInit(void) {
    RECT r;
    s32 i, *dots;

    if (filesFromDisc() != 0) {
        gFilmOnDevPc = 0;
    } else {
        gFilmOnDevPc = 1;
    }
    DecDCToutCallback(0);
    DecDCTReset(0);
    gVlcTable = memAlloc(0x11000, 0, 2);
    DecDCTvlcBuild(gVlcTable);
    gMovieDecoder.codes[0] = memTake(0x14000, 0);
    gMovieDecoder.codes[1] = memTake(0x14000, 0);
    gMovieDecoder.codesNow = 0;
    gMovieDecoder.strip[0] = memTake(0x3000, 0);
    gMovieDecoder.strip[1] = memTake(0x3000, 0);
    gMovieDecoder.stripNow = 0;
    if (gFilmSpeed == 2) {
        dots = (s32 *)(gFilmScrollDots = memTake(0x1CB00, 0));
        for (i = 0x72BF; i >= 0; i--) {
            *dots++ = 0;
        }
        r.x = 0;
        r.y = 0;
        r.w = 0x3C0;
        r.h = 0xE0;
        ClearImage(&r, 0, 0, 0);
    }
    gFilmLinesWaiting = 0;
    gFilmLineRead = 0;
    gFilmTopLine = 0;
    gFilmWaitsForLines = 1;
    filmMemMake();
    gMovieStream.dest = 0;
    gMovieStream.mode = 0;
    gMovieStream.reading = 0;
    gMovieStream.sector = 0;
    gFilmSoundWaits = 0;
    gFilmSoundPauses = 0;
    gFilmSectorWaits = 0;
    gFilmUnused6790 = 0;
}

/* Set where the pictures go in the VRAM, from the next one on. */
void filmSetPlaces(s32 mode, s32 x0, s32 y0, s32 x1, s32 y1) {
    gFilmPlacesWanted = 1;
    gFilmIs24Bit = mode;
    gFilmX0 = x0;
    gFilmY0 = y0;
    gFilmX1 = x1;
    gFilmY1 = y1;
}

/* The picture has been used; its place is free again. */
void filmPictureUsed(void) {
    gFilmBuffers[gFilmDecodeNext].sector = 0;
    gFilmBuffers[gFilmDecodeNext].last = 0xFF;
    gFilmBuffers[gFilmDecodeNext].unused2 = 0;
    gFilmBuffers[gFilmDecodeNext].state = 0;
    gFilmDecodeNext ++;
    if ((u32)gFilmDecodeNext >= 8U) {
        gFilmDecodeNext = 0;
    }
}

/* The same. */
void filmPictureUsed2(void) {
    filmPictureUsed();
}

/* The disc has read a sector (CdReadyCallback): put it where it belongs. */
void filmSectorArrived(s32 status, u8 *result) {
    u8 loc[0xC];

    if (D_1F801098 & 0x1000000) {
        gFilmSectorWaits = 1;
        return;
    }
    if ((CdReady(1, result) & 0xFF) == 1 && gMovieStream.reading != 0) {
        CdGetSector(loc, 3);
        if (CdPosToInt(loc) != gMovieStream.sector) {
            gMovieStream.reading = 0;
        }
        if (gMovieStream.reading != 0) {
            gMovieStream.sector++;
            CdGetSector(&gFilmSector, 2);
            if (gDiscNumber == 2) {
                if (!(gFilmSector.type & 0x100)) {
                    gMovieStream.sector--;
                    gMovieStream.reading = 0;
                    goto next;
                }
            } else if (gFilmSector.type & 0x100) {
                gMovieStream.sector--;
                gMovieStream.reading = 0;
                goto next;
            }
            {
                switch (gFilmSector.type) {
                case 0:
                case 0x100:
                    CdGetSector(gFilmSoundBuffer + (gFilmSoundRead * 0x1000 + 8), 0x1FE);
                    break;
                case 1:
                case 0x101:
                    CdGetSector(gFilmSoundBuffer + (gFilmSoundRead * 0x1000 + 0x808), 0x1FE);
                    gFilmSoundThere[gFilmSoundRead] = 1;
                    gFilmSoundRead++;
                    if (gFilmSoundRead >= 8) {
                        gFilmSoundRead = 0;
                    }
                    gFilmSoundCount++;
                    if (gFilmSoundThere[gFilmSoundRead] != 0 || gFilmSoundRead == gStreamPart) {
                        filmDiscStop();
                        gMovieStream.reading = 0;
                        return;
                    }
                    break;
                case 3:
                case 0x103:
                    gFilmSectors++;
                    CdGetSector(gFilmScrollDots + gFilmLineRead * (0xD8 * 2), 6);
                    if (gFilmScrolls) {
                        CdGetSector(gFilmScrollDots + gFilmLineRead * (0xD8 * 2), 0x6C);
                    }
                    CdGetSector(gFilmScrollDots + gFilmLineRead * (0xD8 * 2), 0x6C);
                    gFilmLinesWaiting++;
                    gFilmLineRead++;
                    if (gFilmLineRead >= 0x110) {
                        gFilmLineRead = 0;
                    }
                    break;
                case 0x8001:
                case 0x8101:
                    if (gFilmSector.sector.h == 0) {
                        CdGetSector(gMovieStream.dest + 8, 0x1FE);
                        gMovieStream.dest += 0x800;
                    } else {
                        CdGetSector(gMovieStream.dest, 6);
                        CdGetSector(gMovieStream.dest, 0x1F8);
                        gMovieStream.dest += 0x7E0;
                    }
                    gFilmBuffers[gFilmReadNow].sector = gFilmSector.sector.b;
                    gFilmBuffers[gFilmReadNow].last = gFilmSector.nsectors - 1;
                    break;
                default:
                    gMovieStream.sector--;
                    gMovieStream.reading = 0;
                    break;
                case 2:
                case 4:
                case 0x102:
                case 0x104:
                    break;
                }
                if (gFilmBuffers[gFilmReadNow].sector == gFilmBuffers[gFilmReadNow].last) {
                    gFilmPicturesRead++;
                    gFilmReadNow; /* FAKE: read once more */
                    gFilmBuffers[gFilmReadNow].state = 2;
                    gFilmReadNow++;
                    if ((u32)gFilmReadNow >= 8) {
                        gFilmReadNow = 0;
                    }
                    gMovieStream.dest = (u8 *)gFilmBuffers[gFilmReadNow].data;
                    if (gFilmBuffers[gFilmReadNow].state != 0) {
                        filmDiscStop();
                        gMovieStream.reading = 0;
                        return;
                    }
                }
            }
        }
    } else {
        gMovieStream.reading = 0;
    }
next:
    if (gMovieStream.reading == 0) {
        filmReadStart();
    }
    if (gMovieStream.sector >= gMovieStream.last) {
        filmDiscStop();
    }
}

/* Seek to the stream and start reading; returns 1 on success. */
s32 filmReadStart(void) {
    u8 param[8];
    u8 loc[4];
    s32 mode;

    gMovieStream.reading = 0;
    CdSyncCallback(0);
    CdReadyCallback(0);
    mode = gMovieStream.mode;
    param[0] = mode;
    if ((mode & 0xFF) != CdMode()) {
        if (CdControl(0xE, param, 0) == 0) {
            return 0;
        }
    }
    CdFlush();
    CdIntToPos(gMovieStream.sector, loc);
    if (CdControl(2, loc, 0) == 0) {
        return 0;
    }
    CdReadyCallback(filmSectorArrived);
    CdControlF(6, 0);
    gMovieStream.reading = 1;
    return 1;
}

/* Start a movie from the disc, or from the PC of a developer. */
void filmStart(s32 file, s32 first, u16 soundOffset, u16 last, s32 unused1, u16 kind, s32 mode, u16 unused2, u16 x0, u16 y0, u16 x1, u16 y1, s32 volume) {
    u8 param[8];
    s16 v;

    gFilmOldDirectory = fileGetDirectory();
    gMovieDecoder.codesNow = 0;
    gFilmWidth = 0;
    gFilmHeight = 0;
    gFilmFrame = 0;
    gFilmPlacesWanted = 0;
    gFilmPlacesNew = 0;
    gFilmDecodes = 0;
    gFilmFadesOut = 0;
    gFilmFrames = 0;
    gFilmLines = 0;
    gFilmSectors = 0;
    gFilmSoundOffset = soundOffset;
    gFilmLast = last;
    gFilmPicturesRead = first;
    filmSetPlaces(mode, x0, y0, x1, y1);
    gFilmNoRestart = 0;
    fileSetDirectory(gFilmOldDirectory);
    gMovieStream.mode = 0xA0;
    gMovieStream.dest = (u8 *)gFilmBuffers[gFilmReadNow].data;
    gMovieStream.reading = 0;
    gMovieStream.sector = fileSector(file) + first * 10;
    gMovieStream.frame = first;
    gMovieStream.first = fileSector(file);
    gMovieStream.last = gMovieStream.sector + last * 10;
    gFilmSoundCount = gMovieStream.frame;
    gSoundStream.frame = gFilmSoundCount;
    v = volume;
    if (*(volatile u8 *)&gFilmOnDevPc == 0) {
        CdSyncCallback(0);
        CdReadyCallback(0);
        gFilmVblankRuns = 1;
        while (CdControlB(9, 0, 0) == 0) {
        }
        while (CdControlB(0xE, param, 0) == 0) {
        }
        VSync(3);
        while (filmReadStart() == 0) {
        }
        if (gFilmSoundOffset + gMovieStream.frame == 1) {
            streamVolume(v);
        } else {
            streamVolume(0);
            streamFade(0x28, v);
        }
        VSync(0);
        vblankCallAdd(gFilmVblankCall);
        DecDCToutCallback(filmStripDone);
        DecDCTvlcSize(0);
        while (filmPicturesReady() == 0) {
        }
        gFilmVblankRuns = 0;
    } else {
        gPcFile = PCopen(fileNameOnPc(file), 0, 0);
        PClseek(gPcFile, first * 10 * 2048, 0);
        gMovieStream.reading = 1;
        DecDCToutCallback(filmStripDone);
        DecDCTvlcSize(0);
        VSync(0);
        gFilmVblankRuns = 0;
        if (gFilmSoundOffset + gMovieStream.frame == 1) {
            do { /* FAKE: steers register allocation */
                do {
                    do {
                        streamVolume((s16)volume);
                    } while (0);
                } while (0);
            } while (0);
        } else {
            streamVolume(0);
            streamFade(0x28, (s16)volume);
        }
        vblankCallAdd(gFilmVblankCall);
    }
again:
    while ((gFilmPicture = (s32)filmPictureNext(gFilmLast, &gFilmHeader)) == 0) {
    }
    if (DecDCTvlc((void *)gFilmPicture, gMovieDecoder.codes[gMovieDecoder.codesNow], gVlcTable) == -1) {
        filmPictureUsed2();
        goto again;
    }
    filmPictureUsed2();
}

/* Show the next picture: decode the one that is prepared and prepare the one after it. */
void filmPictureShow(void) {
    s32 t;
    u32 *picture;

    if (gFilmPlacesNew != 0) {
        gMovieDecoder.rect[0] = gMovieDecoder.newRect[0];
        gMovieDecoder.rect[1] = gMovieDecoder.newRect[1];
        *(RectWords *)&gMovieDecoder.slice = *(RectWords *)&gMovieDecoder.newSlice;
        gFilmPlacesNew = 0;
        gFilmDecodes24Bit = gFilmIs24Bit;
    }
    gMovieDecoder.slice.x = gMovieDecoder.rect[gMovieDecoder.codesNow].x;
    gMovieDecoder.slice.y = gMovieDecoder.rect[gMovieDecoder.codesNow].y;
    gFilmDecodes = 1;
    DecDCTin(gMovieDecoder.codes[gMovieDecoder.codesNow], gFilmDecodes24Bit);
    DecDCTout(gMovieDecoder.strip[gMovieDecoder.stripNow], (gMovieDecoder.slice.w * gMovieDecoder.slice.h) / 2);
top:
    while (picture = &gFilmPicture, (*picture = (s32)filmPictureNext(gFilmLast, &gFilmHeader)) == 0) {
        gFilmNoRestart = 1;
        filmKeepReading();
        filmKeepReading();
        gFilmNoRestart = 0;
        if (gFilmPicturesRead >= gFilmLast) {
            goto out;
        }
    }
    if (DecDCTvlc((void *)gFilmPicture, gMovieDecoder.codes[1 - gMovieDecoder.codesNow], gVlcTable) == -1) {
        filmPictureUsed2();
        goto top;
    }
    filmPictureUsed2();
out:
    t = VSync(-1) + 60;
    while (gFilmDecodes != 0) {
        if (t < VSync(-1)) {
            DecDCTReset(1);
            gFilmDecodes = 0;
            break;
        }
        gFilmNoRestart = 1;
        filmKeepReading();
        gFilmNoRestart = 0;
    }
    gMovieDecoder.codesNow = 1 - gMovieDecoder.codesNow;
    gFilmShows24Bit = gFilmDecodes24Bit;
    gFilmFrame = gFilmPicturesRead;
}

/* Find the next picture. 0: here it is, 1: there is none yet. Pictures that come too late for the sound are left out. */
s32 filmPictureFind(void **data, MovieHeader **header) {
    MovieHeader *now;
    u32 heard, frame;

    gFilmNoRestart = 1;
    filmKeepReading();
    gFilmNoRestart = 0;
    if (gFilmBuffers[gFilmDecodeNext].state == 2) {
        *header = gFilmBuffers[gFilmDecodeNext].data;
        *data = gFilmBuffers[gFilmDecodeNext].data + 1;
        now = gFilmBuffers[gFilmDecodeNext].data;
        if (gSoundStream.frame * gFilmSpeed >= (u32)gFilmLast - 5 && gFilmFadesOut == 0) {
            gFilmFadesOut = 1;
            streamFade(0x14, 0);
        }
        frame = now->frame;
        if (frame + 1 >= gSoundStream.frame) {
            return 0;
        }
        heard = gSoundStream.frame - 1;
        if ((s32)(heard - frame) < 3) {
            return 0;
        }
        filmPictureUsed();
    one:
        return 1;
    }
    if (!(CdStatus() & 0x10)) {
        goto one;
    }
    gSoundStream.frame = gFilmSoundCount;
    gFilmSoundWaits = 1;
    gMovieStream.reading = 0;
    CdControlF(1, 0);
    {
        register s32 r __asm__("$2") = 1; /* FAKE: keeps this return apart from the one above */
        __asm__("" : : "r"(r));
        return r;
    }
}

/* All parts of the sound are full. */
s32 filmSoundReady(void) {
    return gFilmSoundThere[gFilmSoundRead] != 0;
}

/* The next picture, 0: none yet. Sets the places in the VRAM when they or its size change. */
void *filmPictureNext(s32 last, MovieHeader **header) {
    void *data;
    MovieHeader *now;
    s32 none, x0, x1, width;

    if (gFilmSoundWaits == 1) {
        if (gFilmSoundPauses == 0) {
            soundPause(3);
            gFilmSoundPauses = 1;
        }
    } else if (gFilmSoundPauses == 1) {
        soundResume(3);
        gFilmSoundPauses = 0;
    }
    if (gFilmOnDevPc) {
        none = func_8031A4DC(&data, &now);
    } else {
        none = filmPictureFind(&data, &now);
    }
    if (none != 0) {
        return 0;
    }
    if (gFilmPicturesRead >= last) {
        return 0;
    }
    if (gFilmWidth != now->width || gFilmHeight != now->height || gFilmPlacesWanted == 1) {
        gFilmWidth = now->width;
        gFilmHeight = now->height;
        if (gFilmIs24Bit & 1) {
            gMovieDecoder.newSlice.w = 0x18;
            x0 = (gFilmX0 * 3) / 2;
            gMovieDecoder.newRect[0].x = x0;
            x1 = (gFilmX1 * 3) / 2;
            width = (gFilmWidth * 3) / 2;
            gMovieDecoder.newRect[1].x = x1;
            gMovieDecoder.newRect[0].w = x0 + width;
            gMovieDecoder.newRect[1].w = x1 + width;
        } else {
            if (gMovieIs24Bit) {
                gMovieDecoder.newRect[0].x = (gFilmX0 * 3) / 2;
                gMovieDecoder.newRect[1].x = (gFilmX1 * 3) / 2;
            } else {
                gMovieDecoder.newRect[0].x = gFilmX0;
                gMovieDecoder.newRect[1].x = gFilmX1;
            }
            gMovieDecoder.newSlice.w = 0x10;
            gMovieDecoder.newRect[0].w = gMovieDecoder.newRect[0].x + gFilmWidth;
            gMovieDecoder.newRect[1].w = gMovieDecoder.newRect[1].x + gFilmWidth;
        }
        gFilmPlacesNew = 1;
        gFilmPlacesWanted = 0;
        gMovieDecoder.newRect[0].y = gFilmY0;
        gMovieDecoder.newRect[1].y = gFilmY1;
        gMovieDecoder.newRect[0].h = gFilmY0 + gFilmHeight;
        gMovieDecoder.newRect[1].h = gFilmY1 + gFilmHeight;
        gMovieDecoder.newSlice.h = gFilmHeight;
    }
    *header = now;
    return data;
}

/* Stop the movie. */
void filmStop(void) {
    VSync(0);
    vblankCallRemove(gFilmVblankCall);
    VSync(0);
    DecDCToutCallback(0);
    DecDCTReset(0);
    VSync(0);
    if (gFilmOnDevPc == 0) {
        filmDiscStop();
    } else {
        PCclose(gPcFile);
    }
}

/* Stop the movie and free its memory. */
void filmEnd(void) {
    filmStop();
    DrawSync(0);
    VSync(0);
    streamStop();
    memFree(gMovieDecoder.codes[0]);
    memFree(gMovieDecoder.codes[1]);
    memFree(gMovieDecoder.strip[0]);
    memFree(gMovieDecoder.strip[1]);
    memFree(gVlcTable);
    filmMemFree();
    if (gFilmSpeed == 2) {
        memFree(gFilmScrollDots);
    }
    gMovieDecoder.codes[1] = 0;
    gMovieDecoder.codes[0] = 0;
}
