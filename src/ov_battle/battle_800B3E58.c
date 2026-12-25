#include "battle.h"

/* Trails behind weapons, reading and starting an attack, drawing the characters (names in the
 * comments are those in the error messages), then the rules of the battle. */

typedef struct { ACTOR_TASK; RECT r[2]; DVECTOR to; u16 time[2]; s16 total, left, which; } SwapTask;
/* Where the two marks of a trail were in one frame. */
typedef struct TrailPoint { ACTOR_TASK; SVECTOR a, b; s32 list; struct TrailPoint *before; } TrailPoint;
typedef struct { ACTOR_TASK; s16 mark0, mark1; s32 list; TrailPoint *last; } TrailTask;

#define getMark(a, n, v, k) ((void (*)(Actor *, s32, SVECTOR **, void *))actorGetPoint)(a, n, v, k)

/* x = time n in the motion of a, which starts again or stands still at the end. */
#define wrapTime(x, n, a) { \
    x = n; \
    if (a->loop != 0) { \
        if (n < 0) { \
            x = a->length + n; \
        } else if (n >= a->length) { \
            x = n - a->length; \
        } \
    } else { \
        if (n < 0) { \
            x = 0; \
        } else if (n >= a->length - 0x100) { \
            x = a->length - 0x100; \
        } \
    } \
}
/* The triangle that was just projected, half transparent. */
#define trailTriangle(ca, cb, cc, abr) { \
    p = (POLY_G3 *)gPacket; \
    gPacket = (u8 *)(p + 1); \
    gte_stsxy3(&p->x0, &p->x1, &p->x2); \
    *(s32 *)&p->r0 = ca | 0x32000000; \
    *(s32 *)&p->r1 = cb; \
    *(s32 *)&p->r2 = cc; \
    gte_AddPrim(gOt + otz, p, 0x0600); \
    d = (DR_TPAGE *)gPacket; \
    gPacket = (u8 *)(d + 1); \
    setDrawTPage(d, 0, 1, (abr) << 5); \
    addPrim(gOt + otz, d); \
}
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

void trailTask(TrailTask *t);
void trailPointTask(TrailPoint *o);
s32 trailAddPoints(TrailTask *t, s16 time, s16 frames);

/* the first 0xB0 bytes of a Character */
typedef struct { u8 b[0xB0]; } MonsterData;
typedef struct { u8 pad0[0x1C]; u8 color4Low, color4High; } TextureFile;
typedef struct { BattleChar *c; s32 angle; } CharAngle;
extern struct { u8 v; } gStatusRefresh; /* FAKE: as a struct the store stays in another order */

/* of the later pieces */
extern TextArchive gTextArchive;

/* Swap two pictures in video memory in turn. */
void swapPicturesTask(SwapTask *t) {
    SwapTask *q = t;
    DR_MOVE *p;

    t->left -= gFrames;
    if (t->left <= 0) {
        p = (DR_MOVE *)gPacket;
        t->which ^= 1;
        t->left = t->time[t->which];
        if ((u8 *)(p + 1) < gPacketEnd) {
            gPacket = (u8 *)(p + 1);
            SetDrawMove(p, &t->r[t->which], t->to.vx, t->to.vy);
            addPrim(&gOt[10], p);
        }
    }
    q->total -= gFrames;
    if (q->total <= 0) {
        actorTaskEnd(t);
    }
}

/* Start it: arg[1] frames for the first, arg[2] for the second, arg[3] in all. */
s32 scriptSwapPictures(Actor *a) {
    s16 *arg = a->args;
    SwapTask *t = actorTaskStart(a, swapPicturesTask);

    t->actor = a;
    t->r[0] = gPictureFrom1;
    t->r[1] = gPictureFrom2;
    t->to.vx = gPictureTo.vx;
    t->to.vy = gPictureTo.vy;
    t->time[0] = arg[1];
    t->time[1] = arg[2];
    t->total = arg[3];
    t->left = 0;
    t->which = 1;
    return 4;
}

/* Memory for the trails. */
void trailsAlloc(s32 top) {
    TrailNode *p;

    memNameNext("AFIMG BUF");
    p = memAlloc(400 * sizeof(TrailNode), top, 4);
    gTrailNodes = p;
}

/* Give back the nodes of all casters, then the memory. */
void trailsFree(void) {
    s32 i;
    BattleChar *c;

    if (gTrailNodes) {
        i = 0;
        while ((c = lookupCaster(i++))) {
            Actor *a = c->actor;
            s32 k;

            if (!a)
                continue;
            for (k = 0; k < 8; k++) {
                TrailNode *n = a->trails[k].next;

                while (n != (TrailNode *)&a->trails[k]) {
                    TrailNode *next = n->next;

                    trailNodeFree(n);
                    n = next;
                }
            }
        }
        memFree(gTrailNodes);
        gTrailNodes = 0;
    }
}

/* Put all nodes into the free list. */
void trailsClear(void) {
    s32 unused[12]; /* only the size of the stack frame shows it */
    s32 i = 0;
    TrailNode *p = gTrailNodes;

    gFreeTrailNodes.next = (TrailNode *)&gFreeTrailNodes;
    gFreeTrailNodes.prev = (TrailNode *)&gFreeTrailNodes;
    gFreeTrailNodes.draw = 0;
    for (; i < 400; i++) {
        listInsert(gFreeTrailNodes.prev, p);
        p->draw = 0;
        p++;
    }
}

/* "Kz_afImgProcCreate()\n  There is no free memory." The stray T after the end is in the original data. */
const char gTrailErrorText[52] = "Kz_afImgProcCreate()\n  \213\363\202\242\202\304\202\351\203\201\203\202\203\212\202\252\202\310\202\242\202\305\202\267\201B\n\0T";

/* Put a free node at the end of list i. */
TrailNode *Kz_afImgProcCreate(Actor *a, s32 i, void *draw) {
    TrailNode *n = gFreeTrailNodes.next;
    TrailNode *r;

    if (n != (TrailNode *)&gFreeTrailNodes) {
        listRemove(n);
        listInsert(a->trails[i].prev, n);
        r = n;
        r->draw = draw;
        r->actor = a;
    } else {
        errorPrint((char *)gTrailErrorText);
        r = 0;
    }
    return r;
}

/* Put a node back into the free list. */
void trailNodeFree(TrailNode *p) {
    listRemove(p);
    listInsert(gFreeTrailNodes.prev, p);
    p->draw = 0;
}

/* Draw the trails of a character. */
void trailsDraw(Actor *a) {
    s32 i;
    TrailNode *p, *n;

    for (i = 0; i < 8; i++) {
        p = a->trails[i].next;
        while (p != (TrailNode *)&a->trails[i]) {
            n = p->next;
            if (p->draw != 0) {
                p->draw(p);
            }
            p = n;
        }
    }
}

/* Start a trail between two marks of the model, in a list of this hand that is empty. */
TrailTask *trailStart(Actor *a, s32 hand, s16 mark0, s16 mark1) {
    s32 i;
    TrailTask *t;

    for (i = hand * 4; i < hand * 4 + 4; i++) {
        if (a->trails[i].next == (TrailNode *)&a->trails[i])
            break;
    }
    if (i >= hand * 4 + 4)
        return 0;
    t = actorTaskStart(a, trailTask);
    t->actor = a;
    t->mark0 = mark0;
    t->mark1 = mark1;
    t->last = 0;
    t->list = i;
    a->trail[hand] = i;
    return t;
}

/* No trail grows at this hand any more. */
void trailStop(Actor *a, s32 hand) {
    a->trail[hand] = -1;
}

/* The command that starts a trail; if it is late, the trail begins that much earlier. */
s32 trailOn(Actor *a, s32 hand) {
    s16 *arg = a->args;
    s16 n, x;
    TrailTask *t = trailStart(a, hand, arg[1], arg[2]);

    if (t == 0) {
        return 3;
    } else {
        if (a->late < 0) {
            n = a->time + (a->late + gFrames) * a->scriptSpeed;
            wrapTime(x, n, a);
            trailAddPoints(t, x, -a->late + 1);
        } else {
            n = a->time + gFrames * a->scriptSpeed;
            wrapTime(x, n, a);
            trailAddPoints(t, x, 1);
        }
    }
    return 3;
}

/* End the trail of a hand; if the command is late, take back what came after it. */
s32 trailOff(Actor *a, s32 hand) {
    s32 i = a->trail[hand];
    s32 n;

    if (i != -1) {
        trailStop(a, hand);
        if (a->late < 0) {
            for (n = -a->late; n != 0; n--) {
                if (a->trails[i].prev != (TrailNode *)&a->trails[i]) {
                    trailNodeFree(a->trails[i].prev);
                }
            }
        }
    }
    return 1;
}

/* Trails: start one for hand 0, 1, end it. */
s32 scriptTrailOn0(Actor *a) {
    trailOn(a, 0);
    return 3;
}

/* Script command: trail 1 on. */
s32 scriptTrailOn1(Actor *a) {
    trailOn(a, 1);
    return 3;
}

/* Script command: trail 0 off. */
s32 scriptTrailOff0(Actor *a) {
    trailOff(a, 0);
    return 1;
}

/* Script command: trail 1 off. */
s32 scriptTrailOff1(Actor *a) {
    trailOff(a, 1);
    return 1;
}

/* Work out where the two marks were in the last n frames, beginning with this time in the motion. */
s32 trailAddPoints(TrailTask *t, s16 time, s16 frames) {
    SVECTOR v0;
    SVECTOR v1;
    s16 count;
    SVECTOR *m;
    s32 k;
    s32 flag;
    Actor *a = t->actor;
    s16 mark0 = t->mark0;
    s16 mark1 = t->mark1;
    s16 *bones;
    s16 n = frames;
    TrailPoint *e;

    if ((a->model->places->points + t->mark0)->pad != (a->model->places->points + t->mark1)->pad || (bones = boneListParents(a, (a->model->places->points + t->mark0)->pad, &count)) == 0) {
        return 0;
    }
    while (n != 0) {
        boneListPose(a, count, bones, time);
        boneListMatrices(a, count, bones);
        boneListWorldMatrices(a, count, bones, (s16)-n);
        SetRotMatrix(&a->bones[*bones].world);
        SetTransMatrix(&a->bones[*bones].world);
        getMark(a, mark0, &m, &k);
        RotTransSV(m, &v0, &flag);
        getMark(a, mark1, &m, &k);
        RotTransSV(m, &v1, &flag);
        e = actorTaskStart(a, trailPointTask);
        e->actor = a;
        e->a = v0;
        e->b = v1;
        e->before = t->last;
        e->list = t->list;
        t->last = e;
        time += 0x40;
        if (a->loop != 0) {
            if (time < 0) {
                time += a->length;
            } else if (time >= a->length) {
                time -= a->length;
            }
        } else if (time < 0 || time >= a->length - 0x100) {
            break;
        }
        n--;
    }
    memFree(bones);
    return 1;
}

/* Go on with a trail. */
void trailTask(TrailTask *t) {
    s32 list = t->list;
    Actor *a = t->actor;
    s16 n, x;

    if (a->trail[list / 4] == list) {
        if (gFrames != 0) {
            n = a->time + a->scriptSpeed;
            wrapTime(x, n, a);
            trailAddPoints(t, x, gFrames * a->scriptSpeed / 64);
        }
    } else {
        actorTaskEnd(t);
    }
}

/* With three points known, make two pieces of a smooth strip. */
void trailPointTask(TrailPoint *o) {
    SVECTOR u[3], v[3];
    Actor *a = o->actor;
    TrailPoint *s, *t;
    TrailNode *p;

    if (a->trail[o->list / 4] != o->list) {
        actorTaskEnd(o);
        return;
    }
    s = o->before;
    if (s != 0) {
        t = s->before;
        if (t != 0) {
            u[0] = t->a;
            u[1] = s->a;
            u[2] = o->a;
            v[0] = t->b;
            v[1] = s->b;
            v[2] = o->b;
            p = Kz_afImgProcCreate(a, o->list, trailDrawPiece);
            if (p != 0) {
                p->actor = a;
                p->colorA = a->trailColorA;
                p->colorB = a->trailColorB;
                curveMiddlePoint(0, u, &p->a);
                curveMiddlePoint(0, v, &p->b);
                p->a.pad = o->list;
            }
            p = Kz_afImgProcCreate(a, o->list, trailDrawPiece);
            if (p != 0) {
                p->actor = a;
                p->colorA = a->trailColorA;
                p->colorB = a->trailColorB;
                curveMiddlePoint(0x800, u, &p->a);
                curveMiddlePoint(0x800, v, &p->b);
                p->a.pad = o->list;
            }
            s->before = 0;
            actorTaskEnd(t);
        }
    }
}

/* Change a color by a signed byte each per frame; 1: all three have reached an end. */
s32 trailFadeColor(CVECTOR *c, s32 *fade) {
    s16 r, g, b;
    s32 f;

    r = c->r + (s8)*fade * (u16)gFrames;
    f = *fade;
    g = c->g + (s8)(f >> 8) * (u16)gFrames;
    b = c->b + (s8)(f >> 16) * (u16)gFrames;
    f = 0;
    if (r < 0) {
        r = 0;
        f |= 1;
    } else if (r >= 0x100) {
        r = 0xFF;
        f |= 1;
    }
    if (g < 0) {
        g = 0;
        f |= 2;
    } else if (g >= 0x100) {
        g = 0xFF;
        f |= 2;
    }
    if (b < 0) {
        b = 0;
        f |= 4;
    } else if (b >= 0x100) {
        b = 0xFF;
        f |= 4;
    }
    c->r = r;
    c->g = g;
    c->b = b;
    return f == 7;
}

/* Draw one piece of a trail, two triangles from the piece before to this one. */
void trailDrawPiece(TrailNode *e) {
    s32 flag, otz;
    Actor *a = e->actor;
    s32 list = e->a.pad;
    s32 done;
    TrailNode *q;
    s32 shift, max, c0, c1, c2, c3;
    u16 blend;
    SVECTOR *va, *vm, *vb;
    POLY_G3 *p;
    DR_TPAGE *d;

    done = trailFadeColor(&e->colorA, &a->trailFade);
    done &= trailFadeColor(&e->colorB, &a->trailFade);
    if (gPacket + 4 * (sizeof(POLY_G3) + sizeof(DR_TPAGE)) < gPacketEnd) {
        q = e->prev;
        if (q != (TrailNode *)&a->trails[list]) {
            vb = &e->b;
            SetRotMatrix(gActorCamera);
            va = &q->b;
            SetTransMatrix(gActorCamera);
            shift = gDepthShift;
            c1 = *(s32 *)&q->colorB;
            c3 = *(s32 *)&e->colorB;
            c2 = *(s32 *)&e->colorA;
            c0 = *(s32 *)&q->colorA;
            blend = a->trailBlend;
            max = 1 << (0xE - shift);
            vm = &e->a;
            gte_ldv3(va, vm, &q->a);
            gte_rtpt();
            gte_stflg(&flag);
            if (flag >= 0) {
                gte_stszotz(&otz);
                otz >>= shift;
                if (otz >= max)
                    otz = max - 1;
                trailTriangle(c1, c2, c0, blend - 1);
                if (blend != 3) {
                    trailTriangle(c1, c2, c0, 2);
                }
            }
            gte_ldv3(vb, vm, va);
            __asm__(""); /* FAKE: only lengthens the life of max */
            gte_rtpt();
            gte_stflg(&flag);
            if (flag >= 0) {
                gte_stszotz(&otz);
                otz >>= shift;
                if (otz >= max)
                    otz = max - 1;
                trailTriangle(c3, c2, c1, blend - 1);
                if (blend != 3) {
                    trailTriangle(c3, c2, c1, 2);
                }
            }
        }
    }
    if (done)
        trailNodeFree(e);
}

/* Trails: their two colors, how to blend, how they fade. */
s32 scriptTrailColors(Actor *a) {
    s16 *arg = a->args;

    *(s32 *)&a->trailColorA = longArg(&arg[1]);
    *(s32 *)&a->trailColorB = longArg(&arg[3]);
    return 5;
}

/* Script command: how the trail is blended. */
s32 scriptTrailBlend(Actor *a) {
    a->trailBlend = a->args[1];
    return 2;
}

/* Script command: how fast the trail fades. */
s32 scriptTrailFade(Actor *a) {
    s16 *arg = a->args;

    a->trailFade = longArg(&arg[1]);
    return 3;
}

/* 1: a character still runs a script. */
s32 scriptsStillRun(void) {
    s32 i = 0;
    BattleChar *c;

    while ((c = lookupChar(i)) != 0) {
        if (c->actor && c->actor->args) {
            return 1;
        }
        i++;
    }
    return 0;
}

/* The place in the battle of a model: among all, ... */
BattleChar *findBattleChar(Actor *a) {
    s32 i = 0;
    BattleChar *c;

    while ((c = lookupChar(i)) != 0) {
        i++;
        if (c->actor == a) {
            return c;
        }
    }
    c = lookupCaster(-1);
    if (c && c->actor == a) {
        return c;
    }
    return 0;
}

/* ... among the casters, ... */
BattleChar *findCaster(Actor *a) {
    s32 i = 0;
    BattleChar *c;

    while ((c = lookupCaster(i)) != 0) {
        i++;
        if (c->actor == a) {
            return c;
        }
    }
    c = lookupCaster(-1);
    if (c && c->actor == a) {
        return c;
    }
    return 0;
}

/* ... among the targets, ... */
BattleChar *findTarget(Actor *a) {
    s32 i = 0;
    BattleChar *c;

    while ((c = lookupTarget(i)) != 0) {
        if (c->actor == a) {
            return c;
        }
        i++;
    }
    return 0;
}

/* ... and with one of these first. */
BattleChar *findBattleCharFirst(Actor *a, s32 first) {
    BattleChar *c;

    switch (first) {
    case 0:
        if ((c = findCaster(a)) != 0) {
            return c;
        }
        if ((c = findTarget(a)) != 0) {
            return c;
        }
        c = findBattleChar(a);
        break;
    case 1:
    case 2:
        if ((c = findTarget(a)) != 0) {
            return c;
        }
        if ((c = findCaster(a)) != 0) {
            return c;
        }
        c = findBattleChar(a);
        break;
    }
    return c;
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
    BattleChar *c;

    while ((c = lookupTarget(i))) {
        gHitTargetCopies[gHitNext * 9 + i] = *c;
        gHitTargets[gHitNext * 9 + i] = c;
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

/* Load the files of an attack. */
void Kz_ActionRead(void) {
    s32 i = 0;
    BattleAction *action = getAction();
    BattleChar *c;
    s32 file, size;
    void *p;

    if (action != 0) {
        switch (action->kind) {
        case 1:
            fileSetDirectory(0xF);
            c = lookupCaster(0);
            if (c == 0) {
                errorPrint("Kz_ActionRead()\n  " CASTER_IS_NULL);
            }
            if (gAttackResources != 0) {
                errorPrint("Kz_ActionRead()\n  " STILL_LOADED);
            }
            i = 1;
            file = (c->model & 0x7FFF) + 2;
            gAttackFile = file;
            size = fileSize(file);
            fileNameOnPc(file);
            memNameNext("ATTACK RES");
            p = memAlloc(size, 1, 4);
            gAttackLoads[0].file = file;
            gAttackLoads[0].dst = p;
            gAttackResources = p;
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
    BattleChar *c;

    while ((c = lookupCaster(i)) != 0) {
        scriptStart(c->actor, 2, i++);
        gAttackScripts = 1;
    }
    i = 0;
    while ((c = lookupChar(i)) != 0) {
        if (c->actor) {
            scriptRun(c->actor);
        }
        i++;
    }
}

/* ... and 3. */
void castersScript3(void) {
    s32 i = 0;
    BattleChar *c;

    while ((c = lookupCaster(i)) != 0) {
        scriptStart(c->actor, 3, i++);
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
void Kz_resourceOpenExec(Resource *p) {
    BattleChar *c;
    Resource *r;

    toolsFileLoaded(p, 0xF, (s16)gAttackFile);
    openResource(p);
    c = lookupCaster(0);
    if (c == 0) {
        errorPrint("Kz_resourceOpenExec()\n  " CASTER_IS_NULL);
    }
    if ((c->flags >> 11) & 1) {
        r = resourceFind(0x25, ((lowestBit(c->color) + '0') << 24) | 0x5F736D); /* "ms_0" and so on */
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
    BattleChar *c;
    Resource *s;
    Actor *a;
    Resource *p;
    s32 digit, n, k;
    void *seq;
    u32 type1, type2, type3;
    s32 w;
    BattleChar *q;

    if (action == 0)
        return;
    switch (action->kind) {
    case 0:
        break;
    case 1:
        c = lookupCaster(0);
        if (c == 0)
            errorPrint("Kz_ActionStart()\n  " CASTER_IS_NULL);
        a = c->actor;
        s = gAttackResources;
        if (s == 0)
            errorPrint("Kz_ActionStart()\n  " NOT_LOADED);
        if ((s->flags & 0x3F) == 0) {
            Kz_resourceOpenExec(s);
            p = fileFindResource(0x19, 0x307461, s->flags & 0x3F); /* "at0" */
            if (p == 0)
                errorPrint("Kz_ActionStart()\n  " NO_MOTION);
            w = (s32)resourceData(p);
            a->motions = (void *)w;
            actorSetMoreMotions(a, (void *)w);
            /* names that end with s, m or l and the caster's digit: '_' in its place, the script asks for that */
            type1 = 's' << 8;
            type2 = 'm' << 8;
            type3 = 'l' << 8;
            p = 0;
            digit = c->variant + '0';
            while ((p = fileFindNextResource(p, 0xA, 0, s->flags & 0x3F)) != 0) {
                w = p->name;
                if ((w & 0xFF) == digit && ((w & 0xFF00) == type1 || (w & 0xFF00) == type2 || (w & 0xFF00) == type3)) {
                    k = p->name & ~0xFF;
                    resourceSetName(p, k | '_');
                }
            }
            /* the same for the other type, with the next lower digit if there is none */
            do {
                n = 0;
                p = 0;
                while ((p = fileFindNextResource(p, 0x16, 0, s->flags & 0x3F)) != 0) {
                    w = p->name;
                    if ((w & 0xFF) == digit && ((w & 0xFF00) == type1 || (w & 0xFF00) == type2 || (w & 0xFF00) == type3)) {
                        k = p->name & ~0xFF;
                        resourceSetName(p, k | '_');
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
        p = fileFindResource(0x1A, 0x6B7461, s->flags & 0x3F); /* "atk" */
        if (p == 0)
            errorPrint("Kz_ActionStart()\n  " NO_SEQUENCE);
        seq = resourceData(p);
        scriptSetMore(a, seq);
        n = 0;
        while ((q = lookupTarget(n)) != 0) {
            if (q->actor)
                scriptSetMore(q->actor, seq);
            n++;
        }
        hitTargetsKeep();
        if (gOldTargetFunc == 0)
            gOldTargetFunc = gTargetFinder;
        setTargetFinder(getHitTarget);
        w = c->motion;
        scriptStart(c->actor, w, 0);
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
    BattleChar *c;

    while ((c = lookupCaster(i)) != 0) {
        i++;
        scriptStart(c->actor, 5, 0);
    }
    i = 0;
    while ((c = lookupChar(i)) != 0) {
        if (c->actor) {
            scriptRun(c->actor);
        }
        i++;
    }
}

/* The attack is over: give back its memory. */
void attackFree(void) {
    s32 i = 0;
    BattleChar *c;

    while ((c = lookupCaster(i++))) {
        Actor *a = c->actor;

        if (gAttackResources) {
            if (!gLoadCancelled && (gAttackResources->flags & 0x3F)) {
                fileClose(gAttackResources);
                actorClearMoreMotions(a);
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
void fighterDraw(Actor *a, u32 *ot) {
    VECTOR v;
    SVECTOR s;
    s32 i, n;
    u8 f;

    if (!(a->flags & 1)) {
        gVertsOut = gVertsDrawn = gVertBuffer;
        gDepthsOut = gDepthsDrawn = gDepthBuffer;
        actorGetPointPos(a, 9, &v);
        s.vx = v.vx;
        s.vy = v.vy;
        s.vz = v.vz;
        lightsApply(&s, 0);
        if (a->flags & 0x160) {
            actorSkin(a, gVertsOut, gDepthsOut);
        } else {
            n = actorFileCountMeshes(a->model);
            for (i = 0, f = 0; i < n; i++) {
                f |= a->colors[i].cd;
            }
            if (f & 0x60) {
                actorSkin(a, gVertsOut, gDepthsOut);
            } else {
                actorTransformVerts(a, &gVertsOut);
            }
        }
        actorGetBox(a, &a->min, &a->max);
        gte_SetRotMatrix(gActorCamera);
        gte_SetTransMatrix(gActorCamera);
        fighterDrawParts(a, ot);
        if (a->flags & 0x200) {
            shadowDraw(a, ot);
        }
    }
}

/* Draw the parts of its model. */
void fighterDrawParts(Actor *a, u32 *ot) {
    CVECTOR c;
    s32 *q;
    s32 i, n, type, count;
    void *data;

    for (i = *a->model->meshes - 1; i >= 0; i--) {
        actorMeshPrims(a, i, &q);
        n = *q++;
        c = a->colors[i];
        gModelColor.r = a->color.r * c.r / 128;
        gModelColor.g = a->color.g * c.g / 128;
        gModelColor.b = a->color.b * c.b / 128;
        gModelColor.cd = (c.cd | a->flags) & 2;
        if (a->flags & 2) {
            gModelTPage = a->tpage;
        } else {
            gModelTPage = (a->tpage & 0xFF9F) | ((c.cd & 0xC) << 3);
        }
        if (!(c.cd & 1)) {
            do {
                type = *q++;
                data = (void *)*q++;
                count = type >> 16;
                type &= 0xFFFF;
                gModelColor.cd = (c.cd | a->flags) & 2;
                switch (type) {
                case 0x24:
                    if ((a->flags & 0x160) || (c.cd & 0x60)) {
                        gModelColor.cd = c.cd;
                        actorDrawFT3(a, data, count, ot);
                    } else if (gPacket + count * sizeof(POLY_FT3) < gPacketEnd) {
                        if (c.cd & 0x10) {
                            fighterDrawFT3Far(a, data, count, ot);
                        } else {
                            fighterDrawFT3(a, data, count, ot);
                        }
                    }
                    break;
                case 0x2C:
                    if ((a->flags & 0x160) || (c.cd & 0x60)) {
                        gModelColor.cd = c.cd;
                        actorDrawFT4(a, data, count, ot);
                    } else if (gPacket + count * sizeof(POLY_FT4) < gPacketEnd) {
                        if (c.cd & 0x10) {
                            fighterDrawFT4Far(a, data, count, ot);
                        } else {
                            fighterDrawFT4(a, data, count, ot);
                        }
                    }
                    break;
                }
            } while (--n != 0);
        }
    }
}

INCLUDE_ASM("asm/ov_battle/nonmatchings/battle_800B3E58", fighterDrawFT3);

INCLUDE_ASM("asm/ov_battle/nonmatchings/battle_800B3E58", fighterDrawFT3Far);

INCLUDE_ASM("asm/ov_battle/nonmatchings/battle_800B3E58", fighterDrawFT4);

INCLUDE_ASM("asm/ov_battle/nonmatchings/battle_800B3E58", fighterDrawFT4Far);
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
    Fighter *f;

    if (moveCamera)
        gBattle.cameraShot = 4;
    all = gFighters;
    f = &all[n];
    f->c.status &= 0x9FFFFFFF;
    f->s.status &= 0x9FFFFFFF;
    charBits(n).status &= 0x9FFFFFFF;
    scriptStart(f->s.actor, 1, 0);
    battleFrames(1);
    f->s.defends = 0;
}

/* Take the next command of the player and start it, if there is stamina for it. */
void partyOrderStart(void) {
    s16 cost;
    s32 kind, i;
    Fighter *f;
    s32 which;

    if (gBattle.running == 0 || filesLoading() != 0) {
        return;
    }
    f = gFighters;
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
                if (f[gBattle.fighter].items[0].weaponKind & 0x80) {
                    targetChooseFirst(0x90, 1, f[gBattle.fighter].lastTarget, 0);
                    actionSetFighters(fighterBit(gBattle.fighter), gBattle.targetBits);
                }
            } else {
                actionClear();
                targetChooseFirst(0x80, 1, f[gBattle.fighter].lastTarget, 0);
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
                f[gBattle.fighter].lastTarget = gBattle.target;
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
    u8 ok = 1;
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
                ok = 0;
                if (gBattle.messageTime != 0) {
                    gBattle.messageTime = 0;
                }
                break;
            case 1:
                gBattleScripts->orders[i][0].stage = 0;
                break;
            }
            if (!ok) {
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
                    Element *e;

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
                    e = &gBattleElements[gBattle.element];
                    if (gBattle.element == 0x150) {
                        e->color = (e->color & 3) | (gFighters[i].c.element & 0xFC); /* the color of its user */
                    }
                    gBattle.color = e->color >> 2;
                    gBattle.flags = e->flags;
                    if (e->effect == 5) {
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
                u8 go = 1;

                if (gOrderStep4 == 0) {
                    if (gBattleScripts->orderDropped != 0 || (gBattle.targets[0] == i && gBattleScripts->orders[i][0].kind == 0)) {
                        go = 0;
                    }
                }
                if (go) {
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
            u8 f;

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
                f = nobodyHasTurn();
                if (f) {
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
    s32 m;
    s32 i;

    m = 0xFF;
    for (i = 3; i < 9; i++) {
        if (hasFighterBit(gTakingPart, i)) {
            if (gFighters[i].s.wait != 0 && m >= gFighters[i].s.wait && gFighters[i].s.hidden == 0) {
                m = (u8)gFighters[i].s.wait;
            }
        }
    }
    for (i = 0; i < 9; i++) {
        if (hasFighterBit(gTakingPart, i)) {
            gFighters[i].s.wait -= (u8)m;
            if (gFighters[i].s.wait < 0) {
                gFighters[i].s.wait = 0;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (fighterIsAlive(i)) {
            gFighters[i].s.stamina += m * (gFighters[i].c.staminaRecovery + gFighterBonuses[i].staminaRecovery);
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

/* Lay out the element grid of the fighter that has been loaded. */
void gridLayOut(void) {
    s32 i, j, n;
    u16 x;
    u8 k = gFighterLoad.slot;
    Fighter *p;
    Element *e;

    gFighters[k].s.topRow = -1;
    e = gBattleElements;
    e->color = 0;
    p = &gFighters[k];
    for (i = 0; i < 8 * 10; i++) {
        p->grid[i] = 0;
        gFighters[k].gridSave[i] = 0xFFFF;
    }
    for (i = 0, n = 0; i < 8; i++) {
        for (j = 0; j < 10; j++) {
            if (hasFighterBit(p->c.gridOpen[i], j) != 0) {
                if ((gFighters[k].gridState[i * 10 + j] = (u8)((p->c.grid[n] & 0x4000) >> 8)) != 0) {
                    p->grid[i * 10 + j] = 0;
                    gFighters[k].gridSave[i * 10 + j] = 0xFFFF;
                } else {
                    if ((p->grid[i * 10 + j] = p->c.grid[n] & 0x7FFF) != 0) {
                        gFighters[k].s.topRow = i;
                    }
                    gFighters[k].gridSave[i * 10 + j] = gBattleParty[k] * 48 + n;
                    if (e[p->grid[i * 10 + j]].level - 1 != i) {
                        if (i < e[p->grid[i * 10 + j]].level - 1) {
                            x = (e[p->grid[i * 10 + j]].level - 1 - i) << 8;
                        } else {
                            x = ((i - (e[p->grid[i * 10 + j]].level - 1)) << 8) | 0x8000;
                        }
                        gFighters[k].gridState[i * 10 + j] |= x;
                    }
                    if (e[p->grid[i * 10 + j]].level == 0) {
                        gFighters[k].gridState[i * 10 + j] = (u8)gFighters[k].gridState[i * 10 + j];
                    }
                }
                n++;
                gFighters[k].gridState[i * 10 + j] |= *(u16 *)&e[p->grid[i * 10 + j]].flags & 0x30;
            }
        }
    }
    memmove(gStartGrids[k], gFighters[k].grid, 0xA0);
}

/* A third. */
static __inline__ s32 third(s32 a) {
    return a / 3;
}

/* Add up what the equipment gives. */
void equipmentAdd(u8 n) {
    s16 s4 = 0;
    s16 s5 = 0;
    s16 s6 = 0;
    s16 t4 = 0;
    s16 t5 = 0;
    s16 t6 = 0;
    s32 fa = 0;
    s32 fb = 0;
    Fighter *p = &gFighters[n];
    Character *c = &p->c;
    FighterStats *st = &gFighters[n].stats;
    s32 i = 0;
    s32 m;
    s16 v;

    for (; i < 3; i++) {
        if (p->items[i + 2].bonuses & 0x20) {
            s4 += p->items[i + 2].power;
            s5 += p->items[i + 2].magic;
            s6 += p->items[i + 2].aim;
        }
        if (p->items[i + 2].bonuses & 0x40) {
            t4 += p->items[i + 2].power;
            t5 += p->items[i + 2].magic;
            t6 += p->items[i + 2].aim;
            fa |= p->items[i + 2].immune0;
            fb |= p->items[i + 2].immune1;
        }
        st->hitsHarder |= p->items[i + 2].bonuses & 4;
        st->takesLess |= p->items[i + 2].bonuses & 8;
        if (p->items[i + 2].bonuses & 0x80) {
            if (p->items[i + 2].power >= 0x50) {
                gFighterBonuses[n].statusTime -= p->items[i + 2].power & 0x7F;
            } else {
                gFighterBonuses[n].statusTime += p->items[i + 2].power;
            }
            gFighterBonuses[n].staminaRecovery += p->items[i + 2].magic;
        }
        gFighterBonuses[n].flags |= p->items[i + 2].bonuses & 0xD;
    }
    gBattleChars[n].variant = p->items[0].kind;
    st->attack = p->items[0].power + s4;
    st->defense = p->items[1].power + t4;
    v = p->items[0].aim + s6;
    if (v >= 100) {
        v = 99;
    }
    m = v * 200 / 300;
    st->hits[0] = third(c->accuracy) + m;
    st->hits[1] = third(c->accuracy2) + m;
    st->hits[2] = third(c->accuracy3) + m;
    st->evade = t6 + (c->agility + p->items[1].aim);
    st->magic = p->items[0].magic + s5 + 1;
    st->magicDefense = p->items[1].magic + t5 + 1;
    st->immune0 = c->immune0 | p->items[1].immune0 | fa;
    st->immune1 = c->immune1 | p->items[1].immune1 | fb;
    c->itemStatus |= p->items[0].status | p->items[1].status | p->items[2].status | p->items[3].status | p->items[4].status;
    c->itemStatus2 |= p->items[0].status2 | p->items[1].status2 | p->items[2].status2 | p->items[3].status2 | p->items[4].status2;
    st->resists = p->items[1].immune1 | fb;
    st->weaponKind = p->items[0].weaponKind & 0x1F;
    st->percent[0] = st->percent[1] = st->percent[2] = st->percent[3] = st->percent[4] = st->percent[5] = 100;
}

/* Look up the five things a fighter wears. */
void equipmentLookUp(u8 n) {
    u8 worn[5];
    s32 i;
    Fighter *f;
    Equipment *q;
    u8 *r;
    Equipment *table = (Equipment *)unpackNew((void *)gFighterTableFile[5], 1);

    i = 0;
    f = &gFighters[n];
    worn[0] = f->c.weapon;
    worn[1] = gFighters[n].c.armor;
    worn[2] = gFighters[n].c.accessories[0];
    worn[3] = gFighters[n].c.accessories[1];
    worn[4] = gFighters[n].c.accessories[2];
    q = table;
    r = worn;
    for (; i < 5; i++) {
        memmove(&gFighters[n].items[i], &q[r[i]], sizeof(Equipment));
    }
    memFree(table);
    equipmentAdd(n);
}

/* Enter a fighter in the engine's list. */
void fighterEnter(u8 n) {
    Fighter *f = &gFighters[n];
    FighterState *s = &gFighters[n].s;

    gBattleChars[n].actor = s->actor;
    gBattleChars[n].pos.vx = s->actor->pos.vx >> 12;
    gBattleChars[n].pos.vy = s->actor->pos.vy >> 12;
    gBattleChars[n].pos.vz = s->actor->pos.vz >> 12;
    gBattleChars[n].model = f->c.portrait;
    gBattleChars[n].element = f->c.element;
    gBattleChars[n].sex = f->c.sex;
    gBattleChars[n].weapon = f->c.weapon;
    gBattleChars[n].flags = (gBattleChars[n].flags & ~0x70) | 2;
    gFighterList[gFighterCount] = n;
    gFighterCount++;
    f->lastTarget = f->lastTarget2 = 3;
    f->c.itemStatus |= 0x400400;
}

/* Raise a value of a monster by a part of what the party is ahead: 0, 1/16, 1/8 or 1/4. */
void monsterRaiseValue(u8 *p, u8 how) {
    s16 v = *p;

    switch (how) {
    case 1:
        v += gMonsterRaise / 16;
        break;
    case 2:
        v += gMonsterRaise / 8;
        break;
    case 3:
        v += gMonsterRaise / 4;
        break;
    }
    if (v > 255)
        v = 255;
    *p = v;
}

/* Make a monster stronger when the party is ahead of its level: four of its values. */
void monsterRaise(u8 n) {
    Fighter *f = &gFighters[n];
    s32 v = f->c.raiseFrom & 0x7F;

    if (v < (s16)gSave.summonStars) {
        gMonsterRaise = gSave.summonStars - v;
        if (gMonsterRaise < 0)
            gMonsterRaise = 0;
        monsterRaiseValue(&gFighters[n].c.strength, f->c.raises & 3);
        monsterRaiseValue(&gFighters[n].c.resistance, (f->c.raises & 0xC) >> 2);
        monsterRaiseValue(&gFighters[n].c.magic, (f->c.raises & 0x30) >> 4);
        monsterRaiseValue(&gFighters[n].c.magicResistance, f->c.raises >> 6);
    }
}

/* Take fighters away before others are loaded: the last ones of the party, or one. */
void fightersTakeAway(void) {
    s32 i, j, n;
    void *q;
    FighterState *s;

    gLeavingCount = gFighterLoad.count;
    if (gFighterLoad.mode == 0) {
        for (i = 2; gLeavingCount != 0; i--) {
            s = &gFighters[i].s;
            gBattleChars[i].flags &= ~2;
            q = memAlloc(s->weaponSize, 1, 3);
            gFighterLoad.weapons[i] = q;
            memmove(q, s->weapon, s->weaponSize);
            actorFreeResources(s->actor);
            if (s->weaponDrawn != 0) {
                resourceUnuse(gFighterFiles[i]);
                s->weaponDrawn = 0;
            }
            memFree(gFighters[i].s.model);
            for (j = 0; gFighterList[j] != i; j++) {
            }
            for (; j < 9; j++) {
                gFighterList[j] = gFighterList[j + 1];
            }
            gFighterCount--;
            gLeavingCount--;
        }
    } else {
        n = gFighterLoad.slot;
        gBattleChars[n].flags &= ~2;
        s = &gFighters[n].s;
        gKeptHp.hp = gFighters[gFighterLoad.slot].c.hp;
        if (gFighters[gFighterLoad.slot].c.portrait < 0x40) {
            if (gFighterLoad.mode == 1) {
                memmove(&gFighters[9], &gFighters[gFighterLoad.slot], sizeof(Fighter));
            }
            gFighterLoad.keptSlot = gFighterLoad.slot;
            gKeptHp.hp = gFighters[gFighterLoad.slot].c.hp;
            gKeptHp.max = gFighters[gFighterLoad.slot].c.maxHp;
            gKeptStatus = gFighters[gFighterLoad.slot].c.status & 0x80;
        } else {
            actorFreeResources(gFighters[gFighterLoad.slot].s.actor);
        }
        if (gFighterLoad.cancelled == 0) {
            gFighterLoad.kept = 1;
        }
        if (s->weaponDrawn != 0) {
            resourceUnuse(gFighterFiles[gFighterLoad.slot]);
            s->weaponDrawn = 0;
        }
        fileSetDirectory(6);
        gFighterTableFile = memAlloc(fileSize(0x77), 1, 3);
        fileLoad(0x77, gFighterTableFile, 0);
        for (i = 0; gFighterList[i] != gFighterLoad.slot; i++) {
        }
        for (; i < 9; i++) {
            gFighterList[i] = gFighterList[i + 1];
        }
        gFighterCount--;
    }
    gFighterLoad.running = 0;
}

/* Loading a fighter, step 0: memory. */
u8 fighterLoadMemory(void) {
    u32 *p;

    if (filesLoading())
        return 0;
    memNameNext(gMemNameChar);
    gFighters[gFighterLoad.slot].s.model = memAlloc(0x12000, 0, 3);
    if (gFighterLoad.mode) {
        p = memAlloc(fileSize(0x77), 1, 3);
        gFighterTableFile = p;
        fileLoad(0x77, p, 0);
    }
    return 1;
}

/* Step 1: who it is; load the files of the model. */
u8 fighterLoadFiles(void) {
    u8 id = gFighterLoad.slot;
    Fighter *p;
    FighterState *s;
    MonsterData *q;
    u8 k;
    s32 n, c;

    if (filesLoading() != 0) {
        return 0;
    }
    if (gFighterLoad.mode != 0) {
        gFighterTableFile = memMoveUp(gFighterTableFile, 1);
    }
    p = &gFighters[id];
    s = &gFighters[id].s;
    switch (gFighterLoad.mode) {
    case 1:
        archiveToPointers(gFighterTableFile);
        bzero(p, sizeof(Fighter));
        s->gridRow = -1;
        if (gFighterLoad.who >= 0x40) {
            q = (MonsterData *)unpackNew((void *)gFighterTableFile[2], 1);
            memmove(p, &q[gFighterLoad.who - 0x40], sizeof(MonsterData));
            memFree(q);
        } else if (gFighterLoad.mode != 0 && gFighterLoad.kept != 0) {
            gFighterLoad.kept = 0;
            if (gFighterLoad.mode == 1) {
                memmove(&gFighters[gFighterLoad.slot], &gFighters[9], sizeof(Fighter));
            }
        } else {
            memmove(p, &gSave.chars[gFighterLoad.who], sizeof(Character));
        }
        p->c.hp = gKeptHp.hp;
        p->c.maxHp = gKeptHp.max;
        p->c.status |= gKeptStatus;
        break;
    case 2:
        archiveToPointers(gFighterTableFile);
        gFighterLoad.kept = 0;
        p->c.hp = gKeptHp.hp;
        p->c.maxHp = gKeptHp.max;
        p->c.status |= gKeptStatus;
        break;
    }
    s->model = gFighterLoad.models[id];
    fileSetDirectory(0xE);
    k = p->c.portrait;
    if (gFighterLoad.mode == 2) {
        k = gFighterLoad.who;
    }
    n = k * 3;
    gFighterLoad.size = fileSize(n + 2);
    gFighterModelFile = memAlloc(gFighterLoad.size, 1, 3);
    gFileLoads[0].file = n + 2;
    gFileLoads[0].dst = gFighterModelFile;
    gFighterLoad.size = fileSize(n + 3);
    gFileLoads[1].file = n + 3;
    gFileLoads[1].dst = s->model;
    c = 2;
    if (p->c.weapon != 0 && p->c.hasWeapon != 0 && gFighterLoad.mode != 0) {
        gFighterWeaponFile = memAlloc(fileSize(n + 4), 1, 3);
        c = 3;
        gFileLoads[2].file = n + 4;
        gFileLoads[2].dst = gFighterWeaponFile;
    }
    gFileLoads[c].file = 0;
    gFileLoads[c].dst = 0;
    fileListLoad(gFileLoads, 0x80);
    return 1;
}

/* Step 2: textures, equipment, weapon. */
u8 fighterLoadTextures(void) {
    u8 id = gFighterLoad.slot;
    void *t;
    TextureFile *f;
    Fighter *p, *q;
    FighterState *s;
    s32 k, dst, n;

    if (filesLoading() != 0) {
        return 0;
    }
    gNewModelHasEyes = 0;
    if (gFighterLoad.who < 0x40) {
        archiveToPointers(gFighterModelFile);
        t = (void *)gFighterModelFile[2];
        imagesLoad(t, 1, 0x3C0, id * 32 + 0x100, 1, 0, id * 2 + 0xF0);
        t = (void *)gFighterModelFile[1];
        imagesLoad(t, 1, id * 64 + 0x280, 0, 1, 0, id * 2 + 0xF0);
        f = t;
    } else {
        imagesLoad(gFighterModelFile, 1, id * 64 + 0x280, 0, 1, 0, id * 2 + 0xF0);
        f = (TextureFile *)gFighterModelFile;
    }
    if (f->color4Low != 0) {
        gNewModelHasEyes = 1;
    } else if (f->color4High != 0) {
        gNewModelHasEyes = 1;
    }
    if (gFighterLoad.mode != 0) {
        equipmentLookUp(id);
        if (gFighterLoad.who >= 0x40) {
            monsterRaise(id);
        }
        memFree(gFighterTableFile);
    }
    DrawSync(0);
    memFree(gFighterModelFile);
    q = gFighters;
    p = &q[id];
    if (p->c.weapon != 0 && p->c.hasWeapon != 0) {
        s = &gFighters[id].s;
        f = s->model;
        dst = (s32)f + gFighterLoad.size;
        if (gFighterLoad.mode != 0) {
            archiveToPointers(gFighterWeaponFile);
            k = (p->items[0].kind * 2 | 1) & 0xFF;
            t = (void *)gFighterWeaponFile[k];
            timLoadAt(t, id * 16 + 0x180, 0x1FF, 0x180, id * 85 + 0x100);
            t = (void *)gFighterWeaponFile[k + 1];
            n = (gFighterWeaponFile[k + 2] - (s32)t + 3) & ~3;
            gFighterLoad.size += n;
            s->weaponSize = n;
            s->weapon = (void *)dst;
            memmove((void *)dst, (void *)gFighterWeaponFile[k + 1], n);
            return 1;
        }
        gFighterLoad.size += s->weaponSize;
        s->weapon = (void *)dst;
        memmove((void *)dst, gFighterLoad.weapons[id], s->weaponSize);
        memFree(gFighterLoad.weapons[id]);
    }
    return 1;
}

/* A number from 0 to 99 as two characters. */
static __inline__ s32 twoDigits(u8 n) {
    s32 a = (u8)(n / 10);
    s32 c = (u8)(n % 10);

    return (a + '0') + (c + '0') * 256;
}

/* Step 3: put its model on the ground. */
void fighterLoadPlace(void) {
    MATRIX m;
    u8 id = gFighterLoad.slot;
    Formation *form = &gFormation;
    Fighter *p = &gFighters[id];
    FighterState *s = &gFighters[id].s;
    Model *weapon;
    FighterStates *all;
    void *t;
    u8 *model;
    u32 n;

    if (gFighterLoad.mode == 2) {
        gSave.chars[43].portrait = p->c.portrait = gFighterLoad.who;
    }
    model = s->model;
    t = model + 0x13000;
    s->actorMemEnd = t;
    t = model + gFighterLoad.size;
    s->actor = t;
    switch (id) {
    case 0:
        gPartyActor0 = s->actor;
        break;
    case 1:
        gPartyActor1 = s->actor;
        break;
    case 2:
        gPartyActor2 = s->actor;
        break;
    }
    actorFileToPointers(s->model);
    weapon = actorCreateAt(s->model, s->actor, s->actorMemEnd);
    actorSetTexture(s->actor, 1, 0, id * 64 + 0x280, 0);
    if (p->c.portrait < 0x40) {
        actorSaveOpenEyes(s->actor);
    }
    actorSetClut(s->actor, 0, id * 2 + 0xF0);
    actorMoveUvDown(s->actor);
    if (p->c.weapon != 0 && p->c.hasWeapon != 0) {
        actorSetWeapon(s->actor, s->weapon, 0);
        actorSetWeapon(s->actor, s->weapon, 1);
        actorMakeWeaponsAt(s->actor, weapon, s->actorMemEnd);
        if (gFighterLoad.mode != 0) {
            modelSetClut(weapon, id * 16 + 0x180, 0x1FF);
            weapon->uvAdd = id * 85 * 256;
            modelApplyUvAdd(weapon);
            n = p->c.portrait;
            resourceWrapIn(gFighterFiles[id], 0xE, twoDigits(n), weapon);
            s->weaponDrawn = 1;
        }
    }
    s->actor->rot.vx = 0;
    s->actor->rot.vy = form->angle[id] << 9;
    s->actor->rot.vz = 0;
    s->x = s->actor->pos.vx = gGroundPlacesX[form->place[id] & 0xF];
    s->actor->pos.vy = 0;
    s->y = 0;
    s->z = s->actor->pos.vz = gGroundPlacesZ[form->place[id] >> 4];
    s->actor->flags |= 1;
    s->angle = s->homeAngle = form->angle[id] << 3;
    p->c.turnTime = 8;
    s->wait = 8;
    fighterEnter(id);
    charBits(id).modelEyes = gNewModelHasEyes;
    actorStartMotion(s->actor, 1, 0);
    actorUpdateMotion(s->actor);
    if (gFighterLoad.mode == 0) {
        scriptStart(s->actor, 8, 0);
    } else {
        scriptStart(s->actor, 4, 0);
    }
    actorBoneMatrices(s->actor);
    actorWorldMatrices(s->actor);
    actorGetBox(s->actor, &s->actor->min, &s->actor->max);
    actorUpdateMatrices(s->actor);
    all = &gFighterStates[id];
    actorAttachPoint(s->actor, 0xB, &all->s.middle, &m);
    if (gFighterLoad.who >= 0x40) {
        if (!(p->c.sex & 0xC000)) {
            s32 w = (u16)randomRange(1, 2) << 14;

            p->c.sex |= w;
        }
        charBits(id).eyes = 0;
    } else {
        charBits(id).eyes = 1;
    }
    statusCombineAll();
    lockElementsByStatus(id);
}

/* Step 4: name and elements. */
void fighterLoadElements(void) {
    u8 k = gFighterLoad.slot;
    Fighter *p = &gFighters[k];
    FighterState *s = &gFighters[k].s;
    u8 name;
    s32 monster, i;

    if (gFighterLoad.who >= 0x40) {
        monster = 1;
        name = gFighterLoad.who - 0x40;
    } else {
        if (p->c.portrait == 0x31) {
            name = 0x31;
        } else if (p->c.portrait >= 0x2B && p->c.portrait <= 0x30) {
            name = 0x2B;
        } else {
            name = gFighterLoad.who;
        }
        monster = 0;
    }
    fighterSetName(k, name, monster, 0);
    gFighters[k].s.panelX = gPanelsX[gBattle.lastMember][k];
    gFighters[k].s.panelY = gPanelsY;
    if (gFighterLoad.mode != 0) {
        if (gFighterLoad.who >= 0x40) {
            for (i = 0; i < 0x30; i++) {
                p->c.grid[i] &= 0x3FFF;
            }
        }
        if (gFighterLoad.mode == 1) {
            gridLayOut();
        }
        gFighterLoad.arrived = gFighterLoad.slot + 1;
    }
    s->panelOn = 1;
    gStatusRefresh.v = 1;
    if (gFighters[gFighterLoad.slot].c.weapon != 0 && gFighters[gFighterLoad.slot].c.hasWeapon != 0 && gFighterLoad.mode != 0) {
        memFree(gFighterWeaponFile);
    }
    gFighterLoad.cancelled = 0;
}

/* Go on loading. */
void fighterLoad(void) {
    if (gFighterLoad.running != 0) {
        switch (gFighterLoad.step) {
        case 0:
            if (fighterLoadMemory() == 0)
                break;
            gFighterLoad.step++;
            break;
        case 1:
            if (fighterLoadFiles() == 0)
                break;
            gFighterLoad.step++;
            break;
        case 2:
            if (fighterLoadTextures() == 0)
                break;
            gFighterLoad.step++;
            break;
        case 3:
            fighterLoadPlace();
            gFighterLoad.step++;
            break;
        case 4:
            fighterLoadElements();
            if (gFighterLoad.mode != 0 || --gFighterLoad.count == 0) {
                gFighterLoad.running = 0;
                gFighterLoad.done = 1;
            } else {
                gFighterLoad.step = 0;
                gFighterLoad.slot = gFighterLoad.next;
                gFighterLoad.who = gFighterLoad.list[gFighterLoad.next];
                gFighterLoad.next--;
            }
            semaphoreDown();
            break;
        }
    }
}

/* Somebody else is to take the place of a fighter. */
void fighterReplace(void) {
    if (gFighterLoad.pipModel) {
        gFighterLoad.mode = 2;
    } else {
        gFighterLoad.mode = 1;
    }
    gFighterLoad.done = 0;
    fightersTakeAway();
    semaphoreUp();
}

/* Begin to load the one who takes the place. */
void fighterReplaceLoad(void) {
    gFighterLoad.running = 1;
    gFighterLoad.step = 1;
}

/* Give back the memory of the last n of the party, ... */
void partyTakeAway(u8 n) {
    s32 j = 2;

    if ((u8)(n - 1) < 3) {
        if (gBattleParty[2] != 0xFF) {
            FighterLoad *d = &gFighterLoad;

            d->next = 1;
            d->mode = 0;
            d->count = n;
            d->done = 0;
            for (; n != 0; n--) {
                u8 v = gFighters[j].c.portrait;

                if (v < 0x40)
                    d->list[j] = gBattleParty[j];
                else
                    d->list[j] = v;
                j--;
            }
            fightersTakeAway();
            semaphoreUp();
        } else {
            semaphoreUp();
            memFree(gFighters[2].s.model);
        }
    }
}

/* ... and load them again. */
void partyLoadAgain(void) {
    if (gBattleParty[2] != 0xFF) {
        FighterLoad *d = &gFighterLoad;
        s32 v = d->list[2];

        d->running = 1;
        d->step = 0;
        d->slot = 2;
        gFighterLoad.who = v;
    } else {
        memNameNext(gMemNameChar);
        gFighters[2].s.model = memAlloc(0x12000, 0, 3);
        semaphoreDown();
    }
}

/* Tell the engine who is in the battle. */
void battleCharsInit(void) {
    s32 i;

    for (i = 0; i < 9; i++)
        bzero(&gBattleChars[i], sizeof(BattleChar));
    setCharFinder(getBattleCharOf);
    setCasterFinder(getCasterOf);
    setTargetFinder(getTargetOf);
    setActionFinder(getBattleAction);
    setNextActionFinder(getBattleActionIfMore);
    setCasterFinder2(getCasterOf);
    fontSelect(0x14);
    for (i = 0; i < 4; i++)
        gMarkerSprites[i] = shapeGet(gBattleFont, i + 1);
}

/* lookupChar: all, ... */
BattleChar *getBattleCharOf(s32 i) {
    BattleChar *c;

    if (i < 0) {
        c = (BattleChar *)otherBattleChar();
    } else if (gFighterList[i] == 0xFF) {
        c = 0;
    } else {
        c = &gBattleChars[gFighterList[i]];
    }
    return c;
}

/* ... lookupCaster: the casters, ... */
BattleChar *getCasterOf(s32 i) {
    BattleChar *c;

    if (i < 0) {
        c = otherCaster();
    } else if (gCasters[i] == 0xFF) {
        c = 0;
    } else {
        c = &gBattleChars[gCasters[i]];
    }
    return c;
}

/* ... lookupTarget: the targets, ... */
BattleChar *getTargetOf(s32 i) {
    BattleChar *c;

    if (i < 0) {
        c = otherTarget();
    } else if (gBattle.targets[i] == 0xFF) {
        c = 0;
    } else {
        c = &gBattleChars[gBattle.targets[i]];
    }
    return c;
}

/* ... lookupAction: what they do. */
BattleAction *getBattleAction(void) {
    return &gAction;
}

/* The same, but only while more of it is to come. */
BattleAction *getBattleActionIfMore(void) {
    if (gBattle.caster < 3) {
        if (gAttacksWaiting < 2) {
            return 0;
        }
        return &gAction;
    }
    if (gOrderCount > 0) {
        return &gAction;
    }
    return 0;
}

/* Turn fighter a to b, or to where it looked at first if they are the same. */
void fighterTurnTo(u8 a, u8 b) {
    SVECTOR *mark;
    MATRIX *m;
    FighterStates *e;
    FighterStates *f;
    Actor *p;
    SVECTOR *v;
    FighterStates *g;
    s32 t;

    e = &gFighterStates[a];
    f = &gFighterStates[b];
    p = e->s.actor;
    if ((u16)p->signal != 8) {
        if (a != b) {
            e->s.actor->rot.vy = ratan2(p->pos.vx - f->s.actor->pos.vx, p->pos.vz - f->s.actor->pos.vz);
        } else {
            p->rot.vy = e->s.homeAngle << 6;
        }
        t = (u16)e->s.actor->rot.vy & 0xFFF;
        e->s.angle = t / 64;
        g = &gFighterStates[b];
        getMark(f->s.actor, 0, &mark, &m);
        v = &g->s.lookPoint;
        *v = *mark;
        ApplyMatrixSV(m, v, v);
        v->vx += m->t[0];
        v->vy += m->t[1];
        v->vz += m->t[2];
    }
}

/* Turn a fighter to a place. */
void fighterTurnToPlace(u8 n, VECTOR *to) {
    FighterStates *e = &gFighterStates[n];
    Actor *a = e->s.actor;

    e->s.actor->rot.vy = ratan2(a->pos.vx - to->vx, a->pos.vz - to->vz);
    e->s.angle = (e->s.actor->rot.vy & 0xFFF) / 64;
}

/* While the player chooses a target: the others half transparent. */
void targetFadeOthers(void) {
    s32 i;

    targetFadeNobody();
    if (gMiddleView == 1) {
        for (i = 0; i < 9; i++) {
            if (hasFighterBit(gTakingPart, i)) {
                gFighters[i].s.actor->flags |= 2;
            }
        }
        gFighters[gBattle.target].s.actor->flags &= 0xFFFD;
        if (gFighters[gBattle.target].s.hidden == 0) {
            gFighters[gBattle.target].s.actor->flags &= 0xFFFC;
        }
    }
}

/* FAKE: the fighters by way of the other address */
#define FIGHTERS ((Fighter *)((u8 *)gFighterStates - 0x16C))

/* The next target to the left (dir 0) or right on the screen; kind: 1: dead ones, 4: only itself, 0x40:
 * party, 0x80: enemies. */
s32 targetNextOnScreen(u8 from, u8 dir, u8 kind) {
    u8 ok[48];
    SVECTOR o;
    SVECTOR v[9];
    s32 i;
    s32 k;
    s32 lo, hi;
    s16 best;
    u8 a = from;
    FighterStates *w;
    s32 dead;

    w = &gFighterStates[a];
    ApplyMatrixSV(gCameraMatrix, &w->s.middle, &o);
    o.vx += gCameraMatrix->t[0];
    i = 0;
    dead = kind & 1;
    k = 0;
    for (; i < 9; k += 8, i++) {
        u8 *f = &ok[i];

        *f = 0;
        if (dead) {
            if (hasFighterBit(gTakingPart, i) != 0 && ((FIGHTERS[i].s.status & 0x80) || FIGHTERS[i].c.hp == 0)) {
                SVECTOR *q = (SVECTOR *)((u8 *)v + k);

                w = &gFighterStates[i];
                ApplyMatrixSV(gCameraMatrix, &w->s.middle, q);
                q->vx += gCameraMatrix->t[0];
                *f = 1;
            }
        } else if (fighterIsAlive(i) != 0 && FIGHTERS[i].s.noTarget == 0 && hasFighterBit(gCommands[18].kind /* FAKE: is gTakingPart; one struct once? */, i) != 0) {
            SVECTOR *q = (SVECTOR *)((u8 *)v + k);

            w = &gFighterStates[i];
            ApplyMatrixSV(gCameraMatrix, &w->s.middle, q);
            q->vx += gCameraMatrix->t[0];
            *f = 1;
        }
    }
    if ((kind & 0xC0) == 0xC0) {
        lo = 0;
        hi = 9;
    } else if (kind & 4) {
        lo = hi = 0;
    } else if (kind & 0x40) {
        lo = 0;
        hi = 3;
    } else {
        lo = 3;
        hi = 9;
    }
    ok[a] = 0;
    for (i = lo; i < hi; i++) {
        if (ok[i] != 0) {
            ok[i] = 0;
            switch (dir) {
            case 0:
                if (v[i].vx > o.vx) {
                    ok[i] = 1;
                }
                break;
            case 1:
                if (v[i].vx < o.vx) {
                    ok[i] = 1;
                }
                break;
            }
        }
    }
    best = -0x8000;
    if (dir == 0) {
        best = 0x7FFF;
    }
    for (i = lo; i < hi; i++) {
        if (ok[i] != 0) {
            switch (dir) {
            case 0:
                if (v[i].vx <= best) {
                    a = i;
                    best = v[i].vx;
                }
                break;
            case 1:
                if (v[i].vx >= best) {
                    a = i;
                    best = v[i].vx;
                }
                break;
            }
        }
    }
    return a;
}

/* The character in place i; 0xFF: none. */
BattleChar *battleCharAt(u8 i) {
    if (i == 0xFF) {
        return 0;
    }
    return &gBattleChars[i];
}

/* The same in a fight seen from the middle (gMiddleView): by the angle, going round. */
u8 targetNextAround(u8 from, u8 dir, u8 kind) {
    s32 ids[12];
    CharAngle arr[32];
    CharAngle cur;
    BattleChar *self, *res, *prev, *c;
    s32 lo, i, j, k, n, hi;

    res = 0;
    if (gMiddleView == 0) {
        return targetNextOnScreen(from, dir, kind);
    }
    self = &gBattleChars[from];
    if ((kind & 0xC0) == 0xC0) {
        lo = 0;
        hi = 9;
    } else if (kind & 0x40) {
        lo = 0;
        hi = 3;
    } else {
        lo = 3;
        hi = 9;
    }
    if (!(kind & 4)) {
        n = 0;
        for (i = lo; i < hi; i++) {
            if (kind & 1) {
                if (hasFighterBit(gTakingPart, i) != 0) {
                    if ((gFighters[i].s.status & 0x80) || gFighters[i].c.hp == 0) {
                        ids[n] = i;
                        n++;
                    }
                }
            } else {
                if (fighterIsAlive(i) != 0 && gFighters[i].s.noTarget == 0 && hasFighterBit(gTakingPart, i) != 0) {
                    ids[n] = i;
                    n++;
                }
            }
        }
        for (; n < 10; n++) {
            ids[n] = 0xFF;
        }
        /* sort them */
        i = 0;
        n = i;
        while ((c = battleCharAt(ids[i])) != 0) {
            cur.c = c;
            cur.angle = -ratan2(c->pos.vz, c->pos.vx);
            for (j = 0; j != n; j++) {
                if (arr[j].angle < cur.angle) {
                    for (k = n; k >= j; k--) {
                        arr[k + 1] = arr[k];
                    }
                    arr[j] = cur;
                    n++;
                    goto next;
                }
            }
            arr[n] = cur;
            n++;
        next:
            i++;
        }
        switch (dir) {
        case 0:
            for (j = 0; j != n; j++) {
                if (arr[j].c == self) {
                    break;
                }
                prev = arr[j].c;
            }
            if (prev == 0 && n != 0) {
                res = arr[n - 1].c;
            } else {
                res = prev;
            }
            break;
        case 1:
            for (j = 0; j != n; j++) {
                if (arr[j].c == self) {
                    break;
                }
            }
            j++;
            if (j >= n) {
                if (n != 0) {
                    res = arr[0].c;
                }
            } else {
                res = arr[j].c;
            }
            break;
        }
        for (i = 0; i < 9; i++) {
            if (res == &gBattleChars[i]) {
                break;
            }
        }
    } else {
        i = from;
    }
    return i;
}
/* Choose the next target to the left (dir 0) or right; kind: 1: dead ones, 0x10: all of them, 0x40:
 * party, 0x80: enemies. */
void targetMove(u8 from, s32 kind, u8 dir) {
    u16 m;
    s32 k = from;
    u8 f = kind;
    s32 i;

    if ((kind & 0xC0) == 0xC0) {
        m = gTakingPart & 0x1FF & gCanBeChosen;
    } else if (kind & 0x40) {
        m = gTakingPart & 7;
    } else {
        m = gTakingPart & 0x1F8 & gCanBeChosen;
    }
    if (!(f & 0x10)) {
        switch (dir) {
        case 0:
            while (1) {
                k = targetNextAround(k, 0, f);
                if (f & 1) {
                    m = 0;
                    if (hasFighterBit(gTakingPart, k) != 0 && ((gFighters[k].s.status & 0x80) || gFighters[k].c.hp == 0)) {
                        m = fighterBit(k);
                        break;
                    }
                } else if (fighterIsAlive(k) != 0 && gFighters[k].s.noTarget == 0) {
                    if (hasFighterBit(gTakingPart, k) != 0) {
                        m = fighterBit(k);
                    }
                    break;
                }
            }
            break;
        case 1:
            while (1) {
                k = targetNextAround(k, 1, f);
                if (f & 1) {
                    m = 0;
                    if (hasFighterBit(gTakingPart, k) != 0 && ((gFighters[k].s.status & 0x80) || gFighters[k].c.hp == 0)) {
                        m = fighterBit(k);
                        break;
                    }
                } else if (fighterIsAlive(k) != 0 && gFighters[k].s.noTarget == 0) {
                    if (hasFighterBit(gTakingPart, k) != 0) {
                        m = fighterBit(k);
                    }
                    break;
                }
            }
            break;
        }
    }
    fighterTurnTo(gBattle.fighter, k);
    gBattle.target = k;
    gBattle.targetBits = m;
    gBattle.targetKind = f & 0xF0;
    for (i = 0; i < 9; i++) {
        if (hasFighterBit(m, i) != 0) {
            gBattle.targetKind++;
        }
    }
    if (!(f & 0x10)) {
        targetFadeOthers();
    }
}

/* Choose a target to start with: the last one if it can still be chosen (kind as above, 2: the first
 * fighter, 4: itself). 1: nobody is dead. */
u8 targetChooseFirst(u8 kind, s32 b, u8 last, u8 show) {
    s32 i, k, lo, hi;
    s32 cnt = 0;
    u16 m, m2;
    u8 none = 0;

    gBattle.noTarget = 0;
    if ((kind & 0xC0) == 0xC0) {
        lo = 0;
        k = 2;
        m = gTakingPart & 0x1FF & gCanBeChosen;
        hi = 9;
        if (kind & 2) {
            k = -1;
        }
    } else if (kind & 4) {
        lo = 0;
        hi = 0;
        m = fighterBit(gBattle.fighter);
        k = gBattle.fighter;
    } else if (kind & 0x40) {
        lo = 0;
        hi = 3;
        m = 0;
        for (i = 0; i < 3; i++) {
            if (hasFighterBit(gTakingPart, i) != 0 && fighterIsAlive(i) != 0) {
                m |= fighterBit(i);
            }
        }
        k = -1;
    } else {
        lo = 3;
        hi = 9;
        m = gTakingPart & 0x1F8 & gCanBeChosen;
        k = 2;
        if (last != 0xFF) {
            k = last - 1;
        }
    }
    if (kind & 1) {
        m = 0;
        m2 = 0;
        for (i = 0; i < 3; i++) {
            if (hasFighterBit(gTakingPart, i) != 0 && ((gFighters[i].s.status & 0x80) || gFighters[i].c.hp == 0)) {
                m |= fighterBit(i);
            }
        }
        if (m == 0) {
            k = gBattle.fighter;
            none = 1;
            m = fighterBit(k);
        } else {
            for (i = 0; i < 3; i++) {
                if (hasFighterBit(m, i) != 0) {
                    k = i;
                    m2 |= fighterBit(i);
                    break;
                }
            }
        }
        if (!(kind & 0x10)) {
            m = m2;
        }
    } else if (!(kind & 4)) {
        while (1) {
            k++;
            if (k >= hi) {
                k = lo;
            }
            if (fighterIsAlive(k) != 0 && gFighters[k].s.noTarget == 0) {
                if (hasFighterBit(gTakingPart, k) != 0 && !(kind & 0x10)) {
                    m = fighterBit(k);
                }
                break;
            }
            cnt++;
            if (cnt >= 10) {
                gBattle.noTarget = 1;
                k = 0;
                m = 1;
                break;
            }
        }
    }
    fighterTurnTo(gBattle.fighter, k);
    gBattle.target = k;
    gBattle.targetBits = m;
    gBattle.targetKind = kind & 0xF0;
    for (i = 0; i < 9; i++) {
        if (hasFighterBit(m, i) != 0) {
            gBattle.targetKind++;
        }
    }
    if (show != 0 && !(kind & 0x10)) {
        targetFadeOthers();
    }
    return none;
}

/* Draw the marker above a target. */
void targetDrawMarker(MATRIX *m) {
    s32 dp, z, flag;
    s32 k, j;
    s32 col, i;
    s16 ox, oy;
    s32 abr;
    FontSprite *f;
    POLY_FT4 *p;
    SVECTOR **v;

    col = 0x80808080;
    ox = oy = 0;
    abr = 3;
    f = (FontSprite *)(gMarkerSprites[(gBattleFrame >> 2) & 3] + 4);
    SetRotMatrix(m);
    SetTransMatrix(m);
    v = gMarkerCorners;
    for (i = 0; i <= 0; i++) {
        p = (POLY_FT4 *)gPacket;
        gPacket = (u8 *)(p + 1);
        *(s32 *)&p->r0 = col;
        *(u32 *)&p->u0 = *(u32 *)&f->u;
        j = *(u16 *)&f->u;
        k = (*(u32 *)&f->w & 0xFFFF00FF) | (abr << 21);
        j += k;
        *(u32 *)&p->u1 = j;
        p->u2 = f->u;
        p->v2 = f->v + f->h;
        p->u3 = f->u + f->w;
        p->v3 = f->v + f->h;
        setPolyFT4(p);
        p->x0 = p->x2 = ox + f->x;
        p->x1 = p->x3 = ox + f->x + f->w;
        p->y0 = p->y1 = oy + f->y;
        p->y2 = p->y3 = oy + f->y + f->h;
        if (RotAverageNclip4(v[0], v[1], v[2], v[3], (s32 *)&p->x0, (s32 *)&p->x1, (s32 *)&p->x3, (s32 *)&p->x2, &dp, &z, &flag) > 0) {
            z >>= 2;
            if (z > 0 && z < 0x1000) {
                AddPrim(&gDrawBuffer->ot[z], p);
            }
        }
    }
}

/* The name of the target, and its HP and elements if they are known (0x400: seen through, 0x400000:
 * of the party). */
void targetDrawName(void) {
    u16 name[16];
    u16 *p;
    u8 *w;
    s32 ox;
    u16 *s;
    s32 n;
    s32 j;
    s32 i, x, off, c, f, x2;
    u8 one;
    Battle *q;

    one = 0;
    q = &gBattle;
    do { /* FAKE: only steers register allocation */
    } while (0);
    if ((q->targetKind & 0xF) == 1) {
        for (i = 0; i < 15; i++) {
            name[i] = gFighters[gBattle.target].nameGlyphs[i];
        }
        if (gBattleScripts->namesLettered == 0) {
            for (i = 0; i < 15; i++) {
                if (name[i] == 100) {
                    name[i] = 0;
                    name[i + 1] = 0;
                    break;
                }
            }
        }
        one = 1;
        s = name;
        n = 0;
    } else {
        if ((q->targetKind & 0xC0) == 0xC0) {
            off = 0;
        } else if (q->targetKind & 0x80) {
            off = 15;
        } else {
            off = 30;
        }
        for (i = 0; i < 15; i++) {
            name[i] = gTargetAllNames[off + i];
        }
        s = name;
        n = 0;
    }
    do {
    } while (s[n++]);
    fontSelect(4);
    do { /* FAKE: only steers register allocation */
        x = 0;
        i = 0;
        ox = 10;
        w = gGlyphWidths;
    again:
        p = &name[i];
        fontDrawPlain(x + ox, 0xA9, *p);
        if (*p) {
            x += w[*p - 0x5A];
        } else {
            x += 4;
        }
        i++;
        if (i < 15)
            goto again;
    } while (0);
    if (one) {
        if (gFighters[gBattle.target].s.status & 0x400) {
            fontSelect(0x10);
            fontDrawPlain(0xA, 0xB3, 0xC);
            if (!(gFighters[gBattle.target].s.status & 0x400000)) {
                fontDrawPlain(0x37, 0xBB, 0xB);
            }
            fontSelect(0x7C);
            fontDrawPlain(0x1E, 0xC5, gFighters[gBattle.target].c.sex >> 14);
            fontDrawPlain(0x30, 0xC6, 3);
            fontDrawPlain(0x48, 0xC5, gColorGlyphs[gColorNumber[gFighters[gBattle.target].c.element >> 2]]);
            if (gFighters[gBattle.target].s.status2 & 0x3F) {
                fontDrawPlain(0x50, 0xC5, gColorGlyphs[gColorNumber[gFighters[gBattle.target].s.status2 & 0x3F]]);
            }
        }
        if (gFighters[gBattle.target].s.status & 0x400000) {
            c = 0x808080;
            if (gFighters[gBattle.target].c.maxHp / 4 >= gFighters[gBattle.target].c.hp) {
                c = 0x4080;
            }
            if (gFighters[gBattle.target].c.maxHp / 8 >= gFighters[gBattle.target].c.hp) {
                c = 0x3080;
            }
            fontSelect(0x10);
            fontDrawColored(0x37, 0xBB, 0xB, c);
            splitDigits(gFighters[gBattle.target].c.hp);
            for (j = 0, f = 0; j < 6; j++) {
                if (gDigits[j + 3] != 0 || f != 0 || j == 5) {
                    fontDrawColored(j * 8 + 5, 0xBB, gDigits[j + 3] + 1, c);
                }
                f++;
            }
            splitDigits(gFighters[gBattle.target].c.maxHp);
            for (j = 0, f = 0, x2 = 0x3F0000; j < 6; j++) {
                if (gDigits[j + 3] != 0xFF || f != 0) {
                    fontDrawColored(x2 >> 16, 0xBB, gDigits[j + 3] + 1, c);
                    f++;
                    x2 += 0x80000;
                }
            }
        } else {
            /* "????/????" */
            fontSelect(4);
            for (j = 0; j < 4; j++) {
                fontDrawPlain(j * 6 + 0x1F, 0xBB, 5);
                fontDrawPlain(j * 6 + 0x3F, 0xBB, 5);
            }
        }
    }
    fontSelect(0x74);
    fontDraw(6, 0xA5, 3, 3, 0x80808080);
    if (gMonsterListStep == 0) {
        fontSelect(0x84);
        fontDrawPlain(0xF6, 0xE, gMiddleView + 5);
        fontDrawPlain(0xF6, 0xE, gButtonGlyphs[buttonForAction(2, 3)]);
    }
}

/* FAKE: gTargetPlace as a part of a bigger struct */
typedef struct {
    u8 pad0[8];
    VECTOR v;
} RotResult;
#define RESULT (*(RotResult *)((u8 *)&gTargetPlace - 8))
/* Show the targets that are chosen; gives their number less 1. */
s16 targetsShow(void) {
    MATRIX m, m2;
    SVECTOR r;
    SVECTOR *mark;
    MATRIX *bone;
    s32 flag;
    s32 i, n;

    memset(&r, 0, 8);
    targetDrawName();
    n = -1;
    if (gMiddleView != 1 || gBattle.cameraShot == 2) {
        PushMatrix();
        for (i = 0; i < 9; i++) {
            if (hasFighterBit(gBattle.targetBits, i)) {
                RotMatrixZYX_gte(&r, &m);
                getMark(gFighters[i].s.actor, 0xE, &mark, &bone);
                m.t[0] = gFighters[i].s.actor->pos.vx >> 12;
                m.t[1] = gFighters[i].s.actor->pos.vy >> 12;
                m.t[2] = gFighters[i].s.actor->pos.vz >> 12;
                SetRotMatrix(bone);
                SetTransMatrix(bone);
                n++;
                RotTrans(mark, &gTargetPlace, &flag);
                m.t[0] = RESULT.v.vx;
                m.t[1] = RESULT.v.vy;
                m.t[2] = RESULT.v.vz;
                CompMatrix(gActorCamera, &m, &m2);
                RotMatrixZYX_gte(&r, &m2);
                targetDrawMarker(&m2);
            }
        }
        PopMatrix();
        return n;
    }
}

/* A frame. */
void drawFrame(s16 x, s16 y, s16 w, s16 h, u8 color) {
    s32 i;
    LINE_F3 *p;

    for (i = 0; i < 2; i++) {
        p = (LINE_F3 *)gPacket;
        gPacket = (u8 *)(p + 1);
        SetLineF3(p);
        p->r0 = gFrameColors[color * 3];
        p->g0 = gFrameColors[color * 3 + 1];
        p->b0 = gFrameColors[color * 3 + 2];
        if (i != 0) {
            p->x0 = x;
            p->y0 = y;
            p->x1 = x;
            p->y1 = y + h - 1;
            p->x2 = x + w - 1;
            p->y2 = y + h - 1;
        } else {
            p->x0 = x;
            p->y0 = y;
            p->x1 = x + w - 1;
            p->y1 = y;
            p->x2 = x + w - 1;
            p->y2 = y + h - 1;
        }
        AddPrim(gDrawBuffer->ot2, p);
    }
}

/* A half transparent box. */
void drawShadeBox(s32 x, s32 y, s32 w, s32 h) {
    POLY_F4 *p = (POLY_F4 *)gPacket;
    DR_TPAGE *d;

    gPacket = (u8 *)(p + 1);
    SetPolyF4(p);
    setXYWH(p, x, y, w, h);
    p->r0 = 0x50;
    p->g0 = 0x50;
    p->b0 = 0x50;
    SetSemiTrans(p, 1);
    AddPrim(gDrawBuffer->ot2, p);
    d = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(d + 1);
    SetDrawTPage(d, 0, 0, 0x40);
    AddPrim(gDrawBuffer->ot2, d);
}

/* Use font i / 4. */
void fontSelect(u8 i) {
    Resource *font = gBattleFonts[i >> 2];

    gBattleFont = font;
    resourceData(font);
}

/* Draw sprite n of the font: ... */
void fontDraw(s16 x, s16 y, s32 n, s32 blend, s32 color) {
    shapeDrawResource(x, y, gBattleFont, n, gDrawBuffer->ot2, blend, color);
}

/* ... in front, ... */
void fontDrawInFront(s16 x, s16 y, s32 n, s32 blend, s32 color) {
    shapeDrawResource(x, y, gBattleFont, n, &gDrawBuffer->ot2[1], blend, color);
}

/* ... nowhere, ... */
void fontDrawNowhere(s16 x, s16 y, s32 n, s32 blend, s32 color) {
    s32 buf[8];

    shapeDrawResource(x, y, gBattleFont, n, buf, blend, color);
}

/* ... as it is, ... */
void fontDrawPlain(s16 x, s16 y, s32 n) {
    shapeDrawResource(x, y, gBattleFont, n, gDrawBuffer->ot2, 0, 0x80808080);
}

/* ... with a color. */
void fontDrawColored(s16 x, s16 y, s32 n, s32 color) {
    shapeDrawResource(x, y, gBattleFont, n, gDrawBuffer->ot2, 0, color);
}

/* Bits of fighters. */
u16 fighterBit(u8 i) {
    return gFighterBits[i];
}

/* All fighters but this one, as bits. */
u16 fighterBitsWithout(u8 i) {
    return ~gFighterBits[i];
}

/* Is the bit of this fighter set? */
u16 hasFighterBit(u16 m, u8 i) {
    return gFighterBits[i] & m;
}

/* Bits of a status. */
u32 statusBit(u8 i) {
    return gStatusBits[i];
}

/* All status bits but this one. */
u32 statusBitsWithout(u8 i) {
    return ~gStatusBits[i];
}

/* Is this status bit set? */
u32 hasStatusBit(u32 m, u8 i) {
    return m & gStatusBits[i];
}

/* The nine digits of a number, 0xFF for zeros in front. */
void splitDigits(u32 n) {
    u32 d = 100000000;
    s32 i;

    for (i = 0; i < 9; i++) {
        gDigits[i] = n / d;
        n = n % d;
        d /= 10;
    }
    for (i = 1; i < 9; i++) {
        if (gDigits[i] != 0) {
            if (gDigits[i - 1] == 0)
                gDigits[i - 1] = 0xFF;
            return;
        }
        gDigits[i - 1] = 0xFF;
    }
}

/* A sound of the menu. */
void menuSound(s32 sound) {
    Battle *d = &gBattle;
    u8 ok = 1;

    if (d->soundsOn == 0) {
        return;
    }
    if (d->running == 0) {
        return;
    }
    if (gBgDecoreOn) {
        ok = gEncounter != 0x1D8;
    }
    if (ok) {
        soundPlay(sound, 0x800000, 0x80, 0x7F);
    }
}

/* Turn the offsets of an archive into addresses. */
u32 archiveToPointers(u32 *p) {
    u32 n = p[0];
    u32 i;

    for (i = 0; i < n; i++) {
        p[i + 1] = (u32)p + p[i + 1];
    }
    return n;
}

/* Read the buttons. */
void readButtons(void) {
    s32 i;
    u32 a = gControllers->repeat;
    u32 b = gControllers->pressed;

    for (i = 0; i < 3; i++) {
        gBattleButtons[i] = 0;
        if (a & 0x2000) {
            gBattleButtons[i] = 1;
        } else if (a & 0x4000) {
            gBattleButtons[i] = 2;
        } else if (a & 0x8000) {
            gBattleButtons[i] = 3;
        } else if (a & 0x1000) {
            gBattleButtons[i] = 4;
        } else if (b & 0x20) {
            gBattleButtons[i] = 5;
        } else if (a & 0x40) {
            gBattleButtons[i] = 6;
        } else if (a & 0x10) {
            gBattleButtons[i] = 8;
        } else if (a & 0x80) {
            gBattleButtons[i] = 7;
        } else if (a & 8) {
            gBattleButtons[i] = 10;
        } else if (a & 0x400) {
            if (gDevMachine != 0) {
                gBattleButtons[i] = 13;
            } else {
                gBattleButtons[i] = 6;
            }
        } else if (a & 4) {
            gBattleButtons[i] = 9;
        } else if (a & 1) {
            gBattleButtons[i] = 11;
        } else if (a & 2) {
            gBattleButtons[i] = 12;
        } else if (a & 0x200) {
            if (gDevMachine != 0) {
                gBattleButtons[i] = 14;
            } else {
                gBattleButtons[i] = 5;
            }
        } else if (a & 0x800) {
            gBattleButtons[i] = 15;
        } else if (a & 0x100) {
            gBattleButtons[i] = 16;
        }
    }
    if (gButtonsWork == 0) {
        gBattleButtons[0] = 0;
        gBattleButtons[1] = 0;
    }
}

/* Text n of a kind: 2: help for elements, 4: their names, 6: monsters, ... */
char *archiveText(s32 kind, s32 n) {
    char *b;

    if (kind == 4) {
        u32 k = n - 0xC7;

        if (k < 3) {
            return gCombinedNames[k];
        }
    }
    b = (char *)&gTextArchive + gTextArchive.offsets[kind];
    return b + ((u16 *)b)[n];
}

/* Give a fighter its name; number: 1 for an A after it, 2: B, ... (letters start at 0x32: A to Z, a to z).
 * Character 1 is only called "Girl" (gGirlName) in place 0x186. */
void fighterSetName(u8 who, u8 n, u8 monster, u8 number) {
    u8 *nw;
    u8 b[0x16];
    s32 i, g;
    u8 *s;
    u8 go;
    u8 k;
    u32 v;

    for (i = 0; i < 0xB; i++) {
        gFighters[who].name[i] = 0;
        gFighters[who].nameGlyphs[i] = 0;
    }
    {
        u8 *w;

        for (i = 0x15, w = &b[0x15]; i >= 0; i--)
            *w-- = 0;
    }
    if (monster) {
        if (gEncounter != 0x1DD) {
            s = archiveText(6, n);
        } else {
            v = gFighters[who].c.portrait;
            if (v >= 0x2C)
                v = 0x2B;
            s = gSaveNames[v];
        }
        i = 0;
        while (*s) {
            gFighters[who].name[i] = b[i] = *s;
            s++;
            i++;
        }
        if (number) {
            b[i] = ' ';
            gFighters[who].name[i] = ' ';
            gFighters[who].name[i + 1] = b[i + 1] = number + 0x31;
        }
    } else {
        nw = gSaveNames[n];
        if (gFighters[who].c.portrait == 0x31 || gFighters[who].c.portrait == 0x33)
            nw = archiveText(1, 0x31);
        if (n == 1 && gEncounter == 0x186)
            nw = gGirlName;
        for (i = 0; i < 0xC; i++, nw++) {
            gFighters[who].name[i] = b[i] = *nw;
        }
    }
    i = 0;
    go = 1;
    g = 0;
    while (1) {
        if (*(volatile u8 *)&b[i] != 0) { /* FAKE: volatile keeps the second load */
            k = b[i];
        } else {
            go = 0;
        }
        if (!go)
            break;
        i++;
        gFighters[who].nameGlyphs[g] = gLetterGlyphs[k - ' '];
        g++;
    }
}

/* A stage of the menu without anything to do. */
void menuNothing(void) {
}

/* Nobody is half transparent any more. */
void targetFadeNobody(void) {
    s32 i;

    for (i = 0; i < 9; i++) {
        if (hasFighterBit(gTakingPart, i)) {
            gFighters[i].s.actor->flags &= 0xFFFD;
            if (gFighters[i].c.hp != 0 && !(gFighters[i].s.status & 0x80) && gFighters[i].s.hidden == 0) {
                gFighters[i].s.actor->flags &= 0xFFFC;
            }
        }
    }
}

/* The camera script stops, and nobody is half transparent any more. */
void targetLookEnd(void) {
    cameraScriptStop();
    targetFadeNobody();
}

#define copyXYZ(d, s) (d.vx = s.vx, d.vy = s.vy, d.vz = s.vz)

/* The camera while the player thinks. */
void menuCamera(void) {
    u8 unused1[8];
    SVECTOR eye, at, keepEye, keepAt;
    u8 unused2[40];
    CameraShot *p;
    FighterStates *c;
    u8 go;
    s32 time, a;

    if (cameraScriptRunning(0))
        return;
    if (timelineIsRunning(0))
        return;
    if (gFlashEndsNext) {
        flashMask0(0, 0, 0, -1, 10);
        flashMask1(0, 0, 0, -1, 10);
        gFlashEndsNext = 0;
    }
    p = gMenuCameraShots[gBattle.cameraShot];
    go = 1;
    if (gBattle.fighter == 0xFF)
        return;
    if (gBattle.cameraShot == 1 && gBattle.fighter == gBattle.target) {
        p = gMenuCameraShots[3];
    }
    if ((gBattle.cameraShot == 1 || gBattle.cameraShot == 2) && (gMiddleView == 0 || gBattle.cameraShot == 2)) {
        if (gMenuCameraMoved == 0) {
            /* let the script "zen0" say where to, and move there */
            copyXYZ(keepEye, gCameraPos);
            copyXYZ(keepAt, gCameraLookAt);
            cameraScriptStartByName(0x306E657A);
            copyXYZ(eye, gCameraPos);
            copyXYZ(at, gCameraLookAt);
            copyXYZ(gCameraPos, keepEye);
            copyXYZ(gCameraLookAt, keepAt);
            time = gCameraLensNew;
            cameraSetLens(gCameraLens);
            gCameraRoll = 0;
            cameraLook();
            cameraMoveTo(&eye, &at, time, 0x40);
            gMenuCameraMoved = 1;
            gCameraTarget = 0xFF;
        }
        p = gMenuCameraShots[2];
        go = 0;
    } else {
        cameraScriptEndByName(0);
        timelineEnd(0);
    }
    if (!go)
        return;
    gMenuCameraMoved = 0;
    if (p->off)
        return;
    if (gBattle.scriptTurn == 0xFF && (p->flags & 2))
        return;
    c = &gFighterStates[!(p->flags & 2) ? gBattle.fighter : gBattle.scriptTurn];
    a = (((c->s.angle + p->angle) & 0x3F) << 6) + gBattle.cameraTurn * p->turn;
    if (!(p->flags & 1)) {
        gCameraPos.vx = (c->s.actor->pos.vx - rcos(a) * p->distance) >> 12;
        gCameraPos.vy = c->s.actor->top + (c->s.actor->pos.vy >> 12) - 0x100;
        gCameraPos.vz = (c->s.actor->pos.vz + rsin(a) * p->distance) >> 12;
        c = &gFighterStates[!(p->flags & 2) ? gBattle.fighter : gBattle.scriptTurn];
    } else {
        c = &gFighterStates[gBattle.target];
    }
    if (!(p->flags & 1)) {
        if (p->mark == 0) {
            gCameraLookAt.vx = c->s.actor->pos.vx >> 12;
            gCameraLookAt.vy = (c->s.actor->pos.vy >> 12) + c->s.actor->top * 2 / 3;
            gCameraLookAt.vz = c->s.actor->pos.vz >> 12;
        } else {
            copyXYZ(gCameraLookAt, c->s.lookPoint);
        }
    }
    if (!(p->flags & 1)) {
        cameraSetLens(0x200);
        gCameraRoll = 0;
        charsSetFog(0);
        cameraLook();
        gCameraTarget = 0xFF;
    } else if (gCameraTarget != gBattle.target) {
        cameraLookFromTo(&gBattleChars[gBattle.fighter], &gBattleChars[gBattle.target], 0x14);
        gCameraTarget = gBattle.target;
    }
}

/* What the player chooses for fighter n, if it is the one that has the turn. The table gMenuActions has four functions for
 * each stage of the menu: attack, element, defend, run. */
void menuFighter(u8 n) {
    Battle *d;
    u8 s;
    u8 r;

    if (gPlayerLocked == 0) {
        d = &gBattle;
        s = d->menuMember;
        if (s == n) {
            if (d->running == 0) {
                d->cursorOn = 0;
                return;
            }
            if (gInterruptState == 1) {
                gInterruptState = 2;
            }
            if (d->enemyFirst != 0) {
                /* an enemy comes first */
                d->namedRow = 0xFF;
                d->helpedColumn = 0xFF;
                d->inCombo = 0;
                d->nameStep = 0;
                d->helpLines = 0;
                d->listX = 0x153;
                d->listState = 0;
                listMemoryFree();
                d->cursorOn = 0;
                gMenuWaits = 1;
                return;
            }
            if (gMenuWaits != 0) {
                menuSound(0x16);
                gMenuWaits = 0;
            }
            d->fighter = n;
            r = menuButtons(s);
            if (r == 0) {
                d->menuNext = 0;
                gMenuActions[d->menuPage * 4 + d->choice](d->choice);
                if (d->menuNext == 0)
                    return;
                d->menuMember = d->menuNext - 1;
            } else {
                d->menuMember = r - 1;
            }
        }
    }
}

/* The menu for one frame. */
void menuParty(void) {
    s32 i;

    if (gDevMachine && gBattleButtons[0] == 13) {
        /* only for the developers: stop the battle, and go on */
        Battle *d = &gBattle;
        u8 k;

        if (d->running) {
            d->running = 0;
            k = d->fighter;
            gHudBoxes[k].on = 0;
            gWindowStates[d->fighter] = 0;
            toolsNotify(1, k, d);
            gDisplayOn = 0;
        } else {
            d->running = 1;
            k = d->fighter;
            gHudBoxes[k].on = 1;
            gWindowStates[d->fighter] = 1;
            toolsNotify(3, k, d);
            gDisplayOn = 1;
        }
    }
    for (i = 0; i < 3; i++) {
        if (hasFighterBit(gTakingPart, i))
            menuFighter(i);
    }
}

/* The sign for the line of the menu that is chosen. */
void menuDrawChoice(void) {
    s32 n = gBattle.choice + 1;

    fontSelect(0);
    fontDraw(0x12C, 0x16, n, 2, 0x60606060);
}

/* The colors of the elements in the row that is chosen. */
void gridRowColors(void) {
    s32 c = 1;
    u8 f;
    Element *e;
    s32 i;
    Battle *d = &gBattle;

    if (d->listReady != 0) {
        switch (d->listState) {
        case 0:
            d->listFrom = d->gridFrom;
            if (d->listFrom == 0) {
                d->slideStep = 0;
            } else {
                d->slideStep = 0x3C;
            }
            d->listState = 3;
        case 3:
            c = 0;
            break;
        case 4:
            break;
        }
    }
    if (c) {
        for (i = 0; i < 10; i++) {
            d->columnFonts[i] = 0;
            if (gStartGrids[gBattle.fighter][d->gridRow * 10 + i] != 0) {
                s32 id = gStartGrids[gBattle.fighter][d->gridRow * 10 + i];

                e = &gBattleElements[id];
                if (id == 0x150) {
                    /* BUG: i is the column, not the fighter */
                    e->color = (e->color & 3) | (gFighters[i].c.element & 0xFC);
                }
                f = e->color & 0xFC;
                if ((e->color & 0xFC) == 0xFC) {
                    d->columnFonts[i] = gColorNumber[0x21];
                } else {
                    d->columnFonts[i] = gColorNumber[f >> 2];
                }
                if (gFighters[gBattle.fighter].gridState[d->gridRow * 10 + i] & 0x81) {
                    d->columnFonts[i] += 7;
                }
            }
        }
        d->listState = 2;
        d->listReady = 1;
        d->listChanged = 0;
        d->listFrom = d->gridFrom;
    }
}

/* Draw the element grid; one more column each frame. */
void gridDraw(void) {
    s32 i, j, k, t;
    s32 id;
    u8 c;
    Element *e;
    Battle *g = &gBattle;
    s32 b = gBattleFrame & 0x1F;

    if (g->listChanged != 0) {
        gridRowColors();
    }
    g->rowsShown++;
    if (g->rowsShown > 8) {
        do { /* FAKE: only steers register allocation */
            g->rowsShown = 8;
        } while (0);
    }
    for (i = 0; i < g->rowsShown; i++) {
        k = i > gFighters[gBattle.fighter].s.gridRow;
        for (j = 0; j < 10; j++) {
            if (gStartGrids[gBattle.fighter][i * 10 + j] != 0) {
                id = gStartGrids[gBattle.fighter][i * 10 + j];
                e = &gBattleElements[id];
                if ((e->color & 0xFC) == 0xFC) {
                    t = 0x21;
                } else {
                    t = (e->color & 0xFC) >> 2;
                }
                c = gElementFonts[t];
                if (c != 0) {
                    if (i == g->gridRow && b >= 0x10) {
                        c = 0x50;
                    }
                    fontSelect(c);
                    fontDraw(i * 0xF + 0xA0, j * 7 + 0x48, 1, k, 0x80808080);
                }
            }
        }
    }
}

/* Draw a letter of the small font into a picture of 16 x 11, color 1 << shift. */
void smallLetterToPicture(s32 letter, s32 shift, u16 *dst) {
    u8 *buf;
    u8 *p;
    u16 *s;
    s32 i;
    s32 j;
    s32 k;

    k = letter * 11;
    buf = memAlloc(0x100, 1, 3);
    p = buf;
    s = (u16 *)(gSmallFont + k * 2);
    for (i = 0; i < 16; i++, s++) {
        for (j = 15; j >= 8; j--) {
            *p++ = (*s >> j) & 1;
        }
        for (j = 7; j >= 0; j--) {
            *p++ = (*s >> j) & 1;
        }
    }
    for (i = 0; i < 11; i++) {
        for (j = 0; j < 16; j++) {
            dst[i * 4 + j / 4] |= buf[i * 16 + j] << ((j % 4) * 4 + shift);
        }
    }
    memFree(buf);
}

/* Draw a text of an element into the video memory, line y: its name (12 letters) or its help (24). Four
 * letters share a picture, a bit of each pixel for each; the palette shows the right one. Gives the
 * width of the text. */
u8 smallTextToVram(s32 str, u16 *a, u16 *b, s32 y, u8 name, u16 *c, u16 *d, u16 *e, u16 *f) {
    RECT r;
    s32 x, n, i, j, ch;
    u8 help, go, total;
    u8 *s;

    total = 0;
    bzero(gSmallTextRow, 0x10);
    help = name ^ 1;
    if (name == 0) {
        n = 6;
        s = archiveText(2, str);
    } else {
        n = 3;
        s = archiveText(4, str);
    }
    for (i = 0; i < n; i++) {
        j = 0;
        go = 1;
        if (str != 0) {
            while (go && j < 4) {
                if (*s >= ' ') {
                    ch = *s++ - ' ';
                    switch (i) {
                    case 0:
                        smallLetterToPicture(ch, j, a);
                        total += gLetterWidths[ch];
                        break;
                    case 1:
                        smallLetterToPicture(ch, j, b);
                        total += gLetterWidths[ch];
                        break;
                    case 2:
                        smallLetterToPicture(ch, j, c);
                        total += gLetterWidths[ch];
                        break;
                    case 3:
                        smallLetterToPicture(ch, j, d);
                        total += gLetterWidths[ch];
                        break;
                    case 4:
                        smallLetterToPicture(ch, j, e);
                        total += gLetterWidths[ch];
                        break;
                    case 5:
                        smallLetterToPicture(ch, j, f);
                        total += gLetterWidths[ch];
                        break;
                    }
                    j++;
                } else {
                    go = 0;
                }
            }
        }
        x = help * 32 + 0x2C0;
        r.x = i * 4 + x;
        r.y = y * 12 + 0x100;
        r.w = 4;
        r.h = 12;
        switch (i) {
        case 0:
            LoadImage(&r, a);
            break;
        case 1:
            LoadImage(&r, b);
            break;
        case 2:
            LoadImage(&r, c);
            break;
        case 3:
            LoadImage(&r, d);
            break;
        case 4:
            LoadImage(&r, e);
            break;
        case 5:
            LoadImage(&r, f);
            break;
        }
    }
    return total;
}

/* The same as smallTextToVram. */
void smallTextToVram2(s32 str, u16 *a, u16 *b, s32 y, u8 name, u16 *c, u16 *d, u16 *e, u16 *f) {
    smallTextToVram(str, a, b, y, name, c, d, e, f);
}

/* The same with the memory of the help texts. */
u8 smallTextToVram3(s32 str, u16 *a, u16 *b, s32 y, u8 name, u16 *c) {
    smallTextToVram(str, a, b, y, name, c, gHelpMemory1[0], gHelpMemory2[0], gHelpMemory3[0]); /* BUG: no return, but the value is still there */
}

/* The names of the row that is chosen, three each frame. */
void gridRowNames(void) {
    Battle *g = &gBattle;
    s32 i, a, b, t;

    if (g->gridRow != g->namedRow) {
        switch (g->nameStep) {
        case 0:
            a = 0;
            b = 3;
            break;
        case 1:
            a = 3;
            b = 6;
            break;
        case 2:
            a = 6;
            b = 9;
            break;
        case 3:
            a = 9;
            b = 10;
            break;
        }
        for (i = a; i < b; i++) {
            gTextMemory1[i] = memAlloc(0x100, 1, 3);
            gTextMemory2[i] = memAlloc(0x100, 0, 3);
            gTextMemory3[i] = memAlloc(0x100, 0, 3);
            bzero(gTextMemory1[i], 0x100);
            bzero(gTextMemory2[i], 0x100);
            bzero(gTextMemory3[i], 0x100);
            g->countX[i] = g->nameX[i] = smallTextToVram3(gStartGrids[gBattle.fighter][g->gridRow * 10 + i], gTextMemory1[i], gTextMemory2[i], i, 1, gTextMemory3[i]);
            t = 0x30 - g->nameX[i] / 2;
            g->nameX[i] = t;
            t += 0xC;
            g->countX[i] += t;
        }
        for (i = a; i < b; i++) {
            memFree(gTextMemory1[i]);
            memFree(gTextMemory2[i]);
            memFree(gTextMemory3[i]);
        }
        if (++g->nameStep == 4) {
            g->nameStep = 0;
            g->namedRow = g->gridRow;
            DrawSync(0);
        }
    }
}

/* The help for the element that is chosen: three lines, one each frame. */
void gridHelp(void) {
    s32 n, i, x;
    u8 *str;
    SPRT *p;
    DR_TPAGE *d;
    Battle *q = &gBattle;

    if (q->listState == 0) {
        if (q->helpedColumn != q->line && q->gridRow == q->namedRow) {
            n = q->helpLines;
            gTextMemory1[n + 11] = memAlloc(0x100, 1, 3);
            gTextMemory2[n + 11] = memAlloc(0x100, 0, 3);
            gTextMemory3[n] = memAlloc(0x100, 1, 3);
            gHelpMemory1[n] = memAlloc(0x100, 1, 3);
            gHelpMemory2[n] = memAlloc(0x100, 1, 3);
            gHelpMemory3[n] = memAlloc(0x100, 1, 3);
            bzero(gTextMemory1[n + 11], 0x100);
            bzero(gTextMemory2[n + 11], 0x100);
            bzero(gTextMemory3[n], 0x100);
            bzero(gHelpMemory1[n], 0x100);
            bzero(gHelpMemory2[n], 0x100);
            bzero(gHelpMemory3[n], 0x100);
            smallTextToVram2(gStartGrids[q->fighter][q->gridRow * 10 + q->line] * 3 + n, gTextMemory1[n + 11], gTextMemory2[n + 11], n, 0, gTextMemory3[n], gHelpMemory1[n], gHelpMemory2[n], gHelpMemory3[n]);
            DrawSync(0);
            memFree(gTextMemory1[n + 11]);
            memFree(gTextMemory2[n + 11]);
            memFree(gTextMemory3[n]);
            memFree(gHelpMemory1[n]);
            memFree(gHelpMemory2[n]);
            memFree(gHelpMemory3[n]);
            q->helpedColumn = 0xFF;
            q->helpLines++;
            if (q->helpLines >= 3) {
                q->helpedColumn = q->line;
            }
        }
        for (n = 0; n < q->helpLines; n++) {
            str = archiveText(2, gStartGrids[gBattle.fighter][q->gridRow * 10 + gBattle.line] * 3 + n);
            x = 0;
            for (i = 0; i < 0x18; i++) {
                p = (SPRT *)gPacket;
                gPacket = (u8 *)(p + 1);
                setSprt(p);
                p->r0 = 0x80;
                p->g0 = 0x80;
                p->b0 = 0x80;
                p->x0 = x + 0x93;
                p->y0 = n * 13 + 0x10;
                p->w = 0xC;
                p->h = 0xC;
                p->u0 = i / 4 * 16 - 0x80;
                p->v0 = n * 12;
                p->clut = GetClut(i % 4 * 16 + 0x100, 0xFF);
                AddPrim(gDrawBuffer->ot2, p);
                x += gLetterWidths[*str - ' '];
                str++;
                d = (DR_TPAGE *)gPacket;
                gPacket = (u8 *)(d + 1);
                setDrawTPage(d, 0, 0, GetTPage(0, 0, 0x2C0, 0x100));
                AddPrim(gDrawBuffer->ot2, d);
            }
        }
        fontSelect(0x70);
        fontDraw(0x136, 0xA, 1, 3, 0x80808080);
    }
}
/* The signs of what is wrong with a fighter; side 1: for the target. */
void drawStatusSigns(u32 status, s32 side) {
    if (status) {
        u32 mask = 0x33377339;
        s32 i, k, n;

        fontSelect(0x78);
        i = 0;
        n = 7;
        for (k = i; i < 32; i++) {
            if (hasStatusBit(mask, i)) {
                if (hasStatusBit(status, i)) {
                    fontDrawPlain(gStatusSignsX[(u8)side * 2 + k / 9], gStatusSignsY[k], n);
                    k++;
                }
                n++;
            }
        }
    }
}

/* Those of who has the turn, ... */
void drawFighterStatus(void) {
    drawStatusSigns(gFighters[gBattle.fighter].s.status & 0x22166139, 0);
}

/* ... and of the target. */
void drawTargetStatus(void) {
    drawStatusSigns(gFighters[gBattle.target].s.status & 0x22166139, 1);
}

/* The four lines of the menu. 0: attack, element, ..., 1: weak, medium, strong, element. */
void menuDrawLines(u8 menu) {
    s32 t[4];
    s32 i;
    u8 none = 1;
    u32 m;
    s16 h;

    gMenuLineColors[0] = gMenuLineColors[1] = gMenuLineColors[2] = gMenuLineColors[3] = 0x808080;
    t[0] = t[1] = t[2] = t[3] = 0;
    switch (menu) {
    case 0:
        if (gFighters[gBattle.fighter].s.stamina == 0) {
            gMenuLineColors[0] = 0x40404040;
        }
        if (gFighters[gBattle.fighter].s.gridRow >= 0 && gFighters[gBattle.fighter].s.stamina != 0) {
            gMenuLineColors[1] = 0x80808080;
        } else {
            gMenuLineColors[1] = 0x40404040;
        }
        if (gFighters[gBattle.fighter].s.gridRow >= 0) {
            for (i = 0; i < (gFighters[gBattle.fighter].s.gridRow + 1) * 10; i++) {
                if (gStartGrids[gBattle.fighter][i] != 0 && !(gFighters[gBattle.fighter].gridState[i] & 0x40)) {
                    none = 0;
                    break;
                }
            }
        }
        if (none) {
            gMenuLineColors[1] = 0x40404040;
        }
        t[0] = 1;
        t[1] = 2;
        t[2] = 3;
        t[3] = 4;
        break;
    case 1:
        m = -1;
        if (gFighters[gBattle.fighter].s.status2 & STATUS2_VIGORA) {
            m = 0xFFFFFF00;
        }
        h = gFighters[gBattle.fighter].s.stamina;
        if (gFighters[gBattle.fighter].s.status & STATUS_FATIGUE) {
            for (i = 0; i < 3; i++) {
                if (h < gAttackLevels[i]) {
                    gMenuLineColors[i] = m & 0x40404040;
                } else if (h < gAttackLevels[i] + 0xC) {
                    gMenuLineColors[i] = m & 0x8080;
                } else {
                    gMenuLineColors[i] = m & 0x80808080;
                }
            }
        } else {
            h = h / 10 * 4;
            gMenuLineColors[0] = gStaminaColors[h] & m;
            gMenuLineColors[1] = gStaminaColors[h + 1] & m;
            gMenuLineColors[2] = gStaminaColors[h + 2] & m;
        }
        if (gFighters[gBattle.fighter].s.gridRow >= 0 && gFighters[gBattle.fighter].s.stamina != 0) {
            gMenuLineColors[3] = 0x80808080;
        } else {
            gMenuLineColors[3] = 0x40404040;
        }
        if (gFighters[gBattle.fighter].s.gridRow >= 0) {
            for (i = 0; i < (gFighters[gBattle.fighter].s.gridRow + 1) * 10; i++) {
                if (gStartGrids[gBattle.fighter][i] != 0 && !(gFighters[gBattle.fighter].gridState[i] & 0x40)) {
                    none = 0;
                    break;
                }
            }
        }
        if (none) {
            gMenuLineColors[3] = 0x40404040;
        }
        t[0] = 7;
        t[1] = 8;
        t[2] = 9;
        t[3] = 2;
        break;
    }
    fontSelect(4);
    for (i = 0; i < 4; i++) {
        fontDraw(gBattleMenuX + 0xC, gBattleMenuY + 0xFFD6 + i * 10, t[i], 0, gMenuLineColors[i]);
    }
}

/* The chances to hit beside the three attacks. */
void menuDrawChances(void) {
    s32 i, v;

    fontSelect(4);
    for (i = 0; i < 3; i++) {
        v = gBattle.chances[i];
        if (v >= 100) {
            v = 99;
        }
        splitDigits(v);
        if (gDigits[7] != 0) {
            fontDraw(gBattleMenuX + 0x1F, gBattleMenuY - 0x2A + i * 10, gDigits[7] + 0x65, 0, gMenuLineColors[i]);
        }
        fontDraw(gBattleMenuX + 0x26, gBattleMenuY - 0x2A + i * 10, gDigits[8] + 0x65, 0, gMenuLineColors[i]);
    }
    fontDraw(gBattleMenuX + 0x34, gBattleMenuY - 0x2A, 0xA, 0, 0x808080);
}

/* Draw what belongs to the stage of the menu. */
void menuDraw(void) {
    u8 ok = 1;

    gBattle.cursorOn = 0;
    if (gBattle.running != 0 && gBattle.enemyFirst == 0) {
        if (gControllers->held & 0x100) {
            ok = gEffectRuns == 0;
        }
        if (ok) {
            switch (gBattle.menuPage) {
            case 1:
                menuDrawLines(0);
                gBattle.cursorOn = 1;
                menuDrawChoice();
                drawFighterStatus();
                gBattle.rowsShown = 0;
                break;
            case 2:
                switch (gBattle.choice) {
                case 0:
                    targetsShow();
                    drawTargetStatus();
                    break;
                case 1:
                    gridDraw();
                    gridRowNames();
                    gridHelp();
                    break;
                }
                break;
            case 3:
                switch (gBattle.choice) {
                case 0:
                    menuDrawLines(1);
                    menuDrawChances();
                    gBattle.cursorOn = 1;
                    break;
                case 1:
                    if (((s32 (*)(void))targetsShow)() == 0) { /* FAKE: declared s32 where it was used */
                        drawTargetStatus();
                    }
                    break;
                }
                break;
            }
        }
    }
}

/* Write the name of the element that is used now into the video memory; player: 0: of an enemy. */
void elementNameToVram(u8 player) {
    Battle *d;
    u16 n = gBattle.element;
    u8 w;

    d = &gBattle;
    gElementNameOfPlayer = player;
    gTextMemory1[0] = memAlloc(0x100, 1, 3);
    gTextMemory2[0] = memAlloc(0x100, 0, 3);
    gTextMemory3[0] = memAlloc(0x100, 0, 3);
    bzero(gTextMemory1[0], 0x100);
    bzero(gTextMemory2[0], 0x100);
    bzero(gTextMemory3[0], 0x100);
    if (player == 0) {
        Element *e = &gBattleElements[d->element];

        if (e->effect == 5) {
            n = 0x1FF;
        }
    }
    d->countX[0] = d->nameX[0] = smallTextToVram3(n, gTextMemory1[0], gTextMemory2[0], 0, 1, gTextMemory3[0]);
    w = d->nameX[0];
    d->nameX[0] = 0x30 - (w >> 1);
    d->countX[0] = d->countX[0] + 0xC + d->nameX[0];
    DrawSync(0);
    memFree(gTextMemory1[0]);
    memFree(gTextMemory2[0]);
    memFree(gTextMemory3[0]);
}

/* Draw it, with its shadow and how many levels up or down it is. */
void drawElementName(s32 n, u8 now) {
    u8 f[16];
    s32 x, u;
    u8 *str;
    SPRT *p, *o;
    s32 i;
    DR_TPAGE *d;
    Element *t;
    u16 id;
    Battle *g;

    x = 0;
    id = gBattle.element;
    f[n] = 0;
    g = &gBattle;
    if (gElementNameOfPlayer != 0 && (gFighters[g->fighter].gridState[gGridPlace] & 0x700) && (gFighters[g->fighter].gridState[gGridPlace] & 0xE)) {
        fontSelect(0xA8);
        fontDrawPlain(g->listX + g->countX[n] - 6, g->listY + 4, (gFighters[g->fighter].gridState[gGridPlace] >> 15) + 1);
        splitDigits((gFighters[g->fighter].gridState[gGridPlace] & 0x700) >> 8);
        fontDrawPlain(g->listX + g->countX[n], g->listY + 4, gDigits[8] + 2);
        f[n] = 1;
    }
    if (now == 0) {
        str = archiveText(4, gStartGrids[gBattle.fighter][gGridPlace]);
    } else {
        if (gHitWho >= 3) {
            t = &gBattleElements[id];
            if (t->effect == 5) {
                id = 0x1FF;
            }
        }
        str = archiveText(4, id);
    }
    for (i = 0; i < 12; i++) {
        p = (SPRT *)gPacket;
        gPacket = (u8 *)(p + 1);
        setSprt(p);
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->x0 = g->listX + x + (g->nameX[n] + 0xC) - f[n] * 6;
        p->y0 = g->listY + 2;
        p->w = 0xC;
        p->h = 0xC;
        u = i % 4 * 16;
        p->u0 = i / 4 * 16;
        p->v0 = 0xE0;
        p->clut = GetClut(u + 0x100, 0xFF);
        AddPrim(gDrawBuffer->ot2, p);
        o = p;
        p = (SPRT *)gPacket;
        gPacket = (u8 *)(p + 1);
        memmove(p, o, sizeof(SPRT));
        p->x0 = g->listX + x + (g->nameX[n] + 0xD) - f[n] * 6;
        p->y0 = g->listY + 3;
        p->clut = GetClut(u + 0x140, 0xFF);
        AddPrim(gDrawBuffer->ot2, p);
        x += gLetterWidths[*str - ' '];
        str++;
    }
    d = (DR_TPAGE *)gPacket;
    gPacket = (u8 *)(d + 1);
    setDrawTPage(d, 0, 0, GetTPage(0, 0, 0x200, 0));
    AddPrim(gDrawBuffer->ot2, d);
}

/* The element that is used now, in its box. */
void drawUsedElement(void) {
    if (gUsedElementShown) {
        Battle *d = &gBattle;
        u8 k;

        d->listX = 8;
        d->listY = 0x16;
        if (d->color)
            drawElementName(0, 1);
        if (d->isTech) {
            fontSelect(0xB4);
            fontDrawPlain(8, 0x16, 1);
        } else {
            k = d->color;
            if (k == 0x3F)
                k = 0x21;
            if (k) {
                fontSelect(gColorNumber[k] * 4 + 0x14);
                fontDrawPlain(8, 0x16, 3);
            }
        }
    }
}

/* Copy name n of the list to where drawElementName looks for it. */
void listNameCopy(u8 n) {
    RECT r;

    if (gListNameWanted) {
        r.x = 0x2C0;
        r.y = n * 12 + 0x100;
        r.w = 0xC;
        r.h = 0xC;
        MoveImage(&r, 0x200, 0xE0);
        gListNameWanted = 0;
    }
    DrawSync(0);
}

/* Everything for one frame. */
void battleFrame(void) {
    frameBegin();
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    asm("lui $v1,0x1f80\nori $v1,$v1,0x3fc\naddu $t0,$v1,$zero\nsw $sp,0($t0)\naddiu $t0,$t0,-4\naddu $sp,$t0,$zero"); /* FAKE: SetStack(0x1F8003FC) */
    drawPanels();
    menuCamera();
    ResetStack();
    frameEnd();
}

/* Go on for n tenths of ... */
void battleFrames(s32 n) {
    gWaitFrames = (s16)n * 10;
    frameEnd();
    while (gWaitFrames != 0) {
        battleFrame();
    }
    frameBegin();
    SetStack(0x1F8003FC);
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    drawPanels();
    ResetStack();
    asm("nop"); /* the assembler put it in: the next instruction uses $29 */
}

#define hudTag(p) ((OT_TAG *)(p))
#define addHud(type)                                \
    {                                               \
        u8 *p = gHudPacket;                         \
        gHudPacket += sizeof(type);                 \
        hudTag(p)->addr = hudTag(gDisplayOt)->addr; \
        hudTag(gDisplayOt)->addr = (u32)p;          \
    }

/* Every time the screen is sent to the TV: stop the drawing of the battle, draw the display into the
 * picture that is shown, and let it go on. So the menu runs at full speed when the battle does not. */
void displayDraw(void) {
    u8 ok = 1;
    s32 rest, t, u;
    RECT r;

    (&gBattleFrame)[0]++;
    (&gBattleFrame)[1]++;
    (&gBattleFrame)[2]++;
    (&gBattleFrame)[3]++;
    rest = BreakDraw();
    if (rest == -1)
        return;
    while (IsIdleGPU(1) == 1)
        ;
    t = gHudPackets;
    if (gHudPacketHalf == t)
        t += 0x4B0;
    gHudPacketHalf = t;
    u = gListMemory;
    gHudHalfOdd = !gHudHalfOdd;
    if (gListPacketHalf == u)
        u += 0x2580;
    gListPacketHalf = u;
    gListHalfOdd = !gListHalfOdd;
    ClearOTag(gDisplayOt, 2);
    gHudPacket = (u8 *)gHudPacketHalf;
    gListPacket = (u8 *)gListPacketHalf;
    drawContinueWindow(gDisplayOt, rest);
    SetDrawArea((DR_AREA *)gHudPacket, &gDrawnArea);
    addHud(DR_AREA);
    SetDrawOffset((DR_OFFSET *)gHudPacket, (u16 *)&gDrawnArea);
    addHud(DR_OFFSET);
    if (gDisplayOn) {
        if ((gControllers->held & 0x100) && gEffectRuns)
            ok = 0;
        if (ok)
            displayStep();
    }
    SetDrawArea((DR_AREA *)gHudPacket, &gShownArea);
    addHud(DR_AREA);
    SetDrawOffset((DR_OFFSET *)gHudPacket, (u16 *)&gShownArea);
    addHud(DR_OFFSET);
    if (gListMemoryThere) {
        r.x = 0;
        r.y = 0;
        r.w = 0x400;
        r.h = 0x200;
        SetDrawMode((DR_MODE *)gHudPacket, 0, 0, GetTPage(0, 0, 0, 0), &r);
        addHud(DR_MODE);
    }
    while (IsIdleGPU(1) == 1)
        ;
    ContinueDraw(gDisplayOt, rest);
}

/* Keep the picture behind the ten lines of the element list. */
void listKeepBackground() {
    s32 i;
    Battle *p;

    if (gBackgroundReady != 0) {
        p = &gBattle;
        for (i = 0; i < 10; i++) {
            if (p->columnFonts[i] != 0) {
                gBattle.r[i].x = gShownArea.x + gListSlideBackX[p->slideStep];
                gBattle.r[i].y = gShownArea.y + i * 15 + 0x3C;
                gBattle.r[i].w = gListSlideBackW[p->slideStep];
                gBattle.r[i].h = 0x10;
                MoveImage2(&gBattle.r[i], 0x1C0, i * 16 + 0x100);
            }
        }
        gBackgroundReady = 0;
    }
}

/* Where palette j of group n is: four next to each other, 64 for each group. */
static __inline__ s32 clutX(s32 j, s32 n) {
    s32 a = j % 4 * 16;
    s32 b = n * 64;

    b += 0x100;
    return a + b;
}

/* The ten names of the list, how often each can still be used, and the levels up or down. */
void listDrawNames(void) {
    u8 used[16];
    s32 i, j, x, sel, b;
    u32 col, f, k, e;
    Battle *g = &gBattle;
    s16 c;
    u8 *s;
    SPRT *p, *q;
    DR_TPAGE *m;

    if (g->namedRow != g->gridRow)
        return;
    for (i = 0; i < 10; i++) {
        used[i] = 0;
        f = gFighters[gBattle.fighter].gridState[g->gridRow * 10 + i];
        if (f & 0x10) {
            e = gFighters[gBattle.fighter].gridSave[g->gridRow * 10 + i];
            if (!(e & 1)) {
                c = gSave.gridUses[e >> 1] & 7;
            } else {
                c = (gSave.gridUses[e >> 1] & 0x70) >> 4;
            }
            displayFontDraw(g->listX + 0x72, i * 15 + 0x3F, gDisplayFonts[0x12], 10, 0, 0x80808080, 0);
            displayFontDraw(g->listX + 0x78, i * 15 + 0x3F, gDisplayFonts[0x12], c + 11, 0, 0x80808080, 0);
        }
        k = f & 0x700;
        if (k && gStartGrids[gBattle.fighter][g->gridRow * 10 + i] && !(f & 0x40) && (f & 0xE)) {
            col = 0x80808080;
            if (f & 0x81) {
                col = 0x40404040;
            }
            displayFontDraw(g->listX + g->countX[i] - 6, i * 15 + 0x40, gDisplayFonts[0x12], (b = f & 0x8000, b = b != 0) + 1 /* FAKE */, 0, col, 0);
            displayFontDraw(g->listX + g->countX[i], i * 15 + 0x40, gDisplayFonts[0x12], (k >> 8) + 2, 0, col, 0);
            used[i] = 1;
        }
    }
    for (i = 0; i < 10; i++) {
        x = 0;
        sel = ((gFighters[gBattle.fighter].gridState[g->gridRow * 10 + i] & 0xC1) != 0) * 2;
        s = archiveText(4, gStartGrids[gBattle.fighter][g->gridRow * 10 + i]);
        for (j = 0; j < 12; j++) {
            p = (SPRT *)gListPacket;
            gListPacket += sizeof(SPRT);
            setSprt(p);
            p->r0 = 0x80;
            p->g0 = 0x80;
            p->b0 = 0x80;
            p->x0 = g->listX + x + (g->nameX[i] + 12) - used[i] * 6;
            p->y0 = i * 15 + 0x3E;
            p->w = 12;
            p->h = 12;
            p->u0 = j / 4 * 16;
            p->v0 = i * 12;
            p->clut = GetClut(clutX(j, sel), 0xFF);
            AddPrim(gDisplayOt, p);
            q = (SPRT *)gListPacket;
            gListPacket += sizeof(SPRT);
            memmove(q, p, sizeof(SPRT));
            q->x0 = g->listX + x + (g->nameX[i] + 13) - used[i] * 6;
            q->y0 = i * 15 + 0x3F;
            q->clut = GetClut(clutX(j, sel + 1), 0xFF);
            AddPrim(gDisplayOt, q);
            x += gLetterWidths[*s++ - ' '];
        }
    }
    m = (DR_TPAGE *)gListPacket;
    gListPacket += sizeof(DR_TPAGE);
    setlen(m, 1);
    m->code[0] = (GetTPage(0, 0, 0x2C0, 0x100) & 0x9FF) | 0xE1000000;
    AddPrim(gDisplayOt, m);
}

/* The one that has been chosen, while it moves to the top. */
void listDrawChosen(s32 n) {
    u8 f[16];
    s32 x;
    s32 u;
    u8 *str;
    SPRT *p;
    SPRT *o;
    s32 i;
    DR_TPAGE *d;
    Battle *g;

    x = 0;
    f[n] = 0;
    g = &gBattle;
    if ((gFighters[g->fighter].gridState[g->gridRow * 10 + n] & 0x700) && (gFighters[g->fighter].gridState[g->gridRow * 10 + n] & 0xE)) {
        i = 0x80808080;
        displayFontDraw(g->listX + g->countX[n] - 6, g->listY + 4, gDisplayFonts[0x12], (gFighters[g->fighter].gridState[g->gridRow * 10 + n] >> 15) + 1, 0, i, 0);
        displayFontDraw(g->listX + g->countX[n], g->listY + 4, gDisplayFonts[0x12], ((gFighters[g->fighter].gridState[g->gridRow * 10 + n] & 0x700) >> 8) + 2, 0, i, 0);
        f[n] = 1;
    }
    str = archiveText(4, gStartGrids[gBattle.fighter][g->gridRow * 10 + n]);
    for (i = 0; i < 12; i++) {
        p = (SPRT *)gListPacket;
        gListPacket = (u8 *)(p + 1);
        setSprt(p);
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->x0 = g->listX + x + (g->nameX[n] + 0xC) - f[n] * 6;
        p->y0 = g->listY + 2;
        p->w = 0xC;
        p->h = 0xC;
        u = i % 4 * 16;
        p->u0 = i / 4 * 16;
        p->v0 = 0xE0;
        p->clut = GetClut(u + 0x100, 0xFF);
        AddPrim(gDisplayOt, p);
        o = p;
        p = (SPRT *)gListPacket;
        gListPacket = (u8 *)(p + 1);
        memmove(p, o, sizeof(SPRT));
        p->x0 = g->listX + x + (g->nameX[n] + 0xD) - f[n] * 6;
        p->y0 = g->listY + 3;
        p->clut = GetClut(u + 0x140, 0xFF);
        AddPrim(gDisplayOt, p);
        x += gLetterWidths[*str - ' '];
        str++;
    }
    d = (DR_TPAGE *)gListPacket;
    gListPacket = (u8 *)(d + 1);
    setDrawTPage(d, 0, 0, GetTPage(0, 0, 0x200, 0));
    AddPrim(gDisplayOt, d);
}

extern s16 gBattleLine; /* FAKE: is gBattle.h106 */
/* The element list; listState: 2, 1: comes in, 0: there, 3: goes, 4: gone. */
void listMove(void) {
    RECT r;
    s32 i, c;
    Battle *p;

    listKeepBackground(0);
    p = &gBattle;
    p->chosenStep = 0;
    switch (p->listState) {
    case 0:
    case 4:
        listDrawNames();
        break;
    case 2:
        p->listFrom = p->gridFrom;
        if (p->listFrom != 0) {
            p->slideStep = 0x14;
        } else {
            p->slideStep = 0x28;
        }
        p->listState = 1;
    case 1:
        p->listX = gListSlideX[p->slideStep];
        p->slideStep++;
        if (gListSlideX[p->slideStep] == 0) {
            p->listState = 0;
        }
        break;
    case 3:
        p->listX = gListSlideX[p->slideStep];
        p->slideStep++;
        if (gListSlideX[p->slideStep] == 0) {
            p->listState = 4;
        }
        break;
    }
    for (i = 0; i < 10; i++) {
        if (p->columnFonts[i] != 0) {
            r.x = 0x1C0;
            r.y = i * 16 + 0x100;
            r.w = p->r[i].w;
            r.h = p->r[i].h;
            if (p->r[i].x < 0x140) {
                if (p->r[i].x + r.w >= 0x140) {
                    r.w = 0x140 - p->r[i].x;
                }
            } else {
                if (p->r[i].x + r.w >= 0x280) {
                    r.w = 0x280 - p->r[i].x;
                }
            }
            MoveImage2(&r, p->r[i].x, p->r[i].y);
            if (p->listState == 0 && gBattleLine == i) {
                if (++gListBlinkFrames >= 4) {
                    gListBlinkFrames = 0;
                    p->blinkStep++;
                }
                if (p->blinkStep >= 4) {
                    p->blinkStep = 0;
                }
                c = gListBlinkSprites[p->blinkStep];
            } else {
                c = gListSlideSprites[p->slideStep];
            }
            displayFontDraw(p->listX, i * 15 + 0x3C, gDisplayFonts[p->columnFonts[i]], c, 0, 0x808080, 0);
        }
    }
}

/* FAKE: alignment word after the jump table */
const s32 jtbl_800A3BA4_pad = 0;

/* An element has been chosen: the others go, it moves to the top. */
void listChosenMove(void) {
    s32 i, n;
    Battle *g = &gBattle;
    u8 k;
    s32 unused[2];

    if (g->chosenStep != 3) {
        listKeepBackground(1);
    }
    switch (g->chosenStep) {
    case 0:
        g->blinkStep++;
        if (g->blinkStep >= 13) {
            g->blinkStep = 12;
            g->chosenStep = 1;
            g->listY = g->line * 15 + 0x3C;
        }
        break;
    case 2:
        g->chosenStep = 3;
        break;
    case 1:
        g->listY -= 0x16;
        if (g->listY < 0x16) {
            g->listY = 0x16;
            g->chosenStep = 2;
        }
        break;
    }
    for (i = 0; i < 10; i++) {
        if (g->columnFonts[i] != 0) {
            if (g->chosenStep == 0) {
                g->listY = i * 15 + 0x3C;
            }
            if (gBattle.line == i) {
                listDrawChosen(i);
                n = 3;
            } else {
                n = gListSlideSprites[0x50 + g->blinkStep];
            }
            displayFontDraw(g->listX, g->listY, gDisplayFonts[g->columnFonts[i]], n, 0, 0x808080, 0);
        }
    }
    k = gBattle.line;
    if (gDisplayNameWanted != 0) {
        RECT r;
        RECT *q = &r;

        r.x = 0x2C0;
        r.y = k * 12 + 0x100;
        q->w = 12;
        q->h = 12;
        MoveImage2(q, 0x200, 0xE0);
        gDisplayNameWanted = 0;
    }
    k = gBattle.line;
    gListChosen = k;
}

/* The field: the color of the element that was used comes in, the others move on by a step. */
void fieldColorsMove(void) {
    s32 i;
    u8 c;

    if (!(gBattleFrame & 1)) {
        if (gBattle.fieldStep != 0 && gBattle.fieldSteps - 1 >= gBattle.fieldStep) {
            if (gBattle.fieldWait == 0) {
                if (gBattle.fieldReplaced == 0) {
                    Element *e = &gBattleElements[gBattle.element];
                    s32 t = e->color >> 2;

                    c = t;
                    if (t == 0x3F) {
                        c = 0x21;
                    }
                    for (i = 0; i < 0xB; i++) {
                        gFieldColors[i] = gFieldColors[i + 1];
                    }
                    gFieldColors[0xB] = c;
                } else {
                    for (i = 0; i < 0xB; i++) {
                        gFieldColors[i] = gFieldColors[i + 1];
                    }
                    gFieldColors[0xB] = gFieldColorsNext[0];
                    for (i = 0; i < 0xB; i++) {
                        gFieldColorsNext[i] = gFieldColorsNext[i + 1];
                    }
                }
            }
            gBattle.fieldStep++;
        }
    }
}

/* Half b of the shape for an attack (0: weak to 2: strong) of the combo. */
void comboDrawShape(s16 x, s16 y, u8 which, u8 b, u8 done) {
    u16 k;
    u16 c[9];
    POLY_G3 *p;
    s32 i, j;
    u8 o = 0;

    if (done != 0) {
        o = 0x12;
    }
    p = (POLY_G3 *)gHudPacket;
    gHudPacket = (u8 *)(p + 1);
    setPolyG3(p);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            c[i * 3 + j] = k = gComboShapeColors[b * 9 + i * 3 + j + o];
            if (k == 0x7F) {
                k += gComboBlink;
                c[i * 3 + j] = k;
            }
        }
    }
    p->r0 = c[0];
    p->g0 = c[1];
    p->b0 = c[2];
    p->r1 = c[3];
    p->g1 = c[4];
    p->b1 = c[5];
    p->r2 = c[6];
    p->g2 = c[7];
    p->b2 = c[8];
    p->x0 = x + gComboShapesX[b * 3];
    p->y0 = y + gComboShapesY[which * 6 + b * 3];
    p->x1 = x + gComboShapesX[b * 3 + 1];
    p->y1 = y + gComboShapesY[which * 6 + b * 3 + 1];
    p->x2 = x + gComboShapesX[b * 3 + 2];
    p->y2 = y + gComboShapesY[which * 6 + b * 3 + 2];
    AddPrim(gDisplayOt, p);
}

/* The attacks of the combo, one above the other; those that have been done look different. */
void comboDraw(void) {
    s16 y;
    s32 i;
    s32 off;
    s32 n;
    u8 *p;
    u8 done;

    n = gBattle.ncombo;
    i = 0;
    off = 0;
    if (gComboBlinkAgain != 0) {
        gComboBlink += 4;
        if ((s16)gComboBlink >= 0x80) {
            gComboBlink = 0x80;
            gComboBlinkAgain = 0;
        }
    } else {
        gComboBlink -= 4;
        if ((s16)gComboBlink < -0x1F) {
            gComboBlinkAgain = 1;
        }
    }
    if (n != 0) {
        do {
            p = &((u8 *)&gBattle)[i]; /* FAKE: p[0x128] is b128[i] */
            done = i < gBattle.comboDone;
            if (p[0x128] < 3) {
                y = 0xC4 - off;
                comboDrawShape(0xC, y, p[0x128], 0, done);
                comboDrawShape(0xC, y, p[0x128], 1, done);
                off += 0xC + p[0x128] * 8;
            }
            n--;
            i++;
        } while (n != 0);
    }
}

/* Up and down in the menu, and its cursor. */
void menuCursor(u8 first) {
    s32 t;

    switch (gBattleButtons[0]) {
    case 2:
        gBattle.line++;
        if (gBattle.line >= 4) {
            gBattle.line = 0;
        }
        menuSound(1);
        gBattleButtons[0] = 0;
        if (first != 0) {
            gBattle.choice = gBattle.line;
        }
        break;
    case 4:
        gBattle.line--;
        if (gBattle.line < 0) {
            gBattle.line = 3;
        }
        menuSound(1);
        gBattleButtons[0] = 0;
        if (first != 0) {
            gBattle.choice = gBattle.line;
        }
        break;
    }
    if (gBattle.displayOn != 0 && gBattle.cursorOn != 0) {
        t = (gBattleFrame >> 4) & 1;
        if (filesLoading() == 0) {
            displayFontDraw(gBattleMenuX + 2, gBattleMenuY - 0x2A + gBattle.line * 10, gDisplayFonts[0x11], t + 1, 0, 0x808080, 1);
        }
    }
}

/* What the display does for each stage of the menu. */
void displayMenu(void) {
    fieldColorsMove();
    if (gBattle.running != 0 && gBattle.enemyFirst == 0) {
        if (gBattle.pulseUp != 0) {
            gBattle.pulse += 8;
            if (gBattle.pulse >= 0x80) {
                gBattle.pulse = 0x80;
                gBattle.pulseUp = 0;
            }
        } else {
            gBattle.pulse -= 8;
            if (gBattle.pulse <= -0x80) {
                gBattle.pulse = -0x80;
                gBattle.pulseUp = 1;
            }
        }
        switch (gBattle.menuPage) {
        case 1:
            menuCursor(1);
            break;
        case 2:
            gDisplayNameWanted = 1;
            if (gBattle.choice == 1 && gListMemoryThere != 0) {
                listMove();
            }
            break;
        case 3:
            switch (gBattle.choice) {
            case 0:
                comboDraw();
                menuCursor(0);
                break;
            case 1:
                if (gListMemoryThere != 0) {
                    listChosenMove();
                }
                break;
            }
            break;
        case 4:
            if (gBattle.choice == 1 && gListMemoryThere != 0) {
                listChosenMove();
            }
            break;
        case 5:
            if (gBattle.choice == 0) {
                comboDraw();
            }
            break;
        }
    }
}

/* The outlines of the boxes that open. */
void boxesDraw(void) {
    s32 n = 0;
    s32 i, j, k;
    u16 x;
    s32 y;

    for (i = 0; i < 5; i++) {
        HudBox *p = &gHudBoxes[i];

        if (p->on != 0) {
            if (p->grows != 0 && p->state == 1) {
                k = p->speed;
                while (--k != 0) {
                    u32 g, h;

                    g = p->nowW + p->stepW;
                    h = p->nowH + p->stepH;
                    p->nowW = g;
                    g &= 0xFFFF;
                    p->nowH = h;
                    h &= 0xFFFF;
                    x = g >> 8;
                    y = h >> 8;
                }
                if (x >= p->w) {
                    x = p->w;
                    n++;
                }
                if ((u16)y >= p->h) {
                    y = p->h;
                    n++;
                }
                if (n != 2) {
                    gWindowStates[2] = 0;
                    gWindowStates[1] = 0;
                    gWindowStates[0] = 0;
                } else {
                    p->state = 2;
                }
            } else {
                x = p->w;
                y = p->h;
                p->state = 2;
            }
            if (p->state != 2) {
                s16 x1 = p->x - 6;
                s32 ty = p->y + 5;
                s16 y0 = ty;
                s16 x0 = p->x;
                s16 x2 = x1 + (x + 10);
                s32 hh = y + 11;
                s32 y1 = ty - hh;

                for (j = 0; j < 3; j++) {
                    LINE_F3 *q = (LINE_F3 *)gHudPacket;

                    gHudPacket = (u8 *)(q + 1);
                    setLineF3(q);
                    q->r0 = 0xFF;
                    q->g0 = 0xFF;
                    q->b0 = 0xFF;
                    if (x != 0) {
                        switch (j) {
                        case 0:
                            q->x0 = x0;
                            q->y0 = y0;
                            q->x1 = x1;
                            q->y1 = y0 - 6;
                            q->x2 = x1;
                            q->y2 = y1;
                            break;
                        case 1:
                            q->x0 = x1;
                            q->y0 = y1;
                            q->x1 = x2 - 6;
                            q->y1 = y1;
                            q->x2 = x2;
                            q->y2 = y1 + 6;
                            break;
                        case 2:
                            q->x0 = x2;
                            q->y0 = y1 + 6;
                            q->x1 = x2;
                            q->y1 = y0;
                            q->x2 = x0;
                            q->y2 = y0;
                            break;
                        }
                    }
                    AddPrim(gDisplayOt, q);
                }
            }
        } else {
            p->state = 0;
        }
    }
}

/* Draw letter n of a font for the display. semi: 1 + the way to blend, small: packets from gHudPacket. */
void displayFontDraw(s16 x, s16 y, s32 font, s32 n, s32 semi, s32 color, u8 small) {
    Font *t = (Font *)font;
    s32 i, cnt, abr;
    u32 w1, c1;
    u8 *q;
    FontSprite *e;
    u32 *ot;
    u32 o;

    abr = (semi - 1) & 3;
    ot = gDisplayOt;
    if (t->n >= n) {
        n--;
        if (n != -1) {
            o = t->offsets[n];
            i = 0;
            q = (u8 *)(o + (s32)t);
            cnt = *(u16 *)q;
            e = (FontSprite *)(q + 4);
            if (cnt != 0) {
                for (; i != cnt; i++, e++) {
                    if ((e->tpage >> 11) & 1) {
                        SPRT *s;

                        if (small == 0) {
                            s = (SPRT *)gListPacket;
                            gListPacket += sizeof(SPRT);
                        } else {
                            s = (SPRT *)gHudPacket;
                            gHudPacket += sizeof(SPRT);
                        }
                        *(s32 *)&s->r0 = color;
                        setSprt(s);
                        if (semi) {
                            setcode(s, 0x66);
                        }
                        s->x0 = x + e->x;
                        s->y0 = y + e->y;
                        s->w = e->w;
                        s->h = e->h;
                        s->u0 = e->u;
                        s->v0 = e->v;
                        s->clut = e->clut;
                        AddPrim(ot, s);
                        if ((e->tpage >> 11) & 1) {
                            void *d;

                            if (small == 0) {
                                d = gListPacket;
                                gListPacket += sizeof(DR_TPAGE);
                            } else {
                                d = gHudPacket;
                                gHudPacket += sizeof(DR_TPAGE);
                            }
                            SetDrawTPage(d, 0, 0, (e->tpage & 0xFF) | (abr << 5));
                            AddPrim(ot, d);
                        }
                    } else {
                        POLY_FT4 *p;

                        if (small == 0) {
                            p = (POLY_FT4 *)gListPacket;
                            gListPacket += sizeof(POLY_FT4);
                        } else {
                            p = (POLY_FT4 *)gHudPacket;
                            gHudPacket += sizeof(POLY_FT4);
                        }
                        if (p == 0) {
                            errorStop();
                        }
                        *(s32 *)&p->r0 = color;
                        *(u32 *)&p->u0 = *(u32 *)&e->u;
                        w1 = *(u32 *)&e->w;
                        c1 = *(u16 *)&e->u;
                        w1 &= 0xFFFF00FF;
                        w1 |= abr << 21;
                        c1 += w1;
                        *(u32 *)&p->u1 = c1;
                        p->u2 = e->u;
                        p->v2 = e->v + e->h;
                        p->u3 = e->u + e->w;
                        p->v3 = e->v + e->h;
                        setPolyFT4(p);
                        if (semi) {
                            setcode(p, 0x2E);
                        }
                        if ((e->tpage >> 9) & 1) {
                            p->x1 = p->x3 = x + e->x;
                            p->x0 = p->x2 = x + e->x + e->w;
                            p->u1--;
                            p->u3--;
                            p->u0--;
                            p->u2--;
                        } else {
                            p->x0 = p->x2 = x + e->x;
                            p->x1 = p->x3 = x + e->x + e->w;
                        }
                        if ((e->tpage >> 10) & 1) {
                            p->y2 = p->y3 = y + e->y;
                            p->y0 = p->y1 = y + e->y + e->h;
                            p->v2--;
                            p->v3--;
                            p->v0--;
                            p->v1--;
                        } else {
                            p->y0 = p->y1 = y + e->y;
                            p->y2 = p->y3 = y + e->y + e->h;
                        }
                        AddPrim(ot, p);
                    }
                }
            }
        }
    }
}

/* The display goes on by a frame. */
void displayStep(void) {
    s32 unused[2];

    gBattle.cameraTurn += 2;
    displayMenu();
    boxesDraw();
    windowsMove();
}

/* Called by the vertical blank: displayDraw on a stack of its own, and never inside itself. */
void displayVblank(void) {
    if (gDisplayVblankRuns == 0) {
        gDisplayVblankRuns = 1;
        SetStack(gDisplayStackTop);
        displayDraw();
        ResetStack();
        gDisplayVblankRuns = 0;
    }
}

/* A frame. */
void displayDrawFrame(s16 x, s16 y, u16 w, s16 h, u8 color) {
    s32 i;
    LINE_F3 *p;

    for (i = 0; i < 2; i++) {
        p = (LINE_F3 *)gHudPacket;
        gHudPacket = (u8 *)(p + 1);
        setLineF3(p);
        p->r0 = gFrameColors[color * 3];
        p->g0 = gFrameColors[color * 3 + 1];
        p->b0 = gFrameColors[color * 3 + 2];
        if (w != 0) {
            if (i != 0) {
                p->x0 = x;
                p->y0 = y;
                p->x1 = x;
                p->y1 = y + h - 1;
                p->x2 = x + w - 1;
                p->y2 = y + h - 1;
            } else {
                p->x0 = x;
                p->y0 = y;
                p->x1 = x + w - 1;
                p->y1 = y;
                p->x2 = x + w - 1;
                p->y2 = y + h - 1;
            }
        }
        AddPrim(gDisplayOt, p);
    }
}

/* As listNameCopy. */
void displayNameCopy(u8 n) {
    RECT r;

    if (gDisplayNameWanted) {
        r.x = 0x2C0;
        r.y = n * 12 + 0x100;
        r.w = 0xC;
        r.h = 0xC;
        MoveImage2(&r, 0x200, 0xE0);
        gDisplayNameWanted = 0;
    }
}

/* A frame with two corners cut off, ... */
void displayDrawCutFrame(s16 x, s16 y, u16 w, s16 h) {
    s32 i;
    LINE_F3 *p;

    for (i = 0; i < 3; i++) {
        p = (LINE_F3 *)gHudPacket;
        gHudPacket = (u8 *)(p + 1);
        setLineF3(p);
        p->r0 = 0xFF;
        p->g0 = 0xFF;
        p->b0 = 0xFF;
        if (w != 0) {
            switch (i) {
            case 0:
                p->x0 = x;
                p->y0 = y;
                p->x1 = x + w - 6;
                p->y1 = y;
                p->x2 = x + w;
                p->y2 = y + 6;
                break;
            case 1:
                p->x0 = x + w;
                p->y0 = y + 6;
                p->x1 = x + w;
                p->y1 = y + h;
                p->x2 = x + 6;
                p->y2 = y + h;
                break;
            case 2:
                p->x0 = x + 6;
                p->y0 = y + h;
                p->x1 = x;
                p->y1 = y + h - 6;
                p->x2 = x;
                p->y2 = y;
                break;
            }
        }
        AddPrim(gDisplayOt, p);
    }
}

/* ... and around something, y is its lower end. */
void displayDrawCutFrameAround(s16 x, s16 y, u16 w, s16 h) {
    s32 i;
    LINE_F3 *p;
    s16 w2 = w + 10;

    x -= 6;
    y += 5;
    h += 11;
    for (i = 0; i < 3; i++) {
        p = (LINE_F3 *)gHudPacket;
        gHudPacket = (u8 *)(p + 1);
        setLineF3(p);
        p->r0 = 0xFF;
        p->g0 = 0xFF;
        p->b0 = 0xFF;
        if (w != 0) {
            switch (i) {
            case 0:
                p->x0 = x + 6;
                p->y0 = y;
                p->x1 = x;
                p->y1 = y - 6;
                p->x2 = x;
                p->y2 = y - h;
                break;
            case 1:
                p->x0 = x;
                p->y0 = y - h;
                p->x1 = x + w2 - 6;
                p->y1 = y - h;
                p->x2 = x + w2;
                p->y2 = y - h + 6;
                break;
            case 2:
                p->x0 = x + w2;
                p->y0 = y - h + 6;
                p->x1 = x + w2;
                p->y1 = y;
                p->x2 = x + 6;
                p->y2 = y;
                break;
            }
        }
        AddPrim(gDisplayOt, p);
    }
}
/* On every vertical blank: the texts go on by themselves. R2: twice as fast, L2: half as fast. */
void textVblank(void) {
    s32 n = 1;
    s32 i, j;
    Battle *d;

    if (gSpeedButtonsWork && (gControllers->held & 2))
        n = 2;
    d = &gBattle;
    if (d->messageOpen) {
        if (d->messageTime == 0 || --d->messageTime == 0) {
            windowClose(3, 1);
            d->messageOpen = 0;
        }
    }
    gTextFrameOdd = !gTextFrameOdd;
    if (!gSpeedButtonsWork || !(gControllers->held & 1) || gTextFrameOdd) {
        for (j = 0; j < n; j++) {
            for (i = 0; i < 2; i++) {
                if (gTextWindows[i].waits == 1) {
                    if (--gTextWindows[i].wait <= 0)
                        gTextWindows[i].waits = 2;
                }
            }
        }
    }
}

/* Start the text of a window; it lies from lo to hi. */
void textStart(s32 i, TextWindow *p, s32 lo, s32 hi) {
    u8 *t;

    p->buffer = 1;
    p->isMessage = i ^ 1;
    p->b = 0x80;
    p->g = 0x80;
    p->r = 0x80;
    t = p->text;
    p->pageLeft = 0;
    p->pagePlane = 0;
    p->pageV = 0;
    p->pageU = 0;
    p->ntext = 0;
    p->firstLetter = 0;
    p->noButton = 0;
    p->endState = 0;
    p->waits = 0;
    p->nwaits = 0;
    p->inserted = 0;
    p->nread = 0;
    p->nloaded = 0;
    p->length = hi - lo;
    p->window = i + 3;
    p->loading = 1;
    p->on = 1;
    p->next = t;
    p->shown = p->text;
}

/* Begin to load the text of the next message. */
void messageLoad(void) {
    TextWindow *m = gTextWindows;
    Message *s = &gMessages[gMessageShown & 0xF];
    TextEntry *x;
    s32 lo, hi;

    if (s->stage != 0 && s->stage != 2 && s->stage != 3 && m->wait == 0) {
        x = &((TextEntry *)gBattleTexts)[s->text];
        lo = x[0].offset;
        hi = x[1].offset;
        m->text = gBattleTexts + lo;
        textStart(0, m, lo, hi);
        m->vramX = 0x3C0;
        m->vramY = 0x1EA;
        m->x = 0x20;
        m->y = 0x90;
        s->stage = 2;
    }
}

/* Open the window for it. */
void messageOpen(void) {
    if (gMessages[gMessageShown & 0xF].ready) {
        Battle *d;

        windowOpen(3, 0x20, 0x90, 0x100, 10, 0, 0, 0, 0x10);
        d = &gBattle;
        d->messageTime = 0x78;
        d->messageOpen = 1;
        gMessages[gMessageShown & 0xF].stage = 3;
        gMessages[gMessageShown & 0xF].ready = 0;
    }
}

/* A letter of a text, with its shadow, ... */
void textDrawLetter(s16 x, s16 y, u8 u, u8 v, u8 c) {
    POLY_FT4 *p, *q;

    p = (POLY_FT4 *)gPacket;
    gPacket = (u8 *)(p + 1);
    SetPolyFT4(p);
    p->x0 = x;
    p->y0 = y;
    p->x1 = x + 12;
    p->y1 = y;
    p->x2 = x;
    p->y2 = y + 12;
    p->x3 = x + 12;
    p->y3 = y + 12;
    p->u0 = u;
    p->v0 = v;
    p->u1 = u + 12;
    p->v1 = v;
    p->u2 = u;
    p->v2 = v + 12;
    p->u3 = u + 12;
    p->v3 = v + 12;
    p->tpage = GetTPage(0, 0, gLetterPageX, 0x100);
    p->clut = GetClut(c * 16 + 0x100, 0xFF);
    p->r0 = gTextWindows[gTextWindow].r;
    p->g0 = gTextWindows[gTextWindow].g;
    p->b0 = gTextWindows[gTextWindow].b;
    AddPrim(gDrawBuffer->ot2, p);
    q = (POLY_FT4 *)gPacket;
    gPacket = (u8 *)(q + 1);
    memmove(q, p, sizeof(POLY_FT4));
    q->x0 = x + 1;
    q->y0 = y + 1;
    q->x1 = x + 13;
    q->y1 = y + 1;
    q->x2 = x + 1;
    q->y2 = y + 13;
    q->x3 = x + 13;
    q->y3 = y + 13;
    q->clut = GetClut(c * 16 + 0x140, 0xFF);
    q->r0 = 0x80;
    q->g0 = 0x80;
    q->b0 = 0x80;
    AddPrim(gDrawBuffer->ot2, q);
}

/* ... and a narrow one. */
void textDrawNarrowLetter(s16 x, s16 y, u8 u, u8 v, u8 c) {
    POLY_FT4 *p, *q;

    p = (POLY_FT4 *)gPacket;
    gPacket = (u8 *)(p + 1);
    SetPolyFT4(p);
    p->u0 = u;
    p->v0 = v;
    p->u1 = u + 8;
    p->v1 = v;
    p->u2 = u;
    p->v2 = v + 12;
    p->u3 = u + 8;
    p->v3 = v + 12;
    p->x0 = x;
    p->y0 = y;
    p->x1 = x + 8;
    p->y1 = y;
    p->x2 = x;
    p->y2 = y + 12;
    p->x3 = x + 8;
    p->y3 = y + 12;
    p->tpage = GetTPage(0, 0, gLetterPageX, 0x100);
    p->clut = GetClut(c * 16 + 0x100, 0xFF);
    p->r0 = gTextWindows[gTextWindow].r;
    p->g0 = gTextWindows[gTextWindow].g;
    p->b0 = gTextWindows[gTextWindow].b;
    AddPrim(gDrawBuffer->ot2, p);
    q = (POLY_FT4 *)gPacket;
    gPacket = (u8 *)(q + 1);
    memmove(q, p, sizeof(POLY_FT4));
    q->x0 = x + 1;
    q->y0 = y + 1;
    q->x1 = x + 9;
    q->y1 = y + 1;
    q->x2 = x + 1;
    q->y2 = y + 13;
    q->x3 = x + 9;
    q->y3 = y + 13;
    q->clut = GetClut(c * 16 + 0x140, 0xFF);
    q->r0 = 0x80;
    q->g0 = 0x80;
    q->b0 = 0x80;
    AddPrim(gDrawBuffer->ot2, q);
}

/* Draw both texts as far as they have been typed, following the control codes in them: 0: end, 1: new line,
 * 2: new page, 4 and 6: wait, 7: item or element, 9: monster, 0xE: color, 0x15: who, 0x1A: a variable. */
void textDraw(void) {
    s32 w, x, y, n, col, line;
    TextWindow *t;
    Message *e;
    u8 *s, *back, *p;
    u8 u, v, sub, b3B, go, ins;

    for (w = 0; w < 2; w++) {
        if (gWindowStates[w + 3] != 2)
            continue;
        t = &gTextWindows[w];
        e = &gMessages[gMessageShown & 0xF];
        if (t->on == 0)
            continue;
        s = t->shown;
        x = t->x;
        y = t->y;
        gTextWindow = w;
        go = 1;
        u = t->pageU;
        v = t->pageV;
        sub = t->pagePlane;
        b3B = t->pageLeft;
        t->r = t->g = t->b = 0x80;
        gLetterPageX = 0x1C0;
        ins = 0;
        if (t->isMessage) {
            v = 0xEA;
            gLetterPageX = 0x3C0;
        }
        n = t->firstLetter;
        col = n - n / 64 * 64;
        line = 0;
        for (; n < t->nloaded; s++) {
            if (!go)
                break;
            if (*s >= 0x20) {
                textDrawLetter(x, y, u, v, sub);
                x += gLetterWidths[*s - 0x20];
                if (++sub >= 4) {
                    sub = 0;
                    u += 0x10;
                }
                n++;
                col++;
                if (col >= 0x40) {
                    col = 0;
                    u = 0;
                    v += 0xC;
                }
            } else if (ins) {
                switch (*s) {
                case 0:
                case 1:
                    s = back;
                    ins = 0;
                    break;
                }
            } else {
                switch (*s) {
                case 0:
                    fontSelect(0xAC);
                    fontDrawPlain(x, y - 8, ((gBattleFrame & 0x3F) >> 3) + 1);
                    go = 0;
                    t->endState = 1;
                    break;
                case 1:
                    x = t->x;
                    y += 0x10;
                    break;
                case 0x15:
                    ins = 1;
                    s++;
                    back = s;
                    if (e->who < 0x40) {
                        s = gSaveNames[e->who];
                    } else {
                        s = archiveText(6, e->who - 0x40);
                    }
                    s--;
                    break;
                case 7:
                    ins = 1;
                    s += 2;
                    back = s;
                    if (e->what >= 0x200) {
                        s = archiveText(4, e->what - 0x200);
                    } else {
                        s = archiveText(0, e->what);
                    }
                    s--;
                    break;
                case 9:
                    ins = 1;
                    s++;
                    p = s++;
                    back = s;
                    s = archiveText(6, (p[1] << 8) | p[0]);
                    s--;
                    break;
                case 0x1A:
                    ins = 1;
                    s++;
                    back = s;
                    s = gBattleTextNumbers[gBattleScripts->vars[*s + 0x1C]];
                    s--;
                    break;
                case 0xE:
                    s++;
                    t->r = gBattleTextColors[*s][0];
                    t->g = gBattleTextColors[*s][1];
                    t->b = gBattleTextColors[*s][2];
                    break;
                case 4:
                    if (line == t->nwaits) {
                        if (t->waits == 0) {
                            go = 0;
                            t->wait = s[1];
                            t->waits = 1;
                        } else if (t->waits == 2) {
                            s++;
                            line++;
                            t->waits = 0;
                            t->nwaits++;
                        } else {
                            go = 0;
                        }
                    } else {
                        s++;
                        line++;
                    }
                    break;
                case 6:
                    if (t->waits == 0) {
                        go = 0;
                        t->wait = s[1];
                        t->waits = 1;
                        t->noButton = 1;
                    } else if (t->waits == 2) {
                        s++;
                        line++;
                        t->waits = 0;
                        t->endState = 1;
                        t->nwaits++;
                    } else {
                        go = 0;
                    }
                    break;
                case 2:
                    switch (t->endState) {
                    case 0:
                        fontSelect(0xAC);
                        fontDrawPlain(x, y - 8, ((gBattleFrame & 0x3F) >> 3) + 1);
                        t->endState = 2;
                        break;
                    case 2:
                        fontSelect(0xAC);
                        fontDrawPlain(x, y - 8, ((gBattleFrame & 0x3F) >> 3) + 1);
                        break;
                    case 3:
                        s += 2;
                        t->endState = 0;
                        t->shown = s;
                        y = t->y;
                        x = t->x;
                        t->pageU = u;
                        t->pageV = v;
                        t->pagePlane = sub;
                        t->pageLeft = b3B;
                        t->firstLetter = n;
                        break;
                    }
                    go = 0;
                    break;
                }
            }
        }
    }
}

/* FAKE: alignment word after the jump table */
const s32 jtbl_800A3BD0_pad = 0;

/* Draw the next four letters of the texts into the video memory; the codes are those of textDraw. */
void textToVram(void) {
    RECT r;
    s32 i, n;
    u8 ok;
    s16 c;
    s32 k;
    u8 *s, *p;
    TextWindow *t;
    Message *q;

    for (i = 0; i < 2; i++) {
        t = &gTextWindows[i];
        q = &gMessages[gMessageShown & 0xF];
        if (t->loading != 0 && (i != 0 || q->stage == 2)) {
            n = 0;
            ok = 1;
            s = t->next;
            t->buffer ^= 1;
            bzero(t->buffer ? t->buffers[1] : t->buffers[0], 0x100);
            r.x = t->vramX + (t->nloaded & 0x3C);
            r.y = t->vramY + (t->nloaded >> 6) * 12;
            r.w = 4;
            r.h = 12;
            while (ok && n < 4) {
                if (*s >= 0x20) {
                    if (*s >= 0xF8) {
                        c = *s - 0xF7;
                        s++;
                        t->nread++;
                        if (t->inserted) {
                            t->length++;
                        } else {
                            t->ntext++;
                        }
                        k = *s + (c << 8) - 0x20;
                    } else {
                        k = *s - 0x20;
                    }
                    smallLetterToPicture(k, n, t->buffer ? t->buffers[1] : t->buffers[0]);
                    n++;
                    t->nloaded++;
                    if (t->inserted) {
                        t->length++;
                    } else {
                        t->ntext++;
                    }
                } else if (t->inserted) {
                    switch (*s) {
                    case 0:
                    case 1:
                        s = t->back;
                        t->inserted = 0;
                        t->nlines++;
                        break;
                    }
                } else {
                    switch (*s) {
                    case 0:
                    case 6:
                        ok = 0;
                        t->loading = 0;
                        t->nloaded++;
                        t->ntext++;
                        break;
                    case 0x15:
                        do {
                            s++;
                        } while (0); /* FAKE: extra register weight for s */
                        t->inserted = 1;
                        t->back = s;
                        if (q->who < 0x40) {
                            s = gSaveNames[q->who];
                        } else {
                            s = archiveText(6, q->who - 0x40);
                        }
                        s--;
                        t->ntext += 2;
                        break;
                    case 0x1A:
                        s++;
                        t->inserted = 1;
                        t->back = s;
                        s = gBattleTextNumbers[gBattleScripts->vars[*s + 0x1C]];
                        t->ntext++;
                        s--;
                        break;
                    case 7:
                        do {
                            s += 2;
                        } while (0); /* FAKE: extra register weight for s */
                        t->inserted = 1;
                        t->back = s;
                        if (q->what >= 0x200) {
                            s = archiveText(4, q->what - 0x200);
                        } else {
                            s = archiveText(0, q->what);
                        }
                        s--;
                        t->ntext += 2;
                        break;
                    case 9:
                        s++;
                        p = s;
                        s++;
                        t->inserted = 1;
                        t->back = s;
                        s = archiveText(6, (p[1] << 8) | p[0]);
                        s--;
                        t->ntext += 2;
                        break;
                    case 4:
                    case 0xE:
                        s++;
                        t->nread++;
                        t->ntext++;
                        break;
                    }
                }
                do {
                    s++;
                } while (0); /* FAKE: extra register weight for s */
                if (++t->nread >= t->length - 1) {
                    t->loading = 0;
                    ok = 0;
                }
            }
            t->next = s;
            LoadImage(&r, t->buffer ? t->buffers[1] : t->buffers[0]);
        }
    }
}

/* Open window i; t: slowly, u: steps for each frame. */
void windowOpen(u8 i, s16 x, s16 y, u16 w, u16 h, s32 unused1, s32 unused2, u8 t, u8 u) {
    s32 nw;
    BattleWindow *p = &gBattleWindows[i];
    s32 v;

    p->x = x;
    p->y = y;
    p->w = w;
    if (w & 1) {
        p->w = w + 1;
    }
    p->h = h;
    p->openX = x;
    p->openY = y;
    if (t != 0) {
        if (w < h) {
            gWindowSteps = p->nsteps = h >> 1;
        } else {
            gWindowSteps = p->nsteps = w >> 1;
        }
        if (w >= h) {
            p->stepW = (v = w << 12) / p->nsteps;
            p->stepH = h * p->stepW / w;
        } else {
            p->stepH = (h << 12) / p->nsteps;
            p->stepW = w * p->stepW / h;
        }
        p->fineH = (nw = 0x10000);
        p->fineW = 0x10000;
    }
    p->done = 0;
    p->closes = 0;
    p->slow = t;
    p->speed = u;
    gWindowStates[i] = 1;
}

/* Close it; b: at once. */
void windowClose(s32 a, u8 b) {
    if (b == 0) {
        gBattleWindows[(u8)a].nsteps = gWindowSteps;
        gBattleWindows[(u8)a].done = 0;
        gBattleWindows[(u8)a].slow = 1;
        gBattleWindows[(u8)a].closes = 1;
        gWindowStates[(u8)a] = 1;
    } else {
        gWindowStates[(u8)a] = 0;
    }
    if ((u8)a == 3) {
        gMessages[gMessageShown & 0xF].stage = 0;
        gMessages[gMessageShown & 0xF].ready = 0;
        gMessageShown++;
    }
}

/* A packet for a piece of a window. */
POLY_FT4 *windowPacket(void) {
    POLY_FT4 *p = (POLY_FT4 *)gPacket;

    gPacket = (u8 *)(p + 1);
    setPolyFT4(p);
    p->r0 = 0x80;
    p->g0 = 0x80;
    p->b0 = 0x80;
    p->tpage = GetTPage(0, 0, 0x380, 0x100);
    p->clut = GetClut(0x1F0, 0xF0);
    p->tpage |= 0x40;
    p->code |= 2;
    return p;
}

/* Repeat a part of the texture. */
void windowTexture(s16 x, s16 y, s16 w, s16 h) {
    RECT r;
    DR_TWIN *p;

    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    p = (DR_TWIN *)gPacket;
    gPacket = (u8 *)(p + 1);
    SetTexWindow(p, &r);
    AddPrim(gDrawBuffer->ot2, p);
}

#define windowPart(left, top, right, bottom, u, v, u_, v_) \
    p = windowPacket();                                   \
    p->x0 = left;                                          \
    p->y0 = top;                                           \
    p->x1 = right;                                         \
    p->y1 = top;                                           \
    p->x2 = left;                                          \
    p->y2 = bottom;                                        \
    p->x3 = right;                                         \
    p->y3 = bottom;                                        \
    p->u0 = u;                                             \
    p->v0 = v;                                             \
    p->u1 = u_;                                            \
    p->v1 = v;                                             \
    p->u2 = u;                                             \
    p->v2 = v_;                                            \
    p->u3 = u_;                                            \
    p->v3 = v_;                                            \
    AddPrim(gDrawBuffer->ot2, p)

/* Draw a window: the middle, the sides and the corners. */
void windowDraw(u16 x, u16 y, u16 w, u16 h) {
    POLY_FT4 *p;
    RECT r; /* never used */

    windowTexture(0, 0, 0x100, 0x100);
    windowPart(x, y, x + w / 2, y + h, 0x30, 0, 0x30 + w / 2, h);
    windowTexture(0x30, 0, 0x10, 0x10);
    windowTexture(0, 0, 0x100, 0x100);
    windowPart(x + w / 2, y, x + w / 2 + w / 2, y + h, 0x30, 0, 0x30 + w / 2, h);
    windowTexture(0x30, 0, 0x10, 0x10);
    windowTexture(0, 0, 0x100, 0x100);
    windowPart(x, y - 8, x + w / 2, y, 0, 0, w / 2, 8);
    windowTexture(0, 0, 0x10, 8);
    windowTexture(0, 0, 0x100, 0x100);
    windowPart(x + w / 2, y - 8, x + w / 2 + w / 2, y, 0, 0, w / 2, 8);
    windowTexture(0, 0, 0x10, 8);
    windowTexture(0, 0, 0x100, 0x100);
    windowPart(x, y + h, x + w / 2, y + h + 8, 0, 8, w / 2, 0x10);
    windowTexture(0, 8, 0x10, 8);
    windowTexture(0, 0, 0x100, 0x100);
    windowPart(x + w / 2, y + h, x + w / 2 + w / 2, y + h + 8, 0, 8, w / 2, 0x10);
    windowTexture(0, 8, 0x10, 8);
    windowTexture(0, 0, 0x100, 0x100);
    windowPart(x - 8, y, x, y + h, 0x10, 0, 0x18, h);
    windowTexture(0x10, 0, 8, 0x10);
    windowTexture(0, 0, 0x100, 0x100);
    windowPart(x + w, y, x + w + 8, y + h, 0x18, 0, 0x20, h);
    windowTexture(0x18, 0, 8, 0x10);
    windowPart(x - 8, y - 8, x, y, 0x20, 0, 0x28, 8);
    windowPart(x + w, y - 8, x + w + 8, y, 0x28, 0, 0x30, 8);
    windowPart(x - 8, y + h, x, y + h + 8, 0x20, 8, 0x28, 0x10);
    windowPart(x + w, y + h, x + w + 8, y + h + 8, 0x28, 8, 0x30, 0x10);
    windowTexture(0, 0, 0x100, 0x100);
}

/* The windows of the fighters, ... */
void windowsDrawFighters(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (gBattle.enemyFirst == 0 && gBattle.menuPage != 2 && gWindowStates[i] == 2) {
            windowDraw(gBattleWindows[i].x, gBattleWindows[i].y, gBattleWindows[i].w, gBattleWindows[i].h);
        }
    }
}

/* ... and the texts with theirs. */
void windowsDrawTexts(void) {
    s32 i;

    textDraw();
    for (i = 3; i < 5; i++) {
        if (gWindowStates[i] == 2) {
            windowDraw(gBattleWindows[i].x, gBattleWindows[i].y, gBattleWindows[i].w, gBattleWindows[i].h);
        }
    }
}

/* Windows open and close. */
void windowsMove(void) {
    s32 i;
    s32 n;
    BattleWindow *p;

    for (i = 0; i < 5; i++) {
        p = &gBattleWindows[i];
        if (gWindowStates[i] == 1) {
            if (p->slow != 0) {
                n = p->speed;
                if (p->done == 0) {
                    while (n != 0) {
                        if (p->closes == 0) {
                            p->fineW += p->stepW;
                            p->fineH += p->stepH;
                        } else {
                            p->fineW -= p->stepW;
                            p->fineH -= p->stepH;
                        }
                        p->nsteps--;
                        n--;
                        if (p->nsteps == 0) {
                            break;
                        }
                    }
                    p->nowW = p->fineW / 4096;
                    p->nowH = p->fineH / 4096;
                    if (p->nsteps == 0) {
                        p->done = 1;
                        if (p->closes == 0) {
                            p->nowW = p->w;
                            p->nowH = p->h;
                            gWindowStates[i] = 2;
                        } else {
                            gWindowStates[i] = 0;
                        }
                    }
                }
                ((void (*)(s32, s32, s32, s32))displayDrawCutFrame)(p->openX + p->w / 2 - p->nowW / 2, p->openY + p->h / 2 - p->nowH / 2, p->nowW - 2, p->nowH - 2); /* FAKE: declared without the real types where it was used */
            } else {
                gWindowStates[i] = 2;
                p->nowW = p->w;
                p->nowH = p->h;
            }
        }
    }
}

/* Begin a frame: the other buffer, empty lists. */
void frameBegin(void) {
    DrawBuffer *v = gDrawBuffer;
    DrawBuffer *b = gDrawBuffers;

    if (v == b)
        b++;
    gDrawBuffer = b;
    ClearOTagR(b->ot, 0x1000);
    ClearOTagR(gDrawBuffer->ot2, 8);
    packetBufferUse(gBattleBuffer = (gBattleBuffer == 0));
    cameraUse(gBattleCameraMatrix);
    gOtFront = gOt = gDrawBuffer->ot;
    dbgSetOt(gDrawBuffer->ot + 2);
    gOtFront = gDrawBuffer->ot2;
    dbgSetOt(gDrawBuffer->ot2 + 2);
    frameUpdate();
    readButtons();
}

/* End it: wait, show the last one, draw this one. */
void frameEnd(void) {
    s32 a = VSync(1);
    s32 b;

    DrawSync(0);
    gBackgroundReady = 1;
    gUnused92E1 = 0;
    gShownArea = gDrawBuffer->disp.disp;
    b = VSync(1);
    gCpuLines = a;
    gGpuLines = b;
    ((void (*)(s32))battleVSync)(0);
    PutDispEnv(&gDrawBuffer->disp);
    PutDrawEnv(&gDrawBuffer->draw);
    gDrawnArea = gDrawBuffer->draw.clip;
    DrawOTag(&gDrawBuffer->ot[0xFFF]);
    DrawOTag(&gDrawBuffer->ot2[7]);
}

/* After the battle: stop everything and load the files for the result. */
void battleEnd(void) {
    s32 n, m;

    gHudBoxes[0].on = gHudBoxes[1].on = gHudBoxes[2].on = 0;
    gWindowStates[0] = gWindowStates[1] = gWindowStates[2] = gWindowStates[3] = gWindowStates[4] = 0;
    gBattle.running = 0;
    n = 14;
    do {
        n--;
        frameBegin();
        SetRotMatrix(gCameraMatrix);
        SetTransMatrix(gCameraMatrix);
        frameEnd();
    } while (n != 0);
    VSync(0);
    vblankCallRemove(gBattleVblankCall1);
    vblankCallRemove(gBattleVblankCall2);
    vblankCallRemove(gBattleVblankCall3);
    n = 14;
    do {
        n--;
        frameBegin();
        SetRotMatrix(gCameraMatrix);
        SetTransMatrix(gCameraMatrix);
        frameEnd();
    } while (n != 0);
    bgDecoreOn();
    if (gBattleTestQuiet == 0) {
        timelineStartByName(0x306F7462);
    }
    if (gBattleResult == 0 && gEncounter != 0x1D7 && gEncounter != 0x1D8 && gEncounter != 0x1DD) {
        songChangeVictory(gFormationStar & 0x80);
        while (songChangeVictoryStep() == 0) {
            frameBegin();
            SetRotMatrix(gCameraMatrix);
            SetTransMatrix(gCameraMatrix);
            frameEnd();
        }
    }
    fileSetDirectory(8);
    memAllocAt(fileSize(7), (void *)0x801EA000);
    gFileLoads[0].file = 7;
    gFileLoads[0].dst = (void *)0x801EA000;
    m = 1;
    if ((gPartyKind & 2) && gBattleResult == 2) {
        gPartyKind &= 0xFD;
    }
    if ((gPartyKind & 3) == 0) {
        gResultTablesFile = memAlloc(fileSize(8), 0, 3);
        gFileLoads[m].file = 8;
        gFileLoads[m].dst = gResultTablesFile;
        gResultPicturesFile = (s32)memAlloc(fileSize(9), 1, 3);
        gFileLoads[m + 1].file = 9;
        gFileLoads[m + 1].dst = (void *)gResultPicturesFile;
        m += 2;
    }
    gFileLoads[m].file = 0;
    gFileLoads[m].dst = (void *)0;
    fileListLoad(gFileLoads, 0x80);
}

/* Is the battle over? 0: yes, gBattleResult says how. */
s32 battleGoesOn(void) {
    s32 r, i;
    u8 b, a;

    r = 1;
    if (gBattle.orderRuns != 0) {
        return gBattle.orderRuns;
    }
    if (gMayEnd == 0) {
        return 1;
    }
    if (gBattle.idle != 0 && gAttackScripts == 0) {
        a = 1;
        b = 1;
        for (i = 0; i < 3; i++) {
            if (hasFighterBit(gTakingPart, i) != 0 && (gFighters[i].s.status & (STATUS_FROZEN | STATUS_DOWN)) == 0) {
                a = 0;
            }
        }
        for (i = 3; i < 9; i++) {
            if (hasFighterBit(gTakingPart, i) != 0) {
                if (gFighters[i].s.staysWhenDown != 0) {
                    b = 0;
                } else if (gFighters[i].s.hidden == 0) {
                    b = 0;
                }
            }
        }
        if ((s8)gBattleResult >= 0) {
            if (a != 0) {
                if (gDefendStarts != 0) {
                    gDefendStarts = 0;
                    gEndFrames = 0xF0;
                    gMessage = &gMessages[gMessageNext & 0xF];
                    if (gBattleParty[1] != 0xFF) {
                        gMessage->text = 7;
                    } else {
                        gMessage->text = 8;
                    }
                    if (gPartyKind & 1) {
                        gMessage->who = gMonsterParty[0] + 0x40;
                    } else {
                        gMessage->who = gBattleParty[0];
                    }
                    gMessage->stage = 1;
                    gMessageNext++;
                } else if (gEndFrames == 0) {
                    r = 0;
                    gBattleResult = 1;
                } else if (gEndFrames == 0x3C) {
                    if (gMessageNext != gMessageShown) {
                        gMessages[gMessageShown & 0xF].ready = 1;
                    }
                }
            } else if (b != 0) {
                gBattleResult = 0;
                r = 0;
            } else if (gBattle.runsAway != 0) {
                if (gElementField.endWait == 0) {
                    gBattleResult = 2;
                    r = 0;
                } else if (gElementField.endWait == 0x28) {
                    if (gMessageNext != gMessageShown) {
                        gMessages[gMessageShown & 0xF].ready = 1;
                    }
                }
            }
        } else {
            gBattleResult += 0x80;
            r = 0;
        }
    }
    return r;
}

/* The battle, from the first frame to the last. */
void battleMain(void) {
    u8 go = 1;

    ((void (*)(s32))toolsNotify)(3);
    gFlashEndsNext = 1;
    vblankCallAdd(gBattleVblankCall1);
    actionSetEndFunc(actionOverAll);
    vblankCallAdd(gBattleVblankCall2);
    vblankCallAdd(gBattleVblankCall3);
    gDisplayOn = 1;
    gBattle.menuMember = 0;
    gEndFrames = 0;
    do {
        if (go && cameraScriptRunning(0) == 0 && timelineIsRunning(0) == 0) {
            go = battleBegin();
        }
        frameBegin();
        SetRotMatrix(gCameraMatrix);
        SetTransMatrix(gCameraMatrix);
        SetStack(0x1F8003FC);
        drawPanels();
        if (gDevMachine != 0) {
            func_803412F0();
        }
        ResetStack();
        if (gElementField.endWait == 0 && gEndFrames == 0) {
            aiRunScripts();
            ordersRun();
            menuParty();
            fighterLoad();
        }
        messageLoad();
        textToVram();
        messageOpen();
        if (gElementField.endWait == 0) {
            if (gEndFrames == 0) {
                if (gBattle.running != 0) {
                    menuCamera();
                }
            } else {
                gEndFrames--;
            }
        } else {
            gElementField.endWait--;
        }
        frameEnd();
    } while ((u8)battleGoesOn() != 0);
    keepStolen();
    targetFadeNobody();
    battleEnd();
    while (filesLoading() != 0) {
        frameBegin();
        SetRotMatrix(gCameraMatrix);
        SetTransMatrix(gCameraMatrix);
        frameEnd();
    }
}
/* No critical hit: who acts and the target. */
void hitNoCritical(void) {
    BattleChar *t = gBattleChars;
    s32 a = gHit.target;
    s32 b = gHit.who;

    t[a].flags &= ~4;
    t[b].flags &= ~4;
}

/* Both miss. (hitKind: 0: damage, 1: nothing, 2: misses, 3: heals, 0xFF: not known yet) */
void hitMissesBoth(void) {
    BattleChar *t = gBattleChars;
    s32 a = gHit.target;
    s32 b = gHit.who;

    t[a].hitKind = 2;
    t[b].hitKind = 2;
}

/* Only the target does. */
void hitMissesTarget(void) {
    gBattleChars[gHit.target].hitKind = 2;
}

/* The same if the element did not work. */
void hitMissesBothIfFailed(void) {
    if (!gHit.works) {
        hitMissesBoth();
    }
}

/* If the hit does not work, it misses. */
void hitMissesTargetIfFailed(void) {
    if (!gHit.works) {
        hitMissesTarget();
    }
}

/* Nothing happens to the target. */
void hitDoesNothing(void) {
    BattleChar *t = gBattleChars;
    BattleChar *e;

    t[gHit.target].hitKind = 1;
    e = &t[gHit.who];
    if (e->hitKind == 0xFF) {
        e->hitKind = 1;
        hitNoCritical();
    }
}

/* It heals. */
void hitHeals(void) {
    BattleChar *t = gBattleChars;
    s32 a = gHit.target;
    s32 b = gHit.who;

    t[a].hitKind = 3;
    t[b].hitKind = 3;
    hitNoCritical();
}

/* It does damage. */
void hitDamages(void) {
    BattleChar *t = gBattleChars;
    s32 a = gHit.target;
    s32 b = gHit.who;

    t[a].hitKind = 0;
    t[b].hitKind = 0;
}

/* Accessories: who acts does 125 percent, the target takes 75. */
void hitEquipmentBonus(void) {
    FighterBonus *t = gFighterBonuses;
    BattleHit *c = &gHit;

    if (t[c->who].flags & 4)
        c->damage = c->damage * 125 / 100;
    if (t[c->target].flags & 8)
        c->damage = c->damage * 75 / 100;
}

/* Does an attack hit? Every hit of the combo before raises the chance; somebody who sleeps is always hit and wakes up. */
void hitRollAttack(void) {
    s32 i, n;
    Battle *g = &gBattle;
    s32 k;

    gHit.chance = gHit.byStats->hits[k = g->which] * gHit.byStats->percent[1] / 100;
    n = 0;
    if (gHit.who < 3) {
        n = gBattle.comboBonus[0];
    }
    gHit.chance -= gHit.evade;
    if (gHit.chance < 0) {
        gHit.chance = 0;
    }
    for (i = 0; i < n; i++) {
        gHit.chance += (gComboLimits[k] - gHit.chance) * gComboSpeeds[k] / 100;
        if (gHit.chance >= 100) {
            gHit.chance = 99;
        }
    }
    if (gHit.byStatus[1] & 0x1000) {
        gHit.chance = 99;
    }
    if (gFighters[gBattle.fighter].s.status & 0x20000) {
        gHit.chance /= 2;
    }
    if (gHit.toStatus[0] & STATUS_SLEEP) {
        gHit.chance = 100;
        gFighters[gHit.target].timers[gStatusTimers[0xE]] = 0;
        gHit.toChar->itemStatus &= statusBitsWithout(0xE);
    }
    if ((u16)randomRange(0, 1000) > gHit.chance * 10) {
        gHit.miss = 1;
    }
    if (gHit.miss != 0) {
        gBattleChars[gHit.target].hitKind = 2;
        if (gBattleChars[gHit.who].hitKind == 0xFF) {
            gBattleChars[gHit.who].hitKind = 2;
            hitNoCritical();
        }
    }
}

/* Does an element work? */
u8 hitRollElement(void) {
    gHit.works = 0;
    if ((u16)randomRange(1, 0x63) <= gHit.element->chance) {
        gHit.works = 1;
    }
    return gHit.works;
}

/* Does the target resist the weapon, or is the weapon made for it? */
void hitWeaponKind(void) {
    BattleHit *d = &gHit;

    if (d->resists & d->byStatus[1]) {
        d->resisted = 1;
    }
    if (d->goodAgainst & d->toStatus[1]) {
        d->critical = 1;
    }
}

/* The same for an element. */
void hitElementKind(void) {
    u32 m = gHit.toStatus[1] & 0xE007FFFF;

    if (gHit.element->cures2 & m) {
        gHit.critical = 1;
    }
}

/* How well the colors of attack, target and field go together. */
void hitColors(s32 a) {
    s32 i;
    s32 k;

    for (i = 0; i < 7; i++) {
        gColorCounts[i] = gHit.attackColors[i];
    }
    for (i = 0; i < 6; i++) {
        if (gColorCounts[i] != 0 && gColorCounts[gOppositeColor[i]] != 0) {
            k = gColorCounts[i] > gColorCounts[gOppositeColor[i]] ? gColorCounts[gOppositeColor[i]] : gColorCounts[i];
            gColorCounts[i] -= k;
            gColorCounts[gOppositeColor[i]] -= k;
        }
    }
    for (i = 0; i < 7; i++) {
        if (gHit.fieldColors[i] != 0) {
            if (gColorCounts[gOppositeColor[i]] != 0) {
                if (i != 6) {
                    k = gHit.fieldColors[i] >= gColorCounts[gOppositeColor[i]] ? gColorCounts[gOppositeColor[i]] : gHit.fieldColors[i];
                    gColorCounts[gOppositeColor[i]] -= k;
                }
            } else if (gColorCounts[i] != 0) {
                gColorCounts[i] += gHit.fieldColors[i];
            }
            if (gHit.targetColors[i] != 0) {
                gHit.targetColors[i] += gHit.fieldColors[i];
            }
        }
    }
    for (i = 0; i < 6; i++) {
        gColorCounts[i] -= gHit.targetColors[i];
    }
    if (gColorCounts[gHit.color] < 0) {
        gHit.colors = 500;
    } else {
        gHit.colors = gColorPower[gColorCounts[gHit.color]];
    }
    if ((u8)a != 0) {
        switch (gElementFieldPower & 3) {
        case 1:
            gHit.colors /= 2;
            break;
        case 2:
            gHit.colors = gHit.colors * 300 / 200;
            break;
        }
    }
}

/* The last step: damage, nothing or healing; a: of an element. */
void hitFinish(u8 a) {
    u8 m = 0;
    u8 c = 0;

    gHit.damage = gHit.colored * (gHit.percent + 100) / 100;
    if (gHit.damage < 0) {
        gHit.damage = 0;
    }
    if (a != 0) {
        if (gHit.toStatus[1] & 0x10000) {
            m = 1;
        }
        if (gHit.toStatus[1] & 0x4000) {
            c = 1;
        }
        if (gHit.absorbs != 0) {
            if (gHit.absorbs & gHit.element->color) {
                c = 1;
            }
        }
    } else {
        if (gHit.toStatus[1] & 0x8000) {
            m = 1;
        }
        if (gHit.toStatus[1] & 0x2000) {
            c = 1;
        }
    }
    if (m != 0) {
        gHit.damage = -1;
        hitMissesBoth();
        if (gBattle.kind != 1) {
            gHit.miss = 1;
        }
    } else {
        if (gHit.color == gOppositeColor[gHit.toColor]) {
            gHit.damage = gHit.damage * 300 / 200;
        }
        hitEquipmentBonus();
        if (gHit.damage != 0) {
            if (c != 0) {
                hitHeals();
            } else {
                hitDamages();
            }
            if (gHit.byStatus[1] & 0x40000) {
                gBattleChars[gHit.who].hitKind = 3;
                gBattleChars[gHit.who].damage = gHit.damage;
            }
        } else {
            hitDoesNothing();
        }
    }
    gBattleChars[gHit.target].damage = gHit.damage;
}

/* The same for damage that is fixed. */
void hitFinishFixed(void) {
    BattleHit *d = &gHit;
    u8 f1 = 0;
    u8 f2 = 0;

    if (d->damage < 0)
        d->damage = 0;
    if (d->toStatus[1] & 0x8000)
        f1 = 1;
    if (d->toStatus[1] & 0x2000)
        f2 = 1;
    if (f1) {
        d->damage = -1;
        hitMissesBoth();
        if (gBattle.kind != 1)
            d->miss = 1;
    } else {
        hitEquipmentBonus();
        if (d->damage != 0) {
            if (f2)
                hitHeals();
            else
                hitDamages();
            if (gHit.byStatus[1] & 0x40000) {
                gBattleChars[gHit.who].hitKind = 3;
                gBattleChars[gHit.who].damage = gHit.damage;
            }
        } else {
            hitDoesNothing();
        }
    }
}

/* Damage of an attack: critical hits, luck. */
void hitAttackDamage(void) {
    s32 lo = 0;
    s32 hi = 0xF;
    u8 c;

    if (gHit.resisted != 0) {
        gHit.reduced = gHit.reducedBefore = gHit.reduced * 3 / 4;
    }
    gHit.colored = gHit.reduced * gHit.colors / 1000;
    if (gHit.toStatus[0] & 0x100) {
        lo = 5;
    }
    if ((gBattleChars[gHit.who].flags >> 15) & 1) {
        hi = 7;
    }
    if ((u16)randomRange(lo, gHit.criticalRange) >= hi) {
        gHit.critical = 1;
    }
    if (gHit.critical != 0) {
        s32 n = gHit.target;
        s32 m = gHit.who;

        gBattleChars[n].flags |= 4;
        gBattleChars[m].flags |= 4;
        c = gWeaponLuck[gHit.byStats->weaponKind * 16 + 15];
        if ((s8)c < 0) {
            gHit.percent = ~((u8)~c + 1) + 1;
        } else {
            gHit.percent = (u8)c;
        }
    } else {
        hitNoCritical();
        gHit.percent = 0;
    }
    if (gHit.target < 3 && gBattle.defending[gHit.target] != 0) {
        gHit.colored /= 2;
    }
    hitFinish(0);
}

/* Damage of an element. */
void hitElementDamage(void) {
    u8 v;
    s32 x, f, g;

    v = gFighters[gHit.target].items[1].color;
    if (gHit.resisted != 0) {
        gHit.reduced = gHit.reducedBefore = gHit.reduced * 3 / 4;
    }
    gHit.colored = gHit.reduced * gHit.colors / 1000;
    gHit.percent = randomRange(0, 5);
    if (gHit.critical != 0) {
        gHit.percent = 0x32;
        f = gHit.target;
        g = gHit.who;
        gBattleChars[f].flags |= 4;
        gBattleChars[g].flags |= 4;
    } else {
        hitNoCritical();
    }
    if (gFighters[gHit.target].stats.percent[5] < 100) {
        gHit.colored = gHit.colored * 120 / 100;
    } else if (gFighters[gHit.target].stats.percent[5] > 100) {
        gHit.colored = gHit.colored * 80 / 100;
    }
    x = gColorNumber[gHit.toStatus[1] & 0x3F];
    if (x != 0) {
        x--;
        if (gOppositeColor[x] == gColorNumber[gHit.element->color >> 2] - 1) {
            gHit.colored = gHit.colored * 120 / 100;
        } else if (x == gColorNumber[gHit.element->color >> 2] - 1) {
            gHit.colored = gHit.colored * 80 / 100;
        }
    }
    if (v & 2) {
        if (gOppositeColor[v >> 2] == gColorNumber[gHit.element->color >> 2] - 1) {
            gHit.colored = gHit.colored * 150 / 100;
        }
    }
}

/* The damage of an element, then the end of the hit. */
void hitElementDamageFinish(void) {
    hitElementDamage();
    hitFinish(1);
}

/* The last step of healing; for some targets it is damage. */
void hitFinishHeal(void) {
    BattleHit *d = &gHit;
    u16 t = d->strength;
    s16 a;
    s16 b;

    d->strengthBefore = t;
    a = ((s16)t * d->power) / 1000;
    d->reduced = a;
    b = (a * d->colors) / 1000;
    d->colored = b;
    d->damage = b;
    if (b >= 1000)
        d->damage = 999;
    gBattleChars[d->target].damage = d->damage;
    hitEquipmentBonus();
    if (d->damage != 0) {
        if (d->toStatus[1] & 0x02000000) {
            gBattleChars[d->target].hitKind = 0;
        } else {
            hitHeals();
        }
    } else {
        hitDoesNothing();
    }
}

/* Damage whose HP go to who acts. */
void hitDrain(void) {
    hitElementDamage();
    gHit.damage = gHit.colored * (gHit.percent + 100) / 100;
    if (gHit.damage < 0) {
        gHit.damage = 0;
    }
    if (gHit.toStatus[1] & 0x10000) {
        hitMissesBoth();
        gHit.damage = -1;
        if (gBattle.kind != 1) {
            gHit.miss = 1;
        }
    } else {
        if (gHit.color == gOppositeColor[gHit.toColor]) {
            gHit.damage = gHit.damage * 300 / 200;
        }
        hitEquipmentBonus();
        if (gHit.damage != 0) {
            gBattleChars[gHit.who].hitKind = 3;
            gBattleChars[gHit.target].hitKind = 0;
        } else {
            hitDoesNothing();
        }
    }
    if (gHit.element->extra != 0) {
        gBattleChars[gHit.who].damage = gHit.damage / gHit.element->extra;
    } else {
        gBattleChars[gHit.who].damage = gHit.damage;
    }
    gBattleChars[gHit.target].damage = gHit.damage;
}

/* The same for a fixed number. */
void hitFinishFixedHeal(void) {
    BattleHit *c = &gHit;

    c->damage = c->strength;
    hitEquipmentBonus();
    gBattleChars[c->target].damage = c->damage;
    if (c->damage) {
        if (c->toStatus[1] & 0x2000000) {
            hitDamages();
        } else {
            hitHeals();
        }
    } else {
        hitDoesNothing();
    }
}

/* Strength of an attack: a sum of random numbers for each side. */
void hitAttackStrength(void) {
    s32 i;
    s32 a;
    s32 b;
    s32 t;

    i = 0;
    a = 0;
    if (gHit.nattack >= 0) {
        do {
            i++;
            a += gHit.attack * 100 - gHit.attack * (u16)randomRange(0, gHit.by->items[0].luck);
        } while (i <= gHit.nattack);
        i = 0;
    }
    b = i;
    if (gHit.ndefense >= 0) {
        do {
            i++;
            b += gHit.defense * 100 - gHit.defense * (u16)randomRange(0, gHit.to->items[1].luck);
        } while (i <= gHit.ndefense);
    }
    gHit.strength = (a - b) * gHit.power / 20000;
    t = (gHit.attack - gHit.defense) / 2;
    if (gHit.strength < t) {
        gHit.strength = t;
    }
    if (gHit.strength < 0) {
        gHit.strength = randomRange(0, 3);
    }
    gHit.strengthBefore = gHit.strength;
    gHit.reduced = gHit.strength;
}

/* Strength of an element. */
void hitElementStrength(void) {
    s32 i, s, t, r;

    for (i = 0, s = 0; i <= gHit.nmagic + gHit.magic; i++) {
        s32 r = (u16)randomRange(0, (u16)gHit.element->luck);

        s += gHit.element->power * 100 - gHit.element->power * r;
    }
    for (i = 0, t = 0; i <= gHit.nmagicDefense; i++) {
        s32 r = (u16)randomRange(0, gHit.to->items[1].luck);

        t += gHit.magicDefense * 100 - gHit.magicDefense * r;
    }
    gHit.strength = (s - t) * gHit.power / 400000;
    r = (gHit.element->power - gHit.magicDefense) / 4;
    if (gHit.strength < r) {
        gHit.strength = r;
    }
    if (gHit.strength < 0) {
        gHit.strength = (u16)randomRange(0, 3);
    }
    gHit.strengthBefore = gHit.strength;
    gHit.reduced = gHit.strength;
    if (gFighters[gHit.who].stats.percent[4] > 100) {
        gHit.reduced = gHit.strength * 120 / 100;
    }
    if (gFighters[gHit.who].stats.percent[4] < 100) {
        gHit.reduced = gHit.reduced * 80 / 100;
    }
}

/* How much is healed. */
void hitHealStrength(s16 percent) {
    s32 i, sum;

    sum = i = 0;
    for (; i <= gHit.nmagic; i++) {
        sum += percent * 100 - (u16)randomRange(0, (u16)percent);
    }
    gHit.strength = sum / 400;
    if (gHit.strength < 0)
        gHit.strength = 1;
}

/* Healing with the strength in Element.chance. */
void hitHealStrengthA(void) {
    hitHealStrength(gHit.element->chance);
}

/* Healing with the strength in Element.luck. */
void hitHealStrengthC(void) {
    hitHealStrength(gHit.element->luck);
}

/* Strength of an element that uses the attack of the weapon. */
void hitTechStrengthOf(s16 a) {
    s32 i, s, t, v;

    i = 0;
    s = 0;
    for (; i <= gHit.nattack; i++) {
        s += a * 100 - a * (u16)randomRange(0, (u16)gHit.element->luck);
    }
    i = 0;
    t = 0;
    for (; i <= gHit.ndefense; i++) {
        t += gHit.defense * 100 - gHit.defense * (u16)randomRange(0, gHit.to->items[1].luck);
    }
    gHit.strength = (s - t) * gHit.power / 400000;
    v = (gHit.attack - gHit.defense) / 4;
    if (gHit.strength < v) {
        gHit.strength = v;
    }
    if (gHit.strength < 0) {
        gHit.strength = 1;
    }
    gHit.reduced = gHit.strengthBefore = gHit.strength;
}

/* The strength of a tech is Element.power. */
void hitTechStrength(void) {
    hitTechStrengthOf(gHit.element->power);
}

/* Items heal a fixed number. */
void hitFixedHealStrength(void) {
    gHit.strength = (u16)gHit.element->chance;
}

/* PiggyBoink: stronger by a number of the saved game. */
void hitPiggyBoinkStrength(s16 factor) {
    hitTechStrengthOf((s16)((u16)gHit.element->power + gSavePiggyBoink * factor));
}

/* Give back stamina, at most 7.0. */
void hitGiveStamina(s16 points) {
    Fighter *t = gFighters;
    BattleHit *c = &gHit;

    if ((s16)(t[c->target].s.stamina += points * 10) >= 0x47) {
        t[c->target].s.stamina = 0x46;
    }
}

/* Used elements of the target can be used again, each with this chance in percent. */
void hitRecoverElements(s16 chance) {
    s32 i;

    for (i = 0; i < 80; i++) {
        if ((u16)randomRange(0, 99) < chance) {
            u16 v = gFighters[gHit.target].gridState[i];

            if (v & 1)
                gFighters[gHit.target].gridState[i] = v & 0xFFFE;
        }
    }
}

/* The target gets a status (its number and the word it is in), if it is not immune and does not have it. */
void statusAdd(u8 number, u8 word) {
    u32 m;
    s32 j;
    BattleHit *d;
    u8 k;

    m = statusBit(number);
    d = &gHit;
    j = word;
    if (!(m & d->toStatus[j]) && !(d->immune[j] & statusBit(number))) {
        charStatus(d->toChar)[j + 2] |= m;
        if (m & gTimedStatus[j]) {
            k = gStatusTimers[number + (j << 5)];
            d->toTimers->b[k] = gTimerLengths[k] * d->time;
            if (j == 0 && (m & STATUS_FROZEN)) {
                gFighters[d->target].s.defends = 1;
                gDefendStarts = 1;
                gFighters[d->target].s.wait += 3;
            }
        }
    }
}

/* Take a status away again; c: from who acts. */
void statusRemove(u8 a, u8 b, u8 c) {
    u32 m = statusBit(a);

    if (c != 0) {
        charStatus(gHit.byChar)[b + 2] &= ~m;
    } else {
        charStatus(gHit.toChar)[b + 2] &= ~m;
    }
    if (m & gTimedStatus[b]) {
        if (c != 0) {
            gFighters[gHit.who].timers[gStatusTimers[a + b * 32]] = 0;
        } else {
            gHit.toTimers->b[gStatusTimers[a + b * 32]] = 0;
        }
    }
}

/* Try to give the target status a and b (31 to 29 of b: ...); 1: one of them worked. */
u8 statusTry(s32 a, s32 b) {
    s32 v[2];
    u8 r = 0;
    u8 f = 0;
    s32 m, i, j, h, p;

    if (gHit.toStatus[1] & 0x10000) {
        return 0;
    }
    m = b & 0xE0000000;
    v[0] = a;
    v[1] = b;
    if (m != 0) {
        Character *o = gHit.toChar;
        u8 g = (u32)(o->accessories[0] - 0xF9) < 3;

        if ((u32)(o->accessories[1] - 0xF9) < 3) {
            g = 1;
        }
        if ((u32)(o->accessories[2] - 0xF9) < 3) {
            g = 1;
        }
        if (g) {
            if (o->itemStatus2 & m) {
                o->itemStatus2 &= 0x1FFFFFC0;
            }
            gHit.toStatus[1] &= 0x1FFFFFC0;
            f = 1;
            v[1] |= gHit.element->color >> 2;
        } else {
            v[1] = b & 0x1FFFFFC0;
        }
    }
    if (v[1] & 0x3F) {
        gHit.toChar->status2 &= ~0x3F;
    }
    h = gHit.element->chance;
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 0x20; i++) {
            if (hasStatusBit(v[j], (u8)i) != 0) {
                if (!(gHit.immune[j] & statusBit((u8)i))) {
                    u8 ok;

                    if (hasStatusBit(gHit.weak[j], (u8)i) != 0) {
                        p = h << 1;
                    } else {
                        p = h;
                    }
                    ok = 1;
                    if (f) {
                        if (j == 1 && (i < 6 || i > 0x1C)) {
                            statusAdd((u8)i, 1);
                            ok = 0;
                        }
                    }
                    if (ok) {
                        if (p >= (u16)randomRange(1, 0x63)) {
                            statusAdd((u8)i, (u8)j);
                            r = 1;
                        }
                    }
                }
            }
        }
    }
    return r;
}

/* Nothing to do at the end of an attack. */
void hitAttackEnd(void) {
}

/* The status of the element. */
u8 statusTryElement(void) {
    return statusTry(gHit.element->cures, gHit.element->cures2 & 0xE007FFFF);
}

/* All of them for sure. */
void statusAddAll(u32 bits, u8 word) {
    s32 i;

    for (i = 0; i < 0x20; i++) {
        if (hasStatusBit(bits, i)) {
            statusAdd(i, word);
        }
    }
}

/* Take all of them away. */
void statusRemoveAll(s32 bits, u32 bits2, s32 ofActor) {
    u32 m[2];
    s32 i, j;

    m[0] = bits;
    m[1] = bits2;
    for (j = 0; j < 2; j++) {
        for (i = 0; i < 0x20; i++) {
            if (hasStatusBit(m[j], i)) {
                statusRemove(i, j, ofActor);
            }
        }
    }
}

/* The element takes its status away. */
void statusCureElement(void) {
    statusRemoveAll(gHit.element->cures, gHit.element->cures2 & 0xE007FFFF, 0);
}

/* statusTry again. */
u8 statusTryThrough(void) {
    return ((u8 (*)())statusTry)() /* its own arguments go through */;
}

/* Who is hit wakes up and is no longer confused, unless the hit does just that. */
void statusWakeUp(s32 hitStatus) {
    if (!(hitStatus & 0x4000)) {
        statusRemove(0xE, 0, 0);
    }
    if (!(hitStatus & 0x100000)) {
        statusRemove(0x14, 0, 0);
    }
}

/* Does nothing. */
void hitEmpty(void) {
}

/* Nothing to do at the end of an element. */
void hitElementEnd(void) {
}

/* Draw the field: its three colors, and level stars when all are the same. */
void drawField(void) {
    s32 i;
    u8 same = 1;
    u8 first = 1;
    u8 val, v;

    fontSelect(0x80);
    fontDraw(8, 0x18, 1, 2, 0x80808080);
    for (i = 0; i < 12; i++) {
        fontSelect(gFieldSprites[gFieldColors[i]]);
        if (gFieldColors[i] == 4) {
            fontDraw(8, 0x18, i + 1, 3, 0x40404040);
        } else {
            fontDraw(8, 0x18, i + 1, 2, 0x80808080);
        }
    }
    fontSelect(0x80);
    if (gElementField.trapState == 1 || gElementField.trapState == 3 || gElementField.trapState == 4) {
        fontDraw(8, 0x18, 2, 2, 0x80808080);
        i = 0xB;
        if (gElementField.traps[1] != 0) {
            i = 0xA;
        }
        fontDraw(8, 0x18, i, 2, 0x80808080);
        i = 9;
        if (gElementField.traps[0] != 0) {
            Element *t = &gBattleElements[gElementField.traps[0]];

            i = gFieldColorPlace[gColorNumber[t->color >> 2]];
        }
        fontDraw(8, 0x18, i, 2, 0x80808080);
    }
    for (i = 0; i < 3; i++) {
        v = gFieldColors[i * 4];
        if (v == 0x21) {
            continue;
        }
        if (!first) {
            if (val != v) {
                same = 0;
                break;
            }
        } else {
            val = v;
            first = 0;
        }
    }
    if (same) {
        fontSelect(0x10);
        fontDraw(0x3B, 0x1B, 0x26, 2, 0x80808080);
        splitDigits(gSave.summonStars);
        if (gDigits[7] != 0xFF) {
            fontDraw(0x45, 0x1C, gDigits[7] + 0xF, 2, 0x80808080);
        }
        fontDraw(0x49, 0x1C, gDigits[8] + 0xF, 2, 0x80808080);
        fontDraw(0x4E, 0x1B, 0x27, 2, 0x80808080);
        splitDigits(gSave.stars);
        i = 0;
        if (gDigits[7] != 0xFF) {
            fontDraw(0x54, 0x1C, gDigits[7] + 0xF, 2, 0x80808080);
            i = 1;
        }
        fontDraw(i * 4 + 0x54, 0x1C, gDigits[8] + 0xF, 2, 0x80808080);
        gFieldWholeColor = 0;
        for (i = 0; i < 3; i++) {
            if (gFieldColors[i * 4] != 0x21) {
                gFieldWholeColor = gFieldColors[i * 4];
                break;
            }
        }
    } else {
        gFieldWholeColor = 0;
    }
    if (gElementField.showsColors != 0) {
        fontSelect(0xB8);
        for (i = 0; i < 7; i++) {
            if (gElementField.shownColors[i] != 0) {
                fontDrawPlain(i * 0x10 + 0x68, 0x10, gFieldCountGlyphs[gElementField.shownColors[i]]);
            }
        }
    }
}

/* The sign for the speed: R2 fast, L2 slow. */
void drawSpeedSign(void) {
    if (gFontsLoaded && gTimeShifterNow) {
        fontSelect(0xB0);
        if (gSpeedButtonsWork) {
            u16 f = gControllers->held;

            if (f & 2) {
                fontDraw(0xE8, 0x90, 1, 3, 0x80808080);
            } else if (f & 1) {
                fontDraw(0xE8, 0x90, 2, 3, 0x80808080);
            }
        }
    }
}

/* Two sets of colors take turns, every half second. */
void blinkColors(void) {
    RECT r;

    gBlink.left -= gFrames;
    if (gBlink.left < 0) {
        u8 *k = &gBlinkWhich; /* FAKE: is gBlink.which */

        do { /* FAKE */
            gBlink.left = 0x1E;
            *k = 1 - *k;
            r.x = 0x110;
            r.y = 0xF3;
            r.w = 0x10;
            r.h = 1;
            LoadImage(&r, (u32 *)gBlinkClut[*k]);
        } while (0);
    }
}
typedef struct {
    u16 x, y;
} PanelPos;
#define PANEL_BAR ((void (*)(u16, u16, u16, u16, s32))drawFrame) /* FAKE: declared without the real types where it was used */

/* The panels of the party: HP, stamina, name, elements that are left, status; then the menu and what else is shown.
 * Returns nothing, though declared so. */
s32 drawPanels(void) {
    s32 unused[4]; /* FAKE: never used, keeps the stack slot */
    s32 i;
    u8 neg;
    s32 t;
    u8 on = 1;
    s32 k, j, xo, xp, base;
    u8 col;
    s16 v, w;
    PanelPos *pos;
    FighterState *c;
    s32 d, n;

    blinkColors();
    t = (s32)gPacket;
    drawSpeedSign();
    if ((cameraScriptRunning(0) || timelineIsRunning(0)) && gPanelsHideInScenes)
        return;
    if (gBattle.running == 0)
        return;
    if (gBattle.displayOn != 0) {
        for (i = 0; i < 3; i++) {
            FighterStates *q = gFighterStates;
            s32 *a;

            {
                PanelPos *first = (PanelPos *)&q->s.panelX; /* FAKE: own block, gcc then moves `q` out of the loop */

                pos = (PanelPos *)(i * sizeof(Fighter) + (s32)first); /* &c->pos */
            }
            a = &gPanelHpColors[i];
            c = &gFighterStates[i].s;
            if (c->panelOn == 0)
                continue;
            if (gStatusRefresh.v) {
                countFieldColor(0x40);
                gPanelHp[i] = gFighters[i].c.hp;
                gPanelMostHp[i] = gFighters[i].c.maxHp;
                *a = 0x80808080;
                gBattleChars[i].flags &= 0x7FFFFFFF;
                if (gPanelMostHp[i] / 4 >= gPanelHp[i]) {
                    gPanelHpColors[i] = 0x4080;
                    gBattleChars[i].flags |= 0x80000000;
                }
                if (gPanelMostHp[i] / 8 >= gPanelHp[i]) {
                    gPanelHpColors[i] = 0x3080;
                    gBattleChars[i].flags |= 0x80000000;
                }
                c->hasStatusSign = 0;
                if (c->status2 & 0x3F) {
                    for (j = 0; j < 6; j++) {
                        if (hasStatusBit(c->status2, j)) {
                            c->statusSign = gStatusSprites[j];
                            break;
                        }
                    }
                    c->hasStatusSign = 1;
                }
            }
            if ((gControllers->held & 0x100) && gEffectRuns)
                on = 0;
            if (on == 0)
                continue;
            fontSelect(0x10);
            splitDigits(gPanelHp[i]);
            for (j = 0, k = 0; j < 3; j++) {
                if (gDigits[j + 6] != 0 || k != 0 || j == 2) {
                    k++;
                    fontDrawColored(pos->x + gPanelHpX + j * 8, pos->y + gPanelHpY, gDigits[j + 6] + 1, gPanelHpColors[i]);
                }
            }
            splitDigits(gPanelMostHp[i]);
            xp = 0;
            for (j = 0, k = 0; j < 3; j++) {
                if (gDigits[j + 6] != 0xFF || k != 0) {
                    k++;
                    n = xp * 8 + 0x20; /* FAKE: own variable, so that gcc counts it up by 8 */
                    fontDrawColored(pos->x + gPanelHpX + n, pos->y + gPanelHpY, gDigits[j + 6] + 1, gPanelHpColors[i]);
                    xp++;
                }
            }
            neg = 0;
            fontDrawColored(pos->x + gPanelHpX + 0x18, pos->y + gPanelHpY, 0xB, gPanelHpColors[i]);
            col = 0xE;
            base = 0;
            v = c->stamina;
            w = v;
            if (v < 0) {
                v = ~v + 1;
                w = v;
                neg = 1;
                col = 0x1A;
                base = 0xC;
            }
            splitDigits(w);
            k = 0;
            if (gDigits[6] != 0xFF) {
                s32 d = base + 0xF;

                fontDrawColored(pos->x + gPanelHpX + 0x26, pos->y + gPanelHpY + 0xB, gDigits[6] + d, 0x80808080);
                k = 1;
            }
            if (gDigits[7] == 0xFF)
                gDigits[7] = 0;
            d = base + 0xF;
            fontDrawColored(pos->x + gPanelHpX + (s16)(k * 5 + 0x26), pos->y + gPanelHpY + 0xB, gDigits[7] + d, 0x80808080);
            fontDrawColored(pos->x + gPanelHpX + (s16)((k + 1) * 5 + 0x26), pos->y + gPanelHpY + 0xB, base + 0x19, 0x80808080);
            fontDrawColored(pos->x + gPanelHpX + (s16)((k + 2) * 5 + 0x26), pos->y + gPanelHpY + 0xB, gDigits[8] + d, 0x80808080);
            fontDrawPlain(pos->x + gPanelHpX + 0x1E, pos->y + gPanelHpY + 0xB, col);
            if (neg && w > 70) {
                v = 70;
                w = v;
            }
            w = w * 100 / 140;
            PANEL_BAR(pos->x + gPanelStaminaX, pos->y + gPanelStaminaY, 0x34, 4, 0);
            PANEL_BAR(pos->x + gPanelStaminaX + 1, pos->y + gPanelStaminaY + 1, w, 2, gStaminaSprites[(s16)(v / 10) + neg * 8]);
            PANEL_BAR(pos->x + gPanelStaminaX + 1, pos->y + gPanelStaminaY + 1, 0x32, 2, 0);
            if (c->gridRow > c->topRow)
                c->gridRow = c->topRow;
            xo = c->gridRow + 1;
            v = c->gridRow;
            splitDigits(xo);
            fontDrawColored(pos->x + gPanelLevelX, pos->y + gPanelLevelY, gDigits[8] + 1, 0x408040);
            fontDrawColored(pos->x + gPanelLevelX - 5, pos->y + gPanelLevelY + 6, 0xD, 0x408040);
            fontSelect(4);
            xo = 0;
            for (j = 0; j < 6; j++) {
                fontDrawPlain(pos->x + gPanelNameX + xo, pos->y + gPanelNameY, gFighters[i].nameGlyphs[j]);
                if (gFighters[i].nameGlyphs[j] >= 100)
                    xo += gGlyphWidths[gFighters[i].nameGlyphs[j] - 0x5A];
                else
                    xo += 4;
            }
            fontSelect(8);
            for (j = 0; j < 8; j++) {
                if (v < 0)
                    col = 2;
                else if (j == v)
                    col = 1;
                else if (j < v)
                    col = 3;
                else
                    col = 2;
                for (k = 0; k < 10; k++) {
                    if (gStartGrids[i][j * 10 + k] != 0) {
                        fontDraw(pos->x + gPanelGridX + j * 4, pos->y + gPanelGridY + k * 2, col, 1, 0x80808080);
                    }
                }
            }
            col = 1;
            if (gBattle.choice == 1 && gBattle.menuPage >= 2 && gBattle.menuPage < 4 && gBattle.partyStopped == 0) {
                if (gBattle.running && (gBattleFrame & 0x1F) >= 0x10)
                    col = gBattle.panelFrames[i];
            } else if (gBattle.running && i == gBattle.fighter && gBattle.partyStopped == 0 && (gBattleFrame & 0x1F) >= 0x10) {
                col = 2;
            }
            fontSelect(0x74);
            ((void (*)(s32, s32, s32, s32, s32))fontDrawInFront)(pos->x, pos->y + 1, col, 3, 0x80808080);
            if (c->hasStatusSign)
                fontDrawPlain(pos->x, pos->y + 1, c->statusSign);
            if (gStatusRefresh.v)
                gPanelStatus[i] = c->status & 0xBBBFFB39;
            if (gPanelStatus[i]) {
                fontSelect(0x78);
                for (j = 0, k = 0; j < 6; j++) {
                    if (gPanelStatus[i] & gStatusOfSign[j]) {
                        fontDrawPlain(pos->x + k * 8 + 6, pos->y - 6, j + 1);
                        k++;
                    }
                }
            }
        }
        gStatusRefresh.v = 0;
    }
    on = 1;
    if (gControllers->held & 0x100)
        on = gEffectRuns == 0;
    if (on) {
        monsterListDraw();
        windowsDrawTexts();
    }
    if (gBattle.displayOn) {
        on = 1;
        if (gControllers->held & 0x100)
            on = gEffectRuns == 0;
        if (on) {
            menuDraw();
            drawUsedElement();
            drawField();
            windowsDrawFighters();
        }
    }
    t = (s32)gPacket - t;
    if (!(gControllers->held & 0x100))
        gPacketReserve = t;
}

/* All windows. */
void drawWindows(void) {
    monsterListDraw();
    windowsDrawTexts();
    windowsDrawFighters();
}

/* Does nothing. */
void battleStartEmpty(void) {
    u8 unused[0x50];
    s32 a = 1;

    long long c = a;
    if (c) {
    }
}

/* Memory for the packets of the element list. */
void listMemoryGet(void) {
    s32 new_var;

    if (gListMemoryThere == 0) {
        gListMemory = (new_var = (s32)memAlloc(0x4B00, 0, 3));
        gListMemoryThere = 1;
    }
}

/* Free it. */
void listMemoryFree(void) {
    if (gListMemoryThere) {
        battleFrames(1);
        VSync(0);
        gListMemoryThere = 0;
        memFree((void *)gListMemory);
    }
}

/* No new colors for the field are waiting. */
void fieldColorsReset(void) {
    gBattle.fieldWait = 0;
    gBattle.fieldReplaced = 0;
    gBattle.fieldStep = 0;
    gBattle.fieldSteps = 5;
}

/* Put the cursor on the strongest attack that hits with 80 percent or more and that there is stamina for, if the player wants that. */
void menuBestAttack(void) {
    if ((gSaveSettings & 3) && (gSaveSettings & 2)) {
        s32 i;

        for (i = 2; i >= 0; i--) {
            if (gBattle.chances[i] >= 80) {
                s32 k;

                if (gFighters[gBattle.fighter].s.status & STATUS_FATIGUE)
                    k = (i * 500) / 40;
                else
                    k = i * 10;
                if (gFighters[gBattle.fighter].s.stamina >= k + 10) {
                    gBattle.line = i;
                    return;
                }
            }
        }
    }
}

/* Is this fighter there and alive? */
u8 fighterIsAlive(u8 who) {
    u8 r = 0;

    if (hasFighterBit(gTakingPart, who) != 0) {
        if (!(gFighters[who].s.status & STATUS_DOWN)) {
            r = gFighters[who].c.hp != 0;
        }
    }
    return r;
}

/* An action is over. */
void actionOver(void) {
    s32 i;

    gBattle.idle = 1;
    gBattle.actionEnded = 1;
    if (gBattle.caster < 3) {
        if (!(gFighters[gBattle.caster].s.status & STATUS_CONFUSED)) {
            gBattle.comboDone++;
        }
        gAttacksWaiting--;
    }
    for (i = 8; i >= 0; i--) {
        gBattleChars[i].partner = 0;
    }
    if (gMessageNext != gMessageShown) {
        gMessages[gMessageShown & 0xF].ready = 1;
    }
    if (gOrderStep1 != 0) {
        gBattle.fieldStep = 1;
        gOrderStep1 = 0;
    }
    gStatusRefresh.v = 1;
    switch (gElementField.trapState) {
    case 2:
        gElementField.trapState = 1;
        break;
    case 3:
        gElementField.traps[0] = 0;
        gElementField.trapState = 0;
        break;
    case 4:
        gElementField.traps[1] = 0;
        gElementField.trapState = 0;
        break;
    }
    if (gFighterLoad.arrived != 0) {
        gFighters[gFighterLoad.arrived - 1].s.actor->flags &= 0xFFFE;
        gFighterLoad.arrived = 0;
    }
    if (gElementField.showsColors != 0 && gElementField.colorAdded != 0) {
        soundPlay(gColorSounds[gBattleScripts->vars[0x29]], 0x400000, 0x80, 0x7F);
        gElementField.colorAdded = 0;
        for (i = 0; i < 7; i++) {
            gElementField.shownColors[i] = gElementField.colors[i];
        }
    }
    gBattle.isTech = 0;
}

/* Look at who chooses an element. */
void elementLookAtCaster(void) {
    Battle *d = &gBattle;

    d->cameraShot = 5;
    d->caster = d->fighter;
    targetLookEnd();
    if (d->inCombo == 0) {
        gCasters[0] = d->fighter;
        cameraScriptStartByName(0x306D6C65);
    }
}

/* Stop the camera script. */
void cameraScriptStop(void) {
    cameraScriptEndByName(0);
    timelineEnd(0);
}

/* An action is over, and its effects, too. */
void actionOverAll(void) {
    actionEnd();
    attackClear();
    actionOver();
    gBattleScripts->vars[0x2E] = 0;
}

/* Wait for everything that still runs, before a character is changed; script: with a camera script "aprN". */
void menuWaitForAction(s32 script, s32 unused) {
    cameraScriptStop();
    gBattle.cameraShot = 5;
    if ((u8)script)
        cameraScriptStartByName((randomRange(gMiddleView * 2, gMiddleView * 2 | 1) << 24) + 0x30727061);
    castersScript3();
    gLoadCancelled = 0;
    if (filesLoading())
        gLoadCancelled = 1;
    filesCancel();
    while (filesLoading())
        battleFrames(1);
    while (gAttackScripts)
        battleFrames(1);
    while (scriptsStillRun())
        battleFrames(1);
    attackFree();
    gBattle.attackReady = 0;
}

/* The camera for choosing a target. */
void targetCamera(void) {
    Battle *d = &gBattle;

    d->cameraShot = 5;
    cameraScriptStartByName((randomRange(gMiddleView * 2, (gMiddleView * 2) | 1) << 24) + 0x30727061);
    Kz_ActionRead();
    castersScript2();
    d->attackReady = 1;
    fighterTurnTo(d->target, d->fighter);
}

/* Nobody acts, no targets. */
void actionClear(void) {
    gBattle.caster3 = 0xFF;
    gBattle.caster2 = 0xFF;
    gBattle.caster = 0xFF;
    gBattle.targets[8] = 0xFF;
    gBattle.targets[7] = 0xFF;
    gBattle.targets[6] = 0xFF;
    gBattle.targets[5] = 0xFF;
    gBattle.targets[4] = 0xFF;
    gBattle.targets[3] = 0xFF;
    gBattle.targets[2] = 0xFF;
    gBattle.targets[1] = 0xFF;
    gBattle.targets[0] = 0xFF;
}

/* A turn begins; a: of the party. The combo starts again if fighter or target are not those of last time. */
void turnBegin(u8 a) {
    u8 f = 0;

    actionClear();
    gBattle.idle = 1;
    gBattle.actionEnded = 0;
    gComboStarts = 0;
    if (a != 0) {
        gBattle.ncommands = -1;
        if (gBattle.broken == 0) {
            if (gBattle.fighter != gBattle.lastFighter) {
                f = 1;
            } else if (gBattle.lastTargets[gBattle.fighter] != gBattle.target) {
                f = 1;
            }
        }
        if (f) {
            gBattle.chances[0] = gFighters[gBattle.fighter].c.accuracy - gFighters[gBattle.target].c.agility * gFighters[gBattle.target].stats.percent[3] / 100;
            gBattle.chances[1] = gFighters[gBattle.fighter].c.accuracy2 - gFighters[gBattle.target].c.agility * gFighters[gBattle.target].stats.percent[3] / 100;
            gBattle.chances[2] = gFighters[gBattle.fighter].c.accuracy3 - gFighters[gBattle.target].c.agility * gFighters[gBattle.target].stats.percent[3] / 100;
            gBattle.comboBonus[0] = 0;
            gBattle.lastTargets[gBattle.fighter] = gBattle.target;
            gComboStarts = 1;
            gBattle.lastFighter = gBattle.fighter;
        } else {
            gComboGoesOn = 1;
        }
        menuBestAttack();
    }
}

typedef struct {
    u8 pad0[0xEC];
    u8 caster, caster2, caster3, targets[9]; /* 0xEC */
} Casters; /* FAKE: gBattle from another start */

/* Who acts and who are the targets, from bits. */
void actionSetFighters(u16 actors, u16 targets) {
    s32 i;
    s32 n;
    s32 m;
    u8 *p;
    u8 ff = 0xFF;

    i = 6;
    p = gCasters + i;
    for (; i >= 0; i--) {
        *p-- = ff;
    }
    gCasterCount = 0;
    i = 0;
    n = i;
    m = i;
    for (; i < 9; i++) {
        if (hasFighterBit(actors, i)) {
            ((Casters *)((u8 *)&gBattle + n))->caster = i;
            gCasters[gCasterCount] = i;
            n++;
            gCasterCount++;
        }
        if (hasFighterBit(targets, i) && hasFighterBit(gTakingPart, i)) {
            ((Casters *)((u8 *)&gBattle + m))->targets[0] = i;
            m++;
        }
    }
    if (gBattle.targets[0] == 0xFF) {
        gBattle.targets[0] = gCasters[0];
    }
}

/* Next element in the row of the grid, ... */
u8 gridNext(u8 around) {
    u8 r = 1;
    s32 i;
    s32 n;
    s32 k;

    if (around) {
        i = gBattle.line + 1;
        for (n = 0; n < 10; n++) {
            if (i >= 10)
                i = 0;
            if (gStartGrids[gBattle.fighter][k = gBattle.gridRow * 10 + i] != 0 && !(gFighters[gBattle.fighter].gridState[k] & 0x40)) {
                gBattle.line = i;
                r = 0;
                break;
            }
            i++;
            if (i >= 11)
                i = 0;
        }
    } else {
        for (i = gBattle.line; i < 10; i++) {
            if (gStartGrids[gBattle.fighter][k = gBattle.gridRow * 10 + i] != 0 && !(gFighters[gBattle.fighter].gridState[k] & 0x40)) {
                gBattle.line = i;
                r = 0;
                break;
            }
        }
    }
    return r;
}

/* ... and the one before. around: from the last to the first again. */
u8 gridPrevious(u8 around) {
    u8 r = 1;
    s32 i;
    s32 n;
    s32 k;

    if (around) {
        i = gBattle.line - 1;
        for (n = 0; n < 10; n++) {
            if (i < 0)
                i = 9;
            if (gStartGrids[gBattle.fighter][k = gBattle.gridRow * 10 + i] != 0 && !(gFighters[gBattle.fighter].gridState[k] & 0x40)) {
                gBattle.line = i;
                r = 0;
                break;
            }
            i--;
            if (i < 0)
                i = 9;
        }
    } else {
        for (i = gBattle.line - 1; i >= 0; i--) {
            if (gStartGrids[gBattle.fighter][k = gBattle.gridRow * 10 + i] != 0 && !(gFighters[gBattle.fighter].gridState[k] & 0x40)) {
                gBattle.line = i;
                r = 0;
                break;
            }
        }
    }
    return r;
}

/* The nearest one; down: to the next, else to the one before; otherWay: or else the other way. */
void gridNearest(u8 down, u8 otherWay, u8 around) {
    if (otherWay) {
        if (down) {
            if (gridNext(around)) {
                gridPrevious(around);
            }
        } else {
            if (gridPrevious(around)) {
                gridNext(around);
            }
        }
    } else {
        if (down) {
            gridNext(around);
        } else {
            gridPrevious(around);
        }
    }
}

/* The nearest row from this one on with an element, down or up. */
s32 gridNearestRow(s32 row, s32 up) {
    s16 a = row;
    u8 b = up;
    s16 o = row;
    u8 r = 1;
    s32 i;

    if (b != 0) {
        while (a >= 0 && r != 0) {
            for (i = 0; i < 10; i++) {
                if (gStartGrids[gBattle.fighter][a * 10 + i] != 0 && !(gFighters[gBattle.fighter].gridState[a * 10 + i] & 0x40)) {
                    r = 0;
                    break;
                }
            }
            if (r != 0) {
                a--;
            }
        }
    } else {
        while (a <= gFighters[gBattle.fighter].s.gridRow && r != 0) {
            for (i = 0; i < 10; i++) {
                if (gStartGrids[gBattle.fighter][a * 10 + i] != 0 && !(gFighters[gBattle.fighter].gridState[a * 10 + i] & 0x40)) {
                    r = 0;
                    break;
                }
            }
            if (r != 0) {
                if (a + 1 > gFighters[gBattle.fighter].s.gridRow) {
                    a = o - 1;
                    break;
                }
                a++;
            }
        }
    }
    return a;
}

/* Can fighter a use element b now? Then its place goes to gPartnerPlaces[c]. */
s32 gridCanUse(u8 a, u16 b, u8 c) {
    s16 r = 0;
    Fighter *p = &gFighters[a];
    FighterState *s = &gFighters[a].s;
    s32 i;

    for (i = 0; i < 80; i++) {
        if (p->grid[i] == b) {
            if (!(gFighters[a].gridState[i] & 0xC1)) {
                gPartnerPlaces[c] = i;
                r = 1;
            }
            break;
        }
    }
    if (s->gridRow < i / 10) {
        r = 0;
    }
    if (s->stamina < 10) {
        r = 0;
    }
    if (s->status & 0x203000C0) {
        r = 0;
    }
    return r;
}

/* How often an element with a place in the save data can still be used. */
static inline u8 get_count(u16 n) {
    u16 r;

    if (!(n & 1)) {
        r = gSave.gridUses[n >> 1] & 7;
    } else {
        r = (gSave.gridUses[n >> 1] & 0x70) >> 4;
    }
    return r;
}

/* The grids of the turn: which elements can be used, and those that become a combined one. */
void gridPrepare(void) {
    u8 o[2];
    s32 i;
    u8 s;
    u32 w;
    Element *it;
    Fighter *u;

    for (i = 0; i < 3; i++) {
        memmove(gStartGrids[i], gFighters[i].grid, 0xA0);
    }
    switch (gBattle.fighter) {
    case 0:
        o[0] = 1;
        o[1] = 2;
        break;
    case 1:
        o[0] = 0;
        o[1] = 2;
        break;
    case 2:
        o[0] = 0;
        o[1] = 1;
        break;
    }
    u = &gFighters[gBattle.fighter];
    for (i = 0; i < 80; i++) {
        if (u->grid[i]) {
            it = &gBattleElements[u->grid[i]];
            gFighters[gBattle.fighter].gridState[i] &= 0xFF7F;
            if (gFighters[gBattle.fighter].gridState[i] & 0x10) {
                if (get_count(gFighters[gBattle.fighter].gridSave[i]) == 0) {
                    gFighters[gBattle.fighter].gridState[i] |= 1;
                } else {
                    gFighters[gBattle.fighter].gridState[i] &= 0xFFFE;
                }
            }
            if (it->flags & 0x40) {
                gFighters[gBattle.fighter].gridState[i] |= 0x80;
                if (gFieldWholeColor == it->color >> 2 && gSave.summonStars) {
                    gFighters[gBattle.fighter].gridState[i] &= 0xFF7F;
                }
            }
            gFighters[gBattle.fighter].gridState[i] &= 0xFFF1;
            gFighters[gBattle.fighter].gridState[i] |= 2 << gBattle.fighter;
            if (it->partners[0]) {
                s = gridCanUse(o[0], it->partners[0], 0);
                s <<= 1;
                s |= gridCanUse(o[0], it->partners[1], 0);
                s <<= 1;
                s |= gridCanUse(o[1], it->partners[0], 1);
                s <<= 1;
                s |= gridCanUse(o[1], it->partners[1], 1);
                if ((s & 0xC) && (s & 3)) {
                    gStartGrids[o[0]][gPartnerPlaces[0]] = it->all;
                    gFighters[gBattle.fighter].gridState[i] |= 2 << o[0];
                    gStartGrids[o[1]][gPartnerPlaces[1]] = it->all;
                    gFighters[gBattle.fighter].gridState[i] |= 2 << o[1];
                    gStartGrids[gBattle.fighter][i] = it->all;
                    it = &gBattleElements[gStartGrids[gBattle.fighter][i]];
                }
            } else if (it->partner) {
                s = gridCanUse(o[0], it->partner, 0);
                s <<= 1;
                s |= gridCanUse(o[1], it->partner, 1);
                if (s) {
                    if (s & 2) {
                        gStartGrids[o[0]][gPartnerPlaces[0]] = it->both;
                        gFighters[gBattle.fighter].gridState[i] |= 2 << o[0];
                    } else {
                        gStartGrids[o[1]][gPartnerPlaces[1]] = it->both;
                        gFighters[gBattle.fighter].gridState[i] |= 2 << o[1];
                    }
                    gStartGrids[gBattle.fighter][i] = it->both;
                    it = &gBattleElements[gStartGrids[gBattle.fighter][i]];
                }
            }
            w = gFighters[gBattle.fighter].s.status >> 8;
            if (w & 0x888888) {
                w >>= (gColorNumber[it->color >> 2] - 1) * 4;
                if (w & 8) {
                    gFighters[gBattle.fighter].gridState[i] |= 0x80;
                }
            }
        }
    }
}

/* Open the element list. */
void gridOpen(void) {
    Battle *d;

    gridPrepare();
    d = &gBattle;
    d->listChanged = 1;
    d->gridFrom = 1;
    d->gridRow = gridNearestRow(gFighters[d->fighter].s.gridRow, 1);
    d->namedRow = 0xFF;
    d->helpedColumn = 0xFF;
    d->listX = 0x153;
    d->nameStep = 0;
    d->helpLines = 0;
    d->listState = 0;
    d->line = 5;
    gridNearest(1, 1, 0);
    d->panelFrames[2] = 1;
    d->panelFrames[1] = 1;
    d->panelFrames[0] = 1;
    elementLookAtCaster();
}

/* Go to another character and close everything; the new one is returned. */
u8 menuLeave(u8 who, u8 backwards) {
    s32 k = partyNext(who, backwards);

    scriptStart(gFighters[k].s.actor, 1, 0);
    gBattle.menuPage = 0;
    gBattle.choice = 0;
    gHudBoxes[gBattle.fighter].state = 0;
    gHudBoxes[gBattle.fighter].on = 0;
    gWindowStates[gBattle.fighter] = 0;
    gBattle.listReady = 0;
    gBattle.menuChose = 0;
    gBattle.inCombo = 0;
    gBattle.comboBegun = 0;
    gBattle.comboDone = 0;
    gBattle.ncombo = 0;
    cameraScriptStop();
    gBattle.broken = 0;
    return k;
}

/* The buttons that work everywhere: camera, other character (L1, R1). 1 + the new one is returned. */
u8 menuButtons(u8 who) {
    u8 r = 0;
    u8 t = 0;
    u8 k;

    if (gMonsterListStep != 0) {
        return 0;
    }
    if (gBattleButtons[0] == 8) {
        switch (gBattle.menuPage) {
        case 2:
            if (gBattle.choice == 0)
                t = 1;
            break;
        case 3:
            if (gBattle.choice == 1)
                t = 1;
            break;
        }
        if (t) {
            cameraScriptEndByName(0);
            gMiddleView = gMiddleView == 0;
            targetFadeOthers();
        }
    }
    if (gBattle.menuChose != 0) {
        switch (gBattleButtons[0]) {
        case 1:
        case 7:
        case 10:
            k = menuLeave(who, 0);
            if (k != who) {
                r = k + 1;
                menuSound(0x16);
            }
            break;
        case 3:
        case 9:
            k = menuLeave(who, 1);
            if (k != who) {
                r = k + 1;
                menuSound(0x16);
            }
            break;
        }
    }
    return r;
}

/* The menu opens. */
void menuOpen(void) {
    u32 k;

    if (boxOpen(gBattle.fighter, (u16)(gBattleMenuX + 4), (u16)(gBattleMenuY - 4), 0x34, 0x24, 1)) {
        ((void (*)(s32, s32, s32, s32, s32, s32, s32, s32, s32))windowOpen)(gBattle.fighter, (u16)(gBattleMenuX + 4), (u16)(gBattleMenuY - 0x28), 0x34, 0x24, (u16)(gBattleMenuX + 3), (u16)(gBattleMenuY - 5), 0, 0x10);
        gBattle.unused104 = 0;
        gBattle.line = 0;
        gBattle.menuPage += 1;
    }
    gStatusRefresh.v = 1;
    if (gSaveSettings & 1) {
        k = gFighters[gBattle.fighter].menuLine;
        gBattle.line = k;
        gBattle.choice = k;
        if (k >= 4) {
            gFighters[gBattle.fighter].menuLine = 0;
            gBattle.line = 0;
            gBattle.choice = 0;
        }
    }
}

/* A target to start with, chosen as in the view from the side. */
void menuFirstTarget(void) {
    gOldCursorMemory = gMiddleView;
    gMiddleView = 0;
    targetChooseFirst(0x80, 1, gFighters[gBattle.fighter].lastTarget, 1);
    gMiddleView = gOldCursorMemory;
}
#define CANNOT_ACT (0x20300000 | STATUS_SLEEP | STATUS_DOWN) /* frozen, asleep, down, ... */

/* Choosing what to do: attack, element, defend, ... */
void menuChoose(void) {
    s32 m;

    gAttacksWaiting = 0;
    if (gLeaveMenu != 0) {
        gLeaveMenu = 0;
        gBattle.menuNext = menuLeave(gBattle.fighter, 0) + 1;
        return;
    }
    if (gFighters[gBattle.fighter].s.status & CANNOT_ACT) {
        gBattle.menuNext = menuLeave(gBattle.fighter, 0) + 1;
        return;
    }
    if (gBattle.broken - 1 == gBattle.fighter) {
        if (gBattle.resumes != 0) {
            gBattleButtons[0] = 5;
        } else {
            gBattle.comboDone = 0;
            gBattle.ncombo = 0;
        }
    }
    if (gBattle.defending[gBattle.fighter] != 0) {
        gBattleChars[gBattle.fighter].flags &= ~0x200;
        scriptStart(gFighters[gBattle.fighter].s.actor, 1, 0);
    }
    gBattle.defending[gBattle.fighter] = 0;
    gBattle.menuChose = 1;
    gBattle.comboStamina = gFighters[gBattle.fighter].s.stamina + gFighters[gBattle.fighter].timers[0x26] * 10;
    gBattle.cameraShot = 0;
    if (gWindowStates[gBattle.fighter] == 0) {
        gWindowStates[gBattle.fighter] = 2;
    }
    m = gBattleButtons[0];
    if (m == 4) {
    } else if (m < 5) {
    } else if (m == 5) {
        menuFirstTarget();
        if (gBattle.line == 1) {
            listMemoryGet();
            if (gFighters[gBattle.fighter].s.gridRow < 0 || (s16)gridNearestRow(gFighters[gBattle.fighter].s.gridRow, 1) == -1) {
                menuSound(0x18);
                listMemoryFree();
                return;
            }
        }
        if (gBattle.line == 0 || gBattle.line == 1) {
            targetChooseFirst(0x80, 1, gFighters[gBattle.fighter].lastTarget, 1);
            if (gFighters[gBattle.fighter].s.stamina < 10) {
                menuSound(0x18);
                listMemoryFree();
                return;
            }
        }
        cameraScriptStop();
        gBattle.menuChose = 0;
        gBattle.choice = gBattle.line;
        if (gSaveSettings & 1) {
            gFighters[gBattle.fighter].menuLine = gBattle.line;
        }
        gBattle.line = 0;
        if (gBattle.choice == 1) {
            gridOpen();
        }
        if (gBattle.noTarget == 0) {
            gBattle.menuPage++;
            if (gBattle.broken - 1 != gBattle.fighter) {
                menuSound(8);
            }
        }
    }
}

/* FAKE: called with one more argument, which is not used */
#define AIM ((void (*)(u8, s32, u8, s32))targetMove)

/* Choosing the target of a combo. */
void menuComboTarget(void) {
    u8 n = 0;

    if (gDevEndlessElements != 0) {
        gFighters[gBattle.fighter].s.gridRow = gFighters[gBattle.fighter].s.topRow;
    }
    if (gFighters[gBattle.fighter].s.stamina >= 10) {
        if (gBattle.broken - 1 == gBattle.fighter && gBattle.resumes != 0) {
            gBattleButtons[0] = 5;
            gBattle.target = gBattle.brokenTarget;
        }
        gHudBoxes[gBattle.fighter].on = 0;
        gWindowStates[gBattle.fighter] = 0;
        gBattle.cameraShot = 1;
        switch (gBattleButtons[0]) {
        case 9:
            n++;
        case 10:
            n++;
        case 6: /* no */
            gCameraTarget = 0xFF;
            gBattle.cameraShot = 0;
            gBattle.menuPage--;
            gBattle.line = gBattle.choice;
            if (n != 0) {
                gBattle.menuNext = menuLeave(gBattle.fighter, n - 1) + 1;
            } else {
                gHudBoxes[gBattle.fighter].on = 1;
                gWindowStates[gBattle.fighter] = 1;
            }
            menuSound(6);
            gBattle.broken = 0;
            targetFadeNobody();
            break;
        case 5: /* yes */
            if (gBattle.broken - 1 != gBattle.fighter) {
                menuSound(0x28);
                gBattle.broken = 0;
            } else if (gBattle.brokenTarget != gBattle.target) {
                gBattle.broken = 0;
            }
            gCommands[0].kind = 0;
            turnBegin(1);
            gBattle.menuPage++;
            gHudBoxes[gBattle.fighter].on = 1;
            gWindowStates[gBattle.fighter] = 1;
            actionSetFighters(fighterBit(gBattle.fighter), fighterBit(gBattle.target));
            gAction.kind = 1;
            gBattleChars[gBattle.fighter].motion = 0x80;
            gAction.which = 0;
            if (gBattle.broken - 1 != gBattle.fighter) {
                comboChances(gComboStarts);
            }
            targetCamera();
            gFighters[gBattle.fighter].lastTarget = gBattle.target;
            gCameraTarget = 0xFF;
            targetFadeNobody();
            break;
        case 1:
            AIM(gBattle.target, 0x80, 0, 1);
            menuSound(1);
            break;
        case 3:
            AIM(gBattle.target, 0x80, 1, 1);
            menuSound(1);
            break;
        case 2:
        case 4:
        case 7:
        case 8:
            break;
        }
    }
}

/* The shapes of the combo start again when there is no room for the next one. */
void comboDrawRestart(void) {
    s32 i, n;

    for (n = i = 0; i < gBattle.ncombo; i++) {
        n += gBattle.comboAttacks[i] + 1;
    }
    if (n >= 8) {
        gBattle.ncombo = 0;
        gBattle.comboDone = 0;
    }
}

/* In a combo: attack 1 to 3, or the element grid (line 3); the combo waits meanwhile. */
void menuCombo(void) {
    u8 n, ok, old;
    s16 cost;

    n = 0;
    ok = 1;
    gComboTried = 1;
    switch (gBattleButtons[0]) {
    case 3:
    case 9:
        n++;
    case 1:
    case 10:
        n++;
    case 6: /* no */
        if (gBattle.ncommands < 0 && gBattle.idle) {
            gBattle.menuPage -= 2;
            gBattle.line = gBattle.choice;
            menuWaitForAction(1, 0);
            gBattle.cameraShot = 0;
            gBattle.resumes = 0;
            if (n) {
                gBattle.menuNext = menuLeave(gBattle.fighter, n - 1) + 1;
                menuSound(0x16);
            } else {
                menuSound(6);
            }
        }
        break;
    case 5: /* yes */
        if (gAttackScripts == 0 && filesLoading() == 0) {
            if (gBattle.line == 3) {
                if (gFighters[gBattle.fighter].s.gridRow >= 0 && gFighters[gBattle.fighter].s.stamina) {
                    if ((s16)gridNearestRow(gFighters[gBattle.fighter].s.gridRow, 1) == -1) {
                        menuSound(0x18);
                    } else if (gBattle.idle && gBattle.ncommands < 0) {
                        listMemoryGet();
                        menuSound(8);
                        gBattle.menuChose = 0;
                        gBattle.line = 0;
                        gBattle.inCombo = 1;
                        gridOpen();
                        gBattle.choice = 1;
                        gBattle.menuPage--;
                        gComboTarget = gBattle.target;
                        gComboTargets = gBattle.targetBits;
                    }
                } else {
                    menuSound(0x18);
                }
            } else if (gBattle.ncommands < 3 && gBattle.ncommands != -2) {
                cost = (gBattle.line + 1) * 10;
                if (gFighters[gBattle.fighter].s.status & STATUS_FATIGUE) {
                    cost = cost * 500 / 400;
                }
                if (gBattle.comboStamina >= cost) {
                    old = gMiddleView;
                    gMiddleView = 0;
                    actionClear();
                    targetChooseFirst(0x80, 1, gFighters[gBattle.fighter].lastTarget, 1);
                    actionSetFighters(fighterBit(gBattle.fighter), fighterBit(gBattle.target));
                    if (gFighters[gBattle.target].c.hp == 0 || (gFighters[gBattle.target].c.status & STATUS_DOWN)) {
                        gBattle.menuPage = 1;
                        ok = 0;
                    }
                    gMiddleView = old;
                    if (ok) {
                        gComboUsed |= 1;
                        menuSound((u16)(0x27 - gBattle.line));
                        gBattle.comboBegun = 1;
                        gBattleChars[gBattle.fighter].effect = 0;
                        gBattle.ncommands++;
                        gCommands[gBattle.ncommands].kind = 0;
                        gAttacksWaiting++;
                        gCommands[gBattle.ncommands].which = gBattle.line;
                        comboDrawRestart();
                        gBattle.comboAttacks[gBattle.ncombo] = gBattle.line;
                        gBattle.ncombo++;
                        gBattle.comboStamina -= cost;
                    }
                } else {
                    menuSound(0x18);
                }
            }
        }
        break;
    }
    if (gFighters[gBattle.fighter].s.stamina < 10) {
        gBattle.menuPage += 2;
    }
}

/* After the last attack of a combo: wait until it is over. */
void menuComboWait(void) {
    if (gAttackScripts == 0) {
        u8 *t = gWindowStates;
        Battle *d = &gBattle;

        t[d->fighter] = 0;
        if (d->ncommands < 0 && d->idle) {
            menuWaitForAction(0, 1);
            d->cameraShot = 0;
            d->menuPage++;
        }
    }
}

/* The turn goes to the next one. */
void menuComboEnd(void) {
    if (!gAttackScripts) {
        gBattle.menuNext = menuLeave(gBattle.fighter, 0) + 1;
        menuSound(0x16);
    }
}

/* Has this row of the grid an element that is left? */
u8 gridRowHasElement(u8 row) {
    s32 i;
    u8 r = 0;

    if (gFighters[gBattle.fighter].s.gridRow >= row) {
        for (i = 0; i < 10; i++) {
            if (gStartGrids[gBattle.fighter][row * 10 + i] != 0 && !(gFighters[gBattle.fighter].gridState[row * 10 + i] & 0x40)) {
                r = 1;
                break;
            }
        }
    }
    return r;
}

/* The element grid; back goes to where it was opened: the menu or the combo. */
void menuGrid(void) {
    u8 tbl[8];
    s32 i;
    u8 n;
    s32 cnt;
    s16 old;
    Battle *p = &gBattle;

    n = 0;
    gHudBoxes[p->fighter].on = 0;
    gWindowStates[p->fighter] = 0;
    switch (gBattleButtons[0]) {
    case 6: /* no */
        if (p->listState == 0) {
            cameraScriptStop();
            p->helpLines = 0;
            gridOpen();
            if (gBattle.inCombo) {
                gBattle.inCombo = 0;
                gBattle.choice = 0;
                gBattle.line = 0;
                gBattle.target = gComboTarget;
                gBattle.targetBits = gComboTargets;
                gBattle.menuPage++;
                fighterTurnTo(gBattle.fighter, gComboTarget);
                cameraScriptStartByName(gCameraScriptName);
            } else {
                p->listReady = 0;
                gBattle.menuPage--;
                gBattle.line = gBattle.choice;
                gBattle.cameraShot = 0;
                cameraScriptStop();
            }
            p->listReady = 0;
            gHudBoxes[gBattle.fighter].on = 1;
            gWindowStates[gBattle.fighter] = 1;
            menuSound(6);
            listMemoryFree();
        }
        break;
    case 5: /* yes */
        if (p->listState == 0) {
            gGridPlace = gBattle.line + gBattle.gridRow * 10;
            if (!(gFighters[gBattle.fighter].gridState[gGridPlace] & 0x81)) {
                p->element = gStartGrids[gBattle.fighter][gGridPlace];
                if (targetChooseFirst(({ Element *t = gBattleElements; t + p->element; })->target, ({ Element *t = gBattleElements; t + p->element; })->flags, gFighters[gBattle.fighter].lastTarget, 1) == 0) {
                    p->helpLines = 0;
                    gBattle.menuPage++;
                    cameraScriptStop();
                    menuSound(0x17);
                } else {
                    menuSound(0x18);
                }
            } else {
                menuSound(0x18);
            }
        }
        break;
    case 1:
        if (p->listState == 0) {
            for (i = 0; i < 8; i++) {
                tbl[i] = gridRowHasElement(i);
            }
            if (p->gridRow + 1 >= 8) {
                for (i = 0; i < 8; i++) {
                    if (tbl[i]) {
                        p->gridRow = i;
                        n = 1;
                        break;
                    }
                }
            } else if (tbl[p->gridRow + 1] == 0) {
                for (i = p->gridRow + 1; i < 8; i++) {
                    if (tbl[i]) {
                        p->gridRow = i;
                        n = 1;
                        break;
                    }
                }
                if (n == 0) {
                    for (i = 0; i < 8; i++) {
                        if (tbl[i]) {
                            p->gridRow = i;
                            n = 1;
                            break;
                        }
                    }
                }
            } else {
                p->gridRow++;
                n = 1;
            }
            if (n) {
                p->helpedColumn = 0xFF;
                p->slideStep = 0;
                p->gridFrom = 1;
                p->listChanged = 1;
                gridNearest(1, 1, 0);
                p->helpLines = 0;
                menuSound(0xC);
            } else {
                menuSound(0x18);
            }
        }
        break;
    case 3:
        if (p->listState == 0) {
            for (i = 0; i < 8; i++) {
                tbl[i] = gridRowHasElement(i);
            }
            if (p->gridRow - 1 < 0) {
                for (i = 7; i >= 0; i--) {
                    if (tbl[i]) {
                        p->gridRow = i;
                        n = 1;
                        break;
                    }
                }
            } else if (tbl[p->gridRow - 1] == 0) {
                for (i = p->gridRow - 1; i >= 0; i--) {
                    if (tbl[i]) {
                        p->gridRow = i;
                        n = 1;
                        break;
                    }
                }
                if (n == 0) {
                    for (i = 7; i >= 0; i--) {
                        if (tbl[i]) {
                            p->gridRow = i;
                            n = 1;
                            break;
                        }
                    }
                }
            } else {
                p->gridRow--;
                n = 1;
            }
            if (n) {
                p->helpedColumn = 0xFF;
                p->slideStep = 0;
                p->gridFrom = 0;
                p->listChanged = 1;
                gridNearest(1, 1, 0);
                p->helpLines = 0;
                menuSound(0xC);
            } else {
                menuSound(0x18);
            }
        }
        break;
    case 2:
        if (p->listState == 0) {
            old = gBattle.line;
            gridNearest(1, 0, 1);
            if (old != gBattle.line) {
                p->helpLines = 0;
                menuSound(0xF);
            }
        }
        break;
    case 4:
        if (p->listState == 0) {
            old = gBattle.line;
            gridNearest(0, 0, 1);
            if (old != gBattle.line) {
                p->helpLines = 0;
                menuSound(0xF);
            }
        }
        break;
    }
    cnt = i = 0;
    gBattle.panelFrames[0] = gBattle.panelFrames[1] = gBattle.panelFrames[2] = 1;
    while (i < 3) {
        i++;
        if (hasFighterBit(gFighters[gBattle.fighter].gridState[gBattle.gridRow * 10 + gBattle.line], i)) {
            cnt++;
        }
    }
    for (i = 0; i < 3; i++) {
        if (hasFighterBit(gFighters[gBattle.fighter].gridState[gBattle.gridRow * 10 + gBattle.line], i + 1)) {
            switch (cnt) {
            case 1:
                gBattle.panelFrames[i] = 2;
                break;
            case 2:
                gBattle.panelFrames[i] = 0xA;
                break;
            case 3:
                gBattle.panelFrames[i] = 0xB;
                break;
            }
        }
    }
}

/* Choosing the target of an element, which is then used up. */
void menuElementTarget(void) {
    Element *e;
    u8 v, f;
    u32 c;
    u8 n;
    s32 w;
    u16 t;

    gChosenElement = gStartGrids[gBattle.fighter][gBattle.gridRow * 0xA + gBattle.line];
    if (gChosenElement == 0xEE) {
        monsterListMenu();
        return;
    }
    e = &gBattleElements[gChosenElement];
    v = e->target;
    w = e->flags;
    gBattle.cameraShot = (v & 0x10) ? 2 : 1;
    switch (gBattleButtons[0]) {
    case 6: /* no */
        gCameraTarget = 0xFF;
        gBattle.menuPage--;
        elementLookAtCaster();
        gBattle.helpedColumn = 0xFF;
        gBattle.cameraShot = 5;
        menuSound(6);
        break;
    case 5: /* yes */
        gCameraTarget = 0xFF;
        if (gFighters[gBattle.fighter].gridState[gGridPlace] & 0x10) {
            t = gFighters[gBattle.fighter].gridSave[gGridPlace];
            {
                u32 g = t;

                if (!(g & 1)) {
                    f = 1;
                    n = gSave.gridUses[g >> 1] & 7;
                    c = (u8)n;
                } else {
                    f = 0;
                    n = gSave.gridUses[g >> 1] & 0x70;
                    c = n >> 4;
                }
            }
            if (n)
                n = 1; /* FAKE: leaves no code, keeps n alive */
            if (c == 1) {
                gFighters[gBattle.fighter].gridState[gGridPlace] |= 1;
            }
            if (f) {
                gSave.gridUses[t >> 1] = (gSave.gridUses[t >> 1] & 0x70) | ((gSave.gridUses[t >> 1] & 7) - 1);
            } else {
                gSave.gridUses[t >> 1] = (gSave.gridUses[t >> 1] & 7) | ((gSave.gridUses[t >> 1] & 0x70) - 0x10);
            }
        } else {
            gFighters[gBattle.fighter].gridState[gGridPlace] |= 1;
        }
        if (gDevEndlessElements)
            gFighters[gBattle.fighter].gridState[gGridPlace] &= 0xFFFE;
        menuSound(0x28);
        if (gBattle.inCombo)
            menuWaitForAction(1, 0);
        gBattle.cameraShot = 5;
        gBattle.menuPage++;
        targetFadeNobody();
        break;
    case 1:
        if (!(v & 0x10)) {
            AIM(gBattle.target, v, 0, w);
            menuSound(1);
        }
        break;
    case 3:
        if (!(v & 0x10)) {
            AIM(gBattle.target, v, 1, w);
            menuSound(1);
        }
        break;
    }
}

/* The element is cast. */
void menuElementCast(void) {
    u8 c = 1;
    u16 t;

    if (gAttackScripts == 0) {
        turnBegin(1);
        gBattle.cameraShot = 5;
        if (gChosenElement == 0xEE) {
            c = 0;
            t = fighterBit(gBattle.target);
        }
        if (c != 0) {
            Element *q = &gBattleElements[gStartGrids[gBattle.fighter][gGridPlace]];
            u8 f = q->target;

            if (q->flags & 0x40) {
                gSave.summonStars--;
            }
            if (f & 0x10) {
                t = gBattle.targetBits;
            } else {
                t = fighterBit(gBattle.target);
            }
        }
        actionSetFighters(fighterBit(gBattle.fighter), t);
        gBattle.ncommands++;
        gCommands[gBattle.ncommands].kind = 1;
        if (gBattleTest.on != 0 && gBattleTest.mode == 2 && gBattleTest.element != 0) {
            gCommands[gBattle.ncommands].which = gBattleTest.element;
        } else {
            gCommands[gBattle.ncommands].which = gStartGrids[gBattle.fighter][gGridPlace];
        }
        gBattle.broken = 0;
        gDisplayOn = 0;
        gBattle.menuPage++;
    }
}

/* Wait until the element is over. */
void menuElementWait(void) {
    Battle *d = &gBattle;

    if (d->ncommands < 0 && d->idle) {
        gDisplayOn = 1;
        gUsedElementShown = 0;
        if (!d->fieldStep) {
            d->fieldStep = 1;
        }
        if (d->fieldStep == d->fieldSteps) {
            fieldColorsReset();
            d->menuPage++;
        }
    }
}

/* Look at the start angles again and give the turn to the next one, a frame later. */
void menuElementEnd(void) {
    s32 i;
    Battle *t;

    gridOpen();
    for (i = 0; i < 9; i++) {
        if (fighterIsAlive(i)) {
            gFighters[i].s.actor->rot.vy = gFighters[i].s.homeAngle << 6;
        }
    }
    t = &gBattle;
    t->cameraShot = 5;
    if (gMenuElementEnded) {
        t->menuNext = menuLeave(t->fighter, 0) + 1;
        menuSound(0x16);
        gMenuElementEnded = 0;
    } else {
        gMenuElementEnded = 1;
    }
}

extern u8 gBattleTarget; /* FAKE: gBattle.target, with its own address */

/* Defend. */
void menuDefend(void) {
    s32 i;
    u8 n = 0;

    gBattle.comboBonus[0] = 0;
    comboChances(1);
    gCommands[0].kind = 2;
    if (finishAction() != 0) {
        gBattleChars[gBattle.fighter].flags |= 0x200;
    } else {
        charBits(gBattle.fighter).status = gFighters[gBattle.fighter].c.itemStatus | gFighters[gBattle.fighter].c.status;
        charBits(gBattle.fighter).status2 = gFighters[gBattle.fighter].c.itemStatus2 | gFighters[gBattle.fighter].c.status2;
    }
    scriptStart(gFighters[gBattle.fighter].s.actor, 1, 0);
    gBattle.menuPage += 4;
    gBattle.defending[gBattle.fighter] = 1;
    for (i = 0; i < 3; i++) {
        if (fighterIsAlive(i) == 0) {
            n++;
        } else if (gFighters[i].s.status & (CANNOT_ACT & ~STATUS_DOWN)) {
            n++;
        } else if (gBattle.defending[i] != 0) {
            n++;
        } else if (gFighters[i].s.stamina < 10) {
            n++;
        }
    }
    if (n == 3) {
        timePass();
    }
    gStatusRefresh.v = 1;
    gBattleTarget = 0xFF;
}

/* After defending: the turn goes to the next one. */
void menuDefendEnd(void) {
    gBattle.menuNext = menuLeave(gBattle.fighter, 0) + 1;
    menuSound(0x16);
}

/* Run away. */
void menuRun(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (fighterIsAlive(i))
            scriptStart(gFighters[i].s.actor, 7, 0);
    }
    soundPlayByName(0x637365, 0x800000, 0x80, 0x7F);
    gMayEnd = 1;
    gBattle.runsAway = 1;
    if (gElementField.hasStolen) {
        gMessage = &gMessages[gMessageNext & 0xF];
        gMessage->text = 5;
        gMessage->stage = 1;
        gElementField.endWait = 0x50;
        gElementField.hasStolen = 0;
        gMessageNext++;
    }
}

/* Can this party member act now? */
s32 partyCanAct(u8 member) {
    s32 r = 0;

    if (gBattleParty[member] != 0xFF) {
        Fighter *t = gFighters;
        Fighter *e = &t[member];

        if (!(e->s.status & CANNOT_ACT)) {
            r = e->s.stamina >= 10;
        }
    }
    return r;
}

/* Next (a = 0) or previous (a = 1) party member that can act. */
s32 partyNext(s32 k, u8 a) {
    s32 i = k;
    u8 n = 0;

    switch (a) {
    case 0:
        for (; n < 3; n++) {
            i++;
            if (i >= 3) {
                i = 0;
            }
            if ((u8)partyCanAct(i)) {
                break;
            }
        }
        break;
    case 1:
        for (; n < 3; n++) {
            i--;
            if (i < 0) {
                i = 2;
            }
            if ((u8)partyCanAct(i)) {
                break;
            }
        }
        break;
    }
    if (n == 3) {
        timePass();
        i = k;
    }
    return i;
}

/* Open box a at b, c with size d, e; 1 once it is open. */
u8 boxOpenBy(u8 a, u16 b, u16 c, u16 d, u16 e, u8 f, s32 g) {
    HudBox *p = &gHudBoxes[a];
    s32 r = 0;

    switch (p->state) {
    case 0: /* FAKE: the empty loops */
        do {
            do {
                p->w = d;
                p->h = e;
                p->x = b;
                p->y = c;
                p->speed = g;
                if (p->w > p->h) {
                    p->stepW = 0x100;
                    p->stepH = (p->h << 8) / p->w;
                } else {
                    p->stepW = (p->w << 8) / p->h;
                    p->stepH = 0x100;
                }
                p->nowW = 0;
                p->nowH = 0;
                p->grows = f;
                p->state = 1;
                p->on = 1;
            } while (0);
        } while (0);
        break;
    case 2:
        r = 1;
        break;
    }
    return r;
}

/* ... with the usual speed, ... */
u8 boxOpen(u8 box, u16 x, u16 y, u16 w, u16 h, u8 grows) {
    return boxOpenBy(box, x, y, w, h, grows, 4);
}

/* ... and faster. */
u8 boxOpenFast(u8 box, u16 x, u16 y, u16 w, u16 h, u8 grows) {
    return boxOpenBy(box, x, y, w, h, grows, 0x10);
}

/* The opening is over: the battle begins. */
u8 battleBegin(void) {
    s32 i;
    s32 one;

    bgDecoreOff();
    i = 0;
    one = 1;
    gBattle.running = one;
    gBattleScripts->vars[0x2E] = 0;
    statusCombineAll();
    do {
        lockElementsByStatus(i);
        i += 1;
    } while (i < 3);
    gPanelsHideInScenes = 0;
    gBattle.soundsOn = 1;
    menuSound(0x16);
    return 0;
}

/* Draw a sprite of the font of the list. */
void monsterListFontDraw(s16 x, s16 y, s32 n) {
    shapeDrawResource(x, y, gMonsterListFont, n, gDrawBuffer->ot2, 3, 0x80808080);
}

/* Number of glyphs in a text; from 0xF8 on they take two bytes. */
u8 textCountGlyphs(u8 *s) {
    s32 n = 0;

    while (1) {
        u8 c = *s;

        if (c < 0x20) {
            break;
        }
        if (c >= 0xF8) {
            s++;
        }
        s++;
        n++;
    }
    return n;
}
/* FAKE: the same arrays as gMonsterForms, gFighters and gBattleChars, seen as other types; gcc orders the addresses by it. */
typedef struct {
    u8 pad0;

    u8 low : 2, color : 6;
    u8 pad2[sizeof(Fighter) - 2];
} ColorFighter;
typedef struct {
    u8 pad0[0x16];
    u8 twice;             /* 0x16 */
    u8 pad17[0x19];
} BattleCharBytes;
extern s16 monsterFormWords[] asm("gMonsterForms");
extern ColorFighter colorFighters[] asm("gFighters");
extern BattleCharBytes battleCharBytes[] asm("gBattleChars");

/* The arrows of the list: there is more above or below. */
void monsterListArrows(void) {
    u8 a;
    u8 b;
    POLY_F3 *q;

    if (gMonsterListMostTop != 0 && gMonsterListCount >= 12) {
        if (gMonsterListMostTop - 1 == gMonsterListTop) {
            a = 0;
            b = 1;
        } else if (gMonsterListTop != 0) {
            b = 1;
            a = b;
        } else {
            a = 1;
            b = 0;
        }
        if (a) {
            q = (POLY_F3 *)gPacket;
            gPacket = (u8 *)(q + 1);
            SetPolyF3((u8 *)q);
            q->x0 = 0x109;
            q->y0 = 0x38;
            q->x1 = 0x114;
            q->y1 = 0x38;
            q->x2 = 0x10F;
            q->y2 = 0x3E;
            q->r0 = 0xFF;
            q->g0 = 0;
            q->b0 = 0;
            AddPrim(gDrawBuffer->ot2, q);
        }
        if (b) {
            q = (POLY_F3 *)gPacket;
            gPacket = (u8 *)(q + 1);
            SetPolyF3((u8 *)q);
            q->x0 = 0x10F;
            q->y0 = 0x90;
            q->x1 = 0x114;
            q->y1 = 0x96;
            q->x2 = 0x109;
            q->y2 = 0x96;
            q->r0 = 0xFF;
            q->g0 = 0;
            q->b0 = 0;
            AddPrim(gDrawBuffer->ot2, q);
        }
    }
}

extern TextWindow gTextWindow2; /* FAKE: gTextWindows[1], with its own address */

/* The list window. */
void monsterListDraw(void) {
    s32 k = (gBattleFrame >> 4) & 1;
    s32 i, n, sum, v, sub, cnt, x;
    u8 *p, *l, *s;
    TextWindow *t;
    s32 oy;

    if (gMonsterListStep != 0 && gWindowStates[4] == 2) {
        fontSelect(0xC);
        fontDrawPlain(gMonsterListColumn % 2 * 104 + 0x34, gMonsterListRow * 16 + 0x3A, k + 1);
        sum = 0;
        oy = 0;
        p = gMonsterListText;
        l = gMonsterListLengths;
        gTextWindow = 1;
        t = &gTextWindow2;
        for (i = 0; i < gMonsterListTop * 2; i++, p += 3, l++) {
            sum += *l;
        }
        v = sum / 64 * 12;
        sub = sum % 4;
        cnt = sum % 64;
        sum = sum % 64 / 4 * 16;
        gLetterPageX = 0x1C0;
        t->r = t->g = t->b = 0x80;
        for (i = 0; i < 12; i++, p += 3, l++) {
            x = 0;
            if (gMonsterListTop == 0 && i == 0) {
                t->b = 0;
                t->r = 0;
                t->g = 0x80;
                s = (u8 *)gSaveNames[gMonsterListWho];
            } else {
                t->r = t->g = t->b = 0x80;
                s = (u8 *)archiveText(6, (p[2] << 8) | p[1]);
            }
            for (n = *l; n != 0; n--) {
                s32 bx = i % 2 * 102 + 0x40;
                s32 y = i / 2 * 16 + 0x38;

                ((void (*)(s32, s32, s32, s32, s32))textDrawNarrowLetter)(x + bx, oy + y, sum, v, sub);
                x += gLetterWidths[*s++ - 0x20];
                sub++;
                if (sub >= 4) {
                    sub = 0;
                    sum += 16;
                }
                cnt++;
                if (cnt >= 0x40) {
                    cnt = 0;
                    v += 12;
                    sum = 0;
                }
            }
        }
        monsterListArrows();
    }
}

/* Make its text: the own shape, then all monsters that have been beaten. */
void monsterListMake(void) {
    s32 n = 3;
    u8 *s2 = gMonsterListText;
    u8 *s4 = gMonsterListLengths;
    u8 *s3;
    s32 i, k;
    Message *m;

    m = &gMessages[gMessageShown & 0xF];
    s3 = gMonsterListForms;
    gMonsterListWho = m->who = gBattleParty[gBattle.fighter];
    s2[0] = 0x15;
    s2[1] = 0;
    s2[2] = 1;
    s2 += 3;
    *s4++ = textCountGlyphs((u8 *)&gSaveNames[gMonsterListWho]);
    gMonsterListMostTop = 1;
    *s3 = gBattleParty[gBattle.fighter];
    s3++;
    if (gDevEndlessElements != 0) {
        i = 0;
        gMonsterListCount = 0;
        for (; i < 0x100; i++) {
            if (monsterFormWords[i * 2 + 1] != 0) {
                s2[0] = 9;
                s2[1] = i;
                s2[2] = 0;
                s2 += 3;
                n += 3;
                *s4++ = textCountGlyphs((u8 *)archiveText(6, i));
                *s3++ = i;
                gMonsterListCount++;
            }
        }
    } else {
        i = 0;
        gMonsterListCount = 0;
        for (; i < 0x100; i++) {
            if (hasFighterBit(gBattleScripts->vars[i / 16 + 0x30], i % 16) != 0) {
                do { /* FAKE: only steers register allocation */
                    s2[0] = 9;
                    s2[1] = i;
                } while (0);
                s2[2] = 0;
                s2 += 3;
                n += 3;
                *s4++ = textCountGlyphs((u8 *)archiveText(6, i));
                *s3++ = i;
                gMonsterListCount++;
            }
        }
    }
    do { /* FAKE: only steers register allocation */
        gMonsterListMostTop += (k = gMonsterListCount - 11) - k / 2;
    } while (0);
    if (gMonsterListMostTop < 0) {
        gMonsterListMostTop = 0;
    }
    s2[0] = 0;
    gTextWindow2.text = gMonsterListText;
    textStart(1, &gTextWindow2, 0, n);
    gTextWindow2.vramX = 0x1C0;
    gTextWindow2.vramY = 0x100;
    gTextWindow2.x = 0x20;
    gTextWindow2.on = 0;
    gTextWindow2.y = 0x90;
    gTextWindow2.nlines = 0;
}

/* Give back the memory of the list. */
void monsterListFree(void) {
    memFree(gMonsterListText);
    memFree(gMonsterListLengths);
    memFree(gMonsterListForms);
}

/* Sprigg turns into a monster: the list for one frame. */
void monsterListMenu(void) {
    RECT r;
    s32 i, ok, c;
    BattleAction *l;

    switch (gMonsterListStep) {
    case 0:
        r.x = 0x1C0;
        r.y = 0x100;
        r.w = 0x40;
        r.h = 0x100;
        ClearImage(&r, 0, 0, 0);
        gMonsterListText = memAlloc(0x304, 1, 3);
        gMonsterListLengths = memAlloc(0x101, 1, 3);
        gMonsterListForms = memAlloc(0x101, 1, 3);
        bzero(gMonsterListLengths, 0x101);
        for (i = 0; i < 0x100; i++) {
            gMonsterListForms[i] = 0xFF;
        }
        monsterListMake();
        gBattle.targetBits = fighterBit(gBattle.fighter);
        gMonsterListTop = 0;
        gMonsterListRow = 0;
        gMonsterListColumn = 0;
        gBattle.target = gBattle.fighter;
        gMonsterListStep++;
        windowOpen(4, 0x38, 0x34, 0xD0, 0x60, 0, 0, 3, 8);
        break;
    case 1:
        if (filesLoading()) {
            break;
        }
        switch (gBattleButtons[0]) {
        case 5:
            if (gMonsterListForms[(gMonsterListRow * 2 + gMonsterListColumn) + gMonsterListTop * 2] == 0xFF || (gFighters[gBattle.fighter].c.portrait < 0x40 && gMonsterListTop == 0 && gMonsterListColumn == 0 && gMonsterListRow == 0)) {
                menuSound(0x18);
                break;
            }
            ok = 1;
            __asm__("" : "=r"(ok) : "0"(ok)); /* FAKE: keeps gcc from folding the test of ok */
            if (ok) {
                windowClose(4, 0);
                gMonsterListStep = 2;
            }
            break;
        case 6:
            menuFirstTarget();
            windowClose(4, 0);
            gCameraTarget = 0xFF;
            gBattle.menuPage--;
            elementLookAtCaster();
            gBattle.helpedColumn = 0xFF;
            menuSound(6);
            gMonsterListStep = 0;
            monsterListFree();
            break;
        case 1:
            if (++gMonsterListColumn >= 2) {
                gMonsterListColumn = 0;
                if (++gMonsterListRow >= 6) {
                    gMonsterListRow = 5;
                    if (((s16)gTextWindow2.nlines - 11) / 2 >= gMonsterListTop + 1) {
                        gMonsterListTop++;
                        if (gMonsterListMostTop < gMonsterListTop) {
                            gMonsterListTop = gMonsterListMostTop;
                        }
                    }
                }
            }
            break;
        case 3:
            if (--gMonsterListColumn < 0) {
                gMonsterListColumn = 1;
                if (--gMonsterListRow < 0) {
                    gMonsterListRow = 0;
                    if (--gMonsterListTop < 0) {
                        gMonsterListTop = 0;
                    }
                }
            }
            break;
        case 2:
            if (++gMonsterListRow >= 6) {
                gMonsterListRow = 5;
                if (((s16)gTextWindow2.nlines - 11) / 2 >= gMonsterListTop + 1) {
                    gMonsterListTop++;
                    if (gMonsterListMostTop < gMonsterListTop) {
                        gMonsterListTop = gMonsterListMostTop;
                    }
                }
            }
            break;
        case 4:
            if (--gMonsterListRow < 0) {
                gMonsterListRow = 0;
                if (--gMonsterListTop < 0) {
                    gMonsterListTop = 0;
                }
            }
            break;
        }
        break;
    case 2:
        if (gWindowStates[4]) {
            break;
        }
        gCameraTarget = 0xFF;
        gFighters[gBattle.fighter].gridState[gGridPlace] |= 1;
        if (gDevEndlessElements || gDevMachine) {
            gFighters[gBattle.fighter].gridState[gGridPlace] &= ~1;
        }
        l = &gAction;
        gFighterLoad.pipModel = 0;
        gFighterLoad.slot = gBattle.fighter;
        c = gMonsterListForms[(gMonsterListRow * 2 + gMonsterListColumn) + gMonsterListTop * 2];
        l->which = c;
        gFighterLoad.who = c;
        if ((s16)(gMonsterListColumn | (gMonsterListTop | gMonsterListRow))) {
            l->which = gMonsterForms[c].file;
            gFighterLoad.who = c + 0x40;
        }
        if (gFighters[gBattle.fighter].c.portrait < 0x40) {
            l->which |= 0x8000;
        }
        if (gBattle.inCombo) {
            menuWaitForAction(1, 0);
            gBattle.cameraShot = 5;
        }
        gBattle.menuPage++;
        menuSound(8);
        gMonsterListStep = 0;
        monsterListFree();
        break;
    }
}

/* Sprigg (character 0x1A), or somebody with the Forget-me-not Pot (accessory 0xFC), has beaten a: it is in the list from now on. */
void monsterListAdd(u8 a, void *x) {
    s32 i = 0;
    u8 n = gBattleScripts->vars[0x28];
    u8 r = gFighters[n].c.portrait == 0x1A;

    for (; i < 3; i++) {
        if (gFighters[n].c.accessories[i] == 0xFC) {
            r = 1;
            break;
        }
    }
    if (r != 0 && !(gFighters[a].c.raiseFrom & 0x80)) {
        u32 b = gFighters[a].c.catchNumber;

        gBattleScripts->vars[(b >> 4) + 0x30] |= fighterBit(b & 0xF);
    }
}

/* Nothing to do at the end of a status. */
void hitStatusEnd(void) {
}

/* Level of the grid that a fighter has after so many more. */
s16 gridLevelAfter(s16 more, u8 who) {
    Fighter *t = gFighters;
    Fighter *e = &t[who];
    s16 v = e->s.gridRow + more;

    if (v >= e->s.topRow) {
        v = e->s.topRow;
    }
    if (v < -1) {
        v = -1;
    }
    return v;
}

/* The effects of the elements, table gElementEffects; the names are ours, many after the only element that uses them.
 * element->hE often chooses a variant. No element has effect 8, B, 10 to 1C, 1F, 22, 24, 25 or 29. */

/* 0: damage, perhaps with a status: AquaBeam, Fireball, ... extra 0x8000: a status or damage, not both. */
void effectDamage(void) {
    u8 r = 1;
    u8 v = statusTryElement();
    Element *p = gHit.element;

    if (p->extra & 0x8000)
        r = (v == 0);
    if (((u16)p->extra & 0x4000) && (gHit.toStatus[1] & 0x2000000)) {
        hitDamages();
        r = 0;
        statusAddAll(0x80, 0);
    }
    if (r) {
        hitElementKind();
        hitColors(1);
        hitElementStrength();
        hitElementDamageFinish();
        hitElementEnd();
    }
}

/* 1: a status, or (extra 1) cure it: AntiRed, HiRes, Purify, Medicine, ... */
void effectStatus(void) {
    BattleChar *t = gBattleChars;
    BattleHit *c = &gHit;

    t[c->target].hitKind = 0;
    if (!((u16)gHit.element->extra & 1)) {
        c->works = statusTryElement();
    } else {
        statusCureElement();
    }
    hitMissesTargetIfFailed();
}

/* 2: HellSoul, HellBound: if it fails, one of two other status is tried. */
void effectHellSoul(void) {
    BattleHit *c;
    u8 v = statusTryElement();

    c = &gHit;
    c->works = v;
    if (!v) {
        c->works = ((u8 (*)(u32, s32))statusTryThrough)((u16)randomRange(0, 1) ? 0x40000 : 0x20000, 0);
    }
    gBattleChars[gHit.target].hitKind = 0;
    hitMissesBothIfFailed();
}

/* 3: Cure, Heal, ... */
void effectHeal(void) {
    if (gHit.element->extra == 0) {
        hitHealStrengthA();
        hitFinishHeal();
        statusCureElement();
        hitGiveStamina(gHit.element->power);
    }
    hitRecoverElements(gHit.element->luck);
}

/* Bit 15: the level went up. */
static __inline__ s32 levelWentUp(u16 t) {
    if (t & 0x8000)
        return 1;
    return 0;
}

/* 4: Revive, FullRevival: get up again; an element on another level gives more or less HP. */
void effectRevive(void) {
    s16 v;
    u16 t;
    s32 h;
    u32 i;

    gBattleChars[gHit.target].hitKind = 0;
    if (gHit.element->extra == 0) {
        v = 15;
        if (gHit.who < 3) {
            t = gFighters[gBattle.fighter].gridState[gGridPlace];
            h = levelWentUp(t);
            v = gRevivePercent[((t & 0x700) >> 8) + h * 8];
        }
    } else {
        v = 100;
    }
    gHit.toChar->hp = gHit.toChar->maxHp * v / 100;
    gFighters[gHit.target].s.wait = gHit.toChar->turnTime + (u16)randomRange(0, gHit.toChar->turnTime >> 2);
    gFighters[gHit.target].s.stamina = 0x46;
    gFighters[gHit.target].s.actor->signal = 1;
    if (gFighters[gHit.target].c.portrait < 0x40) {
        gBattleChars[gHit.target].flags |= 0x1000;
    }
    gBattleChars[gHit.target].flags &= ~1;
    gBattleChars[gHit.target].flags |= 2;
    gFighters[gHit.target].c.status &= ~0x80;
    if (gHit.who < 3) {
        gBattleScripts->orderDropped = 0;
    }
    for (i = 0; i < gScriptFile->n; i++) {
        BattleScript *q = gBattleScripts->scripts[i];

        if (q->fighter == gHit.target) {
            if (q->fighter < 3) {
                q->downStarted = 0;
            }
            gBattleScripts->running[i] = i;
            break;
        }
    }
}

/* 5: the traps: one waits for the element extra. */
void effectTrap(void) {
    u16 i = 0;

    if (gHit.who >= 3) {
        i = 1;
        gBattleChars[gBattle.caster].effect = 0x18D;
    }
    if (gElementField.traps[i] != gHit.element->extra) {
        gElementField.traps[i] = gHit.element->extra;
        gElementField.trapState = 2;
    } else {
        gHit.works = 0;
    }
}

/* 6: change the field: all of it (BlueField, ...), or for some time (Magnify, Diminish). */
void effectField(void) {
    s32 i;
    s16 v;

    for (i = 8; i >= 0; i--) {
        gBattleChars[i].hitKind = 0;
    }
    v = gHit.element->extra & 0xFC;
    if (v != 0) {
        u8 *p;

        v >>= 2;
        i = 0xB;
        p = &gFieldColorsNext[i];
        gBattle.fieldReplaced = 1;
        gBattle.fieldSteps = 0xD;
        for (; i >= 0; i--) {
            *p-- = v;
        }
    } else if (!(gElementField.sealed & 3)) {
        gElementField.sealed = gHit.element->extra;
        gElementField.sealTurns[(gHit.element->extra & 2) >> 1] = 0x14;
    } else {
        gHit.works = 0;
    }
}

/* 7: change the percents of attack, defense and so on: Strengthen, Nimble, ... extra: only with the Hero's Medal (Medalsome). */
void effectStats(void) {
    u8 f = 1;
    u32 m;
    s32 i;
    u16 *q;
    BattleHit *c = &gHit;
    BattleChar *t = gBattleChars;

    m = (gHit.element->cures2 & 0xFC0) >> 6;
    t[c->target].hitKind = 0;
    if (gHit.element->extra != 0)
        f = ((BattleCharBits *)&t[c->target])->fullSet;
    if (f) {
        if ((c->works = statusTryElement())) {
            q = (u16 *)(c->toStats->percent);
            for (i = 0; i < 6; i++, q++) {
                if (hasStatusBit(m, i))
                    *q = (u16)gHit.element->power;
            }
        } else {
            hitMissesBoth();
        }
    }
    if (gHit.element->luck != 0) {
        hitHealStrengthC();
        hitFinishHeal();
    }
}

/* 8: less most HP; no element does it. */
void effectLessMaxHp(void) {
    if (((s32 (*)())hitRollElement)() != 0) {
        gHit.toChar->maxHp = gHit.toChar->maxHp * gHit.element->power / 100;
        if (gHit.toChar->maxHp <= gHit.toChar->hp) {
            gHit.toChar->hp = gHit.toChar->maxHp;
        }
    }
    hitMissesBothIfFailed();
}

/* 9: StepDown, another level of the grid. BUG?: for the target, but worked out from the level of who acts. */
void effectStepDown(void) {
    if (((s32 (*)(void))hitRollElement)()) {
        FighterStates *s = &gFighterStates[gHit.target];

        s->s.gridRow = gridLevelAfter(gHit.element->power, gBattle.fighter);
    }
    hitMissesBothIfFailed();
}

/* 0xA: Mix&Match, OwlEyes: any bad status. */
void effectRandomStatus(void) {
    if (((s32 (*)(void))hitRollElement)()) {
        BattleHit *c = &gHit;
        u8 k;

        do {
            k = (u16)randomRange(0, 0x1F);
        } while (!hasStatusBit(0x8E8EA939, k));
        c->works = ((u8 (*)(u32, s32))statusTryThrough)(statusBit(k), 0);
    }
    hitMissesBothIfFailed();
}

/* 0xB: no stamina; no element does it. */
void effectNoStamina(void) {
    if (((s32 (*)(void))hitRollElement)()) {
        FighterStates *s = &gFighterStates[gHit.target];

        if (s->s.stamina >= 0) {
            s->s.stamina = 0;
        }
    }
    hitMissesBothIfFailed();
}

/* 0xC: Recharge: the elements of the levels below can be used again. */
void effectRecharge(void) {
    s32 i, j;

    if (gBattle.gridRow >= 2) {
        for (i = 0; i < gBattle.gridRow; i++) {
            for (j = 0; j < 10; j++) {
                gFighters[gHit.target].gridState[i * 10 + j] &= 0xFFFE;
            }
        }
    } else {
        gHit.works = 0;
        hitMissesBoth();
    }
}

/* 0xD: Revenge: gives its own status to the target. */
void effectRevenge(void) {
    if (((s32 (*)(void))hitRollElement)()) {
        u32 s = gHit.byChar->status & 0xAA9EED39;

        ((u8 (*)(u32, s32))statusTryThrough)(s, 0);
        statusRemoveAll(s, 0, 1);
    }
    hitMissesBothIfFailed();
}

/* 0xE: Saints: damage for the monsters, healing for the party. */
void effectSaints(void) {
    s32 c = gHit.target >= 3;

    if (c) {
        effectDamage();
    } else {
        effectHeal();
    }
    gBattleChars[gHit.who].hitKind = 3;
}

/* 0xF: BlackHole: a status, or else damage. */
void effectBlackHole(void) {
    if (!((s32 (*)(void))statusTryElement)()) {
        hitElementKind();
        hitColors(1);
        hitElementStrength();
        hitElementDamageFinish();
    } else {
        hitDamages();
    }
}

/* 0x10 to 0x1C: the attack of a weapon. */
void effectAttack(void) {
    hitRollAttack();
    if (!gComboGoesOn) {
        hitWeaponKind();
        hitColors(0);
        hitAttackStrength();
        hitAttackDamage();
        hitAttackEnd();
        statusWakeUp(0);
    }
}

/* 0x1D: the techs of the party: several hits, from everybody in gHit.partners. */
void effectTech(void) {
    s32 i;
    u8 n;
    u8 f;

    gTechDamage = 0;
    gTechWho = gHit.who;
    gTechEffect = gBattle.effect;
    f = 1;
    if (gHit.partners[0] == 0xFF) {
        f = 0;
        n = gHit.who;
    }
    for (i = 0; i < gHit.element->extra; i++) {
        if (f) {
            n = gHit.partners[i];
        }
        gHit.who = n;
        gBattle.effect = gFighters[n].items[0].techEffect;
        hitGather(0);
        gHit.power = gHit.element->power;
        gHit.criticalRange = 0;
        hitWeaponKind();
        hitColors(0);
        hitAttackStrength();
        if (gHit.strength < gHit.element->luck) {
            gHit.strength = gHit.element->luck;
        }
        hitAttackDamage();
        hitAttackEnd();
        gTechDamage += gHit.damage;
        statusWakeUp(gHit.element->cures);
    }
    gBattleChars[gHit.target].damage = gHit.damage = gTechDamage;
    hitFinishFixed();
    gHit.who = gTechWho;
    gBattle.effect = gTechEffect;
}

/* One more of an item in a list, at most 99. */
void itemListAdd(u16 *items, u8 *counts, u8 item, s16 length) {
    s32 i;
    u8 f = 1;

    for (i = 0; i < length; i++) {
        if (items[i] == item) {
            f = 0;
            if (++counts[i] >= 100)
                counts[i] = 99;
            break;
        }
    }
    if (f) {
        for (i = 0; i < length; i++) {
            if (items[i] == 0) {
                items[i] = item;
                counts[i] = 1;
                return;
            }
        }
    }
}

/* Keep what has been stolen. */
void keepStolen(void) {
    s32 i;

    if (gElementField.hasStolen && !gBattleResult && gElementField.nstolen) {
        i = 0;
        do {
            if (gStolen[i] & 0x8000)
                itemListAdd(gSave.elements, gSave.elementCounts, *(u8 *)&gStolen[i], 0xC0);
            else
                itemListAdd(gSave.items, gSave.itemCounts, *(u8 *)&gStolen[i], 0x180);
            i++;
        } while (i < gElementField.nstolen);
    }
}

/* 0x1E: Pilfer, Pillage, Snatch, DoubleTake; twice the chance from the other sex, and 10 (20) percent of the time it is the rare
 * thing. */
void effectSteal(void) {
    u8 r1 = 0;
    u8 r2 = 0;
    s16 th = 0xA;
    u16 v;
    u16 *m, *p;
    u16 k;
    s32 k2;

    gMessage = &gMessages[gMessageNext & 0xF];
    if (gFighters[gHit.target].s.robbed != 0) {
        gMessage->text = 3;
        r2 = 1;
    } else {
        if (gBattle.comboBonus[0] == 0) {
            gBattle.stealChance = gFighters[gBattle.fighter].c.accuracy3;
        }
        if (gFighters[gHit.who].c.sex & 0x4000) {
            k = gFighters[gHit.target].c.sex & 0x8000;
        } else {
            k = gFighters[gHit.target].c.sex & 0x4000;
        }
        if (k) {
            r1 = 1;
        }
        if (r1) {
            gBattle.stealChance *= 2;
            if (gHit.element->extra != 0) {
                gBattle.stealChance += gFighters[gBattle.caster2].c.accuracy3;
                th *= 2;
            }
        }
        m = (u16 *)unpackNew((void *)gStealFile, 1);
        p = (u16 *)((u16)(gFighters[gHit.target].c.loot * 4) * 2 + (s32)m);
        if ((p[2] | p[3]) == 0) {
            r2 = 1;
            gMessage->text = 3;
        } else if ((u16)randomRange(0, 0x64) < gBattle.stealChance) {
            if ((u8)(u16)randomRange(0, 0x63) < th) {
                v = p[3];
            } else {
                v = p[2];
            }
            gFighters[gHit.target].s.robbed = 1;
        } else {
            r2 = 1;
            gMessage->text = 2;
        }
        memFree(m);
    }
    if (r2) {
        gBattleChars[1].hitKind = 2;
        gBattleChars[0].hitKind = 2;
        gBattleChars[2].hitKind = 2;
        gBattleChars[gHit.target].hitKind = 2;
    } else {
        gBattleChars[1].hitKind = 0;
        gBattleChars[0].hitKind = 0;
        gBattleChars[2].hitKind = 0;
        gBattleChars[gHit.target].hitKind = 0;
        gStolen[gElementField.nstolen] = v;
        gMessage->what = k2 = v & 0x7FFF;
        gElementField.nstolen++;
        if (v & 0x8000) {
            gMessage->what = k2 + 0x200;
            gMessage->text = 1;
        } else {
            gMessage->text = 0;
        }
        gMessage->who = gBattleParty[gBattle.fighter];
        gElementField.hasStolen = 1;
    }
    gMessage->stage = 1;
    gMessageNext++;
}

/* Effect command without effect. */
void effectNop1F(void) {
}

/* 0x20: techs of monsters: a hit and a status. */
void effectMonsterTech(void) {
    hitElementKind();
    hitColors(1);
    hitTechStrength();
    hitElementDamageFinish();
    gHit.works = statusTryElement();
    statusWakeUp(0);
}

/* 0x21: percent of the HP of the target, or of who acts. */
void effectHpPercent(void) {
    Element *p = gHit.element;
    s32 i;

    gHit.percent = 0;
    if (p->extra == 0) {
        i = gFighters[gHit.target].c.hp * p->power / 100;
    } else {
        i = gFighters[gHit.who].c.hp * p->power / 100;
    }
    gHit.colored = i;
    hitFinish(1);
    gHit.works = statusTryElement();
}

/* Effect command without effect. */
void effectNop22(void) {
}

/* 0x23: MysteryMenu, SlurpSlurp, SuckBlood: who acts gets 1 / extra of the damage. */
void effectDrain(void) {
    hitElementKind();
    hitColors(1);
    hitElementStrength();
    hitDrain();
}

/* 0x24: a status by the color of the target; no element does it. */
void effectStatusByColor(void) {
    if ((u16)randomRange(0, 0x63) < gHit.element->chance) {
        statusAddAll(gColorStatus[gColorNumber[gHit.toChar->element >> 2] - 1], 0);
    } else {
        gHit.works = 0;
    }
}

/* 0x25: damage, and three colors for the field; no element does it. */
void effectDamageAndField(void) {
    s32 i;

    hitElementKind();
    hitColors(1);
    hitElementStrength();
    hitElementDamageFinish();
    gBattle.fieldReplaced = 1;
    gBattle.fieldSteps = 13;
    gBattle.fieldWait = 2;
    for (i = 0; i < 4; i++) {
        gFieldColorsNext[i + 8] = (u8)gHit.element->extra;
        gFieldColorsNext[i + 4] = (u8)gHit.element->luck;
        gFieldColorsNext[i] = (u8)gHit.element->chance;
    }
}

/* 0x26: Slots, a tech of a monster: nothing. */
void effectSlots(void) {
}

/* 0x27: BigCatch: the attack of any monster that has been beaten. */
void effectBigCatch(void) {
    u8 f = 0;
    s16 v;
    s32 n;

    switch (gBigCatchStep) {
    case 0:
        if ((u16)randomRange(0, 0x10) != 0) {
            while (1) {
                gCatchRandom = (u16)randomRange(0, 0xFF);
                n = gCatchRandom;
                if ((gBattleScripts->vars[(gCatchRandom >> 4) + 0x30] >> (gCatchRandom & 0xF)) & 1) {
                    ((volatile BattleAction *)&gAction)->which = gMonsterForms[n].file;
                    break;
                }
            }
            gBigCatchStep = 2;
            f = 1;
        } else {
            gBigCatchStep = 1;
        }
        break;
    case 2:
        f = 1;
        break;
    }
    if (f) {
        v = (0x2710 - gMonsterForms[gCatchRandom].file) / 200;
        if (v < 10) {
            v = 10;
        }
        gHit.power = v * 100;
        hitElementKind();
        hitColors(1);
        hitElementStrength();
        hitElementDamageFinish();
        {
            s32 a = gHit.target, b = gHit.who;

            gBattleChars[a].hitKind = 0;
            gBattleChars[b].hitKind = 0;
        }
    } else {
        gHit.works = 0;
        hitMissesBoth();
    }
}

/* 0x28: SuicideBomb, ToxicBurst: both lose half the HP that the target has. */
void effectSuicideBomb(void) {
    BattleHit *c;

    effectDamage();
    c = &gHit;
    if (!(c->toStatus[1] & 0x10000)) {
        BattleChar *t = gBattleChars;
        Fighter *u = gFighters;
        s32 a = c->who;
        s32 b = c->target;

        t[b].damage = t[a].damage = u[b].c.hp / 2;
    }
}

/* 0x29: no element does it. */
void effect29(void) {
    gBattleChars[gHit.who].common = gBattleScripts->vars[0x2D];
}

/* 0x2A: VaryInnate: a fighter takes the color of the field. */
void effectVaryInnate(void) {
    u8 a[6];
    u8 r = 0xFF;
    s32 i;
    u8 n;
    s32 t;

    for (i = 0; i < 6; i++) {
        a[i] = ((u8 (*)(s32))countFieldColor)(1 << i);
    }
    for (i = 0; i < 6; i++) {
        if (a[i] == 3) {
            r = i;
        }
    }
    if (r == 0xFF) {
        for (i = 0; i < 6; i++) {
            if (a[i] == 2) {
                r = i;
            }
        }
        while (r == 0xFF) {
            i = (u16)randomRange(0, 5);
            if (a[i] != 0) {
                r = i;
            }
        }
    }
    t = ((s32 (*)(u8))fighterBit)(r);
    n = gBattle.caster;
    gFighters[n].c.element = (gFighters[n].c.element & 3) | (t << 2);
    gBattleChars[n].element = gFighters[n].c.element;
}

/* 0x2B: Tablet, Capsule, Nostrum. */
void effectTablet(void) {
    hitFixedHealStrength();
    hitFinishFixedHeal();
}

/* 0x2C: element 335, without a name. */
void effect2C(void) {
    hitDamages();
    gBattle.caster = 0;
    gBattle.caster2 = 4;
}

/* All techs of Pip get this color. */
void pipSetTechColors(u8 color) {
    s32 i;

    for (i = 0; i < 0x12; i++) {
        gBattleElements[gPipTechs[i]].color = (gBattleElements[gPipTechs[i]].color & 3) | (color & 0xFC);
    }
}

/* Pip takes the color that has been used most. */
void pipTakeMostUsedColor(void) {
    s32 m = 0;
    s32 i;
    s32 k;
    BattleScripts *p;

    i = m;
    p = gBattleScripts;
    for (; i < 6; i++) {
        if (p->vars[i + 2] >= m) {
            m = p->vars[i + 2];
            k = i;
        }
    }
    colorFighters[gHitWho].color = ((s32 (*)())fighterBit)((u8)k);
}

/* Another tech on level a of the grid. */
void pipSetTech(s16 a) {
    gStartGrids[gHit.who][a * 10 + 7] = (gStartGrids[gHit.who][a * 10 + 7] & 0xFE00) | gPipTechs[(gHit.element->power - 0x2B) * 3 - (1 - a / 2)];
    gFighters[gHit.who].grid[a * 10 + 7] = (gFighters[gHit.who].grid[a * 10 + 7] & 0xFE00) | gPipTechs[(gHit.element->power - 0x2B) * 3 - (1 - a / 2)];
    gFighters[gHit.who].gridState[a * 10 + 7] &= 0xFFFE;
}

/* 0x2D: Pip takes another form: element->power is the character, from 0x2B on. */
void effectPipForm(void) {
    s32 i;
    u8 b;
    s16 *q;

    pipTakeMostUsedColor();
    for (i = 0; i < 6; i++) {
        gBattleScripts->vars[i + 2] = 0;
    }
    gFighters[gHit.who].s.wait = 0x15;
    b = gHit.element->power;
    gFighterLoad.slot = gHit.who;
    gFighterLoad.pipModel = b;
    gFighterLoad.who = gAction.which = gHit.element->power;
    gAction.which |= 0x8000;
    gBattleScripts->pipForm = 0;
    gSave.chars[gBattleParty[gHit.who]].gridKind = gFighters[gHit.who].c.gridKind = gPipWeapons[gHit.element->power - 0x2B];
    gPartyFaces[gHit.who] = gHit.element->power;
    if (gStartGrids[gHit.who][2 * 10 + 7] != 0) {
        pipSetTech(2);
    }
    q = (s16 *)&gSave.chars[gBattleParty[gHit.who]].grid[gGridSource[gHit.who][2 * 10 + 7]];
    *q = (*q & 0xC000) | gPipTechs[(gHit.element->power - 0x2B) * 3];
    q = (s16 *)&gFighters[gHit.who].c.grid[gGridSource[gHit.who][2 * 10 + 7]];
    *q = (*q & 0xC000) | gPipTechs[(gHit.element->power - 0x2B) * 3];
    if (gStartGrids[gHit.who][4 * 10 + 7] != 0) {
        pipSetTech(4);
    }
    q = (s16 *)&gSave.chars[gBattleParty[gHit.who]].grid[gGridSource[gHit.who][4 * 10 + 7]];
    *q = (*q & 0xC000) | gPipTechs[(gHit.element->power - 0x2B) * 3 + 1];
    q = (s16 *)&gFighters[gHit.who].c.grid[gGridSource[gHit.who][4 * 10 + 7]];
    *q = (*q & 0xC000) | gPipTechs[(gHit.element->power - 0x2B) * 3 + 1];
    if (gHit.element->power >= 0x2E) {
        if (gStartGrids[gHit.who][6 * 10 + 7] != 0) {
            pipSetTech(6);
        }
        q = (s16 *)&gSave.chars[gBattleParty[gHit.who]].grid[gGridSource[gHit.who][6 * 10 + 7]];
        *q = (*q & 0xC000) | gPipTechs[(gHit.element->power - 0x2B) * 3 + 2];
        q = (s16 *)&gFighters[gHit.who].c.grid[gGridSource[gHit.who][6 * 10 + 7]];
        *q = (*q & 0xC000) | gPipTechs[(gHit.element->power - 0x2B) * 3 + 2];
    }
    if (gBattle.fighter == gHit.who) {
        gLeaveMenu = 1;
    }
    pipSetTechColors(gFighters[gHit.who].c.element);
    softFadeStop(gFighters[gHit.who].s.actor);
}

/* 0x2E: PiggyBoink: gVramKept.boinkChance of 16 times twice as strong. */
void effectPiggyBoink(void) {
    s32 r = 1;

    struct Unk76698 *g = &gVramKept;
    if ((u16)randomRange(0, 15) < g->boinkChance) {
        r = 2;
        g->boinkChance = 0;
    }
    battleCharBytes[gHit.who].twice = battleCharBytes[gHit.target].twice = r - 1;
    hitElementKind();
    hitColors(1);
    hitPiggyBoinkStrength(r);
    hitElementDamageFinish();
    statusWakeUp(0);
}

/* 0x2F: WetPaint: the whole field in any color. */
void effectWetPaint(void) {
    u8 ok = 1;
    s32 m;
    s32 i;
    u8 *p;

    do {
        m = ((s32 (*)(u8))fighterBit)((u16)randomRange(0, 5));
        for (i = 0; i < 3; i++) {
            if (!((gFighters[i].c.element >> 2) & (s16)m)) {
                ok = 0;
                break;
            }
        }
    } while (ok);
    i = 11;
    p = gFieldColorsNext + i;
    gBattle.fieldReplaced = 1;
    gBattle.fieldSteps = 0xD;
    for (; i >= 0; i--)
        *p-- = m;
    gWetPaint = 1;
    gBattleChars[gHit.who].damage = m * 4;
}

/* Damage: the digits of the HP of the target in another order. */
void effectHpShuffle(void) {
    s16 a[3];
    s32 i;
    s16 v;

    a[2] = (s16)gFighters[gHit.target].c.hp / 100;
    a[1] = (s16)((s16)gFighters[gHit.target].c.hp % 100) / 10;
    a[0] = (s16)gFighters[gHit.target].c.hp % 10;
    for (i = 0; i < 3; i++) {
        s16 x = (s16)randomRange(0, 2);
        s16 t = a[x];
        s16 y = (s16)randomRange(0, 2);

        a[x] = a[y];
        a[y] = t;
    }
    v = a[0] + (a[2] * 100 + a[1] * 10);
    gBattleChars[gHit.who].damage = v;
    gFighters[gHit.who].c.hp = v * 2;
}

/* 0x31: ChronoCross: all stamina back, in the last battle (0x1D8) the elements, too. */
void effectChronoCross(void) {
    s32 i;

    gFighters[gHit.target].s.stamina = 70;
    if (gEncounter == 0x1D8 && gHit.target < 3) {
        for (i = 0; i < 80; i++) {
            if (gFighters[gHit.target].grid[i]) {
                gFighters[gHit.target].gridState[i] &= 0xFFFE;
            }
        }
    }
}

/* 0x32: 38 elements, nearly all without a name: always misses and ends the combo. */
void effectFails(void) {
    gHit.miss = 1;
    gBattle.broken = 0;
    gBattle.comboBonus[0] = 0;
    comboChances(1);
    gHit.works = 0;
    hitMissesBoth();
}

/* 0x33: SlapOfCyrus: misses without the Hero's Medal. */
void effectSlapOfCyrus(void) {
    if ((gBattleChars[gHit.who].flags >> 15) & 1) {
        effectTech();
    } else {
        gHit.works = 0;
        hitMissesBoth();
    }
}

/* Start with an empty BattleHit. */
void hitClear(void) {
    s32 i;
    u16 v = 0xFFFF;

    for (i = 8; i >= 0; i--) {
        gBattleChars[i].damage = v;
    }
    bzero(&gHit, 0xA4);
    gHit.partners[2] = 0xFF;
    gHit.partners[1] = 0xFF;
    gHit.partners[0] = 0xFF;
}
/* What a hit needs of the target (a: 1) or of who acts (a: 0): attack, defense, ... with equipment, status and colors.
 * A percentage is always rounded up. */
void hitGather(u8 a) {
    s32 i, c, n, d;
    s16 v;
    s16 k;
    Fighter *r;
    Character *p;
    FighterStats *q;

    if (a) {
        u8 *z;
        Fighter *r;
        Character *p;
        FighterStats *q;

        for (i = 6, z = (u8 *)&gHit + i; i >= 0; i--, z--) {
            z[0x8F] = 0;
        }
        r = gHit.to = &gFighters[gHit.target];
        p = gHit.toChar = &gFighters[gHit.target].c;
        q = gHit.toStats = &gFighters[gHit.target].stats;
        gHit.toTimers = (StatusTimers *)gFighters[gHit.target].timers;
        gHit.toStatus[0] = p->itemStatus | p->status;
        gHit.toStatus[1] = p->itemStatus2 | p->status2;
        gHit.ndefense = p->resistance + 1;
        v = q->defense * q->percent[2];
        gHit.defense = v / 100;
        if ((s16)(v % 100)) {
            gHit.defense++;
        }
        gHit.nmagicDefense = p->magicResistance + 1;
        v = q->magicDefense * q->percent[5];
        gHit.magicDefense = v / 100;
        if ((s16)(v % 100)) {
            gHit.magicDefense++;
        }
        if (gHit.toStatus[0] & 0x4008) {
            gHit.defense = gHit.defense * 300 / 400;
            if (gHit.toStatus[0] & 8) {
                gHit.magicDefense = gHit.magicDefense * 300 / 400;
            }
        }
        v = q->evade * q->percent[3];
        gHit.evade = v / 100;
        if ((s16)(v % 100)) {
            gHit.evade++;
        }
        if (charBits(gHit.who).fullSet) {
            gHit.evade = gHit.evade * 125 / 100;
        }
        if (gHit.toStatus[0] & 0x2000000) {
            gHit.evade /= 2;
        }
        if (gHit.toStatus[0] & STATUS_SLEEP) {
            gHit.evade = 0;
        }
        gHit.targetElement = p->element;
        gHit.immune[0] = q->immune0;
        gHit.immune[1] = q->immune1;
        gHit.weak[0] = p->weak0;
        gHit.weak[1] = p->weak1;
        c = p->element >> 2;
        gHit.toColor = gColorNumber[c] - 1;
        gHit.targetColors[gHit.toColor] = 1;
        gHit.absorbs = 0;
        if (p->element & 2) {
            gHit.absorbs = p->element & 0xFC;
        }
        if (r->items[1].color & 2) {
            gHit.absorbs |= r->items[1].color;
        }
        gHit.resists = q->resists;
        gHit.time = p->statusTime + (u8)gFighterBonuses[gHit.target].statusTime;
        gHit.resisted = gHit.critical = 0;
        gHit.colors = 1000;
        return;
    }
    for (i = 0; i < 7; i++) {
        gHit.attackColors[i] = 0;
        gHit.fieldColors[i] = 0;
    }
    r = gHit.by = &gFighters[gHit.who];
    p = gHit.byChar = &gFighters[gHit.who].c;
    q = gHit.byStats = &gFighters[gHit.who].stats;
    gHit.byTimers = (StatusTimers *)gFighters[gHit.who].timers;
    gHit.byStatus[0] = p->itemStatus | p->status;
    gHit.byStatus[1] = p->itemStatus2 | p->status2;
    gHit.nattack = p->strength + 1;
    k = (gHit.byStatus[1] >> 29) * 10 + 100;
    v = q->attack * q->percent[0];
    gHit.attack = v / 100;
    if ((s16)(v % 100)) {
        gHit.attack++;
    }
    v = gHit.attack * k;
    gHit.attack = v / 100;
    if ((s16)(v % 100)) {
        gHit.attack++;
    }
    if (charBits(gHit.who).fullSet) {
        gHit.attack *= 2;
    }
    gHit.nmagic = p->magic + 1;
    v = q->magic * q->percent[4];
    gHit.magic = v / 100;
    if ((s16)(v % 100)) {
        gHit.magic++;
    }
    if (gHit.byStatus[0] & 0x10) {
        gHit.attack = gHit.attack * 300 / 400;
        gHit.magic = gHit.magic * 300 / 400;
    }
    gHit.targetElement = p->element;
    c = p->element >> 2;
    gHit.attackColors[gColorNumber[c] - 1] = 1;
    if (gBattle.kind == 1) {
        c = gHit.element->color >> 2;
        if (c == 0x3F) {
            c = 0x21;
        }
    } else {
        c = gHit.byStatus[1] & 0x3F;
        if (c == 0) {
            c = p->element >> 2;
        }
    }
    gHit.color = gColorNumber[c] - 1;
    for (i = 0; i < 3; i++) {
        gHit.attackColors[gColorNumber[c] - 1]++;
        gHit.fieldColors[gColorNumber[gFieldColors[i * 4]] - 1]++;
    }
    gHit.goodAgainst = r->items[0].immune1;
    for (i = 0; i < 3; i++) {
        if (r->items[i + 2].weaponKind & 0x10) {
            gHit.goodAgainst |= gHit.by->items[i + 2].immune1;
        }
    }
    gHit.casterTime = p->statusTime + (u8)gFighterBonuses[gHit.who].statusTime;
    gHit.criticalRange = 0xE;
    if (gBattle.kind == 1) {
        gHit.power = 1000;
        if (gHit.who < 3) {
            n = gFighters[gBattle.fighter].gridState[gGridPlace];
            c = (n & 0x700);
            if (c) {
                d = n & 0x8000 ? 0x7D : -0x7D;
                c = (u32)c >> 8;
                for (i = 0; i < c; i++) {
                    gHit.power += d;
                }
            }
        }
    } else if (gHit.who < 3) {
        switch (gBattle.which) {
        case 0:
            gHit.power = 10;
            break;
        case 1:
            gHit.power = 0x19;
            break;
        case 2:
            gHit.power = 0x28;
            gHit.criticalRange = 0xF;
            break;
        }
    } else {
        switch (gBattle.which) {
        case 0:
            gHit.power = 10;
            break;
        case 1:
            gHit.power = 0xC;
            break;
        case 2:
            gHit.power = 0xF;
            gHit.criticalRange = 0xF;
            break;
        }
    }
    gBattleChars[gHit.who].hitKind = 0xFF;
}

/* Status of those who take part: from the equipment and in this battle. */
void statusCombineAll(void) {
    s32 i;

    for (i = 0; i < 9; i++) {
        if (hasFighterBit(gTakingPart, i)) {
            gFighters[i].s.status = gFighters[i].c.itemStatus | gFighters[i].c.status;
            gFighters[i].s.status2 = gFighters[i].c.itemStatus2 | gFighters[i].c.status2;
        }
    }
}

/* Lock the elements of the colors that a status of c forbids. */
s32 lockElementsByStatus(s32 c) {
    u8 a = c;
    s32 i, j;
    u8 color;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 10; j++) {
            if (gStartGrids[a][i * 10 + j] != 0) {
                s32 v = gStartGrids[a][i * 10 + j];
                Element *e = &gBattleElements[v];

                color = e->color >> 2;
                if ((e->color >> 2) != 0x3F) {
                    s32 t = color;

                    if (gFighters[a].s.status & gColorLocks[gColorNumber[t]]) {
                        gFighters[a].gridState[i * 10 + j] |= 0x80;
                    } else {
                        gFighters[a].gridState[i * 10 + j] &= 0xFF7F;
                    }
                }
            }
        }
    }
}

/* Chances of the three attacks: attack 1 to 3 raise them in a combo, a: a new one begins. */
void comboChances(u8 a) {
    s16 e[3];
    s32 i, j;
    u8 k = gComboGoesOn;

    if (gCommands[0].kind & 0x7FFF) {
        return;
    }
    if (a != 0) {
        gBattle.comboBonus[0] = 0;
    } else {
        if (k != 0) {
            return;
        }
        gBattle.comboBonus[0] += gComboSteps[gAction.which];
    }
    for (i = 0; i < 3; i++) {
        e[i] = gFighters[gBattle.fighter].stats.hits[i] * gFighters[gBattle.fighter].stats.percent[1] / 100;
        if (e[i] >= 100) {
            e[i] = 99;
        }
        e[i] -= gFighters[gBattle.target].c.agility * gFighters[gBattle.target].stats.percent[3] / 100;
        if (e[i] < 0) {
            e[i] = 0;
        }
        for (j = 0; j < gBattle.comboBonus[0]; j++) {
            e[i] += (gComboLimits[i] - e[i]) * gComboSpeeds[i] / 100;
            if (e[i] >= 100) {
                e[i] = 99;
            }
        }
        gBattle.chances[i] = e[i];
        if (gFighters[gBattle.fighter].s.status2 & 0x1000) {
            gBattle.chances[i] = 99;
        }
        if (gFighters[gBattle.fighter].s.status & 0x20000) {
            gBattle.chances[i] /= 2;
        }
    }
    gBattle.stealChance = gBattle.chances[2];
}

/* Less 1 + the row that the element has in the grid of who. */
s16 gridLevelCost(u16 element, u8 who) {
    s32 i;
    s32 r;

    for (i = 0; i < 0x50; i++) {
        if (element == gStartGrids[who][i]) {
            r = i / 10 + 1;
            break;
        }
    }
    return -r;
}

/* This fighter is down. */
void fighterFalls(u8 who) {
    Fighter *base = gFighters;
    Fighter *e = &base[who];

    if ((u16)e->s.staysWhenDown == 0)
        gBattleChars[who].flags |= 1;
    e->c.status |= 0x80;
    if (who < 3) {
        gBattleChars[who].flags &= ~0x200;
        e->c.status &= 0x400480;
        e->c.status2 &= 0x1FE00000;
        gBattle.defending[who] = 0;
        if (gHit.target == who)
            gBattleScripts->orderDropped = 1;
        gBattleScripts->running[who + 1] = 0xFF;
    }
}

/* n less to wait for those of the party who take part. The loop over the monsters does nothing. */
void partyWaitLess(s16 n) {
    s32 i;

    for (i = 3; i < 9; i++) {
        if (gFighterStates[i].s.wait <= 0) {
            break;
        }
    }
    for (i = 0; i < 3; i++) {
        if (hasFighterBit(gTakingPart, i) != 0) {
            gFighterStates[i].s.wait -= n;
            if (gFighterStates[i].s.wait < 0) {
                gFighterStates[i].s.wait = 0;
            }
        }
    }
}

/* FAKE: gFighters with the four status words of Character as an array; gcc orders the addresses by it. */
typedef union {
    Fighter f;

    struct {
        u8 pad0[0xA8];
        u32 status[4];
    } s;
} StatusFighter;
extern StatusFighter statusFighters[] asm("gFighters");
#define fighterStatus(i, k) (statusFighters[i].s.status[k])

/* After an action: stamina, damage by poison and healing, level of the grid, and status runs out. 0: somebody is down. */
u8 finishAction(void) {
    s32 w[2];
    s16 step;
    u8 ret;
    s32 i, j, k;
    s16 d, n;
    u8 b, flag;
    s16 f;
    s32 m;
    s16 c, v;
    FighterState *p;

    flag = 0;
    ret = 1;
    n = 0;
    b = gHit.miss;
    p = &statusFighters[gBattle.fighter].f.s;
    m = p->status2 & STATUS2_VIGORA;
    f = m == 0;
    switch (gCommands[0].kind & 0x7FFF) {
    case 0:
        n = d = step = gCommands[0].which + 1;
        c = step * 10;
        if (m) {
            u8 x = statusFighters[gBattle.fighter].f.timers[0x26];

            if (x < step) {
                c = (step - x) * 10;
                f = 1;
            }
        }
        if (p->status & STATUS_FATIGUE) {
            c = c * 500 / 400;
        }
        p->stamina -= c * f;
        if (p->stamina < 0) {
            p->stamina = 0;
        }
        break;
    case 1:
        step = 1;
        d = 7;
        n = ~gBattle.gridRow;
        if (gHit.partners[0] != 0xFF) {
            flag = 1;
            for (i = 0; i < 3; i++) {
                if (gHit.partners[i] != 0xFF) {
                    {
                        s32 t = statusFighters[gHit.partners[i]].f.s.status2;

                        t &= STATUS2_VIGORA;
                        j = t == 0;
                    }
                    statusFighters[gHit.partners[i]].f.s.stamina -= j * 70;
                    if (gDevEndlessElements || gDevMachine) {
                        statusFighters[gHit.partners[i]].f.s.stamina = 0x46;
                    }
                }
            }
        } else {
            p->stamina -= f * 70;
        }
        break;
    case 2:
        d = 1;
        step = 1;
        p->stamina += 10;
        if (p->stamina >= 0x46) {
            p->stamina = 0x46;
        }
        b = 1;
        break;
    default:
        step = 1;
        b = 1;
        break;
    }
    for (i = 0; i < 9; i++) {
        if ((fighterStatus(i, 0) | fighterStatus(i, 2)) & 1) {
            if (i < 3) {
                statusFighters[i].f.c.hp -= d;
                if (statusFighters[i].f.c.hp <= 0) {
                    statusFighters[i].f.c.hp = 0;
                    fighterStatus(i, 2) = (fighterStatus(i, 2) | 0x80) & 0xFFFE;
                    statusFighters[i].f.s.actor->signal = 8;
                    gBattleChars[i].flags &= ~0x1000;
                    actorClearFlags(statusFighters[i].f.s.actor, ACTOR_BLINKS);
                    actorSetEyes(statusFighters[i].f.s.actor, 2);
                    if (i != gBattle.fighter) {
                        scriptStart(statusFighters[i].f.s.actor, 1, 0);
                    }
                    statusFighters[i].f.s.stamina = 0;
                    if (statusFighters[i].f.s.staysWhenDown == 0) {
                        gBattleChars[i].flags |= 1;
                    }
                    fighterStatus(i, 2) |= 0x80;
                    ret = 0;
                    gBattle.defending[i] = 0;
                }
            } else {
                statusFighters[i].f.c.hp -= d;
                if (statusFighters[i].f.c.hp == 0) {
                    statusFighters[i].f.c.hp = 1;
                }
            }
        }
        v = statusFighters[i].f.c.hp;
        if (v != 0 && ((fighterStatus(i, 1) | fighterStatus(i, 3)) & 0x80000)) {
            statusFighters[i].f.c.hp = v + d;
            if (statusFighters[i].f.c.hp > statusFighters[i].f.c.maxHp) {
                statusFighters[i].f.c.hp = statusFighters[i].f.c.maxHp;
            }
        }
    }
    if (b == 0) {
        if (flag) {
            for (i = 0; i < 3; i++) {
                if (gHit.partners[i] != 0xFF) {
                    statusFighters[gHit.partners[i]].f.s.gridRow = gridLevelAfter(gridLevelCost(gBattle.element, gHit.partners[i]), gHit.partners[i]);
                }
            }
        } else {
            p->gridRow = gridLevelAfter(n, gBattle.fighter);
        }
    }
    for (i = 0; i < 3; i++) {
        if (i != gBattle.fighter && i != gHit.partners[0] && i != gHit.partners[1] && i != gHit.partners[2] && fighterIsAlive(i)) {
            p = &statusFighters[i].f.s;
            {
                s16 e;

                e = statusFighters[i].f.c.staminaRecovery + gFighterBonuses[i].staminaRecovery;
                if (statusFighters[i].f.s.status & 0x20) {
                    e = e * 300 / 400;
                }
                p->stamina += e * step;
            }
            if (p->stamina > 0x46) {
                p->stamina = 0x46;
            }
        }
    }
    for (i = 3; i < 9; i++) {
        if (hasFighterBit(gTakingPart, i)) {
            p = &statusFighters[i].f.s;
            p->wait -= step;
            if (p->wait < 0) {
                p->wait = 0;
            }
        }
    }
    partyWaitLess(step);
    w[0] = 0x20;
    w[1] = 0x12;
    for (i = 0; i < 9; i++) {
        if (hasFighterBit(gTakingPart, i)) {
            for (j = 0; j < 2; j++) {
                for (k = 0; k < w[j]; k++) {
                    u32 m = statusBit(k);

                    if ((m & gTimedStatus[j]) && (m & fighterStatus(i, j + 2))) {
                        s16 v = statusFighters[i].f.timers[gStatusTimers[j * 32 + k]];

                        v -= step;
                        if (v > 0) {
                            statusFighters[i].f.timers[gStatusTimers[j * 32 + k]] = v;
                        } else {
                            statusFighters[i].f.timers[gStatusTimers[j * 32 + k]] = 0;
                            fighterStatus(i, j + 2) &= statusBitsWithout(k);
                            if (j != 0) {
                                s16 *q = statusFighters[i].f.stats.percent;

                                if (k >= 6 && k < 12) {
                                    q[k - 6] = 0x64;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    statusCombineAll();
    for (i = 0; i < 2; i++) {
        if (hasFighterBit(gElementField.sealed, i)) {
            if (--gElementField.sealTurns[i] <= 0) {
                gElementField.sealed &= fighterBit(i);
            }
        }
    }
    return ret;
}

/* Take away or add what has been worked out. */
void applyHits(void) {
    u8 k = 0;
    s32 i;

    if (gHit.who >= 3 && gBattle.kind == 1 && gEncounter != 0x1D9) {
        if (gHit.element->flags & 0x40) {
            k = 2;
        } else if (gActionElement >= 0x96 && gActionElement < 0x12E) {
            k = 1;
        }
    }
    if (gWetPaint != 0) {
        gWetPaint = 0;
        return;
    }
    for (i = 0; i < 9; i++) {
        if (hasFighterBit(gTakingPart, i) != 0) {
            if (gFighters[i].s.status & 0x80) {
                gFighters[i].c.hp = 0;
                fighterFalls(i);
            } else if (gBattleChars[i].damage != 0xFFFF) {
                if (k == 1) {
                    gBattleChars[i].damage /= 2;
                } else if (k == 2) {
                    gBattleChars[i].damage /= 4;
                }
                if (gBattleChars[i].hitKind != 3) {
                    if (gFighters[i].s.status & 0x40000) {
                        gFighters[i].s.stamina -= 10;
                    }
                    gFighters[i].c.hp -= gBattleChars[i].damage;
                    if (gFighters[i].c.hp <= 0) {
                        if (gHit.who != i) {
                            gFighters[i].c.hp = 0;
                            fighterFalls(i);
                        } else {
                            gFighters[i].c.hp = 1;
                        }
                    }
                } else {
                    gFighters[i].c.hp += gBattleChars[i].damage;
                    if (gFighters[i].c.hp >= gFighters[i].c.maxHp) {
                        gFighters[i].c.hp = gFighters[i].c.maxHp;
                    }
                }
            }
        }
    }
}

typedef struct {
    u16 h[sizeof(Character) / 2];
} ElementList; /* Character.grid */

/* Has a trap caught the element? Then it changes sides. */
u8 trapCatches(void) {
    u8 r = 0;
    u8 f = 1;
    u16 h = gBattle.element;
    u16 v;
    ElementList *c;
    u16 *q;
    s32 i;
    u8 k;

    if (gBattle.caster >= 3) {
        v = gElementField.traps[0];
        if (v == h) {
            for (i = 0; i < 0x20; i++) {
                if (gElementField.caught[i] == v) {
                    gElementField.ncaught[i]++;
                    if (gElementField.ncaught[i] >= 100) {
                        gElementField.ncaught[i] = 99;
                    }
                    r = 1;
                    f = 0;
                    break;
                }
            }
            if (f) {
                for (i = 0; i < 0x20; i++) {
                    if (gElementField.caught[i] == 0) {
                        gElementField.caught[i] = h;
                        gElementField.ncaught[i] = 1;
                        r = 1;
                        break;
                    }
                }
            }
            (&gElementField)->trapState = 3;
            itemListAdd(gSave.elements, gSave.elementCounts, h, 0xC0);
            if (gHit.element->flags & 0x40)
                gBattleScripts->vars[1] &= fighterBitsWithout(gColorNumber[gBattle.color] - 1);
        }
    } else {
        k = gBattle.targets[0] - 3;
        if (gElementField.traps[1] == h) {
            i = k;
            gElementField.caughtElement[i] = h;
            gElementField.catcher[i] = gBattle.fighter;
            gElementField.caughtPlace[i] = gGridPlace;
            gStartGrids[gBattle.fighter][gGridPlace] = 0;
            gFighters[gBattle.fighter].grid[gGridPlace] = 0;
            gElementField.trapState = 4;
            c = &((ElementList *)gSave.chars[0].grid)[gBattleParty[gBattle.fighter]];
            q = &c->h[((u8 *)gGridSource)[gBattle.fighter * 0x50 + gGridPlace]];
            *q &= 0xC000;
            q = gFighters[gBattle.fighter].c.grid;
            q = &q[((u8 *)gGridSource)[gBattle.fighter * 0x50 + gGridPlace]];
            *q &= 0xC000;
            r = 1;
            if (gFighters[gBattle.fighter].c.portrait < 0x40 && (gHit.element->flags & 0x40))
                gBattleScripts->vars[1] |= fighterBit(gColorNumber[gBattle.color] - 1);
        }
    }
    return r;
}

/* The partners of an element of several characters; it is used up for all of them. */
void findTechPartners(u16 a) {
    s32 i, j, k;
    u8 c;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            c = gHit.element->users[i];
            if (c != 0xFF && gBattleParty[j] == c) {
                gCasters[i] = gHit.partners[i] = j;
                gBattleChars[j].partner = i;
                gBattleChars[j].effect = gBattleChars[gBattle.caster].effect;
                gBattleChars[j].color = gBattleChars[gBattle.caster].color;
                for (k = 0; k < 0x50; k++) {
                    if (gStartGrids[j][k] == a) {
                        gFighters[j].gridState[k] |= 1;
                        break;
                    }
                }
            }
        }
    }
}

/* The same for monsters. */
void findMonsterPartners(void) {
    s32 i;

    for (i = 0; i < gHit.element->nmonsters; i++) {
        u8 v = gBattleScripts->partners[i];

        if (v != 0xFF) {
            u8 *q = &gCasters[i];

            gHit.partners[i] = v;
            *q = v;
            gBattleChars[*q].partner = i;
            gBattleChars[*q].effect = gBattleChars[gBattle.caster].effect;
            gBattleChars[*q].color = gBattleChars[gBattle.caster].color;
        }
    }
}

/* Count the colors that are used while Pip is in the party. */
void pipCountColor(u8 color) {
    u16 k = gColorNumber[color] - 1;
    u8 f = 0;

    if (color) {
        s32 i;

        for (i = 0; i < 3; i++) {
            if (gBattleParty[i] == 0x2B) {
                f = 1;
                break;
            }
        }
        if (f && k < 6) {
            if (++gBattleScripts->vars[k + 2] > 0xFFFE)
                gBattleScripts->vars[k + 2] = 0xFFFF;
        }
    }
}

/* No damage if the color is not the one that the monsters let through. */
void hitOnlyColor(void) {
    u8 r = 1;

    if (gHit.who < 3 && gHit.target >= 3 && gOnlyColor != 0) {
        if (gBattle.kind == 1) {
            r = gColorNumber[gHit.element->color >> 2] != gOnlyColor;
        }
    } else {
        r = 0;
    }
    if (r)
        gBattleChars[gHit.target].damage = 0;
}

/* Do one action: find out what it is, who takes part, and what it does to every target. */
void doAction(void) {
    s32 e = 0;
    u8 d = 0;
    u8 r = 0;
    s32 i;

    gDefendStarts = 0;
    if (gBattle.messageTime) {
        gBattle.messageTime = 0;
    }
    hitClear();
    gBattleScripts->vars[0x2F] = 0;
    switch (gBattle.kind) {
    case 0:
        i = gBattle.caster;
        gBattleChars[i].flags &= ~0x800;
        if ((gFighters[i].c.itemStatus2 | gFighters[i].c.status2) & 0x3F) {
            gBattleChars[i].color = (gFighters[i].c.itemStatus2 | gFighters[i].c.status2) & 0x3F;
            if ((gFighters[i].c.itemStatus2 | gFighters[i].c.status2) & 0xE0000000) {
                gBattleChars[i].flags |= 0x800;
            }
        }
        break;
    case 1: {
        u16 id;
        u8 c;
        s32 j;

        gActionElement = gBattle.effect;
        gHit.element = &gBattleElements[gBattle.effect];
        id = gBattle.effect;
        if (id < 0x12E) {
            u32 m = (gFighters[gBattle.caster].c.itemStatus | gFighters[gBattle.caster].c.status) >> 8;

            if ((m & 0x888888) && (gHit.element->flags & 0x100)) {
                c = gColorNumber[gHit.element->color >> 2];
                m >>= (c - 1) * 4;
                if (m & 8) {
                    e = c;
                }
            }
        }
        gBattle.effect = gHit.element->effect;
        gBattleChars[gBattle.caster].color = gBattle.color = gHit.element->color >> 2;
        gBattleChars[gBattle.caster].effect = gHit.element->look;
        if (gBattle.color) {
            if (gBattle.color == 0x3F) {
                gBattleScripts->vars[0x29] = 6;
            } else {
                gBattleScripts->vars[0x29] = gColorNumber[gBattle.color] - 1;
            }
            if (gHit.element->flags & 0x40) {
                gBattleScripts->vars[0x2F] = gBattle.color;
            }
            gHit.trapped = trapCatches();
            if (gBattleScripts->orderTraps) {
                gHit.trapped = 1;
                gBattleScripts->orderTraps = 0;
                gElementField.traps[1] = 0;
                gElementField.trapState = 0;
            }
            if (gHit.trapped == 0) {
                gBattleChars[gBattle.caster].effect = gHit.element->look;
            } else {
                j = gHit.element->color >> 2;
                if (gHit.element->flags & 0x40) {
                    gBattleChars[gBattle.caster].effect = gColorNumber[j] + 0xCA;
                } else {
                    __asm__("" : "=r"(j) : "0"(j)); /* FAKE */
                    gBattleChars[gBattle.caster].effect = gColorNumber[(u8)j] + 0xC4;
                }
            }
        }
        pipCountColor(gBattle.color);
        if (gBattle.caster < 3) {
            if (gHit.element->users[0] != 0xFF) {
                findTechPartners(id);
            }
            if (gBattleParty[gBattle.caster] >= 0x2B && gBattleParty[gBattle.caster] < 0x31) {
                pipCountColor(gBattle.color);
            }
        } else if (gHit.element->nmonsters != 0xFF) {
            findMonsterPartners();
        }
        if (gHit.element->message) {
            d = gHit.element->message;
        }
        if (!(gHit.element->flags & 0x80)) {
            if (gColorHistoryFull) {
                u8 *z;

                for (i = 7, z = (u8 *)&gElementField + i; i >= 0; i--, z--) {
                    z[0x84] = 0;
                }
                gColorHistoryFull = 0;
            }
            gElementField.colorAdded = 1;
            gElementField.colors[gElementField.n] = gBattleScripts->vars[0x29] + 1;
            if (gElementField.n == 7) {
                for (i = 0; i < 7; i++) {
                    gElementField.colors[i] = gElementField.colors[i + 1];
                }
            } else {
                gElementField.n++;
            }
            if (gBattleScripts->vars[0x29] == 6) {
                gElementField.n = 0;
                gColorHistoryFull = 1;
            } else {
                gColorHistoryFull = 0;
            }
        }
        break;
    }
    }
    if (e) {
        gBattle.effect = 0x32;
        gBattleChars[gBattle.caster].effect = e + 0xBE;
    }
    gHit.who = gBattle.caster;
    hitGather(0);
    for (gHit.n = 0; gBattle.targets[gHit.n] != 0xFF; gHit.n++) {
        gHit.target = gBattle.targets[gHit.n];
        hitGather(1);
        if (gHit.trapped == 0) {
            gHit.works = 1;
            gElementEffects[gBattle.effect].f();
            hitOnlyColor();
            r |= gHit.works;
            statusCombineAll();
        }
        lockElementsByStatus(gBattle.targets[gHit.n]);
        hitStatusEnd();
    }
    applyHits();
    statusCombineAll();
    if (gDefendStarts) {
        if (gFighters[gHit.target].c.hp) {
            gMessage = &gMessages[gMessageNext & 0xF];
            gMessage->text = 6;
            gMessage->stage = 1;
            gMessageNext++;
        }
    } else if (d && r) {
        gMessage = &gMessages[gMessageNext & 0xF];
        gMessage->text = d;
        gMessage->stage = 1;
        gMessageNext++;
    }
    if (gBattle.caster < 3) {
        if (!(gFighters[gBattle.caster].s.status & STATUS_CONFUSED)) {
            comboChances(0);
        }
        finishAction();
        if (gFighters[gBattle.target].c.hp == 0 || (gFighters[gBattle.target].c.status & 0x80)) {
            gBattle.ncommands = -2;
        }
    } else {
        partyWaitLess(3);
    }
    if (gBattle.hitAnswers == 0 && gBattle.targets[0] >= 3 && gBattle.caster < 3) {
        gBattle.hitAnswers = 1;
    }
    for (i = 0; i < 9; i++) {
        gBattleChars[i].flags &= 0x7FFFFFFF;
        charBits(i).status = gFighters[i].s.status;
        charBits(i).status2 = gFighters[i].s.status2;
        if (!(gFighters[i].c.maxHp / 4 < gFighters[i].c.hp)) {
            gBattleChars[i].flags |= 0x80000000;
        }
    }
    if (gFirstActionDone == 0) {
        gFirstActionDone = 1;
    }
    gBigCatchStep = 0;
}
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
    BattleScript *e;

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
                e = gBattleScripts->scripts[j];
                if (e->waits != 0) {
                    if ((s16)--e->wait < 0) {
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
u16 aiChoosePart(BattleScript *p) {
    s32 i;
    s32 j;
    u32 m;

    i = 0;
    m = 0xFF;
    for (; i < 0x20; i++) {
        if (p->priority[i] < m) {
            j = i;
        }
    }
    p->slot = j;
    p->current = p->part[j];
    return p->pc[j];
}

/* The n arguments of a command. k 0, 1: a word each, 2, 3: first a byte; where the bit in m (k 0, 3) or bit 15 (k 1, 2)
 * is set it is the number itself, otherwise a variable. */
void aiGetArgs(u8 *s, u8 n, u8 m, u8 k) {
    s32 i;
    s16 v;

    for (i = 0; i < n; i++) {
        switch (k) {
        case 0:
            if ((m << i) & 0x80) {
                gBattleScripts->args[i] = s[i * 2 + 1] + (s[i * 2 + 2] << 8);
            } else {
                gBattleScripts->args[i] = gBattleScripts->vars[varOf(s + i * 2)];
            }
            break;
        case 1:
            v = s[i * 2 + 1] + (s[i * 2 + 2] << 8);
            if (v & 0x8000) {
                gBattleScripts->args[i] = v & 0x7FFF;
            } else {
                gBattleScripts->args[i] = gBattleScripts->vars[v / 2];
            }
            break;
        case 2:
            gBattleScripts->args[0] = s[1];
            v = s[i * 2 + 2] + (s[i * 2 + 3] << 8);
            if (v & 0x8000) {
                gBattleScripts->args[i + 1] = v & 0x7FFF;
            } else {
                gBattleScripts->args[i + 1] = gBattleScripts->vars[v / 2];
            }
            break;
        case 3:
            gBattleScripts->args[0] = s[1];
            if ((m << i) & 0x80) {
                gBattleScripts->args[i + 1] = s[i * 2 + 2] + (s[i * 2 + 3] << 8);
            } else {
                gBattleScripts->args[i + 1] = gBattleScripts->vars[varOf(s + i * 2 + 1)];
            }
            break;
        }
    }
}

/* Compare. */
u8 aiCompare(s16 a, s16 b, s32 op) {
    u8 r = 0;

    switch (op & 0xF) {
    case 0:
        if (a == b)
            r = 1;
        break;
    case 1:
        if (a != b)
            r = 1;
        break;
    case 2:
        if (a > b)
            r = 1;
        break;
    case 3:
        if (a < b)
            r = 1;
        break;
    case 4:
        if (a >= b)
            r = 1;
        break;
    case 5:
        if (a <= b)
            r = 1;
        break;
    case 6:
        if ((s16)(a & b))
            r = 1;
        break;
    case 7:
        if (a != b)
            r = 1;
        break;
    case 8:
        if ((s16)(a | b))
            r = 1;
        break;
    case 9:
        if (hasFighterBit(a, b))
            r = 1;
        break;
    case 10:
        if (!hasFighterBit(a, b))
            r = 1;
        break;
    }
    return r;
}

const s32 aiComparePad = 0; /* the jump table before it takes a multiple of 8 bytes */

/* A free place for a part. */
u16 aiFindFreePart(BattleScript *p) {
    s32 i;

    for (i = 1; i < 0x20; i++) {
        if (p->priority[i] == 0xFF) {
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
    BattleScript *p = gBattleScripts->scripts[me];

    p->part[p->slot] = 0xFF;
    p->priority[p->slot] = 0xFF;
    p->pc[p->slot] = 0xFFFF;
    p->part[0] = 1;
    p->priority[0] = 7;
    p->slot = 0;
    p->pc[0] = gScriptFile->parts[me][1];
    p->started = 0xFF;
    return 0;
}

/* Go to. */
s32 aiGoto(s32 me, u8 *op) {
    BattleScript *p = gBattleScripts->scripts[me];

    p->pc[p->slot] = op[1] + (op[2] << 8);
    return 0;
}

/* If not: go to. */
u8 aiGotoUnless(s32 me, u8 *op) {
    BattleScript *e = gBattleScripts->scripts[me];

    aiGetArgs(op, 2, op[5], 0);
    if (aiCompare(gBattleScripts->args[0], gBattleScripts->args[1], op[5])) {
        return gCommandLengths[op[0]];
    }
    e->pc[e->slot] = op[6] + (op[7] << 8);
    return 0;
}

/* Call. */
s32 aiCall(s32 me, u8 *op) {
    BattleScript *p = gBattleScripts->scripts[me];

    p->stack[p->slot][p->depth] = p->pc[p->slot] + gCommandLengths[op[0]];
    p->pc[p->slot] = op[1] + (op[2] << 8);
    p->depth++;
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
    BattleScript *p = gBattleScripts->scripts[me];

    p->pc[p->slot] = p->stack[p->slot][p->depth - 1];
    p->depth--;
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
    BattleScripts *b;

    aiGetArgs(op, 2, op[5], 0);
    b = gBattleScripts;
    b->vars[varOf(op)] = b->args[1];
    return gCommandLengths[op[0]];
}

/* = 1 */
u8 aiSetOne(s32 me, u8 *op) {
    BattleScripts *b = gBattleScripts;

    b->vars[varOf(op)] = 1;
    return gCommandLengths[op[0]];
}

/* = 0 */
u8 aiSetZero(s32 me, u8 *op) {
    BattleScripts *b = gBattleScripts;

    b->vars[varOf(op)] = 0;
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
    BattleScripts *b = gBattleScripts;

    b->vars[varOf(op)] += 1;
    return gCommandLengths[op[0]];
}

/* -= 1 */
u8 aiDecrement(s32 me, u8 *op) {
    BattleScripts *b = gBattleScripts;

    b->vars[varOf(op)] -= 1;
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
    BattleScripts *b = gBattleScripts;

    b->vars[varOf(op)] = v;
    return gCommandLengths[op[0]];
}

/* A random number from 0 to the argument. */
u8 aiRandomUpTo(s32 me, u8 *op) {
    u16 r;
    BattleScripts *b;

    aiGetArgs(op, 2, 0, 1);
    r = rand();
    b = gBattleScripts;
    b->vars[varOf(op)] = r % (b->args[1] + 1);
    return gCommandLengths[op[0]];
}

/* *= */
u8 aiMultiply(s32 me, u8 *op) {
    BattleScripts *b;
    s32 x, y;

    aiGetArgs(op, 2, op[5], 0);
    b = gBattleScripts;
    x = b->args[0];
    y = b->args[1];
    b->vars[varOf(op)] = x * y;
    return gCommandLengths[op[0]];
}

/* /= */
u8 aiDivide(s32 me, u8 *op) {
    BattleScripts *b;

    aiGetArgs(op, 2, op[5], 0);
    b = gBattleScripts;
    b->vars[varOf(op)] = b->args[0] / b->args[1];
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
    BattleScript *e = gBattleScripts->scripts[me];

    if (e->waits == 0) {
        aiGetArgs(op, 1, 0, 1);
        gBattleScripts->scripts[me]->wait = gBattleScripts->args[0] * 2;
        gBattleScripts->scripts[me]->waits = 1;
    } else if ((s16)e->wait == 0) {
        e->waits = 0;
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
    Battle *d;

    gAiCommandsLeft = 0x20;
    d = &gBattle;
    d->enemyFirst = 2;
    d->partyStopped = 1;
    d->ncommands = -2;
    if (d->attackReady && !gAttackScripts) {
        menuWaitForAction(0, 1);
        d->menuPage = 1;
        d->line = 0;
        d->ncommands = -2;
        d->ncombo = d->comboDone;
        if (hasFighterBit(gTakingPart, d->target)) {
            d->resumes = 1;
            d->broken = d->fighter + 1;
            d->brokenTarget = d->target;
        }
    }
}

/* Take the turn. */
u8 aiTakeTurn(s32 me, u8 *op) {
    Battle *d = &gBattle;

    if (d->idle == 0 || d->menuPage >= 5) {
        d->ncommands = -2;
        return 0;
    }
    aiStopParty();
    gAiTookTurn = 1;
    return gCommandLengths[op[0]];
}

/* Before this one leaves the battle: what is going on stops. For one of the party only a flag is set. */
u8 aiPrepareLeave(s32 me, u8 *op) {
    Battle *d = &gBattle;
    BattleScripts *b;
    BattleScript *e;

    d->leaving = 1;
    if (d->idle == 0 || d->menuPage >= 5) {
        d->ncommands = -2;
        return 0;
    }
    b = gBattleScripts;
    e = b->scripts[me];
    if (e->fighter >= 3) {
        monsterListAdd(e->fighter, b);
        if (d->enemyFirst != 2)
            d->enemyFirst = 1;
        if (d->attackReady != 0 && gAttackScripts == 0) {
            menuWaitForAction(0, 1);
            d->menuPage = 1;
            d->line = 0;
            d->broken = 0;
            d->ncommands = -2;
            d->ncombo = d->comboDone;
        }
        gBattle.ncommands = -2;
    } else {
        b->orderDropped = 1;
    }
    return gCommandLengths[op[0]];
}

/* A monster acts now, and nobody gets a turn until aiResumeTurns. */
u8 aiHoldTurns(s32 me, u8 *op) {
    Battle *d = &gBattle;

    if (d->idle == 0 || d->menuPage >= 5) {
        d->ncommands = -2;
        return 0;
    }
    targetFadeNobody();
    d->turnsHeld = 1;
    d->fighter = 0xFF;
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
    u16 m;
    s32 i;

    gAiCommandsLeft = 0x20;
    n = gBattleScripts->scripts[me]->fighter;
    k = gBattleScripts->norders[n] + 1;
    aiGetArgs(op, 3, op[7], 0);
    m = gBattleScripts->args[2] & gTakingPart;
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
        if (m == 0) {
            m = fighterBit(0);
        }
        gBattleScripts->orders[n][k].targets = m;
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
        if (m == 0) {
            m = fighterBit(n);
        }
        gBattleScripts->orders[n][k].targets = m;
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

const s32 jtbl_800A3D84_pad = 0;

/* Read a value of fighter a: where & 0x1FF: which, 0x1000: in FighterState, 0x2000: in FighterStats, 0x4000: a halfword. */
u16 readFighterValue(u8 a, s32 where) {
    u8 *p = (u8 *)&gFighters[a];
    u8 *q;
    s16 v;

    if (where & 0x2000) {
        p = (u8 *)&gFighters[a].stats;
    }
    if (where & 0x1000) {
        p = (u8 *)&gFighters[a].s;
    }
    q = p + (where & 0x1FF);
    v = q[0];
    if (where & 0x4000) {
        v |= q[1] << 8;
    }
    return v;
}

/* The fighter in the second argument. */
u8 aiArgFighter(u8 me) {
    BattleScripts *b = gBattleScripts;

    if (isMe(b->args[1])) {
        return b->scripts[me]->fighter;
    }
    return (u8)b->args[1] + 0x20;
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
void writeFighterValue(u8 a, s32 where, s32 v) {
    u8 *p = (u8 *)&gFighters[a];
    u8 low = v;

    if (where & 0x2000) {
        p = (u8 *)&gFighters[a].stats;
    }
    if (where & 0x1000) {
        if (where) { /* FAKE: both the same, for the order of the first instructions */
            p = (u8 *)&gFighters[a].s;
        } else {
            p = (u8 *)&gFighters[a].s;
        }
    }
    p[where & 0x1FF] = low;
    if (where & 0x4000) {
        p[(where & 0x1FF) + 1] = (u32)v >> 8;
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

/* Somebody at random who can be a target: of the party (a: 0) or of the monsters, b: anybody but b - 1, c: only monsters. */
u8 randomTarget(u8 a, u8 b, u8 c) {
    u8 m[9];
    u8 i, n, t, ex;
    u16 lo, hi;

    for (i = 0; i < 9; i++) {
        m[i] = 0;
    }
    if (b) {
        ex = b - 1;
        lo = 3;
        if (!c) {
            lo = 0;
        }
        hi = 8;
        m[ex] = 1;
    } else {
        ex = 0xFF;
        if (a) {
            lo = 3;
            hi = 8;
            for (i = 0; i < 3; i++) {
                m[i] = 1;
            }
        } else {
            lo = 0;
            hi = 2;
            for (i = 3; i < 9; i++) {
                m[i] = 1;
            }
        }
    }
    do {
        n = randomRange(lo, hi);
        if (fighterIsAlive(n) && gFighters[n].s.noTarget == 0 && n != ex) {
            goto end;
        }
        t = m[n] = 1;
        for (i = 0; i < 9; i++) {
            t &= m[i];
        }
    } while (!t);
    n = 0;
end:
    return n;
}

/* All of the party or of the monsters, as bits. */
u16 allOfSide(u8 enemies) {
    u16 r = 0;
    s32 i, n, s;

    if (enemies) {
        s = 3;
        n = 9;
    } else {
        s = 0;
        n = 3;
    }
    for (i = s; i < n; i++) {
        if (fighterIsAlive((u8)i)) {
            r |= fighterBit((u8)i);
        }
    }
    return r;
}

/* The first one that is down. */
u16 firstDown(u8 enemies) {
    u16 r = 0;
    s32 i, s, n;

    if (enemies == 0) {
        s = 0;
        n = 3;
    } else {
        s = 3;
        n = 9;
    }
    for (i = s; i < n; i++) {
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
u16 randomOfOtherTeam(u8 k) {
    u16 r = 0;
    u8 go = 1;
    u8 a = gBattleScripts->scripts[k + 1]->team;

    while (go) {
        s32 n = (u16)randomRange(0, 9);
        u8 m = n;

        if (hasFighterBit(gStartFighters, m) && fighterIsAlive(m)) {
            BattleScript *p = gBattleScripts->scripts[n + 1];

            if (a != p->team) {
                n = p->fighter;
                r = fighterBit(n);
                break;
            }
        }
    }
    return r;
}

/* Somebody at random of team a. */
u16 randomOfTeam(u8 a) {
    u16 r = 0;
    u8 go = 1;

    while (go) {
        s32 n = (u16)randomRange(0, 9);
        s32 m = n & 0xFF;

        if (hasFighterBit(gStartFighters, m) && fighterIsAlive(m)) {
            BattleScript *p = gBattleScripts->scripts[n + 1];

            if (a == p->team) {
                n = p->fighter;
                r = fighterBit(n);
                break;
            }
        }
    }
    return r;
}

/* Targets: 0, 16: one of the party, of the monsters, 1, 36: all of them, 23, 27: one that is down, 24, 25: anybody
 * else, 28: of another team, 29 to 35: of a team, 37: as 0, but anybody else when confused, from 0x80 on: a character. */
u16 chooseTargets(u8 a, u8 b) {
    u16 r;
    u8 t;

    if (a >= 0x50) {
        t = a - 0x80;
        a = 0x1A;
    }
    switch (a) {
    case 0:
    case 16:
        r = fighterBit(randomTarget(a >> 4, 0, 0));
        break;
    case 1:
        r = allOfSide(0);
        break;
    case 23:
        r = firstDown(1);
        break;
    case 24:
    case 25:
        r = fighterBit(randomTarget(0, b + 1, a - 0x18));
        break;
    case 26:
        r = targetCharacter(t);
        break;
    case 27:
        r = firstDown(0);
        break;
    case 28:
        r = randomOfOtherTeam(b);
        break;
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
        r = randomOfTeam(a - 0x1D);
        break;
    case 36:
        r = allOfSide(1);
        break;
    case 37:
        if (!(gFighters[b].s.status & STATUS_CONFUSED)) {
            r = fighterBit(randomTarget(0, 0, 0));
        } else {
            r = fighterBit(randomTarget(0, b + 1, 0));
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
    u16 m = 0;
    s32 i;
    BattleScripts *w;
    BattleScript *q;

    if (gAttackScripts != 0) {
        return 0;
    }
    gBattle.leaving = 0;
    w = gBattleScripts;
    q = w->scripts[me];
    if (q->fighter >= 3) {
        q->downStarted = 0;
        gBattleScripts->running[gAiScript] = 0xFF;
        gTakingPart &= fighterBitsWithout(gBattleScripts->scripts[me]->fighter);
        gMonstersBeaten |= fighterBit(gBattleScripts->scripts[me]->fighter);
        if (gBattleScripts->vars[0x2F] != 0) {
            for (i = 0; i < 6; i++) {
                m |= gBeatenByColor[i];
            }
            if (!(u16)(m & fighterBit(gBattleScripts->scripts[me]->fighter))) {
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
        if (w->orderDropped != 0) {
            return 0;
        }
        q->hitStarted = 0;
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
    s32 f = 0;

    if (gBattleScripts->scripts[op[2]]->fighter != 0xFF) {
        gFighters[gBattleScripts->scripts[op[2]]->fighter].s.actor->flags &= 0xFFFE;
        if (op[1] != 0) {
            f = 1;
        } else {
            gCanBeChosen |= fighterBit(gBattleScripts->scripts[me]->fighter);
        }
        gFighters[gBattleScripts->scripts[op[2]]->fighter].s.noTarget = f;
        gFighters[gBattleScripts->scripts[op[2]]->fighter].s.hidden = f;
        gFighters[gBattleScripts->scripts[op[2]]->fighter].s.actor->flags |= f;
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
    BattleScripts *b;
    BattleScript *e;
    s32 k;

    aiGetArgs(op, 1, 0, 2);
    b = gBattleScripts;
    k = b->args[0];
    e = b->scripts[k];
    if (e->fighter != 0xFF) {
        actorStartMotion(gFighters[e->fighter].s.actor, b->args[1], 0);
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

/* Move by the argument along the y axis (above 0: down) in 10 steps, or (c: 1) the same way back. */
s32 moveYInSteps(s32 me, u8 *op, u8 c) {
    s32 r = 0;

    switch (gBattleScripts->scripts[me]->moves) {
    case 0:
        gBattleScripts->scripts[me]->moveHow = c + 1;
        gBattleScripts->scripts[me]->moves = 1;
        gBattleScripts->scripts[me]->moved = 0;
        gBattleScripts->scripts[me]->stepsLeft = 10;
        if (c == 0) {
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
    BattleScripts *p;

    aiGetArgs(op, 2, 0, 1);
    p = gBattleScripts;
    gTextWindow2.windowX = gTextWindow2.x = p->args[0];
    gTextWindow2.windowY = p->args[1];
    gTextWindow2.y = p->args[1] + 1;
    gTextWindow2.ownPlace = 1;
    return gCommandLengths[op[0]];
}

/* Show a text of the scripts in a window as wide as its longest line. */
u8 aiShowText(s32 me, u8 *op) {
    RECT r;
    s32 id = op[1] + (op[2] << 8);
    TextWindow *w = &gTextWindow2;
    u16 n;
    s32 o;
    s16 m, k;
    u8 *s;
    u8 go, in;

    if (gWindowStates[4] != 0) {
        return 0;
    }
    {
        TextEntry *q = gScriptTexts;
        TextEntry *t = (TextEntry *)((u32)q + (s16)id * 8);
        s32 e;

        n = t->lines;
        o = t->offset;
        if ((s16)n > 4) {
            n = 4;
        }
        e = t[1].offset;
        w->text = (u8 *)((u32)q + o);
        textStart(1, w, (u16)o, (u16)e);
    }
    m = 0;
    go = 1;
    s = w->text;
    w->vramX = 0x1C0;
    w->vramY = 0x100;
    while (go) {
        k = 0;
        in = 1;
        while (in) {
            switch (*s) {
            case 0:
            case 6:
                go = 0;
            case 1:
            case 2:
                in = 0;
                break;
            default:
                k += gLetterWidths[*s - 0x20];
                break;
            }
            s++;
        }
        if (m <= k) {
            m = k;
        }
    }
    if (w->ownPlace == 0) {
        w->x = w->windowX = (0x108 - m) / 2 + 0x20;
        w->windowY = 0x2C;
        w->y = 0x2E;
    } else {
        w->ownPlace = 0;
    }
    ((void (*)(s32, u16, u16, u16, s32, s32, s32, s32, s32))windowOpen)(4, w->windowX, w->windowY, m, (n << 4) & 0xFFF0, 0, 0, 3, 8); /* FAKE: declared with u16 */
    r.x = 0x1C0;
    r.y = 0x100;
    r.w = 0x40;
    r.h = 0x100;
    ClearImage(&r, 0, 0, 0);
    return gCommandLengths[op[0]];
}

/* Wait until the text has been read. */
s32 aiWaitText(s32 me, u8 *op) {
    TextWindow *e = &gTextWindow2;
    s32 t;

    if (e->endState == 0) {
        return 0;
    }
    gButtonsWork = 0;
    if (gWindowStates[4] != 2) {
        return 0;
    }
    t = e->endState;
    switch (t) {
    case 1:
        if (e->noButton == 0) {
            if (gBattleButtons[2] != 5 && gBattleButtons[2] != 6) {
                return 0;
            }
            e->loading = 0;
            gButtonsWork = t;
            windowClose(4, 0);
            return gCommandLengths[op[0]];
        }
        e->noButton = 0;
        e->loading = 0;
        gButtonsWork = t;
        windowClose(4, 0);
        return gCommandLengths[op[0]];
    case 2:
        if (gBattleButtons[2] == 5 || gBattleButtons[2] == 6) {
            gButtonsWork = 1;
            e->endState = 3;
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

/* Targets for an element that is chosen at random; b: only of the party, c: who acts. */
u16 randomElementTargets(u8 a, u8 b, u8 c) {
    u8 m[9];
    s32 i;
    s32 lo, hi;
    u16 r;
    u8 n, t;
    u8 *p;

    i = 8;
    p = m + 8;
    do {
        *p = 0;
        i--;
        p--;
    } while (i >= 0);
    if (b) {
        lo = 0;
        hi = 2;
    } else {
        lo = 0;
        hi = 8;
    }
    r = 0;
    if (!(a & 0x10)) {
        do {
            n = randomRange((u16)lo, (u16)hi);
            if (fighterIsAlive(n) && c != n && hasFighterBit(gTakingPart, n) && gFighters[n].s.noTarget == 0) {
                r = fighterBit(n);
                goto end;
            }
            m[n] = 1;
            for (i = 0, t = 1; i < 9; i++) {
                t &= m[i];
            }
        } while (!t);
        r = 0xFFFF;
    } else {
        if (b) {
            lo = 0;
            hi = 3;
        } else {
            lo = 3;
            hi = 9;
        }
        for (i = lo; i < hi; i++) {
            if (fighterIsAlive(i)) {
                r |= fighterBit(i);
            }
        }
    }
end:
    return r;
}

/* Choose an element of the grid of fighter c at random that is not used up, and targets for it. */
u8 chooseRandomElement(s32 me, u8 *op, u8 c, u8 d, s32 f) {
    u16 m[8];
    u8 t = c;
    Fighter *p;
    s32 i, k, r;
    s16 n, h;
    Element *q;
    BattleScripts *b;
    u16 id = 0, res = 0xFFFF;

    if (f & 0xFF)
        t = f;
    p = &gFighters[c];
    if (d)
        n = 7;
    else
        n = p->s.gridRow + 1;
    for (i = 7; i >= 0; i--)
        m[i] = 0;
    for (i = 0; i < n * 0xA; i++) {
        if (!(p->gridState[i] & 0x81) && !(p->gridState[i] & 0x10))
            m[i / 10] |= fighterBit(i % 10);
    }
    if (n != 0) {
        while (1) {
            k = randomRange(0, (u16)(n * 0xA - 1)) & 0xFFFF;
            i = k;
            r = i / 10;
            if (hasFighterBit(m[r], i % 10)) {
                h = gStartGrids[c][k];
                id = gStartGrids[c][k];
                q = &gBattleElements[h];
                if (h < 0x7E && q->users[0] == 0xFF && !(q->flags & 0x44) && !(q->target & 0x41)) {
                    res = randomElementTargets(q->target, d, t);
                    if (res != 0xFFFF) {
                        p->gridState[k] |= 1;
                        gBattle.gridRow = r;
                        break;
                    }
                }
                m[i / 10] &= fighterBitsWithout(i % 10);
            }
            if (!(m[0] | m[1] | m[2] | m[3] | m[4] | m[5] | m[6] | m[7])) {
                id = 0;
                break;
            }
        }
    }
    b = gBattleScripts;
    b->vars[varOf(op)] = id;
    b->vars[varOf(op + 2)] = res;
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
    BattleScripts *b;
    u16 h;
    u8 r = 1;

    aiGetArgs(op, 1, 0, 1);
    b = gBattleScripts;
    h = b->args[0];
    if (h & 0x80) {
        b->args[0] = h & 0xFF7F;
        r = gFighters[b->scripts[me]->fighter].s.actor->args == 0;
    }
    if (r) {
        scriptStart(gFighters[gBattleScripts->scripts[me]->fighter].s.actor, gBattleScripts->args[0], 0);
    }
    return gCommandLengths[op[0]];
}

/* The same for the fighter of another script. */
u8 aiStartScriptOther(s32 me, u8 *op) {
    BattleScripts *b;
    BattleScript *e;
    s32 k;

    aiGetArgs(op, 2, 0, 2);
    b = gBattleScripts;
    k = b->args[0];
    e = b->scripts[k];
    if (e->fighter != 0xFF) {
        scriptStart(gFighters[e->fighter].s.actor, b->args[1], 0);
    }
    return gCommandLengths[op[0]];
}

/* Nobody can choose it as a target, or (0) again. */
u8 aiBlockTarget(s32 me, u8 *op) {
    u8 i;
    s16 f = 0;

    aiGetArgs(op, 2, 0, 2);
    i = aiArgFighter(me);
    if (op[1]) {
        gCanBeChosen &= fighterBitsWithout(i);
        f = 1;
    } else {
        gCanBeChosen |= fighterBit(i);
    }
    gFighters[i].s.noTarget = f;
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
    u8 *p = gCasters + i;

    do {
        *p-- = v;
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
    BattleScripts *b;

    aiGetArgs(op, 1, 0, 1);
    b = gBattleScripts;
    if (b->args[0] == 0xE9) {
        k = b->scripts[me]->fighter;
    } else {
        k = (u8)b->args[0] + 0x20;
    }
    gBattleChars[k].flags |= 0x80000000;
    return gCommandLengths[op[0]];
}

/* Turn it round. */
u8 aiSetAngle(s32 me, u8 *op) {
    FighterStates *s;
    s32 v;

    aiGetArgs(op, 2, 0, 1);
    s = &gFighterStates[aiArgFighter(me)];
    s->s.angle = s->s.homeAngle = gBattleScripts->args[0];
    v = gBattleScripts->args[0];
    s->s.actor->rot.vy = v * 64;
    return gCommandLengths[op[0]];
}

/* Another one is the only caster. */
u8 aiOnlyCasterOther(s32 me, u8 *op) {
    BattleScripts *b;
    u8 k;
    u8 fill;
    s32 i;
    u8 *p;

    aiGetArgs(op, 1, 0, 1);
    b = gBattleScripts;
    if (isMe(b->args[0])) {
        k = b->scripts[me]->fighter;
    } else {
        k = (u8)b->args[0] + 0x21;
    }
    fill = 0xFF;
    i = 6;
    p = gCasters + i;
    for (; i >= 0; i--) {
        *p-- = fill;
    }
    gCasters[0] = gBattleScripts->scripts[k]->fighter;
    return gCommandLengths[op[0]];
}

/* Has the battle lasted for so many minutes and seconds? */
u8 aiHasLasted(s32 me, u8 *op) {
    BattleScripts *b;
    s16 r;
    s32 m = ((gBattleScripts->vars[0x2B] << 16) + gBattleScripts->vars[0x2A]) / 60;

    aiGetArgs(op, 3, 0, 1);
    b = gBattleScripts;
    r = m >= b->args[2] * 3600 + b->args[1];
    b->vars[varOf(op)] = r;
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
    BattleScripts *b = gBattleScripts;
    u8 k;
    FighterStates *s;

    if (isMe(b->args[0]))
        k = b->scripts[me]->fighter;
    else
        k = (u8)b->args[0] + 0x20;
    s = &gFighterStates[k];
    if (beside & 0xFF) {
        FighterStates *t = &gFighterStates[(u8)(gColorNumber[gBattleScripts->args[1]] - 1)];

        s->s.actor->pos.vx = t->s.actor->pos.vx - 0x200000;
        s->s.actor->pos.vy = t->s.actor->pos.vy;
        s->s.actor->pos.vz = t->s.actor->pos.vz;
    }
    gBattleChars[k].pos.vx = s->s.actor->pos.vx >> 12;
    gBattleChars[k].pos.vy = s->s.actor->pos.vy >> 12;
    gBattleChars[k].pos.vz = s->s.actor->pos.vz >> 12;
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
    Battle *d;

    if (gInterruptState == 1) {
        return 0;
    }
    d = &gBattle;
    if (d->idle == 0 || d->menuPage >= 5) {
        d->ncommands = -2;
        return 0;
    }
    aiStopParty();
    gInterruptState = 1;
    return gCommandLengths[op[0]];
}

/* Does Pip change? By how often the party has used each color: blue, green, white against yellow, black, red. */
extern struct {
    BattleScripts *p;
} D_800DDB30_741C asm("gBattleScripts"); /* FAKE: as a struct its address is loaded early */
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
    BattleScripts *b;

    aiGetArgs(op, 2, 0, 1);
    for (i = 0; i < 7; i++) {
        if (gElementField.colors[i] != gChronoCrossOrder[i]) {
            r = 0;
            break;
        }
    }
    b = gBattleScripts;
    b->vars[varOf(op)] = r;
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
    u8 f = 1;

    aiGetArgs(op, 2, 0, 1);
    for (i = 6; i >= 0; i--) {
        if (gElementField.colors[i] == 5) {
            i++;
            f = 0;
            break;
        }
    }
    eight = 8;
    if (i == 7) {
        r = 3;
    } else if (f) {
        r = 4;
    } else {
        f = 1;
        k = 1;
        for (n = 0; i < 7; n++, i++, k++) {
            if (gElementField.colors[i] != gChronoCrossOrder[k]) {
                r = 4;
                if (gElementField.colors[i] == 0) {
                    r = gChronoCrossOrder[k] - 1;
                }
                f = 0;
                break;
            }
        }
        if (f) {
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
    BattleScript **q = &gBattleScripts->scripts[me & 0xFF];
    BattleScript *e = *q;
    BattleScripts *b;
    s32 i;
    FighterStates *s = &gFighterStates[e->fighter];
    s32 d = (0xB - e->stepsLeft) * e->moveStep;

    if (e->moveDown) {
        s->s.actor->pos.vy += d;
    } else {
        s->s.actor->pos.vy -= d;
    }
    gBattleChars[(*q)->fighter].pos.vy = s->s.actor->pos.vy >> 12;
    do { /* FAKE: else gcc loads the address later */
        b = gBattleScripts;
        i = me & 0xFF;
        if (--b->scripts[i]->stepsLeft == 0) {
            gBattleScripts->scripts[i]->moves = 2;
            gBattleScripts->scripts[i]->moved = 1;
        }
    } while (0);
}

/* Those that go up or down. */
void moveYAll(void) {
    u32 i;

    for (i = 0; i < gScriptFile->n; i++) {
        BattleScript *e = gBattleScripts->scripts[i];

        if (e->moves == 1) {
            switch (e->moveHow) {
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
    s32 c, i, j;
    u8 f, r;

    if (gBattle.turnsHeld == 0) {
        f = 1;
        j = 0;
        c = gBattleScripts->nextTurn;
        do {
            if (gBattle.scriptTurn != 0xFF) {
                goto end;
            }
            if ((u8)fighterIsAlive((u8)c) != 0) {
                r = 1;
                for (i = 0; i < 0x20; i++) {
                    if (gBattleScripts->scripts[i]->fighter == c) {
                        break;
                    }
                }
                if (gFighters[c].s.wait == 0) {
                    if (c < 3) {
                        if (!(gFighters[c].s.status & (STATUS_FROZEN | STATUS_CONFUSED)) && gBattleScripts->pipForm == 0) {
                            r = 0;
                            gFighters[c].s.wait = gFighters[c].c.turnTime;
                        }
                    }
                    if (r) {
                        gFighters[c].s.wait = -1;
                        if (gBattleScripts->scripts[i]->inTurn == 0) {
                            u8 k;
                            BattleScript *m;

                            f = 0;
                            k = aiFindFreePart(gBattleScripts->scripts[i]);
                            m = gBattleScripts->scripts[i];
                            m->started = 2;
                            gBattleScripts->scripts[i]->priority[k] = 2;
                            gBattleScripts->scripts[i]->pc[k] = gScriptFile->parts[i][m->started];
                            gBattleScripts->scripts[i]->part[k] = m->started;
                            gBattleScripts->scripts[i]->inTurn = 1;
                            gBattle.scriptTurn = gBattleScripts->scripts[i]->fighter;
                        }
                    }
                }
            }
            c++;
            if (c >= 9) {
                c = 0;
            }
            gBattleScripts->nextTurn = c;
            j++;
            if (j >= 9) {
                f = 0;
            }
        } while (f);
    }
end:;
}

/* Start part 3 for those that are down. */
void aiStartDown(void) {
    s32 i;
    s32 j;
    u8 r;
    BattleScript *u;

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
                    u = gBattleScripts->scripts[j];
                    u->started = 3;
                    gBattleScripts->scripts[j]->priority[r] = 0;
                    gBattleScripts->scripts[j]->pc[r] = gScriptFile->parts[j][u->started];
                    gBattleScripts->scripts[j]->part[r] = u->started;
                    gBattleScripts->scripts[j]->downStarted = 1;
                }
            }
        }
    }
}

/* Start part 4 for those that were hit, one after the other. */
void aiStartHit(void) {
    s32 i, j;
    BattleScript *t;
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
                        t = gBattleScripts->scripts[i];
                        t->started = 4;
                        gBattleScripts->scripts[i]->priority[k] = 1;
                        gBattleScripts->scripts[i]->pc[k] = gScriptFile->parts[i][t->started];
                        gBattleScripts->scripts[i]->part[k] = t->started;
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
                BattleScript *m = gBattleScripts->scripts[k];

                do {
                    u16 t = aiChoosePart(m);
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
                    m->pc[m->slot] += v;
                } while (--gAiCommandsLeft != 0);
            }
        }
    moveYAll();
    gAiMayGoDown = 1;
}
