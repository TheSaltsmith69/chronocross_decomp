#include "field.h"
#include "ov_field/field_parts.h"

/* Objects: where they stand, their bones, what they hold. */

/* One bit of a word, read as a bitfield: `== 1` is other code than with a shift. */
#define BIT_OF(x, n) (((struct { u32 lo : n, bit : 1; } *)&(x))->bit)

/* Try to move an object. A wall makes it slide along; on a slope the way over the ground stays as long as on a plane. -1: it cannot move. */
s32 objectTryMove(FieldObject *p, s32 angle, s32 object) {
    VECTOR d, w;
    SVECTOR sv;
    VECTOR v, n;
    s16 res = angle;
    VECTOR *wp = &w;
    s32 r, k, m;
    s32 ang = (s16)angle;
    SVECTOR *vt;
    Triangle *t;

    k = ang - 0x200;
    k &= 0xFFF;
    d.vx = p->move.vx + (rcos(k) << 7);
    d.vz = p->move.vz - (rsin(k) << 7);
    if (floorWalk(p, (Vec3 *)&p->x, (Vec3 *)&d, (SVECTOR *)&w) == -1) {
        goto hit;
    }
    k = ang + 0x200;
    k &= 0xFFF;
    d.vx = p->move.vx + (rcos(k) << 7);
    d.vz = p->move.vz - (rsin(k) << 7);
    if (floorWalk(p, (Vec3 *)&p->x, (Vec3 *)&d, (SVECTOR *)&w) == -1) {
        goto hit;
    }
    do {
        k = angle & 0xFFF;
    } while (0);
    d.vx = p->move.vx + (rcos(k) << 7);
    d.vz = p->move.vz - (rsin(k) << 7);
    if (floorWalk(p, (Vec3 *)&p->x, (Vec3 *)&d, (SVECTOR *)&w) == -1) {
    hit:
        d.vx = p->move.vx;
        d.vy = p->move.vy;
        d.vz = p->move.vz;
        res = wallSlide(ang, (SVECTOR *)wp, &d);
    } else {
        d.vx = p->move.vx;
        d.vy = p->move.vy;
        d.vz = p->move.vz;
    }
    if (d.vx == 0 && d.vy == 0 && d.vz == 0) {
        return -1;
    }
    r = floorWalk(p, (Vec3 *)&p->x, (Vec3 *)&d, (SVECTOR *)&w);
    if (r == -1) {
        return -1;
    }
    sv.vx = (p->x.w + d.vx) >> 16;
    sv.vy = 0;
    sv.vz = (p->z.w + d.vz) >> 16;
    t = gFieldMap.triangles;
    vt = gFieldMap.vertices;
    planeHeight(&vt[t[r].v[0]], &vt[t[r].v[1]], &vt[t[r].v[2]], &sv, &p->normal);
    v.vx = -d.vx / 256;
    v.vy = ((sv.vy << 16) - p->y.w) / 256;
    v.vz = -d.vz / 256;
    VectorNormal(&v, &n);
    m = length2(d.vx / 4096, d.vz / 4096);
    d.vx = -(m * n.vx);
    d.vy = m * n.vy;
    d.vz = -(m * n.vz);
    r = floorWalk(p, (Vec3 *)&p->x, (Vec3 *)&d, (SVECTOR *)&w);
    if (r == -1) {
        return -1;
    }
    sv.vx = (p->x.w + d.vx) >> 16;
    sv.vy = 0;
    sv.vz = (p->z.w + d.vz) >> 16;
    planeHeight(&vt[t[r].v[0]], &vt[t[r].v[1]], &vt[t[r].v[2]], &sv, &p->normal);
    p->move.vx = d.vx;
    p->move.vz = d.vz;
    p->move.vy = (sv.vy << 16) - p->y.w;
    p->nextTriangle = r;
    if (!((s32)p->ground & 0x800) && !p->state.bit.toTrail) {
        do {
            p->angle = res;
        } while (0);
    }
    return 0;
}

/* Start a particle on the ground: a ripple or dust. */
void groundParticleMake(s32 x, s32 y, s32 z, s32 angle, Resource *kind) {
    if (gDevView == 0) {
        Particle *p = particleMakeAll(resourceData(kind));

        if (p != 0) {
            p->x = x << 16;
            p->y = y << 16;
            p->z = z << 16;
            p->rotZ = -angle;
        }
    }
}

/* 0: the player may do something now. */
s32 playerIsBusy(void) {
    u32 x = gFieldBits;

    if (!((x >> 19) & 1) && ((x >> 1) & 1)) {
        return -1;
    }
    if (gScreenLeaveStep != -1) {
        return -1;
    }
    return 0;
}

/* Set a character back to its starting state. */
void objectReset(s32 i, s32 keep) {
    Vec3 v;
    s32 j;

    shadowMake(&gFieldMap.floors[i].shadow);
    gFieldMap.objects[i].flags = 0x4000;
    if (!keep) {
        gFieldMap.objects[i].ground = 0;
        triangleCenter(0, (s32 *)&v);
        gFieldMap.objects[i].x.w = v.vx;
        gFieldMap.objects[i].y.w = v.vy;
        gFieldMap.objects[i].z.w = v.vz;
        vectorClear(&gFieldMap.objects[i].move);
        svectorClear(&gFieldMap.objects[i].rot);
        gFieldMap.objects[i].normal.vx = 0x1000;
        gFieldMap.objects[i].normal.vy = 0x1000;
        gFieldMap.objects[i].normal.vz = 0x1000;
        gFieldMap.objects[i].angle = 0;
        gFieldMap.objects[i].lookAngle = 0;
        gFieldMap.objects[i].walkAngle = 0x8000;
    }
    matrixUnit(&gFieldMap.objects[i].m);
    matrixUnit(&gFieldMap.floors[i].lean);
    gFieldMap.objects[i].scale.vx = 0x200;
    gFieldMap.objects[i].scale.vy = 0x200;
    gFieldMap.objects[i].scale.vz = 0x200;
    svectorClear(&gFieldMap.objects[i].handPos);
    svectorClear(&gFieldMap.objects[i].handRot);
    gFieldMap.objects[i].stepSounds[0] = gFieldMap.objects[i].stepSounds[1] = 0xFF;
    gFieldMap.objects[i].waitMotion = 4;
    gFieldMap.objects[i].headEase = 0xE00;
    gFieldMap.objects[i].speed = 0x50;
    gFieldMap.objects[i].turnMotionA = 6;
    gFieldMap.objects[i].turnMotionB = 7;
    gFieldMap.objects[i].walkMotion = 3;
    gFieldMap.objects[i].runMotion = 2;
    gFieldMap.objects[i].idleMotion = 4;
    gFieldMap.objects[i].standMotion = 1;
    gFieldMap.objects[i].motion = -1;
    gFieldMap.objects[i].fallMotion = 0;
    gFieldMap.objects[i].climbMotionA = 5;
    gFieldMap.objects[i].climbMotionB = 3;
    gFieldMap.objects[i].pausedMotion = -1;
    gFieldMap.objects[i].state.bit.leanNow = gFieldMap.objects[i].state.bit.noDust = 1;
    gFieldMap.objects[i].state2.bit.blendHow = gFieldMap.objects[i].ripples = gFieldMap.objects[i].wait = gFieldMap.objects[i].unused248 = gFieldMap.objects[i].unused24A = gFieldMap.objects[i].dy = gFieldMap.objects[i].surface = gFieldMap.objects[i].lastTime = gFieldMap.objects[i].surfaceAxis = gFieldMap.objects[i].depth = gFieldMap.objects[i].pc = gFieldMap.objects[i].slot = 0;
    gFieldMap.objects[i].state.bit.ownLight = gFieldMap.objects[i].state.bit.drawKind5 = gFieldMap.objects[i].state.bit.drawKind4 = gFieldMap.objects[i].state.bit.hasSteps = gFieldMap.objects[i].state.bit.holdsLeader = gFieldMap.objects[i].state.bit.running = gFieldMap.objects[i].state.bit.strolls = gFieldMap.objects[i].state.bit.upright = gFieldMap.objects[i].state2.bit.hidden = gFieldMap.objects[i].state2.bit.actorFlag8 = gFieldMap.objects[i].state2.bit.everyFrame = gFieldMap.objects[i].state2.bit.newMotion = gFieldMap.objects[i].state.bit.usesKeyItem = gFieldMap.objects[i].state.bit.actor2Hidden = gFieldMap.objects[i].state.bit.split = gFieldMap.objects[i].state.bit.ownModel2 = gFieldMap.objects[i].state.bit.noRipples = gFieldMap.objects[i].state.bit.leans = gFieldMap.objects[i].state.bit.alwaysDrawn = gFieldMap.objects[i].state.bit.backwards = gFieldMap.objects[i].state.bit.hasMotionFile = gFieldMap.objects[i].state.bit.unusedBit20 = gFieldMap.objects[i].state.bit.turns = gFieldMap.objects[i].state.bit.turnStart = gFieldMap.objects[i].state.bit.turning = gFieldMap.objects[i].state.bit.takesKeyItem = gFieldMap.objects[i].ncalls = gFieldMap.objects[i].unused26D = 0;
    gFieldMap.objects[i].model = 0;
    gFieldMap.objects[i].state.bit.strollSide = rand();
    gFieldMap.objects[i].state.bit.steers = gFieldMap.objects[i].state.bit.toTrail = gFieldMap.objects[i].state.bit.onTrail = 0;
    gFieldMap.objects[i].state.bit.groundInAir = 0;
    gFieldMap.objects[i].state.bit.pushable = 0;
    gFieldMap.objects[i].lastMotion = -1;
    gFieldMap.objects[i].height = 0x12C;
    gFieldMap.objects[i].radius = gFieldMap.objects[i].width = gFieldMap.objects[i].length = 0x26;
    gFieldMap.objects[i].bumped = 0;
    gFieldMap.objects[i].idleWait = (rand() & 0xFF) + 0xFF;
    gFieldMap.objects[i].idleLeft = (rand() & 0xFF) + 0xFF;
    gFieldMap.objects[i].motionSpeed = 0x1000;
    gFieldMap.objects[i].oldTurnSpeed = gFieldMap.objects[i].turnSpeed = gFieldMap.objects[i].steer = 0x80;
    gFieldMap.objects[i].r = gFieldMap.objects[i].g = gFieldMap.objects[i].b = 0x80;
    gFieldMap.objects[i].color[0] = gFieldMap.objects[i].color[1] = gFieldMap.objects[i].color[2] = gFieldMap.objects[i].light[0] = gFieldMap.objects[i].light[1] = gFieldMap.objects[i].light[2] = 0x80;
    gFieldMap.objects[i].shadowColor = 0x40;
    gFieldMap.objects[i].character = gFieldMap.objects[i].speaker = -1;
    for (j = 0; j < 8; j++) {
        gFieldMap.objects[i].scripts[j].wait = gFieldMap.objects[i].scripts[j].callState = gFieldMap.objects[i].scripts[j].awaited = gFieldMap.objects[i].scripts[j].keepAngle = 0;
        gFieldMap.objects[i].scripts[j].priority = 0xF;
        gFieldMap.objects[i].scripts[j].left = -1;
        gFieldMap.objects[i].scripts[j].pc = 0xFFFF;
        gFieldMap.objects[i].scripts[j].entry = 0xFF;
        gFieldMap.objects[i].scripts[j].calledSlot = 0;
    }
    gFieldMap.objects[i].actor = 0;
    gFieldMap.objects[i].actor2 = 0;
    gFieldMap.objects[i].windowX = gFieldMap.objects[i].windowY = gFieldMap.objects[i].windowColumns = gFieldMap.objects[i].windowRows = gFieldMap.objects[i].windowFlags = gFieldMap.objects[i].holder = 0;
    gFieldMap.objects[i].strollTime = (rand() & 0x1F) + 0x20;
    objectBoxCorners(i, gFieldMap.objects[i].width, gFieldMap.objects[i].length, gFieldMap.objects[i].lookAngle);
}

/* Memory for the objects of the area. */
void objectsAlloc(void) {
    s32 i;

    gFieldMap.objects = memAlloc(gFieldMap.nobjects * sizeof(FieldObject), 0, 2);
    gFieldMap.floors = memAlloc(gFieldMap.nobjects * sizeof(ObjectFloor), 0, 2);
    for (i = 0; i < gFieldMap.nobjects; i++) {
        objectReset(i, 0);
        objectToFloor(i, 0);
    }
}

/* Work out the corners of an object that is a box, turned by its angle. */
void objectBoxCorners(s32 object, s32 width, s32 length, s32 angle) {
    SVECTOR v[8];
    VECTOR r;
    MATRIX m;
    s32 flg, i, x, z;

    v[0].vx = 0;
    v[0].vy = angle + 0x400;
    v[0].vz = 0;
    RotMatrix_gte(&v[0], &m);
    m.t[0] = m.t[1] = m.t[2] = 0;
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    v[0].vx = -width;
    v[0].vy = 0;
    v[0].vz = length;
    v[1].vx = width;
    v[1].vy = 0;
    v[1].vz = length;
    v[2].vx = width;
    v[2].vy = 0;
    v[2].vz = -length;
    v[3].vx = -width;
    v[3].vy = 0;
    v[3].vz = -length;
    width += 0x20;
    length += 0x20;
    v[4].vx = -width;
    v[4].vy = 0;
    v[4].vz = length;
    v[5].vx = width;
    v[5].vy = 0;
    v[5].vz = length;
    v[6].vx = width;
    v[6].vy = 0;
    v[6].vz = -length;
    v[7].vx = -width;
    v[7].vy = 0;
    v[7].vz = -length;
    x = (gFieldMap.objects[object].x.w + gFieldMap.objects[object].move.vx) >> 16;
    z = (gFieldMap.objects[object].z.w + gFieldMap.objects[object].move.vz) >> 16;
    for (i = 0; i < 8; i++) {
        gte_ldv0(&v[i]);
        gte_rt();
        gte_stlvnl(&r);
        gte_stflg(&flg);
        r.vx += x;
        r.vz += z;
        gFieldMap.objects[object].corners[i] = (r.vz << 16) + r.vx;
    }
}

/* Height of the first floor at x, z that is not below y. */
s32 floorHeightAbove(s32 x, s32 z, s32 y, VECTOR *normal) {
    SVECTOR point;

    floorFind(x, z, &point, normal, y, 1);
    return point.vy;
}

/* Height of floor n at x, z. */
s32 floorHeight(s32 x, s32 z, s32 n) {
    SVECTOR point;
    VECTOR normal;

    floorFind(x, z, &point, &normal, n, 0);
    return point.vy;
}

/* Find the floor triangle under actor n; returns its height. */
s32 objectFindFloor(s32 object, s32 n) {
    SVECTOR point;

    gFieldMap.objects[object].triangle = floorFind((gFieldMap.objects[object].x.w + gFieldMap.objects[object].move.vx) >> 16, (gFieldMap.objects[object].z.w + gFieldMap.objects[object].move.vz) >> 16, &point, &gFieldMap.objects[object].normal, n, 0);
    if (gFieldMap.objects[object].triangle == -1) {
        gFieldMap.objects[object].triangle = gFieldMap.objects[object].normal.vx = gFieldMap.objects[object].normal.vz = 0;
        gFieldMap.objects[object].normal.vy = 0x1000;
        gFieldMap.objects[object].flags |= 0x40000;
    } else {
        gFieldMap.objects[object].flags &= ~0x40000;
    }
    gFieldMap.objects[object].ground = gFieldMap.grounds[gFieldMap.triangles[gFieldMap.objects[object].triangle].ground];
    return point.vy << 16;
}

/* Put an object on the floor. */
void objectToFloor(s32 object, s32 n) {
    gMapObjects[object].y.w = objectFindFloor(object, n);
}

/* Free all objects. */
void objectsFree(void) {
    s32 i;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (!(gFieldMap.objects[i].flags & 0x4000)) {
            if ((gFieldMap.objects[i].state.w >> 12) & 1) {
                actorClearMoreMotions(gFieldMap.objects[i].actor);
            }
            actorFree(gFieldMap.objects[i].actor);
            if ((gFieldMap.objects[i].state.w >> 11) & 1) {
                if ((gFieldMap.objects[i].state.w >> 12) & 1) {
                    actorClearMoreMotions(gFieldMap.objects[i].actor2);
                }
                actorFree(gFieldMap.objects[i].actor2);
            }
            if ((gFieldMap.objects[i].state.w >> 12) & 1) {
                memFree(gFieldMap.objects[i].motionFile);
            }
        }
    }
    memFree(gFieldMap.objects);
    memFree(gFieldMap.floors);
}

/* Speed to turn from one angle to another in some frames. -1: it is less than 28 degrees. */
s32 objectTurnSpeed(s32 from, s32 to, s32 frames, s16 *speed) {
    s32 d;
    s32 t = (from - to) & 0xFFF;

    if (t < 0x800) {
        d = t;
    } else {
        d = (to - from) & 0xFFF;
    }
    *speed = d / frames;
    if (d < 0x140) {
        return -1;
    }
    return 1;
}

/* Turn an angle by one step the shorter way. */
s32 turnStep(s32 from, s32 to, s32 step) {
    if (((from - to) & 0xFFF) < 0x800) {
        from -= step;
        if (((from - to) & 0xFFF) >= 0x800) {
            from = to;
        }
    } else {
        from += step;
        if (((from - to) & 0xFFF) < 0x801) {
            from = to;
        }
    }
    return from & 0xFFF;
}

/* Go one step from a number towards another. */
s32 numberStep(s32 from, s32 to, s32 step) {
    if (from == to) {
        return from;
    }
    if (from < to) {
        from += step;
        if (to < from) {
            from = to;
        }
    } else {
        from -= step;
        if (from < to) {
            from = to;
        }
    }
    return from;
}

/* Draw the shadows, as they lie on the floor. They vanish on water and ladders. */
void shadowsDraw(u32 *ot) {
    VECTOR nx, nz, up, tv;
    MATRIX m, m2;
    s32 otz, z, i;
    FieldObject *c, *e;
    ObjectFloor *q;

    up.vx = 0;
    up.vy = 0;
    up.vz = 0x1000;
    for (i = 0; i < gFieldMap.nobjects; i++) {
        c = (FieldObject *)(i * sizeof(FieldObject) + (u32)gFieldMap.objects) /* FAKE: &gFieldMap.objects[i] */;
        if (!(c->flags & 0x10C420)) {
            e = &gFieldMap.objects[i];
            q = &gFieldMap.floors[i];
            if (!(c->ground & 0x6E000)) {
                c->shadowColor = numberStep(c->shadowColor, (c->r + c->g + c->b) / 6, 4);
            } else {
                c->shadowColor = numberStep(c->shadowColor, 0, 4);
            }
            gFieldMap.floors[i].shadow.poly[gBufferIndex].r0 = gFieldMap.floors[i].shadow.poly[gBufferIndex].g0 = gFieldMap.floors[i].shadow.poly[gBufferIndex].b0 = e->shadowColor;
            gte_ldopv1(&up);
            gte_ldopv2(&e->normal);
            gte_op12();
            gte_stlvnl(&tv);
            VectorNormal(&tv, &nz);
            gte_ldopv1(&nz);
            gte_ldopv2(&e->normal);
            gte_op12();
            gte_stlvnl(&tv);
            VectorNormal(&tv, &nx);
            m.m[0][0] = nz.vx;
            m.m[0][1] = nz.vy;
            m.m[0][2] = nz.vz;
            m.m[1][0] = e->normal.vx;
            m.m[1][1] = e->normal.vy;
            m.m[1][2] = e->normal.vz;
            m.m[2][0] = nx.vx;
            m.m[2][1] = nx.vy;
            m.m[2][2] = nx.vz;
            m.t[0] = e->x.h.hi;
            m.t[1] = e->shadowY;
            m.t[2] = e->z.h.hi;
            gte_SetRotMatrix(&gFieldCamera);
            gte_ldclmv(&m.m[0][0]);
            gte_rtir();
            gte_stclmv(&m2.m[0][0]);
            gte_ldclmv(&m.m[0][1]);
            gte_rtir();
            gte_stclmv(&m2.m[0][1]);
            gte_ldclmv(&m.m[0][2]);
            gte_rtir();
            gte_stclmv(&m2.m[0][2]);
            gte_SetTransMatrix(&gFieldCamera);
            gte_ldlv0(&m.t[0]);
            gte_rt();
            gte_stlvnl(&m2.t[0]);
            ScaleMatrix(&m2, &gFieldMap.objects[i].scale);
            gte_SetRotMatrix(&m2);
            gte_SetTransMatrix(&m2);
            gte_ldv3(&q->shadow.v[0], &q->shadow.v[1], &q->shadow.v[2]);
            gte_rtpt();
            gte_ldv0(&q->shadow.v[3]);
            gte_stsxy3(&q->shadow.poly[gBufferIndex].x0, &q->shadow.poly[gBufferIndex].x1, &q->shadow.poly[gBufferIndex].x2);
            gte_stszotz(&otz);
            gte_rtps();
            gte_stsxy(&q->shadow.poly[gBufferIndex].x3);
            otz >>= gDepthShift;
            if (!gDevView) {
                ((OT_TAG *)&q->shadow.poly[gBufferIndex])->addr = ((OT_TAG *)(gFieldMap.objects[i].depth * 4 + ((u32)ot + otz * 4)))->addr;
                ((OT_TAG *)(gFieldMap.objects[i].depth * 4 + ((u32)ot + otz * 4)))->addr = (u32)&q->shadow.poly[gBufferIndex];
            }
        } else {
            c->shadowColor = 0;
        }
    }
}

/* For the developers: the frame around an object. */
void dbgObjectFrame(s16 x0, s16 x1, s32 y0, s32 y1) {
    TilePair *r;
    s32 a = x0 + gLayerScroll[0];
    s32 b = x1 + gLayerScroll[0];
    s32 c = (y0 >> 16) + gLayerScroll[1];
    s32 d = (y1 >> 16) + gLayerScroll[1];
    s32 w;

    if (a < b) {
        r = &gDevFrameTiles;
        w = b - a;
        r->p[0].x0 = a;
        r->p[0].w = w;
        r->p[1].x0 = a;
    } else {
        r = &gDevFrameTiles;
        w = a - b;
        r->p[0].x0 = b;
        r->p[0].w = w;
        r->p[1].x0 = b;
    }
    r->p[1].w = w;
    if (c < d) {
        r = &gDevFrameTiles;
        w = d - c;
        r->p[0].y0 = c;
        r->p[0].h = w;
        r->p[1].y0 = c;
        r->p[1].h = w;
    } else {
        r = &gDevFrameTiles;
        w = c - d;
        r->p[0].y0 = d;
        r->p[0].h = w;
        r->p[1].y0 = d;
        r->p[1].h = w;
    }
}

/* Set a vector to 0. */
void svectorClear(SVECTOR *v) {
    v->vx = 0;
    v->vy = 0;
    v->vz = 0;
}

/* The same for a long one. */
void vectorClear(VECTOR *v) {
    v->vx = 0;
    v->vy = 0;
    v->vz = 0;
}

/* Which objects are on the screen (the others are not drawn), and the light that the floor gives them. */
void objectsCheckVisible(void) {
    MATRIX m2, m;
    SVECTOR v[4];
    SVECTOR s;
    DVECTOR xy[4];
    s32 i, x0, x1;

    svectorClear(&v[0]);
    svectorClear(&v[1]);
    svectorClear(&v[2]);
    svectorClear(&v[3]);
    for (i = 0; i < gFieldMap.nobjects; i++) {
        gFieldMap.objects[i].flags &= 0xFFFF7FFF;
        if (gFieldMap.objects[i].flags & 0x4020) {
            continue;
        }
        if ((gFieldMap.objects[i].state.bit.alwaysDrawn != 1 && gFirstFrames == 0) || ((gFieldMap.objects[i].state.w >> 24) & 1)) {
            m.t[0] = gFieldMap.objects[i].x.h.hi;
            m.t[1] = gFieldMap.objects[i].y.h.hi + gFieldMap.objects[i].dy;
            m.t[2] = gFieldMap.objects[i].z.h.hi;
            s.vx = gFieldMap.objects[i].rot.vx;
            s.vy = 0;
            s.vz = gFieldMap.objects[i].rot.vz;
            RotMatrix_gte(&s, &m);
            ScaleMatrix(&m, &gFieldMap.objects[i].scale);
            gte_SetRotMatrix(&gFieldCamera);
            gte_ldclmv(&m.m[0][0]);
            gte_rtir();
            gte_stclmv(&m2.m[0][0]);
            gte_ldclmv(&m.m[0][1]);
            gte_rtir();
            gte_stclmv(&m2.m[0][1]);
            gte_ldclmv(&m.m[0][2]);
            gte_rtir();
            gte_stclmv(&m2.m[0][2]);
            gte_SetTransMatrix(&gFieldCamera);
            gte_ldlv0(&m.t[0]);
            gte_rt();
            gte_stlvnl(&m2.t[0]);
            gte_SetRotMatrix(&m2);
            gte_SetTransMatrix(&m2);
            v[0].vx = v[2].vz = -(gFieldMap.objects[i].modelWidth / 2);
            v[1].vx = v[3].vz = gFieldMap.objects[i].modelWidth / 2;
            v[3].vy = -gFieldMap.objects[i].modelHeight;
            gte_ldv3(&v[0], &v[1], &v[2]);
            gte_rtpt();
            gte_stsxy3(&xy[0], &xy[1], &xy[2]);
            gte_ldv0(&v[3]);
            gte_rtps();
            gte_stsxy(&xy[3]);
            if (gDevMachine && gDevFramedObject == i) {
                ((void (*)(s32, s32, s32, s32))dbgObjectFrame)(/* FAKE: declared like this here */ *(s32 *)&xy[0], *(s32 *)&xy[1], *(s32 *)&xy[2], *(s32 *)&xy[3]);
            }
            x0 = xy[0].vx;
            x1 = xy[1].vx;
            gFieldMap.objects[i].screenX = (x0 + gLayerScroll[0] + (x1 + gLayerScroll[0])) / 2;
            if (x0 + gLayerScroll[0] > 320 || x1 + gLayerScroll[0] < 0 || xy[2].vy + gLayerScroll[1] < 0 || xy[3].vy + gLayerScroll[1] > 224) {
                goto hide;
            }
        }
        gFieldMap.objects[i].color[0] = numberStep(gFieldMap.objects[i].color[0], gFieldMap.objects[i].light[0], 16);
        gFieldMap.objects[i].color[1] = numberStep(gFieldMap.objects[i].color[1], gFieldMap.objects[i].light[1], 16);
        gFieldMap.objects[i].color[2] = numberStep(gFieldMap.objects[i].color[2], gFieldMap.objects[i].light[2], 16);
        if ((s32)gFieldMap.objects[i].state.w < 0) {
            gFieldMap.objects[i].light[0] = gFieldMap.objects[i].light[1] = gFieldMap.objects[i].light[2] = 128;
        } else {
            gFieldMap.objects[i].light[0] = gField.light[(s32)gFieldMap.objects[i].ground & 0xF].r;
            gFieldMap.objects[i].light[1] = gField.light[(s32)gFieldMap.objects[i].ground & 0xF].g;
            gFieldMap.objects[i].light[2] = gField.light[(s32)gFieldMap.objects[i].ground & 0xF].b;
        }
        gFieldMap.objects[i].actor->color.r = (gFieldMap.objects[i].color[0] * gFieldMap.objects[i].r) / 128;
        gFieldMap.objects[i].actor->color.g = (gFieldMap.objects[i].color[1] * gFieldMap.objects[i].g) / 128;
        gFieldMap.objects[i].actor->color.b = (gFieldMap.objects[i].color[2] * gFieldMap.objects[i].b) / 128;
        continue;
    hide:
        if (!(gFieldMap.objects[i].flags & 0x400000) && !(gFieldMap.objects[i].state.b[3] & 1)) {
            gFieldMap.objects[i].flags |= 0x8000;
        }
    }
    gVisibleChecks++;
}

/* Per frame: work out the motions; not of what is in a hand. */
void objectsBones(void) {
    s32 i;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (!((s32)gFieldMap.objects[i].flags & 0x83C020)) {
            actorBoneMatrices(gFieldMap.objects[i].actor);
            if ((gFieldMap.objects[i].state.w >> 11) & 1) {
                actorBoneMatrices(gFieldMap.objects[i].actor2);
            }
        }
    }
}

/* ... of what is in a hand. */
void objectsHeldBones(void) {
    s32 i;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        s32 f = gFieldMap.objects[i].flags;

        if (!(f & 0x3C020)) {
            if (f & 0x800000) {
                actorBoneMatrices(gFieldMap.objects[i].actor);
                if ((gFieldMap.objects[i].state.w >> 11) & 1) {
                    actorBoneMatrices(gFieldMap.objects[i].actor2);
                }
            }
        }
    }
}

/* ... and the bones. */
void objectsWorldBones(void) {
    s32 i;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (!((s32)gFieldMap.objects[i].flags & 0x81C020)) {
            gParentMatrix = (MATRIX *)&gFieldMap.objects[i];
            actorWorldMatrices(gFieldMap.objects[i].actor);
            if ((gFieldMap.objects[i].state.w >> 11) & 1) {
                actorWorldMatrices(gFieldMap.objects[i].actor2);
            }
        }
    }
}

/* ... of what is in a hand. */
void objectsHeldWorldBones(void) {
    s32 i;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        s32 f = gFieldMap.objects[i].flags;

        if (!(f & 0x1C020)) {
            if (f & 0x800000) {
                gParentMatrix = (MATRIX *)&gFieldMap.objects[i];
                actorWorldMatrices(gFieldMap.objects[i].actor);
                if ((gFieldMap.objects[i].state.w >> 11) & 1) {
                    actorWorldMatrices(gFieldMap.objects[i].actor2);
                }
            }
        }
    }
}

/* Put things into the hands that hold them. */
void objectsPutInHands(void) {
    MATRIX m, m2;
    VECTOR v;
    SVECTOR s, *ps;
    MATRIX *pm;
    s32 i, t0, t1, t2;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (gFieldMap.objects[i].flags & 0x1C020) {
            continue;
        }
        if (!(gFieldMap.objects[i].flags & 0x800000)) {
            continue;
        }
        RotMatrix_gte(&gFieldMap.objects[i].handRot, &m);
        actorGetPoint(gFieldMap.objects[gFieldMap.objects[i].holder].actor, gFieldMap.objects[i].bone, (s32 *)&ps, &pm);
        m.t[0] = ps->vx + gFieldMap.objects[i].handPos.vx;
        m.t[1] = ps->vy + gFieldMap.objects[i].handPos.vy;
        m.t[2] = ps->vz + gFieldMap.objects[i].handPos.vz;
        gte_SetRotMatrix(pm);
        gte_ldclmv(&m.m[0][0]);
        gte_rtir();
        gte_stclmv(&m2.m[0][0]);
        gte_ldclmv(&m.m[0][1]);
        gte_rtir();
        gte_stclmv(&m2.m[0][1]);
        gte_ldclmv(&m.m[0][2]);
        gte_rtir();
        gte_stclmv(&m2.m[0][2]);
        gte_SetTransMatrix(pm);
        gte_ldlv0(&m.t[0]);
        gte_rt();
        gte_stlvnl(&m2.t[0]);
        gFieldMap.objects[i].m = m2;
        v.vx = m2.t[0] << 12;
        v.vy = m2.t[1] << 12;
        v.vz = m2.t[2] << 12;
        svectorClear(&s);
        actorSetPos(gFieldMap.objects[i].actor, &v);
        actorSetRot(gFieldMap.objects[i].actor, &s);
        t0 = gFieldMap.objects[i].scale.vx << 3;
        s.vx = t0;
        t1 = gFieldMap.objects[i].scale.vy << 3;
        s.vy = t1;
        t2 = gFieldMap.objects[i].scale.vz << 3;
        s.vz = t2;
        gFieldMap.objects[i].actor->scale.vx = s.vx;
        gFieldMap.objects[i].actor->scale.vy = s.vy;
        gFieldMap.objects[i].actor->scale.vz = s.vz;
        if ((gFieldMap.objects[i].state.w >> 11) & 1) {
            switch (gFieldMap.objects[i].surfaceAxis) {
            case 4:
                v.vx = (gFieldMap.objects[i].surface - gFieldMap.objects[i].x.h.hi) << 12;
                break;
            case 16:
                v.vz = (gFieldMap.objects[i].surface - gFieldMap.objects[i].z.h.hi) << 12;
                break;
            case 8:
                v.vy = (gFieldMap.objects[i].surface - gFieldMap.objects[i].y.h.hi) << 12;
                break;
            }
            actorSetPos(gFieldMap.objects[i].actor2, &v);
            actorSetRot(gFieldMap.objects[i].actor2, &s);
            gFieldMap.objects[i].actor2->scale.vx = gFieldMap.objects[i].scale.vx;
            gFieldMap.objects[i].actor2->scale.vy = gFieldMap.objects[i].scale.vy;
            gFieldMap.objects[i].actor2->scale.vz = gFieldMap.objects[i].scale.vz;
        }
    }
}

/* Place all objects. Some lean with the floor, slowly. */
void objectsPlace(void) {
    MATRIX m2, m, m3;
    VECTOR v;
    SVECTOR s, s1;
    VECTOR up, a, cr;
    VECTOR vec[3];
    VECTOR cr2, nn;
    MATRIX m4;
    s32 i, j, k, r, best, idx;
    FieldObject *e;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        e = (FieldObject *)(i * sizeof(FieldObject) + (u32)gFieldMap.objects) /* FAKE: &gFieldMap.objects[i] */;
        if (e->flags & 0x81C020) {
            continue;
        }
        m3.t[0] = m3.t[1] = m3.t[2] = 0;
        m.t[0] = m.t[1] = m.t[2] = 0;
        m2.t[0] = m2.t[1] = m2.t[2] = 0;
        if (!e->state.bit.upright) {
            if (e->state.bit.leans == 1 || BIT_OF(gFieldBits, 7) == 1) {
                up.vx = 0;
                up.vy = 0;
                up.vz = 0x1000;
                gte_ldopv1(&up);
                gte_ldopv2(&e->normal);
                gte_op12();
                gte_stlvnl(&cr);
                VectorNormal(&cr, &a);
                gte_ldopv1(&a);
                gte_ldopv2(&e->normal);
                gte_op12();
                gte_stlvnl(&cr);
                VectorNormal(&cr, &up);
                m3.m[0][0] = a.vx;
                m3.m[0][1] = a.vy;
                m3.m[0][2] = a.vz;
                m3.m[1][0] = e->normal.vx;
                m3.m[1][1] = e->normal.vy;
                m3.m[1][2] = e->normal.vz;
                m3.m[2][0] = up.vx;
                m3.m[2][1] = up.vy;
                m3.m[2][2] = up.vz;
                MatrixNormal(&m3, &m);
                if (gFirstFrames == 0 && !gFieldMap.objects[i].state.bit.leanNow) {
                    for (j = 0; j < 3; j++) {
                        for (k = 0; k < 3; k++) {
                            m.m[j][k] = numberStep(gFieldMap.floors[i].lean.m[j][k], m.m[j][k], 0xAA);
                        }
                    }
                }
                {
                    FieldObject *f = (FieldObject *)(i * sizeof(FieldObject) + (u32)gFieldMap.objects) /* FAKE: &gFieldMap.objects[i] */;

                    f->state.bit.leanNow = 0;
                    gFieldMap.floors[i].lean = m;
                    for (j = 0; j < 3; j++) {
                        vec[j].vx = m.m[j][0];
                        vec[j].vy = m.m[j][1];
                        vec[j].vz = m.m[j][2];
                    }
                }
                best = -1;
                idx = -1;
                OuterProduct12(&vec[0], &vec[1], &cr2);
                r = VectorNormal(&cr2, &nn);
                if (r > best) {
                    best = r;
                    idx = 2;
                }
                OuterProduct12(&vec[1], &vec[2], &cr2);
                r = VectorNormal(&cr2, &nn);
                if (r > best) {
                    best = r;
                    idx = 0;
                }
                OuterProduct12(&vec[0], &vec[2], &cr2);
                if (VectorNormal(&cr2, &nn) > best) {
                    idx = 1;
                }
                switch (idx) {
                case 0:
                    m4.m[1][0] = vec[1].vx;
                    m4.m[1][1] = vec[1].vy;
                    m4.m[1][2] = vec[1].vz;
                    m4.m[2][0] = vec[2].vx;
                    m4.m[2][1] = vec[2].vy;
                    m4.m[2][2] = vec[2].vz;
                    MatrixNormal_1(&m4, &m);
                    break;
                case 1:
                    m4.m[0][0] = vec[0].vx;
                    m4.m[0][1] = vec[0].vy;
                    m4.m[0][2] = vec[0].vz;
                    m4.m[2][0] = vec[2].vx;
                    m4.m[2][1] = vec[2].vy;
                    m4.m[2][2] = vec[2].vz;
                    MatrixNormal_2(&m4, &m);
                    break;
                case 2:
                    m4.m[0][0] = vec[0].vx;
                    m4.m[0][1] = vec[0].vy;
                    m4.m[0][2] = vec[0].vz;
                    m4.m[1][0] = vec[1].vx;
                    m4.m[1][1] = vec[1].vy;
                    m4.m[1][2] = vec[1].vz;
                    MatrixNormal_0(&m4, &m);
                    break;
                }
                {
                    SVECTOR *p = &((FieldObject *)(i * sizeof(FieldObject) + (u32)gFieldMap.objects) /* FAKE: &gFieldMap.objects[i] */)->rot;

                    s.vx = p->vx;
                    s.vy = p->vy;
                    s.vz = p->vz;
                }
                s1.vx = 0;
                s1.vy = gFieldMap.objects[i].lookAngle - 0x800;
                s1.vz = 0;
                RotMatrix_gte(&s1, &m3);
                MulMatrix(&m, &m3);
            } else {
                {
                    SVECTOR *p = &((FieldObject *)(i * sizeof(FieldObject) + (u32)gFieldMap.objects) /* FAKE: &gFieldMap.objects[i] */)->rot;

                    s.vx = p->vx;
                    s.vy = p->vy;
                    s.vz = p->vz;
                }
                s1.vx = 0;
                s1.vy = gFieldMap.objects[i].lookAngle;
                s1.vz = 0;
                RotMatrix_gte(&s1, &m);
            }
        } else {
            svectorClear(&s);
            s1.vx = gFieldMap.objects[i].rot.vx;
            s1.vy = gFieldMap.objects[i].lookAngle;
            s1.vz = gFieldMap.objects[i].rot.vz;
            RotMatrix_gte(&s1, &m);
        }
        gFieldMap.objects[i].m = m;
        v.vx = gFieldMap.objects[i].x.w >> 4;
        v.vy = (gFieldMap.objects[i].y.w >> 4) + (gFieldMap.objects[i].dy << 12);
        v.vz = gFieldMap.objects[i].z.w >> 4;
        actorSetPos(gFieldMap.objects[i].actor, &v);
        actorSetRot(gFieldMap.objects[i].actor, &s);
        gFieldMap.objects[i].actor->scale.vx = gFieldMap.objects[i].scale.vx;
        gFieldMap.objects[i].actor->scale.vy = gFieldMap.objects[i].scale.vy;
        gFieldMap.objects[i].actor->scale.vz = gFieldMap.objects[i].scale.vz;
        if (gFieldMap.objects[i].state.bit.split) {
            switch (gFieldMap.objects[i].surfaceAxis) {
            case 4:
                v.vx = (gFieldMap.objects[i].surface - gFieldMap.objects[i].x.h.hi) << 12;
                break;
            case 16:
                v.vz = (gFieldMap.objects[i].surface - gFieldMap.objects[i].z.h.hi) << 12;
                break;
            case 8:
                v.vy = (gFieldMap.objects[i].surface - gFieldMap.objects[i].y.h.hi) << 12;
                break;
            }
            actorSetPos(gFieldMap.objects[i].actor2, &v);
            actorSetRot(gFieldMap.objects[i].actor2, &s);
            gFieldMap.objects[i].actor2->scale.vx = gFieldMap.objects[i].scale.vx;
            gFieldMap.objects[i].actor2->scale.vy = gFieldMap.objects[i].scale.vy;
            gFieldMap.objects[i].actor2->scale.vz = gFieldMap.objects[i].scale.vz;
        }
    }
}
