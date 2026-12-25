#include "battle.h"
#include "battle_effect.h"

/* What happens before and after an action. */

/* The decoration of the background off: all generators "bti0" stop (command EFC_BG_DECORE_OFF). */
void bgDecoreOff(void) {
    Resource *res;

    genOffByName(0x30697462);
    res = 0;
    while ((res = resourceFindNext(res, 10, 0x30697462)) != 0) {
        ParticleGen *gen = resourceData(res);

        if (!(gen->flags & 1)) {
            genSetOff(gen, 1);
        }
    }
    gTimeShifterNow = 1;
    gBgDecoreOn = 0;
}

/* ... on: they go on (EFC_BG_DECORE_ON). */
void bgDecoreOn(void) {
    Resource *res;

    genOnByName(0x30697462);
    res = 0;
    while ((res = resourceFindNext(res, 10, 0x30697462)) != 0) {
        ParticleGen *gen = resourceData(res);

        if (gen->flags & 1) {
            genSetOff(gen, 0);
        }
    }
    gTimeShifterNow = 0;
}

/* There is never another one in the list of all. */
s32 otherBattleChar(void) {
    return 0;
}

/* The target that is no character, or 0. */
BattleChar *otherTarget(void) {
    if (gOtherTarget.actor == 0) {
        return 0;
    }
    return &gOtherTarget;
}

/* The caster that is no character, or 0. */
BattleChar *otherCaster(void) {
    if (gOtherCaster.actor == 0) {
        return 0;
    }
    return &gOtherCaster;
}

/* Set that target; enemy: it stands on that side. */
void otherTargetSet(Actor *actor, s32 enemy) {
    BattleChar *who = &gOtherTarget;

    memClear(who, sizeof(BattleChar));
    gOtherTarget.actor = actor;
    if (enemy) {
        who->flags |= 0x80;
    } else {
        who->flags &= ~0x80;
    }
}

/* Set that caster. */
void otherCasterSet(Actor *actor, s32 enemy) {
    BattleChar *who = &gOtherCaster;

    memClear(who, sizeof(BattleChar));
    gOtherCaster.actor = actor;
    if (enemy) {
        who->flags |= 0x80;
    } else {
        who->flags &= ~0x80;
    }
}

/* Point the camera from a to b, but not from too close; speed 0: at once. */
void cameraLookFromTo(BattleChar *a, BattleChar *b, s32 speed) {
    SVECTOR p;
    SVECTOR q;
    MATRIX m;
    VECTOR d;
    VECTOR e;
    Actor *o = a->actor;
    Actor *t = b->actor;
    s32 r;

    gCameraRoll = 0;
    actorAttachPoint(t, 3, &q, &m);
    if (t == o) {
        actorAttachPoint(o, 2, &p, &m);
        p.vz += (rcos(o->rot.vy + 0x800) * 0x900) / 4096;
        p.vx += (rsin(o->rot.vy + 0x800) * 0x900) / 4096;
    } else {
        actorAttachPoint(o, 2, &p, &m);
    }
    d.vx = q.vx - p.vx;
    d.vy = q.vy - p.vy;
    d.vz = q.vz - p.vz;
    Square0(&d, &e);
    if (SquareRoot0(e.vx + e.vy + e.vz) < 0xA00) {
        r = ratan2(p.vz - q.vz, p.vx - q.vx);
        p.vx = q.vx + rcos(r) * 0x900 / 4096;
        p.vz = q.vz + rsin(r) * 0x900 / 4096;
    }
    if (speed != 0) {
        cameraMoveTo(&p, &q, 0x200, speed);
    } else {
        gCameraLookAt.vx = q.vx;
        gCameraLookAt.vy = q.vy;
        gCameraLookAt.vz = q.vz;
        gCameraPos.vx = p.vx;
        gCameraPos.vy = p.vy;
        gCameraPos.vz = p.vz;
        cameraLook();
    }
}

/* Wait for the TV, so that a frame takes as long as the scene asks for. */
void battleVSync(void) {
    s32 m;

    if (gFrameVblanks == 0 || (m = gFrameVblanksLeft) == 1) {
        m = 0;
    }
    VSync(m);
}

/* Free the effect with which the battle starts. */
void battleOpeningFree(void) {
    if (gOpeningFile) {
        fileClose(gOpeningFile);
        gOpeningFile = 0;
    }
}

/* Turn everyone to the other side: targets to the middle of the casters and the other way round. */
void fightersFaceEachOther(void) {
    MATRIX m4, m3;
    SVECTOR a, b;
    BattleChar *who;
    Actor *actor;
    s32 i;

    charPlace(&m3, 3, 0);
    charPlace(&m4, 4, 0);
    a.vx = m3.t[0];
    a.vy = m3.t[1];
    a.vz = m3.t[2];
    b.vx = m4.t[0];
    b.vy = m4.t[1];
    b.vz = m4.t[2];
    for (i = 0;; i++) {
        who = lookupTarget(i);
        if (who == 0) {
            break;
        }
        actor = who->actor;
        if (a.vz == actor->pos.vz >> 12 && a.vx == actor->pos.vx >> 12) {
            actor->rot.vy = -ratan2(-a.vz, -a.vx) - 0x400;
        } else {
            actor->rot.vy = -ratan2(a.vz - (actor->pos.vz >> 12), a.vx - (actor->pos.vx >> 12)) - 0x400;
        }
    }
    for (i = 0;; i++) {
        who = lookupCaster(i);
        if (who == 0) {
            break;
        }
        actor = who->actor;
        if (b.vz == actor->pos.vz >> 12 && b.vx == actor->pos.vx >> 12) {
            actor->rot.vy = -ratan2(-b.vz, -b.vx) - 0x400;
        } else {
            actor->rot.vy = -ratan2(b.vz - (actor->pos.vz >> 12), b.vx - (actor->pos.vx >> 12)) - 0x400;
        }
    }
}

/* Before an action with an effect: keep each character's flags, start to load what the caster needs. */
void actionPrepare(void) {
    BattleChar *p, *o;
    Actor *actor;
    s32 i;
    Resource *res;

    p = lookupCaster(0);
    if (getAction() != 0 && getAction()->kind == 2 && p != 0 && p->effect != 0) {
        for (i = 0; (o = lookupChar(i)) != 0; i++) {
            actor = o->actor;
            if (actor->flags & 1) {
                o->flags |= 0x100;
            } else {
                o->flags &= ~0x100;
            }
            if (actor->flags & 0x200) {
                o->flags |= 0x1000000;
            } else {
                o->flags &= ~0x1000000;
            }
        }
        timelineEnd(0);
        cameraScriptEndByName(0);
        if (gBgDecoreOn == 0) {
            songFade(0, 0x6D, 0xE6);
        }
        if (p->color != 0x3F && p->color != 0) {
            res = resourceFind(0x25, (gActionBit << 24) + 0x30306863); /* "ch00", "ch01" ... */
            if (res != 0) {
                gEffectModel = unpackNew(resourceData(res), 1);
                if (p->model > 0x40) {
                    soundPlayByName(0x6E69736D, 0x100, 0x80, 0x7F); /* "msin" */
                } else {
                    soundPlayByName(0x676E6973, 0x100, 0x80, 0x7F); /* "sing" */
                }
            }
        }
        semaphoreUp();
        gOldMostVerts = gMostVerts;
    }
}

/* The second half: give the loaded models to the casters, turn everyone, load the effect program. */
void actionLoadEffect(void) {
    s32 name;
    Resource *h;
    Resource *e;
    s32 i;
    u8 c;

    if (gEffectModel != 0) {
        name = 0x30306863;
        name += gActionBit << 24;
        fileOpen(gEffectModel);
        i = 1;
        fileUseAll(gEffectModel);
        timelineStartByName(name);
        fightersFaceEachOther();
        h = resourceFind(0x10, name);
        while (lookupCaster(i) != 0) {
            e = timelineCopy(h, 1);
            timelineSetTargets(resourceData(e), i, 0);
            timelineStart2(resourceData(e), e->name);
            i++;
        }
        c = lookupCaster(0)->color;
        if (c != 0x3F && c != 0) {
            castersScript5();
        }
    }
    if (getAction() != 0 && getAction()->kind == 2) {
        effectLoad(lookupCaster(0)->effect - 1);
        if (gEffectModel == 0) {
            effectStartWhenLoaded();
        }
    }
}

/* Both halves, each on a stack that is big enough. */
void actionBegin(void) {
    BattleChar *who = lookupCaster(0);
    s32 bit;

    register s32 sp asm("$29");
    gActionBit = 0;
    bit = 1;
    do {
        if (who->color & bit) {
            goto found; /* FAKE: a break here would rotate the loop */
        }
        bit <<= 1;
    } while (++gActionBit < 5);
found:
    if (sp < 0) { /* not in the scratchpad yet */
        SetStack(0x1F800380);
        actionPrepare();
        ResetStack();
    } else {
        actionPrepare();
    }
    if (gBigStackUses == 0) {
        SetStack(gBigStackTop);
    }
    gBigStackUses++;
    actionLoadEffect();
    if (--gBigStackUses == 0) {
        ResetStack();
    }
    if (gBigStackUses < 0) {
        gBigStackUses = 0;
    }
    charsSetFog(0);
}

/* After an action: put back what actionPrepare has kept. */
void actionRestore(void) {
    s32 i;
    BattleChar *who;
    Actor *actor;
    Model *model;

    if (gDevMachine == 0 || gDevKeepsEffect == 0) {
        effectEnd();
    }
    who = lookupCaster(0);
    if (getAction() != 0 && getAction()->kind == 2) {
        gGroundDepthNext = 100;
        gMostVerts = gOldMostVerts;
        if (gBgDecoreOn == 0) {
            songFade(0, 0x60, 0x7F);
        }
        if (who != 0) {
            scriptStart(who->actor, 0xB, 0);
        }
    }
    i = 0;
    if (getAction()->kind == 2) {
        while ((who = lookupChar(i)) != 0) {
            actor = who->actor;
            if (((u8 *)&who->flags)[3] & 1) { /* 0x1000000 */
                actor->flags |= 0x200;
            } else {
                actor->flags &= ~0x200;
            }
            if (actor->other != 0) {
                actorFreeShadowCopy(actor);
            }
            if (!(who->flags & 1)) {
                scriptStart(actor, 1, 0);
            }
            model = actor->held[0].model;
            if (model != 0) {
                model->depth = 0;
            }
            model = actor->held[1].model;
            if (model != 0) {
                model->depth = 0;
            }
            i++;
        }
    }
}

/* Run actionRestore on its own stack; nested calls keep the current one. */
void actionEnd(void) {
    if (gBigStackUses == 0) {
        SetStack(gBigStackTop);
    }
    gBigStackUses++;
    actionRestore();
    gBigStackUses--;
    if (gBigStackUses == 0) {
        ResetStack();
    }
    if (gBigStackUses < 0) {
        gBigStackUses = 0;
    }
}
