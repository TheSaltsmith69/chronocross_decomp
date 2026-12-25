#include "field.h"
#include "ov_field/field_parts.h"

/* Commands of the field scripts: switches, movies, scrolling, jumping, walking. */

/* Command 80: Turn off one of 64 switches. */
void evSwitchOff(void) {
    s32 v = scriptArg(1);

    gField.flags[v >> 5] &= ~(1 << (v & 0x1F));
    gScriptObject->pc += 3;
}

/* Command 81: Turn it on. */
void evSwitchOn(void) {
    s32 v = scriptArg(1);

    gField.flags[v >> 5] |= 1 << (v & 0x1F);
    gScriptObject->pc += 3;
}

/* Command 7F: Wait until the movie is over. */
void evMovieWait(void) {
    if (gMovieWanted == 1) {
        gScriptWaits = 1;
        return;
    }
    gScriptObject->pc++;
}

/* Command 7E: Play a movie: its number, 0: only the movie, 1: the field goes on. */
void evMoviePlay(void) {
    s32 r, n, k;

    if (busyAny() == -1) {
        gScriptWaits = 1;
        return;
    }
    gMovieUnused6738 = 1;
    gFilmSpeed = 1;
    r = scriptArg(1);
    gMovie.number = n = r & 0xFF;
    k = n * 6;
    gMovie.place = 1;
    if (gDiscNumber == 1) {
        gMovie.first = gMoviesDisc1[k];
        gMovie.soundOffset = gMoviesDisc1[k + 1];
        gMovie.last = gMoviesDisc1[k + 2];
        gMovie.kind = gMoviesDisc1[k + 3];
        gMovie.file = gMoviesDisc1[k + 4];
        gMovie.volume = gMoviesDisc1[k + 5];
    } else {
        gMovie.first = gMoviesDisc2[k];
        gMovie.soundOffset = gMoviesDisc2[k + 1];
        gMovie.last = gMoviesDisc2[k + 2];
        gMovie.kind = gMoviesDisc2[k + 3];
        gMovie.file = gMoviesDisc2[k + 4];
        gMovie.volume = gMoviesDisc2[k + 5];
    }
    if (gMovie.kind == 3) {
        gFilmSpeed = 2;
        gMovie.kind = 0;
        gFilmScrolls = 0;
    }
    if (gMovie.kind == 4) {
        gFilmSpeed = 2;
        gMovie.kind = 0;
        gFilmScrolls = 1;
    }
    gMovie.mode = r >> 8;
    gMovie.flags = 0;
    gMovie.placeWanted = 0;
    gMovie.stop = 0;
    gMovieWanted = 1;
    if (gMovie.ownArea != 0) {
        gMovie.flags = 8;
    }
    gScriptObject->pc += 3;
}

/* Command D4: ... with flags as well; the low two bits: the same as in 7E. */
void evMoviePlayFlags(void) {
    s32 r, n, k;

    if (busyAny() == -1) {
        gScriptWaits = 1;
        return;
    }
    gMovieUnused6738 = 1;
    gFilmSpeed = 1;
    gMovie.file = gMovie.number = n = scriptArg(1) & 0xFF;
    k = n * 6;
    gMovie.place = 1;
    if (gDiscNumber == 1) {
        gMovie.first = gMoviesDisc1[k];
        gMovie.soundOffset = gMoviesDisc1[k + 1];
        gMovie.last = gMoviesDisc1[k + 2];
        gMovie.kind = gMoviesDisc1[k + 3];
        gMovie.file = gMoviesDisc1[k + 4];
        gMovie.volume = gMoviesDisc1[k + 5];
    } else {
        gMovie.first = gMoviesDisc2[k];
        gMovie.soundOffset = gMoviesDisc2[k + 1];
        gMovie.last = gMoviesDisc2[k + 2];
        gMovie.kind = gMoviesDisc2[k + 3];
        gMovie.file = gMoviesDisc2[k + 4];
        gMovie.volume = gMoviesDisc2[k + 5];
    }
    gMovie.placeWanted = 0;
    gMovie.stop = 0;
    r = scriptArg(3);
    gMovie.mode = r & 3;
    gMovieWanted = 1;
    gMovie.flags = r;
    if (gMovie.kind == 3) {
        gFilmSpeed = 2;
        gMovie.kind = 0;
        gFilmScrolls = 0;
    }
    if (gMovie.kind == 4) {
        gFilmSpeed = 2;
        gMovie.kind = 0;
        gFilmScrolls = 1;
    }
    if (gMovie.ownArea != 0) {
        gMovie.flags = r | 8;
    }
    gScriptObject->pc += 5;
}

/* Command 82: Size of an object. 1: x, 2: y, 4: z. */
void evObjectScale(void) {
    s32 number = scriptArgObject(2);

    if (number != 0xFF) {
        if (gScriptCode[gScriptObject->pc + 1] & 1) {
            gMapObjects[number].scale.vx = scriptArg(3);
        }
        if (gScriptCode[gScriptObject->pc + 1] & 2) {
            gMapObjects[number].scale.vy = scriptArg(3);
        }
        if (gScriptCode[gScriptObject->pc + 1] & 4) {
            gMapObjects[number].scale.vz = scriptArg(3);
        }
    }
    gScriptObject->pc += 5;
}

/* Command 74: Speed of the motion of an object. */
void evObjectMotionSpeed(void) {
    s32 v = scriptArgObject(4);

    if (v != 0xFF) {
        gMapObjects[v].motionSpeed = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 3], 0x80);
    }
    gScriptObject->pc += 5;
}

/* Command B7: Speed of its own motion. */
void evMotionSpeed(void) {
    gScriptObject->motionSpeed = scriptArgFlag(1, gScriptCode[gScriptObject->pc + 3], 0x80);
    gScriptObject->pc += 4;
}

/* Command 63: By how much the directions of the buttons are turned. */
void evButtonsTurn(void) {
    gField.padAngle = scriptArg(1);
    gScriptObject->pc += 3;
}

/* Command 62: Place, size and flags of the windows for what the object says: x, y, columns, rows, flags. */
void evWindowPlace(void) {
    gScriptObject->windowX = scriptArg(1);
    gScriptObject->windowY = scriptArg(3);
    gScriptObject->windowColumns = scriptArg(5);
    gScriptObject->windowRows = scriptArg(7);
    gScriptObject->windowFlags = scriptArg(9);
    gScriptObject->pc += 0xB;
}

/* Command 61: Move the picture so that an object is in the middle, in some frames. */
void evScrollToObject(void) {
    s32 x, y, i, n, fromX, fromY;

    gField.bits.w |= 1;
    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        i = scriptArgObject(2);
        if (i != 0xFF) {
            objectToScreen(i, &x, &y, 0);
            y = 0x78 - y;
            x = 0xA0 - x;
            if (!((gField.bits.w >> 8) & 1)) {
                if (gField.maxX < x) {
                    x = gField.maxX;
                }
                if (x < gField.minX) {
                    x = gField.minX;
                }
                if (gField.maxY < y) {
                    y = gField.maxY;
                }
                if (y < gField.minY) {
                    y = gField.minY;
                }
            }
            x <<= 16;
            y <<= 16;
            n = scriptArg(3);
            if (n == 0) {
                gField.scrollX.w = x;
                gField.scrollY.w = y;
                gScriptObject->pc += 7;
            } else {
                fromX = gLayerScroll[0] << 16;
                fromY = gLayerScroll[1] << 16;
                gField.scrollX.w = fromX;
                gField.scrollY.w = fromY;
                if (n == 0x7FFF) {
                    n = length2((x - fromX) >> 16, (y - fromY) >> 16);
                }
                gField.scrollLeft = n;
                gField.scrollStepX = (x - fromX) / n + 1;
                gField.scrollStepY = (y - fromY) / n + 1;
                gScriptObject->pc += 5;
            }
        } else {
            gScriptObject->pc += 7;
        }
    } else if (gField.scrollLeft < 0) {
        gField.scrollStepY = 0;
        gField.scrollStepX = 0;
        gScriptObject->pc += 2;
    } else {
        gField.scrollX.w += gField.scrollStepX;
        gField.scrollY.w += gField.scrollStepY;
    }
    gField.scrollLeft--;
    gScriptWaits = 1;
}

/* Command 5E: Move the picture back to the leader, in some frames. */
void evScrollToLeader(void) {
    s32 x, y, fromX, fromY, toX, toY, n;

    if (gScriptCode[gScriptObject->pc + 1] == 0) {
        gField.scrollX.w = fromX = gLayerScroll[0] << 16;
        gField.scrollY.w = fromY = gLayerScroll[1] << 16;
        gField.bits.w |= 1;
        objectToScreen(gField.leader, &x, &y, gField.followDy);
        toX = (0xA0 - x) << 16;
        toY = (0x78 - y) << 16;
        n = scriptArg(2);
        if (n == 0) {
            gScriptObject->pc += 6;
            gField.scrollStepY = 0;
            gField.scrollStepX = 0;
            gField.bits.w &= ~1;
            scrollStep(0);
        } else {
            if (n == 0x7FFF) {
                n = length2((toX - fromX) >> 16, (toY - fromY) >> 16);
            }
            gField.scrollLeft = n;
            gField.scrollStepX = (toX - fromX) / n + 1;
            gField.scrollStepY = (toY - fromY) / n + 1;
            gScriptObject->pc += 4;
        }
    } else if (gField.scrollLeft < 0) {
        gField.scrollStepY = 0;
        gField.scrollStepX = 0;
        gField.bits.w &= ~1;
        scrollStep(0);
        gScriptObject->pc += 2;
    } else {
        gField.scrollX.w += gField.scrollStepX;
        gField.scrollY.w += gField.scrollStepY;
    }
    gField.scrollLeft--;
    gScriptWaits = 1;
}

/* Command 4B: For the developers: print a variable. */
void evDbgPrintVar(void) {
    s32 v = variableGet(scriptArgU16(1));

    if (gNoTestSettings == 0) {
        dbgPrintf("DEBUG=%xh %d \n", v, v);
    }
    gScriptObject->pc += 3;
}

/* Command 65: variable = depth of the leader on the screen */
void evVarLeaderDepth(void) {
    variableSet(scriptArgU16(1), gLeaderDepth);
    gScriptObject->pc += 3;
}

/* Command 49: variable = angle of the object */
void evVarOwnAngle(void) {
    u16 v = scriptArgU16(1);

    variableSet(v, gScriptObject->angle & 0xFFF);
    gScriptObject->pc += 3;
}

/* Command 4A: variable = angle of another object */
void evVarObjectAngle(void) {
    s32 v = scriptArgObject(1);

    if (v != 0xFF) {
        variableSet(scriptArgU16(2), gMapObjects[v].angle & 0xFFF);
    } else {
        variableSet(scriptArgU16(2), 0);
    }
    gScriptObject->pc += 4;
}

/* Command 48: variables = place of an object: x, z, y */
void evVarObjectPlace(void) {
    s32 i = scriptArgObject(1);

    if (i != 0xFF) {
        variableSet(scriptArgU16(2), gFieldMap.objects[i].x.h.hi);
        variableSet(scriptArgU16(4), gFieldMap.objects[i].z.h.hi);
        variableSet(scriptArgU16(6), gFieldMap.objects[i].y.h.hi);
    } else {
        variableSet(scriptArgU16(2), 0);
        variableSet(scriptArgU16(4), 0);
        variableSet(scriptArgU16(6), 0);
    }
    gScriptObject->pc += 8;
}

/* Command 5C: Jump to x, z on a floor. Kind 0: in so many frames, 1: this fast, 2: this high; 3: under way. */
void evJumpToFloor(void) {
    s32 n, x, y, z, g;

    switch (gScriptCode[gScriptObject->pc + 1] & 3) {
    case 0:
        n = scriptArgFlag(6, gScriptCode[gScriptObject->pc + 8], 0x20);
    common:
        if (n == 0) {
            n = 1;
        }
        x = scriptArgFlag(2, gScriptCode[gScriptObject->pc + 8], 0x80);
        z = scriptArgFlag(4, gScriptCode[gScriptObject->pc + 8], 0x40);
        y = floorHeight(x, z, scriptArg(9));
        y = ((y << 16) - gScriptObject->y.w) / n;
        gScriptObject->fall = -(n << 16);
        gScriptObject->jumpFrames = n;
        gScriptObject->jumpFrame = 0;
        gScriptObject->fall += y;
        gScriptObject->jumpX = ((x << 16) - gScriptObject->x.w) / (n + 1);
        gScriptObject->jumpZ = ((z << 16) - gScriptObject->z.w) / (n + 1);
        if (gScriptObject->scripts[gScriptObject->slot].keepAngle == 0 && gScriptObject->turnSpeed != 0) {
            gScriptObject->angle = (-ratan2(((z << 16) - gScriptObject->z.w) >> 16, ((x << 16) - gScriptObject->x.w) >> 16) & 0xFFF) | 0x8000;
        }
        gScriptObject->pc += 0xB;
        break;
    case 1:
        x = (scriptArgFlag(2, gScriptCode[gScriptObject->pc + 8], 0x80) << 16) - gScriptObject->x.w;
        z = (scriptArgFlag(4, gScriptCode[gScriptObject->pc + 8], 0x40) << 16) - gScriptObject->z.w;
        n = length2(x >> 16, z >> 16) / scriptArgFlag(6, gScriptCode[gScriptObject->pc + 8], 0x20);
        goto common;
    case 2:
        x = scriptArgFlag(2, gScriptCode[gScriptObject->pc + 8], 0x80);
        z = scriptArgFlag(4, gScriptCode[gScriptObject->pc + 8], 0x40);
        n = floorHeight(x, z, scriptArg(9)) - gScriptObject->y.h.hi;
        z = -scriptArgFlag(6, gScriptCode[gScriptObject->pc + 8], 0x20);
        x = SquareRoot0(z);
        g = z - n;
        if (g < 0) {
            n = x - SquareRoot0(-g);
        } else {
            n = x + SquareRoot0(g);
        }
        if (n < 0) {
            n = -n;
        }
        goto common;
    case 3:
        if (gScriptObject->jumpFrame < gScriptObject->jumpFrames) {
            gScriptObject->x.w += gScriptObject->jumpX;
            gScriptObject->z.w += gScriptObject->jumpZ;
            gScriptObject->y.w += gScriptObject->fall;
            gScriptObject->fall += 0x20000;
            gScriptObject->shadowY = floorHeightAbove(gScriptObject->x.h.hi, gScriptObject->z.h.hi, gScriptObject->y.h.hi, &gScriptObject->normal);
            if (gScriptObject->fall > 0 && gScriptObject->motion != gScriptObject->fallMotion) {
                gScriptObject->motion = gScriptObject->fallMotion;
                gScriptObject->state2.w |= 0x100;
            }
        } else {
            gScriptObject->x.w = scriptArgFlag(-9, gScriptCode[gScriptObject->pc - 3], 0x80) << 16;
            gScriptObject->z.w = scriptArgFlag(-7, gScriptCode[gScriptObject->pc - 3], 0x40) << 16;
            gScriptObject->y.w = floorHeight(gScriptObject->x.h.hi, gScriptObject->z.h.hi, scriptArg(-2)) << 16;
            gScriptObject->pc += 2;
        }
        gScriptObject->jumpFrame++;
        break;
    }
    gScriptWaits = 1;
}

/* Command 5B: Jump to x, z, y; the same kinds. */
void evJumpTo(void) {
    s32 n, x, y, z, k, g;

    gScriptObject->flags |= 0x40;
    switch (gScriptCode[gScriptObject->pc + 1] & 3) {
    case 0:
        n = scriptArgFlag(8, gScriptCode[gScriptObject->pc + 10], 0x10);
    common:
        if (n == 0) {
            n = 1;
        }
        x = scriptArgFlag(2, gScriptCode[gScriptObject->pc + 10], 0x80);
        z = scriptArgFlag(4, gScriptCode[gScriptObject->pc + 10], 0x40);
        y = scriptArgFlag(6, gScriptCode[gScriptObject->pc + 10], 0x20);
        y = ((y << 16) - gScriptObject->y.w) / n;
        gScriptObject->fall = -(n << 16);
        gScriptObject->jumpFrames = n;
        gScriptObject->jumpFrame = 0;
        gScriptObject->fall += y;
        gScriptObject->jumpX = ((x << 16) - gScriptObject->x.w) / (n + 1);
        gScriptObject->jumpZ = ((z << 16) - gScriptObject->z.w) / (n + 1);
        if (gScriptObject->scripts[gScriptObject->slot].keepAngle == 0 && gScriptObject->turnSpeed != 0) {
            gScriptObject->angle = (-ratan2(z - gScriptObject->z.h.hi, x - gScriptObject->x.h.hi) & 0xFFF) | 0x8000;
        }
        gScriptObject->pc += 0xB;
        break;
    case 1:
        x = (scriptArgFlag(2, gScriptCode[gScriptObject->pc + 10], 0x80) << 16) - gScriptObject->x.w;
        z = (scriptArgFlag(4, gScriptCode[gScriptObject->pc + 10], 0x40) << 16) - gScriptObject->z.w;
        n = length2(x >> 16, z >> 16) / scriptArgFlag(8, gScriptCode[gScriptObject->pc + 10], 0x10);
        goto common;
    case 2:
        n = ((scriptArgFlag(6, gScriptCode[gScriptObject->pc + 10], 0x20) << 16) - gScriptObject->y.w) >> 16;
        k = -scriptArgFlag(8, gScriptCode[gScriptObject->pc + 10], 0x10);
        z = SquareRoot0(k);
        g = k - n;
        if (g < 0) {
            n = z - SquareRoot0(-g);
        } else {
            n = z + SquareRoot0(g);
        }
        if (n < 0) {
            n = -n;
        }
        goto common;
    case 3:
        if (gScriptObject->jumpFrame < gScriptObject->jumpFrames) {
            gScriptObject->x.w += gScriptObject->jumpX;
            gScriptObject->z.w += gScriptObject->jumpZ;
            gScriptObject->y.w += gScriptObject->fall;
            gScriptObject->fall += 0x20000;
            if (gScriptObject->fall > 0 && gScriptObject->motion != gScriptObject->fallMotion) {
                gScriptObject->motion = gScriptObject->fallMotion;
                gScriptObject->state2.w |= 0x100;
            }
        } else {
            gScriptObject->x.w = scriptArgFlag(-9, gScriptCode[gScriptObject->pc - 1], 0x80) << 16;
            gScriptObject->z.w = scriptArgFlag(-7, gScriptCode[gScriptObject->pc - 1], 0x40) << 16;
            gScriptObject->y.w = scriptArgFlag(-5, gScriptCode[gScriptObject->pc - 1], 0x20) << 16;
            gScriptObject->pc += 2;
        }
        if (gScriptObject->state.bit.groundInAir) {
            objectFindFloor(gScriptObjectIndex, 0);
        }
        gScriptObject->jumpFrame++;
        break;
    }
    gScriptWaits = 1;
}

/* Command 47: Do not turn while walking. */
void evKeepAngle(void) {
    gScriptObject->scripts[gScriptObject->slot].keepAngle = gScriptCode[gScriptObject->pc + 1];
    gScriptObject->pc += 2;
}

/* Command 46: Walk in a direction for some frames. */
void evWalkAngle(void) {
    VECTOR v, unit;
    s32 speed, x, z, distance, k, angle, r;

    if (gScriptCode[gScriptObject->pc + 1] != 1) {
        gScriptObject->scripts[gScriptObject->slot].left = scriptArg(4);
    }
    speed = objectGetSpeed(gScriptObject);
    if (gScriptCode[gScriptObject->pc + 1] != 1) {
        angle = scriptArg(2);
        x = (((rcos(angle) * speed) / 16) * gScriptObject->scripts[gScriptObject->slot].left * 2) / 0x1000 + gScriptObject->x.h.hi;
        z = -(((rsin(angle) * speed) / 16) * gScriptObject->scripts[gScriptObject->slot].left * 2) / 0x1000 + gScriptObject->z.h.hi;
        (gScriptObject->goals + gScriptObject->slot)->vx = x;
        (gScriptObject->goals + gScriptObject->slot)->vy = 0;
        (gScriptObject->goals + gScriptObject->slot)->vz = z;
        gScriptObject->pc += 6;
        if (gScriptObject->scripts[gScriptObject->slot].keepAngle == 0 && gScriptObject->turnSpeed != 0) {
            gScriptObject->angle = (-ratan2(z - gScriptObject->z.h.hi, x - gScriptObject->x.h.hi) & 0xFFF) | 0x8000;
        }
        gScriptObject->goalAngles[gScriptObject->slot] = gScriptObject->angle;
        return;
    }
    gScriptObject->angle = gScriptObject->goalAngles[gScriptObject->slot];
    gScriptObject->motion = gScriptObject->walkMotion;
    gScriptObject->state2.w |= 0x100;
    distance = length2(gScriptObject->goals[gScriptObject->slot].vx - gScriptObject->x.h.hi, gScriptObject->goals[gScriptObject->slot].vz - gScriptObject->z.h.hi) << 4;
    if (!(speed * 2 < distance)) {
        gScriptObject->motion = gScriptObject->standMotion;
        gScriptObject->state2.w |= 0x100;
        gScriptObject->pc += 2;
    } else {
        if (gScriptObject->state.bit.steers) {
            x = gScriptObject->goals[gScriptObject->slot].vx - gScriptObject->x.h.hi;
            z = gScriptObject->goals[gScriptObject->slot].vz - gScriptObject->z.h.hi;
            r = turnStep(gScriptObject->ways[gScriptObject->slot], -ratan2(z, x) & 0xFFF, gScriptObject->steer);
            angle = (s16)r;
            k = angle & 0xFFF;
            gScriptObject->ways[gScriptObject->slot] = r;
            gScriptObject->lookAngle = angle + 0x400;
            gScriptObject->move.vx += rcos(k) * speed;
            gScriptObject->move.vz -= rsin(k) * speed;
        } else {
            v.vx = gScriptObject->goals[gScriptObject->slot].vx - gScriptObject->x.h.hi;
            v.vy = 0;
            v.vz = gScriptObject->goals[gScriptObject->slot].vz - gScriptObject->z.h.hi;
            VectorNormal(&v, &unit);
            gScriptObject->move.vx = unit.vx * speed;
            gScriptObject->move.vz = unit.vz * speed;
        }
        gScriptWaits++;
        if (gScriptObject->scripts[gScriptObject->slot].left == 0) {
            gScriptObject->motion = gScriptObject->standMotion;
            gScriptObject->state2.w |= 0x100;
            gScriptObject->pc += 2;
        }
    }
    gScriptObject->scripts[gScriptObject->slot].left--;
}

/* Command BA: Fly in a direction for some frames: angle, angle up. (n << 13 should be n * 2, as for x and z: the goal is 4096 times too high.) */
void evFlyAngle(void) {
    VECTOR v, unit;
    s32 distanceNow, speed, x, y, z, distance, angle, n;

    n = 1;
    if (gScriptCode[gScriptObject->pc + 1] != 1) {
        n = gScriptObject->scripts[gScriptObject->slot].left = scriptArg(6);
    }
    speed = objectGetSpeed(gScriptObject);
    gScriptObject->flags |= 0x40;
    if (gScriptCode[gScriptObject->pc + 1] != 1) {
        angle = scriptArg(2);
        x = (((rcos(angle) * speed) / 16) * (distanceNow = n * 2)) / 0x1000 + gScriptObject->x.h.hi;
        z = -(((rsin(angle) * speed) / 16) * distanceNow) / 0x1000 + gScriptObject->z.h.hi;
        y = (((rsin(scriptArg(4)) * speed) / 16) * (n << 13)) / 0x1000 + gScriptObject->y.h.hi;
        (gScriptObject->goals + gScriptObject->slot)->vx = x;
        (gScriptObject->goals + gScriptObject->slot)->vy = y;
        (gScriptObject->goals + gScriptObject->slot)->vz = z;
        gScriptObject->pc += 8;
        if (gScriptObject->scripts[gScriptObject->slot].keepAngle == 0 && gScriptObject->turnSpeed != 0) {
            do { /* FAKE: only steer register allocation */
                do {
                    gScriptObject->angle = (-ratan2(z - gScriptObject->z.h.hi, x - gScriptObject->x.h.hi) & 0xFFF) | 0x8000;
                } while (0);
            } while (0);
        }
        gScriptObject->goalAngles[gScriptObject->slot] = gScriptObject->angle;
        return;
    }
    gScriptObject->angle = gScriptObject->goalAngles[gScriptObject->slot];
    gScriptObject->motion = gScriptObject->walkMotion;
    gScriptObject->state2.w |= 0x100;
    distance = length3(gScriptObject->goals[gScriptObject->slot].vx - gScriptObject->x.h.hi, gScriptObject->goals[gScriptObject->slot].vy - gScriptObject->y.h.hi, gScriptObject->goals[gScriptObject->slot].vz - gScriptObject->z.h.hi) << 4;
    if (!(speed * 2 < distance)) {
        gScriptObject->motion = gScriptObject->standMotion;
        gScriptObject->state2.w |= 0x100;
        gScriptObject->pc += 2;
        if (gScriptObject->state.bit.groundInAir) {
            objectFindFloor(gScriptObjectIndex, 0);
        }
    } else {
        v.vx = gScriptObject->goals[gScriptObject->slot].vx - gScriptObject->x.h.hi;
        v.vy = gScriptObject->goals[gScriptObject->slot].vy - gScriptObject->y.h.hi;
        v.vz = gScriptObject->goals[gScriptObject->slot].vz - gScriptObject->z.h.hi;
        VectorNormal(&v, &unit);
        gScriptObject->x.w += unit.vx * speed;
        gScriptObject->y.w += unit.vy * speed;
        gScriptObject->z.w += unit.vz * speed;
        if (gScriptObject->state.bit.groundInAir) {
            objectFindFloor(gScriptObjectIndex, 0);
        }
        gScriptWaits++;
        if (gScriptObject->scripts[gScriptObject->slot].left == 0) {
            gScriptObject->motion = gScriptObject->standMotion;
            gScriptObject->state2.w |= 0x100;
            gScriptObject->pc += 2;
        }
    }
    gScriptObject->scripts[gScriptObject->slot].left--;
}

/* Walk to x, z (kind 2: that far from here). */
void objectWalkTo(s32 length) {
    VECTOR v, unit;
    s32 speed, x, z, distance, k, angle, r;

    speed = objectGetSpeed(gScriptObject);
    gScriptObject->state.bit.moved = 1;
    if (gScriptCode[gScriptObject->pc + 1] != 1) {
        x = scriptArgFlag(2, gScriptCode[gScriptObject->pc + 6], 0x80);
        z = scriptArgFlag(4, gScriptCode[gScriptObject->pc + 6], 0x40);
        if (gScriptCode[gScriptObject->pc + 1] == 2) {
            x += gScriptObject->x.h.hi;
            z += gScriptObject->z.h.hi;
        }
        (gScriptObject->goals + gScriptObject->slot)->vx = x;
        (gScriptObject->goals + gScriptObject->slot)->vy = 0;
        (gScriptObject->goals + gScriptObject->slot)->vz = z;
        gScriptObject->pc += length;
        if (gScriptObject->scripts[gScriptObject->slot].keepAngle == 0 && gScriptObject->turnSpeed != 0) {
            gScriptObject->angle = (-ratan2(z - gScriptObject->z.h.hi, x - gScriptObject->x.h.hi) & 0xFFF) | 0x8000;
        }
        gScriptObject->goalAngles[gScriptObject->slot] = gScriptObject->angle;
        gScriptObject->ways[gScriptObject->slot] = gScriptObject->lookAngle + 0x400;
        return;
    }
    gScriptObject->angle = gScriptObject->goalAngles[gScriptObject->slot];
    gScriptObject->motion = gScriptObject->walkMotion;
    gScriptObject->state2.w |= 0x100;
    distance = length2(gScriptObject->goals[gScriptObject->slot].vx - gScriptObject->x.h.hi, gScriptObject->goals[gScriptObject->slot].vz - gScriptObject->z.h.hi) << 4;
    if (!(speed * 2 < distance)) {
        gScriptObject->x.w = gScriptObject->goals[gScriptObject->slot].vx << 16;
        gScriptObject->z.w = gScriptObject->goals[gScriptObject->slot].vz << 16;
        vectorClear(&gScriptObject->move);
        gScriptObject->motion = gScriptObject->standMotion;
        gScriptObject->state2.w |= 0x100;
        gScriptObject->pc += 2;
    } else {
        if (gScriptObject->state.bit.steers) {
            x = gScriptObject->goals[gScriptObject->slot].vx - gScriptObject->x.h.hi;
            z = gScriptObject->goals[gScriptObject->slot].vz - gScriptObject->z.h.hi;
            r = turnStep(gScriptObject->ways[gScriptObject->slot], -ratan2(z, x) & 0xFFF, gScriptObject->steer);
            angle = (s16)r;
            k = angle & 0xFFF;
            gScriptObject->ways[gScriptObject->slot] = r;
            gScriptObject->lookAngle = angle - 0x400;
            gScriptObject->move.vx += rcos(k) * speed;
            gScriptObject->move.vz -= rsin(k) * speed;
        } else {
            v.vx = gScriptObject->goals[gScriptObject->slot].vx - gScriptObject->x.h.hi;
            v.vy = 0;
            v.vz = gScriptObject->goals[gScriptObject->slot].vz - gScriptObject->z.h.hi;
            VectorNormal(&v, &unit);
            gScriptObject->move.vx = unit.vx * speed;
            gScriptObject->move.vz = unit.vz * speed;
        }
        gScriptWaits++;
        if (gScriptObject->scripts[gScriptObject->slot].left == 0) {
            gScriptObject->motion = gScriptObject->standMotion;
            gScriptObject->state2.w |= 0x100;
            gScriptObject->pc += 2;
        }
    }
    gScriptObject->scripts[gScriptObject->slot].left--;
}

/* Walk to an object, until the two circles touch. */
void objectWalkToObject(s32 length) {
    VECTOR v, unit;
    s32 speed, n, distance, dx, dz, angle, t;

    speed = objectGetSpeed(gScriptObject);
    n = scriptArgObject(2);
    if (n != 0xFF) {
        if (gScriptCode[gScriptObject->pc + 1] != 1) {
            gScriptObject->pc += length;
            return;
        }
        gScriptObject->motion = gScriptObject->walkMotion;
        gScriptObject->state2.w |= 0x100;
        dx = gMapObjects[n].x.h.hi;
        dz = gMapObjects[n].z.h.hi;
        (gScriptObject->goals + gScriptObject->slot)->vx = dx;
        (gScriptObject->goals + gScriptObject->slot)->vy = 0;
        (gScriptObject->goals + gScriptObject->slot)->vz = dz;
        dx -= gScriptObject->x.h.hi;
        dz -= gScriptObject->z.h.hi;
        if (gScriptObject->scripts[gScriptObject->slot].keepAngle == 0 && gScriptObject->turnSpeed != 0) {
            gScriptObject->angle = (-ratan2(dz, dx) & 0xFFF) | 0x8000;
        }
        distance = length2(gScriptObject->goals[gScriptObject->slot].vx - gScriptObject->x.h.hi, gScriptObject->goals[gScriptObject->slot].vz - gScriptObject->z.h.hi) << 4;
        if (!(speed * 2 + (gMapObjects[n].radius + gScriptObject->radius * 16) < distance)) {
            gScriptObject->motion = gScriptObject->standMotion;
            gScriptObject->state2.w |= 0x100;
            gScriptObject->pc += 3;
        } else {
            if (gScriptObject->state.bit.steers) {
                dx = gScriptObject->goals[gScriptObject->slot].vx - gScriptObject->x.h.hi;
                t = gScriptObject->goals[gScriptObject->slot].vz - gScriptObject->z.h.hi;
                dz = t;
                t = gScriptObject->ways[gScriptObject->slot] = turnStep(gScriptObject->ways[gScriptObject->slot], -ratan2(dz, dx) & 0xFFF, gScriptObject->steer);
                gScriptObject->lookAngle = t;
                angle = t & 0xFFF;
                gScriptObject->move.vx += rcos(angle) * speed;
                gScriptObject->move.vz -= rsin(angle) * speed;
            } else {
                v.vx = gScriptObject->goals[gScriptObject->slot].vx - gScriptObject->x.h.hi;
                v.vy = 0;
                v.vz = gScriptObject->goals[gScriptObject->slot].vz - gScriptObject->z.h.hi;
                VectorNormal(&v, &unit);
                gScriptObject->move.vx = unit.vx * speed;
                gScriptObject->move.vz = unit.vz * speed;
            }
            gScriptWaits++;
            if (gScriptObject->scripts[gScriptObject->slot].left == 0) {
                gScriptObject->motion = gScriptObject->standMotion;
                gScriptObject->state2.w |= 0x100;
                gScriptObject->pc += 3;
            }
        }
        gScriptObject->scripts[gScriptObject->slot].left--;
    } else {
        if (gScriptCode[gScriptObject->pc + 1] != 1) {
            s32 k = gScriptObject->pc + 3;

            gScriptObject->pc = k + length;
        } else {
            gScriptObject->pc += 3;
        }
        gScriptObject->motion = gScriptObject->standMotion;
        gScriptObject->state2.w |= 0x100;
    }
}
