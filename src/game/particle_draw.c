#include "battle.h"
#include "game.h"
#include "battle_effect.h"
#include "game/particle_parts.h"

/* Drawing particles. */

typedef struct {
    P_TAG tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
} LINE_G2;
extern SVECTOR *gSquareCorners[];         /* corners of a square */
void SetLineG2(void *p);              /* start a LINE_G2 */
s32 RotTransPers3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *p, s32 *flag);

/* Queue a copy inside the video memory. */
static inline void moveImage(DR_MOVE *move, RECT *r, s16 x, s16 y) {
    SetDrawMove(move, r, x, y);
    AddPrim(gOt, move);
}
#define nextMove(p) \
    p = (DR_MOVE *)gPacket; \
    gPacket += sizeof(DR_MOVE);
#define tpageFor(o) gBlendTPages[((o)->flags & 7) - 1]
#define addFlat(o, p) \
    z += (o)->depth; \
    if (z > 0xFFF) { \
        z = 0xFFF; \
    } \
    if (z < 0) { \
        z = 0; \
    } \
    if (flag(o, PF_FIXED_DEPTH)) { \
        AddPrim(gOt + (o)->depth, p); \
        if ((o)->flags & 7) { \
            packetAddCopy(gOt + (o)->depth, tpageFor(o)); \
        } \
    } else { \
        AddPrim(gOt + z, p); \
        if ((o)->flags & 7) { \
            packetAddCopy(gOt + z, tpageFor(o)); \
        } \
    }

/* Draw something that has no data: its name says what it is. */
void particleDrawByName(Particle *particle) {
    SVECTOR sun;
    SVECTOR zero;
    union { RECT r; SVECTOR v; } u;
    RECT rest;
    s32 flg, depthPart, fogPart, flg2;
    union { POLY_F4 f; LINE_G2 l; } *p;
    DR_MOVE *move, *mv2;
    s32 z, depth, out;
    s32 x, y, w;
    RECT *r;

    out = particleSetGte(particle);
    switch (particle->res->name) {
    case 0x6F726373: /* "scro": scroll a 64x128 texture up by one line, wrapping around */
        r = &u.r;
        u.r.x = 0;
        u.r.y = 0xEE;
        u.r.h = 1;
        u.r.w = 0x40;
        nextMove(move)
        moveImage(move, r, 0x140, 0x1FF);
        rest.x = 0x140;
        rest.y = 0x180;
        rest.h = 0x80;
        rest.w = 0x40;
        rest.h--;
        rest.y++;
        nextMove(mv2)
        moveImage(mv2, &rest, 0x140, 0x180);
        u.r.x = 0x140;
        u.r.y = 0x180;
        u.r.h = 1;
        u.r.w = 0x40;
        nextMove(move)
        moveImage(move, r, 0, 0xEE);
        break;
    case 0x306E7573: /* "sun0": keep the position of the sun */
        x = high(particle->x);
        sun.vx = x;
        y = high(particle->y);
        sun.vy = y;
        w = high(particle->z);
        gShadowLight.vx = x;
        gShadowLight.vy = y;
        sun.vz = w;
        gShadowLight.vz = w;
        break;
    case 0x74616C66: /* "flat": a square of one color */
        if ((u8)out == 0) {
            p = (void *)gPacket;
            gPacket += sizeof(POLY_F4);
            SetPolyF4(p);
            if (particle->flags & 7) {
                SetSemiTrans(p, 1);
            }
            p->f.r0 = particle->color.r;
            p->f.g0 = particle->color.g;
            p->f.b0 = particle->color.b;
            z = RotTransPers4(gSquareCorners[0], gSquareCorners[1], gSquareCorners[2], gSquareCorners[3], (s32 *)&p->f.x0, (s32 *)&p->f.x1, (s32 *)&p->f.x3, (s32 *)&p->f.x2, &depth, &flg) >> gOtShift;
            if (!(flg & 0x4000)) {
                if (flag(particle, PF_FOG) && gFogOn) {
                    DpqColor((CVECTOR *)&p->f.r0, depth, (CVECTOR *)&p->f.r0);
                }
                addFlat(particle, p)
            }
        }
        break;
    case 0x656E696C: /* "line": from here to where it was, getting darker */
        if ((u8)out == 0) {
            p = (void *)gPacket;
            gPacket += sizeof(LINE_G2);
            SetLineG2(p);
            if (particle->flags & 7) {
                SetSemiTrans(p, 1);
            }
            p->l.r0 = particle->color.r;
            p->l.g0 = particle->color.g;
            p->l.b0 = particle->color.b;
            p->l.r1 = 0;
            p->l.g1 = 0;
            p->l.b1 = 0;
            zero.vx = 0;
            zero.vy = 0;
            zero.vz = 0;
            u.v.vx = -particle->vx >> (12 - gGteShift);
            u.v.vy = -particle->vy >> (12 - gGteShift);
            u.v.vz = -particle->vz >> (12 - gGteShift);
            z = RotTransPers3(&zero, &u.v, &zero, (s32 *)&p->l.x0, (s32 *)&p->l.x1, &depthPart, &fogPart, &flg2) >> gOtShift;
            if (!(flg2 & 0x4000)) {
                if (flag(particle, PF_FOG) && gFogOn) {
                    DpqColor((CVECTOR *)&p->l.r0, fogPart, (CVECTOR *)&p->l.r0);
                }
                addFlat(particle, p)
            }
        }
    }
}

extern MATRIX *gReflectMatrix;            /* for DRAW_REFLECT */
void actorCountMotions(Actor *, s32 *n);      /* how many motions it has */
void modelDrawFog();                  /* add a model to the ordering table, with fog */
void modelClearFlags(Model *, s32);
void modelSetDraw(Model *, void *draw);
void modelResetDraw(Model *);         /* the usual one */
MATRIX *MulMatrix(MATRIX *m0, MATRIX *m1);
s32 pictureDraw(u32 *ot, void *file, s32 n, s32 blend, u32 color, s32 depth, u8 fixed, u8 fog);

#define forward(o) (((o)->p.flags >> PF_FORWARD) & 3)

/* A character as a particle (resource type 0x14). */
void particleDrawActor(ParticleEx *arg) {
    ParticleEx *large = arg; /* FAKE: the copy only steers register allocation */
    s32 unused[8];
    VECTOR v, squares;
    SVECTOR rot;
    MATRIX matrix;
    s32 count[2];
    s32 flat;
    Actor *actor = resourceData(large->p.res);

    if (flag(&large->p, PF_DRAW)) {
        *(s32 *)&actor->color = *(s32 *)&large->p.color;
        actor->pos.vx = large->p.x >> 4;
        actor->pos.vy = large->p.y >> 4;
        actor->pos.vz = large->p.z >> 4;
        actor->rot.vx = large->p.rotX;
        actor->rot.vy = large->p.rotY;
        actor->rot.vz = large->p.rotZ;
        actor->scale.vx = large->p.scaleX;
        actor->scale.vy = large->p.scaleY;
        actor->scale.vz = large->p.scaleZ;
        if (large->draw.b.move) {
            actorCountMotions(actor, count);
            if (large->p.number < count[0]) {
                if (forward(large)) {
                    v.vx = large->p.vx >> 8;
                    v.vy = large->p.vy >> 8;
                    v.vz = large->p.vz >> 8;
                    Square0(&v, &squares);
                    flat = SquareRoot0(squares.vx + squares.vz);
                    rot.vx = 0;
                    rot.vy = -ratan2(v.vz, v.vx);
                    if (forward(large) & 2) {
                        rot.vz = 0;
                    } else {
                        rot.vz = ratan2(v.vy, flat);
                    }
                    RotMatrix(&rot, &matrix);
                    gParentMatrix = &matrix;
                }
                actorSetMotionSpeed(actor, gFrames * large->motionSpeed);
                actorUpdateMotion(actor);
                actorBoneMatrices(actor);
                actorWorldMatrices(actor);
                gParentMatrix = 0;
            }
            actorDraw(actor, gOt);
            if (actor->held[0].file != NULL || actor->held[1].file != NULL) {
                actorDrawWeapons(actor, gOt);
            }
        }
    }
}

#define setPlace16(v, o) \
    v.vx = (o)->x >> 16; \
    v.vy = (o)->y >> 16; \
    v.vz = (o)->z >> 16;
#define apply16(m, v) \
    ApplyMatrixSV(m, &v, &v); \
    v.vx += (m)->t[0]; \
    v.vy += (m)->t[1]; \
    v.vz += (m)->t[2];

void lensFlareDraw(void *images, SVECTOR *pos, u32 *ot, u32 color);

/* A lens flare (0x15). */
void particleDrawLensFlare(Particle *particle) {
    SVECTOR v;
    MATRIX placeMatrix;
    MATRIX *matrix;
    u8 *k;
    ParticleGen *gen;
    u32 *color = (u32 *)&particle->color;

    if (flag(particle, PF_ATTACHED)) {
        gen = particle->gen;
        k = particleFindCommand(gen->script, PTC_REF_MATRIX);
        if (k != 0) {
            matrix = (MATRIX *)(((u16 *)k)[2] | (((u16 *)k)[3] << 16));
            setPlace16(v, particle)
            apply16(matrix, v)
        } else {
            k = particleFindCommand(gen->script, PTC_HARITUKE);
            if (k != 0) {
                charPlaceBetween(&placeMatrix, k[2], k[3], k[4], k[5], 0);
                matrix = &placeMatrix;
                setPlace16(v, particle)
                apply16(matrix, v)
            }
        }
    } else {
        setPlace16(v, particle)
    }
    lensFlareDraw(resourceData(particle->res), &v, gOt, *color);
}

void lightSet(s32 light, VECTOR *pos, CVECTOR *color, s32, s32);
void func_8033D084(SVECTOR *);        /* tool for tests: show where the light is */

/* A light (0x11): scaleX is how bright it is, rotX how much less with the distance. */
void particleDrawLight(Particle *particle) {
    SVECTOR unused;
    VECTOR v;
    MATRIX unused2;
    union { MATRIX m; SVECTOR v; } u;
    CVECTOR *color = &particle->color;
    AttachCommand *k;

    if (flag(particle, PF_ATTACHED) && (k = particleFindCommand(particle->gen->script, PTC_HARITUKE)) != 0) {
        charPlaceBetween(&u.m, k->who, k->part, k->who2, k->part2, 0);
        setPlace(v, particle)
        apply(&u.m, v)
    } else {
        setPlace(v, particle)
    }
    lightSet(particle->number, &v, color, particle->scaleX, particle->rotX);
    if (gDevMachine != 0 && D_803DEFCC == particle->gen) {
        u.v.vx = v.vx;
        u.v.vy = v.vy;
        u.v.vz = v.vz;
        func_8033D084(&u.v);
    }
}

/* Light for a model that is drawn by modelDrawFlags. */
#define setLight(m) \
    PushMatrix(); \
    MulMatrix0(&gParticleLight, gReflectMatrix, m); \
    SetLightMatrix(m); \
    SetColorMatrix(&gParticleLightColor); \
    backColorSet(0x20, 0x20, 0x20); \
    PopMatrix();
#define drawModel(e, flags, model, with, t, blend) \
    how = flags; \
    modelDrawFlags(how, model, with, t, gOt, (s16)((e)->scrollX >> 8), (s16)((e)->scrollY >> 8), (s32)&(e)->window, blend, *(s32 *)&large->p.color);

/* A model (0xE). */
void particleDrawModel(Particle *arg) {
    ParticleEx *large;
    MATRIX camera;
    SVECTOR rot;
    MATRIX turn;
    MATRIX light;
    s32 flags[2];
    s32 w, how;
    u8 out;
    Model *model, *with;
    s32 t;
    u16 old;

    out = particleSetGte(arg);
    large = (ParticleEx *)arg;
    model = resourceData(large->p.res);
    model->depth = large->p.depth;
    *(s32 *)&model->color = *(s32 *)&large->p.color;
    if (flag(&large->p, PF_FIXED_DEPTH)) {
        old = gDepthShift;
        gDepthShift = 0xE;
    }
    if (flag(&large->p, PF_DRAW)) {
        ParticleEx *current;

        with = 0;
        current = large;
        if (large->draw.w & 0x70000) {
            camera = *gCameraMatrix;
            if (current->draw.b.facing) {
                rot.vx = 0;
                rot.vy = ratan2(camera.m[2][0], camera.m[2][2]) & 0xFFF;
                rot.vz = 0;
                RotMatrix(&rot, &turn);
                MulMatrix(&camera, &turn);
            }
            if (current->draw.b.upright) {
                camera.m[1][0] = 0;
                camera.m[1][1] = 0x1000;
                camera.m[1][2] = 0;
                camera.m[0][1] = 0;
                camera.m[2][1] = 0;
            }
            SetMulMatrix(&camera, &large->p.m);
        }
        w = current->draw.w;
        flags[0] = w & 0x1FF;
        if (w & DRAW_MIX) {
            with = resourceData(current->mixWith);
            if (current->mixWith == 0) {
                flags[0] ^= DRAW_MIX;
            }
            current->mixTime += current->mixSpeed * (u16)gFrames;
            t = curveTime((s16)current->mixTime, current->draw.b.curve);
        }
        if (out != 0) {
            return;    /* bug: with PF_FIXED_DEPTH gDepthShift stays 0xE */
        }
        gReflectMatrix = &large->p.m;
        if (flags[0] & DRAW_LIGHT) {
            setLight(&light)
        }
        if (flag(&large->p, PF_FOG) && gFogOn != 0) {
            flags[0] |= DRAW_FOG;
        }
        drawModel(current, flags[0], model, with, t, large->p.flags & 7)
    } else {
        if (out != 0) {
            return;
        }
        if (large->p.flags & 7) {
            modelSetFlags(model, 2);
            modelSetBlend(model, (large->p.flags & 7) - 1);
        } else {
            modelClearFlags(model, 2);
        }
        if (flag(&large->p, PF_FOG) && gFogOn != 0) {
            modelSetDraw(resourceData(large->p.res), modelDrawFog);
        } else {
            modelResetDraw(resourceData(large->p.res));
        }
        modelDraw(model, gOt);
    }
    if (flag(&large->p, PF_FIXED_DEPTH)) {
        gDepthShift = (s16)old;
    }
}

#define useFog(o) (flag(o, PF_FOG) && gFogOn)

/* Pictures (3), one after the other. */
void particleDrawPictures(Particle *particle) {
    u8 out = particleSetGte(particle);
    s32 n;

    if (particle->pictureTime != 0) {
        for (n = gFrames; n != 0; n--) {
            if (--particle->pictureLeft == 0) {
                particle->pictureLeft = particle->pictureTime;
                particle->number++;
            }
        }
    }
    if (!out) {
        if (!(u8)pictureDraw(gOt, resourceData(particle->res), particle->number, particle->flags & 7, *(u32 *)&particle->color, particle->depth, flag(particle, PF_FIXED_DEPTH), useFog(particle))) {
            particle->number = 1;
            pictureDraw(gOt, resourceData(particle->res), particle->number, particle->flags & 7, *(u32 *)&particle->color, particle->depth, flag(particle, PF_FIXED_DEPTH), useFog(particle));
        }
    }
}

/* The same as particleDrawModel for blend modes 5 and 6: drawn twice, once it adds, once it subtracts. */
void particleDrawModelTwice(ParticleEx *arg) {
    ParticleEx *large;
    MATRIX light;
    s32 flags[2];
    s32 w, how;
    u8 out;
    Model *model, *with;
    s32 t;

    out = particleSetGte(&arg->p);
    large = arg;
    model = resourceData(large->p.res);
    model->depth = large->p.depth;
    *(s32 *)&model->color = *(s32 *)&large->p.color;
    if (flag(&large->p, PF_DRAW)) {
        ParticleEx *current;

        with = 0;
        w = large->draw.w;
        current = large;
        flags[0] = w & 0x1FF;
        if (w & DRAW_MIX) {
            with = resourceData(large->mixWith);
            if (with == 0) {
                flags[0] ^= DRAW_MIX;
            }
            large->mixTime += large->mixSpeed * (u16)gFrames;
            t = curveTime((s16)large->mixTime, large->draw.b.curve);
        }
        if (out != 0) {
            return;
        }
        gReflectMatrix = &large->p.m;
        if (flags[0] & DRAW_LIGHT) {
            setLight(&light)
        }
        if (flag(&large->p, PF_FOG) && gFogOn != 0) {
            flags[0] |= DRAW_FOG;
        }
        if ((large->p.flags & 7) == 5) {
            drawModel(current, flags[0], model, with, t, 2)
            drawModel(current, flags[0], model, with, t, 3)
        } else {
            drawModel(current, flags[0], model, with, t, 3)
            drawModel(current, flags[0], model, with, t, 2)
        }
        current->scrollX += current->scrollSpeedX * gFrames;
        current->scrollY += current->scrollSpeedY * gFrames;
    } else {
        if (out != 0) {
            return;
        }
        if (flag(&large->p, PF_FOG) && gFogOn != 0) {
            modelSetDraw(resourceData(large->p.res), modelDrawFog);
        } else {
            modelResetDraw(resourceData(large->p.res));
        }
        modelSetFlags(model, 2);
        if ((large->p.flags & 7) == 5) {
            modelSetBlend(model, 1);
            modelDraw(model, gOt);
            modelSetBlend(model, 2);
            modelDraw(model, gOt);
        } else {
            modelSetBlend(model, 2);
            modelDraw(model, gOt);
            modelSetBlend(model, 1);
            modelDraw(model, gOt);
        }
    }
}

/* The same for pictures; they stand still. */
void particleDrawPicturesTwice(Particle *particle) {
#define drawPicture(blend, fog) pictureDraw(gOt, resourceData(particle->res), particle->number, blend, *(u32 *)&particle->color, particle->depth, flag(particle, PF_FIXED_DEPTH), fog)
    if ((u8)particleSetGte(particle) == 0) {
        if ((particle->flags & 7) == 5) {
            if ((u8)drawPicture(2, useFog(particle)) == 0) {
                particle->number = 1;
                drawPicture(2, flag(particle, PF_FOG));
            }
            drawPicture(3, flag(particle, PF_FOG));
        } else {
            if ((u8)drawPicture(3, useFog(particle)) == 0) {
                particle->number = 1;
                drawPicture(3, flag(particle, PF_FOG));
            }
            drawPicture(2, flag(particle, PF_FOG));
        }
    }
}

#define gteLdv3(r0, r1, r2) { ASM_REG(12, r0); ASM_REG(13, r1); ASM_REG(14, r2); ASM("lwc2 $0, 0($12); lwc2 $1, 4($12); lwc2 $2, 0($13); lwc2 $3, 4($13); lwc2 $4, 0($14); lwc2 $5, 4($14)"); }
#define gteStsxy3(r0, r1, r2) { ASM_REG(12, r0); ASM_REG(13, r1); ASM_REG(14, r2); ASM_M("swc2 $12, 0($12); swc2 $13, 0($13); swc2 $14, 0($14)"); }
#define gteLdv0(r0) { ASM_REG(12, r0); ASM("lwc2 $0, 0($12); lwc2 $1, 4($12)"); }
#define gteStsxy(r0) { ASM_REG(12, r0); ASM_M("swc2 $14, 0($12)"); }
#define gteStflg(r0) { ASM_REG(12, r0); ASM_M("cfc2 $13, $31; nop; sw $13, 0($12)"); }
#define gteStszotz(r0) { ASM_REG(12, r0); ASM_M("mfc2 $13, $19; nop; sra $13, $13, 2; sw $13, 0($12)"); }
#define gteStdp(r0) { ASM_REG(12, r0); ASM_M("swc2 $8, 0($12)"); }
#define gteLdrgb(r0) { ASM_REG(12, r0); ASM("lwc2 $6, 0($12)"); }
#define gteDpcs() __asm__ volatile ("nop; nop; dpcs")
#define gteStrgb(r0) { ASM_REG(12, r0); ASM_M("swc2 $22, 0($12)"); }

extern SVECTOR gPictureCorners[4];

/* Draw picture n, from 1 on. 0: there is none with that number. */
s32 pictureDraw(u32 *ot, void *file, s32 n, s32 blend, u32 color, s32 depth, u8 fixed, u8 fog) {
    ShapeFile *shapes = file;
    s32 flg, otz, depthPart;
    s32 abr = (blend - 1) & 3;
    Shape *shape;
    ShapePart *part;
    s32 i, count;
    POLY_FT4 *poly;
    SVECTOR *corner0, *corner1, *corner2, *corner3;
    u32 uv;

    if (shapes->count < n) {
        return 0;
    }
    if (--n == -1) {
        return 1;
    }
    shape = (Shape *)(shapes->offsets[n] + (u32)shapes);
    count = shape->count;
    part = shape->parts;
    for (i = 0; i != count; i++, part++) {
        poly = (POLY_FT4 *)gPacket;
        gPacket = (u8 *)(poly + 1);
        if (gPacket > gPacketEnd) {
            gPacket = (u8 *)poly;
            return;
        }
        gPictureCorners[0].vx = part->x << gGteShift;
        gPictureCorners[0].vy = part->y << gGteShift;
        gPictureCorners[1].vx = (part->x + part->w) << gGteShift;
        gPictureCorners[1].vy = part->y << gGteShift;
        gPictureCorners[2].vx = part->x << gGteShift;
        gPictureCorners[2].vy = (part->y + part->h) << gGteShift;
        gPictureCorners[3].vx = (part->x + part->w) << gGteShift;
        gPictureCorners[3].vy = (part->y + part->h) << gGteShift;
        switch ((part->tpage >> 9) & 3) {
        case 0:
            corner0 = &gPictureCorners[0];
            corner1 = &gPictureCorners[1];
            corner2 = &gPictureCorners[2];
            corner3 = &gPictureCorners[3];
            break;
        case 1:
            corner0 = &gPictureCorners[1];
            corner1 = &gPictureCorners[0];
            corner2 = &gPictureCorners[3];
            corner3 = &gPictureCorners[2];
            break;
        case 2:
            corner0 = &gPictureCorners[2];
            corner1 = &gPictureCorners[3];
            corner2 = &gPictureCorners[0];
            corner3 = &gPictureCorners[1];
            break;
        case 3:
            corner0 = &gPictureCorners[3];
            corner1 = &gPictureCorners[2];
            corner2 = &gPictureCorners[1];
            corner3 = &gPictureCorners[0];
            break;
        }
        gteLdv3(corner0, corner1, corner2);
        __asm__ volatile ("nop; nop");
        __asm__ volatile ("rtpt");
        gteStsxy3(&poly->x0, &poly->x1, &poly->x2);
        gteLdv0(corner3);
        __asm__ volatile ("nop; nop");
        __asm__ volatile ("rtps");
        gteStsxy(&poly->x3);
        gteStflg(&flg);
        if (i == 0) {
            if (fixed) {
                otz = depth;
            } else {
                gteStszotz(&otz);
                otz = (otz >> gOtShift) + depth;
                if (otz >= 0x1000) {
                    otz = 0xFFF;
                }
                if (otz < 0) {
                    otz = 0;
                }
            }
        }
        if (flg < 0) {
            gPacket -= sizeof(POLY_FT4);
            break;
        }
        ((OT_TAG *)poly)->addr = ((OT_TAG *)&ot[otz])->addr;
        ot[otz] = (ot[otz] & 0xFF000000) | ((u32)poly & 0xFFFFFF);
        *(s32 *)&poly->r0 = color;
        *(s32 *)&poly->u0 = *(s32 *)&part->u;
        uv = *(u16 *)&part->u;
        uv += ((*(u32 *)&part->w & 0xFFFF00FF) | (abr << 21));
        *(s32 *)&poly->u1 = uv - 1;
        poly->u2 = part->u;
        poly->v2 = part->v + part->h - 1;
        poly->u3 = part->u + part->w - 1;
        poly->v3 = part->v + part->h - 1;
        poly->tag.len = 9;
        poly->code = 0x2C;
        if (blend) {
            poly->code = 0x2E;
        }
        if (fog) {
            gteStdp(&depthPart);
            gteLdrgb(&poly->r0);
            gteLddp(depthPart);
            gteDpcs();
            gteStrgb(&poly->r0);
        }
    }
    return 1;
}
