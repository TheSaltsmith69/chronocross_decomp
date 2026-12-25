#include "field.h"
#include "ov_field/field_parts.h"

/* Commands of the field scripts: motions, battles, moving to a place. */

/* Command B2: Sort the party by number of the character, with one of them in front, for a scene; and back. */
void evPartySort(void) {
    s32 i, j, t, u;

    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        if (gField.bits.bit.partySorted == 0) {
            gScriptObject->pc += 2;
            return;
        }
        for (i = 0; i < 3; i++) {
            gPartyObjects[i] = gPartyObjectsBefore[i];
            gParty[i] = gPartyBefore[i];
        }
        gField.leader = gField.leaderBefore;
        gField.bits.bit.partySorted = 0;
        gScriptObject->pc += 2;
    } else {
        if (gField.bits.bit.partySorted == 1) {
            gScriptObject->pc += 4;
            return;
        }
        gField.bits.bit.partySorted = 1;
        t = scriptArg(2);
        for (i = 0; i < 3; i++) {
            gPartyObjectsBefore[i] = gPartyObjects[i];
            gPartyBefore[i] = gParty[i];
        }
        for (j = 0; j < 3; j++) {
            for (i = 0; i < 2; i++) {
                if (gParty[i + 1] == t || (gParty[i] != t && gParty[i + 1] < gParty[i])) {
                    u = gPartyObjects[i + 1];
                    gPartyObjects[i + 1] = gPartyObjects[i];
                    gPartyObjects[i] = u;
                    u = gParty[i + 1];
                    gParty[i + 1] = gParty[i];
                    gParty[i] = u;
                }
            }
        }
        gField.leaderBefore = gField.leader;
        gScriptObject->pc += 4;
    }
    for (i = 0; i < 3; i++) {
        if (gPartyObjects[i] != 0xFF) {
            gFieldMap.objects[gPartyObjects[i]].flags &= ~1;
            if (gFieldMap.objects[gPartyObjects[i]].character == gParty[0]) {
                gField.leader = gPartyObjects[i];
                gFieldMap.objects[gPartyObjects[i]].flags |= 1;
            }
        }
    }
}

/* Command B1: Fall to the floor, faster and faster. The first call sets the speed to 0. */
void evFall(void) {
    FieldObject *object = gScriptObject;

    if (gScriptCode[object->pc + 1] == 0) {
        object->fall = 0;
        object->pc += 2;
    } else {
        object->fall += 0x4000;
        object->dy += object->fall >> 16;
        if (object->dy > 0) {
            object->dy = 0;
            object->pc += 2;
        }
    }
}

/* Command B0: Height above the floor. */
void evHeight(void) {
    gScriptObject->dy = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 3], 0x80);
    gScriptObject->pc += 4;
}

/* Command AF: How a layer of the background moves by itself. */
void evLayerSpeed(void) {
    s32 speedX = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 5], 0x80);
    s32 speedY = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40);
    s32 i = scriptArg(6);

    if (i < gFieldLayerCount) {
        gLayerSpeeds[i].vx = speedX;
        gLayerSpeeds[i].vy = speedY;
    }
    gScriptObject->pc += 8;
}

/* Command AE: 1: the leader can use a key item on it. */
void evTakesKeyItem(void) {
    gScriptObject->state.bit.takesKeyItem = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command A4: Depth of the water. */
void evWaterDepth(void) {
    gField.waterDepth = scriptArg(1);
    gScriptObject->pc += 3;
}

/* Command CF: How fast an object turns. */
void evObjectTurnSpeed(void) {
    s32 v = scriptArgObject(1);

    if (v != 0xFF) {
        gMapObjects[v].turnSpeed = scriptArg(2);
    }
    gScriptObject->pc += 4;
}

/* Command A5: How fast it turns. */
void evTurnSpeed(void) {
    s16 v = scriptArg(1);

    gScriptObject->turnSpeed = v;
    gScriptObject->pc += 3;
}

/* Command C4: Wait until the motion of an object is over. */
void evMotionWait(void) {
    s32 v = scriptArgObject(1);

    if (v != 0xFF && !(gMapObjects[v].flags & 0x4000) && !((gMapObjects[v].state2.w >> 8) & 1)) {
        gScriptWaits = 1;
    } else {
        gScriptObject->pc += 2;
    }
}

/* Command 3C: Start a motion. */
void evMotion(void) {
    s32 v;
    FieldObject *object;

    if (gFirstFrames != 0) {
        gScriptWaits = 1;
        return;
    }
    v = scriptArg(1);
    if (v == 0xFF) {
        gScriptObject->lastMotion = -1;
    } else {
        gScriptObject->motion = v;
    }
    object = gScriptObject;
    if (!((s32)object->flags & 0x4000)) {
        s32 n = gCommandsLeft;

        object->actor->vars[0] = 0;
        gCommandsLeft = n + 1;
        object->state2.w &= ~0x100;
    }
    gScriptObject->pc += 3;
}

/* Command A9: Start a motion of another object. */
void evObjectMotion(void) {
    s32 n, v;

    if (gFirstFrames != 0) {
        gScriptWaits = 1;
        return;
    }
    n = scriptArgObject(1);
    if (n != 0xFF) {
        FieldMap *g;

        v = scriptArg(2);
        if (v == 0xFF) {
            gMapObjects[n].lastMotion = -1;
        } else {
            gMapObjects[n].motion = v;
        }
        g = &gFieldMap;
        if (!(g->objects[n].flags & 0x4000)) {
            g->objects[n].actor->vars[0] = 0;
            g->objects[n].state2.w &= ~0x100;
        }
        gCommandsLeft++;
    }
    gScriptObject->pc += 4;
}

/* Command A1: Color of an object. */
void evObjectColor(void) {
    s32 i = scriptArgObject(1);

    if (i != 0xFF) {
        gFieldMap.objects[i].r = scriptArg(2);
        gFieldMap.objects[i].g = scriptArg(4);
        gFieldMap.objects[i].b = scriptArg(6);
    }
    gScriptObject->pc += 8;
}

/* Command D2: After a battle: if it is won, the object vanishes and its switch is turned on. */
void evBattleResult(void) {
    gCommandsLeft += 0x40;
    if (gBattleResult < 2) {
        FieldObject *object = gScriptObject;

        object->flags |= 0x30;
        object->pc += 4;
        areaBitSet(object->beaten);
    } else {
        gScriptObject->pc += 1;
    }
}

/* Where the music is now. */
s32 songGetPlace(void) {
    if (gSongNumber == -1) {
        return 0;
    }
    return *(s16 *)(gSong + 0x56);
}

/* Command C9: Battle by its number + 0x200: which, where, flags (1: the music goes on, 0x40: song 0x31 and not 0x14). */
void evBattle200(void) {
    s32 flags;

    if (gFaceWaits == 1) {
        gScriptWaits = 1;
        return;
    }
    gBattleWanted = 1;
    if (busyAny() == -1) {
        gScriptWaits = 1;
        return;
    }
    gScriptObject->state.w |= 1;
    gField.bits.w |= 2;
    gBattleFlags = flags = scriptArg(5);
    if (gBattlePrepared == 0) {
        if ((songNeedsPieces(0x14) == 1 || (flags & 0x40)) && !(flags & 1)) {
            gSongInPieces = 1;
            gSongPlaceBefore = songGetPlace();
            gSongBefore = gSongNumber;
            songKeep();
            if (flags & 0x40) {
                songChange(0x31, 0, 0);
            } else {
                songChange(0x14, 0, 0);
            }
            gBattlePrepared = 1;
            gScriptWaits = 1;
            gBattleSongLoading = 0;
            return;
        }
    }
    fieldSoundsHush();
    soundStop(0, 0xFFFFFE);
    if (gBattlePrepared == 0) {
        gSongPlaceBefore = songGetPlace();
        gSongBefore = gSongNumber;
        if (!(flags & 1)) {
            songKeep();
            gBattleKeepsSong = 0;
            battleSongLoad(2);
            gBattleSongLoading = 1;
        } else {
            gBattleKeepsSong = 0xFF;
            gBattleSongLoading = 0;
            if (gDevEndlessElements == 0) {
                battleLoad();
            }
        }
    } else {
        songVolume(0, 0x7F);
        gBattleKeepsSong = 0xFF;
        if (gDevEndlessElements == 0) {
            battleLoad();
        }
    }
    gPartyObjectNumbers[0] = *(u8 *)&gScriptObjectIndex;
    if (gField.fighter == -1) {
        gMonsterObjects[0] = *(u8 *)&gField.leader;
    } else {
        gMonsterObjects[0] = *(u8 *)&gField.fighter;
    }
    if (resourceFind(0x10, 0x74636E65 /* "enct" */) != 0) {
        timelineStartByName(0x74636E65);
    }
    gBattleStarts = 1;
    gEncounter = scriptArg(1) + 0x200;
    gBattleGround = scriptArg(3);
    gScriptWaits = 1;
    gScriptObject->pc += 7;
}

/* Command A3: ... by its number. */
void evBattle(void) {
    s32 flags;

    if (gFaceWaits == 1) {
        gScriptWaits = 1;
        return;
    }
    gBattleWanted = 1;
    if (busyAny() == -1) {
        gScriptWaits = 1;
        return;
    }
    gScriptObject->state.w |= 1;
    gField.bits.w |= 2;
    gBattleFlags = flags = scriptArg(5);
    if (gBattlePrepared == 0) {
        if ((songNeedsPieces(0x14) == 1 || (flags & 0x40)) && !(flags & 1)) {
            gSongInPieces = 1;
            gSongPlaceBefore = songGetPlace();
            gSongBefore = gSongNumber;
            songKeep();
            if (flags & 0x40) {
                songChange(0x31, 0, 0);
            } else {
                songChange(0x14, 0, 0);
            }
            gBattlePrepared = 1;
            gScriptWaits = 1;
            gBattleSongLoading = 0;
            return;
        }
    }
    fieldSoundsHush();
    soundStop(0, 0xFFFFFE);
    if (gBattlePrepared == 0) {
        gSongPlaceBefore = songGetPlace();
        gSongBefore = gSongNumber;
        if (!(flags & 1)) {
            songKeep();
            gBattleKeepsSong = 0;
            battleSongLoad(2);
            gBattleSongLoading = 1;
        } else {
            gBattleKeepsSong = 0xFF;
            gBattleSongLoading = 0;
            if (gDevEndlessElements == 0) {
                battleLoad();
            }
        }
    } else {
        gBattleKeepsSong = 0xFF;
        gBattleSongLoading = 0;
        songVolume(0, 0x7F);
        if (gDevEndlessElements == 0) {
            battleLoad();
        }
    }
    gPartyObjectNumbers[0] = *(u8 *)&gScriptObjectIndex;
    if (gField.fighter == -1) {
        gMonsterObjects[0] = *(u8 *)&gField.leader;
    } else {
        gMonsterObjects[0] = *(u8 *)&gField.fighter;
    }
    if (resourceFind(0x10, 0x74636E65 /* "enct" */) != 0) {
        timelineStartByName(0x74636E65);
    }
    gBattleStarts = 1;
    gEncounter = scriptArg(1);
    gBattleGround = scriptArg(3);
    gScriptWaits = 1;
    gScriptObject->pc += 7;
}

/* Command A2: Speed of an object, * 16. */
void evObjectSpeed16(void) {
    s32 v = scriptArgObject(1);

    if (v != 0xFF) {
        gMapObjects[v].speed = scriptArg(2) << 4;
    }
    gScriptObject->pc += 4;
}

/* Command FE 0F: Speed of an object. */
void evObjectSpeed(void) {
    s32 v = scriptArgObject(1);

    if (v != 0xFF) {
        gMapObjects[v].speed = scriptArg(2);
    }
    gScriptObject->pc += 4;
}

/* Command FE 0E: Speed. */
void evSpeed(void) {
    s16 v = scriptArg(1);

    gScriptObject->speed = v;
    gScriptObject->pc += 3;
}

/* Command 41: Speed, * 16. */
void evSpeed16(void) {
    s32 v = scriptArg(1);

    gScriptObject->speed = v << 4;
    gScriptObject->pc += 3;
}

/* Command 3F: Go to x, z, y, through the air; the ways are in objectFlyTo, objectWalkTo, objectWalkToObject and objectFlyToObject. */
void evFlyTo(void) {
    FieldObject *object = gScriptObject;

    object->scripts[object->slot].left = -1;
    objectFlyTo(9);
}

/* Command 42: Walk to x, z. */
void evWalkTo(void) {
    FieldObject *object = gScriptObject;

    object->scripts[object->slot].left = -1;
    objectWalkTo(9);
}

/* Command 43: ... for some frames at most. */
void evWalkToTime(void) {
    if (gScriptCode[gScriptObject->pc + 1] != 1) {
        s32 v = scriptArg(7);
        FieldObject *object = gScriptObject;

        object->scripts[object->slot].left = v;
    }
    objectWalkTo(0xB);
}

/* Command 44: Walk to an object. */
void evWalkToObject(void) {
    FieldObject *object = gScriptObject;

    object->scripts[object->slot].left = -1;
    objectWalkToObject(3);
}

/* Command 45: ... for some frames at most. */
void evWalkToObjectTime(void) {
    if (gScriptCode[gScriptObject->pc + 1] != 1) {
        s32 v = scriptArg(3);
        FieldObject *object = gScriptObject;

        object->scripts[object->slot].left = v;
    }
    objectWalkToObject(5);
}

/* Command B8: Walk to an object, up and down too. */
void evFlyToObject(void) {
    FieldObject *object = gScriptObject;

    object->scripts[object->slot].left = -1;
    objectFlyToObject(3);
}

/* Command B9: ... for some frames at most. */
void evFlyToObjectTime(void) {
    if (gScriptCode[gScriptObject->pc + 1] != 1) {
        s32 v = scriptArg(3);
        FieldObject *object = gScriptObject;

        object->scripts[object->slot].left = v;
    }
    objectFlyToObject(5);
}

/* Command 40: Go to x, z, y, for some frames at most. */
void evFlyToTime(void) {
    if (gScriptCode[gScriptObject->pc + 1] != 1) {
        s32 v = scriptArg(9);
        FieldObject *object = gScriptObject;

        object->scripts[object->slot].left = v;
    }
    objectFlyTo(0xB);
}

/* Fly to an object, until the two circles touch. `length`: of the whole command. Its last two bytes (01 and the kind) are run again in each frame. */
void objectFlyToObject(s32 length) {
    VECTOR v, unit;
    s32 speed, n, distance, dx, dy, dz;

    speed = objectGetSpeed(gScriptObject);
    gScriptObject->flags |= 0x40;
    gScriptObject->state.bit.moved = 1;
    n = scriptArgObject(2);
    if (n != 0xFF) {
        if (gScriptCode[gScriptObject->pc + 1] != 1) {
            gScriptObject->pc += length;
            return;
        }
        dx = gMapObjects[n].x.h.hi;
        dz = gMapObjects[n].z.h.hi;
        dy = gMapObjects[n].y.h.hi;
        (gScriptObject->goals + gScriptObject->slot)->vx = dx;
        (gScriptObject->goals + gScriptObject->slot)->vy = dy;
        (gScriptObject->goals + gScriptObject->slot)->vz = dz;
        dx -= gScriptObject->x.h.hi;
        dz -= gScriptObject->z.h.hi;
        if (gScriptObject->scripts[gScriptObject->slot].keepAngle == 0 && gScriptObject->turnSpeed != 0) {
            gScriptObject->angle = (-ratan2(dz, dx) & 0xFFF) | 0x8000;
        }
        gScriptObject->motion = gScriptObject->walkMotion;
        gScriptObject->state2.w |= 0x100;
        distance = length3(gScriptObject->goals[gScriptObject->slot].vx - gScriptObject->x.h.hi, gScriptObject->goals[gScriptObject->slot].vy - gScriptObject->y.h.hi, gScriptObject->goals[gScriptObject->slot].vz - gScriptObject->z.h.hi) << 4;
        if (!(speed * 2 + (gMapObjects[n].radius + gScriptObject->radius * 16) < distance)) {
            gScriptObject->motion = gScriptObject->standMotion;
            gScriptObject->state2.w |= 0x100;
            if (gScriptObject->state.bit.groundInAir) {
                objectFindFloor(gScriptObjectIndex, 0);
            }
            gScriptObject->pc += 3;
        } else {
            v.vx = gScriptObject->goals[gScriptObject->slot].vx - gScriptObject->x.h.hi;
            v.vy = gScriptObject->goals[gScriptObject->slot].vy - gScriptObject->y.h.hi;
            v.vz = gScriptObject->goals[gScriptObject->slot].vz - gScriptObject->z.h.hi;
            VectorNormal(&v, &unit);
            gScriptObject->x.w += unit.vx * speed;
            gScriptObject->y.w += unit.vy * speed;
            gScriptObject->z.w += unit.vz * speed;
            if (gScriptObject->state.bit.groundInAir) {
                objectFindFloor(gScriptObjectIndex, 0);
            }
            gScriptWaits++;
            if (gScriptObject->scripts[gScriptObject->slot].left == 0) {
                gScriptObject->motion = gScriptObject->standMotion;
                gScriptObject->state2.w |= 0x100;
                gScriptObject->pc += 3;
            }
        }
        gScriptObject->scripts[gScriptObject->slot].left--;
    } else {
        if (gScriptCode[gScriptObject->pc + 1] != 1) {
            s32 k = gScriptObject->pc + 3;

            gScriptObject->pc = k + length;
        } else {
            gScriptObject->pc += 3;
        }
        gScriptObject->motion = gScriptObject->standMotion;
        gScriptObject->state2.w |= 0x100;
    }
}

/* Fly to x, z, y (kind 2: that far from here). */
void objectFlyTo(s32 length) {
    VECTOR v, unit;
    s32 speed, x, y, z, distance;

    speed = objectGetSpeed(gScriptObject);
    gScriptObject->flags |= 0x40;
    gScriptObject->state.bit.moved = 1;
    if (gScriptCode[gScriptObject->pc + 1] != 1) {
        x = scriptArgFlag(2, gScriptCode[gScriptObject->pc + 8], 0x80);
        z = scriptArgFlag(4, gScriptCode[gScriptObject->pc + 8], 0x40);
        y = scriptArgFlag(6, gScriptCode[gScriptObject->pc + 8], 0x20);
        if (gScriptCode[gScriptObject->pc + 1] == 2) {
            x += gScriptObject->x.h.hi;
            y += gScriptObject->y.h.hi;
            z += gScriptObject->z.h.hi;
        }
        (gScriptObject->goals + gScriptObject->slot)->vx = x;
        (gScriptObject->goals + gScriptObject->slot)->vy = y;
        (gScriptObject->goals + gScriptObject->slot)->vz = z;
        gScriptObject->pc += length;
        if (gScriptObject->scripts[gScriptObject->slot].keepAngle == 0 && gScriptObject->turnSpeed != 0) {
            gScriptObject->angle = (-ratan2(z - gScriptObject->z.h.hi, x - gScriptObject->x.h.hi) & 0xFFF) | 0x8000;
        }
        gScriptObject->goalAngles[gScriptObject->slot] = gScriptObject->angle;
        return;
    }
    gScriptObject->angle = gScriptObject->goalAngles[gScriptObject->slot];
    gScriptObject->motion = gScriptObject->walkMotion;
    gScriptObject->state2.w |= 0x100;
    distance = length3(gScriptObject->goals[gScriptObject->slot].vx - gScriptObject->x.h.hi, gScriptObject->goals[gScriptObject->slot].vy - gScriptObject->y.h.hi, gScriptObject->goals[gScriptObject->slot].vz - gScriptObject->z.h.hi) << 4;
    if (!(speed < distance)) {
        gScriptObject->x.w = gScriptObject->goals[gScriptObject->slot].vx << 16;
        gScriptObject->y.w = gScriptObject->goals[gScriptObject->slot].vy << 16;
        gScriptObject->z.w = gScriptObject->goals[gScriptObject->slot].vz << 16;
        gScriptObject->motion = gScriptObject->standMotion;
        gScriptObject->state2.w |= 0x100;
        gScriptObject->pc += 2;
        if (gScriptObject->state.bit.groundInAir) {
            objectFindFloor(gScriptObjectIndex, 0);
        }
    } else {
        v.vx = gScriptObject->goals[gScriptObject->slot].vx - gScriptObject->x.h.hi;
        v.vy = gScriptObject->goals[gScriptObject->slot].vy - gScriptObject->y.h.hi;
        v.vz = gScriptObject->goals[gScriptObject->slot].vz - gScriptObject->z.h.hi;
        VectorNormal(&v, &unit);
        gScriptObject->x.w += unit.vx * speed;
        gScriptObject->y.w += unit.vy * speed;
        gScriptObject->z.w += unit.vz * speed;
        if (gScriptObject->state.bit.groundInAir) {
            objectFindFloor(gScriptObjectIndex, 0);
        }
        gScriptWaits++;
        if (gScriptObject->scripts[gScriptObject->slot].left == 0) {
            gScriptObject->motion = gScriptObject->standMotion;
            gScriptObject->state2.w |= 0x100;
            gScriptObject->pc += 2;
        }
    }
    gScriptObject->scripts[gScriptObject->slot].left--;
}
