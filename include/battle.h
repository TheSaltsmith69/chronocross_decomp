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
    u8 weaponKind;            /* 0x03 */
    s16 attack, defense, evade;   /* 0x04 */
    s16 magic, magicDefense;       /* 0x0A */
    u8 hitsHarder, takesLess; /* 0x0E, accessories: * 5 / 4 to what it deals, * 3 / 4 to what it takes */
    s32 immune0, immune1, resists; /* 0x10, status, kinds of attack */
    s16 percent[6];   /* 0x1C, of attack, aim, defense, evade, magic, magic defense */
} FighterStats;
/* The part of a fighter that only the battle knows. */
typedef struct {
    s16 wait;         /* until its turn */
    s16 gridRow;           /* 0x02, highest row of the grid it can use now */
    SVECTOR lookPoint, middle; /* 0x04, where the camera looks */
    void *model;      /* 0x14 */
    void *actorMemEnd; /* 0x18, end of the memory for model and actor */
    u8 pad1C[8];
    Actor *actor;     /* 0x24 */
    void *weapon;     /* 0x28, its model */
    u8 pad2C;
    u8 panelOn, unused2E;  /* 0x2D, its panel is drawn */
    u8 angle;         /* 0x2F, 0x40 is a full turn */
    u8 hasStatusSign, robbed; /* 0x30, robbed: nothing more can be stolen from it */
    s16 stamina;      /* 0x32, in tenths, at most 70; an attack takes 10, 20 or 30 */
    s32 x, y, z;      /* 0x34, its place */
    u8 pad40[4];
    u32 status, status2; /* 0x44 */
    u8 who, statusSign, unused4E, unused4F; /* 0x4C, character or kind of monster */
    s16 topRow;          /* 0x50, highest row of the grid with an element */
    u8 weaponDrawn;   /* 0x52 */
    u8 homeAngle;     /* 0x53 */
    s32 weaponSize;   /* 0x54 */
    s32 statusAtStart; /* 0x58 */
    u16 hidden, staysWhenDown, noTarget; /* 0x5C, staysWhenDown: the battle goes on even if it has no HP */
    u8 unused62;
    u8 defends;       /* 0x63 */
    u16 panelX, panelY; /* 0x64, place of its panel */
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
    u8 timers[0x28];  /* 0x3E0, turns until each status ends */
    FighterStats stats; /* 0x408 */
    u8 pad430[4];
    u8 lastTarget, lastTarget2, unused436, menuLine; /* 0x434, menuLine: where its menu was left */
} Fighter;
/* The same from FighterState on: the code has both addresses. */
typedef struct {
    FighterState s;
    u8 rest[sizeof(Fighter) - sizeof(FighterState)];
} FighterStates;

/* Status, in FighterState.status and Character.status. */
#define STATUS_FATIGUE 0x2000      /* attacks take a quarter more stamina */
#define STATUS_SLEEP   0x4000      /* cannot act, defense * 3/4, is always hit; ends with the hit */
#define STATUS_CONFUSED 0x100000   /* its script chooses, and anybody can be the target */
#define STATUS_FROZEN  0x20000000  /* cannot act; the battle is lost if the whole party cannot */
#define STATUS2_VIGORA 0x20000     /* in FighterState.status2: what one does costs no stamina */
#define STATUS_DOWN    0x80        /* no HP */

/* What an enemy or an event wants a fighter to do. */
typedef struct {
    u16 targets;      /* a bit for each */
    u16 which;        /* attack or element */
    u8 kind;          /* 0: attack, 1, 2, 3, 6: element */
    u8 stage;
    u8 given, motion; /* 0x06 */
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
    u8 downStarted, hitStarted;    /* 0x189, the parts for being down and for being hit have been started */
    u8 moves;         /* 0x18B, up or down: 0: no, 1: does, 2: done */
    u8 pad18C[0x14];
    u8 unused1A0, unused1A1;
    u8 moved, unused1A3, moveHow, stepsLeft, moveDown, team; /* 0x1A2 */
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
    u8 running[0x20];    /* 0x684, the scripts that run, 0xFF: none */
    s16 args[8];      /* 0x6A4, of the command */
    Order orders[9][5]; /* 0x6B4 */
    s16 norders[9];   /* 0x81C, less 1, -1: none, -2: just done */
    u8 nextTurn, orderStep, orderDropped, namesLettered; /* 0x82E, namesLettered: enemies of one kind get a letter behind the name */
    u8 partners[6];   /* 0x832 */
    u8 orderTraps, pipForm; /* 0x838, the order's element is always caught; the form that Pip changes to */
} BattleScripts;

/* The battle in general. */
typedef struct {
    RECT r[10];
    u8 pad50[8];
    u8 listState, listFrom, listChanged, listReady; /* 0x58, the list of elements: 2, 1: comes in, 0: there, 3: goes, 4: gone */
    s16 listX, listY, blinkStep, slideStep; /* 0x5C */
    u8 rowsShown, unused65, namedRow, nameStep; /* 0x64 */
    s16 helpedColumn; /* 0x68, element whose help text is ready, 0xFF: none */
    u8 chosenStep, fieldStep; /* 0x6A, the chosen element goes to the top; the field's colors move */
    u8 nameX[10], countX[10]; /* 0x6C */
    u8 helpLines, color; /* 0x80 */
    s32 flags;        /* 0x84, of the element */
    u8 pad88[0xA];
    u16 element;      /* 0x92 */
    u8 columnFonts[0x50]; /* 0x94 */
    s16 gridRow;      /* 0xE4 */
    u8 fieldSteps, fieldReplaced, fieldWait, isTech, cursorOn, gridFrom, caster, caster2, caster3; /* 0xE6, caster to caster3: 0xFF: none */
    u8 targets[9];    /* 0xEF, 0xFF: end */
    u16 targetBits;          /* 0xF8, the same as bits */
    u8 target, targetKind;   /* 0xFA */
    u8 padFC[4];
    u8 running;       /* 0x100 */
    u8 fighter;       /* 0x101, whose turn it is */
    u8 menuChose, menuPage; /* 0x102, 1: main, 2: target or grid, 3: attack or cast */
    s16 unused104, line; /* 0x104, line of the cursor, or column in the grid */
    u8 choice;        /* 0x108 */
    u8 inCombo;          /* 0x109, the element grid was opened in the middle of a combo */
    u8 menuNext, menuMember; /* 0x10A, whose menu it is, menuNext: who comes next + 1 */
    s16 pulse, pulseUp, cameraTurn; /* 0x10C */
    u8 cameraShot, comboBegun, runsAway; /* 0x112, in gMenuCameraShots */
    u8 idle;          /* 0x115, no action is being played */
    s16 ncommands;    /* 0x116, less 1 */
    u8 enemyFirst;          /* 0x118, not 0: an enemy comes first */
    u8 attackReady, scriptTurn; /* 0x119, the fighter whose script has its turn, 0xFF: none */
    u8 broken;        /* 0x11B, a combo an enemy has broken into: 1 + the fighter, ... */
    u8 brokenTarget, resumes; /* ... its target, and that there is one */
    u8 kind, which;   /* 0x11E, of the action: 0: attack 0 to 2, 1: element */
    u16 effect;       /* 0x120, of the attack or element, for gElementEffects */
    u8 hitAnswers, partyStopped; /* 0x122 */
    s16 lastMember, nextMonster;  /* 0x124, the last member of the party, the number of the next monster */
    u8 comboAttacks[7]; /* 0x128 */
    u8 ncombo, soundsOn, defending[3], comboDone, panelFrames[3]; /* 0x12F */
    s16 comboStamina;         /* 0x138, stamina that a combo can use: its own and what STATUS2_VIGORA gives */
    u8 orderRuns, actionEnded, leaving, unused13D; /* 0x13A */
    s16 messageTime;  /* 0x13E */
    s16 messageOpen;  /* 0x140 */
    u8 noTarget, turnsHeld, displayOn, stealChance; /* 0x142 */
    s16 chances[3];      /* 0x146, chances to hit, percent */
    s16 comboBonus[3];      /* 0x14C, [0]: and how far the combo has raised them */
    u8 lastTargets[3], lastFighter; /* 0x152, last target of each, and who attacked last: the combo goes on if both are the same */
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
    u8 kept, keptSlot, cancelled, arrived, pipModel; /* 0x28 */
} FighterLoad;

/* A place of the camera. */
typedef struct {
    u8 flags;         /* 1: look from the fighter to the target, 2: of an enemy */
    u8 angle;
    s16 distance;
    u8 pad4[4];
    u8 turn;          /* 0x08, how fast it goes round */
    u8 unused9;       /* 1 in those with flag 1 */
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
typedef struct { u16 pad0, n; u16 x, y, clutX, clutY; u16 offsets[1]; } Font; /* as ShapeFile in game.h */
/* A text that is typed out. */
typedef struct {
    u8 *next;         /* what is loaded next, ... */
    u8 *text;         /* 0x04, start */
    u8 *back;         /* ... and where it goes on after a name that has been put in */
    u16 *buffers[2];  /* 0x0C */
    u8 *shown;        /* 0x14, start of the page */
    u16 vramX, vramY;     /* 0x18, place in the video memory */
    u16 nloaded, nread; /* 0x1C, letters */
    s16 x, y;         /* 0x20 */
    u8 loading, buffer, isMessage, inserted;
    u8 r, g, b, window;  /* 0x28 */
    u16 length;       /* 0x2C */
    s16 wait;         /* 0x2E, frames */
    u16 nwaits;
    u8 endState, noButton, waits, firstLetter, ownPlace, on; /* 0x32, waits: 1: now, 2: done */
    u8 pageU, pageV, pagePlane, pageLeft; /* 0x38 */
    u16 windowX, windowY;     /* 0x3C, place of its window */
    u16 ntext, nlines; /* 0x40 */
} TextWindow;
/* A message that waits to be shown. */
typedef struct {
    u16 what;         /* item, from 0x200 on an element, ... */
    u16 who;          /* ... and character, from 0x40 on a monster, that the text names */
    u8 text, stage;   /* stage: 0: nothing, 1: wanted, 2: loads, 3: is shown */
    u8 ready, pad7;    /* 0x06 */
} Message;
typedef struct { u16 offset, columns, lines, width; } TextEntry; /* as FieldText in field.h */
/* A window that opens and closes. */
typedef struct {
    s16 x, y, w, h;
    s16 nowW, nowH;
    u8 unusedC, done, closes, slow;
    s16 openX, openY;     /* 0x10, place again */
    s16 stepW, stepH;     /* 0x14, what is added, ... */
    s32 fineW, fineH;     /* 0x18, ... to this, * 4096 */
    u16 nsteps;       /* 0x20 */
    u8 speed, pad23;
} BattleWindow;
typedef struct {
    u16 caught[0x20]; /* elements that traps of the party have caught, ... */
    u8 ncaught[0x20]; /* ... and how many of each */
    u16 traps[2];       /* 0x60, element that the trap of the party (0), of the monsters (1) waits for */
    u8 catcher[6], caughtPlace[6]; /* 0x64, for each monster: whose element it has caught and the place in the grid, ... */
    u16 caughtElement[6];       /* 0x70, ... the element */
    s16 sealTurns[2]; /* 0x7C */
    u8 sealed, sameColors; /* 0x80 */
    u8 trapState, showsColors; /* 0x82, 0: none, 1: set, 2: was set in this action, 3 and 4: has caught (party, monsters) */
    u8 colors[8];        /* 0x84, colors of the last elements */
    u8 n;             /* 0x8C */
    u8 shownColors[7]; /* 0x8D */
    u8 colorAdded;    /* 0x94 */
    u8 endWait;           /* 0x95, frames that the battle still waits */
    u8 hasStolen, nstolen; /* 0x96 */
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
    u8 unused2E, targetElement;
    u32 immune[2];    /* 0x30, status */
    u32 weak[2];      /* 0x38, status that comes twice as easily */
    u8 pad40[8];
    u32 byStatus[2];  /* 0x48 */
    u32 toStatus[2];  /* 0x50 */
    u32 resists, goodAgainst;     /* 0x58, bits of status2 of the other: ... */
    s16 nattack, nmagic;           /* 0x60 */
    s16 chance;       /* 0x64, to hit */
    s16 damage;       /* 0x66, -1: none possible */
    s16 power;        /* 0x68, of the attack or the levels up and down */
    s16 colors;       /* 0x6A, of element, target and field, 1000: neither good nor bad */
    u8 miss, n, who, target;       /* 0x6C */
    u8 resisted, critical, unused72, criticalRange;
    s16 strength, strengthBefore, reduced, reducedBefore, colored;   /* 0x74, damage step by step */
    s16 percent;      /* 0x7E, added at the end */
    u8 time;          /* 0x80, how long a status lasts */
    u8 works;
    u8 trapped, partners[3];   /* 0x82, partners: who else acts, 0xFF: nobody */
    u8 color, toColor;             /* 0x86, 0 to 5 */
    u8 attackColors[7], targetColors[7], fieldColors[7];     /* 0x88, for each color: of the attack, of the target, of the field */
    u8 casterTime, absorbs, pad9F; /* 0x9D */
    s16 attack, magic;             /* 0xA0 */
} BattleHit;
/* Status of a character, 0, 1: from the equipment, 2, 3: in this battle. */
typedef struct { u8 pad0[0xA8]; u32 w[4]; } CharacterStatus;
#define charStatus(c) (((CharacterStatus *)(c))->w)
/* A box of the display that opens. */
typedef struct {
    u16 x, y, w, h;
    u16 nowW, nowH;       /* 0x08, size now * 256, ... */
    u16 stepW, stepH;       /* 0x0C, ... and what is added */
    u8 grows, on, speed, state; /* 0x10, state: 0: closed, 1: opens, 2: open */
} HudBox;

/* What an encounter consists of: the monsters and where the fighters stand at the start. */
typedef struct {
    u8 monsters[3];   /* kinds, 0xFF: none, ... */
    u8 counts[3];     /* ... and how many of each */
    u8 place[9];      /* low half: x, high half: z */
    u8 flags;         /* 0x0F, 1: the party is made of monsters, too (gMonsterParty) */
    u8 staysWhenDown;           /* 0x10, a bit for each monster that does so, ... */
    u8 angle[9];
    u8 star;          /* 0x1A */
    u8 canBeChosen;           /* 0x1B, ... the ones that can be chosen as targets */
} Formation;
typedef struct { s16 statusTime, staminaRecovery, flags, pad6; } FighterBonus;

/* The bits of BattleChar.flags one by one, and two of its fields together. */
typedef struct {
    u8 pad0[0x14];
    u32 dead : 1, present : 1, f2 : 1, middleView : 1, n : 6, modelEyes : 1, f11 : 1, eyes : 1, f13 : 2, fullSet : 1, f16 : 15, low : 1; /* low: HP at most a quarter */
    u8 pad18[8];
    u32 status, status2;     /* 0x20, status in battle */
    u8 pad28[8];
} BattleCharBits;
#define charBits(i) (((BattleCharBits *)gBattleChars)[i])
/* A command of the player that waits. */
typedef struct { u16 kind, which; } Command;

/* main EXE */
extern u8 gMiddleView; /* a fight seen from the middle */
extern u8 gEffectRuns;
void drawContinueWindow(u32 *ot, s32);
extern char gGirlName[];        /* "Girl" */
extern s32 gCameraLensNew;           /* camera: how long it moves */
extern VECTOR gTargetPlace;        /* result of RotTrans */
extern u16 gEncounter;           /* place in the world */
extern char gSaveNames[][16];    /* names of the characters */
extern u8 *gSmallFont;           /* small font */
s32 buttonForAction(s32, s32 action);
void toolsNotify(s32, s32, void *);
u8 timelineIsRunning(s32);
void flashMask1(s32, s32, s32, s32, s32);
void flashMask0(s32, s32, s32, s32, s32);
u8 cameraScriptRunning(s32);
void cameraSetLens(s32);
void shapeDrawResource(s16 x, s16 y, Resource *font, s32 n, void *ot, s32 blend, s32 color); /* draw a sprite of a font */
void soundPlay(u16 sound, s32 voices, s32 pan, s32 volume);
extern Actor *gPartyActor0;
extern Actor *gPartyActor1;
extern Actor *gPartyActor2;
s32 randomRange(s32 low, s32 high);               /* a random number from low to high */
void actionStart(void);
void timLoadAt(void *file, s32 clutX, s32 clutY, s32 x, s32 y);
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
extern s32 gAttackHand;           /* hand of the attack */
extern s8 gLightTasks[];          /* for each light, how many tasks change it */
extern Resource *gAttackResources;     /* files of the attack */
extern s32 gAttackBefore;           /* attack before this one, -1: none */
extern s32 gGenStartedLast;           /* name of the generator that was started last */
extern SVECTOR gShadowLight;       /* where the light for the shadows is */
extern s32 gShadowDark;           /* how dark a shadow is */
extern s32 gCameraStartedLast;           /* name of the camera script that was started last */
extern CVECTOR gBackColorKept;       /* background color of the light, kept; cd: it is */
s32 ratan2(s32 y, s32 x);
void errorStop(void);                    /* stop with an error */
void errorPrint(char *fmt, ...);          /* print an error, stop */
void timelineStartNow(void *script, s32 name); /* start a generator */
void controllerRumble(Controller *, s32 small, s32 big); /* rumble */
void cameraScriptStartByName(s32 name);      /* start a camera script, by name */
void cameraScriptStartRes(Resource *);       /* the same */
void soundPlayData(void *, s32, s32 pan, s32 volume);
void actorGetTexturePos(Actor *, s16 *x, s16 *y); /* place of its texture */
void actorSetDraw(Actor *, void *draw);
void actorResetDraw(Actor *);                /* draw it as usual */
void actorSetEyes(Actor *, s32 n);           /* eyes: 0 open */
void rotDifference(SVECTOR *from, SVECTOR *to, SVECTOR *out);   /* out = to - from for angles, the short way round */
s16 *scriptVar(Actor *, s32 n);              /* variable of a script, 0x80: one for all */
u8 *actorGetFileHead(Actor *);
void dirAndDistGround(VECTOR *from, VECTOR *to, VECTOR *dir, s32 *dist); /* on the ground */
void dirAndDist(VECTOR *from, VECTOR *to, VECTOR *dir, s32 *dist);      /* with the height */
void dirAndDistToTouch(Actor *mover, Actor *touched, VECTOR *dir, s32 *dist, s16 point); /* until they touch */
void actorPlaceToTouch(Actor *mover, Actor *touched, VECTOR *pos, s16 point);  /* where they touch */
void actorGetSidePos(Actor *, u32 side, VECTOR *pos); /* 0: middle, 1 to 4: sides */
void ovalPoint(s32 radiusX, s32 radiusZ, s32 turn, s32 angle, VECTOR *);      /* point of an oval */
void *actorTaskStart(Actor *, void *func);   /* start a task */
void actorTaskEnd(void *task);               /* end it */
void *actorTaskNext(void *prev, void *func); /* next task with this function */
extern Resource *gEffectModel;     /* model that is being loaded */
extern SVECTOR gCameraPos;       /* camera: where it is ... */
extern SVECTOR gCameraLookAt;       /* ... and what it looks at */
extern u16 gCameraRoll;           /* its roll */
extern u8 gFogOn;            /* fog is on */
extern u8 gTimeShifterNow;            /* the Time Shifter works at this moment */
extern s16 gBigStackUses;           /* how many calls use the big stack */
extern s8 gFrameVblanks;            /* a frame takes at least so many vertical blanks, ... */
extern s8 gFrameVblanksLeft;            /* ... for this one so many are left */
extern u8 gBigStackTop[];          /* top of the big stack */
extern s32 gDepthShift;           /* depth is shifted by this for the ordering table */
extern s32 gMostVerts;
extern u8 gDevKeepsEffect;
void colorMul(CVECTOR *dst, CVECTOR *colorA, CVECTOR *colorB);        /* colorA * colorB, 0x80 is 1 */
void numberToText(s32 val, u8 *digits, s32 max, s32, s32);   /* digits[0]: how many, then the lowest first */
void effectStartWhenLoaded(void);
void genOffByName(s32 name);                 /* stop the generators with this name */
void genOnByName(s32 name);                  /* let them go on */
void effectLoad(s32 n);                      /* load the program of effect n */
void cameraLook(void);                       /* set the camera */
void actorAttachPoint(Actor *, s32 n, SVECTOR *pos, MATRIX *); /* place of a part of it */
void cameraScriptEndByName(s32);
void cameraMoveTo(SVECTOR *eye, SVECTOR *target, s32, s32 speed);    /* move the camera */
Particle *particleMakeAll(ParticleGen *);    /* make a particle */
void taskDraw(void *task);                   /* run it now */
void charsSetFog(s32);
void soundPlayByName(s32 name, s32, s32, s32);
void songFade(s32 song, s32 frames, s32 volume);
void actorFreeShadowCopy(Actor *);

extern u8 gAttackLoaded;            /* the files of an attack are in memory */
extern CVECTOR gModelColor;       /* for drawing: color, cd: flags, ... */
extern u16 gModelTPage;           /* ... texture page */
extern s32 gAttackScripts; /* 0: over, 1: script 2 of the attacker runs, 2: script 3 */
extern u8 gDevMemCallers;            /* outside a console's 2 MB: only a development machine has memory there */
void actorDrawFT3(Actor *, void *prims, s32 count, u32 *ot);    /* POLY_FT3 */
void actorDrawFT4(Actor *, void *prims, s32 count, u32 *ot);    /* POLY_FT4 */
void toolsFileLoaded(Resource *, s32, s32 file);
char *fileNameOnPc(s32 file);                /* its name on the PC */
void resourceSetName(Resource *, u32 name);  /* give it another name */
s16 *boneListParents(Actor *, s16 bone, s16 *count); /* the bones from the root to this one */
void boneListPose(Actor *, s16 n, s16 *list, s16 time);    /* pose at this time */
void boneListMatrices(Actor *, s16 n, s16 *list); /* their matrices */
void boneListWorldMatrices(Actor *, s16 n, s16 *list, s16 frames); /* where it was then */
void actorSetMoreMotions(Actor *, void *motions);
void actorClearMoreMotions(Actor *);         /* back to its own motions */
void curveMiddlePoint(s32 t, SVECTOR *points, SVECTOR *);     /* point of a smooth curve near three */
void listInsert(void *after, void *node);    /* put into a list */
void listRemove(void *node);                 /* take out of it */

/* battle program */
extern u16 gGroundDepthNext;           /* how far the ground goes back in the ordering table */
extern u8 gNumbersStay;            /* 1: keep the numbers on the screen, one below the other */
extern ShownValue *gNumbers; /* the damage numbers on the screen */
extern Resource *gOpeningFile; /* the effect program for the start of a battle */
extern u8 gBgDecoreOn; /* 0: the action has turned off what decorates the background */
extern s16 gGroundDepth;           /* for drawing the ground: as gGroundDepthNext, ... */
extern s16 gGroundTranslucent;           /* ... half transparent, ... */
extern s16 gGroundHow;           /* ... how, ... */
extern s32 gGroundColor;           /* ... color (CVECTOR) */
extern BattleChar gOtherCaster;    /* a caster that is no character, ... */
extern BattleChar gOtherTarget;    /* ... and a target */
extern u8 gActionBit;            /* number of the first bit in BattleChar.color */
extern s32 gOldMostVerts;           /* keeps gMostVerts */
extern Resource *gFontFile;
extern u8 gShadowCorners[];          /* corners of a shadow, 8 for each place of the light; [7]: how many */
extern RECT gPictureFrom1;          /* TIM rectangles to blend, ... */
extern RECT gPictureFrom2;
extern DVECTOR gPictureTo;       /* ... and where to */
extern s32 gHitIsWorkedOut;           /* the damage of this hit has been worked out */
extern TrailNode *gTrailNodes;    /* memory for the trails: 400 nodes */
extern Resource *gAttackPacked;     /* more files, packed inside those of the attack */
extern BattleChar *gHitTargetCopies;   /* targets of the last four hits, 9 each: copies, ... */
extern BattleChar *gHitTargets[4 * 9];   /* ... the originals, ... */
extern s32 gHitTargetCounts[4];        /* ... and how many */
extern s32 gHitNow;           /* hit that the scripts are at, ... */
extern s32 gHitNext;           /* ... and the next one to fill */
extern TrailList gFreeTrailNodes;     /* free nodes */
extern FileLoad gAttackLoads[];
extern s32 gAttackFile;           /* file of the attack */
extern BattleCharFunc gOldTargetFunc;   /* keeps gTargetFinder */
extern u8 gLoadCancelled;
void fighterDrawFT3(Actor *, void *data, s32 count, u32 *ot);   /* POLY_FT3 */
void fighterDrawFT3Far(Actor *, void *data, s32 count, u32 *ot);
void fighterDrawFT4(Actor *, void *data, s32 count, u32 *ot);   /* POLY_FT4 */
void fighterDrawFT4Far(Actor *, void *data, s32 count, u32 *ot);

extern u8 gOrderStep1, gOrderStep2, gOrderStep3, gOrderStep4;   /* steps of an order */
extern u8 gListNameWanted; /* the name of the element has to be copied */
extern s32 gGroundPlacesX[], gGroundPlacesZ[];       /* places on the ground, x and z */
extern u16 gPanelsX[][3];
extern u16 gPanelsY;
extern u16 gFighterBits[];                     /* a bit for each fighter */
extern u8 gLeavingCount;
extern s16 gMonsterRaise;                       /* how far a monster is below the party */
extern struct { u16 hp, max; } gKeptHp;                   /* HP kept while a fighter changes, most HP */
extern s32 gKeptStatus;
extern u8 gNewModelHasEyes;
extern u32 *gFighterTableFile, *gFighterModelFile, *gFighterWeaponFile;   /* files: tables, model */
extern s32 gMarkerSprites[4];                    /* sprites of the marker */
extern u8 gFrameColors[];                   /* colors of frames */
extern u8 gElementFonts[];                      /* font for each color of an element */
extern u8 gColorNumber[];                      /* bit of a color to its number */
extern SVECTOR *gMarkerCorners[];                /* corners of the marker */
extern u8 gTargetAllNames[];                      /* "all", ... */
extern u8 gColorGlyphs[], gButtonGlyphs[];
extern u8 gGlyphWidths[];                      /* widths of the glyphs from 90 on */
extern u32 gStatusBits[];                     /* a bit for each status */
extern u8 gLetterGlyphs[];                      /* letter to glyph */
extern void (*gMenuActions[])(s32);            /* what a button does: stage of the menu * 4 + line */
extern CameraShot *gMenuCameraShots[4];
extern s32 gMenuCameraMoved, gFlashEndsNext;
extern u8 gCameraTarget;                        /* target the camera looks at */
extern u8 gMenuWaits asm("gCameraTarget + 1");  /* the menu waits for an enemy */
extern u8 gMonsterListStep; /* step of the list that Big Catch and so on open */
extern u8 gSmallTextRow[0x10];
extern u16 *gTextMemory1[], *gTextMemory2[], *gTextMemory3[], *gHelpMemory1[], *gHelpMemory2[], *gHelpMemory3[];   /* text drawn into memory */
extern u8 gDigits[];                      /* digits of a number, 0xFF: nothing */
extern u16 gCanBeChosen;                       /* fighters that can be chosen, as bits */
extern u8 gBattleButtons[3];                     /* the button: 1 right, 2 down, 3 left, 4 up, 5 yes, 6 no, ... */
extern u8 gButtonsWork;                        /* buttons work */
extern HudBox gHudBoxes[];
extern u32 gDisplayOt[2];                    /* ordering table of the display */
extern s32 gHudPackets;                       /* its packets that change: 2 * 0x4B0, ... */
extern s32 gListMemory;                       /* ... and the others: 2 * 0x2580 */
extern s32 gHudPacketHalf, gListPacketHalf;           /* the halves in use */
extern u8 *gHudPacket, *gListPacket;          /* next free ones */
extern RECT gShownArea, gDrawnArea;          /* the frame buffers: shown, drawn */
extern s32 gHudHalfOdd, gListHalfOdd;
extern s32 gDisplayFonts[];                     /* fonts of the display */
extern u8 gListMemoryThere;                        /* gListMemory is there */
extern s16 gWaitFrames; /* frames that the scripts wait, for battleFrames */
extern u8 gFieldColors[12];                    /* the field: colors of the last three elements, 4 steps of moving for each, ... */
extern u8 gFieldColorsNext[12];                    /* ... and what is to come in */
extern u8 gDisplayStackTop[];                      /* top of the stack for the display */
extern u16 gBattleMenuX, gBattleMenuY;           /* place of the menu */
extern s16 gStatusSignsX[], gStatusSignsY[];
extern u32 gStaminaColors[];                     /* colors of the three attacks for each stamina */
extern s16 gAttackLevels[];
extern s32 gElementNameOfPlayer;
extern u8 gDisplayVblankRuns;
extern s16 gListSlideX[];                     /* the list slides in: place, 0: end, ... */
extern u8 gListSlideSprites[];                      /* ... sprite, ... */
extern u16 gListSlideBackX[];                     /* ... part behind it that has to be kept */
extern u8 gListSlideBackW[];
extern u8 gListBlinkSprites[];
extern s32 gListBlinkFrames;
extern u8 gDisplayNameWanted;
extern u16 gComboShapesX[], gComboShapesY[];       /* corners of the shapes for the attacks, ... */
extern u8 gComboShapeColors[];                      /* ... and colors, 0x7F: blinks */
extern u8 gComboBlinkAgain;
extern u16 gComboBlink; /* brightness that the shapes lose */
extern u8 gBackgroundReady; /* the picture behind the list can be kept */
extern u32 gMenuLineColors[4];                    /* colors of the four lines of the menu */
extern u16 gGridPlace;                       /* place in the grid */
extern u8 gHitWho;                        /* who acts */
extern u8 gDisplayOn;
extern Resource *gBattleFonts[];                     /* fonts */
extern u8 gWindowStates[];                      /* windows: 0: none, 1: opens or closes, 2: open */
extern BattleWindow gBattleWindows[5];           /* 3, 4: for text */
extern TextWindow gTextWindows[2];
extern Message gMessages[16], *gMessage;
extern u8 gMessageShown, gMessageNext;            /* message that is shown, next free one */
extern u8 *gBattleTexts;                       /* the texts */
extern u16 gWindowSteps;
extern s16 gLetterPageX;
extern u8 gSpeedButtonsWork;                        /* L2 and R2 change the speed */
extern s32 gTextFrameOdd; /* flips with every vertical blank */
extern u8 gTextWindow; /* which of gTextWindows is drawn */
extern u8 gBattleTextColors[][3];                   /* colors of text */
extern u8 gBattleTextNumbers[][4];
extern u8 gUnused92E1;
extern u8 gEndFrames;                        /* frames until the battle ends */
extern s32 gBattleVblankCall1[2], gBattleVblankCall2[2], gBattleVblankCall3[2]; /* what every vertical blank calls */
extern u8 gDefendStarts; /* somebody has begun to defend */
extern u8 gBattleTestQuiet;
extern u8 gMayEnd; /* 0: the battle goes on though nobody is left */
extern s32 gBattleBuffer;
extern s32 gAttackScripts; /* 0: over, 1: script 2 of the attacker runs, 2: script 3 */
extern FieldState gElementField;
extern BattleHit gHit;
extern u8 gElementFieldPower;
extern s16 gComboLimits[], gComboSpeeds[];       /* combo: limit of the chance to hit and how it gets there, percent */
extern u8 gTimerLengths[];                      /* how long each timer runs */
extern u8 gStatusTimers[];                      /* timer of each status, 32 for each word */
extern u32 gTimedStatus[];                     /* status that ends by itself */
extern s8 gWeaponLuck[];                      /* luck, percent, 16 for each kind of weapon, the last one is a critical hit */
extern u8 gOppositeColor[];                      /* the opposite color */
extern u16 gColorPower[];                     /* power for each number of colors on its side */
extern s16 gColorCounts[];
extern u8 gFieldSprites[];                      /* sprites of the field */
extern u8 gFieldColorPlace[], gFieldCountGlyphs[];
extern struct { s16 left; u8 which; } gBlink;
extern u8 gBlinkWhich asm("gBlink + 2");
extern u8 gFontsLoaded;
extern u8 gFieldWholeColor;                        /* color of the whole field, 0: mixed */
extern u8 gBlinkClut[][32];
extern u16 gSavePiggyBoink; /* its strength, in the saved game */
/* The panels of the party. */
extern u8 gPanelsHideInScenes;
extern s32 gPanelHpColors[], gPanelStatus[];       /* colors of the HP, status that is shown */
extern s16 gPanelHp[], gPanelMostHp[];       /* HP, most HP */
extern s32 gStatusOfSign[];                     /* status for each sign */
extern u8 gStatusSprites[], gStaminaSprites[];
extern u16 gPanelStaminaX, gPanelStaminaY;           /* places in the panel: stamina, ... */
extern u16 gPanelHpX, gPanelHpY;           /* ... HP, ... */
extern u16 gPanelGridX, gPanelGridY;           /* ... grid, ... */
extern u16 gPanelNameX, gPanelNameY;           /* ... name, ... */
extern u16 gPanelLevelX, gPanelLevelY;           /* ... level */
extern s32 gPacketReserve;
extern u8 gColorSounds[];                      /* a sound for each color */
extern s32 gSaveSettings;                       /* gSave.settings, 1: the menu remembers the line, 2 and 3: goes to the best attack */
extern s32 gComboStarts; /* another fighter or target than last time */
extern u8 gComboTarget;                        /* target of the combo while the element grid is open, ... */
extern u16 gComboTargets;                       /* ... and as bits */
extern u16 gChosenElement;                       /* the chosen element */
extern u8 gLeaveMenu;                        /* 1: go to another character */
extern u8 gComboTried, gComboUsed, gMenuElementEnded;
extern s32 gCameraScriptName;                       /* name of a camera script */
extern u8 gDevEndlessElements;                        /* for tests: elements are not used up */
/* Settings for tests. */
typedef struct {
    u8 on, unused1, unused2, mode; /* 0x00 */
    u16 element;      /* in place of the chosen one */
    u8 pad6[0x7E];
    u8 quiet;           /* 0x84, not 0: neither music nor camera (gBattleTestQuiet) */
    u8 party[3];      /* 0x85, characters, 0xFF: as usual */
    u8 monsters[3];   /* 0xFF: as usual, 0xFE: none */
    u8 counts[3];
    u8 partyMonsters[3]; /* 0x8E */
    u8 pad91[3];
} BattleTest;
extern BattleTest gBattleTest;
/* The list window: the monsters that can be chosen. */
typedef struct { s16 file, known; } MonsterForm;
extern MonsterForm gMonsterForms[0x100];
extern u8 *gMonsterListText, *gMonsterListLengths, *gMonsterListForms; /* codes of its text, lengths of the lines, monster of each */
extern s16 gMonsterListColumn, gMonsterListRow, gMonsterListTop; /* column, line, first line */
extern u8 gMonsterListCount;                        /* how many */
extern s16 gMonsterListMostTop;                       /* most lines above */
extern u8 gMonsterListWho;                        /* the character */
/* Of single elements. */
extern u16 gRevivePercent[];                     /* percent of the HP with which one gets up again */
extern s32 gColorStatus[];
extern u8 gBigCatchStep;
extern u16 gPipTechs[];                     /* techs, 3 for each form of Pip */
extern u8 gPipWeapons[];                      /* kind of weapon of each form */
extern u8 gWetPaint;
extern u8 gTechWho;
extern u8 gTechEffect asm("gTechWho + 1"); /* number of the effect, kept while the hits change gBattle.effect */
extern u16 gTechDamage;
extern u8 gCatchRandom;
extern u8 gGridSource[3][8 * 10];             /* place in Character.grid of each place in the grid */
extern u16 gStolen[];                     /* what has been stolen, 0x8000: of the second list */
extern u8 gPartyFaces[];
extern s32 gStealFile; /* what can be stolen from each monster */
extern struct Unk76698 { u8 pad0[0x176]; s16 boinkChance; } gVramKept;
extern ScriptFile *gScriptFile;
extern Resource *gMonsterListFont;                       /* a font */
extern u8 gPartnerPlaces[];                      /* places in the grids of the partners */
extern u8 gOldCursorMemory;
extern u8 gComboGoesOn;
extern u8 gCasterCount;                        /* how many casters */
void filesCancel(void);
extern u8 gFormationStar;                        /* of the battle: 0x80: brings a star */
extern u8 gPartyKind; /* 1: the party is made of monsters, 2: encounter 0x1D8 */
extern u8 gBattleCameraMatrix[];
extern void **gResultTablesFile;
extern s32 gResultPicturesFile;
extern u16 gEncounter;                       /* the kind of battle */
extern u8 gBattleResult;                        /* its end: 0: won, 1: lost, 2: escaped */
extern u8 gMonsterParty[];                      /* the party when it is made of monsters, chosen in ov_monmenu */
extern s16 gCpuLines, gGpuLines;
void songChangeVictory(s32);
s32 songChangeVictoryStep(void);
void actionSetEndFunc(void *);
void func_803412F0(void);
extern u8 gPlayerLocked; /* the player cannot choose anything */
extern u32 gBattleFrame;                       /* frames */
extern char gCombinedNames[][12];                /* names of the three combined elements */
extern u8 gInterruptState; /* 1: a monster acts now, 2: it is done; never cleared in a battle */
extern u8 gListChosen;
extern u8 gBattleParty[3];                     /* the characters of the party, 0xFF: none */
extern BattleAction gAction;
extern Resource *gBattleFont;                       /* the font */
extern Resource *gFighterFiles[];
extern s16 gOrderCount; /* orders of the scripts that wait */
extern u8 gFighterCount;                        /* how many fighters, ... */
extern u8 gFighterList[10];                    /* ... and which */
extern Formation gFormation;
extern u16 gStartGrids[3][8 * 10];            /* grids at the start */
extern FighterLoad gFighterLoad;
extern u8 gUsedElementShown;
extern Battle gBattle;
extern Fighter gFighters[10];
extern FighterStates gFighterStates[10];
extern BattleScripts *gBattleScripts;
extern u8 gCasters[];                      /* the casters, 0xFF: end */
extern FighterBonus gFighterBonuses[];
extern u8 gColorHistoryFull; /* eight elements are noted: the next one starts anew */
extern u16 gActionElement;                       /* element of the action */
extern struct { void (*f)(void); } gElementEffects[]; /* what elements do; the attack is 0 */
extern u8 gFirstActionDone;
extern u8 gOnlyColor;                        /* only elements of this color do damage to monsters, 0: all */
extern s32 gColorLocks[];                     /* status that locks each color */
/* The scripts. */
extern u8 gCommandLengths[];                      /* length of each command; 0: it goes on by itself */
extern u16 (*gAiCommands[])(s32 me, u8 *op);  /* the commands: what is added to pc, 0x7FFF: end */
extern s32 gAiMayGoDown;
extern u32 gAiScript;                       /* script that runs, ... */
extern s32 gAiCommandsLeft;                       /* ... and how many commands it can still do in this frame */
extern s32 gAiFrameOdd; /* flips with every frame, for the slow speed */
extern u8 gAiTookTurn;
extern s16 gPipNeed1, gPipNeed2, gPipNeed3, gPipNeed4, gPipNeed5, gPipNeed6; /* colors that Pip needs to change */
extern u8 gChronoCrossOrder[];                      /* the colors of the Chrono Cross in the right order */
extern u8 gChronoCrossSpoilers[];                      /* another one that spoils it, for each color */
extern u8 gHitList[];                      /* who was hit */
extern u16 gStartFighters;                       /* the fighters at the start, as bits */
extern u16 gBeatenByColor[];                     /* monsters that went down, by the color of the element */
extern u16 gMonstersBeaten;                       /* monsters that are down, as bits */
extern u8 gNothingDropped; /* the battle leaves no items */
extern TextEntry *gScriptTexts;                /* texts of the scripts */
extern s16 gComboSteps[];                     /* combo: steps for each attack */
extern FileLoad gFileLoads[];
extern BattleChar gBattleChars[9];
extern Element *gBattleElements;
extern Command gCommands[16];          /* commands that wait; kind also has bit 15 */
extern u16 gTakingPart;                       /* the fighters that take part, as bits */
extern s16 gAttacksWaiting; /* attacks of the combo that wait */
extern char gMemNameChar[];                    /* outside a console's memory, as gDevMemCallers */

/* functions */
void groundDraw(Ground *g, u32 *ot);
void groundDrawFlat(SVECTOR *v, u16 n, ModelFT3 *face, u32 *ot);
void groundDrawShaded(SVECTOR *v, u16 n, ModelGT3 *face, u32 *ot);
void groundDrawShadedFog(SVECTOR *v, u16 n, ModelGT3 *face, u32 *ot);
void groundDrawFlatFog(SVECTOR *v, u16 n, ModelFT3 *face, u32 *ot);
void groundDrawCells(GroundCell *cells, u32 *ot, s16 *box);
void groundDrawCellsFog(GroundCell *cells, u32 *ot, s16 *box);
void groundDrawCellsFine(GroundCell *cells, u32 *ot, s16 *box);
void groundDrawCellsFineFog(GroundCell *cells, u32 *ot, s16 *box);
void groundFree(Ground *g);
Ground *groundMake(Model *model, s32 top);
void groundSortFlat(SVECTOR *v, u16 n, ModelFT4 *face, GroundCell *grid);
void groundSortShaded(SVECTOR *v, u16 n, ModelGT4 *face, GroundCell *grid);
void numberRemove(ShownValue *n);
void numberTask(ShownValue *shown);
s32 numberFindPlace(BattleChar *who, DVECTOR *offset, s32 len);
void numberShow(BattleChar *who);
void numberShowTarget(BattleChar *who);
void numberShowCaster(BattleChar *who);
void digitSecondPart(Particle *current);
void digitFirstPart(Particle *current);
void bgDecoreOff(void);
void bgDecoreOn(void);
s32 otherBattleChar(void);
void otherTargetSet(Actor *actor, s32 enemy);
void cameraLookFromTo(BattleChar *fromWho, BattleChar *toWho, s32 speed);
void battleVSync(void);
void battleOpeningFree(void);
void fightersFaceEachOther(void);
void actionPrepare(void);
void actionLoadEffect(void);
void actionBegin(void);
void actionRestore(void);
void actionEnd(void);
void shadowOnGround(SVECTOR *light, SVECTOR *point, SVECTOR *out);
void shadowDrawSideSmall(Actor *actor, u32 *ot, SVECTOR *middle, SVECTOR *curve);
void shadowDrawSideBig(Actor *actor, u32 *ot, SVECTOR *middle, SVECTOR *curve);
s32 scriptWaitFrame(Actor *actor);
s32 scriptMirror(Actor *actor);
s32 scriptMirrorOff(Actor *actor);
void debugStopped(char *what, char *stopper);
void stopMove(Actor *actor, char *stopper);
void reportHop(Actor *actor, char *stopper);
void stopOvalMove(Actor *actor, char *stopper);
void stopRotation(Actor *actor, char *stopper);
void moveStart(Actor *actor, s32 time, SVECTOR *to);
s32 MoveT(Actor *actor);
s32 MoveS(Actor *actor);
s32 PosMoveT(Actor *actor);
s32 VecMoveT(Actor *actor);
s32 scriptNop0E(void);
s32 scriptGetMoveDir(Actor *actor);
s32 scriptNop10(void);
s32 kz_OvalMoveS(Actor *actor);
s32 kz_GetStandPos(Actor *actor);
s32 kz_GetPos(Actor *actor);
s32 scriptSetPos(Actor *actor);
s32 kz_GetApproachPos(Actor *actor);
s32 kz_GetApproachPos2(Actor *actor);
s32 kz_GetELPos(Actor *actor);
s32 kz_GetRaitoPos(Actor *actor);
s32 kz_GetLenPos(Actor *actor);
s32 kz_GetKabuShockPos(Actor *actor);
s32 HopT(Actor *actor);
s32 scriptHopUp(Actor *actor);
s32 scriptHopDown(Actor *actor);
s32 scriptGetRot(Actor *actor);
s32 scriptSetRot(Actor *actor);
s32 Rot(Actor *actor);
s32 scriptBoneRot(Actor *actor);
s32 scriptBoneSpin(Actor *actor);
void pitchStart(Actor *actor, s16 time, s16 to, s16 unlock);
void pitchStop(Actor *actor);
s32 PitchDown(Actor *actor);
s32 scriptPitchBack(Actor *actor);
s32 scriptPitchToPos(Actor *actor);
s32 Look(Actor *actor);
s32 LookPos(Actor *actor);
s32 kz_RetMoveT(Actor *actor);
s32 scriptNop14(void);
s32 kz_FaceLockOn(Actor *actor);
s32 scriptFaceLockOff(Actor *actor);
s32 Kz_GeAttackData(Actor *actor);
s32 Kz_GetHokanFrame(Actor *actor);
s32 scriptNop87(void);
s32 kz_GetCommon(Actor *actor);
s32 kz_GetHitType(Actor *actor);
s32 kz_GetDeath(Actor *actor);
s32 kz_GetStatusL(Actor *actor);
s32 kz_GetStatusH(Actor *actor);
s32 kz_GetBtStatus0(Actor *actor);
s32 kz_GetBtStatus1(Actor *actor);
s32 kz_GetBtStatus2(Actor *actor);
s32 kz_GetBtStatus3(Actor *actor);
s32 kz_GetAttrib(Actor *actor);
s32 kz_GetMonBit(Actor *actor);
s32 kz_GetOption(Actor *actor);
s32 kz_Erase(Actor *actor);
s32 scriptGetSignal(Actor *actor);
s32 scriptSetSignal(Actor *actor);
s32 kz_GetModelNum(Actor *actor);
s32 kz_GetPnum(Actor *actor);
s32 kz_GetNumberTarget(Actor *actor);
s32 kz_CheckEquipGrandorion(Actor *actor);
s32 kz_CheckEquipBraveShield(Actor *actor);
s32 kz_CheckEquipBraveGoods(Actor *actor);
s32 kz_GetBeta(Actor *actor);
s32 scriptPartBlink(Actor *actor);
s32 scriptPartBlinkOff(Actor *actor);
s32 scriptShowWeapon(Actor *actor);
s32 scriptHideWeapon(Actor *actor);
s32 scriptColor(Actor *actor);
s32 scriptBlend(Actor *actor);
s32 scriptTexturePos(Actor *actor);
s32 scriptClutPos(Actor *actor);
s32 scriptShadowOn(Actor *actor);
s32 scriptShadowOff(Actor *actor);
s32 kz_CallDamage(Actor *actor);
s32 kz_CallDamageTarget(void);
s32 kz_ChgEye(Actor *actor);
s32 kz_BlinkOn(Actor *actor);
s32 scriptBlinkOff(Actor *actor);
s32 scriptCamera(Actor *actor);
s32 scriptCameraStop(void);
s32 scriptGenerator(Actor *actor);
s32 scriptGeneratorAlways(Actor *actor);
s32 scriptGeneratorForget(void);
s32 scriptScreenColor(Actor *actor);
s32 scriptColorFade(Actor *actor);
s32 scriptMeshColorFade(Actor *actor);
s32 kz_SoftFadeRGB(Actor *actor);
void softFadeStop(Actor *actor);
s32 kz_LightPosEL(Actor *actor);
s32 scriptLightPos(Actor *actor);
s32 scriptLight(Actor *actor);
s32 scriptKeepBackColor(void);
s32 scriptRestoreBackColor(void);
s32 scriptBackColor(Actor *actor);
s32 kz_DisElemMotion(Actor *actor);
s32 kz_EnaElemMotion(Actor *actor);
s32 scriptScale(Actor *actor);
s32 scriptBoneScale(Actor *actor);
s32 scriptBoneScaleReset(Actor *actor);
s32 scriptSoundAt(Actor *actor);
s32 scriptNop34(void);
s32 scriptSound(Actor *actor);
s32 scriptTakeCaster(Actor *actor);
s32 scriptTakeTarget(Actor *actor);
s32 scriptTakeTargets(Actor *actor);
s32 scriptWaitTaken(Actor *actor);
s32 scriptGetCasterVar(Actor *actor);
s32 scriptGetTargetVar(Actor *actor);
s32 scriptSetCasterVar(Actor *actor);
s32 scriptSetTargetVar(Actor *actor);
s32 kz_CallDamTarget(Actor *actor);
s32 kz_CallDamTargetAll(Actor *actor);
s32 scriptRumble(Actor *actor);
s32 kz_LinkEid(Actor *actor);
s32 scriptSwapPicture1(Actor *actor);
s32 scriptSwapPicture2(Actor *actor);
s32 kz_TimRectTo(Actor *actor);
s32 scriptSwapPictures(Actor *actor);
TrailNode *Kz_afImgProcCreate(Actor *actor, s32 i, void *draw);
void trailNodeFree(TrailNode *node);
void trailsDraw(Actor *actor);
void trailStop(Actor *actor, s32 hand);
s32 trailOn(Actor *actor, s32 hand);
s32 trailOff(Actor *actor, s32 hand);
s32 scriptTrailOn0(Actor *actor);
s32 scriptTrailOn1(Actor *actor);
s32 scriptTrailOff0(Actor *actor);
s32 scriptTrailOff1(Actor *actor);
s32 trailFadeColor(CVECTOR *color, s32 *fade);
void trailDrawPiece(TrailNode *piece);
s32 scriptTrailColors(Actor *actor);
s32 scriptTrailBlend(Actor *actor);
s32 scriptTrailFade(Actor *actor);
s32 scriptsStillRun(void);
BattleChar *findBattleChar(Actor *actor);
BattleChar *findCaster(Actor *actor);
BattleChar *findTarget(Actor *actor);
BattleChar *findBattleCharFirst(Actor *actor, s32 first);
void hitTargetsAlloc(void);
void hitTargetsStart(void);
void hitTargetsNext(void);
void hitTargetsKeep(void);
void hitTargetsFree(void);
void Kz_ActionRead(void);
void castersScript2(void);
void castersScript3(void);
s32 lowestBit(s32 x);
void Kz_resourceOpenExec(Resource *res);
void Kz_ActionStart(void);
void castersScript5(void);
void attackFree(void);
void attackClear(void);
BattleChar *getHitTarget(s32 i);
void fighterDraw(Actor *actor, u32 *ot);
void fighterDrawParts(Actor *actor, u32 *ot);
s32 nobodyHasTurn(void);
void defendEnd(s32 n, u8 moveCamera);
void partyOrderStart(void);
void ordersStep(void);
void timePass(void);
void timePassIfTired(void);
void ordersRun(void);
void gridLayOut(void);
void equipmentAdd(u8 n);
void equipmentLookUp(u8 n);
void fighterEnter(u8 n);
void monsterRaiseValue(u8 *value, u8 how);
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
void fighterTurnTo(u8 turning, u8 toward);
void fighterTurnToPlace(u8 n, VECTOR *to);
void targetFadeOthers(void);
s32 targetNextOnScreen(u8 from, u8 dir, u8 kind);
BattleChar *battleCharAt(u8 i);
u8 targetNextAround(u8 from, u8 dir, u8 kind);
void targetMove(u8 from, s32 kind, u8 dir);
u8 targetChooseFirst(u8 kind, s32 b, u8 last, u8 show);
void targetDrawMarker(MATRIX *matrix);
void targetDrawName(void);
s16 targetsShow(void);
void drawFrame(s16 x, s16 y, s16 w, s16 h, u8 color);
void drawShadeBox(s32 x, s32 y, s32 w, s32 h);
void fontSelect(u8 i);
void fontDraw(s16 x, s16 y, s32 n, s32 blend, s32 color);
void fontDrawInFront(s16 x, s16 y, s32 n, s32 blend, s32 color);
void fontDrawNowhere(s16 x, s16 y, s32 n, s32 blend, s32 color);
void fontDrawPlain(s16 x, s16 y, s32 n);
void fontDrawColored(s16 x, s16 y, s32 n, s32 color);
u16 fighterBit(u8 i);
u16 fighterBitsWithout(u8 i);
u16 hasFighterBit(u16 bits, u8 i);
u32 statusBit(u8 i);
u32 statusBitsWithout(u8 i);
u32 hasStatusBit(u32 bits, u8 i);
void splitDigits(u32 n);
void menuSound(s32 sound);
u32 archiveToPointers(u32 *archive);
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
u8 smallTextToVram(s32 str, u16 *picture0, u16 *picture1, s32 y, u8 name, u16 *picture2, u16 *picture3, u16 *picture4, u16 *picture5);
void smallTextToVram2(s32 str, u16 *picture0, u16 *picture1, s32 y, u8 name, u16 *picture2, u16 *picture3, u16 *picture4, u16 *picture5);
u8 smallTextToVram3(s32 str, u16 *picture0, u16 *picture1, s32 y, u8 name, u16 *picture2);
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
void comboDrawShape(s16 x, s16 y, u8 which, u8 half, u8 done);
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
void textStart(s32 i, TextWindow *window, s32 start, s32 end);
void messageLoad(void);
void messageOpen(void);
void textDrawLetter(s16 x, s16 y, u8 u, u8 v, u8 color);
void textDrawNarrowLetter(s16 x, s16 y, u8 u, u8 v, u8 color);
void textDraw(void);
void textToVram(void);
void windowOpen(u8 number, s16 x, s16 y, u16 w, u16 h, s32 unused1, s32 unused2, u8 slow, u8 speed);
void windowClose(s32 number, u8 atOnce);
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
void hitColors(s32 isElement);
void hitFinish(u8 isElement);
void hitFinishFixed(void);
void hitAttackDamage(void);
void hitElementDamage(void);
void hitElementDamageFinish(void);
void hitFinishHeal(void);
void hitDrain(void);
void hitFinishFixedHeal(void);
void hitAttackStrength(void);
void hitElementStrength(void);
void hitHealStrength(s16 percent);
void hitHealStrengthA(void);
void hitHealStrengthC(void);
void hitTechStrengthOf(s16 attack);
void hitTechStrength(void);
void hitFixedHealStrength(void);
void hitPiggyBoinkStrength(s16 factor);
void hitGiveStamina(s16 points);
void hitRecoverElements(s16 chance);
void statusAdd(u8 number, u8 word);
void statusRemove(u8 status, u8 word, u8 fromCaster);
u8 statusTry(s32 first, s32 second);
void hitAttackEnd(void);
u8 statusTryElement(void);
void statusAddAll(u32 bits, u8 word);
void statusRemoveAll(s32 bits, u32 bits2, s32 ofActor);
void statusCureElement(void);
u8 statusTryThrough(void);
void statusWakeUp(s32 hitStatus);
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
u8 fighterIsAlive(u8 who);
void actionOver(void);
void elementLookAtCaster(void);
void cameraScriptStop(void);
void actionOverAll(void);
void menuWaitForAction(s32 script, s32 unused);
void targetCamera(void);
void actionClear(void);
void turnBegin(u8 party);
void actionSetFighters(u16 actors, u16 targets);
u8 gridNext(u8 around);
u8 gridPrevious(u8 around);
void gridNearest(u8 down, u8 otherWay, u8 around);
s32 gridNearestRow(s32 row, s32 upward);
s32 gridCanUse(u8 who, u16 element, u8 partner);
void gridPrepare(void);
void gridOpen(void);
u8 menuLeave(u8 who, u8 backwards);
u8 menuButtons(u8 who);
void menuOpen(void);
void menuFirstTarget(void);
void menuChoose(void);
void menuComboTarget(void);
void comboDrawRestart(void);
void menuCombo(void);
void menuComboWait(void);
void menuComboEnd(void);
u8 gridRowHasElement(u8 row);
void menuGrid(void);
void menuElementTarget(void);
void menuElementCast(void);
void menuElementWait(void);
void menuElementEnd(void);
void menuDefend(void);
void menuDefendEnd(void);
void menuRun(void);
s32 partyCanAct(u8 member);
s32 partyNext(s32 from, u8 back);
u8 boxOpenBy(u8 box, u16 x, u16 y, u16 w, u16 h, u8 grows, s32 speed);
u8 boxOpen(u8 box, u16 x, u16 y, u16 w, u16 h, u8 grows);
u8 boxOpenFast(u8 box, u16 x, u16 y, u16 w, u16 h, u8 grows);
u8 battleBegin(void);
void monsterListFontDraw(s16 x, s16 y, s32 n);
u8 textCountGlyphs(u8 *text);
void monsterListArrows(void);
void monsterListDraw(void);
void monsterListMake(void);
void monsterListFree(void);
void monsterListMenu(void);
void monsterListAdd(u8 beaten, void *x);
void hitStatusEnd(void);
s16 gridLevelAfter(s16 more, u8 who);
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
void itemListAdd(u16 *items, u8 *counts, u8 item, s16 length);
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
void pipSetTechColors(u8 color);
void pipTakeMostUsedColor(void);
void pipSetTech(s16 level);
void effectPipForm(void);
void effectPiggyBoink(void);
void effectWetPaint(void);
void effectHpShuffle(void);
void effectChronoCross(void);
void effectFails(void);
void effectSlapOfCyrus(void);
void hitClear(void);
void hitGather(u8 ofTarget);
void statusCombineAll(void);
s32 lockElementsByStatus(s32 who);
void comboChances(u8 begins);
s16 gridLevelCost(u16 element, u8 who);
void fighterFalls(u8 who);
void partyWaitLess(s16 n);
u8 finishAction(void);
void applyHits(void);
u8 trapCatches(void);
void findTechPartners(u16 element);
void findMonsterPartners(void);
void pipCountColor(u8 color);
void hitOnlyColor(void);
void doAction(void);
void aiUpdateTime(void);
u16 aiChoosePart(BattleScript *script);
void aiGetArgs(u8 *code, u8 count, u8 isNumber, u8 kind);
u8 aiCompare(s16 left, s16 right, s32 op);
u16 aiFindFreePart(BattleScript *script);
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
u16 readFighterValue(u8 fighter, s32 where);
u8 aiArgFighter(u8 me);
u8 aiReadFighter(s32 me, u8 *op);
void writeFighterValue(u8 fighter, s32 where, s32 value);
u8 aiWriteFighter(s32 me, u8 *op);
u8 randomTarget(u8 monsters, u8 except, u8 onlyMonsters);
u16 allOfSide(u8 enemies);
u16 firstDown(u8 enemies);
u16 targetCharacter(s32 character);
u16 randomOfOtherTeam(u8 me);
u16 randomOfTeam(u8 team);
u16 chooseTargets(u8 kind, u8 me);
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
u16 countFieldColor(u8 color);
u8 aiCountFieldColor(s32 me, u8 *op);
void aiNop41(void);
void aiNopA2(void);
void aiNopUnused1(void);
void aiNop3F(void);
void aiNopB8(void);
void aiNop47(void);
s32 moveYInSteps(s32 me, u8 *op, u8 back);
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
u16 randomElementTargets(u8 targets, u8 party, u8 me);
u8 chooseRandomElement(s32 me, u8 *op, u8 fighterNumber, u8 party, s32 otherMe);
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
void placeFighter(s32 me, u8 *op, s32 beside);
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
