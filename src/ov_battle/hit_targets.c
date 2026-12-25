#include "battle.h"
#include "ov_battle/battle_parts.h"

/* Finding characters for scripts, and who is hit by the attack that runs. */

/* 1: a character still runs a script. */
s32 scriptsStillRun(void) {
    s32 i = 0;
    BattleChar *who;

    while ((who = lookupChar(i)) != 0) {
        if (who->actor && who->actor->args) {
            return 1;
        }
        i++;
    }
    return 0;
}

/* The place in the battle of a model: among all, ... */
BattleChar *findBattleChar(Actor *actor) {
    s32 i = 0;
    BattleChar *who;

    while ((who = lookupChar(i)) != 0) {
        i++;
        if (who->actor == actor) {
            return who;
        }
    }
    who = lookupCaster(-1);
    if (who && who->actor == actor) {
        return who;
    }
    return 0;
}

/* ... among the casters, ... */
BattleChar *findCaster(Actor *actor) {
    s32 i = 0;
    BattleChar *who;

    while ((who = lookupCaster(i)) != 0) {
        i++;
        if (who->actor == actor) {
            return who;
        }
    }
    who = lookupCaster(-1);
    if (who && who->actor == actor) {
        return who;
    }
    return 0;
}

/* ... among the targets, ... */
BattleChar *findTarget(Actor *actor) {
    s32 i = 0;
    BattleChar *who;

    while ((who = lookupTarget(i)) != 0) {
        if (who->actor == actor) {
            return who;
        }
        i++;
    }
    return 0;
}

/* ... and with one of these first. */
BattleChar *findBattleCharFirst(Actor *actor, s32 first) {
    BattleChar *who;

    switch (first) {
    case 0:
        if ((who = findCaster(actor)) != 0) {
            return who;
        }
        if ((who = findTarget(actor)) != 0) {
            return who;
        }
        who = findBattleChar(actor);
        break;
    case 1:
    case 2:
        if ((who = findTarget(actor)) != 0) {
            return who;
        }
        if ((who = findCaster(actor)) != 0) {
            return who;
        }
        who = findBattleChar(actor);
        break;
    }
    return who;
}

/* The targets of the last hits are kept, because the scripts may be behind: memory, ... */
void hitTargetsAlloc(void) {
    memNameNext("TARGET REF");
    gHitTargetCopies = memAlloc(4 * 9 * sizeof(BattleChar), 1, 4);
}

/* ... start, ... */
void hitTargetsStart(void) {
    gHitNow = 0;
    gHitNext = 0;
}

/* ... the scripts go on to the next hit, ... */
void hitTargetsNext(void) {
    gHitNow = (gHitNow + 1) & 3;
}

/* ... keep the targets of this one, ... */
void hitTargetsKeep(void) {
    s32 i = 0;
    BattleChar *who;

    while ((who = lookupTarget(i))) {
        gHitTargetCopies[gHitNext * 9 + i] = *who;
        gHitTargets[gHitNext * 9 + i] = who;
        i++;
    }
    gHitIsWorkedOut = 0;
    gHitTargetCounts[gHitNext] = i;
    gHitNext = (gHitNext + 1) & 3;
}

/* ... end. */
void hitTargetsFree(void) {
    if (gHitTargetCopies) {
        memFree(gHitTargetCopies);
        gHitTargetCopies = 0;
    }
}
