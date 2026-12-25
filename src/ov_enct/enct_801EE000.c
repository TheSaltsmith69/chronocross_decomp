#include "battle.h"

/* Start of a battle: choose the encounter, load the fighters, their files and the scripts of the
 * monsters, and set everything the battle program (src/ov_battle) works with. */

/* Data of a monster, file 0x88: the start of a Character. */
typedef struct {
    u8 pad0[0x20];
    u16 weapon;
    u8 pad22[0xB];
    u8 portrait;      /* 0x2D, which model */
    u8 b2E;
    u8 weaponFile;    /* 0x2F, file 0x31A + this, 0: none */
    u8 pad30[0x80];
} MonsterData;

/* The camera: its angles and place, and the matrix made of them. */
typedef struct {
    SVECTOR rot;
    VECTOR pos;
    MATRIX m;
} BattleCamera;

/* The script file of an encounter. */
typedef struct {
    s32 w0;
    ScriptFile *scripts;
    TextEntry *texts;
} EncounterFile;

/* The start of a TIM file. */
typedef struct {
    u8 pad0[0x1C];
    u8 b1C, b1D;
} ModelImage;

#define FILE_FORMATIONS 0x87
#define FILE_MONSTERS   0x88
#define FILE_GROUPS     0x89         /* 8 formations for each place in the world */
#define FILE_FIELDS     0x8A         /* 3 colors for each battle ground */
#define FILE_EQUIPMENT  0x8B
#define FILE_TEXTS      0x8C
#define FILE_ELEMENTS   0x8E
#define FILE_ENCOUNTER  0x98         /* + number of the encounter */
#define FILE_WEAPON     0x31A

/* Encounters with a rule of their own. */
#define ENCOUNTER_LYNX  0x1B1        /* the party is kept for ... */
#define ENCOUNTER_SERGE 0x1DD        /* ... this one, where it is the enemy */

/* Names of resources. */
#define NAME_BOSS 0x73736F62         /* "boss" */
#define NAME_BTI0 0x30697462         /* "bti0" */
#define NAME_FADE 0x65646166         /* "fade" */
#define NAME_LOOP 0x706F6F6C         /* "loop" */
#define NAME_PLI0 0x30696C70         /* "pli0" */
#define NAME_MAIN 0x6E69616D         /* "main" */

/* main EXE */
extern u8 D_800567D0[];              /* small font */
extern TextArchive D_8005783C;
extern u8 D_8006B3E0;
extern u8 D_8006B3EE;
extern u8 D_8006B455;
extern u8 D_8006B457;
extern BattleCamera D_8006EB60;
extern void *D_8006EBA0, *D_8006EBA4, *D_8006EBA8; /* models of the party, ... */
extern void *D_8006EBAC;             /* ... of the monsters */
extern s16 D_8006EBB6;
extern u8 D_8006EBC0;                /* a battle of the field, not of a test */
extern u8 D_800723A0[];              /* the party of ENCOUNTER_LYNX: weapons, ... */
extern u8 D_80072406[];              /* ... characters */
extern Fighter *D_800723A4, *D_800723A8, *D_800723AC; /* the fighters again, ... */
extern Fighter *D_800723B0, *D_800723B8, *D_800723C0;
extern Fighter *D_800723C8, *D_800723D0, *D_800723D8, *D_800723E4;
extern Actor *D_800723CC, *D_800723D4, *D_800723DC;  /* ... and the monsters' actors */
extern Actor *D_800723E8, *D_800723EC, *D_800723F0;
extern u8 D_80072404;                /* the battle ground */
extern MATRIX *D_800A1258;
s32 func_80028614(s32 fd);           /* PCclose */
void *func_80029B50(s32 size);
void func_800306AC(s32 x, s32 y);
void func_8003073C(s32, s32, s32, s32, s32, s32);
void func_800307CC(s32);
void modelFileVertsSize(void *weapon, s32 *size);
void actorCountFaces(Actor *, s32 *n); /* adds up how much there is to draw */
void initActors(void);

/* battle program */
extern u16 D_800DA600;
extern void *D_800DA6E8;             /* the weapon that was loaded last */
extern u8 D_800DA78C[3];             /* kinds of monsters, 0xFF: none, ... */
extern u8 D_800DAAEE[3];             /* ... and how many of each */
extern u8 D_800DAA51;                /* next free place for textures: column, ... */
extern u16 D_800DAA52;               /* ... line */
extern RECT D_800DABE8[6];
extern u8 *D_800DAC30[];             /* memory for the models of the monsters, one after the other */
extern s32 D_800DAE00;               /* how much is needed */
extern RECT D_800DDAB0[];            /* textures, two for each kind: place, palette */
extern RECT D_800DDBB0[2];
extern u8 D_800DDBC6;
extern u8 D_800DDCCC;                /* somebody has equipment with bit 2 */
extern EncounterFile *D_800DDF44;
extern u8 D_800DDF4A, D_800DDF4B, D_800DDF4D;

/* this program */
extern u8 D_801F3074[];              /* the effect program for starting a battle */
extern u8 D_801F4B9C[];              /* palette */
extern u8 D_801F4D9C[];              /* names of the fonts, four letters each */
extern u16 D_801F4E58[];             /* chances of the 8 formations: from, to */
extern u8 D_801F4E78;                /* number among fighters that look the same */
extern u16 D_801F4E7C[];             /* techs, 3 for each form of Pip */
extern MonsterData *D_801F4EA0;
extern Equipment *D_801F4EA4;
extern u16 *D_801F4EA8;              /* FILE_GROUPS */
extern Formation *D_801F4EAC;
extern u8 *D_801F4EB0;               /* FILE_FIELDS */
extern u8 D_801F4EB4;                /* somebody has element 0x7E */
extern u8 D_801F4EB5;                /* the model has eyes that move */
extern s32 D_801F4EC0[];             /* memory for the weapon of each kind of monster */
extern u8 D_801F4ECC;                /* which of the 8 formations */
extern MonsterData *D_801F4ED0;

/* Outside a console's memory, as D_803507C0: who asks for memory, for a development machine. */
extern char D_80355D08[], D_80355D18[], D_80355D24[], D_80355D3C[], D_80355D50[], D_80355D64[];
extern char D_80355D70[], D_80355D7C[], D_80355D8C[], D_80355D94[], D_80355DA4[], D_80355DB4[];
void func_803414B0(void);
void func_80342A20(void);
void func_80342CA4(s32 who, s32, s32);

void enctLoadGround(void);
void enctEquipmentAdd(u8 n);
void enctMonsterMemory(void);
void enctLoadParty(void);
void enctFillGrid(u8 n);
void enctSetMonster(u8 n, u8 monster);
void enctSetCharacter(u8 n, u8 who);
void enctChooseEncounter(void);

/* Draw for ever. */
void enctDrawForEver(void) {
    while (1) {
        frameBegin();
        SetRotMatrix(D_8007ED6C);
        SetTransMatrix(D_8007ED6C);
        frameEnd();
    }
}

/* Go on drawing until the files are loaded. */
void enctDrawWhileLoading(void) {
    while (func_80044DD4()) {
        frameBegin();
        SetRotMatrix(D_8007ED6C);
        SetTransMatrix(D_8007ED6C);
        frameEnd();
    }
}

/* One frame. */
void enctFrame(void) {
    frameBegin();
    SetRotMatrix(D_8007ED6C);
    SetTransMatrix(D_8007ED6C);
    frameEnd();
}

/* Start a frame: what takes long is done between this ... */
void enctFrameBegin(void) {
    frameBegin();
    SetRotMatrix(D_8007ED6C);
    SetTransMatrix(D_8007ED6C);
}

/* ... and this, the end of the frame. */
void enctFrameEnd(void) {
    frameEnd();
}

/* Settings of a frame buffer: it is cleared to black, 216 lines are shown. */
void enctSetBuffer(DrawBuffer *p) {
    p->draw.isbg = 1;
    p->draw.dtd = 1;
    p->disp.screen.y = 10;
    p->disp.screen.w = 256;
    p->draw.r0 = 0;
    p->draw.g0 = 0;
    p->draw.b0 = 0;
    p->disp.screen.x = 0;
    p->disp.screen.h = 216;
}

/* Set up the screen and the camera. */
void enctScreenInit(void) {
    D_1F800000 = 5;
    InitGeom();
    func_80026784(160, 112);
    func_800267A4(0x200);
    SetDefDispEnv(&D_8007EE88[0].disp, 320, 0, 320, 224);
    SetDefDispEnv(&D_8007EE88[1].disp, 0, 0, 320, 224);
    SetDefDrawEnv(&D_8007EE88[0].draw, 0, 0, 320, 224);
    SetDefDrawEnv(&D_8007EE88[1].draw, 320, 0, 320, 224);
    enctSetBuffer(&D_8007EE88[0]);
    enctSetBuffer(&D_8007EE88[1]);
    D_8006EB60.rot.vz = 0;
    D_8006EB60.rot.vy = 0;
    D_8006EB60.rot.vx = 0;
    D_8006EB60.pos.vy = 600;
    D_8006EB60.pos.vx = 0;
    D_8006EB60.pos.vz = 0x1400;
    func_8004582C(6);
    initActors();
    D_800A1204 = 2;
    D_8006B3EE = 2;
    D_800A1274 = &D_8006EB60.m;
    D_800A1258 = 0;
    D_1F800000 = 5;
    frameBegin();
    frameEnd();
    frameBegin();
    frameEnd();
    SetDispMask(1);
    D_800DA618[0] = 0;
    D_800DA6F1 = 1;
}

/* The font whose name is at this place of the list; the result is the caller's D_800DA620. */
void enctFindFont(u8 ofs) {
    Resource *h;

    h = func_80041F0C(3, D_801F4D9C[ofs] + (D_801F4D9C[ofs + 1] << 8)
                                + (D_801F4D9C[ofs + 2] << 16) + (D_801F4D9C[ofs + 3] << 24));
    D_800DA620 = h;
    func_80041F6C(h);
}
#define findFont(ofs) ((s32(*)(s32))enctFindFont)(ofs)    /* it returns what func_80041F6C has left in $v0 */

/* Load the fonts and find each of them. */
void enctLoadFonts(void) {
    s32 i;

    func_8004582C(6);
    func_8003DB78(D_80355D08);
    D_800DDF38 = func_8003D8F4(func_80044924(15), 0, 3);
    func_80045F14(15, D_800DDF38, 0);
    enctDrawWhileLoading();
    func_80029CEC(D_800DDF38, 6, 15);
    func_80041AEC(D_800DDF38);
    func_80042004(D_800DDF38);
    func_80041FD4(D_800DDF38);
    func_80042214(D_800DDF38);
    D_800DAE08[0] = 0;
    D_800DAE08[1] = findFont(6 * 4);
    D_800DAE08[2] = findFont(7 * 4);
    D_800DAE08[3] = findFont(8 * 4);
    D_800DAE08[4] = findFont(9 * 4);
    D_800DAE08[5] = findFont(10 * 4);
    D_800DAE08[6] = findFont(11 * 4);
    D_800DAE08[7] = findFont(12 * 4);
    D_800DAE08[8] = findFont(34 * 4);
    D_800DAE08[9] = findFont(35 * 4);
    D_800DAE08[10] = findFont(36 * 4);
    D_800DAE08[11] = findFont(37 * 4);
    D_800DAE08[12] = findFont(38 * 4);
    D_800DAE08[13] = findFont(39 * 4);
    D_800DAE08[14] = findFont(40 * 4);
    D_800DAE08[16] = findFont(1 * 4);
    D_800DAE08[17] = findFont(3 * 4);
    D_800DAE08[18] = findFont(42 * 4);
    for (i = 0; i < 47; i++) {
        D_800DA620 = D_800DAB08[i] = func_80041F0C(3, D_801F4D9C[i * 4] + (D_801F4D9C[i * 4 + 1] << 8) + (D_801F4D9C[i * 4 + 2] << 16) + (D_801F4D9C[i * 4 + 3] << 24));
    }
    D_800DA611 = 1;
}

/* Load the battle ground and start the camera: one of its scripts by chance, or that for a boss. */
void enctLoadGround(void) {
    RECT r;
    s32 names[8];
    s32 boss, i, n, name;

    r.x = 272;
    r.y = 243;
    r.w = 16;
    r.h = 1;
    StoreImage(&r, D_8006EAC8[0]);
    DrawSync(0);
    r.x = 288;
    r.y = 243;
    r.w = 16;
    r.h = 1;
    StoreImage(&r, D_8006EAC8[1]);
    DrawSync(0);
    func_8004582C(6);
    func_8003DB78(D_80355D18);
    D_800DDEE8 = func_8003D8F4(func_80044924(D_80072404 + 18), 0, 3);
    func_80045F14(D_80072404 + 18, D_800DDEE8, 0);
    enctDrawWhileLoading();
    func_80029CEC(D_800DDEE8, 6, D_80072404 + 18);
    func_80041AEC(D_800DDEE8);
    func_80042004(D_800DDEE8);
    func_80041FD4(D_800DDEE8);
    func_80042214(D_800DDEE8);
    boss = 0;
    D_8006B43E = 1;
    if (D_8006EBC0 != 0) {
        boss = D_8006EBBE >= 0x200;
    } else if (D_8006EBBE >= 0x200) {
        boss = 1;
    }
    if (boss != 0) {
        if (func_80041F0C(0x10, NAME_BOSS) != 0) {
            func_8002A228(NAME_BOSS);
        } else {
            boss = 0;
        }
    }
    if (boss == 0) {
        name = NAME_BTI0;
        for (i = 0, n = 0; i != 8; i++) {
            if (func_80041F0C(0x10, name) != 0) {
                names[n] = name;
                n++;
            }
            name += 0x1000000;   /* the next digit */
        }
        if (D_800DAEDC == 0) {
            func_8002A228(names[rand() % n]);
        }
    }
    if (D_8006EBC0 != 0 && D_800DAEDC == 0) {
        func_8002A228(NAME_FADE);
    }
    if (func_80041F0C(0x10, NAME_LOOP) != 0 && D_800DAEDC == 0) {
        func_8002A228(NAME_LOOP);
    }
}

static __inline__ s32 third(s32 a) {
    return a / 3;
}

/* What the equipment of a fighter comes to: 0 weapon, 1 armor, 2 to 4 accessories. */
void enctEquipmentAdd(u8 n) {
    s16 attack = 0;
    s16 b5sum = 0;
    s16 hit = 0;
    s16 defense = 0;
    s16 magicDefense = 0;
    s16 evade = 0;
    s32 fa = 0;
    s32 fb = 0;
    Fighter *p = &D_800DB078[n];
    Character *c = &p->c;
    FighterStats *st = &D_800DB078[n].stats;
    s32 i = 0;
    s32 m;
    s16 v;

    for (; i < 3; i++) {
        D_800DDCCC |= p->items[i + 2].h8 & 2;
        if (p->items[i + 2].h8 & 0x20) {
            attack += p->items[i + 2].b4;
            b5sum += p->items[i + 2].b5;
            hit += p->items[i + 2].b6;
        }
        if (p->items[i + 2].h8 & 0x40) {
            defense += p->items[i + 2].b4;
            magicDefense += p->items[i + 2].b5;
            evade += p->items[i + 2].b6;
            fa |= p->items[i + 2].wC;
            fb |= p->items[i + 2].w10;
        }
        st->bE |= p->items[i + 2].h8 & 4;
        st->bF |= p->items[i + 2].h8 & 8;
        if (p->items[i + 2].h8 & 0x80) {
            if (p->items[i + 2].b4 >= 0x50) {
                D_800DDBD0[n].h0 -= p->items[i + 2].b4 & 0x7F;
            } else {
                D_800DDBD0[n].h0 += p->items[i + 2].b4;
            }
            D_800DDBD0[n].h2 += p->items[i + 2].b5;
        }
        D_800DDBD0[n].h4 |= p->items[i + 2].h8 & 0xD;
        if (p->items[i + 2].h8 & 1) {   /* more HP, percent */
            s16 old = c->hB8;

            c->hB8 = old * (p->items[i + 2].b4 + 100) / 100;
            if (old == c->hB8) {
                c->hB8++;
            }
            if (c->hB8 >= 1000) {
                c->hB8 = 999;
            }
        }
    }
    st->h4 = p->items[0].b4 + attack;
    st->h6 = p->items[1].b4 + defense;
    v = p->items[0].b6 + hit;
    if (v >= 100) {
        v = 99;
    }
    m = v * 200 / 300;
    st->hits[0] = third(c->b1A) + m;
    st->hits[1] = third(c->bA4) + m;
    st->hits[2] = third(c->bA5) + m;
    st->h8 = evade + (c->b1B + p->items[1].b6);
    st->hA = p->items[0].b5 + b5sum + 1;
    st->hC = p->items[1].b5 + magicDefense + 1;
    st->w10 = c->wC | p->items[1].wC | fa;
    st->w14 = c->w10 | p->items[1].w10 | fb;
    c->wA8 |= p->items[0].w14 | p->items[1].w14 | p->items[2].w14 | p->items[3].w14 | p->items[4].w14;
    c->wAC |= p->items[0].w18 | p->items[1].w18 | p->items[2].w18 | p->items[3].w18 | p->items[4].w18;
    st->w18 = p->items[1].w10 | fb;
    st->b3 = p->items[0].b1 & 0x1F;
    st->h1C[0] = st->h1C[1] = st->h1C[2] = st->h1C[3] = st->h1C[4] = st->h1C[5] = 100;
}

/* BattleChar.w14 when a fighter comes in. */
typedef struct {
    u8 pad0[0x14];
    u32 f0 : 1, f1 : 1, f2 : 2, number : 3, f7 : 25;
} NewCharBits;

/* Enter a fighter into the list that the effects use. */
void enctFighterEnter(u8 n) {
    Fighter *p = &D_800DB078[n];
    FighterState *s = &D_800DB078[n].s;
    u8 t;

    (&D_800DDD38[n])->actor = s->actor;
    (&D_800DDD38[n])->pos.vx = s->actor->pos.vx >> 12;
    (&D_800DDD38[n])->pos.vy = s->actor->pos.vy >> 12;
    (&D_800DDD38[n])->pos.vz = s->actor->pos.vz >> 12;
    (&D_800DDD38[n])->h18 = p->c.portrait;
    (&D_800DDD38[n])->b1B = p->c.element;
    (&D_800DDD38[n])->h28 = p->c.h14;
    (&D_800DDD38[n])->h2C = p->c.h20;
    ((NewCharBits *)&D_800DDD38[n])->number = D_801F4E78;
    ((NewCharBits *)&D_800DDD38[n])->f1 = 1;
    D_800DA718[D_800DA6F0] = n;
    D_800DA6F0++;
    t = p->items[0].kind;
    p->b435 = 3;
    p->b434 = 3;
    p->b437 = 0;
    (&D_800DDD38[n])->b2E = t;
}

/* Copy the data of a fighter's five pieces of equipment. */
void enctEquipmentLookUp(u8 n) {
    u8 which[5];
    Equipment *all;
    Equipment *to;
    s32 i;
    Fighter *p;
    u8 *w;

    i = 0;
    enctFrameBegin();
    all = D_801F4EA4;
    p = &D_800DB078[n];
    which[0] = p->c.h20;
    which[1] = p->c.h22;
    which[2] = p->c.h24[0];
    w = which;   /* FAKE: it has to be here */
    which[3] = p->c.h24[1];
    which[4] = p->c.h24[2];
    for (to = &D_800DB078[n].items[i]; i < 5; i++) {
        memmove(to++, &all[w[i]], sizeof(Equipment));
    }
    enctEquipmentAdd(n);
    enctFrameEnd();
}

/* Load a member of the party: texture, model, weapon. "who" is not used. */
void enctLoadMember(u8 n, u8 who) {
    MATRIX m1;
    FighterState *s;
    Fighter *p;
    void *image;
    void *weapon;
    void *q;
    s32 size;
    s32 i;
    s32 id;
    Model *held;
    u8 cnt;
    u8 kind;
    s32 *o;
    s32 len;
    u8 c;
    u32 w;
    Formation *form;
    void *dst;
    void *v;

    D_801F4EB5 = 0;
    D_801F4E78 = 0;
    s = &D_800DB078[n].s;
    p = &D_800DB078[n];
    cnt = 0;
    form = &D_800DA6F8;
    func_8004582C(14);
    if (D_8006EB5D & 1) {
        enctSetMonster(n, D_8007239C[n]);
    } else {
        enctSetCharacter(n, D_800DA612[n]);
    }
    id = p->c.portrait * 3;
    image = func_8003D8F4(func_80044924(id + 2), 1, 3);
    D_800DDCD0[0].file = id + 2;
    D_800DDCD0[0].dst = image;
    size = func_80044924(id + 3);
    D_800DDCD0[1].file = id + 3;
    D_800DDCD0[1].dst = s->model;
    i = 2;
    if (p->c.h20 != 0) {
        weapon = func_8003D8F4(func_80044924(id + 4), 1, 3);
        i = 3;
        D_800DDCD0[2].file = id + 4;
        D_800DDCD0[2].dst = weapon;
    }
    D_800DDCD0[i].file = 0;
    D_800DDCD0[i].dst = 0;
    func_80046698(D_800DDCD0, 0x80);
    enctDrawWhileLoading();
    if (D_8006EB5D & 1) {
        func_8003332C(image, 1, n * 64 + 640, 0, 1, 0, n * 2 + 240);
        v = image;
    } else {   /* two textures: the face for the panels, the body */
        archiveToPointers(image);
        q = ((void **)image)[2];
        func_8003332C(q, 1, 960, n * 32 + 256, 1, 0, n * 2 + 240);
        q = ((void **)image)[1];
        func_8003332C(q, 1, n * 64 + 640, 0, 1, 0, n * 2 + 240);
        v = q;
    }
    if (((ModelImage *)v)->b1C != 0 || ((ModelImage *)v)->b1D != 0) {
        D_801F4EB5 = 1;
    }
    enctEquipmentLookUp(n);
    if (p->c.h20 != 0) {   /* the file has a texture and a model for each kind of weapon */
        archiveToPointers(weapon);
        kind = D_800DB078[n].items[0].kind * 2 | 1;
        o = (s32 *)(kind * 4 + (s32)weapon);
        q = (void *)o[0];
        func_80033588(q, n * 16 + 384, 511, 384, n * 85 + 256);
        q = (void *)o[1];
        len = o[2] - (s32)q;
        len += 3;
        len &= ~3;
        v = s->model;
        do {   /* FAKE: the loop */
            dst = (u8 *)v + size;
        } while (0);
        s->weapon = dst;
        s->weaponSize = len;
        memmove(dst, (void *)o[1], len);
        size += len;
        enctFrame();
        func_8003D504(weapon);
    }
    enctFrameBegin();
    v = s->model;
    dst = (u8 *)v + 0x12000;
    s->w18 = dst;
    dst = (u8 *)v + size;
    s->actor = dst;
    switch (n) {
    case 0:
        D_800723B4 = s->actor;
        break;
    case 1:
        D_800723BC = s->actor;
        break;
    case 2:
        D_800723C4 = s->actor;
        break;
    }
    actorFileToPointers(s->model);
    held = actorCreateAt(s->model, s->actor, s->w18);
    actorSetTexture(s->actor, 1, 0, n * 64 + 640, 0);
    actorSaveOpenEyes(s->actor);
    actorSetClut(s->actor, 0, n * 2 + 240);
    actorMoveUvDown(s->actor);
    enctFrameEnd();
    enctFrameBegin();
    if (p->c.h20 != 0) {
        if (D_800DB078[n].items[0].kind == 5) {
            s->actor->flags |= 0x1000;
        }
        actorSetWeapon(s->actor, s->weapon, 0);
        actorSetWeapon(s->actor, s->weapon, 1);
        actorMakeWeaponsAt(s->actor, held, s->w18);
        modelSetClut(held, n * 16 + 384, 511);
        held->uvAdd = n * 85 * 256;
        modelApplyUvAdd(held);
        c = D_800DA612[n];
        /* its name: the number of the character, two digits (FAKE: w) */
        func_800424AC(D_800DA6D8[n], 0xE, (c / 10 & 0xFF) + (w = (((c % 10 & 0xFF) + '0') << 8) + '0'), held);
        s->weaponDrawn = 1;
    }
    s->actor->rot.vx = 0;
    s->actor->rot.vy = form->angle[n] << 9;
    s->actor->rot.vz = 0;
    s->x = s->actor->pos.vx = D_800D8B40[form->place[n] & 0xF];
    s->y = s->actor->pos.vy = 0;
    s->z = s->actor->pos.vz = D_800D8B80[form->place[n] >> 4];
    if (D_8006EB5D & 1) {
        s->actor->flags |= 1;
    } else {
        s->actor->flags |= 0x401;
    }
    s->angle = s->homeAngle = form->angle[n] * 8;
    s->stamina = 70;
    enctFrameEnd();
    enctFrameBegin();
    enctFighterEnter(n);
    if (D_800DB078[n].c.h16 / 4 >= D_800DB078[n].c.hB8) {
        D_800DDD38[n].w14 |= 0x80000000;   /* few HP */
    }
    charBits(n).f10 = D_801F4EB5;
    actorStartMotion(s->actor, 1, 0);
    actorUpdateMotion(s->actor);
    scriptStart(s->actor, 8, 0);
    actorBoneMatrices(s->actor);
    actorWorldMatrices(s->actor);
    actorGetBox(s->actor, &s->actor->min, &s->actor->max);
    actorUpdateMatrices(s->actor);
    func_800324F0(s->actor, 11, &D_800DB078[n].s.vC, &m1);
    if (!(D_8006EB5D & 1)) {
        D_800DDD38[n].w14 |= 0x1000;
    } else if (p->c.h16 >= 1000) {
        p->c.h16 = p->c.hB8 = 999;
    }
    D_800DDBC4 = D_800DDF40 |= fighterBit(n);
    func_8003D504(image);
    if (p->c.portrait >= 0x2B && p->c.portrait < 0x31) {   /* Pip */
        pipSetTechColors(p->c.element);
    }
    D_800DAF20.fighter = n;
    D_800DAF20.b112 = 0;
    if (p->c.h20 == 0x26) {
        D_800DDD38[n].w14 |= 0x2000;
    }
    for (i = 0; i < 3; i++) {
        if (p->c.h24[i] == 0xC1) {
            cnt++;
            D_800DDD38[n].w14 |= 0x4000;
        }
    }
    if (p->c.h20 == 0x3D) {
        for (i = 0; i < 3; i++) {
            if (p->c.h24[i] == 0xC0) {
                cnt++;
            }
        }
        if (cnt == 2) {
            D_800DDD38[n].w14 |= 0x8000;
        }
    }
    for (i = 0; i < 3; i++) {   /* accessories that open rows of the grid */
        if (D_800DB078[n].items[i + 2].h8 & 0x10) {
            s->h2 += D_800DB078[n].items[i + 2].b4;
        }
    }
    if (s->h2 >= s->h50) {
        s->h2 = s->h50;
    }
    enctFrameEnd();
}

/* Get memory for the models of the monsters: count what they and their weapons need. */
void enctMonsterMemory(void) {
    u8 files[8];
    void *weapons[4];
    u8 any = 0;
    s32 i, j, n, k;
    MonsterData *e;

    if (D_8006EBBE != ENCOUNTER_SERGE) {
        D_800DAE00 = 0;
        func_8004582C(14);
        for (i = 0; i < 3; i++) {
            files[i] = 0;
            if (D_800DA78C[i] != 0xFF) {
                e = D_801F4EA0;
                e += D_800DA78C[i];
                D_800DAE00 = (D_800DAE00 + func_80044924(e->portrait * 3 + 3) + 3) & ~3;
                if (e->weapon != 0) {
                    if (e->weaponFile) {
                        files[i] = e->weaponFile;
                        D_800DAE00 += func_80044924(e->weaponFile + FILE_WEAPON);
                        any = 1;
                        for (j = 0; j < D_800DAAEE[i]; j++) {
                            D_800DAE00 += 0xB8;
                        }
                    }
                }
            }
        }
        if (any) {
            for (i = 0, j = 0; i < 3; i++) {
                if (files[i]) {
                    weapons[j] = func_8003D8F4(func_80044924(files[i] + FILE_WEAPON), 1, 3);
                    D_800DDCD0[j].file = files[i] + FILE_WEAPON;
                    D_800DDCD0[j].dst = weapons[j];
                    j++;
                }
            }
            D_800DDCD0[j].file = 0;
            D_800DDCD0[j].dst = 0;
            func_80046698(D_800DDCD0, 0x80);
            enctDrawWhileLoading();
            n = 0;
            for (i = 0; i < 3; i++) {
                if (files[i]) {
                    modelFileVertsSize(weapons[n], &D_801F4EC0[i]);
                    for (k = 0; k < D_800DAAEE[i]; k++) {
                        D_800DAE00 += D_801F4EC0[i];
                    }
                    func_8003D504(weapons[n]);
                    n++;
                }
            }
        }
    } else {
        D_800DAE00 = 0x2D000;
    }
    func_8003DB78(D_80355D50);
    D_8006EBAC = D_800DAC30[0] = D_800DAC30[1] = D_800DAC30[2] = func_8003D8F4(D_800DAE00, 0, 3);
}

/* Size of a texture (TIM file): columns of 64, or lines, 128 or 256. */
s32 enctTextureSize(u8 *tim, u8 lines) {
    u32 w;
    u32 h;

    w = (tim[11] << 24) + (tim[10] << 16) + (tim[9] << 8) + tim[8];   /* skip the palette */
    tim += w;
    w = (tim[13] << 8) + tim[12];
    h = (tim[15] << 8) + tim[14];
    if (lines == 0) {
        if (w >> 6) {
            return (u16)w >> 6;
        }
        return 1;
    }
    if (h <= 128) {
        return 128;
    }
    return 256;
}

/* Load a monster into place n: id is its kind, slot which of the three kinds that is, load: the
 * first of its kind. The result is 0 if there would be too much to draw: then it stays away. */
s32 enctLoadMonster(u8 n, u8 id, u8 slot, u8 load, s32 *total) {
    MATRIX m1;
    s32 out;
    void *image;
    s32 size;
    u8 *base;
    void *weapon;
    void *file;
    u8 ret;
    u8 setStats;
    u8 wait;
    void *q;
    u8 *first;
    void *dst;
    s32 len;
    void *v;
    s32 i;
    s32 num;
    s32 *o;
    u8 kind;
    u8 none;
    FighterState *s;
    Fighter *p;
    Formation *form;

    form = &D_800DA6F8;
    ret = 1;
    setStats = 1;
    wait = 1;
    first = D_800DAC30[0];
    s = &D_800DB078[n].s;
    p = &D_800DB078[n];
    s->model = D_800DAC30[slot];
    base = first + D_800DAE00;
    enctSetMonster(n, id);
    if (D_8006EBBE == ENCOUNTER_SERGE) {   /* the party of ENCOUNTER_LYNX: Serge, Kid and a third one */
        switch (n - 3) {
        case 0:
            none = 1;
            for (i = 0; i < 3; i++) {
                if (D_80072406[i] == 0) {
                    id = D_80072406[i];
                    p->c.portrait = D_80072406[i];
                    p->c.h20 = D_800723A0[i];
                    none = 0;
                    break;
                }
            }
            if (none) {
                id = 0;
                p->c.portrait = 0;
                p->c.h20 = 0x22;
            }
            p->c.h14 = D_8006EBC8.chars[id].h14;
            break;
        case 1:
            none = 1;
            for (i = 0; i < 3; i++) {
                if (D_80072406[i] == 1) {
                    id = D_80072406[i];
                    p->c.portrait = D_80072406[i];
                    p->c.h20 = D_800723A0[i];
                    none = 0;
                    break;
                }
            }
            if (none) {
                id = p->c.portrait = 1;
                p->c.h20 = 0x29;
            }
            p->c.h14 = D_8006EBC8.chars[id].h14;
            break;
        case 2:
            for (i = 0; i < 3; i++) {
                if (D_80072406[i] == D_8006EBC8.h2310[0xE4]) {
                    p->c.h20 = D_800723A0[i];
                    id = p->c.portrait = D_80072406[i];
                    if (id == 43) {   /* Pip: the form it has now */
                        id = p->c.portrait = D_8006EBC8.chars[43].portrait;
                        p->c.element = D_8006EBC8.chars[43].element;
                        p->c.h14 = D_8006EBC8.chars[43].h14;
                    } else {
                        p->c.element = D_8006EBC8.chars[id].element;
                        p->c.h14 = D_8006EBC8.chars[id].h14;
                    }
                    break;
                }
            }
            break;
        }
    } else {
        id = p->c.portrait;
    }
    if (load) {
        D_801F4EB5 = 0;
        func_8004582C(14);
        num = id * 3;
        image = func_8003D8F4(func_80044924(num + 2), 1, 3);
        D_800DDCD0[0].file = num + 2;
        D_800DDCD0[0].dst = image;
        size = func_80044924(num + 3);
        D_800DDCD0[1].file = num + 3;
        D_800DDCD0[1].dst = s->model;
        i = 2;
        if (p->c.h20 != 0 && p->c.b2F != 0) {
            weapon = func_8003D8F4(func_80044924(num + 4), 1, 3);
            i = 3;
            D_800DDCD0[2].file = num + 4;
            D_800DDCD0[2].dst = weapon;
        }
        D_800DDCD0[i].file = 0;
        D_800DDCD0[i].dst = 0;
        func_80046698(D_800DDCD0, 0x80);
        enctDrawWhileLoading();
        if (D_800DAA52 != 0 && (u16)enctTextureSize(image, 1) == 256) { /* a high one needs a column of its own */
            D_800DAA52 = 0;
            D_800DAA51++;
        }
        if (D_8006EBBE == ENCOUNTER_SERGE) {
            archiveToPointers(image);
            q = ((void **)image)[1];
            func_8003332C(q, 1, D_800DAA51 * 64 + 832, D_800DAA52, 1, 0, slot * 2 + 246);
            D_800DDAB0[slot * 2].x = D_800DAA51 * 64 + 832;
            D_800DDAB0[slot * 2].y = D_800DAA52;
            D_800DDAB0[slot * 2 + 1].x = 0;
            D_800DDAB0[slot * 2 + 1].y = slot * 2 + 246;
            v = q;
            file = image;
            image = v;
        } else {
            func_8003332C(image, 1, D_800DAA51 * 64 + 832, D_800DAA52, 1, 0, slot * 2 + 246);
            D_800DDAB0[slot * 2].x = D_800DAA51 * 64 + 832;
            D_800DDAB0[slot * 2].y = D_800DAA52;
            D_800DDAB0[slot * 2 + 1].x = 0;
            D_800DDAB0[slot * 2 + 1].y = slot * 2 + 246;
            v = image;
        }
        if (((ModelImage *)v)->b1C != 0 || ((ModelImage *)v)->b1D != 0) {
            D_801F4EB5 = 1;
        }
        if (p->c.h20 != 0 && p->c.b2F != 0) {
            enctEquipmentLookUp(n);
            enctFrame();
            wait = 0;
            setStats = 0;
            archiveToPointers(weapon);
            kind = D_800DB078[n].items[0].kind * 2 | 1;
            o = (s32 *)(kind * 4 + (s32)weapon);
            q = (void *)o[0];
            func_80033588(q, 0, slot * 2 + 247, 416, slot * 85 + 256);
            q = (void *)o[1];
            len = o[2] - (s32)q;
            len += 3;
            len &= ~3;
            v = s->model;
            dst = (u8 *)v + size;
            size += len;
            s->weapon = dst;
            s->weaponSize = len;
            D_800DA6E8 = dst;
            memmove(s->weapon, (void *)o[1], len);
            enctFrame();
            func_8003D504(weapon);
        }
        actorFileToPointers(s->model);
        v = s->model;
        v = (u8 *)v + size;
        D_800DAC30[slot + 1] = v;
        D_800DAA52 = (D_800DAA52 + (u16)enctTextureSize(image, 1)) & 0xFF;
        if (D_800DAA52 == 0) {
            D_800DAA51 += enctTextureSize(image, 0);
        }
        if (wait) {
            enctFrame();
        }
        if (D_8006EBBE == ENCOUNTER_SERGE) {
            func_8003D504(file);
        } else {
            func_8003D504(image);
        }
        D_801F4E78 = 0;
    }
    func_8003DB78(D_80355D24);
    s->actor = actorCreate(s->model, 0);
    switch (n) {
    case 3:
        D_800723CC = s->actor;
        break;
    case 4:
        D_800723D4 = s->actor;
        break;
    case 5:
        D_800723DC = s->actor;
        break;
    case 6:
        D_800723E8 = s->actor;
        break;
    case 7:
        D_800723EC = s->actor;
        break;
    case 8:
        D_800723F0 = s->actor;
        break;
    }
    actorCountFaces(s->actor, &out);
    *total += out;
    if (*total > 3000) {
        actorFree(s->actor);
        ret = 0;
    }
    if (ret) {
        if (setStats) {
            enctEquipmentLookUp(n);
        }
        enctFrameBegin();
        actorSetTexture(s->actor, 1, 0, D_800DDAB0[slot * 2].x, D_800DDAB0[slot * 2].y);
        /* FAKE: D_800DDAB0[slot * 2 + 1] */
        actorSetClut(s->actor, ((RECT *)&((s16 *)D_800DDAB0)[slot * 8 | 4])->x, ((RECT *)&((s16 *)D_800DDAB0)[slot * 8 | 4])->y);
        if (load) {
            actorMoveUvDown(s->actor);
        }
        if (p->c.h20 != 0 && p->c.b2F != 0) {
            actorSetWeapon(s->actor, D_800DA6E8, 0);
            actorSetWeapon(s->actor, D_800DA6E8, 1);
            actorMakeWeaponsAt(s->actor, (Model *)D_800DAC30[slot + 1], base);
            if (load) {
                modelSetClut((Model *)D_800DAC30[slot + 1], 0, slot * 2 + 247);
                ((Model *)D_800DAC30[slot + 1])->uvAdd = slot * 85 * 256 + 128;
                modelApplyUvAdd((Model *)D_800DAC30[slot + 1]);
            }
            if (D_8006EBBE == ENCOUNTER_SERGE) {
                modelFileVertsSize(s->weapon, &D_801F4EC0[slot]);
            }
            D_800DAC30[slot + 1] += 0xB8;
            D_800DAC30[slot + 1] += D_801F4EC0[slot];
        }
        s->actor->rot.vx = 0;
        s->actor->rot.vy = form->angle[n] << 9;
        s->actor->rot.vz = 0;
        s->x = s->actor->pos.vx = D_800D8B40[form->place[n] & 0xF];
        s->y = s->actor->pos.vy = 0;
        s->z = s->actor->pos.vz = D_800D8B80[form->place[n] >> 4];
        s->actor->flags |= 1;
        kind = id - 0x40;
        none = form->angle[n] * 8;   /* FAKE: another variable for it */
        s->b4C = kind;
        s->angle = s->homeAngle = none;
        s->h60 = D_800DA616 & fighterBit(n);
        s->h5C = D_800DA616 & fighterBit(n);
        s->h5E = D_800DA600 & fighterBit(n);
        if (!(p->c.h14 & 0xC000)) {   /* male or female by chance */
            u32 r = (u16)func_80019690(1, 2);

            p->c.h14 = p->c.h14 | r << 14;
        }
        enctFrameEnd();
        enctFrameBegin();
        enctFighterEnter(n);
        charBits(n).f10 = D_801F4EB5;
        actorStartMotion(s->actor, 1, 0);
        actorUpdateMotion(s->actor);
        if (s->h5C == 0) {
            scriptStart(s->actor, 8, 0);
        }
        actorBoneMatrices(s->actor);
        actorWorldMatrices(s->actor);
        actorGetBox(s->actor, &s->actor->min, &s->actor->max);
        actorUpdateMatrices(s->actor);
        func_800324F0(s->actor, 11, &D_800DB078[n].s.vC, &m1);
        D_800DDD38[n].h18 |= 0x8000;
        D_800DDD38[n].w14 &= ~0x1000;
        D_800DDBC4 = D_800DDF40 |= fighterBit(n);
        if (p->c.h14 & 0x4000) {   /* males have 5 percent more HP, ... */
            p->c.hB8 = p->c.h16 = p->c.h16 * 105 / 100;
        }
        if (p->c.h14 & 0x8000) {   /* ... females 5 less */
            if ((p->c.hB8 = p->c.h16 = p->c.h16 * 95 / 100) == 0) {
                p->c.hB8 = p->c.h16 = 1;
            }
        }
        D_801F4E78++;
        D_800DAF20.b11A = n;
        enctFrameEnd();
    }
    return ret;
}

/* Load the monsters, at most 6, and make their names: with a number if there are several of a kind. */
void enctLoadMonsters(void) {
    s32 cnt[3];
    u8 ids[8];
    s32 total = 0;
    s32 i, n, k, load;
    s16 j;

    enctMonsterMemory();
    i = 0;
    n = 0;
    D_800DAA52 = 0;
    D_800DAA51 = 0;
    cnt[0] = cnt[1] = cnt[2] = 0;
    D_800DAF20.h126 = 3;
    for (; i < 3; i++) {
        cnt[i] = 0;
        if (D_800DA78C[i] != 0xFF) {
            ids[n] = D_800DA78C[i];
            load = 1;
            j = D_800DAAEE[i];
            while (--j != -1) {
                if ((u8)enctLoadMonster(D_800DAF20.h126, D_800DA78C[i], i, load, &total) == 0) {
                    i = 3;
                    break;
                }
                D_800DAF20.h126++;
                cnt[i]++;
                load = 0;
                if (D_800DAF20.h126 >= 9) {
                    i = 3;
                    break;
                }
            }
            n++;
        }
    }
    for (i = 0, k = 3; i < 3; i++) {
        n = 0;
        for (j = cnt[i]; j != 0; j--) {
            if (cnt[i] >= 2) {
                n++;
            }
            fighterSetName(k, ids[i], 1, n);
            k++;
        }
    }
}

/* Load the tables. */
void enctLoadTables(void) {
    void *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8;

    func_8004582C(6);
    D_800DDF40 = 0;
    D_800DA6F0 = 0;
    p1 = func_8003D8F4(func_80044924(FILE_EQUIPMENT), 1, 3);
    D_801F4EA4 = p1;
    D_800DDCD0[0].file = FILE_EQUIPMENT;
    D_800DDCD0[0].dst = p1;
    p2 = func_8003D8F4(func_80044924(FILE_MONSTERS), 1, 3);
    D_801F4EA0 = p2;
    D_800DDCD0[1].file = FILE_MONSTERS;
    D_800DDCD0[1].dst = p2;
    p3 = func_8003D8F4(func_80044924(FILE_FORMATIONS), 1, 3);
    D_801F4EAC = p3;
    D_800DDCD0[2].file = FILE_FORMATIONS;
    D_800DDCD0[2].dst = p3;
    p4 = func_8003D8F4(func_80044924(FILE_GROUPS), 1, 3);
    D_801F4EA8 = p4;
    D_800DDCD0[3].file = FILE_GROUPS;
    D_800DDCD0[3].dst = p4;
    p5 = func_8003D8F4(func_80044924(FILE_FIELDS), 1, 3);
    D_801F4EB0 = p5;
    D_800DDCD0[4].file = FILE_FIELDS;
    D_800DDCD0[4].dst = p5;
    func_8003DB78(D_80355DA4);
    p6 = func_8003D8F4(func_80044924(FILE_TEXTS), 0, 3);
    D_800DA6D0 = p6;
    D_800DDCD0[5].file = FILE_TEXTS;
    D_800DDCD0[5].dst = p6;
    func_8003DB78(D_80355DB4);
    p7 = func_8003D8F4(func_80044924(0x8D), 0, 3);
    D_8006EBB8 = (s32)p7;
    D_800DDCD0[6].file = 0x8D;
    D_800DDCD0[6].dst = p7;
    func_8003DB78(D_80355D3C);
    p8 = func_8003D8F4(func_80044924(FILE_ELEMENTS), 0, 3);
    D_800DDEF0 = p8;
    D_800DDCD0[7].file = FILE_ELEMENTS;
    D_800DDCD0[7].dst = p8;
    D_800DDCD0[8].file = 0;
    D_800DDCD0[8].dst = 0;
    func_80046698(D_800DDCD0, 0x80);
    enctDrawWhileLoading();
    D_800DAE00 = 0;
}

/* Load the party, in the order of the characters' numbers. After the first one the camera turns to it. */
void enctLoadParty(void) {
    u8 who[8], place[8], usual[8];
    s32 names[8];
    s32 i, j, n, name, v, m;
    u8 f;

    f = 1;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 80; j++) {
            D_800DAD08[0][i * 80 + j] = 0xFF;
        }
        if (D_8006EBBE == ENCOUNTER_SERGE && i != 0) {
            f = 0;
        }
        if (f) {
            func_8003DB78(D_80355D94);
            D_800DA6D8[i] = func_8003D8F4(0x10, 0, 3);
        }
    }
    f = 1;
    for (i = 0; i < 3; i++) {
        func_8003DB78(D_80355D44);
        if (D_8006EBBE == ENCOUNTER_SERGE && i != 0) {
            f = 0;
        }
        if (f) {
            D_800DA980.models[i] = D_800DB078[i].s.model = func_8003D8F4(0x12000, 0, 3);
            switch (i) {
            case 0:
                D_8006EBA0 = D_800DA980.models[i];
                break;
            case 1:
                D_8006EBA4 = D_800DA980.models[i];
                break;
            case 2:
                D_8006EBA8 = D_800DA980.models[i];
                break;
            }
        }
        v = D_800DA612[i];
        if (D_8006B456 == 0 && D_800DAE58.party[i] != 0xFF) {
            v = D_800DAE58.party[i];
        }
        who[i] = v;
        place[i] = i;
        usual[i] = D_800DA612[i];
    }
    for (i = 0; i < 2; i++) {
        for (j = i + 1; j < 3; j++) {
            if (who[j] < who[i]) {
                s32 q;

                q = who[i];
                who[i] = who[j];
                who[j] = q;
                q = place[i];
                place[i] = place[j];
                place[j] = q;
                q = usual[i];
                usual[i] = usual[j];
                usual[j] = q;
            }
        }
    }
    D_800DAF20.h124 = -1;
    for (i = 0; i < 3; i++) {
        if (i == 1 && D_800DAE58.b84 == 0) {
            if (D_8006EBC0 == 0 || D_8006B455 != 0) {
                while (func_80032A08(0) || func_8002A040(0)) {
                    enctFrame();
                }
            }
            cameraScriptStop();
            name = NAME_PLI0;
            for (m = 0, n = 0; m != 8; m++) {
                if (func_80041F0C(0x10, name) != 0) {
                    names[n] = name;
                    n++;
                }
                name += 0x1000000;
            }
            func_8002A228(names[rand() % n]);
        }
        if (usual[i] != 0xFF) {
            enctLoadMember(place[i], usual[i]);
            D_800DAF20.h124++;
        }
    }
    for (i = 0; i < 3; i++) {
        D_800DB078[i].s.h64 = D_800D8AF8[D_800DAF20.h124][i];
        D_800DB078[i].s.h66 = D_800D8B0A;
    }
}

/* Fill the element grid of a fighter from the list in its data. */
void enctFillGrid(u8 n) {
    s32 i, j, cnt;
    u16 k;
    Fighter *p = &D_800DB078[n];
    Element *e = D_800DDEF0;

    p->s.h50 = -1;
    e->color = 0;
    for (i = 0; i < 80; i++) {
        p->grid[i] = 0;
        D_800DB078[n].gridSave[i] = 0xFFFF;
    }
    for (i = 0, cnt = 0; i < 8; i++) {
        for (j = 0; j < 10; j++) {
            if (hasFighterBit(p->c.h30[i], j) != 0) {
                do {   /* FAKE: the loop, also twice below */
                    if ((D_8006EB5D & 1) && i != 0 && j != 8) {
                        p->c.h40[cnt] &= 0x3FFF;
                    }
                } while (0);
                D_800DB078[n].gridState[i * 10 + j] = (p->c.h40[cnt] & 0x4000) >> 8;
                do {
                    if (n < 3) {
                        D_800DAD08[0][n * 80 + i * 10 + j] = cnt;
                    }
                } while (0);
                if (D_800DB078[n].gridState[i * 10 + j] & 0x40) {
                    p->grid[i * 10 + j] = 0;
                    D_800DB078[n].gridSave[i * 10 + j] = 0xFFFF;
                } else {
                    p->grid[i * 10 + j] = p->c.h40[cnt] & 0x7FFF;
                    if (p->grid[i * 10 + j] != 0) {
                        D_800DB078[n].s.h50 = i;
                    }
                    /* the techs of Pip depend on its form */
                    if (p->grid[i * 10 + j] >= 0x11F && p->grid[i * 10 + j] <= 0x124) {
                        if (p->grid[i * 10 + j] == 0x11F || p->grid[i * 10 + j] == 0x121 || p->grid[i * 10 + j] == 0x123) {
                            p->grid[i * 10 + j] = D_801F4E7C[(p->c.portrait - 0x2B) * 3];
                        } else if (p->grid[i * 10 + j] == 0x120 || p->grid[i * 10 + j] == 0x122 || p->grid[i * 10 + j] == 0x124) {
                            p->grid[i * 10 + j] = D_801F4E7C[(p->c.portrait - 0x2B) * 3 + 1];
                        }
                    }
                    if (p->grid[i * 10 + j] == 0x7E) {
                        D_801F4EB4 = 1;
                    }
                    D_800DB078[n].gridSave[i * 10 + j] = D_800DA612[n] * 48 + cnt;
                    /* levels above or below its own */
                    if (e[p->grid[i * 10 + j]].level - 1 != i) {
                        if (i < e[p->grid[i * 10 + j]].level - 1) {
                            k = (e[p->grid[i * 10 + j]].level - 1 - i) << 8;
                        } else {
                            k = ((i - (e[p->grid[i * 10 + j]].level - 1)) << 8) | 0x8000;
                        }
                        do {
                            D_800DB078[n].gridState[i * 10 + j] |= k;
                        } while (0);
                    }
                    if (e[p->grid[i * 10 + j]].level == 0) {
                        D_800DB078[n].gridState[i * 10 + j] &= 0xFF;
                    }
                }
                cnt++;
                D_800DB078[n].gridState[i * 10 + j] |= e[p->grid[i * 10 + j]].flags & 0x30;
            }
        }
    }
}

/* The same, and no row can be used yet. */
void enctFillGridClosed(u8 n) {
    D_800DB078[n].s.h2 = -1;
    enctFillGrid(n);
}

/* Set a fighter to the data of a monster. */
void enctSetMonster(u8 n, u8 monster) {
    Fighter *p;
    MonsterData *q;

    enctFrameBegin();
    p = &D_800DB078[n];
    q = D_801F4EA0;
    q += monster;
    D_801F4ED0 = q;
    bzero(p, 0x16C);
    enctFrameEnd();
    enctFrameBegin();
    memmove(p, q, sizeof(MonsterData));
    if (D_8006EBC8.h2310[0x3F] == 0) {
        p->c.hB8 = p->c.h16;
    } else if (D_8006EBBE != ENCOUNTER_SERGE) {   /* New Game+: twice the HP */
        s32 t = p->c.h16 * 2;

        p->c.h16 = t;
        p->c.hB8 = t;
        if ((s16)t > 30000) {
            p->c.h16 = 30000;
            p->c.hB8 = 30000;
        }
    }
    enctFillGridClosed(n);
    if ((D_8006EB5D & 1) && n < 3) {
        fighterSetName(n, monster, 1, 0);
        D_800DB078[n].c.wA8 |= 0x400400;
        D_800DB078[n].s.b2D = 1;
        p->c.b2E = 8;
        D_800DB078[n].s.wait = 8;
        if (D_8006B3F4 != 0) {
            if (D_800DAE58.b8E[n] != 0xFF) {
                if (D_800DAE58.b8E[n] == 0xFE) {
                    func_80342CA4(n, 0, 1);
                } else {
                    func_80342CA4(n, D_800DAE58.b8E[n], 0);
                }
            }
        }
    } else {
        p->c.b2E += (u16)func_80019690(0, p->c.b2E >> 2);
        D_800DB078[n].s.wait = (u16)func_80019690(D_8006EBBE >= 0x180, p->c.b2E);
        p->c.wA8 |= 0x400;
    }
    enctFrameEnd();
}

/* Set a fighter to a character of the save data. */
void enctSetCharacter(u8 n, u8 who) {
    Fighter *p;

    enctFrameBegin();
    p = &D_800DB078[n];
    bzero(p, 0x16C);
    enctFrameEnd();
    enctFrameBegin();
    memmove(p, &D_8006EBC8.chars[who], sizeof(Character));
    if (D_8006B456 == 0) {
        if (D_800DAE58.party[n] != 0xFF) {
            p->c.portrait = D_800DAE58.party[n];
            if (D_800DAE58.party[n] == 0x31) {
                p->c.h20 = 0x80;
                who = 0x31;
            }
        }
    }
    fighterSetName(n, who, 0, 0);
    D_800DB078[n].s.b2D = 1;
    D_800DB078[n].s.w58 = D_800DB078[n].c.wA8 |= 0x400400;
    p->c.b2E = 8;
    D_800DB078[n].s.wait = 8;
    if (D_8006B3F4 != 0) {
        if (D_800DAE58.b8E[n] != 0xFF) {
            if (D_800DAE58.b8E[n] == 0xFE) {
                func_80342CA4(n, 0, 1);
            } else {
                func_80342CA4(n, D_800DAE58.b8E[n], 0);
            }
        }
    }
    enctFillGridClosed(n);
    enctFrameEnd();
}

/* Set up the windows and their text. */
void enctSetWindows(void) {
    RECT r;
    s32 i;

    enctFrameBegin();
    D_800723E0 = D_800567D0;
    for (i = 0; i < 5; i++) {
        bzero(&D_800DAC50[i], sizeof(BattleWindow));
    }
    r.x = 256;
    r.y = 255;
    r.w = 256;
    r.h = 1;
    LoadImage(&r, D_801F4B9C);
    D_800DAA58[1].b36 = 0;
    D_800DAA58[1].loading = 0;
    D_800DAA58[0].loading = 0;
    D_800DAA58[0].buffers[0] = func_8003D8F4(0x100, 0, 3);
    D_800DAA58[0].buffers[1] = func_8003D8F4(0x100, 0, 3);
    D_800DAA58[1].buffers[0] = func_8003D8F4(0x100, 0, 3);
    D_800DAA58[1].buffers[1] = func_8003D8F4(0x100, 0, 3);
    D_800DDF4D = 0;
    D_800DDF4C = 0;
    D_800DDD32 = 0;
    D_800DABE8[0].x = D_800DABE8[0].y = 0;
    D_800DABE8[0].w = D_800DABE8[0].h = 255;
    D_800DABE8[1].w = D_800DABE8[2].w = D_800DABE8[3].w = D_800DABE8[4].w = 16;
    D_800DABE8[1].h = D_800DABE8[2].h = D_800DABE8[3].h = D_800DABE8[4].h = 16;
    D_800DABE8[5].w = D_800DABE8[5].h = 32;
    D_800DABE8[1].x = 0;
    D_800DABE8[1].y = 0;
    D_800DABE8[2].x = 0;
    D_800DABE8[2].y = 16;
    D_800DABE8[3].x = 16;
    D_800DABE8[3].y = 0;
    D_800DABE8[4].x = 16;
    D_800DABE8[4].y = 16;
    D_800DABE8[5].x = 0;
    D_800DABE8[5].y = 32;
    D_800DDBB0[1].x = 448;
    D_800DDBB0[1].y = 256;
    D_800DDBB0[0].w = 320;
    D_800DDBB0[0].h = 224;
    D_800DDBB0[1].w = 320;
    D_800DDBB0[1].h = 224;
    enctFrameEnd();
}

/* Load the scripts of the encounter and set each of them to its start. */
void enctLoadScripts(void) {
    s32 i, j;
    BattleScript *e;

    func_8004582C(6);
    func_8003DB78(D_80355D64);
    D_800DDF44 = func_8003D8F4(func_80044924(D_8006EBBE + FILE_ENCOUNTER), 0, 3);
    func_80045F14(D_8006EBBE + FILE_ENCOUNTER, D_800DDF44, 0);
    func_8003DB78(D_80355D70);
    D_800DDB30 = func_8003D8F4(sizeof(BattleScripts), 0, 3);
    bzero(D_800DDB30, sizeof(BattleScripts));
    enctDrawWhileLoading();
    archiveToPointers((u32 *)D_800DDF44);
    D_800DDB5C = D_800DDF44->scripts;
    D_800DAAE0 = D_800DDF44->texts;
    D_800DDB30->code = (u8 *)D_800DDB5C->parts[D_800DDB5C->n];
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 5; j++) {
            D_800DDB30->orders[i][j].b6 = 0;
        }
        D_800DDB30->norders[i] = -1;
    }
    for (i = 0; i < D_800DDB5C->n; i++) {
        enctFrameBegin();
        func_8003DB78(D_80355D7C);
        D_800DDB30->scripts[i] = func_8003D8F4(sizeof(BattleScript), 0, 3);
        bzero(D_800DDB30->scripts[i], sizeof(BattleScript));
        for (j = 0; j < 0x20; j++) {
            D_800DDB30->scripts[i]->pc[j] = 0xFFFF;
            D_800DDB30->scripts[i]->priority[j] = 0xFF;
            D_800DDB30->scripts[i]->part[j] = 0xFF;
        }
        D_800DDB30->scripts[i]->wait = 0;
        D_800DDB30->scripts[i]->waits = 0;
        D_800DDB30->scripts[i]->depth = 0;
        D_800DDB30->b684[i] = i;
        D_800DDB30->scripts[i]->pc[0] = D_800DDB5C->parts[i][0];
        D_800DDB30->scripts[i]->priority[0] = 0;
        D_800DDB30->scripts[i]->part[0] = 0;
        D_800DDB30->scripts[i]->fighter = 0xFF;
        D_800DDB30->scripts[i]->moves = 0;
        D_800DDB30->scripts[i]->b1A0 = 8;
        e = D_800DDB30->scripts[i];
        e->b18A = 0;
        e->b189 = 0;
        e->inTurn = 0;
        e->b1A3 = 0;
        D_800DDB30->scripts[i]->team = 0xFF;
        enctFrameEnd();
    }
    for (; i < 0x20; i++) {
        D_800DDB30->b684[i] = 0xFF;
    }
    D_800DDB30->b82E = 0;
    for (i = 0; i < 3; i++) {
        D_800DDB30->vars[i + 0x1F] = D_800DB078[i].s.b4C = D_800DA612[i];
    }
    for (i = 3; i < 9; i++) {
        D_800DDB30->vars[i + 0x1F] = D_800DB078[i].s.b4C;
    }
    for (i = 0; i < 4; i++) {
        D_800DDB30->vars[i * 3 + 0x10] = 0xFF;
        D_800DDB30->vars[i * 3 + 0x11] = 0xFFFF;
        D_800DDB30->vars[i * 3 + 0x12] = 0;
    }
    D_800DAF20.b11A = 0xFF;
    for (i = 0; i < 8; i++) {   /* what is kept from one battle to the next, ... */
        D_800DDB30->vars[i] = D_8006EBC8.h2310[i + 0x1E8];
    }
    for (i = 0; i < 0x10; i++) {
        D_800DDB30->vars[i + 0x30] = D_8006EBC8.h2310[i + 0x1F0];
    }
    D_800DDB30->b831 = 1;
    D_800DDB30->vars[0x2E] = 1;
    D_800DDB30->b839 = 0;
    D_800DDF4B = 0;
    D_800DDD30 = 0;
}

/* Memory for the packets of the display that change. */
void enctDisplayMemory(void) {
    func_8003DB78(D_80355D8C);
    D_800DA6F4 = (s32)func_8003D8F4(2 * 0x4B0, 0, 3);
    D_800DDF4A = 0;
}

/* Choose the encounter: a number from 0x200 on stands for a formation, a lower one for a place in
 * the world with 8 of them that are not equally likely. */
void enctChooseEncounter(void) {
    s32 i, j;
    s32 pad[4];   /* FAKE: not used, for the size of the stack */
    Formation *all;
    s32 n;
    u8 x;

    if (D_8006EBC0 != 0) {
        if (D_8006EBBE < 0x200) {
            s32 r = func_80019690(0, 0x9F5);

            for (i = 0; i < 8; i++) {
                if ((u16)r >= D_801F4E58[i * 2] && (u16)r < D_801F4E58[i * 2 + 1]) {
                    r = i;
                    break;
                }
            }
            D_801F4ECC = 7 - r;
            D_8006EBBE = D_801F4EA8[D_8006EBBE * 8 + D_801F4ECC];
        } else {
            D_8006EBBE -= 0x200;
        }
    } else {
        if (D_8006EBBE < 0x200) {
            D_8006EBBE = D_801F4EA8[D_8006EBBE * 8 + D_801F4ECC];
        } else {
            D_8006EBBE -= 0x200;
        }
    }
    all = D_801F4EAC;
    D_801F4EAC = all + D_8006EBBE;
    memmove(&D_800DA6F8, D_801F4EAC, sizeof(Formation));
    for (i = 0; i < 3; i++) {
        D_800DA78C[i] = 0xFF;
        D_800DAAEE[i] = 0;
    }
    n = 0;
    for (i = 0; i < 3; i++) {
        if (D_801F4EAC->counts[i] != 0 && D_801F4EAC->monsters[i] != 0xFF) {
            x = D_800DAE58.monsters[i];
            if (x == 0xFF) {
                D_800DA78C[n] = D_801F4EAC->monsters[i];
                D_800DAAEE[n] = D_801F4EAC->counts[i];
                n++;
            } else if (x != 0xFE) {
                D_800DA78C[n] = x;
                D_800DAAEE[n] = D_800DAE58.counts[i];
                n++;
            }
        }
    }
    D_8006EAC0 = D_801F4EAC->b1A;
    D_800DA616 = D_801F4EAC->b1B * 8;
    D_800DA600 = D_801F4EAC->b10 * 8;
    D_8006EB5D = D_801F4EAC->flags & 1;
    if (D_8006EBBE == 0x1D8) {
        D_8006EB5D |= 2;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            D_800DA970[i * 4 + j] = 1 << D_801F4EB0[D_80072404 * 3 + i];
        }
    }
    func_8003D504(D_801F4EB0);
    func_8003D504(all);
    func_8003D504(D_801F4EA8);
    if (D_8006EBBE == ENCOUNTER_SERGE) {   /* the first one fights alone */
        D_800DA612[2] = 0xFF;
        D_800DA612[1] = 0xFF;
    }
}

/* Clear the fighters. */
void enctClearFighters(void) {
    s32 i;
    Battle *p = &D_800DAF20;

    bzero(p, sizeof(Battle));
    p->fighter = 0xFF;
    p->b144 = 1;
    D_800DAEF0 = 0;
    for (i = 0; i < 5; i++) {
        D_800DA728[i].b11 = 0;
        D_800DA728[i].b13 = 0;
    }
    for (i = 0; i < 9; i++) {
        bzero(&D_800DB078[i], sizeof(Fighter));
        D_800DB078[i].s.b4C = 0xFF;
        D_800DA718[i] = 0xFF;
    }
    D_800DA718[9] = 0xFF;
    D_800DDD31 = 1;
    D_800DDBC6 = 1;
    D_8006EBB6 = rand() % 256;
    D_800DDCCC = 0;
}

/* Set the variables of the battle when everything is loaded. */
void enctSetVariables(void) {
    s32 i, j, k, n;
    u8 *p, *q;
    s32 a;
    u8 unused[8];   /* FAKE: for the size of the stack */

    D_800DA980.slot = 0xFF;
    D_800DABD8[7] = 1;
    D_800DABD8[6] = 1;
    D_800DAF20.b13B = 1;
    D_800DA980.done = 1;
    D_800DAF20.bE6 = 5;
    D_800DDBCE = 0;
    D_800DAF20.bEA = 0;
    D_800DAF20.bE9 = 0;
    D_8006EBBC = 0;
    D_800DA980.b2C = 0;
    D_800DA980.b2B = 0;
    D_800DA980.kept = 0;
    D_800DA980.running = 0;
    D_800DAF20.bE8 = 0;
    D_800DAF20.bE7 = 0;
    D_800DAF20.ncommands = -1;
    D_800DAF20.b11A = 0xFF;
    D_800DAF20.idle = 0xFF;
    turnBegin(0);
    countFieldColor(0x40);
    bzero(&D_800DA9B8, sizeof(FieldState));
    if (D_801F4EB4) {
        D_800DA9B8.b83 = 1;
        for (i = 0; i < 6; i++) {
            D_800DA9B8.b84[i] = 0;
        }
    }
    for (j = 0; j < 3 * 12; j++) {
        D_800DDB38[0][j] = 0;
    }
    D_800DAF20.b155 = 0xFF;
    for (i = 0; i < 3; i++) {
        D_800DAF20.h14C[i] = 0;
        D_800DAF20.b152[i] = 0xFF;
        memmove(D_800DA790[i], D_800DB078[i].grid, 8 * 10 * sizeof(u16));
        D_8006EBB0[i] = D_800DB078[i].c.portrait;
        if (D_800DA612[i] == 13) {
            /* Razzly: the names of the three combined elements begin with the first three letters of
             * its own name, so that they change with it; then comes an ending */
            D_800DDB38[0][0] = 0x81;
            D_800DDB38[0][12] = 0x81;
            D_800DDB38[0][24] = 0x81;
            for (n = 0, j = 0, k = 1; n < 3;) {
                D_800DDB38[0][k] = D_8006EBC8.names[D_800DA612[i]].b[j];
                D_800DDB38[0][k + 12] = D_8006EBC8.names[D_800DA612[i]].b[j];
                D_800DDB38[0][k + 24] = D_8006EBC8.names[D_800DA612[i]].b[j];
                j++;
                k++, n++;
                if (D_8006EBC8.names[D_800DA612[i]].b[j] < 0x20) {
                    break;
                }
            }
            for (k = 0; D_800DDB38[0][k]; k++) {
            }
            for (n = 0; n < 3; n++) {
                q = (u8 *)&D_8005783C + D_8005783C.offsets[4];
                p = q + *(u16 *)(q + n * 2 + 0x18E);
                for (j = 0; j < 7; j++, p++) {
                    D_800DDB38[0][k + n * 12 + j] = *p;
                }
            }
        }
    }
    D_800DA616 = ~D_800DA616;
    if (D_8006EBBE == ENCOUNTER_LYNX) {   /* keep the party for ENCOUNTER_SERGE */
        for (i = 0; i < 3; i++) {
            D_80072406[i] = D_800DA612[i];
            D_800723A0[i] = D_800DB078[i].c.h20;
        }
        for (i = 0; i < 2; i++) {
            for (j = i + 1; j < 3; j++) {
                if (D_80072406[j] < D_80072406[i]) {
                    a = D_80072406[i];
                    D_80072406[i] = D_80072406[j];
                    D_80072406[j] = a;
                    a = D_800723A0[i];
                    D_800723A0[i] = D_800723A0[j];
                    D_800723A0[j] = a;
                }
            }
        }
    }
    ((void (*)(s32))func_800C80E8)(0);
    D_800DA6EC = 0;
    D_800DAE55 = 0;
    D_800DAE54 = 0;
    D_800DA6EE = 0;
    D_800DDF48 = 0;
    D_800DDFD1 = 0;
    if (D_8006B457) {
        D_800DDEEE = 1;
    } else {
        D_800DDEEE = 0;
    }
    D_8006EBB4 = 0;
    for (i = 0; i < 6; i++) {
        D_800723F8[i] = 0;
    }
    D_800DAC48 = 0;
    D_800723A4 = &D_800DB078[0];
    D_800723A8 = &D_800DB078[1];
    D_800723AC = &D_800DB078[2];
    D_800723B0 = &D_800DB078[3];
    D_800723B8 = &D_800DB078[4];
    D_800723C0 = &D_800DB078[5];
    D_800723C8 = &D_800DB078[6];
    D_800723D0 = &D_800DB078[7];
    D_800723D8 = &D_800DB078[8];
    D_800723E4 = &D_800DB078[9];
}

/* Free the tables that only this program needs. */
void enctFreeTables(void) {
    if (D_8006EB5D & 1) {
        func_8003D504(D_801F4EA0);
    }
    func_8003D504(D_801F4EA4);
}

/* First step: the screen, who is in the party, the camera. */
void enctBegin(void) {
    u8 absent = 1;
    s32 i;

    D_800DA611 = 0;
    enctScreenInit();
    bzero(&D_800DAE58, sizeof(BattleTest));
    D_800DAE58.party[0] = D_800DAE58.party[1] = D_800DAE58.party[2] = D_800DAE58.monsters[0] = D_800DAE58.monsters[1] = D_800DAE58.monsters[2] = D_800DAE58.b8E[0] = D_800DAE58.b8E[1] = D_800DAE58.b8E[2] = 0xFF;
    if (D_8006EBC0 == 0) {
        if (D_8006B3F4 != 0) {
            func_80342A20();
        }
    } else {
        func_800306AC(960, 502);
        func_8003073C(8, 16, 320, 200, 0, 512);
        func_800307CC(1);
    }
    D_8006EB5D = 0;
    D_8006EBC1 = 0;
    D_801F4EB4 = 0;
    D_800DAF20.fighter = 0xFF;
    for (i = 0; i < 3; i++) {
        if (D_8006EBC8.b2DE4[i] > 0x40) {
            D_800DA612[i] = 0xFF;
        } else {
            D_800DA612[i] = D_8006EBC8.b2DE4[i];
        }
    }
    /* somebody fights in place of Serge */
    if (D_8006EBBE != 0x200 + ENCOUNTER_SERGE && D_8006EBC8.b2DE4[3] != 0xFF) {
        for (i = 0; i < 3; i++) {
            if (D_8006EBC8.b2DE4[3] == D_800DA612[i]) {
                absent = 0;
                break;
            }
        }
        if (absent) {
            for (i = 0; i < 3; i++) {
                if (D_800DA612[i] == 0) {
                    D_800DA612[i] = D_8006EBC8.b2DE4[3];
                }
            }
        }
    }
    if (D_8006B3F4 != 0) {
        func_803414B0();
    }
    enctDisplayMemory();
    enctClearFighters();
    RotMatrix(&D_8006EB60.rot, &D_8006EB60.m);
    func_80026404(&D_8006EB60.m, &D_8006EB60.pos);
    func_80032FAC(&D_8006EB60.m);
    SetRotMatrix(D_8007ED6C);
    SetTransMatrix(D_8007ED6C);
}

/* Second step: load everything while the ground is already drawn. */
void enctLoadAll(void) {
    enctLoadGround();
    enctLoadTables();
    enctFrame();
    enctChooseEncounter();
    battleCharsInit();
    enctFrame();
    enctLoadMonsters();
    if (!(D_8006EB5D & 1)) {
        func_8003D504(D_801F4EA0);
    }
    enctLoadScripts();
    enctFrame();
    enctSetWindows();
    enctFrame();
    enctLoadParty();
    enctFrame();
    enctSetVariables();
    enctFreeTables();
}

const char D_801F304C[40] = "c:\\work\\cdrom\\battle\\effects\\enct.prd\0e\3";

/* Play the effect with which a battle starts. With D_8006B3F4 it comes from the PC of a developer. */
s32 enctOpening(void) {
    D_8006B3E0 = 1;
    if (D_8006B3F4 == 0) {
        void **d = (void **)&D_800D8694;
        void *p = D_801F3074;

        *d = p;
        func_80041AEC(p);
        func_80042004(p);
        func_80042214(p);
    } else {
        void *q;
        s32 fd, n;

        fd = PCopen((char *)D_801F304C, 0, 0);
        n = PClseek(fd, 0, 2);
        q = func_80029B50(n);
        PClseek(fd, 0, 0);
        PCread(fd, q, n);
        func_80028614(fd);
        D_800D8694 = q;
        func_80041AEC(q);
        func_80042004(q);
        func_80042214(q);
    }
    D_8006B3E0 = 0;
    func_80033074(0x200);
    func_8002A228(NAME_MAIN);
}

/* Copy the picture on the screen to (448, 256) for that effect, with the mask bit set, and clear
 * both frame buffers to white. */
void enctCopyScreen(void) {
    DR_STP on;
    DR_MOVE move;
    RECT r;
    DISPENV env;
    DR_STP off;
    RECT all;

    D_8006B440 = 0;
    setlen(&on, 2);
    on.code[0] = 0xE6000001;
    on.code[1] = 0;
    DrawPrim(&on);
    DrawSync(0);
    GetDispEnv(&env);
    r = env.disp;
    SetDrawMove(&move, &r, 448, 256);
    DrawPrim(&move);
    DrawSync(0);
    setlen(&off, 2);
    off.code[0] = 0xE6000000;
    off.code[1] = 0;
    DrawPrim(&off);
    DrawSync(0);
    VSync(0);
    all.x = 0;
    all.y = 0;
    all.w = 640;
    all.h = 224;
    ClearImage(&all, 255, 255, 255);
    DrawSync(0);
}
