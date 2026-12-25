#ifndef PARTICLE_PARTS_H
#define PARTICLE_PARTS_H

/* What several of the files next to this one use. */

extern s16 gFontTim[];              /* the font, a TIM */
extern MATRIX gNoRotation;             /* no rotation */

#define high(v) (((s16 *)&(v))[1])    /* v >> 16 */

Actor *charPlaceBetween(MATRIX *matrix, s32 who, s32 part, s32 who2, s32 part2, s32);

/* Starts every command of a particle script. */
typedef struct {
    u32 code : 9;     /* PTC_*, 0: the end */
    u32 size : 6;
    u32 jump : 1;     /* after it comes the address where the script goes on */
    u32 pad : 16;
} CommandHead;

/* Two functions here need much stack. With the stack in the scratchpad they go on with the big one:
 * they keep their arguments in memory, change the stack and call themselves. */
#define pushStack(top) __asm__ volatile ("addu $8, %0, $0\n\tsw $29, 0($8)\n\taddiu $8, $8, -4\n\taddu $29, $8, $0" : : "r"(top) : "$8", "memory")
#define popStack() __asm__ volatile ("addiu $29, $29, 4\n\tlw $29, 0($29)" : : : "memory")
extern char gInputBitText[];             /* "Fatal error in InputBit!" */
extern char gTaskMemoryName[];             /* "ym effect work" */

void taskDrawNothing(void);
extern Task *gTaskLastBeforeFree;              /* the last one with free memory before it, 0: not known */
extern Task *gTaskMemoryEnd;              /* the end of the task memory */
extern s32 gTaskCount;                /* how many tasks there are */
#define taskAt(n) ((Task *)((n) * 4 + (u32)gTaskMemory))
#define TASK_HEAD 0xC

/* PTC_HARITUKE ("stick it on"): the script starts at a character, see charPlaceBetween. */
typedef struct {
    u16 head;
    u8 who, part, who2, part2;
    s16 how;          /* 2: PTC_SCALE_* are for size 0x1000, 4: everything is */
} AttachCommand;
void particleFirstFrame(void *);

/* A sine wave over the time of the generator. */
typedef struct {
    s16 size, speed, phase, pad;
} Wave;
/* A command of a particle script. */
typedef struct {
    s16 head;         /* CommandHead */
    s16 v[9];         /* or up to three Wave */
} ParticleCommand;

/* A larger particle, for flags 2 and 0x200 of the generator; without the latter it ends before pathMatrix. */
typedef struct {
    Particle p;
    union {
        u32 w;        /* 0x94, DRAW_* for modelDrawFlags */
        s16 h[2];
        struct {
            u32 scroll : 1, mix : 1, r2 : 11;
            u32 curve : 3;       /* for mixTime, see curveTime */
            u32 upright : 1;     /* the camera only turns it around the vertical axis */
            u32 facing : 1;      /* that axis, too, does not turn: it always shows its front */
            u32 r18 : 1;
            u32 grow : 1;        /* growMore is used */
            u32 turn : 1;        /* turnMore is used */
            u32 move : 1;        /* draw the character that goes with it */
            u32 r22 : 10;
        } b;
    } draw;
    Resource *mixWith;            /* 0x98, PTC_LMIME: the other model */
    u16 mixTime, mixSpeed;
    RECT window;                  /* 0xA0, PTC_LUV_SCROLL */
    s32 scrollX, scrollY;         /* << 8 */
    s32 scrollSpeedX, scrollSpeedY;
    u16 growPart[3];              /* 0xB8, PTC_SCALE_GRA: more bits for scaleStepX, Y, Z */
    s16 growMore[3];              /* what is added to them */
    u16 turnPart[3];              /* 0xC4, PTC_ROT_GRA: the same for turnX, Y, Z */
    s16 turnMore[3];
    PathData *path;               /* 0xD0, PTC_PPATHLINE */
    s16 motionSpeed;              /* 0xD4 */
    s16 padD6;
    MATRIX pathMatrix;            /* 0xD8 */
    s16 pathCurve, pathLife;
} ParticleEx;

/* GTE code in the form of the library's own header: the address goes to $12 first. */
#define ASM(code) __asm__ volatile (code : : : "$12", "$13", "$14", "$15")
#define ASM_M(code) __asm__ volatile (code : : : "$12", "$13", "$14", "$15", "memory")
#define ASM_REG(reg, r) __asm__ volatile ("addu $" #reg ", %0, $0" : : "r"(r) : "$12", "$13", "$14", "$15")
#define gteLddp(r0) { ASM_REG(12, r0); ASM("mtc2 $12, $8"); }
void genUnlink(ParticleGen *);
s32 waveValue(Wave *, ParticleGen *);
void particleDrawModelTwice(ParticleEx *);
void particleDrawPicturesTwice(Particle *);

extern s32 gTasksPutAway;                /* > 0: another task memory is in use, see tasksPutAway */
extern s32 gParticleFrames;                /* frames since the task memory was cleared */
extern ParticleGen *gParticleGens;       /* all generators that are on */
extern DR_TPAGE *gBlendTPages[];        /* one for each way to blend */
extern ParticleGen *D_803DEFCC;       /* tool for tests: the generator that is in its editor */
void packetAddCopy(void *ot, DR_TPAGE *);     /* add a copy of the packet */

#define maxDelay(g) ((s32)(((g)->flags >> 3) & 0x3F))
void particleUpdateFromScript(ParticleGen *, Particle *);
void MulMatrix0(MATRIX *m0, MATRIX *m1, MATRIX *m2);
void SetMulMatrix(MATRIX *m0, MATRIX *m1);

#define setPlace(v, o) \
    v.vx = high((o)->x); \
    v.vy = high((o)->y); \
    v.vz = high((o)->z);
#define apply(m, v) \
    ApplyMatrixLV(m, &v, &v); \
    v.vx += (m)->t[0]; \
    v.vy += (m)->t[1]; \
    v.vz += (m)->t[2];

void cameraScriptEndAll(void);
void particleSoundPlace(Particle *particle, s32 *pan, s32 *volume);

/* Cover the screen with a color. */
static inline void coverScreen(u32 *ot, CVECTOR *c, s32 blend) {
    POLY_F4 *p = (POLY_F4 *)gPacket;

    gPacket = (u8 *)(p + 1);
    SetPolyF4(p);
    if (blend != 0) {
        SetSemiTrans(p, 1);
        blend--;
    }
    p->r0 = c->r;
    p->g0 = c->g;
    p->b0 = c->b;
    p->x0 = 0;
    p->y0 = 0;
    p->x1 = 0x160;
    p->y1 = 0;
    p->x2 = 0;
    p->y2 = 0x110;
    p->x3 = 0x160;
    p->y3 = 0x110;
    AddPrim(ot, p);
    packetAddCopy(ot, gBlendTPages[blend]);
}

/* Make as many particles as the generator does at once. */
static inline void makeParticles(ParticleGen *g) {
    s32 i;

    for (i = 0; i <= g->more; i++) {
        particleMakeAll(g);
    }
}

/* Take the generator out of the list. */
static inline void turnOff(ParticleGen *g) {
    if (!(g->flags & 1)) {
        genUnlink(g);
    }
    g->flags |= 1;
}

#endif
