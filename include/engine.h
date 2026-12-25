/* The main EXE (0x80010000 to 0x800A3308): what the overlays use of it. Fields and functions
 * without a known meaning keep their offset or address. */
#ifndef ENGINE_H
#define ENGINE_H

#include "psyq.h"

/* For data in .rodata that the code writes to (const would let gcc assume it never changes). */
#define RODATA __attribute__((section(".rodata")))

/* Model (resource type 0xE). */
typedef struct {
    s32 *prims;      /* a count, then that many PrimList */
    SVECTOR *verts;
    SVECTOR *normals;     /* of the corners; 0: not computed yet */
    void *faces;     /* 0x0C, the first primitive of all */
    SVECTOR *faceNormals; /* 0x10 */
    u16 nverts, nfaces;
    s16 unused18;
    u16 flags;       /* MODEL_... */
    CVECTOR color;   /* for the whole model, 0x80: as it is */
    s16 blend, unused22;  /* blend: << 5 */
    u16 uvAdd;       /* added to the places in its texture, u + (v << 8), see modelApplyUvAdd */
    s16 depth;         /* 0x26, added to its depth */
} Model;
#define MODEL_HIDDEN      1
#define MODEL_TRANSLUCENT 2

/* A run of primitives of one type. */
typedef struct {
    u16 type;        /* GPU code: 0x20 F3, 0x24 FT3, 0x28 F4, 0x2C FT4, 0x30 G3, 0x34 GT3, 0x38 G4, 0x3C GT4 */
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

typedef struct { CVECTOR c; u16 i[4]; } ModelF3;      /* i[3] unused */
typedef struct { CVECTOR c; u16 i[4]; } ModelF4;
typedef struct { CVECTOR c[3]; u16 i[4]; } ModelG3;   /* the same */
typedef struct { CVECTOR c[4]; u16 i[4]; } ModelG4;

/* How modelDrawFlags draws a model. */
#define DRAW_SCROLL    1       /* move the texture, inside a window */
#define DRAW_MIX       2       /* between two models of the same kind: a, t: how much of b */
#define DRAW_REFLECT   4       /* its texture is a picture that it reflects, not its own */
#define DRAW_LIGHT     8
#define DRAW_BACKS     0x10    /* only what shows its back */
#define DRAW_ALL       0x20    /* back and front */
#define DRAW_CLIP      0x40    /* leave out what is off the screen on the left or above */
#define DRAW_SHINE     0x80    /* with DRAW_LIGHT: like metal */
#define DRAW_MIXCOLORS 0x100   /* with DRAW_MIX: the colors, too */
#define DRAW_FOG       0x200
#define DRAW_LINES     0x400   /* the G4 are lines */

/* A light: at 0x7FFF and nearer it is brightest. */
typedef struct {
    VECTOR pos;
    CVECTOR color;
    s32 brightness, falloff;     /* 0x14, how bright, how much less with the distance */
} Light;
extern Light gLights[];

/* Three words; the library VECTOR has a fourth. */
typedef struct {
    s32 vx, vy, vz;
} Vec3;

struct SchedulerTask;

/* Script message for an effect's entry function: arguments start at offset 4. */
typedef union {
    s32 w[8];
    s16 h[16];
    u16 u[16];
    u8 b[32];
} EffectMsg;

typedef struct {
    s32 parent;
    s16 rx, ry, rz, tx, ty, tz;
    union {
        s32 all;
        struct {
            u32 own : 1;    /* motions do not turn this bone */
            u32 turns : 1;  /* a head that is still turning */
            u32 stop : 1;   /* when it is done it goes back to the motion */
        } b;
    } flags;
} BoneInfo;
typedef struct {
    u16 todo, children;   /* todo: how many of its children still need their matrix */
    MATRIX local;     /* 0x04 */
    MATRIX world;     /* 0x24 */
    SVECTOR rot;      /* 0x44 */
    VECTOR pos;       /* 0x4C */
    SVECTOR scale;    /* 0x5C, 0x1000 is 1 */
    BoneInfo *info;   /* 0x64 */
    void (*move)();   /* makes the local matrix of a bone with BONE_OWN */
} Bone;

/* A model held by a character. */
typedef struct {
    void *file;        /* RES_MODEL_DATA */
    Model *model;
    s32 x, y, z, pad14;  /* << 12 */
    SVECTOR rot;
    s16 bone;
    u16 hidden;
} HeldItem;

/* A piece of the strip behind a weapon: its line across, with the colors of the two ends. */
typedef struct TrailNode {
    struct TrailNode *next, *prev;
    void (*draw)();
    struct Actor *actor;
    SVECTOR a, b;     /* a.pad: which list of the actor */
    CVECTOR colorA, colorB;
} TrailNode;
typedef struct {
    TrailNode *next, *prev;   /* the list itself when it is empty */
    void (*draw)();
} TrailList;

/* The place of a weapon in a hand. */
typedef struct {
    s16 rx, ry, rz;
    s16 x, y, z;
    u16 bone, padE;
} HandPlace;
typedef struct {
    SVECTOR points[32];                 /* POINT_..., pad: the bone */
    CVECTOR colors[16];                 /* of each mesh */
    HandPlace hands[2];
} ActorPlaces;
/* The file of a character (RES_ACTOR_DATA). */
typedef struct {
    u32 count;                          /* how many of these it has */
    s32 *meshes;                        /* 0x04: a count, then an ActorMesh * for each, behind them its size (4 s16) */
    s32 *skeleton;                      /* 0x08: a count, then a BoneInfo for each bone */
    ActorPlaces *places;                /* 0x0C */
    s32 *motions;                       /* 0x10: a count, then a pointer to each */
    void *scripts;                      /* 0x14 */
    struct Resource *file;              /* 0x18: RES_FILE, resources that belong to it */
} ActorFile;
#define POINT_HEAD 1
#define POINT_TOP  14
#define POINT_HIT  16    /* where others stop that attack it */

/* A drawn character: model, animation, position. */
typedef struct Actor {
    ActorFile *model;
    s32 *motion, *lastMotion;
    void *motions;    /* 0x0C, more than those of its file */
    s16 unused10;
    s16 nbones;       /* 0x12 */
    s16 unused14;
    s16 number;       /* 0x16, of the motion */
    s16 time, length; /* 0x18, in the motion, 0x100 for a key frame */
    s16 lastTime, lastLength; /* 0x1C, the same of the last motion */
    s16 motionSpeed;  /* 0x20 */
    s16 loop;         /* 0x22, the motion repeats */
    s16 blendTime;    /* 0x24, frames to get from the last motion to this one, 0: done */
    s16 blend;        /* 0x26, how much of this one is in it, 0x1000: all */
    s16 unused28, scriptSpeed;     /* 0x40 is normal */
    CVECTOR color;    /* 0x2C */
    CVECTOR waterColor; /* what is under water gets it */
    CVECTOR colors[16]; /* 0x34 */
    u16 tpage, clut;  /* 0x74, texture and colors */
    u16 headSlow;     /* 0x78, how slowly the head turns, 0x1000: not at all */
    u16 whiteClut;    /* 0x7A, the colors for when it flashes */
    u16 uvAdd;        /* 0x7C, added to the places in the texture */
    u16 flags;        /* 0x7E, ACTOR_... */
    s16 waterDepth, water; /* 0x80, height of the water; both 0: none */
    VECTOR pos;       /* 0x84 */
    VECTOR speed;     /* 0x94, per frame */
    SVECTOR rot;      /* 0xA4 */
    SVECTOR scale;    /* 0xAC */
    Bone *bones;      /* 0xB4 */
    HeldItem held[2]; /* 0xB8, weapons */
    void *scripts;    /* 0x100, from its file */
    void *moreScripts; /* 0x104, from scriptSetMore */
    s16 *args;        /* 0x108, script command that is running; [0] is its code */
    struct Actor *takenBy; /* 0x10C, the one that has taken this one over */
    s16 late;         /* 0x110, below 0: the command starts that many frames too late */
    s16 depth;        /* 0x112, how many calls the script is in */
    s16 *calls[4];    /* 0x114, the commands it goes back to */
    s16 vars[16];     /* 0x124, variables of the script */
    s16 moveTime;     /* 0x144, frames of the last movement a script started */
    s16 signal;       /* 0x146, scripts tell others something with it */
    TrailList trails[8]; /* 0x148, four for each hand */
    s16 trail[2];     /* 0x1A8, the list each hand uses now, -1: none */
    u16 trailBlend;   /* 0x1AC, 1 + the way to blend */
    s16 pitch;        /* 0x1AE, keeps that of the first bone */
    CVECTOR trailColorA, trailColorB; /* 0x1B0 */
    s32 trailFade;    /* 0x1B8, change of the color per frame, a byte each */
    u8 eyes;          /* 0x1BC, which are drawn: 0 open, 2 closed */
    u8 unused1BD, unused1BE; /* 1 and 2 */
    u8 eyesDrawn;     /* how often they were changed in this frame */
    s16 blinkTime;    /* 0x1C0 */
    s16 top;          /* 0x1C2, height, below 0 */
    VECTOR look;      /* 0x1C4, what it looks at */
    VECTOR headDir;   /* 0x1D4, where the head points now, seen from the body */
    SVECTOR min, max; /* 0x1E4, corners of the box around it */
    s16 effectSize;   /* 0x1F4, how big effects are on it, 0x1000: as they were made */
    s16 effectWidth;  /* the same from its width */
    void (*draw)();   /* 0x1F8 */
    struct Actor *other; /* 0x1FC, stands in for this one */
} Actor;

/* Actor.flags */
#define ACTOR_HIDDEN 1
#define ACTOR_TRANSLUCENT 2
#define ACTOR_MIRROR_X 4
#define ACTOR_MIRROR_Y 8
#define ACTOR_MIRROR_Z 0x10
#define ACTOR_SHADOW 0x200
#define ACTOR_BLINKS 0x400
#define ACTOR_NO_WEAPONS 0x800
#define ACTOR_COLOR_LIGHTS 0x1000       /* three colored lights go round its weapons */
#define ACTOR_BLEND_HOW 0x6000
#define ACTOR_BLEND_MOVES 0x8000        /* the last motion goes on while it changes to the new one */

/* One place in the battle, for a party member or an enemy. */
typedef struct {
    Actor *actor;
    SVECTOR pos;
    s16 motion, effect; /* 0x0C, effect: number of the effect program + 1, 0: none */
    s16 hitKind, common;     /* 0x10, kind of the hit, common */
    u32 flags;          /* 0x14, bits: 0 dead, 4 to 6 number, 12 has eyes, 13 to 15 equipment (15: weapon 0x3D with accessories 0xC0 and 0xC1) */
    u16 model;          /* 0x18, number of the model, 0x8000: a monster */
    u8 partner, element;      /* 0x1A */
    u8 pad1C[4];
    u16 status0, status1, status2, status3; /* 0x20, status in battle */
    u16 sex;          /* 0x28, as in Character */
    u16 damage;          /* 0x2A, damage or healing, 0xFFFF: none */
    u16 weapon;          /* 0x2C */
    u8 variant;           /* 0x2E, which of the variants of an attack it uses */
    u8 color;         /* 0x2F, of the action, a bit for each; also chooses its files */
} BattleChar;
typedef BattleChar *(*BattleCharFunc)(s32 index);

typedef struct Resource {
    struct Resource *next;
    u32 name;         /* four letters */
    u32 flags;        /* the type is in the low 6 bits */
} Resource;

/* A picture file. */
typedef struct {
    s32 size;         /* with these 12 bytes */
    RECT place;       /* in the VRAM */
    s32 data[1];
} TimBlock;
typedef struct {
    s32 magic, flags; /* 8: with a palette, which comes before the picture */
    TimBlock first;
} Tim;

/* Makes particles, all with the same script. */
typedef struct ParticleGen {
    struct ParticleGen *next;
    s16 start, length; /* 0x04, frames; both 0: it never ends */
    s16 time;         /* 0x08 */
    u16 interval;     /* frames between particles */
    s16 wait;         /* until the next */
    s16 more;         /* how many besides the first each time */
    u32 flags;        /* 1: off, 4: off when an effect starts, 0x1F8: up to 2 * that many frames more between them, 0x400: right away */
    u8 *script;       /* particle codes, see battle_effect.h */
} ParticleGen;
typedef struct { s16 v[3]; } Short3;
typedef struct {
    s32 x, y, z;
    ParticleGen *gen;
    s32 vx, vy, vz;
    Resource *res;    /* 0x1C, what it draws */
    s32 ax, ay, az;
    u8 pad2C[4];
    MATRIX m;         /* 0x30 */
    s16 scaleX, scaleY, scaleZ; /* 0x50 */
    s16 scaleStepX, scaleStepY, scaleStepZ; /* 0x56, what is added to it per frame */
    s16 rotX, rotY, rotZ; /* 0x5C */
    s16 turnX, turnY, turnZ; /* 0x62, what is added to rot per frame */
    Short3 fineColor;       /* 0x68, color << 4 */
    s16 colorStepR, colorStepG, colorStepB; /* 0x6E */
    CVECTOR color;    /* 0x74 */
    u8 pictureLeft, pictureTime;      /* 0x78, frames until the next picture, for each */
    s16 number;          /* 0x7A, picture, or number of the light or sound */
    s16 life;         /* 0x7C, frames left, 0: no limit */
    s16 depth;        /* 0x7E, added to its place in the ordering table */
    s16 unused80;
    s16 ground;       /* 0x82, height where it bounces */
    s16 drag;
    u8 bounce;        /* 0x86, how much speed that leaves, 0x100: all */
    u8 pad87;
    u32 flags;        /* 0x88, PF_* in game.h */
    Resource *trail;  /* 0x8C, PTC_MOVE_SYNC: generator that goes along with it */
    Resource *after;  /* 0x90, PTC_REBORN: generator that starts where it ends; without a limit: its own */
} Particle;

/* A path through some points. */
typedef struct {
    s16 x, y, z;
    u16 t;            /* how much of the path is behind it, 0x1000: all */
} PathPoint;
typedef struct {
    s32 count, length;
    s32 unused8;
    PathPoint end;    /* 0x0C */
    PathPoint points[1];
} Path;

/* Entry in the task memory (gTaskMemory); `next` counts words from the start of that memory. */
typedef struct {
    u32 next : 16, prev : 15, used : 1;
    void *func;
    void *draw;       /* for particles, func calls it */
    s32 data[1];
} Task;
/* An element (what other games call a spell), file 6 of the menu's folder. */
typedef struct {
    s32 flags;        /* 0x30: used up, 0x200: has the color of its user, < 0: only for users of its color */
    u8 target;
    u8 color;         /* bits as in Character.element */
    u8 level;
    u8 effect;            /* 0x07, what it does: line of gElementEffects */
    s16 power;           /* 0x08, power, or what it heals */
    s16 chance;           /* 0x0A, chance that it works, or what it heals */
    s16 luck;           /* 0x0C, how much of the power is left to luck */
    s16 extra;           /* 0x0E, depends on the effect: the user gets back 1 / extra of the damage, the element a trap is for, ... */
    u16 look;          /* 0x10, what it looks like */
    u8 range;         /* 0x12, levels it can go up (low half) and down */
    u8 message;           /* 0x13 */
    u8 users[3];        /* 0x14, characters that do it together, 0xFF: none */
    u8 nmonsters;           /* 0x17, how many monsters do it together, 0xFF: none */
    u32 cures;        /* 0x18, bits of Character.status */
    u32 cures2;       /* 0x1C, and of status2 */
    u16 partner;      /* 0x20, together with this one it becomes ... */
    u16 partners[2];  /* or with both of these */
    u16 both, all;    /* 0x26, ... these */
    u8 pad2A[2];
} Element;

/* More about it, file 7. */
typedef struct {
    u32 users[2];     /* characters that can use it */
    s16 price;        /* 0x08 */
    u8 heals;         /* low 2 bits: 0: 50 HP, 1: 100, 2: 200; 0x20: cannot be sold */
    u8 icon;            /* 0x0B, 0x40: brings back HP */
    u8 value[2];      /* for filling the grid: of the first and the second one */
    u8 padE[2];
} ElementUse;

/* A weapon, armor or accessory. */
typedef struct {
    u8 kind;          /* low half: kind of weapon */
    u8 weaponKind, techEffect, color; /* 0x01, weaponKind: low 5 bits; techEffect: line of gElementEffects */
    u8 power, magic, aim, luck; /* 0x04, a weapon: attack, magic, hit; armor: defense, magic defense, evade */
    u16 bonuses, group; /* 0x08, what an accessory does: 1: HP, 4, 8: see FighterBonus, 0x10: rows of the grid, 0x20: attack, 0x40: defense, 0x80: stamina; only one of a group */
    s32 immune0, immune1, status, status2; /* 0x0C, status: always on with it */
} Equipment;

/* A playable character in the save data. The battle works on a copy; enemies have the same. */
typedef struct {
    u8 unused0;       /* the same as unused2: 1 to 11 in the last 24 monsters, 0 in all others */
    u8 element;       /* 4: green, 8: white, 0x10: black, 0x20: red, 0x40: yellow, 0x80: blue */
    u8 unused2;       /* is saved */
    u8 gridKind;            /* 0x03, kind of grid: which place each star opens */
    s32 weak0, weak1, immune0, immune1; /* 0x04, status that comes twice as easily, that never comes */
    u16 sex;          /* 0x14, 0x4000: male, 0x8000: female */
    s16 maxHp;          /* 0x16, most HP */
    u8 strength, resistance, accuracy, agility, magic, magicResistance; /* 0x18 */
    u8 statusTime;    /* 0x1E */
    u8 staminaRecovery; /* 0x1F, not stamina itself */
    u16 weapon, armor, accessories[3]; /* 0x20, equipment */
    u8 pad2A, catchNumber, dropChance;
    u8 portrait;      /* 0x2D, which model */
    u8 turnTime, hasWeapon; /* 0x2E, until its next turn (enemies) */
    u16 gridOpen[8];  /* 0x30, a bit for each place that is open */
    u16 grid[0x30];   /* 0x40, elements in it, 0x4000: a new place */
    u16 loot;          /* 0xA0, what can be stolen from it: line of a table */
    u16 money;          /* 0xA2, money it leaves */
    u8 accuracy2, accuracy3; /* 0xA4, for the second and the third attack */
    u8 raiseFrom, raises;      /* 0xA6, monster: with more stars than raiseFrom it gets stronger, raises: how much, 2 bits for each of 4 stats */
    s32 itemStatus, itemStatus2; /* 0xA8, from the equipment, stays */
    u32 status;       /* 0xB0, STATUS_ in battle.h */
    s32 status2;      /* 0xB4 */
    s16 hp;          /* 0xB8, HP */
    s16 padBA;
    s16 hpBefore, hpGrowth;     /* 0xBC, HP at the last star, what the next one adds; then the same for ... */
    u8 strengthBefore, strengthGrowth, accuracyBefore, accuracyGrowth, resistanceBefore, resistanceGrowth, agilityBefore, agilityGrowth, magicBefore, magicGrowth, magicResistanceBefore, magicResistanceGrowth; /* 0xC0, ... strength, accuracy, resistance, agility, magic, magic resistance */
} Character;
typedef struct { u8 b[16]; } CharName;

typedef struct {
    Character chars[44];
    u16 story[0x200]; /* 0x2310, flags and counters of the story */
    u32 keyItems[2];     /* 0x2710, bits for the key items */
    u16 items[0x180]; /* 0x2718, items ... */
    u8 itemCounts[0x180];  /* 0x2A18, ... and how many */
    u16 elements[0xC0];  /* 0x2B98, the same for elements */
    u8 elementCounts[0xC0]; /* 0x2D18 */
    s32 recruited[2]; /* 0x2DD8, a bit for each character */
    s32 money;        /* 0x2DE0 */
    u8 party[4];      /* 0x2DE4, [3]: the chosen party member in ov_party2 */
    CharName names[0x2C]; /* 0x2DE8 */
    u32 growthPoints;        /* 0x30A8, points for growing since the last star */
    s16 stars, summonStars; /* 0x30AC, level stars: all, those that summons have left */
    s32 settings;     /* 0x30B0 */
    u16 gridOpen[0x160]; /* 0x30B4, for each character, as Character.gridOpen */
    u8 gridUses[44 * 24]; /* 0x3374, how often an element in a grid can still be used, 4 bits each; 24 bytes for a character */
    s32 pinned[2];     /* 0x3794, bits for each character, as recruited */
    s32 gone[2];      /* 0x379C */
    u8 elementsSeen[0x18];   /* 0x37A4, a bit for each element */
    u32 oldFriends[2]; /* 0x37BC, characters that have left, as recruited */
    u16 windowPictures;        /* 0x37C4, a bit for each picture for the windows that has been found */
    u16 h37C6;
    u32 lastGame[2];  /* 0x37C8, New Game+: characters of the games before */
} SaveData;

/* Everything for one of the two frame buffers. */
typedef struct {
    DRAWENV draw;
    DISPENV disp;
    u32 ot[0x1000];   /* 0x70 */
    u32 ot2[8];       /* 0x4070, for menus */
} DrawBuffer;

/* A file to load: number in the archive, address. A list ends with 0. */
typedef struct {
    s32 file;
    void *dst;
} FileLoad;

/* Sectors of a file go round in this while it is loading (fileLoad with 0x100 or 0x200). The data starts 0x20
 * bytes after the last entry. */
enum { SECTOR_STATE, SECTOR_NUMBER, SECTOR_LENGTH };   /* 0: free, 1: just read, 2: in use, 3: ready;
                       * they are given out in the order of the numbers; how many in a row belong together */
typedef u16 SectorEntry[4];
typedef struct {
    s32 count;
    SectorEntry entries[1];
} SectorBuffer;

typedef struct { u8 b[22]; } Glyph;
typedef struct { u16 held, pressed, unused4, repeat; } Pad;   /* buttons */
/* All about a controller; starts as a Pad. */
typedef struct {
    u16 held, pressed, released, repeat;
    s16 raw;          /* 0x08, held before the button settings change it */
    u32 holdTime;     /* 0x0C, frames without a change */
    s32 time;         /* 0x10, when it was read */
    u8 analog;        /* 0x14 */
    u8 motors;        /* its motors can be used */
    u8 rightX, rightY; /* the sticks, 0x80 is the middle */
    u8 stickX, stickY;
    u8 motorNow[2];   /* 0x1A, what the motors do: small (on or off), big (how strong) ... */
    u8 motorNext[2];  /* ... and will do, collected during the frame */
    u8 pad1E[2];
} Controller;
#define PAD_OK 0x20
#define PAD_CANCEL 0x40
#define PAD_START 0x800
#define PAD_UP 0x1000
#define PAD_RIGHT 0x2000
#define PAD_DOWN 0x4000
#define PAD_LEFT 0x8000

extern u8 gGteShift;         /* shift for speeds */
extern u32 *gTaskMemory;       /* task memory */
extern u8 *gPacketEnd;        /* end of the packet buffer */
extern s16 gFrames;        /* frames since the last update */
extern u8 *gPacket;        /* next free packet */

/* Draw a packet that decides whether what is drawn after it sets the mask bit (the bit that makes a pixel
 * half-transparent when the picture is used as a texture): 1 on, 0 off */
#define addDrawStp(ot, on) { \
    DR_STP *stp = (DR_STP *)gPacket; \
    gPacket += sizeof(DR_STP); \
    stp->tag.len = 2; \
    stp->code[0] = 0xE6000000 | (on); \
    stp->code[1] = 0; \
    AddPrim(ot, stp); \
}

extern Resource *gEffectFile;
extern BattleCharFunc gTargetFinder;
extern BattleCharFunc gCasterFinder;
extern s16 gCameraLens; /* distance of the screen */
extern s32 gRepeatDelay; /* frames until a held button repeats */
extern s32 gRepeatMask; /* and it does so when these bits of the time are 0 */
extern u8 gDevMachine; /* 1: runs on a development machine */
extern u8 gPauseAllowed; /* START may stop the game */
extern u8 gProgramKind;          /* what runs: 0: the field, 1: a battle, 2: a menu */
extern s32 gPlayTime;         /* play time in frames */
extern Actor *gActorMadeLast;
extern SaveData gSave;
extern s32 gPartyObjects[]; /* object of each one of the party on the map, 0xFF: none */
extern u8 gLetterWidths[];        /* width of each letter */
extern s32 gParty[3];      /* characters in the party, 0xFF: none */
extern Glyph *gFieldFont;      /* the font */
extern void *gPartyModelFiles[];
extern s32 gArea; /* area that is loaded */
extern void *gPartyMotionFiles[];
extern u16 gPadPressed;
extern MATRIX *gCameraMatrix;    /* camera matrix */
extern u32 *gOt;       /* current ordering table */
extern DrawBuffer gDrawBuffers[2]; /* the two pictures: one is shown, one is filled */
extern DrawBuffer *gDrawBuffer; /* the one being filled */
void actorDrawNormal(Actor *, u32 *ot);
extern SVECTOR *gDepthsDrawn; /* where the drawing functions read the depths */
extern SVECTOR *gDepthsOut; /* where the next depths are written */
extern SVECTOR *gVertBuffer;     /* work buffer for vertices */
extern SVECTOR *gDepthBuffer; /* depths of the corners, after gVertBuffer in the same memory */
extern SVECTOR *gVertsDrawn; /* where the drawing functions read the corners */
extern SVECTOR *gVertsOut; /* where the next corners are written */
extern MATRIX *gActorCamera; /* matrix that a character is drawn with */

void SetSemiTrans(void *p, s32 abe);
void SetShadeTex(void *p, s32 tge);
void SetPolyF3(void *p);       /* start a POLY_F3 */
void SetPolyGT3(void *p);      /* start a POLY_GT3 */
void SetPolyF4(void *p);       /* start a POLY_F4 */
void SetPolyFT4(void *p);      /* start a POLY_FT4 */
void SetPolyGT4(void *p);      /* start a POLY_GT4 */
void SetSprt(void *p);         /* start a SPRT */
void gridOpenStarPlaces(u8);
s32 charHasJoined(s32 character);
void modelDrawFlags(s32 flags, Model *a, Model *b, s16 t, u32 *ot, s32, s32, s32, s32, s32 color);
void actorSkin();
void lightsApply(SVECTOR *, s32);
s32 rsin(s32 angle);
s32 rcos(s32 angle);
MATRIX *TransMatrix(MATRIX *matrix, VECTOR *v);
s32 ReadGeomScreen(void);
void SetGeomOffset(s32 x, s32 y);  /* screen centre */
void SetGeomScreen(s32 h);         /* projection distance */
s32 ratan2(s32 y, s32 x);                      /* angle */
void toolsAddCommands(void *script);
void toolsRemoveCommands(void *script);
void timelineEnd(Resource *);
struct SchedulerTask *timelineStart2(void *, s32 name);  /* start a scheduler (a script) */
void timelineStartByName(s32);
Resource *timelineCopy(Resource *, s32);
void timelineSetTargets(void *, s32, s32);
void pointsBox(SVECTOR *v, s32 n, SVECTOR *center, SVECTOR *max, SVECTOR *min);
void semaphoreUp(void);
void semaphoreDown(void);
void controllersRead(void);
void effectEnd(void);
void taskEndAllOf(void *func);                 /* end all tasks with this function */
s32 effectCommand(s32 cmd, EffectMsg *msg);   /* default effect handler */
void effectScriptStart(void);
void dbgPrintf(char *fmt, ...);               /* printf */
void *particleFindCommand(u8 *script, s32 code); /* find a particle code */
void setCharFinder(BattleCharFunc);
void setActionFinder(void *func);
void setNextActionFinder(void *func);
void setCasterFinder2(BattleCharFunc);
void setTargetFinder(BattleCharFunc);          /* replace lookupTarget's lookup */
void setCasterFinder(BattleCharFunc);          /* replace lookupCaster's lookup */
BattleChar *lookupChar(s32 index);
BattleChar *lookupAction(s32 index);
BattleChar *lookupCaster(s32 index);
BattleChar *lookupTarget(s32 index);
BattleChar *lookupNextAction(s32 index);
BattleChar *lookupCaster2(s32 index);
Actor *charPlace(MATRIX *out, s32, s32);
void cameraScriptEnd(Resource *);
s32 imagesLoad(void *file, s16 how, s16 x, s16 y, s16 clutHow, s16 clutX, s16 clutY);      /* load pictures */
Resource *unpackNew(void *, s32);
void *taskAlloc(s32 size, void *func);         /* start a task, or return 0 */
void taskFree(void *task);                     /* end a task */
s32 particleSetGte(Particle *);
void particleDrawModel(Particle *);
void particleDrawPictures(Particle *);
void genEndByName(s32);
void taskSetDraw(void *task, void *);
void taskSetFunc(void *task, void *func);      /* change a task's function */
void *genMakeParticle();
void genSetPos(Resource *, SVECTOR *);
void genStart(Resource *);
void genStartByName(s32);
void genKill(Resource *);
s32 particleIsLastFrame(Particle *);
Particle *genNextParticle(Particle *prev, Resource *res);
void *taskFindNext(void *prev, void *func);    /* next task with this function */
void genSetOff(void *gen, s32);
void particleEnd(void *);
void *taskAllocMust(s32 size, void *func);     /* start a task */
void packetBuffersMake(s32, s32);
void packetBuffersFree(void);
Resource *memAllocAt(s32 size, void *);
void memFree(void *);                          /* free */
void *memAlloc(s32 size, s32, s32);
void memNameNext(void *);
s32 memSize(void *);
void memClear(void *, u32);
extern u32 *gOtFront; /* ordering table for what is in front */
void dbgSetOt(u32 *ot);
void cameraUse(void *);
void packetBufferUse(s32 buffer);
void frameUpdate(void);
void vblankCallRemove(s32 *);  /* removes from the list of what every vertical blank calls, ... */
void vblankCallAdd(s32 *);     /* ... adds: function, next */
void fileOpen(Resource *);
void fileClose(Resource *);
void resourceAdd(Resource *, Resource *);
Resource *resourceFind(u32 type, u32 name);    /* find a resource by type and name */
void *resourceData(Resource *res);             /* its data */
void resourceInit(Resource *);
void fileDropAfterDraw(Resource *);
void fileUseAll(Resource *);
Resource *resourceFindNext(Resource *prev, u32 type, u32 name);
void fileMakeAll(Resource *);
Resource *fileFindResource(u32 type, u32 name, u32 owner);
Resource *fileFindNextResource(Resource *prev, u32 type, u32 name, u32 owner);
void shapeDraw(s16 x, s16 y, void *file, s32 n, void *ot, s32 blend, s32 color);
void particleTask(Particle *);
s32 fileSize(s32 file);                        /* size of a file */
s32 filesLoading(void);                        /* files that are still loading */
s32 filesWait(s32);                            /* 0: wait until all are there */
s32 fileSetDirectory(s32);                     /* file numbers count from this directory now */
s32 fileLoad(s32 file, void *dst, s32 how);        /* load a file */
s32 fileListLoad(FileLoad *list, s32 how);         /* load some */
SectorBuffer *sectorBufferAlloc(s32 sectors, s32); /* memory for one */
s32 imagesLoadFile(s32 file, SectorBuffer *, s32, s16 picHow, s16 x, s16 y, s16 clutHow, s16 clutX, s16 clutY);  /* pictures: from the disc to the VRAM */
s32 instrumentsLoad(void *, s32);
void modelDraw(Model *model, u32 *ot);
void modelDrawNormal(Model *, u32 *ot);
void actorDraw(Actor *, u32 *ot);
void actorBoneMatrices(Actor *);
void actorWorldMatrices(Actor *);
void actorFileToPointers(void *);
Actor *actorCreate(void *, s32);
void actorFree(Actor *);
s32 actorFileCountMeshes(ActorFile *); /* how many meshes */
void actorMeshPrims(Actor *, s32, void *);
void actorCountVerts(Actor *, s32 *);
void actorMoveUvDown(Actor *);
void actorSetFlags(Actor *, s32);
void actorClearFlags(Actor *, s32);
void actorSetColor(Actor *, s32);
void actorSetBlend(Actor *, s32);
void actorSetTexture(Actor *, s32 how, s32 blend, u32 x, s32 y); /* place of its texture */
void actorSetClut(Actor *, u32, s32);
void actorSetPos(Actor *, VECTOR *);            /* position */
void actorSetRot(Actor *, SVECTOR *);           /* rotation */
void actorSetMeshFlags(Actor *, s32, s32);
void actorClearMeshFlags(Actor *, s32, s32);
void actorSetMotionSpeed(Actor *, s16);
void actorStartMotion(Actor *, s32, s32);
void actorUpdateMotion(Actor *);
void actorGetPoint(Actor *actor, s32, s32 *, MATRIX **);
void actorGetPointPos(Actor *, s32 point, VECTOR *);
void actorStartLook(Actor *, MATRIX *, s32); /* turn the head */
void actorStopLook(Actor *, MATRIX *);       /* look straight ahead */
void actorGetBox(Actor *, SVECTOR *min, SVECTOR *max);
void allocVertexBuffer(s32, s32);
void freeVertexBuffer(void);
void actorTransformVerts(Actor *, SVECTOR **);
void actorSetWeapon(Actor *, void *, s32);
void actorMakeWeapons(Actor *, s32);
void actorFreeWeapons(Actor *);
void scriptSetMore(Actor *, void *scripts);
void scriptStart(Actor *, s32, s32);
void scriptRun(Actor *);
void actorDrawMeshes(Actor *, u32 *ot);

#endif
