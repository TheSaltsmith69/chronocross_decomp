#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_ANA = 0x100,
    EFC_NEGAPOSI = 0x101,       /* does nothing any more: screenNegativeWipe is still here, but not called */
    EFC_RELEASE = 0x102,
    EFC_PETANKO_RETURN = 0x103,
};

typedef struct {
    s16 time, duration, scaleFrom, scaleTo, x, y, z, padE;
    BattleChar *target;   /* 0x10 */
} RiseAgain;
typedef struct {
    u8 pad0[0x30];
    SVECTOR corners[4];
} GroundBox;
typedef struct {
    u8 code, pad1, who, part;
} PlaceCommand;
typedef struct {
    u8 r0, g0, b0, c0, r1, g1, b1, c1, r2, g2, b2, c2;
    u8 padC[0xA];
    u16 i2, i0, i1;
} MortarFace;
typedef struct {
    s32 prims;
    SVECTOR *verts;
    s32 normals;          /* 0x08 */
    MortarFace *faces;            /* 0x0C */
    u8 pad10[0x4];
    u16 nverts, nfaces;      /* 0x14 */
} Mortar;
typedef struct {
    s16 code, pad2;
    u16 funcLow, funcHigh;
} CallCommand;
typedef struct {
    u8 t0, t1, t2, len, r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad2;
} PolyFT4;
typedef struct {
    u8 t0, t1, t2, len, r0, g0, b0, code;
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
} PolyF4;
typedef struct {
    u8 t0, t1, t2, len;
    u32 code0, code1;
} TextureWindowPacket;
typedef struct {
    s16 left, duration;
} NegativeWipe;

extern RECT gHoleRect; /* part of the ground that is left out */
extern u8 gEffectCommands[];
extern Ground *gGround;
extern Mortar *gMortarModel; /* "suri": the ground bowl */
extern Mortar *gMortarModel2;
extern u16 gPaintDepth;
extern s32 gPaintX;
extern s32 gPaintZ;
extern s32 gPaintMode;
extern Particle *gRing;

void groundPaintModel(Model *model, Ground *ground, s32 mode, s32 x, s32 z);
void groundPaintVertex(s32 cx, s32 cz, SVECTOR *vert, GroundCell *cell, u8 *uv_out, CVECTOR *c);
void groundPaintFT3(SVECTOR *verts, u16 count, ModelFT3 *tri, GroundCell *grid);
void groundPaintFT4(SVECTOR *verts, u16 count, ModelFT4 *q, GroundCell *grid);
void groundPaintGT3(SVECTOR *verts, u16 count, ModelGT3 *tri, GroundCell *grid);
void groundPaintGT4(SVECTOR *verts, u16 count, ModelGT4 *quad, GroundCell *grid);
void groundPaintByName(s32 name, s32 x, s32 z);
void particleCrushTarget(Particle *particle);
void particleCopyColor(Particle *particle);
void programStart(void);
void programFrame(void);
void screenNegativeWipe(s32 mode, EffectMsg *msg);
void screenNegativeWipeTask(NegativeWipe *e);
void riseAgainTask(RiseAgain *t);
void programEnd(void);

/* Effect entry: start, every frame, end and the commands of the effect's script. */
s32 programMain(s32 mode, EffectMsg *msg) {
    EffectMsg *m = msg;
    s32 res;
    MATRIX e, e2;
    SVECTOR v, w;
    BattleChar *o, *o2;
    Actor *q, *q2;
    RiseAgain *t;
    s32 i, j;
    Resource *n;
    Particle *particle;
    GroundBox *b;

    switch (mode) {
    case EFC_PETANKO_RETURN:
        i = 0;
        while ((o = lookupTarget(i++)) != 0) {
            t = taskAllocMust(0x14, riseAgainTask);
            t->time = 0;
            t->duration = m->u[2];
            t->target = o;
            q = o->actor;
            q->flags |= 0x200;
            t->scaleFrom = q->scale.vy;
            t->scaleTo = 0x1000;
            t->x = q->pos.vx >> 12;
            t->y = q->pos.vy >> 12;
            t->z = q->pos.vz >> 12;
            riseAgainTask(t);
        }
        break;
    case EFC_RELEASE:
        charPlace(&e2, 3, 0);
        charPlace(&e, 4, 0);
        v.vx = 0;
        v.vy = 0;
        v.vz = 0;
        w.vx = e.t[0];
        w.vy = e.t[1];
        w.vz = e.t[2];
        j = 0;
        while ((o2 = lookupTarget(j++)) != 0) {
            q2 = o2->actor;
            q2->rot.vy = 0xC00;
            q2->scale.vy = 0x1000;
            q2->pos.vx = o2->pos.vx << 12;
            q2->pos.vy = o2->pos.vy << 12;
            q2->pos.vz = o2->pos.vz << 12;
            q2->flags |= 0x200;
        }
        break;
    case EFC_NEGAPOSI:
        break;
    case EFC_ANA:
        n = resourceFind(0xA, 0x30616E61);
        if (n != 0) {
            particle = genMakeParticle(resourceData(n));
            b = resourceData(particle->res);
            particle->x += ((b->corners[0].vx - b->corners[1].vx) / 2) << 16;
            particle->z -= ((b->corners[2].vz - b->corners[3].vz) / 2) << 16;
            particle->x &= 0xFC000000;
            particle->z &= 0xFC000000;
            groundPaintByName(0x61766832, particle->x >> 16, particle->z >> 16);
            groundPaintByName(0x62766832, particle->x >> 16, particle->z >> 16);
            groundPaintByName(0x63766832, particle->x >> 16, particle->z >> 16);
        }
        break;
    case 0:
        programStart();
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        res = effectCommand(2, msg);
        break;
    default:
        res = effectCommand(mode, msg);
        break;
    }
    return res;
}

/* Run an object's command list: a count, then 8-byte commands; types 0x24/0x2C/0x34/0x3C are
 * drawn by their handlers with the object's work area and ctx->+8. */
void groundPaintModel(Model *model, Ground *ground, s32 mode, s32 x, s32 z) {
    PrimList *prims;
    SVECTOR *verts;
    s32 count;
    u8 unused[8];

    prims = (PrimList *)model->prims;
    gPaintX = x;
    gPaintMode = mode;
    gPaintDepth = model->depth;
    gPaintZ = z;
    verts = model->verts;
    count = *(s32 *)prims;
    prims = (PrimList *)((s32 *)prims + 1);
    for (; count != 0; prims++, count--) {
        switch (prims->type) {
        case 0x24:
            groundPaintFT3(verts, prims->count, prims->data, ground->cells);
            break;
        case 0x2C:
            groundPaintFT4(verts, prims->count, prims->data, ground->cells);
            break;
        case 0x34:
            groundPaintGT3(verts, prims->count, prims->data, ground->cells);
            break;
        case 0x3C:
            groundPaintGT4(verts, prims->count, prims->data, ground->cells);
            break;
        }
    }
}

/* Texture coordinates and colour of a vertex from the ground cell it lies in. */
void groundPaintVertex(s32 cx, s32 cz, SVECTOR *vert, GroundCell *cell, u8 *uv_out, CVECTOR *c) {
    s32 u0, v0, u1, v1, r0, g0, b0, r1, g1, b1;
    s32 dx, dy, x, z;
    u8 u, v;
    u16 v2;
    s32 mode = gPaintMode;

    cx <<= 10;
    cz <<= 10;
    x = vert->vx - cx;
    z = cz - vert->vz;
    if (x == 0) {
        dx = 0;
    } else {
        dx = (x << 12) >> 10;
    }
    if (z == 0) {
        dy = 0;
    } else {
        dy = (z << 12) >> 10;
    }
    u0 = (((cell->uv2[0] - cell->uv0[0]) * dy) >> 12) + cell->uv0[0];
    v0 = (((cell->uv2[1] - cell->uv0[1]) * dy) >> 12) + cell->uv0[1];
    u1 = (((cell->uv3[0] - cell->uv1[0]) * dy) >> 12) + cell->uv1[0];
    v1 = (((cell->uv3[1] - cell->uv1[1]) * dy) >> 12) + cell->uv1[1];
    r0 = (((cell->c[2].r - cell->c[0].r) * dy) >> 12) + cell->c[0].r;
    g0 = (((cell->c[2].g - cell->c[0].g) * dy) >> 12) + cell->c[0].g;
    b0 = (((cell->c[2].b - cell->c[0].b) * dy) >> 12) + cell->c[0].b;
    r1 = (((cell->c[3].r - cell->c[1].r) * dy) >> 12) + cell->c[1].r;
    g1 = (((cell->c[3].g - cell->c[1].g) * dy) >> 12) + cell->c[1].g;
    b1 = (((cell->c[3].b - cell->c[1].b) * dy) >> 12) + cell->c[1].b;
    switch (mode) {
    case 1:
        c->r = (((r1 - r0) * dx) >> 12) + r0;
        c->g = (((g1 - g0) * dx) >> 12) + g0;
        c->b = (((b1 - b0) * dx) >> 12) + b0;
        break;
    case 2:
        if (c->r == 0x80 && c->g == 0x80 && c->b == 0x80) {
            c->r = (((r1 - r0) * dx) >> 12) + r0;
            c->g = (((g1 - g0) * dx) >> 12) + g0;
            c->b = (((b1 - b0) * dx) >> 12) + b0;
        }
        break;
    }
    u = (((u1 - u0) * dx) >> 12) + u0;
    v = (((v1 - v0) * dx) >> 12) + v0;
    v2 = v;
    v2 <<= 8;
    v2 |= u;
    *(u16 *)uv_out = v2;
}

/* Offsets each triangle's vertices onto the grid, finds the grid cell under its centroid and
   sets up its three corners and texture page from that cell. */
void groundPaintFT3(SVECTOR *verts, u16 count, ModelFT3 *tri, GroundCell *grid) {
    SVECTOR v[3];
    u8 unused[0x30];
    s32 ox = gPaintX;
    s32 oz = gPaintZ;
    s32 cx, cz;
    GroundCell *cell;
    s32 n;

    for (n = count; n != 0; n--) {
        v[0] = verts[tri->i0];
        v[1] = verts[tri->i1];
        v[2] = verts[tri->i2];
        v[0].vx += 0x1400;
        v[0].vz -= 0x1400;
        v[1].vx += 0x1400;
        v[1].vz -= 0x1400;
        v[2].vx += 0x1400;
        v[2].vz -= 0x1400;
        v[0].vx += ox;
        v[0].vz += oz;
        v[1].vx += ox;
        v[1].vz += oz;
        v[2].vx += ox;
        v[2].vz += oz;
        cx = (v[0].vx + v[1].vx + v[2].vx) / 3072;
        cz = (v[0].vz + v[1].vz + v[2].vz) / 3072;
        cell = &grid[cx + -cz * 10];
        groundPaintVertex(cx, cz, &v[0], cell, tri->uv0, &tri->c);
        groundPaintVertex(cx, cz, &v[1], cell, tri->uv1, &tri->c);
        groundPaintVertex(cx, cz, &v[2], cell, tri->uv2, &tri->c);
        tri->clut = cell->clut;
        tri->tpage = cell->tpage;
        tri++;
    }
}

/* Draw `count` quads: fetch the four vertices, shift them by the global offsets, find the grid
 * cell of their centre and draw each corner against that cell. */
void groundPaintFT4(SVECTOR *verts, u16 count, ModelFT4 *q, GroundCell *grid) {
    SVECTOR v[4];
    u8 unused[48];
    s32 ox;
    s32 oz;
    s32 cx;
    s32 cz;
    GroundCell *cell;
    s32 n;

    ox = gPaintX;
    oz = gPaintZ;
    for (n = count; n != 0; n--, q++) {
        v[0] = verts[q->i[0]];
        v[1] = verts[q->i[1]];
        v[2] = verts[q->i[2]];
        v[3] = verts[q->i[3]];
        v[0].vx += 0x1400;
        v[0].vz -= 0x1400;
        v[1].vx += 0x1400;
        v[1].vz -= 0x1400;
        v[2].vx += 0x1400;
        v[2].vz -= 0x1400;
        v[3].vx += 0x1400;
        v[3].vz -= 0x1400;
        v[0].vx += ox;
        v[0].vz += oz;
        v[1].vx += ox;
        v[1].vz += oz;
        v[2].vx += ox;
        v[2].vz += oz;
        v[3].vx += ox;
        v[3].vz += oz;
        cx = (v[0].vx + v[1].vx + v[2].vx + v[3].vx) / 4096;
        cz = (v[0].vz + v[1].vz + v[2].vz + v[3].vz) / 4096;
        cell = &grid[cx + -cz * 10];
        groundPaintVertex(cx, cz, &v[0], cell, q->uv0, &q->c);
        groundPaintVertex(cx, cz, &v[1], cell, q->uv1, &q->c);
        groundPaintVertex(cx, cz, &v[2], cell, q->uv2, &q->c);
        groundPaintVertex(cx, cz, &v[3], cell, q->uv3, &q->c);
        q->clut = cell->clut;
        q->tpage = cell->tpage;
    }
}

/* For each triangle, fetch its three vertices, offset them into grid space, find the grid
 * cell of the centroid and let groundPaintVertex fit each vertex to that cell. */
void groundPaintGT3(SVECTOR *verts, u16 count, ModelGT3 *tri, GroundCell *grid) {
    s32 ox = gPaintX;
    s32 oz = gPaintZ;
    SVECTOR v[3];
    u8 unused[48];
    s32 cx, cz;
    s32 n;
    GroundCell *cell;

    for (n = count; n != 0; n--) {
        v[0] = verts[tri->i0];
        v[1] = verts[tri->i1];
        v[2] = verts[tri->i2];
        v[0].vx += 0x1400;
        v[0].vz -= 0x1400;
        v[1].vx += 0x1400;
        v[1].vz -= 0x1400;
        v[2].vx += 0x1400;
        v[2].vz -= 0x1400;
        v[0].vx += ox;
        v[0].vz += oz;
        v[1].vx += ox;
        v[1].vz += oz;
        v[2].vx += ox;
        v[2].vz += oz;
        cx = (v[0].vx + v[1].vx + v[2].vx) / 3072;
        cz = (v[0].vz + v[1].vz + v[2].vz) / 3072;
        cell = &grid[cx + -cz * 10];
        groundPaintVertex(cx, cz, &v[0], cell, tri->uv0, &tri->c[0]);
        groundPaintVertex(cx, cz, &v[1], cell, tri->uv1, &tri->c[1]);
        groundPaintVertex(cx, cz, &v[2], cell, tri->uv2, &tri->c[2]);
        tri->clut = cell->clut;
        tri->tpage = cell->tpage;
        tri++;
    }
}

/* For each quad: fetch its 4 corners, shift into grid space, find the grid cell of the centre
   and project each corner through that cell; cache two of the cell's values in the quad. */
void groundPaintGT4(SVECTOR *verts, u16 count, ModelGT4 *quad, GroundCell *grid) {
    SVECTOR v0, v1, v2, v3;
    u8 unused[48];
    s32 ox, oz;
    s32 n;
    s32 cx, cz;
    GroundCell *cell;

    ox = gPaintX;
    oz = gPaintZ;
    n = count;
    while (n != 0) {
        v0 = verts[quad->i[0]];
        v1 = verts[quad->i[1]];
        v2 = verts[quad->i[2]];
        v3 = verts[quad->i[3]];
        v0.vx += 0x1400;
        v0.vz -= 0x1400;
        v1.vx += 0x1400;
        v1.vz -= 0x1400;
        v2.vx += 0x1400;
        v2.vz -= 0x1400;
        v3.vx += 0x1400;
        v3.vz -= 0x1400;
        v0.vx += ox;
        v0.vz += oz;
        v1.vx += ox;
        v1.vz += oz;
        v2.vx += ox;
        v2.vz += oz;
        v3.vx += ox;
        v3.vz += oz;
        cx = (v0.vx + v1.vx + v2.vx + v3.vx) / 4096;
        cz = (v0.vz + v1.vz + v2.vz + v3.vz) / 4096;
        cell = &grid[cx + -cz * 10];
        groundPaintVertex(cx, cz, &v0, cell, quad->uv0, &quad->c[0]);
        groundPaintVertex(cx, cz, &v1, cell, quad->uv1, &quad->c[1]);
        groundPaintVertex(cx, cz, &v2, cell, quad->uv2, &quad->c[2]);
        groundPaintVertex(cx, cz, &v3, cell, quad->uv3, &quad->c[3]);
        n--;
        quad->clut = cell->clut;
        quad->tpage = cell->tpage;
        quad++;
    }
}

/* Give the model called name the look of the battle ground. */
void groundPaintByName(s32 name, s32 x, s32 z) {
    Resource *ground;
    Model *model;
    Resource *res;

    ground = resourceFind(0x13, 0);
    res = resourceFind(0xE, name);
    if (res != 0) {
        model = resourceData(res);
        groundPaintModel(model, resourceData(ground), 2, x, z);
    }
}

/* The particle presses its target flat, and dents the ground around it. */
void particleCrushTarget(Particle *particle) {
    u8 buf[0x20];
    SVECTOR v;
    VECTOR a, b;
    PlaceCommand *p;
    Actor *actor;
    Mortar *m;
    SVECTOR *s;
    s32 i, d;
    u16 r;

    p = particleFindCommand(particle->gen->script, 0x39);
    if (p != 0) {
        actor = charPlace((MATRIX *)buf, p->who, p->part);
        if (actor != 0) {
            actor->flags &= ~0x200;
            actor->pos.vx = particle->x >> 4;
            actor->pos.vy = particle->y >> 4;
            actor->pos.vz = particle->z >> 4;
            actor->scale.vy = particle->scaleY;
        }
        v.vx = particle->x >> 16;
        v.vy = particle->y >> 16;
        v.vz = particle->z >> 16;
        r = actor->effectWidth / 6;
        m = gMortarModel;
        if (r > 0x800) {
            r = 0x800;
        }
        for (i = 0; i != m->nverts; i++) {
            s = &m->verts[i];
            a.vx = s->vx - v.vx;
            a.vz = s->vz - v.vz;
            Square0(&a, &b);
            d = r - SquareRoot0(b.vx + b.vz);
            if (d > 0) {
                d = v.vy * d / r;
                if (s->vy < d) {
                    s->vy = d;
                }
            }
        }
    }
}

/* Task of a particle that always has the color of the particle "ring". */
void particleCopyColor(Particle *particle) {
    particleTask(particle);
    particle->fineColor.v[0] = gRing->fineColor.v[0];
    particle->fineColor.v[1] = gRing->fineColor.v[1];
    particle->fineColor.v[2] = gRing->fineColor.v[2];
    *(s32 *)&particle->color = *(s32 *)&gRing->color;
}

/* Start: get the ground and the mortar ready, attach the functions of this effect to its particles and add the
 * commands. */
void programStart(void) {
    CallCommand *o;
    u32 f;

    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    groundPaintByName(0x69727573, 0, 0);
    groundPaintByName(0x32727573, 0, 0);
    gMortarModel = resourceData(resourceFind(0xE, 0x69727573));
    gMortarModel2 = resourceData(resourceFind(0xE, 0x32727573));
    gGround = resourceData(resourceFind(0x13, 0));
    gGround->flags |= 1;
    taskSetFunc(genMakeParticle(resourceData(resourceFind(0xA, 0x616B7579))), particleCopyColor);
    gRing = genNextParticle(0, resourceFind(0xA, 0x676E6972));
    f = (u32)particleCrushTarget;
    o = particleFindCommand((u8 *)((ParticleGen *)resourceData(resourceFind(0xA, 0x656C6F68)))->script, 0x48);
    if (o != 0) {
        o->funcLow = f;
        o->funcHigh = f >> 16;
    }
}

/* Every frame: draw the ground with a hole; the mortar gets brighter with its height. */
void programFrame(void) {
    RECT rect = gHoleRect;
    Mortar *m;
    MortarFace *d, *s;
    SVECTOR *v;
    s32 i, x;

    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    groundDrawWithHole((Ground *)gGround, gOt, (s16 *)&rect);
    m = gMortarModel;
    d = m->faces;
    s = gMortarModel2->faces;
    for (i = 0; i != m->nfaces; i++, d++, s++) {
        v = &m->verts[d->i0];
        x = s->r0 - (v->vy >> 2);
        if (x < 0) {
            x = 0;
        }
        d->r0 = x;
        x = s->g0 - (v->vy >> 2);
        if (x < 0) {
            x = 0;
        }
        d->g0 = x;
        x = s->b0 - (v->vy >> 2);
        if (x < 0) {
            x = 0;
        }
        d->b0 = x;
        v = &m->verts[d->i1];
        x = s->r1 - (v->vy >> 2);
        if (x < 0) {
            x = 0;
        }
        d->r1 = x;
        x = s->g1 - (v->vy >> 2);
        if (x < 0) {
            x = 0;
        }
        d->g1 = x;
        x = s->b1 - (v->vy >> 2);
        if (x < 0) {
            x = 0;
        }
        d->b1 = x;
        v = &m->verts[d->i2];
        x = s->r2 - (v->vy >> 2);
        if (x < 0) {
            x = 0;
        }
        d->r2 = x;
        x = s->g2 - (v->vy >> 2);
        if (x < 0) {
            x = 0;
        }
        d->g2 = x;
        x = s->b2 - (v->vy >> 2);
        if (x < 0) {
            x = 0;
        }
        d->b2 = x;
    }
}

/* Never used: starts screenNegativeWipeTask. */
void screenNegativeWipe(s32 mode, EffectMsg *msg) {
    NegativeWipe *wipe;

    wipe = taskAllocMust(4, screenNegativeWipeTask);
    wipe->left = msg->u[2];
    wipe->duration = msg->u[2];
}

/* As screenNegativeTask, but the negative grows down from the top of the screen. */
void screenNegativeWipeTask(NegativeWipe *e) {
    DISPENV d;
    RECT rect;
    u32 *ot = gOt;
    s32 i, m;

    GetDispEnv(&d);
    e->left -= gFrames;
    if (e->left < 0) {
        taskFree(e);
        return;
    }
    m = (e->duration - e->left) * d.disp.h / e->duration;
    for (i = 4; i >= 0; i--) {
        PolyFT4 *p;
        PolyF4 *q;
        TextureWindowPacket *t;
        DR_MOVE *s;
        p = (PolyFT4 *)gPacket;
        gPacket = (u8 *)(p + 1);
        SetPolyFT4(p);
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->code |= 2;
        p->u0 = 0;
        p->v0 = 0;
        p->u1 = 0x40;
        p->v1 = 0;
        p->u2 = 0;
        p->v2 = m;
        p->u3 = 0x40;
        p->v3 = m;
        p->x0 = i << 6;
        p->y0 = 0;
        p->x1 = (i + 1) << 6;
        p->y1 = 0;
        p->x2 = i << 6;
        p->y2 = m;
        p->x3 = (i + 1) << 6;
        p->y3 = m;
        p->tpage = (u16)GetTPage(2, 2, 0x1C0, 0x100);
        AddPrim(ot, p);
        q = (PolyF4 *)gPacket;
        gPacket = (u8 *)(q + 1);
        SetPolyF4(q);
        q->r0 = 0xFF;
        q->g0 = 0xFF;
        q->b0 = 0xFF;
        q->x0 = i << 6;
        q->y0 = 0;
        q->x1 = (i + 1) << 6;
        q->y1 = 0;
        q->x2 = i << 6;
        q->y2 = m;
        q->x3 = (i + 1) << 6;
        q->y3 = m;
        AddPrim(ot, q);
        t = (TextureWindowPacket *)gPacket;
        gPacket = (u8 *)(t + 1);
        t->len = 2;
        t->code0 = 0xE6000000;
        t->code1 = 0;
        AddPrim(ot, t);
        rect = d.disp;
        rect.w = 0x40;
        rect.x += i << 6;
        s = (DR_MOVE *)gPacket;
        gPacket = (u8 *)(s + 1);
        SetDrawMove(s, &rect, 0x1C0, d.disp.h);
        AddPrim(ot, s);
        t = (TextureWindowPacket *)gPacket;
        gPacket = (u8 *)(t + 1);
        t->len = 2;
        t->code0 = 0xE6000001;
        t->code1 = 0;
        AddPrim(ot, t);
    }
}

/* The target gets its height and place back; the dents in the ground go away. */
void riseAgainTask(RiseAgain *t) {
    SVECTOR u, v;
    s32 unused[8];
    Actor *actor;
    s16 r;
    s32 i;
    BattleChar *who;
    Mortar *m;
    SVECTOR *p;

    if (gFrames != 0) {
        who = t->target;
        actor = who->actor;
        if (t->duration != 0) {
            r = t->scaleFrom + (t->scaleTo - t->scaleFrom) * t->time / t->duration;
        }
        v.vx = actor->pos.vx >> 12;
        v.vy = actor->pos.vy >> 12;
        v.vz = actor->pos.vz >> 12;
        {
            SVECTOR *a = &v, *b = &who->pos;

            u.vx = a->vx + (b->vx - a->vx) * t->time / t->duration;
            u.vy = a->vy + (b->vy - a->vy) * t->time / t->duration;
            u.vz = a->vz + (b->vz - a->vz) * t->time / t->duration;
        }
        t->time += gFrames;
        if (t->duration < t->time) {
            u = who->pos;
            r = t->scaleTo;
            taskFree(t);
        }
        actor->scale.vy = r;
        actor->pos.vx = u.vx << 12;
        actor->pos.vy = u.vy << 12;
        actor->pos.vz = u.vz << 12;
        m = gMortarModel;
        for (i = 0; i != m->nverts; i++) {
            p = &m->verts[i];
            p->vy = p->vy * 0x6E / 128;
        }
    }
}

/* End: the ground is drawn as usual again; the targets get their size, place and shadow back. */
void programEnd(void) {
    MATRIX b;
    MATRIX a;
    SVECTOR s;
    SVECTOR v;
    s32 i;
    BattleChar *target;
    Actor *actor;

    toolsRemoveCommands(gEffectCommands);
    gGround->flags &= 0xFFFE;
    taskEndAllOf(particleCopyColor);
    charPlace(&a, 3, 0);
    charPlace(&b, 4, 0);
    s.vx = 0;
    s.vy = 0;
    s.vz = 0;
    v.vx = b.t[0];
    v.vy = b.t[1];
    v.vz = b.t[2];
    i = 0;
    while ((target = lookupTarget(i++)) != 0) {
        actor = target->actor;
        actor->scale.vy = 0x1000;
        actor->pos.vx = target->pos.vx << 12;
        actor->pos.vy = target->pos.vy << 12;
        actor->pos.vz = target->pos.vz << 12;
        actor->flags |= 0x200;
    }
}
