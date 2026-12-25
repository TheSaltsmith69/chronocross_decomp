#include "battle.h"
#include "game.h"
#include "actor/actor_parts.h"

/* Drawing models. */

/* Draw a model. */
void modelDraw(Model *model, u32 *ot) {
    ((ModelObject *)model)->draw(model, ot);
}

void modelDrawNormalF3(Model *, PrimList *, u32 *ot);
void modelDrawNormalG3(Model *, PrimList *, u32 *ot);
void modelDrawNormalF4(Model *, PrimList *, u32 *ot);
void modelDrawNormalG4(Model *, PrimList *, u32 *ot);
void modelDrawNormalFT3(Model *, PrimList *, u32 *ot);
void modelDrawNormalGT3(Model *, PrimList *, u32 *ot);
void modelDrawNormalFT4(Model *, PrimList *, u32 *ot);
void modelDrawNormalGT4(Model *, PrimList *, u32 *ot);
/* Those without a texture need a DR_TPAGE as well. */
void modelDrawNormal(Model *model, u32 *ot) {
    PrimList *prims;
    s32 n;
    s32 k;

    if (model->flags & MODEL_HIDDEN) {
        return;
    }
    prims = (PrimList *)model->prims;
    n = *(s32 *)prims;
    prims = (PrimList *)((s32 *)prims + 1);
    while (--n != -1) {
        k = (s32)*(u32 *)prims >> 16;
        switch (*(u32 *)prims & 0x3C) {
        case 0x20:
            if (gPacket + k * (sizeof(POLY_F3) + sizeof(DR_TPAGE)) < gPacketEnd) {
                modelDrawNormalF3(model, prims, ot);
            }
            break;
        case 0x30:
            if (gPacket + k * (sizeof(POLY_G3) + sizeof(DR_TPAGE)) < gPacketEnd) {
                modelDrawNormalG3(model, prims, ot);
            }
            break;
        case 0x28:
            if (gPacket + k * (sizeof(POLY_F4) + sizeof(DR_TPAGE)) < gPacketEnd) {
                modelDrawNormalF4(model, prims, ot);
            }
            break;
        case 0x38:
            if (gPacket + k * (sizeof(POLY_G4) + sizeof(DR_TPAGE)) < gPacketEnd) {
                modelDrawNormalG4(model, prims, ot);
            }
            break;
        case 0x24:
            modelDrawNormalFT3(model, prims, ot);
            break;
        case 0x34:
            modelDrawNormalGT3(model, prims, ot);
            break;
        case 0x2c:
            modelDrawNormalFT4(model, prims, ot);
            break;
        case 0x3c:
            modelDrawNormalGT4(model, prims, ot);
            break;
        }
        prims++;
    }
}

INCLUDE_ASM("asm/nonmatchings/actor/model_draw", modelDrawNormalF3);

INCLUDE_ASM("asm/nonmatchings/actor/model_draw", modelDrawNormalFT3);

INCLUDE_ASM("asm/nonmatchings/actor/model_draw", modelDrawNormalG3);

INCLUDE_ASM("asm/nonmatchings/actor/model_draw", modelDrawNormalGT3);

INCLUDE_ASM("asm/nonmatchings/actor/model_draw", modelDrawNormalF4);

INCLUDE_ASM("asm/nonmatchings/actor/model_draw", modelDrawNormalFT4);

INCLUDE_ASM("asm/nonmatchings/actor/model_draw", modelDrawNormalG4);

INCLUDE_ASM("asm/nonmatchings/actor/model_draw", modelDrawNormalGT4);

void modelDrawFogF3(Model *, PrimList *, u32 *ot);
void modelDrawFogF4(Model *, PrimList *, u32 *ot);
void modelDrawFogG3(Model *, PrimList *, u32 *ot);
void modelDrawFogG4(Model *, PrimList *, u32 *ot);
void modelDrawFogFT3(Model *, PrimList *, u32 *ot);
void modelDrawFogGT3(Model *, PrimList *, u32 *ot);
void modelDrawFogFT4(Model *, PrimList *, u32 *ot);
void modelDrawFogGT4(Model *, PrimList *, u32 *ot);
/* The same with fog, for modelSetDraw. */
void modelDrawFog(Model *model, u32 *ot) {
    PrimList *prims;
    s32 n;
    s32 k;

    if (model->flags & MODEL_HIDDEN) {
        return;
    }
    prims = (PrimList *)model->prims;
    n = *(s32 *)prims;
    prims = (PrimList *)((s32 *)prims + 1);
    while (--n != -1) {
        k = (s32)*(u32 *)prims >> 16;
        switch (*(u32 *)prims & 0x3C) {
        case 0x20:
            if (gPacket + k * (sizeof(POLY_F3) + sizeof(DR_TPAGE)) < gPacketEnd) {
                modelDrawFogF3(model, prims, ot);
            }
            break;
        case 0x28:
            if (gPacket + k * (sizeof(POLY_F4) + sizeof(DR_TPAGE)) < gPacketEnd) {
                modelDrawFogF4(model, prims, ot);
            }
            break;
        case 0x30:
            if (gPacket + k * (sizeof(POLY_G3) + sizeof(DR_TPAGE)) < gPacketEnd) {
                modelDrawFogG3(model, prims, ot);
            }
            break;
        case 0x38:
            if (gPacket + k * (sizeof(POLY_G4) + sizeof(DR_TPAGE)) < gPacketEnd) {
                modelDrawFogG4(model, prims, ot);
            }
            break;
        case 0x24:
            modelDrawFogFT3(model, prims, ot);
            break;
        case 0x34:
            modelDrawFogGT3(model, prims, ot);
            break;
        case 0x2c:
            modelDrawFogFT4(model, prims, ot);
            break;
        case 0x3c:
            modelDrawFogGT4(model, prims, ot);
            break;
        }
        prims++;
    }
}

INCLUDE_ASM("asm/nonmatchings/actor/model_draw", modelDrawFogF3);

INCLUDE_ASM("asm/nonmatchings/actor/model_draw", modelDrawFogFT3);

INCLUDE_ASM("asm/nonmatchings/actor/model_draw", modelDrawFogG3);

INCLUDE_ASM("asm/nonmatchings/actor/model_draw", modelDrawFogGT3);

INCLUDE_ASM("asm/nonmatchings/actor/model_draw", modelDrawFogF4);

INCLUDE_ASM("asm/nonmatchings/actor/model_draw", modelDrawFogFT4);

INCLUDE_ASM("asm/nonmatchings/actor/model_draw", modelDrawFogG4);

INCLUDE_ASM("asm/nonmatchings/actor/model_draw", modelDrawFogGT4);

/* A part with one texture. The corners are sorted by the bones they move with. */
typedef struct {
    u8 *prims, *verts;
    void *normals;        /* 0x08 */
    s32 nsingles;
    SVECTOR *corners;
    struct { u16 count, bone; } singles[1];     /* those with one bone; then come those with two, see meshesToPointers */
} ActorMesh;
