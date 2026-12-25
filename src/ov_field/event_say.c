#include "field.h"
#include "ov_field/field_parts.h"

/* Commands of the field scripts: talking. */

/* Command E2: Wait until the window is closed; variable 4 is the line that was chosen. The window closes if the object goes off the screen. */
void evSayWait(void) {
    s32 window;

    if (objectHasWindow(gScriptObjectIndex) == -1) {
        gCommandsLeft += 0x20;
        variableSet(4, gScriptObject->answer);
        gScriptWaits = 1;
        gScriptObject->pc += 1;
        return;
    }
    if (gScriptObject->flags & 0x8000) {
        window = windowOfObject2(gScriptObjectIndex);
        if (window != -1) {
            if (!(gWindows[window]->state.b[3] & 1)) {
                FieldObject *object;

                window = windowOfObject(gScriptObjectIndex);
                if (window != -1) {
                    DrawSync(0);
                    fieldWindowClose(window);
                }
                object = gScriptObject;
                object->scripts[object->slot].priority = 0xF;
                gScriptWaits = 1;
                object->scripts[object->slot].entry = 0xFF;
            }
        }
    }
    gScriptWaits = 1;
}

/* Command E1: The player can choose a line in the window: the first, the last one. */
void evSayChoice(void) {
    if (objectHasWindow(gScriptObjectIndex) == 0) {
        s32 window = windowOfObject(gScriptObjectIndex);

        gWindows[window]->state.bit.noChoice = 0;
        gWindows[window]->state.bit.choice = gWindows[window]->firstChoice = gScriptCode[gScriptObject->pc + 1] >> 4;
        gWindows[window]->lastChoice = gScriptCode[gScriptObject->pc + 1] & 0xF;
        gWindows[window]->state.bit.asks = 1;
        gChoiceFirst = gScriptCode[gScriptObject->pc + 1] >> 4;
        gChoiceLast = gScriptCode[gScriptObject->pc + 1] & 0xF;
    }
    gScriptObject->pc += 2;
    gScriptWaits = 1;
}

/* Command E4: An object says something: object, text, flags, 4 bytes more. */
void evObjectSayLong(void) {
    s32 object = scriptArgObject(1);

    if (object != 0xFF) {
        gScriptObject->pc += 1;
        if (objectSay(object, 1) == -1) {
            gScriptObject->pc -= 1;
        }
        gScriptWaits = 1;
    } else {
        gScriptObject->pc += 8;
    }
}

/* Command E3: An object says something: object, text, flags, 2 bytes more. */
void evObjectSay(void) {
    s32 object = scriptArgObject(1);

    if (object != 0xFF) {
        gScriptObject->pc += 1;
        if (objectSay(object, 1) == -1) {
            gScriptObject->pc -= 1;
        }
        gScriptWaits = 1;
    } else {
        gScriptObject->pc += 6;
    }
}

/* Command E0: The object says something: text, flags. */
void evSay(void) {
    objectSay(gScriptObjectIndex, 0);
}

/* No faces are loaded. */
void facesClear(void) {
    s32 i;
    s16 v = -1;

    gFaceLoading = 0;
    gFaceSlotNext = 0;
    gFaceWanted = -1;
    for (i = 3; i >= 0; i--) {
        gFacesLoaded[i] = v;
    }
}

/* Which face an object has in a window. Pip (43) changes its face with its form; two flags change those of Serge and Kid. */
s32 faceNumber(s32 object, s32 side) {
    u16 t;
    u8 face;

    face = gFaceOfModel[0][gMapObjects[object].speaker * 2 + side];
    if (face == 0x2B && (u32)(gSave.chars[0x2B].portrait - 0x2B) < 6) {
        t = gSave.chars[0x2B].portrait;
        face = t;
    }
    if (((gFieldBits >> 18) & 1) && face == 1) {
        face = 0x5B;
    }
    if (face == 0 && !((gFieldBits >> 17) & 1) && gSave.chars[0].portrait == 0x31) {
        face = 0x31;
    }
    return face;
}

/* Find the face of an object in the VRAM; there are 4 places. If it is not there, start to load it (-1: wait). `place` is -1 if it has no face. */
s32 faceFind(s32 *place, s32 object, s32 side) {
    s32 unused[2]; /* FAKE: unused stack slot */
    s32 face, i;
    u16 *facePicture;

    if (gMapObjects[object].speaker == -1) {
        *place = -1;
        return 0;
    }
    if (busyButFace() == -1) {
        return -1;
    }
    face = faceNumber(object, side);
    if (gFaceLoading != 0) {
        if (gFaceWanted != face) {
            return -1;
        }
        if (filesWait(1) != 0) {
            return -1;
        }
        filesWait(0);
        imageClutLoad(gFacePicture, ((gFaceSlotNext & 1) << 5) | 0x300, (gFaceSlotNext >> 1) << 6, 0, gFaceSlotNext + 0xF3);
        vramStore(0, gFaceSlotNext + 0xF3, 0x100, 1, gFacePicture);
        clutSetStp((u32 *)gFacePicture, 0x100);
        vramLoad(0, gFaceSlotNext + 0xF3, 0x100, 1, gFacePicture);
        facePicture = gFacePicture;
        for (i = 0; i < 0x100; i++) {
            if (facePicture[i] & 0x7FFF) {
                facePicture[i] = 0xFFFF;
            }
        }
        vramLoad(0, gFaceSlotNext + 0xF7, 0x100, 1, gFacePicture);
        memFree(gFacePicture);
        gFacesLoaded[gFaceSlotNext] = gFaceWanted;
        gFaceLoading = 0;
        gFaceWanted = -1;
        gFaceSlotNext = (gFaceSlotNext + 1) & 3;
    }
    for (i = 0; i < 4; i++) {
        if (face == gFacesLoaded[i]) {
            *place = i;
            return 0;
        }
    }
    if (gFaceWanted == -1) {
        gFaceWanted = face;
        fileSetDirectory(5);
        gFacePicture = (u16 *)memAlloc(fileSize(gFaceWanted + 0x736), 0, 2);
        fileLoad(gFaceWanted + 0x736, gFacePicture, 0);
        gFaceLoading = 1;
    }
    return -1;
}

/* An object says something. -1: not possible yet.
 * Flags: 1: the window does not open from where the object is, 2: a big one in the middle (4: at the bottom),
 * bits 2 and 3: 0: above or below the object as there is room, 1: below, 2: above, 3: in the middle,
 * 0x40: without the face, 0x800, 0x1000: the face for left, for right, 0x400: stays when the object is off the screen. */
s32 objectSay(s32 object, s32 unused) {
    s32 place, x, y, leaderX, leaderY, windowX, windowY, t, text, face, under, angle, flags, side, window, columns, rows, width;

    face = 0;
    under = 0;
    if (busyButFace() == -1 || gScreenLeaveStep != -1 || gBattleWanted != 0) {
        return -1;
    }
    gFaceWaits = 1;
    angle = (gMapObjects[object].angle + gField.speakerTurn + gMapObjects[object].rot.vy) & 0xFFF;
    if (((u8 *)gScriptObject->pc + (s32)gScriptCode)[3] == 0) {
        flags = gScriptObject->windowFlags;
    } else {
        flags = ((u8 *)gScriptObject->pc + (s32)gScriptCode)[3] | (gScriptObject->windowFlags & 0xFF00);
    }
    {
        u32 k = angle - 0x401;

        side = k < 0x800;
    }
    if (flags & 0x1000) {
        side = 0;
    }
    if (flags & 0x800) {
        side = 1;
    }
    if (faceFind(&place, object, side) == -1) {
        return -1;
    }
    gFaceWaits = 0;
    if (objectHasWindow(gScriptObjectIndex) != -1) {
        return -1;
    }
    window = windowFindFree();
    if (window != -1) {
        text = scriptArgU16(1);
        columns = textColumns(text);
        rows = ((s32 (*)(s32))textRows)(text);
        width = textWidth(text, gFieldMap.objects[object].speaker, window);
        if ((gFieldMap.objects[object].angle & 0xFFF) < 0x800) {
            gFieldMap.objects[object].state.w |= 0x10;
        } else {
            gFieldMap.objects[object].state.w &= ~0x10;
        }
        if (((u8 *)gScriptObject->pc + (s32)gScriptCode)[3] == 0) {
            flags = gScriptObject->windowFlags;
        } else {
            flags = ((u8 *)gScriptObject->pc + (s32)gScriptCode)[3] | (gScriptObject->windowFlags & 0xFF00);
        }
        if (flags & 2) {
            columns = 0x14;
            rows = 4;
            width = 0xF0;
        }
        if (gScriptObject->windowColumns != 0) {
            columns = gScriptObject->windowColumns;
            width = columns * 12;
        }
        if (gScriptObject->windowRows != 0) {
            rows = gScriptObject->windowRows;
        }
        if (!(flags & 0x40) && place != -1) {
            face = 1;
            rows = 4;
            if (!(flags & 2)) {
                width += 0x40;
            }
        }
        objectToScreen(object, &x, &y, -(gFieldMap.objects[object].height / 2));
        objectToScreen(gField.leader, &leaderX, &leaderY, 0);
        angle = (gFieldMap.objects[object].angle + gField.speakerTurn + gFieldMap.objects[object].rot.vy) & 0xFFF;
        {
            u32 k = angle - 0x401;

            side = k < 0x800;
        }
        x += gLayerScroll[0] - width / 2;
        y += gLayerScroll[1] - (rows * 13) / 2;
        switch ((flags >> 2) & 3) {
        case 0:
            if (!(gFieldMap.objects[object].state.bit.looksDown)) {
                switch (windowNewestPlace()) {
                case -1:
                case 0:
                    break;
                case 1:
                    goto above;
                default:
                    break;
                }
            } else {
                switch (windowNewestPlace()) {
                case 0:
                    break;
                case -1:
                case 1:
                    goto above;
                default:
                    break;
                }
            }
        case 1:
            objectToScreen(object, &windowX, &windowY, 0);
            under = 1;
            t = windowY + 8;
            windowY = t + gLayerScroll[1];
            break;
        case 2:
        above:
            objectToScreen(object, &windowX, &windowY, -gMapObjects[object].height);
            windowY += -8 + (gLayerScroll[1] - rows * 13);
            break;
        case 3:
            x = 0xA0 - width / 2;
            windowY = 0x6C - (rows * 13) / 2;
            break;
        }
        windowX = x;
        if (gScriptObject->windowX != 0) {
            windowX = gScriptObject->windowX - width / 2;
        }
        if (gScriptObject->windowY != 0) {
            windowY = gScriptObject->windowY - (rows * 13) / 2;
        }
        if (flags & 2) {
            windowX = 0xA0 - width / 2;
            if (!((flags >> 2) & 1)) {
                windowY = 0x41 - (rows * 13) / 2;
            } else {
                windowY = 0xB7 - (rows * 13) / 2;
            }
        }
        if (flags & 1) {
            x = windowX;
            y = windowY;
        }
        if (windowY < 0x14) {
            windowY = 0x14;
        }
        if (windowY > 0xC4 - rows * 13) {
            windowY = 0xC4 - rows * 13;
        }
        if (windowX < 0x20) {
            windowX = 0x20;
        }
        if (windowX > 0x120 - width) {
            windowX = 0x120 - width;
        }
        ((void (*)())fieldWindowOpen)(window, text, windowX, windowY, columns, rows, 0x280, gWindowLetterPlaces[window], flags, object, width, x, y, place, face, under, side); /* FAKE: the parameters were not known to be s16 */
        gScriptObject->pc += 4;
        return 0;
    }
    return -1;
}
