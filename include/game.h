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
    s32 w0, w4, w8, wC;
    s32 fatSize, fidSize;
    s16 h18, h1A;
    s32 w1C;
} DiscLayout;
typedef struct {
    void *fat, *fid;     /* tables of the files */
    void *files;         /* a developer's machine has the disc in memory, 0: read it from the disc */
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
    u8 pad0[0x20];
    u32 flags;        /* 0x20: path has memory of its own */
    u8 pad24[8];
    Path *path;       /* 0x2C */
    union {
        PathNode *nodes;   /* in the editor */
        s32 count;         /* in a file: the path comes after that many points */
    } u;
    SVECTOR points[1];
} PathData;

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
void func_8003C304(s32 r, s32 g, s32 b);           /* set D_8006B308 */
void func_8003C988(s32 near, s32 far, s32 h);      /* set the fog */
void func_8003C9C8(s32 r, s32 g, s32 b);           /* its color */
void func_8003F9D8(s32 x, s32 y, s32 frames);      /* shake the picture */
void func_80040DD0(Resource *);

extern void *func_80042AE0;      /* where programs 1 to 7 are loaded: a word in the code */
extern s32 D_80042AE4;
extern u8 D_8006401C;            /* 0xFF: battles go on with the song of the field */
extern s32 D_80064004;
extern u8 D_8006B394;
extern u8 D_8006B3F5;            /* running from the disc; 0: from the developers' PC */
extern u8 D_8006B3F6;            /* programs come from the PC */
extern u8 D_8006B3F7;            /* 0: on a developer's machine with tools for tests */
extern u8 D_8006B457;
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
void func_80028614(s32 fd);      /* PCclose */
void func_80029C3C(RECT *);
void func_80029D9C(void);        /* stop with an error */
void func_8002B5C0(void);
void func_800306AC(s32 x, s32 y);
void func_8003073C(s32, s32, s32, s32, s32, s32);
void func_8003B13C(s32 size, s32);
void func_8003D92C(void *start, s32 size);   /* the memory that func_8003D8F4 gives out */
void func_8003DB84(void *start);             /* it begins here now */
void func_8003F414(void);
void func_8003F7D4(void);
void func_8003FA64(void);
void func_80043F90(DiscSetup *);
char *func_80044A88(s32 file);   /* its name on the PC */
void func_80045E78(s32 sector, void *dst, s32 size, s32);
void *func_80048C00(char *name, s32 *size);  /* read a file of the PC */
void func_80049F90(void);
s32 func_80049FD0(void *sounds);
u32 func_8004A030(void *song);          /* start a song */
void func_8004A058(s32);
void func_8004A8B4(s32, s32 frames, s32 from, s32 to);   /* change the volume */
s32 func_8004AC70(void);         /* the sound processor is still getting data */
s32 func_8004AC80(void);
s32 func_8004ACA0(void *src, u32 size, s32);   /* give it some */
u8 *func_800479AC(void);         /* the next piece of the file that is loading */
u16 func_80047E18(u8 *piece);    /* done with it */
void func_8009C60C(void);
s32 func_8033C948(s32 fd);       /* size of the file */

#endif
