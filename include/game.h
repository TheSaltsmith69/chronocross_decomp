/* What the files of the main EXE (src/game) share besides engine.h, which is for everybody. */
#ifndef GAME_H
#define GAME_H

#include "engine.h"

/* Programs of the game (programsRun). 1 to 7 are files of the disc, loaded to one address. */
#define PROGRAM_FIELD       2
#define PROGRAM_TEST        3    /* "miyatest" */
#define PROGRAM_TITLE       5
#define PROGRAM_BATTLE      8
#define PROGRAM_BATTLE_TEST 9
#define PROGRAM_FIELD_AGAIN 10   /* the field after a battle */
typedef struct {
    char *name;
    void (*run)(void);
    s16 number;
} Program;
typedef struct { u32 last : 4, now : 4, rest : 24; } ProgramState;
extern ProgramState gProgramState;
extern Program gPrograms[];

/* The stats a character is heading for (table "lv99 data"). */
typedef struct {
    u16 hp;
    u8 strength, resistance, accuracy, agility, magic, magicResistance;
} MostStats;

/* The start of a Character: what a new game begins with. */
typedef struct { u8 b[0xB0]; } NewCharacter;

typedef struct { u8 b[0x4000]; } Song;

/* Where things are on the disc; copied by discInit. */
typedef struct {
    s32 headerSector;    /* sector 0x17: the number of the disc, then these numbers */
    s32 fatSector, fidSector, unusedC; /* unusedC: 0x2C on both discs */
    s32 fatSize, fidSize;
    u16 format;          /* of the fat: 0: 7 bytes for each file, 1: two words, 2: one word (this is on the disc) */
    s16 pad1A;
} DiscLayout;
typedef struct {
    void *fat, *fid;     /* tables of the files */
    void *names;         /* a developer's machine reads the files from the PC: their names, 64 bytes each.
                          * 0: read them from the disc */
    DiscLayout layout;
} DiscSetup;

/* A running script of an effect (what the developers called a scheduler). */
typedef struct SchedulerTask {
    struct SchedulerTask *next;
    void *data;
    void *command, *first;  /* the next command, 0: it is over; the first one */
    u32 name;         /* 0x10 */
    s16 time, timeKept;
    s16 wait;         /* 0x18, frames until the next command */
    s16 target;       /* which target it is for, ... */
    s16 parentTarget; /* ... and which the script was for that has started it */
    s16 rumble;       /* 0x1E, strength << 7 of the big motor, ... */
    s16 rumbleSpeed, rumbleTime;   /* ... its change per frame, for how long */
    s16 smallMotor;   /* 0x24, how long the small one runs */
} SchedulerTask;

/* Something that goes along a path (resource type 0x18). */
typedef struct PathNode {
    struct PathNode *next;
    s16 x, y, z;
} PathNode;
typedef struct {
    MATRIX m;
    u32 flags;        /* 1: look for the character again in every frame, 0x20: path has memory of its own */
    u8 pad24[4];
    u8 who, part, who2, part2;  /* 0x28, what it belongs to, see charPlaceBetween */
    Path *path;       /* 0x2C */
    union {
        PathNode *nodes;   /* in the editor */
        s32 count;         /* in a file: the path comes after that many points */
    } u;
    SVECTOR points[1];
} PathData;

/* Bits of Particle.flags, by number; the lowest three: 0: opaque, 1 to 4: ways to blend, 5 and 6: drawn in two of them. */
#define PF_BOUNCE       4    /* off the ground */
#define PF_TURN_WITH    7    /* turns with the character it is attached to */
#define PF_GIVE_ROT     8    /* what comes from it (PTC_BORN_SYNC, PTC_REBORN) gets its rotation, ... */
#define PF_GIVE_SPEED   9    /* ... speed, ... */
#define PF_GIVE_SCALE   10   /* ... size, ... */
#define PF_GIVE_COLOR   11   /* ... color */
#define PF_FAR          12   /* light: the second picture when it is far away; sound: as loud everywhere */
#define PF_FORWARD      13   /* two bits: models point where they fly, 2: only to the sides */
#define PF_ATTACHED     15   /* moves with what its script names */
#define PF_ZYX          16   /* the order of its rotation */
#define PF_FOG          17
#define PF_CHILD_FREE   18   /* PTC_REBORN: the new ones start where their own script says, ... */
#define PF_CHILD_ADD    19   /* ... with its place added */
#define PF_GIVE_SCROLL  20
#define PF_TURNS        21
#define PF_GROWS        22
#define PF_FIXED_DEPTH  23   /* `depth` is its place in the ordering table */
#define PF_ON_SCREEN    24   /* its place is on the screen, not in the world */
#define PF_NO_CAMERA    25   /* the camera does not turn its place */
#define PF_SOLID        26   /* the camera turns it, too; otherwise it always faces the camera */
#define PF_CULL         28   /* not drawn when it is off the screen */
#define PF_DRAW         29   /* ParticleEx.draw is set */
#define PF_OWN_ACTOR    30   /* it has a character of its own */
#define PF_CLEAN_UP     31   /* there is something to do at its end */
#define flag(p, n) (((p)->flags >> (n)) & 1)

/* The program of the effect that is loaded. */
#define EFFECT_PROGRAM ((void *)0x801C5E00)
#define runEffect(mode, msg) ((s32 (*)(s32, EffectMsg *))0x801C5E04)(mode, msg)
#define EFFECT_START 0       /* modes; from 0x20 on: codes of commands, battle_effect.h */
#define EFFECT_FRAME 1
#define EFFECT_END   2

extern SchedulerTask *gTimelineNow;  /* the one that is running now */
extern MATRIX gParticleLightColor;        /* color of the light for particles, ... */
extern MATRIX gParticleLight;        /* ... and where it comes from */
extern s32 gSemaphoreUps;           /* how often to give the semaphore back at the end of the frame */
extern u8 gEffectStartsLoaded;            /* start the effect program as soon as it is loaded */
extern CVECTOR gBackColor;       /* the light that is everywhere */
extern u8 gBlurOn;            /* blur: draw the last picture over the new one, ... */
extern SVECTOR gBlurRotation;       /* ... turned, ... */
extern SVECTOR gBlurMove;       /* ... moved, ... */
extern CVECTOR gBlurColor;       /* ... with this color, ... */
extern DVECTOR gBlurMiddle;       /* ... around another middle, ... */
extern u8 gBlurBlend;            /* ... blended in this way */
extern u8 gBossFight;            /* a fight with a boss */
extern s16 gEffectLoadStep;           /* loading an effect: what is next, 0: nothing */
extern u8 gSlowMotion;            /* slow motion */
extern u8 gFlashBackBlend;            /* how the flash behind the characters is blended, ... */
extern u8 gFlashFrontBlend;            /* ... the one in front of them */
extern s16 gFogFar;           /* fog: where it is thick, ... */
extern CVECTOR gFogColor;       /* ... color, ... */
extern s16 gFogNear;           /* ... where it begins */
extern CVECTOR gFlashBackColor;       /* color of the flash behind, ... */
extern CVECTOR gFlashFrontColor;       /* ... in front */
extern s16 gEffectFirstFile;           /* the first of the four files of the effect */
void lightOff(s32 light);        /* turn it off */
void *toolsAlloc(s32 size);
s32 toolsNewName(s32 type, s32); /* a new name */
void timelineRunLast(void);      /* run the script that was started last */
Resource *effectGenCopyFor(Resource *, s32 caster, s32 target); /* start a generator for them */
s32 curveTime(s32 t, s32 curve);              /* 0 to 0x1000, not at the same speed all the time */
void semaphoreReset(void);
void actionCheckEnd(void);
void effectLoadStep(void);
void effectClear(void);
void effectFrame(void);
void effectStart(void);
s32 effectRunCommand(s32 command, EffectMsg *msg);
void pathMeasure(Path *);                     /* measure it */
void pathAt(Path *, u16 t, SVECTOR *out);         /* the place at t */
void pathFree(Resource *);
void pathAddLine(VECTOR *from, VECTOR *to, Path *);
void pathFromFile(PathData *);
void splineLines(s32 n, SVECTOR *points, void (*line)(VECTOR *from, VECTOR *to, Path *), Path *);
void backColorSet(s32 r, s32 g, s32 b);            /* set gBackColor */
void fogSetNearFar(s32 near, s32 far, s32 h);      /* set the fog */
void fogSetColor(s32 r, s32 g, s32 b);             /* its color */
void shakeStart(s32 x, s32 y, s32 frames);         /* shake the picture */
/* The flags of a Resource. */
typedef struct {
    u32 type : 6;
    u32 inFile : 1;          /* its memory belongs to a file */
    u32 pointer : 1;         /* the word after it points to the data; else the data comes there */
    u32 owner : 6;           /* number of the file it came from */
    u32 size : 17;           /* of the data, in words */
    u32 ready : 1;           /* resourceUse has seen it */
} ResourceFlags;

/* Types. The first eleven have these names in the developers' effect editor. */
enum ResourceType {
    RES_NULL, RES_FILE, RES_MODEL_DATA, RES_SHAPE, RES_TIM, RES_WAVE, RES_SE, RES_BIN, RES_LTD, RES_CTD,
    RES_GENERATOR,           /* "generater" */
    RES_ACTOR_DATA,
    RES_CAMERA,
    RES_MODEL = 0xE,         /* made from RES_MODEL_DATA */
    RES_BUILTIN,             /* only a name, see particleDrawByName */
    RES_SCRIPT,              /* of an effect */
    RES_LIGHT,
    RES_GROUND_DATA,
    RES_GROUND,              /* made from it */
    RES_ACTOR,               /* made from RES_ACTOR_DATA */
    RES_SOUNDS = 0x16,
    RES_PATH = 0x18,
    RES_MOTIONS,             /* for everybody in the battle, or (names tech, tec1 to tec5) for one character */
    RES_ACTOR_SCRIPTS,
    RES_COPY,                /* 0x1B to 0x23: copies for the developers' tools, see resourceCopyType */
    RES_BACK_COLOR = 0x24    /* for backColorSet */
};

/* RES_SHAPE: a file with pictures; each has some parts. */
typedef struct {
    s16 x, y;
    u8 u, v;
    u16 clut;
    u8 w, h;
    u16 tpage;        /* bits 9 and 10: turned around, left and right, up and down; 11: draw it as a SPRT */
} ShapePart;
typedef struct {
    u16 count, pad2;
    ShapePart parts[1];
} Shape;
typedef struct {
    u16 pad0;
    u16 count;        /* 0x8000: the parts do not know yet where the texture is */
    u8 x, xHigh, y, yHigh; /* place of the texture in the VRAM, ... */
    u16 clutX, clutY; /* 0x08, ... and of its colors */
    u16 offsets[1];
} ShapeFile;

void resourceUse(Resource *);    /* it is loaded: give it to the part of the program that needs it */
Resource *resourceWrap(u32 type, u32 name, void *data);    /* make a resource */
void resourceUnwrap(Resource *); /* free it */

extern void *programPlace;      /* where programs 1 to 7 are loaded: a word in the code */
extern s32 gProgramRestarted; /* programRestart (the reset buttons) puts a 1 here, in the middle of the code: not everything is set up twice */
extern u8 gBattleKeepsSong;            /* 0xFF: battles go on with the song of the field */
extern s32 gUnused64004; /* only cleared */
extern u8 gFramesStop;
extern u8 gFromDisc;            /* running from the disc; 0: from the developers' PC */
extern u8 gProgramsFromPc;            /* programs come from the PC */
extern u8 gNoTestTools;            /* 0: on a developer's machine with tools for tests */
extern u8 gTimeShifterAllowed;            /* the Time Shifter can be used */
extern u8 gDiscNumber;            /* the disc that is in the drive */
extern u8 gMiddleView; /* a fight seen from the middle */
extern u8 gPartyKind; /* 1: the party is made of monsters, 2: encounter 0x1D8 */
extern u16 gEncounter;           /* the kind of battle */
extern u8 gFieldBattle;            /* in a battle that the field has started */
extern u8 gUnused72410; /* only cleared */
extern void *gBattleSongSounds;         /* sounds of the battle song */
extern Song *gBattleSong;         /* the battle song */
extern Song gSongData;          /* the song that is played */
extern s32 gSongHandle;           /* its number for the sound library */

void programsRun(void);
void machineInit(void);
void filesInit(void);
void vblankInit(void);
void mainInit(void);
void programsAddTest(void);
void programsAddField(void);
void newGameInit(void);
void programsAddBattle(void);
void programAdd(char *name, void *run, u32 number);
void memcardStart(void);
void memcardKeepPad(void);
s32 PCclose(s32 fd);
void toolsSetArea(RECT *);
void errorStop(void);        /* stop with an error */
void errorPrint(char *fmt, ...);          /* print an error, stop */
void controllersInit(void);
void dbgFontLoad(s32 x, s32 y);
void dbgTextWindow(s32, s32, s32, s32, s32, s32);
void taskMemoryMake(s32 size, s32);
void memInit(void *start, s32 size);         /* the memory that memAlloc gives out */
void memSetStart(void *start);               /* it begins here now */
void vblankCallback(void);
void gameSetUp(void);
void instructionCacheClear(void);
void discInit(DiscSetup *);
char *fileNameOnPc(s32 file);    /* its name on the PC */
s32 sectorsLoad(s32 sector, void *dst, s32 size, s32 how);
void *pcFileRead(char *name, s32 *sizeOut);     /* read a file of the PC */
s32 soundInit(void);             /* start the sound driver */
s32 soundSetFile(void *file);         /* the file with the sounds */
u32 songPlay(void *data);               /* start a song */
void songStop(s32 song);                /* stop it */
void songFadeFrom(s32 song, s32 frames, s32 from, s32 to);    /* change the volume */
s32 instrumentsBusy(void);       /* the sound processor is still getting data */
s32 instrumentsPartsBegin(void); /* the next file with instruments comes in pieces: */
s32 instrumentsPartsNext(void *src, u32 size, s32 wait); /* give it some */
u8 *sectorNext(void);            /* the next piece of the file that is loading */
u16 sectorFree(u8 *piece);       /* done with it */
void initActors(void);
s32 func_8033C948(s32 fd);       /* size of the file */

extern u8 gOtShift;            /* depth is shifted by this for the ordering table */
extern s8 gDevKeysShown;            /* the developers' key display is on */
extern MATRIX *gParentMatrix;
s32 cameraMovePoint(SVECTOR *point, SVECTOR *goal, s32 speed); /* bring point nearer to goal; how far it went */
void dbgTextReset(void);
void dbgSetNarrow(u8 narrow);    /* letters for dbgPrintf: 6 pixels instead of 8 */
void cameraFreePaths(void);
void timLoad(s32 *tim);          /* load a TIM picture */
u32 unpackedSize(void *file);    /* its size when it is unpacked */
void soundStop(s32 tag, s32 voices);        /* stop sounds */
void soundVolume(s32 tag, s32 voices, s32 volume);
void soundPan(s32 tag, s32 voices, s32 pan);
void modelSetFlags(Model *, s32);
void modelSetBlend(Model *, s32);
void actorDrawWeapons(Actor *, u32 *ot);  /* draw its weapons */

/* changing the song (main.c, area_load.c, song_change.c) */
extern u8 gSongStartsPaused;
extern s32 gSongFadeFrames;           /* frames until the old song has faded out */

#endif
