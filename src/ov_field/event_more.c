#include "field.h"
#include "ov_field/field_parts.h"

/* Commands of the field scripts with FE in front, and the function that runs all commands. */

/* Command FE 00: 0: the object leans with the floor, 1: all of them do. */
void evLeanNow(void) {
    FieldObject *object = gScriptObject;

    if (gScriptCode[object->pc + 1] == 0) {
        object->state.w |= 0x20000100;
    } else {
        gField.bits.bit.leanNow = 1;
    }
    gScriptObject->pc += 2;
}

/* Command FE 01: 1: never leave the object out as off the screen. */
void evAlwaysDrawn(void) {
    gScriptObject->state.bit.alwaysDrawn = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 02: How the picture goes away when the area is left. */
void evExitEffect(void) {
    gField.exitEffect = scriptArg(1);
    gScriptObject->pc += 3;
}

/* Command FE 51: The part behind the surface gets another model. 0xFF: its own again. */
void evSurfaceModel(void) {
    s32 model, n;

    if (gScriptObject->state.bit.split) {
        DrawSync(0);
        actorFree(gScriptObject->actor2);
        n = scriptArg(1);
        if (n == 0xFF) {
            gScriptObject->state.bit.ownModel2 = 0;
            if (gScriptObject->flags & 0x400000) {
                model = objectPartyPlace(gScriptObjectIndex);
                if (model == -1) {
                    goto end;
                }
                {
                    gScriptObject->actor2 = actorMakeFixed(gCharSlots[model].model, 0);
                    actorClearFlags(gScriptObject->actor2, ACTOR_SHADOW);
                    actorSetTexture(gScriptObject->actor2, 1, 0, gCharSlots[model].x, gCharSlots[model].y);
                    actorSetClut(gScriptObject->actor2, gCharSlots[model].clutX, gCharSlots[model].clutY);
                }
            } else {
                model = gScriptObject->model;
                gScriptObject->actor2 = actorCreate(gAreaModels[model].model, 0);
                actorClearFlags(gScriptObject->actor2, ACTOR_SHADOW);
                actorSetTexture(gScriptObject->actor2, 1, 0, gAreaModels[model].x, gAreaModels[model].y);
                actorSetClut(gScriptObject->actor2, gAreaModels[model].clutX, gAreaModels[model].clutY);
            }
            actorStartMotion(gScriptObject->actor2, objectMotionNumber(gScriptObject, gScriptObject->standMotion), 0);
        } else {
            gScriptObject->model2 = n;
            gScriptObject->state.bit.ownModel2 = 1;
            gScriptObject->actor2 = actorCreate(gAreaModels[(s16)n].model, 0);
            actorClearFlags(gScriptObject->actor2, ACTOR_SHADOW);
            actorSetTexture(gScriptObject->actor2, 1, 0, gAreaModels[gScriptObject->model2].x, gAreaModels[gScriptObject->model2].y);
            actorSetClut(gScriptObject->actor2, gAreaModels[gScriptObject->model2].clutX, gAreaModels[gScriptObject->model2].clutY);
            actorStartMotion(gScriptObject->actor2, objectMotionNumber(gScriptObject, gScriptObject->standMotion), 0);
        }
        actorSetFlags(gScriptObject->actor2, gScriptObject->surfaceAxis);
        actorUpdateMotion(gScriptObject->actor2);
        actorBoneMatrices(gScriptObject->actor2);
        gParentMatrix = (MATRIX *)gScriptObject;
        actorWorldMatrices(gScriptObject->actor2);
        gScriptObject->lastMotion = -1;
    }
end:
    gScriptObject->pc += 3;
}

/* Command FE 03: Something of the object is behind a surface (in water, for example): which axis, where. That part becomes an actor of its own. */
void evSurface(void) {
    s32 self; /* FAKE: an object, a number and a CharSlot, one after the other in the same register */
    s32 r;

    self = (s32)gScriptObject;
    if (!((FieldObject *)self)->state.bit.split) {
        if (((FieldObject *)self)->flags & 0x400000) {
            self = objectPartyPlace(gScriptObjectIndex);
            if (self == -1) {
                goto end;
            }
            {
                s32 t = (s32)gCharSlots;

                do { /* FAKE: only steers register allocation */
                    self = self * 16;
                } while (0);
                self = self + t;
            }
            r = (s32)actorMakeFixed(((CharSlot *)self)->model, 0);
            gScriptObject->actor2 = (Actor *)r;
            actorClearFlags((Actor *)r, ACTOR_SHADOW);
            actorSetTexture(gScriptObject->actor2, 1, 0, ((CharSlot *)self)->x, ((CharSlot *)self)->y);
            actorSetClut(gScriptObject->actor2, ((CharSlot *)self)->clutX, ((CharSlot *)self)->clutY);
        } else {
            self = ((FieldObject *)self)->model;
            {
                s32 t = (s32)gAreaModels;

                self = self * 16;
                self = self + t;
            }
            r = (s32)actorCreate(((CharSlot *)self)->model, 0);
            gScriptObject->actor2 = (Actor *)r;
            actorClearFlags((Actor *)r, ACTOR_SHADOW);
            actorSetTexture(gScriptObject->actor2, 1, 0, ((CharSlot *)self)->x, ((CharSlot *)self)->y);
            actorSetClut(gScriptObject->actor2, ((CharSlot *)self)->clutX, ((CharSlot *)self)->clutY);
        }
        gScriptObject->state.bit.split = 1;
        switch (gScriptCode[gScriptObject->pc + 1]) {
        case 0:
            gScriptObject->surfaceAxis = 4;
            break;
        case 1:
            gScriptObject->surfaceAxis = 8;
            break;
        case 2:
            gScriptObject->surfaceAxis = 0x10;
            break;
        }
        actorSetFlags(gScriptObject->actor2, gScriptObject->surfaceAxis);
        actorSetMotionSpeed(gScriptObject->actor2, 0x80);
        actorStartMotion(gScriptObject->actor2, objectMotionNumber(gScriptObject, gScriptObject->standMotion), 0);
        actorUpdateMotion(gScriptObject->actor2);
        actorBoneMatrices(gScriptObject->actor2);
        gParentMatrix = (MATRIX *)gScriptObject;
        actorWorldMatrices(gScriptObject->actor2);
        gScriptObject->surface = scriptArgFlag(2, gScriptCode[gScriptObject->pc + 4], 0x80) * 2;
    }
end:
    gScriptObject->pc += 5;
}

/* Command FE 04: 1: the picture may leave the area. */
void evScrollNoBorders(void) {
    gField.bits.bit.noBorders = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 05: Vertical blanks for one frame. */
void evFrameTime(void) {
    gField.frameTime = scriptArg(1);
    gScriptObject->pc += 3;
}

/* Command FE 06: 0: only boxes stop the object, whatever else is in its way it goes through; 1: not any more. */
void evMoveThrough(void) {
    FieldObject *object = gScriptObject;

    if (gScriptCode[object->pc + 1] == 0) {
        object->flags |= 0x2000;
    } else {
        object->flags &= ~0x2000;
    }
    gScriptObject->pc += 2;
}

/* Command FE 07: Does the object make steps while it turns? */
void evTurnSteps(void) {
    FieldObject *object = gScriptObject;

    object->state.bit.turns = gScriptCode[object->pc + 1];
    if (!object->state.bit.turns) {
        if (object->state.bit.turning == 1) {
            object->turnSpeed = object->oldTurnSpeed;
        }
        gScriptObject->state.bit.turning = 0;
        gScriptObject->state.bit.turnStart = 0;
    }
    gScriptObject->pc += 2;
}

/* Command FE 0C: ... another object. */
void evObjectTurnSteps(void) {
    s32 object = scriptArgObject(2);

    if (object != 0xFF) {
        FieldMap *map = &gFieldMap;

        map->objects[object].state.bit.turns = gScriptCode[gScriptObject->pc + 1] & 1;
        if (!map->objects[object].state.bit.turns) {
            if (map->objects[object].state.bit.turning == 1) {
                map->objects[object].turnSpeed = map->objects[object].oldTurnSpeed;
            }
            map->objects[object].state.bit.turning = 0;
            map->objects[object].state.bit.turnStart = 0;
        }
    }
    gScriptObject->pc += 3;
}

/* Nothing waits for other colors. */
void whiteListClear(void) {
    s16 nobody;
    s32 i;

    gWhiteListNext = 0;
    nobody = -1;
    for (i = 15; i >= 0; i--) {
        gWhiteList[i].object = nobody;
    }
}

/* A model shall get other colors, as soon as whiteListApply runs. */
void whiteListAdd(s32 object, s32 colors) {
    gWhiteList[gWhiteListNext].object = object;
    gWhiteList[gWhiteListNext].colors = colors;
    gWhiteListNext = (gWhiteListNext + 1) & 0x1F;
}

/* Give the models that wait their new colors. (Looks at 16 of the 32 places only.) */
void whiteListApply(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (gWhiteList[i].object != -1) {
            actorMakeWhiteClut(gFieldMap.objects[gWhiteList[i].object].actor, 0, 0x100, gWhiteList[i].colors + 0xF5);
            gWhiteList[i].object = -1;
        }
    }
}

/* Command FE 45: Make an object white (all colors of its palette); 0: only clear the flag. */
void evObjectWhite(void) {
    s32 object = scriptArgObject(2);

    if (object != 0xFF) {
        if (!(gFieldMap.objects[object].flags & 0x4000) && gScriptCode[gScriptObject->pc + 1] != 0) {
            s32 colors = scriptArg(3);

            if (gAreaIsSetUp != 0) {
                whiteListAdd(object, colors);
            } else {
                actorMakeWhiteClut(gFieldMap.objects[object].actor, 0, 0x100, colors + 0xF5);
            }
        }
        gMapObjects[object].state.w = (gMapObjects[object].state.w & 0xF7FFFFFF) | ((gScriptCode[gScriptObject->pc + 1] & 1) << 27);
    }
    if (gScriptCode[gScriptObject->pc + 1] != 0) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc += 3;
    }
}

/* Command FE 08: Tell the effects which object is number n of the others. */
void evFighterOther(void) {
    s32 object = scriptArgObject(1);

    if (object != 0xFF) {
        gField.otherObject[scriptArg(2)] = object;
    }
    gScriptObject->pc += 4;
}

/* Command FE 09: ... of the party. */
void evFighterParty(void) {
    s32 object = scriptArgObject(1);

    if (object != 0xFF) {
        gField.partyObject[scriptArg(2)] = object;
    }
    gScriptObject->pc += 4;
}

/* Command FE 0A: ... of the monsters. */
void evFighterMonster(void) {
    s32 object = scriptArgObject(1);

    if (object != 0xFF) {
        gField.monsterObject[scriptArg(2)] = object;
    }
    gScriptObject->pc += 4;
}

/* Command FE 0B: Clear one of the lists of the effects. */
void evFightersClear(void) {
    fightersClear(gScriptCode[gScriptObject->pc + 1]);
    gScriptObject->pc += 2;
}

/* Command FE 10: Wait until the battle is over; then the object does not hold the leader any more. */
void evBattleWait(void) {
    gCommandsLeft += 0x40;
    if (gBattleStarts == 0) {
        gScriptObject->pc++;
        gScriptObject->state.w &= ~1;
    } else {
        gScriptWaits = 1;
        gScriptObject->pc--;
    }
}

/* Command FE 11: 1: the picture moves at once, not slowly. */
void evScrollAtOnce(void) {
    gField.bits.bit.scrollsAtOnce = scriptArg(1);
    gScriptObject->pc += 3;
}

/* Command FE 0D: Size of all objects (0x1000 is normal). */
void evAllObjectsScale(void) {
    s32 scale = scriptArg(1);
    s32 i;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        gFieldMap.objects[i].scale.vx = scale;
        gFieldMap.objects[i].scale.vy = scale;
        gFieldMap.objects[i].scale.vz = scale;
    }
    gScriptObject->pc += 3;
}

/* Command CB: Wait until the object looks where it should. */
void evTurnWait(void) {
    FieldObject *object = gScriptObject;

    if ((object->ground & 0xC000) || ((object->lookAngle + 0x400) & 0xFFF) == (object->angle & 0xFFF)) {
        object->pc++;
    }
    gScriptWaits = 1;
}

/* Command CC: ... another object. */
void evObjectTurnWait(void) {
    s32 object = scriptArgObject(1);

    if (object == 0xFF || (gMapObjects[object].ground & 0xC000) || ((gMapObjects[object].lookAngle + 0x400) & 0xFFF) == (gMapObjects[object].angle & 0xFFF)) {
        gScriptObject->pc += 2;
    }
    gScriptWaits = 1;
}

/* Command CA: Look where the walking command that follows leads to, before it starts. */
void evTurnBeforeWalk(void) {
    if (!(gScriptObject->state.bit.turnStart)) {
        s32 x = scriptArgFlag(4, gScriptCode[gScriptObject->pc + 8], 0x80);
        s32 z = scriptArgFlag(6, gScriptCode[gScriptObject->pc + 8], 0x40);

        if (gScriptCode[gScriptObject->pc + 3] == 2) {
            x += gScriptObject->x.h.hi;
            z += gScriptObject->z.h.hi;
        }
        if (gScriptObject->scripts[gScriptObject->slot].keepAngle == 0 && gScriptObject->turnSpeed != 0) {
            gScriptObject->angle = (-ratan2(z - gScriptObject->z.h.hi, x - gScriptObject->x.h.hi) & 0xFFF) | 0x8000;
        }
        gScriptObject->state.w |= 0x6000;
    } else {
        gScriptObject->pc += 1;
    }
    gScriptWaits = 1;
}

/* Command FE 12: Scale of the copied picture. */
void evCopyScale(void) {
    gFieldCopyScale.vx = scriptArg(1);
    gFieldCopyScale.vy = scriptArg(3);
    gFieldCopyScale.vz = scriptArg(5);
    gScriptObject->pc += 7;
}

/* Command FE 13: ... its angles. */
void evCopyAngles(void) {
    gFieldCopyRot.vx = scriptArg(1);
    gFieldCopyRot.vy = scriptArg(3);
    gFieldCopyRot.vz = scriptArg(5);
    gScriptObject->pc += 7;
}

/* Command FE 14: ... 1: draw it. */
void evCopyShow(void) {
    gField.bits.bit.showsCopy = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 15: ... its place in the ordering table. */
void evCopyDepth(void) {
    gField.copyDepth = scriptArg(1);
    gScriptObject->pc += 3;
}

/* Command FE 16: Not used, does nothing. */
void evUnusedFE16(void) {
}

/* Command FE 17: 1: Select does not change the leader. */
void evNoLeaderChange(void) {
    gField.bits.bit.noSwitch = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 18: 1: no menu. */
void evNoMenu(void) {
    gField.bits.bit.noMenu = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 7F: The same. */
void evNoMenu2(void) {
    evNoMenu();
}

/* Command FE 80: 1: the list of the key items does not open. */
void evNoItemWindow(void) {
    gField.bits.bit.noItemWindow = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 81: 1: although a script holds the leader, playerIsBusy says that he is not busy. */
void evNotBusyWhenHeld(void) {
    gField.bits.bit.notBusyWhenHeld = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 19: 1: the object looks for the floor under it in the air as well. */
void evGroundInAir(void) {
    gScriptObject->state.bit.groundInAir = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 26: Where the next pictures of the movie go in the VRAM. */
void evMoviePlace(void) {
    Movie *movie = &gMovie;
    FieldObject *object = gScriptObject;
    s32 v = gScriptCode[object->pc + 1];

    movie->placeWanted = 1;
    movie->newPlace = v;
    object->pc += 2;
}

/* Command FE 27: Stop the movie. */
void evMovieStop(void) {
    gMovie.stop = 1;
    gScriptObject->pc++;
}

/* Command FE 2A: 1: no ripples in water. */
void evNoRipples(void) {
    gScriptObject->state.bit.noRipples = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 2C: 1: no dust. */
void evNoDust(void) {
    gScriptObject->state.bit.noDust = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 2B: 0x10: volume of the steps, 0x11, 0x12: the sound of the steps on two kinds of ground. */
void evStepSounds(void) {
    switch (gScriptCode[gScriptObject->pc + 1]) {
    case 0x10:
        gField.stepVolume = scriptArg(2);
        break;
    case 0x11:
        gField.stepKind[0] = scriptArg(2);
        break;
    case 0x12:
        gField.stepKind[1] = scriptArg(2);
        break;
    }
    gScriptObject->pc += 4;
}

/* Command FE 2D: Walk in curves from now on: how far it turns in a frame. */
void evSteer(void) {
    s16 v = scriptArg(1);

    gScriptObject->steer = v;
    gScriptObject->state.w |= 0x2000000;
    gScriptObject->pc += 3;
}

/* Command FE 2E: ... not any more. */
void evSteerEnd(void) {
    gScriptObject->state.w &= ~0x02000000;
    gScriptObject->pc++;
}

/* Command FE 25: 1: the leader gets through when it pushes for a while. */
void evPushable(void) {
    gScriptObject->state.bit.pushable = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 33: 1: do not draw the part behind the surface. */
void evSurfacePartHide(void) {
    gScriptObject->state.bit.actor2Hidden = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 1A: Turn off all switches of the area. */
void evAreaBitsClear(void) {
    areaBitsClear();
    gScriptObject->pc++;
}

/* Command FE 1B: Begin to load another picture for the windows. */
void evWindowPictureLoad(void) {
    if (busyAny() == -1) {
        FieldObject *object = gScriptObject;
        s32 pc = object->pc;

        gScriptWaits = 1;
        object->pc = pc - 1;
        return;
    }
    filesWait(0);
    gWindowPictureLoading = 1;
    variableSet(0x44, gWindowFrame = scriptArg(1));
    fileSetDirectory(5);
    fileLoad(gWindowFrame + 0x725, gWindowPictureFile = memAlloc(fileSize(gWindowFrame + 0x725), 1, 2), 0);
    gScriptObject->pc += 3;
}

/* Command FE 1C: ... wait for it and use it. */
void evWindowPictureWait(void) {
    if (filesWait(1) != 0) {
        gScriptWaits = 1;
        gScriptObject->pc--;
    } else {
        filesWait(0);
        imageClutLoad(gWindowPictureFile, 0x380, 0, 0x100, 0xFD);
        memFree(gWindowPictureFile);
        windowWhiteClutMake();
        gWindowPictureLoading = 0;
        gScriptObject->pc++;
    }
}

/* Command FE 1D: Volume of the music: in how many frames, how much. */
void evSongVolume(void) {
    s32 frames = scriptArg(1);
    s32 value = scriptArg(3);

    songFade(0, frames, value);
    gScriptObject->pc += 5;
}

/* Command FE 1E: Pitch of the music: in how many frames, how many halftones. */
void evSongTranspose(void) {
    s32 frames = scriptArg(1);
    s32 value = scriptArg(3);

    songTransposeFade(frames, value);
    gScriptObject->pc += 5;
}

/* Command FE 1F: ... its tempo. */
void evSongTempo(void) {
    s32 frames = scriptArg(1);
    s32 value = scriptArg(3);

    songTempoFade(frames, value);
    gScriptObject->pc += 5;
}

/* Command FE 20: ... left or right. */
void evSongPan(void) {
    s32 frames = scriptArg(1);
    s32 value = scriptArg(3);

    songPanFade(0, frames, value);
    gScriptObject->pc += 5;
}

/* Command FE 23: Where a sound is, left or right: voice, frames, value. */
void evVoicePan(void) {
    s32 voice = scriptArg(1);
    s32 frames;

    gVoiceSounds[voice].pan = scriptArg(5);
    frames = scriptArg(3);
    soundPanFade(0, 1 << (voice + 8), frames, scriptArg(5));
    gScriptObject->pc += 7;
}

/* Command FE 24: ... its pitch. */
void evVoicePitch(void) {
    s32 voice = scriptArg(1);
    s32 frames;

    gVoiceSounds[voice].pitch = scriptArg(5);
    frames = scriptArg(3);
    soundPitchFade(0, 1 << (voice + 8), frames, scriptArg(5));
    gScriptObject->pc += 7;
}

/* Command FE 28: variable = frames that the movie still has */
void evVarMovieLeft(void) {
    u16 variable = scriptArgU16(1);

    variableSet(variable, gMovie.last - gFilmFrame);
    gScriptObject->pc += 3;
}

/* Command FE 21: Shake the picture: how much across and down, in how many frames. */
void evShake(void) {
    s16 left;
    s32 frames;

    gField.shakeLeft = left = scriptArg(5) + 1;
    frames = left;
    gField.shakeStepX = ((scriptArg(1) << 16) - gField.shakeX) / frames;
    gField.shakeStepY = ((scriptArg(3) << 16) - gField.shakeY) / frames;
    gField.shakeToX = scriptArg(1);
    gField.shakeToY = scriptArg(3);
    (*(FieldObject **)0x1F800004)->pc += 7; /* FAKE: gScriptObject */
}

/* Command FE 29: This voice goes on when the area is left (voicesKept is gFieldVoicesKept). */
void evVoiceKeep(void) {
    s32 v = scriptArg(1);

    gField.voicesKept |= 1 << ((v & 7) + 8);
    gScriptObject->pc += 3;
}

/* Command FE 34: From where the steps are heard: x, z, y, and how far. */
void evStepsEar(void) {
    SVECTOR *v;
    FieldState *state;

    gFieldEar.vx = scriptArgFlag(1, COMMAND[0xB], 0x80);
    v = &gFieldEar;
    v->vy = scriptArgFlag(5, COMMAND[0xB], 0x20);
    v->vz = scriptArgFlag(3, COMMAND[0xB], 0x40);
    state = (FieldState *)((u8 *)v - 0x6A8); /* FAKE: &gField */
    state->near = scriptArgFlag(7, COMMAND[0xB], 0x10);
    state->far = scriptArgFlag(9, COMMAND[0xB], 8);
    gScriptObject->pc += 0xC;
}

/* Command FE 49: The head looks to a side: height, angle. */
void evHeadSide(void) {
    VECTOR v;
    s32 angle;

    if (!(gScriptObject->flags & 0x4000)) {
        angle = (scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40) + gScriptObject->lookAngle + 0x400) & 0xFFF;
        v.vx = (rcos(angle) << 12) >> 12;
        v.vy = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 5], 0x80);
        v.vz = -(rsin(angle) << 12) >> 12;
        gScriptObject->actor->look.vx = v.vx;
        gScriptObject->actor->look.vy = v.vy;
        gScriptObject->actor->look.vz = v.vz;
        actorStartLook(gScriptObject->actor, (MATRIX *)gScriptObject, gScriptObject->headEase);
        if (gScriptObject->state.bit.split) {
            switch (gScriptObject->surfaceAxis) {
            case 4:
                v.vx = gScriptObject->surface - v.vx;
                break;
            case 16:
                v.vz = gScriptObject->surface - v.vz;
                break;
            case 8:
                v.vy = gScriptObject->surface - v.vy;
                break;
            }
            gScriptObject->actor2->look.vx = v.vx;
            gScriptObject->actor2->look.vy = v.vy;
            gScriptObject->actor2->look.vz = v.vz;
            actorStartLook(gScriptObject->actor2, (MATRIX *)gScriptObject, gScriptObject->headEase);
        }
    }
    gScriptObject->pc += 6;
}

/* Command FE 53: ... of an object. */
void evObjectHeadSide(void) {
    VECTOR v;
    s32 i, angle;

    i = scriptArgObject(6);
    if (i != 0xFF && !(gFieldMap.objects[i].flags & 0x4000)) {
        angle = (scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40) + gFieldMap.objects[i].lookAngle + 0x400) & 0xFFF;
        v.vx = (rcos(angle) << 12) >> 12;
        v.vy = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 5], 0x80);
        v.vz = -(rsin(angle) << 12) >> 12;
        gFieldMap.objects[i].actor->look.vx = v.vx;
        gFieldMap.objects[i].actor->look.vy = v.vy;
        gFieldMap.objects[i].actor->look.vz = v.vz;
        actorStartLook(gFieldMap.objects[i].actor, (MATRIX *)&gFieldMap.objects[i], gFieldMap.objects[i].headEase);
        if (gFieldMap.objects[i].state.bit.split) {
            switch (gFieldMap.objects[i].surfaceAxis) {
            case 4:
                v.vx = gFieldMap.objects[i].surface - v.vx;
                break;
            case 16:
                v.vz = gFieldMap.objects[i].surface - v.vz;
                break;
            case 8:
                v.vy = gFieldMap.objects[i].surface - v.vy;
                break;
            }
            gFieldMap.objects[i].actor2->look.vx = v.vx;
            gFieldMap.objects[i].actor2->look.vy = v.vy;
            gFieldMap.objects[i].actor2->look.vz = v.vz;
            actorStartLook(gFieldMap.objects[i].actor2, (MATRIX *)&gFieldMap.objects[i], gFieldMap.objects[i].headEase);
        }
    }
    gScriptObject->pc += 7;
}

/* Command FE 35: The head looks up or down: height. */
void evHeadUpDown(void) {
    VECTOR v;
    s32 angle;

    if (!(gScriptObject->flags & 0x4000)) {
        angle = (gScriptObject->lookAngle + 0x400) & 0xFFF;
        v.vx = (rcos(angle) << 12) >> 12;
        v.vy = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 3], 0x80);
        v.vz = -(rsin(angle) << 12) >> 12;
        gScriptObject->actor->look.vx = v.vx;
        gScriptObject->actor->look.vy = v.vy;
        gScriptObject->actor->look.vz = v.vz;
        actorStartLook(gScriptObject->actor, (MATRIX *)gScriptObject, gScriptObject->headEase);
        if (gScriptObject->state.bit.split) {
            switch (gScriptObject->surfaceAxis) {
            case 4:
                v.vx = gScriptObject->surface - v.vx;
                break;
            case 16:
                v.vz = gScriptObject->surface - v.vz;
                break;
            case 8:
                v.vy = gScriptObject->surface - v.vy;
                break;
            }
            gScriptObject->actor2->look.vx = v.vx;
            gScriptObject->actor2->look.vy = v.vy;
            gScriptObject->actor2->look.vz = v.vz;
            actorStartLook(gScriptObject->actor2, (MATRIX *)gScriptObject, gScriptObject->headEase);
        }
    }
    gScriptObject->pc += 4;
}

/* Command FE 57: ... of an object. */
void evObjectHeadUpDown(void) {
    VECTOR v;
    s32 i, angle;

    i = scriptArgObject(4);
    if (i != 0xFF && !(gFieldMap.objects[i].flags & 0x4000)) {
        angle = (gFieldMap.objects[i].lookAngle + 0x400) & 0xFFF;
        v.vx = (rcos(angle) << 12) >> 12;
        v.vy = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 3], 0x80);
        v.vz = -(rsin(angle) << 12) >> 12;
        gFieldMap.objects[i].actor->look.vx = v.vx;
        gFieldMap.objects[i].actor->look.vy = v.vy;
        gFieldMap.objects[i].actor->look.vz = v.vz;
        actorStartLook(gFieldMap.objects[i].actor, (MATRIX *)&gFieldMap.objects[i], gFieldMap.objects[i].headEase);
        if (gFieldMap.objects[i].state.bit.split) {
            switch (gFieldMap.objects[i].surfaceAxis) {
            case 4:
                v.vx = gFieldMap.objects[i].surface - v.vx;
                break;
            case 16:
                v.vz = gFieldMap.objects[i].surface - v.vz;
                break;
            case 8:
                v.vy = gFieldMap.objects[i].surface - v.vy;
                break;
            }
            gFieldMap.objects[i].actor2->look.vx = v.vx;
            gFieldMap.objects[i].actor2->look.vy = v.vy;
            gFieldMap.objects[i].actor2->look.vz = v.vz;
            actorStartLook(gFieldMap.objects[i].actor2, (MATRIX *)&gFieldMap.objects[i], gFieldMap.objects[i].headEase);
        }
    }
    gScriptObject->pc += 5;
}

/* Command FE 54: An object looks at a point: x, z, y. */
void evObjectLookAtPoint(void) {
    VECTOR v;
    s32 i;

    i = scriptArgObject(8);
    if (i != 0xFF && !(gFieldMap.objects[i].flags & 0x4000)) {
        v.vx = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 7], 0x80);
        v.vy = scriptArgFlag(5, gScriptCode[gScriptObject->pc + 7], 0x20);
        v.vz = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 7], 0x40);
        gFieldMap.objects[i].actor->look.vx = v.vx;
        gFieldMap.objects[i].actor->look.vy = v.vy;
        gFieldMap.objects[i].actor->look.vz = v.vz;
        actorStartLook(gFieldMap.objects[i].actor, (MATRIX *)&gFieldMap.objects[i], gScriptObject->headEase);
        if (gFieldMap.objects[i].state.bit.split) {
            switch (gFieldMap.objects[i].surfaceAxis) {
            case 4:
                v.vx = gFieldMap.objects[i].surface - v.vx;
                break;
            case 16:
                v.vz = gFieldMap.objects[i].surface - v.vz;
                break;
            case 8:
                v.vy = gFieldMap.objects[i].surface - v.vy;
                break;
            }
            gFieldMap.objects[i].actor2->look.vx = v.vx;
            gFieldMap.objects[i].actor2->look.vy = v.vy;
            gFieldMap.objects[i].actor2->look.vz = v.vz;
            actorStartLook(gFieldMap.objects[i].actor2, (MATRIX *)&gFieldMap.objects[i], gFieldMap.objects[i].headEase);
        }
    }
    gScriptObject->pc += 9;
}

/* Command FE 30: The object looks at a point: x, z, y. */
void evLookAtPoint(void) {
    VECTOR v;

    if (!(gScriptObject->flags & 0x4000)) {
        v.vx = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 7], 0x80);
        v.vy = scriptArgFlag(5, gScriptCode[gScriptObject->pc + 7], 0x20);
        v.vz = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 7], 0x40);
        gScriptObject->actor->look.vx = v.vx;
        gScriptObject->actor->look.vy = v.vy;
        gScriptObject->actor->look.vz = v.vz;
        actorStartLook(gScriptObject->actor, (MATRIX *)gScriptObject, gScriptObject->headEase);
        if (gScriptObject->state.bit.split) {
            switch (gScriptObject->surfaceAxis) {
            case 4:
                v.vx = gScriptObject->surface - v.vx;
                break;
            case 16:
                v.vz = gScriptObject->surface - v.vz;
                break;
            case 8:
                v.vy = gScriptObject->surface - v.vy;
                break;
            }
            gScriptObject->actor2->look.vx = v.vx;
            gScriptObject->actor2->look.vy = v.vy;
            gScriptObject->actor2->look.vz = v.vz;
            actorStartLook(gScriptObject->actor2, (MATRIX *)gScriptObject, gScriptObject->headEase);
        }
    }
    gScriptObject->pc += 8;
}

/* Command FE 55: An object, the second one, looks at the first one. */
void evObjectLookAtObject(void) {
    VECTOR v;
    s32 object, other;

    object = scriptArgObject(1);
    other = scriptArgObject(2);
    if (other != 0xFF && object != 0xFF && !(gFieldMap.objects[other].flags & 0x4000) && !(gFieldMap.objects[object].flags & 0x4000)) {
        actorGetPointPos(gFieldMap.objects[object].actor, 1, &v);
        gFieldMap.objects[other].actor->look.vx = v.vx;
        gFieldMap.objects[other].actor->look.vy = v.vy;
        gFieldMap.objects[other].actor->look.vz = v.vz;
        actorStartLook(gFieldMap.objects[other].actor, (MATRIX *)&gFieldMap.objects[other], gFieldMap.objects[other].headEase);
        if (gFieldMap.objects[other].state.bit.split) {
            switch (gFieldMap.objects[other].surfaceAxis) {
            case 4:
                v.vx = gFieldMap.objects[other].surface - v.vx;
                break;
            case 16:
                v.vz = gFieldMap.objects[other].surface - v.vz;
                break;
            case 8:
                v.vy = gFieldMap.objects[other].surface - v.vy;
                break;
            }
            gFieldMap.objects[other].actor2->look.vx = v.vx;
            gFieldMap.objects[other].actor2->look.vy = v.vy;
            gFieldMap.objects[other].actor2->look.vz = v.vz;
            actorStartLook(gFieldMap.objects[other].actor2, (MATRIX *)&gFieldMap.objects[other], gFieldMap.objects[other].headEase);
        }
    }
    gScriptObject->pc += 3;
}

/* Command FE 31: The object looks at another one. */
void evLookAtObject(void) {
    VECTOR v;
    s32 object = scriptArgObject(1);

    if (object != 0xFF && !(gScriptObject->flags & 0x4000) && !(gMapObjects[object].flags & 0x4000)) {
        actorGetPointPos(gMapObjects[object].actor, 1, &v);
        gScriptObject->actor->look.vx = v.vx;
        gScriptObject->actor->look.vy = v.vy;
        gScriptObject->actor->look.vz = v.vz;
        actorStartLook(gScriptObject->actor, (MATRIX *)gScriptObject, gScriptObject->headEase);
        if (gScriptObject->state.bit.split) {
            switch (gScriptObject->surfaceAxis) {
            case 4:
                v.vx = gScriptObject->surface - v.vx;
                break;
            case 16:
                v.vz = gScriptObject->surface - v.vz;
                break;
            case 8:
                v.vy = gScriptObject->surface - v.vy;
                break;
            }
            gScriptObject->actor2->look.vx = v.vx;
            gScriptObject->actor2->look.vy = v.vy;
            gScriptObject->actor2->look.vz = v.vz;
            actorStartLook(gScriptObject->actor2, (MATRIX *)gScriptObject, gScriptObject->headEase);
        }
    }
    gScriptObject->pc += 2;
}

/* Command FE 32: The object looks straight ahead again. */
void evLookEnd(void) {
    FieldObject *object = gScriptObject;

    if (!(object->flags & 0x4000)) {
        actorStopLook(object->actor, &object->m);
        if (gScriptObject->state.bit.split) {
            actorStopLook(gScriptObject->actor2, (MATRIX *)gScriptObject);
        }
    }
    gScriptObject->pc += 1;
}

/* Command FE 70: The object that the next battle starts at. */
void evBattleFighter(void) {
    s32 object = scriptArgObject(1);

    if (object != 0xFF) {
        gField.fighter = object;
    }
    gScriptObject->pc += 2;
}

/* Command FE 56: ... another object. */
void evObjectLookEnd(void) {
    s32 i = scriptArgObject(1);

    if (i != 0xFF) {
        if (!(gFieldMap.objects[i].flags & 0x4000)) {
            actorStopLook(gFieldMap.objects[i].actor, (MATRIX *)&gFieldMap.objects[i]);
            if (gFieldMap.objects[i].state.bit.split) {
                actorStopLook(gFieldMap.objects[i].actor2, (MATRIX *)&gFieldMap.objects[i]);
            }
        }
    }
    gScriptObject->pc += 2;
}

/* All HP for one of the party. */
void partyMemberHeal(s32 slot) {
    s32 character = gParty[slot];

    if (character != 0xFF) {
        gSave.chars[character].hp = gSave.chars[character].maxHp;
    }
}

/* Command FE 36: All HP: 0xF9: for everybody, 0xFA: for the party, 0xFD, 0xFE, 0xFF: for the first, second, third of it, below 0x2C: for a character. */
void evHeal(void) {
    s32 who = scriptArg(1);
    s32 i;

    switch (who) {
    case 0xF9: {
        u32 recruitedBits = gSave.recruited[0];
        u32 b = gSave.recruited[1];

        for (i = 0; i < 0x20; i++) {
            if (recruitedBits & 1) {
                gSave.chars[i].hp = gSave.chars[i].maxHp;
            }
            if ((b & 1) && i + 0x20 < 0x2C) {
                gSave.chars[i + 0x20].hp = gSave.chars[i + 0x20].maxHp;
            }
            recruitedBits >>= 1;
            b >>= 1;
        }
        break;
    }
    case 0xFA:
        for (i = 0; i < 3; i++) {
            partyMemberHeal(i);
        }
        break;
    case 0xFD:
        partyMemberHeal(0);
        break;
    case 0xFE:
        partyMemberHeal(1);
        break;
    case 0xFF:
        partyMemberHeal(2);
        break;
    default:
        if (who < 0x2C) {
            gSave.chars[who].hp = gSave.chars[who].maxHp;
        }
        break;
    }
    gScriptObject->pc += 3;
}

/* Give ailments to one of the party. */
void partyMemberMakeIll(s32 slot, s32 ailments) {
    s32 character = gParty[slot];

    if (character != 0xFF) {
        gSave.chars[character].status |= ailments;
    }
}

/* Take ailments (the low 8 bits) from one of the party. */
void partyMemberCure(s32 slot, s32 ailments) {
    s32 character = gParty[slot];

    if (character != 0xFF) {
        gSave.chars[character].status &= (ailments ^ 0xFF) | ~0xFF;
    }
}

/* Command FE 3D: Give ailments: to whom (as in FE 36), which. */
void evMakeIll(void) {
    s32 who = scriptArg(1);
    s32 ailments = scriptArg(3);
    s32 i;

    switch (who) {
    case 0xF9: {
        u32 recruitedBits = gSave.recruited[0];
        u32 b = gSave.recruited[1];

        for (i = 0; i < 0x20; i++) {
            if (recruitedBits & 1) {
                gSave.chars[i].status |= ailments;
            }
            if ((b & 1) && i + 0x20 < 0x2C) {
                gSave.chars[i + 0x20].status |= ailments;
            }
            recruitedBits >>= 1;
            b >>= 1;
        }
        break;
    }
    case 0xFA:
        for (i = 0; i < 3; i++) {
            partyMemberMakeIll(i, ailments);
        }
        break;
    case 0xFD:
        partyMemberMakeIll(0, ailments);
        break;
    case 0xFE:
        partyMemberMakeIll(1, ailments);
        break;
    case 0xFF:
        partyMemberMakeIll(2, ailments);
        break;
    default:
        if (who < 0x2C) {
            gSave.chars[who].status |= ailments;
        }
        break;
    }
    gScriptObject->pc += 5;
}

/* Command FE 3E: Take ailments away: from whom, which. */
void evCure(void) {
    s32 who = scriptArg(1);
    s32 ailments = scriptArg(3);
    s32 i;

    switch (who) {
    case 0xF9: {
        u32 recruitedBits = gSave.recruited[0];
        u32 b = gSave.recruited[1];

        for (i = 0; i < 0x20; i++) {
            if (recruitedBits & 1) {
                gSave.chars[i].status &= (ailments ^ 0xFF) | ~0xFF;
            }
            if ((b & 1) && i + 0x20 < 0x2C) {
                gSave.chars[i + 0x20].status &= (ailments ^ 0xFF) | ~0xFF;
            }
            recruitedBits >>= 1;
            b >>= 1;
        }
        break;
    }
    case 0xFA:
        for (i = 0; i < 3; i++) {
            partyMemberCure(i, ailments);
        }
        break;
    case 0xFD:
        partyMemberCure(0, ailments);
        break;
    case 0xFE:
        partyMemberCure(1, ailments);
        break;
    case 0xFF:
        partyMemberCure(2, ailments);
        break;
    default:
        if (who < 0x2C) {
            gSave.chars[who].status &= (ailments ^ 0xFF) | ~0xFF;
        }
        break;
    }
    gScriptObject->pc += 5;
}

/* Command FE 37: variable = HP of a character. */
void evVarHp(void) {
    s32 character = scriptCharNumber(scriptArg(3));

    if (character != 0xFF) {
        variableSet(scriptArgU16(1), gSave.chars[character].hp);
    } else {
        variableSet(scriptArgU16(1), 0);
    }
    gScriptObject->pc += 5;
}

/* Command FE 38: HP of a character: at least 1, not above the maximum. */
void evHpSet(void) {
    s32 character = scriptCharNumber(scriptArg(3));

    if (character != 0xFF) {
        s32 newHp = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 5], 0x80);

        if (newHp <= 0) {
            newHp = 1;
        }
        if (gSave.chars[character].maxHp < newHp) {
            newHp = gSave.chars[character].maxHp;
        }
        gSave.chars[character].hp = newHp;
    }
    gScriptObject->pc += 6;
}

/* Command FE 39: More HP for a character. */
void evHpAdd(void) {
    s32 character = scriptCharNumber(scriptArg(3));

    if (character != 0xFF) {
        s32 newHp = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 5], 0x80) + gSave.chars[character].hp;

        if (gSave.chars[character].maxHp < newHp) {
            newHp = gSave.chars[character].maxHp;
        }
        gSave.chars[character].hp = newHp;
    }
    gScriptObject->pc += 6;
}

/* Command FE 3A: Less HP for a character, at least 1 is left; twice as much with burns (8). */
void evHpSub(void) {
    s32 character = scriptCharNumber(scriptArg(3));
    s32 newHp;

    if (character != 0xFF) {
        if (((s32)gSave.chars[character].itemStatus | gSave.chars[character].status) & 8) {
            newHp = gSave.chars[character].hp - scriptArgFlag(1, gScriptCode[gScriptObject->pc + 5], 0x80) * 2;
        } else {
            newHp = gSave.chars[character].hp - scriptArgFlag(1, gScriptCode[gScriptObject->pc + 5], 0x80);
        }
        if (newHp <= 0) {
            newHp = 1;
        }
        gSave.chars[character].hp = newHp;
    }
    gScriptObject->pc += 6;
}

/* Command FE 3B: variable = ailments of a character. */
void evVarAilments(void) {
    s32 character = scriptCharNumber(scriptArg(3));

    if (character != 0xFF) {
        variableSet(scriptArgU16(1), (gSave.chars[character].itemStatus | (s32)gSave.chars[character].status) & 0xFF);
    }
    gScriptObject->pc += 5;
}

/* Command FE 64: Object bit 10 of state2 (actorFlag8): actorSetFlags(actor, 0x100). */
void evObjectActorFlag(void) {
    s32 object = scriptArgObject(2);

    if (object != 0xFF) {
        gMapObjects[object].state2.bit.actorFlag8 = gScriptCode[gScriptObject->pc + 1];
    }
    gScriptObject->pc += 3;
}

/* Command FE 63: The next song is loaded piece by piece (gSongInPieces). */
void evSongInPieces(void) {
    if (busyAny() == -1) {
        gScriptWaits = 1;
        gScriptObject->pc--;
    } else {
        gSongInPieces = 1;
        gScriptObject->pc++;
    }
}

/* Command FE 62: How slowly the head of an object turns. */
void evObjectHeadEase(void) {
    s32 object = scriptArgObject(1);

    if (object != 0xFF) {
        gMapObjects[object].headEase = scriptArg(2);
    }
    gScriptObject->pc += 4;
}

/* Command FE 3C: How slowly the head turns. */
void evHeadEase(void) {
    s16 v = scriptArg(1);

    gScriptObject->headEase = v;
    gScriptObject->pc += 3;
}

/* Command FE 2F: A new game: the save data and all variables as at the start, but variable 0x34 stays. */
void evGameReset(void) {
    u16 kept = gScriptVars[0x1A];
    s32 i, v;

    saveDataInitAtStart();
    settingsReset();
    gArea = 8;
    variableSet(6, 8);
    newGameStory();
    for (i = 0x1E7; i >= 0; i--) {
        gScriptVars[i] = 0;
    }
    for (i = 0; i < 0x200; i++) {
        gScriptVars[i + 0x200] = 0;
    }
    gScriptVars[0x1A] = kept;
    gSave.story[0x1A] = kept;
    v = gDiscNumber - 1;
    gScriptVars[0x21] = v;
    gSave.story[0x21] = v;
    gScriptObject->pc += 1;
}

/* Command FE 3F: A new game begins. After the end of an old one the things of that one stay. */
void evGameNew(void) {
    if (gSave.story[0x3F] == 0) {
        saveDataInitNewGame();
        newGameParty();
        gSave.windowPictures = 0x203;
    } else {
        newGameParty();
        gSave.keyItems[1] |= 0x30000000;
    }
    gScriptObject->pc += 1;
}

/* Command FE 41: 1: the steps of the whole party are heard. */
void evPartySteps(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (gPartyObjects[i] != 0xFF) {
            gFieldMap.objects[gPartyObjects[i]].state.bit.hasSteps = gScriptCode[gScriptObject->pc + 1];
        }
    }
    gScriptObject->pc += 2;
}

/* Command FE 5C: The sound of the steps of an object: which of the two, sound (0xFF: from the ground). (Its bit is set in the object that runs this, not in the other one: probably a mistake.) */
void evObjectStepSound(void) {
    s32 object = scriptArgObject(2);
    s32 sound;

    if (object != 0xFF) {
        sound = scriptArg(3);
        gMapObjects[object].stepSounds[gScriptCode[gScriptObject->pc + 1]] = sound;
        if (sound == 0xFF) {
            gScriptObject->state.w &= ~0x1000000;
        } else {
            gScriptObject->state.w |= 0x1000000;
        }
    }
    gScriptObject->pc += 5;
}

/* Command FE 40: The steps of the object are heard: like those of which character. Not for the party. */
void evStepsLike(void) {
    if (!(gScriptObject->flags & 0x400000)) {
        gScriptObject->character = scriptArg(1);
        gScriptObject->state.w |= 0x1000000;
    }
    gScriptObject->pc += 3;
}

/* Command FE 43: The volume of the sound that comes from the object: volume, frames. */
void evOwnSoundVolume(void) {
    s32 volume = scriptArg(1);
    s32 frames = scriptArg(3);

    placeSoundVolume(gScriptObjectIndex, volume, frames);
    gScriptObject->pc += 5;
}

/* Command FE 42: 1: a reset with the controller is possible. */
void evSoftReset(void) {
    gField.bits.bit.softReset = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 4D: 1: the controller may shake. */
void evPadShake(void) {
    gVibrationOn = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* How often an element in a grid can be used: write it. */
void gridUsesWrite(s32 place, s32 character, s32 uses) {
    if (!(place & 1)) {
        gSave.gridUses[(place >> 1) + character * 22] = uses | (gSave.gridUses[(place >> 1) + character * 22] & 0xF0);
    } else {
        gSave.gridUses[(place >> 1) + character * 22] = (gSave.gridUses[(place >> 1) + character * 22] & 0xF) | (uses << 4);
    }
}

/* ... read it. */
s32 gridUsesRead(s32 place, s32 character) {
    if (!(place & 1)) {
        return gSave.gridUses[(place >> 1) + character * 22] & 0xF;
    }
    return gSave.gridUses[(place >> 1) + character * 22] >> 4;
}

/* Take all elements out of a grid, back to the others. */
void gridTakeAllOut(s32 character) {
    s32 i;

    for (i = 0; i < 0x30; i++) {
        if ((gSave.chars[character].grid[i] & 0x1FF) < 0x80) {
            u8 uses = gridUsesRead(i, character);

            elementsGive(gSave.chars[character].grid[i] & 0x1FF, uses, 1);
            gSave.chars[character].grid[i] &= 0xC000;
            gridUsesWrite(i, character, 0);
        }
    }
}

/* Command FE 6F: 0: Serge alone is left: the elements and armor of all go back, who was there is remembered. 1: all are there again. */
void evPartyBreakUp(void) {
    s32 i, j;

    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        u32 recruited, b;

        for (i = 0; i < 0x2C; i++) {
            if ((u32)gSave.recruited[i >> 5] & (1 << (i & 0x1F))) {
                gridTakeAllOut(i);
                for (j = 0; j < 3; j++) {
                    if (gSave.chars[i].accessories[j] != 0) {
                        thingGive(gSave.chars[i].accessories[j]);
                        gSave.chars[i].accessories[j] = 0;
                    }
                }
            }
        }
        recruited = gSave.recruited[0];
        b = gSave.recruited[1];
        gSave.recruited[0] = 1;
        gSave.recruited[1] = 0;
        gSave.pinned[1] = 0;
        gSave.gone[0] = 0;
        gSave.gone[1] = 0;
        gSave.pinned[0] = 1;
        gSave.oldFriends[0] = recruited;
        gSave.oldFriends[1] = b;
    } else {
        gSave.recruited[0] |= gSave.oldFriends[0];
        gSave.recruited[1] |= gSave.oldFriends[1];
    }
    gScriptObject->pc += 2;
}

/* Command FE 6B: 1: Serge's name stays although he looks different. */
void evOwnName(void) {
    gField.bits.bit.ownName = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 6E: variable = song that plays. */
void evVarSong(void) {
    variableSet(scriptArgU16(1), gSongNumber);
    gScriptObject->pc += 3;
}

/* Command FE 83: Clear bit 5 of the second of the 24 variables that the scripts of the battles keep. (resultDrops should do it as well when item 0x25 is won, but its test is never true.) */
void evBattleVarBit5Off(void) {
    gSave.story[0x1E9] &= ~0x20;
    gScriptVars[0x1E9] &= ~0x20;
    gScriptObject->pc++;
}

/* Command FE 82: variable = level stars. */
void evVarStars(void) {
    variableSet(scriptArgU16(1), gSave.stars);
    gScriptObject->pc += 3;
}

/* Command FE 6D: All level stars can be used for summons again. */
void evSummonStarsBack(void) {
    gSave.summonStars = gSave.stars;
    gScriptObject->pc++;
}

/* Command FE 6C: 1: Serge's face stays although he looks different. */
void evOwnFace(void) {
    gField.bits.bit.ownFace = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 44: Wait until the drawing is done. */
void evDrawWait(void) {
    DrawSync(0);
    gScriptObject->pc++;
}

/* Command FE 46: Where the object is in the hand of the one that carries it: x, z, y. */
void evHandPlace(void) {
    gScriptObject->handPos.vx = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 7], 0x80);
    gScriptObject->handPos.vy = scriptArgFlag(5, gScriptCode[gScriptObject->pc + 7], 0x20);
    gScriptObject->handPos.vz = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 7], 0x40);
    gScriptObject->pc += 8;
}

/* Command FE 47: ... its angles. */
void evHandAngles(void) {
    gScriptObject->handRot.vx = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 7], 0x80);
    gScriptObject->handRot.vy = scriptArgFlag(5, gScriptCode[gScriptObject->pc + 7], 0x20);
    gScriptObject->handRot.vz = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 7], 0x40);
    gScriptObject->pc += 8;
}

/* Command FE 48: variables = place of a bone: object, bone, x, z, y. */
void evVarBonePlace(void) {
    VECTOR v;
    s32 object = scriptArgObject(1);

    if (object != 0xFF) {
        actorGetPointPos(gMapObjects[object].actor, scriptArg(2), &v);
        variableSet(scriptArgU16(4), v.vx);
        variableSet(scriptArgU16(6), v.vz);
        variableSet(scriptArgU16(8), v.vy);
    } else {
        variableSet(scriptArgU16(4), 0);
        variableSet(scriptArgU16(6), 0);
        variableSet(scriptArgU16(8), 0);
    }
    gScriptObject->pc += 10;
}

/* Command FE 50: The area looks as it was left: the objects of FE 4F and the picture are where they were. */
void evAreaAsLeft(void) {
    gAreaIsNew = 0;
    gLayerScroll[0] = variableGet(0x330);
    gLayerScroll[1] = variableGet(0x332);
    gScriptObject->pc++;
}

/* Command FE 4F: The place of an object is remembered: object, which of 8. */
void evPlaceRemember(void) {
    s32 object = scriptArgObject(1);

    if (object != 0xFF) {
        gField.watched[scriptArg(2) & 7] = object;
    }
    gScriptObject->pc += 4;
}

/* Command FE 4C: This object is the leader now. */
void evLeader(void) {
    s32 object = scriptArgObject(1);
    s32 i;

    if (object != 0xFF) {
        for (i = 0; i < gFieldMap.nobjects; i++) {
            gFieldMap.objects[i].flags &= ~1;
        }
        gField.leader = object;
        (gMapObjects + object)->flags |= 1;
    }
    gScriptObject->pc += 2;
}

/* Command FE 4B: 1: the object is not drawn, and has no shadow. */
void evInvisible(void) {
    FieldObject *object = gScriptObject;

    if (gScriptCode[object->pc + 1] == 0) {
        object->flags &= ~0x100000;
    } else {
        object->flags |= 0x100000;
    }
    gScriptObject->pc += 2;
}

/* Command FE 52: This character goes to the first place of the party. */
void evPartyFirst(void) {
    s32 character = scriptArg(1);
    s32 i, t;

    for (i = 0; i < 3; i++) {
        if (gParty[i] == character) {
            break;
        }
    }
    if ((u32)(i - 1) < 2) {
        partyModelUnready(i);
        partyModelUnready(0);
        partyModelsExchange(i, 0);
        partyModelReady(0);
        partyModelReady(i);
        t = gParty[0];
        gParty[0] = gParty[i];
        gParty[i] = t;
    }
    gScriptObject->pc += 3;
}

/* Command FE 6A: Turn the angles that decide if a speaker looks left or right. */
void evSpeakerSideTurn(void) {
    gField.speakerTurn = scriptArg(1);
    gScriptObject->pc += 3;
}

/* Command FE 69: 0: put Kid's elements away (into the variables 0x334 and 0x394), 1: give them back to the others. A mistake of the original: how often they can be used is stored as 4 bits, two in a variable, but looked up at i and not at i / 2. */
void evKidElements(void) {
    s32 i;
    u16 element;
    s32 uses;

    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        for (i = 0; i < 0x18; i++) {
            gSave.story[0x1CA + i] = gScriptVars[0x1CA + i] = 0;
            gSave.story[0x19A + i] = gScriptVars[0x19A + i] = 0;
        }
        for (i = 0; i < 0x30; i++) {
            element = gSave.chars[1].grid[i] & 0x1FF;
            if (element < 0x80) {
                gScriptVars[0x19A + i] = element;
                gSave.story[0x19A + i] = element;
                gSave.chars[1].grid[i] &= 0xC000;
                uses = gridUsesRead(i, 1);
                gridUsesWrite(i, 1, 0);
                if (!(i & 1)) {
                    gSave.story[0x1CA + (i >> 1)] = gScriptVars[0x1CA + (i >> 1)] |= uses & 0xFF;
                } else {
                    gSave.story[0x1CA + (i >> 1)] = gScriptVars[0x1CA + (i >> 1)] |= (uses & 0xFF) << 4;
                }
            }
        }
    } else {
        for (i = 0; i < 0x30; i++) {
            elementsGive(gSave.story[0x19A + i], (gSave.story[0x1CA + i] >> ((i & 1) << 2)) & 0xF, 1);
            gSave.story[0x19A + i] = 0;
            gScriptVars[0x19A + i] = 0;
        }
        for (i = 0; i < 0x18; i++) {
            gScriptVars[0x1CA + i] = gSave.story[0x1CA + i] = 0;
        }
    }
    gScriptObject->pc += 2;
}

/* Not now (1)? Something is being loaded or a window is open; then the command is tried again. */
s32 scriptNotNow(void) {
    gScriptWaits = 1;
    if (busyAny() == -1 || windowIsOpen() != 0) {
        gScriptObject->pc--;
        return 1;
    }
    return 0;
}

/* Command FE 4A: Give a character a name. */
void evNameEntry(void) {
    if (scriptNotNow() == 0) {
        gNameEntryWho = scriptArg(1);
        gNameEntryWanted = 1;
        menuProgramLoad(0x1);
        gScriptObject->pc += 3;
    }
}

/* Command FE 5E: The element shop: which. */
void evElementShop(void) {
    if (scriptNotNow() == 0) {
        gShopNumber = scriptArg(1);
        gElementShopWanted = 1;
        menuProgramLoad(0xBD);
        gScriptObject->pc += 3;
    }
}

/* Command FE 67: The trader: which. */
void evTrader(void) {
    if (scriptNotNow() == 0) {
        gShopNumber = scriptArg(1);
        gTraderWanted = 1;
        menuProgramLoad(0xBD);
        gScriptObject->pc += 3;
    }
}

/* Command FE 68: The smith: which. */
void evSmith(void) {
    if (scriptNotNow() == 0) {
        gShopNumber = scriptArg(1);
        gSmithWanted = 1;
        menuProgramLoad(0xBD);
        gScriptObject->pc += 3;
    }
}

/* Command FE 72: The menu. */
void evMenu(void) {
    if (scriptNotNow() == 0) {
        gMenuWanted = 1;
        menuProgramLoad(3);
        gScriptObject->pc++;
    }
}

/* Command FE 85: After the end: all equipment and elements go back, then the game can be saved. */
void evSaveAtEnd(void) {
    s32 i, j;

    if (scriptNotNow() == 0) {
        for (i = 0; i < 0x2C; i++) {
            if (((u32)gSave.recruited[i >> 5] | gSave.oldFriends[i >> 5]) & (1 << (i & 0x1F))) {
                gridTakeAllOut(i);
                if (gSave.chars[i].weapon != 0) {
                    thingGive(gSave.chars[i].weapon);
                    gSave.chars[i].weapon = 0;
                }
                if (gSave.chars[i].armor != 0) {
                    thingGive(gSave.chars[i].armor);
                    gSave.chars[i].armor = 0;
                }
                for (j = 0; j < 3; j++) {
                    if (gSave.chars[i].accessories[j] != 0) {
                        thingGive(gSave.chars[i].accessories[j]);
                        gSave.chars[i].accessories[j] = 0;
                    }
                }
            }
        }
        gScriptVars[0x3F] = 3;
        gSave.story[0x3F] = 3;
        menuProgramLoad(3);
        {
            FieldObject *object = gScriptObject;
            s32 pc = object->pc;

            gSaveAtEndWanted = 1;
            object->pc = pc + 1;
        }
    }
}

/* Command FE 84: New Game+: keep the save data and choose a saved game. */
void evNewGamePlus(void) {
    if (scriptNotNow() == 0) {
        SaveData *data;
        FieldObject *object;
        s32 t;

        gNewGamePlusStarting = 1;
        data = memTake(0x37D0, 0);
        gOldSave = data;
        *data = gSave;
        menuProgramLoad(3);
        object = gScriptObject;
        t = object->pc;
        gNewGamePlusWanted = 1;
        object->pc = t + 1;
    }
}

/* Command FE 59: The start screen. */
void evStartScreen(void) {
    if (scriptNotNow() == 0) {
        menuProgramLoad(3);
        gStartScreenWanted = 1;
        gScriptObject->pc++;
    }
}

/* Command FE 4E: 1: the leader always runs. */
void evAlwaysRun(void) {
    gField.bits.bit.alwaysRuns = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 5F: 1: never leave out the motions of the object. */
void evEveryFrame(void) {
    gScriptObject->state2.bit.everyFrame = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 5D: 0: a character has to stay in the party, 1: not any more. */
void evCharPin(void) {
    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        charPin(scriptArg(2));
    } else {
        charUnpin(scriptArg(2));
    }
    gScriptObject->pc += 4;
}

/* Command FE 60: 0: a character is gone for now, 1: is there again. */
void evCharGone(void) {
    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        charSetGone(scriptArg(2));
    } else {
        charSetBack(scriptArg(2));
    }
    gScriptObject->pc += 4;
}

/* Command FE 61: Wait until the menu, shop and so on are over. */
void evScreensWait(void) {
    if (gPartyScreenWanted == 0 && gMonsterMenuWanted == 0 && gNameEntryWanted == 0 && gElementShopWanted == 0 && gTraderWanted == 0 && gMenuWanted == 0 && gSaveAtEndWanted == 0 && gSmithWanted == 0 && gStartScreenWanted == 0 && gNewGamePlusWanted == 0) {
        gScriptObject->pc += 1;
    } else {
        gScriptWaits = 1;
        gScriptObject->pc -= 1;
    }
}

/* Command FE 66: The trail begins anew here. */
void evTrailsReset(void) {
    s32 i;

    if (gPartyObjects[0] != 0xFF) {
        for (i = 0; i < 0x80; i++) {
            trailAdd(gField.leader, 0);
        }
    }
    if (gPartyObjects[1] != 0xFF) {
        for (i = 0; i < 0x80; i++) {
            trailAdd(gPartyObjects[1], 1);
        }
    }
    gScriptObject->pc += 1;
}

/* How many bits are set in both? */
s32 bitsCountBoth(s32 bits, s32 mask) {
    s32 n = 0;
    u16 x = bits & mask;
    s32 i;

    for (i = 15; i >= 0; i--) {
        if (x & 1) {
            n++;
        }
        x >>= 1;
    }
    return n;
}

/* Command FE 7D: Take elements, armor and accessories from a character. */
void evCharStrip(void) {
    s32 character = scriptArg(1);
    s32 i;

    gridTakeAllOut(character);
    for (i = 0; i < 3; i++) {
        if (gSave.chars[character].accessories[i] != 0) {
            thingGive(gSave.chars[character].accessories[i]);
            gSave.chars[character].accessories[i] = 0;
        }
    }
    gScriptObject->pc += 3;
}

/* Command FE 7C: Give a character another weapon. */
void evCharWeapon(void) {
    s32 weapon = scriptArg(3);

    itemsGive(gSave.chars[scriptArg(1)].weapon, 1);
    gSave.chars[scriptArg(1)].weapon = weapon;
    gScriptObject->pc += 5;
}

/* Put an element into the last place of a level; what is there goes back to the others. */
void scriptGridPutLast(s32 level) {
    s32 i, place;
    s32 character = scriptArg(1);
    s32 old;

    i = 0;
    place = 0;
    for (; i < level; i++) {
        if (i == level - 1) {
            place += bitsCountBoth(gSave.chars[character].gridOpen[i], 0xFF);
        } else {
            place += bitsCountBoth(gSave.chars[character].gridOpen[i], 0xFFFF);
        }
    }
    place--;
    old = gSave.chars[character].grid[place] & 0x1FF;
    if (old != 0 && old < 0x80) {
        elementsGive(old, 1, 1);
    }
    gSave.chars[character].grid[place] = (scriptArg(3) - 0x200) | (gSave.chars[character].grid[place] & 0xC000);
    gScriptObject->pc += 5;
}

/* Command FE 73: An element at the end of level 7: character, element. */
void evGridLevel7(void) {
    scriptGridPutLast(7);
}

/* Command FE 74: ... of level 5. */
void evGridLevel5(void) {
    scriptGridPutLast(5);
}

/* Command FE 79: ... of level 3. */
void evGridLevel3(void) {
    scriptGridPutLast(3);
}

/* Command FE 65: 0: another disc is needed: which. Else: wait until it is there. */
void evDiscChange(void) {
    FieldObject *object = gScriptObject;
    s32 pc = object->pc;

    gScriptWaits = 1;
    if (gScriptCode[pc + 1] == 0) {
        gDiscChangeWanted = 1;
        variableSet(0x42, scriptArg(2));
        gScriptObject->pc += 4;
    } else {
        object->pc = gDiscChangeWanted ? pc - 1 : pc + 2;
    }
}

/* Command FE 77: The buttons that work. */
void evButtonsAllowed(void) {
    gField.buttons = scriptArgU16(1);
    gScriptObject->pc += 3;
}

/* Command FE 76: variable = place in the song. */
void evVarSongPlace(void) {
    s32 variable = scriptArgU16(1) & 0xFFFF;

    variableSet(variable, songGetPlace());
    gScriptObject->pc += 3;
}

/* Command FE 7B: The color of Serge. */
void evSergeColor(void) {
    s32 element = scriptArg(1);

    gSave.chars[0].element = (gSave.chars[0].element & 7) | (1 << (element + 3));
    gScriptObject->pc += 3;
}

/* Command E9: If picture n for the windows has been found; else go on at another place. */
void evIfWindowPicture(void) {
    s32 n = scriptArg(1);

    if ((gSave.windowPictures >> n) & 1) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc = scriptArgU16(3);
    }
}

/* Command FE 7A: Picture n for the windows has been found. */
void evWindowPictureFound(void) {
    s32 n = scriptArg(1);

    gSave.windowPictures |= 1 << n;
    gScriptObject->pc += 3;
}

/* Command FE 75: Choose three monsters: which row. */
void evMonsterScreen(void) {
    if (busyAny() == -1) {
        gScriptObject->pc--;
    } else {
        FieldObject *object;
        s32 t;

        gMonsterChoiceRow = scriptArg(1);
        object = gScriptObject;
        t = object->pc;
        gMonsterMenuWanted = 1;
        object->pc = t + 3;
    }
    gScriptWaits = 1;
}

/* Command FE 5B: Choose the party. */
void evPartyScreen(void) {
    if (busyAny() == -1) {
        gScriptObject->pc--;
    } else {
        gPartyScreenWanted = 1;
        gScriptObject->pc++;
    }
    gScriptWaits = 1;
}

/* Command FE 71: 1: Kid has another face (0x5B). */
void evKidFace(void) {
    gField.bits.bit.otherFace = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 5A: 1: the light of the object does not depend on the floor. */
void evOwnLight(void) {
    gScriptObject->state.bit.ownLight = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command FE 58: How the object is drawn: 0: as usual, 1: transparent as before, else: 2 and 3 are actor flags 0x40 and 0x20. */
void evDrawMode(void) {
    FieldObject *object = gScriptObject;

    switch (gScriptCode[object->pc + 1]) {
    case 0:
        object->state.w &= ~0x40000000;
        break;
    case 1:
        object->state.w |= 0x40000000;
        break;
    default:
        gScriptObject->state.w |= 0x40000000;
        gScriptObject->state2.b[0] = gScriptCode[gScriptObject->pc + 1];
        break;
    }
    gScriptObject->pc += 2;
}

/* Command FE 7E: If Mojo still has this name, he is called Mojoy now. */
void evMojoRename(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (gSave.names[0x1B].b[i] != gMojoName[i]) {
            gScriptObject->pc++;
            return;
        }
    }
    gSave.names[0x1B].b[4] = 100;
    gSave.names[0x1B].b[5] = 0;
    gScriptObject->pc += 1;
}

/* Command FE: The next byte is the number of another command. */
void evMore(void) {
    s32 pc = ++gScriptObject->pc;

    gMoreCommands[gScriptCode[pc]]();
}

/* Run up to n commands of the script of gScriptObject. In the first run (gScriptStops is 0) there is no limit. */
void scriptRunCommands(s32 n) {
    s32 i;

    gScriptWaits = 0;
    gCommandsLeft = n;
    busyTellScripts();
    for (i = 0; i < gCommandsLeft; i++) {
        FieldObject *object = gScriptObject;
        u8 *code = gScriptCode;

        code += object->pc;
        if (*code == 0) {
            object->scripts[object->slot].priority = 0xF;
            object->scripts[object->slot].entry = 0xFF;
            return;
        }
        gScriptCommands[*code]();
        if (gScriptStops == 0) {
            i = 0;
            gCommandsLeft = 0xFFFF;
        } else if (i >= 0x41) {
            return;
        }
        if (gScriptWaits == 1 && gScriptStops == 1) {
            return;
        }
    }
}
