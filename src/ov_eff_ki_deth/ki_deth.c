#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_DETH = 0x180,    /* s VELO, s DMY */
    EFC_FREE = 0x181,
    EFC_ERASE = 0x182,
};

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
    CVECTOR c1;
    s32 x1;
    Uv uv1;
    CVECTOR c2;
    s32 x2;
    Uv uv2;
} PolyGT3;
typedef struct {
    s32 col, col2;
    u32 b, a;
} FaceFT4;
typedef struct {
    s16 x, y;
} Point;
typedef struct {
    u8 pad0[0x3];
    u8 len;
    CVECTOR c0;
    Point x0;
    Uv uv0;
    CVECTOR c1;
    Point x1;
    Uv uv1;
    CVECTOR c2;
    Point x2;
    Uv uv2;
    CVECTOR c3;
    s32 x3;
    Uv uv3;
} PolyGT4;

extern s32 gDepthShift;
extern s32 gParentMatrix;
extern u8 gEffectCommands[];
extern s32 gEffectTime;
extern s32 gCommandNow; /* the command that is running, 0: none */
extern s32 gCommandTime; /* its frames so far */
extern s32 gCommandFrames; /* and how many it takes */
extern s32 gPartIsSecond; /* the second part of the model is being drawn */
extern s32 gPartDrop;
extern BattleChar *gWho; /* the character being worked on */
extern u16 gPlainPalette[];
extern u16 *gPaletteBefore[];
extern u16 *gPaletteNow[];
extern s32 gUnused7E30;
extern s32 gUnused7E38;
extern SVECTOR gHolePlaces[];
extern s32 gPaletteX;
extern s32 gPaletteY;
extern u16 gMeshTPage;
extern u16 gMeshClut;
extern CVECTOR gMeshColor;
extern u16 gMeshTPageAdd;
extern u16 gMeshClutAdd;
extern s32 *gMeshOt;
extern u8 gVertIsGone[];

void commandDeth(EffectMsg *msg);
void commandFree();
void commandErase(EffectMsg *msg);
void programStart(void);
void holesFollowParticles(void);
void programFrame(void);
void programEnd(void);
void vertexColor(SVECTOR *vert, CVECTOR *out, CVECTOR *color);
void workClear(void);
void actorDrawShaded(Actor *actor, u32 *ot);
void drawParts(Actor *actor, u32 *ot);
void drawTris(SVECTOR *verts, SVECTOR *normals, s16 count, FaceFT3 *faces);
void drawTri(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, u32 uv01, u16 uv2);
void drawQuads(SVECTOR *verts, SVECTOR *normals, s16 count, FaceFT4 *faces);
void drawQuad(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, SVECTOR *vert3, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, CVECTOR *normal3, u32 uv01, u32 uv23);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_DETH/EFC_FREE/EFC_ERASE run the effects, others go
 * to the default handler. Modes 0, EFC_DETH, EFC_FREE, EFC_ERASE, 1 return `ret` unset (the original returns $s1). */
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

/* Effect setup: grabs the target actor, then saves its two palette rows from VRAM. */
void commandDeth(EffectMsg *msg) {
    RECT rect;
    BattleChar *caster;
    Actor *actor;
    u16 clut;
    s32 i;
    s32 t;

    t = msg->h[2];
    gCommandNow = EFC_DETH;
    gCommandTime = 0;
    gCommandFrames = t;
    caster = lookupCaster(0);
    actor = caster->actor;
    gWho = caster;
    actor->loop = 0;
    actorStartMotion(actor, 0x80, 0x1E);
    actorClearFlags(actor, ACTOR_HIDDEN);
    clut = actor->clut;
    rect.w = 0x100;
    gPaletteX = (clut & 0x3F) << 4;
    gPaletteY = clut >> 6;
    rect.x = gPaletteX;
    rect.y = gPaletteY;
    rect.h = 1;
    for (i = 0; i < 2; i++) {
        gPaletteBefore[i] = memAlloc(0x200, 0, 6);
        gPaletteNow[i] = memAlloc(0x200, 0, 6);
        StoreImage(&rect, gPaletteBefore[i]);
        DrawSync(0);
        rect.y++;
    }
}

/* Uploads two palette rows to VRAM, then frees the source buffers. */
void commandFree() {
    RECT rect;

    rect.w = 0x100;
    rect.h = 1;
    rect.x = *(u16 *)&gPaletteX;
    rect.y = *(u16 *)&gPaletteY;
    LoadImage(&rect, gPaletteBefore[0]);
    DrawSync(0);
    rect.y++;
    LoadImage(&rect, gPaletteBefore[1]);
    DrawSync(0);
    memFree(gPaletteBefore[0]);
    memFree(gPaletteBefore[1]);
    memFree(gPaletteNow[0]);
    memFree(gPaletteNow[1]);
}

/* Command ERASE: the caster fades away. */
void commandErase(EffectMsg *msg) {
    RECT rect;
    s32 i, w, n, t;
    u32 clut;

    t = msg->h[2];
    n = 0x5DC / (t - 0xF);
    gCommandNow = EFC_ERASE;
    gCommandTime = 0;
    gUnused7E30 = -0x5DC;
    gCommandFrames = t;
    gUnused7E38 = n;
    gWho = lookupTarget(0);
    clut = gWho->actor->clut;
    rect.w = 0x100;
    rect.h = 1;
    rect.x = (clut & 0x3F) << 4;
    rect.y = clut >> 6;
    StoreImage(&rect, gPlainPalette);
    DrawSync(0);
    for (i = 0, w = 0xFFFF; i < 0x100; i++) {
        if (gPlainPalette[i] != 0) {
            gPlainPalette[i] = w;
        }
    }
    rect.x = 0x100;
    rect.y = 0xEC;
    rect.w = 0x100;
    rect.h = 1;
    LoadImage(&rect, gPlainPalette);
    DrawSync(0);
    rect.y++;
    LoadImage(&rect, gPlainPalette);
    DrawSync(0);
}

/* Start: show the caster, nothing gone of it yet; add the commands and start the script. */
void programStart(void) {
    BattleChar *caster = lookupCaster(0);
    Actor *actor = caster->actor;
    gWho = caster;
    actorClearFlags(actor, ACTOR_HIDDEN);
    workClear();
    toolsAddCommands(gEffectCommands);
    effectScriptStart();
}

/* The holes in the model are where the particles are. */
void holesFollowParticles(void) {
    s32 i;
    Resource *res;
    VECTOR *particlePos;
    for (i = 0; i < 6; i++) {
        res = resourceFind(0xA, ((i + '0') << 24) + 0x6B6968);
        if (res != 0) {
            particlePos = 0;
            while ((particlePos = (VECTOR *)genNextParticle((Particle *)particlePos, res)) != 0) {
                gHolePlaces[i].vx = particlePos->vx >> 16;
                gHolePlaces[i].vy = particlePos->vy >> 16;
                gHolePlaces[i].vz = particlePos->vz >> 16;
            }
        }
    }
}

/* Every frame: turn the palette of the caster grey (DETH) or draw it with the holes in it (ERASE). */
void programFrame(void) {
    RECT rect;
    Actor *actor;
    s32 i, j, part;
    u8 b;
    s32 r, g;
    u8 newR, newG, newB;
    u16 light;
    u32 pixel;
    u16 *dst;
    s32 v;

    gEffectTime += gFrames;
    gWho = lookupCaster(0);
    actor = gWho->actor;
    holesFollowParticles();
    switch (gCommandNow) {
    case EFC_DETH:
        gCommandTime += gFrames;
        if (gCommandTime > gCommandFrames) {
            gCommandNow = 0;
        } else {
            part = (gCommandTime << 12) / gCommandFrames;
            rect.x = *(u16 *)&gPaletteX;
            rect.y = *(u16 *)&gPaletteY;
            rect.w = 0x100;
            rect.h = 1;
            v = 0x1000 - part;
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 0x100; j++) {
                    pixel = gPaletteBefore[i][j];
                    dst = (u16 *)(j * 2 + (s32)gPaletteNow[i]);
                    r = pixel >> 10;
                    g = pixel >> 5;
                    r &= 0x1F;
                    g &= 0x1F;
                    b = *(u8 *)&gPaletteBefore[i][j] & 0x1F;
                    light = (r + g + b) / 3;
                    newR = (u32)(light * part + r * v) >> 12;
                    newG = (u32)(light * part + g * v) >> 12;
                    newB = (u32)(light * part + b * v) >> 12;
                    if (pixel != 0) {
                        *dst = (newR << 10) | -0x8000 | (newG << 5) | newB;
                    } else {
                        *dst = 0;
                    }
                }
                LoadImage(&rect, gPaletteNow[i]);
                DrawSync(0);
                rect.y++;
            }
        }
        break;
    case EFC_ERASE:
        gCommandTime += gFrames;
        if (gCommandTime > gCommandFrames) {
            gCommandNow = 0;
            actor->pos.vy = 0;
            actorClearFlags(actor, ACTOR_TRANSLUCENT);
        } else {
            actorClearFlags(actor, ACTOR_HIDDEN);
            gParentMatrix = 0;
            gActorCamera = gCameraMatrix;
            actorUpdateMotion(actor);
            actorBoneMatrices(actor);
            actorWorldMatrices(actor);
            actorSetFlags(actor, ACTOR_TRANSLUCENT);
            actorSetBlend(actor, 1);
            actorDrawShaded(actor, gOt);
            actorSetFlags(actor, ACTOR_HIDDEN);
        }
        break;
    }
    j = 5;
    do {
        j--;
    } while (j >= 0);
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

/* Color of a vertex: black once one of the six holes has touched it. */
void vertexColor(SVECTOR *vert, CVECTOR *out, CVECTOR *color) {
    SVECTOR delta;
    s32 n = 0x80;
    s32 i;

    if (gCommandNow == EFC_ERASE) {
        if (gVertIsGone[vert->pad >> 3] == 0) {
            for (i = 0; i < 6; i++) {
                delta.vx = vert->vx - gHolePlaces[i].vx;
                delta.vy = vert->vy - gHolePlaces[i].vy;
                delta.vz = vert->vz - gHolePlaces[i].vz;
                if (delta.vx * delta.vx + delta.vy * delta.vy + delta.vz * delta.vz < 90000) {
                    n = 0;
                    gVertIsGone[vert->pad >> 3] = 1;
                }
            }
        } else {
            n = 0;
        }
    }
    out->r = n * color->r >> 7;
    out->g = n * color->g >> 7;
    out->b = n * color->b >> 7;
}

/* Clear the 2000-byte work buffer, walking it from the end. */
void workClear(void) {
    s32 i = 1999;
    u8 *entry = gVertIsGone + i;

    do {
        *entry = 0;
        i--;
        entry--;
    } while (i >= 0);
}

/* Draw an actor with the drawParts of this effect, which colors the vertices one by one. */
void actorDrawShaded(Actor *actor, u32 *ot) {
    if (gCommandNow == EFC_ERASE && gCommandTime >= 0x8D) {
        gPartDrop += gFrames * 10;
    }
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
                    drawTris(verts, normals, p->a, (FaceFT3 *)p->b);
                    break;
                case 0x2C:
                    drawQuads(verts, normals, p->a, (FaceFT4 *)p->b);
                    break;
                }
            }
            p++;
        }
    }
}

/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void drawTris(SVECTOR *verts, SVECTOR *normals, s16 count, FaceFT3 *faces) {
    SVECTOR cache[32];
    SVECTOR v0, v1, v2;
    CVECTOR normal0, normal1, normal2;
    SVECTOR *vert;
    s32 pos;
    SVECTOR *slot0, *slot1, *slot2;
    s32 n;
    u32 word0, word1;
    s32 k, col;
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
            v0 = *(SVECTOR *)((u8 *)cache + ((pos + (index0)) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index0);
            vert->pad = index0;
            v0 = *vert;
        }
        if (index1 < 0) {
            k = index1 + 8;
            v1 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index1);
            vert->pad = index1;
            v1 = *vert;
        }
        if (index2 < 0) {
            k = index2 + 16;
            v2 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index2);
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
        slot0 = (SVECTOR *)((u8 *)cache + (pos & 0xF8));
        slot1 = (SVECTOR *)((u8 *)cache + ((pos + 8) & 0xF8));
        slot2 = (SVECTOR *)((u8 *)cache + ((pos + 16) & 0xF8));
        pos += 32;
        n--;
        *slot0 = v0;
        *slot1 = v1;
        *slot2 = v2;
        offset0 = v0.pad;
        col = faces->col;
        offset1 = v1.pad;
        offset2 = v2.pad;
        normal0 = *(CVECTOR *)((u8 *)normals + (offset0 >> 1));
        normal1 = *(CVECTOR *)((u8 *)normals + (offset1 >> 1));
        normal2 = *(CVECTOR *)((u8 *)normals + (offset2 >> 1));
        drawTri(&v0, &v1, &v2, &normal0, &normal1, &normal2, col, cur);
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

/* Draw one textured triangle; vertexColor gives the colors of its corners. */
void drawTri(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, u32 uv01, u16 uv2) {
    CVECTOR colors[3];
    s32 depths[4];
    s32 flg, otz;
    u32 pageBits;
    PolyGT3 *poly = (PolyGT3 *)gPacket;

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
    vertexColor(vert0, &colors[0], &gMeshColor);
    vertexColor(vert1, &colors[1], &gMeshColor);
    vertexColor(vert2, &colors[2], &gMeshColor);
    poly->c0 = colors[0];
    poly->c1 = colors[1];
    poly->c2 = colors[2];
    poly->len = 9;
    poly->c0.cd = 0x34;
    if (gMeshColor.cd & 2) {
        SetSemiTrans(poly, 1);
    } else {
        SetSemiTrans(poly, 0);
    }
    *(u32 *)&poly->uv0 = (uv01 & 0xFFFF) | ((gMeshClut + ((s16)gMeshClutAdd << 6)) << 16);
    *(u32 *)&poly->uv1 = (uv01 >> 16) | ((gMeshTPage + (s16)gMeshTPageAdd) << 16);
    *(u16 *)&poly->uv2 = uv2;
    SetSemiTrans(poly, 1);
    AddPrim(&gMeshOt[otz], poly);
    poly = (PolyGT3 *)gPacket;
    gPacket = (u8 *)(poly + 1);
    gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
    poly->c0 = colors[0];
    poly->c1 = colors[1];
    poly->c2 = colors[2];
    poly->len = 9;
    poly->c0.cd = 0x34;
    if (gMeshColor.cd & 2) {
        SetSemiTrans(poly, 1);
    } else {
        SetSemiTrans(poly, 0);
    }
    pageBits = gMeshTPage & 0xFF9F;
    *(u32 *)&poly->uv0 = (uv01 & 0xFFFF) | ((((s16)gMeshClutAdd << 6) + 0x3B10) << 16);
    *(u32 *)&poly->uv1 = (uv01 >> 16) | (((pageBits | 0x40) + (s16)gMeshTPageAdd) << 16);
    *(u16 *)&poly->uv2 = uv2;
    AddPrim(gMeshOt + otz + 1, poly);
}

/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void drawQuads(SVECTOR *verts, SVECTOR *normals, s16 count, FaceFT4 *faces) {
    SVECTOR cache[32];
    SVECTOR v0, v1, v2, v3;
    CVECTOR normal0, normal1, normal2, normal3;
    SVECTOR *vert;
    SVECTOR *slot0, *slot1, *slot2, *slot3;
    s32 pos, number, n, k, col, col2;
    u32 word0, word1;
    u16 clutAdd, tpageAdd;
    s16 next0, next1, next2, next3, index0, index1, index2, index3;

    pos = 0;
    number = 0;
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
            vert = (SVECTOR *)((u8 *)verts + index0);
            vert->pad = index0;
            v0 = *vert;
        }
        if (index1 < 0) {
            k = index1 + 8;
            v1 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index1);
            vert->pad = index1;
            v1 = *vert;
        }
        if (index2 < 0) {
            k = index2 + 16;
            v2 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index2);
            vert->pad = index2;
            v2 = *vert;
        }
        if (index3 < 0) {
            k = index3 + 24;
            v3 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            vert = (SVECTOR *)((u8 *)verts + index3);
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
        slot0 = (SVECTOR *)((u8 *)cache + ((pos) & 0xF8));
        slot1 = (SVECTOR *)((u8 *)cache + ((pos + 8) & 0xF8));
        slot2 = (SVECTOR *)((u8 *)cache + ((pos + 16) & 0xF8));
        slot3 = (SVECTOR *)((u8 *)cache + ((pos + 24) & 0xF8));
        *slot0 = v0;
        *slot1 = v1;
        *slot2 = v2;
        *slot3 = v3;
        pos += 32;
        col = faces->col;
        col2 = faces->col2;
        index0 = v0.pad;
        index1 = v1.pad;
        index2 = v2.pad;
        index3 = v3.pad;
        normal0 = *(CVECTOR *)((u8 *)normals + (index0 >> 1));
        normal1 = *(CVECTOR *)((u8 *)normals + (index1 >> 1));
        normal2 = *(CVECTOR *)((u8 *)normals + (index2 >> 1));
        normal3 = *(CVECTOR *)((u8 *)normals + (index3 >> 1));
        if (gPartIsSecond != 0 && number >= 8) {
            v0.vy += *(s16 *)&gPartDrop;
            v1.vy += *(s16 *)&gPartDrop;
            v2.vy += *(s16 *)&gPartDrop;
            v3.vy += *(s16 *)&gPartDrop;
        } else if ((u32)(number - 16) < 48) {
            v0.vy += *(s16 *)&gPartDrop;
            v1.vy += *(s16 *)&gPartDrop;
            v2.vy += *(s16 *)&gPartDrop;
            v3.vy += *(s16 *)&gPartDrop;
        }
        if (v0.vy > 0) v0.vy = 0;
        if (v1.vy > 0) v1.vy = 0;
        if (v2.vy > 0) v2.vy = 0;
        if (v3.vy > 0) v3.vy = 0;
        drawQuad(&v0, &v1, &v2, &v3, &normal0, &normal1, &normal2, &normal3, col, col2);
        n--;
        faces++;
        number++;
    }
}

#define gte_stsxy3c(r0) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 4(%0); swc2 $14, 8(%0)" : : "r"(r0) : "memory")

/* Draw one textured quad; vertexColor gives the colors of its corners. */
void drawQuad(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, SVECTOR *vert3, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, CVECTOR *normal3, u32 uv01, u32 uv23) {
    Point sxy[4];
    CVECTOR colors[4];
    s32 depths[4];
    s32 flg, otz;
    u32 pageBits;
    PolyGT4 *poly = (PolyGT4 *)gPacket;

    gPacket = (u8 *)(poly + 1);
    gte_ldv3(vert0, vert1, vert2);
    gte_rtpt();
    gte_stflg(&flg);
    gte_nclip();
    gte_stopz(&otz);
    gte_stsxy3c(sxy);
    gte_ldv0(vert3);
    gte_rtps();
    *(s32 *)&poly->x0 = *(s32 *)&sxy[0];
    *(s32 *)&poly->x1 = *(s32 *)&sxy[1];
    *(s32 *)&poly->x2 = *(s32 *)&sxy[2];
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
    vertexColor(vert0, &colors[0], &gMeshColor);
    vertexColor(vert1, &colors[1], &gMeshColor);
    vertexColor(vert2, &colors[2], &gMeshColor);
    vertexColor(vert3, &colors[3], &gMeshColor);
    poly->c0 = colors[0];
    poly->c1 = colors[1];
    poly->c2 = colors[2];
    poly->c3 = colors[3];
    poly->len = 0xC;
    poly->c0.cd = 0x3C;
    if (gMeshColor.cd & 2) {
        SetSemiTrans(poly, 1);
    } else {
        SetSemiTrans(poly, 0);
    }
    *(u32 *)&poly->uv0 = (uv01 & 0xFFFF) | ((gMeshClut + ((s16)gMeshClutAdd << 6)) << 16);
    *(u32 *)&poly->uv1 = (uv01 >> 16) | ((gMeshTPage + (s16)gMeshTPageAdd) << 16);
    *(u16 *)&poly->uv2 = uv23;
    *(u16 *)&poly->uv3 = uv23 >> 16;
    AddPrim(gMeshOt + otz + 1, poly);
    poly = (PolyGT4 *)gPacket;
    gPacket = (u8 *)(poly + 1);
    *(s32 *)&poly->x0 = *(s32 *)&sxy[0];
    *(s32 *)&poly->x1 = *(s32 *)&sxy[1];
    *(s32 *)&poly->x2 = *(s32 *)&sxy[2];
    gte_stsxy(&poly->x3);
    poly->c0 = colors[0];
    poly->c1 = colors[1];
    poly->c2 = colors[2];
    poly->c3 = colors[3];
    poly->len = 0xC;
    poly->c0.cd = 0x3C;
    if (gMeshColor.cd & 2) {
        SetSemiTrans(poly, 1);
    } else {
        SetSemiTrans(poly, 0);
    }
    pageBits = gMeshTPage & 0xFF9F;
    *(u32 *)&poly->uv0 = (uv01 & 0xFFFF) | ((((s16)gMeshClutAdd << 6) + 0x3B10) << 16);
    *(u32 *)&poly->uv1 = (uv01 >> 16) | (((pageBits | 0x40) + (s16)gMeshTPageAdd) << 16);
    *(u16 *)&poly->uv2 = uv23;
    *(u16 *)&poly->uv3 = uv23 >> 16;
    AddPrim(gMeshOt + otz + 1, poly);
}
