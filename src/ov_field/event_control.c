#include "field.h"
#include "ov_field/field_parts.h"

/* Commands of the field scripts: jumps, standing, turning, waiting, control by the player, other scripts. */

/* Command 3E: Go on n commands of three bytes (01 address) further: a table of places to jump to. */
void evJumpTable(void) {
    s32 n = scriptArg(1);

    gScriptObject->pc += 3;
    gScriptObject->pc += n * 3;
}

/* Command 3D: Which motion the object shows when it: 0 stands, 1 walks, 2 runs, 3 falls, 4, 6 climbs, 5 waits for long, 7, 8 turns. */
void evMotionFor(void) {
    switch (gScriptCode[gScriptObject->pc + 1]) {
    case 0:
        gScriptObject->standMotion = scriptArg(2);
        break;
    case 1:
        gScriptObject->walkMotion = scriptArg(2);
        break;
    case 2:
        gScriptObject->runMotion = scriptArg(2);
        break;
    case 3:
        gScriptObject->fallMotion = scriptArg(2);
        break;
    case 4:
        gScriptObject->climbMotionA = scriptArg(2);
        break;
    case 5:
        gScriptObject->idleMotion = scriptArg(2);
        break;
    case 6:
        gScriptObject->climbMotionB = scriptArg(2);
        break;
    case 7:
        gScriptObject->turnMotionA = scriptArg(2);
        break;
    case 8:
        gScriptObject->turnMotionB = scriptArg(2);
        break;
    }
    gScriptObject->pc += 4;
}

/* Command 3B: Stand still from now on (for ever). */
void objectStandStill(void) {
    gScriptObject->walkAngle |= 0x8000;
    vectorClear(&gScriptObject->move);
    gScriptWaits = 1;
}

/* Command 3A: Stand still. */
void evStandStill(void) {
    objectStandStill();
    gScriptObject->pc++;
}

/* Command 35: 0: show an object, 1: do not draw it. */
void evObjectDraw(void) {
    s32 object = scriptArgObject(2);

    if (object != 0xFF) {
        if (gScriptCode[gScriptObject->pc + 1] == 0) {
            gFieldMap.objects[object].flags &= ~0x20;
            gFieldMap.objects[object].state.w |= 0x20000000;
        } else {
            gMapObjects[object].flags |= 0x20;
        }
    }
    gScriptObject->pc += 3;
}

/* Command D6: The object that runs this is carried by another one (at this bone). 0: not any more. */
void evCarriedBy(void) {
    s32 object;

    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        gScriptObject->holder = 0;
        gScriptObject->flags &= ~0x800000;
    } else {
        object = scriptArgObject(1);
        if (object != 0xFF) {
            gMapObjects[object].state.w |= 0x200;
            gScriptObject->holder = object;
            gScriptObject->state.w |= 0x200;
            gScriptObject->bone = scriptArg(2);
            gScriptObject->flags |= 0x800000;
        }
    }
    gScriptObject->pc += 4;
}

/* Command 33: Turn an object towards another one. */
void evObjectTurnToObject(void) {
    s32 object = scriptArgObject(1);
    s32 other = scriptArgObject(2);

    if (object != 0xFF) {
        gFieldMap.objects[object].angle = (-ratan2((gFieldMap.objects[other].z.w - gFieldMap.objects[object].z.w) >> 16, (gFieldMap.objects[other].x.w - gFieldMap.objects[object].x.w) >> 16) & 0xFFF) | 0x8000;
        if (gAreaIsSetUp == 0) {
            gFieldMap.objects[object].state.w |= 0x4000;
        }
    }
    gScriptObject->pc += 3;
}

/* Command 31: Turn an object to an angle. */
void evObjectTurnTo(void) {
    s32 object = scriptArgObject(1);

    if (object != 0xFF) {
        gFieldMap.objects[object].angle = (scriptArg(2) & 0xFFF) | 0x8000;
        if (gAreaIsSetUp == 0) {
            gFieldMap.objects[object].state.w |= 0x4000;
        }
    }
    gScriptObject->pc += 4;
}

/* Command A0: Stroll about. 1: does not stand still in between. */
void evStroll(void) {
    s32 step;

    if (--gScriptObject->strollTime < 0) {
        gScriptObject->state.w = (gScriptObject->state.w & ~4) | ((rand() & 1) << 2);
        gScriptObject->strollTime = (rand() & 0x1F) + 0x20;
    }
    if (!(gScriptObject->state.bit.strolls)) {
        gScriptObject->walkAngle = gScriptObject->angle | 0x8000;
        gScriptObject->motion = gScriptObject->standMotion;
        gScriptObject->state2.w |= 0x100;
        if (gScriptCode[gScriptObject->pc + 1] != 1) {
            goto end;
        }
    }
    gScriptObject->motion = gScriptObject->walkMotion;
    gScriptObject->state2.w |= 0x100;
    if (!(rand() & 0xFF)) {
        gScriptObject->state.w = (gScriptObject->state.w & ~8) | ((rand() & 1) << 3);
    }
    if (gScriptObject->state.bit.strollSide) {
        step = 0x80;
    } else {
        step = -0x80;
    }
    if (!(rand() & 0xF)) {
        if (rand() & 7) {
            gScriptObject->walkAngle = (gScriptObject->angle + step) & 0xFFF;
        } else {
            gScriptObject->walkAngle = (gScriptObject->angle - step) & 0xFFF;
        }
        gScriptObject->motion = gScriptObject->walkMotion;
        gScriptObject->state2.w |= 0x100;
    } else {
        gScriptObject->walkAngle = gScriptObject->angle & 0xFFF;
        gScriptObject->motion = gScriptObject->walkMotion;
        gScriptObject->state2.w |= 0x100;
    }
end:
    gScriptObject->pc += 2;
}

/* Command 9F: The object has no face and no name. */
void evNoSpeaker(void) {
    gScriptObject->speaker = -1;
    gScriptObject->pc++;
}

/* Command 9E: Whose face and name are shown when the object says something. */
void evSpeaker(void) {
    s16 speaker = scriptArg(1);

    gScriptObject->speaker = speaker;
    gScriptObject->pc += 3;
}

/* Command 9D: Close the window of an object. */
void evWindowClose(void) {
    s32 object = scriptArgObject(1);

    if (object != 0xFF) {
        s32 window = windowOfObject(object);

        if (window != -1) {
            DrawSync(0);
            fieldWindowClose(window);
        }
    }
    gScriptObject->pc += 2;
}

/* Command 2E: Turn towards an object. */
void evTurnToObject(void) {
    s32 object = scriptArgObject(1);

    if (object != 0xFF) {
        gScriptObject->angle = (-ratan2((gMapObjects[object].z.w - gScriptObject->z.w) >> 16, (gMapObjects[object].x.w - gScriptObject->x.w) >> 16) & 0xFFF) | 0x8000;
        if (gAreaIsSetUp == 0) {
            gScriptObject->state.w |= 0x4000;
        }
    }
    gScriptObject->pc += 2;
}

/* Command 2D: Wait some frames. */
void evWait(void) {
    if (gScriptObject->scripts[gScriptObject->slot].wait == 0) {
        gScriptObject->scripts[gScriptObject->slot].wait = scriptArg(1);
    } else {
        gScriptObject->scripts[gScriptObject->slot].wait--;
    }
    if (gScriptObject->scripts[gScriptObject->slot].wait == 0) {
        gScriptObject->pc += 3;
    }
    gScriptWaits = 1;
}

/* Command 2B: The player can move the leader again, as far as this object is concerned. 1: no object holds it any more. */
void evControlOn(void) {
    FieldObject *object = gScriptObject;
    s32 i;

    if (gScriptCode[object->pc + 1] == 0) {
        object->state.w &= ~1;
    } else {
        for (i = 0; i < gFieldMap.nobjects; i++) {
            gFieldMap.objects[i].state.w &= ~1;
        }
    }
    gScriptObject->pc += 2;
}

/* Command 2C: The player cannot move the leader until 2B. */
void evControlOff(void) {
    FieldObject *object = gScriptObject;

    object->state.w |= 1;
    gField.bits.w |= 2;
    gCommandsLeft += 0x40;
    object->pc++;
}

/* Command 0F: The object gets a model of the area. */
void evModel(void) {
    s32 n;
    Actor *actor;

    n = scriptArg(1);
    actor = actorCreate(gAreaModels[n].model, 0);
    gScriptObject->actor = actor;
    actorClearFlags(actor, ACTOR_SHADOW);
    actorSetTexture(gScriptObject->actor, 1, 0, gAreaModels[n].x, gAreaModels[n].y);
    actorSetClut(gScriptObject->actor, gAreaModels[n].clutX, gAreaModels[n].clutY);
    if (!gModelUvMoved[n]) {
        actorMoveUvDown(gScriptObject->actor);
        gModelUvMoved[n] = 1;
    }
    if (gScriptObject->actor->scripts == 0) {
        gScriptObject->standMotion = 0;
        gScriptObject->motion = 0;
        gScriptObject->state2.w |= 0x100;
    } else {
        gScriptObject->state2.w |= 0x800;
    }
    actorSetMotionSpeed(gScriptObject->actor, 0x80);
    actorStartMotion(gScriptObject->actor, objectMotionNumber(gScriptObject, gScriptObject->standMotion), 0);
    actorUpdateMotion(gScriptObject->actor);
    actorBoneMatrices(gScriptObject->actor);
    gParentMatrix = (MATRIX *)gScriptObject;
    actorWorldMatrices(gScriptObject->actor);
    objectSizeFromModel(gScriptObject->actor, gScriptObject);
    objectToFloor(gScriptObjectIndex, 0);
    gScriptObject->unused26D = 0;
    gScriptObject->model = n;
    gScriptObject->flags = (gScriptObject->flags & ~0x4000) | 0x200100;
    gScriptObject->pc += 3;
}

/* Command D1: The same for a monster: it is there only until it has been beaten. */
void evMonster(void) {
    s32 n;
    Actor *actor;

    n = scriptArg(1);
    actor = actorCreate(gAreaModels[n].model, 0);
    gScriptObject->actor = actor;
    actorClearFlags(actor, ACTOR_SHADOW);
    actorSetTexture(gScriptObject->actor, 1, 0, gAreaModels[n].x, gAreaModels[n].y);
    actorSetClut(gScriptObject->actor, gAreaModels[n].clutX, gAreaModels[n].clutY);
    if (!gModelUvMoved[n]) {
        actorMoveUvDown(gScriptObject->actor);
        gModelUvMoved[n] = 1;
    }
    if (gScriptObject->actor->scripts == 0) {
        gScriptObject->standMotion = 0;
        gScriptObject->motion = 0;
        gScriptObject->state2.w |= 0x100;
    }
    actorSetMotionSpeed(gScriptObject->actor, 0x80);
    actorStartMotion(gScriptObject->actor, objectMotionNumber(gScriptObject, gScriptObject->standMotion), 0);
    actorUpdateMotion(gScriptObject->actor);
    actorBoneMatrices(gScriptObject->actor);
    gParentMatrix = (MATRIX *)gScriptObject;
    actorWorldMatrices(gScriptObject->actor);
    objectSizeFromModel(gScriptObject->actor, gScriptObject);
    objectToFloor(gScriptObjectIndex, 0);
    gScriptObject->model = n;
    gScriptObject->flags = (gScriptObject->flags & ~0x4000) | 0x200100;
    if (areaBitIsSet(gMonsterCount)) {
        gScriptObject->flags |= 0x200030;
    }
    gScriptObject->beaten = gMonsterCount;
    gScriptObject->state2.w |= 0x800;
    gScriptObject->state.w |= 0x100000;
    gScriptObject->unused26D = 0;
    gMonsterCount++;
    gScriptObject->pc += 3;
}

/* Command 0E: The object is this character. If it is not in the party, the object goes away. */
void evIsCharacter(void) {
    u32 place = charPartyPlace(scriptCharNumber(scriptArg(1)));
    s32 i;

    if (place != -1) {
        gScriptObject->unused26D = 0;
        if (place == 0) {
            gField.leader = gScriptObjectIndex;
            gScriptObject->flags |= 1;
        }
        gScriptObject->character = gScriptObject->speaker = *(u16 *)&gParty[place];
        gPartyObjects[place] = gScriptObjectIndex;
        objectSetPartyModel(gScriptObject, place);
        if (gJoinsInArea == 0) {
            leaderToEntrance(variableGet(2));
        }
        if (place < 2) {
            for (i = 0; i < 0x80; i++) {
                gTrails[place][i].x = gScriptObject->x.w >> 16;
                gTrails[place][i].y = gScriptObject->y.w >> 16;
                gTrails[place][i].z = gScriptObject->z.w >> 16;
            }
        }
        gScriptObject->flags |= 0x400000;
    } else {
        gScriptStops = 1;
        gScriptWaits = 1;
        gScriptObject->flags |= 0x30;
    }
    gScriptObject->state2.w |= 0x800;
    gScriptObject->pc += 3;
}

/* The object has just moved: some time until it may show idleMotion. */
void idleWaitStart(void) {
    gScriptObject->idleWait = (rand() & 0x3FF) + 0x200;
}

/* Command D0: If the stick is not moved (much). */
void evIfStickStill(void) {
    s32 moved = 0;

    if (CONTROLLERS.first.analog == 1) {
        if ((u32)(CONTROLLERS.first.stickY - 0x4C) >= 0x69 || CONTROLLERS.first.stickX < 0x4C || CONTROLLERS.first.stickX >= 0xB5) {
            moved = 1;
        }
    }
    if (moved) {
        gScriptObject->pc += 3;
    } else {
        gScriptObject->pc = scriptArgU16(1);
    }
}

/* Command 0A: Each frame for the party. The leader goes where the player wants: a sprain (0x10) keeps it from running, the flu (0x20) leads it astray. The others follow on its trail; on ladders exactly. */
void evPartyControl(void) {
    VECTOR way, b;
    s32 i, sprained, flu, trail, point, angle, x, y, z, distance, distance2, speed, locked, triangle;

    sprained = 0;
    flu = 0;
    for (i = 0; i < 3; i++) {
        s32 id = gParty[i];

        if (id != 0xFF) {
            s32 status = gSave.chars[id].itemStatus | (s32)gSave.chars[id].status;

            if (status & 0x10) {
                sprained++;
            }
            if (status & 0x20) {
                flu++;
            }
        }
    }
    locked = gButtonsOffFrames;
    if ((gScriptObject->flags & 1) && (gScriptObject->ground & 0xC800)) {
        locked = 0;
    }
    if (!(gField.bits.bit.gatherRuns) && locked == 0) {
        if (gScriptObject->flags & 1) {
            if (!(gField.bits.w & 6)) {
                if ((gHeld & 0x40) && sprained == 0) {
                    if (!(gRunSettings & 1)) {
                        gScriptObject->motion = gScriptObject->runMotion;
                        gScriptObject->state2.w |= 0x100;
                        gScriptObject->state.w |= 2;
                    } else {
                        gScriptObject->motion = gScriptObject->walkMotion;
                        gScriptObject->state2.w |= 0x100;
                        gScriptObject->state.w &= ~2;
                    }
                } else {
                    if ((gRunSettings & 1) && sprained == 0) {
                        gScriptObject->motion = gScriptObject->runMotion;
                        gScriptObject->state2.w |= 0x100;
                        gScriptObject->state.w |= 2;
                    } else {
                        gScriptObject->motion = gScriptObject->walkMotion;
                        gScriptObject->state2.w |= 0x100;
                        gScriptObject->state.w &= ~2;
                    }
                }
                if (CONTROLLERS.first.analog == 1) {
                    gStickDistance = length2(0x7F - CONTROLLERS.first.stickY, CONTROLLERS.first.stickX - 0x7F);
                    gStickDistanceNow = gStickDistance;
                    if (CONTROLLERS.first.stickY >= 0x4C && CONTROLLERS.first.stickY <= 0xB4 && CONTROLLERS.first.stickX >= 0x4C && CONTROLLERS.first.stickX <= 0xB4) {
                        gScriptObject->walkAngle = gButtonAngles[(gHeld >> 12) ^ 0xF];
                        gStickDistance = 0;
                        gStickDistanceNow = 0;
                    } else {
                        gScriptObject->walkAngle = -ratan2(0x7F - CONTROLLERS.first.stickY, CONTROLLERS.first.stickX - 0x7F) & 0xFFF;
                        if (gStickDistance >= 0x7D && (gRunSettings & 2)) {
                            if ((gHeld & 0x40) && (gRunSettings & 1)) {
                            walk:
                                gScriptObject->motion = gScriptObject->walkMotion;
                                gScriptObject->state2.w |= 0x100;
                                gScriptObject->state.w &= ~2;
                            } else {
                                if (sprained != 0) {
                                    goto walk;
                                }
                                gScriptObject->motion = gScriptObject->runMotion;
                                gScriptObject->state2.w |= 0x100;
                                gScriptObject->state.w |= 2;
                            }
                        }
                    }
                    if (!(CONTROLLERS.first.rightY >= 0x4C && CONTROLLERS.first.rightY <= 0xB4 && CONTROLLERS.first.rightX >= 0x4C && CONTROLLERS.first.rightX <= 0xB4)) {
                        gScriptObject->angle = (-ratan2(0x7F - CONTROLLERS.first.rightY, CONTROLLERS.first.rightX - 0x7F) & 0xFFF) | 0x8000;
                    }
                } else {
                    gScriptObject->walkAngle = gButtonAngles[(gHeld >> 12) ^ 0xF];
                }
                if (gScriptObject->ground & 0xC800) {
                    gScriptObject->motion = gScriptObject->walkMotion;
                    gScriptObject->state2.w |= 0x100;
                    gScriptObject->state.w &= ~2;
                }
                if (gField.bits.bit.alwaysRuns) {
                    gScriptObject->motion = gScriptObject->runMotion;
                    gScriptObject->state2.w |= 0x100;
                    gScriptObject->state.w |= 2;
                }
                if (gAreaChangeWanted == 1) {
                    gScriptObject->walkAngle |= 0x8000;
                }
                if (!(gScriptObject->walkAngle & 0x8000) && flu != 0) {
                    gScriptObject->walkAngle = (gScriptObject->walkAngle + ((rsin(gFluAngle) << 9) >> 12)) & 0xFFF;
                }
                if (!(gScriptObject->walkAngle & 0x8000) || (gScriptObject->ground & 0x800)) {
                    if (gScriptObject->ground & 0x10000) {
                        if (!(gScriptObject->state.bit.running)) {
                            gPoisonSteps += 2;
                        } else {
                            gPoisonSteps += 5;
                        }
                    } else {
                        gPoisonSteps = 0;
                    }
                    idleWaitStart();
                    if (!(gScriptObject->walkAngle & 0x8000)) {
                        gScriptObject->walkAngle = (gScriptObject->walkAngle + gField.padAngle) & 0xFFF;
                    } else {
                        gScriptObject->motion = gScriptObject->standMotion;
                        gScriptObject->state2.w |= 0x100;
                    }
                    trailAdd(gScriptObjectIndex, 0);
                }
            } else {
                gScriptObject->walkAngle = gScriptObject->lookAngle | 0x8000;
                gScriptObject->motion = gScriptObject->standMotion;
                gScriptObject->state2.w |= 0x100;
            }
        } else {
            gScriptObject->flags |= 0xC0;
            x = gScriptObject->x.w >> 16;
            z = gScriptObject->z.w >> 16;
            y = gScriptObject->y.w >> 16;
            distance = length3(x - (gFieldMap.objects[gField.leader].x.w >> 16), y - (gFieldMap.objects[gField.leader].y.w >> 16), z - (gFieldMap.objects[gField.leader].z.w >> 16));
            if (gPartyObject1 == gScriptObjectIndex) {
                distance2 = distance;
                trail = 0;
            } else {
                trail = 1;
                distance2 = length3(x - (gFieldMap.objects[gPartyObject1].x.w >> 16), y - (gFieldMap.objects[gPartyObject1].y.w >> 16), z - (gFieldMap.objects[gPartyObject1].z.w >> 16));
            }
            if (gScriptObject->state.bit.toTrail == 1) {
                point = gScriptObject->trailPoint;
                goto found;
            } else if (gScriptObject->state.bit.onTrail == 1) {
                point = gScriptObject->trailPoint;
                gScriptObject->x.w = gTrails[trail][point].x << 16;
                gScriptObject->y.w = gTrails[trail][point].y << 16;
                gScriptObject->z.w = gTrails[trail][point].z << 16;
                gScriptObject->angle = gScriptObject->walkAngle = gTrails[trail][point].angle;
                gScriptObject->motion = gTrails[trail][point].motion;
                gScriptObject->state2.w |= 0x100;
                if (!(gFieldMap.grounds[gFieldMap.triangles[gTrails[trail][point].triangle].ground] & 0x800) || point == ((gField.trailEnd[trail] - 1) & 0x7F)) {
                    gScriptObject->state.w &= ~0x20000;
                } else {
                    gScriptObject->trailPoint = (gScriptObject->trailPoint + 1) & 0x7F;
                }
                goto done;
            } else if (distance < 0x50 && gGathering == 0) {
                speed = gScriptObject->speed;
                x = gFieldMap.objects[gField.leader].x.w;
                z = gFieldMap.objects[gField.leader].z.w;
                x = (x >> 16) - (gScriptObject->x.w >> 16);
                z = (z >> 16) - (gScriptObject->z.w >> 16);
                angle = ratan2(z, x) & 0xFFF;
                if ((((gFieldMap.objects[gField.leader].angle & 0xFFF) + angle) & 0xFFF) > trail + 0x7FF) {
                    angle += 0x80;
                } else {
                    angle -= 0x80;
                }
                x = -rcos(angle) << 11;
                z = rsin(angle) << 11;
                x += gFieldMap.objects[gField.leader].x.w;
                y = gFieldMap.objects[gField.leader].y.w;
                z = gFieldMap.objects[gField.leader].z.w - z;
                way.vx = (x >> 16) - (gScriptObject->x.w >> 16);
                way.vy = (y >> 16) - (gScriptObject->y.w >> 16);
                way.vz = (z >> 16) - (gScriptObject->z.w >> 16);
                VectorNormal(&way, &b);
                gScriptObject->x.w += b.vx * speed;
                gScriptObject->y.w += b.vy * speed;
                gScriptObject->z.w += b.vz * speed;
                gScriptObject->angle = gScriptObject->walkAngle = -ratan2(z, x) & 0xFFF;
                gScriptObject->angle = gScriptObject->walkAngle = -angle & 0xFFF;
                gScriptObject->state.w |= 0x400;
                gScriptObject->motion = gScriptObject->walkMotion;
                gScriptObject->state2.w |= 0x100;
                idleWaitStart();
                if (trail == 0) {
                    trailAdd(gScriptObjectIndex, 1);
                }
            } else if (distance2 > 0xC8) {
                point = (gField.trailEnd[trail] - 1) & 0x7F;
                angle = 0x64;
                if (!(gFieldMap.grounds[gFieldMap.triangles[gTrails[trail][point].triangle].ground] & 0xC800) && !(gScriptObject->ground & 0xC800)) {
                    angle = 0x32;
                }
                for (i = 0; i < 0x80; i++) {
                    way.vx = x - gTrails[trail][point].x;
                    way.vy = y - gTrails[trail][point].y;
                    way.vz = z - gTrails[trail][point].z;
                    gte_ldlvl(&way);
                    gte_sqr0();
                    gte_stlvnl(&b);
                    if (SquareRoot0(b.vx + b.vy + b.vz) < angle) {
                        break;
                    }
                    point = (point - 1) & 0x7F;
                }
            found:
                gField.trailPoint[trail] = point;
                speed = gScriptObject->speed - ((trail + 1) << 4);
                if (distance2 > 0xE6) {
                    speed += gScriptObject->speed >> 1;
                    speed += 0x20;
                    gScriptObject->motion = gScriptObject->runMotion;
                    gScriptObject->state2.w |= 0x100;
                }
                if (distance2 > 0x15E) {
                    speed = gScriptObject->speed * 3;
                    gScriptObject->motion = gScriptObject->runMotion;
                    gScriptObject->state2.w |= 0x100;
                } else if (distance2 < 0xFA) {
                    gScriptObject->motion = gScriptObject->walkMotion;
                    gScriptObject->state2.w |= 0x100;
                }
                if (!(gScriptObject->state.bit.toTrail)) {
                    if (gFieldMap.grounds[gFieldMap.triangles[gTrails[trail][point].triangle].ground] & 0x800) {
                        gScriptObject->trailPoint = point;
                        gScriptObject->state.w |= 0x20000;
                        gScriptObject->state.w |= 0x40000;
                    }
                } else {
                    distance2 = length3(gTrails[trail][point].x - (gScriptObject->x.w >> 16), gTrails[trail][point].y - (gScriptObject->y.w >> 16), gTrails[trail][point].z - (gScriptObject->z.w >> 16));
                    if ((distance2 << 4) <= speed * 2) {
                        gScriptObject->state.w &= ~0x40000;
                    }
                }
                way.vx = gTrails[trail][point].x - (gScriptObject->x.w >> 16);
                way.vy = gTrails[trail][point].y - (gScriptObject->y.w >> 16);
                way.vz = gTrails[trail][point].z - (gScriptObject->z.w >> 16);
                VectorNormal(&way, &b);
                gScriptObject->x.w += b.vx * speed;
                gScriptObject->y.w += b.vy * speed;
                gScriptObject->z.w += b.vz * speed;
                gScriptObject->angle = gScriptObject->walkAngle = -ratan2(gTrails[trail][point].z - (gScriptObject->z.w >> 16), gTrails[trail][point].x - (gScriptObject->x.w >> 16)) & 0xFFF;
            done:
                gScriptObject->triangle = triangle = gTrails[trail][point].triangle;
                gScriptObject->ground = gFieldMap.grounds[gFieldMap.triangles[triangle].ground];
                gScriptObject->normal.vx = gTrails[trail][point].normalX;
                gScriptObject->normal.vy = gTrails[trail][point].normalY;
                gScriptObject->normal.vz = gTrails[trail][point].normalZ;
                if (trail == 0) {
                    trailAdd(gScriptObjectIndex, 1);
                }
                idleWaitStart();
            } else {
                gScriptObject->motion = gScriptObject->standMotion;
                gScriptObject->state2.w |= 0x100;
            }
        }
        if ((gScriptObject->walkAngle & 0x8000) && !(gScriptObject->state.w & 0x60000)) {
            gScriptObject->motion = gScriptObject->standMotion;
            gScriptObject->state2.w |= 0x100;
        }
    } else {
        gScriptObject->walkAngle = gScriptObject->lookAngle | 0x8000;
    }
    if (!(gField.bits.w & 6) && !(gScriptObject->state.w & 0x60000)) {
        if (gScriptObject->idleWait > 0) {
            gScriptObject->idleWait--;
        } else {
            gScriptObject->motion = gScriptObject->waitMotion;
            gScriptObject->state2.w |= 0x100;
            if (gScriptObject->idleLeft > 0) {
                gScriptObject->idleLeft--;
            } else {
                gScriptObject->idleLeft = (rand() & 0x3FF) + 0x100;
                if (rand() & 1) {
                    gScriptObject->waitMotion = gScriptObject->idleMotion;
                } else {
                    gScriptObject->waitMotion = gScriptObject->standMotion;
                }
            }
        }
    }
    gScriptObject->pc++;
}

/* Command 0B: The same, for ever. */
void evPartyControlLoop(void) {
    s32 pc = gScriptObject->pc;

    evPartyControl();
    gScriptObject->pc = pc;
    gScriptWaits = 1;
}

/* Command FF: Does nothing. */
void evNothing(void) {
    gScriptObject->pc++;
}

/* Command 00: The end of a script. */
void evEnd(void) {
    FieldObject *object = gScriptObject;

    gScriptWaits = 1;
    object->scripts[object->slot].priority = 0xF;
    gScriptStops = 1;
    object->scripts[object->slot].entry = 0xFF;
}

/* Command 01: Go on at another place. */
void evGoto(void) {
    gScriptObject->pc = scriptArgU16(1);
}

__asm__(".section .rodata\n.align 3\n.section .text"); /* the next jump table starts at a multiple of 8, and so does the one after it */

/* Command 02: If: two values (byte 5, upper half: which of them are variables), the comparison (lower half), where to go on if it is not true. */
void evIf(void) {
    s32 right = 0;
    s32 left = right;
    s32 yes;

    switch (COMMAND[5] & 0xF0) {
    case 0:
        left = variableGet(scriptArgU16(1));
        right = variableGet(scriptArgU16(3));
        if (variableIsUnsigned(scriptArgU16(1)) != 0) {
            right &= 0xFFFF;
        } else {
            right = (s16)right;
        }
        break;
    case 0x40:
        left = variableGet(scriptArgU16(1));
        right = scriptArgS16(3);
        if (variableIsUnsigned(scriptArgU16(1)) != 0) {
            right &= 0xFFFF;
        }
        break;
    case 0x80:
        left = scriptArgS16(1);
        right = variableGet(scriptArgU16(3));
        if (variableIsUnsigned(scriptArgU16(3)) != 0) {
            left &= 0xFFFF;
        }
        break;
    case 0xC0:
        left = scriptArgS16(1);
        right = scriptArgS16(3);
        break;
    }
    yes = 0;
    switch (COMMAND[5] & 0xF) {
    case 0:
        if (left == right) {
            yes++;
        }
        break;
    case 1:
        if (left != right) {
            yes++;
        }
        break;
    case 2:
        if (left > right) {
            yes++;
        }
        break;
    case 3:
        if (left < right) {
            yes++;
        }
        break;
    case 4:
        if (left >= right) {
            yes++;
        }
        break;
    case 5:
        if (left <= right) {
            yes++;
        }
        break;
    case 6:
        if (left & right) {
            yes++;
        }
        break;
    case 7:
        if (left != right) {
            yes++;
        }
        break;
    case 8:
        if (left | right) {
            yes++;
        }
        break;
    case 9:
        if (left & right) {
            yes++;
        }
        break;
    case 10:
        if (~left & right) {
            yes++;
        }
        break;
    }
    if (yes == 1) {
        gScriptObject->pc += 8;
    } else {
        gScriptObject->pc = scriptArgU16(6);
    }
}

__asm__(".section .rodata\n.align 3\n.section .text");

/* Command 05: Call a part of the script; up to four calls deep. */
void evCall(void) {
    FieldObject *object = gScriptObject;

    if (object->ncalls != 4) {
        object->calls[object->ncalls] = object->pc + 3;
        gScriptObject->pc = scriptArgU16(1);
        gScriptObject->ncalls++;
    } else {
        gScriptWaits = 1;
    }
}

/* Command 0D: Return from it; or the end of the script. */
void evReturn(void) {
    FieldObject *self = gScriptObject;
    u8 n = self->ncalls;

    if (n == 0) {
        gScriptStops = 1;
        self->scripts[self->slot].priority = 0xF;
        gScriptWaits = 1;
        self->scripts[self->slot].entry = 0xFF;
    } else {
        FieldObject *caller;

        self->ncalls = n - 1;
        caller = gScriptObject;
        caller->pc = caller->calls[caller->ncalls];
    }
}

/* Command 03: The end of the script, and script 1 (what the object always does) starts from the beginning. */
void evRestart(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (gScriptObject->scripts[i].priority == 7) {
            s32 v = scriptGetEntry(gScriptObjectIndex, 1);
            FieldObject *object = gScriptObject;

            object->scripts[i].pc = v;
            object->scripts[i].priority = 0xF;
            object->scripts[i].left = -1;
            object->scripts[i].pc = 0xFFFF;
            object->scripts[i].awaited = 0;
            object->scripts[i].callState = 0;
            object->scripts[i].wait = 0;
            object->scripts[i].keepAngle = 0;
            object->scripts[i].entry = 0xFF;
        }
    }
    gScriptObject->scripts[gScriptObject->slot].priority = 0xF;
    gScriptWaits = 1;
    gScriptObject->scripts[gScriptObject->slot].entry = 0xFF;
}

/* Command 04: End all scripts of the object. What should end its calls as well (ncalls) hits object 8 of the area instead, whoever that is: a bug of the original. */
s32 evEndAll(void) {
    s32 i;
    FieldObject *object, *self, **objects;

    for (i = 0; i < 8; i++) {
        gScriptObject->scripts[i].awaited = 0;
        gScriptObject->scripts[i].callState = 0;
        gScriptObject->scripts[i].wait = 0;
        gScriptObject->scripts[i].keepAngle = 0;
        gScriptObject->scripts[i].priority = 0xF;
        gScriptObject->scripts[i].left = -1;
        gScriptObject->scripts[i].pc = 0xFFFF;
        gScriptObject->scripts[i].entry = 0xFF;
        gScriptObject->scripts[i].calledSlot = 0;
    }
    self = gScriptObject;
    objects = &gMapObjects;
    object = (FieldObject *)(i * sizeof(FieldObject) + (s32)*objects); /* one behind the last: i is 8 here; FAKE: written so that the order stays */
    object->ncalls = 0;
    gScriptWaits = 1;
    object->state.w &= ~0x80;
    self->slot = 0;
    self->pc = 0;
    self->state.w &= ~1;
}

/* Argument of a script command that means an object. 0xFF, 0xFE, 0xFD: the first, second, third of the party, 0xFB: itself, from 0x80 on: a character. Returns 0xFF if there is none. */
s32 scriptArgObject(s32 n) {
    s32 v = gScriptCode[gScriptObject->pc + n];

    if (v == 0xFF) {
        v = gPartyObjects[0];
    } else if (v == 0xFE) {
        v = gPartyObject1;
    } else if (v == 0xFD) {
        v = gPartyObject2;
    } else {
        if (v == 0xFB) {
            v = gScriptObjectIndex;
        }
        if (v >= 0x80) {
            v = charPartyPlace(v - 0x80);
            if (v == -1) {
                v = 0xFF;
            } else {
                v = gPartyObjects[v];
            }
        }
    }
    return v;
}

/* -1: the object has that script to run already. */
s32 objectHasScript(FieldObject *object, s32 entry) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (entry == object->scripts[i].entry) {
            return -1;
        }
    }
    return 0;
}

/* Command 07: Another object has to run one of its scripts: object, script (5 bits) and priority. Goes on at once. */
void evObjectRun(void) {
    s32 id;
    FieldObject *object;
    s32 i;

    id = scriptArgObject(1);
    if (busyButSongOrFace() == -1) {
        gScriptWaits = 1;
        return;
    }
    if (id != 0xFF) {
        object = &gMapObjects[id];
        if (object->flags & 0x10) {
            gScriptObject->scripts[gScriptObject->slot].callState = 0;
            object->scripts[gScriptObject->scripts[gScriptObject->slot].calledSlot].awaited = 0;
        } else if (objectHasScript(object, gScriptCode[gScriptObject->pc + 2] & 0x1F) != -1) {
            for (i = 0; i < 8; i++) {
                if (object->scripts[i].priority == 15 && object->scripts[i].awaited == 0) {
                    object->scripts[i].pc = scriptGetEntry(id, gScriptCode[gScriptObject->pc + 2] & 0x1F);
                    object->scripts[i].priority = gScriptCode[gScriptObject->pc + 2] >> 5;
                    object->scripts[i].entry = gScriptCode[gScriptObject->pc + 2] & 0x1F;
                    gScriptObject->pc += 3;
                    return;
                }
            }
            return;
        }
    }
    gScriptObject->pc += 3;
}

/* Command 09: ... waits until it is done. */
void evObjectRunWait(void) {
    s32 id = scriptArgObject(1);
    s32 i, slot;
    FieldObject *object;

    if (busyButSongOrFace() == -1) {
        gScriptWaits = 1;
        return;
    }
    if (id != 0xFF) {
        object = &gFieldMap.objects[id];
        if (object->flags & 0x10) {
            gScriptObject->scripts[gScriptObject->slot].callState = 0;
            object->scripts[gScriptObject->scripts[gScriptObject->slot].calledSlot].awaited = 0;
        } else {
            switch (gScriptObject->scripts[gScriptObject->slot].callState) {
            case 0:
                if (objectHasScript(object, gScriptCode[gScriptObject->pc + 2] & 0x1F) == -1) {
                    break;
                }
                for (i = 0; i < 8; i++) {
                    if (object->scripts[i].priority == 15 && object->scripts[i].awaited == 0) {
                        object->scripts[i].pc = scriptGetEntry(id, gScriptCode[gScriptObject->pc + 2] & 0x1F);
                        object->scripts[i].priority = gScriptCode[gScriptObject->pc + 2] >> 5;
                        object->scripts[i].entry = gScriptCode[gScriptObject->pc + 2] & 0x1F;
                        gScriptObject->scripts[gScriptObject->slot].calledSlot = i;
                        object->scripts[gScriptObject->scripts[gScriptObject->slot].calledSlot].awaited = 1;
                        gScriptObject->scripts[gScriptObject->slot].callState = 1;
                        return;
                    }
                }
                return;
            case 1:
                slot = gScriptObject->scripts[gScriptObject->slot].calledSlot;
                if (object->slot == slot || object->scripts[slot].priority == 15) {
                    gScriptObject->scripts[gScriptObject->slot].callState = 2;
                } else {
                    gScriptWaits = 1;
                }
                return;
            case 2:
                if (object->scripts[gScriptObject->scripts[gScriptObject->slot].calledSlot].priority == 15) {
                    gScriptObject->scripts[gScriptObject->slot].callState = 0;
                    object->scripts[gScriptObject->scripts[gScriptObject->slot].calledSlot].awaited = 0;
                    gScriptObject->pc += 3;
                } else {
                    gScriptWaits = 1;
                }
                return;
            default:
                return;
            }
        }
    }
    gScriptObject->pc += 3;
}

/* Command 08: ... waits until it has begun. */
void evObjectRunStarted(void) {
    s32 id, i;
    FieldObject *object;

    if (busyButSongOrFace() == -1) {
        gScriptWaits = 1;
        return;
    }
    id = scriptArgObject(1);
    if (id != 0xFF) {
        object = &gMapObjects[id];
        if ((s32)object->flags & 0x10) {
            gScriptObject->scripts[gScriptObject->slot].callState = 0;
            object->scripts[gScriptObject->scripts[gScriptObject->slot].calledSlot].awaited = 0;
        } else {
            switch (gScriptObject->scripts[gScriptObject->slot].callState) {
            case 0:
                if (objectHasScript(object, gScriptCode[gScriptObject->pc + 2] & 0x1F) == -1) {
                    break;
                }
                for (i = 0; i < 8; i++) {
                    if (object->scripts[i].priority == 0xF && object->scripts[i].awaited == 0) {
                        object->scripts[i].pc = scriptGetEntry(id, gScriptCode[gScriptObject->pc + 2] & 0x1F);
                        object->scripts[i].priority = gScriptCode[gScriptObject->pc + 2] >> 5;
                        object->scripts[i].entry = gScriptCode[gScriptObject->pc + 2] & 0x1F;
                        gScriptObject->scripts[gScriptObject->slot].calledSlot = i;
                        object->scripts[gScriptObject->scripts[gScriptObject->slot].calledSlot].awaited = 1;
                        gScriptObject->scripts[gScriptObject->slot].callState = 1;
                        return;
                    }
                }
                return;
            case 1:
                if (object->slot == gScriptObject->scripts[gScriptObject->slot].calledSlot || object->scripts[gScriptObject->scripts[gScriptObject->slot].calledSlot].priority == 0xF) {
                    gScriptObject->pc += 3;
                    gScriptObject->scripts[gScriptObject->slot].callState = 0;
                    object->scripts[gScriptObject->scripts[gScriptObject->slot].calledSlot].awaited = 0;
                } else {
                    gScriptWaits = 1;
                }
                return;
            default:
                return;
            }
        }
    }
    gScriptObject->pc += 3;
}
