#include "field.h"
#include "ov_field/field_parts.h"

/* Commands of the field scripts: pictures, sounds, party in the scene, scrolling. */

/* Command AB: Move the whole picture on the screen. */
void evPictureOffset(void) {
    DVECTOR offset;

    offset.vx = scriptArg(1);
    offset.vy = scriptArg(3);
    toolsSetPoint(offset);
    gScriptObject->pc += 5;
}

/* Command FE 22: Volume of a voice, reached after some frames. */
void evVoiceFade(void) {
    s32 voice = scriptArg(1);
    s32 frames;

    gVoiceSounds[voice].volume = scriptArg(5);
    frames = scriptArg(3);
    soundVolumeFade(0, 1 << (voice + 8), frames, scriptArg(5));
    gScriptObject->pc += 7;
}

/* Command C7: Stop a voice. */
void evVoiceStop(void) {
    s32 v = scriptArg(1) & 7;

    soundStop(0, 1 << (v + 8));
    gVoiceSounds[v].sound = 0xFF;
    gVoiceSounds[v].volume = 0;
    gScriptObject->pc += 3;
}

/* Command C6: Play a sound on one of eight voices. */
void evVoicePlay(void) {
    s32 sound;
    s32 pan = 0x80;
    s32 volume, voice;

    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        volume = 0x7F;
        sound = scriptArg(2);
        voice = scriptArg(4);
        gScriptObject->pc += 6;
    } else {
        sound = scriptArg(2);
        pan = scriptArg(4);
        volume = scriptArg(6);
        voice = scriptArg(8);
        gScriptObject->pc += 10;
    }
    voice &= 7;
    gVoiceSounds[voice].sound = sound;
    gVoiceSounds[voice].volume = volume;
    gVoiceSounds[voice].pan = pan;
    gVoiceSounds[voice].pitch = 0;
    fieldSoundPlay(sound, 1 << (voice + 8), pan, volume);
}

/* Command C8: A sound that comes from a place: the nearer the leader, the louder. */
void evSoundAtPlace(void) {
    s32 x = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 9], 0x40);
    s32 z = scriptArgFlag(5, gScriptCode[gScriptObject->pc + 9], 0x20);
    s32 y = scriptArgFlag(7, gScriptCode[gScriptObject->pc + 9], 0x10);
    s32 sound = scriptArg(1);
    s32 volume = scriptArg(10);
    s32 once = scriptArg(12);

    placeSoundAdd(-1, sound, x, z, y, volume, once);
    gScriptObject->pc += 0xE;
}

/* Command C5: ... that comes from the object itself. */
void evSoundAtObject(void) {
    s32 sound = scriptArg(1);
    s32 volume = scriptArg(3);
    s32 once = scriptArg(5);

    placeSoundAdd(gScriptObjectIndex, sound, 0, 0, 0, volume, once);
    gScriptObject->pc += 7;
}

/* Command AC: Change the part of the texture that an object shows (faces, for example); 0: the normal one. */
void evFacePart(void) {
    s32 i, n, k;

    i = scriptArgObject(1);
    if (i != 0xFF) {
        n = scriptArg(2);
        if (!(gFieldMap.objects[i].flags & 0x4000)) {
            if (n == 0) {
                actorClearFlags(gFieldMap.objects[i].actor, ACTOR_TRANSLUCENT);
                if (gFieldMap.objects[i].state.bit.split) {
                    actorClearFlags(gFieldMap.objects[i].actor2, ACTOR_TRANSLUCENT);
                }
            } else {
                actorSetFlags(gFieldMap.objects[i].actor, ACTOR_TRANSLUCENT);
                n--;
                if (gFieldMap.objects[i].state.bit.split) {
                    actorSetFlags(gFieldMap.objects[i].actor2, ACTOR_TRANSLUCENT);
                }
                if (!((gFieldBits >> 6) & 1)) {
                    k = objectPartyPlace(i);
                } else {
                    k = objectPartyPlaceOld(i);
                }
                if (k != -1) {
                    actorSetTexture(gFieldMap.objects[i].actor, 1, n, gCharSlots[k].x, gCharSlots[k].y);
                    if (gFieldMap.objects[i].state.bit.split) {
                        actorSetTexture(gFieldMap.objects[i].actor2, 1, n, gCharSlots[k].x, gCharSlots[k].y);
                    }
                } else {
                    actorSetTexture(gFieldMap.objects[i].actor, 1, n, gAreaModels[gFieldMap.objects[i].model].x, gAreaModels[gFieldMap.objects[i].model].y);
                    if (gFieldMap.objects[i].state.bit.split) {
                        actorSetTexture(gFieldMap.objects[i].actor2, 1, n, gAreaModels[gFieldMap.objects[i].model].x, gAreaModels[gFieldMap.objects[i].model].y);
                    }
                }
            }
        }
    }
    gScriptObject->pc += 4;
}

/* Command AD: Lean with the floor or not. */
void evLeanWithFloor(void) {
    gScriptObject->state.bit.upright = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command AA: Turn an object around x, y or z. */
void evObjectRotate(void) {
    s32 n = scriptArgObject(2);

    if (n != 0xFF) {
        s32 v = scriptArg(3);

        switch (gScriptCode[gScriptObject->pc + 1]) {
        case 0:
            gMapObjects[n].rot.vx = v;
            break;
        case 1:
            gMapObjects[n].rot.vy = v;
            break;
        case 2:
            gMapObjects[n].rot.vz = v;
            break;
        }
    }
    gScriptObject->pc += 5;
}

/* Command 27: Turn around x. */
void evRotateX(void) {
    s16 v = scriptArg(1);

    gScriptObject->rot.vx = v;
    gScriptObject->pc += 3;
}

/* Command 28: Turn around y. */
void evRotateY(void) {
    s16 v = scriptArg(1);

    gScriptObject->rot.vy = v;
    gScriptObject->pc += 3;
}

/* Command 29: Turn around z. */
void evRotateZ(void) {
    s16 v = scriptArg(1);

    gScriptObject->rot.vz = v;
    gScriptObject->pc += 3;
}

/* Command 2A: Draw it further in front or behind. */
void evDrawDepth(void) {
    gScriptObject->depth = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 3], 0x80);
    gScriptObject->pc += 4;
}

/* How far an object goes in a frame; running is 2.5 times as fast. */
s32 objectGetSpeed(FieldObject *object) {
    if (!(object->state.bit.running)) {
        return object->speed;
    }
    return object->speed * 2 + (object->speed >> 1);
}

/* Command 85: Walk the party to the places that command DF or 84 chose. Those behind the leader follow the trail first. */
void evPartyWalk(void) {
    VECTOR delta, out;
    s32 dist, i, id, cnt;
    s32 hit = 0;
    s32 j, n, idx, dx, dz, y, spd;
    FieldObject *object;
    FieldMap *fieldMap = &gFieldMap;

    cnt = 0;
    for (i = 0; i < 3; i++) {
        id = gPartyObjects[i];
        if (id != 0xFF) {
            object = &fieldMap->objects[id];
            spd = object->speed;
            switch (gField.gather[i].state) {
            case 0:
                dx = object->x.h.hi;
                dz = object->z.h.hi;
                y = object->y.h.hi;
                dist = length2(gGatherX - dx, gGatherZ - dz);
                n = i - 1;
                idx = (gField.trailEnd[n] - 1) & 0x7F;
                for (j = 0; j < 0x80; j++) {
                    if (length3(dx - gTrails[n][idx].x, y - gTrails[n][idx].y, dz - gTrails[n][idx].z) < 0x32) {
                        hit = 1;
                        break;
                    }
                    idx = (idx - 1) & 0x7F;
                }
                delta.vx = gTrails[n][idx].x - object->x.h.hi;
                delta.vy = gTrails[n][idx].y - object->y.h.hi;
                delta.vz = gTrails[n][idx].z - object->z.h.hi;
                VectorNormal(&delta, &out);
                object->x.w += out.vx * spd;
                object->y.w += out.vy * spd;
                object->z.w += out.vz * spd;
                dx = gTrails[n][idx].x - object->x.h.hi;
                dz = gTrails[n][idx].z - (object->z.w >> 16);
                if (object->scripts[gScriptObject->slot].keepAngle == 0 && object->turnSpeed) {
                    object->angle = object->walkAngle = -ratan2(dz, dx) & 0xFFF;
                }
                object->triangle = gTrails[n][idx].triangle;
                object->normal.vx = gTrails[n][idx].normalX;
                object->normal.vy = gTrails[n][idx].normalY;
                object->normal.vz = gTrails[n][idx].normalZ;
                object->motion = object->runMotion;
                object->state2.w |= 0x100;
                if (dist < 0x78 || !hit) {
                    gField.gather[i].state = 1;
                }
                if (i == 1) {
                    trailAdd(id, 1);
                }
                break;
            case 1:
                if ((length2(gField.gather[i].x - object->x.h.hi, gField.gather[i].z - object->z.h.hi) << 4) <= spd * 2) {
                    object->x.w = gField.gather[i].x << 16;
                    object->y.w = gField.gather[i].y << 16;
                    object->z.w = gField.gather[i].z << 16;
                    objectToFloor(id, gField.gather[i].n);
                    object->y.w = gField.gather[i].y << 16;
                    object->motion = object->standMotion;
                    if (object->scripts[gScriptObject->slot].keepAngle == 0 && object->turnSpeed) {
                        object->angle = gField.gather[i].angle | 0x8000;
                    }
                    gField.gather[i].state = 2;
                } else {
                    delta.vx = gField.gather[i].x - object->x.h.hi;
                    delta.vy = gField.gather[i].y - object->y.h.hi;
                    delta.vz = gField.gather[i].z - object->z.h.hi;
                    VectorNormal(&delta, &out);
                    object->x.w += out.vx * spd;
                    object->y.w += out.vy * spd;
                    object->z.w += out.vz * spd;
                    object->motion = object->walkMotion;
                    dx = gField.gather[i].x - object->x.h.hi;
                    dz = gField.gather[i].z - object->z.h.hi;
                    if (object->scripts[gScriptObject->slot].keepAngle == 0 && object->turnSpeed) {
                        object->angle = (-ratan2(dz, dx) & 0xFFF) | 0x8000;
                    }
                }
                break;
            case 2:
                cnt++;
                break;
            }
            objectFindFloor(id, gField.gather[i].n);
        } else {
            cnt++;
        }
    }
    if (cnt == 3) {
        gScriptObject->pc++;
        gField.bits.w &= ~8;
    }
    gScriptWaits = 1;
}

/* Put the others next to the leader, 45 degrees to each side, and begin new trails. */
void partyPlaceBeside(void) {
    VECTOR place, b;
    s32 r, i;

    gField.trailEnd[1] = 0;
    gField.trailEnd[0] = 0;
    r = gFieldMap.objects[gField.leader].angle & 0xFFF;
    place.vx = gFieldMap.objects[gField.leader].x.w - (rcos(r + 0x200) << 11);
    place.vy = gFieldMap.objects[gField.leader].y.w;
    place.vz = gFieldMap.objects[gField.leader].z.w + (rsin(r + 0x200) << 11);
    b.vx = gFieldMap.objects[gField.leader].x.w - (rcos(r - 0x200) << 11);
    b.vy = gFieldMap.objects[gField.leader].y.w;
    b.vz = gFieldMap.objects[gField.leader].z.w + (rsin(r - 0x200) << 11);
    if (gPartyObjects[1] != 0xFF) {
        gFieldMap.objects[gPartyObjects[1]].x.w = place.vx;
        gFieldMap.objects[gPartyObjects[1]].y.w = place.vy;
        gFieldMap.objects[gPartyObjects[1]].z.w = place.vz;
        gFieldMap.objects[gPartyObjects[1]].lookAngle = r - 0x400;
        gFieldMap.objects[gPartyObjects[1]].angle = r;
    }
    if (gPartyObjects[2] != 0xFF) {
        gFieldMap.objects[gPartyObjects[2]].x.w = b.vx;
        gFieldMap.objects[gPartyObjects[2]].y.w = b.vy;
        gFieldMap.objects[gPartyObjects[2]].z.w = b.vz;
        gFieldMap.objects[gPartyObjects[2]].lookAngle = r - 0x400;
        gFieldMap.objects[gPartyObjects[2]].angle = r;
    }
    for (i = 0; i < 0x80; i++)
        trailAdd(gField.leader, 0);
    if (gPartyObjects[1] != 0xFF) {
        for (i = 0; i < 0x80; i++)
            trailAdd(gPartyObjects[1], 1);
    }
}

/* Command 86: After a scene: the party goes back to the leader. First call: choose the places. */
void evPartyGather(void) {
    VECTOR way, unit;
    s32 i, n, distance, angle, speed;
    FieldObject *object;
    Vec3 *place0, *leaderPos, *place1, *place2;

    n = 0;
    if (gScriptCode[gScriptObject->pc + 1] != 1) {
        gField.bits.w |= 0x10;
        for (i = 0; i < 3; i++) {
            gField.regroup[i].angle = gFieldMap.objects[gField.leader].angle & 0xFFF;
            if (gPartyObjects[i] != 0xFF) {
                gField.regroup[i].done = 0;
            } else {
                gField.regroup[i].done = 1;
            }
        }
        gField.regroup[0].done = 1;
        place0 = &gField.regroup[0].pos;
        angle = gFieldMap.objects[gField.leader].angle & 0xFFF;
        leaderPos = (Vec3 *)&gFieldMap.objects[gField.leader].x.w;
        place0->vx = leaderPos->vx;
        place0->vy = leaderPos->vy;
        place0->vz = leaderPos->vz;
        place1 = &gField.regroup[1].pos;
        place1->vx = gFieldMap.objects[gField.leader].x.w - rcos(angle + 0x200) * 0x800;
        place1->vy = gFieldMap.objects[gField.leader].y.w;
        place1->vz = gFieldMap.objects[gField.leader].z.w + rsin(angle + 0x200) * 0x800;
        place2 = &gField.regroup[2].pos;
        place2->vx = gFieldMap.objects[gField.leader].x.w - rcos(angle - 0x200) * 0x800;
        place2->vy = gFieldMap.objects[gField.leader].y.w;
        place2->vz = gFieldMap.objects[gField.leader].z.w + rsin(angle - 0x200) * 0x800;
        gScriptObject->pc += 2;
    } else {
        for (i = 0; i < 3; i++) {
            if (gPartyObjects[i] != 0xFF) {
                object = &gFieldMap.objects[gPartyObjects[i]];
                object->state2.w |= 0x100;
                speed = object->speed;
                switch (gField.regroup[i].done) {
                case 0:
                    distance = length2((gField.regroup[i].pos.vx - object->x.w) >> 16, (gField.regroup[i].pos.vz - object->z.w) >> 16) << 4;
                    if (!(speed * 2 < distance)) {
                        Vec3 *goal = &gField.regroup[i].pos;

                        object->x.w = goal->vx;
                        object->y.w = goal->vy;
                        object->z.w = goal->vz;
                        object->motion = object->standMotion;
                        object->angle = gField.regroup[i].angle | 0x8000;
                        gField.regroup[i].done = 1;
                    } else {
                        way.vx = (gField.regroup[i].pos.vx - object->x.w) >> 16;
                        way.vy = (gField.regroup[i].pos.vy - object->y.w) >> 16;
                        way.vz = (gField.regroup[i].pos.vz - object->z.w) >> 16;
                        VectorNormal(&way, &unit);
                        object->x.w += unit.vx * speed;
                        object->y.w += unit.vy * speed;
                        object->z.w += unit.vz * speed;
                        object->motion = object->walkMotion;
                        object->angle = (-ratan2((gField.regroup[i].pos.vz - object->z.w) >> 16, (gField.regroup[i].pos.vx - object->x.w) >> 16) & 0xFFF) | 0x8000;
                    }
                    break;
                case 1:
                    object->motion = object->standMotion;
                    n++;
                    object->angle = gField.regroup[i].angle | 0x8000;
                    break;
                }
            } else {
                n++;
            }
        }
    }
    if (n == 3) {
        partyPlaceBeside();
        gField.bits.w &= ~0x10;
        gScriptObject->pc += 2;
    }
    gScriptWaits = 1;
}

/* Motions from 0x80 on are in the motion file: without one, the standing motion. */
s32 objectMotionNumber(FieldObject *object, s32 motion) {
    u16 stand;

    if (object->state.bit.hasMotionFile) {
        return motion;
    }
    if (!(motion & 0x80)) {
        return motion;
    }
    stand = object->standMotion;
    if (!(stand & 0x80)) {
        return (s16)stand;
    }
    return 1;
}

/* Command BF: Load the special motions of somebody in the party. The second call waits until they are there. */
void evPartyMotionsLoad(void) {
    s32 n, k, id;
    MotionFile *motions;

    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        if (busyAny() == -1) {
            gScriptWaits = 1;
            return;
        }
        n = scriptArgObject(2);
        if (n != 0xFF && (k = objectPartyPlace(n)) != -1) {
            if (gFieldMap.objects[n].state.bit.hasMotionFile) {
                filesWait(0);
                gFieldMap.objects[n].motion = gFieldMap.objects[n].standMotion;
                gFieldMap.objects[n].state2.w |= 0x100;
                actorStartMotion(gFieldMap.objects[n].actor, objectMotionNumber(&gFieldMap.objects[n], gFieldMap.objects[n].standMotion), 0);
                actorUpdateMotion(gFieldMap.objects[n].actor);
                if (gFieldMap.objects[n].state.bit.split) {
                    actorStartMotion(gFieldMap.objects[n].actor2, objectMotionNumber(&gFieldMap.objects[n], gFieldMap.objects[n].standMotion), 0);
                    actorUpdateMotion(gFieldMap.objects[n].actor2);
                }
                memFree(gFieldMap.objects[n].motionFile);
            }
            id = gSave.chars[gParty[k]].portrait + 0x795;
            gMotionsLoading = 1;
            filesWait(0);
            fileSetDirectory(5);
            gFieldMap.objects[n].motionFile = memAlloc(0x8000, 0, 2);
            gFieldMap.objects[n].state.bit.hasMotionFile = 1;
            fileLoad(id, gFieldMap.objects[n].motionFile, 0);
            gScriptObject->pc += 3;
        } else {
            gScriptWaits = 1;
            gScriptObject->pc += 5;
        }
    } else {
        if (gAreaIsSetUp != 0) {
            filesWait(0);
        }
        if (filesWait(1) != 0) {
            gScriptWaits = 1;
            return;
        }
        filesWait(0);
        n = scriptArgObject(-1);
        motions = gFieldMap.objects[n].motionFile;
        actorSetMoreMotions(gFieldMap.objects[n].actor, (void *)((s32)motions + motions->motions));
        scriptSetMore(gFieldMap.objects[n].actor, (u8 *)motions + motions->scripts);
        if (gFieldMap.objects[n].state.bit.split) {
            motions = gFieldMap.objects[n].motionFile;
            actorSetMoreMotions(gFieldMap.objects[n].actor2, (void *)((s32)motions + motions->motions));
            scriptSetMore(gFieldMap.objects[n].actor2, (u8 *)motions + motions->scripts);
        }
        gMotionsLoading = 0;
        gScriptObject->pc += 2;
    }
}

/* Command C0: Give the motions back. */
void evPartyMotionsFree(void) {
    s32 n;

    if (busyAny() == -1) {
        gScriptWaits = 1;
        return;
    }
    n = scriptArgObject(1);
    if (n != 0xFF) {
        FieldMap *g = &gFieldMap;

        if (g->objects[n].state.bit.hasMotionFile) {
            if (((u16)g->objects[n].lastMotion & 0x80) || g->objects[n].actor->blendTime != 0) {
                gScriptWaits = 1;
                return;
            }
            actorClearMoreMotions(g->objects[n].actor);
            if (g->objects[n].state.bit.split) {
                actorClearMoreMotions(g->objects[n].actor2);
            }
            memFree(g->objects[n].motionFile);
            g->objects[n].state.bit.hasMotionFile = 0;
        }
    }
    gScriptObject->pc += 2;
}

/* Command DD: Load more sounds; the second call waits. */
void evSoundsLoad(void) {
    s32 id;

    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        if (busyAny() == -1) {
            gScriptWaits = 1;
            return;
        }
        id = scriptArg(2) + 0x8B;
        filesWait(0);
        fileSetDirectory(10);
        fileLoad(id, gSoundsFile = memAlloc(fileSize(id), 0, 2), 0);
        fileSetDirectory(5);
        gSoundsLoading = 1;
        gScriptObject->pc += 4;
        return;
    }
    if (filesWait(1) != 0) {
        gScriptWaits = 1;
        return;
    }
    filesWait(0);
    instrumentsLoad(gSoundsFile, 1);
    memFree(gSoundsFile);
    gSoundsLoading = 0;
    gScriptObject->pc += 2;
}

/* Command C1: Load motions from a file by number. */
void evMotionFileLoad(void) {
    s32 id, k, size;
    MotionFile *h;

    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        if (busyAny() == -1) {
            gScriptWaits = 1;
            return;
        }
        id = scriptArgObject(2);
        k = scriptArg(3);
        if (!(k & 0x100)) {
            k = (k & 0xFF) + 0x7D6;
            size = 0xC000;
        } else {
            k = (k & 0xFF) + 0x795;
            size = 0x8000;
        }
        if (id != 0xFF) {
            if (gFieldMap.objects[id].state.bit.hasMotionFile) {
                gFieldMap.objects[id].motion = gFieldMap.objects[id].standMotion;
                gFieldMap.objects[id].state2.w |= 0x100;
                actorStartMotion(gFieldMap.objects[id].actor, objectMotionNumber(&gFieldMap.objects[id], gFieldMap.objects[id].standMotion), 0);
                actorUpdateMotion(gFieldMap.objects[id].actor);
                if (gFieldMap.objects[id].state.bit.split) {
                    actorStartMotion(gFieldMap.objects[id].actor2, objectMotionNumber(&gFieldMap.objects[id], gFieldMap.objects[id].standMotion), 0);
                    actorUpdateMotion(gFieldMap.objects[id].actor2);
                }
                memFree(gFieldMap.objects[id].motionFile);
            }
            gMotionsLoading = 1;
            filesWait(0);
            fileSetDirectory(5);
            gFieldMap.objects[id].motionFile = memAlloc(size, 0, 2);
            gFieldMap.objects[id].state.bit.hasMotionFile = 1;
            fileLoad(k, gFieldMap.objects[id].motionFile, 0);
            gScriptObject->pc += 5;
        } else {
            gScriptWaits = 1;
            gScriptObject->pc += 7;
        }
    } else {
        if (filesWait(1) != 0) {
            gScriptWaits = 1;
            return;
        }
        filesWait(0);
        id = scriptArgObject(-3);
        h = gFieldMap.objects[id].motionFile;
        actorSetMoreMotions(gFieldMap.objects[id].actor, (void *)((s32)h + h->motions));
        scriptSetMore(gFieldMap.objects[id].actor, (u8 *)h + h->scripts);
        if (gFieldMap.objects[id].state.bit.split) {
            h = gFieldMap.objects[id].motionFile;
            actorSetMoreMotions(gFieldMap.objects[id].actor2, (void *)((s32)h + h->motions));
            scriptSetMore(gFieldMap.objects[id].actor2, (u8 *)h + h->scripts);
        }
        gMotionsLoading = 0;
        gScriptObject->pc += 2;
    }
}

/* Command BE: Wait until the party stands still, but not longer than 240 frames. */
void evPartyWait(void) {
    s32 i, n;

    if (!((gFieldBits >> 3) & 1)) {
        if (gGathering == 0) {
            gGatherTimeLeft = 0xF0;
        } else {
            gGatherTimeLeft--;
        }
        gGathering = 1;
        for (i = 0, n = 0; i < 3; i++) {
            if (gPartyObjects[i] == 0xFF) {
                n++;
            } else if (gFieldMap.objects[gPartyObjects[i]].motion != 2) {
                if (gFieldMap.objects[gPartyObjects[i]].motion != 3) {
                    n++;
                }
            }
        }
        if (n == 3 || gGatherTimeLeft == 0) {
            gField.bits.w |= 0x10;
            gScriptObject->pc += 1;
            gGathering = 0;
        }
    }
    gScriptWaits = 1;
}

/* Command DF: Choose places for the party: the leader at x, z, the others behind. */
void evPartyPlaces(void) {
    SVECTOR floorPos, normal, unused; /* FAKE: `unused` sets the frame size */
    s16 r;
    s32 ang;
    s32 i = 0;
    s32 z;

    if (gField.bits.bit.gathers == 0) {
        gField.bits.bit.gathers = 1;
        gField.bits.bit.gatherRuns = 1;
        gGatherX = gFieldMap.objects[gField.leader].x.h.hi;
        gGatherZ = gFieldMap.objects[gField.leader].z.h.hi;
        r = scriptArg(6);
        gField.gather[2].angle = gField.gather[1].angle = gField.gather[0].angle = r;
        ang = r;
        gField.gather[2].n = gField.gather[1].n = gField.gather[0].n = gScriptCode[gScriptObject->pc + 8];
        gField.gather[0].x = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 5], 0x80);
        gField.gather[0].z = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40);
        gField.gather[1].x = ((gField.gather[0].x << 16) - (rcos(ang + 0x200) << 11)) >> 16;
        gField.gather[1].z = ((gField.gather[0].z << 16) + (rsin(ang + 0x200) << 11)) >> 16;
        gField.gather[2].x = ((gField.gather[0].x << 16) - (rcos(ang - 0x200) << 11)) >> 16;
        gField.gather[2].z = ((gField.gather[0].z << 16) + (rsin(ang - 0x200) << 11)) >> 16;
        for (; i < 3; i++) {
            if (gPartyObjects[i] != 0xFF) {
                gField.gather[i].state = 0;
                if (floorFind(gField.gather[i].x, gField.gather[i].z, &floorPos, (VECTOR *)&normal, gField.gather[i].n, 0) != -1) {
                    gField.gather[i].y = floorPos.vy;
                } else {
                    gField.gather[i].y = gFieldMap.objects[gField.leader].y.w >> 16;
                }
            } else {
                gField.gather[i].state = 1;
            }
        }
        {
            s16 one, gatherRuns;

            one = 1;
            gatherRuns = gField.bits.bit.gatherRuns;
            gField.gather[0].state = one;
            if (gatherRuns == 1) {
                gField.gather[2].state = gatherRuns;
                gField.gather[1].state = gatherRuns;
                asm volatile("" : : "r"(one)); /* FAKE: keeps `one` alive */
            }
        }
        gScriptObject->pc += 9;
    }
    gScriptWaits++;
}

/* Command 84: ... each with a place of its own. */
void evPartyPlacesEach(void) {
    FieldState *state;
    SVECTOR floorPos, normal, unused; /* FAKE: `unused` sets the frame size */
    s32 i;
    s16 one, gatherRuns;

    if (gField.bits.bit.gathers == 0) {
        gField.bits.bit.gathers = 1;
        gField.bits.bit.gatherRuns = 1;
        gGatherX = gMapObjects[gField.leader].x.h.hi;
        gGatherZ = gMapObjects[gField.leader].z.h.hi;
        gField.gather[0].x = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 0xD], 0x80);
        gField.gather[0].z = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 0xD], 0x40);
        gField.gather[1].x = scriptArgFlag(5, gScriptCode[gScriptObject->pc + 0xD], 0x20);
        gField.gather[1].z = scriptArgFlag(7, gScriptCode[gScriptObject->pc + 0xD], 0x10);
        gField.gather[2].x = scriptArgFlag(9, gScriptCode[gScriptObject->pc + 0xD], 0x8);
        gField.gather[2].z = scriptArgFlag(11, gScriptCode[gScriptObject->pc + 0xD], 0x4);
        gField.gather[0].angle = scriptArg(0xE);
        gField.gather[1].angle = scriptArg(0x10);
        gField.gather[2].angle = scriptArg(0x12);
        gField.gather[0].n = gScriptCode[gScriptObject->pc + 0x14];
        gField.gather[1].n = gScriptCode[gScriptObject->pc + 0x15];
        gField.gather[2].n = gScriptCode[gScriptObject->pc + 0x16];
        for (i = 0; i < 3; i++) {
            if (gPartyObjects[i] != 0xFF) {
                gField.gather[i].state = 0;
                floorFind(gField.gather[i].x, gField.gather[i].z, &floorPos, (VECTOR *)&normal, gField.gather[i].n, 0);
                gField.gather[i].y = floorPos.vy;
            } else {
                gField.gather[i].state = 1;
            }
        }
        state = &gField;
        one = 1;
        gatherRuns = state->bits.bit.gatherRuns;
        state->gather[0].state = one;
        if (gatherRuns == 1) {
            state->gather[2].state = gatherRuns;
            state->gather[1].state = gatherRuns;
            __asm__("" : : "r"(one)); /* FAKE: keeps the two constants 1 apart */
        }
        gScriptObject->pc += 0x17;
    }
    if (state) { /* FAKE: leaves no code, decides the delay slot of the first branch */
        i = 1;
    }
    gScriptWaits++;
}

/* Command 83: How far the picture scrolls. */
void evScrollLimits(void) {
    gField.maxX = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 9], 0x80);
    gField.minX = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 9], 0x40);
    gField.maxY = scriptArgFlag(5, gScriptCode[gScriptObject->pc + 9], 0x20);
    gField.minY = scriptArgFlag(7, gScriptCode[gScriptObject->pc + 9], 0x10);
    gScriptObject->pc += 10;
}

/* Command 26: Put the object at x, z, y. */
void evPlaceAt(void) {
    s32 v;
    FieldObject *object;

    gScriptObject->x.w = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 7], 0x80) << 16;
    gScriptObject->z.w = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 7], 0x40) << 16;
    v = scriptArgFlag(5, gScriptCode[gScriptObject->pc + 7], 0x20);
    object = gScriptObject;
    object->flags |= 0x40;
    object->y.w = v << 16;
    v = object->y.w;
    if (gAreaIsSetUp != 0) {
        objectToFloor(gScriptObjectIndex, 0);
    } else if (object->state.bit.groundInAir) {
        objectFindFloor(gScriptObjectIndex, 0);
    }
    gScriptObject->y.w = v;
    gScriptObject->state.w |= 0x10000;
    gScriptObject->pc += 8;
}

/* Command 25: Put it at x, z on a floor. */
void evPlaceOnFloor(void) {
    gScriptObject->x.w = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 5], 0x80) << 16;
    gScriptObject->z.w = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40) << 16;
    gScriptObject->flags &= ~0x40;
    objectToFloor(gScriptObjectIndex, scriptArg(6));
    gScriptObject->state.w |= 0x10000;
    gScriptObject->pc += 8;
}

/* Command 22: variable = sine * number */
void evVarSin(void) {
    s32 v = scriptArgU16(1) & 0xFFFF;
    s32 angle = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 7], 0x40);
    s32 size = scriptArgFlag(5, gScriptCode[gScriptObject->pc + 7], 0x20);

    variableSet(v, (rsin(angle) * size) >> 12);
    gScriptObject->pc += 8;
}

/* Command FE 78: Play music with a volume. */
void evSongPlayVolume(void) {
    s32 song;

    if (gAreaIsSetUp != 0) {
        gSongVolume = scriptArg(3);
        gAreaSongWanted = 1;
        gAreaSongVolume = scriptArg(1);
        gScriptObject->pc += 5;
        return;
    }
    if (busyAny() == -1) {
        gScriptWaits = 1;
        gScriptObject->pc--;
        return;
    }
    song = scriptArg(1);
    gSongInPieces = 1;
    if (songChangeVolume(song, 0, 0, scriptArg(3)) == 0) {
        gCommandsLeft++;
        gScriptObject->pc += 5;
        return;
    }
    gScriptWaits = 1;
    gScriptObject->pc--;
}

/* Command 88: Play music. 0xFF: none. */
void evSongPlay(void) {
    s32 song;

    if (gAreaIsSetUp != 0) {
        gSongVolume = 0x7F;
        gAreaSongWanted = 1;
        gAreaSongVolume = scriptArg(1);
        gScriptObject->pc += 3;
        return;
    }
    if (busyAny() != -1) {
        song = scriptArg(1);
        if (song != 0xFF) {
            s32 r = songNeedsPieces(song);

            if (r == 1) {
                gSongInPieces = r;
            }
        }
        if (songChange(song, 0, 0) == 0) {
            gCommandsLeft++;
            gScriptObject->pc += 3;
            return;
        }
    }
    gScriptWaits = 1;
}

/* Command 89: Load music for later. */
void evSongLoad(void) {
    if (busyAny() != -1 && songChange(scriptArg(1), 0, 0) == 0) {
        gScriptObject->pc += 5;
    } else {
        gScriptWaits = 1;
    }
}

/* Command 8A: Wait until no music is being loaded. */
void evSongWait(void) {
    if (gSongChangeStep == -1) {
        gScriptObject->pc++;
        return;
    }
    gScriptWaits = 1;
}

/* Command 87: Color of the water. */
void evWaterColor(void) {
    gField.waterColor.r = scriptArg(1);
    gField.waterColor.g = scriptArg(3);
    gField.waterColor.b = scriptArg(5);
    gScriptObject->pc += 7;
}

/* Command 23: variable = cosine * number */
void evVarCos(void) {
    s32 v = scriptArgU16(1) & 0xFFFF;
    s32 angle = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 7], 0x40);
    s32 size = scriptArgFlag(5, gScriptCode[gScriptObject->pc + 7], 0x20);

    variableSet(v, (rcos(angle) * size) >> 12);
    gScriptObject->pc += 8;
}

/* Command 8B: Radius and height of the object. */
void evObjectSize(void) {
    gScriptObject->radius = scriptArg(1);
    gScriptObject->height = scriptArg(3);
    gScriptObject->pc += 5;
}

/* Command 8C: It is a box, this wide and long. */
void evObjectBox(void) {
    gScriptObject->width = scriptArg(1);
    gScriptObject->length = scriptArg(3);
    gScriptObject->pc += 5;
}

/* Command 8D: Whether it is in the way: 0: yes, 1: no; 2 and 3: with flag 0x1000 too, to talk to it from any side. */
void evObjectSolid(void) {
    FieldObject *object = gScriptObject;

    switch (gScriptCode[object->pc + 1]) {
    case 0:
        object->flags |= 0x200;
        break;
    case 1:
        object->flags &= ~0x200;
        break;
    case 2:
        object->flags |= 0x1200;
        break;
    case 3:
        object->flags &= ~0x1200;
        break;
    }
    gScriptObject->pc += 2;
}

/* Command 92: Make a layer of the background semitransparent. */
void evLayerStp(void) {
    s32 b = gScriptCode[gScriptObject->pc + 1];
    s32 id = scriptArg(2);
    s32 i, j;

    DrawSync(0);
    for (i = 0; i < gFieldMap.nruns; i++) {
        if (gFieldMap.runLayer[i] == id) {
            for (j = gFieldMap.runStart[i]; j < gFieldMap.runStart[i + 1]; j++) {
                SetSemiTrans(&gFieldMap.tiles[j].p[0].sprite, b);
                SetSemiTrans(&gFieldMap.tiles[j].p[1].sprite, b);
            }
        }
    }
    gScriptObject->pc += 4;
}

/* Command C3: variables = how far the picture has scrolled */
void evGetScroll(void) {
    variableSet(scriptArgU16(1), gLayerScroll[0]);
    variableSet(scriptArgU16(3), gLayerScroll[1]);
    gScriptObject->pc += 5;
}

/* Command C2: Color of a layer. */
void evLayerColor(void) {
    s32 id = scriptArg(1);
    s32 r = scriptArg(3);
    s32 g = scriptArg(5);
    s32 b = scriptArg(7);
    s32 i, j;

    gField.colors[id].r = r;
    gField.colors[id].g = g;
    gField.colors[id].b = b;
    DrawSync(0);
    for (i = 0; i < gFieldMap.nruns; i++) {
        if (gFieldMap.runLayer[i] == id) {
            for (j = gFieldMap.runStart[i]; j < gFieldMap.runStart[i + 1]; j++) {
                gFieldMap.tiles[j].p[0].sprite.r0 = r;
                gFieldMap.tiles[j].p[0].sprite.g0 = g;
                gFieldMap.tiles[j].p[0].sprite.b0 = b;
                gFieldMap.tiles[j].p[1].sprite.r0 = r;
                gFieldMap.tiles[j].p[1].sprite.g0 = g;
                gFieldMap.tiles[j].p[1].sprite.b0 = b;
            }
        }
    }
    gScriptObject->pc += 9;
    gScriptWaits = 1;
}

/* Command 91: Switch bit 5 of the state; nobody has been found that reads it. */
void evStateBit5(void) {
    gField.bits.bit.movieEffect = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command 8F: Let the picture move in waves. */
void evWavesStart(void) {
    wavesStart(0);
    gScriptObject->pc += 0x11;
}

/* Command 90: Waves in the picture: let them become flat, wait for it, stop them, begin. */
void evWavesControl(void) {
    switch (gScriptCode[gScriptObject->pc + 1]) {
    case 0:
        wavesChange(0, 0, 0, 0, 0, 0, scriptArg(2));
        gField.wavesEnd = 1;
        gScriptObject->pc += 4;
        break;
    case 1:
        if (gField.waves == 0) {
            gScriptObject->pc += 2;
        }
        break;
    case 2:
        gField.waves = 0;
        DrawSync(0);
        gScriptObject->pc += 2;
        break;
    case 3:
        DrawSync(0);
        wavesStop();
        gScriptObject->pc += 2;
        break;
    }
    gScriptWaits = 1;
}
