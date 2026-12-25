#include "field.h"
#include "ov_field/field_parts.h"

/* Commands of the field scripts: items, elements, money. */

/* 0: the party has it. Below 0x200: an item, below 0x400: an element, below 0x440: a key item. */
s32 thingOwned(s32 thing) {
    if (thing < 0x400) {
        if (thingFindLine(thing) != -1) {
            return 0;
        }
        return -1;
    }
    if (thing < 0x440) {
        if (keyItemOwned(thing - 0x401) != 0) {
            return 0;
        }
    }
    return -1;
}

/* Its line in the list, or a free one. */
s32 thingFindOrMakeLine(s32 thing) {
    s32 i;

    if (thing < 0x200) {
        if (thing == 0) {
            return -1;
        }
        for (i = 0; i < 0x180; i++) {
            if (gSave.items[i] == thing && gSave.itemCounts[i] != 0) {
                return i;
            }
        }
        for (i = 0; i < 0x180; i++) {
            if (gSave.items[i] == 0) {
                gSave.itemCounts[i] = 0;
                return i;
            }
            if (gSave.itemCounts[i] == 0) {
                gSave.items[i] = 0;
                return i;
            }
        }
        return -1;
    }
    if (thing == 0x200) {
        return -1;
    }
    for (i = 0; i < 0xC0; i++) {
        if (gSave.elements[i] == thing - 0x200 && gSave.elementCounts[i] != 0) {
            return i;
        }
    }
    for (i = 0; i < 0xC0; i++) {
        if (gSave.elements[i] == 0) {
            gSave.elementCounts[i] = 0;
            return i;
        }
        if (gSave.elementCounts[i] == 0) {
            gSave.elements[i] = 0;
            return i;
        }
    }
    return -1;
}

/* Give elements, 99 at most. */
void elementsGive(s32 element, s32 count, s32 atLeastOne) {
    s32 i;
    u32 n;

    if (element != -1) {
        i = thingFindOrMakeLine(element + 0x200);
        if (i != -1) {
            gSave.elements[i] = element;
            if (atLeastOne != 0) {
                n = (u16)element;
                if (!((gSave.elementsSeen[n >> 3] >> (n & 7)) & 1)) {
                    count = 1;
                }
            }
            gSave.elementCounts[i] += count;
            if (gSave.elementCounts[i] >= 99) {
                gSave.elementCounts[i] = 99;
            }
            if (gSave.elementCounts[i] == 0) {
                gSave.elements[i] = 0;
            }
        }
    }
}

/* Its line in the list, -1: none; 0x200 more for elements. */
s32 thingFindLine(s32 thing) {
    s32 i;

    if (thing < 0x200) {
        if (thing == 0) {
            return -1;
        }
        for (i = 0; i < 0x180; i++) {
            if (gSave.items[i] == thing && gSave.itemCounts[i] != 0) {
                return i;
            }
        }
        return -1;
    }
    if (thing == 0x200) {
        return -1;
    }
    for (i = 0; i < 0xC0; i++) {
        if (gSave.elements[i] == thing - 0x200 && gSave.elementCounts[i] != 0) {
            return i + 0x200;
        }
    }
    return -1;
}

/* Give items, 99 at most. */
void itemsGive(s32 item, s32 count) {
    if (item != -1) {
        s32 i = thingFindOrMakeLine(item);

        if (i != -1) {
            gSave.items[i] = item;
            if ((u8)(gSave.itemCounts[i] += count) >= 100) {
                gSave.itemCounts[i] = 99;
            }
        }
    }
}

/* Give one thing; of the elements 0x61 to 0x6B five. */
void thingGive(s32 thing) {
    if (thing < 0x200) {
        itemsGive(thing, 1);
    } else if (thing < 0x400) {
        if (thing >= 0x261 && thing < 0x26C) {
            elementsGive(thing - 0x200, 5, 0);
        } else {
            elementsGive(thing - 0x200, 1, 0);
        }
    } else if (thing < 0x440) {
        keyItemSet(thing - 0x400, 1);
    }
}

/* Take one away. */
void thingTake(s32 thing) {
    s32 i;

    if (thing < 0x200) {
        i = thingFindLine(thing);
        if (i != -1) {
            if (gSave.itemCounts[i] == 1) {
                gSave.items[i] = 0;
                gSave.itemCounts[i] = 0;
            } else {
                gSave.itemCounts[i]--;
            }
        }
    } else if (thing < 0x400) {
        i = thingFindLine(thing);
        if (i != -1) {
            i -= 0x200;
            if (gSave.elementCounts[i] == 1) {
                gSave.elements[i] = 0;
                gSave.elementCounts[i] = 0;
            } else {
                gSave.elementCounts[i]--;
            }
        }
    } else if (thing < 0x440) {
        keyItemSet(thing - 0x400, 0);
    }
}

/* Command BC: If the party has this much money: gSaveMoney is gSave.money. */
void evIfMoney(void) {
    FieldObject *object = gScriptObject;
    s32 pc = object->pc;
    s32 key;

    key = gScriptCode[pc + 1];
    key += gScriptCode[pc + 2] << 8;
    key += gScriptCode[pc + 3] << 16;
    key += gScriptCode[pc + 4] << 24;
    if (gSaveMoney >= key) {
        object->pc = pc + 7;
    } else {
        gScriptObject->pc = scriptArgU16(5);
    }
}

/* Command BD: Give or take money, 9999999 at most. */
void evMoney(void) {
    s32 amount = scriptArg(2);
    SaveData *data = &gSave;
    s32 v;

    v = data->money;
    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        v += amount;
        if (0x98967F < v) {
            v = 0x98967F;
        }
    } else {
        v -= amount;
        if (v < 0) {
            v = 0;
        }
    }
    data->money = v;
    __asm__ volatile("" ::: "memory"); /* FAKE: keeps the order */
    gScriptObject->pc += 4;
}

/* Command BB: Give or take a thing. */
void evThingGiveTake(void) {
    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        thingGive(scriptArg(2));
    } else {
        thingTake(scriptArg(2));
    }
    gScriptObject->pc += 4;
}

/* Command D5: variable = how many of a thing */
void evVarThingCount(void) {
    s32 r = 0;
    s32 thing = scriptArg(3);
    s32 i;

    if (thing < 0x200) {
        i = thingFindLine(thing);
        if (i != -1) {
            r = gSave.itemCounts[i];
        }
    } else if (thing < 0x400) {
        i = thingFindLine(thing);
        if (i != -1) {
            r = gSave.elementCounts[i - 0x200];
        }
    } else if (thing < 0x440) {
        if (keyItemOwned(thing - 0x401)) {
            r = 1;
        }
    }
    variableSet(scriptArgU16(1), r);
    gScriptObject->pc += 5;
}

/* Command B4: If the party has a thing. */
void evIfThing(void) {
    if (thingOwned(scriptArg(1)) == 0) {
        gScriptObject->pc += 5;
    } else {
        gScriptObject->pc = scriptArgU16(3);
    }
}

/* Command B3: If an object is on the screen. */
void evIfOnScreen(void) {
    s32 v = scriptArgObject(1);

    if (v != 0xFF && !(gMapObjects[v].flags & 0x8000)) {
        gScriptObject->pc += 4;
    } else {
        gScriptObject->pc = scriptArgU16(2);
    }
}
