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
    s16 h2;           /* which attack */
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

typedef struct {
    VECTOR pos;
    CVECTOR color;
    s32 w14, w18;
} Light;

/* main EXE */
extern u8 D_8007E9E8[][0x20];    /* the controllers */
extern Light D_8007E8A8[];
extern u8 D_8009DC00[];          /* func_80096178: ways to draw a character */
extern u8 D_8009EAA8[];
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
void func_8002BB1C(u8 *pad, s32 small, s32 big);   /* rumble */
void func_800329B8(s32 name);                /* start a camera script, by name */
void func_80032D40(Resource *);              /* the same */
void func_8004A1DC(void *, s32, s32 pan, s32 volume);
void func_80095A50(Actor *, s16 *x, s16 *y); /* place of its texture */
void func_80096178(Actor *, void *draw);
void func_80096180(Actor *);                 /* draw it as usual */
void func_80097D28(Actor *, MATRIX *, s32);  /* turn the head */
void func_80097F80(Actor *, MATRIX *);       /* look straight ahead */
void func_800989A4(Actor *, s32 n);          /* eyes: 0 open */
void func_8009A9C0(SVECTOR *a, SVECTOR *b, SVECTOR *d);   /* d = b - a for angles, the short way round */
s16 *func_8009AAE0(Actor *, s32 n);          /* variable of a script, 0x80: one for all */
u8 *func_8009AB14(Actor *);
void func_8009AB28(VECTOR *a, VECTOR *b, VECTOR *dir, s32 *dist);   /* on the ground */
void func_8009ABAC(VECTOR *a, VECTOR *b, VECTOR *dir, s32 *dist);   /* with the height */
void func_8009AC54(Actor *a, Actor *b, VECTOR *dir, s32 *dist, s32 bone);   /* until they touch */
void func_8009AD74(Actor *a, Actor *b, VECTOR *pos, s32 bone);      /* where they touch */
void func_8009AE10(Actor *, s32 side, VECTOR *pos);   /* 0: middle, 1 to 4: sides */
void func_8009AF54(s32 rx, s32 rz, s32 turn, s32 angle, VECTOR *);  /* point of an oval */
void *func_8009C9F4(Actor *, void *func);    /* start a task */
void func_8009CA60(void *task);              /* end it */
void *func_8009CB34(void *prev, void *func); /* next task with this function */
extern Resource *D_8006AF54;     /* model that is being loaded */
extern SVECTOR D_8006B214;       /* camera: where it is ... */
extern SVECTOR D_8006B21C;       /* ... and what it looks at */
extern u16 D_8006B22C;           /* its roll */
extern u8 D_8006B30C;            /* fog is on */
extern u8 D_8006B440;
extern s16 D_8006B476;           /* how many calls use the big stack */
extern s8 D_8006B47C;
extern s8 D_8006B47D;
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
void func_8004A87C(s32, s32 sound, s32 volume);
void func_800957BC(Actor *);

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
BattleChar *func_800B54D0(Actor *);          /* the place in the battle of a model */
BattleChar *func_800B5550(Actor *);          /* caster, target */
BattleChar *func_800B55D0(Actor *);
BattleChar *func_800B5624(Actor *, s32 target);   /* one of the two */
void func_800B5710(void);
s32 func_800B600C();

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
void func_800AA9DC(SVECTOR *a, SVECTOR *b, SVECTOR *o);
void func_800AAB98(Actor *ob, u32 *ot, SVECTOR *middle, SVECTOR *q);
void func_800AB030(Actor *ob, u32 *ot, SVECTOR *middle, SVECTOR *q);
s32 func_800ABCEC(Actor *a);
s32 func_800ABD04(Actor *a);
s32 func_800ABD4C(Actor *a);
void func_800ABD80(char *what, char *by);
void func_800ABD88(Actor *a, char *by);
void func_800ABE24(Actor *a, char *by);
void func_800ABEB0(Actor *a, char *by);
void func_800ABF4C(Actor *a, char *by);
void func_800AC1D8(Actor *a, s32 time, SVECTOR *to);
s32 func_800AC2F4(Actor *a);
s32 func_800AC484(Actor *a);
s32 func_800AC60C(Actor *a);
s32 func_800AC788(Actor *a);
s32 func_800AC8A4(void);
s32 func_800AC8AC(Actor *a);
s32 func_800AC93C(void);
s32 func_800ACADC(Actor *a);
s32 func_800ACDB0(Actor *a);
s32 func_800ACE44(Actor *a);
s32 func_800ACFB0(Actor *a);
s32 func_800AD018(Actor *a);
s32 func_800AD150(Actor *a);
s32 func_800AD288(Actor *a);
s32 func_800AD36C(Actor *a);
s32 func_800AD564(Actor *a);
s32 func_800AD6A8(Actor *a);
s32 func_800AE02C(Actor *a);
s32 func_800AE11C(Actor *a);
s32 func_800AE1C0(Actor *a);
s32 func_800AE264(Actor *a);
s32 func_800AE2C0(Actor *a);
s32 func_800AE3FC(Actor *a);
s32 func_800AE7B0(Actor *a);
s32 func_800AEA48(Actor *a);
void func_800AEC64(Actor *a, s16 time, s16 to, s16 unlock);
void func_800AED98(Actor *a);
s32 func_800AEE04(Actor *a);
s32 func_800AF024(Actor *a);
s32 func_800AF070(Actor *a);
s32 func_800AF3A8(Actor *a);
s32 func_800AF458(Actor *a);
s32 func_800AF4F4(Actor *a);
s32 func_800AF688(void);
s32 func_800AF6C4(Actor *a);
s32 func_800AF83C(Actor *a);
s32 func_800AF8B8(Actor *a);
s32 func_800AF954(Actor *a);
s32 func_800AFA2C(void);
s32 func_800AFA34(Actor *a);
s32 func_800AFAC8(Actor *a);
s32 func_800AFB5C(Actor *a);
s32 func_800AFBF4(Actor *a);
s32 func_800AFC88(Actor *a);
s32 func_800AFD1C(Actor *a);
s32 func_800AFDB0(Actor *a);
s32 func_800AFE44(Actor *a);
s32 func_800AFED8(Actor *a);
s32 func_800AFF6C(Actor *a);
s32 func_800B0000(Actor *a);
s32 func_800B0098(Actor *a);
s32 func_800B012C(Actor *a);
s32 func_800B0184(Actor *a);
s32 func_800B01C8(Actor *a);
s32 func_800B01E4(Actor *a);
s32 func_800B0268(Actor *a);
s32 func_800B02EC(Actor *a);
s32 func_800B03B0(Actor *a);
s32 func_800B0434(Actor *a);
s32 func_800B04B8(Actor *a);
s32 func_800B053C(Actor *a);
s32 func_800B0718(Actor *a);
s32 func_800B0828(Actor *a);
s32 func_800B08C8(Actor *a);
s32 func_800B0910(Actor *a);
s32 func_800B0964(Actor *a);
s32 func_800B0998(Actor *a);
s32 func_800B0A08(Actor *a);
s32 func_800B0A50(Actor *a);
s32 func_800B0A7C(Actor *a);
s32 func_800B0A9C(Actor *a);
s32 func_800B0ABC(Actor *a);
s32 func_800B0B10(void);
s32 func_800B0B68(Actor *a);
s32 func_800B0BE8(Actor *a);
s32 func_800B0C5C(Actor *a);
s32 func_800B0C94(Actor *a);
s32 func_800B0D40(void);
s32 func_800B0D60(Actor *a);
s32 func_800B0E2C(Actor *a);
s32 func_800B0ED0(void);
s32 func_800B10D0(Actor *a);
s32 func_800B1460(Actor *a);
s32 func_800B1940(Actor *a);
s32 func_800B1EA4(Actor *a);
void func_800B21C8(Actor *a);
s32 func_800B2268(Actor *a);
s32 func_800B2320(Actor *a);
s32 func_800B2548(Actor *a);
s32 func_800B26A4(void);
s32 func_800B26F0(void);
s32 func_800B282C(Actor *a);
s32 func_800B2A3C(Actor *a);
s32 func_800B2AD0(Actor *a);
s32 func_800B2C2C(Actor *a);
s32 func_800B2F28(Actor *a);
s32 func_800B31D0(Actor *a);
s32 func_800B3214(Actor *a);
s32 func_800B33C0(void);
s32 func_800B33C8(Actor *a);
s32 func_800B3460(Actor *a);
s32 func_800B34C4(Actor *a);
s32 func_800B3528(Actor *a);
s32 func_800B3574(Actor *a);
s32 func_800B3594(Actor *a);
s32 func_800B3614(Actor *a);
s32 func_800B3694(Actor *a);
s32 func_800B3714(Actor *a);
s32 func_800B3794(Actor *a);
s32 func_800B3860(Actor *a);
s32 func_800B39B4(Actor *a);
s32 func_800B3B64(Actor *a);
s32 func_800B3D0C(Actor *a);
s32 func_800B3D4C(Actor *a);
s32 func_800B3D8C(Actor *a);

#endif
