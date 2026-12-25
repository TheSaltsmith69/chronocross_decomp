#include "effect.h"

typedef struct {
    s32 w[8];
} MatrixWords;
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
extern MatrixWords gIdentity;
extern s32 gStepTime; /* frames in this step */
extern s32 gStep;
extern s32 gEffectTime;
extern Actor *gCasterActor;
extern BattleChar *gWho; /* the character being worked on */
extern u16 gMeshTPage;
extern u16 gMeshClut;
extern s32 gColorRadius;
extern SVECTOR gColorCenter;
extern CVECTOR gMeshColor;
extern u16 gMeshTPageAdd;
extern u16 gMeshClutAdd;
extern s32 *gMeshOt;

void programStart(void);
void programFrame(void);
void programEnd(void);
void vertexColor(SVECTOR *pos, CVECTOR *out);
void actorDrawShaded(Actor *actor, u32 *ot);
void drawParts(Actor *actor, u32 *ot);
void drawTris(SVECTOR *verts, SVECTOR *normals, s16 count, FaceFT3 *faces);
void drawTri(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, u32 uv01, u16 uv2);
void drawQuads(SVECTOR *verts, SVECTOR *normals, s16 count, FaceFT4 *faces);
void drawQuad(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, SVECTOR *vert3, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, CVECTOR *normal3, u32 uv01, u32 uv23);

/* Effect entry: mode 0 is the start, 1 every frame; any other mode goes to the default handler.
 * Modes 0 and 1 return `ret` without setting it (the original returns whatever is in $s0). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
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

/* Start: the color spreads from point 9 of the caster; start the scripts. */
void programStart(void) {
    VECTOR v;

    gStepTime = 0;
    gWho = lookupCaster(0);
    gCasterActor = gWho->actor;
    actorBoneMatrices(gCasterActor);
    actorWorldMatrices(gCasterActor);
    actorGetPointPos(gCasterActor, 9, &v);
    gColorCenter.vx = v.vx;
    gColorCenter.vy = v.vy;
    gColorCenter.vz = v.vz;
    effectScriptStart();
    gWho = lookupCaster(0);
    gWho->motion = 0x80;
    scriptStart(gWho->actor, 0x80, gWho->partner);
}

/* Every frame: draw the caster with the color that spreads over it, and scroll the texture at 0x1C0, 0x100. */
void programFrame(void) {
    MatrixWords identity = gIdentity;
    RECT rect;
    s32 n, t;
    s32 h;
    void *pixels;

    gEffectTime += gFrames;
    if (gEffectTime > 600) {
        gStepTime += gFrames;
        if (gStep == 0) {
            gColorRadius = (gStepTime << 3) * 6000 >> 12;
            if (gColorRadius > 880) {
                gStep = 1;
                gStepTime = 0;
            }
        } else if (gStep == 2) {
            gColorRadius = (gStepTime << 3) * 11000 >> 12;
        } else if (gStepTime > 50) {
            gStep = 2;
            gStepTime = 0;
        }
    }
    actorClearFlags(gCasterActor, ACTOR_HIDDEN);
    gActorCamera = gCameraMatrix;
    t = gFrames;
    actorSetMotionSpeed(gCasterActor, (s16)(t << 6));
    actorUpdateMotion(gCasterActor);
    actorSetFlags(gCasterActor, 0x40);
    actorDrawShaded(gCasterActor, gOt);
    actorClearFlags(gCasterActor, 0x40);
    actorSetFlags(gCasterActor, ACTOR_HIDDEN);
    n = gFrames;
    if (n != 0) {
        pixels = memAlloc(n << 9, 1, (h = n << 1, 6));
        rect.x = 0x1C0;
        rect.y = 0x100;
        rect.w = 0x80;
        rect.h = h;
        StoreImage(&rect, pixels);
        DrawSync(0);
        rect.x = 0x1C0;
        rect.y = h + 0x100;
        rect.w = 0x80;
        rect.h = 0x100 - h;
        MoveImage(&rect, 0x1C0, 0x100);
        DrawSync(0);
        rect.x = 0x1C0;
        rect.y = 0x200 - h;
        rect.w = 0x80;
        rect.h = h;
        LoadImage(&rect, pixels);
        DrawSync(0);
        memFree(pixels);
    }
}

/* End: show the caster. */
void programEnd(void) {
    actorClearFlags(gCasterActor, ACTOR_HIDDEN);
}

/* Grey level for a point from its distance to the ring centre. */
void vertexColor(SVECTOR *pos, CVECTOR *out) {
    SVECTOR delta;
    s32 r;
    s32 n = 0;

    delta.vy = gColorCenter.vy - pos->vy;
    delta.vz = gColorCenter.vz - pos->vz;
    r = SquareRoot0(delta.vy * delta.vy + delta.vz * delta.vz);
    switch (gStep) {
    case 0:
    case 1:
        if (r < gColorRadius / 2) {
            n = 0xC8;
        } else {
            n = r < gColorRadius ? 0x80 : 0;
        }
        break;
    case 2:
        if (r >= gColorRadius / 2) {
            n = 0xC8;
            if (r < gColorRadius) {
                n = 0x80;
            }
        }
        break;
    }
    out->r = n;
    out->g = n;
    out->b = n;
}

/* Draw an actor with the drawParts of this effect, which colors the vertices one by one. */
void actorDrawShaded(Actor *actor, u32 *ot) {
    actorBoneMatrices(actor);
    actorWorldMatrices(actor);
    actorGetBox(actor, &actor->min, &actor->max);
    shadowDraw(actor, ot);
    actorSkin(actor, gVertBuffer, gDepthBuffer);
    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    drawParts(actor, ot);
}

/* Draws each part of the model: sets up the part's tinted colour, texture page and draw flags,
   then runs its primitive list (0x24 and 0x2C primitives). */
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
        gMeshTPage = actor->tpage & 0xFF9F;
        code = gMeshColor.cd;
        gMeshColor.cd = (code & 0xF2) | 4;
        gMeshTPage |= (code & 0xC) << 3;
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
    s32 depths[4];
    s32 flg, otz;
    PolyGT3 *poly = (PolyGT3 *)gPacket;

    gPacket = (u8 *)(poly + 1);
    gte_ldv3(vert0, vert1, vert2);
    gte_rtpt();
    gte_stflg(&flg);
    gte_nclip();
    gte_stopz(&otz);
    if (otz <= 0) return;
    if (flg < 0) return;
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
    vertexColor(vert0, &poly->c0);
    vertexColor(vert1, &poly->c1);
    vertexColor(vert2, &poly->c2);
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
    if (gMeshColor.cd & 0x60) {
        poly->uv0.u = (s8)normal0->r - 0x80;
        poly->uv0.v = (s8)normal0->g - 0x80;
        poly->uv1.u = (s8)normal1->r - 0x80;
        poly->uv1.v = (s8)normal1->g - 0x80;
        poly->uv2.u = (s8)normal2->r - 0x80;
        poly->uv2.v = (s8)normal2->g - 0x80;
        if (!(gMeshColor.cd & 0x80)) {
            poly->uv1.c = ((gMeshColor.cd & 0xC) << 3) | 0x97;
            poly->uv0.c = 0x3AD0;
        }
        if (gMeshColor.cd & 0x40) {
            SetSemiTrans(poly, 1);
            AddPrim(&gMeshOt[otz], poly);
            poly = (PolyGT3 *)gPacket;
            gPacket = (u8 *)(poly + 1);
            gte_stsxy3(&poly->x0, &poly->x1, &poly->x2);
            poly->c0 = gMeshColor;
            poly->c1 = gMeshColor;
            poly->c2 = gMeshColor;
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
        }
    }
    AddPrim(&gMeshOt[otz], poly);
}

/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void drawQuads(SVECTOR *verts, SVECTOR *normals, s16 count, FaceFT4 *faces) {
    SVECTOR cache[32];
    SVECTOR v0, v1, v2, v3;
    CVECTOR normal0, normal1, normal2, normal3;
    SVECTOR *vert;
    SVECTOR *slot0, *slot1, *slot2, *slot3;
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
        n--;
        col2 = faces->col2;
        index0 = v0.pad;
        index1 = v1.pad;
        index2 = v2.pad;
        index3 = v3.pad;
        col = faces->col;
        normal0 = *(CVECTOR *)((u8 *)normals + (index0 >> 1));
        normal1 = *(CVECTOR *)((u8 *)normals + (index1 >> 1));
        normal2 = *(CVECTOR *)((u8 *)normals + (index2 >> 1));
        normal3 = *(CVECTOR *)((u8 *)normals + (index3 >> 1));
        drawQuad(&v0, &v1, &v2, &v3, &normal0, &normal1, &normal2, &normal3, col, col2);
        faces++;
    }
}

#define gte_stsxy3c(r0) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 4(%0); swc2 $14, 8(%0)" : : "r"(r0) : "memory")

/* Draw one textured quad; vertexColor gives the colors of its corners. */
void drawQuad(SVECTOR *vert0, SVECTOR *vert1, SVECTOR *vert2, SVECTOR *vert3, CVECTOR *normal0, CVECTOR *normal1, CVECTOR *normal2, CVECTOR *normal3, u32 uv01, u32 uv23) {
    Point sxy[4];
    s32 depths[4];
    s32 flg, otz;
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
    if (otz <= 0) {
        gte_nclip();
        gte_stopz(&otz);
        if (otz >= 0) return;
    }
    gte_stflg(&flg);
    if (flg < 0) return;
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
    vertexColor(vert0, &poly->c0);
    vertexColor(vert1, &poly->c1);
    vertexColor(vert2, &poly->c2);
    vertexColor(vert3, &poly->c3);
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
    if (gMeshColor.cd & 0x60) {
        poly->uv0.u = (s8)normal0->r - 0x80;
        poly->uv0.v = (s8)normal0->g - 0x80;
        poly->uv1.u = (s8)normal1->r - 0x80;
        poly->uv1.v = (s8)normal1->g - 0x80;
        poly->uv2.u = (s8)normal2->r - 0x80;
        poly->uv2.v = (s8)normal2->g - 0x80;
        poly->uv3.u = (s8)normal3->r - 0x80;
        poly->uv3.v = (s8)normal3->g - 0x80;
        if (!(gMeshColor.cd & 0x80)) {
            poly->uv1.c = ((gMeshColor.cd & 0xC) << 3) | 0x97;
            poly->uv0.c = 0x3AD0;
        }
        if (gMeshColor.cd & 0x40) {
            SetSemiTrans(poly, 1);
            AddPrim(&gMeshOt[otz], poly);
            poly = (PolyGT4 *)gPacket;
            gPacket = (u8 *)(poly + 1);
            *(s32 *)&poly->x0 = *(s32 *)&sxy[0];
            *(s32 *)&poly->x1 = *(s32 *)&sxy[1];
            *(s32 *)&poly->x2 = *(s32 *)&sxy[2];
            gte_stsxy(&poly->x3);
            poly->c0 = gMeshColor;
            poly->c1 = gMeshColor;
            poly->c2 = gMeshColor;
            poly->c3 = gMeshColor;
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
        }
    }
    AddPrim(&gMeshOt[otz], poly);
}
