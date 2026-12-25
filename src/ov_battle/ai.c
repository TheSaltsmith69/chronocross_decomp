#include "battle.h"
#include "ov_battle/battle_parts.h"

/* The scripts of the monsters. */

/* The scripts of the monsters. A command is a byte with its arguments behind it; it gives back by how much the script
 * goes on, 0: it stays where it is, or has already gone somewhere. me: the script, op: the command.
 * Parts of a script: 1: the usual one, 2: its turn, 3: it is down, 4: it was hit. The table is gAiCommands, 191 functions for
 * 229 codes; the names (ai...) are ours. aiNop.. with a code do nothing: probably commands that were taken out. */
#define varOf(op) (((op)[2] << 8 | (op)[1]) >> 1) /* the variable that takes the result */
#define longOf(op) ((op)[1] + ((op)[2] << 8) + ((op)[3] << 16) + ((op)[4] << 24))
#define isMe(x) ((x) == 0xE9) /* fighter in an argument: its number - 0x20 or this */

/* Time goes on for the scripts. The game counts frames; with L2 or R2 the battle is twice as fast or half as fast. */
void aiUpdateTime(void) {
    s32 n;
    s32 t;
    s32 i;
    u32 j;
    BattleScript *script;

    n = 1;
    if (gSpeedButtonsWork != 0) {
        if (gControllers->held & 2) {
            n = 2;
        }
    }
    t = gAiFrameOdd == 0;
    gAiFrameOdd = t;
    if (gSpeedButtonsWork == 0 || !(gControllers->held & 1) || t != 0) {
        for (i = 0; i < n; i++) {
            if (gWaitFrames != 0) {
                gWaitFrames--;
            }
            for (j = 0; j < gScriptFile->n; j++) {
                script = gBattleScripts->scripts[j];
                if (script->waits != 0) {
                    if ((s16)--script->wait < 0) {
                        gBattleScripts->scripts[j]->wait = 0;
                    }
                }
            }
            if (gBattleScripts->vars[0x2A] == 0xFFFF) {
                gBattleScripts->vars[0x2B]++;
            }
            gBattleScripts->vars[0x2A]++;
        }
    }
}

/* Choose the part that goes on. Not the most urgent one but the last one that is under way: m is never changed. */
u16 aiChoosePart(BattleScript *script) {
    s32 i;
    s32 j;
    u32 best;

    i = 0;
    best = 0xFF;
    for (; i < 0x20; i++) {
        if (script->priority[i] < best) {
            j = i;
        }
    }
    script->slot = j;
    script->current = script->part[j];
    return script->pc[j];
}

/* The arguments of a command. kind 0, 1: a word each, 2, 3: first a byte; where the bit in isNumber (kind 0, 3) or
 * bit 15 (kind 1, 2) is set it is the number itself, otherwise a variable. */
void aiGetArgs(u8 *code, u8 count, u8 isNumber, u8 kind) {
    s32 i;
    s16 v;

    for (i = 0; i < count; i++) {
        switch (kind) {
        case 0:
            if ((isNumber << i) & 0x80) {
                gBattleScripts->args[i] = code[i * 2 + 1] + (code[i * 2 + 2] << 8);
            } else {
                gBattleScripts->args[i] = gBattleScripts->vars[varOf(code + i * 2)];
            }
            break;
        case 1:
            v = code[i * 2 + 1] + (code[i * 2 + 2] << 8);
            if (v & 0x8000) {
                gBattleScripts->args[i] = v & 0x7FFF;
            } else {
                gBattleScripts->args[i] = gBattleScripts->vars[v / 2];
            }
            break;
        case 2:
            gBattleScripts->args[0] = code[1];
            v = code[i * 2 + 2] + (code[i * 2 + 3] << 8);
            if (v & 0x8000) {
                gBattleScripts->args[i + 1] = v & 0x7FFF;
            } else {
                gBattleScripts->args[i + 1] = gBattleScripts->vars[v / 2];
            }
            break;
        case 3:
            gBattleScripts->args[0] = code[1];
            if ((isNumber << i) & 0x80) {
                gBattleScripts->args[i + 1] = code[i * 2 + 2] + (code[i * 2 + 3] << 8);
            } else {
                gBattleScripts->args[i + 1] = gBattleScripts->vars[varOf(code + i * 2 + 1)];
            }
            break;
        }
    }
}

/* Compare. */
u8 aiCompare(s16 left, s16 right, s32 op) {
    u8 r = 0;

    switch (op & 0xF) {
    case 0:
        if (left == right)
            r = 1;
        break;
    case 1:
        if (left != right)
            r = 1;
        break;
    case 2:
        if (left > right)
            r = 1;
        break;
    case 3:
        if (left < right)
            r = 1;
        break;
    case 4:
        if (left >= right)
            r = 1;
        break;
    case 5:
        if (left <= right)
            r = 1;
        break;
    case 6:
        if ((s16)(left & right))
            r = 1;
        break;
    case 7:
        if (left != right)
            r = 1;
        break;
    case 8:
        if ((s16)(left | right))
            r = 1;
        break;
    case 9:
        if (hasFighterBit(left, right))
            r = 1;
        break;
    case 10:
        if (!hasFighterBit(left, right))
            r = 1;
        break;
    }
    return r;
}

/* A free place for a part. */
u16 aiFindFreePart(BattleScript *script) {
    s32 i;

    for (i = 1; i < 0x20; i++) {
        if (script->priority[i] == 0xFF) {
            break;
        }
    }
    return i;
}

/* Do nothing. */
u8 aiNop(s32 me, u8 *op) {
    return gCommandLengths[op[0]];
}

/* The end of a part: the usual one starts again. */
s32 aiEndPart(s32 me) {
    BattleScript *script = gBattleScripts->scripts[me];

    script->part[script->slot] = 0xFF;
    script->priority[script->slot] = 0xFF;
    script->pc[script->slot] = 0xFFFF;
    script->part[0] = 1;
    script->priority[0] = 7;
    script->slot = 0;
    script->pc[0] = gScriptFile->parts[me][1];
    script->started = 0xFF;
    return 0;
}

/* Go to. */
s32 aiGoto(s32 me, u8 *op) {
    BattleScript *script = gBattleScripts->scripts[me];

    script->pc[script->slot] = op[1] + (op[2] << 8);
    return 0;
}

/* If not: go to. */
u8 aiGotoUnless(s32 me, u8 *op) {
    BattleScript *script = gBattleScripts->scripts[me];

    aiGetArgs(op, 2, op[5], 0);
    if (aiCompare(gBattleScripts->args[0], gBattleScripts->args[1], op[5])) {
        return gCommandLengths[op[0]];
    }
    script->pc[script->slot] = op[6] + (op[7] << 8);
    return 0;
}

/* Call. */
s32 aiCall(s32 me, u8 *op) {
    BattleScript *script = gBattleScripts->scripts[me];

    script->stack[script->slot][script->depth] = script->pc[script->slot] + gCommandLengths[op[0]];
    script->pc[script->slot] = op[1] + (op[2] << 8);
    script->depth++;
    return 0;
}

void aiNop07(void) {
}
void aiNop08(void) {
}
void aiNop09(void) {
}

/* Go back. */
s32 aiReturn(s32 me) {
    BattleScript *script = gBattleScripts->scripts[me];

    script->pc[script->slot] = script->stack[script->slot][script->depth - 1];
    script->depth--;
    return 0;
}

/* Which fighter this script is for; it ends if there is none. */
s32 aiSetFighter(s32 me, u8 *op) {
    s32 k;

    aiGetArgs(op, 1, 0, 1);
    k = (u8)gBattleScripts->args[0] + 0x20;
    if (hasFighterBit(gTakingPart, k)) {
        gBattleScripts->scripts[me]->fighter = k;
        return 3;
    }
    gBattleScripts->scripts[me]->fighter = 9;
    gBattleScripts->running[gAiScript] = 0xFF;
    return 0x7FFF;
}

/* = */
u8 aiSet(s32 me, u8 *op) {
    BattleScripts *scripts;

    aiGetArgs(op, 2, op[5], 0);
    scripts = gBattleScripts;
    scripts->vars[varOf(op)] = scripts->args[1];
    return gCommandLengths[op[0]];
}

/* = 1 */
u8 aiSetOne(s32 me, u8 *op) {
    BattleScripts *scripts = gBattleScripts;

    scripts->vars[varOf(op)] = 1;
    return gCommandLengths[op[0]];
}

/* = 0 */
u8 aiSetZero(s32 me, u8 *op) {
    BattleScripts *scripts = gBattleScripts;

    scripts->vars[varOf(op)] = 0;
    return gCommandLengths[op[0]];
}

/* += */
u8 aiAdd(s32 me, u8 *op) {
    aiGetArgs(op, 2, op[5], 0);
    gBattleScripts->vars[varOf(op)] += gBattleScripts->args[1];
    return gCommandLengths[op[0]];
}

/* -= */
u8 aiSubtract(s32 me, u8 *op) {
    aiGetArgs(op, 2, op[5], 0);
    gBattleScripts->vars[varOf(op)] -= gBattleScripts->args[1];
    return gCommandLengths[op[0]];
}

/* Set a bit. */
u8 aiSetBit(s32 me, u8 *op) {
    u16 v;

    aiGetArgs(op, 2, op[5], 0);
    v = fighterBit((u8)gBattleScripts->args[1]);
    gBattleScripts->vars[varOf(op)] |= v;
    return gCommandLengths[op[0]];
}

/* Clear a bit. */
u8 aiClearBit(s32 me, u8 *op) {
    u16 v;

    aiGetArgs(op, 2, op[5], 0);
    v = fighterBitsWithout((u8)gBattleScripts->args[1]);
    gBattleScripts->vars[varOf(op)] &= v;
    return gCommandLengths[op[0]];
}

/* += 1 */
u8 aiIncrement(s32 me, u8 *op) {
    BattleScripts *scripts = gBattleScripts;

    scripts->vars[varOf(op)] += 1;
    return gCommandLengths[op[0]];
}

/* -= 1 */
u8 aiDecrement(s32 me, u8 *op) {
    BattleScripts *scripts = gBattleScripts;

    scripts->vars[varOf(op)] -= 1;
    return gCommandLengths[op[0]];
}

/* &= */
u8 aiAnd(s32 me, u8 *op) {
    aiGetArgs(op, 2, op[5], 0);
    gBattleScripts->vars[varOf(op)] &= gBattleScripts->args[1];
    return gCommandLengths[op[0]];
}

/* |= */
u8 aiOr(s32 me, u8 *op) {
    aiGetArgs(op, 2, op[5], 0);
    gBattleScripts->vars[varOf(op)] |= gBattleScripts->args[1];
    return gCommandLengths[op[0]];
}

/* ^= */
u8 aiXor(s32 me, u8 *op) {
    aiGetArgs(op, 2, op[5], 0);
    gBattleScripts->vars[varOf(op)] ^= gBattleScripts->args[1];
    return gCommandLengths[op[0]];
}

/* <<= */
u8 aiShiftLeft(s32 me, u8 *op) {
    s32 k = varOf(op);

    aiGetArgs(op, 2, 0, 1);
    gBattleScripts->vars[k] <<= gBattleScripts->args[1];
    return gCommandLengths[op[0]];
}

/* >>= */
u8 aiShiftRight(s32 me, u8 *op) {
    s32 k = varOf(op);

    aiGetArgs(op, 2, 0, 1);
    gBattleScripts->vars[k] >>= gBattleScripts->args[1];
    return gCommandLengths[op[0]];
}

/* A random number. */
u8 aiRandom(s32 me, u8 *op) {
    s16 v = randomRange(0, 0x7FFF);
    BattleScripts *scripts = gBattleScripts;

    scripts->vars[varOf(op)] = v;
    return gCommandLengths[op[0]];
}

/* A random number from 0 to the argument. */
u8 aiRandomUpTo(s32 me, u8 *op) {
    u16 r;
    BattleScripts *scripts;

    aiGetArgs(op, 2, 0, 1);
    r = rand();
    scripts = gBattleScripts;
    scripts->vars[varOf(op)] = r % (scripts->args[1] + 1);
    return gCommandLengths[op[0]];
}

/* *= */
u8 aiMultiply(s32 me, u8 *op) {
    BattleScripts *scripts;
    s32 x, y;

    aiGetArgs(op, 2, op[5], 0);
    scripts = gBattleScripts;
    x = scripts->args[0];
    y = scripts->args[1];
    scripts->vars[varOf(op)] = x * y;
    return gCommandLengths[op[0]];
}

/* /= */
u8 aiDivide(s32 me, u8 *op) {
    BattleScripts *scripts;

    aiGetArgs(op, 2, op[5], 0);
    scripts = gBattleScripts;
    scripts->vars[varOf(op)] = scripts->args[0] / scripts->args[1];
    return gCommandLengths[op[0]];
}

void aiNop22(void) {
}
void aiNop23(void) {
}
void aiNop24(void) {
}
void aiNop25(void) {
}
void aiNop27(void) {
}
void aiNop28(void) {
}
void aiNop29(void) {
}

/* Wait. */
u8 aiWait(s32 me, u8 *op) {
    u8 r = 0;
    BattleScript *script = gBattleScripts->scripts[me];

    if (script->waits == 0) {
        aiGetArgs(op, 1, 0, 1);
        gBattleScripts->scripts[me]->wait = gBattleScripts->args[0] * 2;
        gBattleScripts->scripts[me]->waits = 1;
    } else if ((s16)script->wait == 0) {
        script->waits = 0;
        r = gCommandLengths[op[0]];
    }
    return r;
}

void aiNop2E(void) {
}
void aiNop33(void) {
}
void aiNop30(void) {
}
void aiNop31(void) {
}

/* 32 more commands in this frame. */
u8 aiMoreCommands(s32 me, u8 *op) {
    gAiCommandsLeft = 0x20;
    return gCommandLengths[op[0]];
}

/* A monster acts now, even in the middle of a combo of the party, which can go on afterwards. */
void aiStopParty(void) {
    Battle *battle;

    gAiCommandsLeft = 0x20;
    battle = &gBattle;
    battle->enemyFirst = 2;
    battle->partyStopped = 1;
    battle->ncommands = -2;
    if (battle->attackReady && !gAttackScripts) {
        menuWaitForAction(0, 1);
        battle->menuPage = 1;
        battle->line = 0;
        battle->ncommands = -2;
        battle->ncombo = battle->comboDone;
        if (hasFighterBit(gTakingPart, battle->target)) {
            battle->resumes = 1;
            battle->broken = battle->fighter + 1;
            battle->brokenTarget = battle->target;
        }
    }
}

/* Take the turn. */
u8 aiTakeTurn(s32 me, u8 *op) {
    Battle *battle = &gBattle;

    if (battle->idle == 0 || battle->menuPage >= 5) {
        battle->ncommands = -2;
        return 0;
    }
    aiStopParty();
    gAiTookTurn = 1;
    return gCommandLengths[op[0]];
}

/* Before this one leaves the battle: what is going on stops. For one of the party only a flag is set. */
u8 aiPrepareLeave(s32 me, u8 *op) {
    Battle *battle = &gBattle;
    BattleScripts *scripts;
    BattleScript *script;

    battle->leaving = 1;
    if (battle->idle == 0 || battle->menuPage >= 5) {
        battle->ncommands = -2;
        return 0;
    }
    scripts = gBattleScripts;
    script = scripts->scripts[me];
    if (script->fighter >= 3) {
        monsterListAdd(script->fighter, scripts);
        if (battle->enemyFirst != 2)
            battle->enemyFirst = 1;
        if (battle->attackReady != 0 && gAttackScripts == 0) {
            menuWaitForAction(0, 1);
            battle->menuPage = 1;
            battle->line = 0;
            battle->broken = 0;
            battle->ncommands = -2;
            battle->ncombo = battle->comboDone;
        }
        gBattle.ncommands = -2;
    } else {
        scripts->orderDropped = 1;
    }
    return gCommandLengths[op[0]];
}

/* A monster acts now, and nobody gets a turn until aiResumeTurns. */
u8 aiHoldTurns(s32 me, u8 *op) {
    Battle *battle = &gBattle;

    if (battle->idle == 0 || battle->menuPage >= 5) {
        battle->ncommands = -2;
        return 0;
    }
    targetFadeNobody();
    battle->turnsHeld = 1;
    battle->fighter = 0xFF;
    aiStopParty();
    return gCommandLengths[op[0]];
}

/* The turns go on. */
u8 aiResumeTurns(s32 me, u8 *op) {
    gBattle.turnsHeld = 0;
    gBattle.enemyFirst = 0;
    gBattle.scriptTurn = 0xFF;
    gBattle.partyStopped = 0;
    return gCommandLengths[op[0]];
}

/* What the fighter is to do next: an attack, an element, ... or only wait again. */
u8 aiOrder(s32 me, u8 *op) {
    u8 n;
    s16 k;
    u16 fighters;
    s32 i;

    gAiCommandsLeft = 0x20;
    n = gBattleScripts->scripts[me]->fighter;
    k = gBattleScripts->norders[n] + 1;
    aiGetArgs(op, 3, op[7], 0);
    fighters = gBattleScripts->args[2] & gTakingPart;
    switch (gBattleScripts->args[0]) {
    case 0:
    case 5:
        if (gBattleScripts->args[0] == 0) {
            gBattleScripts->orders[n][0].stage = 2;
        } else {
            gBattleScripts->orders[n][0].stage = 3;
        }
        gBattleScripts->orders[n][k].kind = 0;
        if (gBattleScripts->args[1] < 0 || gBattleScripts->args[1] >= 3) {
            gBattleScripts->args[1] = 0;
        }
        gBattleScripts->orders[n][k].which = gBattleScripts->args[1];
        if (fighters == 0) {
            fighters = fighterBit(0);
        }
        gBattleScripts->orders[n][k].targets = fighters;
        gBattleScripts->orders[n][k].given = 1;
        if (gBattleScripts->args[1] < 3) {
            gBattleScripts->orders[n][k].motion = 0x80;
        } else {
            gBattleScripts->orders[n][k].motion = gBattleScripts->args[1];
        }
        gOrderCount = ++gBattleScripts->norders[n];
        break;
    case 1:
    case 2:
    case 3:
    case 6:
        gBattleScripts->orders[n][0].stage = 0;
        gBattleScripts->orders[n][k].kind = gBattleScripts->args[0];
        gBattleScripts->orders[n][k].which = gBattleScripts->args[1];
        if (fighters == 0) {
            fighters = fighterBit(n);
        }
        gBattleScripts->orders[n][k].targets = fighters;
        gBattleScripts->orders[n][k].given = 1;
        gBattleScripts->norders[n]++;
        if (gBattleScripts->args[0] == 2) {
            for (i = 0; i < 6; i++) {
                gBattleScripts->partners[i] = gBattleScripts->vars[i + 8];
            }
        }
        if (gBattleScripts->args[0] == 6) {
            gBattleScripts->orderTraps = 1;
        }
        break;
    case 4:
        gFighters[n].s.wait = randomRange(0, gFighters[n].c.turnTime >> 2) + gFighters[n].c.turnTime;
        gBattleScripts->scripts[me]->inTurn = 0;
        break;
    }
    if (n < 3) {
        gBattle.fighter = n;
        gCommands[0].kind = gBattleScripts->args[0];
    }
    return gCommandLengths[op[0]];
}

/* Read a value of a fighter: where & 0x1FF: which, 0x1000: in FighterState, 0x2000: in FighterStats, 0x4000: a
 * halfword. */
u16 readFighterValue(u8 fighter, s32 where) {
    u8 *base = (u8 *)&gFighters[fighter];
    u8 *place;
    s16 v;

    if (where & 0x2000) {
        base = (u8 *)&gFighters[fighter].stats;
    }
    if (where & 0x1000) {
        base = (u8 *)&gFighters[fighter].s;
    }
    place = base + (where & 0x1FF);
    v = place[0];
    if (where & 0x4000) {
        v |= place[1] << 8;
    }
    return v;
}

/* The fighter in the second argument. */
u8 aiArgFighter(u8 me) {
    BattleScripts *scripts = gBattleScripts;

    if (isMe(scripts->args[1])) {
        return scripts->scripts[me]->fighter;
    }
    return (u8)scripts->args[1] + 0x20;
}

/* Read a value of a fighter. */
u8 aiReadFighter(s32 me, u8 *op) {
    u16 v;

    aiGetArgs(op, 3, op[7], 0);
    v = readFighterValue(aiArgFighter(me), (u16)gBattleScripts->args[2]);
    gBattleScripts->vars[varOf(op)] = v;
    return gCommandLengths[op[0]];
}

/* The same to write it. */
void writeFighterValue(u8 fighter, s32 where, s32 value) {
    u8 *base = (u8 *)&gFighters[fighter];
    s16 low = value;

    if (where & 0x2000) {
        base = (u8 *)&gFighters[fighter].stats;
    }
    if (where & 0x1000) {
        base = (u8 *)&gFighters[fighter].s;
    }
    base[where & 0x1FF] = low;
    if (where & 0x4000) {
        base[(where & 0x1FF) + 1] = (u32)value >> 8;
    }
}

/* Write a value of a fighter. */
u8 aiWriteFighter(s32 me, u8 *op) {
    u8 k;

    aiGetArgs(op, 3, op[7], 0);
    k = aiArgFighter(me);
    writeFighterValue(k, (u16)gBattleScripts->args[2], (u16)gBattleScripts->args[0]);
    return gCommandLengths[op[0]];
}

/* Somebody at random who can be a target: of the party (monsters 0) or of the monsters; except: not the
 * fighter except - 1; onlyMonsters: no one of the party. */
u8 randomTarget(u8 monsters, u8 except, u8 onlyMonsters) {
    u8 tried[9];
    u8 i, n, t, excluded;
    u16 first, last;

    for (i = 0; i < 9; i++) {
        tried[i] = 0;
    }
    if (except) {
        excluded = except - 1;
        first = 3;
        if (!onlyMonsters) {
            first = 0;
        }
        last = 8;
        tried[excluded] = 1;
    } else {
        excluded = 0xFF;
        if (monsters) {
            first = 3;
            last = 8;
            for (i = 0; i < 3; i++) {
                tried[i] = 1;
            }
        } else {
            first = 0;
            last = 2;
            for (i = 3; i < 9; i++) {
                tried[i] = 1;
            }
        }
    }
    do {
        n = randomRange(first, last);
        if (fighterIsAlive(n) && gFighters[n].s.noTarget == 0 && n != excluded) {
            break;
        }
        t = tried[n] = 1;
        for (i = 0; i < 9; i++) {
            t &= tried[i];
        }
        if (t) {
            n = 0;
            break;
        }
    } while (1);
    return n;
}

/* All of the party or of the monsters, as bits. */
u16 allOfSide(u8 enemies) {
    u16 r = 0;
    s32 i, n, start;

    if (enemies) {
        start = 3;
        n = 9;
    } else {
        start = 0;
        n = 3;
    }
    for (i = start; i < n; i++) {
        if (fighterIsAlive((u8)i)) {
            r |= fighterBit((u8)i);
        }
    }
    return r;
}

/* The first one that is down. */
u16 firstDown(u8 enemies) {
    u16 r = 0;
    s32 i, start, n;

    if (enemies == 0) {
        start = 0;
        n = 3;
    } else {
        start = 3;
        n = 9;
    }
    for (i = start; i < n; i++) {
        if (hasFighterBit(gStartFighters, i) && (gFighters[i].s.status & 0x80)) {
            r = fighterBit(i);
            break;
        }
    }
    return r;
}

/* A certain character, else the first one. */
u16 targetCharacter(s32 character) {
    u16 r = 1;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (fighterIsAlive(i) && gFighters[i].s.noTarget == 0 && gBattleParty[i] == character) {
            r = fighterBit(i);
        }
    }
    return r;
}

/* Somebody at random of another team. */
u16 randomOfOtherTeam(u8 me) {
    u16 r = 0;
    u8 searching = 1;
    u8 team = gBattleScripts->scripts[me + 1]->team;

    while (searching) {
        s32 n = (u16)randomRange(0, 9);
        u8 number = n;

        if (hasFighterBit(gStartFighters, number) && fighterIsAlive(number)) {
            BattleScript *script = gBattleScripts->scripts[n + 1];

            if (team != script->team) {
                n = script->fighter;
                r = fighterBit(n);
                break;
            }
        }
    }
    return r;
}

/* Somebody at random of a team. */
u16 randomOfTeam(u8 team) {
    u16 r = 0;
    u8 searching = 1;

    while (searching) {
        s32 n = (u16)randomRange(0, 9);
        s32 number = n & 0xFF;

        if (hasFighterBit(gStartFighters, number) && fighterIsAlive(number)) {
            BattleScript *script = gBattleScripts->scripts[n + 1];

            if (team == script->team) {
                n = script->fighter;
                r = fighterBit(n);
                break;
            }
        }
    }
    return r;
}

/* Targets: 0, 16: one of the party, of the monsters, 1, 36: all of them, 23, 27: one that is down, 24, 25: anybody
 * else, 28: of another team, 29 to 35: of a team, 37: as 0, but anybody else when confused, from 0x80 on: a character. */
u16 chooseTargets(u8 kind, u8 me) {
    u16 r;
    u8 t;

    if (kind >= 0x50) {
        t = kind - 0x80;
        kind = 0x1A;
    }
    switch (kind) {
    case 0:
    case 16:
        r = fighterBit(randomTarget(kind >> 4, 0, 0));
        break;
    case 1:
        r = allOfSide(0);
        break;
    case 23:
        r = firstDown(1);
        break;
    case 24:
    case 25:
        r = fighterBit(randomTarget(0, me + 1, kind - 0x18));
        break;
    case 26:
        r = targetCharacter(t);
        break;
    case 27:
        r = firstDown(0);
        break;
    case 28:
        r = randomOfOtherTeam(me);
        break;
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
        r = randomOfTeam(kind - 0x1D);
        break;
    case 36:
        r = allOfSide(1);
        break;
    case 37:
        if (!(gFighters[me].s.status & STATUS_CONFUSED)) {
            r = fighterBit(randomTarget(0, 0, 0));
        } else {
            r = fighterBit(randomTarget(0, me + 1, 0));
        }
        break;
    }
    return r;
}

/* Choose targets. */
u8 aiChooseTargets(s32 me, u8 *op) {
    u16 v;

    aiGetArgs(op, 2, op[5], 0);
    v = chooseTargets((u8)gBattleScripts->args[1], gBattleScripts->scripts[me]->fighter);
    gBattleScripts->vars[varOf(op)] = v;
    return gCommandLengths[op[0]];
}

/* Forget the orders. */
u8 aiClearOrders(s32 me, u8 *op) {
    s32 v;
    s32 j;

    gBattleScripts->orderDropped = 0;
    v = gBattleScripts->scripts[me]->fighter;
    gBattleScripts->norders[v] = -1;
    for (j = 0; j < 5; j++) {
        gBattleScripts->orders[v][j].given = 0;
    }
    gOrderCount = 0;
    gBattleScripts->orderStep = 0;
    gBattle.idle = 1;
    gBattle.actionEnded = 0;
    gBattle.cameraShot = 4;
    return gCommandLengths[op[0]];
}

/* The turn is over: the time until the next one. */
s32 aiEndTurn(s32 me, u8 *op) {
    s32 k = gBattleScripts->scripts[me]->fighter;

    if (gBattle.enemyFirst == 2) {
        return 0;
    }
    gFighters[k].s.wait = gFighters[k].c.turnTime + (u16)randomRange(0, gFighters[k].c.turnTime >> 2);
    if (nobodyHasTurn() != 0) {
        if (gAiTookTurn != 0) {
            gBattle.cameraShot = 0;
        }
        gAiTookTurn = 0;
        gBattle.partyStopped = 0;
        gBattle.enemyFirst = 0;
    }
    gBattleScripts->scripts[me]->inTurn = 0;
    gBattle.scriptTurn = 0xFF;
    return gCommandLengths[op[0]];
}

/* Does nothing. */
void battleEmpty(void) {
}

/* No monster waits for its turn with nothing left to wait. */
s32 noMonsterReady(void) {
    s32 r = 1;
    s32 i;

    for (i = 3; i < 9; i++) {
        if (hasFighterBit(gTakingPart, i)) {
            if (gFighters[i].s.wait == 0) {
                r = 0;
                break;
            }
        }
    }
    return r;
}

/* The end of being down: the fighter leaves the battle. */
u8 aiLeaveBattle(s32 me, u8 *op) {
    u16 beaten = 0;
    s32 i;
    BattleScripts *scripts;
    BattleScript *script;

    if (gAttackScripts != 0) {
        return 0;
    }
    gBattle.leaving = 0;
    scripts = gBattleScripts;
    script = scripts->scripts[me];
    if (script->fighter >= 3) {
        script->downStarted = 0;
        gBattleScripts->running[gAiScript] = 0xFF;
        gTakingPart &= fighterBitsWithout(gBattleScripts->scripts[me]->fighter);
        gMonstersBeaten |= fighterBit(gBattleScripts->scripts[me]->fighter);
        if (gBattleScripts->vars[0x2F] != 0) {
            for (i = 0; i < 6; i++) {
                beaten |= gBeatenByColor[i];
            }
            if (!(u16)(beaten & fighterBit(gBattleScripts->scripts[me]->fighter))) {
                gBeatenByColor[gColorNumber[gBattleScripts->vars[0x2F]] - 1] |= fighterBit(gBattleScripts->scripts[me]->fighter);
            }
        }
        if ((u8)noMonsterReady() != 0) {
            if (gBattle.enemyFirst != 2) {
                gBattle.enemyFirst = 0;
            }
            gBattle.broken = 0;
            gBattle.resumes = 0;
            gBattle.menuPage = 0;
        }
        cameraScriptStop();
        gBattle.cameraShot = 0;
        gFighters[gBattleScripts->scripts[me]->fighter].s.staysWhenDown = 0;
    } else {
        if (scripts->orderDropped != 0) {
            return 0;
        }
        script->hitStarted = 0;
        gBattle.scriptTurn = 0xFF;
    }
    return gCommandLengths[op[0]];
}

/* The end of the answer to a hit. */
u8 aiEndHitAnswer(s32 me, u8 *op) {
    if (gBattle.enemyFirst == 2) {
        return 0;
    }
    gBattleScripts->scripts[me]->hitStarted = 0;
    gBattle.scriptTurn = 0xFF;
    return gCommandLengths[op[0]];
}

/* Hide this one, or show it. */
u8 aiHide(s32 me, u8 *op) {
    u16 v;

    gFighters[gBattleScripts->scripts[me]->fighter].s.actor->flags &= 0xFFFE;
    v = 0;
    if (op[1] != 0) {
        v = 1;
    } else {
        gCanBeChosen |= fighterBit(gBattleScripts->scripts[me]->fighter);
    }
    gFighters[gBattleScripts->scripts[me]->fighter].s.noTarget = v;
    gFighters[gBattleScripts->scripts[me]->fighter].s.hidden = v;
    gFighters[gBattleScripts->scripts[me]->fighter].s.actor->flags |= v;
    return gCommandLengths[op[0]];
}

/* The same for the fighter of another script. */
s32 aiHideOther(s32 me, u8 *op) {
    s32 hide = 0;

    if (gBattleScripts->scripts[op[2]]->fighter != 0xFF) {
        gFighters[gBattleScripts->scripts[op[2]]->fighter].s.actor->flags &= 0xFFFE;
        if (op[1] != 0) {
            hide = 1;
        } else {
            gCanBeChosen |= fighterBit(gBattleScripts->scripts[me]->fighter);
        }
        gFighters[gBattleScripts->scripts[op[2]]->fighter].s.noTarget = hide;
        gFighters[gBattleScripts->scripts[op[2]]->fighter].s.hidden = hide;
        gFighters[gBattleScripts->scripts[op[2]]->fighter].s.actor->flags |= hide;
    }
    return gCommandLengths[op[0]];
}

/* Start a motion. */
u8 aiMotion(s32 me, u8 *op) {
    aiGetArgs(op, 1, 0, 1);
    actorStartMotion(gFighters[gBattleScripts->scripts[me]->fighter].s.actor, gBattleScripts->args[0], 0);
    return gCommandLengths[op[0]];
}

/* Start a motion of another one. */
u8 aiMotionOther(s32 me, u8 *op) {
    BattleScripts *scripts;
    BattleScript *script;
    s32 k;

    aiGetArgs(op, 1, 0, 2);
    scripts = gBattleScripts;
    k = scripts->args[0];
    script = scripts->scripts[k];
    if (script->fighter != 0xFF) {
        actorStartMotion(gFighters[script->fighter].s.actor, scripts->args[1], 0);
    }
    return gCommandLengths[op[0]];
}

void aiNop6E(void) {
}
void aiNop6F(void) {
}
void aiNop70(void) {
}

/* How many of the three colors of the field are a, or (a >= 0x40) are the same. */
u16 countFieldColor(u8 color) {
    u8 n = 0;
    s32 i, j;
    u8 cnt[3];

    if (color < 0x40) {
        for (i = 0; i < 3; i++) {
            if (gFieldColors[i * 4] == color)
                n++;
        }
        return n;
    }
    cnt[0] = cnt[1] = cnt[2] = 0;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (gFieldColors[i * 4] == gFieldColors[j * 4])
                cnt[i]++;
        }
    }
    for (i = 0; i < 3; i++) {
        if (cnt[i] >= n) {
            n = cnt[i];
            gElementField.sameColors = cnt[i];
        }
    }
    return n;
}

/* How many of the field have this color. */
u8 aiCountFieldColor(s32 me, u8 *op) {
    u16 v;

    aiGetArgs(op, 2, 0, 1);
    v = countFieldColor(fighterBit((u8)gBattleScripts->args[1]));
    gBattleScripts->vars[varOf(op)] = v;
    return gCommandLengths[op[0]];
}

void aiNop41(void) {
}
void aiNopA2(void) {
}
void aiNopUnused1(void) {
}
void aiNop3F(void) {
}
void aiNopB8(void) {
}
void aiNop47(void) {
}

/* Move by the argument along the y axis (above 0: down) in 10 steps, or (back: 1) the same way back. */
s32 moveYInSteps(s32 me, u8 *op, u8 back) {
    s32 r = 0;

    switch (gBattleScripts->scripts[me]->moves) {
    case 0:
        gBattleScripts->scripts[me]->moveHow = back + 1;
        gBattleScripts->scripts[me]->moves = 1;
        gBattleScripts->scripts[me]->moved = 0;
        gBattleScripts->scripts[me]->stepsLeft = 10;
        if (back == 0) {
            aiGetArgs(op, 1, op[3], 0);
            gBattleScripts->scripts[me]->moveStep = (s16)(gBattleScripts->args[0] / 10) << 12;
            gBattleScripts->scripts[me]->moveDown = 1;
        } else {
            gBattleScripts->scripts[me]->moveDown = 0;
        }
        break;
    case 1:
    case 2:
        if (gBattleScripts->scripts[me]->moved != 0) {
            gBattleScripts->scripts[me]->moves = 0;
            r = gCommandLengths[op[0]];
        }
        break;
    }
    return r;
}

/* Command: move up or down in steps. */
u16 aiMoveY(s32 me, u8 *op) {
    return moveYInSteps(me, op, 0);
}

/* Command: the same, back. */
u16 aiMoveYBack(s32 me, u8 *op) {
    return moveYInSteps(me, op, 1);
}

void aiNop48(void) {
}

/* Leave a number for the scripts of the character: scriptGetSignal reads it. */
u8 aiSetSignal(s32 me, u8 *op) {
    aiGetArgs(op, 1, 0, 1);
    gFighters[gBattleScripts->scripts[me]->fighter].s.actor->signal = gBattleScripts->args[0];
    return gCommandLengths[op[0]];
}

/* Place of the next text. */
u8 aiTextPos(s32 me, u8 *op) {
    BattleScripts *scripts;

    aiGetArgs(op, 2, 0, 1);
    scripts = gBattleScripts;
    gTextWindow2.windowX = gTextWindow2.x = scripts->args[0];
    gTextWindow2.windowY = scripts->args[1];
    gTextWindow2.y = scripts->args[1] + 1;
    gTextWindow2.ownPlace = 1;
    return gCommandLengths[op[0]];
}

/* Show a text of the scripts in a window as wide as its longest line. */
u8 aiShowText(s32 me, u8 *op) {
    RECT r;
    s32 id = op[1] + (op[2] << 8);
    TextWindow *w = &gTextWindow2;
    u16 n;
    s32 start;
    s16 widest, k;
    u8 *letter;
    u8 more, goesOn;

    if (gWindowStates[4] != 0) {
        return 0;
    }
    {
        TextEntry *entry = gScriptTexts;
        TextEntry *t = (TextEntry *)((u32)entry + (s16)id * 8);
        s32 end;

        n = t->lines;
        start = t->offset;
        if ((s16)n > 4) {
            n = 4;
        }
        end = t[1].offset;
        w->text = (u8 *)((u32)entry + start);
        textStart(1, w, (u16)start, (u16)end);
    }
    widest = 0;
    more = 1;
    letter = w->text;
    w->vramX = 0x1C0;
    w->vramY = 0x100;
    while (more) {
        k = 0;
        goesOn = 1;
        while (goesOn) {
            switch (*letter) {
            case 0:
            case 6:
                more = 0;
            case 1:
            case 2:
                goesOn = 0;
                break;
            default:
                k += gLetterWidths[*letter - 0x20];
                break;
            }
            letter++;
        }
        if (widest <= k) {
            widest = k;
        }
    }
    if (w->ownPlace == 0) {
        w->x = w->windowX = (0x108 - widest) / 2 + 0x20;
        w->windowY = 0x2C;
        w->y = 0x2E;
    } else {
        w->ownPlace = 0;
    }
    ((void (*)(s32, u16, u16, u16, s32, s32, s32, s32, s32))windowOpen)(4, w->windowX, w->windowY, widest, (n << 4) & 0xFFF0, 0, 0, 3, 8); /* FAKE: declared with u16 */
    r.x = 0x1C0;
    r.y = 0x100;
    r.w = 0x40;
    r.h = 0x100;
    ClearImage(&r, 0, 0, 0);
    return gCommandLengths[op[0]];
}

/* Wait until the text has been read. */
s32 aiWaitText(s32 me, u8 *op) {
    TextWindow *window = &gTextWindow2;
    s32 t;

    if (window->endState == 0) {
        return 0;
    }
    gButtonsWork = 0;
    if (gWindowStates[4] != 2) {
        return 0;
    }
    t = window->endState;
    switch (t) {
    case 1:
        if (window->noButton == 0) {
            if (gBattleButtons[2] != 5 && gBattleButtons[2] != 6) {
                return 0;
            }
            window->loading = 0;
            gButtonsWork = t;
            windowClose(4, 0);
            return gCommandLengths[op[0]];
        }
        window->noButton = 0;
        window->loading = 0;
        gButtonsWork = t;
        windowClose(4, 0);
        return gCommandLengths[op[0]];
    case 2:
        if (gBattleButtons[2] == 5 || gBattleButtons[2] == 6) {
            gButtonsWork = 1;
            window->endState = 3;
        }
        return 0;
    case 3:
        gButtonsWork = 1;
        return 0;
    }
}

void aiNopE3(void) {
}

/* Start a generator. */
u8 aiGenerator(s32 me, u8 *op) {
    timelineStartByName(longOf(op));
    return gCommandLengths[op[0]];
}

/* Stop all generators. */
u8 aiGeneratorsStop(s32 me, u8 *op) {
    timelineEnd(0);
    return gCommandLengths[op[0]];
}

/* Start a camera script. */
u8 aiCamera(s32 me, u8 *op) {
    cameraScriptStartByName(longOf(op));
    return gCommandLengths[op[0]];
}

/* Stop it. */
u8 aiCameraStop(s32 me, u8 *op) {
    cameraScriptEndByName(0);
    return gCommandLengths[op[0]];
}

/* Wait for a generator. */
u8 aiWaitGenerator(s32 me, u8 *op) {
    if (timelineIsRunning(longOf(op))) {
        return 0;
    }
    return gCommandLengths[op[0]];
}

/* Wait for the camera script. */
u8 aiWaitCamera(s32 me, u8 *op) {
    if (cameraScriptRunning(longOf(op))) {
        return 0;
    }
    return gCommandLengths[op[0]];
}

void aiNopB7(void) {
}

/* Show the display of the party, or not. */
u8 aiShowDisplay(s32 me, u8 *op) {
    gBattle.displayOn = op[1];
    return gCommandLengths[op[0]];
}

/* The player cannot choose anything, or (0) can again. */
u8 aiLockPlayer(s32 me, u8 *op) {
    gPlayerLocked = op[1];
    return gCommandLengths[op[0]];
}

/* Targets for an element that is chosen at random; party: only of the party, me: who acts. */
u16 randomElementTargets(u8 targets, u8 party, u8 me) {
    u8 tried[9];
    s32 i;
    s32 low, high;
    u16 r;
    u8 n, t;
    u8 *entry;

    i = 8;
    entry = tried + 8;
    do {
        *entry = 0;
        i--;
        entry--;
    } while (i >= 0);
    if (party) {
        low = 0;
        high = 2;
    } else {
        low = 0;
        high = 8;
    }
    r = 0;
    if (!(targets & 0x10)) {
        do {
            n = randomRange((u16)low, (u16)high);
            if (fighterIsAlive(n) && me != n && hasFighterBit(gTakingPart, n) && gFighters[n].s.noTarget == 0) {
                r = fighterBit(n);
                break;
            }
            tried[n] = 1;
            for (i = 0, t = 1; i < 9; i++) {
                t &= tried[i];
            }
            if (t) {
                r = 0xFFFF;
                break;
            }
        } while (1);
    } else {
        if (party) {
            low = 0;
            high = 3;
        } else {
            low = 3;
            high = 9;
        }
        for (i = low; i < high; i++) {
            if (fighterIsAlive(i)) {
                r |= fighterBit(i);
            }
        }
    }
    return r;
}

/* Choose an element of a fighter's grid at random that is not used up, and targets for it. */
u8 chooseRandomElement(s32 me, u8 *op, u8 fighterNumber, u8 party, s32 otherMe) {
    u16 freeBits[8];
    u8 t = fighterNumber;
    Fighter *fighter;
    s32 i, k, r;
    s16 n, h;
    Element *element;
    BattleScripts *scripts;
    u16 id = 0, res = 0xFFFF;

    if (otherMe & 0xFF)
        t = otherMe;
    fighter = &gFighters[fighterNumber];
    if (party)
        n = 7;
    else
        n = fighter->s.gridRow + 1;
    for (i = 7; i >= 0; i--)
        freeBits[i] = 0;
    for (i = 0; i < n * 0xA; i++) {
        if (!(fighter->gridState[i] & 0x81) && !(fighter->gridState[i] & 0x10))
            freeBits[i / 10] |= fighterBit(i % 10);
    }
    if (n != 0) {
        while (1) {
            k = randomRange(0, (u16)(n * 0xA - 1)) & 0xFFFF;
            i = k;
            r = i / 10;
            if (hasFighterBit(freeBits[r], i % 10)) {
                h = gStartGrids[fighterNumber][k];
                id = gStartGrids[fighterNumber][k];
                element = &gBattleElements[h];
                if (h < 0x7E && element->users[0] == 0xFF && !(element->flags & 0x44) && !(element->target & 0x41)) {
                    res = randomElementTargets(element->target, party, t);
                    if (res != 0xFFFF) {
                        fighter->gridState[k] |= 1;
                        gBattle.gridRow = r;
                        break;
                    }
                }
                freeBits[i / 10] &= fighterBitsWithout(i % 10);
            }
            if (!(freeBits[0] | freeBits[1] | freeBits[2] | freeBits[3] | freeBits[4] | freeBits[5] | freeBits[6] | freeBits[7])) {
                id = 0;
                break;
            }
        }
    }
    scripts = gBattleScripts;
    scripts->vars[varOf(op)] = id;
    scripts->vars[varOf(op + 2)] = res;
    return gCommandLengths[op[0]];
}

/* Choose an element of one's own. */
void aiRandomElement(s32 me, u8 *op) {
    chooseRandomElement(me, op, gBattleScripts->scripts[me]->fighter, 0, 0);
}

/* Choose one of another fighter. */
s32 aiRandomElementOf(s32 me, u8 *op) {
    aiGetArgs(op, 1, 0, 1);
    return ((s32 (*)(s32, u8 *, u8, s32, s32))chooseRandomElement)(me, op, aiArgFighter(me), 1, 3); /* FAKE: declared with s32 */
}

/* Is it hidden? */
u8 aiIsHidden(s32 me, u8 *op) {
    u8 k;

    aiGetArgs(op, 2, 0, 1);
    k = aiArgFighter(me);
    gBattleScripts->vars[varOf(op)] = gFighters[k].s.hidden;
    return gCommandLengths[op[0]];
}

/* How many monsters are up and can be seen. */
u8 aiCountMonsters(s32 unused, u8 *op) {
    s32 i = 3;
    s32 cnt = 0;

    for (; i < 9; i++) {
        if (fighterIsAlive(i) != 0 && gFighters[i].s.hidden == 0) {
            cnt++;
        }
    }
    gBattleScripts->vars[((op[2] << 8) | op[1]) >> 1] = cnt;
    return gCommandLengths[op[0]];
}

/* The same for the party. */
u8 aiCountParty(s32 unused, u8 *op) {
    s32 i = 0;
    s32 cnt = i;

    for (; i < 3; i++) {
        if (fighterIsAlive(i) != 0 && gFighters[i].s.hidden == 0) {
            cnt++;
        }
    }
    gBattleScripts->vars[(((op[2] << 8) | op[1]) & 0xFFFF) / 2] = cnt;
    return gCommandLengths[op[0]];
}

/* Start a sequence; 0x80: only if none runs. */
u8 aiStartScript(s32 me, u8 *op) {
    BattleScripts *scripts;
    u16 h;
    u8 r = 1;

    aiGetArgs(op, 1, 0, 1);
    scripts = gBattleScripts;
    h = scripts->args[0];
    if (h & 0x80) {
        scripts->args[0] = h & 0xFF7F;
        r = gFighters[scripts->scripts[me]->fighter].s.actor->args == 0;
    }
    if (r) {
        scriptStart(gFighters[gBattleScripts->scripts[me]->fighter].s.actor, gBattleScripts->args[0], 0);
    }
    return gCommandLengths[op[0]];
}

/* The same for the fighter of another script. */
u8 aiStartScriptOther(s32 me, u8 *op) {
    BattleScripts *scripts;
    BattleScript *script;
    s32 k;

    aiGetArgs(op, 2, 0, 2);
    scripts = gBattleScripts;
    k = scripts->args[0];
    script = scripts->scripts[k];
    if (script->fighter != 0xFF) {
        scriptStart(gFighters[script->fighter].s.actor, scripts->args[1], 0);
    }
    return gCommandLengths[op[0]];
}

/* Nobody can choose it as a target, or (0) again. */
u8 aiBlockTarget(s32 me, u8 *op) {
    u8 i;
    s16 block = 0;

    aiGetArgs(op, 2, 0, 2);
    i = aiArgFighter(me);
    if (op[1]) {
        gCanBeChosen &= fighterBitsWithout(i);
        block = 1;
    } else {
        gCanBeChosen |= fighterBit(i);
    }
    gFighters[i].s.noTarget = block;
    return gCommandLengths[op[0]];
}

/* 1: as usual; 0: it does not fall when it is down, and the battle goes on even while it is hidden. */
u8 aiCanFall(s32 me, u8 *op) {
    s32 z;

    aiGetArgs(op, 2, 0, 2);
    z = op[1] == 0;
    gFighters[aiArgFighter(me)].s.staysWhenDown = z;
    return gCommandLengths[op[0]];
}

void aiNop77(void) {
}
void aiNop78(void) {
}
void aiNop74(void) {
}

/* This one is the only caster. */
u8 aiOnlyCaster(s32 me, u8 *op) {
    s32 v = 0xFF;
    s32 i = 6;
    u8 *casterEntry = gCasters + i;

    do {
        *casterEntry-- = v;
    } while (--i >= 0);
    gCasters[0] = gBattleScripts->scripts[me]->fighter;
    return gCommandLengths[op[0]];
}

/* The target that the party is offered first. */
u8 aiSetPartyTarget(s32 me, u8 *op) {
    s32 i;

    aiGetArgs(op, 1, 0, 1);
    for (i = 0; i < 3; i++) {
        gFighters[i].lastTarget = gFighters[i].lastTarget2 = (u8)gBattleScripts->args[0];
    }
    return gCommandLengths[op[0]];
}

/* The monsters leave nothing behind. */
u8 aiNoDrops(s32 me, u8 *op) {
    gNothingDropped = 1;
    return gCommandLengths[op[0]];
}

/* Monsters of the same kind have a letter behind their name, or (0) not. */
u8 aiNameLetters(s32 me, u8 *op) {
    gBattleScripts->namesLettered = op[1];
    return gCommandLengths[op[0]];
}

/* The battle can end, or (0) not. */
u8 aiAllowEnd(s32 me, u8 *op) {
    gMayEnd = op[1];
    return gCommandLengths[op[0]];
}

/* End the battle. */
u8 aiEndBattle(s32 me, u8 *op) {
    aiGetArgs(op, 1, 0, 1);
    gBattleResult = (s8)gBattleScripts->args[0] - 0x80;
    return gCommandLengths[op[0]];
}

/* Hold it as if it had little HP left. */
u8 aiHoldWeak(s32 me, u8 *op) {
    u8 k;
    BattleScripts *scripts;

    aiGetArgs(op, 1, 0, 1);
    scripts = gBattleScripts;
    if (scripts->args[0] == 0xE9) {
        k = scripts->scripts[me]->fighter;
    } else {
        k = (u8)scripts->args[0] + 0x20;
    }
    gBattleChars[k].flags |= 0x80000000;
    return gCommandLengths[op[0]];
}

/* Turn it round. */
u8 aiSetAngle(s32 me, u8 *op) {
    FighterStates *states;
    s32 v;

    aiGetArgs(op, 2, 0, 1);
    states = &gFighterStates[aiArgFighter(me)];
    states->s.angle = states->s.homeAngle = gBattleScripts->args[0];
    v = gBattleScripts->args[0];
    states->s.actor->rot.vy = v * 64;
    return gCommandLengths[op[0]];
}

/* Another one is the only caster. */
u8 aiOnlyCasterOther(s32 me, u8 *op) {
    BattleScripts *scripts;
    u8 k;
    u8 fill;
    s32 i;
    u8 *casterEntry;

    aiGetArgs(op, 1, 0, 1);
    scripts = gBattleScripts;
    if (isMe(scripts->args[0])) {
        k = scripts->scripts[me]->fighter;
    } else {
        k = (u8)scripts->args[0] + 0x21;
    }
    fill = 0xFF;
    i = 6;
    casterEntry = gCasters + i;
    for (; i >= 0; i--) {
        *casterEntry-- = fill;
    }
    gCasters[0] = gBattleScripts->scripts[k]->fighter;
    return gCommandLengths[op[0]];
}

/* Has the battle lasted for so many minutes and seconds? */
u8 aiHasLasted(s32 me, u8 *op) {
    BattleScripts *scripts;
    s16 r;
    s32 seconds = ((gBattleScripts->vars[0x2B] << 16) + gBattleScripts->vars[0x2A]) / 60;

    aiGetArgs(op, 3, 0, 1);
    scripts = gBattleScripts;
    r = seconds >= scripts->args[2] * 3600 + scripts->args[1];
    scripts->vars[varOf(op)] = r;
    return gCommandLengths[op[0]];
}

/* These monsters count as beaten (bits). */
u8 aiMarkBeaten(s32 me, u8 *op) {
    aiGetArgs(op, 1, 0, 1);
    gMonstersBeaten |= gBattleScripts->args[0];
    return gCommandLengths[op[0]];
}

/* The monsters that do an element together, 0xFF: end. */
u8 aiSetGroup(s32 me, u8 *op) {
    s32 i, n;

    aiGetArgs(op, 6, 0, 1);
    for (i = 0, n = 0; i < 6; i++) {
        if (gBattleScripts->args[i] != 0xFF) {
            gBattleScripts->vars[n + 8] = gBattleScripts->args[i];
            n++;
        }
    }
    for (; n < 6; n++) {
        gBattleScripts->vars[n + 8] = 0xFF;
    }
    return gCommandLengths[op[0]];
}

/* Its team. */
u8 aiSetTeam(s32 me, u8 *op) {
    aiGetArgs(op, 1, 0, 1);
    gBattleScripts->scripts[me]->team = gBattleScripts->args[0];
    return gCommandLengths[op[0]];
}

/* Put it beside another one (if beside is set), and remember its place. */
void placeFighter(s32 me, u8 *op, s32 beside) {
    BattleScripts *scripts = gBattleScripts;
    u8 k;
    FighterStates *states;

    if (isMe(scripts->args[0]))
        k = scripts->scripts[me]->fighter;
    else
        k = (u8)scripts->args[0] + 0x20;
    states = &gFighterStates[k];
    if (beside & 0xFF) {
        FighterStates *t = &gFighterStates[(u8)(gColorNumber[gBattleScripts->args[1]] - 1)];

        states->s.actor->pos.vx = t->s.actor->pos.vx - 0x200000;
        states->s.actor->pos.vy = t->s.actor->pos.vy;
        states->s.actor->pos.vz = t->s.actor->pos.vz;
    }
    gBattleChars[k].pos.vx = states->s.actor->pos.vx >> 12;
    gBattleChars[k].pos.vy = states->s.actor->pos.vy >> 12;
    gBattleChars[k].pos.vz = states->s.actor->pos.vz >> 12;
}

/* Put a fighter beside another one. */
u8 aiPlaceBeside(s32 me, u8 *op) {
    aiGetArgs(op, 2, 0, 1);
    placeFighter(me, op, 1);
    return gCommandLengths[op[0]];
}

/* A fighter stays where it is now. */
u8 aiRememberPlace(s32 me, u8 *op) {
    if (gBattle.idle) {
        aiGetArgs(op, 1, 0, 1);
        placeFighter(me, op, 0);
    }
    return gCommandLengths[op[0]];
}

/* Let only one color do damage. */
u8 aiOnlyColor(s32 me, u8 *op) {
    aiGetArgs(op, 1, 0, 1);
    gOnlyColor = (u8)gBattleScripts->args[0];
    return gCommandLengths[op[0]];
}

/* A monster acts now, and no script gets a turn any more: gInterruptState is only cleared before a battle. */
u8 aiInterrupt(s32 me, u8 *op) {
    Battle *battle;

    if (gInterruptState == 1) {
        return 0;
    }
    battle = &gBattle;
    if (battle->idle == 0 || battle->menuPage >= 5) {
        battle->ncommands = -2;
        return 0;
    }
    aiStopParty();
    gInterruptState = 1;
    return gCommandLengths[op[0]];
}
/* Does Pip change? By how often the party has used each color: blue, green, white against yellow, black, red. */
u8 aiCheckPip(s32 me, u8 *op) {
    s32 n;

    aiGetArgs(op, 2, 0, 1);
    n = 0;
    if (gFighterLoad.slot != 0xFF) {
        return gCommandLengths[op[0]];
    }
    {
        s16 y = D_800DDB30_741C.p->vars[7] + (D_800DDB30_741C.p->vars[2] + D_800DDB30_741C.p->vars[3]);
        s16 x = D_800DDB30_741C.p->vars[6] + (D_800DDB30_741C.p->vars[4] + D_800DDB30_741C.p->vars[5]);

        switch (gFighters[(u8)aiArgFighter((u8)me)].c.portrait) {
        case 0x2B:
            if (x >= y) {
                if (x >= gPipNeed1) {
                    n = D_800DDB30_741C.p->pipForm = 128;
                }
            } else if (y >= gPipNeed2) {
                n = D_800DDB30_741C.p->pipForm = 129;
            }
            break;
        case 0x2C:
            if (x >= y) {
                if (x >= gPipNeed3) {
                    n = D_800DDB30_741C.p->pipForm = 130;
                }
            } else if (y >= gPipNeed4) {
                n = D_800DDB30_741C.p->pipForm = 131;
            }
            break;
        case 0x2D:
            if (x >= y) {
                if (x >= gPipNeed5) {
                    n = D_800DDB30_741C.p->pipForm = 132;
                }
            } else if (y >= gPipNeed6) {
                n = D_800DDB30_741C.p->pipForm = 133;
            }
            break;
        }
        D_800DDB30_741C.p->vars[varOf(op)] = n;
    }
    return gCommandLengths[op[0]];
}

/* Have the last seven elements been the Chrono Cross? */
u8 aiCheckChronoCross(s32 me, u8 *op) {
    s16 r = 1;
    s32 i;
    BattleScripts *scripts;

    aiGetArgs(op, 2, 0, 1);
    for (i = 0; i < 7; i++) {
        if (gElementField.colors[i] != gChronoCrossOrder[i]) {
            r = 0;
            break;
        }
    }
    scripts = gBattleScripts;
    scripts->vars[varOf(op)] = r;
    if (r)
        gBattle.soundsOn = 0;
    return gCommandLengths[op[0]];
}

/* The next color for the Chrono Cross after those that have been used, less 1; the argument is 0: the color that spoils it. */
s32 aiNextChronoColor(s32 me, u8 *op) {
    s32 eight; /* FAKE: for the choice of the registers */
    s32 i;
    s32 k;
    s32 n;
    s16 r;
    u8 isFirst = 1;

    aiGetArgs(op, 2, 0, 1);
    for (i = 6; i >= 0; i--) {
        if (gElementField.colors[i] == 5) {
            i++;
            isFirst = 0;
            break;
        }
    }
    eight = 8;
    if (i == 7) {
        r = 3;
    } else if (isFirst) {
        r = 4;
    } else {
        isFirst = 1;
        k = 1;
        for (n = 0; i < 7; n++, i++, k++) {
            if (gElementField.colors[i] != gChronoCrossOrder[k]) {
                r = 4;
                if (gElementField.colors[i] == 0) {
                    r = gChronoCrossOrder[k] - 1;
                }
                isFirst = 0;
                break;
            }
        }
        if (isFirst) {
            if (n != 6) {
                r = gChronoCrossOrder[k] - 1;
            } else {
                r = 6;
            }
        }
    }
    if (gBattleScripts->args[1] == 0) {
        r = gChronoCrossSpoilers[r] - 1;
    }
    *(u16 *)((u8 *)gBattleScripts + ((op[2] << eight | op[1]) & 0xFFFE) + 0x84) = r; /* vars[] */
    return gCommandLengths[op[0]];
}

void aiNop5F(void) {
}
void aiNop60(void) {
}
void aiNop49(void) {
}
void aiNop4A(void) {
}
void aiNop4C(void) {
}
void aiNop4E(void) {
}
void aiNop4B(void) {
}
void aiNop64(void) {
}
void aiNop50(void) {
}
void aiNop51(void) {
}
void aiNop52(void) {
}
void aiNop53(void) {
}
void aiNop54(void) {
}
void aiNop63(void) {
}
void aiNop5D(void) {
}
void aiNop5E(void) {
}
void aiNop61(void) {
}
void aiNop68(void) {
}
void aiNopA8(void) {
}
void aiNop88(void) {
}
void aiNop8A(void) {
}
void aiNop94(void) {
}
void aiNop95(void) {
}
void aiNop98(void) {
}
void aiNop99(void) {
}
void aiNop9A(void) {
}
void aiNop82(void) {
}
void aiNopAC(void) {
}
void aiNopA1(void) {
}
void aiNopB6(void) {
}
void aiNop9B(void) {
}
void aiNop9C(void) {
}
void aiNopBC(void) {
}
void aiNopB4(void) {
}
void aiNopBB(void) {
}
void aiNopBD(void) {
}
void aiNop9D(void) {
}
void aiNopE1(void) {
}
void aiNopE4(void) {
}
void aiNop92(void) {
}
void aiNop93(void) {
}
void aiNopUnused2(void) {
}
void aiNop32(void) {
}
void aiNop36(void) {
}
void aiNop37(void) {
}
void aiNop3A(void) {
}
void aiNop3B(void) {
}
void aiNop3E(void) {
}
void aiNop46(void) {
}
void aiNop40(void) {
}
void aiNop42(void) {
}
void aiNop43(void) {
}
void aiNop44(void) {
}
void aiNop45(void) {
}
void aiNop4D(void) {
}
void aiNop4F(void) {
}
void aiNop69(void) {
}
void aiNop6A(void) {
}
void aiNop6B(void) {
}
void aiNop6C(void) {
}
void aiNop6D(void) {
}
void aiNop71(void) {
}
void aiNop72(void) {
}
void aiNop73(void) {
}
void aiNop79(void) {
}
void aiNop7E(void) {
}
void aiNop7F(void) {
}
void aiNop8B(void) {
}
void aiNop9E(void) {
}
void aiNop9F(void) {
}
void aiNopA0(void) {
}
void aiNopA3(void) {
}
void aiNopA5(void) {
}
void aiNopAA(void) {
}
void aiNopAD(void) {
}
void aiNopB9(void) {
}
void aiNopBA(void) {
}

/* The colors of the field for the scripts, 6: all. */
void aiStoreFieldColors(void) {
    s32 i, j;

    for (i = 0; i < 3; i++) {
        if (gFieldColors[i * 4] != 0x21) {
            for (j = 0; j < 8; j++) {
                if (hasFighterBit(gFieldColors[i * 4], j)) {
                    gBattleScripts->vars[i + 0x1C] = j;
                }
            }
        } else {
            gBattleScripts->vars[i + 0x1C] = 6;
        }
    }
}

/* Called at the start of a step, but does nothing. */
void moveStepStart(u8 me) {
}

/* A step up or down. */
void moveYStep(s32 me) {
    BattleScript **scriptEntry = &gBattleScripts->scripts[me & 0xFF];
    BattleScript *script = *scriptEntry;
    BattleScripts *scripts;
    s32 i;
    FighterStates *states = &gFighterStates[script->fighter];
    s32 distance = (0xB - script->stepsLeft) * script->moveStep;

    if (script->moveDown) {
        states->s.actor->pos.vy += distance;
    } else {
        states->s.actor->pos.vy -= distance;
    }
    gBattleChars[(*scriptEntry)->fighter].pos.vy = states->s.actor->pos.vy >> 12;
    do { /* FAKE: else gcc loads the address later */
        scripts = gBattleScripts;
        i = me & 0xFF;
        if (--scripts->scripts[i]->stepsLeft == 0) {
            gBattleScripts->scripts[i]->moves = 2;
            gBattleScripts->scripts[i]->moved = 1;
        }
    } while (0);
}

/* Those that go up or down. */
void moveYAll(void) {
    u32 i;

    for (i = 0; i < gScriptFile->n; i++) {
        BattleScript *script = gBattleScripts->scripts[i];

        if (script->moves == 1) {
            switch (script->moveHow) {
            case 0:
                moveStepStart(i);
                break;
            case 1:
            case 2:
                moveYStep((u8)i);
                break;
            }
        }
    }
}

/* Start part 2 for the next one that has its turn; one of the party only if it cannot be controlled, or for Pip. */
void aiStartTurns(void) {
    s32 who, i, j;
    u8 goesOn, r;

    if (gBattle.turnsHeld == 0) {
        goesOn = 1;
        j = 0;
        who = gBattleScripts->nextTurn;
        do {
            if (gBattle.scriptTurn != 0xFF) {
                return;
            }
            if ((u8)fighterIsAlive((u8)who) != 0) {
                r = 1;
                for (i = 0; i < 0x20; i++) {
                    if (gBattleScripts->scripts[i]->fighter == who) {
                        break;
                    }
                }
                if (gFighters[who].s.wait == 0) {
                    if (who < 3) {
                        if (!(gFighters[who].s.status & (STATUS_FROZEN | STATUS_CONFUSED)) && gBattleScripts->pipForm == 0) {
                            r = 0;
                            gFighters[who].s.wait = gFighters[who].c.turnTime;
                        }
                    }
                    if (r) {
                        gFighters[who].s.wait = -1;
                        if (gBattleScripts->scripts[i]->inTurn == 0) {
                            u8 k;
                            BattleScript *script;

                            goesOn = 0;
                            k = aiFindFreePart(gBattleScripts->scripts[i]);
                            script = gBattleScripts->scripts[i];
                            script->started = 2;
                            gBattleScripts->scripts[i]->priority[k] = 2;
                            gBattleScripts->scripts[i]->pc[k] = gScriptFile->parts[i][script->started];
                            gBattleScripts->scripts[i]->part[k] = script->started;
                            gBattleScripts->scripts[i]->inTurn = 1;
                            gBattle.scriptTurn = gBattleScripts->scripts[i]->fighter;
                        }
                    }
                }
            }
            who++;
            if (who >= 9) {
                who = 0;
            }
            gBattleScripts->nextTurn = who;
            j++;
            if (j >= 9) {
                goesOn = 0;
            }
        } while (goesOn);
    }
}

/* Start part 3 for those that are down. */
void aiStartDown(void) {
    s32 i;
    s32 j;
    u8 r;
    BattleScript *script;

    for (i = 3; i < 9; i++) {
        if (hasFighterBit(gTakingPart, i)) {
            for (j = 0; j < 0x20; j++) {
                if (gBattleScripts->scripts[j]->fighter == i) {
                    break;
                }
            }
            if (gFighters[i].c.hp == 0 || (gFighters[i].c.status & STATUS_DOWN)) {
                if (gBattleScripts->scripts[j]->downStarted == 0) {
                    r = aiFindFreePart(gBattleScripts->scripts[j]);
                    script = gBattleScripts->scripts[j];
                    script->started = 3;
                    gBattleScripts->scripts[j]->priority[r] = 0;
                    gBattleScripts->scripts[j]->pc[r] = gScriptFile->parts[j][script->started];
                    gBattleScripts->scripts[j]->part[r] = script->started;
                    gBattleScripts->scripts[j]->downStarted = 1;
                }
            }
        }
    }
}

/* Start part 4 for those that were hit, one after the other. */
void aiStartHit(void) {
    s32 i, j;
    BattleScript *script;
    u8 k;

    if (gBattle.scriptTurn == 0xFF && gBattle.idle != 0) {
        if (gBattle.hitAnswers == 1) {
            for (j = 0; j < 9; j++) {
                gHitList[j] = gBattle.targets[j];
            }
            gBattle.hitAnswers = 2;
        }
        if (gBattle.hitAnswers == 2) {
            if (gHitList[0] == 0xFF) {
                gBattle.hitAnswers = 0;
                return;
            }
            for (i = 0; i < 0x20; i++) {
                if (gBattleScripts->scripts[i]->fighter == gHitList[0]) {
                    break;
                }
            }
            if (gBattleScripts->scripts[i]->hitStarted == 0)
                if (gBattleScripts->scripts[i]->downStarted == 0) {
                    if (fighterIsAlive(gHitList[0]) != 0) {
                        k = aiFindFreePart(gBattleScripts->scripts[i]);
                        script = gBattleScripts->scripts[i];
                        script->started = 4;
                        gBattleScripts->scripts[i]->priority[k] = 1;
                        gBattleScripts->scripts[i]->pc[k] = gScriptFile->parts[i][script->started];
                        gBattleScripts->scripts[i]->part[k] = script->started;
                        gBattleScripts->scripts[i]->hitStarted = 1;
                        gBattle.scriptTurn = gBattleScripts->scripts[i]->fighter;
                    }
                    for (j = 0; j < 8; j++) {
                        gHitList[j] = gHitList[j + 1];
                    }
                }
        }
    }
}

/* FAKE: always 1; keeps the loop where the original has it. */
static __inline__ s32 always(s32 x) {
    s32 r = 1;

    if (x == 0) {
        r = 1;
    }
    if (x < 0) {
        r = 1;
    }
    return r;
}

/* Run the scripts for one frame. */
void aiRunScripts(void) {
    s32 k;

    if (gAiMayGoDown != 0 && gBattle.menuPage != 4 && gBattle.running != 0) {
        aiStartDown();
        aiStartHit();
        if (gBattle.hitAnswers == 0 && gBattle.leaving == 0 && gInterruptState == 0) {
            aiStartTurns();
        }
    }
    aiStoreFieldColors();
    if (always(k))
        for (gAiScript = 0; gAiScript < gScriptFile->n; gAiScript++) {
            gAiCommandsLeft = 0x40;
            k = gBattleScripts->running[gAiScript];
            if (k != 0xFF) {
                BattleScript *script = gBattleScripts->scripts[k];

                do {
                    u16 t = aiChoosePart(script);
                    u8 *op;
                    u16 v;

                    if (gBattleScripts->code[t] == 0) {
                        gAiCommandsLeft = 1;
                    }
                    op = &gBattleScripts->code[t];
                    v = gAiCommands[*op](k, op);
                    if (v == 0x7FFF) {
                        gAiCommandsLeft = 0;
                        break;
                    }
                    script->pc[script->slot] += v;
                } while (--gAiCommandsLeft != 0);
            }
        }
    moveYAll();
    gAiMayGoDown = 1;
}
