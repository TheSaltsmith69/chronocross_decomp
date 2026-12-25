#include "field.h"
#include "ov_field/field_parts.h"

/* Commands of the field scripts: what is busy, changing the area, zones, buttons, distances, scrolling, bits. */

#define CORNER(p) (((p).z << 16) + (p).x)

/* Is something going on? Each of these returns -1 (yes) or 0. This one: the menu, opened by a script. */
s32 busyMenu(void) {
    if (gMenuWanted == 1) {
        return -1;
    }
    return 0;
}

/* ... the menu to save after the end */
s32 busySaveAtEnd(void) {
    if (gSaveAtEndWanted == 1) {
        return -1;
    }
    return 0;
}

/* ... the menu, opened by the player */
s32 busyMenuByPlayer(void) {
    if (gMenuByPlayerWanted == 1) {
        return -1;
    }
    return 0;
}

/* ... the screen for a name */
s32 busyNameEntry(void) {
    if (gNameEntryWanted == 1) {
        return -1;
    }
    return 0;
}

/* ... the element shop */
s32 busyElementShop(void) {
    if (gElementShopWanted == 1) {
        return -1;
    }
    return 0;
}

/* ... the trader */
s32 busyTrader(void) {
    if (gTraderWanted == 1) {
        return -1;
    }
    return 0;
}

/* ... the smith */
s32 busySmith(void) {
    if (gSmithWanted == 1) {
        return -1;
    }
    return 0;
}

/* ... the start screen, the choice of a game for New Game+ */
s32 busyStartScreen(void) {
    if (gStartScreenWanted == 1) {
        return -1;
    }
    if (gNewGamePlusWanted == 1) {
        return -1;
    }
    return 0;
}

/* ... a character's model is being loaded */
s32 busyPartyModel(void) {
    if (gPartyModelLoading != 0) {
        return -1;
    }
    return 0;
}

/* ... a song is being loaded */
s32 busySong(void) {
    if (gSongChangeStep != -1) {
        return -1;
    }
    return 0;
}

/* ... the area changes */
s32 busyAreaChange(void) {
    if (gAreaChangeWanted == 1) {
        return -1;
    }
    return 0;
}

/* ... a movie */
s32 busyMovie(void) {
    if (gMovieWanted == 1) {
        return -1;
    }
    return 0;
}

/* ... a face for a window is being loaded */
s32 busyFace(void) {
    if (gFaceLoading != 0) {
        return -1;
    }
    return 0;
}

/* ... motions are being loaded */
s32 busyMotions(void) {
    if (gMotionsLoading != 0) {
        return -1;
    }
    return 0;
}

/* ... a battle begins */
s32 busyBattle(void) {
    if (gBattleStarts != 0) {
        return -1;
    }
    return 0;
}

/* ... another picture for the windows is being loaded */
s32 busyWindowPicture(void) {
    if (gWindowPictureLoading != 0) {
        return -1;
    }
    return 0;
}

/* ... the choice of the party */
s32 busyPartyScreen(void) {
    if (gPartyScreenWanted != 0) {
        return -1;
    }
    return 0;
}

/* ... the choice of three monsters */
s32 busyMonsterScreen(void) {
    if (gMonsterMenuWanted != 0) {
        return -1;
    }
    return 0;
}

/* ... sounds are being loaded */
s32 busySounds(void) {
    if (gSoundsLoading != 0) {
        return -1;
    }
    return 0;
}

/* Tell the scripts in variable 0x4E what is busy, one bit each. */
void busyTellScripts(void) {
    s16 busyBits = busyAreaChange() == -1;

    if (busySong() == -1) {
        busyBits |= 2;
    }
    if (busyPartyModel() == -1) {
        busyBits |= 4;
    }
    if (busyBattle() == -1) {
        busyBits |= 8;
    }
    if (busyFace() == -1) {
        busyBits |= 0x10;
    }
    if (busyMotions() == -1) {
        busyBits |= 0x20;
    }
    variableSet(0x4E, busyBits);
}

/* Any of them but the song and the face? */
s32 busyButSongOrFace(void) {
    if (gAreaIsSetUp != 0) {
        filesWait(0);
    }
    if (busyAreaChange() == -1) {
        return -1;
    }
    if (busyPartyModel() == -1) {
        return -1;
    }
    if (busyBattle() == -1) {
        return -1;
    }
    if (busyPartyScreen() == -1) {
        return -1;
    }
    if (busyWindowPicture() == -1) {
        return -1;
    }
    if (busyMonsterScreen() == -1) {
        return -1;
    }
    if (busySounds() == -1) {
        return -1;
    }
    if (busyTrader() == -1) {
        return -1;
    }
    if (busySmith() == -1) {
        return -1;
    }
    if (busyMenuByPlayer() == -1) {
        return -1;
    }
    if (busyMenu() == -1) {
        return -1;
    }
    if (busySaveAtEnd() == -1) {
        return -1;
    }
    if (busyNameEntry() == -1) {
        return -1;
    }
    if (busyElementShop() == -1) {
        return -1;
    }
    if (busyStartScreen() == -1) {
        return -1;
    }
    if (busyMovie() == -1) {
        return -1;
    }
    if (busyMotions() == -1) {
        return -1;
    }
    return 0;
}

/* ... but the face? */
s32 busyButFace(void) {
    if (busyButSongOrFace() == -1) {
        return -1;
    }
    if (busySong() == -1) {
        return -1;
    }
    return 0;
}

/* ... any of them at all? */
s32 busyAny(void) {
    if (busyButFace() == -1) {
        return -1;
    }
    if (busyFace() == -1) {
        return -1;
    }
    return 0;
}

/* Command DC: Where to go after a movie: area, entrance. */
void evAreaAfterMovie(void) {
    gMovie.area = scriptArg(1);
    gMovie.entrance = scriptArg(3);
    gMovie.ownArea = 1;
    gScriptObject->pc += 5;
}

/* Command 5A: Go to another area, as soon as nothing is busy: area, entrance. Variable 8 becomes the area left. */
void evAreaChange(void) {
    FieldObject *object;
    s32 v;

    gScriptObject->state.w |= 1;
    gField.bits.w |= 2;
    if (busyAny() == -1) {
        gScriptWaits = 1;
        return;
    }
    variableSet(8, gArea);
    gAreaChangeWanted = 1;
    gArea = scriptArg(1);
    v = scriptArg(3);
    object = gScriptObject;
    {
        s32 pc = object->pc;

        gEntrance = v;
        object->pc = pc + 5;
    }
}

/* Command 59: Run 64 more commands in this frame. */
void evMoreCommands(void) {
    gCommandsLeft += 0x40;
    gScriptObject->pc++;
}

/* 0: the point is inside the four corners, -1: it is not. */
s32 pointInCorners(s32 corner0, s32 corner1, s32 corner2, s32 corner3, s32 point) {
    if (NormalClip(corner0, corner1, point) < 0) {
        return -1;
    }
    if (NormalClip(corner1, corner2, point) < 0) {
        return -1;
    }
    if (NormalClip(corner2, corner3, point) < 0) {
        return -1;
    }
    if (NormalClip(corner3, corner0, point) >= 0) {
        return 0;
    }
    return -1;
}

/* Command 57: If the leader is in the zone, call a part of the script; up to four calls deep. */
void evZoneCall(void) {
    s32 k = gScriptCode[gScriptObject->pc + 1];

    if (pointInCorners(CORNER(gZones[k].v[0]), CORNER(gZones[k].v[1]), CORNER(gZones[k].v[2]), CORNER(gZones[k].v[3]), (gMapObjects[gField.leader].z.h.hi << 16) + gMapObjects[gField.leader].x.h.hi) == 0 && gScriptObject->ncalls != 4) {
        gLeaderZone = k;
        gScriptObject->calls[gScriptObject->ncalls] = gScriptObject->pc + 4;
        gScriptObject->pc = scriptArgU16(2);
        gScriptObject->ncalls++;
    } else {
        gScriptObject->pc += 4;
        gCommandsLeft++;
    }
}

/* Command 58: ... and the height of the zone is between feet and head. */
void evZoneHeightCall(void) {
    u8 *pc = (u8 *)(gScriptObject->pc + (s32)gScriptCode);
    FieldObject *objects = gMapObjects;
    FieldObject *leader = (FieldObject *)(gField.leader * sizeof(FieldObject) + (u32)objects); /* FAKE: &gMapObjects[gField.leader] */

    if (leader->y.h.hi > gZones[pc[1]].v[0].y && leader->y.h.hi - leader->height < gZones[pc[1]].v[0].y) {
        evZoneCall();
    } else {
        gScriptObject->pc += 4;
        gCommandsLeft++;
    }
}

/* Command 55: If the leader is in the zone. */
void evIfInZone(void) {
    s32 k = gScriptCode[gScriptObject->pc + 1];

    if (pointInCorners(CORNER(gZones[k].v[0]), CORNER(gZones[k].v[1]), CORNER(gZones[k].v[2]), CORNER(gZones[k].v[3]), (gMapObjects[gField.leader].z.h.hi << 16) + gMapObjects[gField.leader].x.h.hi) == 0) {
        gLeaderZone = k;
        gScriptObject->pc += 4;
        return;
    }
    gScriptObject->pc = scriptArgU16(2);
    gCommandsLeft++;
}

/* Command 56: ... and the height of the zone is between feet and head. */
void evIfInZoneHeight(void) {
    s32 k = gScriptCode[gScriptObject->pc + 1];

    if (gMapObjects[gField.leader].y.h.hi > gZones[k].v[0].y && gMapObjects[gField.leader].y.h.hi - gMapObjects[gField.leader].height < gZones[k].v[0].y) {
        evIfInZone();
    } else {
        gScriptObject->pc = scriptArgU16(2);
        gCommandsLeft++;
    }
}

/* Command 54: Forget the buttons that were pressed so far. */
void evButtonsForget(void) {
    gButtonsSince = 0;
    gScriptObject->pc++;
}

/* If one of these buttons is among the pressed ones. */
void scriptIfAnyButton(s32 buttons) {
    if ((u16)(scriptArgU16(1) & buttons) != 0) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc = scriptArgU16(3);
    }
}

/* If exactly these buttons are pressed. */
void scriptIfButtons(s32 buttons) {
    if (scriptArgU16(1) == (u16)buttons) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc = scriptArgU16(3);
    }
}

/* Command 53: If exactly these buttons were held since command 54. */
void evIfButtonsSince(void) {
    scriptIfButtons(gButtonsSince);
}

/* Command 52: ... are held now. */
void evIfButtonsNow(void) {
    scriptIfButtons(gHeld);
}

/* Command 51: If one of these buttons was held since command 54. */
void evIfAnyButtonSince(void) {
    scriptIfAnyButton(gButtonsSince);
}

/* Command 50: ... is held now. */
void evIfAnyButtonNow(void) {
    scriptIfAnyButton(gHeld);
}

/* Command 4F: variable = distance of two objects */
void evVarObjectDistance(void) {
    s32 i = scriptArgObject(3);
    s32 j = scriptArgObject(4);
    s32 x0 = gMapObjects[i].x.h.hi;
    s32 z0 = gMapObjects[i].z.h.hi;
    s32 y0 = gMapObjects[i].y.h.hi;
    s32 x1 = gMapObjects[j].x.h.hi;
    s32 z1 = gMapObjects[j].z.h.hi;
    s32 y1 = gMapObjects[j].y.h.hi;
    s32 v = scriptArgU16(1) & 0xFFFF;

    variableSet(v, length3(x1 - x0, y1 - y0, z1 - z0));
    gScriptObject->pc += 5;
}

/* Command 4E: ... without the height */
void evVarObjectDistance2D(void) {
    s32 first = scriptArgObject(3);
    s32 second = scriptArgObject(4);
    s32 firstX = gMapObjects[first].x.h.hi;
    s32 firstZ = gMapObjects[first].z.h.hi;
    s32 secondX = gMapObjects[second].x.h.hi;
    s32 secondZ = gMapObjects[second].z.h.hi;
    s32 v = scriptArgU16(1) & 0xFFFF;

    variableSet(v, length2(secondX - firstX, secondZ - firstZ));
    gScriptObject->pc += 5;
}

/* Command 4D: variable = distance of two points */
void evVarPointDistance(void) {
    s32 x1 = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 0xF], 0x40);
    s32 y1 = scriptArgFlag(5, gScriptCode[gScriptObject->pc + 0xF], 0x20);
    s32 z1 = scriptArgFlag(7, gScriptCode[gScriptObject->pc + 0xF], 0x10);
    s32 x2 = scriptArgFlag(9, gScriptCode[gScriptObject->pc + 0xF], 8);
    s32 y2 = scriptArgFlag(0xB, gScriptCode[gScriptObject->pc + 0xF], 4);
    s32 z2 = scriptArgFlag(0xD, gScriptCode[gScriptObject->pc + 0xF], 2);
    s32 var = (u16)scriptArgU16(1);

    variableSet(var, length3(x2 - x1, z2 - z1, y2 - y1));
    gScriptObject->pc += 0x10;
}

/* Command 4C: ... without the height */
void evVarPointDistance2D(void) {
    s32 x1 = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 0xB], 0x40);
    s32 z1 = scriptArgFlag(5, gScriptCode[gScriptObject->pc + 0xB], 0x20);
    s32 x2 = scriptArgFlag(7, gScriptCode[gScriptObject->pc + 0xB], 0x10);
    s32 z2 = scriptArgFlag(9, gScriptCode[gScriptObject->pc + 0xB], 0x8);
    s32 v = scriptArgU16(1) & 0xFFFF;

    variableSet(v, length2(x2 - x1, z2 - z1));
    gScriptObject->pc += 0xC;
}

/* Command 5D: Move the picture to x, y in some frames. 0: at once, 0x7FFF: one dot per frame. */
void evScrollTo(void) {
    s32 toX, toY, n, x0, y0;

    gField.bits.w |= 1;
    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        toX = scriptArgFlag(2, gScriptCode[gScriptObject->pc + 8], 0x80) << 16;
        toY = scriptArgFlag(4, gScriptCode[gScriptObject->pc + 8], 0x40) << 16;
        n = scriptArgFlag(6, gScriptCode[gScriptObject->pc + 8], 0x20);
        gField.scrollLeft = n;
        if (n == 0) {
            gField.scrollX.w = toX;
            gField.scrollY.w = toY;
            gScriptObject->pc += 11;
        } else {
            x0 = gLayerScroll[0] << 16;
            y0 = gLayerScroll[1] << 16;
            gField.scrollX.w = x0;
            gField.scrollY.w = y0;
            if (n == 0x7FFF) {
                n = length2((toX - x0) >> 16, (toY - y0) >> 16);
            }
            gField.scrollLeft = n;
            gField.scrollStepX = (toX - x0) / n + 1;
            gField.scrollStepY = (toY - y0) / n + 1;
            gScriptObject->pc += 9;
        }
    } else if (gField.scrollLeft < 0) {
        gField.scrollX.w = scriptArgFlag(-7, gScriptCode[gScriptObject->pc - 1], 0x80) << 16;
        gField.scrollY.w = scriptArgFlag(-5, gScriptCode[gScriptObject->pc - 1], 0x40) << 16;
        gField.scrollStepY = 0;
        gField.scrollStepX = 0;
        gScriptObject->pc += 2;
    } else {
        gField.scrollX.w += gField.scrollStepX;
        gField.scrollY.w += gField.scrollStepY;
    }
    gField.scrollLeft--;
    gScriptWaits = 1;
}

/* Command 60: The picture follows the leader. */
void evScrollFollowLeader(void) {
    gField.followed = 0xFF;
    gScriptObject->pc++;
}

/* Command 5F: The picture follows an object. */
void evScrollFollowObject(void) {
    gField.followed = scriptArgObject(1);
    gScriptObject->pc += 2;
}

/* Command 69: If variable 0 < n (0x69 to 0x6D work with variable 0). */
void evIfVar0Less(void) {
    s32 v = scriptArg(1);

    if (variableGet(0) < v) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc = scriptArgU16(3);
    }
}

/* Command CD: If variable 0 <= n. */
void evIfVar0LessEqual(void) {
    s32 v = scriptArg(1);

    if (v >= variableGet(0)) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc = scriptArgU16(3);
    }
}

/* Command 6A: If variable 0 > n. */
void evIfVar0Greater(void) {
    s32 v = scriptArg(1);

    if (v < variableGet(0)) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc = scriptArgU16(3);
    }
}

/* Command CE: If variable 0 >= n. */
void evIfVar0GreaterEqual(void) {
    s32 v = scriptArg(1);

    if (variableGet(0) >= v) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc = scriptArgU16(3);
    }
}

/* Command 6B: If variable 0 == n. */
void evIfVar0Equal(void) {
    s32 v = scriptArg(1);

    if (variableGet(0) == v) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc = scriptArgU16(3);
    }
}

/* Command 6C: variable 0 = n; and 32 more commands in this frame. */
void evVar0Set(void) {
    gCommandsLeft += 0x20;
    variableSet(0, scriptArg(1));
    gScriptObject->pc += 3;
}

/* Command 6D: variable = variable 0 */
void evVar0Get(void) {
    s32 v = scriptArgU16(1) & 0xFFFF;

    variableSet(v, variableGet(0));
    gScriptObject->pc += 3;
}

/* Command 6E: Exchange two variables. */
void evVarSwap(void) {
    s32 oldValue = variableGet(scriptArgU16(1));
    s32 b = variableGet(scriptArgU16(3));

    variableSet(scriptArgU16(3), oldValue);
    variableSet(scriptArgU16(1), b);
    gScriptObject->pc += 5;
}

/* Command 6F: variable = byte of a table in the script */
void evVarTableByte(void) {
    u16 v = scriptArgU16(1) + scriptArg(5);

    variableSet(scriptArgU16(3), gScriptCode[v]);
    gScriptObject->pc += 7;
}

/* Command 70: variable = two bytes of a table in the script (0: without sign) */
void evVarTableShort(void) {
    u16 off = scriptArgU16(1) + scriptArg(5);

    if (gScriptCode[gScriptObject->pc + 7] == 0) {
        variableSet(scriptArgU16(3), gScriptCode[off] | (gScriptCode[off + 1] << 8));
    } else {
        variableSet(scriptArgU16(3), (s16)(gScriptCode[off] + (gScriptCode[off + 1] << 8)));
    }
    gScriptObject->pc += 8;
}

/* Command 71: Set a bit: number of the variable * 16 + bit. */
void evFlagBitSet(void) {
    u32 v = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 3], 0x80);
    u32 idx = v >> 4;
    s32 bit = 1 << (v & 0xF);

    variableSet(idx, variableGet(idx) | bit);
    gScriptObject->pc += 4;
}

/* Command 72: Clear it. */
void evFlagBitClear(void) {
    u32 v = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 3], 0x80);
    u32 idx = v >> 4;
    s32 bit = 1 << (v & 0xF);

    variableSet(idx, variableGet(idx) & ~bit);
    gScriptObject->pc += 4;
}

/* Command 73: If it is set. */
void evIfFlagBit(void) {
    u32 v = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 3], 0x80);
    s32 bit = 1 << (v & 0xF);

    if (variableGet(v >> 4) & bit) {
        gScriptObject->pc += 6;
    } else {
        gScriptObject->pc = scriptArgU16(4);
    }
}

/* Command 68: Change the color of the screen: how, r, g, b, frames. */
void evScreenColor(void) {
    s32 red = scriptArg(9);
    s32 green = scriptArg(3) & 0xFF;
    s32 blue = scriptArg(5) & 0xFF;
    s32 blend = scriptArg(7) & 0xFF;

    screenFadeStart(1, red, green, blue, blend, scriptArg(1));
    gScriptObject->pc += 0xB;
}

/* Command 67: Colors of the light on the 16 kinds of floor, from a table in the script. */
void evGroundLights(void) {
    s32 i;
    u16 r = scriptArgU16(1);

    for (i = 0; i < 16; i++) {
        gField.light[i].r = gScriptCode[i * 4 + r];
        gField.light[i].g = gScriptCode[i * 4 + r + 1];
        gField.light[i].b = gScriptCode[i * 4 + r + 2];
    }
    gScriptObject->pc += 3;
}

/* Command 66: Height of the water of kind 0 to 2. */
void evWaterHeight(void) {
    s32 v = scriptArgFlag(2, gScriptCode[gScriptObject->pc + 4], 0x80);

    gField.water[gScriptCode[gScriptObject->pc + 1]] = v;
    gScriptObject->pc += 5;
}

/* Command 64: How much lower the picture follows. */
void evFollowOffset(void) {
    gField.followDy = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 3], 0x80);
    gScriptObject->pc += 4;
}

/* One of the bytes that the scripts keep. */
s32 scriptByteGet(s32 n, s32 i) {
    switch (i) {
    case 0:
        return gScriptBytes[n][0];
    case 1:
        return gScriptBytes[n][1];
    case 2:
        return gScriptBytes[n][2];
    case 3:
        return gScriptBytes[n][3];
    }
    return 0;
}

/* Change it. (Returns nothing, but was declared as if.) */
s32 scriptByteSet(s32 n, s32 i, s32 value) {
    switch (i) {
    case 0:
        ((s32 *)gScriptBytes)[n] = (((s32 *)gScriptBytes)[n] & ~0xFF) | value;
        break;
    case 1:
        value <<= 8;
        ((s32 *)gScriptBytes)[n] = (((s32 *)gScriptBytes)[n] & 0xFFFF00FF) | value;
        break;
    case 2:
        value <<= 16;
        ((s32 *)gScriptBytes)[n] = (((s32 *)gScriptBytes)[n] & 0xFF00FFFF) | value;
        break;
    case 3:
        value <<= 24;
        ((s32 *)gScriptBytes)[n] = (((s32 *)gScriptBytes)[n] & 0x00FFFFFF) | value;
        break;
    }
}

/* Command 75: byte = n */
void evByteSet(void) {
    s32 v = scriptArg(3);

    scriptByteSet(gScriptCode[gScriptObject->pc + 1], gScriptCode[gScriptObject->pc + 2], v);
    gScriptObject->pc += 5;
}

/* Command 76: byte |= n */
void evByteOr(void) {
    s32 v = scriptByteGet(gScriptCode[gScriptObject->pc + 1], gScriptCode[gScriptObject->pc + 2]);

    v |= scriptArg(3);
    scriptByteSet(gScriptCode[gScriptObject->pc + 1], gScriptCode[gScriptObject->pc + 2], v);
    gScriptObject->pc += 5;
}

/* Command 77: variable = byte */
void evVarByte(void) {
    s32 v = scriptByteGet(gScriptCode[gScriptObject->pc + 1], gScriptCode[gScriptObject->pc + 2]);

    variableSet(scriptArgU16(3), v);
    gScriptObject->pc += 5;
}

/* Command 78: byte &= n */
void evByteAnd(void) {
    s32 v = scriptByteGet(gScriptCode[gScriptObject->pc + 1], gScriptCode[gScriptObject->pc + 2]);

    v &= scriptArg(3);
    scriptByteSet(gScriptCode[gScriptObject->pc + 1], gScriptCode[gScriptObject->pc + 2], v);
    gScriptObject->pc += 5;
}
