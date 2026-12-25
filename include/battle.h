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
#define getAction() ((BattleAction *(*)(void))lookupAction)()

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
#define charBits(i) (((BattleCharBits *)gBattleChars)[i])
/* A command of the player that waits. */
typedef struct { u16 kind, which; } Command;

/* main EXE */
extern u8 D_8006EB5C;
extern u8 D_8007EAF8;
void drawContinueWindow(u32 *ot, s32);
extern char D_8006400C[];        /* "Girl" */
extern s32 D_8006B234;           /* camera: how long it moves */
extern VECTOR D_8006EB68;        /* result of RotTrans */
extern u16 gEncounter;           /* place in the world */
extern char D_800719B0[][16];    /* names of the characters */
extern u8 *D_800723E0;           /* small font */
s32 buttonForAction(s32, s32 action);
void toolsNotify(s32, s32, void *);
u8 timelineIsRunning(s32);
void flashMask1(s32, s32, s32, s32, s32);
void flashMask0(s32, s32, s32, s32, s32);
u8 cameraScriptRunning(s32);
void cameraSetLens(s32);
void shapeDrawResource(s16 x, s16 y, Resource *font, s32 n, void *ot, s32 blend, s32 color); /* draw a sprite of a font */
void soundPlay(u16 sound, s32 volume, s32, s32);
extern Actor *D_800723B4;
extern Actor *D_800723BC;
extern Actor *D_800723C4;
s32 randomRange(s32 a, s32 b);               /* a random number from a to b */
void actionStart(void);
void timLoadAt(void *tim, s32 clutX, s32 clutY, s32 x, s32 y);
void *memMoveUp(void *, s32);
void resourceUnuse(Resource *);        /* take it out of the list */
void resourceWrapIn(Resource *, u32 type, u32 name, void *data);  /* make one here */
s32 shapeGet(Resource *font, s32 n);
void modelSetClut(Model *, s32 x, s32 y);
void modelApplyUvAdd(Model *);
void *actorCreateAt(void *file, Actor *, void *);   /* make a character in this memory; returns what is behind it */
void actorFreeResources(Actor *);
void actorUpdateMatrices(Actor *);
void actorSaveOpenEyes(Actor *);
void actorMakeWeaponsAt(Actor *, void *mem, void *end); /* make the models of its weapons in this memory */
extern Controller gControllers[];  /* the controllers */
/* for actorSetDraw, ways to draw a character: mirrored, ... */
void actorDrawMirrored(Actor *, u32 *ot);
void actorDrawFading(Actor *, u32 *ot); /* ... while it fades */
extern char *gWhoNames[3];      /* "GET_CASTER", "GET_TARGET", "GET_ACTOR" */
extern s32 D_800A32CC;           /* hand of the attack */
extern s8 D_800A32D0[];          /* for each light, how many tasks change it */
extern Resource *D_800A32D4;     /* files of the attack */
extern s32 D_800A32D8;           /* attack before this one, -1: none */
extern s32 D_800A32DC;           /* name of the generator that was started last */
extern SVECTOR D_800A32E8;       /* where the light for the shadows is */
extern s32 D_800A32F0;           /* how dark a shadow is */
extern s32 D_800A32F4;           /* name of the camera script that was started last */
extern CVECTOR D_800A32FC;       /* background color of the light, kept; cd: it is */
s32 ratan2(s32 y, s32 x);
void errorStop(void);                    /* stop with an error */
void errorPrint(char *fmt, ...);          /* print an error, stop */
void timelineStartNow(void *data, s32 name); /* start a generator */
void controllerRumble(Controller *, s32 small, s32 big); /* rumble */
void cameraScriptStartByName(s32 name);      /* start a camera script, by name */
void cameraScriptStartRes(Resource *);       /* the same */
void soundPlayData(void *, s32, s32 pan, s32 volume);
void actorGetTexturePos(Actor *, s16 *x, s16 *y); /* place of its texture */
void actorSetDraw(Actor *, void *draw);
void actorResetDraw(Actor *);                /* draw it as usual */
void actorSetEyes(Actor *, s32 n);           /* eyes: 0 open */
void rotDifference(SVECTOR *a, SVECTOR *b, SVECTOR *d);   /* d = b - a for angles, the short way round */
s16 *scriptVar(Actor *, s32 n);              /* variable of a script, 0x80: one for all */
u8 *actorGetFileHead(Actor *);
void dirAndDistGround(VECTOR *a, VECTOR *b, VECTOR *dir, s32 *dist); /* on the ground */
void dirAndDist(VECTOR *a, VECTOR *b, VECTOR *dir, s32 *dist);      /* with the height */
void dirAndDistToTouch(Actor *a, Actor *b, VECTOR *dir, s32 *dist, s16 point); /* until they touch */
void actorPlaceToTouch(Actor *a, Actor *b, VECTOR *pos, s16 point);  /* where they touch */
void actorGetSidePos(Actor *, u32 side, VECTOR *pos); /* 0: middle, 1 to 4: sides */
void ovalPoint(s32 rx, s32 rz, s32 turn, s32 angle, VECTOR *);      /* point of an oval */
void *actorTaskStart(Actor *, void *func);   /* start a task */
void actorTaskEnd(void *task);               /* end it */
void *actorTaskNext(void *prev, void *func); /* next task with this function */
extern Resource *D_8006AF54;     /* model that is being loaded */
extern SVECTOR gCameraPos;       /* camera: where it is ... */
extern SVECTOR D_8006B21C;       /* ... and what it looks at */
extern u16 D_8006B22C;           /* its roll */
extern u8 D_8006B30C;            /* fog is on */
extern u8 D_8006B440;            /* the Time Shifter works at this moment */
extern s16 D_8006B476;           /* how many calls use the big stack */
extern s8 D_8006B47C;            /* a frame takes at least so many vertical blanks, ... */
extern s8 D_8006B47D;            /* ... for this one so many are left */
extern u8 D_80043A20[];          /* top of the big stack */
extern s32 gDepthShift;           /* depth is shifted by this for the ordering table */
extern s32 D_800A125C;
extern u8 D_803483BC;
void colorMul(CVECTOR *dst, CVECTOR *a, CVECTOR *b);        /* a * b, 0x80 is 1 */
void numberToText(s32 n, u8 *digits, s32 max, s32, s32);   /* digits[0]: how many, then the lowest first */
void effectStartWhenLoaded(void);
void genOffByName(s32 name);                 /* stop the generators with this name */
void genOnByName(s32 name);                  /* let them go on */
void effectLoad(s32 n);                      /* load the program of effect n */
void cameraLook(void);                       /* set the camera */
void actorAttachPoint(Actor *, s32 n, SVECTOR *pos, MATRIX *); /* place of a part of it */
void cameraScriptEndByName(s32);
void cameraMoveTo(SVECTOR *from, SVECTOR *at, s32, s32 speed);    /* move the camera */
Particle *particleMakeAll(ParticleGen *);    /* make a particle */
void taskDraw(void *task);                   /* run it now */
void charsSetFog(s32);
void soundPlayByName(s32 name, s32, s32, s32);
void songFade(s32 song, s32 frames, s32 volume);
void actorFreeShadowCopy(Actor *);

extern u8 D_8006B238;            /* the files of an attack are in memory */
extern CVECTOR D_800A1244;       /* for drawing: color, cd: flags, ... */
extern u16 D_800A1228;           /* ... texture page */
extern s32 D_800A32E0;
extern u8 D_803507C0;            /* outside a console's 2 MB: only a development machine has memory there */
void actorDrawFT3(Actor *, void *data, s32 count, u32 *ot);    /* POLY_FT3 */
void actorDrawFT4(Actor *, void *data, s32 count, u32 *ot);    /* POLY_FT4 */
void toolsFileLoaded(Resource *, s32, s32 file);
char *fileNameOnPc(s32 file);                /* its name on the PC */
void resourceSetName(Resource *, u32 name);  /* give it another name */
s16 *boneListParents(Actor *, s16 bone, s16 *n); /* the bones from the root to this one */
void boneListPose(Actor *, s16 n, s16 *bones, s16 time);    /* pose at this time */
void boneListMatrices(Actor *, s16 n, s16 *bones); /* their matrices */
void boneListWorldMatrices(Actor *, s16 n, s16 *bones, s16 frames); /* where it was then */
void actorSetMoreMotions(Actor *, void *motions);
void actorClearMoreMotions(Actor *);         /* back to its own motions */
void curveMiddlePoint(s32 t, SVECTOR *p, SVECTOR *);     /* point of a smooth curve near three */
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
void fighterDrawFT3(Actor *, void *data, s32 count, u32 *ot);   /* POLY_FT3 */
void fighterDrawFT3Far(Actor *, void *data, s32 count, u32 *ot);
void fighterDrawFT4(Actor *, void *data, s32 count, u32 *ot);   /* POLY_FT4 */
void fighterDrawFT4Far(Actor *, void *data, s32 count, u32 *ot);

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
extern u8 gBattleButtons[3];                     /* the button: 1 right, 2 down, 3 left, 4 up, 5 yes, 6 no, ... */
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
extern FieldState gElementField;
extern BattleHit gHit;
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
extern s32 D_80071C78;                       /* gSave.w30B0, 1: the menu remembers the line, 2 and 3: goes to the best attack */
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
void filesCancel(void);
extern u8 D_8006EAC0;                        /* of the battle: 0x80: brings a star */
extern u8 D_8006EB5D;
extern u8 D_8006EB78[];
extern s32 D_8006EB08, D_8006EB0C;
extern u16 gEncounter;                       /* the kind of battle */
extern u8 D_8006EBC1;                        /* its end: 0: won, 1: lost, 2: escaped */
extern u8 D_8007239C[];                      /* the party when it is made of monsters, chosen in ov_monmenu */
extern s16 D_8007EDF8, D_8007EDFA;
void songChangeVictory(s32);
s32 songChangeVictoryStep(void);
void actionSetEndFunc(void *);
void func_803412F0(void);
extern u8 D_800DAC48;
extern u32 D_800DAEF0;                       /* frames */
extern char D_800DDB38[][12];                /* names of the three combined elements */
extern u8 D_800DDD30;
extern u8 D_800DA5F0;
extern u8 gBattleParty[3];                     /* the characters of the party, 0xFF: none */
extern BattleAction D_800DA61C;
extern Resource *D_800DA620;                       /* the font */
extern Resource *D_800DA6D8[];
extern s16 D_800DA6EE;
extern u8 D_800DA6F0;                        /* how many fighters, ... */
extern u8 D_800DA718[10];                    /* ... and which */
extern Formation D_800DA6F8;
extern u16 gStartGrids[3][8 * 10];            /* grids at the start */
extern FighterLoad gFighterLoad;
extern u8 D_800DABE0;
extern Battle gBattle;
extern Fighter gFighters[10];
extern FighterStates D_800DB1E4[10];
extern BattleScripts *gBattleScripts;
extern u8 D_800DDB60[];                      /* the casters, 0xFF: end */
extern FighterBonus D_800DDBD0[];
extern u8 D_800DDFD0;
extern u16 D_800DDFCE;                       /* element of the action */
extern struct { void (*f)(void); } D_800D948C[]; /* what elements do; the attack is 0 */
extern u8 D_800DA6EC;
extern u8 D_800DAE55;                        /* only elements of this color do damage to monsters, 0: all */
extern s32 D_800D95D8[];                     /* status that locks each color */
/* The scripts. */
extern u8 gCommandLengths[];                      /* length of each command; 0: it goes on by itself */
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
extern FileLoad gFileLoads[];
extern BattleChar gBattleChars[9];
extern Element *D_800DDEF0;
extern Command D_800DDEF8[16];          /* commands that wait; kind also has bit 15 */
extern u16 gTakingPart;                       /* the fighters that take part, as bits */
extern s16 D_800DDF48;
extern char D_80355D44[];                    /* outside a console's memory, as D_803507C0 */

/* functions */
void groundDraw(Ground *g, u32 *ot);
void groundDrawFlat(SVECTOR *v, u16 n, ModelFT3 *f, u32 *ot);
void groundDrawShaded(SVECTOR *v, u16 n, ModelGT3 *f, u32 *ot);
void groundDrawShadedFog(SVECTOR *v, u16 n, ModelGT3 *f, u32 *ot);
void groundDrawFlatFog(SVECTOR *v, u16 n, ModelFT3 *f, u32 *ot);
void groundDrawCells(GroundCell *cells, u32 *ot, s16 *box);
void groundDrawCellsFog(GroundCell *cells, u32 *ot, s16 *box);
void groundDrawCellsFine(GroundCell *cells, u32 *ot, s16 *box);
void groundDrawCellsFineFog(GroundCell *cells, u32 *ot, s16 *box);
void groundFree(Ground *g);
Ground *groundMake(Model *s, s32 h);
void groundSortFlat(SVECTOR *v, u16 n, ModelFT4 *f, GroundCell *o);
void groundSortShaded(SVECTOR *v, u16 n, ModelGT4 *f, GroundCell *o);
void numberRemove(ShownValue *n);
void numberTask(ShownValue *p);
s32 numberFindPlace(BattleChar *c, DVECTOR *o, s32 len);
void numberShow(BattleChar *c);
void numberShowTarget(BattleChar *c);
void numberShowCaster(BattleChar *c);
void digitSecondPart(Particle *a);
void digitFirstPart(Particle *a);
void bgDecoreOff(void);
void bgDecoreOn(void);
s32 otherBattleChar(void);
void otherTargetSet(Actor *a, s32 enemy);
void cameraLookFromTo(BattleChar *a, BattleChar *b, s32 speed);
void battleVSync(void);
void battleOpeningFree(void);
void fightersFaceEachOther(void);
void actionPrepare(void);
void actionLoadEffect(void);
void actionBegin(void);
void actionRestore(void);
void actionEnd(void);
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
void trailNodeFree(TrailNode *p);
void trailsDraw(Actor *a);
void trailStop(Actor *a, s32 hand);
s32 trailOn(Actor *a, s32 hand);
s32 trailOff(Actor *a, s32 hand);
s32 scriptTrailOn0(Actor *a);
s32 scriptTrailOn1(Actor *a);
s32 scriptTrailOff0(Actor *a);
s32 scriptTrailOff1(Actor *a);
s32 trailFadeColor(CVECTOR *c, s32 *fade);
void trailDrawPiece(TrailNode *e);
s32 scriptTrailColors(Actor *a);
s32 scriptTrailBlend(Actor *a);
s32 scriptTrailFade(Actor *a);
s32 scriptsStillRun(void);
BattleChar *findBattleChar(Actor *a);
BattleChar *findCaster(Actor *a);
BattleChar *findTarget(Actor *a);
BattleChar *findBattleCharFirst(Actor *a, s32 first);
void hitTargetsAlloc(void);
void hitTargetsStart(void);
void hitTargetsNext(void);
void hitTargetsKeep(void);
void hitTargetsFree(void);
void Kz_ActionRead(void);
void castersScript2(void);
void castersScript3(void);
s32 lowestBit(s32 x);
void Kz_resourceOpenExec(Resource *p);
void Kz_ActionStart(void);
void castersScript5(void);
void attackFree(void);
void attackClear(void);
BattleChar *getHitTarget(s32 i);
void fighterDraw(Actor *a, u32 *ot);
void fighterDrawParts(Actor *a, u32 *ot);
s32 nobodyHasTurn(void);
void defendEnd(s32 n, u8 a1);
void partyOrderStart(void);
void ordersStep(void);
void timePass(void);
void timePassIfTired(void);
void ordersRun(void);
void gridLayOut(void);
void equipmentAdd(u8 n);
void equipmentLookUp(u8 n);
void fighterEnter(u8 n);
void monsterRaiseValue(u8 *p, u8 how);
void monsterRaise(u8 n);
void fightersTakeAway(void);
u8 fighterLoadMemory(void);
u8 fighterLoadFiles(void);
u8 fighterLoadTextures(void);
void fighterLoadPlace(void);
void fighterLoadElements(void);
void fighterLoad(void);
void battleCharsInit(void);
BattleChar *getBattleCharOf(s32 i);
BattleChar *getCasterOf(s32 i);
BattleChar *getTargetOf(s32 i);
BattleAction *getBattleAction(void);
BattleAction *getBattleActionIfMore(void);
void fighterTurnTo(u8 a, u8 b);
void fighterTurnToPlace(u8 n, VECTOR *to);
void targetFadeOthers(void);
s32 targetNextOnScreen(u8 from, u8 dir, u8 kind);
BattleChar *battleCharAt(u8 i);
u8 targetNextAround(u8 from, u8 dir, u8 kind);
void targetMove(u8 from, s32 kind, u8 dir);
u8 targetChooseFirst(u8 kind, s32 b, u8 last, u8 show);
void targetDrawMarker(MATRIX *m);
void targetDrawName(void);
s16 targetsShow(void);
void drawFrame(s16 x, s16 y, s16 w, s16 h, u8 color);
void drawShadeBox(s32 x, s32 y, s32 w, s32 h);
void fontSelect(u8 i);
void fontDraw(s16 x, s16 y, s32 n, s32 a3, s32 color);
void fontDrawInFront(s16 x, s16 y, s32 n, s32 a3, s32 color);
void fontDrawNowhere(s16 x, s16 y, s32 n, s32 a3, s32 color);
void fontDrawPlain(s16 x, s16 y, s32 n);
void fontDrawColored(s16 x, s16 y, s32 n, s32 color);
u16 fighterBit(u8 i);
u16 fighterBitsWithout(u8 i);
u16 hasFighterBit(u16 m, u8 i);
u32 statusBit(u8 i);
u32 statusBitsWithout(u8 i);
u32 hasStatusBit(u32 m, u8 i);
void splitDigits(u32 n);
void menuSound(s32 sound);
u32 archiveToPointers(u32 *p);
void readButtons(void);
char *archiveText(s32 kind, s32 n);
void fighterSetName(u8 who, u8 n, u8 monster, u8 number);
void menuNothing(void);
void targetFadeNobody(void);
void targetLookEnd(void);
void menuCamera(void);
void menuFighter(u8 n);
void menuParty(void);
void menuDrawChoice(void);
void gridRowColors(void);
void gridDraw(void);
void smallLetterToPicture(s32 letter, s32 shift, u16 *dst);
u8 smallTextToVram(s32 str, u16 *a, u16 *b, s32 y, u8 name, u16 *c, u16 *d, u16 *e, u16 *f);
void smallTextToVram2(s32 str, u16 *a, u16 *b, s32 y, u8 name, u16 *c, u16 *d, u16 *e, u16 *f);
u8 smallTextToVram3(s32 str, u16 *a, u16 *b, s32 y, u8 name, u16 *c);
void gridRowNames(void);
void gridHelp(void);
void drawStatusSigns(u32 status, s32 side);
void drawFighterStatus(void);
void drawTargetStatus(void);
void menuDrawLines(u8 menu);
void menuDrawChances(void);
void menuDraw(void);
void elementNameToVram(u8 player);
void drawElementName(s32 n, u8 now);
void drawUsedElement(void);
void listNameCopy(u8 n);
void battleFrame(void);
void battleFrames(s32 n);
void displayDraw(void);
void listKeepBackground();
void listDrawNames(void);
void listDrawChosen(s32 n);
void listMove(void);
void listChosenMove(void);
void fieldColorsMove(void);
void comboDrawShape(s16 x, s16 y, u8 which, u8 b, u8 done);
void comboDraw(void);
void menuCursor(u8 first);
void displayMenu(void);
void boxesDraw(void);
void displayFontDraw(s16 x, s16 y, s32 font, s32 n, s32 semi, s32 color, u8 small);
void displayStep(void);
void displayVblank(void);
void displayDrawFrame(s16 x, s16 y, u16 w, s16 h, u8 color);
void displayNameCopy(u8 n);
void displayDrawCutFrame(s16 x, s16 y, u16 w, s16 h);
void displayDrawCutFrameAround(s16 x, s16 y, u16 w, s16 h);
void textVblank(void);
void textStart(s32 i, TextWindow *p, s32 lo, s32 hi);
void messageLoad(void);
void messageOpen(void);
void textDrawLetter(s16 x, s16 y, u8 u, u8 v, u8 c);
void textDrawNarrowLetter(s16 x, s16 y, u8 u, u8 v, u8 c);
void textDraw(void);
void textToVram(void);
void windowOpen(u8 i, s16 x, s16 y, u16 w, u16 h, s32 a6, s32 a7, u8 t, u8 u);
void windowClose(s32 a, u8 b);
POLY_FT4 *windowPacket(void);
void windowTexture(s16 x, s16 y, s16 w, s16 h);
void windowDraw(u16 x, u16 y, u16 w, u16 h);
void windowsDrawFighters(void);
void windowsDrawTexts(void);
void windowsMove(void);
void frameBegin(void);
void frameEnd(void);
void battleEnd(void);
s32 battleGoesOn(void);
void battleMain(void);
void hitNoCritical(void);
void hitMissesBoth(void);
void hitMissesTarget(void);
void hitMissesBothIfFailed(void);
void hitMissesTargetIfFailed(void);
void hitDoesNothing(void);
void hitHeals(void);
void hitDamages(void);
void hitEquipmentBonus(void);
void hitRollAttack(void);
u8 hitRollElement(void);
void hitWeaponKind(void);
void hitElementKind(void);
void hitColors(s32 a);
void hitFinish(u8 a);
void hitFinishFixed(void);
void hitAttackDamage(void);
void hitElementDamage(void);
void hitElementDamageFinish(void);
void hitFinishHeal(void);
void hitDrain(void);
void hitFinishFixedHeal(void);
void hitAttackStrength(void);
void hitElementStrength(void);
void hitHealStrength(s16 a0);
void hitHealStrengthA(void);
void hitHealStrengthC(void);
void hitTechStrengthOf(s16 a);
void hitTechStrength(void);
void hitFixedHealStrength(void);
void hitPiggyBoinkStrength(s16 a0);
void hitGiveStamina(s16 a0);
void hitRecoverElements(s16 a0);
void statusAdd(u8 a0, u8 a1);
void statusRemove(u8 a, u8 b, u8 c);
u8 statusTry(s32 a, s32 b);
void hitAttackEnd(void);
u8 statusTryElement(void);
void statusAddAll(u32 a0, u8 a1);
void statusRemoveAll(s32 a0, u32 a1, s32 a2);
void statusCureElement(void);
u8 statusTryThrough(void);
void statusWakeUp(s32 a0);
void hitEmpty(void);
void hitElementEnd(void);
void drawField(void);
void drawSpeedSign(void);
void blinkColors(void);
s32 drawPanels(void);
void drawWindows(void);
void battleStartEmpty(void);
void listMemoryGet(void);
void listMemoryFree(void);
void fieldColorsReset(void);
void menuBestAttack(void);
u8 fighterIsAlive(u8 a0);
void actionOver(void);
void elementLookAtCaster(void);
void cameraScriptStop(void);
void actionOverAll(void);
void menuWaitForAction(s32 a0, s32 a1);
void targetCamera(void);
void actionClear(void);
void turnBegin(u8 a);
void actionSetFighters(u16 a0, u16 a1);
u8 gridNext(u8 a0);
u8 gridPrevious(u8 a0);
void gridNearest(u8 a0, u8 a1, u8 a2);
s32 gridNearestRow(s32 a0, s32 b0);
s32 gridCanUse(u8 a, u16 b, u8 c);
void gridPrepare(void);
void gridOpen(void);
u8 menuLeave(u8 a0, u8 a1);
u8 menuButtons(u8 a0);
void menuOpen(void);
void menuFirstTarget(void);
void menuChoose(void);
void menuComboTarget(void);
void comboDrawRestart(void);
void menuCombo(void);
void menuComboWait(void);
void menuComboEnd(void);
u8 gridRowHasElement(u8 a0);
void menuGrid(void);
void menuElementTarget(void);
void menuElementCast(void);
void menuElementWait(void);
void menuElementEnd(void);
void menuDefend(void);
void menuDefendEnd(void);
void menuRun(void);
s32 partyCanAct(u8 a0);
s32 partyNext(s32 k, u8 a);
u8 boxOpenBy(u8 a, u16 b, u16 c, u16 d, u16 e, u8 f, s32 g);
u8 boxOpen(u8 a0, u16 a1, u16 a2, u16 a3, u16 a4, u8 a5);
u8 boxOpenFast(u8 a0, u16 a1, u16 a2, u16 a3, u16 a4, u8 a5);
u8 battleBegin(void);
void monsterListFontDraw(s16 a0, s16 a1, s32 a2);
u8 textCountGlyphs(u8 *s);
void monsterListArrows(void);
void monsterListDraw(void);
void monsterListMake(void);
void monsterListFree(void);
void monsterListMenu(void);
void monsterListAdd(u8 a, void *x);
void hitStatusEnd(void);
s16 gridLevelAfter(s16 a0, u8 a1);
void effectDamage(void);
void effectStatus(void);
void effectHellSoul(void);
void effectHeal(void);
void effectRevive(void);
void effectTrap(void);
void effectField(void);
void effectStats(void);
void effectLessMaxHp(void);
void effectStepDown(void);
void effectRandomStatus(void);
void effectNoStamina(void);
void effectRecharge(void);
void effectRevenge(void);
void effectSaints(void);
void effectBlackHole(void);
void effectAttack(void);
void effectTech(void);
void itemListAdd(u16 *a0, u8 *a1, u8 a2, s16 a3);
void keepStolen(void);
void effectSteal(void);
void effectNop1F(void);
void effectMonsterTech(void);
void effectHpPercent(void);
void effectNop22(void);
void effectDrain(void);
void effectStatusByColor(void);
void effectDamageAndField(void);
void effectSlots(void);
void effectBigCatch(void);
void effectSuicideBomb(void);
void effect29(void);
void effectVaryInnate(void);
void effectTablet(void);
void effect2C(void);
void pipSetTechColors(u8 a0);
void pipTakeMostUsedColor(void);
void pipSetTech(s16 a);
void effectPipForm(void);
void effectPiggyBoink(void);
void effectWetPaint(void);
void effectHpShuffle(void);
void effectChronoCross(void);
void effectFails(void);
void effectSlapOfCyrus(void);
void hitClear(void);
void hitGather(u8 a);
void statusCombineAll(void);
s32 lockElementsByStatus(s32 c);
void comboChances(u8 a);
s16 gridLevelCost(u16 a0, u8 a1);
void fighterFalls(u8 a0);
void partyWaitLess(s16 n);
u8 finishAction(void);
void applyHits(void);
u8 trapCatches(void);
void findTechPartners(u16 a);
void findMonsterPartners(void);
void pipCountColor(u8 a0);
void hitOnlyColor(void);
void doAction(void);
void aiUpdateTime(void);
u16 aiChoosePart(BattleScript *p);
void aiGetArgs(u8 *s, u8 n, u8 m, u8 k);
u8 aiCompare(s16 a, s16 b, s32 op);
u16 aiFindFreePart(BattleScript *p);
u8 aiNop(s32 me, u8 *op);
s32 aiEndPart(s32 me);
s32 aiGoto(s32 me, u8 *op);
u8 aiGotoUnless(s32 me, u8 *op);
s32 aiCall(s32 me, u8 *op);
void aiNop07(void);
void aiNop08(void);
void aiNop09(void);
s32 aiReturn(s32 me);
s32 aiSetFighter(s32 me, u8 *op);
u8 aiSet(s32 me, u8 *op);
u8 aiSetOne(s32 me, u8 *op);
u8 aiSetZero(s32 me, u8 *op);
u8 aiAdd(s32 me, u8 *op);
u8 aiSubtract(s32 me, u8 *op);
u8 aiSetBit(s32 me, u8 *op);
u8 aiClearBit(s32 me, u8 *op);
u8 aiIncrement(s32 me, u8 *op);
u8 aiDecrement(s32 me, u8 *op);
u8 aiAnd(s32 me, u8 *op);
u8 aiOr(s32 me, u8 *op);
u8 aiXor(s32 me, u8 *op);
u8 aiShiftLeft(s32 me, u8 *op);
u8 aiShiftRight(s32 me, u8 *op);
u8 aiRandom(s32 me, u8 *op);
u8 aiRandomUpTo(s32 me, u8 *op);
u8 aiMultiply(s32 me, u8 *op);
u8 aiDivide(s32 me, u8 *op);
void aiNop22(void);
void aiNop23(void);
void aiNop24(void);
void aiNop25(void);
void aiNop27(void);
void aiNop28(void);
void aiNop29(void);
u8 aiWait(s32 me, u8 *op);
void aiNop2E(void);
void aiNop33(void);
void aiNop30(void);
void aiNop31(void);
u8 aiMoreCommands(s32 me, u8 *op);
void aiStopParty(void);
u8 aiTakeTurn(s32 me, u8 *op);
u8 aiPrepareLeave(s32 me, u8 *op);
u8 aiHoldTurns(s32 me, u8 *op);
u8 aiResumeTurns(s32 me, u8 *op);
u8 aiOrder(s32 me, u8 *op);
u16 readFighterValue(u8 a, s32 where);
u8 aiArgFighter(u8 me);
u8 aiReadFighter(s32 me, u8 *op);
void writeFighterValue(u8 a, s32 where, s32 v);
u8 aiWriteFighter(s32 me, u8 *op);
u8 randomTarget(u8 a, u8 b, u8 c);
u16 allOfSide(u8 a0);
u16 firstDown(u8 a0);
u16 targetCharacter(s32 a0);
u16 randomOfOtherTeam(u8 k);
u16 randomOfTeam(u8 a);
u16 chooseTargets(u8 a, u8 b);
u8 aiChooseTargets(s32 me, u8 *op);
u8 aiClearOrders(s32 me, u8 *op);
s32 aiEndTurn(s32 me, u8 *op);
void battleEmpty(void);
s32 noMonsterReady(void);
u8 aiLeaveBattle(s32 me, u8 *op);
u8 aiEndHitAnswer(s32 me, u8 *op);
u8 aiHide(s32 me, u8 *op);
s32 aiHideOther(s32 me, u8 *op);
u8 aiMotion(s32 me, u8 *op);
u8 aiMotionOther(s32 me, u8 *op);
void aiNop6E(void);
void aiNop6F(void);
void aiNop70(void);
u16 countFieldColor(u8 a0);
u8 aiCountFieldColor(s32 me, u8 *op);
void aiNop41(void);
void aiNopA2(void);
void aiNopUnused1(void);
void aiNop3F(void);
void aiNopB8(void);
void aiNop47(void);
s32 moveYInSteps(s32 me, u8 *op, u8 c);
u16 aiMoveY(s32 me, u8 *op);
u16 aiMoveYBack(s32 me, u8 *op);
void aiNop48(void);
u8 aiSetSignal(s32 me, u8 *op);
u8 aiTextPos(s32 me, u8 *op);
u8 aiShowText(s32 me, u8 *op);
s32 aiWaitText(s32 me, u8 *op);
void aiNopE3(void);
u8 aiGenerator(s32 me, u8 *op);
u8 aiGeneratorsStop(s32 me, u8 *op);
u8 aiCamera(s32 me, u8 *op);
u8 aiCameraStop(s32 me, u8 *op);
u8 aiWaitGenerator(s32 me, u8 *op);
u8 aiWaitCamera(s32 me, u8 *op);
void aiNopB7(void);
u8 aiShowDisplay(s32 me, u8 *op);
u8 aiLockPlayer(s32 me, u8 *op);
u16 randomElementTargets(u8 a, u8 b, u8 c);
u8 chooseRandomElement(s32 me, u8 *op, u8 c, u8 d, s32 f);
void aiRandomElement(s32 me, u8 *op);
s32 aiRandomElementOf(s32 me, u8 *op);
u8 aiIsHidden(s32 me, u8 *op);
u8 aiCountMonsters(s32 unused, u8 *op);
u8 aiCountParty(s32 unused, u8 *op);
u8 aiStartScript(s32 me, u8 *op);
u8 aiStartScriptOther(s32 me, u8 *op);
u8 aiBlockTarget(s32 me, u8 *op);
u8 aiCanFall(s32 me, u8 *op);
void aiNop77(void);
void aiNop78(void);
void aiNop74(void);
u8 aiOnlyCaster(s32 me, u8 *op);
u8 aiSetPartyTarget(s32 me, u8 *op);
u8 aiNoDrops(s32 me, u8 *op);
u8 aiNameLetters(s32 me, u8 *op);
u8 aiAllowEnd(s32 me, u8 *op);
u8 aiEndBattle(s32 me, u8 *op);
u8 aiHoldWeak(s32 me, u8 *op);
u8 aiSetAngle(s32 me, u8 *op);
u8 aiOnlyCasterOther(s32 me, u8 *op);
u8 aiHasLasted(s32 me, u8 *op);
u8 aiMarkBeaten(s32 me, u8 *op);
u8 aiSetGroup(s32 me, u8 *op);
u8 aiSetTeam(s32 me, u8 *op);
void placeFighter(s32 me, u8 *op, s32 a2);
u8 aiPlaceBeside(s32 me, u8 *op);
u8 aiRememberPlace(s32 me, u8 *op);
u8 aiOnlyColor(s32 me, u8 *op);
u8 aiInterrupt(s32 me, u8 *op);
u8 aiCheckPip(s32 me, u8 *op);
u8 aiCheckChronoCross(s32 me, u8 *op);
s32 aiNextChronoColor(s32 me, u8 *op);
void aiNop5F(void);
void aiNop60(void);
void aiNop49(void);
void aiNop4A(void);
void aiNop4C(void);
void aiNop4E(void);
void aiNop4B(void);
void aiNop64(void);
void aiNop50(void);
void aiNop51(void);
void aiNop52(void);
void aiNop53(void);
void aiNop54(void);
void aiNop63(void);
void aiNop5D(void);
void aiNop5E(void);
void aiNop61(void);
void aiNop68(void);
void aiNopA8(void);
void aiNop88(void);
void aiNop8A(void);
void aiNop94(void);
void aiNop95(void);
void aiNop98(void);
void aiNop99(void);
void aiNop9A(void);
void aiNop82(void);
void aiNopAC(void);
void aiNopA1(void);
void aiNopB6(void);
void aiNop9B(void);
void aiNop9C(void);
void aiNopBC(void);
void aiNopB4(void);
void aiNopBB(void);
void aiNopBD(void);
void aiNop9D(void);
void aiNopE1(void);
void aiNopE4(void);
void aiNop92(void);
void aiNop93(void);
void aiNopUnused2(void);
void aiNop32(void);
void aiNop36(void);
void aiNop37(void);
void aiNop3A(void);
void aiNop3B(void);
void aiNop3E(void);
void aiNop46(void);
void aiNop40(void);
void aiNop42(void);
void aiNop43(void);
void aiNop44(void);
void aiNop45(void);
void aiNop4D(void);
void aiNop4F(void);
void aiNop69(void);
void aiNop6A(void);
void aiNop6B(void);
void aiNop6C(void);
void aiNop6D(void);
void aiNop71(void);
void aiNop72(void);
void aiNop73(void);
void aiNop79(void);
void aiNop7E(void);
void aiNop7F(void);
void aiNop8B(void);
void aiNop9E(void);
void aiNop9F(void);
void aiNopA0(void);
void aiNopA3(void);
void aiNopA5(void);
void aiNopAA(void);
void aiNopAD(void);
void aiNopB9(void);
void aiNopBA(void);
void aiStoreFieldColors(void);
void moveStepStart(u8 me);
void moveYStep(s32 me);
void moveYAll(void);
void aiStartTurns(void);
void aiStartDown(void);
void aiStartHit(void);
void aiRunScripts(void);

#endif
