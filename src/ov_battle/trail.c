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

void trailTask(TrailTask *t);
void trailPointTask(TrailPoint *o);
s32 trailAddPoints(TrailTask *t, s16 time, s16 frames);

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
