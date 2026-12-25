#include "field.h"
#include "ov_field/field_parts.h"

/* Objects: where they stand, their bones, what they hold. */

/* One bit of a word, read as a bitfield: `== 1` is other code than with a shift. */
#define BIT_OF(x, n) (((struct { u32 lo : n, bit : 1; } *)&(x))->bit)

/* Try to move an object. A wall makes it slide along; on a slope the way over the ground stays as long as on a plane. -1: it cannot move. */
s32 objectTryMove(FieldObject *self, s32 angle, s32 object) {
    VECTOR moveBy, w;
    SVECTOR goal;
    VECTOR v, n;
    s16 res = angle;
    VECTOR *wall = &w;
    s32 r, k, pushed;
    s32 ang = (s16)angle;
    SVECTOR *vertices;
    Triangle *t;

    k = ang - 0x200;
    k &= 0xFFF;
    moveBy.vx = self->move.vx + (rcos(k) << 7);
    moveBy.vz = self->move.vz - (rsin(k) << 7);
    if (floorWalk(self, (Vec3 *)&self->x, (Vec3 *)&moveBy, (SVECTOR *)&w) == -1) {
        goto hit;
    }
    k = ang + 0x200;
    k &= 0xFFF;
    moveBy.vx = self->move.vx + (rcos(k) << 7);
    moveBy.vz = self->move.vz - (rsin(k) << 7);
    if (floorWalk(self, (Vec3 *)&self->x, (Vec3 *)&moveBy, (SVECTOR *)&w) == -1) {
        goto hit;
    }
    do {
        k = angle & 0xFFF;
    } while (0);
    moveBy.vx = self->move.vx + (rcos(k) << 7);
    moveBy.vz = self->move.vz - (rsin(k) << 7);
    if (floorWalk(self, (Vec3 *)&self->x, (Vec3 *)&moveBy, (SVECTOR *)&w) == -1) {
    hit:
        moveBy.vx = self->move.vx;
        moveBy.vy = self->move.vy;
        moveBy.vz = self->move.vz;
        res = wallSlide(ang, (SVECTOR *)wall, &moveBy);
    } else {
        moveBy.vx = self->move.vx;
        moveBy.vy = self->move.vy;
        moveBy.vz = self->move.vz;
    }
    if (moveBy.vx == 0 && moveBy.vy == 0 && moveBy.vz == 0) {
        return -1;
    }
    r = floorWalk(self, (Vec3 *)&self->x, (Vec3 *)&moveBy, (SVECTOR *)&w);
    if (r == -1) {
        return -1;
    }
    goal.vx = (self->x.w + moveBy.vx) >> 16;
    goal.vy = 0;
    goal.vz = (self->z.w + moveBy.vz) >> 16;
    t = gFieldMap.triangles;
    vertices = gFieldMap.vertices;
    planeHeight(&vertices[t[r].v[0]], &vertices[t[r].v[1]], &vertices[t[r].v[2]], &goal, &self->normal);
    v.vx = -moveBy.vx / 256;
    v.vy = ((goal.vy << 16) - self->y.w) / 256;
    v.vz = -moveBy.vz / 256;
    VectorNormal(&v, &n);
    pushed = length2(moveBy.vx / 4096, moveBy.vz / 4096);
    moveBy.vx = -(pushed * n.vx);
    moveBy.vy = pushed * n.vy;
    moveBy.vz = -(pushed * n.vz);
    r = floorWalk(self, (Vec3 *)&self->x, (Vec3 *)&moveBy, (SVECTOR *)&w);
    if (r == -1) {
        return -1;
    }
    goal.vx = (self->x.w + moveBy.vx) >> 16;
    goal.vy = 0;
    goal.vz = (self->z.w + moveBy.vz) >> 16;
    planeHeight(&vertices[t[r].v[0]], &vertices[t[r].v[1]], &vertices[t[r].v[2]], &goal, &self->normal);
    self->move.vx = moveBy.vx;
    self->move.vz = moveBy.vz;
    self->move.vy = (goal.vy << 16) - self->y.w;
    self->nextTriangle = r;
    if (!((s32)self->ground & 0x800) && !self->state.bit.toTrail) {
        do {
            self->angle = res;
        } while (0);
    }
    return 0;
}

/* Start a particle on the ground: a ripple or dust. */
void groundParticleMake(s32 x, s32 y, s32 z, s32 angle, Resource *kind) {
    if (gDevView == 0) {
        Particle *particle = particleMakeAll(resourceData(kind));

        if (particle != 0) {
            particle->x = x << 16;
            particle->y = y << 16;
            particle->z = z << 16;
            particle->rotZ = -angle;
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
void objectReset(s32 object, s32 keep) {
    Vec3 v;
    s32 j;

    shadowMake(&gFieldMap.floors[object].shadow);
    gFieldMap.objects[object].flags = 0x4000;
    if (!keep) {
        gFieldMap.objects[object].ground = 0;
        triangleCenter(0, (s32 *)&v);
        gFieldMap.objects[object].x.w = v.vx;
        gFieldMap.objects[object].y.w = v.vy;
        gFieldMap.objects[object].z.w = v.vz;
        vectorClear(&gFieldMap.objects[object].move);
        svectorClear(&gFieldMap.objects[object].rot);
        gFieldMap.objects[object].normal.vx = 0x1000;
        gFieldMap.objects[object].normal.vy = 0x1000;
        gFieldMap.objects[object].normal.vz = 0x1000;
        gFieldMap.objects[object].angle = 0;
        gFieldMap.objects[object].lookAngle = 0;
        gFieldMap.objects[object].walkAngle = 0x8000;
    }
    matrixUnit(&gFieldMap.objects[object].m);
    matrixUnit(&gFieldMap.floors[object].lean);
    gFieldMap.objects[object].scale.vx = 0x200;
    gFieldMap.objects[object].scale.vy = 0x200;
    gFieldMap.objects[object].scale.vz = 0x200;
    svectorClear(&gFieldMap.objects[object].handPos);
    svectorClear(&gFieldMap.objects[object].handRot);
    gFieldMap.objects[object].stepSounds[0] = gFieldMap.objects[object].stepSounds[1] = 0xFF;
    gFieldMap.objects[object].waitMotion = 4;
    gFieldMap.objects[object].headEase = 0xE00;
    gFieldMap.objects[object].speed = 0x50;
    gFieldMap.objects[object].turnMotionA = 6;
    gFieldMap.objects[object].turnMotionB = 7;
    gFieldMap.objects[object].walkMotion = 3;
    gFieldMap.objects[object].runMotion = 2;
    gFieldMap.objects[object].idleMotion = 4;
    gFieldMap.objects[object].standMotion = 1;
    gFieldMap.objects[object].motion = -1;
    gFieldMap.objects[object].fallMotion = 0;
    gFieldMap.objects[object].climbMotionA = 5;
    gFieldMap.objects[object].climbMotionB = 3;
    gFieldMap.objects[object].pausedMotion = -1;
    gFieldMap.objects[object].state.bit.leanNow = gFieldMap.objects[object].state.bit.noDust = 1;
    gFieldMap.objects[object].state2.bit.blendHow = gFieldMap.objects[object].ripples = gFieldMap.objects[object].wait = gFieldMap.objects[object].unused248 = gFieldMap.objects[object].unused24A = gFieldMap.objects[object].dy = gFieldMap.objects[object].surface = gFieldMap.objects[object].lastTime = gFieldMap.objects[object].surfaceAxis = gFieldMap.objects[object].depth = gFieldMap.objects[object].pc = gFieldMap.objects[object].slot = 0;
    gFieldMap.objects[object].state.bit.ownLight = gFieldMap.objects[object].state.bit.drawKind5 = gFieldMap.objects[object].state.bit.drawKind4 = gFieldMap.objects[object].state.bit.hasSteps = gFieldMap.objects[object].state.bit.holdsLeader = gFieldMap.objects[object].state.bit.running = gFieldMap.objects[object].state.bit.strolls = gFieldMap.objects[object].state.bit.upright = gFieldMap.objects[object].state2.bit.hidden = gFieldMap.objects[object].state2.bit.actorFlag8 = gFieldMap.objects[object].state2.bit.everyFrame = gFieldMap.objects[object].state2.bit.newMotion = gFieldMap.objects[object].state.bit.usesKeyItem = gFieldMap.objects[object].state.bit.actor2Hidden = gFieldMap.objects[object].state.bit.split = gFieldMap.objects[object].state.bit.ownModel2 = gFieldMap.objects[object].state.bit.noRipples = gFieldMap.objects[object].state.bit.leans = gFieldMap.objects[object].state.bit.alwaysDrawn = gFieldMap.objects[object].state.bit.backwards = gFieldMap.objects[object].state.bit.hasMotionFile = gFieldMap.objects[object].state.bit.unusedBit20 = gFieldMap.objects[object].state.bit.turns = gFieldMap.objects[object].state.bit.turnStart = gFieldMap.objects[object].state.bit.turning = gFieldMap.objects[object].state.bit.takesKeyItem = gFieldMap.objects[object].ncalls = gFieldMap.objects[object].unused26D = 0;
    gFieldMap.objects[object].model = 0;
    gFieldMap.objects[object].state.bit.strollSide = rand();
    gFieldMap.objects[object].state.bit.steers = gFieldMap.objects[object].state.bit.toTrail = gFieldMap.objects[object].state.bit.onTrail = 0;
    gFieldMap.objects[object].state.bit.groundInAir = 0;
    gFieldMap.objects[object].state.bit.pushable = 0;
    gFieldMap.objects[object].lastMotion = -1;
    gFieldMap.objects[object].height = 0x12C;
    gFieldMap.objects[object].radius = gFieldMap.objects[object].width = gFieldMap.objects[object].length = 0x26;
    gFieldMap.objects[object].bumped = 0;
    gFieldMap.objects[object].idleWait = (rand() & 0xFF) + 0xFF;
    gFieldMap.objects[object].idleLeft = (rand() & 0xFF) + 0xFF;
    gFieldMap.objects[object].motionSpeed = 0x1000;
    gFieldMap.objects[object].oldTurnSpeed = gFieldMap.objects[object].turnSpeed = gFieldMap.objects[object].steer = 0x80;
    gFieldMap.objects[object].r = gFieldMap.objects[object].g = gFieldMap.objects[object].b = 0x80;
    gFieldMap.objects[object].color[0] = gFieldMap.objects[object].color[1] = gFieldMap.objects[object].color[2] = gFieldMap.objects[object].light[0] = gFieldMap.objects[object].light[1] = gFieldMap.objects[object].light[2] = 0x80;
    gFieldMap.objects[object].shadowColor = 0x40;
    gFieldMap.objects[object].character = gFieldMap.objects[object].speaker = -1;
    for (j = 0; j < 8; j++) {
        gFieldMap.objects[object].scripts[j].wait = gFieldMap.objects[object].scripts[j].callState = gFieldMap.objects[object].scripts[j].awaited = gFieldMap.objects[object].scripts[j].keepAngle = 0;
        gFieldMap.objects[object].scripts[j].priority = 0xF;
        gFieldMap.objects[object].scripts[j].left = -1;
        gFieldMap.objects[object].scripts[j].pc = 0xFFFF;
        gFieldMap.objects[object].scripts[j].entry = 0xFF;
        gFieldMap.objects[object].scripts[j].calledSlot = 0;
    }
    gFieldMap.objects[object].actor = 0;
    gFieldMap.objects[object].actor2 = 0;
    gFieldMap.objects[object].windowX = gFieldMap.objects[object].windowY = gFieldMap.objects[object].windowColumns = gFieldMap.objects[object].windowRows = gFieldMap.objects[object].windowFlags = gFieldMap.objects[object].holder = 0;
    gFieldMap.objects[object].strollTime = (rand() & 0x1F) + 0x20;
    objectBoxCorners(object, gFieldMap.objects[object].width, gFieldMap.objects[object].length, gFieldMap.objects[object].lookAngle);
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
    MATRIX matrix;
    s32 flg, i, x, z;

    v[0].vx = 0;
    v[0].vy = angle + 0x400;
    v[0].vz = 0;
    RotMatrix_gte(&v[0], &matrix);
    matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
    SetRotMatrix(&matrix);
    SetTransMatrix(&matrix);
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
    s32 turnLeft;
    s32 t = (from - to) & 0xFFF;

    if (t < 0x800) {
        turnLeft = t;
    } else {
        turnLeft = (to - from) & 0xFFF;
    }
    *speed = turnLeft / frames;
    if (turnLeft < 0x140) {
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
    VECTOR axisX, axisZ, up, cross;
    MATRIX matrix, product;
    s32 otz, z, i;
    FieldObject *object, *object2;
    ObjectFloor *floor;

    up.vx = 0;
    up.vy = 0;
    up.vz = 0x1000;
    for (i = 0; i < gFieldMap.nobjects; i++) {
        object = OBJECT_AT(i);
        if (!(object->flags & 0x10C420)) {
            object2 = &gFieldMap.objects[i];
            floor = &gFieldMap.floors[i];
            if (!(object->ground & 0x6E000)) {
                object->shadowColor = numberStep(object->shadowColor, (object->r + object->g + object->b) / 6, 4);
            } else {
                object->shadowColor = numberStep(object->shadowColor, 0, 4);
            }
            gFieldMap.floors[i].shadow.poly[gBufferIndex].r0 = gFieldMap.floors[i].shadow.poly[gBufferIndex].g0 = gFieldMap.floors[i].shadow.poly[gBufferIndex].b0 = object2->shadowColor;
            gte_ldopv1(&up);
            gte_ldopv2(&object2->normal);
            gte_op12();
            gte_stlvnl(&cross);
            VectorNormal(&cross, &axisZ);
            gte_ldopv1(&axisZ);
            gte_ldopv2(&object2->normal);
            gte_op12();
            gte_stlvnl(&cross);
            VectorNormal(&cross, &axisX);
            matrix.m[0][0] = axisZ.vx;
            matrix.m[0][1] = axisZ.vy;
            matrix.m[0][2] = axisZ.vz;
            matrix.m[1][0] = object2->normal.vx;
            matrix.m[1][1] = object2->normal.vy;
            matrix.m[1][2] = object2->normal.vz;
            matrix.m[2][0] = axisX.vx;
            matrix.m[2][1] = axisX.vy;
            matrix.m[2][2] = axisX.vz;
            matrix.t[0] = object2->x.h.hi;
            matrix.t[1] = object2->shadowY;
            matrix.t[2] = object2->z.h.hi;
            gte_SetRotMatrix(&gFieldCamera);
            gte_ldclmv(&matrix.m[0][0]);
            gte_rtir();
            gte_stclmv(&product.m[0][0]);
            gte_ldclmv(&matrix.m[0][1]);
            gte_rtir();
            gte_stclmv(&product.m[0][1]);
            gte_ldclmv(&matrix.m[0][2]);
            gte_rtir();
            gte_stclmv(&product.m[0][2]);
            gte_SetTransMatrix(&gFieldCamera);
            gte_ldlv0(&matrix.t[0]);
            gte_rt();
            gte_stlvnl(&product.t[0]);
            ScaleMatrix(&product, &gFieldMap.objects[i].scale);
            gte_SetRotMatrix(&product);
            gte_SetTransMatrix(&product);
            gte_ldv3(&floor->shadow.v[0], &floor->shadow.v[1], &floor->shadow.v[2]);
            gte_rtpt();
            gte_ldv0(&floor->shadow.v[3]);
            gte_stsxy3(&floor->shadow.poly[gBufferIndex].x0, &floor->shadow.poly[gBufferIndex].x1, &floor->shadow.poly[gBufferIndex].x2);
            gte_stszotz(&otz);
            gte_rtps();
            gte_stsxy(&floor->shadow.poly[gBufferIndex].x3);
            otz >>= gDepthShift;
            if (!gDevView) {
                ((OT_TAG *)&floor->shadow.poly[gBufferIndex])->addr = ((OT_TAG *)(gFieldMap.objects[i].depth * 4 + ((u32)ot + otz * 4)))->addr;
                ((OT_TAG *)(gFieldMap.objects[i].depth * 4 + ((u32)ot + otz * 4)))->addr = (u32)&floor->shadow.poly[gBufferIndex];
            }
        } else {
            object->shadowColor = 0;
        }
    }
}

/* For the developers: the frame around an object. */
void dbgObjectFrame(s16 x0, s16 x1, s32 y0, s32 y1) {
    TilePair *r;
    s32 left = x0 + gLayerScroll[0];
    s32 right = x1 + gLayerScroll[0];
    s32 top = (y0 >> 16) + gLayerScroll[1];
    s32 bottom = (y1 >> 16) + gLayerScroll[1];
    s32 w;

    if (left < right) {
        r = &gDevFrameTiles;
        w = right - left;
        r->p[0].x0 = left;
        r->p[0].w = w;
        r->p[1].x0 = left;
    } else {
        r = &gDevFrameTiles;
        w = left - right;
        r->p[0].x0 = right;
        r->p[0].w = w;
        r->p[1].x0 = right;
    }
    r->p[1].w = w;
    if (top < bottom) {
        r = &gDevFrameTiles;
        w = bottom - top;
        r->p[0].y0 = top;
        r->p[0].h = w;
        r->p[1].y0 = top;
        r->p[1].h = w;
    } else {
        r = &gDevFrameTiles;
        w = top - bottom;
        r->p[0].y0 = bottom;
        r->p[0].h = w;
        r->p[1].y0 = bottom;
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
    MATRIX whole, matrix;
    SVECTOR v[4];
    SVECTOR angle;
    DVECTOR xy[4];
    s32 i, left, right;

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
            matrix.t[0] = gFieldMap.objects[i].x.h.hi;
            matrix.t[1] = gFieldMap.objects[i].y.h.hi + gFieldMap.objects[i].dy;
            matrix.t[2] = gFieldMap.objects[i].z.h.hi;
            angle.vx = gFieldMap.objects[i].rot.vx;
            angle.vy = 0;
            angle.vz = gFieldMap.objects[i].rot.vz;
            RotMatrix_gte(&angle, &matrix);
            ScaleMatrix(&matrix, &gFieldMap.objects[i].scale);
            gte_SetRotMatrix(&gFieldCamera);
            gte_ldclmv(&matrix.m[0][0]);
            gte_rtir();
            gte_stclmv(&whole.m[0][0]);
            gte_ldclmv(&matrix.m[0][1]);
            gte_rtir();
            gte_stclmv(&whole.m[0][1]);
            gte_ldclmv(&matrix.m[0][2]);
            gte_rtir();
            gte_stclmv(&whole.m[0][2]);
            gte_SetTransMatrix(&gFieldCamera);
            gte_ldlv0(&matrix.t[0]);
            gte_rt();
            gte_stlvnl(&whole.t[0]);
            gte_SetRotMatrix(&whole);
            gte_SetTransMatrix(&whole);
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
            left = xy[0].vx;
            right = xy[1].vx;
            gFieldMap.objects[i].screenX = (left + gLayerScroll[0] + (right + gLayerScroll[0])) / 2;
            if (left + gLayerScroll[0] > 320 || right + gLayerScroll[0] < 0 || xy[2].vy + gLayerScroll[1] < 0 || xy[3].vy + gLayerScroll[1] > 224) {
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
        s32 flags = gFieldMap.objects[i].flags;

        if (!(flags & 0x3C020)) {
            if (flags & 0x800000) {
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
        s32 flags = gFieldMap.objects[i].flags;

        if (!(flags & 0x1C020)) {
            if (flags & 0x800000) {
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
    MATRIX handMatrix, product;
    VECTOR v;
    SVECTOR scale, *bonePoint;
    MATRIX *matrix;
    s32 i, scaleX, scaleY, scaleZ;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (gFieldMap.objects[i].flags & 0x1C020) {
            continue;
        }
        if (!(gFieldMap.objects[i].flags & 0x800000)) {
            continue;
        }
        RotMatrix_gte(&gFieldMap.objects[i].handRot, &handMatrix);
        actorGetPoint(gFieldMap.objects[gFieldMap.objects[i].holder].actor, gFieldMap.objects[i].bone, (s32 *)&bonePoint, &matrix);
        handMatrix.t[0] = bonePoint->vx + gFieldMap.objects[i].handPos.vx;
        handMatrix.t[1] = bonePoint->vy + gFieldMap.objects[i].handPos.vy;
        handMatrix.t[2] = bonePoint->vz + gFieldMap.objects[i].handPos.vz;
        gte_SetRotMatrix(matrix);
        gte_ldclmv(&handMatrix.m[0][0]);
        gte_rtir();
        gte_stclmv(&product.m[0][0]);
        gte_ldclmv(&handMatrix.m[0][1]);
        gte_rtir();
        gte_stclmv(&product.m[0][1]);
        gte_ldclmv(&handMatrix.m[0][2]);
        gte_rtir();
        gte_stclmv(&product.m[0][2]);
        gte_SetTransMatrix(matrix);
        gte_ldlv0(&handMatrix.t[0]);
        gte_rt();
        gte_stlvnl(&product.t[0]);
        gFieldMap.objects[i].m = product;
        v.vx = product.t[0] << 12;
        v.vy = product.t[1] << 12;
        v.vz = product.t[2] << 12;
        svectorClear(&scale);
        actorSetPos(gFieldMap.objects[i].actor, &v);
        actorSetRot(gFieldMap.objects[i].actor, &scale);
        scaleX = gFieldMap.objects[i].scale.vx << 3;
        scale.vx = scaleX;
        scaleY = gFieldMap.objects[i].scale.vy << 3;
        scale.vy = scaleY;
        scaleZ = gFieldMap.objects[i].scale.vz << 3;
        scale.vz = scaleZ;
        gFieldMap.objects[i].actor->scale.vx = scale.vx;
        gFieldMap.objects[i].actor->scale.vy = scale.vy;
        gFieldMap.objects[i].actor->scale.vz = scale.vz;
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
            actorSetRot(gFieldMap.objects[i].actor2, &scale);
            gFieldMap.objects[i].actor2->scale.vx = gFieldMap.objects[i].scale.vx;
            gFieldMap.objects[i].actor2->scale.vy = gFieldMap.objects[i].scale.vy;
            gFieldMap.objects[i].actor2->scale.vz = gFieldMap.objects[i].scale.vz;
        }
    }
}

/* Place all objects. Some lean with the floor, slowly. */
void objectsPlace(void) {
    MATRIX turnMatrix, matrix, leanMatrix;
    VECTOR v;
    SVECTOR rot, angle;
    VECTOR up, axisX, cross;
    VECTOR vec[3];
    VECTOR cr2, unit;
    MATRIX groundMatrix;
    s32 i, j, k, r, best, idx;
    FieldObject *object;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        object = OBJECT_AT(i);
        if (object->flags & 0x81C020) {
            continue;
        }
        leanMatrix.t[0] = leanMatrix.t[1] = leanMatrix.t[2] = 0;
        matrix.t[0] = matrix.t[1] = matrix.t[2] = 0;
        turnMatrix.t[0] = turnMatrix.t[1] = turnMatrix.t[2] = 0;
        if (!object->state.bit.upright) {
            if (object->state.bit.leans == 1 || BIT_OF(gFieldBits, 7) == 1) {
                up.vx = 0;
                up.vy = 0;
                up.vz = 0x1000;
                gte_ldopv1(&up);
                gte_ldopv2(&object->normal);
                gte_op12();
                gte_stlvnl(&cross);
                VectorNormal(&cross, &axisX);
                gte_ldopv1(&axisX);
                gte_ldopv2(&object->normal);
                gte_op12();
                gte_stlvnl(&cross);
                VectorNormal(&cross, &up);
                leanMatrix.m[0][0] = axisX.vx;
                leanMatrix.m[0][1] = axisX.vy;
                leanMatrix.m[0][2] = axisX.vz;
                leanMatrix.m[1][0] = object->normal.vx;
                leanMatrix.m[1][1] = object->normal.vy;
                leanMatrix.m[1][2] = object->normal.vz;
                leanMatrix.m[2][0] = up.vx;
                leanMatrix.m[2][1] = up.vy;
                leanMatrix.m[2][2] = up.vz;
                MatrixNormal(&leanMatrix, &matrix);
                if (gFirstFrames == 0 && !gFieldMap.objects[i].state.bit.leanNow) {
                    for (j = 0; j < 3; j++) {
                        for (k = 0; k < 3; k++) {
                            matrix.m[j][k] = numberStep(gFieldMap.floors[i].lean.m[j][k], matrix.m[j][k], 0xAA);
                        }
                    }
                }
                {
                    FieldObject *object2 = OBJECT_AT(i);

                    object2->state.bit.leanNow = 0;
                    gFieldMap.floors[i].lean = matrix;
                    for (j = 0; j < 3; j++) {
                        vec[j].vx = matrix.m[j][0];
                        vec[j].vy = matrix.m[j][1];
                        vec[j].vz = matrix.m[j][2];
                    }
                }
                best = -1;
                idx = -1;
                OuterProduct12(&vec[0], &vec[1], &cr2);
                r = VectorNormal(&cr2, &unit);
                if (r > best) {
                    best = r;
                    idx = 2;
                }
                OuterProduct12(&vec[1], &vec[2], &cr2);
                r = VectorNormal(&cr2, &unit);
                if (r > best) {
                    best = r;
                    idx = 0;
                }
                OuterProduct12(&vec[0], &vec[2], &cr2);
                if (VectorNormal(&cr2, &unit) > best) {
                    idx = 1;
                }
                switch (idx) {
                case 0:
                    groundMatrix.m[1][0] = vec[1].vx;
                    groundMatrix.m[1][1] = vec[1].vy;
                    groundMatrix.m[1][2] = vec[1].vz;
                    groundMatrix.m[2][0] = vec[2].vx;
                    groundMatrix.m[2][1] = vec[2].vy;
                    groundMatrix.m[2][2] = vec[2].vz;
                    MatrixNormal_1(&groundMatrix, &matrix);
                    break;
                case 1:
                    groundMatrix.m[0][0] = vec[0].vx;
                    groundMatrix.m[0][1] = vec[0].vy;
                    groundMatrix.m[0][2] = vec[0].vz;
                    groundMatrix.m[2][0] = vec[2].vx;
                    groundMatrix.m[2][1] = vec[2].vy;
                    groundMatrix.m[2][2] = vec[2].vz;
                    MatrixNormal_2(&groundMatrix, &matrix);
                    break;
                case 2:
                    groundMatrix.m[0][0] = vec[0].vx;
                    groundMatrix.m[0][1] = vec[0].vy;
                    groundMatrix.m[0][2] = vec[0].vz;
                    groundMatrix.m[1][0] = vec[1].vx;
                    groundMatrix.m[1][1] = vec[1].vy;
                    groundMatrix.m[1][2] = vec[1].vz;
                    MatrixNormal_0(&groundMatrix, &matrix);
                    break;
                }
                {
                    SVECTOR *objectRot = &OBJECT_AT(i)->rot;

                    rot.vx = objectRot->vx;
                    rot.vy = objectRot->vy;
                    rot.vz = objectRot->vz;
                }
                angle.vx = 0;
                angle.vy = gFieldMap.objects[i].lookAngle - 0x800;
                angle.vz = 0;
                RotMatrix_gte(&angle, &leanMatrix);
                MulMatrix(&matrix, &leanMatrix);
            } else {
                {
                    SVECTOR *objectRot = &(gFieldMap.objects + i)->rot;

                    rot.vx = objectRot->vx;
                    rot.vy = objectRot->vy;
                    rot.vz = objectRot->vz;
                }
                angle.vx = 0;
                angle.vy = gFieldMap.objects[i].lookAngle;
                angle.vz = 0;
                RotMatrix_gte(&angle, &matrix);
            }
        } else {
            svectorClear(&rot);
            angle.vx = gFieldMap.objects[i].rot.vx;
            angle.vy = gFieldMap.objects[i].lookAngle;
            angle.vz = gFieldMap.objects[i].rot.vz;
            RotMatrix_gte(&angle, &matrix);
        }
        gFieldMap.objects[i].m = matrix;
        v.vx = gFieldMap.objects[i].x.w >> 4;
        v.vy = (gFieldMap.objects[i].y.w >> 4) + (gFieldMap.objects[i].dy << 12);
        v.vz = gFieldMap.objects[i].z.w >> 4;
        actorSetPos(gFieldMap.objects[i].actor, &v);
        actorSetRot(gFieldMap.objects[i].actor, &rot);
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
            actorSetRot(gFieldMap.objects[i].actor2, &rot);
            gFieldMap.objects[i].actor2->scale.vx = gFieldMap.objects[i].scale.vx;
            gFieldMap.objects[i].actor2->scale.vy = gFieldMap.objects[i].scale.vy;
            gFieldMap.objects[i].actor2->scale.vz = gFieldMap.objects[i].scale.vz;
        }
    }
}
