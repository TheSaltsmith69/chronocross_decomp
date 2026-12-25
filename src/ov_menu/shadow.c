#include "menu.h"
#include "ov_menu/menu_parts.h"

/* The shadows of characters and weapons. */

#define SLOT(x) __asm__("" : "=m"(x))   /* FAKE: x gets a place in the stack */
typedef struct { s32 prims, verts, normals, count, corners; s32 data[1]; } VertGroup;

/* Draw a character's shadow and that of the weapons. */
void shadowOfCharacter(Actor *actor, u32 *ot) {
    SVECTOR *verts;
    u32 *shadowOt;

    ((void (*)(void))actorBoneMatrices)(); /* its argument is missing */
    actorWorldMatrices(actor);
    verts = gVertBuffer;
    actorTransformVerts(actor, &verts);
    SetRotMatrix(gActorCamera);
    shadowOt = ot + 0x64;
    SetTransMatrix(gActorCamera);
    actorDrawMeshes(actor, ot);
    shadowFlatten(actor, (s16 *)gVertBuffer);
    shadowDrawActor(actor, shadowOt);
    actorDrawWeapons(actor, ot);
    shadowOfWeapon(actor, 0, shadowOt);
    shadowOfWeapon(actor, 1, shadowOt);
}

/* Flatten the vertices onto the ground, along the light. */
void shadowFlatten(Actor *actor, s16 *verts) {
    SVECTOR r;
    MATRIX m;
    VECTOR v;
    VECTOR unused;
    VertGroup *e;
    s32 n, groups, c, k, a, *q, *g;

    v = gShadowPlane;
    v.vy = 0x1000 / gShadowPlane.vy;
    r.vx = 0;
    r.vy = 0;
    r.vz = 0;
    RotMatrix(&r, &m);
    q = actor->model->meshes;
    n = *q++;
    while (--n != -1) {
        e = (VertGroup *)*q++;
        groups = e->count;
        g = &e->prims;
        g += 5;             /* e->data */
        while (--groups != -1) {
            k = *g++;
            k &= 0xFFFF;
            do {
                a = verts[1] * v.vy;
                verts[0] += (a * v.vx) >> 12;
                verts[2] += (a * v.vz) >> 12;
                verts[1] = 0;
                verts += 4;
            } while (--k);
        }
        c = *g++;
        g++;
        while (--c != -1) {
            k = *g++;
            g++;
            g++;
            do {
                a = verts[1] * v.vy;
                verts[0] += (a * v.vx) >> 12;
                verts[2] += (a * v.vz) >> 12;
                verts[1] = 0;
                verts += 4;
            } while (--k);
        }
    }
}

/* Go through the actor's lists of faces. */
void shadowDrawActor(Actor *actor, u32 *ot) {
    PrimList *prims;
    s32 *h = actor->model->meshes;
    s32 i, j, n, m;

    gShadowUnused = 0;
    n = *h;
    for (i = 0; i < n; i++) {
        actorMeshPrims(actor, i, &prims);
        m = *(s32 *)prims;
        prims = (PrimList *)((s32 *)prims + 1);
        for (j = 0; j < m; j++) {
            switch ((s16)prims->type) {
            case 0x24:
                shadowActorTriangles((u8 *)gVertBuffer, prims->count, prims->data, ot);
                break;
            case 0x2C:
                shadowActorQuads((u8 *)gVertBuffer, prims->count, prims->data, ot);
                break;
            }
            prims++;
        }
    }
}

/* Shadow of an actor's triangles. */
void shadowActorTriangles(u8 *v, s16 n, ActorFT3 *f, void *ot) {
    s32 unused[6]; /* FAKE: unused stack slot */
    u8 buf[0x100];
    s32 otz, flg, x;
    POLY_F3 *p = (POLY_F3 *)gPacket;
    s32 i;
    s32 k = 0;
    s32 w, t;
    s16 a, b, c;

    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    for (i = n; i != 0; i--, f++) {
        w = f->v01;
        a = (s16)w >> 1;
        b = w >> 17;
        c = f->v2;
        if (a < 0) {
            gte_ldv0(buf + ((k + a) & 0xF8));
        } else {
            gte_ldv0(v + a);
        }
        if (b < 0) {
            t = b + 0x8;
            gte_ldv1(buf + ((k + t) & 0xF8));
        } else {
            gte_ldv1(v + b);
        }
        if (c < 0) {
            t = c + 0x10;
            gte_ldv2(buf + ((k + t) & 0xF8));
        } else {
            gte_ldv2(v + c);
        }
        gte_rtpt();
        gte_stv012c(buf + (k & 0xF8));
        k += 0x20;
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0)
            continue;
        gte_stflg(&flg);
        if (flg < 0)
            continue;
        gte_avsz3();
        gte_stotz(&otz);
        otz >>= gDepthShift;
        SLOT(x);
        gte_stsxy3(&p->x0, &p->x1, &p->x2);
        *(u32 *)&p->r0 = 0x20202020;
        {
            u32 *q = (u32 *)((otz << 2) + (u32)ot);

            *(u32 *)p = (*q & 0xFFFFFF) | 0x4000000;
            *q = (u32)p & 0xFFFFFF;
        }
        p++;
    }
    gPacket = (u8 *)p;
}

/* Shadow of an actor's quads. */
void shadowActorQuads(u8 *v, s16 n, ActorFT4 *f, void *ot) {
    s32 unused[8]; /* FAKE: unused stack slot */
    DVECTOR sxy[3];
    u8 buf[0x100];
    s32 otz, flg, x;
    POLY_F4 *p = (POLY_F4 *)gPacket;
    s32 i;
    s32 k = 0;
    s32 w, t;
    u32 w2;
    s16 a, b, c, d;

    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    for (i = n; i != 0; i--, f++) {
        w = f->v01;
        w2 = f->v23;
        c = w2;
        a = (s16)w >> 1;
        b = w >> 17;
        if (a < 0) {
            gte_ldv0(buf + ((k + a) & 0xF8));
        } else {
            gte_ldv0(v + a);
        }
        if (b < 0) {
            t = b + 0x8;
            gte_ldv1(buf + ((k + t) & 0xF8));
        } else {
            gte_ldv1(v + b);
        }
        if (c < 0) {
            t = c + 0x10;
            gte_ldv2(buf + ((k + t) & 0xF8));
        } else {
            gte_ldv2(v + c);
        }
        gte_rtpt();
        gte_stv012c(buf + (k & 0xF8));
        d = w2 >> 16;
        gte_nclip();
        gte_stopz(&otz);
        gte_stsxy3c(sxy);
        if (d < 0) {
            t = d + 0x18;
            gte_ldv0(buf + ((k + t) & 0xF8));
        } else {
            gte_ldv0(v + d);
        }
        gte_rtps();
        gte_stv0(buf + ((k + 0x18) & 0xF8));
        k += 0x20;
        gte_nclip();
        if (otz <= 0) {
            gte_stopz(&otz);
            if (otz > 0)
                continue;
        }
        gte_stflg(&flg);
        if (flg < 0)
            continue;
        gte_avsz3();
        gte_stotz(&otz);
        otz >>= gDepthShift;
        SLOT(x);
        *(u32 *)&p->x0 = *(u32 *)&sxy[0];
        *(u32 *)&p->x1 = *(u32 *)&sxy[1];
        *(u32 *)&p->x2 = *(u32 *)&sxy[2];
        gte_stsxy(&p->x3);
        *(u32 *)&p->r0 = 0x28202020;
        {
            u32 *q = (u32 *)((otz << 2) + (u32)ot);

            *(u32 *)p = (*q & 0xFFFFFF) | 0x5000000;
            *q = (u32)p & 0xFFFFFF;
        }
        p++;
    }
    gPacket = (u8 *)p;
}

/* The shadow of held model n: flatten its vertices, then draw. */
void shadowOfWeapon(Actor *actor, s32 n, u32 *ot) {
    MATRIX m, k;
    VECTOR v = gShadowPlane;
    VECTOR r;
    SVECTOR *a;
    MATRIX *matrix;
    s32 g, i;
    SVECTOR *s, *d, *sv;
    HeldItem *e;
    Model *model;
    s32 t, p, q2;

    v.vy = 0x1000 / gShadowPlane.vy;
    model = actor->held[n].model;
    if (model != 0) {
        e = &actor->held[n];
        d = gVertBuffer;
        i = model->nverts;
        sv = s = model->verts;
        RotMatrixZYX_gte(&e->rot, &m);
        actorGetPoint(actor, e->bone, (s32 *)&a, &matrix);
        m.t[0] = a->vx + (e->x >> 12);
        m.t[1] = a->vy + (e->y >> 12);
        m.t[2] = a->vz + (e->z >> 12);
        CompMatrix(matrix, &m, &k);
        SetRotMatrix(&k);
        SetTransMatrix(&k);
        while (--i != -1) {
            RotTrans(s, &r, &g);
            t = r.vy * v.vy;
            p = (t * v.vx) >> 12;
            d->vx = p + r.vx;
            q2 = (t * v.vz) >> 12;
            d->vz = r.vz + q2;
            d->vy = 0;
            s++;
            d++;
        }
        model->verts = gVertBuffer;
        SetRotMatrix(gCameraMatrix);
        SetTransMatrix(gCameraMatrix);
        shadowDrawModel(model, ot);
        model->verts = sv;
    }
}

/* Go through a model's lists of faces. */
void shadowDrawModel(Model *model, u32 *ot) {
    PrimList *prims;
    s32 n, t;
    s32 unused[2]; /* FAKE: unused stack slot */

    if (model->flags == 0) {
        prims = (PrimList *)model->prims;
        t = (s32)model->verts;
        gShadowModelH26 = (s16)model->depth;
        n = *(s32 *)prims;
        prims = (PrimList *)((s32 *)prims + 1);
        while (n != 0) {
            switch (prims->type) {
            case 0x34:
                shadowModelTriangles((SVECTOR *)t, prims->count, prims->data, ot);
                break;
            case 0x3C:
                shadowModelQuads((SVECTOR *)t, prims->count, prims->data, ot);
                break;
            }
            prims++;
            n--;
        }
    }
}

/* Shadow of a model's triangles. */
void shadowModelTriangles(SVECTOR *v, u16 n, ModelGT3 *f, void *ot) {
    SVECTOR a[3];
    s32 unused[0xC]; /* FAKE: unused stack slot */
    s32 flg, otz, x, i;
    POLY_F3 *p;
    s16 d = gShadowModelH26;

    if (gPacket + n * 0x20 > gPacketEnd)
        return;
    p = (POLY_F3 *)gPacket;
    for (i = n; i != 0; i--, f++) {
        a[0] = v[f->i0];
        a[1] = v[f->i1];
        a[2] = v[f->i2];
        gte_ldv3(&a[0], &a[1], &a[2]);
        gte_rtpt();
        gte_stflg(&flg);
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0)
            continue;
        if (flg < 0)
            continue;
        gte_stsxy3_f3(p);
        gte_avsz3();
        gte_stotz(&otz);
        otz >>= gDepthShift;
        SLOT(x);
        setPolyF3(p);
        setRGB0(p, 0x20, 0x20, 0x20);
        AddPrim(&((s32 *)ot)[otz] + d, p);
        p++;
    }
    gPacket = (u8 *)p;
}

/* Shadow of a model's quads. */
void shadowModelQuads(SVECTOR *v, u16 n, ModelGT4 *f, void *ot) {
    SVECTOR a[4];
    s32 unused[0xC]; /* FAKE: unused stack slot */
    s32 flg, otz, x, i;
    POLY_F4 *p;
    s16 d = gShadowModelH26;

    if (gPacket + n * 0x24 > gPacketEnd)
        return;
    p = (POLY_F4 *)gPacket;
    for (i = n; i != 0; i--, f++) {
        a[0] = v[f->i[0]];
        a[1] = v[f->i[1]];
        a[2] = v[f->i[2]];
        a[3] = v[f->i[3]];
        gte_ldv3(&a[0], &a[1], &a[2]);
        gte_rtpt();
        gte_stflg(&flg);
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0)
            continue;
        if (flg < 0)
            continue;
        gte_stsxy3_f3(p);
        gte_avsz3();
        gte_stotz(&otz);
        otz >>= gDepthShift;
        SLOT(x);
        gte_ldv0(&a[3]);
        gte_rtps();
        gte_stsxy(&p->x3);
        setPolyF4(p);
        setRGB0(p, 0x20, 0x20, 0x20);
        AddPrim(&((s32 *)ot)[otz] + d, p);
        p++;
    }
    gPacket = (u8 *)p;
}
