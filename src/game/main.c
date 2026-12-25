#include "field.h"
#include "game.h"

/* Loading what the field needs, changing the song, drawing models, light, and the buttons as the
 * player has set them. */

/* Files. Each area has three, each character two (texture, model), each song two (notes, sounds). */
#define FILE_AREA(n)   ((n) * 3 + 0x83)
#define FILE_CHAR(n)   ((n) * 2 + 2)
#define FILE_SONG(n)   ((n) * 2 + 2)
#define FILE_FIELD     0x715
#define FILE_WINDOW(n) ((n) + 0x725)   /* pictures for the windows */
#define FILE_WIDTHS    0x71E           /* width of each letter */

/* Vertices of a model that move with the same bones. */
typedef struct { s8 vx, vy, vz, pad; } ByteVector;
typedef struct {
    s32 w0, w4;
    ByteVector *normals;
    s32 nruns;
    SVECTOR *verts;
    s32 runs[1];      /* bone << 16 | how many; then the vertices between two bones */
} SkinPart;

extern u8 D_8006CE20[];          /* "title"; the compiler has put short strings of this file elsewhere */
extern u8 D_800A343C[];          /* the programs */
extern u8 D_800A3AA8[];
extern u8 D_800AAA20[];
extern s32 D_80064190;           /* DRAW_* */
extern s32 D_80064194;           /* number of the polygon in its model */
extern s32 D_80064198;
extern s32 D_8006419C;
extern s32 D_800641A0;
extern s32 D_800641C8[8];        /* the buttons that can be changed */
extern u8 D_800724D8;
extern u8 D_800724D9;
extern s32 D_800724DC;
extern s32 D_800724E0;
extern void *D_8007668C;         /* sounds of the next song */
extern s32 D_80076690;           /* frames until the old song has faded out */
extern Song *D_8007E6A4;         /* the next song */
extern s32 D_8007E6BC;           /* there is an old song */
extern FileLoad D_8007E6F0[];
extern FileLoad D_8007E7C0[];
extern FileLoad D_8007E7D8[];
extern SVECTOR *D_8007E828, *D_8007E830; /* normals of model b: of the faces, the corners */
extern s32 D_8007E834;
extern s32 D_8007E858, D_8007E85C;       /* how much of a, b */
extern s32 D_8007E860, D_8007E864;
extern s32 D_8007E868;           /* added to the depth */
extern MATRIX *D_8007E86C;       /* turns normals for DRAW_REFLECT */
extern SVECTOR *D_8007E874, *D_8007E878; /* vertices of a, b */
extern SVECTOR *D_8007E880, *D_8007E884; /* normals of a: of the faces, the corners */
extern CVECTOR D_8007E888, D_8007E88C, D_8007E890;  /* for the drawing in assembly: flags in .cd, colors */
extern s32 D_8007E894, D_8007E898;
extern s32 D_8007E89C, D_8007E8A0, D_8007E8A4;
extern DR_TWIN D_8007E900;
extern s32 D_800A120C;
void fighterDraw(Actor *a, u32 *ot);   /* a function of ov_battle */

void func_80018D34(void);
void func_800190E4(void);
void func_80019510(void);
void func_80019550(void);
void soundPause(u32);
void soundResume(u32);
void songFade(s32, s32 frames, s32 volume);
void modelMakeVertNormals(Model *, s32); /* compute the normals of the corners */
void Kz_modelGetNormalPolygon(Model *, s32); /* of the faces */

/* the same for ov_field and ov_battle: draw FT3 and FT4 of a character, in assembly */
void func_800DE330(s32 count, void *prims, u32 *ot);
void func_800DEA18(s32 count, void *prims, u32 *ot);
void func_800A8798(s32 count, void *prims, u32 *ot);
void func_800A8D98(s32 count, void *prims, u32 *ot);

void areaBitsClear(void);
s32 songChangeStart(s32 song, s32, s32);
void modelMix(s32 nverts, s32 nnormals, s32 t, s32 flags);
void modelDrawFT3(u16 n, ModelFT3 *f, u32 *ot, u8 du, u8 dv, RECT *window, s32 blend, s32 color, s16 t);
void modelDrawFT4(u16 n, ModelFT4 *f, u32 *ot, u8 du, u8 dv, RECT *window, s32 blend, s32 color, s16 t);
void modelDrawGT3(u16 n, ModelGT3 *f, ModelGT3 *g, u32 *ot, u8 du, u8 dv, RECT *window, s32 blend, s32 color, s16 t);
void modelDrawGT4(u16 n, ModelGT4 *f, ModelGT4 *g, u32 *ot, u8 du, u8 dv, RECT *window, s32 blend, s32 color, s16 t);
void modelDrawF3(u16 n, ModelF3 *f, u32 *ot, s32 blend, s32 color, s16 t);
void modelDrawF4(u16 n, ModelF4 *f, u32 *ot, s32 blend, s32 color, s16 t);
void modelDrawLines(u16 n, ModelG4 *f, u32 *ot, s32 blend, u32 color, s16 t);
void modelDrawG3(u16 n, ModelG3 *f, ModelG3 *g, u32 *ot, s32 blend, s32 color, s16 t);
void modelDrawG4(u16 n, ModelG4 *f, ModelG4 *g, u32 *ot, s32 blend, s32 color, s16 t);
void actorSkinBattle(Actor *actor, SVECTOR *dst, ByteVector *normals);
void actorSkinField(Actor *actor, SVECTOR *dst, ByteVector *normals);
void actorDrawParts(Actor *actor, u32 *ot);

/* When the machine starts. */
void mainInit(void) {
    func_80019FE4();
    settingsReset();
}

/* The test program and the title screen: programs that can be started. */
void programsAddTest(void) {
    func_8001A0E0("miyatest", D_800A3AA8, PROGRAM_TEST);
    func_8001A0E0(D_8006CE20, D_800A343C, PROGRAM_TITLE);
}

/* What comes next: 0: New Game, 1: Continue, 2: New Game+, 3: Continue+. */
void startModeSet(s32 arg0) {
    D_8007252C = arg0 + 1;
}

/* Change to this song with its sounds loaded in pieces; the setting for that is kept for later. */
void songChangeInPieces(s32 song) {
    D_8006B43E = 0;
    D_800724DC = D_8007257C;
    D_8007257C = 1;
    songChange(song, 0, 0);
    D_800724D9 = 1;
}

/* The effect lasdes2 calls this at its end: go on with area 0x216. */
void effectLasdes2End(void) {
    soundResume(1);
    D_8006B43E = 1;
    D_800724D9 = 0;
    D_8007E6E8 = 0x216;
    D_8006417C = 0;
    D_8006EBC8.h2310[1] = 0;
    D_8007E7AA = 0;
}

/* Go on with changing the song; 1: done. */
s32 songChangeInPiecesStep(void) {
    if (songChangeStep(0) == 0) {
        D_8006B43E = 0;
        D_8007257C = D_800724DC;
        return 1;
    }
    D_8006B43E = 0;
    return 0;
}

/* The song when a battle is won; there are two. */
void songChangeVictory(s32 arg0) {
    s32 song;

    if (!(D_8007E7AA & 0x10)) {
        song = 0x17;
        if (arg0 == 0) {
            song = 0x16;
        }
        songChangeInPieces(song);
        D_800724D9 = 0;
    }
}

/* Go on with changing to it; 1: done, or the field wants no such song. */
s32 songChangeVictoryStep(void) {
    if (D_8007E7AA & 0x10) {
        return 1;
    }
    if (songChangeStep(0) != 0) {
        return 0;
    }
    D_8007257C = D_800724DC;
    return 1;
}

/* The field; the second one goes back to it (its name has a slip of the pen). */
void programsAddField(void) {
    func_8001A0E0("FIELD", D_800AAA20, PROGRAM_FIELD);
    func_8001A0E0("FILED", D_800AAA20, PROGRAM_FIELD_AGAIN);
}

/* Start to load the area D_8007E6E8, if that has not been done ahead. */
void areaLoad(void) {
    if (D_8007E7B8 == 0) {
        func_8004582C(5);
        D_8007E6A0 = -1;
        D_8007E6A8 = D_8007E6E8;
        D_800724E8 = func_8003D8F4(func_80044924(FILE_AREA(D_8007E6E8) + 2), 1, 2);
        D_8007E698 = func_8003D8F4(func_80044924(FILE_AREA(D_8007E6E8)), 1, 2);
        D_8007E6B0 = func_8003D8F4(func_80044924(FILE_AREA(D_8007E6E8) + 1), 1, 2);
        D_8007E6F0[1].dst = D_8007E6B0;
        D_8007E6F0[3].file = 0;
        D_8007E6F0[3].dst = 0;
        D_8007E6F0[0].file = FILE_AREA(D_8007E6E8);
        D_8007E6F0[0].dst = D_8007E698;
        D_8007E6F0[1].file = FILE_AREA(D_8007E6E8) + 1;
        D_8007E6F0[2].file = FILE_AREA(D_8007E6E8) + 2;
        D_8007E6F0[2].dst = D_800724E8;
        func_80046698(D_8007E6F0, 0);
        D_8007E7B8 = 1;
    }
}

/* Start to load what every area needs: pictures, and the characters of the party. */
void areaLoadCommon(void) {
    RECT r;
    s32 i;
    s32 id;
    s32 size;

    if (D_8007E7A8 != 0) {
        return;
    }
    if (D_800724D8 == 0) {
        DrawSync(0);
        VSync(0);
        SetDispMask(0);
        r.x = 0;
        r.y = 0;
        r.w = 640;
        r.h = 512;
        ClearImage(&r, 0, 0, 0);
        DrawSync(0);
    }
    if (D_8006B3F4 == 0 && D_800724D8 == 0) {
        D_800724D8 = 1;
        D_8007E6E8 = 8;
        for (i = 0; i < 3; i++) {
            D_8006EBC8.b2DE4[i] = D_8007E6C0[i] = D_800724F0[i] = 0xFF;
        }
    }
    for (i = 0; i < 3; i++) {
        D_8007E6C0[i] = D_8006EBC8.b2DE4[i];
    }
    func_8004582C(5);
    D_8007E7D8[0].file = FILE_FIELD;
    D_8007E7D8[0].dst = D_80072578 = func_8003D8F4(func_80044924(FILE_FIELD), 1, 2);
    D_8007E7D8[1].file = FILE_WINDOW(D_8007E7A4);
    D_8007E7D8[1].dst = D_80072518 = func_8003D8F4(func_80044924(FILE_WINDOW(D_8007E7A4)), 1, 2);
    for (i = 0; i < 3; i++) {
        if (D_8007E6C0[i] == 0xFF) {
            break;
        }
        D_8007E7D8[2 + i * 2].file = FILE_CHAR(D_8006EBC8.chars[D_8007E6C0[i]].portrait);
        D_8007E7D8[2 + i * 2].dst = D_8007E6D8[i] = func_8003D8F4(sizeof(CharModel), 1, 2);
        size = func_80044924(FILE_CHAR(D_8006EBC8.chars[D_8007E6C0[i]].portrait) + 1);
        D_8007E7D8[3 + i * 2].file = FILE_CHAR(D_8006EBC8.chars[D_8007E6C0[i]].portrait) + 1;
        D_8007E7D8[3 + i * 2].dst = D_8007E778[i] = func_8003D8F4(size, 1, 2);
    }
    D_8007E7D8[2 + i * 2].dst = 0;
    D_8007E7D8[2 + i * 2].file = 0;
    func_80046698(D_8007E7D8, 0);
    D_8007E7A8 = 1;
}

/* Start to load the battle song. */
void battleSongLoad(s32 unused) {
    func_8004582C(6);
    D_8007E7C0[0].dst = D_80072398 = func_8003D8F4(func_80044924(14), 0, 2);
    D_8007E7C0[0].file = 14;
    D_8007E7C0[1].dst = D_8007240C = func_8003D8F4(func_80044924(13), 0, 2);
    D_8007E7C0[1].file = 13;
    D_8007E7C0[2].dst = 0;
    D_8007E7C0[2].file = 0;
    func_80046698(D_8007E7C0, 0);
    func_8004582C(5);
}

/* Something is being loaded (a bit for each kind of thing). */
void loadingSet(s32 arg0) {
    D_8006B43E = 0;
    D_8007E69E |= 1 << arg0;
}

/* It is done. */
void loadingClear(s32 arg0) {
    D_8007E69E &= ~(1 << arg0);
}

/* After a battle: start to load the area and all it needs at once. A lost one leads to area 9 unless the field
 * has said otherwise. */
void areaLoadAfterBattle(void) {
    s32 i, n;

    func_8004582C(5);
    if (D_8006EBC1 == 1 && !(D_8007E7AA & 2)) {
        D_8007E6E8 = 9;
        D_8006417C = 0;
        D_8006EBC8.h2310[1] = 0;
        D_8007E7AA = 0;
    }
    D_8007E6A0 = -1;
    D_8007E6A8 = D_8007E6E8;
    D_800724E8 = func_8003D8F4(func_80044924(FILE_AREA(D_8007E6E8) + 2), 1, 2);
    D_8007E698 = func_8003D8F4(func_80044924(FILE_AREA(D_8007E6E8)), 1, 2);
    D_8007E6B0 = func_8003D8F4(func_80044924(FILE_AREA(D_8007E6E8) + 1), 1, 2);
    D_8007E6F0[0].file = FILE_AREA(D_8007E6E8);
    D_8007E6F0[0].dst = D_8007E698;
    D_8007E6F0[1].file = FILE_AREA(D_8007E6E8) + 1;
    D_8007E6F0[1].dst = D_8007E6B0;
    D_8007E6F0[2].file = FILE_AREA(D_8007E6E8) + 2;
    D_8007E6F0[2].dst = D_800724E8;
    D_8007E6F0[3].file = FILE_FIELD;
    D_8007E6F0[3].dst = D_80072578 = func_8003D8F4(func_80044924(FILE_FIELD), 1, 2);
    D_8007E6F0[4].file = FILE_WINDOW(D_8007E7A4);
    D_8007E6F0[4].dst = D_80072518 = func_8003D8F4(func_80044924(FILE_WINDOW(D_8007E7A4)), 1, 2);
    for (i = 0; i < 3; i++) {
        D_8007E6C0[i] = D_8006EBC8.b2DE4[i];
    }
    for (i = 0; i < 3; i++) {
        if (D_8007E6C0[i] == 0xFF) {
            break;
        }
        if ((D_8007E7AA & 4) && D_8006EBC8.b2DE4[i] != 0xC && D_8006EBC8.b2DE4[i] != 0x1B) {
            D_8006EBC8.chars[D_8007E6C0[i]].portrait = 0x3B;
        }
        D_8007E6F0[i * 2 + 5].file = FILE_CHAR(D_8006EBC8.chars[D_8007E6C0[i]].portrait);
        D_8007E6F0[i * 2 + 5].dst = D_8007E6D8[i] = func_8003D8F4(sizeof(CharModel), 1, 2);
        n = func_80044924(FILE_CHAR(D_8006EBC8.chars[D_8007E6C0[i]].portrait) + 1);
        D_8007E6F0[i * 2 + 6].file = FILE_CHAR(D_8006EBC8.chars[D_8007E6C0[i]].portrait) + 1;
        D_8007E6F0[i * 2 + 6].dst = D_8007E778[i] = func_8003D8F4(n, 1, 2);
    }
    D_8007E6F0[i * 2 + 5].dst = 0;
    D_8007E6F0[i * 2 + 5].file = 0;
    func_80046698(D_8007E6F0, 0);
    D_8007E7B8 = 1;
    D_8007E7A8 = 1;
}

/* Not used. */
void mainNothing1(void) {
}

/* Not used. */
void mainNothing2(void) {
}

/* Forget what was remembered about the last three areas. */
void areaBitsClear(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        D_80072500[i].area = -1;
        D_80072500[i].bits = 0;
    }
}

/* The party of a new game: only the first character. */
void newGameParty(void) {
    areaBitsClear();
    D_8006EBC8.b2DE4[1] = 0xFF;
    D_8006EBC8.b2DE4[2] = 0xFF;
    D_8006EBC8.w2710[1] = 0;
    D_8006EBC8.w2710[0] = 0;
    D_8006EBC8.b2DE4[0] = 0;
    D_8006EBC8.recruited[0] = 1;
    D_8006EBC8.recruited[1] = 0;
    D_8006EBC8.w3794[0] = 1;
    D_8006EBC8.w3794[1] = 0;
    D_8006EBC8.gone[1] = 0;
    D_8006EBC8.gone[0] = 0;
    D_8006EBC8.w37BC[0] = 0;
    D_8006EBC8.w37BC[1] = 0;
}

/* The story of a new game. */
void newGameStory(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        D_800724F0[i] = 0xFF;
        D_8007E6C0[i] = 0xFF;
    }
    newGameParty();
    D_8006EBC8.h37C4 = 0x203;
    D_8007E69C = 0;
    for (i = 0x1E7; i >= 0; i--) {
        D_8006EBC8.h2310[i] = 0;
    }
    D_8007E7B4 = rand() & 0x1FF;
}

/* When the machine starts: a new game, nothing loaded. */
void newGameInit(void) {
    newGameStory();
    func_8004582C(5);
    func_80045F14(FILE_WIDTHS, D_80072580, 0);
    func_80044EE0(0);
    D_8007E7B0 = 1;
    D_8007E6A8 = -1;
    D_8006417C = 0;
    D_8007E6E8 = 0;
    D_800724D8 = 0;
    D_8007E7A8 = 0;
    D_8007E7B8 = 0;
    D_8007252C = 0;
    D_8007E6AC = 0;
    D_8007E7AA = 0;
    D_8007E6E4 = 0;
    D_8007251C = 0;
    D_8007E6CC = 0;
    D_8007E7A4 = 0;
    D_80076690 = 0;
    D_8006EBC8.w37C8[1] = 0;
    D_8006EBC8.w37C8[0] = 0;
    D_8006EBC8.h2310[0x21] = D_8006B47A - 1;
    D_800724D9 = 0;
    D_800724E5 = 0;
    D_8007E7B9 = 0;
    D_800724FC = 0;
    D_8007E7AC = 0;
    D_8007257C = 0;
    D_8007E6A0 = 0;
    D_80072570 = 0xFF;
    D_8007E774 = -1;
    D_8007E6B8 = -1;
    D_80076680 = -1;
    D_8007E784 = -1;
    D_80076684 = 0;
}

/* Is there too little memory to load the sounds of a song at once? */
s32 songNeedsPieces(s32 song) {
    s32 room;

    func_8004582C(10);
    room = func_8003D9E0();
    return func_80044924(FILE_SONG(song) + 1) + 0xE100 >= room;
}

/* A step of a color to black (8 of them). */
void colorDarken(s32 step, u8 *r, u8 *g, u8 *b) {
    if (step < 8) {
        *r = (u32)(*r * 55) >> 6;
        *g = (u32)(*g * 55) >> 6;
        *b = (u32)(*b * 55) >> 6;
    }
}

/* Give the pieces of a file that have been loaded to the sound processor; 0: that was all. */
s32 songSoundsGive(void) {
    s32 busy;
    u8 *p;

    while (1) {
        busy = func_80044DD4();
        p = func_800479AC();
        if (p == NULL) {
            break;
        }
        instrumentsPartsNext(p, 0x800, 1);
        func_80047E18(p);
    }
    if (busy != 0) {
        return -1;
    }
    return 0;
}

/* The volume that the song has now. */
#define SONG_VOLUME (*(s16 *)(D_8008BE50 + 0x56))

/* Go on with changing the song (D_8007E784 is the step), once per frame; 0: done.
 * With D_8007257C the sounds go to the sound processor piece by piece while they are loaded. */
s32 songChangeStep(s32 a) {
    func_8004582C(10);
    if (D_8007E784 != -1) {
        loadingSet(0);
    }
    if (D_8007257C != 0) {
        switch (D_8007E784) {
        case 0:
            D_8007E6A4 = func_8003D8F4(sizeof(Song), 1, 2);
            func_80045F14(FILE_SONG(D_8007E774), D_8007E6A4, 0);
            if (D_8007E6BC != 0) {
                if (a != 0) {
                    D_80076690 = 8;
                }
                songFade(0, D_80076690, 0);
                D_8007E784++;
            } else {
                D_8007E784 = 2;
            }
            return -1;
        case 1:
            D_80076690 -= D_1F800010;
            if (D_80076690 < 0) {
                songStop(D_80076684);
                D_8007E784++;
            }
            return -1;
        case 2:
            if (func_80044EE0(1) != 0) {
                return -1;
            }
            instrumentsPartsBegin();
            D_8007668C = func_80048B44(0x10, 1);
            func_80045F14(FILE_SONG(D_8007E6B8) + 1, D_8007668C, 0x100);
            D_8007E784++;
            return -1;
        case 3:
            if (songSoundsGive() == -1) {
                return -1;
            }
            D_8007E784++;
            return -1;
        case 4:
            if (func_80044EE0(1) != 0) {
                return -1;
            }
            if (instrumentsBusy() != 0) {
                return -1;
            }
            func_8003D504(D_8007668C);
            D_80072680 = *D_8007E6A4;
            func_8003D504(D_8007E6A4);
            D_80076684 = songPlay(&D_80072680);
            songFadeFrom(0, D_8007E7B9 << 5, 0, D_80076688);
            if (D_800724D9 != 0) {
                soundPause(1);
            }
            D_8007E784 = 5;
            D_800724E0 = D_8007E7B9 << 5;
            if (a != 0) {
                return 0;
            }
            return -1;
        case 5:
            if (D_800724E0 > 0 && SONG_VOLUME < D_80076688) {
                D_800724E0--;
            } else {
                D_8007E7B9 = 0;
                D_8007257C = 0;
                D_8007E784 = -1;
            }
            return -1;
        case -1:
            loadingClear(0);
            break;
        }
    } else {
        __asm__(".section .rodata\n.word 0\n.section .text"); /* FAKE: alignment word between the jump tables */
        switch (D_8007E784) {
        case 0:
            D_8007668C = func_8003D8F4(func_80044924(FILE_SONG(D_8007E6B8) + 1), 1, 2);
            func_80045F14(FILE_SONG(D_8007E6B8) + 1, D_8007668C, 0);
            D_8007E784++;
            return -1;
        case 1:
            if (func_80044EE0(1) != 0) {
                return -1;
            }
            D_8007E6A4 = func_8003D8F4(sizeof(Song), 1, 2);
            func_80045F14(FILE_SONG(D_8007E774), D_8007E6A4, 0);
            D_8007E784++;
            return -1;
        case 2:
            if (func_80044EE0(1) != 0) {
                return -1;
            }
            if (D_8007E6BC != 0) {
                songFade(0, 0x20, 0);
                D_8007E784++;
            } else {
                instrumentsLoad(D_8007668C, 0);
                D_8007E784 = 4;
            }
            return -1;
        case 3:
            D_80076690 -= D_1F800010;
            if (D_80076690 < 0) {
                songStop(D_80076684);
                instrumentsLoad(D_8007668C, 0);
                D_8007E784++;
            }
            return -1;
        case 4:
            if (instrumentsBusy() != 0) {
                return -1;
            }
            func_8003D504(D_8007668C);
            D_80072680 = *D_8007E6A4;
            func_8003D504(D_8007E6A4);
            D_80076684 = songPlay(&D_80072680);
            songFadeFrom(0, D_8007E7B9 << 5, 0, D_80076688);
            D_8007E784 = 5;
            D_800724E0 = D_8007E7B9 << 5;
            return -1;
        case 5:
            if (D_800724E0 > 0 && SONG_VOLUME < D_80076688) {
                D_800724E0--;
            } else {
                D_8007E7B9 = 0;
                D_8007257C = 0;
                D_8007E784 = -1;
            }
            return -1;
        case -1:
            loadingClear(0);
            break;
        }
    }
    return 0;
}

/* Change the song; -1: not now, the last change is not over. The two numbers are not used. */
s32 songChangeVolume(s32 song, s32 arg1, s32 arg2, s32 volume) {
    D_80076688 = volume;
    return songChangeStart(song, arg1, arg2);
}

/* At full volume. */
s32 songChange(s32 song, s32 arg1, s32 arg2) {
    D_80076688 = 0x7F;
    return songChangeStart(song, arg1, arg2);
}

/* 0xFF: only end the old one. */
s32 songChangeStart(s32 song, s32 arg1, s32 arg2) {
    s32 id;

    if (song == 0xFF) {
        if (D_8007E774 != -1) {
            songStop(D_80076684);
        }
        D_8007E6B8 = -1;
        D_8007E784 = -1;
        D_8007E774 = -1;
        D_80076680 = -1;
        return 0;
    }
    id = song;
    if (D_8007E784 != -1) {
        return -1;
    }
    if (D_80076680 == song) {
        songVolume(0, D_80076688);
        return 0;
    }
    D_80076680 = song;
    if (D_8007E774 != -1) {
        D_8007E6BC = 1;
    } else {
        D_8007E6BC = 0;
    }
    D_8007E774 = id;
    D_8007E6B8 = song;
    D_8007E784 = 0;
    D_80076690 = 0x10;
    D_800724D9 = 0;
    return 0;
}

/* 0: this character has joined, -1: not. */
s32 charHasJoined(s32 character) {
    if (character < 44) {
        SaveData *save = &D_8006EBC8;
        s32 *w = &save->recruited[character >> 5];
        s32 m = 1 << (character & 0x1F);

        if (*w & m) {
            return 0;
        }
    }
    return -1;
}

/* The battle. */
void programsAddBattle(void) {
    func_8001A0E0("battle(now construction) 1999/3/3", func_80019550, PROGRAM_BATTLE_TEST);
    func_8001A0E0("do not select!!!!!", func_80019510, PROGRAM_BATTLE);
}

/* Start the memory card. */
void memcardStart(void) {
    InitCARD(0);
    func_800190E4();
    func_80018D34();
    ChangeClearPAD(0);
}

/* The memory card must not take the controllers away. */
void memcardKeepPad(void) {
    ChangeClearPAD(0);
}

/* a times b, 0x80 is 1; with a mix of b and c. */
void colorMixMul(CVECTOR *dst, CVECTOR *a, CVECTOR *b, CVECTOR *c, s32 partB, s32 partC) {
    dst->r = (a->r * ((b->r * partB + c->r * partC) >> 12)) >> 7;
    dst->g = (a->g * ((b->g * partB + c->g * partC) >> 12)) >> 7;
    dst->b = (a->b * ((b->b * partB + c->b * partC) >> 12)) >> 7;
}

/* a times b, 0x80 is 1. */
void colorMul(CVECTOR *dst, CVECTOR *a, CVECTOR *b) {
    dst->r = (a->r * b->r) >> 7;
    dst->g = (a->g * b->g) >> 7;
    dst->b = (a->b * b->b) >> 7;
}

/* The same, but at most 0xFF. */
void colorMulClamp(CVECTOR *dst, CVECTOR *a, CVECTOR *b) {
    s32 red = (a->r * b->r) >> 7;
    s32 green = (a->g * b->g) >> 7;
    s32 blue = (a->b * b->b) >> 7;

    if (red >= 0x100) {
        red = 0xFF;
    }
    if (green >= 0x100) {
        green = 0xFF;
    }
    if (blue >= 0x100) {
        blue = 0xFF;
    }
    dst->r = red;
    dst->g = green;
    dst->b = blue;
}

/* For DRAW_REFLECT: the place in the picture (64 x 64, round (64, 192)) that a corner reflects. */
void reflectUv(u16 *uv, SVECTOR *normal) {
    VECTOR v;

    ApplyRotMatrix(normal, &v);
    VectorNormal(&v, &v);
    v.vy >>= 6;
    v.vx >>= 6;
    *uv = ((*(u16 *)&v.vy + 0xC0) << 8) | (*(u16 *)&v.vx + 0x40);
}

/* For DRAW_MIX: vertices and normals between the two models. */
void modelMix(s32 nverts, s32 nnormals, s32 t, s32 flags) {
    s32 i;
    SVECTOR *a, *b, *dst;
    s32 partA, partB;
    s32 unused[2];   /* FAKE: for the size of the stack */

    a = D_8007E874;
    b = D_8007E878;
    dst = D_800A123C;
    D_8007E874 = dst;
    partA = 0x1000 - t;
    partB = t;
    for (i = 0; i < nverts; i++) {
        LoadAverageShort12(a, b, partA, partB, dst);
        a++;
        b++;
        dst++;
    }
    dst = D_800A1240;
    if (flags & (DRAW_REFLECT | DRAW_LIGHT)) {
        a = D_8007E884;
        b = D_8007E830;
        D_8007E884 = dst;
        for (i = 0; i < nverts; i++) {
            LoadAverageShort12(a, b, partA, partB, dst);
            a++;
            b++;
            dst++;
        }
    }
}

/* Draw a model. flags: DRAW_*. b, t: for DRAW_MIX. du, dv, window: for DRAW_SCROLL.
 * blend: 0: none, else 1 + the way to blend. Callers give a color, but the model's own is used. */
void modelDrawFlags(flags, a, b, t, ot, du, dv, window, blend, color)
    s32 flags;
    Model *a, *b;
    s16 t;
    u32 *ot;
    u16 du;
    s16 dv;
    s32 window, blend, color;
{
    s32 *la;
    s32 *lb;
    u16 u;
    s32 col;
    u32 masked;
    u32 tmp;
    s32 n;

    la = a->prims;
    D_80064190 = flags;
    lb = la;
    if (flags & DRAW_MIX) {
        lb = b->prims;
    }
    masked = du & 0x7F;
    u = masked;
    dv &= 0x7F;
    if (t > 0x1000) {
        t = 0x1000;
    }
    D_8007E858 = 0x1000 - t;
    D_8007E85C = t;
    D_8007E860 = masked;
    D_8007E864 = dv;
    D_8007E868 = a->h26;
    tmp = a->color.r | (a->color.g << 8) | (a->color.b << 16);
    D_8007E874 = a->verts;
    D_8007E878 = b->verts;
    D_800A120C = 6;
    D_8007E834 = tmp;
    col = tmp;
    if (flags & (DRAW_REFLECT | DRAW_LIGHT)) {
        if (a->faceNormals == 0) {
            Kz_modelGetNormalPolygon(a, 0);
        }
        if (a->normals == 0) {
            modelMakeVertNormals(a, 0);
        }
    }
    if ((D_80064190 & DRAW_MIX) && b != NULL && (D_80064190 & (DRAW_REFLECT | DRAW_LIGHT))) {
        if (b->faceNormals == 0) {
            Kz_modelGetNormalPolygon(b, 0);
        }
        if (b->normals == 0) {
            modelMakeVertNormals(b, 0);
        }
        D_8007E828 = b->faceNormals;
        D_8007E830 = b->normals;
    }
    D_8007E880 = a->faceNormals;
    D_8007E884 = a->normals;
    D_8007E828 = b->faceNormals;
    D_8007E830 = b->normals;
    if (D_80064190 & DRAW_MIX) {
        modelMix(a->nverts, a->nfaces, t, D_80064190);
    }
    D_80064194 = 0;
    n = *la++;
    lb++;
#define A ((PrimList *)la)
#define B ((PrimList *)lb)
    for (; n != 0; la += 2, n--, lb += 2) {
        switch (A->type) {
        case 0x24:
            modelDrawFT3(A->count, A->data, ot, u, dv, (RECT *)window, blend, col, t);
            break;
        case 0x2C:
            modelDrawFT4(A->count, A->data, ot, u, dv, (RECT *)window, blend, col, t);
            break;
        case 0x20:
            modelDrawF3(A->count, A->data, ot, blend, col, t);
            break;
        case 0x28:
            modelDrawF4(A->count, A->data, ot, blend, col, t);
            break;
        case 0x30:
            modelDrawG3(A->count, A->data, B->data, ot, blend, col, t);
            break;
        case 0x38:
            if (D_80064190 & DRAW_LINES) {
                modelDrawLines(A->count, A->data, ot, blend, col, t);
            } else {
                modelDrawG4(A->count, A->data, B->data, ot, blend, col, t);
            }
            break;
        case 0x34:
            modelDrawGT3(A->count, A->data, B->data, ot, u, dv, (RECT *)window, blend, col, t);
            break;
        case 0x3C:
            modelDrawGT4(A->count, A->data, B->data, ot, u, dv, (RECT *)window, blend, col, t);
            break;
        }
    }
#undef A
#undef B
}

/* Parts of the functions for the kinds of polygons, which follow. */

/* Put three corners on the screen; leave the polygon out if it faces the wrong way or is too near. */
#define PROJECT(v0, v1, v2) \
    gte_ldv3(v0, v1, v2); \
    gte_rtpt(); \
    gte_stflg(&flag); \
    gte_nclip(); \
    gte_stopz(&z); \
    if (!(flags & DRAW_ALL)) { \
        if (flags & DRAW_BACKS) { \
            if (z > 0) { \
                goto next; \
            } \
        } else if (z <= 0) { \
            goto next; \
        } \
    } \
    if (flag < 0) { \
        goto next; \
    }

/* Its place in the ordering table. */
#define FIND_DEPTH() \
    gte_avsz3(); \
    gte_stotz(&z); \
    z = (z >> D_800A1204) + depth; \
    if (z < 0) { \
        z = 0; \
    } \
    if (z >= 0x1000) { \
        z = 0xFFF; \
    }

/* The fourth corner. */
#define PROJECT4(v, sxy) \
    gte_ldv0(v); \
    gte_rtps(); \
    gte_stsxy(sxy);

/* DRAW_REFLECT: the picture is at (320, 256) in the VRAM. */
#define USE_PICTURE(p) \
    (p)->tpage = (((blend - 1) & 3) << 5) | 0x95; \
    (p)->clut = 0x3BC0;

#define COPY_COLOR(to, from) *(u32 *)(to) = *(u32 *)(from)

/* FAKE: takes a place on the stack. */
#define UNUSED_SLOT() { s32 y; __asm__ ("" : : "g"(y)); }

/* FT3 */
void modelDrawFT3(u16 n, ModelFT3 *f, u32 *ot, u8 du, u8 dv, RECT *window, s32 blend, s32 color, s16 t) {
    CVECTOR c;
    RECT r;
    s32 flag;
    s32 z;
    s32 fog;
    s32 semi;
    s32 depth;
    SVECTOR *normals;
    u32 flags;
    POLY_FT3 *p;
    POLY_FT3 *q;
    DR_TWIN *d;
    DR_TWIN *d2;
    SVECTOR *v;
    u32 i;

    depth = D_8007E868;
    normals = D_8007E884;
    flags = D_80064190;
    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    if (D_1F800014 + n * (sizeof(POLY_FT3) + 2 * sizeof(DR_TWIN)) > D_1F80000C) {
        return;
    }
    blend <<= 5;
    p = (POLY_FT3 *)D_1F800014;
    i = n;
    while (i != 0) {
        v = D_8007E874;
        PROJECT(&v[f->i0], &v[f->i1], &v[f->i2]);
        gte_stsxy3_ft3(p);
        if (flags & DRAW_CLIP) {
            if (p->x0 < 0 && p->x1 < 0 && p->x2 < 0) {
                goto next;
            }
            if (p->y0 < 0 && p->y1 < 0 && p->y2 < 0) {
                goto next;
            }
        }
        *(u32 *)&p->u1 = *(u32 *)f->uv1;
        *(u32 *)&p->u0 = *(u32 *)f->uv0;
        *(u16 *)&p->u2 = *(u16 *)f->uv2;
        FIND_DEPTH();
        if (flags & DRAW_REFLECT) {
            PushMatrix();
            SetRotMatrix(D_8007E86C);
            reflectUv((u16 *)&p->u0, &normals[f->i0]);
            reflectUv((u16 *)&p->u1, &normals[f->i1]);
            reflectUv((u16 *)&p->u2, &normals[f->i2]);
            USE_PICTURE(p);
            PopMatrix();
        }
        p->tpage = (p->tpage & 0xFF9F) | blend;
        colorMul(&c, (CVECTOR *)&color, &f->c);
        if (flags & DRAW_FOG) {
            gte_stdp(&fog);
            DpqColor(&c, fog, &c);
        }
        if (flags & DRAW_LIGHT) {
            if (flags & DRAW_SHINE) {
                ColorMatCol(&D_8007E880[D_80064194], &c, (CVECTOR *)&p->r0, 4);
            } else {
                NormalColorCol(&D_8007E880[D_80064194], &c, (CVECTOR *)&p->r0);
            }
        } else {
            COPY_COLOR(&p->r0, &c);
        }
        setPolyFT3(p);
        if (semi) {
            func_80011474(p, 1);
        }
        if (flags & DRAW_SCROLL) {
            p->v0 += dv;
            p->v1 += dv;
            p->v2 += dv;
            p->u0 += du;
            p->u1 += du;
            p->u2 += du;
            q = p++;
            d = (DR_TWIN *)p;
            p = (POLY_FT3 *)(d + 1);
            memset(&r, 0, sizeof(RECT));
            setTexWindow(d, &r);
            AddPrim(ot + z, d);
            AddPrim(ot + z, q);
            d2 = (DR_TWIN *)p;
            p = (POLY_FT3 *)(d2 + 1);
            setTexWindow(d2, window);
            AddPrim(ot + z, d2);
        } else {
            AddPrim(ot + z, p);
            p++;
        }
    next:
        i--;
        D_80064194++;
        f++;
    }
    D_1F800014 = (u8 *)p;
}

/* FT4 */
void modelDrawFT4(u16 n, ModelFT4 *f, u32 *ot, u8 du, u8 dv, RECT *window, s32 blend, s32 color, s16 t) {
    CVECTOR c;
    RECT r;
    s32 flag;
    s32 z;
    s32 fog;
    s32 semi;
    u32 i;
    s32 depth;
    SVECTOR *normals;
    u32 flags;
    POLY_FT4 *p;
    POLY_FT4 *q;
    DR_TWIN *d;
    DR_TWIN *d2;

    depth = D_8007E868;
    normals = D_8007E884;
    flags = D_80064190;
    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    if (D_1F800014 + n * (sizeof(POLY_FT4) + 2 * sizeof(DR_TWIN)) > D_1F80000C) {
        return;
    }
    blend <<= 5;
    p = (POLY_FT4 *)D_1F800014;
    i = n;
    while (i != 0) {
        PROJECT(&D_8007E874[f->i[0]], &D_8007E874[f->i[1]], &D_8007E874[f->i[2]]);
        gte_stsxy3_ft3(p);
        if (flags & DRAW_CLIP) {
            if (p->x0 < 0 && p->x1 < 0 && p->x2 < 0 && p->x3) {   /* a mistake: x3 is still from an old packet, y3 is not looked at */
                goto next;
            }
            if (p->y0 < 0 && p->y1 < 0 && p->y2 < 0 && p->x3) {
                goto next;
            }
        }
        *(u32 *)&p->u1 = *(u32 *)f->uv1;
        *(u32 *)&p->u0 = *(u32 *)f->uv0;
        *(u16 *)&p->u2 = *(u16 *)f->uv2;
        *(u16 *)&p->u3 = *(u16 *)f->uv3;
        FIND_DEPTH();
        PROJECT4(&D_8007E874[f->i[3]], &p->x3);
        if (flags & DRAW_REFLECT) {
            PushMatrix();
            SetRotMatrix(D_8007E86C);
            reflectUv((u16 *)&p->u0, &normals[f->i[0]]);
            reflectUv((u16 *)&p->u1, &normals[f->i[1]]);
            reflectUv((u16 *)&p->u2, &normals[f->i[2]]);
            reflectUv((u16 *)&p->u3, &normals[f->i[3]]);
            USE_PICTURE(p);
            PopMatrix();
        }
        p->tpage = (p->tpage & 0xFF9F) | blend;
        colorMul(&c, (CVECTOR *)&color, &f->c);
        if (flags & DRAW_FOG) {
            gte_stdp(&fog);
            DpqColor(&c, fog, &c);
        }
        if (flags & DRAW_LIGHT) {
            if (flags & DRAW_SHINE) {
                ColorMatCol(&D_8007E880[D_80064194], &c, (CVECTOR *)&p->r0, 4);
            } else {
                NormalColorCol(&D_8007E880[D_80064194], &c, (CVECTOR *)&p->r0);
            }
        } else {
            COPY_COLOR(&p->r0, &c);
        }
        setPolyFT4(p);
        if (semi) {
            func_80011474(p, 1);
        }
        if (flags & DRAW_SCROLL) {
            p->v0 += dv;
            p->v1 += dv;
            p->v2 += dv;
            p->v3 += dv;
            p->u0 += du;
            p->u1 += du;
            p->u2 += du;
            p->u3 += du;
            q = p++;
            d = (DR_TWIN *)p;
            p = (POLY_FT4 *)(d + 1);
            memset(&r, 0, sizeof(RECT));
            SetTexWindow(d, &r);
            addPrim(ot + z, d);
            addPrim(ot + z, q);
            d2 = (DR_TWIN *)p;
            p = (POLY_FT4 *)(d2 + 1);
            SetTexWindow(d2, window);
            addPrim(ot + z, d2);
        } else {
            AddPrim(ot + z, p);
            p++;
        }
    next:
        i--;
        UNUSED_SLOT();
        D_80064194++;
        f++;
    }
    D_1F800014 = (u8 *)p;
}

/* GT3 */
void modelDrawGT3(u16 n, ModelGT3 *f, ModelGT3 *g, u32 *ot, u8 du, u8 dv, RECT *window, s32 blend, s32 color, s16 t) {
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    RECT r;
    s32 flag;
    s32 z;
    s32 fog;
    s32 semi;
    u32 i;
    s32 depth;
    s32 partF;
    s32 partG;
    SVECTOR *normals;
    u32 flags;
    POLY_GT3 *p;
    SVECTOR *v;
    POLY_GT3 *q;
    DR_TWIN *d;
    DR_TWIN *d2;

    depth = D_8007E868;
    normals = D_8007E884;
    flags = D_80064190;
    partF = 0x1000 - t;
    partG = t;
    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    blend <<= 5;
    if (D_1F800014 + n * (sizeof(POLY_GT3) + 2 * sizeof(DR_TWIN)) > D_1F80000C) {
        return;
    }
    p = (POLY_GT3 *)D_1F800014;
    i = n;
    while (i != 0) {
        v = D_8007E874;
        PROJECT(&v[f->i0], &v[f->i1], &v[f->i2]);
        gte_stsxy3_gt3(p);
        if (flags & DRAW_CLIP) {
            if (p->x0 < 0 && p->x1 < 0 && p->x2 < 0) {
                goto next;
            }
            if (p->y0 < 0 && p->y1 < 0 && p->y2 < 0) {
                goto next;
            }
        }
        *(u32 *)&p->u1 = *(u32 *)f->uv1;
        *(u32 *)&p->u0 = *(u32 *)f->uv0;
        *(u16 *)&p->u2 = *(u16 *)f->uv2;
        FIND_DEPTH();
        if (flags & DRAW_REFLECT) {
            UNUSED_SLOT();
            PushMatrix();
            SetRotMatrix(D_8007E86C);
            reflectUv((u16 *)&p->u0, &normals[f->i0]);
            reflectUv((u16 *)&p->u1, &normals[f->i1]);
            reflectUv((u16 *)&p->u2, &normals[f->i2]);
            USE_PICTURE(p);
            PopMatrix();
        }
        p->tpage = (p->tpage & 0xFF9F) | blend;
        if ((flags & (DRAW_MIX | DRAW_MIXCOLORS)) == (DRAW_MIX | DRAW_MIXCOLORS)) {
            colorMixMul(&c0, (CVECTOR *)&color, &f->c[0], &g->c[0], partF, partG);
            colorMixMul(&c1, (CVECTOR *)&color, &f->c[1], &g->c[1], partF, partG);
            colorMixMul(&c2, (CVECTOR *)&color, &f->c[2], &g->c[2], partF, partG);
        } else {
            colorMul(&c0, (CVECTOR *)&color, &f->c[0]);
            colorMul(&c1, (CVECTOR *)&color, &f->c[1]);
            colorMul(&c2, (CVECTOR *)&color, &f->c[2]);
        }
        if (flags & DRAW_FOG) {
            gte_stdp(&fog);
            DpqColor3(&c0, &c1, &c2, fog, &c0, &c1, &c2);
        }
        if (flags & DRAW_LIGHT) {
            if (flags & DRAW_SHINE) {
                ColorMatCol(&normals[f->i0], &c0, (CVECTOR *)&p->r0, 4);
                ColorMatCol(&normals[f->i1], &c1, (CVECTOR *)&p->r1, 4);
                ColorMatCol(&normals[f->i2], &c2, (CVECTOR *)&p->r2, 4);
            } else {
                NormalColorCol(&normals[f->i0], &c0, (CVECTOR *)&p->r0);
                NormalColorCol(&normals[f->i1], &c1, (CVECTOR *)&p->r1);
                NormalColorCol(&normals[f->i2], &c2, (CVECTOR *)&p->r2);
            }
        } else {
            COPY_COLOR(&p->r0, &c0);
            COPY_COLOR(&p->r1, &c1);
            COPY_COLOR(&p->r2, &c2);
        }
        setPolyGT3(p);
        if (semi) {
            func_80011474(p, 1);
        }
        if (flags & DRAW_SCROLL) {
            p->v0 += dv;
            p->v1 += dv;
            p->v2 += dv;
            p->u0 += du;
            p->u1 += du;
            p->u2 += du;
            q = p++;
            d = (DR_TWIN *)p;
            p = (POLY_GT3 *)(d + 1);
            memset(&r, 0, sizeof(RECT));
            setTexWindow(d, &r);
            AddPrim(ot + z, d);
            AddPrim(ot + z, q);
            d2 = (DR_TWIN *)p;
            p = (POLY_GT3 *)(d2 + 1);
            setTexWindow(d2, window);
            AddPrim(ot + z, d2);
        } else {
            AddPrim(ot + z, p);
            p++;
        }
    next:
        i--;
        D_80064194++;
        f++;
        g++;
    }
    D_1F800014 = (u8 *)p;
}

/* GT4 */
void modelDrawGT4(u16 n, ModelGT4 *f, ModelGT4 *g, u32 *ot, u8 du, u8 dv, RECT *window, s32 blend, s32 color, s16 t) {
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    CVECTOR c3;
    RECT r;
    s32 flag;
    s32 z;
    s32 fog;
    s32 semi;
    u32 i;
    s32 depth;
    s32 partF;
    s32 partG;
    SVECTOR *normals;
    u32 flags;
    POLY_GT4 *p;
    SVECTOR *v;
    POLY_GT4 *q;
    DR_TWIN *d;
    DR_TWIN *d2;

    depth = D_8007E868;
    normals = D_8007E884;
    flags = D_80064190;
    partF = 0x1000 - t;
    partG = t;
    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    blend <<= 5;
    if (D_1F800014 + n * (sizeof(POLY_GT4) + 2 * sizeof(DR_TWIN)) > D_1F80000C) {
        return;
    }
    p = (POLY_GT4 *)D_1F800014;
    i = n;
    while (i != 0) {
        v = D_8007E874;
        PROJECT(&v[f->i[0]], &v[f->i[1]], &v[f->i[2]]);
        gte_stsxy3_gt3(p);
        if (flags & DRAW_CLIP) {
            if (p->x0 < 0 && p->x1 < 0 && p->x2 < 0 && p->x3) {   /* the same mistake */
                goto next;
            }
            if (p->y0 < 0 && p->y1 < 0 && p->y2 < 0 && p->x3) {
                goto next;
            }
        }
        *(u32 *)&p->u1 = *(u32 *)f->uv1;
        *(u32 *)&p->u0 = *(u32 *)f->uv0;
        *(u16 *)&p->u2 = *(u16 *)f->uv2;
        *(u16 *)&p->u3 = *(u16 *)f->uv3;
        FIND_DEPTH();
        PROJECT4(&D_8007E874[f->i[3]], &p->x3);
        if (flags & DRAW_REFLECT) {
            PushMatrix();
            SetRotMatrix(D_8007E86C);
            reflectUv((u16 *)&p->u0, &normals[f->i[0]]);
            reflectUv((u16 *)&p->u1, &normals[f->i[1]]);
            reflectUv((u16 *)&p->u2, &normals[f->i[2]]);
            reflectUv((u16 *)&p->u3, &normals[f->i[3]]);
            USE_PICTURE(p);
            PopMatrix();
        }
        p->tpage = (p->tpage & 0xFF9F) | blend;
        if ((flags & (DRAW_MIX | DRAW_MIXCOLORS)) == (DRAW_MIX | DRAW_MIXCOLORS)) {
            colorMixMul(&c0, (CVECTOR *)&color, &f->c[0], &g->c[0], partF, partG);
            colorMixMul(&c1, (CVECTOR *)&color, &f->c[1], &g->c[1], partF, partG);
            colorMixMul(&c2, (CVECTOR *)&color, &f->c[2], &g->c[2], partF, partG);
            colorMixMul(&c3, (CVECTOR *)&color, &f->c[3], &g->c[3], partF, partG);
        } else {
            colorMul(&c0, (CVECTOR *)&color, &f->c[0]);
            colorMul(&c1, (CVECTOR *)&color, &f->c[1]);
            colorMul(&c2, (CVECTOR *)&color, &f->c[2]);
            colorMul(&c3, (CVECTOR *)&color, &f->c[3]);
        }
        if (flags & DRAW_FOG) {
            gte_stdp(&fog);
            DpqColor3(&c0, &c1, &c2, fog, &c0, &c1, &c2);
            DpqColor(&c3, fog, &c3);
        }
        if (flags & DRAW_LIGHT) {
            if (flags & DRAW_SHINE) {
                ColorMatCol(&normals[f->i[0]], &c0, (CVECTOR *)&p->r0, 4);
                ColorMatCol(&normals[f->i[1]], &c1, (CVECTOR *)&p->r1, 4);
                ColorMatCol(&normals[f->i[2]], &c2, (CVECTOR *)&p->r2, 4);
                ColorMatCol(&normals[f->i[3]], &c3, (CVECTOR *)&p->r3, 4);
            } else {
                NormalColorCol(&normals[f->i[0]], &c0, (CVECTOR *)&p->r0);
                NormalColorCol(&normals[f->i[1]], &c1, (CVECTOR *)&p->r1);
                NormalColorCol(&normals[f->i[2]], &c2, (CVECTOR *)&p->r2);
                NormalColorCol(&normals[f->i[3]], &c3, (CVECTOR *)&p->r3);
            }
        } else {
            COPY_COLOR(&p->r0, &c0);
            COPY_COLOR(&p->r1, &c1);
            COPY_COLOR(&p->r2, &c2);
            COPY_COLOR(&p->r3, &c3);
        }
        setPolyGT4(p);
        if (semi) {
            func_80011474(p, 1);
        }
        if (flags & DRAW_SCROLL) {
            p->v0 += dv;
            p->v1 += dv;
            p->v2 += dv;
            p->v3 += dv;
            p->u0 += du;
            p->u1 += du;
            p->u2 += du;
            p->u3 += du;
            q = p++;
            d = (DR_TWIN *)p;
            p = (POLY_GT4 *)(d + 1);
            memset(&r, 0, sizeof(RECT));
            SetTexWindow(d, &r);
            addPrim(ot + z, d);
            addPrim(ot + z, q);
            d2 = (DR_TWIN *)p;
            p = (POLY_GT4 *)(d2 + 1);
            SetTexWindow(d2, window);
            addPrim(ot + z, d2);
        } else {
            AddPrim(ot + z, p);
            p++;
        }
    next:
        i--;
        D_80064194++;
        f++;
        g++;
    }
    UNUSED_SLOT();
    D_1F800014 = (u8 *)p;
}

/* What follows a polygon without a texture: the packet that says how to blend it. */
#define ADD_BLEND_MODE() \
    if (blend && !(flags & DRAW_REFLECT)) { \
        d = (DR_TPAGE *)p; \
        p += sizeof(DR_TPAGE); \
        setDrawTPage(d, 0, 1, getTPage(0, blend, 0, 0)); \
        AddPrim(ot + z, d); \
    }

extern CVECTOR D_800624F0;

/* F3; with DRAW_REFLECT it becomes an FT3. */
void modelDrawF3(u16 n, ModelF3 *f, u32 *ot, s32 blend, s32 color, s16 t) {
    CVECTOR c;
    CVECTOR tint;
    s32 flag;
    s32 z;
    s32 fog;
    s32 semi;
    s32 depth;
    SVECTOR *normals;
    u32 flags;
    u8 *p;
    SVECTOR *v;
    u32 i;
    DR_TPAGE *d;

    depth = D_8007E868;
    normals = D_8007E884;
    flags = D_80064190;
    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    if (D_1F800014 + n * sizeof(POLY_FT3) > D_1F80000C) {
        return;
    }
    p = D_1F800014;
    i = n;
    while (i != 0) {
        v = D_8007E874;
        PROJECT(&v[f->i[0]], &v[f->i[1]], &v[f->i[2]]);
        FIND_DEPTH();
        colorMul(&c, (CVECTOR *)&color, &f->c);
        if (flags & DRAW_FOG) {
            tint = D_800624F0;
            gte_stdp(&fog);
            DpqColor(&tint, fog, &tint);
            colorMulClamp(&c, &c, &tint);
        }
        if (flags & DRAW_REFLECT) {
#define P ((POLY_FT3 *)p)
            gte_stsxy3_ft3(p);
            PushMatrix();
            SetRotMatrix(D_8007E86C);
            reflectUv((u16 *)&P->u0, &normals[f->i[0]]);
            reflectUv((u16 *)&P->u1, &normals[f->i[1]]);
            reflectUv((u16 *)&P->u2, &normals[f->i[2]]);
            USE_PICTURE(P);
            PopMatrix();
            if (flags & DRAW_LIGHT) {
                if (flags & DRAW_SHINE) {
                    ColorMatCol(&D_8007E880[D_80064194], &c, (CVECTOR *)&P->r0, 4);
                } else {
                    NormalColorCol(&D_8007E880[D_80064194], &c, (CVECTOR *)&P->r0);
                }
            } else {
                COPY_COLOR(&P->r0, &c);
            }
            setPolyFT3(P);
            if (semi) {
                func_80011474(p, 1);
            }
            AddPrim(ot + z, p);
            p += sizeof(POLY_FT3);
#undef P
        } else {
#define P ((POLY_F3 *)p)
            gte_stsxy3_f3(p);
            if (flags & DRAW_LIGHT) {
                if (flags & DRAW_SHINE) {
                    ColorMatCol(&D_8007E880[D_80064194], &c, (CVECTOR *)&P->r0, 4);
                } else {
                    NormalColorCol(&D_8007E880[D_80064194], &c, (CVECTOR *)&P->r0);
                }
            } else {
                COPY_COLOR(&P->r0, &c);
            }
            setPolyF3(P);
            if (semi) {
                func_80011474(p, 1);
            }
            AddPrim(ot + z, p);
            p += sizeof(POLY_F3);
            ADD_BLEND_MODE();
#undef P
        }
    next:
        i--;
        D_80064194++;
        f++;
    }
    D_1F800014 = p;
}

/* F4 */
void modelDrawF4(u16 n, ModelF4 *f, u32 *ot, s32 blend, s32 color, s16 t) {
    CVECTOR c;
    CVECTOR tint;
    s32 flag;
    s32 z;
    s32 fog;
    s32 semi;
    s32 depth;
    SVECTOR *normals;
    u32 flags;
    u8 *p;
    SVECTOR *v;
    u32 i;
    DR_TPAGE *d;

    depth = D_8007E868;
    normals = D_8007E884;
    flags = D_80064190;
    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    if (D_1F800014 + n * sizeof(POLY_FT4) > D_1F80000C) {
        return;
    }
    p = D_1F800014;
    i = n;
    while (i != 0) {
        v = D_8007E874;
        PROJECT(&v[f->i[0]], &v[f->i[1]], &v[f->i[2]]);
        FIND_DEPTH();
        colorMul(&c, (CVECTOR *)&color, &f->c);
        if (flags & DRAW_FOG) {
            tint = D_800624F0;
            gte_stdp(&fog);
            DpqColor(&tint, fog, &tint);
            colorMulClamp(&c, &c, &tint);
        }
        if (flags & DRAW_REFLECT) {
#define P ((POLY_FT4 *)p)
            UNUSED_SLOT();
            gte_stsxy3_ft3(p);
            PROJECT4(&D_8007E874[f->i[3]], &P->x3);
            PushMatrix();
            SetRotMatrix(D_8007E86C);
            reflectUv((u16 *)&P->u0, &normals[f->i[0]]);
            reflectUv((u16 *)&P->u1, &normals[f->i[1]]);
            reflectUv((u16 *)&P->u2, &normals[f->i[2]]);
            reflectUv((u16 *)&P->u3, &normals[f->i[3]]);
            USE_PICTURE(P);
            PopMatrix();
            if (flags & DRAW_LIGHT) {
                if (flags & DRAW_SHINE) {
                    ColorMatCol(&D_8007E880[D_80064194], &c, (CVECTOR *)&P->r0, 4);
                } else {
                    NormalColorCol(&D_8007E880[D_80064194], &c, (CVECTOR *)&P->r0);
                }
            } else {
                COPY_COLOR(&P->r0, &c);
            }
            setPolyFT4(P);
            if (semi) {
                func_80011474(p, 1);
            }
            AddPrim(ot + z, p);
            p += sizeof(POLY_FT4);
#undef P
        } else {
#define P ((POLY_F4 *)p)
            gte_stsxy3_f3(p);
            PROJECT4(&D_8007E874[f->i[3]], &P->x3);
            if (flags & DRAW_LIGHT) {
                if (flags & DRAW_SHINE) {
                    ColorMatCol(&D_8007E880[D_80064194], &c, (CVECTOR *)&P->r0, 4);
                } else {
                    NormalColorCol(&D_8007E880[D_80064194], &c, (CVECTOR *)&P->r0);
                }
            } else {
                COPY_COLOR(&P->r0, &c);
            }
            setPolyF4(P);
            if (semi) {
                func_80011474(p, 1);
            }
            AddPrim(ot + z, p);
            p += sizeof(POLY_F4);
            ADD_BLEND_MODE();
#undef P
        }
    next:
        i--;
        D_80064194++;
        f++;
    }
    D_1F800014 = p;
}

/* The color that fog changes for polygons without a texture. */
RODATA CVECTOR D_800624F0 = { 0x80, 0x80, 0x80 };

/* DRAW_LINES: a G4 is a line between the first two of its corners whose color is not black. */
void modelDrawLines(u16 n, ModelG4 *f, u32 *ot, s32 blend, u32 color, s16 t) {
    s32 ends[4];
    CVECTOR white = { 0xFF, 0xFF, 0xFF, 0 };
    CVECTOR c = { 0x80, 0x80, 0x80, 0 };
    s32 dp, flag;
    s32 semi;
    s32 depth = D_8007E868;
    LINE_G4 *p;
    s32 unused;
    s32 i, z;
    s32 *first;

    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    p = (LINE_G4 *)D_1F800014;
    i = n;
    if (i != 0) {
        first = ends;
        do {
            s32 *end = first;
            s32 m = 0;

            if (f->c[0].r != 0) {
                ends[0] = f->i[0];
                end++;
                m++;
            }
            if (f->c[1].r != 0) {
                *end = f->i[1];
                end++;
                m++;
            }
            if (f->c[2].r != 0) {
                *end = f->i[2];
                end++;
                m++;
            }
            if (f->c[3].r != 0) {
                *end = f->i[3];
                end++;
                m++;
            }
            if (m >= 2) {
                z = (RotTransPers(&D_8007E874[ends[0]], (s32 *)&p->x0, &dp, &flag) + RotTransPers(&D_8007E874[ends[1]], (s32 *)&p->x1, &dp, &flag)) >> 1;
                z >>= D_800A1204;
                colorMul(&c, (CVECTOR *)&color, &white);
                z += depth;
                p->r0 = c.r;
                p->g0 = c.g;
                p->b0 = c.b;
                p->r1 = c.r;
                p->g1 = c.g;
                p->b1 = c.b;
                setLineG2(p);
                AddPrim(ot + z, p);
                if (semi != 0) {
                    func_80011474(p, 1);
                }
                p++;
                if (blend != 0) {
                    DR_TPAGE *d = (DR_TPAGE *)p;

                    p = (LINE_G4 *)(d + 1);
                    setDrawTPage(d, 0, 1, getTPage(0, blend, 0, 0));
                    AddPrim(ot + z, d);
                }
            }
            __asm__ ("" : : "g"(unused)); /* FAKE: unused stack slot */
            i--;
            f++;
            D_80064194++;
        } while (i != 0);
    }
    D_1F800014 = (u8 *)p;
}

/* G3; with DRAW_REFLECT it becomes a GT3. */
void modelDrawG3(u16 n, ModelG3 *f, ModelG3 *g, u32 *ot, s32 blend, s32 color, s16 t) {
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    CVECTOR tint;
    s32 flag;
    s32 z;
    s32 fog;
    s32 semi;
    u32 i;
    s32 depth;
    s32 partF;
    s32 partG;
    SVECTOR *normals;
    u32 flags;
    u8 *p;
    SVECTOR *v;
    DR_TPAGE *d;

    depth = D_8007E868;
    normals = D_8007E884;
    flags = D_80064190;
    partF = 0x1000 - t;
    partG = t;
    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    if (D_1F800014 + n * (sizeof(POLY_G3) + sizeof(DR_TPAGE)) > D_1F80000C) {
        return;
    }
    p = D_1F800014;
    i = n;
    while (i != 0) {
        UNUSED_SLOT();
        v = D_8007E874;
        PROJECT(&v[f->i[0]], &v[f->i[1]], &v[f->i[2]]);
        FIND_DEPTH();
        if ((flags & (DRAW_MIX | DRAW_MIXCOLORS)) == (DRAW_MIX | DRAW_MIXCOLORS)) {
            colorMixMul(&c0, (CVECTOR *)&color, &f->c[0], &g->c[0], partF, partG);
            colorMixMul(&c1, (CVECTOR *)&color, &f->c[1], &g->c[1], partF, partG);
            colorMixMul(&c2, (CVECTOR *)&color, &f->c[2], &g->c[2], partF, partG);
        } else {
            colorMul(&c0, (CVECTOR *)&color, &f->c[0]);
            colorMul(&c1, (CVECTOR *)&color, &f->c[1]);
            colorMul(&c2, (CVECTOR *)&color, &f->c[2]);
        }
        if (flags & DRAW_FOG) {
            tint = D_800624F0;
            gte_stdp(&fog);
            DpqColor(&tint, fog, &tint);
            colorMulClamp(&c0, &c0, &tint);
            colorMulClamp(&c1, &c1, &tint);
            colorMulClamp(&c2, &c2, &tint);
        }
        if (flags & DRAW_REFLECT) {
#define P ((POLY_GT3 *)p)
            gte_stsxy3_gt3(p);
            PushMatrix();
            SetRotMatrix(D_8007E86C);
            reflectUv((u16 *)&P->u0, &normals[f->i[0]]);
            reflectUv((u16 *)&P->u1, &normals[f->i[1]]);
            reflectUv((u16 *)&P->u2, &normals[f->i[2]]);
            USE_PICTURE(P);
            PopMatrix();
            if (flags & DRAW_LIGHT) {
                if (flags & DRAW_SHINE) {
                    ColorMatCol(&normals[f->i[0]], &c0, (CVECTOR *)&P->r0, 4);
                    ColorMatCol(&normals[f->i[1]], &c1, (CVECTOR *)&P->r1, 4);
                    ColorMatCol(&normals[f->i[2]], &c2, (CVECTOR *)&P->r2, 4);
                } else {
                    NormalColorCol(&normals[f->i[0]], &c0, (CVECTOR *)&P->r0);
                    NormalColorCol(&normals[f->i[1]], &c1, (CVECTOR *)&P->r1);
                    NormalColorCol(&normals[f->i[2]], &c2, (CVECTOR *)&P->r2);
                }
            } else {
                COPY_COLOR(&P->r0, &c0);
                COPY_COLOR(&P->r1, &c1);
                COPY_COLOR(&P->r2, &c2);
            }
            setPolyGT3(P);
            if (semi) {
                func_80011474(p, 1);
            }
            AddPrim(ot + z, p);
            p += sizeof(POLY_GT3);
#undef P
        } else {
#define P ((POLY_G3 *)p)
            gte_stsxy3_ft3(p);
            if (flags & DRAW_LIGHT) {
                if (flags & DRAW_SHINE) {
                    ColorMatCol(&normals[f->i[0]], &c0, (CVECTOR *)&P->r0, 4);
                    ColorMatCol(&normals[f->i[1]], &c1, (CVECTOR *)&P->r1, 4);
                    ColorMatCol(&normals[f->i[2]], &c2, (CVECTOR *)&P->r2, 4);
                } else {
                    NormalColorCol(&normals[f->i[0]], &c0, (CVECTOR *)&P->r0);
                    NormalColorCol(&normals[f->i[1]], &c1, (CVECTOR *)&P->r1);
                    NormalColorCol(&normals[f->i[2]], &c2, (CVECTOR *)&P->r2);
                }
            } else {
                COPY_COLOR(&P->r0, &c0);
                COPY_COLOR(&P->r1, &c1);
                COPY_COLOR(&P->r2, &c2);
            }
            setPolyG3(P);
            if (semi) {
                func_80011474(p, 1);
            }
            AddPrim(ot + z, p);
            p += sizeof(POLY_G3);
            ADD_BLEND_MODE();
#undef P
        }
    next:
        i--;
        D_80064194++;
        f++;
        g++;
    }
    D_1F800014 = p;
}

/* G4 */
void modelDrawG4(u16 n, ModelG4 *f, ModelG4 *g, u32 *ot, s32 blend, s32 color, s16 t) {
    CVECTOR c0;
    CVECTOR c1;
    CVECTOR c2;
    CVECTOR c3;
    CVECTOR tint;
    s32 flag;
    s32 z;
    s32 fog;
    s32 semi;
    u32 i;
    s32 depth;
    s32 partF;
    s32 partG;
    SVECTOR *normals;
    u32 flags;
    u8 *p;
    SVECTOR *v;
    DR_TPAGE *d;

    depth = D_8007E868;
    normals = D_8007E884;
    flags = D_80064190;
    partF = 0x1000 - t;
    partG = t;
    if (blend > 0) {
        semi = 1;
        blend--;
    } else {
        semi = 0;
    }
    if (D_1F800014 + n * (sizeof(POLY_G4) + sizeof(DR_TPAGE)) > D_1F80000C) {
        return;
    }
    p = D_1F800014;
    i = n;
    while (i != 0) {
        UNUSED_SLOT();
        v = D_8007E874;
        PROJECT(&v[f->i[0]], &v[f->i[1]], &v[f->i[2]]);
        FIND_DEPTH();
        if ((flags & (DRAW_MIX | DRAW_MIXCOLORS)) == (DRAW_MIX | DRAW_MIXCOLORS)) {
            colorMixMul(&c0, (CVECTOR *)&color, &f->c[0], &g->c[0], partF, partG);
            colorMixMul(&c1, (CVECTOR *)&color, &f->c[1], &g->c[1], partF, partG);
            colorMixMul(&c2, (CVECTOR *)&color, &f->c[2], &g->c[2], partF, partG);
            colorMixMul(&c3, (CVECTOR *)&color, &f->c[3], &g->c[3], partF, partG);
        } else {
            colorMul(&c0, (CVECTOR *)&color, &f->c[0]);
            colorMul(&c1, (CVECTOR *)&color, &f->c[1]);
            colorMul(&c2, (CVECTOR *)&color, &f->c[2]);
            colorMul(&c3, (CVECTOR *)&color, &f->c[3]);
        }
        if (flags & DRAW_FOG) {
            tint = D_800624F0;
            gte_stdp(&fog);
            DpqColor(&tint, fog, &tint);
            colorMulClamp(&c0, &c0, &tint);
            colorMulClamp(&c1, &c1, &tint);
            colorMulClamp(&c2, &c2, &tint);
            colorMulClamp(&c3, &c3, &tint);
        }
        if (flags & DRAW_REFLECT) {
#define P ((POLY_GT4 *)p)
            gte_stsxy3_gt3(p);
            PROJECT4(&D_8007E874[f->i[3]], &P->x3);
            PushMatrix();
            SetRotMatrix(D_8007E86C);
            reflectUv((u16 *)&P->u0, &normals[f->i[0]]);
            reflectUv((u16 *)&P->u1, &normals[f->i[1]]);
            reflectUv((u16 *)&P->u2, &normals[f->i[2]]);
            reflectUv((u16 *)&P->u3, &normals[f->i[3]]);
            USE_PICTURE(P);
            PopMatrix();
            if (flags & DRAW_LIGHT) {
                if (flags & DRAW_SHINE) {
                    ColorMatCol(&normals[f->i[0]], &c0, (CVECTOR *)&P->r0, 4);
                    ColorMatCol(&normals[f->i[1]], &c1, (CVECTOR *)&P->r1, 4);
                    ColorMatCol(&normals[f->i[2]], &c2, (CVECTOR *)&P->r2, 4);
                    ColorMatCol(&normals[f->i[3]], &c3, (CVECTOR *)&P->r3, 4);
                } else {
                    NormalColorCol(&normals[f->i[0]], &c0, (CVECTOR *)&P->r0);
                    NormalColorCol(&normals[f->i[1]], &c1, (CVECTOR *)&P->r1);
                    NormalColorCol(&normals[f->i[2]], &c2, (CVECTOR *)&P->r2);
                    NormalColorCol(&normals[f->i[3]], &c3, (CVECTOR *)&P->r3);
                }
            } else {
                COPY_COLOR(&P->r0, &c0);
                COPY_COLOR(&P->r1, &c1);
                COPY_COLOR(&P->r2, &c2);
                COPY_COLOR(&P->r3, &c3);
            }
            setPolyGT4(P);
            if (semi) {
                func_80011474(p, 1);
            }
            AddPrim(ot + z, p);
            p += sizeof(POLY_GT4);
#undef P
        } else {
#define P ((POLY_G4 *)p)
            gte_stsxy3_ft3(p);
            PROJECT4(&D_8007E874[f->i[3]], &P->x3);
            if (flags & DRAW_LIGHT) {
                if (flags & DRAW_SHINE) {
                    ColorMatCol(&normals[f->i[0]], &c0, (CVECTOR *)&P->r0, 4);
                    ColorMatCol(&normals[f->i[1]], &c1, (CVECTOR *)&P->r1, 4);
                    ColorMatCol(&normals[f->i[2]], &c2, (CVECTOR *)&P->r2, 4);
                    ColorMatCol(&normals[f->i[3]], &c3, (CVECTOR *)&P->r3, 4);
                } else {
                    NormalColorCol(&normals[f->i[0]], &c0, (CVECTOR *)&P->r0);
                    NormalColorCol(&normals[f->i[1]], &c1, (CVECTOR *)&P->r1);
                    NormalColorCol(&normals[f->i[2]], &c2, (CVECTOR *)&P->r2);
                    NormalColorCol(&normals[f->i[3]], &c3, (CVECTOR *)&P->r3);
                }
            } else {
                COPY_COLOR(&P->r0, &c0);
                COPY_COLOR(&P->r1, &c1);
                COPY_COLOR(&P->r2, &c2);
                COPY_COLOR(&P->r3, &c3);
            }
            setPolyG4(P);
            if (semi) {
                func_80011474(p, 1);
            }
            AddPrim(ot + z, p);
            p += sizeof(POLY_G4);
            ADD_BLEND_MODE();
#undef P
        }
    next:
        i--;
        D_80064194++;
        f++;
        g++;
    }
    D_1F800014 = p;
}

/* Lens flare: count images on the line from a light through the middle of the screen, and light all
 * over it, the more the nearer the light is to the middle. */
void lensFlareDraw(u16 *images, SVECTOR *pos, u32 *ot, u32 color) {
    s32 sxy, dp, flag;
    s32 n, x, y, dx, dy, stepX, stepY, i;
    s32 r, g, b, d, rest, max;
    POLY_F4 *p;
    DR_TPAGE *q;

    n = images[1];
    SetRotMatrix(D_8007ED6C);
    SetTransMatrix(D_8007ED6C);
    RotTransPers(pos, &sxy, &dp, &flag);
    y = sxy >> 16;
    x = sxy & 0xFFFF;
    if (x >= 0 && y >= 0 && x <= 320 && y <= 224) {
        dx = 320 - x - x;
        dy = 224 - y - y;
        stepX = (dx << 12) / n;
        x <<= 12;
        stepY = (dy << 12) / n;
        y <<= 12;
        for (i = 0; i < n; i++) {
            SetRotMatrix(D_8007ED6C);
            SetTransMatrix(D_8007ED6C);
            func_8004257C((s16)(x >> 12), (s16)(y >> 12), images, i + 1, ot + 1, 2, 0x808080);
            x += stepX;
            y += stepY;
        }
        color &= 0xFFFFFF;
        if (color != 0) {
            d = dx * dx + dy * dy;
            max = 320 * 320 + 224 * 224;
            {
                u8 *next = D_1F800014;

                p = (POLY_F4 *)next;
                D_1F800014 = next + sizeof(POLY_F4);
            }
            b = color >> 16;
            g = (color >> 8) & 0xFF;
            r = color & 0xFF;
            rest = max - d;
            if (r != 0) {
                r = max / r;
                r = rest / r;
            }
            if (g != 0) {
                g = max / g;
                g = rest / g;
            }
            if (b != 0) {
                b = max / b;
                b = rest / b;
            }
            setPolyF4(p);
            setRGB0(p, r, g, b);
            setXY4(p, 0, 0, 320, 0, 0, 224, 320, 224);
            func_80011474(p, 1);
            AddPrim(ot, p);
            q = (DR_TPAGE *)D_1F800014;
            D_1F800014 = (u8 *)(q + 1);
            setDrawTPage(q, 0, 1, getTPage(0, 1, 0, 0));
            AddPrim(ot, q);
        }
    }
}

/* Draw characters without the changes that bits 0x20 and 0x40 of their flags stand for, ... */
void actorPlainOn(void) {
    D_80064198 = 1;
}

/* ... with them. */
void actorPlainOff(void) {
    D_80064198 = 0;
}

/* Another texture for the parts of characters whose color has bit 0x80, or their own. */
void actorTextureSet(s32 tpage, s32 clut) {
    D_8007E89C = tpage;
    D_8007E894 = clut;
    D_8006419C = 1;
}

/* ... their own again. */
void actorTextureReset(void) {
    D_8006419C = 0;
}

/* Draw a character and print how long each half took. */
void actorDrawTimed(Actor *actor, u32 *ot) {
    s32 t, u;

    D_800641A0 = (D_800641A0 + 0x32) & 0xFFF;
    actorBoneMatrices(actor);
    actorWorldMatrices(actor);
    t = VSync(1);
    actorSkin(actor, D_800A123C, D_800A1240);
    t = VSync(1) - t;
    u = VSync(1);
    SetRotMatrix(D_800A1274);
    SetTransMatrix(D_800A1274);
    actorDrawParts(actor, ot);
    u = VSync(1) - u;
    dbgPrintf("vertex tras = %d\n", t);
    dbgPrintf("draw = %d\n", u);
}

/* Set the colors, texture and flags for the drawing in assembly. */
#define SET_MATERIAL(a) \
    D_8007E888 = D_800A1244; \
    D_8007E88C.r = D_8007E888.r * a->color.r / 128; \
    D_8007E88C.g = D_8007E888.g * a->color.g / 128; \
    D_8007E88C.b = D_8007E888.b * a->color.b / 128; \
    D_8007E890.r = D_8007E888.r * a->waterColor.r / 128; \
    D_8007E890.g = D_8007E888.g * a->waterColor.g / 128; \
    D_8007E890.b = D_8007E888.b * a->waterColor.b / 128; \
    D_8007E888.r = D_8007E890.r; \
    D_8007E888.g = D_8007E890.g; \
    D_8007E888.b = D_8007E890.b; \
    D_8007E8A0 = (a->water << 16) | (u16)a->waterDepth; \
    if ((D_8007E888.cd & 0x80) && D_8006419C != 0) { \
        D_8007E8A4 = D_8007E89C; \
        D_8007E898 = D_8007E894 << 16; \
    } else { \
        D_8007E898 = a->clut << 16; \
        D_8007E8A4 = a->tpage; \
    } \
    if (!(a->flags & 2)) { \
        D_8007E8A4 &= ~0x60; \
        D_8007E8A4 |= (D_8007E888.cd & 0xC) << 3;   /* the way to blend */ \
    } \
    D_8007E888.cd &= 0xF2; \
    D_8007E8A4 <<= 16; \
    if (a->flags & 2) { \
        D_8007E888.cd |= 2; \
    } \
    if (a->flags & 0x100) { \
        D_8007E888.cd |= 1; \
    } \
    if (a->flags & 0x20) { \
        D_8007E888.cd |= 0x20; \
    } \
    if (a->flags & 0x40) { \
        D_8007E888.cd |= 0x40; \
    } \
    if (a->flags & 0x80) { \
        D_8007E888.cd |= 0x80; \
    } \
    if ((void *)a->draw == (void *)fighterDraw) { \
        D_8007E888.cd |= 4; \
    } \
    if (D_80064198 != 0) { \
        D_8007E888.cd &= 0x9F; \
    }

/* The FT3 of a character. */
void actorDrawFT3(Actor *actor, void *prims, s16 count, u32 *ot) {
    s32 n, k;

    if (D_800A1244.cd & 1) {
        return;
    }
    SET_MATERIAL(actor);
    n = 1;
    D_8007E890.cd = D_8007E88C.cd = (D_8007E888.cd & 2) | 0x34;
    if (D_8007E888.cd & 0x40) {
        n = 2;
    }
    {
        s32 size;

        k = count;
        size = n * sizeof(POLY_GT3);
        if (D_1F800014 + k * size <= D_1F80000C) {
            if (D_8006B479 == 0 || D_8006B479 == 2) {
                func_800DE330(count, prims, ot);
            } else {
                func_800A8798(count, prims, ot);
            }
        }
    }
}

/* The FT4. */
void actorDrawFT4(Actor *actor, void *prims, s16 count, u32 *ot) {
    s32 n, k;

    if (D_800A1244.cd & 1) {
        return;
    }
    SET_MATERIAL(actor);
    n = 1;
    D_8007E890.cd = D_8007E88C.cd = (D_8007E888.cd & 2) | 0x3C;
    if (D_8007E888.cd & 0x40) {
        n = 2;
    }
    {
        s32 size;

        k = count;
        size = n * sizeof(POLY_GT4);
        if (D_1F800014 + k * size <= D_1F80000C) {
            if (D_8006B479 == 0 || D_8006B479 == 2) {
                func_800DEA18(count, prims, ot);
            } else {
                func_800A8D98(count, prims, ot);
            }
        }
    }
}

/* Draw all parts of a character. */
void actorDrawParts(Actor *actor, u32 *ot) {
    PrimList *p;
    s32 i, j, m;
    s32 n = *actor->model->meshes;

    actor->flags |= 0x100;
    for (i = 0; i < n; i++) {
        actor->colors[i].r = 0x80;
        actor->colors[i].g = 0x80;
        actor->colors[i].b = 0x80;
        actor->colors[i].cd = (actor->colors[i].cd & 0x10) | 4;
        D_800A1244 = actor->colors[i];
        actorMeshPrims(actor, i, &p);
        m = *(s32 *)p;
        p = (PrimList *)((s32 *)p + 1);
        for (j = 0; j < m; j++) {
            switch ((s16)p->type) {
            case 0x24:
                actorDrawFT3(actor, p->data, p->count, ot);
                break;
            case 0x2C:
                actorDrawFT4(actor, p->data, p->count, ot);
                break;
            }
            p++;
        }
    }
}

/* Move the vertices of a character with its bones. */
void actorSkin(void) {
    if (D_8006B479 == 0 || D_8006B479 == 2) {
        ((void (*)(void))actorSkinField)();
    } else {
        ((void (*)(void))actorSkinBattle)();
    }
}

/* Turn a normal; it stays between min and max, and is stored without the low bits. */
#define TURN_NORMAL(step, min, max, shift) \
    c = *normal; \
    s.vx = c.vx << 5; \
    s.vy = c.vy << 5; \
    s.vz = c.vz << 5; \
    gte_ldv0(&s); \
    gte_rtv0(); \
    gte_stsv(&s); \
    if (s.vx > max) s.vx = max; \
    if (s.vx < min) s.vx = min; \
    if (s.vy > max) s.vy = max; \
    if (s.vy < min) s.vy = min; \
    if (s.vz > max) s.vz = max; \
    if (s.vz < min) s.vz = min; \
    normal += step; \
    c.vx = s.vx >> shift; \
    c.vy = s.vy >> shift; \
    c.vz = s.vz >> shift; \
    *normals++ = c;

/* For each part of the model first the vertices that belong to one bone, then those between two. */
#define TURN_MODEL(min, max, shift) \
    SVECTOR pad;   /* FAKE: for the size of the stack, pad2 too */ \
    ByteVector c; \
    SVECTOR s, a, b, pad2[2]; \
    MATRIX m0, m1; \
    s32 *p = actor->model->meshes; \
    s32 n = *p++; \
    Bone *bones = actor->bones; \
    s32 *q; \
    SkinPart *part; \
    ByteVector *normal; \
    SVECTOR *vert; \
    MATRIX *m; \
    s32 cnt, k, j, first, second, partFirst, partSecond; \
    \
    for (n = n - 1; n != -1; n--) { \
        part = (SkinPart *)*p++; \
        normal = part->normals; \
        cnt = part->nruns; \
        vert = part->verts; \
        q = part->runs; \
        for (cnt--; cnt != -1; cnt--) { \
            k = *q++; \
            m = &bones[k >> 16].world; \
            k &= 0xFFFF; \
            SetRotMatrix(m); \
            SetTransMatrix(m); \
            do { \
                TURN_NORMAL(1, min, max, shift); \
                gte_ldv0(vert); \
                gte_rt(); \
                vert++; \
                gte_stsv(dst); \
                dst++; \
            } while (--k != 0); \
        } \
        cnt = *q++; \
        vert = (SVECTOR *)*q++; \
        for (cnt--; cnt != -1; cnt--) { \
            j = *q++; \
            first = *q++; \
            second = *q++; \
            partFirst = first >> 16; \
            first &= 0xFFFF; \
            partSecond = second >> 16; \
            second &= 0xFFFF; \
            m0 = bones[second].world; \
            m1 = bones[first].world; \
            do { \
                gte_SetRotMatrix(&m0); \
                gte_SetTransMatrix(&m0); \
                TURN_NORMAL(2, min, max, shift); \
                gte_ldv0(vert); \
                gte_rt(); \
                vert++; \
                gte_stsv(&a); \
                gte_SetRotMatrix(&m1); \
                gte_SetTransMatrix(&m1); \
                gte_ldv0(vert); \
                gte_rt(); \
                vert++; \
                gte_stsv(&b); \
                LoadAverageShort12(&a, &b, partSecond, partFirst, dst); \
                dst++; \
            } while (--j != 0); \
        } \
    }

/* In battle; the normals are as long as those in the file. */
void actorSkinBattle(Actor *actor, SVECTOR *dst, ByteVector *normals) {
    TURN_MODEL(-0xFFF, 0xFFF, 5);
}

/* In the field and the menu: they are eight times as long, but each part is at most what 1/8 was. */
void actorSkinField(Actor *actor, SVECTOR *dst, ByteVector *normals) {
    TURN_MODEL(-0x200, 0x1FF, 2);
}

/* Set a light. (A mistake: without pos it is turned off, but then read from address 0 all the same.) */
void lightSet(s32 i, VECTOR *pos, CVECTOR *color, s32 arg3, s32 arg4) {
    if (i < 3) {
        if (pos == NULL) {
            lightOff(i);
        }
        D_8007E8A8[i].pos = *pos;
        D_8007E8A8[i].color = *color;
        D_8007E8A8[i].w14 = arg3;
        D_8007E8A8[i].w18 = arg4;
    }
}

/* Turn one off. */
void lightOff(s32 i) {
    if (i < 3) {
        D_8007E8A8[i].w14 = 0;
    }
}

/* Row i of the light matrix: from p to light i, as long as it is bright there. */
#define LIGHT_ROW() \
    s32 n, unused, v; \
    \
    d.vx = D_8007E8A8[i].pos.vx - p->vx; \
    d.vy = D_8007E8A8[i].pos.vy - p->vy; \
    d.vz = D_8007E8A8[i].pos.vz - p->vz; \
    n = SquareRoot0(d.vx * d.vx + d.vy * d.vy + d.vz * d.vz); \
    VectorNormalSS(&d, &d); \
    if (D_8006B479 == 0) { \
        v = D_8007E8A8[i].w14 - (n * (D_8007E8A8[i].w18 << 3) >> 12); \
    } else { \
        v = D_8007E8A8[i].w14 - (n * D_8007E8A8[i].w18 >> 12); \
    } \
    if (v < 0) { \
        v = 0; \
    } \
    if (v > 0x7FFF) { \
        v = 0x7FFF; \
    } \
    d.vx = d.vx * v >> 12; \
    d.vy = d.vy * v >> 12; \
    d.vz = d.vz * v >> 12; \
    if (reverse != 0) { \
        light.m[i][0] = -d.vx; \
        light.m[i][1] = -d.vy; \
        light.m[i][2] = -d.vz; \
    } else { \
        light.m[i][0] = d.vx; \
        light.m[i][1] = d.vy; \
        light.m[i][2] = d.vz; \
    }

/* Light something at p with the three lights. */
void lightsApply(SVECTOR *p, s32 reverse) {
    MATRIX light, color;
    SVECTOR d;
    s32 i;

    memset(&light, 0, sizeof(MATRIX));
    memset(&color, 0, sizeof(MATRIX));
    for (i = 0; i < 3; i++) {
        LIGHT_ROW();
        color.m[0][i] = D_8007E8A8[i].color.r << 4;
        color.m[1][i] = D_8007E8A8[i].color.g << 4;
        color.m[2][i] = D_8007E8A8[i].color.b << 4;
    }
    SetLightMatrix(&light);
    SetColorMatrix(&color);
}

/* The same for something that m turns. (A mistake: the first rows are turned more than once.) */
void lightsApplyTurned(SVECTOR *p, MATRIX *m, s32 reverse) {
    MATRIX light, color;
    SVECTOR d;
    s32 i;

    memset(&light, 0, sizeof(MATRIX));
    memset(&color, 0, sizeof(MATRIX));
    for (i = 0; i < 3; i++) {
        LIGHT_ROW();
        PushMatrix();
        MulMatrix(&light, m);
        PopMatrix();
        color.m[0][i] = D_8007E8A8[i].color.r << 4;
        color.m[1][i] = D_8007E8A8[i].color.g << 4;
        color.m[2][i] = D_8007E8A8[i].color.b << 4;
    }
    SetLightMatrix(&light);
    SetColorMatrix(&color);
}

/* Drawing was stopped at p and goes on in ot. If p is a polygon with a texture window (DRAW_SCROLL),
 * the window has to be set again: its packet is the second one behind the polygon. */
void drawContinueWindow(u32 *ot, s32 rest) {
    u32 *p = (u32 *)rest;

    if ((p[0] & 0xFFFFFF) != 0xFFFFFF && p != 0) {
        DR_TWIN *window;
        u8 *q;
        RECT r;
        u32 *poly;

        r.x = 0;
        r.y = 0;
        r.w = 256;
        r.h = 256;
        poly = (u32 *)((u32)p | 0x80000000);
        q = (u8 *)poly + (((P_TAG *)poly)->len * 4 + 4);
        window = (DR_TWIN *)(q + sizeof(DR_TWIN));
        if ((window->code[0] & 0xFF000000) == 0xE2000000 && (u32 *)((*(u32 *)window & 0xFFFFFF) | 0x80000000) == poly) {
            setlen(&D_8007E900, 2);
            D_8007E900.code[0] = 0xE2000000;
            D_8007E900.code[1] = 0;
            D_8007E900.code[0] = window->code[0];
            AddPrim(ot, &D_8007E900);
        }
    }
}

/* The settings of a new game. The buttons are 4 bits each: action 0 (OK) is button 1 (X),
 * action 1 (cancel) button 0 (circle): the other way round than PAD_OK and PAD_CANCEL. */
#define BUTTONS   0x76543201
#define BUTTONS2  0x3210

/* The settings. */
void settingsReset(void) {
    D_80071C78 = 2;
    D_8007E7A4 = 0;
    D_800641A4 = BUTTONS;
    D_800641A8 = BUTTONS;
    D_800641AC = BUTTONS2;
    D_800641B0 = BUTTONS2;
    D_800641C4 = 1;
    D_8006B488 = 0;
}

/* The button for an action. list: 0: in the field, 2: in battle; 1, 3: there for the sticks
 * (action 0: swapped?) and pressing them (action 2). */
s32 buttonForAction(s32 list, s32 action) {
    u32 map;

    if (D_800641C4 == 0) {
        switch (list) {
        case 0:
            map = D_800641A4;
            break;
        case 1:
            map = D_800641AC;
            break;
        case 2:
            map = D_800641A8;
            break;
        case 3:
            map = D_800641B0;
            break;
        }
    } else {
        switch (list) {
        case 0:
        case 2:
            map = BUTTONS;
            break;
        case 1:
        case 3:
            map = BUTTONS2;
            break;
        }
    }
    return (map >> (action * 4)) & 0xF;
}

/* Change buttons to the actions they are set to. */
void buttonsMap(u16 *pad) {
    s32 list;
    u16 out;
    s32 i;

    if (D_8006B479 == 0 || D_8006B479 == 2) {
        list = 0;
    } else {
        list = 2;
    }
    out = *pad & 0xF000;
    if (*pad & 0x800) {
        out = (*pad & 0xF000) | 0x800;
    }
    if (*pad & 0x100) {
        out |= 0x100;
    }
    /* L3 and R3 */
    if (buttonForAction(list | 1, 2) == 2) {
        if (*pad & 0x200) {
            out |= 0x200;
        }
        if (*pad & 0x400) {
            out |= 0x400;
        }
    } else {
        if (*pad & 0x200) {
            out |= 0x400;
        }
        if (*pad & 0x400) {
            out |= 0x200;
        }
    }
    for (i = 0; i < 8; i++) {
        if (*pad & D_800641C8[buttonForAction(list, i)]) {
            out |= (u16)D_800641C8[i];
        }
    }
    *pad = out;
}

/* The same; in the menu L3 is OK and R3 cancels. */
u16 buttonsToActions(u16 buttons) {
    u16 pad;

    pad = buttons;
    if (D_800641C0 == 0) {
        buttonsMap(&pad);
    }
    if (D_8006B479 == 2 && D_800641C0 == 0) {
        if (pad & 0x200) {
            pad = (pad | PAD_OK) & ~0x200;
        }
        if (pad & 0x400) {
            pad = (pad | PAD_CANCEL) & ~0x400;
        }
    }
    return pad;
}

/* Called when the controllers have been read. */
void mainNothing3(void) {
}

/* Swap the two sticks if they are set that way. */
void sticksSwap(Controller *c) {
    s32 list;
    u8 t;

    if (D_8006B479 == 0 || D_8006B479 == 2) {
        list = 1;
    } else {
        list = 3;
    }
    if (D_800641C4 == 0 && D_800641C0 == 0 && buttonForAction(list, 0) == 1) {
        t = c->stickX;
        c->stickX = c->rightX;
        c->rightX = t;
        t = c->stickY;
        c->stickY = c->rightY;
        c->rightY = t;
    }
}

/* A call to the BIOS (B0, 0x51: Krom2RawAdd). */
INCLUDE_ASM("asm/nonmatchings/game/main", func_800225A4);

/* The inverse of a matrix, without its translation. */
void matrixInverse(MATRIX *in, MATRIX *out) {
    s32 a[3][3];
    s32 b[3][3];
    s32 i, j, d;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            a[i][j] = in->m[i][j];
        }
    }
    d = ((a[0][0] * a[1][1] >> 12) * a[2][2] >> 12) + ((a[1][0] * a[2][1] >> 12) * a[0][2] >> 12) + ((a[2][0] * a[0][1] >> 12) * a[1][2] >> 12) - ((a[0][0] * a[2][1] >> 12) * a[1][2] >> 12) - ((a[1][0] * a[0][1] >> 12) * a[2][2] >> 12) - ((a[2][0] * a[1][1] >> 12) * a[0][2] >> 12);
    if (d != 0) {
        b[0][0] = a[1][1] * a[2][2] - a[1][2] * a[2][1];
        b[0][1] = a[0][2] * a[2][1] - a[0][1] * a[2][2];
        b[0][2] = a[0][1] * a[1][2] - a[0][2] * a[1][1];
        b[1][0] = a[1][2] * a[2][0] - a[1][0] * a[2][2];
        b[1][1] = a[0][0] * a[2][2] - a[0][2] * a[2][0];
        b[1][2] = a[0][2] * a[1][0] - a[0][0] * a[1][2];
        b[2][0] = a[1][0] * a[2][1] - a[2][0] * a[1][1];
        b[2][1] = a[2][0] * a[0][1] - a[0][0] * a[2][1];
        b[2][2] = a[0][0] * a[1][1] - a[1][0] * a[0][1];
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 3; j++) {
                out->m[i][j] = b[i][j] / d;
            }
        }
        out->t[0] = 0;
        out->t[1] = 0;
        out->t[2] = 0;
    }
}
