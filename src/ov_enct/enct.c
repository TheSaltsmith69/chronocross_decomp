#include "battle.h"

/* Start of a battle: choose the encounter, load the fighters, their files and the scripts of the
 * monsters, and set everything the battle program (src/ov_battle) works with. */

/* Data of a monster, file 0x88: the start of a Character. */
typedef struct {
    u8 pad0[0x20];
    u16 weapon;
    u8 pad22[0xB];
    u8 portrait;      /* 0x2D, which model */
    u8 turnTime;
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
    s32 count;
    ScriptFile *scripts;
    TextEntry *texts;
} EncounterFile;

/* The start of a TIM file. */
typedef struct {
    u8 pad0[0x1C];
    u8 color4Low, color4High;    /* 0x1C */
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
extern u8 gSmallFontData[];              /* small font */
extern TextArchive gTextArchive;
extern u8 gActorsFromTop;
extern u8 gOtShift;
extern u8 gBossFight;
extern u8 gTimeShifterAllowed;
extern BattleCamera gEnctCamera;
extern void *gPartyModel0, *gPartyModel1, *gPartyModel2; /* models of the party, ... */
extern void *gMonsterModelMemory;             /* ... of the monsters */
extern s16 gRandomPlace;
extern u8 gFieldBattle;                /* a battle of the field, not of a test */
extern u8 gLynxWeapons[];              /* the party of ENCOUNTER_LYNX: weapons, ... */
extern u8 gLynxCharacters[];              /* ... characters */
extern Fighter *gFighterAt0, *gFighterAt1, *gFighterAt2; /* the fighters again, ... */
extern Fighter *gFighterAt3, *gFighterAt4, *gFighterAt5;
extern Fighter *gFighterAt6, *gFighterAt7, *gFighterAt8, *gFighterAt9;
extern Actor *gMonsterActor0, *gMonsterActor1, *gMonsterActor2;  /* ... and the monsters' actors */
extern Actor *gMonsterActor3, *gMonsterActor4, *gMonsterActor5;
extern u8 gBattleGround;                /* the battle ground */
extern MATRIX *gParentMatrix;
s32 PCclose(s32 fd);
void *toolsAlloc(s32 size);
void dbgFontLoad(s32 x, s32 y);
void dbgTextWindow(s32, s32, s32, s32, s32, s32);
void dbgSetNarrow(s32);
void modelFileVertsSize(void *file, s32 *size);
void actorCountFaces(Actor *, s32 *faces); /* adds up how much there is to draw */
void initActors(void);

/* battle program */
extern u16 gFormationBits5E;
extern void *gLastWeapon;             /* the weapon that was loaded last */
extern u8 gMonsterKinds[3];             /* kinds of monsters, 0xFF: none, ... */
extern u8 gMonsterKindCounts[3];             /* ... and how many of each */
extern u8 gTextureColumn;                /* next free place for textures: column, ... */
extern u16 gTextureLine;               /* ... line */
extern RECT gWindowTextures[6];
extern u8 *gMonsterMemory[];             /* memory for the models of the monsters, one after the other */
extern s32 gMonsterMemorySize;               /* how much is needed */
extern RECT gMonsterTextures[];            /* textures, two for each kind: place, palette */
extern RECT gTextTextures[2];
extern u8 gUnusedDBC6;
extern u8 gEquipmentBit2;                /* somebody has equipment with bit 2 */
extern EncounterFile *gEncounterFile;
extern u8 gUnusedDF4A, gUnusedDF4B, gUnusedDF4D;

/* this program */
extern u8 gEnctEffect[];              /* the effect program for starting a battle */
extern u8 gEnctPalette[];              /* palette */
extern u8 gEnctFontNames[];              /* names of the fonts, four letters each */
extern u16 gFormationChances[];             /* chances of the 8 formations: from, to */
extern u8 gSameLookNumber;                /* number among fighters that look the same */
extern u16 gEnctPipTechs[];             /* techs, 3 for each form of Pip */
extern MonsterData *gMonsterTable;
extern Equipment *gEquipmentTable;
extern u16 *gFormationGroups;              /* FILE_GROUPS */
extern Formation *gFormationNow;
extern u8 *gFieldTable;               /* FILE_FIELDS */
extern u8 gHasElement7E;                /* somebody has element 0x7E */
extern u8 gModelHasEyes;                /* the model has eyes that move */
extern s32 gWeaponSizes[];             /* memory for the weapon of each kind of monster */
extern u8 gFormationNumber;                /* which of the 8 formations */
extern MonsterData *gMonsterNow;

/* Outside a console's memory, as gDevMemCallers: who asks for memory, for a development machine. */
extern char gMemNameFonts[], gMemNameGround[], gMemNameMonster[], gMemNameTables[], gMemNameMonsters[], gMemNameScripts1[];
extern char gMemNameScripts2[], gMemNameScripts3[], gMemNameDisplay[], gMemNameParty[], gMemNameTables2[], gMemNameTables3[];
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
        SetRotMatrix(gCameraMatrix);
        SetTransMatrix(gCameraMatrix);
        frameEnd();
    }
}

/* Go on drawing until the files are loaded. */
void enctDrawWhileLoading(void) {
    while (filesLoading()) {
        frameBegin();
        SetRotMatrix(gCameraMatrix);
        SetTransMatrix(gCameraMatrix);
        frameEnd();
    }
}

/* One frame. */
void enctFrame(void) {
    frameBegin();
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
    frameEnd();
}

/* Start a frame: what takes long is done between this ... */
void enctFrameBegin(void) {
    frameBegin();
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
}

/* ... and this, the end of the frame. */
void enctFrameEnd(void) {
    frameEnd();
}

/* Settings of a frame buffer: it is cleared to black, 216 lines are shown. */
void enctSetBuffer(DrawBuffer *buffer) {
    buffer->draw.isbg = 1;
    buffer->draw.dtd = 1;
    buffer->disp.screen.y = 10;
    buffer->disp.screen.w = 256;
    buffer->draw.r0 = 0;
    buffer->draw.g0 = 0;
    buffer->draw.b0 = 0;
    buffer->disp.screen.x = 0;
    buffer->disp.screen.h = 216;
}

/* Set up the screen and the camera. */
void enctScreenInit(void) {
    gGteShift = 5;
    InitGeom();
    SetGeomOffset(160, 112);
    SetGeomScreen(0x200);
    SetDefDispEnv(&gDrawBuffers[0].disp, 320, 0, 320, 224);
    SetDefDispEnv(&gDrawBuffers[1].disp, 0, 0, 320, 224);
    SetDefDrawEnv(&gDrawBuffers[0].draw, 0, 0, 320, 224);
    SetDefDrawEnv(&gDrawBuffers[1].draw, 320, 0, 320, 224);
    enctSetBuffer(&gDrawBuffers[0]);
    enctSetBuffer(&gDrawBuffers[1]);
    gEnctCamera.rot.vz = 0;
    gEnctCamera.rot.vy = 0;
    gEnctCamera.rot.vx = 0;
    gEnctCamera.pos.vy = 600;
    gEnctCamera.pos.vx = 0;
    gEnctCamera.pos.vz = 0x1400;
    fileSetDirectory(6);
    initActors();
    gDepthShift = 2;
    gOtShift = 2;
    gActorCamera = &gEnctCamera.m;
    gParentMatrix = 0;
    gGteShift = 5;
    frameBegin();
    frameEnd();
    frameBegin();
    frameEnd();
    SetDispMask(1);
    gBattleButtons[0] = 0;
    gButtonsWork = 1;
}

/* The font whose name is at this place of the list; the result is the caller's gBattleFont. */
void enctFindFont(u8 ofs) {
    Resource *res;

    res = resourceFind(3, gEnctFontNames[ofs] + (gEnctFontNames[ofs + 1] << 8)
                                + (gEnctFontNames[ofs + 2] << 16) + (gEnctFontNames[ofs + 3] << 24));
    gBattleFont = res;
    resourceData(res);
}
#define findFont(ofs) ((s32(*)(s32))enctFindFont)(ofs)    /* it returns what resourceData has left in $v0 */

/* Load the fonts and find each of them. */
void enctLoadFonts(void) {
    s32 i;

    fileSetDirectory(6);
    memNameNext(gMemNameFonts);
    gFontFile = memAlloc(fileSize(15), 0, 3);
    fileLoad(15, gFontFile, 0);
    enctDrawWhileLoading();
    toolsFileLoaded(gFontFile, 6, 15);
    fileOpen(gFontFile);
    fileUseAll(gFontFile);
    fileDropAfterDraw(gFontFile);
    fileMakeAll(gFontFile);
    gDisplayFonts[0] = 0;
    gDisplayFonts[1] = findFont(6 * 4);
    gDisplayFonts[2] = findFont(7 * 4);
    gDisplayFonts[3] = findFont(8 * 4);
    gDisplayFonts[4] = findFont(9 * 4);
    gDisplayFonts[5] = findFont(10 * 4);
    gDisplayFonts[6] = findFont(11 * 4);
    gDisplayFonts[7] = findFont(12 * 4);
    gDisplayFonts[8] = findFont(34 * 4);
    gDisplayFonts[9] = findFont(35 * 4);
    gDisplayFonts[10] = findFont(36 * 4);
    gDisplayFonts[11] = findFont(37 * 4);
    gDisplayFonts[12] = findFont(38 * 4);
    gDisplayFonts[13] = findFont(39 * 4);
    gDisplayFonts[14] = findFont(40 * 4);
    gDisplayFonts[16] = findFont(1 * 4);
    gDisplayFonts[17] = findFont(3 * 4);
    gDisplayFonts[18] = findFont(42 * 4);
    for (i = 0; i < 47; i++) {
        gBattleFont = gBattleFonts[i] = resourceFind(3, gEnctFontNames[i * 4] + (gEnctFontNames[i * 4 + 1] << 8) + (gEnctFontNames[i * 4 + 2] << 16) + (gEnctFontNames[i * 4 + 3] << 24));
    }
    gFontsLoaded = 1;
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
    StoreImage(&r, gBlinkClut[0]);
    DrawSync(0);
    r.x = 288;
    r.y = 243;
    r.w = 16;
    r.h = 1;
    StoreImage(&r, gBlinkClut[1]);
    DrawSync(0);
    fileSetDirectory(6);
    memNameNext(gMemNameGround);
    gGroundFile = memAlloc(fileSize(gBattleGround + 18), 0, 3);
    fileLoad(gBattleGround + 18, gGroundFile, 0);
    enctDrawWhileLoading();
    toolsFileLoaded(gGroundFile, 6, gBattleGround + 18);
    fileOpen(gGroundFile);
    fileUseAll(gGroundFile);
    fileDropAfterDraw(gGroundFile);
    fileMakeAll(gGroundFile);
    boss = 0;
    gPauseAllowed = 1;
    if (gFieldBattle != 0) {
        boss = gEncounter >= 0x200;
    } else if (gEncounter >= 0x200) {
        boss = 1;
    }
    if (boss != 0) {
        if (resourceFind(0x10, NAME_BOSS) != 0) {
            timelineStartByName(NAME_BOSS);
        } else {
            boss = 0;
        }
    }
    if (boss == 0) {
        name = NAME_BTI0;
        for (i = 0, n = 0; i != 8; i++) {
            if (resourceFind(0x10, name) != 0) {
                names[n] = name;
                n++;
            }
            name += 0x1000000;   /* the next digit */
        }
        if (gBattleTestQuiet == 0) {
            timelineStartByName(names[rand() % n]);
        }
    }
    if (gFieldBattle != 0 && gBattleTestQuiet == 0) {
        timelineStartByName(NAME_FADE);
    }
    if (resourceFind(0x10, NAME_LOOP) != 0 && gBattleTestQuiet == 0) {
        timelineStartByName(NAME_LOOP);
    }
}

/* A third. */
static __inline__ s32 third(s32 number) {
    return number / 3;
}

/* What the equipment of a fighter comes to: 0 weapon, 1 armor, 2 to 4 accessories. */
void enctEquipmentAdd(u8 n) {
    s16 attack = 0;
    s16 b5sum = 0;
    s16 hit = 0;
    s16 defense = 0;
    s16 magicDefense = 0;
    s16 evade = 0;
    s32 immune0 = 0;
    s32 immune1 = 0;
    Fighter *fighter = &gFighters[n];
    Character *character = &fighter->c;
    FighterStats *stats = &gFighters[n].stats;
    s32 i = 0;
    s32 aimPart;
    s16 v;

    for (; i < 3; i++) {
        gEquipmentBit2 |= fighter->items[i + 2].bonuses & 2;
        if (fighter->items[i + 2].bonuses & 0x20) {
            attack += fighter->items[i + 2].power;
            b5sum += fighter->items[i + 2].magic;
            hit += fighter->items[i + 2].aim;
        }
        if (fighter->items[i + 2].bonuses & 0x40) {
            defense += fighter->items[i + 2].power;
            magicDefense += fighter->items[i + 2].magic;
            evade += fighter->items[i + 2].aim;
            immune0 |= fighter->items[i + 2].immune0;
            immune1 |= fighter->items[i + 2].immune1;
        }
        stats->hitsHarder |= fighter->items[i + 2].bonuses & 4;
        stats->takesLess |= fighter->items[i + 2].bonuses & 8;
        if (fighter->items[i + 2].bonuses & 0x80) {
            if (fighter->items[i + 2].power >= 0x50) {
                gFighterBonuses[n].statusTime -= fighter->items[i + 2].power & 0x7F;
            } else {
                gFighterBonuses[n].statusTime += fighter->items[i + 2].power;
            }
            gFighterBonuses[n].staminaRecovery += fighter->items[i + 2].magic;
        }
        gFighterBonuses[n].flags |= fighter->items[i + 2].bonuses & 0xD;
        if (fighter->items[i + 2].bonuses & 1) {   /* more HP, percent */
            s16 old = character->hp;

            character->hp = old * (fighter->items[i + 2].power + 100) / 100;
            if (old == character->hp) {
                character->hp++;
            }
            if (character->hp >= 1000) {
                character->hp = 999;
            }
        }
    }
    stats->attack = fighter->items[0].power + attack;
    stats->defense = fighter->items[1].power + defense;
    v = fighter->items[0].aim + hit;
    if (v >= 100) {
        v = 99;
    }
    aimPart = v * 200 / 300;
    stats->hits[0] = third(character->accuracy) + aimPart;
    stats->hits[1] = third(character->accuracy2) + aimPart;
    stats->hits[2] = third(character->accuracy3) + aimPart;
    stats->evade = evade + (character->agility + fighter->items[1].aim);
    stats->magic = fighter->items[0].magic + b5sum + 1;
    stats->magicDefense = fighter->items[1].magic + magicDefense + 1;
    stats->immune0 = character->immune0 | fighter->items[1].immune0 | immune0;
    stats->immune1 = character->immune1 | fighter->items[1].immune1 | immune1;
    character->itemStatus |= fighter->items[0].status | fighter->items[1].status | fighter->items[2].status | fighter->items[3].status | fighter->items[4].status;
    character->itemStatus2 |= fighter->items[0].status2 | fighter->items[1].status2 | fighter->items[2].status2 | fighter->items[3].status2 | fighter->items[4].status2;
    stats->resists = fighter->items[1].immune1 | immune1;
    stats->weaponKind = fighter->items[0].weaponKind & 0x1F;
    stats->percent[0] = stats->percent[1] = stats->percent[2] = stats->percent[3] = stats->percent[4] = stats->percent[5] = 100;
}

/* BattleChar.flags when a fighter comes in. */
typedef struct {
    u8 pad0[0x14];
    u32 dead : 1, f1 : 1, f2 : 2, number : 3, rest : 25;
} NewCharBits;

/* Enter a fighter into the list that the effects use. */
void enctFighterEnter(u8 n) {
    Fighter *fighter = &gFighters[n];
    FighterState *state = &gFighters[n].s;
    u8 t;

    (&gBattleChars[n])->actor = state->actor;
    (&gBattleChars[n])->pos.vx = state->actor->pos.vx >> 12;
    (&gBattleChars[n])->pos.vy = state->actor->pos.vy >> 12;
    (&gBattleChars[n])->pos.vz = state->actor->pos.vz >> 12;
    (&gBattleChars[n])->model = fighter->c.portrait;
    (&gBattleChars[n])->element = fighter->c.element;
    (&gBattleChars[n])->sex = fighter->c.sex;
    (&gBattleChars[n])->weapon = fighter->c.weapon;
    ((NewCharBits *)&gBattleChars[n])->number = gSameLookNumber;
    ((NewCharBits *)&gBattleChars[n])->f1 = 1;
    gFighterList[gFighterCount] = n;
    gFighterCount++;
    t = fighter->items[0].kind;
    fighter->lastTarget2 = 3;
    fighter->lastTarget = 3;
    fighter->menuLine = 0;
    (&gBattleChars[n])->variant = t;
}

/* Copy the data of a fighter's five pieces of equipment. */
void enctEquipmentLookUp(u8 n) {
    u8 which[5];
    Equipment *all;
    Equipment *to;
    s32 i;
    Fighter *fighter;
    u8 *w;

    i = 0;
    enctFrameBegin();
    all = gEquipmentTable;
    fighter = &gFighters[n];
    which[0] = fighter->c.weapon;
    which[1] = fighter->c.armor;
    which[2] = fighter->c.accessories[0];
    w = which;   /* FAKE: it has to be here */
    which[3] = fighter->c.accessories[1];
    which[4] = fighter->c.accessories[2];
    for (to = &gFighters[n].items[i]; i < 5; i++) {
        memmove(to++, &all[w[i]], sizeof(Equipment));
    }
    enctEquipmentAdd(n);
    enctFrameEnd();
}

/* Load a member of the party: texture, model, weapon. "who" is not used. */
void enctLoadMember(u8 n, u8 who) {
    MATRIX pointMatrix;
    FighterState *state;
    Fighter *fighter;
    void *image;
    void *weapon;
    void *part;
    s32 size;
    s32 i;
    s32 id;
    Model *held;
    u8 cnt;
    u8 kind;
    s32 *entry;
    s32 len;
    u8 battleParty;
    u32 w;
    Formation *form;
    void *dst;
    void *v;

    gModelHasEyes = 0;
    gSameLookNumber = 0;
    state = &gFighters[n].s;
    fighter = &gFighters[n];
    cnt = 0;
    form = &gFormation;
    fileSetDirectory(14);
    if (gPartyKind & 1) {
        enctSetMonster(n, gMonsterParty[n]);
    } else {
        enctSetCharacter(n, gBattleParty[n]);
    }
    id = fighter->c.portrait * 3;
    image = memAlloc(fileSize(id + 2), 1, 3);
    gFileLoads[0].file = id + 2;
    gFileLoads[0].dst = image;
    size = fileSize(id + 3);
    gFileLoads[1].file = id + 3;
    gFileLoads[1].dst = state->model;
    i = 2;
    if (fighter->c.weapon != 0) {
        weapon = memAlloc(fileSize(id + 4), 1, 3);
        i = 3;
        gFileLoads[2].file = id + 4;
        gFileLoads[2].dst = weapon;
    }
    gFileLoads[i].file = 0;
    gFileLoads[i].dst = 0;
    fileListLoad(gFileLoads, 0x80);
    enctDrawWhileLoading();
    if (gPartyKind & 1) {
        imagesLoad(image, 1, n * 64 + 640, 0, 1, 0, n * 2 + 240);
        v = image;
    } else {   /* two textures: the face for the panels, the body */
        archiveToPointers(image);
        part = ((void **)image)[2];
        imagesLoad(part, 1, 960, n * 32 + 256, 1, 0, n * 2 + 240);
        part = ((void **)image)[1];
        imagesLoad(part, 1, n * 64 + 640, 0, 1, 0, n * 2 + 240);
        v = part;
    }
    if (((ModelImage *)v)->color4Low != 0 || ((ModelImage *)v)->color4High != 0) {
        gModelHasEyes = 1;
    }
    enctEquipmentLookUp(n);
    if (fighter->c.weapon != 0) {   /* the file has a texture and a model for each kind of weapon */
        archiveToPointers(weapon);
        kind = gFighters[n].items[0].kind * 2 | 1;
        entry = (s32 *)(kind * 4 + (s32)weapon);
        part = (void *)entry[0];
        timLoadAt(part, n * 16 + 384, 511, 384, n * 85 + 256);
        part = (void *)entry[1];
        len = entry[2] - (s32)part;
        len += 3;
        len &= ~3;
        v = state->model;
        do {   /* FAKE: the loop */
            dst = (u8 *)v + size;
        } while (0);
        state->weapon = dst;
        state->weaponSize = len;
        memmove(dst, (void *)entry[1], len);
        size += len;
        enctFrame();
        memFree(weapon);
    }
    enctFrameBegin();
    v = state->model;
    dst = (u8 *)v + 0x12000;
    state->actorMemEnd = dst;
    dst = (u8 *)v + size;
    state->actor = dst;
    switch (n) {
    case 0:
        gPartyActor0 = state->actor;
        break;
    case 1:
        gPartyActor1 = state->actor;
        break;
    case 2:
        gPartyActor2 = state->actor;
        break;
    }
    actorFileToPointers(state->model);
    held = actorCreateAt(state->model, state->actor, state->actorMemEnd);
    actorSetTexture(state->actor, 1, 0, n * 64 + 640, 0);
    actorSaveOpenEyes(state->actor);
    actorSetClut(state->actor, 0, n * 2 + 240);
    actorMoveUvDown(state->actor);
    enctFrameEnd();
    enctFrameBegin();
    if (fighter->c.weapon != 0) {
        if (gFighters[n].items[0].kind == 5) {
            state->actor->flags |= 0x1000;
        }
        actorSetWeapon(state->actor, state->weapon, 0);
        actorSetWeapon(state->actor, state->weapon, 1);
        actorMakeWeaponsAt(state->actor, held, state->actorMemEnd);
        modelSetClut(held, n * 16 + 384, 511);
        held->uvAdd = n * 85 * 256;
        modelApplyUvAdd(held);
        battleParty = gBattleParty[n];
        /* its name: the number of the character, two digits (FAKE: w) */
        resourceWrapIn(gFighterFiles[n], 0xE, (battleParty / 10 & 0xFF) + (w = (((battleParty % 10 & 0xFF) + '0') << 8) + '0'), held);
        state->weaponDrawn = 1;
    }
    state->actor->rot.vx = 0;
    state->actor->rot.vy = form->angle[n] << 9;
    state->actor->rot.vz = 0;
    state->x = state->actor->pos.vx = gGroundPlacesX[form->place[n] & 0xF];
    state->y = state->actor->pos.vy = 0;
    state->z = state->actor->pos.vz = gGroundPlacesZ[form->place[n] >> 4];
    if (gPartyKind & 1) {
        state->actor->flags |= 1;
    } else {
        state->actor->flags |= 0x401;
    }
    state->angle = state->homeAngle = form->angle[n] * 8;
    state->stamina = 70;
    enctFrameEnd();
    enctFrameBegin();
    enctFighterEnter(n);
    if (gFighters[n].c.maxHp / 4 >= gFighters[n].c.hp) {
        gBattleChars[n].flags |= 0x80000000;   /* few HP */
    }
    charBits(n).modelEyes = gModelHasEyes;
    actorStartMotion(state->actor, 1, 0);
    actorUpdateMotion(state->actor);
    scriptStart(state->actor, 8, 0);
    actorBoneMatrices(state->actor);
    actorWorldMatrices(state->actor);
    actorGetBox(state->actor, &state->actor->min, &state->actor->max);
    actorUpdateMatrices(state->actor);
    actorAttachPoint(state->actor, 11, &gFighters[n].s.middle, &pointMatrix);
    if (!(gPartyKind & 1)) {
        gBattleChars[n].flags |= 0x1000;
    } else if (fighter->c.maxHp >= 1000) {
        fighter->c.maxHp = fighter->c.hp = 999;
    }
    gStartFighters = gTakingPart |= fighterBit(n);
    memFree(image);
    if (fighter->c.portrait >= 0x2B && fighter->c.portrait < 0x31) {   /* Pip */
        pipSetTechColors(fighter->c.element);
    }
    gBattle.fighter = n;
    gBattle.cameraShot = 0;
    if (fighter->c.weapon == 0x26) {
        gBattleChars[n].flags |= 0x2000;
    }
    for (i = 0; i < 3; i++) {
        if (fighter->c.accessories[i] == 0xC1) {
            cnt++;
            gBattleChars[n].flags |= 0x4000;
        }
    }
    if (fighter->c.weapon == 0x3D) {
        for (i = 0; i < 3; i++) {
            if (fighter->c.accessories[i] == 0xC0) {
                cnt++;
            }
        }
        if (cnt == 2) {
            gBattleChars[n].flags |= 0x8000;
        }
    }
    for (i = 0; i < 3; i++) {   /* accessories that open rows of the grid */
        if (gFighters[n].items[i + 2].bonuses & 0x10) {
            state->gridRow += gFighters[n].items[i + 2].power;
        }
    }
    if (state->gridRow >= state->topRow) {
        state->gridRow = state->topRow;
    }
    enctFrameEnd();
}

/* Get memory for the models of the monsters: count what they and their weapons need. */
void enctMonsterMemory(void) {
    u8 files[8];
    void *weapons[4];
    u8 any = 0;
    s32 i, j, n, k;
    MonsterData *data;

    if (gEncounter != ENCOUNTER_SERGE) {
        gMonsterMemorySize = 0;
        fileSetDirectory(14);
        for (i = 0; i < 3; i++) {
            files[i] = 0;
            if (gMonsterKinds[i] != 0xFF) {
                data = gMonsterTable;
                data += gMonsterKinds[i];
                gMonsterMemorySize = (gMonsterMemorySize + fileSize(data->portrait * 3 + 3) + 3) & ~3;
                if (data->weapon != 0) {
                    if (data->weaponFile) {
                        files[i] = data->weaponFile;
                        gMonsterMemorySize += fileSize(data->weaponFile + FILE_WEAPON);
                        any = 1;
                        for (j = 0; j < gMonsterKindCounts[i]; j++) {
                            gMonsterMemorySize += 0xB8;
                        }
                    }
                }
            }
        }
        if (any) {
            for (i = 0, j = 0; i < 3; i++) {
                if (files[i]) {
                    weapons[j] = memAlloc(fileSize(files[i] + FILE_WEAPON), 1, 3);
                    gFileLoads[j].file = files[i] + FILE_WEAPON;
                    gFileLoads[j].dst = weapons[j];
                    j++;
                }
            }
            gFileLoads[j].file = 0;
            gFileLoads[j].dst = 0;
            fileListLoad(gFileLoads, 0x80);
            enctDrawWhileLoading();
            n = 0;
            for (i = 0; i < 3; i++) {
                if (files[i]) {
                    modelFileVertsSize(weapons[n], &gWeaponSizes[i]);
                    for (k = 0; k < gMonsterKindCounts[i]; k++) {
                        gMonsterMemorySize += gWeaponSizes[i];
                    }
                    memFree(weapons[n]);
                    n++;
                }
            }
        }
    } else {
        gMonsterMemorySize = 0x2D000;
    }
    memNameNext(gMemNameMonsters);
    gMonsterModelMemory = gMonsterMemory[0] = gMonsterMemory[1] = gMonsterMemory[2] = memAlloc(gMonsterMemorySize, 0, 3);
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
    MATRIX pointMatrix;
    s32 out;
    void *image;
    s32 size;
    u8 *base;
    void *weapon;
    void *file;
    u8 ret;
    u8 setStats;
    u8 wait;
    void *part;
    u8 *first;
    void *dst;
    s32 len;
    void *v;
    s32 i;
    s32 num;
    s32 *entry;
    u8 kind;
    u8 none;
    FighterState *state;
    Fighter *fighter;
    Formation *form;

    form = &gFormation;
    ret = 1;
    setStats = 1;
    wait = 1;
    first = gMonsterMemory[0];
    state = &gFighters[n].s;
    fighter = &gFighters[n];
    state->model = gMonsterMemory[slot];
    base = first + gMonsterMemorySize;
    enctSetMonster(n, id);
    if (gEncounter == ENCOUNTER_SERGE) {   /* the party of ENCOUNTER_LYNX: Serge, Kid and a third one */
        switch (n - 3) {
        case 0:
            none = 1;
            for (i = 0; i < 3; i++) {
                if (gLynxCharacters[i] == 0) {
                    id = gLynxCharacters[i];
                    fighter->c.portrait = gLynxCharacters[i];
                    fighter->c.weapon = gLynxWeapons[i];
                    none = 0;
                    break;
                }
            }
            if (none) {
                id = 0;
                fighter->c.portrait = 0;
                fighter->c.weapon = 0x22;
            }
            fighter->c.sex = gSave.chars[id].sex;
            break;
        case 1:
            none = 1;
            for (i = 0; i < 3; i++) {
                if (gLynxCharacters[i] == 1) {
                    id = gLynxCharacters[i];
                    fighter->c.portrait = gLynxCharacters[i];
                    fighter->c.weapon = gLynxWeapons[i];
                    none = 0;
                    break;
                }
            }
            if (none) {
                id = fighter->c.portrait = 1;
                fighter->c.weapon = 0x29;
            }
            fighter->c.sex = gSave.chars[id].sex;
            break;
        case 2:
            for (i = 0; i < 3; i++) {
                if (gLynxCharacters[i] == gSave.story[0xE4]) {
                    fighter->c.weapon = gLynxWeapons[i];
                    id = fighter->c.portrait = gLynxCharacters[i];
                    if (id == 43) {   /* Pip: the form it has now */
                        id = fighter->c.portrait = gSave.chars[43].portrait;
                        fighter->c.element = gSave.chars[43].element;
                        fighter->c.sex = gSave.chars[43].sex;
                    } else {
                        fighter->c.element = gSave.chars[id].element;
                        fighter->c.sex = gSave.chars[id].sex;
                    }
                    break;
                }
            }
            break;
        }
    } else {
        id = fighter->c.portrait;
    }
    if (load) {
        gModelHasEyes = 0;
        fileSetDirectory(14);
        num = id * 3;
        image = memAlloc(fileSize(num + 2), 1, 3);
        gFileLoads[0].file = num + 2;
        gFileLoads[0].dst = image;
        size = fileSize(num + 3);
        gFileLoads[1].file = num + 3;
        gFileLoads[1].dst = state->model;
        i = 2;
        if (fighter->c.weapon != 0 && fighter->c.hasWeapon != 0) {
            weapon = memAlloc(fileSize(num + 4), 1, 3);
            i = 3;
            gFileLoads[2].file = num + 4;
            gFileLoads[2].dst = weapon;
        }
        gFileLoads[i].file = 0;
        gFileLoads[i].dst = 0;
        fileListLoad(gFileLoads, 0x80);
        enctDrawWhileLoading();
        if (gTextureLine != 0 && (u16)enctTextureSize(image, 1) == 256) { /* a high one needs a column of its own */
            gTextureLine = 0;
            gTextureColumn++;
        }
        if (gEncounter == ENCOUNTER_SERGE) {
            archiveToPointers(image);
            part = ((void **)image)[1];
            imagesLoad(part, 1, gTextureColumn * 64 + 832, gTextureLine, 1, 0, slot * 2 + 246);
            gMonsterTextures[slot * 2].x = gTextureColumn * 64 + 832;
            gMonsterTextures[slot * 2].y = gTextureLine;
            gMonsterTextures[slot * 2 + 1].x = 0;
            gMonsterTextures[slot * 2 + 1].y = slot * 2 + 246;
            v = part;
            file = image;
            image = v;
        } else {
            imagesLoad(image, 1, gTextureColumn * 64 + 832, gTextureLine, 1, 0, slot * 2 + 246);
            gMonsterTextures[slot * 2].x = gTextureColumn * 64 + 832;
            gMonsterTextures[slot * 2].y = gTextureLine;
            gMonsterTextures[slot * 2 + 1].x = 0;
            gMonsterTextures[slot * 2 + 1].y = slot * 2 + 246;
            v = image;
        }
        if (((ModelImage *)v)->color4Low != 0 || ((ModelImage *)v)->color4High != 0) {
            gModelHasEyes = 1;
        }
        if (fighter->c.weapon != 0 && fighter->c.hasWeapon != 0) {
            enctEquipmentLookUp(n);
            enctFrame();
            wait = 0;
            setStats = 0;
            archiveToPointers(weapon);
            kind = gFighters[n].items[0].kind * 2 | 1;
            entry = (s32 *)(kind * 4 + (s32)weapon);
            part = (void *)entry[0];
            timLoadAt(part, 0, slot * 2 + 247, 416, slot * 85 + 256);
            part = (void *)entry[1];
            len = entry[2] - (s32)part;
            len += 3;
            len &= ~3;
            v = state->model;
            dst = (u8 *)v + size;
            size += len;
            state->weapon = dst;
            state->weaponSize = len;
            gLastWeapon = dst;
            memmove(state->weapon, (void *)entry[1], len);
            enctFrame();
            memFree(weapon);
        }
        actorFileToPointers(state->model);
        v = state->model;
        v = (u8 *)v + size;
        gMonsterMemory[slot + 1] = v;
        gTextureLine = (gTextureLine + (u16)enctTextureSize(image, 1)) & 0xFF;
        if (gTextureLine == 0) {
            gTextureColumn += enctTextureSize(image, 0);
        }
        if (wait) {
            enctFrame();
        }
        if (gEncounter == ENCOUNTER_SERGE) {
            memFree(file);
        } else {
            memFree(image);
        }
        gSameLookNumber = 0;
    }
    memNameNext(gMemNameMonster);
    state->actor = actorCreate(state->model, 0);
    switch (n) {
    case 3:
        gMonsterActor0 = state->actor;
        break;
    case 4:
        gMonsterActor1 = state->actor;
        break;
    case 5:
        gMonsterActor2 = state->actor;
        break;
    case 6:
        gMonsterActor3 = state->actor;
        break;
    case 7:
        gMonsterActor4 = state->actor;
        break;
    case 8:
        gMonsterActor5 = state->actor;
        break;
    }
    actorCountFaces(state->actor, &out);
    *total += out;
    if (*total > 3000) {
        actorFree(state->actor);
        ret = 0;
    }
    if (ret) {
        if (setStats) {
            enctEquipmentLookUp(n);
        }
        enctFrameBegin();
        actorSetTexture(state->actor, 1, 0, gMonsterTextures[slot * 2].x, gMonsterTextures[slot * 2].y);
        /* FAKE: gMonsterTextures[slot * 2 + 1] */
        actorSetClut(state->actor, ((RECT *)&((s16 *)gMonsterTextures)[slot * 8 | 4])->x, ((RECT *)&((s16 *)gMonsterTextures)[slot * 8 | 4])->y);
        if (load) {
            actorMoveUvDown(state->actor);
        }
        if (fighter->c.weapon != 0 && fighter->c.hasWeapon != 0) {
            actorSetWeapon(state->actor, gLastWeapon, 0);
            actorSetWeapon(state->actor, gLastWeapon, 1);
            actorMakeWeaponsAt(state->actor, (Model *)gMonsterMemory[slot + 1], base);
            if (load) {
                modelSetClut((Model *)gMonsterMemory[slot + 1], 0, slot * 2 + 247);
                ((Model *)gMonsterMemory[slot + 1])->uvAdd = slot * 85 * 256 + 128;
                modelApplyUvAdd((Model *)gMonsterMemory[slot + 1]);
            }
            if (gEncounter == ENCOUNTER_SERGE) {
                modelFileVertsSize(state->weapon, &gWeaponSizes[slot]);
            }
            gMonsterMemory[slot + 1] += 0xB8;
            gMonsterMemory[slot + 1] += gWeaponSizes[slot];
        }
        state->actor->rot.vx = 0;
        state->actor->rot.vy = form->angle[n] << 9;
        state->actor->rot.vz = 0;
        state->x = state->actor->pos.vx = gGroundPlacesX[form->place[n] & 0xF];
        state->y = state->actor->pos.vy = 0;
        state->z = state->actor->pos.vz = gGroundPlacesZ[form->place[n] >> 4];
        state->actor->flags |= 1;
        kind = id - 0x40;
        none = form->angle[n] * 8;   /* FAKE: another variable for it */
        state->who = kind;
        state->angle = state->homeAngle = none;
        state->noTarget = gCanBeChosen & fighterBit(n);
        state->hidden = gCanBeChosen & fighterBit(n);
        state->staysWhenDown = gFormationBits5E & fighterBit(n);
        if (!(fighter->c.sex & 0xC000)) {   /* male or female by chance */
            u32 r = (u16)randomRange(1, 2);

            fighter->c.sex = fighter->c.sex | r << 14;
        }
        enctFrameEnd();
        enctFrameBegin();
        enctFighterEnter(n);
        charBits(n).modelEyes = gModelHasEyes;
        actorStartMotion(state->actor, 1, 0);
        actorUpdateMotion(state->actor);
        if (state->hidden == 0) {
            scriptStart(state->actor, 8, 0);
        }
        actorBoneMatrices(state->actor);
        actorWorldMatrices(state->actor);
        actorGetBox(state->actor, &state->actor->min, &state->actor->max);
        actorUpdateMatrices(state->actor);
        actorAttachPoint(state->actor, 11, &gFighters[n].s.middle, &pointMatrix);
        gBattleChars[n].model |= 0x8000;
        gBattleChars[n].flags &= ~0x1000;
        gStartFighters = gTakingPart |= fighterBit(n);
        if (fighter->c.sex & 0x4000) {   /* males have 5 percent more HP, ... */
            fighter->c.hp = fighter->c.maxHp = fighter->c.maxHp * 105 / 100;
        }
        if (fighter->c.sex & 0x8000) {   /* ... females 5 less */
            if ((fighter->c.hp = fighter->c.maxHp = fighter->c.maxHp * 95 / 100) == 0) {
                fighter->c.hp = fighter->c.maxHp = 1;
            }
        }
        gSameLookNumber++;
        gBattle.scriptTurn = n;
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
    gTextureLine = 0;
    gTextureColumn = 0;
    cnt[0] = cnt[1] = cnt[2] = 0;
    gBattle.nextMonster = 3;
    for (; i < 3; i++) {
        cnt[i] = 0;
        if (gMonsterKinds[i] != 0xFF) {
            ids[n] = gMonsterKinds[i];
            load = 1;
            j = gMonsterKindCounts[i];
            while (--j != -1) {
                if ((u8)enctLoadMonster(gBattle.nextMonster, gMonsterKinds[i], i, load, &total) == 0) {
                    i = 3;
                    break;
                }
                gBattle.nextMonster++;
                cnt[i]++;
                load = 0;
                if (gBattle.nextMonster >= 9) {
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
    void *equipmentTable, *monsterTable, *formations, *formationGroups, *fieldTable, *battleTexts, *stealFile, *battleElements;

    fileSetDirectory(6);
    gTakingPart = 0;
    gFighterCount = 0;
    equipmentTable = memAlloc(fileSize(FILE_EQUIPMENT), 1, 3);
    gEquipmentTable = equipmentTable;
    gFileLoads[0].file = FILE_EQUIPMENT;
    gFileLoads[0].dst = equipmentTable;
    monsterTable = memAlloc(fileSize(FILE_MONSTERS), 1, 3);
    gMonsterTable = monsterTable;
    gFileLoads[1].file = FILE_MONSTERS;
    gFileLoads[1].dst = monsterTable;
    formations = memAlloc(fileSize(FILE_FORMATIONS), 1, 3);
    gFormationNow = formations;
    gFileLoads[2].file = FILE_FORMATIONS;
    gFileLoads[2].dst = formations;
    formationGroups = memAlloc(fileSize(FILE_GROUPS), 1, 3);
    gFormationGroups = formationGroups;
    gFileLoads[3].file = FILE_GROUPS;
    gFileLoads[3].dst = formationGroups;
    fieldTable = memAlloc(fileSize(FILE_FIELDS), 1, 3);
    gFieldTable = fieldTable;
    gFileLoads[4].file = FILE_FIELDS;
    gFileLoads[4].dst = fieldTable;
    memNameNext(gMemNameTables2);
    battleTexts = memAlloc(fileSize(FILE_TEXTS), 0, 3);
    gBattleTexts = battleTexts;
    gFileLoads[5].file = FILE_TEXTS;
    gFileLoads[5].dst = battleTexts;
    memNameNext(gMemNameTables3);
    stealFile = memAlloc(fileSize(0x8D), 0, 3);
    gStealFile = (s32)stealFile;
    gFileLoads[6].file = 0x8D;
    gFileLoads[6].dst = stealFile;
    memNameNext(gMemNameTables);
    battleElements = memAlloc(fileSize(FILE_ELEMENTS), 0, 3);
    gBattleElements = battleElements;
    gFileLoads[7].file = FILE_ELEMENTS;
    gFileLoads[7].dst = battleElements;
    gFileLoads[8].file = 0;
    gFileLoads[8].dst = 0;
    fileListLoad(gFileLoads, 0x80);
    enctDrawWhileLoading();
    gMonsterMemorySize = 0;
}

/* Load the party, in the order of the characters' numbers. After the first one the camera turns to it. */
void enctLoadParty(void) {
    u8 who[8], place[8], usual[8];
    s32 names[8];
    s32 i, j, n, name, v, tried;
    u8 isThere;

    isThere = 1;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 80; j++) {
            gGridSource[0][i * 80 + j] = 0xFF;
        }
        if (gEncounter == ENCOUNTER_SERGE && i != 0) {
            isThere = 0;
        }
        if (isThere) {
            memNameNext(gMemNameParty);
            gFighterFiles[i] = memAlloc(0x10, 0, 3);
        }
    }
    isThere = 1;
    for (i = 0; i < 3; i++) {
        memNameNext(gMemNameChar);
        if (gEncounter == ENCOUNTER_SERGE && i != 0) {
            isThere = 0;
        }
        if (isThere) {
            gFighterLoad.models[i] = gFighters[i].s.model = memAlloc(0x12000, 0, 3);
            switch (i) {
            case 0:
                gPartyModel0 = gFighterLoad.models[i];
                break;
            case 1:
                gPartyModel1 = gFighterLoad.models[i];
                break;
            case 2:
                gPartyModel2 = gFighterLoad.models[i];
                break;
            }
        }
        v = gBattleParty[i];
        if (gDevEndlessElements == 0 && gBattleTest.party[i] != 0xFF) {
            v = gBattleTest.party[i];
        }
        who[i] = v;
        place[i] = i;
        usual[i] = gBattleParty[i];
    }
    for (i = 0; i < 2; i++) {
        for (j = i + 1; j < 3; j++) {
            if (who[j] < who[i]) {
                s32 swap;

                swap = who[i];
                who[i] = who[j];
                who[j] = swap;
                swap = place[i];
                place[i] = place[j];
                place[j] = swap;
                swap = usual[i];
                usual[i] = usual[j];
                usual[j] = swap;
            }
        }
    }
    gBattle.lastMember = -1;
    for (i = 0; i < 3; i++) {
        if (i == 1 && gBattleTest.quiet == 0) {
            if (gFieldBattle == 0 || gBossFight != 0) {
                while (cameraScriptRunning(0) || timelineIsRunning(0)) {
                    enctFrame();
                }
            }
            cameraScriptStop();
            name = NAME_PLI0;
            for (tried = 0, n = 0; tried != 8; tried++) {
                if (resourceFind(0x10, name) != 0) {
                    names[n] = name;
                    n++;
                }
                name += 0x1000000;
            }
            timelineStartByName(names[rand() % n]);
        }
        if (usual[i] != 0xFF) {
            enctLoadMember(place[i], usual[i]);
            gBattle.lastMember++;
        }
    }
    for (i = 0; i < 3; i++) {
        gFighters[i].s.panelX = gPanelsX[gBattle.lastMember][i];
        gFighters[i].s.panelY = gPanelsY;
    }
}

/* Fill the element grid of a fighter from the list in its data. */
void enctFillGrid(u8 n) {
    s32 i, j, cnt;
    u16 k;
    Fighter *fighter = &gFighters[n];
    Element *element = gBattleElements;

    fighter->s.topRow = -1;
    element->color = 0;
    for (i = 0; i < 80; i++) {
        fighter->grid[i] = 0;
        gFighters[n].gridSave[i] = 0xFFFF;
    }
    for (i = 0, cnt = 0; i < 8; i++) {
        for (j = 0; j < 10; j++) {
            if (hasFighterBit(fighter->c.gridOpen[i], j) != 0) {
                do {   /* FAKE: the loop, also twice below */
                    if ((gPartyKind & 1) && i != 0 && j != 8) {
                        fighter->c.grid[cnt] &= 0x3FFF;
                    }
                } while (0);
                gFighters[n].gridState[i * 10 + j] = (fighter->c.grid[cnt] & 0x4000) >> 8;
                do {
                    if (n < 3) {
                        gGridSource[0][n * 80 + i * 10 + j] = cnt;
                    }
                } while (0);
                if (gFighters[n].gridState[i * 10 + j] & 0x40) {
                    fighter->grid[i * 10 + j] = 0;
                    gFighters[n].gridSave[i * 10 + j] = 0xFFFF;
                } else {
                    fighter->grid[i * 10 + j] = fighter->c.grid[cnt] & 0x7FFF;
                    if (fighter->grid[i * 10 + j] != 0) {
                        gFighters[n].s.topRow = i;
                    }
                    /* the techs of Pip depend on its form */
                    if (fighter->grid[i * 10 + j] >= 0x11F && fighter->grid[i * 10 + j] <= 0x124) {
                        if (fighter->grid[i * 10 + j] == 0x11F || fighter->grid[i * 10 + j] == 0x121 || fighter->grid[i * 10 + j] == 0x123) {
                            fighter->grid[i * 10 + j] = gEnctPipTechs[(fighter->c.portrait - 0x2B) * 3];
                        } else if (fighter->grid[i * 10 + j] == 0x120 || fighter->grid[i * 10 + j] == 0x122 || fighter->grid[i * 10 + j] == 0x124) {
                            fighter->grid[i * 10 + j] = gEnctPipTechs[(fighter->c.portrait - 0x2B) * 3 + 1];
                        }
                    }
                    if (fighter->grid[i * 10 + j] == 0x7E) {
                        gHasElement7E = 1;
                    }
                    gFighters[n].gridSave[i * 10 + j] = gBattleParty[n] * 48 + cnt;
                    /* levels above or below its own */
                    if (element[fighter->grid[i * 10 + j]].level - 1 != i) {
                        if (i < element[fighter->grid[i * 10 + j]].level - 1) {
                            k = (element[fighter->grid[i * 10 + j]].level - 1 - i) << 8;
                        } else {
                            k = ((i - (element[fighter->grid[i * 10 + j]].level - 1)) << 8) | 0x8000;
                        }
                        do {
                            gFighters[n].gridState[i * 10 + j] |= k;
                        } while (0);
                    }
                    if (element[fighter->grid[i * 10 + j]].level == 0) {
                        gFighters[n].gridState[i * 10 + j] &= 0xFF;
                    }
                }
                cnt++;
                gFighters[n].gridState[i * 10 + j] |= element[fighter->grid[i * 10 + j]].flags & 0x30;
            }
        }
    }
}

/* The same, and no row can be used yet. */
void enctFillGridClosed(u8 n) {
    gFighters[n].s.gridRow = -1;
    enctFillGrid(n);
}

/* Set a fighter to the data of a monster. */
void enctSetMonster(u8 n, u8 monster) {
    Fighter *fighter;
    MonsterData *data;

    enctFrameBegin();
    fighter = &gFighters[n];
    data = gMonsterTable;
    data += monster;
    gMonsterNow = data;
    bzero(fighter, 0x16C);
    enctFrameEnd();
    enctFrameBegin();
    memmove(fighter, data, sizeof(MonsterData));
    if (gSave.story[0x3F] == 0) {
        fighter->c.hp = fighter->c.maxHp;
    } else if (gEncounter != ENCOUNTER_SERGE) {   /* New Game+: twice the HP */
        s32 t = fighter->c.maxHp * 2;

        fighter->c.maxHp = t;
        fighter->c.hp = t;
        if ((s16)t > 30000) {
            fighter->c.maxHp = 30000;
            fighter->c.hp = 30000;
        }
    }
    enctFillGridClosed(n);
    if ((gPartyKind & 1) && n < 3) {
        fighterSetName(n, monster, 1, 0);
        gFighters[n].c.itemStatus |= 0x400400;
        gFighters[n].s.panelOn = 1;
        fighter->c.turnTime = 8;
        gFighters[n].s.wait = 8;
        if (gDevMachine != 0) {
            if (gBattleTest.partyMonsters[n] != 0xFF) {
                if (gBattleTest.partyMonsters[n] == 0xFE) {
                    func_80342CA4(n, 0, 1);
                } else {
                    func_80342CA4(n, gBattleTest.partyMonsters[n], 0);
                }
            }
        }
    } else {
        fighter->c.turnTime += (u16)randomRange(0, fighter->c.turnTime >> 2);
        gFighters[n].s.wait = (u16)randomRange(gEncounter >= 0x180, fighter->c.turnTime);
        fighter->c.itemStatus |= 0x400;
    }
    enctFrameEnd();
}

/* Set a fighter to a character of the save data. */
void enctSetCharacter(u8 n, u8 who) {
    Fighter *fighter;

    enctFrameBegin();
    fighter = &gFighters[n];
    bzero(fighter, 0x16C);
    enctFrameEnd();
    enctFrameBegin();
    memmove(fighter, &gSave.chars[who], sizeof(Character));
    if (gDevEndlessElements == 0) {
        if (gBattleTest.party[n] != 0xFF) {
            fighter->c.portrait = gBattleTest.party[n];
            if (gBattleTest.party[n] == 0x31) {
                fighter->c.weapon = 0x80;
                who = 0x31;
            }
        }
    }
    fighterSetName(n, who, 0, 0);
    gFighters[n].s.panelOn = 1;
    gFighters[n].s.statusAtStart = gFighters[n].c.itemStatus |= 0x400400;
    fighter->c.turnTime = 8;
    gFighters[n].s.wait = 8;
    if (gDevMachine != 0) {
        if (gBattleTest.partyMonsters[n] != 0xFF) {
            if (gBattleTest.partyMonsters[n] == 0xFE) {
                func_80342CA4(n, 0, 1);
            } else {
                func_80342CA4(n, gBattleTest.partyMonsters[n], 0);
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
    gSmallFont = gSmallFontData;
    for (i = 0; i < 5; i++) {
        bzero(&gBattleWindows[i], sizeof(BattleWindow));
    }
    r.x = 256;
    r.y = 255;
    r.w = 256;
    r.h = 1;
    LoadImage(&r, gEnctPalette);
    gTextWindows[1].ownPlace = 0;
    gTextWindows[1].loading = 0;
    gTextWindows[0].loading = 0;
    gTextWindows[0].buffers[0] = memAlloc(0x100, 0, 3);
    gTextWindows[0].buffers[1] = memAlloc(0x100, 0, 3);
    gTextWindows[1].buffers[0] = memAlloc(0x100, 0, 3);
    gTextWindows[1].buffers[1] = memAlloc(0x100, 0, 3);
    gUnusedDF4D = 0;
    gMessageShown = 0;
    gMessageNext = 0;
    gWindowTextures[0].x = gWindowTextures[0].y = 0;
    gWindowTextures[0].w = gWindowTextures[0].h = 255;
    gWindowTextures[1].w = gWindowTextures[2].w = gWindowTextures[3].w = gWindowTextures[4].w = 16;
    gWindowTextures[1].h = gWindowTextures[2].h = gWindowTextures[3].h = gWindowTextures[4].h = 16;
    gWindowTextures[5].w = gWindowTextures[5].h = 32;
    gWindowTextures[1].x = 0;
    gWindowTextures[1].y = 0;
    gWindowTextures[2].x = 0;
    gWindowTextures[2].y = 16;
    gWindowTextures[3].x = 16;
    gWindowTextures[3].y = 0;
    gWindowTextures[4].x = 16;
    gWindowTextures[4].y = 16;
    gWindowTextures[5].x = 0;
    gWindowTextures[5].y = 32;
    gTextTextures[1].x = 448;
    gTextTextures[1].y = 256;
    gTextTextures[0].w = 320;
    gTextTextures[0].h = 224;
    gTextTextures[1].w = 320;
    gTextTextures[1].h = 224;
    enctFrameEnd();
}

/* Load the scripts of the encounter and set each of them to its start. */
void enctLoadScripts(void) {
    s32 i, j;
    BattleScript *script;

    fileSetDirectory(6);
    memNameNext(gMemNameScripts1);
    gEncounterFile = memAlloc(fileSize(gEncounter + FILE_ENCOUNTER), 0, 3);
    fileLoad(gEncounter + FILE_ENCOUNTER, gEncounterFile, 0);
    memNameNext(gMemNameScripts2);
    gBattleScripts = memAlloc(sizeof(BattleScripts), 0, 3);
    bzero(gBattleScripts, sizeof(BattleScripts));
    enctDrawWhileLoading();
    archiveToPointers((u32 *)gEncounterFile);
    gScriptFile = gEncounterFile->scripts;
    gScriptTexts = gEncounterFile->texts;
    gBattleScripts->code = (u8 *)gScriptFile->parts[gScriptFile->n];
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 5; j++) {
            gBattleScripts->orders[i][j].given = 0;
        }
        gBattleScripts->norders[i] = -1;
    }
    for (i = 0; i < gScriptFile->n; i++) {
        enctFrameBegin();
        memNameNext(gMemNameScripts3);
        gBattleScripts->scripts[i] = memAlloc(sizeof(BattleScript), 0, 3);
        bzero(gBattleScripts->scripts[i], sizeof(BattleScript));
        for (j = 0; j < 0x20; j++) {
            gBattleScripts->scripts[i]->pc[j] = 0xFFFF;
            gBattleScripts->scripts[i]->priority[j] = 0xFF;
            gBattleScripts->scripts[i]->part[j] = 0xFF;
        }
        gBattleScripts->scripts[i]->wait = 0;
        gBattleScripts->scripts[i]->waits = 0;
        gBattleScripts->scripts[i]->depth = 0;
        gBattleScripts->running[i] = i;
        gBattleScripts->scripts[i]->pc[0] = gScriptFile->parts[i][0];
        gBattleScripts->scripts[i]->priority[0] = 0;
        gBattleScripts->scripts[i]->part[0] = 0;
        gBattleScripts->scripts[i]->fighter = 0xFF;
        gBattleScripts->scripts[i]->moves = 0;
        gBattleScripts->scripts[i]->unused1A0 = 8;
        script = gBattleScripts->scripts[i];
        script->hitStarted = 0;
        script->downStarted = 0;
        script->inTurn = 0;
        script->unused1A3 = 0;
        gBattleScripts->scripts[i]->team = 0xFF;
        enctFrameEnd();
    }
    for (; i < 0x20; i++) {
        gBattleScripts->running[i] = 0xFF;
    }
    gBattleScripts->nextTurn = 0;
    for (i = 0; i < 3; i++) {
        gBattleScripts->vars[i + 0x1F] = gFighters[i].s.who = gBattleParty[i];
    }
    for (i = 3; i < 9; i++) {
        gBattleScripts->vars[i + 0x1F] = gFighters[i].s.who;
    }
    for (i = 0; i < 4; i++) {
        gBattleScripts->vars[i * 3 + 0x10] = 0xFF;
        gBattleScripts->vars[i * 3 + 0x11] = 0xFFFF;
        gBattleScripts->vars[i * 3 + 0x12] = 0;
    }
    gBattle.scriptTurn = 0xFF;
    for (i = 0; i < 8; i++) {   /* what is kept from one battle to the next, ... */
        gBattleScripts->vars[i] = gSave.story[i + 0x1E8];
    }
    for (i = 0; i < 0x10; i++) {
        gBattleScripts->vars[i + 0x30] = gSave.story[i + 0x1F0];
    }
    gBattleScripts->namesLettered = 1;
    gBattleScripts->vars[0x2E] = 1;
    gBattleScripts->pipForm = 0;
    gUnusedDF4B = 0;
    gInterruptState = 0;
}

/* Memory for the packets of the display that change. */
void enctDisplayMemory(void) {
    memNameNext(gMemNameDisplay);
    gHudPackets = (s32)memAlloc(2 * 0x4B0, 0, 3);
    gUnusedDF4A = 0;
}

/* Choose the encounter: a number from 0x200 on stands for a formation, a lower one for a place in
 * the world with 8 of them that are not equally likely. */
void enctChooseEncounter(void) {
    s32 i, j;
    s32 pad[4];   /* FAKE: not used, for the size of the stack */
    Formation *all;
    s32 n;
    u8 x;

    if (gFieldBattle != 0) {
        if (gEncounter < 0x200) {
            s32 r = randomRange(0, 0x9F5);

            for (i = 0; i < 8; i++) {
                if ((u16)r >= gFormationChances[i * 2] && (u16)r < gFormationChances[i * 2 + 1]) {
                    r = i;
                    break;
                }
            }
            gFormationNumber = 7 - r;
            gEncounter = gFormationGroups[gEncounter * 8 + gFormationNumber];
        } else {
            gEncounter -= 0x200;
        }
    } else {
        if (gEncounter < 0x200) {
            gEncounter = gFormationGroups[gEncounter * 8 + gFormationNumber];
        } else {
            gEncounter -= 0x200;
        }
    }
    all = gFormationNow;
    gFormationNow = all + gEncounter;
    memmove(&gFormation, gFormationNow, sizeof(Formation));
    for (i = 0; i < 3; i++) {
        gMonsterKinds[i] = 0xFF;
        gMonsterKindCounts[i] = 0;
    }
    n = 0;
    for (i = 0; i < 3; i++) {
        if (gFormationNow->counts[i] != 0 && gFormationNow->monsters[i] != 0xFF) {
            x = gBattleTest.monsters[i];
            if (x == 0xFF) {
                gMonsterKinds[n] = gFormationNow->monsters[i];
                gMonsterKindCounts[n] = gFormationNow->counts[i];
                n++;
            } else if (x != 0xFE) {
                gMonsterKinds[n] = x;
                gMonsterKindCounts[n] = gBattleTest.counts[i];
                n++;
            }
        }
    }
    gFormationStar = gFormationNow->star;
    gCanBeChosen = gFormationNow->canBeChosen * 8;
    gFormationBits5E = gFormationNow->staysWhenDown * 8;
    gPartyKind = gFormationNow->flags & 1;
    if (gEncounter == 0x1D8) {
        gPartyKind |= 2;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            gFieldColors[i * 4 + j] = 1 << gFieldTable[gBattleGround * 3 + i];
        }
    }
    memFree(gFieldTable);
    memFree(all);
    memFree(gFormationGroups);
    if (gEncounter == ENCOUNTER_SERGE) {   /* the first one fights alone */
        gBattleParty[2] = 0xFF;
        gBattleParty[1] = 0xFF;
    }
}

/* Clear the fighters. */
void enctClearFighters(void) {
    s32 i;
    Battle *battle = &gBattle;

    bzero(battle, sizeof(Battle));
    battle->fighter = 0xFF;
    battle->displayOn = 1;
    gBattleFrame = 0;
    for (i = 0; i < 5; i++) {
        gHudBoxes[i].on = 0;
        gHudBoxes[i].state = 0;
    }
    for (i = 0; i < 9; i++) {
        bzero(&gFighters[i], sizeof(Fighter));
        gFighters[i].s.who = 0xFF;
        gFighterList[i] = 0xFF;
    }
    gFighterList[9] = 0xFF;
    gMayEnd = 1;
    gUnusedDBC6 = 1;
    gRandomPlace = rand() % 256;
    gEquipmentBit2 = 0;
}

/* Set the variables of the battle when everything is loaded. */
void enctSetVariables(void) {
    s32 i, j, k, n;
    u8 *nameText, *names;
    s32 swap;
    u8 unused[8];   /* FAKE: for the size of the stack */

    gFighterLoad.slot = 0xFF;
    gWindowStates[7] = 1;
    gWindowStates[6] = 1;
    gBattle.actionEnded = 1;
    gFighterLoad.done = 1;
    gBattle.fieldSteps = 5;
    gFieldWholeColor = 0;
    gBattle.cursorOn = 0;
    gBattle.isTech = 0;
    gNothingDropped = 0;
    gFighterLoad.pipModel = 0;
    gFighterLoad.arrived = 0;
    gFighterLoad.kept = 0;
    gFighterLoad.running = 0;
    gBattle.fieldWait = 0;
    gBattle.fieldReplaced = 0;
    gBattle.ncommands = -1;
    gBattle.scriptTurn = 0xFF;
    gBattle.idle = 0xFF;
    turnBegin(0);
    countFieldColor(0x40);
    bzero(&gElementField, sizeof(FieldState));
    if (gHasElement7E) {
        gElementField.showsColors = 1;
        for (i = 0; i < 6; i++) {
            gElementField.colors[i] = 0;
        }
    }
    for (j = 0; j < 3 * 12; j++) {
        gCombinedNames[0][j] = 0;
    }
    gBattle.lastFighter = 0xFF;
    for (i = 0; i < 3; i++) {
        gBattle.comboBonus[i] = 0;
        gBattle.lastTargets[i] = 0xFF;
        memmove(gStartGrids[i], gFighters[i].grid, 8 * 10 * sizeof(u16));
        gPartyFaces[i] = gFighters[i].c.portrait;
        if (gBattleParty[i] == 13) {
            /* Razzly: the names of the three combined elements begin with the first three letters of
             * its own name, so that they change with it; then comes an ending */
            gCombinedNames[0][0] = 0x81;
            gCombinedNames[0][12] = 0x81;
            gCombinedNames[0][24] = 0x81;
            for (n = 0, j = 0, k = 1; n < 3;) {
                gCombinedNames[0][k] = gSave.names[gBattleParty[i]].b[j];
                gCombinedNames[0][k + 12] = gSave.names[gBattleParty[i]].b[j];
                gCombinedNames[0][k + 24] = gSave.names[gBattleParty[i]].b[j];
                j++;
                k++, n++;
                if (gSave.names[gBattleParty[i]].b[j] < 0x20) {
                    break;
                }
            }
            for (k = 0; gCombinedNames[0][k]; k++) {
            }
            for (n = 0; n < 3; n++) {
                names = (u8 *)&gTextArchive + gTextArchive.offsets[4];
                nameText = names + *(u16 *)(names + n * 2 + 0x18E);
                for (j = 0; j < 7; j++, nameText++) {
                    gCombinedNames[0][k + n * 12 + j] = *nameText;
                }
            }
        }
    }
    gCanBeChosen = ~gCanBeChosen;
    if (gEncounter == ENCOUNTER_LYNX) {   /* keep the party for ENCOUNTER_SERGE */
        for (i = 0; i < 3; i++) {
            gLynxCharacters[i] = gBattleParty[i];
            gLynxWeapons[i] = gFighters[i].c.weapon;
        }
        for (i = 0; i < 2; i++) {
            for (j = i + 1; j < 3; j++) {
                if (gLynxCharacters[j] < gLynxCharacters[i]) {
                    swap = gLynxCharacters[i];
                    gLynxCharacters[i] = gLynxCharacters[j];
                    gLynxCharacters[j] = swap;
                    swap = gLynxWeapons[i];
                    gLynxWeapons[i] = gLynxWeapons[j];
                    gLynxWeapons[j] = swap;
                }
            }
        }
    }
    ((void (*)(s32))battleStartEmpty)(0);
    gFirstActionDone = 0;
    gOnlyColor = 0;
    gListMemoryThere = 0;
    gOrderCount = 0;
    gAttacksWaiting = 0;
    gLeaveMenu = 0;
    if (gTimeShifterAllowed) {
        gSpeedButtonsWork = 1;
    } else {
        gSpeedButtonsWork = 0;
    }
    gMonstersBeaten = 0;
    for (i = 0; i < 6; i++) {
        gBeatenByColor[i] = 0;
    }
    gPlayerLocked = 0;
    gFighterAt0 = &gFighters[0];
    gFighterAt1 = &gFighters[1];
    gFighterAt2 = &gFighters[2];
    gFighterAt3 = &gFighters[3];
    gFighterAt4 = &gFighters[4];
    gFighterAt5 = &gFighters[5];
    gFighterAt6 = &gFighters[6];
    gFighterAt7 = &gFighters[7];
    gFighterAt8 = &gFighters[8];
    gFighterAt9 = &gFighters[9];
}

/* Free the tables that only this program needs. */
void enctFreeTables(void) {
    if (gPartyKind & 1) {
        memFree(gMonsterTable);
    }
    memFree(gEquipmentTable);
}

/* First step: the screen, who is in the party, the camera. */
void enctBegin(void) {
    u8 absent = 1;
    s32 i;

    gFontsLoaded = 0;
    enctScreenInit();
    bzero(&gBattleTest, sizeof(BattleTest));
    gBattleTest.party[0] = gBattleTest.party[1] = gBattleTest.party[2] = gBattleTest.monsters[0] = gBattleTest.monsters[1] = gBattleTest.monsters[2] = gBattleTest.partyMonsters[0] = gBattleTest.partyMonsters[1] = gBattleTest.partyMonsters[2] = 0xFF;
    if (gFieldBattle == 0) {
        if (gDevMachine != 0) {
            func_80342A20();
        }
    } else {
        dbgFontLoad(960, 502);
        dbgTextWindow(8, 16, 320, 200, 0, 512);
        dbgSetNarrow(1);
    }
    gPartyKind = 0;
    gBattleResult = 0;
    gHasElement7E = 0;
    gBattle.fighter = 0xFF;
    for (i = 0; i < 3; i++) {
        if (gSave.party[i] > 0x40) {
            gBattleParty[i] = 0xFF;
        } else {
            gBattleParty[i] = gSave.party[i];
        }
    }
    /* somebody fights in place of Serge */
    if (gEncounter != 0x200 + ENCOUNTER_SERGE && gSave.party[3] != 0xFF) {
        for (i = 0; i < 3; i++) {
            if (gSave.party[3] == gBattleParty[i]) {
                absent = 0;
                break;
            }
        }
        if (absent) {
            for (i = 0; i < 3; i++) {
                if (gBattleParty[i] == 0) {
                    gBattleParty[i] = gSave.party[3];
                }
            }
        }
    }
    if (gDevMachine != 0) {
        func_803414B0();
    }
    enctDisplayMemory();
    enctClearFighters();
    RotMatrix(&gEnctCamera.rot, &gEnctCamera.m);
    TransMatrix(&gEnctCamera.m, &gEnctCamera.pos);
    cameraUse(&gEnctCamera.m);
    SetRotMatrix(gCameraMatrix);
    SetTransMatrix(gCameraMatrix);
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
    if (!(gPartyKind & 1)) {
        memFree(gMonsterTable);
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

const char gEnctPcFile[40] = "c:\\work\\cdrom\\battle\\effects\\enct.prd\0e\3";

/* Play the effect with which a battle starts. With gDevMachine it comes from the PC of a developer. */
s32 enctOpening(void) {
    gActorsFromTop = 1;
    if (gDevMachine == 0) {
        void **dst = (void **)&gOpeningFile;
        void *enctEffect = gEnctEffect;

        *dst = enctEffect;
        fileOpen(enctEffect);
        fileUseAll(enctEffect);
        fileMakeAll(enctEffect);
    } else {
        void *buf;
        s32 pcFile, n;

        pcFile = PCopen((char *)gEnctPcFile, 0, 0);
        n = PClseek(pcFile, 0, 2);
        buf = toolsAlloc(n);
        PClseek(pcFile, 0, 0);
        PCread(pcFile, buf, n);
        PCclose(pcFile);
        gOpeningFile = buf;
        fileOpen(buf);
        fileUseAll(buf);
        fileMakeAll(buf);
    }
    gActorsFromTop = 0;
    cameraSetLens(0x200);
    timelineStartByName(NAME_MAIN);
}

/* Copy the picture on the screen to (448, 256) for that effect, with the mask bit set, and clear
 * both frame buffers to white. */
void enctCopyScreen(void) {
    DR_STP stp;
    DR_MOVE move;
    RECT r;
    DISPENV env;
    DR_STP off;
    RECT all;

    gTimeShifterNow = 0;
    setlen(&stp, 2);
    stp.code[0] = 0xE6000001;
    stp.code[1] = 0;
    DrawPrim(&stp);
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
