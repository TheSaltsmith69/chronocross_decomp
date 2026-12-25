#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_BG_CTD_READ = 0x100,              /* s file number */
    EFC_BG_PRD_READ = 0x101,              /* s file number */
    EFC_BG_PRD_OPEN = 0x102,              /* s file number */
    EFC_RING_OPEN = 0x103,
    EFC_RING_CLOSE_DEBUG = 0x104,
    EFC_RING_CLOSE_HIDE = 0x105,
    EFC_TARGET_GURUGURU = 0x106,          /* s kaiten_vec, s kaiten_gra, s gravity, s velocity, s rot_x, s rot_y, s
                                             rot_z, s motion_speed, s kaiten_vec_zurasi */
    EFC_TARGET_GURUGURU_RETURN = 0x107,
};

typedef struct {
    s16 t, dur, scaleFrom, scaleTo, ang, vel, acc, padE;
    s32 riseAccel, riseSpeed, radius; /* 0x10 */
    s16 cx, cy, cz, pad22;
    SVECTOR rot;
    BattleChar *o;
} Wk;
typedef struct {
    u8 pad0[0x94];
    s32 drawFlags, mixWith;   /* 0x94 */
    s16 mixTime, mixSpeed;     /* 0x9C */
} Tk;
typedef struct Nd {
    struct Nd *next;
    u32 prev;
} Nd;
typedef struct {
    u32 next, name;
    u32 type : 6;
    u32 inFile : 1;
    u32 pointer : 1;
    u32 owner : 6;
    u32 rest : 18;
} Hd;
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
    s32 f0;
    u8 uv0[2];
    u16 clut;
    u8 uv1[2];
    u16 tpage;
    u8 uv2[2];
    u16 i2, i0, i1;
} Tri;
typedef struct {
    u16 f0, clut, f4, tpage;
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

extern SVECTOR gHoleRect; /* part of the ground that is left out */
extern Ground *gGround;
extern s32 gPictureBuffer;
extern u8 gEffectCommands[];
extern Nd *gGroundBlock;
extern Tk *gMixTask;
extern Particle *gRing;
extern Model *gHoleModel;
extern Model *gHoleModel2;
extern s32 gHoleResource2;
extern u16 gPaintDepth;
extern s32 gPaintX;
extern s32 gPaintZ;
extern s32 gPaintMode;

void particleMixTask(s16 *a0);
void groundPaintModel(Obj *model, u8 *ground, s32 mode, s32 x, s32 z);
void groundPaintVertex(s32 a0, s32 a1, SVECTOR *a2, Cell *a3, u8 *a4, u8 *a5);
void groundPaintFT3(SVECTOR *verts, u16 count, Tri *tri, Cell *grid);
void groundPaintFT4(SVECTOR *verts, u16 count, Quad *q, u8 *grid);
void groundPaintGT3(SVECTOR *verts, s32 count, u8 *tri, u8 *grid);
void groundPaintGT4(SVECTOR *verts, u16 count, u8 *quad, u8 *grid);
void particleCopyColor(Particle *particle);
void groundPaintByName(s32 name, s32 x, s32 z);
void programStart(void);
void returnTask(Wk *wk);
void whirlTask(Wk *o);
void programFrame(void);
void programEnd(void);

/* Effect entry: start, every frame, end and the commands of the effect's script. */
s32 programMain(s32 mode, EffectMsg *a) {
    s32 ret;
    s32 unused[8];
    SVECTOR pos;
    EffectMsg *q = a;
    s32 i;

    switch (mode) {
    case EFC_TARGET_GURUGURU: {
        BattleChar *o;
        Wk *w;
        Actor *m;

        i = 0;
        pos.vx = 0;
        pos.vy = 0;
        pos.vz = 0;
        while ((o = lookupTarget(i++)) != 0) {
            w = taskAllocMust(0x30, whirlTask);
            w->t = 0;
            w->dur = q->h[2];
            w->o = o;
            w->scaleFrom = 0x1000;
            w->scaleTo = 0x200;
            m = o->actor;
            w->cx = pos.vx;
            w->cy = pos.vy;
            w->cz = pos.vz;
            w->ang = ratan2((m->pos.vz >> 12) - pos.vz, (m->pos.vx >> 12) - pos.vx);
            w->radius = SquareRoot0((m->pos.vz >> 12) * (m->pos.vz >> 12) + (m->pos.vx >> 12) * (m->pos.vx >> 12));
            w->vel = -q->h[4];
            w->vel = -q->h[12] * i;
            w->acc = -q->h[5];
            w->riseAccel = q->h[6];
            w->riseSpeed = q->h[7];
            w->rot.vx = q->h[8];
            w->rot.vy = q->h[9];
            w->rot.vz = q->h[10];
            actorStartMotion(m, 8, q->h[11]);
            whirlTask(w);
        }
        break;
    }
    case EFC_TARGET_GURUGURU_RETURN: {
        BattleChar *o;
        Wk *w;
        Actor *m;
        s32 j = 0;

        while ((o = lookupTarget(j++)) != 0) {
            w = taskAllocMust(0x30, returnTask);
            w->t = 0;
            w->dur = q->h[2];
            w->o = o;
            w->scaleFrom = 0x200;
            w->scaleTo = 0x1000;
            m = o->actor;
            w->cx = m->pos.vx >> 12;
            w->cy = m->pos.vy >> 12;
            w->cz = m->pos.vz >> 12;
            w->rot.vx = m->rot.vx;
            w->rot.vy = m->rot.vy;
            w->rot.vz = m->rot.vz;
            returnTask(w);
        }
        break;
    }
    case EFC_RING_CLOSE_HIDE:
        if (gGround != 0) {
            gGround = 0;
        }
        taskEndAllOf(particleCopyColor);
        if (gMixTask != 0) {
            taskFree(gMixTask);
            gMixTask = 0;
        }
        break;
    case EFC_RING_CLOSE_DEBUG:
        if (gMixTask != 0) {
            gMixTask->mixWith = gHoleResource2;
            gMixTask->mixSpeed = 0;
            gMixTask->mixTime = 0;
            gMixTask->drawFlags |= 2;
        } else {
            Resource *e = resourceFind(0xA, 0x616B7579);
            Tk *t;

            genKill(e);
            t = genMakeParticle(resourceData(e));
            taskSetFunc(t, particleCopyColor);
            gMixTask = t;
            gRing = genNextParticle(0, resourceFind(0xA, 0x676E6972));
        }
        {
            Ground *m = resourceData(resourceFind(0x13, 0));
            gGround = m;
            m->flags |= 1;
        }
        groundPaintByName(0x72616E61, 0, 0);
        break;
    case EFC_RING_OPEN: {
        Wk *w = taskAllocMust(4, particleMixTask);
        w->t = 0;
        w->dur = a->h[2];
        break;
    }
    case EFC_BG_CTD_READ:
        gPictureBuffer = (s32)sectorBufferAlloc(0x20, 0);
        fileSetDirectory(0xB);
        imagesLoadFile(a->h[4] * 3 + 2, (SectorBuffer *)gPictureBuffer, 0, 0, 0, 0, 0, 0, 0);
        break;
    case EFC_BG_PRD_READ: {
        Ground *m = gGround;
        if (m != 0) {
            gGround = 0;
            m->flags &= 0xFFFE;
        }
        taskEndAllOf(particleCopyColor);
        if (gMixTask != 0) {
            taskFree(gMixTask);
            gMixTask = 0;
        }
        fileClose(gGroundFile);
        memFree(gGroundFile);
        gGroundBlock = (Nd *)((u8 *)gGroundFile - 8);
        gGroundBlock = gGroundBlock->next;
        fileSetDirectory(0xB);
        memAllocAt(fileSize(a->h[4] * 3 + 3), gGroundFile);
        fileLoad(a->h[4] * 3 + 3, gGroundFile, 0);
        break;
    }
    case EFC_BG_PRD_OPEN: {
        Hd *h;
        u32 n;

        fileOpen(gGroundFile);
        fileUseAll(gGroundFile);
        fileDropAfterDraw(gGroundFile);
        fileMakeAll(gGroundFile);
        h = (Hd *)((((gGroundBlock->prev & 0x1FFFFF) << 2) | 0x80000000) + 8);
        n = memSize(h);
        if (n >= 0x11) {
            h = (Hd *)memAllocAt(n, h);
            memClear(h, 0xC);
            resourceInit((Resource *)h);
            h->name = 0x6C6C6966;
            h->type = 7;
            h->pointer = 1;
            resourceAdd((Resource *)h, 0);
            h->owner = ((Hd *)gGroundFile)->type;
        }
        if (gPictureBuffer != 0) {
            memFree((void *)gPictureBuffer);
        }
        break;
    }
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

/* Task: turn the shape of the floor slowly into the one with the hole. */
void particleMixTask(s16 *a0) {
    s32 s;
    if (a0[1] != 0) {
        s = (a0[0] << 12) / a0[1];
    }
    a0[0] += gFrames;
    if (a0[1] < a0[0]) {
        s = 0x1000;
        taskFree(a0);
    }
    if (gMixTask != 0) {
        gMixTask->mixWith = gHoleResource2;
        gMixTask->mixSpeed = 0;
        gMixTask->mixTime = s;
        gMixTask->drawFlags |= 2;
    }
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

/* Task of a particle that always has the color of the particle "ring", until its last frame. */
void particleCopyColor(Particle *particle) {
    if (!(particleIsLastFrame(particle) & 0xFF)) {
        particleTask(particle);
        *(u16 *)((u8 *)particle + 0x68) = (u16) *(u16 *)((u8 *)gRing + 0x68);
        *(u16 *)((u8 *)particle + 0x6A) = (u16) *(u16 *)((u8 *)gRing + 0x6A);
        *(u16 *)((u8 *)particle + 0x6C) = (u16) *(u16 *)((u8 *)gRing + 0x6C);
        *(s32 *)((u8 *)particle + 0x74) = (s32) *(s32 *)((u8 *)gRing + 0x74);
        return;
    }
    particleTask(particle);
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

/* Start: make the floor with the hole ("ana2") round, find the ground and the particles "yuka" and "ring". No pause. */
void programStart(void) {
    s32 unused[8];
    s32 i, e, r;
    Model *model;

    gPauseAllowed = 0;
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    groundPaintByName(0x72616E61, 0, 0);
    gHoleModel = resourceData(resourceFind(0xE, 0x72616E61));
    e = (s32)resourceFind(0xE, 0x32616E61);
    gHoleResource2 = e;
    model = resourceData((Resource *)e);
    gHoleModel2 = model;
    for (i = 0; i != model->nverts; i++) {
        SVECTOR *v = &model->verts[i];
        r = ratan2(v->vz, v->vx);
        if (SquareRoot0(v->vz * v->vz + v->vx * v->vx) < 0x1000) {
            s32 t, u;
            t = rcos(r) << 12;
            v->vx = t / 4096;
            u = rsin(r) << 12;
            v->vz = u / 4096;
        }
    }
    {
        Ground *q = resourceData(resourceFind(0x13, 0));
        gGround = q;
        q->flags |= 1;
    }
    if (gMixTask == 0) {
        e = (s32)resourceFind(0xA, 0x616B7579);
        genKill((Resource *)e);
        e = (s32)genMakeParticle(resourceData((Resource *)e));
        taskSetFunc((void *)e, particleCopyColor);
        gMixTask = (Tk *)e;
    }
    gRing = genNextParticle(0, resourceFind(0xA, 0x676E6972));
}

/* Bring a character back to its place in the battle, turning it to where it looked from. */
void returnTask(Wk *wk) {
    SVECTOR cur, pos, rot;
    MATRIX m1, m0;
    SVECTOR a, b;
    Actor *actor;
    BattleChar *who;
    SVECTOR *q, *r;

    if (gFrames != 0) {
        who = wk->o;
        actor = who->actor;
        charPlace(&m0, 3, 0);
        charPlace(&m1, 4, 0);
        a.vx = m0.t[0];
        a.vy = m0.t[1];
        a.vz = m0.t[2];
        b.vx = m1.t[0];
        b.vy = m1.t[1];
        b.vz = m1.t[2];
        rot.vy = -ratan2(a.vz - (actor->pos.vz >> 12), a.vx - (actor->pos.vx >> 12)) - 0x400;
        rot.vx = 0;
        rot.vz = 0;
        if (wk->dur != 0) {
        q = &wk->rot;
        r = &rot;
        cur.vx = q->vx + (r->vx - q->vx) * wk->t / wk->dur;
        cur.vy = q->vy + (r->vy - q->vy) * wk->t / wk->dur;
        cur.vz = q->vz + (r->vz - q->vz) * wk->t / wk->dur;
        cur.vx = actor->pos.vx >> 12;
        cur.vy = actor->pos.vy >> 12;
        cur.vz = actor->pos.vz >> 12;
        q = &cur;
        r = &who->pos;
        pos.vx = q->vx + (r->vx - q->vx) * wk->t / wk->dur;
        pos.vy = q->vy + (r->vy - q->vy) * wk->t / wk->dur;
        pos.vz = q->vz + (r->vz - q->vz) * wk->t / wk->dur;
        }
        wk->t += gFrames;
        if (wk->t > wk->dur) {
            cur = rot;
            pos = who->pos;
            taskFree(wk);
        }
        actor->pos.vx = pos.vx << 12;
        actor->pos.vy = pos.vy << 12;
        actor->pos.vz = pos.vz << 12;
        actor->rot.vy = cur.vy;
        actor->rot.vx = actor->rot.vz = 0;
    }
}

/* Orbit task: shrink the radius over the task's lifetime, spin and sink the model for
 * each elapsed tick, then place it on the circle around (cx, cz).
 * Note: with dur == 0 and the task still alive, the original uses r unset (stale $s2). */
void whirlTask(Wk *o) {
    Actor *actor;
    s32 r;
    s32 i;
    s16 n;

    if (gFrames != 0) {
        actor = o->o->actor;
        if (o->dur != 0) {
            r = o->radius - o->radius * o->t / o->dur;
        }
        o->t += gFrames;
        if (o->dur < o->t) {
            r = 0;
            taskFree(o);
        }
        n = gFrames;
        for (i = 0; i != n; i++) {
            o->ang += o->vel >> 4;
            o->vel += o->acc;
            actor->pos.vy -= o->riseSpeed << 6;
            o->riseSpeed += o->riseAccel;
            actor->rot.vx += o->rot.vx;
            actor->rot.vy += o->rot.vy;
            actor->rot.vz += o->rot.vz;
        }
        actor->pos.vx = r * rcos(o->ang);
        actor->pos.vx += o->cx << 12;
        actor->pos.vz = r * rsin(o->ang);
        actor->pos.vz += o->cz << 12;
    }
}

/* Every frame: draw the ground with a hole. */
void programFrame(void) {
    SVECTOR v;
    if (gGround != NULL) {
        v = gHoleRect;
        SetRotMatrix(gCameraMatrix);
        SetTransMatrix(gCameraMatrix);
        groundDrawWithHole((Ground *)gGround, gOt, (s16 *)&v);
    }
}

/* End: the ground is drawn as usual again; pausing is allowed again. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
    if (gGround != NULL) {
        gGround->flags = (u16) (gGround->flags & 0xFFFE);
    }
    taskEndAllOf(particleCopyColor);
    gPauseAllowed = 1;
}
