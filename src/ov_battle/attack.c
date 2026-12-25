#include "battle.h"
#include "ov_battle/battle_parts.h"

/* Reading and starting an attack, drawing the characters, and whose turn it is (names in the
 * comments are those in the error messages). */

#define openResource(p) { \
    fileOpen(p); \
    if (gDevMachine == 0 || gDevMemCallers != 0) { \
        fileUseAll(p); \
    } else { \
        s32 keep = gDevMachine; \
        gDevMachine = 0; \
        fileUseAll(p); \
        gDevMachine = keep; \
    } \
    fileDropAfterDraw(p); \
    fileMakeAll(p); \
}

/* Error messages (Shift-JIS) */
/* "GET_CASTER returned NULL." */
#define CASTER_IS_NULL "GET_CASTER\202\305NULL\202\252\225\324\202\263\202\352\202\334\202\265\202\275\201B\n"
/* "GET_ACTION returned a code that is not defined." */
#define BAD_ACTION "GET_ACTION\202\305\222\350\213`\202\263\202\352\202\304\202\310\202\242\203R\201[\203h\202\360\225\324\202\263\202\352\202\334\202\265\202\275\201B\n"
/* "The resources of the attack have not been freed yet.", "... are not loaded." */
#define STILL_LOADED "\202\334\202\276\201A\215U\214\202\227p\203\212\203\134\201[\203X\202\252\211\360\225\372\202\263\202\352\202\304\202\334\202\271\202\361\201B\n"
#define NOT_LOADED "\215U\214\202\227p\203\212\203\134\201[\203X\202\252\223\307\202\335\215\236\202\334\202\352\202\304\202\334\202\271\202\361\201B\n"
/* "There is no motion for the attack.", "... no sequence ..." */
#define NO_MOTION "\215U\214\202\227p\203\202\201[\203V\203\207\203\223\202\252\214\251\202\302\202\251\202\350\202\334\202\271\202\361\201B\n"
#define NO_SEQUENCE "\215U\214\202\227p\203V\201[\203P\203\223\203X\202\252\214\251\202\302\202\251\202\350\202\334\202\271\202\361\201B\n"

/* Load the files of an attack. */
void Kz_ActionRead(void) {
    s32 i = 0;
    BattleAction *action = getAction();
    BattleChar *who;
    s32 file, size;
    void *place;

    if (action != 0) {
        switch (action->kind) {
        case 1:
            fileSetDirectory(0xF);
            who = lookupCaster(0);
            if (who == 0) {
                errorPrint("Kz_ActionRead()\n  " CASTER_IS_NULL);
            }
            if (gAttackResources != 0) {
                errorPrint("Kz_ActionRead()\n  " STILL_LOADED);
            }
            i = 1;
            file = (who->model & 0x7FFF) + 2;
            gAttackFile = file;
            size = fileSize(file);
            fileNameOnPc(file);
            memNameNext("ATTACK RES");
            place = memAlloc(size, 1, 4);
            gAttackLoads[0].file = file;
            gAttackLoads[0].dst = place;
            gAttackResources = place;
            gAttackLoaded = 1;
            hitTargetsAlloc();
            hitTargetsStart();
            hitTargetsKeep();
            gOldTargetFunc = 0;
            break;
        case 0:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            break;
        default:
            errorPrint("Kz_ActionRead()\n  " BAD_ACTION);
            break;
        }
        gAttackLoads[i].file = 0;
        gAttackLoads[i].dst = 0;
        fileListLoad(gAttackLoads, 0);
    }
}

/* Let the casters begin script 2, ... */
void castersScript2(void) {
    s32 i = 0;
    BattleChar *who;

    while ((who = lookupCaster(i)) != 0) {
        scriptStart(who->actor, 2, i++);
        gAttackScripts = 1;
    }
    i = 0;
    while ((who = lookupChar(i)) != 0) {
        if (who->actor) {
            scriptRun(who->actor);
        }
        i++;
    }
}

/* ... and 3. */
void castersScript3(void) {
    s32 i = 0;
    BattleChar *who;

    while ((who = lookupCaster(i)) != 0) {
        scriptStart(who->actor, 3, i++);
        gAttackScripts = 2;
    }
    gCameraStartedLast = 0;
    gGenStartedLast = 0;
}

/* The number of the lowest bit that is set. */
s32 lowestBit(s32 x) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (x & 1) {
            return i;
        }
        x >>= 1;
    }
}

/* Make the files of an attack ready for use. */
void Kz_resourceOpenExec(Resource *res) {
    BattleChar *who;
    Resource *r;

    toolsFileLoaded(res, 0xF, (s16)gAttackFile);
    openResource(res);
    who = lookupCaster(0);
    if (who == 0) {
        errorPrint("Kz_resourceOpenExec()\n  " CASTER_IS_NULL);
    }
    if ((who->flags >> 11) & 1) {
        r = resourceFind(0x25, ((lowestBit(who->color) + '0') << 24) | 0x5F736D); /* "ms_0" and so on */
        if (r != 0) {
            gAttackPacked = unpackNew(resourceData(r), 1);
            openResource(gAttackPacked);
        } else {
            dbgPrintf("Kz_resourceOpenExec(): err000\n");
        }
    }
}

/* Let the caster attack, and the targets take it. */
void Kz_ActionStart(void) {
    BattleAction *action = getAction();
    BattleChar *caster;
    Resource *attackRes;
    Actor *actor;
    Resource *scriptRes;
    s32 digit, n, k;
    void *seq;
    u32 type1, type2, type3;
    s32 w;
    BattleChar *targetWho;

    if (action == 0)
        return;
    switch (action->kind) {
    case 0:
        break;
    case 1:
        caster = lookupCaster(0);
        if (caster == 0)
            errorPrint("Kz_ActionStart()\n  " CASTER_IS_NULL);
        actor = caster->actor;
        attackRes = gAttackResources;
        if (attackRes == 0)
            errorPrint("Kz_ActionStart()\n  " NOT_LOADED);
        if ((attackRes->flags & 0x3F) == 0) {
            Kz_resourceOpenExec(attackRes);
            scriptRes = fileFindResource(0x19, 0x307461, attackRes->flags & 0x3F); /* "at0" */
            if (scriptRes == 0)
                errorPrint("Kz_ActionStart()\n  " NO_MOTION);
            w = (s32)resourceData(scriptRes);
            actor->motions = (void *)w;
            actorSetMoreMotions(actor, (void *)w);
            /* names that end with s, m or l and the caster's digit: '_' in its place, the script asks for that */
            type1 = 's' << 8;
            type2 = 'm' << 8;
            type3 = 'l' << 8;
            scriptRes = 0;
            digit = caster->variant + '0';
            while ((scriptRes = fileFindNextResource(scriptRes, 0xA, 0, attackRes->flags & 0x3F)) != 0) {
                w = scriptRes->name;
                if ((w & 0xFF) == digit && ((w & 0xFF00) == type1 || (w & 0xFF00) == type2 || (w & 0xFF00) == type3)) {
                    k = scriptRes->name & ~0xFF;
                    resourceSetName(scriptRes, k | '_');
                }
            }
            /* the same for the other type, with the next lower digit if there is none */
            do {
                n = 0;
                scriptRes = 0;
                while ((scriptRes = fileFindNextResource(scriptRes, 0x16, 0, attackRes->flags & 0x3F)) != 0) {
                    w = scriptRes->name;
                    if ((w & 0xFF) == digit && ((w & 0xFF00) == type1 || (w & 0xFF00) == type2 || (w & 0xFF00) == type3)) {
                        k = scriptRes->name & ~0xFF;
                        resourceSetName(scriptRes, k | '_');
                        n++;
                    }
                }
                if (digit == '0')
                    break;
                digit--;
            } while (n == 0);
            trailsAlloc(1);
            trailsClear();
        }
        if (gOldTargetFunc) {
            gTargetFinder = gOldTargetFunc;
            gOldTargetFunc = 0;
        }
        scriptRes = fileFindResource(0x1A, 0x6B7461, attackRes->flags & 0x3F); /* "atk" */
        if (scriptRes == 0)
            errorPrint("Kz_ActionStart()\n  " NO_SEQUENCE);
        seq = resourceData(scriptRes);
        scriptSetMore(actor, seq);
        n = 0;
        while ((targetWho = lookupTarget(n)) != 0) {
            if (targetWho->actor)
                scriptSetMore(targetWho->actor, seq);
            n++;
        }
        hitTargetsKeep();
        if (gOldTargetFunc == 0)
            gOldTargetFunc = gTargetFinder;
        setTargetFinder(getHitTarget);
        w = caster->motion;
        scriptStart(caster->actor, w, 0);
        semaphoreUp();
        gAttackHand ^= 1;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        break;
    default:
        errorPrint("Kz_ActionStart()\n  " BAD_ACTION);
        break;
    }
}

/* Let the casters begin script 5. */
void castersScript5(void) {
    s32 i = 0;
    BattleChar *who;

    while ((who = lookupCaster(i)) != 0) {
        i++;
        scriptStart(who->actor, 5, 0);
    }
    i = 0;
    while ((who = lookupChar(i)) != 0) {
        if (who->actor) {
            scriptRun(who->actor);
        }
        i++;
    }
}

/* The attack is over: give back its memory. */
void attackFree(void) {
    s32 i = 0;
    BattleChar *who;

    while ((who = lookupCaster(i++))) {
        Actor *actor = who->actor;

        if (gAttackResources) {
            if (!gLoadCancelled && (gAttackResources->flags & 0x3F)) {
                fileClose(gAttackResources);
                actorClearMoreMotions(actor);
            }
            memFree(gAttackResources);
            gAttackResources = 0;
        }
    }
    gAttackLoaded = 0;
    if (gAttackPacked) {
        fileClose(gAttackPacked);
        memFree(gAttackPacked);
        gAttackPacked = 0;
    }
    trailsFree();
    hitTargetsFree();
    if (gOldTargetFunc) {
        gTargetFinder = gOldTargetFunc;
        gOldTargetFunc = 0;
    }
}

/* No hit of the attack has been worked out. */
void attackClear(void) {
    gHitIsWorkedOut = 0;
}

/* lookupTarget during an attack: the targets of the hit that the scripts are at. */
BattleChar *getHitTarget(s32 i) {
    s32 *count = gHitTargetCounts;
    s32 k = gHitNow;

    if (i < count[k]) {
        return &gHitTargetCopies[k * 9 + i];
    }
    return 0;
}

/* Draw a character in battle. */
void fighterDraw(Actor *actor, u32 *ot) {
    VECTOR v;
    SVECTOR rot;
    s32 i, n;
    u8 codes;

    if (!(actor->flags & 1)) {
        gVertsOut = gVertsDrawn = gVertBuffer;
        gDepthsOut = gDepthsDrawn = gDepthBuffer;
        actorGetPointPos(actor, 9, &v);
        rot.vx = v.vx;
        rot.vy = v.vy;
        rot.vz = v.vz;
        lightsApply(&rot, 0);
        if (actor->flags & 0x160) {
            actorSkin(actor, gVertsOut, gDepthsOut);
        } else {
            n = actorFileCountMeshes(actor->model);
            for (i = 0, codes = 0; i < n; i++) {
                codes |= actor->colors[i].cd;
            }
            if (codes & 0x60) {
                actorSkin(actor, gVertsOut, gDepthsOut);
            } else {
                actorTransformVerts(actor, &gVertsOut);
            }
        }
        actorGetBox(actor, &actor->min, &actor->max);
        gte_SetRotMatrix(gActorCamera);
        gte_SetTransMatrix(gActorCamera);
        fighterDrawParts(actor, ot);
        if (actor->flags & 0x200) {
            shadowDraw(actor, ot);
        }
    }
}

/* Draw the parts of its model. */
void fighterDrawParts(Actor *actor, u32 *ot) {
    CVECTOR color;
    s32 *list;
    s32 i, n, type, count;
    void *data;

    for (i = *actor->model->meshes - 1; i >= 0; i--) {
        actorMeshPrims(actor, i, &list);
        n = *list++;
        color = actor->colors[i];
        gModelColor.r = actor->color.r * color.r / 128;
        gModelColor.g = actor->color.g * color.g / 128;
        gModelColor.b = actor->color.b * color.b / 128;
        gModelColor.cd = (color.cd | actor->flags) & 2;
        if (actor->flags & 2) {
            gModelTPage = actor->tpage;
        } else {
            gModelTPage = (actor->tpage & 0xFF9F) | ((color.cd & 0xC) << 3);
        }
        if (!(color.cd & 1)) {
            do {
                type = *list++;
                data = (void *)*list++;
                count = type >> 16;
                type &= 0xFFFF;
                gModelColor.cd = (color.cd | actor->flags) & 2;
                switch (type) {
                case 0x24:
                    if ((actor->flags & 0x160) || (color.cd & 0x60)) {
                        gModelColor.cd = color.cd;
                        actorDrawFT3(actor, data, count, ot);
                    } else if (gPacket + count * sizeof(POLY_FT3) < gPacketEnd) {
                        if (color.cd & 0x10) {
                            fighterDrawFT3Far(actor, data, count, ot);
                        } else {
                            fighterDrawFT3(actor, data, count, ot);
                        }
                    }
                    break;
                case 0x2C:
                    if ((actor->flags & 0x160) || (color.cd & 0x60)) {
                        gModelColor.cd = color.cd;
                        actorDrawFT4(actor, data, count, ot);
                    } else if (gPacket + count * sizeof(POLY_FT4) < gPacketEnd) {
                        if (color.cd & 0x10) {
                            fighterDrawFT4Far(actor, data, count, ot);
                        } else {
                            fighterDrawFT4(actor, data, count, ot);
                        }
                    }
                    break;
                }
            } while (--n != 0);
        }
    }
}

INCLUDE_ASM("asm/ov_battle/nonmatchings/attack", fighterDrawFT3);

INCLUDE_ASM("asm/ov_battle/nonmatchings/attack", fighterDrawFT3Far);

INCLUDE_ASM("asm/ov_battle/nonmatchings/attack", fighterDrawFT4);

INCLUDE_ASM("asm/ov_battle/nonmatchings/attack", fighterDrawFT4Far);
/* 1: every fighter that takes part waits for its turn. */
s32 nobodyHasTurn(void) {
    s32 r = 1;
    s32 i;

    for (i = 0; i < 9; i++) {
        if (hasFighterBit(gTakingPart, i)) {
            u8 ask = 1;

            if (i < 3 && gBattleScripts->pipForm == 0) {
                u32 t = gFighters[i].s.status & STATUS_CONFUSED;

                ask = 0 < t;
            }
            if (ask && gFighters[i].s.wait == 0) {
                r = 0;
                break;
            }
        }
    }
    return r;
}

/* A fighter no longer defends. */
void defendEnd(s32 n, u8 moveCamera) {
    Fighter *all;
    Fighter *fighter;

    if (moveCamera)
        gBattle.cameraShot = 4;
    all = gFighters;
    fighter = &all[n];
    fighter->c.status &= 0x9FFFFFFF;
    fighter->s.status &= 0x9FFFFFFF;
    charBits(n).status &= 0x9FFFFFFF;
    scriptStart(fighter->s.actor, 1, 0);
    battleFrames(1);
    fighter->s.defends = 0;
}

/* Take the next command of the player and start it, if there is stamina for it. */
void partyOrderStart(void) {
    s16 cost;
    s32 kind, i;
    Fighter *fighter;
    s32 which;

    if (gBattle.running == 0 || filesLoading() != 0) {
        return;
    }
    fighter = gFighters;
    if (gBattle.ncommands < 0 || gBattle.idle == 0) {
        return;
    }
    if (gBattle.enemyFirst == 0) {
        gBattle.cameraShot = 5;
        listMemoryFree();
        kind = gCommands[0].kind & 0x7FFF;
        switch (kind) {
        case 0:
            gBattle.kind = 0;
            which = gBattle.which = gCommands[0].which;
            gAction.kind = 1;
            gAction.which = which;
            if (which == 2) {
                if (fighter[gBattle.fighter].items[0].weaponKind & 0x80) {
                    targetChooseFirst(0x90, 1, fighter[gBattle.fighter].lastTarget, 0);
                    actionSetFighters(fighterBit(gBattle.fighter), gBattle.targetBits);
                }
            } else {
                actionClear();
                targetChooseFirst(0x80, 1, fighter[gBattle.fighter].lastTarget, 0);
                actionSetFighters(fighterBit(gBattle.fighter), fighterBit(gBattle.target));
            }
            gBattle.effect = gFighters[gBattle.fighter].items[0].techEffect;
            cost = (gCommands[0].which + 1) * 10;
            if (gBattle.messageTime != 0) {
                gBattle.messageTime = 0;
            }
            break;
        case 1:
            if (gBattle.target >= 3) {
                fighter[gBattle.fighter].lastTarget = gBattle.target;
            }
            if (gBattle.fieldStep == gBattle.fieldSteps) {
                fieldColorsReset();
            }
            gBattle.kind = kind;
            gAction.kind = 2;
            gBattleChars[gBattle.fighter].motion = 5;
            gBattle.which = 0;
            gBattle.effect = gBattle.element = gCommands[0].which;
            if (gBattle.element != 0xEE) {
                gAction.which = 0;
            }
            elementNameToVram(1);
            elementNameToVram(1);
            gListNameWanted = kind;
            listNameCopy(gListChosen);
            elementNameToVram(1);
            cost = 0;
            gListNameWanted = kind;
            listNameCopy(gListChosen);
            gUsedElementShown = kind;
            fighterTurnTo(gBattle.fighter, gBattle.targets[0]);
            break;
        }
        if (gFighters[gBattle.fighter].s.stamina - cost >= 0) {
            gBattle.idle = 0;
            if (gFighters[gBattle.fighter].s.defends != 0) {
                defendEnd(gBattle.fighter, 0);
            }
            doAction();
            charBits(gBattle.fighter).middleView = gMiddleView;
            gBattleScripts->vars[0x2E] = 1;
            actionStart();
            gBattleScripts->vars[0x28] = gBattle.fighter;
            gBattleScripts->vars[0x10] = gBattleScripts->vars[gBattle.fighter * 3 + 0x13] = gCommands[0].kind & 0x7FFF;
            gBattleScripts->vars[0x11] = gBattleScripts->vars[gBattle.fighter * 3 + 0x14] = gCommands[0].which;
            gBattleScripts->vars[0x12] = gBattleScripts->vars[gBattle.fighter * 3 + 0x15] = gBattle.targetBits;
            if (gCommands[0].kind & 0x7FFF) {
                gBattleScripts->vars[0x2C] = gHit.element->target & 0x10;
            } else {
                gBattleScripts->vars[0x2C] = 0;
            }
            menuBestAttack();
        }
    }
    if (gBattle.ncommands >= 0) {
        gBattle.ncommands--;
        for (i = 0; i < 0xF; i++) {
            gCommands[i].kind = gCommands[i + 1].kind;
            gCommands[i].which = gCommands[i + 1].which;
        }
    }
}

/* Go on with the orders, one step a frame. */
void ordersStep(void) {
    u8 noneStarted = 1;
    u8 end = 0;
    s32 i, j, v;

    if (gBattle.running == 0 || gAttackScripts != 0) {
        return;
    }
    if (gOrderStep3 != 0) {
        cameraScriptStop();
        gOrderStep3 = 0;
        return;
    }
    if (filesLoading() != 0) {
        return;
    }
    for (i = 0; i < 9; i++) {
        v = gBattleScripts->norders[i];
        if (v >= 0) {
            gBattle.scriptTurn = i;
            if (gBattle.idle == 0) {
                return;
            }
            if (gBattle.fieldStep != 0 && gBattle.fieldStep != gBattle.fieldSteps) {
                return;
            }
            fieldColorsReset();
            gBattle.cameraShot = 5;
            turnBegin(0);
            actionSetFighters(fighterBit(i), gBattleScripts->orders[i][0].targets);
            listMemoryFree();
            switch (gBattleScripts->orders[i][0].stage) {
            case 2:
            case 3:
                if (gFighters[i].s.defends != 0) {
                    defendEnd(i, 1);
                }
                gBattleScripts->orderStep = 2;
                gBattleChars[i].motion = gBattleScripts->orders[i][0].motion;
                gAction.kind = 1;
                cameraScriptStop();
                fighterTurnTo(i, gBattle.targets[0]);
                fighterTurnTo(gBattle.targets[0], i);
                cameraScriptStartByName((randomRange(gMiddleView * 2, gMiddleView * 2 | 1) << 24) + 0x30727061); /* "apr0" to "apr3" */
                Kz_ActionRead();
                if (gBattleScripts->orders[i][0].stage == 2) {
                    castersScript2();
                }
                gBattle.orderRuns = 1;
                gOrderStep3 = 1;
                gBattleScripts->orders[i][0].stage = 1;
                noneStarted = 0;
                if (gBattle.messageTime != 0) {
                    gBattle.messageTime = 0;
                }
                break;
            case 1:
                gBattleScripts->orders[i][0].stage = 0;
                break;
            }
            if (!noneStarted) {
                return;
            }
            if (gOrderStep2 == 0) {
                gBattle.isTech = 0;
                gBattle.flags = 0;
                gOrderStep4 = 0;
                switch (gBattleScripts->orders[i][0].kind) {
                case 0:
                    gBattle.kind = 0;
                    gBattle.which = gBattleScripts->orders[i][0].which;
                    gAction.which = gBattle.which;
                    gBattleChars[i].effect = 0;
                    gBattle.effect = gFighters[i].items[0].techEffect;
                    gBattleScripts->vars[0x10] = 0;
                    gBattleScripts->vars[0x11] = gBattle.which;
                    gOrderStep2 = 2;
                    break;
                case 1:
                case 2:
                case 3:
                case 6: {
                    Element *element;

                    fighterTurnTo(i, gBattle.targets[0]);
                    fighterTurnTo(gBattle.targets[0], i);
                    gBattle.kind = 1;
                    gAction.kind = 2;
                    gBattle.which = 0;
                    gAction.which = 0;
                    gBattleChars[i].motion = 5;
                    gBattle.effect = gBattle.element = gBattleScripts->orders[i][0].which;
                    gBattleScripts->orderStep = 1;
                    gOrderStep1 = 1;
                    element = &gBattleElements[gBattle.element];
                    if (gBattle.element == 0x150) {
                        element->color = (element->color & 3) | (gFighters[i].c.element & 0xFC); /* the color of its user */
                    }
                    gBattle.color = element->color >> 2;
                    gBattle.flags = element->flags;
                    if (element->effect == 5) {
                        gBattle.isTech = 1;
                    } else {
                        gBattle.isTech = 0;
                    }
                    elementNameToVram(0);
                    gOrderStep2 = 1;
                    if (gBattleScripts->orders[i][0].kind == 3) {
                        gOrderStep4 = 1;
                    }
                    gBattleScripts->vars[0x10] = 1;
                    gBattleScripts->vars[0x11] = gBattle.element;
                    break;
                }
                case 4:
                case 5:
                    break;
                }
                return;
            } else if (gOrderStep2 == 1) {
                if (!(gBattle.flags & 0x80)) {
                    gListNameWanted = 1;
                    elementNameToVram(0);
                    listNameCopy(0);
                    gUsedElementShown = 1;
                }
                gOrderStep2 = 2;
                return;
            } else {
                u8 carryOut = 1;

                if (gOrderStep4 == 0) {
                    if (gBattleScripts->orderDropped != 0 || (gBattle.targets[0] == i && gBattleScripts->orders[i][0].kind == 0)) {
                        carryOut = 0;
                    }
                }
                if (carryOut) {
                    gBattle.idle = 0;
                    for (j = 0; gBattle.targets[j] != 0xFF; j++) {
                        s32 n = gBattle.broken - 1;

                        if (gBattle.targets[j] == n || gFighters[n].s.stamina == 0) {
                            gBattle.broken = 0;
                            gBattle.comboBonus[0] = 0;
                            comboChances(1);
                        }
                    }
                    if (gFighters[i].s.defends != 0) {
                        defendEnd(i, 1);
                    }
                    doAction();
                    charBits(i).middleView = gMiddleView;
                    gBattleScripts->vars[0x2E] = 1;
                    actionStart();
                    if (gBattle.fieldWait != 2) {
                        if ((gBattle.flags & 0x80) || gBattle.isTech != 0) {
                            gBattle.fieldWait = 1;
                        }
                    } else {
                        gBattle.fieldWait = 0;
                    }
                }
                if (--gBattleScripts->norders[i] < 0) {
                    gBattleScripts->norders[i]--;
                }
                for (j = 0; j < 3; j++) {
                    memmove(&gBattleScripts->orders[i][j], &gBattleScripts->orders[i][j + 1], 8);
                }
                gOrderStep2 = 0;
                return;
            }
        } else if (v == -2) {
            s32 n;
            u8 isFree;

            if (gBattle.idle == 0) {
                return;
            }
            gBattleScripts->orderDropped = 0;
            n = gBattleScripts->orderStep;
            switch (n) {
            case 2:
                menuWaitForAction(0, 1);
                gBattle.orderRuns = 0;
                gBattleScripts->orderStep = 1;
                break;
            case 1:
                gBattleScripts->orderStep = 0;
                gBattleScripts->norders[i] = -1;
                gFighters[i].s.wait = gFighters[i].c.turnTime + randomRange(0, gFighters[i].c.turnTime >> 2);
                end = 1;
                isFree = nobodyHasTurn();
                if (isFree) {
                    gBattle.cameraShot = 0;
                    gBattle.enemyFirst = 0;
                    gBattle.partyStopped = 0;
                } else {
                    gBattle.enemyFirst = n;
                }
                break;
            case 0:
                end = 1;
                break;
            }
            *(u16 *)&gFighters[i].s.actor->rot.vy = gFighters[i].s.homeAngle << 6;
            gUsedElementShown = 0;
            gBattleScripts->orderDropped = 0;
            if (end) {
                gBattleScripts->norders[i] = -1;
                gFighters[i].s.wait = gFighters[i].c.turnTime + randomRange(0, gFighters[i].c.turnTime >> 2);
            }
            return;
        }
    }
}

/* FAKE: alignment word after the jump table */
const s32 jtbl_800A3B40_pad = 0;

/* Let the time pass until the next enemy has its turn; the party gets stamina for it. */
void timePass(void) {
    s32 shortest;
    s32 i;

    shortest = 0xFF;
    for (i = 3; i < 9; i++) {
        if (hasFighterBit(gTakingPart, i)) {
            if (gFighters[i].s.wait != 0 && shortest >= gFighters[i].s.wait && gFighters[i].s.hidden == 0) {
                shortest = (u8)gFighters[i].s.wait;
            }
        }
    }
    for (i = 0; i < 9; i++) {
        if (hasFighterBit(gTakingPart, i)) {
            gFighters[i].s.wait -= (u8)shortest;
            if (gFighters[i].s.wait < 0) {
                gFighters[i].s.wait = 0;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (fighterIsAlive(i)) {
            gFighters[i].s.stamina += shortest * (gFighters[i].c.staminaRecovery + gFighterBonuses[i].staminaRecovery);
            if (gFighters[i].s.stamina > 70) {
                gFighters[i].s.stamina = 70;
            }
        }
    }
}

/* Do so when nobody in the party has stamina for even a weak attack. */
void timePassIfTired(void) {
    u8 none = 1;

    if (gBattle.idle) {
        s32 i;

        for (i = 0; i < 3; i++) {
            if (fighterIsAlive(i) && !(gFighters[i].s.status & 0x20304000) && gFighters[i].s.stamina >= 10) {
                none = 0;
                break;
            }
        }
        if (none)
            timePass();
    }
}

/* The commands of the player, the orders of all, and the time. */
void ordersRun(void) {
    partyOrderStart();
    ordersStep();
    timePassIfTired();
}
