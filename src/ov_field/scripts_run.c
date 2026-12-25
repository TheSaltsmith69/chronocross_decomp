#include "field.h"
#include "ov_field/field_parts.h"

/* Running the scripts of all objects. */

/* Does any object hold the leader? */
void leaderHeldCheck(void) {
    s32 i;

    gField.bits.bit.leaderHeld = 0;
    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (!(gFieldMap.objects[i].flags & 0x10)) {
            gField.bits.bit.leaderHeld |= gFieldMap.objects[i].state.bit.holdsLeader;
        }
    }
}

/* Run the scripts of all objects for this frame. Of the scripts of an object the one with the lowest priority number runs, up to 8 commands; script 1 if there is none. */
void scriptsRunAll(void) {
    s32 i, j, m;

    gLeaderZone = -1;
    gFluAngle += (rand() & 0x1F) + 0x20;
    leaderHeldCheck();
    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (i == gPartyObjects[0] || i == gPartyObjects[1] || i == gPartyObjects[2]) {
            gFieldMap.objects[i].flags &= 0xFFF7FF3F;
        } else {
            gFieldMap.objects[i].flags &= 0xFFF7FF7F;
        }
        {
            FieldObject *q = (FieldObject *)(i * sizeof(FieldObject) + (s32)gFieldMap.objects); /* FAKE: &gFieldMap.objects[i] */

            q->state.bit.backwards = 0;
            q->state.bit.running = 0;
        }
        gFieldMap.objects[i].lastY = gFieldMap.objects[i].y.w;
        gFieldMap.objects[i].shadowY = gFieldMap.objects[i].y.w >> 16;
    }
    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (!(gFieldMap.objects[i].flags & 0x10)) {
            if (gField.bits.bit.gathers == 0 || (i != gPartyObjects[0] && i != gPartyObjects[1] && i != gPartyObjects[2])) {
                gScriptObject = &gFieldMap.objects[i];
                gScriptObjectIndex = i;
                m = 15;
                for (j = 0; j < 8; j++) {
                    if (gScriptObject->scripts[j].priority <= m) {
                        m = gScriptObject->scripts[j].priority;
                        gScriptObject->slot = j;
                    }
                }
                if (m == 15) {
                    gScriptObject->scripts[0].pc = scriptGetEntry(i, 1);
                    gScriptObject->scripts[0].priority = 7;
                    gScriptObject->slot = 0;
                }
                gScriptObject->pc = gScriptObject->scripts[gScriptObject->slot].pc;
                gScriptStops = 1;
                if (gScriptObject->state.bit.usesKeyItem == 1 && gScriptObject->scripts[gScriptObject->slot].entry == 2) {
                    gScriptObject->state.bit.usesKeyItem = 0;
                }
                scriptRunCommands(8);
                gScriptObject->scripts[gScriptObject->slot].pc = gScriptObject->pc;
            }
        }
    }
    leaderHeldCheck();
}

/* A new area: start the scripts of all objects (script 0 runs until it ends) and place the party. */
void scriptsStartArea(void) {
    s32 i, object;

    gField.leader = 0;
    gJoinsInArea = 0;
    gPartyObjects[0] = gPartyObjects[1] = gPartyObjects[2] = 0xFF;
    gFrames = 0x20;
    gAreaIsNew = 1;
    for (i = 0; i < gFieldMap.nobjects; i++) {
        gScriptObjectIndex = i;
        gScriptObject = &gFieldMap.objects[i];
        gScriptObject->pc = scriptGetEntry(i, 2);
        if (gScriptCode[gScriptObject->pc] == 0 || i == 0) {
            gScriptObject->flags |= 8;
        }
        gScriptObject->pc = scriptGetEntry(i, 3);
        if (gScriptCode[gScriptObject->pc] == 0 || i == 0) {
            gScriptObject->flags |= 4;
        }
        gScriptObject->pc = scriptGetEntry(i, 0);
    }
    for (i = 0; i < gFieldMap.nobjects; i++) {
        gScriptObjectIndex = i;
        gScriptStops = 0;
        gScriptObject = &gFieldMap.objects[i];
        scriptRunCommands(0xFFFF);
        if (gFieldMap.objects[i].motion == -1) {
            gFieldMap.objects[i].motion = gFieldMap.objects[i].standMotion;
            gFieldMap.objects[i].state2.w |= 0x100;
        }
        gFieldMap.objects[i].lookAngle = gFieldMap.objects[i].angle - 0x400;
        objectBoxCorners(i, gFieldMap.objects[i].width, gFieldMap.objects[i].length, gFieldMap.objects[i].lookAngle);
    }
    if (gField.leader == 0) {
        for (i = 0; i < 3; i++) {
            if (gPartyObjects[i] != 0xFF) {
                gField.leader = gPartyObjects[i];
                gFieldMap.objects[gPartyObjects[i]].flags |= 1;
                break;
            }
        }
    }
    if (gAreaIsNew) {
        scrollStep(0);
        partyPlaceBeside();
        return;
    }
    gField.trailEnd[0] = gField.trailEnd[1] = 0;
    for (i = 0; i < 8; i++) {
        object = gField.watched[i];
        if (object != -1) {
            gFieldMap.objects[object].x.w = variableGet(i * 6 + 0x300) << 16;
            gFieldMap.objects[object].z.w = variableGet(i * 6 + 0x302) << 16;
            gFieldMap.objects[object].angle = variableGet(i * 6 + 0x304);
            objectToFloor(object, 0);
        }
    }
    if (gPartyObjects[1] != 0xFF && gFieldMap.objects[gPartyObjects[1]].triangle == 0) {
        gFieldMap.objects[gPartyObjects[1]].y.w = gFieldMap.objects[gField.leader].y.w;
        gFieldMap.objects[gPartyObjects[1]].ground = gFieldMap.objects[gField.leader].ground;
        gFieldMap.objects[gPartyObjects[1]].triangle = gFieldMap.objects[gField.leader].triangle;
    }
    if (gPartyObjects[2] != 0xFF && gFieldMap.objects[gPartyObjects[2]].triangle == 0) {
        gFieldMap.objects[gPartyObjects[2]].y.w = gFieldMap.objects[gField.leader].y.w;
        gFieldMap.objects[gPartyObjects[2]].ground = gFieldMap.objects[gField.leader].ground;
        gFieldMap.objects[gPartyObjects[2]].triangle = gFieldMap.objects[gField.leader].triangle;
    }
    for (i = 0; i < 0x80; i++) {
        trailAdd(gField.leader, 0);
    }
    if (gPartyObjects[1] != 0xFF) {
        for (i = 0; i < 0x80; i++) {
            trailAdd(gPartyObjects[1], 1);
        }
    }
}
