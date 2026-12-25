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
} Prim;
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
} Pk;
typedef struct {
    s32 col, col2;
    u32 b, a;
} Prim2;
typedef struct {
    s16 x, y;
} Xy;
typedef struct {
    u8 u, v;
    u16 c;
} Uv2;
typedef struct {
    u8 pad0[0x3];
    u8 len;
    CVECTOR c0;
    Xy x0;
    Uv2 uv0;
    CVECTOR c1;
    Xy x1;
    Uv2 uv1;
    CVECTOR c2;
    Xy x2;
    Uv2 uv2;
    CVECTOR c3;
    s32 x3;
    Uv2 uv3;
} Pk2;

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
void actorDrawShaded(Actor *actor, u32 *a1);
void drawParts(Actor *actor, u32 *ot);
void drawTris(SVECTOR *verts, SVECTOR *cols, s16 count, Prim *p);
void drawTri(SVECTOR *a, SVECTOR *b, SVECTOR *c, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, u32 uv, u16 uv2);
void drawQuads(SVECTOR *verts, SVECTOR *cols, s16 count, Prim2 *p);
void drawQuad(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, CVECTOR *n3, u32 uv, u32 uv2);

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
    u32 c;
    BattleChar *who;

    t = msg->h[2];
    n = 0x5DC / (t - 0xF);
    gCommandNow = EFC_ERASE;
    gCommandTime = 0;
    gUnused7E30 = -0x5DC;
    gCommandFrames = t;
    gUnused7E38 = n;
    gWho = lookupTarget(0);
    c = gWho->actor->clut;
    rect.w = 0x100;
    rect.h = 1;
    rect.x = (c & 0x3F) << 4;
    rect.y = c >> 6;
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
    VECTOR *p;
    for (i = 0; i < 6; i++) {
        res = resourceFind(0xA, ((i + '0') << 24) + 0x6B6968);
        if (res != 0) {
            p = 0;
            while ((p = (VECTOR *)genNextParticle((Particle *)p, res)) != 0) {
                gHolePlaces[i].vx = p->vx >> 16;
                gHolePlaces[i].vy = p->vy >> 16;
                gHolePlaces[i].vz = p->vz >> 16;
            }
        }
    }
}

/* Every frame: turn the palette of the caster grey (DETH) or draw it with the holes in it (ERASE). */
void programFrame(void) {
    RECT rect;
    Actor *actor;
    s32 i, j, f;
    u8 b;
    s32 r, g;
    u8 r2, g2, b2;
    u16 l;
    u32 px;
    u16 *d;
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
            f = (gCommandTime << 12) / gCommandFrames;
            rect.x = *(u16 *)&gPaletteX;
            rect.y = *(u16 *)&gPaletteY;
            rect.w = 0x100;
            rect.h = 1;
            v = 0x1000 - f;
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 0x100; j++) {
                    px = gPaletteBefore[i][j];
                    d = (u16 *)(j * 2 + (s32)gPaletteNow[i]);
                    r = px >> 10;
                    g = px >> 5;
                    r &= 0x1F;
                    g &= 0x1F;
                    b = *(u8 *)&gPaletteBefore[i][j] & 0x1F;
                    l = (r + g + b) / 3;
                    r2 = (u32)(l * f + r * v) >> 12;
                    g2 = (u32)(l * f + g * v) >> 12;
                    b2 = (u32)(l * f + b * v) >> 12;
                    if (px != 0) {
                        *d = (r2 << 10) | -0x8000 | (g2 << 5) | b2;
                    } else {
                        *d = 0;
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
    SVECTOR d;
    s32 n = 0x80;
    s32 i;

    if (gCommandNow == EFC_ERASE) {
        if (gVertIsGone[vert->pad >> 3] == 0) {
            for (i = 0; i < 6; i++) {
                d.vx = vert->vx - gHolePlaces[i].vx;
                d.vy = vert->vy - gHolePlaces[i].vy;
                d.vz = vert->vz - gHolePlaces[i].vz;
                if (d.vx * d.vx + d.vy * d.vy + d.vz * d.vz < 90000) {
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
    u8 *p = gVertIsGone + i;

    do {
        *p = 0;
        i--;
        p--;
    } while (i >= 0);
}

/* Draw an actor with the drawParts of this effect, which colors the vertices one by one. */
void actorDrawShaded(Actor *actor, u32 *a1) {
    if (gCommandNow == EFC_ERASE && gCommandTime >= 0x8D) {
        gPartDrop += gFrames * 10;
    }
    actorGetBox(actor, &actor->min, &actor->max);
    actorSkin(actor, gVertBuffer, gDepthBuffer);
    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    drawParts(actor, a1);
}

/* Draw each part of the actor: its color, texture page and flags, then its lists of triangles and quads. Notes which
 * part is the second one. */
void drawParts(Actor *actor, u32 *ot) {
    struct { s16 type; s16 a; s32 b; } *p;
    SVECTOR *verts, *normals;
    s32 nparts;
    s32 i, j, n;
    u8 cd;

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
            cd = gMeshColor.cd;
            gMeshTPage |= (cd & 0xC) << 3;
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
                    drawTris(verts, normals, p->a, (Prim *)p->b);
                    break;
                case 0x2C:
                    drawQuads(verts, normals, p->a, (Prim2 *)p->b);
                    break;
                }
            }
            p++;
        }
    }
}

/* Draw `count` triangles.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void drawTris(SVECTOR *verts, SVECTOR *cols, s16 count, Prim *p) {
    SVECTOR cache[32];
    SVECTOR v0, v1, v2;
    CVECTOR c0, c1, c2;
    SVECTOR *s;
    s32 pos;
    SVECTOR *d0, *d1, *d2;
    CVECTOR *e0, *e1, *e2;
    s32 n;
    u32 a, b, hi;
    s32 k, col;
    s16 w0, w1, w2;
    u16 tex, cur;
    u16 f0, f1;
    s16 i0, i1, i2;

    pos = 0;
    n = count;
    b = p[0].b;
    a = p[0].a;
    i2 = a >> 16;
    tex = a;
    f0 = b & 1;
    f1 = (b >> 16) & 1;
    i0 = (s16)b >> 1;
    i1 = (s16)(b >> 16) >> 1;
    while (n != 0) {
        gMeshClutAdd = f0;
        gMeshTPageAdd = f1;
        cur = tex;
        if (i0 < 0) {
            v0 = *(SVECTOR *)((u8 *)cache + ((pos + (i0)) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + i0);
            s->pad = i0;
            v0 = *s;
        }
        if (i1 < 0) {
            k = i1 + 8;
            v1 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + i1);
            s->pad = i1;
            v1 = *s;
        }
        if (i2 < 0) {
            k = i2 + 16;
            v2 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + i2);
            s->pad = i2;
            v2 = *s;
        }
        if (n >= 2) {
            b = p[1].b;
            a = p[1].a;
            i2 = a >> 16;
            tex = a;
            f0 = b & 1;
            f1 = (b >> 16) & 1;
            i0 = (s16)b >> 1;
            i1 = (s16)(b >> 16) >> 1;
        }
        d0 = (SVECTOR *)((u8 *)cache + (pos & 0xF8));
        d1 = (SVECTOR *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVECTOR *)((u8 *)cache + ((pos + 16) & 0xF8));
        pos += 32;
        n--;
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        w0 = v0.pad;
        col = p->col;
        w1 = v1.pad;
        w2 = v2.pad;
        c0 = *(CVECTOR *)((u8 *)cols + (w0 >> 1));
        c1 = *(CVECTOR *)((u8 *)cols + (w1 >> 1));
        c2 = *(CVECTOR *)((u8 *)cols + (w2 >> 1));
        drawTri(&v0, &v1, &v2, &c0, &c1, &c2, col, cur);
        p++;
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
void drawTri(SVECTOR *a, SVECTOR *b, SVECTOR *c, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, u32 uv, u16 uv2) {
    CVECTOR cl[3];
    s32 sz[4];
    s32 flg, otz;
    u32 tp;
    Pk *p = (Pk *)gPacket;

    gPacket = (u8 *)(p + 1);
    gte_ldv3(a, b, c);
    gte_rtpt();
    gte_stflg(&flg);
    gte_nclip();
    gte_stopz(&otz);
    gte_stsxy3(&p->x0, &p->x1, &p->x2);
    if (gMeshColor.cd & 0x10) {
        gte_stsz3c(sz);
        otz = sz[0];
        if (sz[1] < otz) {
            otz = sz[1];
        }
        if (otz > sz[2]) {
            otz = sz[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3();
        gte_stotz(&otz);
    }
    otz >>= gDepthShift;
    vertexColor(a, &cl[0], &gMeshColor);
    vertexColor(b, &cl[1], &gMeshColor);
    vertexColor(c, &cl[2], &gMeshColor);
    p->c0 = cl[0];
    p->c1 = cl[1];
    p->c2 = cl[2];
    p->len = 9;
    p->c0.cd = 0x34;
    if (gMeshColor.cd & 2) {
        SetSemiTrans(p, 1);
    } else {
        SetSemiTrans(p, 0);
    }
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((gMeshClut + ((s16)gMeshClutAdd << 6)) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | ((gMeshTPage + (s16)gMeshTPageAdd) << 16);
    *(u16 *)&p->uv2 = uv2;
    SetSemiTrans(p, 1);
    AddPrim(&gMeshOt[otz], p);
    p = (Pk *)gPacket;
    gPacket = (u8 *)(p + 1);
    gte_stsxy3(&p->x0, &p->x1, &p->x2);
    p->c0 = cl[0];
    p->c1 = cl[1];
    p->c2 = cl[2];
    p->len = 9;
    p->c0.cd = 0x34;
    if (gMeshColor.cd & 2) {
        SetSemiTrans(p, 1);
    } else {
        SetSemiTrans(p, 0);
    }
    tp = gMeshTPage & 0xFF9F;
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((((s16)gMeshClutAdd << 6) + 0x3B10) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | (((tp | 0x40) + (s16)gMeshTPageAdd) << 16);
    *(u16 *)&p->uv2 = uv2;
    AddPrim(gMeshOt + otz + 1, p);
}

/* Draw `count` quads.  Vertex offsets below zero pick an earlier vertex from a 32-entry ring. */
void drawQuads(SVECTOR *verts, SVECTOR *cols, s16 count, Prim2 *p) {
    SVECTOR cache[32];
    SVECTOR v0, v1, v2, v3;
    CVECTOR c0, c1, c2, c3;
    SVECTOR *s;
    SVECTOR *d0, *d1, *d2, *d3;
    s32 pos, m, n, k, col, col2;
    u32 a, b;
    u16 f0, f1;
    s16 i0, i1, i2, i3, j0, j1, j2, j3;

    pos = 0;
    m = 0;
    n = count;
    b = p[0].b;
    a = p[0].a;
    i2 = a;
    i3 = a >> 16;
    f0 = b & 1;
    f1 = (b >> 16) & 1;
    i0 = (s16)b >> 1;
    i1 = (s16)(b >> 16) >> 1;
    while (n != 0) {
        j0 = i0;
        j1 = i1;
        j2 = i2;
        j3 = i3;
        gMeshClutAdd = f0;
        gMeshTPageAdd = f1;
        if (j0 < 0) {
            v0 = *(SVECTOR *)((u8 *)cache + ((pos + j0) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + j0);
            s->pad = j0;
            v0 = *s;
        }
        if (j1 < 0) {
            k = j1 + 8;
            v1 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + j1);
            s->pad = j1;
            v1 = *s;
        }
        if (j2 < 0) {
            k = j2 + 16;
            v2 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + j2);
            s->pad = j2;
            v2 = *s;
        }
        if (j3 < 0) {
            k = j3 + 24;
            v3 = *(SVECTOR *)((u8 *)cache + ((pos + k) & 0xF8));
        } else {
            s = (SVECTOR *)((u8 *)verts + j3);
            s->pad = j3;
            v3 = *s;
        }
        if (n >= 2) {
            b = p[1].b;
            a = p[1].a;
            i2 = a;
            i3 = a >> 16;
            f0 = b & 1;
            f1 = (b >> 16) & 1;
            i0 = (s16)b >> 1;
            i1 = (s16)(b >> 16) >> 1;
        }
        d0 = (SVECTOR *)((u8 *)cache + ((pos) & 0xF8));
        d1 = (SVECTOR *)((u8 *)cache + ((pos + 8) & 0xF8));
        d2 = (SVECTOR *)((u8 *)cache + ((pos + 16) & 0xF8));
        d3 = (SVECTOR *)((u8 *)cache + ((pos + 24) & 0xF8));
        *d0 = v0;
        *d1 = v1;
        *d2 = v2;
        *d3 = v3;
        pos += 32;
        col = p->col;
        col2 = p->col2;
        j0 = v0.pad;
        j1 = v1.pad;
        j2 = v2.pad;
        j3 = v3.pad;
        c0 = *(CVECTOR *)((u8 *)cols + (j0 >> 1));
        c1 = *(CVECTOR *)((u8 *)cols + (j1 >> 1));
        c2 = *(CVECTOR *)((u8 *)cols + (j2 >> 1));
        c3 = *(CVECTOR *)((u8 *)cols + (j3 >> 1));
        if (gPartIsSecond != 0 && m >= 8) {
            v0.vy += *(s16 *)&gPartDrop;
            v1.vy += *(s16 *)&gPartDrop;
            v2.vy += *(s16 *)&gPartDrop;
            v3.vy += *(s16 *)&gPartDrop;
        } else if ((u32)(m - 16) < 48) {
            v0.vy += *(s16 *)&gPartDrop;
            v1.vy += *(s16 *)&gPartDrop;
            v2.vy += *(s16 *)&gPartDrop;
            v3.vy += *(s16 *)&gPartDrop;
        }
        if (v0.vy > 0) v0.vy = 0;
        if (v1.vy > 0) v1.vy = 0;
        if (v2.vy > 0) v2.vy = 0;
        if (v3.vy > 0) v3.vy = 0;
        drawQuad(&v0, &v1, &v2, &v3, &c0, &c1, &c2, &c3, col, col2);
        n--;
        p++;
        m++;
    }
}

#define gte_stsxy3c(r0) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 4(%0); swc2 $14, 8(%0)" : : "r"(r0) : "memory")

/* Draw one textured quad; vertexColor gives the colors of its corners. */
void drawQuad(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *d, CVECTOR *n0, CVECTOR *n1, CVECTOR *n2, CVECTOR *n3, u32 uv, u32 uv2) {
    Xy sxy[4];
    CVECTOR cl[4];
    s32 sz[4];
    s32 flg, otz;
    u32 tp;
    Pk2 *p = (Pk2 *)gPacket;

    gPacket = (u8 *)(p + 1);
    gte_ldv3(a, b, c);
    gte_rtpt();
    gte_stflg(&flg);
    gte_nclip();
    gte_stopz(&otz);
    gte_stsxy3c(sxy);
    gte_ldv0(d);
    gte_rtps();
    *(s32 *)&p->x0 = *(s32 *)&sxy[0];
    *(s32 *)&p->x1 = *(s32 *)&sxy[1];
    *(s32 *)&p->x2 = *(s32 *)&sxy[2];
    gte_stsxy(&p->x3);
    if (gMeshColor.cd & 0x10) {
        gte_stsz3c(sz);
        otz = sz[0];
        if (sz[1] < otz) {
            otz = sz[1];
        }
        if (otz > sz[2]) {
            otz = sz[2];
        }
        otz >>= 2;
    } else {
        gte_avsz3();
        gte_stotz(&otz);
    }
    otz >>= gDepthShift;
    if (otz >> (0xE - gDepthShift)) return;
    vertexColor(a, &cl[0], &gMeshColor);
    vertexColor(b, &cl[1], &gMeshColor);
    vertexColor(c, &cl[2], &gMeshColor);
    vertexColor(d, &cl[3], &gMeshColor);
    p->c0 = cl[0];
    p->c1 = cl[1];
    p->c2 = cl[2];
    p->c3 = cl[3];
    p->len = 0xC;
    p->c0.cd = 0x3C;
    if (gMeshColor.cd & 2) {
        SetSemiTrans(p, 1);
    } else {
        SetSemiTrans(p, 0);
    }
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((gMeshClut + ((s16)gMeshClutAdd << 6)) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | ((gMeshTPage + (s16)gMeshTPageAdd) << 16);
    *(u16 *)&p->uv2 = uv2;
    *(u16 *)&p->uv3 = uv2 >> 16;
    AddPrim(gMeshOt + otz + 1, p);
    p = (Pk2 *)gPacket;
    gPacket = (u8 *)(p + 1);
    *(s32 *)&p->x0 = *(s32 *)&sxy[0];
    *(s32 *)&p->x1 = *(s32 *)&sxy[1];
    *(s32 *)&p->x2 = *(s32 *)&sxy[2];
    gte_stsxy(&p->x3);
    p->c0 = cl[0];
    p->c1 = cl[1];
    p->c2 = cl[2];
    p->c3 = cl[3];
    p->len = 0xC;
    p->c0.cd = 0x3C;
    if (gMeshColor.cd & 2) {
        SetSemiTrans(p, 1);
    } else {
        SetSemiTrans(p, 0);
    }
    tp = gMeshTPage & 0xFF9F;
    *(u32 *)&p->uv0 = (uv & 0xFFFF) | ((((s16)gMeshClutAdd << 6) + 0x3B10) << 16);
    *(u32 *)&p->uv1 = (uv >> 16) | (((tp | 0x40) + (s16)gMeshTPageAdd) << 16);
    *(u16 *)&p->uv2 = uv2;
    *(u16 *)&p->uv3 = uv2 >> 16;
    AddPrim(gMeshOt + otz + 1, p);
}
