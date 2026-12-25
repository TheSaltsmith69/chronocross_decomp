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
