/* What the battle effect programs (src/ov_eff_*) use of the engine in the main EXE and the
 * battle overlay. Fields and functions without a known meaning keep their offset or address. */
#ifndef EFFECT_H
#define EFFECT_H

#include "psyq.h"

/* For data in .rodata that the code writes to (const would let gcc assume it never changes). */
#define RODATA __attribute__((section(".rodata")))

/* Model (resource type 0xE). */
typedef struct {
    s32 *prims;      /* a count, then that many PrimList */
    SVECTOR *verts;
    u8 pad8[0xC];
    u16 nverts;
    u8 pad16[6];
    CVECTOR color;
    u8 pad20[6];
    u16 h26;
} Model;

/* A run of primitives of one type. */
typedef struct {
    u16 type;        /* GPU code: 0x24 FT3, 0x2C FT4, 0x34 GT3, 0x3C GT4 */
    u16 count;
    void *data;
} PrimList;

/* Primitives of a model: colors, texture, vertex indices. */
typedef struct {
    CVECTOR c;
    u8 uv0[2];
    u16 clut;
    u8 uv1[2];
    u16 tpage;
    u8 uv2[2];
    u16 i2, i0, i1;
} ModelFT3;
typedef struct {
    CVECTOR c;
    u8 uv0[2];
    u16 clut;
    u8 uv1[2];
    u16 tpage;
    u8 uv2[2], uv3[2];
    u16 i[4];
} ModelFT4;
typedef struct {
    CVECTOR c[3];
    u8 uv0[2];
    u16 clut;
    u8 uv1[2];
    u16 tpage;
    u8 uv2[2];
    u16 i2, i0, i1;
} ModelGT3;
typedef struct {
    CVECTOR c[4];
    u8 uv0[2];
    u16 clut;
    u8 uv1[2];
    u16 tpage;
    u8 uv2[2], uv3[2];
    u16 i[4];
} ModelGT4;

/* Battle ground (resource type 0x13): a grid of textured cells, 10 per row, 0x400 units wide. */
typedef struct {
    u8 uv0[2];
    u16 clut;
    u8 uv1[2];
    u16 tpage;
    u8 uv2[2], uv3[2];
    CVECTOR c[4];
} GroundCell;
typedef struct {
    SVECTOR *verts;
    void *prims4;
    GroundCell *cells;
    u8 padC[4];
    u16 nprims4;
    u16 flags;
    CVECTOR color;
    u8 pad18[4];
    s16 h1C;
    u16 nprims20;
    void *prims20;
} Ground;

/* Three words; the library VECTOR has a fourth. */
typedef struct {
    s32 vx, vy, vz;
} Vec3;

/* Script message for an effect's entry function: arguments start at offset 4. */
typedef union {
    s32 w[8];
    s16 h[16];
    u16 u[16];
    u8 b[32];
} EffectMsg;

typedef struct {
    s16 h0, h2;
    MATRIX local;     /* 0x04 */
    MATRIX world;     /* 0x24 */
    SVECTOR rot;      /* 0x44 */
    VECTOR pos;       /* 0x4C */
    u8 pad5C[8];
    void *data;       /* 0x64 */
    s32 w68;
} Bone;

/* A drawn character: model, animation, position. */
typedef struct {
    s32 **model;
    s32 *anim0, *anim1;
    u8 padC[6];
    s16 nbones;       /* 0x12 */
    u8 pad14[4];
    s16 h18, h1A, h1C, h1E, h20, h22, h24, h26;
    s16 h28, h2A;
    CVECTOR color;    /* 0x2C */
    s32 w30;
    CVECTOR colors[16]; /* 0x34 */
    u16 h74, h76, h78, h7A, h7C;
    u16 flags;        /* 0x7E */
    s32 w80;
    VECTOR pos;       /* 0x84 */
    u8 pad94[0x10];
    SVECTOR rot;      /* 0xA4 */
    SVECTOR scale;    /* 0xAC */
    Bone *bones;      /* 0xB4 */
    u8 padB8[0x4C];
    s32 w104;
    u8 pad108[0x3E];
    s16 h146;
    u8 pad148[0x9C];
    SVECTOR min, max; /* 0x1E4, corners of the box around it */
    s32 w1F4;
    void (*draw)();   /* 0x1F8 */
} Actor;

/* One place in the battle, for a party member or an enemy. */
typedef struct {
    Actor *actor;
    SVECTOR pos;
    s16 hC, hE;
    s16 h10, h12;
    u32 w14;
    u16 h18;
    u8 b1A, b1B;
    u8 pad1C[0xE];
    s16 h2A;
    u8 pad2C[4];
} BattleChar;
typedef BattleChar *(*BattleCharFunc)(s32 index);

typedef struct Resource {
    struct Resource *next;
    u32 name;         /* four letters */
    u32 flags;        /* the type is in the low 6 bits */
} Resource;

typedef struct {
    s32 w0, w4, w8, wC;
    u32 flags;
    u8 *script;       /* particle codes, see battle_effect.h */
} ParticleGen;
typedef struct {
    s32 x, y, z;
    ParticleGen *gen;
    s32 vx, vy, vz;
    Resource *res;    /* 0x1C, what it draws */
    s32 ax, ay, az;
    u8 pad2C[4];
    MATRIX m;         /* 0x30 */
    u8 pad50[4];
    s16 h54;
    u8 pad56[8];
    s16 h5E;
    u8 pad60[0x14];
    CVECTOR color;    /* 0x74 */
    u8 b78, b79;
    s16 h7A;
    s16 life;         /* 0x7C, frames left, 0: no limit */
    s16 angle;        /* 0x7E */
    s16 h80, h82, drag, h86;
    s32 flags;        /* 0x88 */
} Particle;

/* Entry in the task memory (D_1F800008); `next` counts words from the start of that memory. */
typedef struct {
    u32 next : 16, prev : 15, used : 1;
    void *func;
    s32 w8;
    s32 data[1];
} Task;
/* Tasks that fade a character's colour or scale from one value to another. */
typedef struct {
    s16 time, duration;
    CVECTOR from, to;
    BattleChar *target;
} ColorFade;
typedef struct {
    s16 time, duration;
    s16 from, to;
    BattleChar *target;
} ScaleFade;

extern u32 *D_8007EE0C;       /* current ordering table */
extern MATRIX *D_8007ED6C;    /* camera matrix */
extern u8 D_1F800000;         /* shift for speeds */
extern u32 *D_1F800008;       /* task memory */
extern s16 D_1F800010;        /* frames since the last update */
extern u8 *D_1F80000C;        /* end of the packet buffer */
extern u8 *D_1F800014;        /* next free packet */

extern BattleCharFunc D_8006B1F8;
extern BattleCharFunc D_8006B1FC;
extern u8 D_8006B43E;
extern u8 D_8006B3F4;
extern s8 D_8006B479;
extern u16 D_8007E9EA;
extern Actor *D_8006B480;
extern Resource *D_800DDEE8;
extern Resource *D_8006AF4C;
extern SVECTOR *D_800A1224;
extern SVECTOR *D_800A122C;
extern SVECTOR *D_800A123C;     /* work buffer for vertices */
extern SVECTOR *D_800A1240;
extern SVECTOR *D_800A126C;
extern SVECTOR *D_800A1270;
extern MATRIX *D_800A1274;

/* main EXE */
void func_80011554(void *p);   /* start a POLY_F4 */
void func_80011574(void *p);   /* start a POLY_FT4 */
void func_800114D4(void *p);   /* start a POLY_F3 */
void func_80011534(void *p);   /* start a POLY_GT3 */
void func_800115B4(void *p);   /* start a POLY_GT4 */
void func_80011474(void *p, s32 abe);  /* SetSemiTrans */
void func_800114A4(void *p, s32 tge);  /* SetShadeTex */
void func_8001C4A0(s32 flags, Model *a, Model *b, s16 t, u32 *ot, s32, s32, s32, s32, s32 color);
void func_80020E94();
void func_80021C38(SVECTOR *, s32);
s32 func_80025044(s32 angle);
s32 func_80025114(s32 angle);
MATRIX *func_80026404(MATRIX *m, VECTOR *v);
s32 func_80026734(void);
s32 func_80027684(s32 y, s32 x);               /* angle */
void func_80029C68(void *script);
void func_80029C94(void *script);
void func_80029F58(Resource *);
void func_8002A1DC(void *, s32 name);
void func_8002A228(s32);
Resource *func_8002AAAC(Resource *, s32);
void func_8002AD1C(void *, s32, s32);
void func_8002B070(SVECTOR *v, s32 n, SVECTOR *center, SVECTOR *max, SVECTOR *min);
void func_8002B41C(void);
void func_8002B434(void);
void func_8002C130(void);
void func_8002C9C0(void *func);                /* end all tasks with this function */
s32 func_8002CEB4(s32 mode, EffectMsg *msg);   /* default effect handler */
void func_8002E5B8(void);
void func_8002FE30(char *fmt, ...);           /* printf */
void *func_80030814(u8 *script, s32 code);     /* find a particle code */
void func_800308F8(BattleCharFunc);            /* replace func_800309D0's lookup */
void func_80030904(BattleCharFunc);            /* replace func_8003099C's lookup */
BattleChar *func_80030934(s32 index);
BattleChar *func_80030968(s32 index);
BattleChar *func_8003099C(s32 index);
BattleChar *func_800309D0(s32 index);
Actor *func_80031AC0(MATRIX *m, s32, s32);
void func_80032C5C(Resource *);
s32 func_8003332C(void *, s32, s32, s32, s32, s32, s32);
Resource *func_80033974(void *, s32);
void *func_80033D80(s32 size, void *func);     /* start a task, or return 0 */
void func_80033F20(void *task);                /* end a task */
s32 func_80037E68(Particle *);
void func_80039038(Particle *);
void func_8003944C(Particle *);
void func_8003AFE4(s32);
void func_8003B12C(void *task, void *);
void func_8003B134(void *task, void *func);    /* change a task's function */
void *func_8003B2B0();
void func_8003B490(Resource *, SVECTOR *);
void func_8003B594(Resource *);
void func_8003B660(s32);
void func_8003B8C8(Resource *);
s32 func_8003B9A8(Particle *);
Particle *func_8003BD34(Particle *prev, Resource *gen);
void *func_8003BE00(void *prev, void *func);   /* next task with this function */
void func_8003BEC4(void *gen, s32);
void func_8003C22C(void *);
void *func_8003C630(s32 size, void *func);     /* start a task */
Resource *func_8003D070(s32 size, void *);
void func_8003D504(void *);                    /* free */
void *func_8003D8F4(s32 size, s32, s32);
void func_8003DB78(void *);
s32 func_8003DC64(void *);
void func_8003F884(void *, u32);
void func_80041AEC(Resource *);
void func_80041C0C(Resource *);
void func_80041EB4(Resource *, Resource *);
Resource *func_80041F0C(u32 type, u32 name);   /* find a resource by type and name */
void *func_80041F6C(Resource *res);            /* its data */
void func_80041F94(Resource *);
void func_80041FD4(Resource *);
void func_80042004(Resource *);
Resource *func_8004208C(Resource *prev, u32 type, u32 name);
void func_80042214(Resource *);
Resource *func_8004227C(u32 type, u32 name, u32 owner);
Resource *func_800422E8(Resource *prev, u32 type, u32 name, u32 owner);
void func_80043B30(Particle *);
void func_8004257C(s32, s32, void *, s32, s32, s32, s32);
s32 func_80044924(s32 file);                   /* size of a file */
s32 func_80044DD4(void);
s32 func_80044EE0(s32);
s32 func_8004582C(s32);
s32 func_80045F14(s32 file, void *dst, s32);
s32 *func_80048B44(s32, s32);
s32 func_80048E6C(s32, s32 *, s32, s32, s32, s32, s32, s32, s32);
s32 func_8004AC00(void *, s32);
void func_80090E44(Model *model, u32 *ot);
void func_80090E6C(void *, u32 *ot);
void func_80094118(Actor *, u32 *ot);
void func_80094140(Actor *);
void func_80094318(Actor *);
void func_80094C38(void *);
Actor *func_800954BC(void *, s32);
void func_80095578(Actor *);
s32 func_8009580C(Actor *);
void func_8009583C(Actor *, s32, void *);
void func_80095928(Actor *, s32 *);
void func_80096120(Actor *);
void func_80096190(Actor *, s32);
void func_800961A4(Actor *, s32);
void func_800961B8(Actor *, s32);
void func_800961C8(Actor *, s32);
void func_800961E4(Actor *, s32, s32, s32, s32);
void func_80096238(Actor *, u32, s32);
void func_800962C4(Actor *, s32, s32);
void func_800962E0(Actor *, s32, s32);
void func_80096354(Actor *, s16);
void func_8009635C(Actor *, s32, s32);
void func_80096888(Actor *);
void func_80097854(Actor *actor, s32, s32 *, MATRIX **);
void func_8009789C(Actor *, s32 bone, VECTOR *);
void func_80097918(Actor *, SVECTOR *min, SVECTOR *max);
void func_80098BFC(Actor *, SVECTOR **);
void func_80099100(Actor *, void *, s32);
void func_800992F8(Actor *, s32);
void func_800994B4(Actor *);
void func_8009B098(Actor *, s32);
void func_8009B0D8(Actor *, s32, s32);

/* battle overlay */
void func_8009CDDC(Actor *, u32 *ot);
void func_800A3FA4(Ground *ground, u32 *ot, s16 *);
BattleChar *func_800A9E24(void);
BattleChar *func_800A9E48(void);
void func_800A9EE0(Actor *, s32);
void func_800AB82C(Actor *, u32 *ot);
void func_800B4058(s32);
void func_800B409C(void);
void func_800B417C(void);
void func_800BA100(void);
void func_800BA14C(void);
void func_800BA164(s32);
void func_800BA24C(void);

#endif
