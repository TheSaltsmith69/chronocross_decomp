#include "field.h"
#include "ov_field/field_parts.h"

/* Reading the scripts: numbers, bits, variables, arguments. */

/* Number in the code of the scripts. */
s16 scriptReadShort(s32 offset) {
    u8 *code = gScriptCode + offset;

    return code[0] + (code[1] << 8);
}

/* The switches of an area are kept until three others have been visited. */
void areaBitsSelect(s32 area) {
    AreaBits tmp[3];
    s32 i, n;

    for (i = 0; i < 3; i++) {
        tmp[i].area = -1;
        tmp[i].bits = 0;
    }
    i = 0;
    n = 0;
    for (; i < 3; i++) {
        if (gArea == gAreaSwitches[i].area) {
            n++;
            tmp[0] = gAreaSwitches[i];
            gAreaSwitches[i].area = -1;
            break;
        }
    }
    i = 0;
    if (n == 0) {
        n = 1;
        gAreaSwitches[2].area = -1;
        tmp[0].area = gArea;
    }
    for (; i < 3; i++) {
        if (gAreaSwitches[i].area != -1) {
            tmp[n++] = gAreaSwitches[i];
        }
    }
    for (i = 0; i < 3; i++) {
        gAreaSwitches[i] = tmp[i];
    }
}

/* Turn on a switch of this area. */
void areaBitSet(s32 n) {
    gAreaSwitches[0].bits |= 1 << n;
}

/* -1: it is on. */
s32 areaBitIsSet(s32 n) {
    s32 bit, *switches;

    switches = &gAreaSwitchesNow;
    bit = 1 << n;
    if (!(gAreaSwitchesNow & bit)) {
        return 0;
    }
    return -1;
}

/* Put the leader at entrance n of the area. */
void leaderToEntrance(s32 n) {
    if (gScriptCode[0] == 0xFF) {
        s32 b = n << 3;
        s32 v;

        gScriptObject->x.w = scriptReadShort(b | 1) << 16;
        gScriptObject->z.w = scriptReadShort(b | 3) << 16;
        v = scriptReadShort(b | 5) & 0xFFF;
        gScriptObject->angle = gScriptObject->lookAngle = v;
        objectToFloor(gScriptObjectIndex, scriptReadShort(b | 7));
    }
}

/* Where a script of an object begins. */
s32 scriptGetEntry(s32 object, s32 entry) {
    return gAreaScript->entries[0][object * 32 + entry]; /* entries[object][entry] */
}

/* -1: the variable has no sign. */
s32 variableIsUnsigned(s32 variable) {
    if (!(((u32 *)gAreaScript)[variable >> 6] & (1 << ((variable >> 1) & 0x1F)))) { /* FAKE: `gAreaScript->isUnsigned[...]` */
        return 0;
    }
    return -1;
}

/* Value of a variable. */
s32 variableGet(s32 variable) {
    if (!(((u32 *)gAreaScript)[variable >> 6] & (1 << ((variable >> 1) & 0x1F)))) { /* FAKE: `gAreaScript->isUnsigned[...]` */
        return gScriptVars[variable >> 1];
    }
    return (u16)gScriptVars[variable >> 1];
}

/* Set a variable. */
void variableSet(s32 variable, s32 value) {
    s32 i, index;
    s16 v;

    index = variable >> 1;
    if (v || variable /* FAKE: both ways do the same */) {
        v = (s16)value;
        i = variable >> 1;
        gScriptVars[i] = v;
    } else {
        v = (s16)value;
        i = index;
        gScriptVars[i] = v;
    }
}

/* Number after the command that runs. */
s16 scriptArgS16(s32 n) {
    u8 *code = gScriptCode + (gScriptObject->pc + n);

    return code[0] + (code[1] << 8);
}

/* ... without sign. */
u16 scriptArgU16(s32 n) {
    u8 *code = gScriptCode + (gScriptObject->pc + n);

    return code[0] | (code[1] << 8);
}

/* Argument of a command: a number with 0x8000, or a variable. */
s32 scriptArg(s32 n) {
    u16 v = scriptArgU16(n);

    if (v & 0x8000) {
        return v & 0x7FFF;
    }
    return variableGet(v);
}

/* Argument of a command: a number if the flag is set, or a variable. */
s32 scriptArgFlag(s32 n, s32 flags, s32 mask) {
    if (!(flags & mask)) {
        return variableGet(scriptArgU16(n));
    }
    return scriptArgS16(n);
}
