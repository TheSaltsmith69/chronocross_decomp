#include "field.h"
#include "ov_field/field_parts.h"

/* Commands of the field scripts: models of the party, somebody joins or leaves. */

/* Look for a free place in the party. -1: none, or already in it. */
s32 partyFindFree(s32 character, s32 *slot) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (gParty[i] == character) {
            return -1;
        }
        if (gParty[i] == 0xFF) {
            *slot = i;
            return 0;
        }
    }
    return -1;
}

/* Begin to load the model and the texture of somebody in the party. */
void partyModelLoad(s32 character, s32 slot) {
    s32 size;

    fileSetDirectory(5);
    filesWait(0);
    gCharFileLoads[0].file = gSave.chars[gParty[slot]].portrait * 2 + 2;
    gCharFileLoads[0].dst = gPartyModelFiles[slot] = memAlloc(0x8800, 1, 2);
    size = fileSize(gSave.chars[gParty[slot]].portrait * 2 + 3);
    gCharFileLoads[1].file = gSave.chars[gParty[slot]].portrait * 2 + 3;
    gCharFileLoads[1].dst = gPartyMotionFiles[slot] = memAlloc(size, 1, 2);
    gCharFileLoads[2].dst = 0;
    gCharFileLoads[2].file = 0;
    fileListLoad(gCharFileLoads, 0);
    gLoadingCharacter = character;
    gLoadingSlot = slot;
}

/* Command D9: Give a character another model (clothes, for example). The second part waits for it. */
void evCharModel(void) {
    s32 portrait, character, slot;
    Character *entry;

    if (busyAny() == -1) {
        gScriptWaits = 1;
        return;
    }
    portrait = scriptArg(3);
    character = scriptCharNumber(scriptArg(1));
    if (character != 0xFF) {
        {
            Character *base = gSave.chars; /* FAKE: `entry = &gSave.chars[character]` */

            entry = base + character;
        }
        if (entry->portrait != portrait) {
            slot = charPartyPlace(character);
            if (slot != -1) {
                if (gPartyModelLoading == 0) {
                    entry->portrait = portrait;
                    DrawSync(0);
                    gPartyModelLoading = 1;
                    partyModelLoad(character, slot);
                    gScriptWaits = 1;
                    gScriptObject->pc += 5;
                } else {
                    gScriptWaits = 1;
                }
                return;
            }
            entry->portrait = portrait;
        }
    }
    gScriptObject->pc += 6;
}

/* Command DB: variable = number of the model of a character */
void evVarCharModel(void) {
    s32 i = scriptCharNumber(scriptArg(1));
    s32 v = 0;

    if (i != 0xFF) {
        v = gSave.chars[i].portrait;
    }
    variableSet(scriptArgU16(3), v);
    gScriptObject->pc += 5;
}

/* Command 7B: Put a character into the party. */
void evPartyAdd(void) {
    s32 newMember, slot;

    if (busyAny() != -1 && gPartyModelLoading == 0) {
        filesWait(0);
        newMember = scriptArg(1);
        if (newMember < 0x2C) {
            charJoin(newMember);
            if (partyFindFree(newMember, &slot) == 0) {
                gPartyModelLoading = 1;
                gParty[slot] = newMember;
                partyModelLoad(newMember, slot);
                gScriptObject->pc += 3;
                return;
            }
        }
        gScriptObject->pc += 4;
    } else {
        gScriptWaits = 1;
    }
}

/* Width and height of the model. */
void objectSizeFromModel(Actor *actor, FieldObject *object) {
    s16 size[4];

    actorGetModelSize(actor, size);
    if (size[0] < size[2]) {
        object->modelWidth = size[2];
    } else {
        object->modelWidth = size[0];
    }
    object->modelHeight = size[1];
}

/* Somebody new in the party: start the object that says (with command 0E) that it is this character anew, at the leader's place. */
void partyObjectStart(s32 character) {
    s32 i, pc, oldObject, oldPc, old6478;
    FieldObject *old;

    if (gAreaIsSetUp == 0) {
        old6478 = gScriptStops;
        old = gScriptObject;
        oldPc = old->pc;
        oldObject = gScriptObjectIndex;
        for (i = 0; i < gFieldMap.nobjects; i++) {
            gScriptObject = &gFieldMap.objects[i];
            gScriptObjectIndex = i;
            pc = scriptGetEntry(i, 0);
            gScriptObject->pc = pc;
            if (gScriptCode[pc] == 0xE && scriptCharNumber(gScriptCode[pc + 1]) == character) {
                objectReset(i, 1);
                gScriptObject = &gFieldMap.objects[i];
                gScriptObjectIndex = i;
                pc = scriptGetEntry(i, 2);
                gScriptObject->pc = pc;
                if (gScriptCode[pc] == 0) {
                    gScriptObject->flags |= 8;
                }
                pc = scriptGetEntry(i, 3);
                gScriptObject->pc = pc;
                if (gScriptCode[pc] == 0) {
                    gScriptObject->flags |= 4;
                }
                gScriptObject->pc = scriptGetEntry(i, 0);
                gScriptStops = 0;
                gJoinsInArea = 1;
                scriptRunCommands(0xFFFF);
                gScriptObject->x.w = gFieldMap.objects[gField.leader].x.w;
                gScriptObject->y.w = gFieldMap.objects[gField.leader].y.w;
                gScriptObject->z.w = gFieldMap.objects[gField.leader].z.w;
                gScriptObject->normal.vx = gFieldMap.objects[gField.leader].normal.vx;
                gScriptObject->normal.vy = gFieldMap.objects[gField.leader].normal.vy;
                gScriptObject->normal.vz = gFieldMap.objects[gField.leader].normal.vz;
                gScriptObject->ground = gFieldMap.objects[gField.leader].ground;
                gScriptObject->triangle = gFieldMap.objects[gField.leader].triangle;
                gScriptObject->walkAngle = gFieldMap.objects[gField.leader].walkAngle;
                gScriptObject->angle = gFieldMap.objects[gField.leader].angle;
                gScriptObject->lookAngle = gFieldMap.objects[gField.leader].lookAngle;
                gJoinsInArea = 0;
                break;
            }
        }
        gScriptStops = old6478;
        gScriptObject = old;
        old->pc = oldPc;
        gScriptObjectIndex = oldObject;
    }
}

/* Make an actor from a model. */
Actor *actorMakeFixed(void *model, s32 mode) {
    Actor *actor = memAlloc(0x1000, mode, 2);

    actorCreateAt(model, actor, (u8 *)actor + 0x1000);
    return actor;
}

/* Give an object the model of somebody in the party. */
void objectSetPartyModel(FieldObject *object, s32 slot) {
    Actor *actor;

    actor = actorMakeFixed(gCharSlots[slot].model, 0);
    object->actor = actor;
    actorClearFlags(actor, ACTOR_SHADOW);
    actorSetTexture(object->actor, 1, 0, gCharSlots[slot].x, gCharSlots[slot].y);
    actorSetClut(object->actor, gCharSlots[slot].clutX, gCharSlots[slot].clutY);
    actorStartMotion(object->actor, objectMotionNumber(object, object->standMotion), 0);
    actorUpdateMotion(object->actor);
    actorBoneMatrices(object->actor);
    gParentMatrix = (MATRIX *)object;
    actorWorldMatrices(object->actor);
    objectSizeFromModel(object->actor, object);
    object->lastMotion = -1;
    object->unused26D = 0;
    object->state2.w |= 0x100;
    object->flags &= ~0x4000;
    object->character = gParty[slot];
    object->speaker = gParty[slot];
    if (object->state.bit.split) {
        if (!((object->state.w >> 28) & 1)) {
            actor = actorMakeFixed(gCharSlots[slot].model, 0);
            object->actor2 = actor;
            actorClearFlags(actor, ACTOR_SHADOW);
            actorSetTexture(object->actor2, 1, 0, gCharSlots[slot].x, gCharSlots[slot].y);
            actorSetClut(object->actor2, gCharSlots[slot].clutX, gCharSlots[slot].clutY);
        } else {
            actor = actorCreate(gAreaModels[object->model2].model, 0);
            object->actor2 = actor;
            actorClearFlags(actor, ACTOR_SHADOW);
            actorSetTexture(object->actor2, 1, 0, gAreaModels[object->model2].x, gAreaModels[object->model2].y);
            actorSetClut(object->actor2, gAreaModels[object->model2].clutX, gAreaModels[object->model2].clutY);
        }
        actorSetFlags(object->actor2, object->surfaceAxis);
        actorStartMotion(object->actor2, objectMotionNumber(object, object->standMotion), 0);
        actorUpdateMotion(object->actor2);
        actorBoneMatrices(object->actor2);
        gParentMatrix = (MATRIX *)object;
        actorWorldMatrices(object->actor2);
    }
}

/* Command DA: The second part of D9: wait until the model is there, then use it. */
void evCharModelWait(void) {
    s32 n, place;

    if (filesWait(1) == 0) {
        filesWait(0);
        partyActorsFree(gLoadingSlot);
        *(CharModel *)gCharSlots[gLoadingSlot].model = *(CharModel *)gPartyModelFiles[gLoadingSlot];
        memFree(gPartyModelFiles[gLoadingSlot]);
        imageClutLoad(gPartyMotionFiles[gLoadingSlot], gCharSlots[gLoadingSlot].x, gCharSlots[gLoadingSlot].y, gCharSlots[gLoadingSlot].clutX, gCharSlots[gLoadingSlot].clutY);
        memFree(gPartyMotionFiles[gLoadingSlot]);
        partyModelReady(gLoadingSlot);
        gScriptObject->pc -= 5;
        n = scriptCharNumber(scriptArg(1));
        if (n != 0xFF) {
            place = charPartyPlace(n);
            if (place != -1 && gPartyObjects[place] != 0xFF) {
                objectSetPartyModel(&gMapObjects[gPartyObjects[place]], place);
            }
        }
        gPartyModelLoading = 0;
        gScriptObject->pc += 6;
    } else {
        gScriptWaits = 1;
    }
}

/* Command 7C: The second part of 7B: wait until the model is there, then bring the character into the area. */
void evPartyAddWait(void) {
    if (gAreaIsSetUp != 0) {
        filesWait(0);
    }
    if (filesWait(1) == 0) {
        filesWait(0);
        *(CharModel *)gCharSlots[gLoadingSlot].model = *(CharModel *)gPartyModelFiles[gLoadingSlot];
        memFree(gPartyModelFiles[gLoadingSlot]);
        imageClutLoad(gPartyMotionFiles[gLoadingSlot], gCharSlots[gLoadingSlot].x, gCharSlots[gLoadingSlot].y, gCharSlots[gLoadingSlot].clutX, gCharSlots[gLoadingSlot].clutY);
        memFree(gPartyMotionFiles[gLoadingSlot]);
        partyModelReady(gLoadingSlot);
        partyObjectStart(gLoadingCharacter);
        partyPlaceBeside();
        gScriptObject->pc += 1;
        gPartyModelLoading = 0;
    } else {
        gScriptWaits = 1;
    }
}

/* Take the actors away from the object of somebody in the party. */
void partyActorsFree(s32 slot) {
    s32 object = gPartyObjects[slot];

    if (object == 0xFF) {
        return;
    }
    if (gFieldMap.objects[object].flags & 0x4000) {
        return;
    }
    gFieldMap.objects[object].motion = gFieldMap.objects[object].standMotion;
    gFieldMap.objects[object].state2.w |= 0x100;
    if (gFieldMap.objects[object].state.bit.hasMotionFile) {
        actorStartMotion(gFieldMap.objects[object].actor, objectMotionNumber(&gFieldMap.objects[object], gFieldMap.objects[object].standMotion), 0);
        actorUpdateMotion(gFieldMap.objects[object].actor);
        actorClearMoreMotions(gFieldMap.objects[object].actor);
    }
    actorFree(gFieldMap.objects[object].actor);
    if (gFieldMap.objects[object].state.bit.split) {
        if (gFieldMap.objects[object].state.bit.hasMotionFile) {
            actorStartMotion(gFieldMap.objects[object].actor2, objectMotionNumber(&gFieldMap.objects[object], gFieldMap.objects[object].standMotion), 0);
            actorUpdateMotion(gFieldMap.objects[object].actor2);
            actorClearMoreMotions(gFieldMap.objects[object].actor2);
        }
        actorFree(gFieldMap.objects[object].actor2);
    }
    if (gFieldMap.objects[object].state.bit.hasMotionFile) {
        memFree(gFieldMap.objects[object].motionFile);
    }
    gFieldMap.objects[object].state.w &= ~0x1000;
    gFieldMap.objects[object].flags |= 0x4000;
}

/* Make the model at a place ready ... */
void partyModelReady(s32 slot) {
    actorFileToPointers(gCharSlots[slot].model);
    actorFileMoveUvDown(gCharSlots[slot].model, 0, gCharSlots[slot].y);
}

/* ... undo it, so that it can be moved. */
void partyModelUnready(s32 slot) {
    actorFileMoveUvUp(gCharSlots[slot].model, 0, gCharSlots[slot].y);
    actorFileToOffsets(gCharSlots[slot].model);
}

/* Move the model and texture of one party member to another place. */
void partyModelMove(s32 to, s32 from) {
    if (gParty[to] != 0xFF) {
        partyModelUnready(to);
    }
    if (gParty[from] != 0xFF) {
        partyModelUnready(from);
        *(CharModel *)gCharSlots[to].model = *(CharModel *)gCharSlots[from].model;
        vramMove(gCharSlots[from].x, gCharSlots[from].y, 0x40, 0x80, gCharSlots[to].x, gCharSlots[to].y);
        vramMove(gCharSlots[from].clutX, gCharSlots[from].clutY, 0x100, 1, gCharSlots[to].clutX, gCharSlots[to].clutY);
        partyModelReady(to);
    }
}

/* Exchange them. */
void partyModelsExchange(s32 one, s32 other) {
    void *buf;

    buf = memAlloc(0x4000, 0, 2);
    vramStore(gCharSlots[other].x, gCharSlots[other].y, 0x40, 0x80, buf);
    vramMove(gCharSlots[one].x, gCharSlots[one].y, 0x40, 0x80, gCharSlots[other].x, gCharSlots[other].y);
    vramLoad(gCharSlots[one].x, gCharSlots[one].y, 0x40, 0x80, buf);
    vramStore(gCharSlots[other].clutX, gCharSlots[other].clutY, 0x100, 1, buf);
    vramMove(gCharSlots[one].clutX, gCharSlots[one].clutY, 0x100, 1, gCharSlots[other].clutX, gCharSlots[other].clutY);
    vramLoad(gCharSlots[one].clutX, gCharSlots[one].clutY, 0x100, 1, buf);
    memFree(buf);
    buf = memAlloc(0x8800, 0, 2);
    *(CharModel *)buf = *(CharModel *)gCharSlots[other].model;
    *(CharModel *)gCharSlots[other].model = *(CharModel *)gCharSlots[one].model;
    *(CharModel *)gCharSlots[one].model = *(CharModel *)buf;
    memFree(buf);
}

/* Exchange two characters of the party. */
void partyExchange(s32 one, s32 other) {
    s32 t;
    u16 h;

    if (gParty[other] != 0xFF) {
        h = gSave.story[one + 0xB8];
        gSave.story[one + 0xB8] = gSave.story[other + 0xB8];
        gSave.story[other + 0xB8] = h;
        gScriptVars[0xB8] = gSave.story[0xB8];
        gScriptVars[0xB9] = gSave.story[0xB9];
        gScriptVars[0xBA] = gSave.story[0xBA];
        partyModelUnready(other);
        partyModelUnready(one);
        partyModelsExchange(other, one);
        partyModelReady(one);
        partyModelReady(other);
        t = gFieldMap.objects[gPartyObjects[other]].model2;
        gFieldMap.objects[gPartyObjects[other]].model2 = gFieldMap.objects[gPartyObjects[one]].model2;
        gFieldMap.objects[gPartyObjects[one]].model2 = t;
        t = gFieldMap.objects[gPartyObjects[other]].state.bit.ownModel2;
        gFieldMap.objects[gPartyObjects[other]].state.bit.ownModel2 = gFieldMap.objects[gPartyObjects[one]].state.bit.ownModel2;
        gFieldMap.objects[gPartyObjects[one]].state.bit.ownModel2 = t;
    }
}

/* The object of somebody in the party goes away. */
void partyObjectRemove(s32 slot) {
    if (gPartyObjects[slot] != 0xFF) {
        objectReset(gPartyObjects[slot], 1);
        gMapObjects[gPartyObjects[slot]].flags |= 0x10;
        gPartyObjects[slot] = 0xFF;
    }
}

/* Put the object of one party member where that of another is. */
void partyObjectPlaceAt(s32 who, s32 other) {
    if (other == 0xFF || who == 0xFF) {
        return;
    }
    gFieldMap.objects[gPartyObjects[who]].x.w = gFieldMap.objects[gPartyObjects[other]].x.w;
    gFieldMap.objects[gPartyObjects[who]].y.w = gFieldMap.objects[gPartyObjects[other]].y.w;
    gFieldMap.objects[gPartyObjects[who]].z.w = gFieldMap.objects[gPartyObjects[other]].z.w;
    gFieldMap.objects[gPartyObjects[who]].ground = gFieldMap.objects[gPartyObjects[other]].ground;
    gFieldMap.objects[gPartyObjects[who]].triangle = gFieldMap.objects[gPartyObjects[other]].triangle;
    gFieldMap.objects[gPartyObjects[who]].walkAngle = gFieldMap.objects[gPartyObjects[other]].walkAngle;
    gFieldMap.objects[gPartyObjects[who]].angle = gFieldMap.objects[gPartyObjects[other]].angle;
    gFieldMap.objects[gPartyObjects[who]].lookAngle = gFieldMap.objects[gPartyObjects[other]].lookAngle;
}

/* Command 7D: Take a character out of the party; those behind move up. */
void evPartyRemove(void) {
    s32 n, *partyObjects;

    if (gPartyModelLoading == 0) {
        n = charPartyPlace(scriptCharNumber(gScriptCode[gScriptObject->pc + 1]));
        if (gAreaIsSetUp != 0) {
            switch (n) {
            case 0:
                partyModelMove(0, 1);
                gParty[0] = gParty[1];
                gParty[1] = 0xFF;
                partyModelMove(1, 2);
                gParty[1] = gParty[2];
                gParty[2] = 0xFF;
                break;
            case 1:
                partyModelMove(1, 2);
                gParty[1] = gParty[2];
                gParty[2] = 0xFF;
                break;
            case 2:
                partyModelUnready(2);
                gParty[2] = 0xFF;
                break;
            }
        } else if (n != -1) {
            DrawSync(0);
            partyObjects = gPartyObjects;
            switch (n) {
            case 0:
                partyActorsFree(0);
                partyActorsFree(1);
                partyActorsFree(2);
                partyModelMove(0, 1);
                gParty[0] = gParty[1];
                gParty[1] = 0xFF;
                partyModelMove(1, 2);
                gParty[1] = gParty[2];
                gParty[2] = 0xFF;
                if (partyObjects[1] == 0xFF) {
                    partyObjectRemove(0);
                } else {
                    objectSetPartyModel(&gFieldMap.objects[partyObjects[0]], 0);
                    if (partyObjects[2] == 0xFF) {
                        partyObjectRemove(1);
                    } else {
                        objectSetPartyModel(&gFieldMap.objects[partyObjects[1]], 1);
                        partyObjectPlaceAt(1, 2);
                        partyObjectRemove(2);
                    }
                }
                break;
            case 1:
                partyActorsFree(1);
                partyActorsFree(2);
                partyModelMove(1, 2);
                gParty[1] = gParty[2];
                gParty[2] = 0xFF;
                if (partyObjects[2] == 0xFF) {
                    partyObjectRemove(1);
                } else {
                    objectSetPartyModel(&gFieldMap.objects[partyObjects[1]], 1);
                    partyObjectPlaceAt(1, 2);
                    partyObjectRemove(2);
                }
                break;
            case 2:
                partyActorsFree(2);
                partyModelUnready(2);
                gParty[2] = 0xFF;
                partyObjectRemove(2);
                break;
            }
        }
        gScriptObject->pc += 2;
    } else {
        gScriptWaits = 1;
    }
}

/* Command 7A: If an object stands on this kind of floor. */
void evIfOnGround(void) {
    s32 i = scriptArgObject(1);

    if (i != 0xFF && scriptArg(2) == gFieldMap.triangles[gFieldMap.objects[i].triangle].ground) {
        gScriptObject->pc += 6;
    } else {
        gScriptObject->pc = scriptArgU16(4);
    }
}

/* Command 79: If an object is nearer than n. */
void evIfNear(void) {
    s32 i = scriptArgObject(1);

    if (i != 0xFF) {
        FieldObject *other = &gMapObjects[i];
        FieldObject *self = gScriptObject;
        s32 distance = length3(self->x.h.hi - other->x.h.hi, self->y.h.hi - other->y.h.hi, self->z.h.hi - other->z.h.hi);

        if (distance < scriptArg(2)) {
            gScriptObject->pc += 6;
            return;
        }
    }
    gScriptObject->pc = scriptArgU16(4);
}

/* Command D8: ... and in front, up to this angle to each side. */
void evIfNearInFront(void) {
    s32 n = scriptArgObject(1);

    if (n != 0xFF) {
        FieldObject *object = &gMapObjects[n];
        s32 distance = length3(gScriptObject->x.h.hi - object->x.h.hi, gScriptObject->y.h.hi - object->y.h.hi, gScriptObject->z.h.hi - object->z.h.hi);

        if (distance < scriptArg(2)) {
            s32 ang, lim;
            s32 dx = object->x.h.hi - gScriptObject->x.h.hi;

            ang = (-ratan2(object->z.h.hi - gScriptObject->z.h.hi, dx) - 0x400) & 0xFFF;
            ang = (ang - gScriptObject->lookAngle) & 0xFFF;
            lim = scriptArg(4);
            if (ang < lim || (-lim & 0xFFF) < ang) {
                gScriptObject->pc += 8;
                return;
            }
        }
    }
    gScriptObject->pc = scriptArgU16(6);
}
