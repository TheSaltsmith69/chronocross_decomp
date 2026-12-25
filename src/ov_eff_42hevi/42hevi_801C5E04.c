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
} Tk;
typedef struct {
    u8 pad0[0x30];
    SVECTOR corners[4];
} Bx;
typedef struct {
    u16 type, arg;
    s32 data;
} Cmd;
typedef struct {
    Cmd *list;
    SVECTOR *work;
    u8 pad8[0x1E];
    u16 h;
} Obj;
typedef struct {
    s32 c;
    u8 uv0[2];
    u16 clut;
    u8 uv1[2];
    u16 tpage;
    u8 uv2[2];
    u16 i2, i0, i1;
} Tri;
typedef struct {
    u16 uv0, clut, uv1, tpage;
    u8 pad8[0x14];
} Cell;
typedef struct {
    u8 pad0[0x6];
    u16 a;
    u8 pad8[0x2];
    u16 b;
    u8 padC[0x4];
    u16 idx[4];
} Quad;
typedef struct {
    u8 code, pad1, who, part;
} Op;
typedef struct {
    u8 r0, g0, b0, c0, r1, g1, b1, c1, r2, g2, b2, c2;
    u8 padC[0xA];
    u16 i2, i0, i1;
} G3;
typedef struct {
    s32 prims;
    SVECTOR *verts;
    s32 normals;          /* 0x08 */
    G3 *faces;            /* 0x0C */
    u8 pad10[0x4];
    u16 nverts, nfaces;      /* 0x14 */
} Ms;
typedef struct {
    s16 code, pad2;
    u16 funcLow, funcHigh;
} Op2;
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
} F4;
typedef struct {
    u8 t0, t1, t2, len, r0, g0, b0, code;
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
} Fl;
typedef struct {
    u8 t0, t1, t2, len;
    u32 code0, code1;
} Dm;
typedef struct {
    s16 left, duration;
} Ev;

extern RECT gHoleRect; /* part of the ground that is left out */
extern u8 gEffectCommands[];
extern Ground *gGround;
extern Ms *gMortarModel; /* "suri": the ground bowl */
extern Ms *gMortarModel2;
extern u16 gPaintDepth;
extern s32 gPaintX;
extern s32 gPaintZ;
extern s32 gPaintMode;
extern Particle *gRing;

void groundPaintModel(Obj *model, u8 *ground, s32 mode, s32 x, s32 z);
void groundPaintVertex(s32 a0, s32 a1, SVECTOR *a2, Cell *a3, u8 *a4, u8 *a5);
void groundPaintFT3(SVECTOR *verts, u16 count, Tri *tri, Cell *grid);
void groundPaintFT4(SVECTOR *verts, u16 count, Quad *q, u8 *grid);
void groundPaintGT3(SVECTOR *verts, s32 count, u8 *tri, u8 *grid);
void groundPaintGT4(SVECTOR *verts, u16 count, u8 *quad, u8 *grid);
void groundPaintByName(s32 name, s32 x, s32 z);
void particleCrushTarget(Particle *particle);
void particleCopyColor(u8 *particle);
void programStart(void);
void programFrame(void);
void screenNegativeWipe(s32 mode, u8 *msg);
void screenNegativeWipeTask(Ev *e);
void riseAgainTask(Tk *t);
void programEnd(void);

/* Effect entry: start, every frame, end and the commands of the effect's script. */
s32 programMain(s32 msg, EffectMsg *a) {
    EffectMsg *m = a;
    s32 res;
    MATRIX e, e2;
    SVECTOR v, w;
    BattleChar *o, *o2;
    Actor *q, *q2;
    Tk *t;
    s32 i, j;
    Resource *n;
    Particle *s;
    Bx *b;

    switch (msg) {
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
            s = genMakeParticle(resourceData(n));
            b = resourceData(s->res);
            s->x += ((b->corners[0].vx - b->corners[1].vx) / 2) << 16;
            s->z -= ((b->corners[2].vz - b->corners[3].vz) / 2) << 16;
            s->x &= 0xFC000000;
            s->z &= 0xFC000000;
            groundPaintByName(0x61766832, s->x >> 16, s->z >> 16);
            groundPaintByName(0x62766832, s->x >> 16, s->z >> 16);
            groundPaintByName(0x63766832, s->x >> 16, s->z >> 16);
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
        res = effectCommand(2, a);
        break;
    default:
        res = effectCommand(msg, a);
        break;
    }
    return res;
}

/* Run an object's command list: a count, then 8-byte commands; types 0x24/0x2C/0x34/0x3C are
 * drawn by their handlers with the object's work area and ctx->+8. */
void groundPaintModel(Obj *model, u8 *ground, s32 mode, s32 x, s32 z) {
    Cmd *c;
    SVECTOR *verts;
    s32 count;
    u8 unused[8];

    c = model->list;
    gPaintX = x;
    gPaintMode = mode;
    gPaintDepth = model->h;
    gPaintZ = z;
    verts = model->work;
    count = *(s32 *)c;
    c = (Cmd *)((s32 *)c + 1);
    for (; count != 0; c++, count--) {
        switch (c->type) {
        case 0x24:
            groundPaintFT3(verts, c->arg, (Tri *)c->data, (Cell *)*(s32 *)(ground + 8));
            break;
        case 0x2C:
            groundPaintFT4(verts, c->arg, (Quad *)c->data, (u8 *)*(s32 *)(ground + 8));
            break;
        case 0x34:
            groundPaintGT3(verts, c->arg, (u8 *)c->data, (u8 *)*(s32 *)(ground + 8));
            break;
        case 0x3C:
            groundPaintGT4(verts, c->arg, (u8 *)c->data, (u8 *)*(s32 *)(ground + 8));
            break;
        }
    }
}

/* Texture coordinates and colour of a vertex from the ground cell it lies in. */
void groundPaintVertex(s32 a0, s32 a1, SVECTOR *a2, Cell *a3, u8 *a4, u8 *a5) {
    s32 u0, v0, u1, v1, r0, g0, b0, r1, g1, b1;
    s32 dx, dy, x, z, uv;
    u8 u, v;
    u16 v2;
    s32 mode = gPaintMode;

    a0 <<= 10;
    a1 <<= 10;
    x = a2->vx - a0;
    z = a1 - a2->vz;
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
    u0 = (((((u8 *)a3)[0+8] - ((u8 *)a3)[0]) * dy) >> 12) + ((u8 *)a3)[0];
    v0 = (((((u8 *)a3)[1+8] - ((u8 *)a3)[1]) * dy) >> 12) + ((u8 *)a3)[1];
    u1 = (((((u8 *)a3)[4+6] - ((u8 *)a3)[4]) * dy) >> 12) + ((u8 *)a3)[4];
    v1 = (((((u8 *)a3)[5+6] - ((u8 *)a3)[5]) * dy) >> 12) + ((u8 *)a3)[5];
    r0 = (((((u8 *)a3)[12+8] - ((u8 *)a3)[12]) * dy) >> 12) + ((u8 *)a3)[12];
    g0 = (((((u8 *)a3)[13+8] - ((u8 *)a3)[13]) * dy) >> 12) + ((u8 *)a3)[13];
    b0 = (((((u8 *)a3)[14+8] - ((u8 *)a3)[14]) * dy) >> 12) + ((u8 *)a3)[14];
    r1 = (((((u8 *)a3)[16+8] - ((u8 *)a3)[16]) * dy) >> 12) + ((u8 *)a3)[16];
    g1 = (((((u8 *)a3)[17+8] - ((u8 *)a3)[17]) * dy) >> 12) + ((u8 *)a3)[17];
    b1 = (((((u8 *)a3)[18+8] - ((u8 *)a3)[18]) * dy) >> 12) + ((u8 *)a3)[18];
    switch (mode) {
    case 1:
        a5[0] = (((r1 - r0) * dx) >> 12) + r0;
        a5[1] = (((g1 - g0) * dx) >> 12) + g0;
        a5[2] = (((b1 - b0) * dx) >> 12) + b0;
        break;
    case 2:
        if (a5[0] == 0x80 && a5[1] == 0x80 && a5[2] == 0x80) {
            a5[0] = (((r1 - r0) * dx) >> 12) + r0;
            a5[1] = (((g1 - g0) * dx) >> 12) + g0;
            a5[2] = (((b1 - b0) * dx) >> 12) + b0;
        }
        break;
    }
    u = (((u1 - u0) * dx) >> 12) + u0;
    v = (((v1 - v0) * dx) >> 12) + v0;
    v2 = v;
    v2 <<= 8;
    v2 |= u;
    *(u16 *)a4 = v2;
}

/* Offsets each triangle's vertices onto the grid, finds the grid cell under its centroid and
   sets up its three corners and texture page from that cell. */
void groundPaintFT3(SVECTOR *verts, u16 count, Tri *tri, Cell *grid) {
    SVECTOR v[3];
    u8 unused[0x30];
    s32 ox = gPaintX;
    s32 oz = gPaintZ;
    s32 cx, cz;
    Cell *cell;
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
        groundPaintVertex(cx, cz, &v[0], cell, tri->uv0, (u8 *)tri);
        groundPaintVertex(cx, cz, &v[1], cell, tri->uv1, (u8 *)tri);
        groundPaintVertex(cx, cz, &v[2], cell, tri->uv2, (u8 *)tri);
        tri->clut = cell->clut;
        tri->tpage = cell->tpage;
        tri++;
    }
}

/* Draw `count` quads: fetch the four vertices, shift them by the global offsets, find the grid
 * cell of their centre and draw each corner against that cell. */
void groundPaintFT4(SVECTOR *verts, u16 count, Quad *q, u8 *grid) {
    SVECTOR v[4];
    u8 unused[48];
    s32 ox;
    s32 oz;
    s32 cx;
    s32 cz;
    Cell *cell;
    s32 n;

    ox = gPaintX;
    oz = gPaintZ;
    for (n = count; n != 0; n--, q++) {
        v[0] = verts[q->idx[0]];
        v[1] = verts[q->idx[1]];
        v[2] = verts[q->idx[2]];
        v[3] = verts[q->idx[3]];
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
        cell = (Cell *)(grid + (cx + -cz * 10) * 28);
        groundPaintVertex(cx, cz, &v[0], cell, (u8 *)q + 4, (u8 *)q);
        groundPaintVertex(cx, cz, &v[1], cell, (u8 *)q + 8, (u8 *)q);
        groundPaintVertex(cx, cz, &v[2], cell, (u8 *)q + 0xC, (u8 *)q);
        groundPaintVertex(cx, cz, &v[3], cell, (u8 *)q + 0xE, (u8 *)q);
        q->a = cell->clut;
        q->b = cell->tpage;
    }
}

/* For each triangle, fetch its three vertices, offset them into grid space, find the grid
 * cell of the centroid and let groundPaintVertex fit each vertex to that cell. */
void groundPaintGT3(SVECTOR *verts, s32 count, u8 *tri, u8 *grid) {
    s32 ox = gPaintX;
    s32 oz = gPaintZ;
    SVECTOR v[3];
    u8 unused[48];
    s32 cx, cz;
    Cell *cell;

    count &= 0xFFFF;
    if (count != 0) {
        do {
            v[0] = verts[*(u16 *)(tri + 0x18)];
            v[1] = verts[*(u16 *)(tri + 0x1A)];
            v[2] = verts[*(u16 *)(tri + 0x16)];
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
            cell = (Cell *)(grid + (cx + -cz * 10) * 0x1C);
            groundPaintVertex(cx, cz, &v[0], cell, (u8 *)(s32 *)(tri + 0xC), (u8 *)(s32 *)tri);
            groundPaintVertex(cx, cz, &v[1], cell, (u8 *)(s32 *)(tri + 0x10), (u8 *)(s32 *)(tri + 4));
            groundPaintVertex(cx, cz, &v[2], cell, (u8 *)(s32 *)(tri + 0x14), (u8 *)(s32 *)(tri + 8));
            count--;
            *(u16 *)(tri + 0xE) = cell->clut;
            *(u16 *)(tri + 0x12) = cell->tpage;
            tri += 0x1C;
        } while (count != 0);
    }
}

/* For each quad: fetch its 4 corners, shift into grid space, find the grid cell of the centre
   and project each corner through that cell; cache two of the cell's values in the quad. */
void groundPaintGT4(SVECTOR *verts, u16 count, u8 *quad, u8 *grid) {
    SVECTOR v0, v1, v2, v3;
    u8 unused[48];
    s32 ox, oz;
    s32 n;
    s32 cx, cz;
    Cell *cell;

    ox = gPaintX;
    oz = gPaintZ;
    n = count;
    while (n != 0) {
        v0 = verts[*(u16 *)(quad + 0x1C)];
        v1 = verts[*(u16 *)(quad + 0x1E)];
        v2 = verts[*(u16 *)(quad + 0x20)];
        v3 = verts[*(u16 *)(quad + 0x22)];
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
        cell = (Cell *)(grid + (cx + -cz * 10) * 0x1C);
        groundPaintVertex(cx, cz, &v0, cell, quad + 0x10, quad);
        groundPaintVertex(cx, cz, &v1, cell, quad + 0x14, quad + 4);
        groundPaintVertex(cx, cz, &v2, cell, quad + 0x18, quad + 8);
        groundPaintVertex(cx, cz, &v3, cell, quad + 0x1A, quad + 0xC);
        n--;
        *(u16 *)(quad + 0x12) = cell->clut;
        *(u16 *)(quad + 0x16) = cell->tpage;
        quad += 0x24;
    }
}

/* Give the model called name the look of the battle ground. */
void groundPaintByName(s32 name, s32 x, s32 z) {
    Resource *ground;
    Obj *model;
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
    Op *p;
    Actor *actor;
    Ms *m;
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
        r = *(s16 *)((u8 *)actor + 0x1F6) / 6;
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
void particleCopyColor(u8 *particle) {
    particleTask((Particle *)particle);
    *(u16 *)(particle + 0x68) = (u16) *(u16 *)((u8 *)gRing + 0x68);
    *(u16 *)(particle + 0x6A) = (u16) *(u16 *)((u8 *)gRing + 0x6A);
    *(u16 *)(particle + 0x6C) = (u16) *(u16 *)((u8 *)gRing + 0x6C);
    *(s32 *)(particle + 0x74) = (s32) *(s32 *)((u8 *)gRing + 0x74);
}

/* Start: get the ground and the mortar ready, attach the functions of this effect to its particles and add the
 * commands. */
void programStart(void) {
    Op2 *o;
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
    Ms *m;
    G3 *d, *s;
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
void screenNegativeWipe(s32 mode, u8 *msg) {
    Ev *wipe;

    wipe = taskAllocMust(4, screenNegativeWipeTask);
    wipe->left = (u16) *(u16 *)(msg + 4);
    wipe->duration = (u16) *(u16 *)(msg + 4);
}

/* As screenNegativeTask, but the negative grows down from the top of the screen. */
void screenNegativeWipeTask(Ev *e) {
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
        F4 *p;
        Fl *q;
        Dm *t;
        DR_MOVE *s;
        p = (F4 *)gPacket;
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
        q = (Fl *)gPacket;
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
        t = (Dm *)gPacket;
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
        t = (Dm *)gPacket;
        gPacket = (u8 *)(t + 1);
        t->len = 2;
        t->code0 = 0xE6000001;
        t->code1 = 0;
        AddPrim(ot, t);
    }
}

/* The target gets its height and place back; the dents in the ground go away. */
void riseAgainTask(Tk *t) {
    SVECTOR u, v;
    s32 unused[8];
    Actor *actor;
    s16 r;
    s32 i;
    BattleChar *who;
    Ms *m;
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
