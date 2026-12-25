#include "battle.h"
#include "battle_effect.h"

/* The numbers over the characters. */

/* Take a number out of the list and end its task. */
void numberRemove(ShownValue *n) {
    ShownValue *p = gNumbers;
    ShownValue *prev = 0; /* BUG: never set, so taking out one drops all in front of it, too */

    while (p) {
        if (p == n) {
            if (prev) {
                prev->next = n->next;
            } else {
                gNumbers = n->next;
            }
        }
        p = p->next;
    }
    taskFree(n);
}

/* Task: keep the place of a number for a while. */
void numberTask(ShownValue *p) {
    p->time -= gFrames;
    if (p->time < 0) {
        numberRemove(p);
    }
}

/* Find a place on the screen for a number of len digits over a character: o is the offset, the return value how long
 * to wait, longer for each number that is in the way. */
s32 numberFindPlace(BattleChar *who, DVECTOR *o, s32 len) {
    SVECTOR v[3];
    VECTOR w;
    MATRIX m;
    RECT r;
    ShownValue *p, *q;
    s16 h;
    s32 wait = 0, unused;

    actorAttachPoint(who->actor, 0xB, v, &m);
    ApplyMatrix(gCameraMatrix, v, &w);
    w.vx += gCameraMatrix->t[0];
    w.vy += gCameraMatrix->t[1];
    w.vz += gCameraMatrix->t[2];
    h = gCameraLens;
    if (__builtin_abs(w.vz) < h >> 2) {
        w.vz = h >> 2;
    }
    v[0].vx = w.vx * h / __builtin_abs(w.vz);
    v[0].vy = w.vy * h / __builtin_abs(w.vz);
    if (v[0].vx > 0x82) {
        v[0].vx = 0x82;
    }
    if (v[0].vx < -0x82) {
        v[0].vx = -0x82;
    }
    if (v[0].vy > 0x28) {
        v[0].vy = 0x28;
    }
    if (v[0].vy < -0x5A) {
        v[0].vy = -0x5A;
    }
    o->vx = v[0].vx << gGteShift;
    o->vy = v[0].vy << gGteShift;
    r.w = len * 11;
    r.h = 12;
    r.x = v[0].vx - r.w;
    r.y = v[0].vy;
    for (p = gNumbers; p != 0; p = p->next) {
        if (r.x < p->r.x + p->r.w && p->r.x < r.x + r.w && r.y < p->r.y + p->r.h && p->r.y < r.y + r.h) {
            wait += 0x10;
        }
    }
    q = taskAllocMust(sizeof(ShownValue), numberTask);
    q->next = gNumbers;
    q->time = 0x40;
    q->r = r;
    gNumbers = q;
    return wait;
}

/* Show the number of a character: HP lost or won, or that it was missed. */
void numberShow(BattleChar *who) {
    u8 digits[8];
    DVECTOR v;
    s32 wait = 0;
    Resource *res;
    s32 life, i, x;
    s32 n;
    ParticleGen *gen;
    s16 *code;
    Particle *particle;

    switch (who->hitKind) {
    case 3:
        res = fileFindResource(10, 0x76696167, gFontFile->flags & 0x3F); /* "gaiv" */
        break;
    case 1:
        res = fileFindResource(10, 0x76727567, gFontFile->flags & 0x3F); /* "gurv" */
        break;
    default:
        res = fileFindResource(10, 0x766D6164, gFontFile->flags & 0x3F); /* "damv" */
        break;
    }
    gen = resourceData(res);
    code = particleFindCommand(gen->script, PTC_LIFE);
    n = (u16)who->damage;
    life = code[1];
    v.vx = 0;
    v.vy = 0;
    if (who->hitKind == 2) {
        particle = particleMakeAll(gen);
        if (particle != 0) {
            taskSetFunc(particle, digitFirstPart);
            particle->number = 0xB; /* the picture behind the ten digits */
            if (gNumbersStay != 0) {
                wait = numberFindPlace(who, &v, 3);
            }
            particle->x += v.vx << 16;
            particle->y += v.vy << 16;
            particle->ground = wait;
        }
    } else if (n != 0xFFFF) {
        numberToText(n, digits, 4, 0, 0);
        if (gNumbersStay != 0) {
            wait = numberFindPlace(who, &v, digits[0]);
        }
        x = -(digits[0] * 0xC0);
        i = digits[0];
        for (; i != 0; i--) {
            n = digits[i];
            particle = particleMakeAll(gen);
            if (particle == 0) {
                break;
            }
            particle->number = n + 1;
            particle->x -= x << 16;
            taskSetFunc(particle, digitFirstPart);
            particle->x += v.vx << 16;
            particle->y += v.vy << 16;
            particle->ground = i * 4 + wait;
            x += 0x180;
        }
        code[1] = life; /* nothing has changed it */
    }
}

/* A number over a target. With several targets the numbers stay on the screen and apart. */
void numberShowTarget(BattleChar *who) {
    if (lookupTarget(1)) {
        gNumbersStay = 1;
    } else {
        gNumbersStay = 0;
    }
    numberShow(who);
}

/* A number over the caster. */
void numberShowCaster(BattleChar *who) {
    gNumbersStay = 1;
    numberShow(who);
}

/* Particle: the second part of a digit; at its end the third one ("dam2") takes over. */
void digitSecondPart(Particle *a) {
    if ((u8)particleIsLastFrame(a)) {
        Particle *p = particleMakeAll(resourceData(fileFindResource(10, 0x326D6164, gFontFile->flags & 0x3F)));

        if (p) {
            p->x = 0;
            p->y = 0;
            p->z = 0;
            p->scaleX = 0x1000;
            p->scaleY = 0x1000;
            p->scaleZ = 0x1000;
            p->x = a->x;
            p->y = a->y;
            p->z = a->z;
            p->res = a->res;
            p->number = a->number;
            p->fineColor = a->fineColor;
            taskDraw(p);
        }
    }
    particleTask(a);
}

/* Particle: wait, then the first part of a digit; at its end the second one ("dam1") takes over. */
void digitFirstPart(Particle *a) {
    s16 wait = a->ground;    /* it does not bounce, so the field is free */

    if (wait > 0) {
        wait -= gFrames;
        if (wait < 0) {
            wait = 0;
        }
        a->ground = wait;
        return;
    }
    if ((u8)particleIsLastFrame(a)) {
        Particle *p = particleMakeAll(resourceData(fileFindResource(10, 0x316D6164, gFontFile->flags & 0x3F)));

        if (p) {
            p->x = a->x;
            p->y = a->y;
            p->z = 0;
            p->scaleX = 0x1000;
            p->scaleY = 0x1000;
            p->scaleZ = 0x1000;
            p->res = a->res;
            p->number = a->number;
            p->fineColor = a->fineColor;
            taskSetFunc(p, digitSecondPart);
            taskDraw(p);
        }
    }
    particleTask(a);
}
