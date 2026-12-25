#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_DETH = 0x180,    /* s VELO, s DMY */
    EFC_FREE = 0x181,
    EFC_ERASE = 0x182,
    EFC_LINER = 0x183,   /* s ELEM0, s ELEM1, s LENGTH, s DUMMY */
};

typedef struct {
    s32 time, duration, radius2, x, y, z, unused18;
    s16 fromPoint, toPoint;   /* 0x1C */
} Hole;
typedef struct {
    s32 col;
    u32 a, b;
} FaceFT3;
typedef struct {
    u8 u, v;
    u16 c;
} Uv;
typedef struct {
    u8 pad0[0x3];
    u8 len;
    CVECTOR c0;
    s32 x0;
    Uv uv0;
    s32 x1;
    Uv uv1;
    s32 x2;
    Uv uv2;
} PolyFT3;
typedef struct {
    s32 col, col2;
    u32 b, a;
} FaceFT4;
typedef struct {
    u8 pad0[0x3];
    u8 len;
    CVECTOR c0;
    s32 x0;
    Uv uv0;
    s32 x1;
    Uv uv1;
    s32 x2;
    Uv uv2;
    s32 x3;
    Uv uv3;
} PolyFT4;
typedef struct {
    SVECTOR speed;
    SVECTOR v[4];
    u16 uv0, clut, uv1, tpage, uv2, uv3;
    s32 time, duration;
} Piece;
typedef struct {
    u8 t0, t1, t2, len, r, g, b, code;
    s32 x0;
    s16 uv0, cl;
    s32 x1;
    s16 uv1, tp;
    s32 x2;
    s16 uv2, p2;
    s32 x3;
    s16 uv3, p3;
} PiecePoly;
typedef struct {
    s16 vx, vy, vz, pad6;
    SVECTOR a;
    SVECTOR b;
    SVECTOR c;
    u8 pad20[0x8];
    u16 uv0, clut, uv1, tpage, uv2, uv3; /* 0x28 */
    s32 time, duration;        /* 0x34 */
} PieceTri;
typedef struct {
    u16 h[0x10];
} PacketHalves;
typedef struct {
    s16 vx, vy, vz, pad6;
    SVECTOR a;
    SVECTOR b;
    SVECTOR c;
    SVECTOR d;
    u16 uv0, clut, uv1, tpage, uv2, uv3; /* 0x28 */
    s32 time, duration;        /* 0x34 */
} PieceQuad;
typedef struct {
    u8 pad0[0xC];
    u16 uv0, clut;          /* 0x0C */
    s32 xy1;              /* 0x10 */
    u16 uv1, tpage;         /* 0x14 */
    s32 xy2;              /* 0x18 */
    u16 uv2, pad1E;        /* 0x1C */
    s32 xy3;              /* 0x20 */
    u16 uv3;              /* 0x24 */
} PacketFT4;

extern s32 gDepthShift;
extern s32 gParentMatrix;
extern u8 gEffectCommands[];
extern s32 gEffectTime;
extern s32 gCommandNow; /* the command that is running, 0: none */
extern s32 gCommandTime; /* its frames so far */
extern s32 gCommandFrames; /* and how many it takes */
extern s32 gPartIsSecond; /* the second part of the model is being drawn */
extern BattleChar *gWho; /* the character being worked on */
extern Hole gHoles[];
extern u8 gPolyIsGone[]; /* by gPolyNumber */
extern s32 gAllGone;
extern u16 gMeshTPage;
extern u16 gMeshClut;
extern CVECTOR gMeshColor;
extern u16 gMeshTPageAdd;
extern u16 gMeshClutAdd;
extern s32 *gMeshOt;
extern s32 gPolyNumber;
void drawTris(u8 *, u8 *, s16, FaceFT3 *);
void drawQuads(u8 *, u8 *, s16, FaceFT4 *);

void commandDeth(EffectMsg *arg);
void commandFree();
void commandErase();
void commandLiner(EffectMsg *msg);
void holesMove(void);
void holesClear(void);
void workClear(void);
void programStart(void);
void programFrame(void);
void programEnd(void);
void colorCopy(s32 unusedArg, u8 *to, u8 *from);
s32 vertexGone(SVECTOR *vertex);
void actorDrawShaded(Actor *actor, u32 *ot);
void drawParts(Actor *actor, u32 *ot);
void drawTri(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, u32 uv01, u16 uv2);
void drawQuad(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, SVECTOR *vert3, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, CVECTOR *normal3, u32 uv01, u32 uv23);
void rotatePoint(SVECTOR *point, SVECTOR *center, s16 angle, s16 axis);
void pieceTask(Piece *piece);
void pieceMakeTri(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, PacketHalves *packet);
void pieceMakeQuad(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, SVECTOR *vert3, PacketFT4 *packet);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_DETH/EFC_FREE/EFC_ERASE/EFC_LINER run the effects,
 * others go to the default handler. Modes 0, EFC_DETH, EFC_FREE, EFC_ERASE, EFC_LINER, 1 return `ret` unset (the
 * original returns $s1). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_DETH:
        commandDeth(msg);
        break;
    case EFC_FREE:
        commandFree(msg);
        break;
    case EFC_ERASE:
        commandErase(msg);
        break;
    case EFC_LINER:
        commandLiner(msg);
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

/* EFC_DETH handler: remember the mode and the effect's s16 at +4, clear the counter. */
void commandDeth(EffectMsg *arg) {
    s32 v;

    gCommandNow = 0x180;
    v = arg->h[2];
    gCommandTime = 0;
    gCommandFrames = v;
}

/* Command FREE: does nothing. */
void commandFree() {
    volatile unsigned int unused;
    ; do { } while (0);
}

/* Command ERASE: the whole body is gone. */
void commandErase() {
    gAllGone = 1;
}

/* Command LINER: a hole moves over the body from one point of the caster to another. Five at once at most. */
void commandLiner(EffectMsg *msg) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (gHoles[i].duration == 0) {
            gHoles[i].duration = msg->h[2];
            gHoles[i].time = 0;
            gHoles[i].fromPoint = msg->h[4];
            gHoles[i].toPoint = msg->h[5];
            gHoles[i].radius2 = msg->h[6] * msg->h[6];
            return;
        }
    }
}

/* Move the holes in the model from one bone to the next. */
void holesMove(void) {
    VECTOR from, b, way;
    s32 i;
    Actor *actor;

    gWho = lookupCaster(0);
    actor = gWho->actor;
    for (i = 0; i < 5; i++) {
        Hole *hole = &gHoles[i];

        if (hole->duration != 0) {
            actorGetPointPos(actor, hole->fromPoint, &from);
            actorGetPointPos(actor, hole->toPoint, &b);
            way.vx = (b.vx - from.vx) * hole->time / hole->duration;
            way.vy = (b.vy - from.vy) * hole->time / hole->duration;
            way.vz = (b.vz - from.vz) * hole->time / hole->duration;
            hole->x = from.vx + way.vx;
            hole->y = from.vy + way.vy;
            hole->z = from.vz + way.vz;
            hole->time += gFrames;
            if (hole->duration < hole->time) {
                hole->duration = 0;
            }
        }
    }
}

/* No hole in the body. */
void holesClear(void) {
    s32 i;
    u8 *hole;
    i = 4;
    hole = (u8 *)gHoles;
    hole = hole + 0x80;
    do {
        *((s32 *) (hole + 4)) = 0;
        i -= 1;
        hole -= 0x20;
    } while (i >= 0);
}

/* Clear the 2000-byte work buffer, walking it from the end. */
void workClear(void) {
    s32 i = 1999;
    u8 *entry = gPolyIsGone + i;

    do {
        *entry = 0;
        i--;
        entry--;
    } while (i >= 0);
}

/* Start: show the caster, no holes in it yet; add the commands and start the script. */
void programStart(void) {
    BattleChar *caster = lookupCaster(0);
    Actor *actor = caster->actor;
    gWho = caster;
    actorClearFlags(actor, ACTOR_HIDDEN);
    workClear();
    holesClear();
    gAllGone = 0;
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

/* Every frame: move the holes and draw the caster in place of the usual drawing. */
void programFrame(void) {
    BattleChar *caster;
    Actor *actor;
    s32 i;
    s32 pad[2];
    gEffectTime += gFrames;
    holesMove();
    caster = lookupCaster(0);
    actor = caster->actor;
    gWho = caster;
    actorClearFlags(actor, ACTOR_HIDDEN);
    gParentMatrix = 0;
    gActorCamera = gCameraMatrix;
    actorUpdateMotion(actor);
    actorBoneMatrices(actor);
    actorWorldMatrices(actor);
    actorDrawShaded(actor, gOt);
    actorSetFlags(actor, ACTOR_HIDDEN);
    i = 5;
    do {
        i--;
    } while (i >= 0);
}

/* End: the caster goes back to motion 1, which loops. */
void programEnd(void) {
    Actor *actor;
    BattleChar *caster;

    caster = lookupCaster(0);
    actor = caster->actor;
    gWho = caster;
    actorStartMotion(actor, 1, 1);
    actor->loop = 1;
    toolsRemoveCommands(gEffectCommands);
}

/* Copy a color without its fourth byte. The first argument is not used. */
void colorCopy(s32 unusedArg, u8 *to, u8 *from) {
    u8 unused[4];

    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
}

/* Has the hole in the model reached this vertex? */
s32 vertexGone(SVECTOR *vertex) {
    SVECTOR v;
    s32 i;
    if (gAllGone != 0) {
        return 1;
    }
    for (i = 0; i < 5; i++) {
        if (gHoles[i].duration != 0) {
            v.vx = vertex->vx - gHoles[i].x;
            v.vy = vertex->vy - gHoles[i].y;
            v.vz = vertex->vz - gHoles[i].z;
            if (v.vx * v.vx + v.vy * v.vy + v.vz * v.vz < gHoles[i].radius2) {
                return 1;
            }
        }
    }
    return 0;
}

/* Draw an actor with the drawParts of this effect, which colors the vertices one by one. */
void actorDrawShaded(Actor *actor, u32 *ot) {
    actorGetBox(actor, &actor->min, &actor->max);
    actorSkin(actor, gVertBuffer, gDepthBuffer);
    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    drawParts(actor, ot);
}

/* Draw each part of the actor: its color, texture page and flags, then its lists of triangles and quads. Notes which
 * part is the second one. */
void drawParts(Actor *actor, u32 *ot) {
    struct { s16 type; s16 a; s32 b; } *p;
    SVECTOR *verts, *normals;
    s32 nparts;
    s32 i, j, n;
    u8 code;

    gMeshOt = (s32 *)ot;
    gPolyNumber = 0;
    verts = gVertBuffer;
    nparts = *actor->model->meshes;
    normals = gDepthBuffer;
    for (i = 0; i < nparts; i++) {
        gMeshColor = actor->colors[i];
        gMeshColor.r = gMeshColor.r * actor->color.r / 128;
        gMeshColor.g = gMeshColor.g * actor->color.g / 128;
        gMeshColor.b = gMeshColor.b * actor->color.b / 128;
        gMeshClut = actor->clut;
        gMeshTPage = actor->tpage;
        if (!(actor->flags & 2)) {
            gMeshTPage &= 0xFF9F;
            code = gMeshColor.cd;
            gMeshTPage |= (code & 0xC) << 3;
        }
        gMeshColor.cd &= 0xF2;
        if (actor->flags & 2) {
            gMeshColor.cd |= 2;
        }
        if (actor->flags & 0x20) {
            gMeshColor.cd |= 0x20;
        }
        if (actor->flags & 0x40) {
            gMeshColor.cd |= 0x40;
        }
        if (actor->flags & 0x80) {
            gMeshColor.cd |= 0x80;
        }
        if (i == 1) {
            gPartIsSecond = 1;
        } else {
            gPartIsSecond = 0;
        }
        actorMeshPrims(actor, i, &p);
        n = *(s32 *)p;
        p = (void *)((s32 *)p + 1);
        for (j = 0; j < n; j++) {
            if (!(gMeshColor.cd & 1)) {
                switch (p->type) {
                case 0x24:
                    drawTris((u8 *)verts, (u8 *)normals, p->a, (FaceFT3 *)p->b);
                    break;
                case 0x2C:
                    drawQuads((u8 *)verts, (u8 *)normals, p->a, (FaceFT4 *)p->b);
                    break;
                }
            }
            p++;
        }
    }
}

/* Draw `count` triangles. A vertex offset below zero means one of the last 32 vertices. */
void drawTris(u8 *verts, u8 *normals, s16 count, FaceFT3 *faces) {
    SVECTOR cache[32];
    SVECTOR v0, v1, v2;
    CVECTOR normal0, normal1, normal2;
    SVECTOR *vert;
    s32 pos, n, k, col;
    u32 word0, word1;
    s16 offset0, offset1, offset2;
    u16 tex, cur;
    u16 clutAdd, tpageAdd;
    s16 index0, index1, index2;

    pos = 0;
    n = count;
    word1 = faces[0].b;
    word0 = faces[0].a;
    index2 = word0 >> 16;
    tex = word0;
    clutAdd = word1 & 1;
    tpageAdd = (word1 >> 16) & 1;
    index0 = (s16)word1 >> 1;
    index1 = (s16)(word1 >> 16) >> 1;
    while (n != 0) {
        gMeshClutAdd = clutAdd;
        gMeshTPageAdd = tpageAdd;
        cur = tex;
        if (index0 < 0) {
            v0 = *(SVECTOR *)((u8 *)cache + ((pos + index0) & 0xF8));
        } else {
            vert = (SVECTOR *)(verts + index0);
            vert->pad = index0;
            v0 = *vert;
        }
        if (index1 < 0) {
            k = index1 + 8;
            v1 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)(verts + index1);
            vert->pad = index1;
            v1 = *vert;
        }
        if (index2 < 0) {
            k = index2 + 16;
            v2 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)(verts + index2);
            vert->pad = index2;
            v2 = *vert;
        }
        if (n >= 2) {
            word1 = faces[1].b;
            word0 = faces[1].a;
            index2 = word0 >> 16;
            tex = word0;
            clutAdd = word1 & 1;
            tpageAdd = (word1 >> 16) & 1;
            index0 = (s16)word1 >> 1;
            index1 = (s16)(word1 >> 16) >> 1;
        }
        *(SVECTOR *)((u8 *)cache + (pos & 0xF8)) = v0;
        *(SVECTOR *)((u8 *)cache + ((pos + 8) & 0xF8)) = v1;
        *(SVECTOR *)((u8 *)cache + ((pos + 16) & 0xF8)) = v2;
        pos += 32;
        offset0 = v0.pad;
        col = faces->col;
        offset1 = v1.pad;
        offset2 = v2.pad;
        normal0 = *(CVECTOR *)(normals + (offset0 >> 1));
        normal1 = *(CVECTOR *)(normals + (offset1 >> 1));
        normal2 = *(CVECTOR *)(normals + (offset2 >> 1));
        if (gPolyIsGone[gPolyNumber] == 0) {
            drawTri(&v0, &v1, &v2, &normal0, &normal1, &normal2, col, cur);
        }
        gPolyNumber++;
        n--;
        faces++;
    }
}

#define gte_stflg(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")

#define gte_nclip() __asm__ volatile ("nop; nop; nclip")

#define gte_stopz(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")

#define gte_stsxy3(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" : : "r"(r0), "r"(r1), "r"(r2) : "memory")

#define gte_stsz3c(r0) __asm__ volatile ("swc2 $17, 0(%0); swc2 $18, 4(%0); swc2 $19, 8(%0)" : : "r"(r0) : "memory")

#define gte_avsz3() __asm__ volatile ("nop; nop; avsz3")

#define gte_stotz(r0) __asm__ volatile ("swc2 $7, 0(%0)" : : "r"(r0) : "memory")

/* Draw one textured triangle in one color (gMeshColor). */
void drawTri(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, u32 uv01, u16 uv2) {
    s32 depths[4];
    s32 flg, otz;
    PolyFT3 *poly = (PolyFT3 *)gPacket;

    gPacket = (u8 *)(poly + 1);
    gte_ldv3(vert0, vert1, vert2);
    gte_rtpt();
    gte_stflg(&flg);
    gte_nclip();
    gte_stopz(&otz);
    gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
    if (gMeshColor.cd & 0x10) {
        gte_stsz3c(depths);
        otz = depths[0];
        if (depths[1] < otz) {
            otz = depths[1];
        }
        if (otz > depths[2]) {
            otz = depths[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3();
        gte_stotz(&otz);
    }
    otz >>= gDepthShift;
    poly->c0 = gMeshColor;
    poly->len = 7;
    poly->c0.cd = 0x24;
    if (gMeshColor.cd & 2) {
        SetSemiTrans(poly, 1);
    } else {
        SetSemiTrans(poly, 0);
    }
    *(u32 *)&poly->uv0 = (uv01 & 0xFFFF) | ((gMeshClut + ((s16)gMeshClutAdd << 6)) << 16);
    *(u32 *)&poly->uv1 = (uv01 >> 16) | ((gMeshTPage + (s16)gMeshTPageAdd) << 16);
    *(u16 *)&poly->uv2 = uv2;
    if (vertexGone(vert0)) {
        pieceMakeTri(vert0, vert1, vert2, (PacketHalves *)poly);
        gPolyIsGone[gPolyNumber] = 1;
    }
    AddPrim(gMeshOt + otz + 1, poly);
}

/* Draw `count` quads. A vertex offset below zero means one of the last 32 vertices. */
void drawQuads(u8 *verts, u8 *normals, s16 count, FaceFT4 *faces) {
    SVECTOR cache[32];
    SVECTOR v0, v1, v2, v3;
    CVECTOR normal0, normal1, normal2, normal3;
    SVECTOR *vert;
    s32 pos, n, k, col, col2;
    u32 word0, word1;
    u16 clutAdd, tpageAdd;
    s16 next0, next1, next2, next3, index0, index1, index2, index3;

    pos = 0;
    n = count;
    word1 = faces[0].b;
    word0 = faces[0].a;
    next2 = word0;
    next3 = word0 >> 16;
    clutAdd = word1 & 1;
    tpageAdd = (word1 >> 16) & 1;
    next0 = (s16)word1 >> 1;
    next1 = (s16)(word1 >> 16) >> 1;
    while (n != 0) {
        index0 = next0;
        index1 = next1;
        index2 = next2;
        index3 = next3;
        gMeshClutAdd = clutAdd;
        gMeshTPageAdd = tpageAdd;
        if (index0 < 0) {
            v0 = *(SVECTOR *)((u8 *)cache + ((pos + index0) & 0xF8));
        } else {
            vert = (SVECTOR *)(verts + index0);
            vert->pad = index0;
            v0 = *vert;
        }
        if (index1 < 0) {
            k = index1 + 8;
            v1 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)(verts + index1);
            vert->pad = index1;
            v1 = *vert;
        }
        if (index2 < 0) {
            k = index2 + 16;
            v2 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)(verts + index2);
            vert->pad = index2;
            v2 = *vert;
        }
        if (index3 < 0) {
            k = index3 + 24;
            v3 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)(verts + index3);
            vert->pad = index3;
            v3 = *vert;
        }
        if (n >= 2) {
            word1 = faces[1].b;
            word0 = faces[1].a;
            next2 = word0;
            next3 = word0 >> 16;
            clutAdd = word1 & 1;
            tpageAdd = (word1 >> 16) & 1;
            next0 = (s16)word1 >> 1;
            next1 = (s16)(word1 >> 16) >> 1;
        }
        *(SVECTOR *)((u8 *)cache + ((pos) & 0xF8)) = v0;
        *(SVECTOR *)((u8 *)cache + ((pos + 8) & 0xF8)) = v1;
        *(SVECTOR *)((u8 *)cache + ((pos + 16) & 0xF8)) = v2;
        *(SVECTOR *)((u8 *)cache + ((pos + 24) & 0xF8)) = v3;
        pos += 32;
        index0 = v0.pad;
        index1 = v1.pad;
        index2 = v2.pad;
        index3 = v3.pad;
        col = faces->col;
        col2 = faces->col2;
        normal0 = *(CVECTOR *)(normals + (index0 >> 1));
        normal1 = *(CVECTOR *)(normals + (index1 >> 1));
        normal2 = *(CVECTOR *)(normals + (index2 >> 1));
        normal3 = *(CVECTOR *)(normals + (index3 >> 1));
        if (v0.vy > 0) {
            v0.vy = 0;
        }
        if (v1.vy > 0) {
            v1.vy = 0;
        }
        if (v2.vy > 0) {
            v2.vy = 0;
        }
        if (v3.vy > 0) {
            v3.vy = 0;
        }
        if (gPolyIsGone[gPolyNumber] == 0) {
            drawQuad(&v0, &v1, &v2, &v3, &normal0, &normal1, &normal2, &normal3, col, col2);
        }
        n--;
        gPolyNumber++;
        faces++;
    }
}

#define gte_stsxy3c(r0) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 4(%0); swc2 $14, 8(%0)" : : "r"(r0) : "memory")

/* Draw one textured quad in one color (gMeshColor). */
void drawQuad(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, SVECTOR *vert3, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, CVECTOR *normal3, u32 uv01, u32 uv23) {
    s32 sxy[8];
    s32 depths[4];
    s32 flg, otz;
    PolyFT4 *poly = (PolyFT4 *)gPacket;

    gPacket = (u8 *)(poly + 1);
    gte_ldv3(vert0, vert1, vert2);
    gte_rtpt();
    gte_stflg(&flg);
    gte_nclip();
    gte_stopz(&otz);
    gte_stsxy3c(sxy);
    gte_ldv0(vert3);
    gte_rtps();
    poly->x0 = sxy[0];
    poly->x1 = sxy[1];
    poly->x2 = sxy[2];
    gte_stsxy(&poly->x3);
    if (gMeshColor.cd & 0x10) {
        gte_stsz3c(depths);
        otz = depths[0];
        if (depths[1] < otz) {
            otz = depths[1];
        }
        if (otz > depths[2]) {
            otz = depths[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3();
        gte_stotz(&otz);
    }
    otz >>= gDepthShift;
    if (otz >> (0xE - gDepthShift)) return;
    poly->c0 = gMeshColor;
    poly->len = 9;
    poly->c0.cd = 0x2C;
    if (gMeshColor.cd & 2) {
        SetSemiTrans(poly, 1);
    } else {
        SetSemiTrans(poly, 0);
    }
    *(u32 *)&poly->uv0 = (uv01 & 0xFFFF) | ((gMeshClut + ((s16)gMeshClutAdd << 6)) << 16);
    *(u32 *)&poly->uv1 = (uv01 >> 16) | ((gMeshTPage + (s16)gMeshTPageAdd) << 16);
    *(u16 *)&poly->uv2 = uv23;
    *(u16 *)&poly->uv3 = uv23 >> 16;
    if (vertexGone(vert0)) {
        pieceMakeQuad(vert0, vert1, vert2, vert3, (PacketFT4 *)poly);
        gPolyIsGone[gPolyNumber] = 1;
    }
    AddPrim(gMeshOt + otz + 1, poly);
}

/* Rotate a point about center by angle around one axis (0 = X, 1 = Y, 2 = Z). */
void rotatePoint(SVECTOR *point, SVECTOR *center, s16 angle, s16 axis) {
    SVECTOR delta;

    delta.vx = point->vx - center->vx;
    delta.vy = point->vy - center->vy;
    delta.vz = point->vz - center->vz;
    switch (axis) {
    case 0:
        point->vy = (delta.vy * rcos(angle) - delta.vz * rsin(angle)) >> 12;
        point->vz = (delta.vy * rsin(angle) + delta.vz * rcos(angle)) >> 12;
        point->vx = delta.vx;
        break;
    case 1:
        point->vx = (delta.vz * rsin(angle) + delta.vx * rcos(angle)) >> 12;
        point->vz = (delta.vz * rcos(angle) - delta.vx * rsin(angle)) >> 12;
        point->vy = delta.vy;
        break;
    case 2:
        point->vx = (delta.vx * rcos(angle) - delta.vy * rsin(angle)) >> 12;
        point->vy = (delta.vx * rsin(angle) + delta.vy * rcos(angle)) >> 12;
        point->vz = delta.vz;
        break;
    }
    point->vx += center->vx;
    point->vy += center->vy;
    point->vz += center->vz;
}

#define gte_stsxy3_g3(r0) __asm__ volatile ("swc2 $12, 8(%0); swc2 $13, 16(%0); swc2 $14, 24(%0)" : : "r"(r0) : "memory")

#define gte_stsxy0(r0) __asm__ volatile ("swc2 $12, 0(%0)" : : "r"(r0) : "memory")

#define gte_avsz4() __asm__ volatile ("nop; nop; avsz4")

/* Task: a polygon that came off the body flies up, turns and is gone after 60 frames. */
void pieceTask(Piece *piece) {
    s32 unused[6]; /* FAKE: unused, only sizes the stack frame */
    SVECTOR middle;
    s32 unused2[4]; /* FAKE: unused, only sizes the stack frame */
    s32 otz, depth;
    s16 turnBy;
    s32 frames;
    u8 col;
    PiecePoly *poly;

    frames = gFrames;
    col = 0x80;
    piece->time += frames;
    if (piece->time > piece->duration) {
        taskFree(piece);
        return;
    }
    turnBy = frames << 7;
    if (piece->v[0].pad == 3) {
        middle.vx = (piece->v[0].vx + piece->v[1].vx + piece->v[2].vx) / 3;
        middle.vy = (piece->v[0].vy + piece->v[1].vy + piece->v[2].vy) / 3;
        middle.vz = (piece->v[0].vz + piece->v[1].vz + piece->v[2].vz) / 3;
        rotatePoint(&piece->v[0], &middle, turnBy, 2);
        rotatePoint(&piece->v[1], &middle, turnBy, 2);
        rotatePoint(&piece->v[2], &middle, turnBy, 2);
    } else {
        middle.vx = (piece->v[0].vx + piece->v[1].vx + piece->v[2].vx + piece->v[3].vx) >> 2;
        middle.vy = (piece->v[0].vy + piece->v[1].vy + piece->v[2].vy + piece->v[3].vy) >> 2;
        middle.vz = (piece->v[0].vz + piece->v[1].vz + piece->v[2].vz + piece->v[3].vz) >> 2;
        rotatePoint(&piece->v[0], &middle, turnBy, 2);
        rotatePoint(&piece->v[1], &middle, turnBy, 2);
        rotatePoint(&piece->v[2], &middle, turnBy, 2);
        rotatePoint(&piece->v[3], &middle, turnBy, 2);
    }
    piece->v[0].vx += piece->speed.vx * gFrames;
    piece->v[0].vy += piece->speed.vy * gFrames;
    piece->v[0].vz += piece->speed.vz * gFrames;
    piece->v[1].vx += piece->speed.vx * gFrames;
    piece->v[1].vy += piece->speed.vy * gFrames;
    piece->v[1].vz += piece->speed.vz * gFrames;
    piece->v[2].vx += piece->speed.vx * gFrames;
    piece->v[2].vy += piece->speed.vy * gFrames;
    piece->v[2].vz += piece->speed.vz * gFrames;
    piece->v[3].vx += piece->speed.vx * gFrames;
    piece->v[3].vy += piece->speed.vy * gFrames;
    piece->v[3].vz += piece->speed.vz * gFrames;
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    if (piece->v[0].pad == 3) {
        poly = (PiecePoly *)gPacket;
        gPacket += 0x20;
        gte_ldv3(&piece->v[0], &piece->v[1], &piece->v[2]);
        gte_rtpt();
        gte_stsxy3_g3(poly);
        gte_avsz3();
        gte_stotz(&otz);
        *(u16 *)&poly->tp = piece->tpage;
        *(u16 *)&poly->cl = piece->clut;
        *(u16 *)&poly->uv0 = piece->uv0;
        *(u16 *)&poly->uv1 = piece->uv1;
        *(u16 *)&poly->uv2 = piece->uv2;
        otz >>= gDepthShift;
        poly->len = 7;
        poly->code = 0x24;
        poly->r = col;
        poly->g = col;
        poly->b = col;
        AddPrim(gOt + otz, poly);
    } else {
        poly = (PiecePoly *)gPacket;
        gPacket += 0x28;
        gte_ldv3(&piece->v[0], &piece->v[1], &piece->v[2]);
        gte_rtpt();
        gte_stsxy3_g3(poly);
        gte_ldv0(&piece->v[3]);
        gte_rtps();
        gte_stsxy0(&poly->x2);
        gte_avsz4();
        gte_stotz(&depth);
        *(u16 *)&poly->tp = piece->tpage;
        *(u16 *)&poly->cl = piece->clut;
        *(u16 *)&poly->uv0 = piece->uv0;
        *(u16 *)&poly->uv1 = piece->uv1;
        *(u16 *)&poly->uv2 = piece->uv2;
        *(u16 *)&poly->uv3 = piece->uv3;
        depth >>= gDepthShift;
        poly->len = 9;
        poly->code = 0x2C;
        poly->r = col;
        poly->g = col;
        poly->b = col;
        AddPrim(gOt + depth, poly);
    }
}

/* Make a triangle that flies off the body. */
void pieceMakeTri(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, PacketHalves *packet) {
    PieceTri *t = taskAlloc(0x3C, pieceTask);

    if (t != 0) {
        t->time = 0;
        t->duration = 0x3C;
        t->a = *vert0;
        t->b = *vert1;
        t->c = *vert2;
        t->tpage = packet->h[11];
        t->clut = packet->h[7];
        t->uv0 = packet->h[6];
        t->uv1 = packet->h[10];
        t->uv2 = packet->h[14];
        t->vx = 0;
        t->vz = 0;
        t->vy = -(rand() % 5) - 5;
        t->a.pad = 3;
    }
}

/* Make a quad that flies off the body. */
void pieceMakeQuad(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, SVECTOR *vert3, PacketFT4 *packet) {
    PieceQuad *t = taskAlloc(0x3C, pieceTask);

    if (t != 0) {
        t->time = 0;
        t->duration = 0x3C;
        t->a = *vert0;
        t->b = *vert1;
        t->c = *vert2;
        t->d = *vert3;
        t->tpage = packet->tpage;
        t->clut = packet->clut;
        t->uv0 = packet->uv0;
        t->uv1 = packet->uv1;
        t->uv2 = packet->uv2;
        t->uv3 = packet->uv3;
        t->vx = 0;
        t->vz = 0;
        t->vy = -(rand() % 5) - 5;
        t->a.pad = 4;
    }
}
