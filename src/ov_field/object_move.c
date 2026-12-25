#include "field.h"
#include "ov_field/field_parts.h"

/* Objects: motions, steps, moving, turning, touching each other. */

/* Speed of the motions. On a ladder they stop, or run backwards, with the way up and down. */
void objectsMotionSpeed(void) {
    s32 i, v;
    s16 s;
    s32 w;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (!(gFieldMap.objects[i].flags & 0x1C020)) {
            if ((s32)gFieldMap.objects[i].ground & 0xC000) {
                if (gFieldMap.objects[i].climbY == gFieldMap.objects[i].y.h.hi) {
                    v = 0;
                } else {
                    if (gFieldMap.objects[i].y.h.hi < gFieldMap.objects[i].climbY) {
                        v = (gFrames * (gFieldMap.objects[i].motionSpeed << 6)) / 4096;
                    } else {
                        v = -(gFrames * (gFieldMap.objects[i].motionSpeed << 6)) / 4096;
                    }
                }
                w = gFieldMap.objects[i].y.h.hi;
                gFieldMap.objects[i].climbY = w;
            } else {
                if (!((gFieldMap.objects[i].state.w >> 10) & 1)) {
                    v = (gFrames * (gFieldMap.objects[i].motionSpeed << 6)) / 4096;
                } else {
                    v = -(gFrames * (gFieldMap.objects[i].motionSpeed << 6)) / 4096;
                }
            }
            s = v;
            actorSetMotionSpeed(gFieldMap.objects[i].actor, s);
            if ((gFieldMap.objects[i].state.w >> 11) & 1) {
                actorSetMotionSpeed(gFieldMap.objects[i].actor2, s);
            }
        }
    }
}

/* Number of the sound of a step: Poshul (0xC) and Starky (0x19) have steps of their own. */
s32 stepSoundNumber(s32 kind, s32 who, s32 n) {
    switch (kind) {
    case 0:
    case 1:
        if (who == 0xC) {
            return n + 0x12E;
        }
        if (who == 0x19) {
            return n + 0x1BB;
        }
        if (kind == 0) {
            return n + 0x102;
        }
        return n + 0x12A;
    case 2:
        return n + 0x12C;
    case 3:
        return n;
    case 4:
        return n + 2;
    }
    return 0;
}

/* Sound of a step, for the leader and those that are marked. The first argument of length3 is the place itself, not the distance to ear.vx: a mistake of the original. */
void stepSoundPlay(s32 step, s32 ground, s32 object) {
    s32 k, v, d, n, lo, hi;

    if (object == gField.leader || (gMapObjects[object].state.b[3] & 1)) {
        if (step & 0x30) {
            s32 t0 = (s16)gMapObjects[object].stepSounds[((step >> 4) - 1) & 1];

            if (t0 == 0xFF) {
                s32 t = gField.stepKind[ground & 3];

                if (t == 0xFF) {
                    return;
                }
                if (gMapObjects[object].character == -1) {
                    return;
                }
                k = stepSoundNumber(t, gMapObjects[object].character & 0x3F, step & 1);
            } else {
                k = t0;
            }
            v = ((gMapObjects[object].screenX * 0x6666) >> 16) + 0x40;
            if (v > 0xFF) {
                v = 0xFF;
            }
            if (v < 0) {
                v = 0;
            }
            d = length3(gMapObjects[object].x.h.hi, gField.ear.vy - gMapObjects[object].y.h.hi, gField.ear.vz - gMapObjects[object].z.h.hi);
            hi = gField.far;
            lo = gField.near;
            n = 0;
            if (hi >= d) {
                if (d < lo) {
                    n = 0x7F;
                } else {
                    s32 r = hi - lo;
                    s32 e = d - lo;

                    if (r == 0) {
                        r = 1;
                    }
                    n = (e * (0x800000 / r)) >> 16;
                    if (n >= 0x80) {
                        n = 0x7F;
                    }
                    n = 0x7F - n;
                }
            }
            n = (n * ((gFieldStepVolume << 16) / 128)) >> 16;
            fieldSoundPlay(k, 1 << ((gStepVoice & 1) + 6), v, n);
            gStepVoice++;
        }
    }
}

/* Draw all objects, with ripples or dust at their feet. */
void objectsDraw(u32 *ot) {
    VECTOR v;
    s32 i, j, k, a, b, f, m;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (gFieldMap.objects[i].flags & 0x10C020) {
            continue;
        }
        if (gFieldMap.objects[i].ground & 0x60000) {
            gFieldMap.objects[i].actor->water = gField.water[((gFieldMap.objects[i].ground & 0x60000) >> 17) - 1];
            gFieldMap.objects[i].actor->waterDepth = gField.waterDepth;
            gFieldMap.objects[i].actor->waterColor.r = gField.waterColor.r;
            gFieldMap.objects[i].actor->waterColor.g = gField.waterColor.g;
            gFieldMap.objects[i].actor->waterColor.b = gField.waterColor.b;
            f = 1;
            a = 1;
            b = 1;
            if (!gFieldMap.objects[i].state.bit.noRipples) {
                if (gFieldMap.objects[i].motion == gFieldMap.objects[i].runMotion || gFieldMap.objects[i].motion == gFieldMap.objects[i].walkMotion) {
                    m = 3;
                } else {
                    m = 15;
                }
                if (gFieldMap.objects[i].actor->water - gFieldMap.objects[i].y.h.hi < -40) {
                    if (!(gFieldMap.objects[i].ripples & m)) {
                        groundParticleMake(gFieldMap.objects[i].x.h.hi, gFieldMap.objects[i].actor->water, gFieldMap.objects[i].z.h.hi, gFieldMap.objects[i].lookAngle, gRipples);
                    }
                } else {
                    k = gFieldMap.objects[i].actor->vars[1];
                    for (j = 0; j < 4; j++) {
                        if (k & 1) {
                            actorGetPointPos(gFieldMap.objects[i].actor, gFootBones[j], &v);
                            groundParticleMake(v.vx, gFieldMap.objects[i].y.h.hi, v.vz, gFieldMap.objects[i].lookAngle, gFootRipples);
                        }
                        k >>= 1;
                    }
                }
                gFieldMap.objects[i].ripples++;
            }
            if (gFieldMap.objects[i].state.bit.split) {
                actorSetFlags(gFieldMap.objects[i].actor2, 8);
            }
        } else {
            gFieldMap.objects[i].actor->waterDepth = 0;
            gFieldMap.objects[i].actor->water = 0;
            f = 0;
            if (gFieldMap.objects[i].state.bit.split) {
                gFieldMap.objects[i].actor2->waterDepth = 0;
                gFieldMap.objects[i].actor2->water = 0;
            }
            if (!gFieldMap.objects[i].state.bit.noDust) {
                k = gFieldMap.objects[i].actor->vars[1];
                for (j = 0; j < 4; j++) {
                    if (k & 1) {
                        actorGetPointPos(gFieldMap.objects[i].actor, gFootBones[j], &v);
                        groundParticleMake(v.vx, gFieldMap.objects[i].y.h.hi, v.vz, gFieldMap.objects[i].lookAngle, gFootDust);
                    }
                    k >>= 1;
                }
            }
            if (gFieldMap.objects[i].state.bit.split) {
                actorClearFlags(gFieldMap.objects[i].actor2, 8);
                actorClearFlags(gFieldMap.objects[i].actor2, 4);
                actorClearFlags(gFieldMap.objects[i].actor2, 16);
                actorSetFlags(gFieldMap.objects[i].actor2, gFieldMap.objects[i].surfaceAxis);
                a = 0;
                b = 3;
            } else {
                b = 0;
                a = 0;
            }
            if (gFieldMap.objects[i].state.bit.drawKind4) {
                a = 4;
            }
        }
        if (gFieldMap.objects[i].state.bit.drawKind5) {
            switch (gFieldMap.objects[i].state2.bit.blendHow) {
            case 2:
                actorSetFlags(gFieldMap.objects[i].actor, 0x40);
                break;
            case 3:
                actorSetFlags(gFieldMap.objects[i].actor, 0x20);
                break;
            }
            a = 5;
        }
        if (!(gFieldMap.objects[i].ground & 0xC000)) {
            stepSoundPlay(gFieldMap.objects[i].actor->vars[1], f, i);
        }
        gFieldMap.objects[i].actor->vars[1] = 0;
        if (gFieldMap.objects[i].state2.bit.actorFlag8) {
            actorSetFlags(gFieldMap.objects[i].actor, 0x100);
        }
        if (gDevView == 1 && (gFieldMap.objects[i].state2.bit.hidden == 1 || (gHeld2 & 0x40))) {
            continue;
        }
        gte_SetRotMatrix(gActorCamera);
        gte_SetTransMatrix(gActorCamera);
        actorSetDraw(gFieldMap.objects[i].actor, (void *)gModelDrawKinds[a]);
        actorDraw(gFieldMap.objects[i].actor, ot + gFieldMap.objects[i].depth);
        if (gFieldMap.objects[i].state.bit.split && !gFieldMap.objects[i].state.bit.actor2Hidden) {
            gte_SetRotMatrix(gActorCamera);
            gte_SetTransMatrix(gActorCamera);
            actorSetDraw(gFieldMap.objects[i].actor2, (void *)gModelDrawKinds[b]);
            actorDraw(gFieldMap.objects[i].actor2, ot + gField.waterDepth + gFieldMap.objects[i].depth);
        }
    }
}

/* Motions that change into others. */
void objectsBlendMotions(void) {
    s32 i;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (!((s32)gFieldMap.objects[i].flags & 0x1C020) && gFieldMap.objects[i].actor->scripts != 0) {
            gParentMatrix = (MATRIX *)&gFieldMap.objects[i];
            if ((gFieldMap.objects[i].state.w >> 11) & 1) {
                scriptRun(gFieldMap.objects[i].actor2);
            }
            scriptRun(gFieldMap.objects[i].actor);
        }
    }
}

/* Advance the motions. */
void objectsAdvanceMotions(void) {
    s32 i;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (!((s32)gFieldMap.objects[i].flags & 0x1C020)) {
            actorUpdateMotion(gFieldMap.objects[i].actor);
            if ((gFieldMap.objects[i].state.w >> 11) & 1) {
                actorUpdateMotion(gFieldMap.objects[i].actor2);
            }
        }
    }
}

/* To save time only every other object gets new motions in a frame, if it neither walks nor runs. Now and then those that stand do their waiting motion. */
void objectsUpdateMotions(void) {
    s32 i, odd;

    odd = gObjectFrames & 1;
    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (gFieldMap.objects[i].flags & 0xC020) {
            continue;
        }
        if ((i & 1) == odd || gFieldMap.objects[i].motion == gFieldMap.objects[i].walkMotion || gFieldMap.objects[i].motion == gFieldMap.objects[i].runMotion || gFieldMap.objects[i].actor->blendTime != 0) {
            gFieldMap.objects[i].flags &= ~0x20000;
        } else {
            gFieldMap.objects[i].flags |= 0x20000;
        }
        if (gFieldMap.objects[i].motion == gFieldMap.objects[i].pausedMotion) {
            gFieldMap.objects[i].actor->loop = 0;
            if (gFieldMap.objects[i].lastTime != gFieldMap.objects[i].actor->time) {
                gFieldMap.objects[i].lastTime = gFieldMap.objects[i].actor->time;
            } else if (gFieldMap.objects[i].wait) {
                gFieldMap.objects[i].flags |= 0x10000;
                gFieldMap.objects[i].wait--;
                goto skip;
            } else {
                gFieldMap.objects[i].wait = (rand() & 0x3F) + 0x40;
                gFieldMap.objects[i].actor->time = 0;
                gFieldMap.objects[i].lastTime = -1;
            }
        }
        gFieldMap.objects[i].flags &= ~0x10000;
    skip:
        if ((gFieldMap.objects[i].state2.w >> 9) & 1) {
            gFieldMap.objects[i].flags &= ~0x20000;
        }
    }
}

/* Per frame: move and draw all objects. */
void objectsFrame(u32 *a) {
    gActorCamera = &gFieldCamera;
    objectsCheckVisible();
    objectsUpdateMotions();
    objectsPlace();
    objectsMotionSpeed();
    objectsBlendMotions();
    objectsAdvanceMotions();
    objectsBones();
    objectsWorldBones();
    objectsPutInHands();
    objectsHeldBones();
    objectsHeldWorldBones();
    allocVertexBuffer(0x800, 0);
    objectsDraw(a);
    freeVertexBuffer();
    gObjectFrames++;
}

/* -1: the object would be inside a box. */
s32 objectHitsBox(s32 a) {
    s32 t, i, xy, x, z;

    x = (gFieldMap.objects[a].x.w + gFieldMap.objects[a].move.vx) >> 16;
    z = (gFieldMap.objects[a].z.w + gFieldMap.objects[a].move.vz) >> 16;
    xy = (z << 16) + x;
    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (!(gFieldMap.objects[i].flags & 0x400050) && i != a && (gFieldMap.objects[i].flags & 0x200)) {
            gte_ldsxy3(gFieldMap.objects[i].corners[0], gFieldMap.objects[i].corners[1], xy);
            gte_nclip();
            gte_stopz(&t);
            gte_ldsxy0(gFieldMap.objects[i].corners[1]);
            gte_ldsxy1(gFieldMap.objects[i].corners[2]);
            gte_nclip();
            if (t > 0) {
                continue;
            }
            gte_stopz(&t);
            gte_ldsxy0(gFieldMap.objects[i].corners[2]);
            gte_ldsxy1(gFieldMap.objects[i].corners[3]);
            gte_nclip();
            if (t > 0) {
                continue;
            }
            gte_stopz(&t);
            gte_ldsxy0(gFieldMap.objects[i].corners[3]);
            gte_ldsxy1(gFieldMap.objects[i].corners[0]);
            gte_nclip();
            if (t > 0) {
                continue;
            }
            gte_stopz(&t);
            if (t <= 0) {
                return -1;
            }
        }
    }
    return 0;
}

/* Per frame: move everything. Running is 2.5 times as fast as walking. Whoever stands in the way of the leader is an obstacle; some are pushed, some let the leader through after 64 frames. */
void objectsMove(void) {
    VECTOR d, d2;
    VECTOR unused[2]; /* FAKE: unused stack slot */
    VECTOR v;
    s32 op, i, p, x, z, y, y2, xz, n, a0, a1, b, ang, s0;
    u32 fl;

    gTouchedBox2 = -1;
    gTouchedBox1 = -1;
    gTouched1 = -1;
    gTouched3 = -1;
    gTouched2 = -1;
    p = gField.leader;
    n = gFieldMap.nobjects;
    for (i = 0; i < n; i++) {
        gFieldMap.objects[i].nextTriangle = gFieldMap.objects[i].triangle;
        if (gFieldMap.objects[i].flags & 0x50) {
            continue;
        }
        a0 = gFieldMap.objects[i].ground;
        ang = gFieldMap.objects[i].walkAngle;
        if ((a0 & 0x800) && !gFieldMap.objects[i].state.bit.toTrail && !(i == p && gField.bits.bit.leaderHeld == 1) && (!(gFieldMap.objects[i].flags & 0x40) || gFieldMap.objects[i].state.bit.groundInAir)) {
            a1 = a0 & 0x700;
            a1 <<= 1;
            b = a1 & 0xFFF;
            s0 = gField.carrySpeed * 12;
            gFieldMap.objects[i].move.vx += rcos(b) * s0;
            gFieldMap.objects[i].move.vz -= rsin(b) * s0;
            ang = a1;
            if (!(gFieldMap.objects[i].walkAngle & 0x8000)) {
                if (!gFieldMap.objects[i].state.bit.running) {
                    s0 = gFieldMap.objects[i].speed;
                } else {
                    s0 = gFieldMap.objects[i].speed * 2 + (gFieldMap.objects[i].speed >> 1);
                }
                gFieldMap.objects[i].move.vx += rcos(gFieldMap.objects[i].walkAngle & 0xFFF) * s0;
                gFieldMap.objects[i].move.vz -= rsin(gFieldMap.objects[i].walkAngle & 0xFFF) * s0;
                gFieldMap.objects[i].angle = gFieldMap.objects[i].walkAngle;
            }
        } else if (!(ang & 0x8000)) {
            a0 = ang & 0xFFF;
            if (!gFieldMap.objects[i].state.bit.running) {
                s0 = gFieldMap.objects[i].speed;
            } else {
                s0 = gFieldMap.objects[i].speed * 2 + (gFieldMap.objects[i].speed >> 1);
            }
            gFieldMap.objects[i].move.vx += rcos(a0) * s0;
            gFieldMap.objects[i].move.vz -= rsin(a0) * s0;
            gFieldMap.objects[i].angle = ang;
        } else {
            ang = gFieldMap.objects[i].angle;
        }
        if (gFieldMap.objects[i].ground & 0x1000) {
            gFieldMap.objects[i].move.vx >>= 1;
            gFieldMap.objects[i].move.vz >>= 1;
        }
        if (i == p) {
            VECTOR *q = &((FieldObject *)(i * sizeof(FieldObject) + (u32)gFieldMap.objects) /* FAKE: &gFieldMap.objects[i] */)->move;

            v.vx = q->vx;
            v.vy = q->vy;
            v.vz = q->vz;
        }
        if (gFieldMap.objects[i].move.vx != 0 || gFieldMap.objects[i].move.vy != 0 || gFieldMap.objects[i].move.vz != 0) {
            if (objectTryMove(&gFieldMap.objects[i], ang, i)) {
                vectorClear(&gFieldMap.objects[i].move);
            } else {
                gFieldMap.objects[i].state.bit.moved = 1;
            }
        }
        gFieldMap.objects[i].walkAngle |= 0x8000;
    }
    s0 = 0;
    y = (gFieldMap.objects[p].y.w + gFieldMap.objects[p].move.vy) >> 16;
    y2 = (y - gFieldMap.objects[p].height) << 16;
    x = (gFieldMap.objects[p].x.w + gFieldMap.objects[p].move.vx) >> 16;
    z = (gFieldMap.objects[p].z.w + gFieldMap.objects[p].move.vz) >> 16;
    xz = (z << 16) + x;
    for (i = 0; i < n; i++) {
        if (i == p) {
            continue;
        }
        fl = gFieldMap.objects[i].flags;
        if (fl & 0x10) {
            goto move;
        }
        if (!(fl & 0x100)) {
            goto move;
        }
        if (gFieldMap.objects[i].y.w >= y2 && (gFieldMap.objects[i].y.w >> 16) - gFieldMap.objects[i].height <= y) {
            if (!(fl & 0x200)) {
                d.vx = ((gFieldMap.objects[i].x.w + gFieldMap.objects[i].move.vx) >> 16) - x;
                d.vz = ((gFieldMap.objects[i].z.w + gFieldMap.objects[i].move.vz) >> 16) - z;
                d.vy = gFieldMap.objects[i].radius + gFieldMap.objects[gField.leader].radius;
                gte_ldlvl(&d);
                gte_sqr0();
                gte_stlvnl(&d2);
                if (d2.vx + d2.vz < d2.vy) {
                    if (!gFieldMap.objects[i].state.bit.pushable || gFieldMap.objects[i].bumped < 0x40) {
                        s0++;
                    }
                    gTouched3 = i;
                    goto hit;
                }
            } else {
                if (((gFieldMap.objects[i].lookAngle + 0x400) & 0xFFF) != (gFieldMap.objects[i].angle & 0xFFF) || gFieldMap.objects[i].state.bit.moved) {
                    objectBoxCorners(i, gFieldMap.objects[i].width, gFieldMap.objects[i].length, gFieldMap.objects[i].lookAngle);
                }
                gte_ldsxy3(gFieldMap.objects[i].corners[0], gFieldMap.objects[i].corners[1], xz);
                gte_nclip();
                gte_stopz(&op);
                gte_ldsxy0(gFieldMap.objects[i].corners[1]);
                gte_ldsxy1(gFieldMap.objects[i].corners[2]);
                gte_nclip();
                if (op > 0) {
                    goto move;
                }
                gte_stopz(&op);
                gte_ldsxy0(gFieldMap.objects[i].corners[2]);
                gte_ldsxy1(gFieldMap.objects[i].corners[3]);
                gte_nclip();
                if (op > 0) {
                    goto move;
                }
                gte_stopz(&op);
                gte_ldsxy0(gFieldMap.objects[i].corners[3]);
                gte_ldsxy1(gFieldMap.objects[i].corners[0]);
                gte_nclip();
                if (op > 0) {
                    goto move;
                }
                gte_stopz(&op);
                if (op > 0) {
                    goto move;
                }
                gTouchedBox1 = i;
                if (!gFieldMap.objects[i].state.bit.pushable || gFieldMap.objects[i].bumped < 0x40) {
                    s0++;
                }
                goto hit;
            }
        }
    move:
        gFieldMap.objects[i].bumped = 0;
        gFieldMap.objects[i].triangle = gFieldMap.objects[i].nextTriangle;
        gFieldMap.objects[i].x.w += gFieldMap.objects[i].move.vx;
        gFieldMap.objects[i].z.w += gFieldMap.objects[i].move.vz;
        gFieldMap.objects[i].y.w += gFieldMap.objects[i].move.vy;
        if ((fl & 0xC0) != 0x40) {
            gFieldMap.objects[i].ground = gFieldMap.grounds[gFieldMap.triangles[gFieldMap.objects[i].triangle].ground];
        } else if (gFieldMap.objects[i].state.bit.groundInAir) {
            gFieldMap.objects[i].ground = gFieldMap.grounds[gFieldMap.triangles[gFieldMap.objects[i].triangle].ground];
        } else {
            gFieldMap.objects[i].ground = 0;
        }
        vectorClear(&gFieldMap.objects[i].move);
        continue;
    hit:
        gFieldMap.objects[i].bumped++;
        gFieldMap.objects[i].flags |= 0x80000;
        if (gFieldMap.objects[i].flags & 0x2000) {
            gFieldMap.objects[i].move.vx = v.vx;
            gFieldMap.objects[i].move.vy = v.vy;
            gFieldMap.objects[i].move.vz = v.vz;
            if (objectHitsBox(i)) {
                vectorClear(&gFieldMap.objects[i].move);
            }
        } else {
            vectorClear(&gFieldMap.objects[i].move);
        }
    }
    if (s0 == 0) {
        gFieldMap.objects[p].triangle = gFieldMap.objects[p].nextTriangle;
        gFieldMap.objects[p].x.w += gFieldMap.objects[p].move.vx;
        gFieldMap.objects[p].z.w += gFieldMap.objects[p].move.vz;
        gFieldMap.objects[p].y.w += gFieldMap.objects[p].move.vy;
        gFieldMap.objects[p].ground = gFieldMap.grounds[gFieldMap.triangles[gFieldMap.objects[p].nextTriangle].ground];
    }
    vectorClear(&gFieldMap.objects[p].move);
}

/* Per frame: turn every character towards its goal and pick its animation. */
void objectsTurn(void) {
    s32 i, r, turned, dir;

    for (i = 0; i < gFieldMap.nobjects; i++) {
        turned = 0;
        if (!(gFieldMap.objects[i].flags & 0x10)) {
            if (gFieldMap.objects[i].ground & 0xC000) {
                gFieldMap.objects[i].angle = ratan2(-gFieldMap.objects[i].normal.vz, gFieldMap.objects[i].normal.vx);
            }
            if ((gFieldMap.objects[i].flags & 0x200) && (((gFieldMap.objects[i].lookAngle + 0x400) & 0xFFF) != (gFieldMap.objects[i].angle & 0xFFF) || gFieldMap.objects[i].state.bit.moved)) {
                turned = 1;
            }
            if (!(gFieldMap.objects[i].flags & 0x4000)) {
                gFieldMap.objects[i].state2.bit.newMotion |= gFieldMap.objects[i].actor->vars[0];
                if (gFieldMap.objects[i].state.bit.turns == 1) {
                    if (gFieldMap.objects[i].state.bit.turnStart == 1) {
                        gFieldMap.objects[i].state2.bit.newMotion = 1;
                        if (!gFieldMap.objects[i].state.bit.turning) {
                            gFieldMap.objects[i].oldTurnSpeed = gFieldMap.objects[i].turnSpeed;
                        }
                        r = objectTurnSpeed(gFieldMap.objects[i].lookAngle + 0x400, gFieldMap.objects[i].angle, 0x30, &gFieldMap.objects[i].turnSpeed);
                        if (gFieldMap.objects[i].turnSpeed == 0) {
                            gFieldMap.objects[i].state.bit.turnStart = 0;
                            gFieldMap.objects[i].lookAngle = gFieldMap.objects[i].angle - 0x400;
                            goto back;
                        } else {
                            if (r != -1) {
                                dir = gFieldMap.objects[i].angle - 0x400;
                                if (((gFieldMap.objects[i].lookAngle - dir) & 0xFFF) < 0x800) {
                                    gFieldMap.objects[i].motion = gFieldMap.objects[i].turnMotionB;
                                } else {
                                    gFieldMap.objects[i].motion = gFieldMap.objects[i].turnMotionA;
                                }
                                gFieldMap.objects[i].state2.bit.newMotion = 1;
                                gFieldMap.objects[i].lastMotion = -1;
                            }
                            gFieldMap.objects[i].state.bit.turnStart = 0;
                            gFieldMap.objects[i].state.bit.turning = 1;
                        }
                    } else if (gFieldMap.objects[i].state.bit.turning == 1) {
                        if (((gFieldMap.objects[i].lookAngle + 0x400) & 0xFFF) == (gFieldMap.objects[i].angle & 0xFFF)) {
                        back:
                            gFieldMap.objects[i].state.bit.turnStart = 0;
                            gFieldMap.objects[i].turnSpeed = gFieldMap.objects[i].oldTurnSpeed;
                            gFieldMap.objects[i].state.bit.turning = 0;
                        }
                    }
                } else if (gFieldMap.objects[i].state.bit.turning == 1) {
                    gFieldMap.objects[i].turnSpeed = gFieldMap.objects[i].oldTurnSpeed;
                    gFieldMap.objects[i].state.bit.turning = 0;
                    gFieldMap.objects[i].state.bit.turnStart = 0;
                }
                if (gFieldMap.objects[i].ground & 0xC000) {
                    if (gFieldMap.objects[i].ground & 0x8000) {
                        gFieldMap.objects[i].motion = gFieldMap.objects[i].climbMotionB;
                    } else {
                        gFieldMap.objects[i].motion = gFieldMap.objects[i].climbMotionA;
                    }
                    if (gFieldMap.objects[i].motion != gFieldMap.objects[i].lastMotion) {
                        gFieldMap.objects[i].state2.bit.newMotion = 1;
                    }
                }
                if (gFieldMap.objects[i].motion != gFieldMap.objects[i].lastMotion && (gFieldMap.objects[i].motion != gFieldMap.objects[i].standMotion || gFieldMap.objects[i].actor->blendTime == 0)) {
                    if (gFieldMap.objects[i].actor->scripts == 0) {
                        actorStartMotion(gFieldMap.objects[i].actor, objectMotionNumber(&gFieldMap.objects[i], gFieldMap.objects[i].motion), 0x20);
                    } else {
                        scriptStart(gFieldMap.objects[i].actor, objectMotionNumber(&gFieldMap.objects[i], gFieldMap.objects[i].motion), 0);
                    }
                    if (gFieldMap.objects[i].state.bit.split) {
                        if (gFieldMap.objects[i].actor2->scripts == 0) {
                            actorStartMotion(gFieldMap.objects[i].actor2, objectMotionNumber(&gFieldMap.objects[i], gFieldMap.objects[i].motion), 0x20);
                        } else {
                            scriptStart(gFieldMap.objects[i].actor2, objectMotionNumber(&gFieldMap.objects[i], gFieldMap.objects[i].motion), 0);
                        }
                    }
                    gFieldMap.objects[i].lastMotion = gFieldMap.objects[i].motion;
                }
            } else {
                gFieldMap.objects[i].state2.bit.newMotion = 1;
            }
            if (gFirstFrames == 0) {
                if (gFieldMap.objects[i].turnSpeed) {
                    gFieldMap.objects[i].lookAngle = turnStep(gFieldMap.objects[i].lookAngle + 0x400, gFieldMap.objects[i].angle, gFieldMap.objects[i].turnSpeed * gFrames) - 0x400;
                }
            } else if (gFieldMap.objects[i].turnSpeed) {
                gFieldMap.objects[i].lookAngle = gFieldMap.objects[i].angle - 0x400;
            }
            if (turned) {
                objectBoxCorners(i, gFieldMap.objects[i].width, gFieldMap.objects[i].length, gFieldMap.objects[i].lookAngle);
            }
        }
    }
}

/* What the leader touches or talks to: starts its script. To talk, the leader must look at it. */
void leaderTouch(s32 n) {
    VECTOR d, d2, r, r2;
    s32 op, ra, rb, y, y2, x, z, t, xz, i, j, k, st, dist, ang;

    y = gFieldMap.objects[n].y.h.hi;
    y2 = y - gFieldMap.objects[n].height;
    ra = gFieldMap.objects[n].radius + 0x10;
    rb = gFieldMap.objects[n].radius + 0x30;
    z = gFieldMap.objects[n].z.h.hi;
    x = gFieldMap.objects[n].x.h.hi;
    xz = (z << 16) + x;
    t = windowWaitsForPlayer();
    st = 0;
    for (i = 1; i < gFieldMap.nobjects; i++) {
        k = 0xFF;
        if (!(gFieldMap.objects[i].flags & 0x400012) && gFieldMap.objects[i].y.h.hi >= y2 && gFieldMap.objects[i].y.h.hi - gFieldMap.objects[i].height <= y) {
            if (!(gFieldMap.objects[i].flags & 0x200)) {
                d.vx = gFieldMap.objects[i].x.h.hi - x;
                d.vz = gFieldMap.objects[i].z.h.hi - z;
                gte_ldlvl(&d);
                gte_sqr0();
                gte_stlvnl(&d2);
                r.vx = ra + gFieldMap.objects[i].radius;
                r.vz = rb + gFieldMap.objects[i].radius;
                dist = d2.vx + d2.vz;
                gte_ldlvl(&r);
                gte_sqr0();
                gte_stlvnl(&r2);
                if (dist < r2.vz && gFieldMap.objects[i].state.bit.takesKeyItem == 1 && gKeyItemUsed == 1) {
                    k = 4;
                    st = 2;
                } else {
                    if (dist < r2.vz) {
                        gTouched1 = i;
                    }
                    if (dist < r2.vx) {
                        gTouched2 = i;
                    }
                    if (dist < r2.vz && (gJustPressed & 0x20) && !((gFieldBits >> 1) & 1) && !(gFieldMap.objects[i].flags & 8)) {
                        if (t == 0) {
                            ang = -ratan2(d.vz, d.vx);
                            ang = ((gFieldMap.objects[n].angle & 0xFFF) - ((ang + 0x800) & 0xFFF)) & 0xFFF;
                            if (ang >= 0x545 && ang < 0xABC) {
                                gJustPressed = 0;
                                k = 2;
                                st = 3;
                            }
                        }
                    } else if (dist < r2.vx) {
                        if (!(gFieldMap.objects[i].flags & 4)) {
                            k = 3;
                            st = 4;
                        }
                    }
                }
            } else {
                gte_ldsxy3(gFieldMap.objects[i].outer[0], gFieldMap.objects[i].outer[1], xz);
                gte_nclip();
                gte_stopz(&op);
                if (op <= 0) {
                    gte_ldsxy3(gFieldMap.objects[i].outer[1], gFieldMap.objects[i].outer[2], xz);
                    gte_nclip();
                    gte_stopz(&op);
                    if (op <= 0) {
                        gte_ldsxy3(gFieldMap.objects[i].outer[2], gFieldMap.objects[i].outer[3], xz);
                        gte_nclip();
                        gte_stopz(&op);
                        if (op <= 0) {
                            gte_ldsxy3(gFieldMap.objects[i].outer[3], gFieldMap.objects[i].outer[0], xz);
                            gte_nclip();
                            gte_stopz(&op);
                            if (op <= 0) {
                                gTouchedBox2 = i;
                                if (gFieldMap.objects[i].state.bit.takesKeyItem == 1 && gKeyItemUsed == 1) {
                                    k = 4;
                                    st = 2;
                                } else if ((gJustPressed & 0x20) && !((gFieldBits >> 1) & 1) && !(gFieldMap.objects[i].flags & 8)) {
                                    if (t == 0) {
                                        if (!(gFieldMap.objects[i].flags & 0x1000)) {
                                            gJustPressed = 0;
                                            k = 2;
                                            st = 3;
                                        } else {
                                            d.vx = gFieldMap.objects[i].x.h.hi - x;
                                            d.vz = gFieldMap.objects[i].z.h.hi - z;
                                            ang = -ratan2(d.vz, d.vx);
                                            ang = ((gFieldMap.objects[n].angle & 0xFFF) - ((ang + 0x800) & 0xFFF)) & 0xFFF;
                                            if (ang >= 0x545 && ang < 0xABC) {
                                                k = 2;
                                                st = 3;
                                            }
                                        }
                                    }
                                } else if (!(gFieldMap.objects[i].flags & 4)) {
                                    k = 3;
                                    st = 4;
                                }
                            }
                        }
                    }
                }
            }
        }
        if (k != 0xFF) {
            for (j = 0; j < 8; j++) {
                if (gFieldMap.objects[i].scripts[j].entry == (k & 0xFF)) {
                    break;
                }
            }
            if (j == 8) {
                for (j = 0; j < 8; j++) {
                    if (gFieldMap.objects[i].scripts[j].priority == 15 && gFieldMap.objects[i].scripts[j].awaited == 0) {
                        gFieldMap.objects[i].scripts[j].pc = scriptGetEntry(i, k);
                        gFieldMap.objects[i].scripts[j].priority = st;
                        gFieldMap.objects[i].scripts[j].entry = k;
                        if (k == 2) {
                            gFieldMap.objects[i].state.bit.usesKeyItem = 1;
                        }
                        break;
                    }
                }
            }
        }
    }
    gKeyItemUsed = 0;
}

/* Get the objects of a new area ready. */
void objectsPrepare(void) {
    s32 i, j;

    gRipples = resourceFind(0xA, 0x31307A6D);
    gFootRipples = resourceFind(0xA, 0x32307A6D);
    gFootDust = resourceFind(0xA, 0x31697361);
    gActorCamera = &gFieldMap.camera;
    for (i = 0; i < 2; i++) {
        gFrames = (rand() & 0xF) + 1;
        objectsUpdateMotions();
        objectsPlace();
        objectsMotionSpeed();
        objectsAdvanceMotions();
        objectsBlendMotions();
        objectsBones();
        for (j = 0; j < gFieldMap.nobjects; j++) {
            gFieldMap.objects[j].lastMotion = -1;
        }
        objectsTurn();
    }
    gFrames = 1;
    for (i = 0; i < gFieldMap.nobjects; i++) {
        if (!((s32)gFieldMap.objects[i].flags & 0x4000)) {
            if (gFieldMap.objects[i].state.bit.ownLight) {
                gFieldMap.objects[i].light[0] = gFieldMap.objects[i].light[1] = gFieldMap.objects[i].light[2] = 0x80;
            } else {
                gFieldMap.objects[i].light[0] = gField.light[(s32)gFieldMap.objects[i].ground & 0xF].r;
                gFieldMap.objects[i].light[1] = gField.light[(s32)gFieldMap.objects[i].ground & 0xF].g;
                gFieldMap.objects[i].light[2] = gField.light[(s32)gFieldMap.objects[i].ground & 0xF].b;
            }
            gFieldMap.objects[i].color[0] = gFieldMap.objects[i].light[0];
            gFieldMap.objects[i].color[1] = gFieldMap.objects[i].light[1];
            gFieldMap.objects[i].color[2] = gFieldMap.objects[i].light[2];
            gFieldMap.objects[i].actor->color.r = (gFieldMap.objects[i].color[0] * gFieldMap.objects[i].r) / 128;
            gFieldMap.objects[i].actor->color.g = (gFieldMap.objects[i].color[1] * gFieldMap.objects[i].g) / 128;
            gFieldMap.objects[i].actor->color.b = (gFieldMap.objects[i].color[2] * gFieldMap.objects[i].b) / 128;
            gFieldMap.objects[i].actor->lastTime = gFieldMap.objects[i].actor->blendTime = 0;
            gFieldMap.objects[i].actor->time = (((gFieldMap.objects[i].actor->length >> 8) * rand()) >> 15) << 8;
            if (gFieldMap.objects[i].state.bit.split) {
                gFieldMap.objects[i].actor2->blendTime = gFieldMap.objects[i].actor2->lastTime = 0;
                gFieldMap.objects[i].actor2->time = gFieldMap.objects[i].actor->time;
            }
        }
    }
}

/* Select: another member of the party becomes the leader. */
void leaderChange(void) {
    s32 i, t;

    if (gSwitchDelay > 0) {
        gSwitchDelay--;
        return;
    }
    if (!(gJustPressed & 0x100)) {
        return;
    }
    if (busyAny() == -1) {
        return;
    }
    if (gParty[1] == 0xFF) {
        return;
    }
    if ((gFieldBits >> 11) & 1) {
        return;
    }
    if ((gFieldBits >> 1) & 1) {
        return;
    }
    if ((gFieldBits >> 6) & 1) {
        return;
    }
    DrawSync(0);
    partyActorsFree(0);
    partyActorsFree(1);
    partyActorsFree(2);
    partyExchange(0, 1);
    partyExchange(1, 2);
    if (gParty[2] == 0xFF) {
        t = gParty[0];
        gParty[0] = gParty[1];
        gParty[1] = t;
    } else {
        t = gParty[0];
        gParty[0] = gParty[1];
        gParty[1] = gParty[2];
        gParty[2] = t;
    }
    for (i = 0; i < 3; i++) {
        if (gPartyObjects[i] != 0xFF) {
            objectSetPartyModel(&gFieldMap.objects[gPartyObjects[i]], i);
        }
    }
    objectsPlace();
    objectsAdvanceMotions();
    for (i = 0; i < 3; i++) {
        if (gPartyObjects[i] != 0xFF && !(gFieldMap.objects[gPartyObjects[i]].flags & 0x1C020)) {
            actorUpdateMotion(gFieldMap.objects[gPartyObjects[i]].actor);
            if ((gFieldMap.objects[gPartyObjects[i]].state.w >> 11) & 1) {
                actorUpdateMotion(gFieldMap.objects[gPartyObjects[i]].actor2);
            }
        }
    }
    objectsBones();
    objectsWorldBones();
}

/* Remember where the leader is, for those behind. */
void trailAdd(s32 object, s32 n) {
    gTrails[n][gField.trailEnd[n]].x = gFieldMap.objects[object].x.w >> 16;
    gTrails[n][gField.trailEnd[n]].y = gFieldMap.objects[object].y.w >> 16;
    gTrails[n][gField.trailEnd[n]].z = gFieldMap.objects[object].z.w >> 16;
    gTrails[n][gField.trailEnd[n]].normalX = *(u16 *)&gFieldMap.objects[object].normal.vx;
    gTrails[n][gField.trailEnd[n]].normalY = *(u16 *)&gFieldMap.objects[object].normal.vy;
    gTrails[n][gField.trailEnd[n]].normalZ = *(u16 *)&gFieldMap.objects[object].normal.vz;
    gTrails[n][gField.trailEnd[n]].triangle = *(u16 *)&gFieldMap.objects[object].triangle;
    gTrails[n][gField.trailEnd[n]].angle = gFieldMap.objects[object].angle;
    gTrails[n][gField.trailEnd[n]].motion = gFieldMap.objects[object].motion;
    gTrails[n][gField.trailEnd[n]].unused12 = 0;
    gField.trailEnd[n] = (gField.trailEnd[n] + 1) & 0x7F;
}
