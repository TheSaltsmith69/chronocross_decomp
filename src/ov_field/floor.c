#include "field.h"
#include "ov_field/field_parts.h"

/* The floor: its height, walking on it, sliding along walls. */

/* Two corners in one register each, for NormalClip and gte_ldsxy3. */
#define PACK_XZ(x, z) (((x) << 16) + (z))

/* Height of the plane through three points at p, and its normal. */
void planeHeight(SVECTOR *o, SVECTOR *a, SVECTOR *b, SVECTOR *p, VECTOR *n) {
    VECTOR na, nb, d;

    d.vx = a->vx - o->vx;
    d.vy = a->vy - o->vy;
    d.vz = a->vz - o->vz;
    VectorNormal(&d, &na);
    d.vx = b->vx - o->vx;
    d.vy = b->vy - o->vy;
    d.vz = b->vz - o->vz;
    VectorNormal(&d, &nb);
    OuterProduct12(&na, &nb, n);
    if (n->vy == 0) {
        p->vy = 0;
        return;
    }
    p->vy = o->vy + (-(n->vx * (p->vx - o->vx)) - n->vz * (p->vz - o->vz)) / n->vy;
}

/* Centre of a triangle, 16.16. */
void triangleCenter(s32 n, s32 *out) {
    FieldMap *w = &gFieldMap;
    Triangle *t = (Triangle *)(n * 14 + (s32)w->triangles);
    SVECTOR *v = w->vertices;

    out[0] = ((v[t->v[0]].vx + v[t->v[1]].vx + v[t->v[2]].vx) / 3) << 16;
    out[1] = ((v[t->v[0]].vy + v[t->v[1]].vy + v[t->v[2]].vy) / 3) << 16;
    out[2] = ((v[t->v[0]].vz + v[t->v[1]].vz + v[t->v[2]].vz) / 3) << 16;
}

/* Find the floor at x, z. Floors can lie on top of each other: mode 0 takes the n-th from below, mode 1 the first that is not below height n. Returns the triangle or -1. */
s32 floorFind(s32 x, s32 z, SVECTOR *os, VECTOR *ov, s32 k, s32 md) {
    s32 unused[0xC]; /* FAKE: unused stack slot */
    SVECTOR a, b, c;
    s32 f0, f1, f2;
    Triangle *t = gFieldMap.triangles;
    SVECTOR *v = gFieldMap.vertices;
    s32 n = 0;
    s32 i, j, p0, p1, p2;
    s32 p = (x << 16) + z;
    s32 kk;
    FloorHit *h, *g;
    SVECTOR *ps;

    for (i = 0; i < gFieldMap.ntriangles; i++) {
        p0 = (v[t[i].v[0]].vx << 16) + v[t[i].v[0]].vz;
        p1 = (v[t[i].v[1]].vx << 16) + v[t[i].v[1]].vz;
        p2 = (v[t[i].v[2]].vx << 16) + v[t[i].v[2]].vz;
        gte_ldsxy3(p0, p1, p);
        gte_nclip();
        gte_stopz(&f0);
        if (f0 < 0) {
            continue;
        }
        gte_ldsxy3(p1, p2, p);
        gte_nclip();
        gte_stopz(&f1);
        if (f1 < 0) {
            continue;
        }
        gte_ldsxy3(p2, p0, p);
        gte_nclip();
        gte_stopz(&f2);
        if (f2 < 0) {
            continue;
        }
        a.vx = v[t[i].v[0]].vx;
        a.vy = v[t[i].v[0]].vy;
        a.vz = v[t[i].v[0]].vz;
        b.vx = v[t[i].v[1]].vx;
        b.vy = v[t[i].v[1]].vy;
        b.vz = v[t[i].v[1]].vz;
        c.vx = v[t[i].v[2]].vx;
        c.vy = v[t[i].v[2]].vy;
        c.vz = v[t[i].v[2]].vz;
        ps = &gFloorHits[n].point;
        ps->vx = x;
        ps->vy = 0;
        ps->vz = z;
        planeHeight(&a, &b, &c, ps, &gFloorHits[n].normal);
        gFloorHits[n].triangle = i;
        n++;
        if (n >= 8) {
            break;
        }
    }
    kk = k;
    if (kk >= n) {
        kk = 0;
    }
    if (n == 0) {
        svectorClear(os);
        vectorClear(ov);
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
    if (md == 0) {
        ov->vx = gFloorHitOrder[kk]->normal.vx;
        ov->vy = gFloorHitOrder[kk]->normal.vy;
        ov->vz = gFloorHitOrder[kk]->normal.vz;
        os->vx = gFloorHitOrder[kk]->point.vx;
        os->vy = gFloorHitOrder[kk]->point.vy;
        os->vz = gFloorHitOrder[kk]->point.vz;
        return gFloorHitOrder[kk]->triangle;
    } else {
        for (i = 0; i < n; i++) {
            if (kk >= gFloorHitOrder[i]->point.vy) {
                goto found;
            }
        }
        i = n - 1;
    found:
        ov->vx = gFloorHitOrder[i]->normal.vx;
        ov->vy = gFloorHitOrder[i]->normal.vy;
        ov->vz = gFloorHitOrder[i]->normal.vz;
        os->vx = gFloorHitOrder[i]->point.vx;
        os->vy = gFloorHitOrder[i]->point.vy;
        os->vz = gFloorHitOrder[i]->point.vz;
        return gFloorHitOrder[i]->triangle;
    }
}

/* Walk the floor mesh from o's triangle along the move d. Returns the new triangle, or -1 with the wall edge in out. */
s32 floorWalk(FieldObject *object, Vec3 *pos, Vec3 *d, SVECTOR *out) {
    s32 tri = object->triangle;
    Triangle *tris = gFieldMap.triangles;
    SVECTOR *vt = gFieldMap.vertices;
    s32 from, cnt, flags, to, last, side, a, b, c;
    u32 at;

    if (tri == -1) {
        return -1;
    }
    cnt = 0;
    flags = (s32)object->flags & 0x600000;
    to = PACK_XZ((pos->vx + d->vx) >> 16, (pos->vz + d->vz) >> 16);
    from = PACK_XZ(pos->vx >> 16, pos->vz >> 16);
    do {
        last = tri;
        a = PACK_XZ(vt[tris[last].v[0]].vx, vt[tris[last].v[0]].vz);
        b = PACK_XZ(vt[tris[last].v[1]].vx, vt[tris[last].v[1]].vz);
        c = PACK_XZ(vt[tris[last].v[2]].vx, vt[tris[last].v[2]].vz);
        side = (u32)NormalClip(a, b, to) >> 31;
        if (NormalClip(b, c, to) < 0) {
            side |= 2;
        }
        if (NormalClip(c, a, to) < 0) {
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
            if (NormalClip(b, to, from) < 0) {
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
            if (NormalClip(a, to, from) < 0) {
                tri = tris[tri].next[2];
                side = 4;
            } else {
                tri = tris[tri].next[0];
                side = 1;
            }
            break;
        case 6:
            if (NormalClip(c, to, from) < 0) {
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
        at = gFieldMap.grounds[gFieldMap.triangles[tri].ground];
        if (at & flags) {
            tri = -1;
            break;
        }
        if (at & 0x800000) {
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
        out[0].vx = vt[tris[last].v[0]].vx;
        out[0].vy = vt[tris[last].v[0]].vy;
        out[0].vz = vt[tris[last].v[0]].vz;
        out[1].vx = vt[tris[last].v[1]].vx;
        out[1].vy = vt[tris[last].v[1]].vy;
        out[1].vz = vt[tris[last].v[1]].vz;
        break;
    case 2:
        out[0].vx = vt[tris[last].v[1]].vx;
        out[0].vy = vt[tris[last].v[1]].vy;
        out[0].vz = vt[tris[last].v[1]].vz;
        out[1].vx = vt[tris[last].v[2]].vx;
        out[1].vy = vt[tris[last].v[2]].vy;
        out[1].vz = vt[tris[last].v[2]].vz;
        break;
    case 4:
        out[0].vx = vt[tris[last].v[2]].vx;
        out[0].vy = vt[tris[last].v[2]].vy;
        out[0].vz = vt[tris[last].v[2]].vz;
        out[1].vx = vt[tris[last].v[0]].vx;
        out[1].vy = vt[tris[last].v[0]].vy;
        out[1].vz = vt[tris[last].v[0]].vz;
        break;
    }
    return -1;
}

/* Length of a vector. */
s32 length3(s32 x, s32 y, s32 z) {
    VECTOR in, out;

    in.vx = x;
    in.vy = y;
    in.vz = z;
    Square0(&in, &out);
    return SquareRoot0(out.vx + out.vy + out.vz);
}

/* The same with two parts. */
s32 length2(s32 x, s32 y) {
    VECTOR in, out;

    in.vx = x;
    in.vy = y;
    in.vz = 0;
    Square0(&in, &out);
    return SquareRoot0(out.vx + out.vy);
}

/* The same with one. */
s32 length1(s32 x) {
    VECTOR in, out;

    in.vx = x;
    Square0(&in, &out);
    return SquareRoot0(out.vx);
}

/* Turn a move so it slides along the wall v[0]-v[1]; returns the new heading. */
s32 wallSlide(s16 angle, SVECTOR *wall, VECTOR *move) {
    VECTOR d, n;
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
        d.vx = wall[0].vx - wall[1].vx;
        d.vy = 0;
        d.vz = wall[0].vz - wall[1].vz;
    } else {
        d.vx = wall[1].vx - wall[0].vx;
        d.vy = 0;
        d.vz = wall[1].vz - wall[0].vz;
    }
    VectorNormal(&d, &n);
    len = length2(move->vx / 4096, move->vz / 4096);
    move->vx = n.vx * len;
    move->vy = 0;
    move->vz = n.vz * len;
    return ret;
}
