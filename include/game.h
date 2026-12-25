/* What the files of the main EXE (src/game) share besides engine.h, which is for everybody. */
#ifndef GAME_H
#define GAME_H

#include "engine.h"

/* Programs of the game (func_8001A14C). 1 to 7 are files of the disc, loaded to one address. */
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
extern ProgramState D_8006CE2C;
extern Program D_80072418[];

/* The stats a character is heading for (table "lv99 data"). */
typedef struct {
    u16 hp;
    u8 strength, resistance, accuracy, agility, magic, magicResistance;
} MostStats;

/* The start of a Character: what a new game begins with. */
typedef struct { u8 b[0xB0]; } NewCharacter;

typedef struct { u8 b[0x4000]; } Song;

/* Where things are on the disc; copied by func_80043F90. */
typedef struct {
    s32 headerSector, fatSector, fidSector, wC;
    s32 fatSize, fidSize;
    u16 format;          /* of the fat: 0: 7 bytes for each file, 1: two words, 2: one word (this is on the disc) */
    s16 h1A;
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
    s16 time, h16;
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

extern SchedulerTask *D_8006AEE8;  /* the one that is running now */
extern MATRIX D_8006AEEC;        /* color of the light for particles, ... */
extern MATRIX D_8006AF0C;        /* ... and where it comes from */
extern s32 D_8006AF30;           /* how often to give the semaphore back at the end of the frame */
extern u8 D_8006AF50;            /* start the effect program as soon as it is loaded */
extern CVECTOR D_8006B308;       /* the light that is everywhere */
extern u8 D_8006B454;            /* blur: draw the last picture over the new one, ... */
extern SVECTOR D_8006B45C;       /* ... turned, ... */
extern SVECTOR D_8006B464;       /* ... moved, ... */
extern CVECTOR D_8006B46C;       /* ... with this color, ... */
extern DVECTOR D_8006B470;       /* ... around another middle, ... */
extern u8 D_8006B478;            /* ... blended in this way */
extern u8 D_8006B455;            /* a fight with a boss */
extern s16 D_8006B474;           /* loading an effect: what is next, 0: nothing */
extern u8 D_8006B47B;            /* slow motion */
extern u8 D_8007EDE0;            /* how the flash behind the characters is blended, ... */
extern u8 D_8007EDE1;            /* ... the one in front of them */
extern s16 D_8007EDE2;           /* fog: where it is thick, ... */
extern CVECTOR D_8007EDE4;       /* ... color, ... */
extern s16 D_8007EDE8;           /* ... where it begins */
extern CVECTOR D_8007EDEC;       /* color of the flash behind, ... */
extern CVECTOR D_8007EDF0;       /* ... in front */
extern s16 D_8007EE80;           /* the first of the four files of the effect */
void func_80021C0C(s32 light);   /* turn it off */
void *func_80029B50(s32 size);
s32 func_80029D44(s32 type, s32); /* a new name */
void func_8002A0A8(void);        /* run the script that was started last */
Resource *func_8002AC64(Resource *, s32 caster, s32 target);  /* start a generator for them */
s32 func_8002B1CC(s32 t, s32 curve);          /* 0 to 0x1000, not at the same speed all the time */
void func_8002B400(void);
void func_8002B4C8(void);
void func_8002BC90(void);
void func_8002BE30(void);
void func_8002BE64(void);
void func_8002BFC4(void);
s32 func_8002E238(s32 command, EffectMsg *msg);
void func_8002E768(Path *);                   /* measure it */
void func_8002E948(Path *, u16 t, SVECTOR *out);  /* the place at t */
void func_8002EE4C(Resource *);
void func_8002EF9C(VECTOR *a, VECTOR *b, Path *);
void func_8002F05C(PathData *);
void func_8002F078(s32 n, SVECTOR *points, void (*line)(VECTOR *a, VECTOR *b, Path *), Path *);
void backColorSet(s32 r, s32 g, s32 b);            /* set D_8006B308 */
void fogSetNearFar(s32 near, s32 far, s32 h);      /* set the fog */
void fogSetColor(s32 r, s32 g, s32 b);             /* its color */
void func_8003F9D8(s32 x, s32 y, s32 frames);      /* shake the picture */
/* The flags of a Resource. */
typedef struct {
    u32 type : 6;
    u32 inFile : 1;          /* its memory belongs to a file */
    u32 pointer : 1;         /* the word after it points to the data; else the data comes there */
    u32 owner : 6;           /* number of the file it came from */
    u32 size : 17;           /* of the data, in words */
    u32 ready : 1;           /* func_80040DD0 has seen it */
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
    RES_COPY,                /* 0x1B to 0x23: copies for the developers' tools, see func_80041E2C */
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
    u16 count, h2;
    ShapePart parts[1];
} Shape;
typedef struct {
    u16 h0;
    u16 count;        /* 0x8000: the parts do not know yet where the texture is */
    u8 x, b5, y, b7;  /* there: x in 16 pixels, y in 1 */
    u8 pad8[4];
    u16 offsets[1];
} ShapeFile;

void func_80040DD0(Resource *);  /* it is loaded: give it to the part of the program that needs it */
Resource *func_800420FC(u32 type, u32 name, void *data);   /* make a resource */
void func_800421E8(Resource *);  /* free it */

extern void *func_80042AE0;      /* where programs 1 to 7 are loaded: a word in the code */
extern s32 D_80042AE4;
extern u8 D_8006401C;            /* 0xFF: battles go on with the song of the field */
extern s32 D_80064004;
extern u8 D_8006B394;
extern u8 D_8006B3F5;            /* running from the disc; 0: from the developers' PC */
extern u8 D_8006B3F6;            /* programs come from the PC */
extern u8 D_8006B3F7;            /* 0: on a developer's machine with tools for tests */
extern u8 D_8006B457;            /* the Time Shifter can be used */
extern u8 D_8006B47A;            /* the disc that is in the drive */
extern u8 D_8006EB5C;
extern u8 D_8006EB5D;
extern u16 D_8006EBBE;           /* the kind of battle */
extern u8 D_8006EBC0;            /* in a battle that the field has started */
extern u8 D_80072410;
extern void *D_80072398;         /* sounds of the battle song */
extern Song *D_8007240C;         /* the battle song */
extern Song D_80072680;          /* the song that is played */
extern s32 D_80076684;           /* its number for the sound library */

void func_8001A14C(void);
void func_8001A350(void);
void func_8001A448(void);
void func_8001A654(void);
void func_8001A994(void);
void func_8001A9BC(void);
void func_8001ABA4(void);
void func_8001B638(void);
void func_8001C0E4(void);
void func_8001A0E0(char *name, void *run, u32 number);
void func_8001C12C(void);
void func_8001C164(void);
s32 func_80028614(s32 fd);       /* PCclose */
void func_80029C3C(RECT *);
void func_80029D9C(void);        /* stop with an error */
void func_80029DD8(char *fmt, ...);          /* print an error, stop */
void func_8002B5C0(void);
void dbgFontLoad(s32 x, s32 y);
void dbgTextWindow(s32, s32, s32, s32, s32, s32);
void taskMemoryMake(s32 size, s32);
void func_8003D92C(void *start, s32 size);   /* the memory that func_8003D8F4 gives out */
void func_8003DB84(void *start);             /* it begins here now */
void func_8003F414(void);
void func_8003F7D4(void);
void func_8003FA64(void);
void func_80043F90(DiscSetup *);
char *func_80044A88(s32 file);   /* its name on the PC */
s32 func_80045E78(s32 sector, void *dst, s32 size, s32 how);
void *func_80048C00(char *name, s32 *size);  /* read a file of the PC */
s32 func_80049F90(void);         /* start the sound driver */
s32 func_80049FD0(void *sounds);        /* the file with the sounds */
u32 func_8004A030(void *song);          /* start a song */
void func_8004A058(s32 song);           /* stop it */
void func_8004A8B4(s32 song, s32 frames, s32 from, s32 to);   /* change the volume */
s32 func_8004AC70(void);         /* the sound processor is still getting data */
s32 func_8004AC80(void);         /* the next file with instruments comes in pieces: */
s32 func_8004ACA0(void *src, u32 size, s32 wait);   /* give it some */
u8 *func_800479AC(void);         /* the next piece of the file that is loading */
u16 func_80047E18(u8 *piece);    /* done with it */
void initActors(void);
s32 func_8033C948(s32 fd);       /* size of the file */

extern u8 D_8006B3EE;            /* depth is shifted by this for the ordering table */
extern s8 D_8006B3EF;            /* the developers' key display is on */
extern MATRIX *D_800A1258;
s32 cameraMovePoint(SVECTOR *a, SVECTOR *b, s32 speed); /* bring a nearer to b; how far it went */
void dbgTextReset(void);
void dbgSetNarrow(u8 narrow);    /* letters for dbgPrintf: 6 pixels instead of 8 */
void cameraFreePaths(void);
void timLoad(s32 *tim);          /* load a TIM picture */
u32 unpackedSize(void *file);    /* its size when it is unpacked */
void func_8004A26C(s32 tag, s32 voices);    /* stop sounds */
void func_8004A5E4(s32 tag, s32 voices, s32 volume);
void func_8004A6D0(s32 tag, s32 voices, s32 pan);
void modelSetFlags(Model *, s32);
void modelSetBlend(Model *, s32);
void actorDrawWeapons(Actor *, u32 *ot);  /* draw its weapons */

#endif
