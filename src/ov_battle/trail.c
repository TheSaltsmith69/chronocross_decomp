#include "battle.h"
#include "ov_battle/battle_parts.h"

/* Trails behind weapons. */

typedef struct { ACTOR_TASK; RECT r[2]; DVECTOR to; u16 time[2]; s16 total, left, which; } SwapTask;
/* Where the two marks of a trail were in one frame. */
typedef struct TrailPoint { ACTOR_TASK; SVECTOR a, b; s32 list; struct TrailPoint *before; } TrailPoint;
typedef struct { ACTOR_TASK; s16 mark0, mark1; s32 list; TrailPoint *last; } TrailTask;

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
    poly = (POLY_G3 *)gPacket; \
    gPacket = (u8 *)(poly + 1); \
    gte_stsxy3(&poly->x0, &poly->x1, &poly->x2); \
    *(s32 *)&poly->r0 = ca | 0x32000000; \
    *(s32 *)&poly->r1 = cb; \
    *(s32 *)&poly->r2 = cc; \
    gte_AddPrim(gOt + otz, poly, 0x0600); \
    mode = (DR_TPAGE *)gPacket; \
    gPacket = (u8 *)(mode + 1); \
    setDrawTPage(mode, 0, 1, (abr) << 5); \
    addPrim(gOt + otz, mode); \
}

void trailTask(TrailTask *task);
void trailPointTask(TrailPoint *newest);
s32 trailAddPoints(TrailTask *task, s16 time, s16 frames);

/* Swap two pictures in video memory in turn. */
void swapPicturesTask(SwapTask *t) {
    SwapTask *task = t;
    DR_MOVE *move;

    t->left -= gFrames;
    if (t->left <= 0) {
        move = (DR_MOVE *)gPacket;
        t->which ^= 1;
        t->left = t->time[t->which];
        if ((u8 *)(move + 1) < gPacketEnd) {
            gPacket = (u8 *)(move + 1);
            SetDrawMove(move, &t->r[t->which], t->to.vx, t->to.vy);
            addPrim(&gOt[10], move);
        }
    }
    task->total -= gFrames;
    if (task->total <= 0) {
        actorTaskEnd(t);
    }
}

/* Start it: arg[1] frames for the first, arg[2] for the second, arg[3] in all. */
s32 scriptSwapPictures(Actor *actor) {
    s16 *arg = actor->args;
    SwapTask *task = actorTaskStart(actor, swapPicturesTask);

    task->actor = actor;
    task->r[0] = gPictureFrom1;
    task->r[1] = gPictureFrom2;
    task->to.vx = gPictureTo.vx;
    task->to.vy = gPictureTo.vy;
    task->time[0] = arg[1];
    task->time[1] = arg[2];
    task->total = arg[3];
    task->left = 0;
    task->which = 1;
    return 4;
}

/* Memory for the trails. */
void trailsAlloc(s32 top) {
    TrailNode *node;

    memNameNext("AFIMG BUF");
    node = memAlloc(400 * sizeof(TrailNode), top, 4);
    gTrailNodes = node;
}

/* Give back the nodes of all casters, then the memory. */
void trailsFree(void) {
    s32 i;
    BattleChar *who;

    if (gTrailNodes) {
        i = 0;
        while ((who = lookupCaster(i++))) {
            Actor *actor = who->actor;
            s32 k;

            if (!actor)
                continue;
            for (k = 0; k < 8; k++) {
                TrailNode *n = actor->trails[k].next;

                while (n != (TrailNode *)&actor->trails[k]) {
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
    TrailNode *node = gTrailNodes;

    gFreeTrailNodes.next = (TrailNode *)&gFreeTrailNodes;
    gFreeTrailNodes.prev = (TrailNode *)&gFreeTrailNodes;
    gFreeTrailNodes.draw = 0;
    for (; i < 400; i++) {
        listInsert(gFreeTrailNodes.prev, node);
        node->draw = 0;
        node++;
    }
}

/* "Kz_afImgProcCreate()\n  There is no free memory." The stray T after the end is in the original data. */
const char gTrailErrorText[52] = "Kz_afImgProcCreate()\n  \213\363\202\242\202\304\202\351\203\201\203\202\203\212\202\252\202\310\202\242\202\305\202\267\201B\n\0T";

/* Put a free node at the end of list i. */
TrailNode *Kz_afImgProcCreate(Actor *actor, s32 i, void *draw) {
    TrailNode *n = gFreeTrailNodes.next;
    TrailNode *r;

    if (n != (TrailNode *)&gFreeTrailNodes) {
        listRemove(n);
        listInsert(actor->trails[i].prev, n);
        r = n;
        r->draw = draw;
        r->actor = actor;
    } else {
        errorPrint((char *)gTrailErrorText);
        r = 0;
    }
    return r;
}

/* Put a node back into the free list. */
void trailNodeFree(TrailNode *node) {
    listRemove(node);
    listInsert(gFreeTrailNodes.prev, node);
    node->draw = 0;
}

/* Draw the trails of a character. */
void trailsDraw(Actor *actor) {
    s32 i;
    TrailNode *node, *n;

    for (i = 0; i < 8; i++) {
        node = actor->trails[i].next;
        while (node != (TrailNode *)&actor->trails[i]) {
            n = node->next;
            if (node->draw != 0) {
                node->draw(node);
            }
            node = n;
        }
    }
}

/* Start a trail between two marks of the model, in a list of this hand that is empty. */
TrailTask *trailStart(Actor *actor, s32 hand, s16 mark0, s16 mark1) {
    s32 i;
    TrailTask *t;

    for (i = hand * 4; i < hand * 4 + 4; i++) {
        if (actor->trails[i].next == (TrailNode *)&actor->trails[i])
            break;
    }
    if (i >= hand * 4 + 4)
        return 0;
    t = actorTaskStart(actor, trailTask);
    t->actor = actor;
    t->mark0 = mark0;
    t->mark1 = mark1;
    t->last = 0;
    t->list = i;
    actor->trail[hand] = i;
    return t;
}

/* No trail grows at this hand any more. */
void trailStop(Actor *actor, s32 hand) {
    actor->trail[hand] = -1;
}

/* The command that starts a trail; if it is late, the trail begins that much earlier. */
s32 trailOn(Actor *actor, s32 hand) {
    s16 *arg = actor->args;
    s16 n, x;
    TrailTask *task = trailStart(actor, hand, arg[1], arg[2]);

    if (task == 0) {
        return 3;
    } else {
        if (actor->late < 0) {
            n = actor->time + (actor->late + gFrames) * actor->scriptSpeed;
            wrapTime(x, n, actor);
            trailAddPoints(task, x, -actor->late + 1);
        } else {
            n = actor->time + gFrames * actor->scriptSpeed;
            wrapTime(x, n, actor);
            trailAddPoints(task, x, 1);
        }
    }
    return 3;
}

/* End the trail of a hand; if the command is late, take back what came after it. */
s32 trailOff(Actor *actor, s32 hand) {
    s32 i = actor->trail[hand];
    s32 n;

    if (i != -1) {
        trailStop(actor, hand);
        if (actor->late < 0) {
            for (n = -actor->late; n != 0; n--) {
                if (actor->trails[i].prev != (TrailNode *)&actor->trails[i]) {
                    trailNodeFree(actor->trails[i].prev);
                }
            }
        }
    }
    return 1;
}

/* Trails: start one for hand 0, 1, end it. */
s32 scriptTrailOn0(Actor *actor) {
    trailOn(actor, 0);
    return 3;
}

/* Script command: trail 1 on. */
s32 scriptTrailOn1(Actor *actor) {
    trailOn(actor, 1);
    return 3;
}

/* Script command: trail 0 off. */
s32 scriptTrailOff0(Actor *actor) {
    trailOff(actor, 0);
    return 1;
}

/* Script command: trail 1 off. */
s32 scriptTrailOff1(Actor *actor) {
    trailOff(actor, 1);
    return 1;
}

/* Work out where the two marks were in the last n frames, beginning with this time in the motion. */
s32 trailAddPoints(TrailTask *task, s16 time, s16 frames) {
    SVECTOR v0;
    SVECTOR v1;
    s16 count;
    SVECTOR *mark;
    s32 k;
    s32 flag;
    Actor *actor = task->actor;
    s16 mark0 = task->mark0;
    s16 mark1 = task->mark1;
    s16 *bones;
    s16 n = frames;
    TrailPoint *point;

    if ((actor->model->places->points + task->mark0)->pad != (actor->model->places->points + task->mark1)->pad || (bones = boneListParents(actor, (actor->model->places->points + task->mark0)->pad, &count)) == 0) {
        return 0;
    }
    while (n != 0) {
        boneListPose(actor, count, bones, time);
        boneListMatrices(actor, count, bones);
        boneListWorldMatrices(actor, count, bones, (s16)-n);
        SetRotMatrix(&actor->bones[*bones].world);
        SetTransMatrix(&actor->bones[*bones].world);
        getMark(actor, mark0, &mark, &k);
        RotTransSV(mark, &v0, &flag);
        getMark(actor, mark1, &mark, &k);
        RotTransSV(mark, &v1, &flag);
        point = actorTaskStart(actor, trailPointTask);
        point->actor = actor;
        point->a = v0;
        point->b = v1;
        point->before = task->last;
        point->list = task->list;
        task->last = point;
        time += 0x40;
        if (actor->loop != 0) {
            if (time < 0) {
                time += actor->length;
            } else if (time >= actor->length) {
                time -= actor->length;
            }
        } else if (time < 0 || time >= actor->length - 0x100) {
            break;
        }
        n--;
    }
    memFree(bones);
    return 1;
}

/* Go on with a trail. */
void trailTask(TrailTask *task) {
    s32 list = task->list;
    Actor *actor = task->actor;
    s16 n, x;

    if (actor->trail[list / 4] == list) {
        if (gFrames != 0) {
            n = actor->time + actor->scriptSpeed;
            wrapTime(x, n, actor);
            trailAddPoints(task, x, gFrames * actor->scriptSpeed / 64);
        }
    } else {
        actorTaskEnd(task);
    }
}

/* With three points known, make two pieces of a smooth strip. */
void trailPointTask(TrailPoint *newest) {
    SVECTOR u[3], v[3];
    Actor *actor = newest->actor;
    TrailPoint *point, *t;
    TrailNode *node;

    if (actor->trail[newest->list / 4] != newest->list) {
        actorTaskEnd(newest);
        return;
    }
    point = newest->before;
    if (point != 0) {
        t = point->before;
        if (t != 0) {
            u[0] = t->a;
            u[1] = point->a;
            u[2] = newest->a;
            v[0] = t->b;
            v[1] = point->b;
            v[2] = newest->b;
            node = Kz_afImgProcCreate(actor, newest->list, trailDrawPiece);
            if (node != 0) {
                node->actor = actor;
                node->colorA = actor->trailColorA;
                node->colorB = actor->trailColorB;
                curveMiddlePoint(0, u, &node->a);
                curveMiddlePoint(0, v, &node->b);
                node->a.pad = newest->list;
            }
            node = Kz_afImgProcCreate(actor, newest->list, trailDrawPiece);
            if (node != 0) {
                node->actor = actor;
                node->colorA = actor->trailColorA;
                node->colorB = actor->trailColorB;
                curveMiddlePoint(0x800, u, &node->a);
                curveMiddlePoint(0x800, v, &node->b);
                node->a.pad = newest->list;
            }
            point->before = 0;
            actorTaskEnd(t);
        }
    }
}

/* Change a color by a signed byte each per frame; 1: all three have reached an end. */
s32 trailFadeColor(CVECTOR *color, s32 *fade) {
    s16 r, g, b;
    s32 fadeWord;

    r = color->r + (s8)*fade * (u16)gFrames;
    fadeWord = *fade;
    g = color->g + (s8)(fadeWord >> 8) * (u16)gFrames;
    b = color->b + (s8)(fadeWord >> 16) * (u16)gFrames;
    fadeWord = 0;
    if (r < 0) {
        r = 0;
        fadeWord |= 1;
    } else if (r >= 0x100) {
        r = 0xFF;
        fadeWord |= 1;
    }
    if (g < 0) {
        g = 0;
        fadeWord |= 2;
    } else if (g >= 0x100) {
        g = 0xFF;
        fadeWord |= 2;
    }
    if (b < 0) {
        b = 0;
        fadeWord |= 4;
    } else if (b >= 0x100) {
        b = 0xFF;
        fadeWord |= 4;
    }
    color->r = r;
    color->g = g;
    color->b = b;
    return fadeWord == 7;
}

/* Draw one piece of a trail, two triangles from the piece before to this one. */
void trailDrawPiece(TrailNode *piece) {
    s32 flag, otz;
    Actor *actor = piece->actor;
    s32 list = piece->a.pad;
    s32 done;
    TrailNode *node;
    s32 shift, max, colorA0, colorB0, colorA1, colorB1;
    u16 blend;
    SVECTOR *vertB0, *vertA1, *vertB1;
    POLY_G3 *poly;
    DR_TPAGE *mode;

    done = trailFadeColor(&piece->colorA, &actor->trailFade);
    done &= trailFadeColor(&piece->colorB, &actor->trailFade);
    if (gPacket + 4 * (sizeof(POLY_G3) + sizeof(DR_TPAGE)) < gPacketEnd) {
        node = piece->prev;
        if (node != (TrailNode *)&actor->trails[list]) {
            vertB1 = &piece->b;
            SetRotMatrix(gActorCamera);
            vertB0 = &node->b;
            SetTransMatrix(gActorCamera);
            shift = gDepthShift;
            colorB0 = *(s32 *)&node->colorB;
            colorB1 = *(s32 *)&piece->colorB;
            colorA1 = *(s32 *)&piece->colorA;
            colorA0 = *(s32 *)&node->colorA;
            blend = actor->trailBlend;
            max = 1 << (0xE - shift);
            vertA1 = &piece->a;
            gte_ldv3(vertB0, vertA1, &node->a);
            gte_rtpt();
            gte_stflg(&flag);
            if (flag >= 0) {
                gte_stszotz(&otz);
                otz >>= shift;
                if (otz >= max)
                    otz = max - 1;
                trailTriangle(colorB0, colorA1, colorA0, blend - 1);
                if (blend != 3) {
                    trailTriangle(colorB0, colorA1, colorA0, 2);
                }
            }
            gte_ldv3(vertB1, vertA1, vertB0);
            __asm__(""); /* FAKE: only lengthens the life of max */
            gte_rtpt();
            gte_stflg(&flag);
            if (flag >= 0) {
                gte_stszotz(&otz);
                otz >>= shift;
                if (otz >= max)
                    otz = max - 1;
                trailTriangle(colorB1, colorA1, colorB0, blend - 1);
                if (blend != 3) {
                    trailTriangle(colorB1, colorA1, colorB0, 2);
                }
            }
        }
    }
    if (done)
        trailNodeFree(piece);
}

/* Trails: their two colors, how to blend, how they fade. */
s32 scriptTrailColors(Actor *actor) {
    s16 *arg = actor->args;

    *(s32 *)&actor->trailColorA = longArg(&arg[1]);
    *(s32 *)&actor->trailColorB = longArg(&arg[3]);
    return 5;
}

/* Script command: how the trail is blended. */
s32 scriptTrailBlend(Actor *actor) {
    actor->trailBlend = actor->args[1];
    return 2;
}

/* Script command: how fast the trail fades. */
s32 scriptTrailFade(Actor *actor) {
    s16 *arg = actor->args;

    actor->trailFade = longArg(&arg[1]);
    return 3;
}
