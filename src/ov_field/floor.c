#include "field.h"
#include "ov_field/field_parts.h"

/* The floor: its height, walking on it, sliding along walls. */

/* Two corners in one register each, for NormalClip and gte_ldsxy3. */
#define PACK_XZ(x, z) (((x) << 16) + (z))

/* Height of the plane through three points at a place (into point->vy), and its normal. */
void planeHeight(SVECTOR *corner0, SVECTOR *corner1, SVECTOR *corner2, SVECTOR *point, VECTOR *normal) {
    VECTOR unitA, unitB, delta;

    delta.vx = corner1->vx - corner0->vx;
    delta.vy = corner1->vy - corner0->vy;
    delta.vz = corner1->vz - corner0->vz;
    VectorNormal(&delta, &unitA);
    delta.vx = corner2->vx - corner0->vx;
    delta.vy = corner2->vy - corner0->vy;
    delta.vz = corner2->vz - corner0->vz;
    VectorNormal(&delta, &unitB);
    OuterProduct12(&unitA, &unitB, normal);
    if (normal->vy == 0) {
        point->vy = 0;
        return;
    }
    point->vy = corner0->vy + (-(normal->vx * (point->vx - corner0->vx)) - normal->vz * (point->vz - corner0->vz)) / normal->vy;
}

/* Centre of a triangle, 16.16. */
void triangleCenter(s32 triangle, s32 *out) {
    FieldMap *w = &gFieldMap;
    Triangle *t = (Triangle *)(triangle * 14 + (s32)w->triangles);
    SVECTOR *v = w->vertices;

    out[0] = ((v[t->v[0]].vx + v[t->v[1]].vx + v[t->v[2]].vx) / 3) << 16;
    out[1] = ((v[t->v[0]].vy + v[t->v[1]].vy + v[t->v[2]].vy) / 3) << 16;
    out[2] = ((v[t->v[0]].vz + v[t->v[1]].vz + v[t->v[2]].vz) / 3) << 16;
}

/* Find the floor at x, z. Floors can lie on top of each other: mode 0 takes the n-th from below, mode 1 the first that is not below height n. Returns the triangle or -1. */
s32 floorFind(s32 x, s32 z, SVECTOR *outPoint, VECTOR *outNormal, s32 wanted, s32 mode) {
    s32 unused[0xC]; /* FAKE: unused stack slot */
    SVECTOR corner0, corner1, corner2;
    s32 side0, side1, side2;
    Triangle *t = gFieldMap.triangles;
    SVECTOR *v = gFieldMap.vertices;
    s32 n = 0;
    s32 i, j, point0, point1, point2;
    s32 packedXz = (x << 16) + z;
    s32 number;
    FloorHit *h, *g;
    SVECTOR *point;

    for (i = 0; i < gFieldMap.ntriangles; i++) {
        point0 = (v[t[i].v[0]].vx << 16) + v[t[i].v[0]].vz;
        point1 = (v[t[i].v[1]].vx << 16) + v[t[i].v[1]].vz;
        point2 = (v[t[i].v[2]].vx << 16) + v[t[i].v[2]].vz;
        gte_ldsxy3(point0, point1, packedXz);
        gte_nclip();
        gte_stopz(&side0);
        if (side0 < 0) {
            continue;
        }
        gte_ldsxy3(point1, point2, packedXz);
        gte_nclip();
        gte_stopz(&side1);
        if (side1 < 0) {
            continue;
        }
        gte_ldsxy3(point2, point0, packedXz);
        gte_nclip();
        gte_stopz(&side2);
        if (side2 < 0) {
            continue;
        }
        corner0.vx = v[t[i].v[0]].vx;
        corner0.vy = v[t[i].v[0]].vy;
        corner0.vz = v[t[i].v[0]].vz;
        corner1.vx = v[t[i].v[1]].vx;
        corner1.vy = v[t[i].v[1]].vy;
        corner1.vz = v[t[i].v[1]].vz;
        corner2.vx = v[t[i].v[2]].vx;
        corner2.vy = v[t[i].v[2]].vy;
        corner2.vz = v[t[i].v[2]].vz;
        point = &gFloorHits[n].point;
        point->vx = x;
        point->vy = 0;
        point->vz = z;
        planeHeight(&corner0, &corner1, &corner2, point, &gFloorHits[n].normal);
        gFloorHits[n].triangle = i;
        n++;
        if (n >= 8) {
            break;
        }
    }
    number = wanted;
    if (number >= n) {
        number = 0;
    }
    if (n == 0) {
        svectorClear(outPoint);
        vectorClear(outNormal);
        return -1;
    }
    for (i = 0; i < n; i++)
        gFloorHitOrder[i] = &gFloorHits[i];
    if (n != 1) {
        for (i = 0; i < n; i++) {
            for (j = 0; j < n - 1; j++) {
                h = gFloorHitOrder[j];
                g = gFloorHitOrder[j + 1];
                if (h->point.vy < g->point.vy) {
                    gFloorHitOrder[j + 1] = h;
                    gFloorHitOrder[j] = g;
                }
            }
        }
    }
    if (mode == 0) {
        outNormal->vx = gFloorHitOrder[number]->normal.vx;
        outNormal->vy = gFloorHitOrder[number]->normal.vy;
        outNormal->vz = gFloorHitOrder[number]->normal.vz;
        outPoint->vx = gFloorHitOrder[number]->point.vx;
        outPoint->vy = gFloorHitOrder[number]->point.vy;
        outPoint->vz = gFloorHitOrder[number]->point.vz;
        return gFloorHitOrder[number]->triangle;
    } else {
        for (i = 0; i < n; i++) {
            if (number >= gFloorHitOrder[i]->point.vy) {
                goto found;
            }
        }
        i = n - 1;
    found:
        outNormal->vx = gFloorHitOrder[i]->normal.vx;
        outNormal->vy = gFloorHitOrder[i]->normal.vy;
        outNormal->vz = gFloorHitOrder[i]->normal.vz;
        outPoint->vx = gFloorHitOrder[i]->point.vx;
        outPoint->vy = gFloorHitOrder[i]->point.vy;
        outPoint->vz = gFloorHitOrder[i]->point.vz;
        return gFloorHitOrder[i]->triangle;
    }
}

/* Walk the floor mesh from the object's triangle along move. Returns the new triangle, or -1 with the wall edge in
 * out. */
s32 floorWalk(FieldObject *object, Vec3 *pos, Vec3 *move, SVECTOR *out) {
    s32 tri = object->triangle;
    Triangle *tris = gFieldMap.triangles;
    SVECTOR *vertices = gFieldMap.vertices;
    s32 from, cnt, flags, to, last, side, corner0, corner1, corner2;
    u32 triangle;

    if (tri == -1) {
        return -1;
    }
    cnt = 0;
    flags = (s32)object->flags & 0x600000;
    to = PACK_XZ((pos->vx + move->vx) >> 16, (pos->vz + move->vz) >> 16);
    from = PACK_XZ(pos->vx >> 16, pos->vz >> 16);
    do {
        last = tri;
        corner0 = PACK_XZ(vertices[tris[last].v[0]].vx, vertices[tris[last].v[0]].vz);
        corner1 = PACK_XZ(vertices[tris[last].v[1]].vx, vertices[tris[last].v[1]].vz);
        corner2 = PACK_XZ(vertices[tris[last].v[2]].vx, vertices[tris[last].v[2]].vz);
        side = (u32)NormalClip(corner0, corner1, to) >> 31;
        if (NormalClip(corner1, corner2, to) < 0) {
            side |= 2;
        }
        if (NormalClip(corner2, corner0, to) < 0) {
            side |= 4;
        }
        switch (side) {
        case 0:
            cnt = 0xFF;
            break;
        case 1:
            tri = tris[tri].next[0];
            break;
        case 2:
            tri = tris[tri].next[1];
            break;
        case 3:
            if (NormalClip(corner1, to, from) < 0) {
                tri = tris[tri].next[0];
                side = 1;
            } else {
                tri = tris[tri].next[1];
                side = 2;
            }
            break;
        case 4:
            tri = tris[tri].next[2];
            break;
        case 5:
            if (NormalClip(corner0, to, from) < 0) {
                tri = tris[tri].next[2];
                side = 4;
            } else {
                tri = tris[tri].next[0];
                side = 1;
            }
            break;
        case 6:
            if (NormalClip(corner2, to, from) < 0) {
                tri = tris[tri].next[1];
                side = 2;
            } else {
                tri = tris[tri].next[2];
                side = 4;
            }
            break;
        case 7:
            tri = -1;
            break;
        }
        triangle = gFieldMap.grounds[gFieldMap.triangles[tri].ground];
        if (triangle & flags) {
            tri = -1;
            break;
        }
        if (triangle & 0x800000) {
            tri = -1;
            break;
        }
        if (tri == -1) {
            break;
        }
    } while (++cnt < 0x40);
    if (tri != -1 && cnt != 0x80) {
        return tri;
    }
    switch (side) {
    case 1:
        out[0].vx = vertices[tris[last].v[0]].vx;
        out[0].vy = vertices[tris[last].v[0]].vy;
        out[0].vz = vertices[tris[last].v[0]].vz;
        out[1].vx = vertices[tris[last].v[1]].vx;
        out[1].vy = vertices[tris[last].v[1]].vy;
        out[1].vz = vertices[tris[last].v[1]].vz;
        break;
    case 2:
        out[0].vx = vertices[tris[last].v[1]].vx;
        out[0].vy = vertices[tris[last].v[1]].vy;
        out[0].vz = vertices[tris[last].v[1]].vz;
        out[1].vx = vertices[tris[last].v[2]].vx;
        out[1].vy = vertices[tris[last].v[2]].vy;
        out[1].vz = vertices[tris[last].v[2]].vz;
        break;
    case 4:
        out[0].vx = vertices[tris[last].v[2]].vx;
        out[0].vy = vertices[tris[last].v[2]].vy;
        out[0].vz = vertices[tris[last].v[2]].vz;
        out[1].vx = vertices[tris[last].v[0]].vx;
        out[1].vy = vertices[tris[last].v[0]].vy;
        out[1].vz = vertices[tris[last].v[0]].vz;
        break;
    }
    return -1;
}

/* Length of a vector. */
s32 length3(s32 x, s32 y, s32 z) {
    VECTOR way, out;

    way.vx = x;
    way.vy = y;
    way.vz = z;
    Square0(&way, &out);
    return SquareRoot0(out.vx + out.vy + out.vz);
}

/* The same with two parts. */
s32 length2(s32 x, s32 y) {
    VECTOR way, out;

    way.vx = x;
    way.vy = y;
    way.vz = 0;
    Square0(&way, &out);
    return SquareRoot0(out.vx + out.vy);
}

/* The same with one. */
s32 length1(s32 x) {
    VECTOR way, out;

    way.vx = x;
    Square0(&way, &out);
    return SquareRoot0(out.vx);
}

/* Turn a move so it slides along the wall v[0]-v[1]; returns the new heading. */
s32 wallSlide(s16 angle, SVECTOR *wall, VECTOR *move) {
    VECTOR wallWay, n;
    s32 len, t, r;
    s16 along, ret;

    r = (0xC00 - angle) & 0xFFF;
    t = -ratan2(wall[1].vz - wall[0].vz, wall[1].vx - wall[0].vx) & 0xFFF;
    along = t;
    ret = t;
    r = (r + along) & 0xFFF;
    if ((u32)(r - 0x80) > 0xF00) {
        vectorClear(move);
        return along;
    }
    if (r < 0x800) {
        t += 0x800;
        ret = t & 0xFFF;
        wallWay.vx = wall[0].vx - wall[1].vx;
        wallWay.vy = 0;
        wallWay.vz = wall[0].vz - wall[1].vz;
    } else {
        wallWay.vx = wall[1].vx - wall[0].vx;
        wallWay.vy = 0;
        wallWay.vz = wall[1].vz - wall[0].vz;
    }
    VectorNormal(&wallWay, &n);
    len = length2(move->vx / 4096, move->vz / 4096);
    move->vx = n.vx * len;
    move->vy = 0;
    move->vz = n.vz * len;
    return ret;
}
