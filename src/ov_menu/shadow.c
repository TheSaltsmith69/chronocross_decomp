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
    MATRIX matrix;
    VECTOR v;
    VECTOR unused;
    VertGroup *group;
    s32 n, groups, left, k, height, *mesh, *g;

    v = gShadowPlane;
    v.vy = 0x1000 / gShadowPlane.vy;
    r.vx = 0;
    r.vy = 0;
    r.vz = 0;
    RotMatrix(&r, &matrix);
    mesh = actor->model->meshes;
    n = *mesh++;
    while (--n != -1) {
        group = (VertGroup *)*mesh++;
        groups = group->count;
        g = &group->prims;
        g += 5;             /* group->data */
        while (--groups != -1) {
            k = *g++;
            k &= 0xFFFF;
            do {
                height = verts[1] * v.vy;
                verts[0] += (height * v.vx) >> 12;
                verts[2] += (height * v.vz) >> 12;
                verts[1] = 0;
                verts += 4;
            } while (--k);
        }
        left = *g++;
        g++;
        while (--left != -1) {
            k = *g++;
            g++;
            g++;
            do {
                height = verts[1] * v.vy;
                verts[0] += (height * v.vx) >> 12;
                verts[2] += (height * v.vz) >> 12;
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
    s32 i, j, n, nlists;

    gShadowUnused = 0;
    n = *h;
    for (i = 0; i < n; i++) {
        actorMeshPrims(actor, i, &prims);
        nlists = *(s32 *)prims;
        prims = (PrimList *)((s32 *)prims + 1);
        for (j = 0; j < nlists; j++) {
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
void shadowActorTriangles(u8 *v, s16 n, ActorFT3 *face, void *ot) {
    s32 unused[6]; /* FAKE: unused stack slot */
    u8 buf[0x100];
    s32 otz, flg, x;
    POLY_F3 *poly = (POLY_F3 *)gPacket;
    s32 i;
    s32 k = 0;
    s32 w, t;
    s16 index0, b, index2;

    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    for (i = n; i != 0; i--, face++) {
        w = face->v01;
        index0 = (s16)w >> 1;
        b = w >> 17;
        index2 = face->v2;
        if (index0 < 0) {
            gte_ldv0(buf + ((k + index0) & 0xF8));
        } else {
            gte_ldv0(v + index0);
        }
        if (b < 0) {
            t = b + 0x8;
            gte_ldv1(buf + ((k + t) & 0xF8));
        } else {
            gte_ldv1(v + b);
        }
        if (index2 < 0) {
            t = index2 + 0x10;
            gte_ldv2(buf + ((k + t) & 0xF8));
        } else {
            gte_ldv2(v + index2);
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
        gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
        *(u32 *)&poly->r0 = 0x20202020;
        {
            u32 *otEntry = (u32 *)((otz << 2) + (u32)ot);

            *(u32 *)poly = (*otEntry & 0xFFFFFF) | 0x4000000;
            *otEntry = (u32)poly & 0xFFFFFF;
        }
        poly++;
    }
    gPacket = (u8 *)poly;
}

/* Shadow of an actor's quads. */
void shadowActorQuads(u8 *v, s16 n, ActorFT4 *face, void *ot) {
    s32 unused[8]; /* FAKE: unused stack slot */
    DVECTOR sxy[3];
    u8 buf[0x100];
    s32 otz, flg, x;
    POLY_F4 *poly = (POLY_F4 *)gPacket;
    s32 i;
    s32 k = 0;
    s32 w, t;
    u32 lastTwo;
    s16 index0, b, index2, index3;

    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    for (i = n; i != 0; i--, face++) {
        w = face->v01;
        lastTwo = face->v23;
        index2 = lastTwo;
        index0 = (s16)w >> 1;
        b = w >> 17;
        if (index0 < 0) {
            gte_ldv0(buf + ((k + index0) & 0xF8));
        } else {
            gte_ldv0(v + index0);
        }
        if (b < 0) {
            t = b + 0x8;
            gte_ldv1(buf + ((k + t) & 0xF8));
        } else {
            gte_ldv1(v + b);
        }
        if (index2 < 0) {
            t = index2 + 0x10;
            gte_ldv2(buf + ((k + t) & 0xF8));
        } else {
            gte_ldv2(v + index2);
        }
        gte_rtpt();
        gte_stv012c(buf + (k & 0xF8));
        index3 = lastTwo >> 16;
        gte_nclip();
        gte_stopz(&otz);
        gte_stsxy3c(sxy);
        if (index3 < 0) {
            t = index3 + 0x18;
            gte_ldv0(buf + ((k + t) & 0xF8));
        } else {
            gte_ldv0(v + index3);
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
        *(u32 *)&poly->x0 = *(u32 *)&sxy[0];
        *(u32 *)&poly->x1 = *(u32 *)&sxy[1];
        *(u32 *)&poly->x2 = *(u32 *)&sxy[2];
        gte_stsxy(&poly->x3);
        *(u32 *)&poly->r0 = 0x28202020;
        {
            u32 *otEntry = (u32 *)((otz << 2) + (u32)ot);

            *(u32 *)poly = (*otEntry & 0xFFFFFF) | 0x5000000;
            *otEntry = (u32)poly & 0xFFFFFF;
        }
        poly++;
    }
    gPacket = (u8 *)poly;
}

/* The shadow of held model n: flatten its vertices, then draw. */
void shadowOfWeapon(Actor *actor, s32 n, u32 *ot) {
    MATRIX itemMatrix, whole;
    VECTOR v = gShadowPlane;
    VECTOR r;
    SVECTOR *bonePoint;
    MATRIX *matrix;
    s32 g, i;
    SVECTOR *src, *dst, *oldVerts;
    HeldItem *item;
    Model *model;
    s32 t, shiftX, shiftZ;

    v.vy = 0x1000 / gShadowPlane.vy;
    model = actor->held[n].model;
    if (model != 0) {
        item = &actor->held[n];
        dst = gVertBuffer;
        i = model->nverts;
        oldVerts = src = model->verts;
        RotMatrixZYX_gte(&item->rot, &itemMatrix);
        actorGetPoint(actor, item->bone, (s32 *)&bonePoint, &matrix);
        itemMatrix.t[0] = bonePoint->vx + (item->x >> 12);
        itemMatrix.t[1] = bonePoint->vy + (item->y >> 12);
        itemMatrix.t[2] = bonePoint->vz + (item->z >> 12);
        CompMatrix(matrix, &itemMatrix, &whole);
        SetRotMatrix(&whole);
        SetTransMatrix(&whole);
        while (--i != -1) {
            RotTrans(src, &r, &g);
            t = r.vy * v.vy;
            shiftX = (t * v.vx) >> 12;
            dst->vx = shiftX + r.vx;
            shiftZ = (t * v.vz) >> 12;
            dst->vz = r.vz + shiftZ;
            dst->vy = 0;
            src++;
            dst++;
        }
        model->verts = gVertBuffer;
        SetRotMatrix(gCameraMatrix);
        SetTransMatrix(gCameraMatrix);
        shadowDrawModel(model, ot);
        model->verts = oldVerts;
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
void shadowModelTriangles(SVECTOR *v, u16 n, ModelGT3 *face, void *ot) {
    SVECTOR corners[3];
    s32 unused[0xC]; /* FAKE: unused stack slot */
    s32 flg, otz, x, i;
    POLY_F3 *poly;
    s16 depth = gShadowModelH26;

    if (gPacket + n * 0x20 > gPacketEnd)
        return;
    poly = (POLY_F3 *)gPacket;
    for (i = n; i != 0; i--, face++) {
        corners[0] = v[face->i0];
        corners[1] = v[face->i1];
        corners[2] = v[face->i2];
        gte_ldv3(&corners[0], &corners[1], &corners[2]);
        gte_rtpt();
        gte_stflg(&flg);
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0)
            continue;
        if (flg < 0)
            continue;
        gte_stsxy3_f3(poly);
        gte_avsz3();
        gte_stotz(&otz);
        otz >>= gDepthShift;
        SLOT(x);
        setPolyF3(poly);
        setRGB0(poly, 0x20, 0x20, 0x20);
        AddPrim(&((s32 *)ot)[otz] + depth, poly);
        poly++;
    }
    gPacket = (u8 *)poly;
}

/* Shadow of a model's quads. */
void shadowModelQuads(SVECTOR *v, u16 n, ModelGT4 *face, void *ot) {
    SVECTOR corners[4];
    s32 unused[0xC]; /* FAKE: unused stack slot */
    s32 flg, otz, x, i;
    POLY_F4 *poly;
    s16 depth = gShadowModelH26;

    if (gPacket + n * 0x24 > gPacketEnd)
        return;
    poly = (POLY_F4 *)gPacket;
    for (i = n; i != 0; i--, face++) {
        corners[0] = v[face->i[0]];
        corners[1] = v[face->i[1]];
        corners[2] = v[face->i[2]];
        corners[3] = v[face->i[3]];
        gte_ldv3(&corners[0], &corners[1], &corners[2]);
        gte_rtpt();
        gte_stflg(&flg);
        gte_nclip();
        gte_stopz(&otz);
        if (otz <= 0)
            continue;
        if (flg < 0)
            continue;
        gte_stsxy3_f3(poly);
        gte_avsz3();
        gte_stotz(&otz);
        otz >>= gDepthShift;
        SLOT(x);
        gte_ldv0(&corners[3]);
        gte_rtps();
        gte_stsxy(&poly->x3);
        setPolyF4(poly);
        setRGB0(poly, 0x20, 0x20, 0x20);
        AddPrim(&((s32 *)ot)[otz] + depth, poly);
        poly++;
    }
    gPacket = (u8 *)poly;
}
