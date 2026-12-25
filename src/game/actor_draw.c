#include "field.h"
#include "game.h"

/* Drawing characters: their skin, plain or with their tasks, with another picture. */

/* Vertices of a model that move with the same bones. */
typedef struct { s8 vx, vy, vz, pad; } ByteVector;
typedef struct {
    s32 prims, verts;
    ByteVector *normals;
    s32 nruns;
    SVECTOR *corners;
    s32 runs[1];      /* bone << 16 | how many; then the vertices between two bones */
} SkinPart;
extern s32 gActorsPlain; /* draw actors without their tasks */
extern s32 gActorTextureOn; /* use the texture from actorTextureSet */
extern s32 gWaterAngle; /* grows with every frame */
extern CVECTOR gDrawColor, gDrawColorDry, gDrawColorWater;  /* for the drawing in assembly: flags in .cd, colors */
extern s32 gActorClut, gDrawClut;
extern s32 gActorTPage, gDrawWater, gDrawTPage;
void fighterDraw(Actor *actor, u32 *ot);   /* a function of ov_battle */

/* the same for ov_field and ov_battle: draw FT3 and FT4 of a character, in assembly */
void fieldDrawLitGT3(s32 count, void *prims, u32 *ot);
void fieldDrawLitGT4(s32 count, void *prims, u32 *ot);
void fighterDrawLitGT3(s32 count, void *prims, u32 *ot);
void fighterDrawLitGT4(s32 count, void *prims, u32 *ot);
void actorSkinBattle(Actor *actor, SVECTOR *dst, ByteVector *normals);
void actorSkinField(Actor *actor, SVECTOR *dst, ByteVector *normals);
void actorDrawParts(Actor *actor, u32 *ot);

/* Draw characters without the changes that bits 0x20 and 0x40 of their flags stand for, ... */
void actorPlainOn(void) {
    gActorsPlain = 1;
}

/* ... with them. */
void actorPlainOff(void) {
    gActorsPlain = 0;
}

/* Another texture for the parts of characters whose color has bit 0x80, or their own. */
void actorTextureSet(s32 tpage, s32 clut) {
    gActorTPage = tpage;
    gActorClut = clut;
    gActorTextureOn = 1;
}

/* ... their own again. */
void actorTextureReset(void) {
    gActorTextureOn = 0;
}

/* Draw a character and print how long each half took. */
void actorDrawTimed(Actor *actor, u32 *ot) {
    s32 t, u;

    gWaterAngle = (gWaterAngle + 0x32) & 0xFFF;
    actorBoneMatrices(actor);
    actorWorldMatrices(actor);
    t = VSync(1);
    actorSkin(actor, gVertBuffer, gDepthBuffer);
    t = VSync(1) - t;
    u = VSync(1);
    SetRotMatrix(gActorCamera);
    SetTransMatrix(gActorCamera);
    actorDrawParts(actor, ot);
    u = VSync(1) - u;
    dbgPrintf("vertex tras = %d\n", t);
    dbgPrintf("draw = %d\n", u);
}

/* Set the colors, texture and flags for the drawing in assembly. */
#define SET_MATERIAL(a) \
    gDrawColor = gModelColor; \
    gDrawColorDry.r = gDrawColor.r * a->color.r / 128; \
    gDrawColorDry.g = gDrawColor.g * a->color.g / 128; \
    gDrawColorDry.b = gDrawColor.b * a->color.b / 128; \
    gDrawColorWater.r = gDrawColor.r * a->waterColor.r / 128; \
    gDrawColorWater.g = gDrawColor.g * a->waterColor.g / 128; \
    gDrawColorWater.b = gDrawColor.b * a->waterColor.b / 128; \
    gDrawColor.r = gDrawColorWater.r; \
    gDrawColor.g = gDrawColorWater.g; \
    gDrawColor.b = gDrawColorWater.b; \
    gDrawWater = (a->water << 16) | (u16)a->waterDepth; \
    if ((gDrawColor.cd & 0x80) && gActorTextureOn != 0) { \
        gDrawTPage = gActorTPage; \
        gDrawClut = gActorClut << 16; \
    } else { \
        gDrawClut = a->clut << 16; \
        gDrawTPage = a->tpage; \
    } \
    if (!(a->flags & 2)) { \
        gDrawTPage &= ~0x60; \
        gDrawTPage |= (gDrawColor.cd & 0xC) << 3;   /* the way to blend */ \
    } \
    gDrawColor.cd &= 0xF2; \
    gDrawTPage <<= 16; \
    if (a->flags & 2) { \
        gDrawColor.cd |= 2; \
    } \
    if (a->flags & 0x100) { \
        gDrawColor.cd |= 1; \
    } \
    if (a->flags & 0x20) { \
        gDrawColor.cd |= 0x20; \
    } \
    if (a->flags & 0x40) { \
        gDrawColor.cd |= 0x40; \
    } \
    if (a->flags & 0x80) { \
        gDrawColor.cd |= 0x80; \
    } \
    if ((void *)a->draw == (void *)fighterDraw) { \
        gDrawColor.cd |= 4; \
    } \
    if (gActorsPlain != 0) { \
        gDrawColor.cd &= 0x9F; \
    }

/* The FT3 of a character. */
void actorDrawFT3(Actor *actor, void *prims, s16 count, u32 *ot) {
    s32 n, k;

    if (gModelColor.cd & 1) {
        return;
    }
    SET_MATERIAL(actor);
    n = 1;
    gDrawColorWater.cd = gDrawColorDry.cd = (gDrawColor.cd & 2) | 0x34;
    if (gDrawColor.cd & 0x40) {
        n = 2;
    }
    {
        s32 size;

        k = count;
        size = n * sizeof(POLY_GT3);
        if (gPacket + k * size <= gPacketEnd) {
            if (gProgramKind == 0 || gProgramKind == 2) {
                fieldDrawLitGT3(count, prims, ot);
            } else {
                fighterDrawLitGT3(count, prims, ot);
            }
        }
    }
}

/* The FT4. */
void actorDrawFT4(Actor *actor, void *prims, s16 count, u32 *ot) {
    s32 n, k;

    if (gModelColor.cd & 1) {
        return;
    }
    SET_MATERIAL(actor);
    n = 1;
    gDrawColorWater.cd = gDrawColorDry.cd = (gDrawColor.cd & 2) | 0x3C;
    if (gDrawColor.cd & 0x40) {
        n = 2;
    }
    {
        s32 size;

        k = count;
        size = n * sizeof(POLY_GT4);
        if (gPacket + k * size <= gPacketEnd) {
            if (gProgramKind == 0 || gProgramKind == 2) {
                fieldDrawLitGT4(count, prims, ot);
            } else {
                fighterDrawLitGT4(count, prims, ot);
            }
        }
    }
}

/* Draw all parts of a character. */
void actorDrawParts(Actor *actor, u32 *ot) {
    PrimList *prims;
    s32 i, j, nlists;
    s32 n = *actor->model->meshes;

    actor->flags |= 0x100;
    for (i = 0; i < n; i++) {
        actor->colors[i].r = 0x80;
        actor->colors[i].g = 0x80;
        actor->colors[i].b = 0x80;
        actor->colors[i].cd = (actor->colors[i].cd & 0x10) | 4;
        gModelColor = actor->colors[i];
        actorMeshPrims(actor, i, &prims);
        nlists = *(s32 *)prims;
        prims = (PrimList *)((s32 *)prims + 1);
        for (j = 0; j < nlists; j++) {
            switch ((s16)prims->type) {
            case 0x24:
                actorDrawFT3(actor, prims->data, prims->count, ot);
                break;
            case 0x2C:
                actorDrawFT4(actor, prims->data, prims->count, ot);
                break;
            }
            prims++;
        }
    }
}

/* Move the vertices of a character with its bones. */
void actorSkin(void) {
    if (gProgramKind == 0 || gProgramKind == 2) {
        ((void (*)(void))actorSkinField)();
    } else {
        ((void (*)(void))actorSkinBattle)();
    }
}

/* Turn a normal; it stays between min and max, and is stored without the low bits. */
#define TURN_NORMAL(step, min, max, shift) \
    c = *normal; \
    s.vx = c.vx << 5; \
    s.vy = c.vy << 5; \
    s.vz = c.vz << 5; \
    gte_ldv0(&s); \
    gte_rtv0(); \
    gte_stsv(&s); \
    if (s.vx > max) s.vx = max; \
    if (s.vx < min) s.vx = min; \
    if (s.vy > max) s.vy = max; \
    if (s.vy < min) s.vy = min; \
    if (s.vz > max) s.vz = max; \
    if (s.vz < min) s.vz = min; \
    normal += step; \
    c.vx = s.vx >> shift; \
    c.vy = s.vy >> shift; \
    c.vz = s.vz >> shift; \
    *normals++ = c;

/* For each part of the model first the vertices that belong to one bone, then those between two. */
#define TURN_MODEL(min, max, shift) \
    SVECTOR pad;   /* FAKE: for the size of the stack, pad2 too */ \
    ByteVector c; \
    SVECTOR s, a, b, pad2[2]; \
    MATRIX m0, m1; \
    s32 *p = actor->model->meshes; \
    s32 n = *p++; \
    Bone *bones = actor->bones; \
    s32 *q; \
    SkinPart *part; \
    ByteVector *normal; \
    SVECTOR *vert; \
    MATRIX *m; \
    s32 cnt, k, j, first, second, partFirst, partSecond; \
    \
    for (n = n - 1; n != -1; n--) { \
        part = (SkinPart *)*p++; \
        normal = part->normals; \
        cnt = part->nruns; \
        vert = part->corners; \
        q = part->runs; \
        for (cnt--; cnt != -1; cnt--) { \
            k = *q++; \
            m = &bones[k >> 16].world; \
            k &= 0xFFFF; \
            SetRotMatrix(m); \
            SetTransMatrix(m); \
            do { \
                TURN_NORMAL(1, min, max, shift); \
                gte_ldv0(vert); \
                gte_rt(); \
                vert++; \
                gte_stsv(dst); \
                dst++; \
            } while (--k != 0); \
        } \
        cnt = *q++; \
        vert = (SVECTOR *)*q++; \
        for (cnt--; cnt != -1; cnt--) { \
            j = *q++; \
            first = *q++; \
            second = *q++; \
            partFirst = first >> 16; \
            first &= 0xFFFF; \
            partSecond = second >> 16; \
            second &= 0xFFFF; \
            m0 = bones[second].world; \
            m1 = bones[first].world; \
            do { \
                gte_SetRotMatrix(&m0); \
                gte_SetTransMatrix(&m0); \
                TURN_NORMAL(2, min, max, shift); \
                gte_ldv0(vert); \
                gte_rt(); \
                vert++; \
                gte_stsv(&a); \
                gte_SetRotMatrix(&m1); \
                gte_SetTransMatrix(&m1); \
                gte_ldv0(vert); \
                gte_rt(); \
                vert++; \
                gte_stsv(&b); \
                LoadAverageShort12(&a, &b, partSecond, partFirst, dst); \
                dst++; \
            } while (--j != 0); \
        } \
    }

/* In battle; the normals are as long as those in the file. */
void actorSkinBattle(Actor *actor, SVECTOR *dst, ByteVector *normals) {
    TURN_MODEL(-0xFFF, 0xFFF, 5);
}

/* In the field and the menu: they are eight times as long, but each part is at most what 1/8 was. */
void actorSkinField(Actor *actor, SVECTOR *dst, ByteVector *normals) {
    TURN_MODEL(-0x200, 0x1FF, 2);
}
