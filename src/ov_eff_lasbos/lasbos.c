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
} Whirl;
typedef struct {
    u8 pad0[0x94];
    s32 drawFlags, mixWith;   /* 0x94 */
    s16 mixTime, mixSpeed;     /* 0x9C */
} MixParticle;
typedef struct MemBlock {
    struct MemBlock *next;
    u32 prev;
} MemBlock;
typedef struct {
    u32 next, name;
    u32 type : 6;
    u32 inFile : 1;
    u32 pointer : 1;
    u32 owner : 6;
    u32 rest : 18;
} ResourceHead;

extern SVECTOR gHoleRect; /* part of the ground that is left out */
extern Ground *gGround;
extern s32 gPictureBuffer;
extern u8 gEffectCommands[];
extern MemBlock *gGroundBlock;
extern MixParticle *gMixTask;
extern Particle *gRing;
extern Model *gHoleModel;
extern Model *gHoleModel2;
extern s32 gHoleResource2;
extern u16 gPaintDepth;
extern s32 gPaintX;
extern s32 gPaintZ;
extern s32 gPaintMode;

void particleMixTask(s16 *task);
void groundPaintModel(Model *model, Ground *ground, s32 mode, s32 x, s32 z);
void groundPaintVertex(s32 cellX, s32 cellZ, SVECTOR *vert, GroundCell *cell, u8 *uv_out, CVECTOR *color);
void groundPaintFT3(SVECTOR *verts, u16 count, ModelFT3 *tri, GroundCell *grid);
void groundPaintFT4(SVECTOR *verts, u16 count, ModelFT4 *face, GroundCell *grid);
void groundPaintGT3(SVECTOR *verts, u16 count, ModelGT3 *tri, GroundCell *grid);
void groundPaintGT4(SVECTOR *verts, u16 count, ModelGT4 *quad, GroundCell *grid);
void particleCopyColor(Particle *particle);
void groundPaintByName(s32 name, s32 x, s32 z);
void programStart(void);
void returnTask(Whirl *whirl);
void whirlTask(Whirl *whirl);
void programFrame(void);
void programEnd(void);

/* Effect entry: start, every frame, end and the commands of the effect's script. */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;
    s32 unused[8];
    SVECTOR pos;
    EffectMsg *targetActor = msg;
    s32 i;

    switch (mode) {
    case EFC_TARGET_GURUGURU: {
        BattleChar *who;
        Whirl *w;
        Actor *actor;

        i = 0;
        pos.vx = 0;
        pos.vy = 0;
        pos.vz = 0;
        while ((who = lookupTarget(i++)) != 0) {
            w = taskAllocMust(0x30, whirlTask);
            w->t = 0;
            w->dur = targetActor->h[2];
            w->o = who;
            w->scaleFrom = 0x1000;
            w->scaleTo = 0x200;
            actor = who->actor;
            w->cx = pos.vx;
            w->cy = pos.vy;
            w->cz = pos.vz;
            w->ang = ratan2((actor->pos.vz >> 12) - pos.vz, (actor->pos.vx >> 12) - pos.vx);
            w->radius = SquareRoot0((actor->pos.vz >> 12) * (actor->pos.vz >> 12) + (actor->pos.vx >> 12) * (actor->pos.vx >> 12));
            w->vel = -targetActor->h[4];
            w->vel = -targetActor->h[12] * i;
            w->acc = -targetActor->h[5];
            w->riseAccel = targetActor->h[6];
            w->riseSpeed = targetActor->h[7];
            w->rot.vx = targetActor->h[8];
            w->rot.vy = targetActor->h[9];
            w->rot.vz = targetActor->h[10];
            actorStartMotion(actor, 8, targetActor->h[11]);
            whirlTask(w);
        }
        break;
    }
    case EFC_TARGET_GURUGURU_RETURN: {
        BattleChar *who;
        Whirl *w;
        Actor *actor;
        s32 j = 0;

        while ((who = lookupTarget(j++)) != 0) {
            w = taskAllocMust(0x30, returnTask);
            w->t = 0;
            w->dur = targetActor->h[2];
            w->o = who;
            w->scaleFrom = 0x200;
            w->scaleTo = 0x1000;
            actor = who->actor;
            w->cx = actor->pos.vx >> 12;
            w->cy = actor->pos.vy >> 12;
            w->cz = actor->pos.vz >> 12;
            w->rot.vx = actor->rot.vx;
            w->rot.vy = actor->rot.vy;
            w->rot.vz = actor->rot.vz;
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
            Resource *res = resourceFind(0xA, 0x616B7579);
            MixParticle *t;

            genKill(res);
            t = genMakeParticle(resourceData(res));
            taskSetFunc(t, particleCopyColor);
            gMixTask = t;
            gRing = genNextParticle(0, resourceFind(0xA, 0x676E6972));
        }
        {
            Ground *ground = resourceData(resourceFind(0x13, 0));
            gGround = ground;
            ground->flags |= 1;
        }
        groundPaintByName(0x72616E61, 0, 0);
        break;
    case EFC_RING_OPEN: {
        Whirl *w = taskAllocMust(4, particleMixTask);
        w->t = 0;
        w->dur = msg->h[2];
        break;
    }
    case EFC_BG_CTD_READ:
        gPictureBuffer = (s32)sectorBufferAlloc(0x20, 0);
        fileSetDirectory(0xB);
        imagesLoadFile(msg->h[4] * 3 + 2, (SectorBuffer *)gPictureBuffer, 0, 0, 0, 0, 0, 0, 0);
        break;
    case EFC_BG_PRD_READ: {
        Ground *ground = gGround;
        if (ground != 0) {
            gGround = 0;
            ground->flags &= 0xFFFE;
        }
        taskEndAllOf(particleCopyColor);
        if (gMixTask != 0) {
            taskFree(gMixTask);
            gMixTask = 0;
        }
        fileClose(gGroundFile);
        memFree(gGroundFile);
        gGroundBlock = (MemBlock *)((u8 *)gGroundFile - 8);
        gGroundBlock = gGroundBlock->next;
        fileSetDirectory(0xB);
        memAllocAt(fileSize(msg->h[4] * 3 + 3), gGroundFile);
        fileLoad(msg->h[4] * 3 + 3, gGroundFile, 0);
        break;
    }
    case EFC_BG_PRD_OPEN: {
        ResourceHead *h;
        u32 n;

        fileOpen(gGroundFile);
        fileUseAll(gGroundFile);
        fileDropAfterDraw(gGroundFile);
        fileMakeAll(gGroundFile);
        h = (ResourceHead *)((((gGroundBlock->prev & 0x1FFFFF) << 2) | 0x80000000) + 8);
        n = memSize(h);
        if (n >= 0x11) {
            h = (ResourceHead *)memAllocAt(n, h);
            memClear(h, 0xC);
            resourceInit((Resource *)h);
            h->name = 0x6C6C6966;
            h->type = 7;
            h->pointer = 1;
            resourceAdd((Resource *)h, 0);
            h->owner = ((ResourceHead *)gGroundFile)->type;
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
        ret = effectCommand(2, msg);
        break;
    default:
        ret = effectCommand(mode, msg);
        break;
    }
    return ret;
}

/* Task: turn the shape of the floor slowly into the one with the hole. */
void particleMixTask(s16 *task) {
    s32 mix;
    if (task[1] != 0) {
        mix = (task[0] << 12) / task[1];
    }
    task[0] += gFrames;
    if (task[1] < task[0]) {
        mix = 0x1000;
        taskFree(task);
    }
    if (gMixTask != 0) {
        gMixTask->mixWith = gHoleResource2;
        gMixTask->mixSpeed = 0;
        gMixTask->mixTime = mix;
        gMixTask->drawFlags |= 2;
    }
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
void groundPaintVertex(s32 cellX, s32 cellZ, SVECTOR *vert, GroundCell *cell, u8 *uv_out, CVECTOR *color) {
    s32 uLeft, vLeft, uRight, vRight, redLeft, greenLeft, blueLeft, redRight, greenRight, blueRight;
    s32 dx, dy, x, z;
    u8 u, v;
    u16 packed;
    s32 mode = gPaintMode;

    cellX <<= 10;
    cellZ <<= 10;
    x = vert->vx - cellX;
    z = cellZ - vert->vz;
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
    uLeft = (((cell->uv2[0] - cell->uv0[0]) * dy) >> 12) + cell->uv0[0];
    vLeft = (((cell->uv2[1] - cell->uv0[1]) * dy) >> 12) + cell->uv0[1];
    uRight = (((cell->uv3[0] - cell->uv1[0]) * dy) >> 12) + cell->uv1[0];
    vRight = (((cell->uv3[1] - cell->uv1[1]) * dy) >> 12) + cell->uv1[1];
    redLeft = (((cell->c[2].r - cell->c[0].r) * dy) >> 12) + cell->c[0].r;
    greenLeft = (((cell->c[2].g - cell->c[0].g) * dy) >> 12) + cell->c[0].g;
    blueLeft = (((cell->c[2].b - cell->c[0].b) * dy) >> 12) + cell->c[0].b;
    redRight = (((cell->c[3].r - cell->c[1].r) * dy) >> 12) + cell->c[1].r;
    greenRight = (((cell->c[3].g - cell->c[1].g) * dy) >> 12) + cell->c[1].g;
    blueRight = (((cell->c[3].b - cell->c[1].b) * dy) >> 12) + cell->c[1].b;
    switch (mode) {
    case 1:
        color->r = (((redRight - redLeft) * dx) >> 12) + redLeft;
        color->g = (((greenRight - greenLeft) * dx) >> 12) + greenLeft;
        color->b = (((blueRight - blueLeft) * dx) >> 12) + blueLeft;
        break;
    case 2:
        if (color->r == 0x80 && color->g == 0x80 && color->b == 0x80) {
            color->r = (((redRight - redLeft) * dx) >> 12) + redLeft;
            color->g = (((greenRight - greenLeft) * dx) >> 12) + greenLeft;
            color->b = (((blueRight - blueLeft) * dx) >> 12) + blueLeft;
        }
        break;
    }
    u = (((uRight - uLeft) * dx) >> 12) + uLeft;
    v = (((vRight - vLeft) * dx) >> 12) + vLeft;
    packed = v;
    packed <<= 8;
    packed |= u;
    *(u16 *)uv_out = packed;
}

/* Offsets each triangle's vertices onto the grid, finds the grid cell under its centroid and
   sets up its three corners and texture page from that cell. */
void groundPaintFT3(SVECTOR *verts, u16 count, ModelFT3 *tri, GroundCell *grid) {
    SVECTOR v[3];
    u8 unused[0x30];
    s32 paintX = gPaintX;
    s32 paintZ = gPaintZ;
    s32 cellX, cellZ;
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
        v[0].vx += paintX;
        v[0].vz += paintZ;
        v[1].vx += paintX;
        v[1].vz += paintZ;
        v[2].vx += paintX;
        v[2].vz += paintZ;
        cellX = (v[0].vx + v[1].vx + v[2].vx) / 3072;
        cellZ = (v[0].vz + v[1].vz + v[2].vz) / 3072;
        cell = &grid[cellX + -cellZ * 10];
        groundPaintVertex(cellX, cellZ, &v[0], cell, tri->uv0, &tri->c);
        groundPaintVertex(cellX, cellZ, &v[1], cell, tri->uv1, &tri->c);
        groundPaintVertex(cellX, cellZ, &v[2], cell, tri->uv2, &tri->c);
        tri->clut = cell->clut;
        tri->tpage = cell->tpage;
        tri++;
    }
}

/* Draw `count` quads: fetch the four vertices, shift them by the global offsets, find the grid
 * cell of their centre and draw each corner against that cell. */
void groundPaintFT4(SVECTOR *verts, u16 count, ModelFT4 *face, GroundCell *grid) {
    SVECTOR v[4];
    u8 unused[48];
    s32 paintX;
    s32 paintZ;
    s32 cellX;
    s32 cellZ;
    GroundCell *cell;
    s32 n;

    paintX = gPaintX;
    paintZ = gPaintZ;
    for (n = count; n != 0; n--, face++) {
        v[0] = verts[face->i[0]];
        v[1] = verts[face->i[1]];
        v[2] = verts[face->i[2]];
        v[3] = verts[face->i[3]];
        v[0].vx += 0x1400;
        v[0].vz -= 0x1400;
        v[1].vx += 0x1400;
        v[1].vz -= 0x1400;
        v[2].vx += 0x1400;
        v[2].vz -= 0x1400;
        v[3].vx += 0x1400;
        v[3].vz -= 0x1400;
        v[0].vx += paintX;
        v[0].vz += paintZ;
        v[1].vx += paintX;
        v[1].vz += paintZ;
        v[2].vx += paintX;
        v[2].vz += paintZ;
        v[3].vx += paintX;
        v[3].vz += paintZ;
        cellX = (v[0].vx + v[1].vx + v[2].vx + v[3].vx) / 4096;
        cellZ = (v[0].vz + v[1].vz + v[2].vz + v[3].vz) / 4096;
        cell = &grid[cellX + -cellZ * 10];
        groundPaintVertex(cellX, cellZ, &v[0], cell, face->uv0, &face->c);
        groundPaintVertex(cellX, cellZ, &v[1], cell, face->uv1, &face->c);
        groundPaintVertex(cellX, cellZ, &v[2], cell, face->uv2, &face->c);
        groundPaintVertex(cellX, cellZ, &v[3], cell, face->uv3, &face->c);
        face->clut = cell->clut;
        face->tpage = cell->tpage;
    }
}

/* For each triangle, fetch its three vertices, offset them into grid space, find the grid
 * cell of the centroid and let groundPaintVertex fit each vertex to that cell. */
void groundPaintGT3(SVECTOR *verts, u16 count, ModelGT3 *tri, GroundCell *grid) {
    s32 paintX = gPaintX;
    s32 paintZ = gPaintZ;
    SVECTOR v[3];
    u8 unused[48];
    s32 cellX, cellZ;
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
        v[0].vx += paintX;
        v[0].vz += paintZ;
        v[1].vx += paintX;
        v[1].vz += paintZ;
        v[2].vx += paintX;
        v[2].vz += paintZ;
        cellX = (v[0].vx + v[1].vx + v[2].vx) / 3072;
        cellZ = (v[0].vz + v[1].vz + v[2].vz) / 3072;
        cell = &grid[cellX + -cellZ * 10];
        groundPaintVertex(cellX, cellZ, &v[0], cell, tri->uv0, &tri->c[0]);
        groundPaintVertex(cellX, cellZ, &v[1], cell, tri->uv1, &tri->c[1]);
        groundPaintVertex(cellX, cellZ, &v[2], cell, tri->uv2, &tri->c[2]);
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
    s32 paintX, paintZ;
    s32 n;
    s32 cellX, cellZ;
    GroundCell *cell;

    paintX = gPaintX;
    paintZ = gPaintZ;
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
        v0.vx += paintX;
        v0.vz += paintZ;
        v1.vx += paintX;
        v1.vz += paintZ;
        v2.vx += paintX;
        v2.vz += paintZ;
        v3.vx += paintX;
        v3.vz += paintZ;
        cellX = (v0.vx + v1.vx + v2.vx + v3.vx) / 4096;
        cellZ = (v0.vz + v1.vz + v2.vz + v3.vz) / 4096;
        cell = &grid[cellX + -cellZ * 10];
        groundPaintVertex(cellX, cellZ, &v0, cell, quad->uv0, &quad->c[0]);
        groundPaintVertex(cellX, cellZ, &v1, cell, quad->uv1, &quad->c[1]);
        groundPaintVertex(cellX, cellZ, &v2, cell, quad->uv2, &quad->c[2]);
        groundPaintVertex(cellX, cellZ, &v3, cell, quad->uv3, &quad->c[3]);
        n--;
        quad->clut = cell->clut;
        quad->tpage = cell->tpage;
        quad++;
    }
}

/* Task of a particle that always has the color of the particle "ring", until its last frame. */
void particleCopyColor(Particle *particle) {
    if (!(particleIsLastFrame(particle) & 0xFF)) {
        particleTask(particle);
        particle->fineColor.v[0] = gRing->fineColor.v[0];
        particle->fineColor.v[1] = gRing->fineColor.v[1];
        particle->fineColor.v[2] = gRing->fineColor.v[2];
        *(s32 *)&particle->color = *(s32 *)&gRing->color;
        return;
    }
    particleTask(particle);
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

/* Start: make the floor with the hole ("ana2") round, find the ground and the particles "yuka" and "ring". No pause. */
void programStart(void) {
    s32 unused[8];
    s32 i, holeRes, r;
    Model *model;

    gPauseAllowed = 0;
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    groundPaintByName(0x72616E61, 0, 0);
    gHoleModel = resourceData(resourceFind(0xE, 0x72616E61));
    holeRes = (s32)resourceFind(0xE, 0x32616E61);
    gHoleResource2 = holeRes;
    model = resourceData((Resource *)holeRes);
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
        Ground *ground = resourceData(resourceFind(0x13, 0));
        gGround = ground;
        ground->flags |= 1;
    }
    if (gMixTask == 0) {
        holeRes = (s32)resourceFind(0xA, 0x616B7579);
        genKill((Resource *)holeRes);
        holeRes = (s32)genMakeParticle(resourceData((Resource *)holeRes));
        taskSetFunc((void *)holeRes, particleCopyColor);
        gMixTask = (MixParticle *)holeRes;
    }
    gRing = genNextParticle(0, resourceFind(0xA, 0x676E6972));
}

/* Bring a character back to its place in the battle, turning it to where it looked from. */
void returnTask(Whirl *whirl) {
    SVECTOR cur, pos, rot;
    MATRIX toMatrix, fromMatrix;
    SVECTOR fromPos, toPos;
    Actor *actor;
    BattleChar *who;
    SVECTOR *turnRot, *r;

    if (gFrames != 0) {
        who = whirl->o;
        actor = who->actor;
        charPlace(&fromMatrix, 3, 0);
        charPlace(&toMatrix, 4, 0);
        fromPos.vx = fromMatrix.t[0];
        fromPos.vy = fromMatrix.t[1];
        fromPos.vz = fromMatrix.t[2];
        toPos.vx = toMatrix.t[0];
        toPos.vy = toMatrix.t[1];
        toPos.vz = toMatrix.t[2];
        rot.vy = -ratan2(fromPos.vz - (actor->pos.vz >> 12), fromPos.vx - (actor->pos.vx >> 12)) - 0x400;
        rot.vx = 0;
        rot.vz = 0;
        if (whirl->dur != 0) {
        turnRot = &whirl->rot;
        r = &rot;
        cur.vx = turnRot->vx + (r->vx - turnRot->vx) * whirl->t / whirl->dur;
        cur.vy = turnRot->vy + (r->vy - turnRot->vy) * whirl->t / whirl->dur;
        cur.vz = turnRot->vz + (r->vz - turnRot->vz) * whirl->t / whirl->dur;
        cur.vx = actor->pos.vx >> 12;
        cur.vy = actor->pos.vy >> 12;
        cur.vz = actor->pos.vz >> 12;
        turnRot = &cur;
        r = &who->pos;
        pos.vx = turnRot->vx + (r->vx - turnRot->vx) * whirl->t / whirl->dur;
        pos.vy = turnRot->vy + (r->vy - turnRot->vy) * whirl->t / whirl->dur;
        pos.vz = turnRot->vz + (r->vz - turnRot->vz) * whirl->t / whirl->dur;
        }
        whirl->t += gFrames;
        if (whirl->t > whirl->dur) {
            cur = rot;
            pos = who->pos;
            taskFree(whirl);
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
void whirlTask(Whirl *whirl) {
    Actor *actor;
    s32 r;
    s32 i;
    s16 n;

    if (gFrames != 0) {
        actor = whirl->o->actor;
        if (whirl->dur != 0) {
            r = whirl->radius - whirl->radius * whirl->t / whirl->dur;
        }
        whirl->t += gFrames;
        if (whirl->dur < whirl->t) {
            r = 0;
            taskFree(whirl);
        }
        n = gFrames;
        for (i = 0; i != n; i++) {
            whirl->ang += whirl->vel >> 4;
            whirl->vel += whirl->acc;
            actor->pos.vy -= whirl->riseSpeed << 6;
            whirl->riseSpeed += whirl->riseAccel;
            actor->rot.vx += whirl->rot.vx;
            actor->rot.vy += whirl->rot.vy;
            actor->rot.vz += whirl->rot.vz;
        }
        actor->pos.vx = r * rcos(whirl->ang);
        actor->pos.vx += whirl->cx << 12;
        actor->pos.vz = r * rsin(whirl->ang);
        actor->pos.vz += whirl->cz << 12;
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
