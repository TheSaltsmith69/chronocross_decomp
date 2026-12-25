#include "field.h"
#include "ov_field/field_parts.h"

/* Commands of the field scripts: who is in the party, particles. */

/* Command 94: If somebody is in the party (not: go to the number that follows; so do all the `if` commands). */
void evIfInParty(void) {
    s32 v = scriptArg(1);
    s32 i = 0;
    FieldObject *object = gScriptObject;
    s32 *t = gParty;

    for (; i < 3; i++, t++) {
        if (v == *t) {
            object->pc += 5;
            return;
        }
    }
    gScriptObject->pc = scriptArgU16(3);
}

/* 0: had joined before the party was broken up (command FE 6F). */
s32 charWasFriend(s32 character) {
    if (character < 0x2C) {
        if (gSave.oldFriends[character >> 5] & (1 << (character & 0x1F))) {
            return 0;
        }
    }
    return -1;
}

/* 0: has joined, now or before the party was broken up. */
s32 charIsOrWasFriend(s32 character) {
    if (character < 0x2C) {
        if ((gSave.oldFriends[character >> 5] | (u32)gSave.recruited[character >> 5]) & (1 << (character & 0x1F))) {
            return 0;
        }
    }
    return -1;
}

/* 0: had joined in the last game (New Game+: lastGame), but not yet in this one. True only once: the bit is cleared. */
s32 charFromLastGame(s32 character) {
    if (character < 0x2C) {
        if ((gSave.lastGame[character >> 5] & ~(u32)gSave.recruited[character >> 5]) & (1 << (character & 0x1F))) {
            gSave.lastGame[character >> 5] &= ~(1 << (character & 0x1F));
            return 0;
        }
        gSave.lastGame[character >> 5] &= ~(1 << (character & 0x1F));
    }
    return -1;
}

/* Somebody joins ... */
void charJoin(s32 character) {
    if (character < 0x2C) {
        gSave.recruited[character >> 5] |= 1 << (character & 0x1F);
    }
}

/* ... leaves. */
void charLeave(s32 character) {
    if (character < 0x2C) {
        gSave.recruited[character >> 5] &= ~(1 << (character & 0x1F));
    }
}

/* Is not available for now ... */
void charSetGone(s32 character) {
    if (character < 0x2C) {
        gSave.gone[character >> 5] |= 1 << (character & 0x1F);
    }
}

/* ... is again. */
void charSetBack(s32 character) {
    if (character < 0x2C) {
        gSave.gone[character >> 5] &= ~(1 << (character & 0x1F));
    }
}

/* The player may not take this character out of the party ... */
void charPin(s32 character) {
    if (character < 0x2C) {
        gSave.pinned[character >> 5] |= 1 << (character & 0x1F);
    }
}

/* ... may again. */
void charUnpin(s32 character) {
    if (character < 0x2C) {
        gSave.pinned[character >> 5] &= ~(1 << (character & 0x1F));
    }
}

/* Command 95: If a character has joined. */
void evIfJoined(void) {
    if (charHasJoined(scriptArg(1)) == 0) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc = scriptArgU16(3);
    }
}

/* Command E5: If a character had joined before the party was broken up. */
void evIfWasFriend(void) {
    if (charWasFriend(scriptArg(1)) == 0) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc = scriptArgU16(3);
    }
}

/* Command E6: If a character has joined, now or before the party was broken up. */
void evIfIsOrWasFriend(void) {
    if (charIsOrWasFriend(scriptArg(1)) == 0) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc = scriptArgU16(3);
    }
}

/* Command E8: If a character had joined in the last game (New Game+), but not yet in this one. */
void evIfFromLastGame(void) {
    if (charFromLastGame(scriptArg(1)) == 0) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc = scriptArgU16(3);
    }
}

/* Command 96: Somebody joins. */
void evCharJoin(void) {
    charJoin(scriptArg(1));
    gScriptObject->pc += 3;
}

/* Command 97: Somebody leaves. */
void evCharLeave(void) {
    charLeave(scriptArg(1));
    gScriptObject->pc += 3;
}

/* Command 98: variable = place in the party, -1: not in it */
void evVarPartyPlace(void) {
    s32 v = scriptArg(3);
    s32 i;

    for (i = 0; i < 3; i++) {
        if (v == gParty[i]) {
            variableSet(scriptArgU16(1), i);
            gScriptObject->pc += 5;
            return;
        }
    }
    variableSet(scriptArgU16(1), -1);
    gScriptObject->pc += 5;
}

/* Command D7: End a program (an effect) with this name of four letters, "0000": all. */
void evTaskEnd(void) {
    s32 pc = gScriptObject->pc;
    s32 key;
    Resource *res;

    key = gScriptCode[pc + 1];
    key |= gScriptCode[pc + 2] << 8;
    key |= gScriptCode[pc + 3] << 16;
    key |= gScriptCode[pc + 4] << 24;
    if (key == 0x30303030) {
        cameraScriptEndByName(0);
        timelineEnd(0);
    } else {
        res = resourceFind(0x10, key);
        if (res != 0) {
            timelineEnd(res);
        }
    }
    gScriptObject->pc += 5;
}

/* Command D3: Start a program with this name. */
void evTaskStart(void) {
    s32 pc = gScriptObject->pc;
    s32 key;

    key = gScriptCode[pc + 1];
    key |= gScriptCode[pc + 2] << 8;
    key |= gScriptCode[pc + 3] << 16;
    key |= gScriptCode[pc + 4] << 24;
    if (resourceFind(0x10, key) != 0) {
        timelineStartByName(key);
    }
    gScriptObject->pc += 5;
}

/* Command B6: Start the particles with this name of four letters. */
void evParticlesStart(void) {
    s32 pc = gScriptObject->pc;
    s32 key;
    Resource *res;

    key = gScriptCode[pc + 1];
    key |= gScriptCode[pc + 2] << 8;
    key |= gScriptCode[pc + 3] << 16;
    key |= gScriptCode[pc + 4] << 24;
    res = resourceFind(10, key);
    if (res != 0) {
        genStart(res);
    }
    gScriptObject->pc += 5;
}

/* Command DE: ... at a bone of an object. */
void evParticlesAtBone(void) {
    SVECTOR *place;
    MATRIX *matrix;
    s32 n = scriptArgObject(5);

    if (n != 0xFF) {
        s32 pc = gScriptObject->pc;
        s32 key;
        Resource *res;

        key = gScriptCode[pc + 1];
        key |= gScriptCode[pc + 2] << 8;
        key |= gScriptCode[pc + 3] << 16;
        key |= gScriptCode[pc + 4] << 24;
        res = resourceFind(10, key);
        if (res != 0) {
            actorGetPoint(gMapObjects[n].actor, scriptArg(6), (s32 *)&place, &matrix);
            matrix->t[0] += place->vx;
            matrix->t[1] += place->vy;
            matrix->t[2] += place->vz;
            genSetMatrix(res, matrix);
            genStart(res);
        }
    }
    gScriptObject->pc += 8;
}

/* Command 9B: ... at the object. */
void evParticlesAtObject(void) {
    s32 i = scriptArgObject(5);
    s32 key;
    Resource *res;

    if (i != 0xFF) {
        s32 pc = gScriptObject->pc;

        key = gScriptCode[pc + 1];
        key |= gScriptCode[pc + 2] << 8;
        key |= gScriptCode[pc + 3] << 16;
        key |= gScriptCode[pc + 4] << 24;
        res = resourceFind(10, key);
        if (res != 0) {
            genSetMatrix(res, (MATRIX *)((s32)gMapObjects[i].actor->bones + 0x24));
            genStart(res);
        }
    }
    gScriptObject->pc += 6;
}

/* End particles, "0000": all. Those in the air vanish at once, or only no new ones come. */
void scriptParticlesEnd(s32 atOnce) {
    s32 pc = gScriptObject->pc;
    s32 key;
    Resource *res;

    key = gScriptCode[pc + 1];
    key |= gScriptCode[pc + 2] << 8;
    key |= gScriptCode[pc + 3] << 16;
    key |= gScriptCode[pc + 4] << 24;
    res = 0;
    if (key == 0x30303030) {
        while ((res = resourceFindNext(res, 10, 0)) != 0) {
            genKill(res);
            genSetOff(resourceData(res), 1);
        }
    } else {
        res = resourceFind(10, key);
        if (res != 0) {
            if (atOnce == 0) {
                genStop(res);
            } else {
                genKill(res);
            }
        }
    }
    gScriptObject->pc += 5;
}

/* Command E7: End particles at once. */
void evParticlesKill(void) {
    scriptParticlesEnd(1);
}

/* Command 9C: Make no new particles. */
void evParticlesStop(void) {
    scriptParticlesEnd(0);
}

/* Which of the party an object is, -1: none. */
s32 objectPartyPlace(s32 object) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (gPartyObjects[i] == object) {
            return i;
        }
    }
    return -1;
}

/* ... in the party as it was before it was sorted for a scene. */
s32 objectPartyPlaceOld(s32 object) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (gPartyObjectsBefore[i] == object) {
            return i;
        }
    }
    return -1;
}

/* Command 9A: If this object is somebody in the party, but not this character. */
void evIfNotThisChar(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (gPartyObjects[i] == gScriptObjectIndex) {
            if (gParty[i] == scriptArg(1)) {
                gScriptObject->pc = scriptArgU16(3);
            } else {
                gScriptObject->pc += 5;
            }
            return;
        }
    }
    gScriptObject->pc += 5;
}

/* Command 99: variable = character at a place of the party */
void evVarPartyChar(void) {
    s32 v = scriptArgU16(1) & 0xFFFF;

    variableSet(v, gParty[scriptArg(3)]);
    gScriptObject->pc += 5;
}

/* Command 93: 0: it has a shadow, 1: it has none. */
void evNoShadow(void) {
    FieldObject *object = gScriptObject;

    if (gScriptCode[object->pc + 1] == 0) {
        object->flags &= ~0x400;
    } else {
        object->flags |= 0x400;
    }
    gScriptObject->pc += 2;
}

/* Command 8E: Flag 0x100; nothing that uses it has been found. */
void evFlag100(void) {
    FieldObject *object = gScriptObject;

    if (gScriptCode[object->pc + 1] == 0) {
        object->flags |= 0x100;
    } else {
        object->flags &= ~0x100;
    }
    gScriptObject->pc += 2;
}

/* Command 24: variable = angle of a direction */
void evVarAngle(void) {
    s32 v = scriptArgU16(1) & 0xFFFF;
    s32 wayY = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 7], 0x40);
    s32 wayX = scriptArgFlag(5, gScriptCode[gScriptObject->pc + 7], 0x20);

    variableSet(v, (s16)ratan2(wayY, wayX));
    gScriptObject->pc += 8;
}
