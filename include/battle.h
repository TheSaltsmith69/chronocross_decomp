/* What the files of the battle program (src/ov_battle) share. What effects use of it as well
 * is in effect.h, the main EXE in engine.h. Fields and functions without a known meaning keep
 * their offset or address. */
#ifndef BATTLE_H
#define BATTLE_H

#include "effect.h"

/* A number that floats over a character, with the place it takes on the screen. */
typedef struct ShownValue {
    struct ShownValue *next;
    s32 time;         /* frames left */
    RECT r;
} ShownValue;

/* What the caster is doing. */
typedef struct {
    s16 kind;         /* 1: attack, 2: something with an effect program */
    s16 which;        /* which attack */
} BattleAction;
#define getAction() ((BattleAction *(*)(void))func_80030968)()

/* Run something on another stack: the scratchpad is faster, and the normal one may be short. */
#define SetStack(addr) { __asm__ volatile("addu $8,%0,$0" : : "r"(addr) : "$8", "memory"); __asm__ volatile("sw $29,0($8)" : : : "$8", "memory"); __asm__ volatile("addiu $8,$8,-4" : : : "$8", "memory"); __asm__ volatile("addu $29,$8,$0" : : : "$8", "memory"); }
#define ResetStack() { __asm__ volatile("addiu $29,$29,4" : : : "$8", "memory"); __asm__ volatile("lw $29,0($29)" : : : "$8", "memory"); }

/* Something that goes on for a while with a character: the engine calls func once per frame. */
#define ACTOR_TASK struct ActorTask *next, *prev; void *func; Actor *actor
typedef struct ActorTask {
    ACTOR_TASK;
} ActorTask;

/* An argument of a script command that takes two halfwords. */
#define longArg(p) ((u16)(p)[0] | ((p)[1] << 16))

/* What a fighter's equipment comes to. */
typedef struct {
    u8 hits[3];       /* chances of the three attacks */
    u8 b3;            /* kind of weapon */
    s16 h4, h6, h8;   /* attack, defense, evade, ... */
    s16 hA, hC;       /* ... magic, magic defense; h1C: percent of each */
    u8 bE, bF;
    s32 w10, w14, w18;
    s16 h1C[6];
} FighterStats;
/* The part of a fighter that only the battle knows. */
typedef struct {
    s16 wait;         /* until its turn */
    s16 h2;           /* highest row of the grid it can use now */
    SVECTOR v4, vC;
    void *model;      /* 0x14 */
    void *w18;
    u8 pad1C[8];
    Actor *actor;     /* 0x24 */
    void *weapon;     /* 0x28, its model */
    u8 pad2C;
    u8 b2D, b2E;
    u8 angle;         /* 0x2F, 0x40 is a full turn */
    u8 b30, b31;
    s16 stamina;      /* 0x32, in tenths, at most 70; an attack takes 10, 20 or 30 */
    s32 x, y, z;      /* 0x34, its place */
    u8 pad40[4];
    u32 w44, w48;
    u8 b4C, b4D, b4E, b4F;
    s16 h50;          /* highest row of the grid with an element */
    u8 weaponDrawn;   /* 0x52 */
    u8 homeAngle;     /* 0x53 */
    s32 weaponSize;   /* 0x54 */
    s32 w58;
    u16 h5C, h5E, h60;
    u8 b62;
    u8 defends;       /* 0x63 */
    u16 h64, h66;
} FighterState;
/* A place in the battle: 0 to 2 the party, 3 to 8 enemies, 9 for keeping one. */
typedef struct {
    Character c;
    u16 grid[8 * 10]; /* 0xCC, elements, a row for each level */
    FighterState s;   /* 0x16C */
    u16 gridState[8 * 10]; /* 0x1D4, 0x30: used up, high byte: levels above or below its own */
    u16 gridSave[8 * 10];  /* 0x274, place in the save data */
    u16 nameGlyphs[0x10];  /* 0x314, to draw it, 100: space */
    u16 name[0x10];   /* 0x334 */
    Equipment items[5]; /* 0x354 */
    u8 b3E0[0x28];
    FighterStats stats; /* 0x408 */
    u8 pad430[4];
    u8 b434, b435, b436, b437;
} Fighter;
/* The same from FighterState on: the code has both addresses. */
typedef struct {
    FighterState s;
    u8 rest[sizeof(Fighter) - sizeof(FighterState)];
} FighterStates;

/* Status, in FighterState.w44 and Character.wB0. */
#define STATUS_FATIGUE 0x2000      /* attacks take a quarter more stamina */
#define STATUS_SLEEP   0x4000      /* cannot act, defense * 3/4, is always hit; ends with the hit */
#define STATUS_CONFUSED 0x100000   /* its script chooses, and anybody can be the target */
#define STATUS_FROZEN  0x20000000  /* cannot act; the battle is lost if the whole party cannot */
#define STATUS2_VIGORA 0x20000     /* in FighterState.w48: what one does costs no stamina */
#define STATUS_DOWN    0x80        /* no HP */

/* What an enemy or an event wants a fighter to do. */
typedef struct {
    u16 targets;      /* a bit for each */
    u16 which;        /* attack or element */
    u8 kind;          /* 0: attack, 1, 2, 3, 6: element */
    u8 stage;
    u8 b6, motion;
} Order;
/* A script of the monsters' file, for one fighter. Up to 32 of its parts can be under way. */
typedef struct {
    u16 pc[0x20];     /* for each part: where it goes on, ... */
    u8 priority[0x20]; /* ... 0xFF: free; 0: is down, 1: was hit, 2: its turn, 7: the usual, ... */
    u8 part[0x20];    /* ... and which it is */
    u8 slot, current, started; /* 0x80, the one that runs, its part, the part that was started last */
    u8 fighter;       /* 0x83 */
    u16 stack[0x20][4]; /* 0x84, where calls go back to */
    u8 depth;         /* 0x184 */
    u8 inTurn;
    u16 wait;         /* 0x186, frames, ... */
    u8 waits;         /* ... and that it does */
    u8 b189, b18A;    /* the parts for being down and for being hit have been started */
    u8 moves;         /* 0x18B, up or down: 0: no, 1: does, 2: done */
    u8 pad18C[0x14];
    u8 b1A0, b1A1;
    u8 moved, b1A3, b1A4, stepsLeft, moveDown, team; /* 0x1A2 */
    s32 moveStep;     /* 0x1A8 */
} BattleScript;
/* The file: the parts of a script are 0: start, 1: usual, 2: its turn, 3: it is down, 4: it was hit. */
typedef struct { u8 pad0[0x80]; u32 n; u16 parts[0x20][0x20]; } ScriptFile;
/* Memory of the enemies' scripts. */
typedef struct {
    BattleScript *scripts[0x20];
    u8 *code;
    u16 vars[0x300];  /* 0x10: last action (kind, which, targets), 0x13: the same for each fighter,
                         0x28: who, 0x2E: somebody has acted */
    u8 b684[0x20];    /* the scripts that run, 0xFF: none */
    s16 args[8];      /* 0x6A4, of the command */
    Order orders[9][5]; /* 0x6B4 */
    s16 norders[9];   /* 0x81C, less 1, -1: none, -2: just done */
    u8 b82E, b82F, b830, b831;
    u8 b832[6];
    u8 b838, b839;
} BattleScripts;

/* The battle in general. */
typedef struct {
    RECT r[10];
    u8 pad50[8];
    u8 b58, b59, b5A, b5B;
    s16 h5C, h5E, h60, h62;
    u8 b64, b65, b66, b67;
    s16 h68;
    u8 b6A, b6B;
    u8 b6C[10], b76[10];
    u8 b80, b81;
    s32 flags;        /* 0x84, of the element */
    u8 pad88[0xA];
    u16 element;      /* 0x92 */
    u8 b94[0x50];
    s16 hE4;
    u8 bE6, bE7, bE8, bE9, bEA, bEB, bEC, bED, bEE;
    u8 targets[9];    /* 0xEF, 0xFF: end */
    u16 hF8;          /* the same as bits */
    u8 target, bFB;   /* 0xFA */
    u8 padFC[4];
    u8 running;       /* 0x100 */
    u8 fighter;       /* 0x101, whose turn it is */
    u8 b102, b103;
    s16 h104, h106;
    u8 b108;
    u8 b109;          /* the element grid was opened in the middle of a combo */
    u8 b10A, b10B;
    s16 h10C, h10E, h110;
    u8 b112, b113, b114;
    u8 idle;          /* 0x115, no action is being played */
    s16 ncommands;    /* 0x116, less 1 */
    u8 b118;          /* not 0: an enemy comes first */
    u8 b119, b11A;
    u8 broken;        /* 0x11B, a combo an enemy has broken into: 1 + the fighter, ... */
    u8 brokenTarget, resumes; /* ... its target, and that there is one */
    u8 kind, which;   /* 0x11E, of the action: 0: attack 0 to 2, 1: element */
    u16 h120;
    u8 b122, b123;
    s16 h124, h126;  /* the last member of the party, the number of the next monster */
    u8 b128[7];
    u8 b12F, b130, b131[3], b134, b135[3];
    s16 h138;         /* stamina that a combo can use: its own and what a status (w48 & 0x20000) gives */
    u8 b13A, b13B, b13C, b13D;
    s16 h13E;
    s16 h140;
    u8 b142, b143, b144, b145;
    s16 h146[3];      /* chances to hit, percent */
    s16 h14C[3];      /* [0]: and how far the combo has raised them */
    u8 b152[3], b155; /* last target of each, and who attacked last: the combo goes on if both are the same */
} Battle;

/* Loading a fighter while the battle goes on. */
typedef struct {
    u16 who;          /* a character, from 0x40 on a monster */
    u8 mode;          /* 0: whole party, 1: somebody else, 2: only another model */
    u8 count, slot;
    u8 running, step, done;
    s32 size;         /* 0x08 */
    void *models[3];  /* 0x0C */
    u8 list[3], next; /* 0x18 */
    void *weapons[3]; /* 0x1C */
    u8 kept, keptSlot, b2A, b2B, b2C; /* 0x28 */
} FighterLoad;

/* A place of the camera. */
typedef struct {
    u8 flags;         /* 1: look from the fighter to the target, 2: of an enemy */
    u8 angle;
    s16 distance;
    u8 pad4[4];
    u8 turn, b9;      /* how fast it goes round */
    u8 mark;          /* 1: at its middle */
    u8 off;
} CameraShot;
/* A sprite of the fonts. */
typedef struct {
    s16 x, y;
    u8 u, v;
    u16 clut;
    u8 w, h;
    u16 tpage;
} FontSprite;
typedef struct { s32 n; s32 offsets[1]; } TextArchive;
/* A font: for each letter the offset of a number of sprites. */
typedef struct { u16 h0, n; u8 pad4[8]; u16 offsets[1]; } Font;
/* A text that is typed out. */
typedef struct {
    u8 *next;         /* what is loaded next, ... */
    u8 *text;         /* 0x04, start */
    u8 *back;         /* ... and where it goes on after a name that has been put in */
    u16 *buffers[2];  /* 0x0C */
    u8 *shown;        /* 0x14, start of the page */
    u16 h18, h1A;     /* place in the video memory */
    u16 nloaded, h1E; /* 0x1C, letters */
    s16 x, y;         /* 0x20 */
    u8 loading, buffer, b26, inserted;
    u8 r, g, b, b2B;  /* 0x28 */
    u16 length;       /* 0x2C */
    s16 wait;         /* 0x2E, frames */
    u16 nwaits;
    u8 b32, b33, waits, b35, b36, b37; /* waits: 1: now, 2: done */
    u8 b38, b39, b3A, b3B;
    u16 h3C, h3E;     /* place of its window */
    u16 h40, h42;
} TextWindow;
/* A message that waits to be shown. */
typedef struct {
    u16 what;         /* item, from 0x200 on an element, ... */
    u16 who;          /* ... and character, from 0x40 on a monster, that the text names */
    u8 text, stage;   /* stage: 0: nothing, 1: wanted, 2: loads, 3: is shown */
    u8 b6, b7;
} Message;
typedef struct { u16 offset, h2, h4, h6; } TextEntry;
/* A window that opens and closes. */
typedef struct {
    s16 x, y, w, h;
    s16 nowW, nowH;
    u8 bC, done, closes, slow;
    s16 h10, h12;     /* place again */
    s16 h14, h16;     /* what is added, ... */
    s32 w18, w1C;     /* ... to this, * 4096 */
    u16 nsteps;       /* 0x20 */
    u8 speed, b23;
} BattleWindow;
typedef struct {
    u16 caught[0x20]; /* elements that traps of the party have caught, ... */
    u8 ncaught[0x20]; /* ... and how many of each */
    u16 h60[2];       /* element that the trap of the party (0), of the monsters (1) waits for */
    u8 b64[6], b6A[6]; /* for each monster: whose element it has caught and the place in the grid, ... */
    u16 h70[6];       /* ... the element */
    s16 h7C[2];
    u8 b80, b81;
    u8 b82, b83;
    u8 b84[8];        /* colors of the last elements */
    u8 n;             /* 0x8C */
    u8 b8D[7];
    u8 b94;
    u8 b95;           /* frames that the battle still waits */
    u8 b96, b97;
} FieldState;
typedef struct { u8 b[0x28]; } StatusTimers;
/* One action against one target, while it is worked out. "by": who acts, "to": the target. */
typedef struct {
    Element *element;
    Fighter *by, *to;
    Character *byChar, *toChar;    /* 0x0C, the same fighters */
    FighterStats *byStats, *toStats;
    StatusTimers *byTimers, *toTimers; /* 0x1C, turns until a status ends */
    s16 evade;        /* 0x24 */
    s16 ndefense, nmagicDefense;   /* how many random numbers are added up */
    s16 defense, magicDefense;     /* 0x2A */
    u8 b2E, b2F;
    u32 immune[2];    /* 0x30, status */
    u32 weak[2];      /* 0x38, status that comes twice as easily */
    u8 pad40[8];
    u32 byStatus[2];  /* 0x48 */
    u32 toStatus[2];  /* 0x50 */
    u32 w58, w5C;     /* what the target resists and what the weapon is good against */
    s16 nattack, nmagic;           /* 0x60 */
    s16 chance;       /* 0x64, to hit */
    s16 damage;       /* 0x66, -1: none possible */
    s16 power;        /* 0x68, of the attack or the levels up and down */
    s16 colors;       /* 0x6A, of element, target and field, 1000: neither good nor bad */
    u8 miss, n, who, target;       /* 0x6C */
    u8 resisted, critical, b72, b73;
    s16 h74, h76, h78, h7A, h7C;   /* damage step by step */
    s16 percent;      /* 0x7E, added at the end */
    u8 time;          /* 0x80, how long a status lasts */
    u8 works;
    u8 b82, b83[3];   /* b83: who else acts, 0xFF: nobody */
    u8 color, toColor;             /* 0x86, 0 to 5 */
    u8 b88[7], b8F[7], b96[7];     /* for each color: of the attack, of the target, of the field */
    u8 b9D, b9E, b9F;
    s16 attack, magic;             /* 0xA0 */
} BattleHit;
/* Status of a character, 0, 1: from the equipment, 2, 3: in this battle. */
typedef struct { u8 pad0[0xA8]; u32 w[4]; } CharacterStatus;
#define charStatus(c) (((CharacterStatus *)(c))->w)
/* A box of the display that opens. */
typedef struct {
    u16 x, y, w, h;
    u16 h8, hA;       /* size now * 256, ... */
    u16 hC, hE;       /* ... and what is added */
    u8 b10, b11, b12, b13;
} HudBox;

/* What an encounter consists of: the monsters and where the fighters stand at the start. */
typedef struct {
    u8 monsters[3];   /* kinds, 0xFF: none, ... */
    u8 counts[3];     /* ... and how many of each */
    u8 place[9];      /* low half: x, high half: z */
    u8 flags;         /* 0x0F, 1: the party is made of monsters, too (D_8007239C) */
    u8 b10;           /* a bit for each monster, ... */
    u8 angle[9];
    u8 b1A;
    u8 b1B;           /* ... the ones that cannot be chosen */
} Formation;
typedef struct { s16 h0, h2, h4, h6; } FighterBonus;

/* The bits of BattleChar.w14 one by one, and two of its fields together. */
typedef struct {
    u8 pad0[0x14];
    u32 dead : 1, f1 : 1, f2 : 1, f3 : 1, n : 6, f10 : 1, f11 : 1, eyes : 1, f13 : 2, f15 : 1, f16 : 15, low : 1; /* low: HP at most a quarter */
    u8 pad18[8];
    u32 w20, w24;     /* status in battle */
    u8 pad28[8];
} BattleCharBits;
#define charBits(i) (((BattleCharBits *)D_800DDD38)[i])
/* A command of the player that waits. */
typedef struct { u16 kind, which; } Command;

/* main EXE */
extern u8 D_8006EB5C;
extern u8 D_8007EAF8;
void func_80022128(u32 *ot, s32);
extern char D_8006400C[];        /* "Girl" */
extern s32 D_8006B234;           /* camera: how long it moves */
extern VECTOR D_8006EB68;        /* result of RotTrans */
extern u16 D_8006EBBE;           /* place in the world */
extern char D_800719B0[][16];    /* names of the characters */
extern u8 *D_800723E0;           /* small font */
s32 func_80022238(s32, s32 action);
void func_80029D70(s32, s32, void *);
u8 func_8002A040(s32);
void func_8002E2EC(s32, s32, s32, s32, s32);
void func_8002E430(s32, s32, s32, s32, s32);
u8 func_80032A08(s32);
void func_80033074(s32);
void func_80042928(s16 x, s16 y, Resource *font, s32 n, void *ot, s32 blend, s32 color);   /* draw a sprite of a font */
void func_8004A18C(u16 sound, s32 volume, s32, s32);
extern Actor *D_800723B4;
extern Actor *D_800723BC;
extern Actor *D_800723C4;
s32 func_80019690(s32 a, s32 b);             /* a random number from a to b */
void func_8002B34C(void);
void func_80033588(void *tim, s32 clutX, s32 clutY, s32 x, s32 y);
void *func_8003D704(void *, s32);
void func_80040928(Resource *);        /* take it out of the list */
void func_800424AC(Resource *, u32 type, u32 name, void *data);   /* make one here */
s32 func_800429B4(Resource *font, s32 n);
void modelSetClut(Model *, s32 x, s32 y);
void modelApplyUvAdd(Model *);
void *actorCreateAt(void *file, Actor *, void *);   /* make a character in this memory; returns what is behind it */
void actorFreeResources(Actor *);
void actorUpdateMatrices(Actor *);
void actorSaveOpenEyes(Actor *);
void actorMakeWeaponsAt(Actor *, void *mem, void *end); /* make the models of its weapons in this memory */
extern Controller D_8007E9E8[];  /* the controllers */
/* for actorSetDraw, ways to draw a character: mirrored, ... */
void actorDrawMirrored(Actor *, u32 *ot);
void actorDrawFading(Actor *, u32 *ot); /* ... while it fades */
extern char *D_800A0F00[3];      /* "GET_CASTER", "GET_TARGET", "GET_ACTOR" */
extern s32 D_800A32CC;           /* hand of the attack */
extern s8 D_800A32D0[];          /* for each light, how many tasks change it */
extern Resource *D_800A32D4;     /* files of the attack */
extern s32 D_800A32D8;           /* attack before this one, -1: none */
extern s32 D_800A32DC;           /* name of the generator that was started last */
extern SVECTOR D_800A32E8;       /* where the light for the shadows is */
extern s32 D_800A32F0;           /* how dark a shadow is */
extern s32 D_800A32F4;           /* name of the camera script that was started last */
extern CVECTOR D_800A32FC;       /* background color of the light, kept; cd: it is */
s32 func_80027684(s32 y, s32 x);
void func_80029D9C(void);                    /* stop with an error */
void func_80029DD8(char *fmt, ...);          /* print an error, stop */
void func_8002A200(void *data, s32 name);    /* start a generator */
void func_8002BB1C(Controller *, s32 small, s32 big);   /* rumble */
void func_800329B8(s32 name);                /* start a camera script, by name */
void func_80032D40(Resource *);              /* the same */
void func_8004A1DC(void *, s32, s32 pan, s32 volume);
void actorGetTexturePos(Actor *, s16 *x, s16 *y); /* place of its texture */
void actorSetDraw(Actor *, void *draw);
void actorResetDraw(Actor *);                /* draw it as usual */
void actorSetEyes(Actor *, s32 n);           /* eyes: 0 open */
void func_8009A9C0(SVECTOR *a, SVECTOR *b, SVECTOR *d);   /* d = b - a for angles, the short way round */
s16 *scriptVar(Actor *, s32 n);              /* variable of a script, 0x80: one for all */
u8 *func_8009AB14(Actor *);
void func_8009AB28(VECTOR *a, VECTOR *b, VECTOR *dir, s32 *dist);   /* on the ground */
void func_8009ABAC(VECTOR *a, VECTOR *b, VECTOR *dir, s32 *dist);   /* with the height */
void func_8009AC54(Actor *a, Actor *b, VECTOR *dir, s32 *dist, s16 point);   /* until they touch */
void func_8009AD74(Actor *a, Actor *b, VECTOR *pos, s16 point);      /* where they touch */
void func_8009AE10(Actor *, u32 side, VECTOR *pos);   /* 0: middle, 1 to 4: sides */
void func_8009AF54(s32 rx, s32 rz, s32 turn, s32 angle, VECTOR *);  /* point of an oval */
void *actorTaskStart(Actor *, void *func);   /* start a task */
void actorTaskEnd(void *task);               /* end it */
void *actorTaskNext(void *prev, void *func); /* next task with this function */
extern Resource *D_8006AF54;     /* model that is being loaded */
extern SVECTOR D_8006B214;       /* camera: where it is ... */
extern SVECTOR D_8006B21C;       /* ... and what it looks at */
extern u16 D_8006B22C;           /* its roll */
extern u8 D_8006B30C;            /* fog is on */
extern u8 D_8006B440;            /* the Time Shifter works at this moment */
extern s16 D_8006B476;           /* how many calls use the big stack */
extern s8 D_8006B47C;            /* a frame takes at least so many vertical blanks, ... */
extern s8 D_8006B47D;            /* ... for this one so many are left */
extern u8 D_80043A20[];          /* top of the big stack */
extern s32 D_800A1204;           /* depth is shifted by this for the ordering table */
extern s32 D_800A125C;
extern u8 D_803483BC;
void func_8001C244(CVECTOR *dst, CVECTOR *a, CVECTOR *b);   /* a * b, 0x80 is 1 */
void func_80029AA4(s32 n, u8 *digits, s32 max, s32, s32);  /* digits[0]: how many, then the lowest first */
void func_8002BC6C(void);
void func_8002CA14(s32 name);                /* stop the generators with this name */
void func_8002CA80(s32 name);                /* let them go on */
void func_8002E660(s32 n);                   /* load the program of effect n */
void func_800318BC(void);                    /* set the camera */
void func_800324F0(Actor *, s32 n, SVECTOR *pos, MATRIX *);   /* place of a part of it */
void func_80032D78(s32);
void func_80032E60(SVECTOR *from, SVECTOR *at, s32, s32 speed);   /* move the camera */
Particle *func_80034024(ParticleGen *);      /* make a particle */
void func_8003B210(void *task);              /* run it now */
void func_8003BC80(s32);
void func_8003F940(s32 name, s32, s32, s32);
void func_8004A87C(s32 song, s32 frames, s32 volume);
void actorFreeShadowCopy(Actor *);

extern u8 D_8006B238;            /* the files of an attack are in memory */
extern CVECTOR D_800A1244;       /* for drawing: color, cd: flags, ... */
extern u16 D_800A1228;           /* ... texture page */
extern s32 D_800A32E0;
extern u8 D_803507C0;            /* outside a console's 2 MB: only a development machine has memory there */
void func_800205B0(Actor *, void *data, s32 count, u32 *ot);   /* POLY_FT3 */
void func_8002096C(Actor *, void *data, s32 count, u32 *ot);   /* POLY_FT4 */
void func_80029CEC(Resource *, s32, s32 file);
char *func_80044A88(s32 file);               /* its name on the PC */
void func_80041EAC(Resource *, u32 name);    /* give it another name */
s16 *boneListParents(Actor *, s16 bone, s16 *n); /* the bones from the root to this one */
void boneListPose(Actor *, s16 n, s16 *bones, s16 time);    /* pose at this time */
void boneListMatrices(Actor *, s16 n, s16 *bones); /* their matrices */
void boneListWorldMatrices(Actor *, s16 n, s16 *bones, s16 frames); /* where it was then */
void actorSetMoreMotions(Actor *, void *motions);
void actorClearMoreMotions(Actor *);         /* back to its own motions */
void func_8009A8BC(s32 t, SVECTOR *p, SVECTOR *);   /* point of a smooth curve near three */
void listInsert(void *after, void *node);    /* put into a list */
void listRemove(void *node);                 /* take out of it */

/* battle program */
extern u16 D_800D8688;           /* how far the ground goes back in the ordering table */
extern u8 D_800D868C;            /* 1: keep the numbers on the screen, one below the other */
extern ShownValue *D_800D8690;
extern Resource *D_800D8694;
extern u8 D_800D8698;
extern s16 D_800D9AA8;           /* for drawing the ground: as D_800D8688, ... */
extern s16 D_800D9AAA;           /* ... half transparent, ... */
extern s16 D_800D9AAC;           /* ... how, ... */
extern s32 D_800D9AB0;           /* ... color (CVECTOR) */
extern BattleChar D_800D9AB8;    /* a caster that is no character, ... */
extern BattleChar D_800D9AE8;    /* ... and a target */
extern u8 D_800D9B18;            /* number of the first bit in BattleChar.b2F */
extern s32 D_800D9B1C;           /* keeps D_800A125C */
extern Resource *D_800DDF38;
extern u8 D_800D869C[];          /* corners of a shadow, 8 for each place of the light; [7]: how many */
extern RECT D_800D9B20;          /* TIM rectangles to blend, ... */
extern RECT D_800D9B28;
extern DVECTOR D_800D9B30;       /* ... and where to */
extern s32 D_800D9C70;           /* the damage of this hit has been worked out */
extern TrailNode *D_800D86F4;    /* memory for the trails: 400 nodes */
extern Resource *D_800D86F8;     /* more files, packed inside those of the attack */
extern BattleChar *D_800D86FC;   /* targets of the last four hits, 9 each: copies, ... */
extern BattleChar *D_800D9BE0[4 * 9];   /* ... the originals, ... */
extern s32 D_800D9B48[4];        /* ... and how many */
extern s32 D_800D9C78;           /* hit that the scripts are at, ... */
extern s32 D_800D9C7C;           /* ... and the next one to fill */
extern TrailList D_800D9B38;     /* free nodes */
extern FileLoad D_800D9B58[];
extern s32 D_800D9BD8;           /* file of the attack */
extern BattleCharFunc D_800D9C74;   /* keeps D_8006B1F8 */
extern u8 D_800DDAA8;
void func_800B66C4(Actor *, void *data, s32 count, u32 *ot);   /* POLY_FT3 */
void func_800B6940(Actor *, void *data, s32 count, u32 *ot);
void func_800B6BE4(Actor *, void *data, s32 count, u32 *ot);   /* POLY_FT4 */
void func_800B6EDC(Actor *, void *data, s32 count, u32 *ot);

extern u8 D_800D8C55, D_800D8C56, D_800D8C57, D_800D8C58;   /* steps of an order */
extern u8 D_800D9048;
extern s32 D_800D8B40[], D_800D8B80[];       /* places on the ground, x and z */
extern u16 D_800D8AF8[][3];
extern u16 D_800D8B0A;
extern u16 D_800D8D3C[];                     /* a bit for each fighter */
extern u8 D_800D9C80;
extern s16 D_800D9C82;                       /* how far a monster is below the party */
extern struct { u16 hp, max; } D_800D9C84;                   /* HP kept while a fighter changes, most HP */
extern s32 D_800D9C88;
extern u8 D_800D9C8C;
extern u32 *D_800D9C90, *D_800D9C94, *D_800D9C98;   /* files: tables, model, weapon */
extern s32 D_800D9CA8[4];                    /* sprites of the marker */
extern u8 D_800D8A7C[];                   /* colors of frames */
extern u8 D_800D8A8C[];                      /* font for each color of an element */
extern u8 D_800D8AB0[];                      /* bit of a color to its number */
extern SVECTOR *D_800D8C88[];                /* corners of the marker */
extern u8 D_800D8C98[];                      /* "all", ... */
extern u8 D_800D8CC8[], D_800D8CD0[];
extern u8 D_800D8CD8[];                      /* widths of the glyphs from 90 on */
extern u32 D_800D8D5C[];                     /* a bit for each status */
extern u8 D_800D8DDC[];                      /* letter to glyph */
extern void (*D_800D8EB4[])(s32);            /* what a button does: stage of the menu * 4 + line */
extern CameraShot *D_800D8F6C[4];
extern s32 D_800D8F84, D_800D8F88;
extern u8 D_800D8F8C;                        /* target the camera looks at */
extern u8 D_800D8F8D asm("D_800D8F8C + 1");  /* the menu waits for an enemy */
extern u8 D_800D947A;
extern u8 D_800D9CB8[0x10];
extern u16 *D_800D9CD8[], *D_800D9D18[], *D_800D9D58[], *D_800D9D98[], *D_800D9DA8[], *D_800D9DB8[];   /* text drawn into memory */
extern u8 D_800DA608[];                      /* digits of a number, 0xFF: nothing */
extern u16 D_800DA616;                       /* fighters that can be chosen, as bits */
extern u8 D_800DA618[3];                     /* the button: 1 right, 2 down, 3 left, 4 up, 5 yes, 6 no, ... */
extern u8 D_800DA6F1;                        /* buttons work */
extern HudBox D_800DA728[];
extern u32 D_800DA6C8[2];                    /* ordering table of the display */
extern s32 D_800DA6F4;                       /* its packets that change: 2 * 0x4B0, ... */
extern s32 D_800DAAE8;                       /* ... and the others: 2 * 0x2580 */
extern s32 D_800D92E4, D_800D92E8;           /* the halves in use */
extern u8 *D_800DA9B0, *D_800DABD0;          /* next free ones */
extern RECT D_800DABC8, D_800DDD28;          /* the frame buffers: shown, drawn */
extern s32 D_800DAF18, D_800DDBC0;
extern s32 D_800DAE08[];                     /* fonts of the display */
extern u8 D_800DAE54;                        /* D_800DAAE8 is there */
extern s16 D_800DAC28;
extern u8 D_800DA970[12];                    /* the field: colors of the last three elements, 4 steps of moving for each, ... */
extern u8 D_800DAAF8[12];                    /* ... and what is to come in */
extern u8 D_800DA5E4[];                      /* top of the stack for the display */
extern u16 D_800D8B1C, D_800D8B1E;           /* place of the menu */
extern s16 D_800D8F90[], D_800D8F98[];
extern u32 D_800D8FBC[];                     /* colors of the three attacks for each stamina */
extern s16 D_800D903C[];
extern s32 D_800D9044;
extern u8 D_800D904C;
extern s16 D_800D9050[];                     /* the list slides in: place, 0: end, ... */
extern u8 D_800D90F0[];                      /* ... sprite, ... */
extern u16 D_800D9150[];                     /* ... part behind it that has to be kept */
extern u8 D_800D91F0[];
extern u8 D_800D9240[];
extern s32 D_800D9244;
extern u8 D_800D9248;
extern u16 D_800D924C[], D_800D9258[];       /* corners of the shapes for the attacks, ... */
extern u8 D_800D927C[];                      /* ... and colors, 0x7F: blinks */
extern u8 D_800D92A0;
extern u16 D_800D92A2;
extern u8 D_800D92E0;
extern u32 D_800D9DC8[4];                    /* colors of the four lines of the menu */
extern u16 D_800DDBA8;                       /* place in the grid */
extern u8 D_800DDC96;                        /* who acts */
extern u8 D_800DAA50;
extern Resource *D_800DAB08[];                     /* fonts */
extern u8 D_800DABD8[];                      /* windows: 0: none, 1: opens or closes, 2: open */
extern BattleWindow D_800DAC50[5];           /* 3, 4: for text */
extern TextWindow D_800DAA58[2];
extern Message D_800DA648[16], *D_800DABD4;
extern u8 D_800DDF4C, D_800DDD32;            /* message that is shown, next free one */
extern u8 *D_800DA6D0;                       /* the texts */
extern u16 D_800DA5F8;
extern s16 D_800DA5FA;
extern u8 D_800DDEEE;                        /* L2 and R2 change the speed */
extern s32 D_800D92D8;
extern u8 D_800D92DC;
extern u8 D_800D92A4[][3];                   /* colors of text */
extern u8 D_800D92BC[][4];
extern u8 D_800D92E1;
extern u8 D_800D92F1;                        /* frames until the battle ends */
extern s32 D_800D92F4[2], D_800D92FC[2], D_800D9304[2]; /* what every vertical blank calls */
extern u8 D_800D9428;
extern u8 D_800DAEDC;
extern u8 D_800DDD31;
extern s32 D_800DDC20;
extern s32 D_800A32E0;
extern FieldState D_800DA9B8;
extern BattleHit D_800DDC28;
extern u8 D_800DAA38;
extern s16 D_800D8BC8[], D_800D8BD0[];       /* combo: limit of the chance to hit and how it gets there, percent */
extern u8 D_800D8BD8[];                      /* how long each timer runs */
extern u8 D_800D8C0C[];                      /* timer of each status, 32 for each word */
extern u32 D_800D8C4C[];                     /* status that ends by itself */
extern s8 D_800D930C[];                      /* luck, percent, 16 for each kind of weapon, the last one is a critical hit */
extern u8 D_800D940C[];                      /* the opposite color */
extern u16 D_800D9414[];                     /* power for each number of colors on its side */
extern s16 D_800DDF50[];
extern u8 D_800D8AD4[];                      /* sprites of the field */
extern u8 D_800D9464[], D_800D946C[];
extern struct { s16 left; u8 which; } D_800D9474;
extern u8 D_800D9476 asm("D_800D9474 + 2");
extern u8 D_800DA611;
extern u8 D_800DDBCE;                        /* color of the whole field, 0: mixed */
extern u8 D_8006EAC8[][32];
extern u16 D_8007104E;
/* The panels of the party. */
extern u8 D_800DABDE;
extern s32 D_800DDF70[], D_800DDF90[];       /* colors of the HP, status that is shown */
extern s16 D_800DDF60[], D_800DDF68[];       /* HP, most HP */
extern s32 D_800D944C[];                     /* status for each sign */
extern u8 D_800D942C[], D_800D9434[];
extern u16 D_800D8B0C, D_800D8B0E;           /* places in the panel: stamina, ... */
extern u16 D_800D8B10, D_800D8B12;           /* ... HP, ... */
extern u16 D_800D8B14, D_800D8B16;           /* ... grid, ... */
extern u16 D_800D8B18, D_800D8B1A;           /* ... name, ... */
extern u16 D_800D8B20, D_800D8B22;           /* ... level */
extern s32 D_8006B3FC;
extern u8 D_800D8A74[];                      /* a sound for each color */
extern s32 D_80071C78;                       /* D_8006EBC8.w30B0, 1: the menu remembers the line, 2 and 3: goes to the best attack */
extern s32 D_800DDFA0;
extern u8 D_800DDFA8;                        /* target of the combo while the element grid is open, ... */
extern u16 D_800DDFAA;                       /* ... and as bits */
extern u16 D_800DDFAC;                       /* the chosen element */
extern u8 D_800DDFD1;                        /* 1: go to another character */
extern u8 D_800D92EC, D_800D92F0, D_800D9480;
extern s32 D_8007ED68;                       /* name of a camera script */
extern u8 D_8006B456;                        /* for tests: elements are not used up */
/* Settings for tests. */
typedef struct {
    u8 b0, b1, b2, b3;
    u16 element;      /* in place of the chosen one */
    u8 pad6[0x7E];
    u8 b84;           /* not 0: neither music nor camera (D_800DAEDC) */
    u8 party[3];      /* 0x85, characters, 0xFF: as usual */
    u8 monsters[3];   /* 0xFF: as usual, 0xFE: none */
    u8 counts[3];
    u8 b8E[3];
    u8 pad91[3];
} BattleTest;
extern BattleTest D_800DAE58;
/* The list window: the monsters that can be chosen. */
typedef struct { s16 file, known; } MonsterForm;
extern MonsterForm D_800D8700[0x100];
extern u8 *D_800DDFB0, *D_800DDFB4, *D_800DDFB8; /* codes of its text, lengths of the lines, monster of each */
extern s16 D_800D9482, D_800D9484, D_800D9486; /* column, line, first line */
extern u8 D_800D9488;                        /* how many */
extern s16 D_800DDFC0;                       /* most lines above */
extern u8 D_800DDFAE;                        /* the character */
/* Of single elements. */
extern u16 D_800D955C[];                     /* percent of the HP with which one gets up again */
extern s32 D_800D957C[];
extern u8 D_800D9594;
extern u16 D_800D95AC[];                     /* techs, 3 for each form of Pip */
extern u8 D_800D95D0[];                      /* kind of weapon of each form */
extern u8 D_800D95D6;
extern u8 D_800DDFC8;
extern u8 D_800DDFC9 asm("D_800DDFC8 + 1");
extern u16 D_800DDFCA;
extern u8 D_800DDFCC;
extern u8 D_800DAD08[3][8 * 10];             /* place in Character.h40 of each place in the grid */
extern u16 D_800DAC18[];                     /* what has been stolen, 0x8000: of the second list */
extern u8 D_8006EBB0[];
extern s32 D_8006EBB8;
extern struct Unk76698 { u8 pad0[0x176]; s16 h176; } D_80076698;
extern ScriptFile *D_800DDB5C;
extern Resource *D_800DADF8;                       /* a font */
extern u8 D_800DDFA4[];                      /* places in the grids of the partners */
extern u8 D_800DDFA7;
extern u8 D_800DDC94;
extern u8 D_800DDAA9;                        /* how many casters */
void func_800458F4(void);
extern u8 D_8006EAC0;                        /* of the battle: 0x80: brings a star */
extern u8 D_8006EB5D;
extern u8 D_8006EB78[];
extern s32 D_8006EB08, D_8006EB0C;
extern u16 D_8006EBBE;                       /* the kind of battle */
extern u8 D_8006EBC1;                        /* its end: 0: won, 1: lost, 2: escaped */
extern u8 D_8007239C[];                      /* the party when it is made of monsters, chosen in ov_monmenu */
extern s16 D_8007EDF8, D_8007EDFA;
void func_8001AB08(s32);
s32 func_8001AB50(void);
void func_8002B3D4(void *);
void func_803412F0(void);
extern u8 D_800DAC48;
extern u32 D_800DAEF0;                       /* frames */
extern char D_800DDB38[][12];                /* names of the three combined elements */
extern u8 D_800DDD30;
extern u8 D_800DA5F0;
extern u8 D_800DA612[3];                     /* the characters of the party, 0xFF: none */
extern BattleAction D_800DA61C;
extern Resource *D_800DA620;                       /* the font */
extern Resource *D_800DA6D8[];
extern s16 D_800DA6EE;
extern u8 D_800DA6F0;                        /* how many fighters, ... */
extern u8 D_800DA718[10];                    /* ... and which */
extern Formation D_800DA6F8;
extern u16 D_800DA790[3][8 * 10];            /* grids at the start */
extern FighterLoad D_800DA980;
extern u8 D_800DABE0;
extern Battle D_800DAF20;
extern Fighter D_800DB078[10];
extern FighterStates D_800DB1E4[10];
extern BattleScripts *D_800DDB30;
extern u8 D_800DDB60[];                      /* the casters, 0xFF: end */
extern FighterBonus D_800DDBD0[];
extern u8 D_800DDFD0;
extern u16 D_800DDFCE;                       /* element of the action */
extern struct { void (*f)(void); } D_800D948C[]; /* what elements do; the attack is 0 */
extern u8 D_800DA6EC;
extern u8 D_800DAE55;                        /* only elements of this color do damage to monsters, 0: all */
extern s32 D_800D95D8[];                     /* status that locks each color */
/* The scripts. */
extern u8 D_800D9624[];                      /* length of each command; 0: it goes on by itself */
extern u16 (*D_800D970C[])(s32 me, u8 *op);  /* the commands: what is added to pc, 0x7FFF: end */
extern s32 D_800D9AA0;
extern u32 D_800DDFD8;                       /* script that runs, ... */
extern s32 D_800DDFDC;                       /* ... and how many commands it can still do in this frame */
extern s32 D_800D95F4;
extern u8 D_800D95F8;
extern s16 D_800D9608, D_800D960A, D_800D960C, D_800D960E, D_800D9610, D_800D9612; /* colors that Pip needs to change */
extern u8 D_800D9614[];                      /* the colors of the Chrono Cross in the right order */
extern u8 D_800D961C[];                      /* another one that spoils it, for each color */
extern u8 D_800DDFE8[];                      /* who was hit */
extern u16 D_800DDBC4;                       /* the fighters at the start, as bits */
extern u16 D_800723F8[];                     /* monsters that went down, by the color of the element */
extern u16 D_8006EBB4;                       /* monsters that are down, as bits */
extern u8 D_8006EBBC;
extern TextEntry *D_800DAAE0;                /* texts of the scripts */
extern s16 D_800D8BC0[];                     /* combo: steps for each attack */
extern FileLoad D_800DDCD0[];
extern BattleChar D_800DDD38[9];
extern Element *D_800DDEF0;
extern Command D_800DDEF8[16];          /* commands that wait; kind also has bit 15 */
extern u16 D_800DDF40;                       /* the fighters that take part, as bits */
extern s16 D_800DDF48;
extern char D_80355D44[];                    /* outside a console's memory, as D_803507C0 */

/* functions */
void func_800A3E3C(Ground *g, u32 *ot);
void func_800A40F4(SVECTOR *v, u16 n, ModelFT3 *f, u32 *ot);
void func_800A4354(SVECTOR *v, u16 n, ModelGT3 *f, u32 *ot);
void func_800A45E0(SVECTOR *v, u16 n, ModelGT3 *f, u32 *ot);
void func_800A487C(SVECTOR *v, u16 n, ModelFT3 *f, u32 *ot);
void func_800A4ADC(GroundCell *cells, u32 *ot, s16 *box);
void func_800A5C90(GroundCell *cells, u32 *ot, s16 *box);
void func_800A7018(GroundCell *cells, u32 *ot, s16 *box);
void func_800A77FC(GroundCell *cells, u32 *ot, s16 *box);
void func_800A8048(Ground *g);
Ground *func_800A80B8(Model *s, s32 h);
void func_800A82C4(SVECTOR *v, u16 n, ModelFT4 *f, GroundCell *o);
void func_800A852C(SVECTOR *v, u16 n, ModelGT4 *f, GroundCell *o);
void func_800A94F4(ShownValue *n);
void func_800A9560(ShownValue *p);
s32 func_800A959C(BattleChar *c, DVECTOR *o, s32 len);
void func_800A9838(BattleChar *c);
void func_800A9A98(BattleChar *c);
void func_800A9AE4(BattleChar *c);
void func_800A9B0C(Particle *a);
void func_800A9BF0(Particle *a);
void func_800A9D10(void);
void func_800A9D9C(void);
s32 func_800A9E1C(void);
void func_800A9E6C(Actor *a, s32 enemy);
void func_800A9F54(BattleChar *a, BattleChar *b, s32 speed);
void func_800AA188(void);
void func_800AA1CC(void);
void func_800AA204(void);
void func_800AA380(void);
void func_800AA544(void);
void func_800AA698(void);
void func_800AA7BC(void);
void func_800AA94C(void);
void shadowOnGround(SVECTOR *a, SVECTOR *b, SVECTOR *o);
void shadowDrawSideSmall(Actor *ob, u32 *ot, SVECTOR *middle, SVECTOR *q);
void shadowDrawSideBig(Actor *ob, u32 *ot, SVECTOR *middle, SVECTOR *q);
s32 scriptWaitFrame(Actor *a);
s32 scriptMirror(Actor *a);
s32 scriptMirrorOff(Actor *a);
void debugStopped(char *what, char *by);
void stopMove(Actor *a, char *by);
void reportHop(Actor *a, char *by);
void stopOvalMove(Actor *a, char *by);
void stopRotation(Actor *a, char *by);
void moveStart(Actor *a, s32 time, SVECTOR *to);
s32 MoveT(Actor *a);
s32 MoveS(Actor *a);
s32 PosMoveT(Actor *a);
s32 VecMoveT(Actor *a);
s32 scriptNop0E(void);
s32 scriptGetMoveDir(Actor *a);
s32 scriptNop10(void);
s32 kz_OvalMoveS(Actor *a);
s32 kz_GetStandPos(Actor *a);
s32 kz_GetPos(Actor *a);
s32 scriptSetPos(Actor *a);
s32 kz_GetApproachPos(Actor *a);
s32 kz_GetApproachPos2(Actor *a);
s32 kz_GetELPos(Actor *a);
s32 kz_GetRaitoPos(Actor *a);
s32 kz_GetLenPos(Actor *a);
s32 kz_GetKabuShockPos(Actor *a);
s32 HopT(Actor *a);
s32 scriptHopUp(Actor *a);
s32 scriptHopDown(Actor *a);
s32 scriptGetRot(Actor *a);
s32 scriptSetRot(Actor *a);
s32 Rot(Actor *a);
s32 scriptBoneRot(Actor *a);
s32 scriptBoneSpin(Actor *a);
void pitchStart(Actor *a, s16 time, s16 to, s16 unlock);
void pitchStop(Actor *a);
s32 PitchDown(Actor *a);
s32 scriptPitchBack(Actor *a);
s32 scriptPitchToPos(Actor *a);
s32 Look(Actor *a);
s32 LookPos(Actor *a);
s32 kz_RetMoveT(Actor *a);
s32 scriptNop14(void);
s32 kz_FaceLockOn(Actor *a);
s32 scriptFaceLockOff(Actor *a);
s32 Kz_GeAttackData(Actor *a);
s32 Kz_GetHokanFrame(Actor *a);
s32 scriptNop87(void);
s32 kz_GetCommon(Actor *a);
s32 kz_GetHitType(Actor *a);
s32 kz_GetDeath(Actor *a);
s32 kz_GetStatusL(Actor *a);
s32 kz_GetStatusH(Actor *a);
s32 kz_GetBtStatus0(Actor *a);
s32 kz_GetBtStatus1(Actor *a);
s32 kz_GetBtStatus2(Actor *a);
s32 kz_GetBtStatus3(Actor *a);
s32 kz_GetAttrib(Actor *a);
s32 kz_GetMonBit(Actor *a);
s32 kz_GetOption(Actor *a);
s32 kz_Erase(Actor *a);
s32 scriptGetSignal(Actor *a);
s32 scriptSetSignal(Actor *a);
s32 kz_GetModelNum(Actor *a);
s32 kz_GetPnum(Actor *a);
s32 kz_GetNumberTarget(Actor *a);
s32 kz_CheckEquipGrandorion(Actor *a);
s32 kz_CheckEquipBraveShield(Actor *a);
s32 kz_CheckEquipBraveGoods(Actor *a);
s32 kz_GetBeta(Actor *a);
s32 scriptPartBlink(Actor *a);
s32 scriptPartBlinkOff(Actor *a);
s32 scriptShowWeapon(Actor *a);
s32 scriptHideWeapon(Actor *a);
s32 scriptColor(Actor *a);
s32 scriptBlend(Actor *a);
s32 scriptTexturePos(Actor *a);
s32 scriptClutPos(Actor *a);
s32 scriptShadowOn(Actor *a);
s32 scriptShadowOff(Actor *a);
s32 kz_CallDamage(Actor *a);
s32 kz_CallDamageTarget(void);
s32 kz_ChgEye(Actor *a);
s32 kz_BlinkOn(Actor *a);
s32 scriptBlinkOff(Actor *a);
s32 scriptCamera(Actor *a);
s32 scriptCameraStop(void);
s32 scriptGenerator(Actor *a);
s32 scriptGeneratorAlways(Actor *a);
s32 scriptGeneratorForget(void);
s32 scriptScreenColor(Actor *a);
s32 scriptColorFade(Actor *a);
s32 scriptMeshColorFade(Actor *a);
s32 kz_SoftFadeRGB(Actor *a);
void softFadeStop(Actor *a);
s32 kz_LightPosEL(Actor *a);
s32 scriptLightPos(Actor *a);
s32 scriptLight(Actor *a);
s32 scriptKeepBackColor(void);
s32 scriptRestoreBackColor(void);
s32 scriptBackColor(Actor *a);
s32 kz_DisElemMotion(Actor *a);
s32 kz_EnaElemMotion(Actor *a);
s32 scriptScale(Actor *a);
s32 scriptBoneScale(Actor *a);
s32 scriptBoneScaleReset(Actor *a);
s32 scriptSoundAt(Actor *a);
s32 scriptNop34(void);
s32 scriptSound(Actor *a);
s32 scriptTakeCaster(Actor *a);
s32 scriptTakeTarget(Actor *a);
s32 scriptTakeTargets(Actor *a);
s32 scriptWaitTaken(Actor *a);
s32 scriptGetCasterVar(Actor *a);
s32 scriptGetTargetVar(Actor *a);
s32 scriptSetCasterVar(Actor *a);
s32 scriptSetTargetVar(Actor *a);
s32 kz_CallDamTarget(Actor *a);
s32 kz_CallDamTargetAll(Actor *a);
s32 scriptRumble(Actor *a);
s32 kz_LinkEid(Actor *a);
s32 scriptSwapPicture1(Actor *a);
s32 scriptSwapPicture2(Actor *a);
s32 kz_TimRectTo(Actor *a);
s32 scriptSwapPictures(Actor *a);
TrailNode *Kz_afImgProcCreate(Actor *a, s32 i, void *draw);
void func_800B4280(TrailNode *p);
void func_800B42B8(Actor *a);
void func_800B4434(Actor *a, s32 hand);
s32 func_800B4448(Actor *a, s32 hand);
s32 func_800B4614(Actor *a, s32 hand);
s32 scriptTrailOn0(Actor *a);
s32 scriptTrailOn1(Actor *a);
s32 scriptTrailOff0(Actor *a);
s32 scriptTrailOff1(Actor *a);
s32 func_800B4D98(CVECTOR *c, s32 *fade);
void func_800B4E88(TrailNode *e);
s32 scriptTrailColors(Actor *a);
s32 scriptTrailBlend(Actor *a);
s32 scriptTrailFade(Actor *a);
s32 func_800B5474(void);
BattleChar *func_800B54D0(Actor *a);
BattleChar *func_800B5550(Actor *a);
BattleChar *func_800B55D0(Actor *a);
BattleChar *func_800B5624(Actor *a, s32 first);
void func_800B56BC(void);
void func_800B56FC(void);
void func_800B5710(void);
void func_800B572C(void);
void func_800B582C(void);
void Kz_ActionRead(void);
void func_800B59D0(void);
void func_800B5A64(void);
s32 func_800B5AD4(s32 x);
void Kz_resourceOpenExec(Resource *p);
void Kz_ActionStart(void);
void func_800B600C(void);
void func_800B6088(void);
void func_800B6188(void);
BattleChar *func_800B6194(s32 i);
void func_800B61EC(Actor *a, u32 *ot);
void func_800B63B4(Actor *a, u32 *ot);
s32 func_800B7210(void);
void func_800B72D8(s32 n, u8 a1);
void func_800B738C(void);
void func_800B7898(void);
void func_800B8070(void);
void func_800B81EC(void);
void func_800B829C(void);
void func_800B82CC(void);
void func_800B8614(u8 n);
void func_800B89BC(u8 n);
void func_800B8AC4(u8 n);
void func_800B8BD8(u8 *p, u8 how);
void func_800B8C98(u8 n);
void func_800B8D74(void);
u8 func_800B918C(void);
u8 func_800B9248(void);
u8 func_800B95A0(void);
void func_800B98A8(void);
void func_800B9DA0(void);
void func_800B9FB4(void);
void func_800BA2C8(void);
BattleChar *func_800BA3B0(s32 i);
BattleChar *func_800BA418(s32 i);
BattleChar *func_800BA480(s32 i);
BattleAction *func_800BA4E8(void);
BattleAction *func_800BA4F4(void);
void func_800BA54C(u8 a, u8 b);
void func_800BA6EC(u8 n, VECTOR *to);
void func_800BA780(void);
s32 func_800BA89C(u8 from, u8 dir, u8 kind);
BattleChar *func_800BAC18(u8 i);
u8 func_800BAC48(u8 from, u8 dir, u8 kind);
void func_800BB01C(u8 from, s32 kind, u8 dir);
u8 func_800BB320(u8 kind, s32 b, u8 last, u8 show);
void func_800BB720(MATRIX *m);
void func_800BB948(void);
s16 func_800BBF74(void);
void func_800BC130(s16 x, s16 y, s16 w, s16 h, u8 color);
void func_800BC274(s32 x, s32 y, s32 w, s32 h);
void func_800BC368(u8 i);
void func_800BC3A0(s16 x, s16 y, s32 n, s32 a3, s32 color);
void func_800BC3F8(s16 x, s16 y, s32 n, s32 a3, s32 color);
void func_800BC450(s16 x, s16 y, s32 n, s32 a3, s32 color);
void func_800BC4A0(s16 x, s16 y, s32 n);
void func_800BC4F8(s16 x, s16 y, s32 n, s32 color);
u16 func_800BC54C(u8 i);
u16 func_800BC56C(u8 i);
u16 func_800BC594(u16 m, u8 i);
u32 func_800BC5B4(u8 i);
u32 func_800BC5D4(u8 i);
u32 func_800BC5F4(u32 m, u8 i);
void func_800BC614(u32 n);
void func_800BC6C4(s32 sound);
u32 func_800BC744(u32 *p);
void func_800BC77C(void);
char *func_800BC8DC(s32 kind, s32 n);
void func_800BC940(u8 who, u8 n, u8 monster, u8 number);
void func_800BCC7C(void);
void func_800BCC84(void);
void func_800BCD44(void);
void func_800BCD6C(void);
void func_800BD2BC(u8 n);
void func_800BD414(void);
void func_800BD548(void);
void func_800BD598(void);
void func_800BD780(void);
void func_800BD980(s32 letter, s32 shift, u16 *dst);
u8 func_800BDACC(s32 str, u16 *a, u16 *b, s32 y, u8 name, u16 *c, u16 *d, u16 *e, u16 *f);
void func_800BDD54(s32 str, u16 *a, u16 *b, s32 y, u8 name, u16 *c, u16 *d, u16 *e, u16 *f);
u8 func_800BDD98(s32 str, u16 *a, u16 *b, s32 y, u8 name, u16 *c);
void func_800BDDE8(void);
void func_800BE098(void);
void func_800BE51C(u32 status, s32 side);
void func_800BE630(void);
void func_800BE688(void);
void func_800BE6E0(u8 menu);
void func_800BEBEC(void);
void func_800BED70(void);
void func_800BEEEC(u8 player);
void func_800BF078(s32 n, u8 now);
void func_800BF4A8(void);
void func_800BF578(u8 n);
void func_800BF5EC(void);
void func_800BF660(s32 n);
void func_800BF714(void);
void func_800BFA80();
void func_800BFBA0(void);
void func_800C011C(s32 n);
void func_800C04D4(void);
void func_800C07D0(void);
void func_800C0A18(void);
void func_800C0B7C(s16 x, s16 y, u8 which, u8 b, u8 done);
void func_800C0D94(void);
void func_800C0EE4(u8 first);
void func_800C1058(void);
void func_800C1228(void);
void func_800C14F8(s16 x, s16 y, s32 font, s32 n, s32 semi, s32 color, u8 small);
void func_800C1944(void);
void func_800C1988(void);
void func_800C19E8(s16 x, s16 y, u16 w, s16 h, u8 color);
void func_800C1B34(u8 n);
void func_800C1BA0(s16 x, s16 y, u16 w, s16 h);
void func_800C1D08(s16 x, s16 y, u16 w, s16 h);
void func_800C1E80(void);
void func_800C1FC4(s32 i, TextWindow *p, s32 lo, s32 hi);
void func_800C2044(void);
void func_800C2114(void);
void func_800C21D8(s16 x, s16 y, u8 u, u8 v, u8 c);
void func_800C23D4(s16 x, s16 y, u8 u, u8 v, u8 c);
void func_800C25D0(void);
void func_800C2BE0(void);
void func_800C303C(u8 i, s16 x, s16 y, u16 w, u16 h, s32 a6, s32 a7, u8 t, u8 u);
void func_800C3188(s32 a, u8 b);
POLY_FT4 *func_800C3250(void);
void func_800C32E0(s16 x, s16 y, s16 w, s16 h);
void func_800C333C(u16 x, u16 y, u16 w, u16 h);
void func_800C3A48(void);
void func_800C3AFC(void);
void func_800C3B80(void);
void func_800C3D98(void);
void func_800C3E60(void);
void func_800C3F5C(void);
s32 func_800C421C(void);
void func_800C4500(void);
void func_800C476C(void);
void func_800C47C8(void);
void func_800C4810(void);
void func_800C483C(void);
void func_800C4868(void);
void func_800C4894(void);
void func_800C4908(void);
void func_800C4968(void);
void func_800C49AC(void);
void func_800C4A68(void);
u8 func_800C4D08(void);
void func_800C4D68(void);
void func_800C4DB0(void);
void func_800C4DE8(s32 a);
void func_800C50AC(u8 a);
void func_800C52F8(void);
void func_800C542C(void);
void func_800C5658(void);
void func_800C5964(void);
void func_800C598C(void);
void func_800C5ACC(void);
void func_800C5CC4(void);
void func_800C5D64(void);
void func_800C5F0C(void);
void func_800C61A4(s16 a0);
void func_800C6284(void);
void func_800C62B0(void);
void func_800C62DC(s16 a);
void func_800C6494(void);
void func_800C64C0(void);
void func_800C64DC(s16 a0);
void func_800C6528(s16 a0);
void func_800C65B8(s16 a0);
void func_800C6670(u8 a0, u8 a1);
void func_800C67F8(u8 a, u8 b, u8 c);
u8 func_800C692C(s32 a, s32 b);
void func_800C6B9C(void);
u8 func_800C6BA4(void);
void func_800C6BDC(u32 a0, u8 a1);
void func_800C6C4C(s32 a0, u32 a1, s32 a2);
void func_800C6CE4(void);
u8 func_800C6D20(void);
void func_800C6D40(s32 a0);
void func_800C6D94(void);
void func_800C6D9C(void);
void func_800C6DA4(void);
void func_800C71CC(void);
void func_800C7274(void);
s32 func_800C7300(void);
void func_800C80B8(void);
void func_800C80E8(void);
void func_800C80F4(void);
void func_800C8144(void);
void func_800C8190(void);
void func_800C81B0(void);
u8 func_800C82AC(u8 a0);
void func_800C8338(void);
void func_800C8580(void);
void func_800C85DC(void);
void func_800C8604(void);
void func_800C8644(s32 a0, s32 a1);
void func_800C8748(void);
void func_800C87C0(void);
void func_800C8800(u8 a);
void func_800C8A5C(u16 a0, u16 a1);
u8 func_800C8BB8(u8 a0);
u8 func_800C8D64(u8 a0);
void func_800C8F04(u8 a0, u8 a1, u8 a2);
s32 func_800C8F98(s32 a0, s32 b0);
s32 func_800C91FC(u8 a, u16 b, u8 c);
void func_800C92F0(void);
void func_800C99D8(void);
u8 func_800C9A94(u8 a0, u8 a1);
u8 func_800C9B7C(u8 a0);
void func_800C9CE0(void);
void func_800C9E40(void);
void func_800C9EBC(void);
void func_800CA270(void);
void func_800CA60C(void);
void func_800CA670(void);
void func_800CAB14(void);
void func_800CAB90(void);
u8 func_800CABDC(u8 a0);
void func_800CAC98(void);
void func_800CB3F0(void);
void func_800CB780(void);
void func_800CB9A4(void);
void func_800CBA30(void);
void func_800CBAE0(void);
void func_800CBCF4(void);
void func_800CBD34(void);
s32 func_800CBE20(u8 a0);
s32 func_800CBE90(s32 k, u8 a);
u8 func_800CBF84(u8 a, u16 b, u16 c, u16 d, u16 e, u8 f, s32 g);
u8 func_800CC060(u8 a0, u16 a1, u16 a2, u16 a3, u16 a4, u8 a5);
u8 func_800CC0A8(u8 a0, u16 a1, u16 a2, u16 a3, u16 a4, u8 a5);
u8 func_800CC0F0(void);
void func_800CC164(s16 a0, s16 a1, s32 a2);
u8 func_800CC1C0(u8 *s);
void func_800CC1F8(void);
void func_800CC358(void);
void func_800CC6B8(void);
void func_800CC9AC(void);
void func_800CC9F4(void);
void func_800CD058(u8 a, void *x);
void func_800CD160(void);
s16 func_800CD168(s16 a0, u8 a1);
void func_800CD1E0(void);
void func_800CD29C(void);
void func_800CD31C(void);
void func_800CD3A4(void);
void func_800CD418(void);
void func_800CD75C(void);
void func_800CD7E4(void);
void func_800CD8B4(void);
void func_800CD9FC(void);
void func_800CDA94(void);
void func_800CDB04(void);
void func_800CDB80(void);
void func_800CDBEC(void);
void func_800CDCA0(void);
void func_800CDD00(void);
void func_800CDD6C(void);
void func_800CDDC4(void);
void func_800CDE28(void);
void func_800CE01C(u16 *a0, u8 *a1, u8 a2, s16 a3);
void func_800CE0E4(void);
void func_800CE1C0(void);
void func_800CE5EC(void);
void func_800CE5F4(void);
void func_800CE644(void);
void func_800CE6FC(void);
void func_800CE704(void);
void func_800CE73C(void);
void func_800CE7C8(void);
void func_800CE878(void);
void func_800CE880(void);
void func_800CEA5C(void);
void func_800CEB04(void);
void func_800CEB38(void);
void func_800CECB4(void);
void func_800CECDC(void);
void func_800CED10(u8 a0);
void func_800CED70(void);
void func_800CEE10(s16 a);
void func_800CEF34(void);
void func_800CF4C0(void);
void func_800CF57C(void);
void func_800CF67C(void);
void func_800CF8C0(void);
void func_800CF97C(void);
void func_800CF9C8(void);
void func_800CFA34(void);
void func_800CFA98(u8 a);
void func_800D0508(void);
s32 func_800D058C(s32 c);
void func_800D06A8(u8 a);
s16 func_800D09A0(u16 a0, u8 a1);
void func_800D0A14(u8 a0);
void func_800D0B1C(s16 n);
u8 func_800D0BD8(void);
void func_800D14EC(void);
u8 func_800D1728(void);
void func_800D1AB0(u16 a);
void func_800D1C18(void);
void func_800D1D20(u8 a0);
void func_800D1DD0(void);
void func_800D1E88(void);
void func_800D27FC(void);
u16 func_800D294C(BattleScript *p);
void func_800D29A8(u8 *s, u8 n, u8 m, u8 k);
u8 func_800D2B78(s16 a, s16 b, s32 op);
u16 func_800D2CEC(BattleScript *p);
u8 func_800D2D20(s32 me, u8 *op);
s32 func_800D2D3C(s32 me);
s32 func_800D2DC0(s32 me, u8 *op);
u8 func_800D2E04(s32 me, u8 *op);
s32 func_800D2EB8(s32 me, u8 *op);
void func_800D2F44(void);
void func_800D2F4C(void);
void func_800D2F54(void);
s32 func_800D2F5C(s32 me);
s32 func_800D2FB8(s32 me, u8 *op);
u8 func_800D3078(s32 me, u8 *op);
u8 func_800D30E8(s32 me, u8 *op);
u8 func_800D312C(s32 me, u8 *op);
u8 func_800D316C(s32 me, u8 *op);
u8 func_800D31E8(s32 me, u8 *op);
u8 func_800D3264(s32 me, u8 *op);
u8 func_800D32F8(s32 me, u8 *op);
u8 func_800D338C(s32 me, u8 *op);
u8 func_800D33D8(s32 me, u8 *op);
u8 func_800D3424(s32 me, u8 *op);
u8 func_800D34A0(s32 me, u8 *op);
u8 func_800D351C(s32 me, u8 *op);
u8 func_800D3598(s32 me, u8 *op);
u8 func_800D3620(s32 me, u8 *op);
u8 func_800D36A8(s32 me, u8 *op);
u8 func_800D370C(s32 me, u8 *op);
u8 func_800D3798(s32 me, u8 *op);
u8 func_800D381C(s32 me, u8 *op);
void func_800D38A0(void);
void func_800D38A8(void);
void func_800D38B0(void);
void func_800D38B8(void);
void func_800D38C0(void);
void func_800D38C8(void);
void func_800D38D0(void);
u8 func_800D38D8(s32 me, u8 *op);
void func_800D399C(void);
void func_800D39A4(void);
void func_800D39AC(void);
void func_800D39B4(void);
u8 func_800D39BC(s32 me, u8 *op);
void func_800D39E4(void);
u8 func_800D3AA8(s32 me, u8 *op);
u8 func_800D3B28(s32 me, u8 *op);
u8 func_800D3C50(s32 me, u8 *op);
u8 func_800D3CE0(s32 me, u8 *op);
u8 func_800D3D18(s32 me, u8 *op);
u16 func_800D40C4(u8 a, s32 where);
u8 func_800D4138(u8 me);
u8 func_800D4188(s32 me, u8 *op);
void func_800D421C(u8 a, s32 where, s32 v);
u8 func_800D4288(s32 me, u8 *op);
u8 func_800D4300(u8 a, u8 b, u8 c);
u16 func_800D44D4(u8 a0);
u16 func_800D4570(u8 a0);
u16 func_800D4658(s32 a0);
u16 func_800D4710(u8 k);
u16 func_800D4804(u8 a);
u16 func_800D48DC(u8 a, u8 b);
u8 func_800D4A38(s32 me, u8 *op);
u8 func_800D4AD8(s32 me, u8 *op);
s32 func_800D4B8C(s32 me, u8 *op);
void func_800D4C9C(void);
s32 func_800D4CA4(void);
u8 func_800D4D34(s32 me, u8 *op);
u8 func_800D4FB8(s32 me, u8 *op);
u8 func_800D5014(s32 me, u8 *op);
s32 func_800D5194(s32 me, u8 *op);
u8 func_800D5348(s32 me, u8 *op);
u8 func_800D53E4(s32 me, u8 *op);
void func_800D548C(void);
void func_800D5494(void);
void func_800D549C(void);
u16 func_800D54A4(u8 a0);
u8 func_800D55A8(s32 me, u8 *op);
void func_800D5638(void);
void func_800D5640(void);
void func_800D5648(void);
void func_800D5650(void);
void func_800D5658(void);
void func_800D5660(void);
s32 func_800D5668(s32 me, u8 *op, u8 c);
u16 func_800D57EC(s32 me, u8 *op);
u16 func_800D580C(s32 me, u8 *op);
void func_800D582C(void);
u8 func_800D5834(s32 me, u8 *op);
u8 func_800D58D0(s32 me, u8 *op);
u8 func_800D5954(s32 me, u8 *op);
s32 func_800D5B74(s32 me, u8 *op);
void func_800D5C98(void);
u8 func_800D5CA0(s32 me, u8 *op);
u8 func_800D5D00(s32 me, u8 *op);
u8 func_800D5D3C(s32 me, u8 *op);
u8 func_800D5D9C(s32 me, u8 *op);
u8 func_800D5DD8(s32 me, u8 *op);
u8 func_800D5E44(s32 me, u8 *op);
void func_800D5EB0(void);
u8 func_800D5EB8(s32 me, u8 *op);
u8 func_800D5EE0(s32 me, u8 *op);
u16 func_800D5F08(u8 a, u8 b, u8 c);
u8 func_800D60C0(s32 me, u8 *op, u8 c, u8 d, s32 f);
void func_800D6478(s32 me, u8 *op);
s32 func_800D64B8(s32 me, u8 *op);
u8 func_800D651C(s32 me, u8 *op);
u8 func_800D65C4(s32 unused, u8 *op);
u8 func_800D6680(s32 unused, u8 *op);
u8 func_800D6738(s32 me, u8 *op);
u8 func_800D6854(s32 me, u8 *op);
u8 func_800D68FC(s32 me, u8 *op);
u8 func_800D69D4(s32 me, u8 *op);
void func_800D6A68(void);
void func_800D6A70(void);
void func_800D6A78(void);
u8 func_800D6A80(s32 me, u8 *op);
u8 func_800D6AE4(s32 me, u8 *op);
u8 func_800D6B60(s32 me, u8 *op);
u8 func_800D6B88(s32 me, u8 *op);
u8 func_800D6BB8(s32 me, u8 *op);
u8 func_800D6BE0(s32 me, u8 *op);
u8 func_800D6C40(s32 me, u8 *op);
u8 func_800D6D00(s32 me, u8 *op);
u8 func_800D6DAC(s32 me, u8 *op);
u8 func_800D6E88(s32 me, u8 *op);
u8 func_800D6F68(s32 me, u8 *op);
u8 func_800D6FCC(s32 me, u8 *op);
u8 func_800D7090(s32 me, u8 *op);
void func_800D7104(s32 me, u8 *op, s32 a2);
u8 func_800D724C(s32 me, u8 *op);
u8 func_800D72B0(s32 me, u8 *op);
u8 func_800D7320(s32 me, u8 *op);
u8 func_800D737C(s32 me, u8 *op);
u8 func_800D741C(s32 me, u8 *op);
u8 func_800D7678(s32 me, u8 *op);
s32 func_800D7748(s32 me, u8 *op);
void func_800D78F0(void);
void func_800D78F8(void);
void func_800D7900(void);
void func_800D7908(void);
void func_800D7910(void);
void func_800D7918(void);
void func_800D7920(void);
void func_800D7928(void);
void func_800D7930(void);
void func_800D7938(void);
void func_800D7940(void);
void func_800D7948(void);
void func_800D7950(void);
void func_800D7958(void);
void func_800D7960(void);
void func_800D7968(void);
void func_800D7970(void);
void func_800D7978(void);
void func_800D7980(void);
void func_800D7988(void);
void func_800D7990(void);
void func_800D7998(void);
void func_800D79A0(void);
void func_800D79A8(void);
void func_800D79B0(void);
void func_800D79B8(void);
void func_800D79C0(void);
void func_800D79C8(void);
void func_800D79D0(void);
void func_800D79D8(void);
void func_800D79E0(void);
void func_800D79E8(void);
void func_800D79F0(void);
void func_800D79F8(void);
void func_800D7A00(void);
void func_800D7A08(void);
void func_800D7A10(void);
void func_800D7A18(void);
void func_800D7A20(void);
void func_800D7A28(void);
void func_800D7A30(void);
void func_800D7A38(void);
void func_800D7A40(void);
void func_800D7A48(void);
void func_800D7A50(void);
void func_800D7A58(void);
void func_800D7A60(void);
void func_800D7A68(void);
void func_800D7A70(void);
void func_800D7A78(void);
void func_800D7A80(void);
void func_800D7A88(void);
void func_800D7A90(void);
void func_800D7A98(void);
void func_800D7AA0(void);
void func_800D7AA8(void);
void func_800D7AB0(void);
void func_800D7AB8(void);
void func_800D7AC0(void);
void func_800D7AC8(void);
void func_800D7AD0(void);
void func_800D7AD8(void);
void func_800D7AE0(void);
void func_800D7AE8(void);
void func_800D7AF0(void);
void func_800D7AF8(void);
void func_800D7B00(void);
void func_800D7B08(void);
void func_800D7B10(void);
void func_800D7B18(void);
void func_800D7B20(void);
void func_800D7B28(void);
void func_800D7B30(void);
void func_800D7B38(void);
void func_800D7B40(void);
void func_800D7B48(void);
void func_800D7B50(void);
void func_800D7B58(void);
void func_800D7C38(u8 me);
void func_800D7C40(s32 me);
void func_800D7D7C(void);
void func_800D7E38(void);
void func_800D80B8(void);
void func_800D823C(void);
void func_800D8484(void);

#endif
