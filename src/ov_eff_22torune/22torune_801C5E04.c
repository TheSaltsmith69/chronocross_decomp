#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_JUMP = 0x100,   /* generater: g */
};

typedef struct {
    s32 x, y, z;
    u8 padC[0x10];
    BattleChar *target;   /* 0x1C */
} Ob;
typedef struct {
    u8 pad0[0x1A];
    s16 target, parentTarget;      /* 0x1A */
} Gl;
typedef struct {
    s32 x, y, z;
    u8 padC[0x10];
    BattleChar *target;   /* 0x1C */
    u8 pad20[0x30];
    SVECTOR scale;        /* 0x50 */
    u8 pad58[0x4];
    SVECTOR rot;          /* 0x5C */
} Tk;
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
} Tri_t4;
typedef struct {
    u16 uv0, clut, uv1, tpage;
    u8 pad8[0x14];
} Cell_t4;
typedef struct {
    u8 pad0[0x6];
    u16 a;
    u8 pad8[0x2];
    u16 b;
    u8 padC[0x4];
    u16 idx[4];
} Quad;

void taskDrawNothing(void);
extern Gl *gTimelineNow;
extern u8 gEffectCommands[];
extern u16 gPaintDepth;
extern s32 gPaintX;
extern s32 gPaintZ;
extern s32 gPaintMode;

void commandJump(Tk *p);
void groundPaintModel(Obj *model, u8 *ground, s32 mode, s32 x, s32 z);
void groundPaintVertex(s32 a0, s32 a1, SVECTOR *a2, Cell_t4 *a3, u8 *a4, u8 *a5);
void groundPaintFT3(SVECTOR *verts, u16 count, Tri_t4 *tri, Cell_t4 *grid);
void groundPaintFT4(SVECTOR *verts, u16 count, Quad *q, u8 *grid);
void groundPaintGT3(SVECTOR *verts, s32 count, u8 *tri, u8 *grid);
void groundPaintGT4(SVECTOR *verts, u16 count, u8 *quad, u8 *grid);
void groundPaintByName(s32 name, s32 x, s32 z);
void programStart(void);
void programFrame(void);
void programEnd(void);
BattleChar *targetOrFirst(s32 a0);

/* Effect message handler. */
s32 programMain(s32 mode, EffectMsg *a) {
    s32 ret;
    Resource *e;

    switch (mode) {
    case EFC_JUMP:
        e = resourceFind(0xA, 0x706D756A);
        if (e != 0) {
            void *w = resourceData(e);
            BattleChar *ac = lookupTarget(gTimelineNow->parentTarget);
            Actor *k = ac->actor;
            Ob *o;

            actorStartMotion(k, 8, 0x20);
            o = genMakeParticle(w);
            o->x = k->pos.vx << 4;
            o->y = k->pos.vy << 4;
            o->z = k->pos.vz << 4;
            o->target = ac;
            taskSetFunc(o, commandJump);
            taskSetDraw(o, taskDrawNothing);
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
        ret = effectCommand(2, a);
        break;
    default:
        ret = effectCommand(mode, a);
        break;
    }
    return ret;
}

/* Task of a particle that carries a target: the target gets its place, turn and size. On its last frame the target
 * lands, turned as it stood, plays its script 0x80, and the particles "hit1" and "hit2" are made. */
void commandJump(Tk *p) {
    MATRIX a, b;
    SVECTOR c, d;
    Resource *res;
    BattleChar *who = p->target;
    Actor *actor = who->actor;

    actor->pos.vx = p->x >> 4;
    actor->pos.vy = p->y >> 4;
    actor->pos.vz = p->z >> 4;
    actor->rot.vx = p->rot.vx;
    actor->rot.vy = p->rot.vy;
    actor->rot.vz = p->rot.vz;
    actor->scale.vx = p->scale.vx;
    actor->scale.vy = p->scale.vy;
    actor->scale.vz = p->scale.vz;
    if ((u8)particleIsLastFrame((Particle *)p) != 0) {
        charPlace(&b, 3, 0);
        charPlace(&a, 4, 0);
        c.vx = b.t[0];
        c.vy = b.t[1];
        c.vz = b.t[2];
        d.vx = a.t[0];
        d.vy = a.t[1];
        d.vz = a.t[2];
        actor = who->actor;
        actor->rot.vy = -ratan2(c.vz - (actor->pos.vz >> 12), c.vx - (actor->pos.vx >> 12)) - 0x400;
        actor->rot.vx = 0;
        actor->rot.vz = 0;
        actor->scale.vx = 0x1000;
        actor->scale.vy = 0x1000;
        actor->scale.vz = 0x1000;
        actor->pos.vy = 0;
        scriptStart(who->actor, who->motion = 0x80, 7);
        res = resourceFind(0xA, 0x31746968);
        if (res != 0) {
            s32 *t = genMakeParticle(resourceData(res));
            t[0] = actor->pos.vx << 4;
            t[1] = actor->pos.vy << 4;
            t[2] = actor->pos.vz << 4;
        }
        res = resourceFind(0xA, 0x32746968);
        if (res != 0) {
            s32 *t = genMakeParticle(resourceData(res));
            t[0] = actor->pos.vx << 4;
            t[1] = actor->pos.vy << 4;
            t[2] = actor->pos.vz << 4;
        }
    }
    particleTask((Particle *)p);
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
            groundPaintFT3(verts, c->arg, (Tri_t4 *)c->data, (Cell_t4 *)*(s32 *)(ground + 8));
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
void groundPaintVertex(s32 a0, s32 a1, SVECTOR *a2, Cell_t4 *a3, u8 *a4, u8 *a5) {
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
void groundPaintFT3(SVECTOR *verts, u16 count, Tri_t4 *tri, Cell_t4 *grid) {
    SVECTOR v[3];
    u8 unused[0x30];
    s32 ox = gPaintX;
    s32 oz = gPaintZ;
    s32 cx, cz;
    Cell_t4 *cell;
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
    Cell_t4 *cell;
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
        cell = (Cell_t4 *)(grid + (cx + -cz * 10) * 28);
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
    Cell_t4 *cell;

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
            cell = (Cell_t4 *)(grid + (cx + -cz * 10) * 0x1C);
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
    Cell_t4 *cell;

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
        cell = (Cell_t4 *)(grid + (cx + -cz * 10) * 0x1C);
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

/* Start: add the commands and start the script. */
void programStart(void) {
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

/* Nothing to do every frame. */
void programFrame(void) {
    u8 unused[16];
}

/* End: take the commands away. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
}

/* Target n - 13 (as charPlace counts them), or the first one. Never used. */
BattleChar *targetOrFirst(s32 a0) {
    BattleChar *target;
    if (a0 != 13) {
        if (a0 >= 14) {
            if (a0 < 22) {
                a0 -= 13;
                goto call;
            }
        }
    }
    a0 = 0;
call:
    target = lookupTarget(a0);
    if (target == 0) {
        target = lookupTarget(0);
    }
    return target;
}
