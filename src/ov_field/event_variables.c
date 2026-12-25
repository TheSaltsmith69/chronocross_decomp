#include "field.h"
#include "ov_field/field_parts.h"

/* Commands of the field scripts: calculating with variables, looking and turning. */

/* Command 1E: variable = random, 0 to 0x7FFF */
void evVarRand(void) {
    s32 v = scriptArgU16(1) & 0xFFFF;

    variableSet(v, rand());
    gScriptObject->pc += 3;
}

/* Command 1F: variable = random, 0 to n */
void evVarRandMax(void) {
    s32 r = rand();
    s32 v = (r * (scriptArg(3) + 1)) >> 15;

    variableSet(scriptArgU16(1), v);
    gScriptObject->pc += 5;
}

/* Command 1D: variable >>= n */
void evVarShiftRight(void) {
    s32 x = variableGet(scriptArgU16(1));

    x >>= scriptArg(3);
    variableSet(scriptArgU16(1), x);
    gScriptObject->pc += 5;
}

/* Command 1C: variable <<= n */
void evVarShiftLeft(void) {
    s32 x = variableGet(scriptArgU16(1));

    x <<= scriptArg(3);
    variableSet(scriptArgU16(1), x);
    gScriptObject->pc += 5;
}

/* Command 20: variable *= n */
void evVarMul(void) {
    s32 x = variableGet(scriptArgU16(1));

    x *= scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40);
    variableSet(scriptArgU16(1), x);
    gScriptObject->pc += 6;
}

/* Command 21: variable /= n; by 0 is by 1 */
void evVarDiv(void) {
    s32 x = variableGet(scriptArgU16(1));
    s32 divisor = scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40);

    if (divisor == 0) {
        divisor = 1;
    }
    x /= divisor;
    variableSet(scriptArgU16(1), x);
    gScriptObject->pc += 6;
}

/* Command 1B: variable ^= n */
void evVarXor(void) {
    s32 x = variableGet(scriptArgU16(1));

    x ^= scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40);
    variableSet(scriptArgU16(1), x);
    gScriptObject->pc += 6;
}

/* Command 1A: variable |= n */
void evVarOr(void) {
    s32 x = variableGet(scriptArgU16(1));

    x |= scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40);
    variableSet(scriptArgU16(1), x);
    gScriptObject->pc += 6;
}

/* Command 19: variable &= n */
void evVarAnd(void) {
    s32 x = variableGet(scriptArgU16(1));

    x &= scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40);
    variableSet(scriptArgU16(1), x);
    gScriptObject->pc += 6;
}

/* Command 18: variable-- */
void evVarDec(void) {
    s32 v = variableGet(scriptArgU16(1)) - 1;

    variableSet(scriptArgU16(1), v);
    gScriptObject->pc += 3;
}

/* Command 17: variable++ */
void evVarInc(void) {
    s32 v = variableGet(scriptArgU16(1)) + 1;

    variableSet(scriptArgU16(1), v);
    gScriptObject->pc += 3;
}

/* Command 16: Clear a bit of a variable. */
void evVarClearBit(void) {
    s32 x = variableGet(scriptArgU16(1));

    x &= ~(1 << scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40));
    variableSet(scriptArgU16(1), x);
    gScriptObject->pc += 6;
}

/* Command 15: Set a bit of a variable. */
void evVarSetBit(void) {
    s32 x = variableGet(scriptArgU16(1));

    x |= 1 << scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40);
    variableSet(scriptArgU16(1), x);
    gScriptObject->pc += 6;
}

/* Command 14: variable -= n */
void evVarSub(void) {
    s32 x = variableGet(scriptArgU16(1));

    x -= scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40);
    variableSet(scriptArgU16(1), x);
    gScriptObject->pc += 6;
}

/* Command 13: variable += n */
void evVarAdd(void) {
    s32 x = variableGet(scriptArgU16(1));

    x += scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40);
    variableSet(scriptArgU16(1), x);
    gScriptObject->pc += 6;
}

/* Command 12: variable = 0 */
void evVarZero(void) {
    variableSet(scriptArgU16(1), 0);
    gScriptObject->pc += 3;
}

/* Command 11: variable = 1 */
void evVarOne(void) {
    variableSet(scriptArgU16(1), 1);
    gScriptObject->pc += 3;
}

/* Command 10: variable = n */
void evVarSet(void) {
    s32 v = scriptArgU16(1) & 0xFFFF;

    variableSet(v, scriptArgFlag(3, gScriptCode[gScriptObject->pc + 5], 0x40));
    gScriptObject->pc += 6;
}

/* Place in the party of a character, -1: none. */
s32 charPartyPlace(s32 character) {
    s32 i;

    if (character == 0xFF) {
        return -1;
    }
    for (i = 0; i < 3; i++) {
        if (gParty[i] == 0xFF) {
            return -1;
        }
        if (gParty[i] == character) {
            return i;
        }
    }
    return -1;
}

/* Character that an argument means: 0xFF, 0xFE, 0xFD: the third, second, first of the party. */
s32 scriptCharNumber(s32 n) {
    if (n == 0xFF) {
        return gPartyChar2;
    }
    if (n == 0xFE) {
        return gPartyChar1;
    }
    if (n == 0xFD) {
        return gParty[0];
    }
    if (n == 0xFC) {
        return 0xFF;
    }
    if (n < 0x2C) {
        return n;
    }
    return 0xFF;
}

/* Command 2F: Look in one of eight directions. */
void evLook8(void) {
    FieldObject *object = gScriptObject;
    s32 areaIsSetUp;
    s32 v = gScriptCode[object->pc + 1];

    areaIsSetUp = gAreaIsSetUp;
    object->angle = ((v << 9) & 0xFFF) | 0x8000;
    if (areaIsSetUp == 0) {
        object->state.w |= 0x4000;
    }
    gScriptObject->pc += 2;
}

/* Command 30: Look in a direction. */
void evLookAngle(void) {
    FieldObject *self, *self2;
    s32 v;

    v = scriptArg(1);
    self = gScriptObject;
    self->angle = (s16)((v & 0xFFF) | 0x8000);
    if (gAreaIsSetUp == 0) {
        self->state.w = (s32)self->state.w | 0x4000;
    }
    self2 = gScriptObject;
    self2->pc = self2->pc + 3;
}

/* Command 32: Turn right or left. */
void evTurnBy(void) {
    s32 turnBy = scriptArg(2);
    FieldObject *object;

    if (turnBy >= 0x800) {
        turnBy -= 2;
    }
    object = gScriptObject;
    if (gScriptCode[object->pc + 1] == 0) {
        object->angle = ((object->angle + turnBy) & 0xFFF) | 0x8000;
    } else {
        object->angle = ((object->angle - turnBy) & 0xFFF) | 0x8000;
    }
    if (gAreaIsSetUp == 0) {
        gScriptObject->state.w |= 0x4000;
    }
    gScriptObject->pc += 4;
}

/* Command 34: Draw it or not; it is there all the same. */
void evDraw(void) {
    FieldObject *object = gScriptObject;

    if (gScriptCode[object->pc + 1] == 0) {
        object->state.w |= 0x20000000;
        object->flags &= ~0x20;
    } else {
        object->flags |= 0x20;
    }
    gScriptObject->pc += 2;
}

/* Command 36: An object is there or not; its motion starts anew. */
void evObjectExists(void) {
    s32 id = scriptArgObject(2);

    if (id != 0xFF) {
        if (gScriptCode[gScriptObject->pc + 1]) {
            gFieldMap.objects[id].flags &= ~0x10;
            if (!(gFieldMap.objects[id].flags & 0x4000)) {
                gFieldMap.objects[id].motion = gFieldMap.objects[id].standMotion;
                gFieldMap.objects[id].state2.w |= 0x100;
                gFieldMap.objects[id].lastMotion = 0;
                actorStartMotion(gFieldMap.objects[id].actor, objectMotionNumber(&gFieldMap.objects[id], gFieldMap.objects[id].standMotion), 8);
                actorUpdateMotion(gFieldMap.objects[id].actor);
                if (gFieldMap.objects[id].state.bit.split) {
                    actorStartMotion(gFieldMap.objects[id].actor2, objectMotionNumber(&gFieldMap.objects[id], gFieldMap.objects[id].standMotion), 8);
                    actorUpdateMotion(gFieldMap.objects[id].actor2);
                }
            }
        } else {
            gMapObjects[id].flags |= 0x10;
        }
    }
    gScriptObject->pc += 3;
}

/* Command 37: 1: the leader can touch it. */
void evTouchable(void) {
    FieldObject *object = gScriptObject;

    if (gScriptCode[object->pc + 1] == 0) {
        object->flags |= 0x2;
    } else {
        object->flags &= ~0x2;
    }
    gScriptObject->pc += 2;
}

/* Command 38: 1: touching it starts its script. */
void evTouchStarts(void) {
    FieldObject *object = gScriptObject;

    if (gScriptCode[object->pc + 1] == 0) {
        object->flags |= 0x4;
    } else {
        object->flags &= ~0x4;
    }
    gScriptObject->pc += 2;
}

/* Command 39: 1: one can talk to it. */
void evTalkable(void) {
    FieldObject *object = gScriptObject;

    if (gScriptCode[object->pc + 1] == 0) {
        object->flags |= 0x8;
    } else {
        object->flags &= ~0x8;
    }
    gScriptObject->pc += 2;
}

/* Command A8: Let the picture appear, or turn it black, in some frames. */
void evFadeBlack(void) {
    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        fadeInFromBlack(scriptArg(2));
    } else {
        fadeOutToBlack(scriptArg(2));
    }
    gScriptObject->pc += 4;
}

/* Command A7: For the developers: move the window with the picture. */
void evDbgScreenWindow(void) {
    DVECTOR v;
    RECT r;

    if (gDevMachine != 0) {
        gDevScreenWindow[0] = scriptArg(1);
        gDevScreenWindow[1] = scriptArg(3);
        gDevScreenWindow[2] = scriptArg(5);
        gDevScreenWindow[3] = scriptArg(7);
        r.x = gDevScreenWindow[0];
        r.y = gDevScreenWindow[1];
        r.w = gDevScreenWindow[2];
        r.h = gDevScreenWindow[3];
        toolsSetArea(&r);
        v.vx = gDevScreenWindow[0];
        v.vy = gDevScreenWindow[1];
        toolsSetPoint(v);
    }
    gScriptObject->pc += 9;
}

/* Command A6: gDevFlagA6 off or on; nobody reads it. */
void evUnusedFlag(void) {
    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        gDevFlagA6 = 1;
    } else {
        gDevFlagA6 = 0;
    }
    gScriptObject->pc += 2;
}

/* Command B5: Speed at which the floors carry somebody. */
void evFloorCarrySpeed(void) {
    gField.carrySpeed = scriptArg(1);
    gScriptObject->pc += 3;
}
