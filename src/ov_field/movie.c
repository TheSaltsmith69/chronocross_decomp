#include "field.h"
#include "ov_field/field_parts.h"

/* Movies. */

/* End the effect that belongs to the movie. */
void movieEffectEnd(void) {
    if (gMovieEffect != 0) {
        timelineEnd(gMovieEffect);
    }
}

/* Start the effect that belongs to the movie, if there is one ("mo1" or "mo2" and a letter). */
void movieEffectStart(void) {
    s32 name = 0x61326F6D;
    Resource *res;

    gMovieEffect = 0;
    if (gDiscNumber == 1) {
        name = 0x61316F6D;
    }
    res = resourceFind(0x10, name + (gMovie.number << 24));
    gMovieEffect = res;
    if (res != 0) {
        gFrames = 4;
        timelineStartNow(resourceData(res), res->name);
    }
}

/* Run the effect again for the picture that comes now. */
void movieEffectAgain(void) {
    void *task = 0;

    if (gMovieEffect != 0) {
        gFrames = 4;
        while ((task = taskFindNext(task, timelineFrame)) != 0) {
            if (((void **)task)[1] == resourceData(gMovieEffect)) {
                timelineFrame(task);
            }
        }
    }
}

/* Wait until everything is drawn and for the next frame. */
void drawAndVblankWait(void) {
    DrawSync(0);
    VSync(0);
}

/* Use the camera of the movie. */
void movieCameraUse(void) {
    FieldMap *map = &gFieldMap;
    s32 h = gMovieDistance;

    map->camera = gMovieCamera;
    map->distance = h;
    SetGeomScreen(h);
    cameraSetLens(map->distance);
}

/* A movie that plays while the field goes on.
 * 0: the next picture and its camera, 3: which part of the VRAM is shown; a line of a picture with 24 bits for each dot is 480 wide there and not 320. */
s32 movieBehindField(s32 mode) {
    s32 mode2, w;
    s32 unused[2]; /* FAKE: unused stack slot */

    if (gMovieRuns == 0) {
        return;
    }
    switch (mode) {
    case 0:
        if (gMovie.mode != 1) {
            return;
        }
        if (gFrames) {
            filmPictureShow();
        }
        movieCameraUse();
        if (gMovie.placeWanted) {
            filmSetPlaces(gMovie.newPlace, 0, 0, 0x140, 0);
            gMovie.placeWanted = 0;
        } else if ((gFilmShows24Bit & 1) && !(gFilmFrame < gMovie.last - 8)) {
            filmSetPlaces(0, 0, 0, 0x140, 0);
        }
        break;
    case 3:
        mode2 = gMovie.mode;
        if (mode2 != 1) {
            return;
        }
        if (gMovieIs24Bit) {
            w = 0x1E0;
        } else {
            w = 0x140;
        }
        gBufferWidth = w;
        if (gMovieNotShownYet == 0) {
            gDrawBuffers[gBufferIndex].disp.isrgb24 = gFilmShows24Bit & 1;
            SetDefDrawEnv(&gDrawBuffers[gBufferIndex].draw, w * gBufferIndex, 0, 0x140, 0xE0);
            gDrawBuffers[gBufferIndex].draw.ofs[0] = gLayerScroll[0] + w * gBufferIndex;
            gDrawBuffers[gBufferIndex].draw.ofs[1] = gLayerScroll[1];
            gDrawBuffers[gBufferIndex].disp.disp.x = (mode2 - gBufferIndex) * w;
        } else {
            gMovieNotShownYet--;
        }
        break;
    }
}

/* Clear a part of the VRAM. */
void vramClear(s32 x, s32 y, s32 w, s32 h) {
    RECT r;

    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
}

/* Move a part of the VRAM. */
void vramMove(s32 x, s32 y, s32 w, s32 h, s32 toX, s32 toY) {
    RECT r;

    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    MoveImage(&r, toX, toY);
    DrawSync(0);
}

/* Copy a part of the VRAM to memory. */
void vramStore(s32 x, s32 y, s32 w, s32 h, void *dst) {
    RECT r;

    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    StoreImage(&r, dst);
    DrawSync(0);
}

/* Copy a part of the VRAM back from memory. */
void vramLoad(s32 x, s32 y, s32 w, s32 h, void *src) {
    RECT r;

    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    LoadImage(&r, src);
    DrawSync(0);
}

/* Tell the CD code which kind of movie comes. */
void movieSetKind(void) {
    if (gMovie.kind == 0) {
        fileSetDirectory(2);
    } else {
        fileSetDirectory(3);
    }
}

/* The next color of a picture with 24 bits for each dot, as 5 bits. */
u32 movieNextColor5(void) {
    s32 n = gBitsRead;
    u32 v, r;

    if (!(n & 3)) {
        gBitWord = *gBitNext++;
    }
    v = gBitWord;
    gBitsRead = n + 1;
    r = v & 0xFF;
    gBitWord = v >> 8;
    if (r != 0) {
        r >>= 3;
    }
    return r;
}

/* Change the last picture of the movie from 24 to 15 bits for each dot, 5 strips of 64 dots. */
void moviePictureTo16(void) {
    RECT r;
    DR_STP stp;
    u32 *film, *dots;
    s32 i, j;

    SetDrawStp(&stp, 0);
    DrawPrim(&stp);
    DrawSync(0);
    film = (u32 *)memAlloc(0xA800, 0, 2);
    dots = (u32 *)memAlloc(0x7000, 0, 2);
    for (i = 0; i < 5; i++) {
        r.x = i * 0x60 + 0x1E0;
        r.y = 0;
        r.w = 0x60;
        r.h = 0xE0;
        StoreImage((void *)&r, film);
        DrawSync(0);
        gBitNext = film;
        gBitDots = dots;
        gBitsRead = 0;
        for (j = 0; j < 0x1C00; j++) {
            u32 v = movieNextColor5();

            v |= movieNextColor5() << 5;
            v |= movieNextColor5() << 10;
            v |= movieNextColor5() << 16;
            v |= movieNextColor5() << 21;
            v |= movieNextColor5() << 26;
            *gBitDots = v;
            gBitDots++;
        }
        r.x = i << 6;
        r.y = 0;
        r.w = 0x40;
        r.h = 0xE0;
        LoadImage((void *)&r, dots);
        DrawSync(0);
    }
    memFree(film);
    memFree(dots);
}

/* Play the movie gMovie. Mode 1: the field goes on behind it (camera and objects), 0: only the movie.
 * flags: 4: gFieldHidden stays 0, 8: the area comes slowly out of the last picture, 0x40: the picture is cleared each frame, 0x200: a button ends it after 8 frames. All buttons of the soft reset together start the game again. */
void movieRun(void) {
    RECT r;
    MATRIX save;
    s32 old, ends, left;

    drawAndVblankWait();
    soundAllFadeOut(0x20);
    ends = 0;
    left = 8;
    gFilmFrame = 0;
    gMovieDistance = gFieldMap.distance;
    save = gFieldMap.camera;
    gMovieCamera = gFieldMap.camera;
    gMovie.unused26 = 0;
    old = gFieldMap.distance;
    movieSetKind();
    gFilmShows24Bit = 1;
    gMovieIs24Bit = 0;
    if (gMovie.ownArea != 0) {
        gMovie.flags |= 8;
    }
    switch (gMovie.mode) {
    case 1:
        gFilmShows24Bit = 0;
        gMovie.place = 0;
        drawAndVblankWait();
        vramStore(0x380, 0, 0x40, 0x100, gVramKept);
        gMovie.x0 = 0;
        gMovie.y0 = 0;
        gMovie.x1 = 0x140;
        gMovie.y1 = 0;
        filmInit();
        movieSetKind();
        gMovieIs24Bit = 1;
        filmStart(gMovie.file + 2, gMovie.first, gMovie.soundOffset, gMovie.last, 1, gMovie.kind, gMovie.place, gMovie.unused26, gMovie.x0, gMovie.y0, gMovie.x1, gMovie.y1, gMovie.volume);
        gMovieRuns = 1;
        gMovieNotShownYet = 1;
        movieEffectStart();
        if (!(gMovie.flags & 0x40)) {
            gField.bits.w |= 0x20;
        } else {
            gField.bits.w &= ~0x20;
        }
        if (!(gMovie.flags & 4)) {
            gFieldHidden = 1;
        } else {
            gFieldHidden = 0;
        }
        gFrames = -1;
        do {
            gLastFrameTime = VSync(-1) - 4;
            fieldFrame();
            if (ends != 0) {
                if (left != 0) {
                    left--;
                } else {
                    gMovie.stop = 1;
                }
            }
            if (((gMovie.flags & 0x200) || gDevMachine) && gJustPressed != 0 && ends == 0) {
                ends = 1;
                streamFade(0x14, 0);
            }
            if (gMovie.stop != 0) {
                if (!(gFilmShows24Bit & 1)) {
                    fieldFrame();
                    break;
                }
                filmSetPlaces(0, 0, 0, 0x140, 0);
            }
        } while (gFilmFrame < gMovie.last - 2);
        drawAndVblankWait();
        filmEnd();
        drawAndVblankWait();
        if (gMovieIs24Bit != 0) {
            r.x = 0;
            r.y = 0;
            r.w = 0x3C0;
            r.h = 0xE0;
        } else {
            r.x = 0;
            r.y = 0;
            r.w = 0x280;
            r.h = 0xE0;
        }
        drawAndVblankWait();
        gBufferIndex = 0;
        screenBufferSwap();
        gBufferWidth = 0x140;
        screenBuffersInit();
        r.x = 0;
        r.y = 0;
        r.w = 0x140;
        r.h = 0xE0;
        MoveImage(&r, 0x140, 0);
        vramLoad(0x380, 0, 0x40, 0x100, gVramKept);
        gMovieRuns = 0;
        gFieldHidden = 0;
        gField.bits.w &= ~0x20;
        soundAllFadeIn(0x20);
        break;
    case 0:
        vramStore(0x380, 0, 0x40, 0x100, gVramKept);
        packetBuffersFree();
        gMovie.x0 = 0x140;
        gMovie.y0 = 0;
        gMovie.x1 = 0;
        gMovie.y1 = 0;
        gMovieIs24Bit = 1;
        gMovie.place = 1;
        filmInit();
        gFrames = -1;
        movieEffectStart();
        filmStart(gMovie.file + 2, gMovie.first, gMovie.soundOffset, gMovie.last, 1, gMovie.kind, gMovie.place, gMovie.unused26, gMovie.x0, gMovie.y0, gMovie.x1, gMovie.y1, gMovie.volume);
        while (1) {
            filmPictureShow();
            if (gFilmSpeed != 2) {
                movieEffectAgain();
            }
            controllersRead();
            fieldButtonsRead();
            DrawSync(0);
            gFilmPictureNew = 1;
            while (gFilmPictureNew != 0) {
            }
            if (ends != 0) {
                if (left == 0) {
                    break;
                }
                left--;
            }
            if (((gMovie.flags & 0x200) || gDevMachine) && gJustPressed != 0 && ends == 0) {
                ends = 1;
                streamFade(0x14, 0);
            }
            if (gFilmFrame >= gMovie.last - 2) {
                break;
            }
            if ((gPadRaw & 0x90F) == 0x90F) {
                soundAllFadeIn(0);
                drawAndVblankWait();
                soundStop(0, 0xFFFFFF);
                filmEnd();
                packetBuffersMake(0x1C000, 0);
                fieldButtonsClear();
                drawAndVblankWait();
                movieEffectEnd();
                softReset();
            }
        }
        drawAndVblankWait();
        filmEnd();
        if (gArea == 8) {
            packetBuffersMake(0x20000, 0);
        } else {
            packetBuffersMake(0x1C000, 0);
        }
        drawAndVblankWait();
        if (!(gMovie.flags & 8)) {
            soundAllFadeIn(0x20);
            r.x = 0;
            r.y = 0;
            r.w = 0x3C0;
            r.h = 0xE0;
            ClearImage(&r, 0, 0, 0);
            drawAndVblankWait();
            screenBuffersInit();
            vramLoad(0x380, 0, 0x40, 0x100, gVramKept);
        } else {
            if (gBufferIndex == 1) {
                r.x = 0;
                r.y = 0;
                r.w = 0x1E0;
                r.h = 0xE0;
                MoveImage2(&r, 0x1E0, 0);
                drawAndVblankWait();
                screenBufferSwap();
                gDrawBuffers[gBufferIndex].disp.isrgb24 = gFilmShows24Bit & 1;
                gDrawBuffers[gBufferIndex].disp.disp.x = ((gBufferIndex + 1) & 1) * 480;
                PutDispEnv(&gDrawBuffer->disp);
            }
            moviePictureTo16();
            drawAndVblankWait();
            screenBufferSwap();
            drawAndVblankWait();
            screenBuffersInit();
            r.x = 0;
            r.y = 0;
            r.w = 0x140;
            r.h = 0xE0;
            MoveImage2(&r, 0x140, 0);
            MoveImage2(&r, 0x280, 0);
            if (gMovie.ownArea != 0) {
                soundAllFadeIn(0);
                drawAndVblankWait();
                soundStop(0, 0xFFFFFF);
                variableSet(8, gArea);
                gAreaChangeWanted = 1;
                gArea = gMovie.area;
                gEntrance = gMovie.entrance;
                variableSet(2, gMovie.entrance);
                while (areaLoadAhead(gArea) != 0) {
                }
                loadingSet(1);
                screenCopyFadeStart(1, 1, 0xA0);
                gScreenLeaveStep = 1;
                gFieldExitEffect = 0;
                partyRestore();
            } else {
                soundAllFadeIn(0x20);
                loadingSet(1);
                screenCopyFadeStart(1, 1, 0x60);
                gScreenLeaveStep = 1;
                fadeOutToBlack(0);
                fadeInFromBlack(0x60);
            }
        }
        break;
    default:
        soundAllFadeIn(0x20);
        break;
    }
    drawAndVblankWait();
    movieEffectEnd();
    fieldButtonsClear();
    fileSetDirectory(5);
    gFieldMap.camera = save;
    gFieldMap.distance = old;
    SetGeomScreen(old);
    cameraSetLens(gFieldMap.distance);
}

/* Forget the sounds that have ended, and let the others become silent in 32 frames. */
void fieldSoundsHush(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (soundIsPlaying(1 << (i + 8)) == 0) {
            gVoiceSounds[i].sound = 0xFF;
            gVoiceSounds[i].volume = 0;
        }
    }
    soundVolumeFade(0, soundGetVoices(), 0x20, 0);
}

/* Start the sounds again that were kept. */
void fieldSoundsRestart(void) {
    s32 i;

    soundStop(0, soundGetVoices());
    for (i = 0; i < 8; i++) {
        if (gVoiceSounds[i].sound != 0xFF) {
            fieldSoundPlay(gVoiceSounds[i].sound, 1 << (i + 8), gVoiceSounds[i].pan, gVoiceSounds[i].volume);
        }
    }
}

/* The sounds that were kept get their volume back in 30 frames. */
void fieldSoundsFadeIn(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (gVoiceSounds[i].sound != 0xFF) {
            soundVolumeFade(0, 1 << (i + 8), 0x1E, gVoiceSounds[i].volume);
        }
    }
}

/* Give all objects their own motions back and free the motion files. */
void objectsMotionFilesFree(void) {
    s32 i;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        if ((gFieldMap.objects[i].state.w >> 12) & 1) {
            actorStartMotion(gFieldMap.objects[i].actor, objectMotionNumber(&gFieldMap.objects[i], gFieldMap.objects[i].standMotion), 0);
            actorUpdateMotion(gFieldMap.objects[i].actor);
            actorClearMoreMotions(gFieldMap.objects[i].actor);
            if (gFieldMap.objects[i].standMotion & 0x80) {
                gFieldMap.objects[i].standMotion = 1;
            }
            gFieldMap.objects[i].motion = gFieldMap.objects[i].standMotion;
            gFieldMap.objects[i].state2.w |= 0x100;
            gFieldMap.objects[i].state.w &= ~0x1000;
            if ((gFieldMap.objects[i].state.w >> 11) & 1) {
                actorStartMotion(gFieldMap.objects[i].actor2, objectMotionNumber(&gFieldMap.objects[i], gFieldMap.objects[i].standMotion), 0);
                actorUpdateMotion(gFieldMap.objects[i].actor2);
                actorClearMoreMotions(gFieldMap.objects[i].actor2);
            }
            memFree(gFieldMap.objects[i].motionFile);
        }
    }
}

/* Save the state of the area before a battle or a menu: variables, bytes of the scripts, layers, trail, state, sounds, objects. */
void fieldStateSave(void) {
    s32 i;

    gStatePointer = gVramKept;
    __builtin_memcpy(gStatePointer, gScriptVars, sizeof(gScriptVars));
    gStatePointer += sizeof(gScriptVars);
    __builtin_memcpy(gStatePointer, gScriptBytes, 0x200);
    gStatePointer += 0x200;
    memcpy(gStatePointer, gFieldMap.layerScroll, gFieldMap.nlayers * 12);
    gStatePointer += gFieldMap.nlayers * 12;
    __builtin_memcpy(gStatePointer, gTrails[0], sizeof(gTrails[0]));
    gStatePointer += sizeof(gTrails[0]);
    __builtin_memcpy(gStatePointer, gTrails[1], sizeof(gTrails[0]));
    gStatePointer += sizeof(gTrails[0]);
    __builtin_memcpy(gStatePointer, &gField, sizeof(FieldState));
    gStatePointer += sizeof(FieldState);
    __builtin_memcpy(gStatePointer, gSoundSources, sizeof(gSoundSources));
    gStatePointer += sizeof(gSoundSources);
    __builtin_memcpy(gStatePointer, &gSoundSourceCount, 4);
    gStatePointer += 4;
    objectsMotionFilesFree();
    for (i = 0; i < gFieldMap.nobjects; i++) {
        s32 offset = i * sizeof(FieldObject);
        FieldObject *src = (FieldObject *)(offset + (s32)gFieldMap.objects);

        __builtin_memcpy(gStatePointer, src, sizeof(FieldObject));
        gStatePointer += sizeof(FieldObject);
    }
    gFieldStateSaved = 1;
}

/* Run a script of the area at once and to its end, with the leader as the object; the leader stays as it was. */
void scriptRunAtOnce(s32 script) {
    FieldObject save;
    FieldObject *leader = gMapObjects;
    MotionFile *file = leader->motionFile;
    Actor *actor = leader->actor;
    Actor *actor2 = leader->actor2;
    s32 hasFile = leader->state.bit.hasMotionFile;

    save = *leader;
    gScriptStops = 0;
    gScriptObjectIndex = 0;
    gAreaIsSetUp = 1;
    gScriptObject = gFieldMap.objects;
    gScriptObject->pc = scriptGetEntry(0, script);
    scriptRunCommands(0xFFFF);
    gAreaIsSetUp = 0;
    *gFieldMap.objects = save;
    gFieldMap.objects->actor = actor;
    gFieldMap.objects->actor2 = actor2;
    gFieldMap.objects->state.bit.hasMotionFile = hasFile;
    gFieldMap.objects->motionFile = file;
}

/* The opposite of fieldStateSave. The last 24 variables come from the saved game, so that a battle can change them. */
void fieldStateRestore(void) {
    s32 i, j;

    if (gFieldStateSaved) {
        gStatePointer = gVramKept;
        __builtin_memcpy(gScriptVars, gStatePointer, sizeof(gScriptVars));
        gStatePointer += sizeof(gScriptVars);
        for (i = 0; i < 24; i++) {
            gScriptVars[i + 0x1E8] = gSave.story[i + 0x1E8];
        }
        __builtin_memcpy(gScriptBytes, gStatePointer, 0x200);
        gStatePointer += 0x200;
        memcpy(gFieldMap.layerScroll, gStatePointer, gFieldMap.nlayers * 12);
        gStatePointer += gFieldMap.nlayers * 12;
        __builtin_memcpy(gTrails[0], gStatePointer, sizeof(gTrails[0]));
        gStatePointer += sizeof(gTrails[0]);
        __builtin_memcpy(gTrails[1], gStatePointer, sizeof(gTrails[0]));
        gStatePointer += sizeof(gTrails[0]);
        __builtin_memcpy(&gField, gStatePointer, sizeof(FieldState));
        gStatePointer += sizeof(FieldState);
        __builtin_memcpy(gSoundSources, gStatePointer, sizeof(gSoundSources));
        gStatePointer += sizeof(gSoundSources);
        __builtin_memcpy(&gSoundSourceCount, gStatePointer, 4);
        gStatePointer += 4;
        for (i = 0; i < gSoundSourceCount; i++) {
            gSoundSources[i].started = 0;
        }
        for (i = 0; i < gFieldMap.nobjects; i++) {
            s32 offset = i * sizeof(FieldObject);
            FieldObject *object = (FieldObject *)(offset + (s32)gFieldMap.objects);
            u32 hasFile = object->state.bit.hasMotionFile;
            MotionFile *file = object->motionFile;
            Actor *actor = object->actor;
            Actor *actor2 = object->actor2;

            __builtin_memcpy(object, gStatePointer, sizeof(FieldObject));
            gFieldMap.objects[i].actor = actor;
            gFieldMap.objects[i].actor2 = actor2;
            gFieldMap.objects[i].state.bit.hasMotionFile = hasFile;
            gStatePointer += sizeof(FieldObject);
            gFieldMap.objects[i].motionFile = file;
        }
        for (i = 0; i < gFieldMap.nobjects; i++) {
            if (!(gFieldMap.objects[i].flags & 0x4000)) {
                gFieldMap.objects[i].state2.w |= 0x100;
                if (gFieldMap.objects[i].actor->scripts == 0) {
                    actorStartMotion(gFieldMap.objects[i].actor, objectMotionNumber(&gFieldMap.objects[i], gFieldMap.objects[i].motion), 0);
                    if (gFieldMap.objects[i].state.bit.split) {
                        actorStartMotion(gFieldMap.objects[i].actor2, objectMotionNumber(&gFieldMap.objects[i], gFieldMap.objects[i].motion), 0);
                    }
                } else {
                    scriptStart(gFieldMap.objects[i].actor, objectMotionNumber(&gFieldMap.objects[i], gFieldMap.objects[i].motion), 0);
                    if (gFieldMap.objects[i].state.bit.split) {
                        scriptStart(gFieldMap.objects[i].actor2, objectMotionNumber(&gFieldMap.objects[i], gFieldMap.objects[i].motion), 0);
                    }
                }
            }
        }
        gFieldFadedOut = 1;
        variableSet(0x32, gBattleResult);
        gFieldStateSaved = 0;
        fieldSoundsRestart();
        scriptRunAtOnce(2);
        gSongNumber = gSongBefore;
        if (gSongBefore == -1) {
            gSongNumber = 0xFF;
        } else {
            gSongFadesIn = 1;
        }
        gSongInPieces = 1;
        if (!(gBattleFlags & 0x20)) {
            songChangeVolume(gSongNumber, 0, 0, gSongPlaceBefore);
        }
        while (songChangeStep(1)) {
            drawAndVblankWait();
        }
        for (i = 0; i < gFieldMap.nruns; i++) {
            u8 r = gField.colors[gFieldMap.runLayer[i]].r;
            u8 g = gField.colors[gFieldMap.runLayer[i]].g;
            u8 b = gField.colors[gFieldMap.runLayer[i]].b;

            for (j = gFieldMap.runStart[i]; j < gFieldMap.runStart[i + 1]; j++) {
                gFieldMap.tiles[j].p[0].sprite.r0 = r;
                gFieldMap.tiles[j].p[0].sprite.g0 = g;
                gFieldMap.tiles[j].p[0].sprite.b0 = b;
                gFieldMap.tiles[j].p[1].sprite.r0 = r;
                gFieldMap.tiles[j].p[1].sprite.g0 = g;
                gFieldMap.tiles[j].p[1].sprite.b0 = b;
            }
        }
        gButtonsOffFrames = 0;
    }
}
