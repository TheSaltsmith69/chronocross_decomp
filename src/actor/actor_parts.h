#ifndef ACTOR_PARTS_H
#define ACTOR_PARTS_H

/* What several of the files next to this one use. */

/* RES_MODEL_DATA */
typedef struct {
    s32 count;                          /* below 0: the pointers are still offsets from here */
    u16 nverts, nfaces;
    SVECTOR *verts;
    void *faces;                        /* the first primitive of all */
    s32 *prims[1];                      /* of each model */
} ModelFile;
/* A model as modelCreate makes it. */
typedef struct {
    Model m;
    SVECTOR box[6];                     /* a box around it (five points) and before them its middle */
    void (*draw)();                     /* 0x58 */
} ModelObject;
void modelResetDraw(Model *);
/* A motion is the number of its key frames, 2 bits for each bone (1: it turns, 2: it moves) and a pointer to each frame. The first
 * frame has all bones, the others only those with bits. */
typedef struct { s16 vx, vy, vz; } KeyVec;
#define BITS_WORDS(nbones) (((nbones) * 2 + 31) >> 5)

typedef void (*PoseFunc)(Bone *, KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n);
extern PoseFunc gPoseBone;
void motionsToPointers(void *motions, s32 nbones);
s32 boneCountChildren(ActorFile *file, s32 bone);
void motionKeyBone(Bone *, KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n);
void motionBetweenBone(Bone *, KeyVec **keys, u32 *bits, s32 bone, s32 time, s32 length, s32 n);
void particleTasksEnd(Actor *);
void actorDrawNormal(Actor *actor, u32 *ot);
MATRIX *MulMatrix(MATRIX *m0, MATRIX *m1);
MATRIX *MulMatrix0(MATRIX *m0, MATRIX *m1, MATRIX *m2);
MATRIX *MulMatrix2(MATRIX *m0, MATRIX *m1);
#define gte_stsvir(r0) __asm__ volatile ("mfc2 $12, $9; mfc2 $13, $10; mfc2 $14, $11; sh $12, 0(%0); sh $13, 2(%0); sh $14, 4(%0)" : : "r"(r0) : "$12", "$13", "$14", "memory")
/* What Actor has from 0x100 on. Some functions only match with a pointer to it. */
typedef struct {
    void *scripts, *moreScripts;
    s16 *args;
    Actor *takenBy;       /* 0x10C */
    s16 late, depth;
    s16 *calls[4];
    u8 pad24[0x98];
    u8 eyes, unused1BD, unused1BE, drawn;
} ActorState;
#define stateOf(a) ((ActorState *)&(a)->scripts)
extern SVECTOR gLightDirection;              /* direction of the light */
extern SVECTOR gEyePlace;              /* place of the eye */
s32 VectorNormalSS(SVECTOR *v0, SVECTOR *v1);
void modelDrawLit(Model *model, u32 *ot);

void modelFileToPointers(void *file);
Model *modelCreate(void *file, s32 i, s32 top);
ModelObject *modelCreateAt(ModelFile *file, s32 i, ModelObject *object, ModelObject *end);
void modelFree(Model *model);
void modelSetDraw(Model *model, void *draw);
void modelMakeVertNormals(Model *model, s32 top);
SVECTOR *modelMakeVertNormalsAt(Model *model, SVECTOR *mem, SVECTOR *end);
void Kz_modelGetNormalPolygon(Model *model, s32 top);
SVECTOR *Kz_modelSetNormalPolygon(Model *model, SVECTOR *mem, SVECTOR *end);
void offsetsToPointers(s32 *table);
void loadWhiteCluts(s32 x, s32 y);
void actorBlink(Actor *actor);
void updateBlinks(void);

#endif
