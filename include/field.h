/* What the overlays that run on top of the field program (party screens, menus) share with
 * it; the main EXE is in engine.h. Fields and functions without a known meaning keep their
 * offset or address. */
#ifndef FIELD_H
#define FIELD_H

#include "engine.h"

/* Where a character's model and texture go. */
typedef struct {
    void *model;
    s32 w4;
    s16 x, y, clutX, clutY;
} CharSlot;

/* A window frame made of ten textured pieces, for both frame buffers. */
typedef struct {
    SVECTOR v[10][4];
    DR_TWIN twin[2][10];
    POLY_FT4 quad[2][10];
    RECT tw[2][10];
    DR_TWIN twinEnd[2];
    RECT twEnd[2];
    s32 x, y, w, h;
} Window;

typedef union {
    s32 w;
    struct { s16 lo, hi; } h;
} Fixed;             /* << 16 */

/* A script that an object runs or is going to run. */
typedef struct {
    s32 pc;
    s16 priority;     /* 15: none */
    s16 entry;        /* which of the object's scripts, 0xFF: none; 2: talked to, 3: touched */
    s16 awaited;      /* 1: the object that called it waits for it */
    s16 left;         /* 0x0A, frames that the way may still take, -1: no limit */
    s16 wait;         /* 0x0C, frames */
    s16 keepAngle;    /* does not turn while it walks */
    s16 callState;    /* 0x10, 1: another object has to run a script, 2: it has begun */
    s16 calledSlot;   /* 0x12, which of that object's scripts */
} ScriptSlot;

/* More motions for one object; the others are offsets from its start. */
typedef struct {
    s32 w0;
    s32 motions;
    s32 w8;
} MotionFile;

/* Whatever stands or moves in an area: characters, doors, places that do something. */
typedef struct {
    MATRIX m;
    SVECTOR rot;      /* 0x20 */
    SVECTOR handPos, handRot; /* 0x28, when another object holds this one */
    u32 w38;
    Fixed x, y, z;    /* 0x3C */
    s32 w48;
    VECTOR move;      /* 0x4C, for this frame */
    VECTOR normal;    /* 0x5C, of the floor */
    VECTOR scale;     /* 0x6C */
    u32 ground;       /* 0x7C, what the floor under it does */
    s32 triangle, nextTriangle; /* 0x80 */
    s32 screenX;
    s32 corners[4];   /* 0x8C, x + (z << 16), if it is a box */
    s32 outer[4];     /* the same, a little bigger */
    s32 jumpX, jumpZ; /* 0xAC, speed of a jump << 16; `fall` is that for y */
    s32 fall;         /* 0xB4, speed for dy << 16 */
    s32 depth;        /* 0xB8, added to that in the ordering table */
    s16 jumpFrames, jumpFrame; /* 0xBC, how long the jump takes, how long it has taken */
    s16 light[3];     /* 0xC0, of the floor */
    s16 color[3];     /* 0xC6, moves towards it */
    s32 windowFlags;  /* 0xCC, for what it says, see func_800C7D18 */
    s16 windowX, windowY; /* the middle; 0: near the object */
    s16 windowColumns, windowRows; /* 0: as the text needs */
    Actor *actor;     /* 0xD8 */
    Actor *actor2;    /* the part on the other side of a surface */
    s16 standMotion;  /* 0xE0, numbers of motions */
    s16 walkMotion, runMotion;
    s16 fallMotion;   /* 0xE6, second half of a jump */
    s16 hE8;
    s16 idleMotion;   /* 0xEA, sometimes, when nothing happens */
    s16 turnMotionA, turnMotionB; /* 0xEC, one for each side */
    s16 climbMotionA, climbMotionB;
    s16 motion, lastMotion; /* 0xF4 */
    u16 hF8;          /* where to go; 0x8000: nowhere */
    u16 angle;        /* 0xFA */
    u16 hFC;
    s16 speaker;      /* 0xFE, whose face and name, -1: none */
    s16 radius, height; /* 0x100 */
    s16 width, length; /* 0x104, of the box */
    s16 modelWidth, modelHeight; /* 0x108 */
    u16 speed;        /* 0x10C */
    s16 motionSpeed;  /* 0x1000 is normal */
    s16 dy;           /* 0x110, drawn that much lower */
    s16 bumped;       /* 0x112, frames it has been in the leader's way */
    s16 steer;        /* 0x114, how far it turns in a frame when it walks in curves */
    s16 character;    /* 0x116, of the party, -1: none */
    ScriptSlot scripts[8]; /* 0x118 */
    SVECTOR goals[8]; /* 0x1B8, where it walks, for each of its scripts */
    u16 goalAngles[8]; /* 0x1F8, where it looks on that way */
    s16 ways[8];      /* 0x208, direction it walks in, in curves */
    s32 calls[4];     /* 0x218, where to go on after a part of the script that was called */
    s32 pc;           /* 0x228, of the script that runs */
    s32 slot;         /* which of `scripts` it is */
    s16 shadowY;      /* 0x230 */
    s16 strollTime;   /* 0x232, frames until it may stand still or go on */
    s32 shadowColor;
    s16 idleWait;     /* 0x238, frames until it may show idleMotion */
    s16 idleLeft;     /* frames that it goes on with waitMotion */
    u8 r, g, b;       /* 0x23C, 0x80 is normal */
    u8 b23F;
    s16 oldTurnSpeed; /* 0x240 */
    s16 h242;
    s16 surface;      /* 0x244, x, y or z where the second actor begins */
    s16 wait;         /* 0x246 */
    s16 h248, h24A;
    s16 lastTime;     /* 0x24C */
    s16 turnSpeed;    /* 0x24E */
    s16 beaten;       /* 0x250, switch that is turned on when a battle against it is won */
    s16 waitMotion;   /* 0x252, standMotion or idleMotion */
    MotionFile *motionFile; /* 0x254, more motions, loaded for it alone */
    s16 headEase;     /* 0x258, of 0x1000: how much of its old direction the head keeps in a frame when it looks at something */
    u16 stepSounds[2]; /* 0x25A, 0xFF: depends on the ground */
    s16 surfaceAxis;  /* 0x25E, 4: x, 8: y, 16: z */
    s16 trailPoint;   /* 0x260, where it is on the leader's trail */
    s16 ripples;      /* 0x262 */
    s16 model2;       /* 0x264, for actor2, if ownModel2 */
    s16 holder, bone; /* 0x266, the object that holds this one, and where */
    s16 h26A;
    u8 answer;        /* 0x26C, line that the player has chosen */
    u8 b26D;
    u8 model;         /* 0x26E, which of D_800E5050 */
    u8 ncalls;        /* 0x26F */
    union {
        u32 w;
        u8 b[4];
        struct {
            u32 holdsLeader : 1,   /* 0: the player cannot move the leader */
                running : 1,
                strolls : 1, strollSide : 1, /* walks about; which way it turns */
                looksDown : 1,     /* 4: angle < 0x800 */
                upright : 1,       /* 5: does not lean with the floor */
                b6 : 1, b7 : 1,
                leans : 1,         /* 8: leans with the floor */
                alwaysDrawn : 1,   /* 9: not left out when it is off the screen */
                backwards : 1,     /* 10: its motions */
                split : 1,         /* 11: actor2 is used */
                hasMotionFile : 1, /* 12 */
                turns : 1,         /* 13: makes steps while it turns */
                turnStart : 1, turning : 1,
                moved : 1,         /* 16 */
                onTrail : 1,       /* 17: exactly on the leader's trail (climbs) */
                toTrail : 1,       /* 18: goes to that point; the floor does not carry it */
                b19 : 1, b20 : 1,
                pushable : 1,      /* 21: the leader gets through after a while */
                noRipples : 1, noDust : 1,
                hasSteps : 1,      /* 24: its steps are heard */
                steers : 1,        /* 25: walks in curves */
                actor2Hidden : 1,
                b27 : 1,
                ownModel2 : 1,     /* 28: actor2 has another model */
                leanNow : 1,       /* 29: at once, not slowly */
                b30 : 1,
                ownLight : 1;      /* 31: not that of the floor */
        } bit;
    } w270;
    union {
        u32 w;
        u8 b[4];
        struct {
            u32 b0 : 8,
                newMotion : 1,
                everyFrame : 1,    /* 9: is never left out when the motions are worked out */
                b10 : 1,
                hidden : 1,
                b12 : 20;
        } bit;
    } w274;
} FieldObject;

/* A triangle of the floor. */
typedef struct {
    s16 v[3];         /* its corners */
    s16 next[3];      /* the triangles behind its sides, -1: none */
    u8 ground;        /* what kind of floor, index into FieldMap.grounds */
    u8 bD;
} Triangle;

/* A place on the floor under or over a point. */
typedef struct {
    s32 triangle;
    VECTOR normal;
    SVECTOR point;
} FloorHit;

/* A piece of 16 * 16 pixels of the background, for both frame buffers. */
typedef struct {
    DR_MODE mode;
    SPRT_16 sprite;
} TilePrim;
typedef struct { TilePrim p[2]; } Tile;

/* A round shadow. */
typedef struct {
    SVECTOR v[4];
    POLY_FT4 poly[2];
} Shadow;

typedef struct {
    MATRIX lean;      /* of the floor under the object, changes slowly */
    Shadow shadow;
} ObjectFloor;

typedef struct { TILE p[2]; } TilePair;

/* The way the leader went, for those behind. */
typedef struct {
    s16 x, y, z;
    s16 normalX, normalY, normalZ;
    s16 triangle;
    u16 angle;
    u16 motion;
    s16 h12;
} TrailPoint;

/* 32 switches of an area; those of the last three are remembered. */
typedef struct {
    s16 area;         /* -1: none */
    s16 h2;
    s32 bits;
} AreaBits;

/* A sound that gets louder the nearer the leader is. */
typedef struct {
    s16 sound;        /* 0xFF: none, 0x100 and up: from the sounds that are always loaded */
    s16 object;       /* it comes from this one, -1: from x, y, z */
    s16 distance;
    s16 voice;        /* 16 to 23 */
    s16 x, y, z;
    s16 once;
    s16 volume;
    s16 started;
    s16 left;         /* frames until the volume is reached */
    s16 fading;
    s32 fade, step;   /* << 16 */
} SoundSource;

/* The sound that plays on one of the voices 8 to 15. */
typedef struct { s16 sound, volume, pan, h6; } VoiceSound;

/* The sounds of an area. */
typedef struct {
    u16 count, h2;
    s32 offsets[1];
} SoundList;

/* The area that is loaded. */
typedef struct {
    u8 pad0[0x20];
    s32 distance;     /* of the projection */
    u8 pad24[0x10];
    MATRIX camera;    /* 0x34 */
    u8 pad54[4];
    SVECTOR *vertices; /* 0x58, of the floor */
    Triangle *triangles;
    s32 ntriangles;
    u32 *grounds;     /* 0x100 */
    s32 ntiles;
    Tile *tiles;
    s32 nobjects;     /* 0x70 */
    FieldObject *objects;
    ObjectFloor *floors; /* for each object */
    u16 *runLayer, *runDepth, *runStart; /* 0x7C, tiles that are drawn together */
    DR_OFFSET *offset[2], *offset2[2]; /* 0x88, for each of them */
    u16 *w98;         /* one for each layer, never 0 */
    u16 nruns;
    s16 nlayers;      /* 0x9E */
} FieldMap;

/* Changes the color of the whole screen. */
typedef struct {
    DR_MODE mode[2];
    TILE tile[2];
    Fixed color[3];   /* 0x38 */
    s32 step[3];
    s16 abr;          /* 1: brighter, 2: darker */
    s16 on;
    s32 left;         /* frames */
} Fade;

/* State of the field program. Some of it is also used by address (D_800E3C6C and so on). */
typedef struct {
    s16 watched[8];   /* objects whose place the scripts want to know, -1: none */
    s16 waves;        /* 0x10, the picture moves in waves */
    s16 wavesEnd;     /* ... until they have become flat */
    s16 waveFrames, waveDepth;
    s32 wave[6];      /* 0x18, << 16: height across and down, how close, how fast */
    s32 waveStep[6];
    u16 phaseX, phaseY; /* 0x48 */
    DR_MOVE *waveCopy[2];
    POLY_FT4 *wavePolys[2]; /* 20 * 17 */
    u32 flags[2];     /* 0x5C, 64 switches for the scripts (commands 80 and 81) */
    s32 w64, w68;
    CVECTOR colors[64]; /* 0x6C, of the layers */
    Fade fades[2];    /* 0x16C */
    s16 leader;       /* 0x21C, object of the party's leader */
    u16 h21E;
    u16 buttons;      /* 0x220, those that work */
    u16 padAngle;     /* 0x222, turns the directions of the buttons */
    CVECTOR light[16]; /* 0x224, on the different floors */
    s32 followDy;     /* 0x264, the picture follows that much lower */
    Fixed scrollX, scrollY; /* 0x268, place of the picture if a script moves it */
    s32 scrollStepX, scrollStepY;
    s16 scrollLeft;   /* 0x278, frames */
    s16 followed;     /* 0x27A, the object that the picture follows, 0xFF: the leader */
    s16 water[3];     /* 0x27C, heights of water */
    u8 pad282[2];
    s16 maxX, minX, maxY, minY; /* 0x284, how far the picture scrolls */
    s16 trailEnd[2];  /* 0x28C */
    s16 trailPoint[2]; /* where those behind the leader are on it */
    CVECTOR waterColor;
    struct {
        s16 x, z, y, n;   /* n: which floor */
        s16 state;        /* 0: goes to the leader's trail, 1: to its place, 2: is there */
        u16 angle;
    } gather[3];      /* 0x298, places for the party in a scene */
    struct {
        Vec3 pos;
        s32 wC;
        s16 done;
        u16 angle;
    } regroup[3];     /* 0x2BC, places around the leader after it */
    s32 waterDepth;   /* 0x2F8 */
    s16 h2FC;
    s16 carrySpeed;   /* 0x2FE, of a floor that moves */
    s16 exitEffect;   /* 0x300, how the picture goes when the area is left */
    s16 frameTime;    /* 0x302, vertical blanks for one frame */
    BattleChar party[6], monsters[6], others[6]; /* 0x304, for the effects */
    u8 partyObject[6], monsterObject[6], otherObject[6]; /* 0x664, 0xFF: none */
    u8 pad676[2];
    Vec3 scale;       /* 0x678, of the picture D_800E4940[1] */
    u8 pad684[4];
    SVECTOR rot;      /* 0x688, of the same */
    s32 w690;         /* where it is in the ordering table */
    s32 shakeX, shakeY; /* 0x694, << 16, the picture shakes */
    s32 shakeStepX, shakeStepY;
    u32 w6A4;
    SVECTOR ear;      /* 0x6A8, where steps are heard from */
    s32 near, far;    /* 0x6B0, up to there they are loud; from there on silent */
    s16 shakeToX, shakeToY; /* 0x6B8 */
    s16 shakeLeft;    /* frames */
    s16 fighter;      /* 0x6BE, the object that a battle starts at, -1: the leader */
    s16 stepKind[4];  /* 0x6C0, for the four kinds of ground */
    s16 stepVolume;   /* 0x6C8 */
    s16 h6CA;         /* added to the angles of those that speak, to choose the side of the window */
    union {
        u32 w;
        struct {
            u32 b0 : 1,
                leaderHeld : 1,    /* 1: the player cannot move the leader */
                windowAsks : 1,    /* 2: the player chooses or enters something in the newest window */
                b3 : 1, b4 : 1, b5 : 1, b6 : 1,
                leanNow : 1,       /* 7: all objects, at once with the floor */
                noBorders : 1,     /* 8: the picture may leave the area */
                scrollsAtOnce : 1, /* 9: not slowly */
                showsCopy : 1,     /* 10: D_800E4940[1] is drawn */
                noSwitch : 1,      /* 11: Select does not change the leader */
                noMenu : 1,        /* 12 */
                b13 : 1,
                softReset : 1,     /* 14: is possible */
                alwaysRuns : 1,    /* 15 */
                ownName : 1,       /* 16: Serge's name and ... */
                ownFace : 1,       /* 17: ... face do not change when he looks like model 0x31 */
                otherFace : 1,     /* 18: Kid has face 0x5B */
                b19 : 1, b20 : 12;
        } bit;
    } bits;           /* 0x6CC */
} FieldState;

/* A place with four corners; the scripts want to know who is in it. */
typedef struct {
    struct { s16 x, y, z; } v[4];
} Zone;

/* A movie that is going to be played. */
typedef struct {
    s32 area, entrance; /* where to go after it, if h34 is not 0 */
    s32 file;
    s32 number;
    s16 x0, y0, x1, y1; /* 0x10, in the VRAM, for both frame buffers */
    s32 first, w1C, last; /* 0x18, frames */
    u16 kind;
    s16 h26;
    s16 mode;         /* 0x28, 0: only the movie, 1: the field goes on while it plays */
    s16 h2A;
    s16 flags;        /* 0x2C, 0x200: buttons end it */
    s16 h2E, h30;
    s16 stop;         /* 0x32 */
    s16 h34;
    s16 volume;
} Movie;

/* Where a movie is read from the disc. */
typedef struct {
    u8 *dest;
    volatile u32 sector, first, last;
    volatile s32 frame;
    volatile s32 mode;  /* 0x14, for CdlSetmode */
    volatile s32 w18;
    volatile s32 reading;
} MovieStream;

/* At the start of each sector of a movie (StHEADER). */
typedef struct {
    u16 id, type;       /* 0, 1: sound, 3: the picture that scrolls, 0x8001: film; + 0x100: disc 2 */
    u16 sector, nsectors;
    u32 frame, size;
    u16 width, height;  /* 0x10 */
    u8 p14[0xC];
} MovieHeader;

/* The first 8 bytes of it. */
typedef struct {
    u16 id, type;
    union { u16 h; u8 b; } sector;
    u8 nsectors, p7;
} MovieSector;

/* Place for one picture as it is on the disc. */
typedef struct {
    volatile u8 sector, last;    /* the sector that has been read, the number of the last one */
    volatile s16 h2;
    volatile u16 state; /* 2: complete */
    volatile s16 h6;
    MovieHeader *data;
} MovieBuffer;

/* The decoder of the pictures. */
typedef struct {
    void *codes[2];     /* for the MDEC */
    s32 codesNow;
    void *strip[2];     /* 0x0C, dots that come out of it */
    RECT rect[2];       /* 0x14, places in the VRAM; w and h: where they end */
    RECT newRect[2];    /* 0x24, those after a change */
    RECT slice;         /* 0x34, the strip that comes next */
    RECT newSlice;
    s32 stripNow;       /* 0x44 */
} MovieDecoder;

/* The sound that is played while it is being loaded. */
typedef struct {
    u8 p0[0x20];
    volatile s32 frame; /* that is heard */
    u8 p24[0x10];
    volatile s32 part;  /* 0x34 */
} SoundStream;

/* The lines of a list that scrolls in a menu. The text of each is kept as a texture; one of them is made in each frame. */
typedef struct {
    u16 count;
    u16 place[20];      /* the texture of each line */
    u16 h2A[20];
    u16 change;         /* 0x52, 0: none, 1: a line came at the top, 2: at the end, 3: all are new */
    u16 next;           /* 0x54, the line that has to be made */
} ListLines;

/* Texts to turn into textures (see func_800DC8C8). */
typedef struct {
    s32 done, count;
    u8 h[0x20];
    char *texts[0x20];
    u8 busy[0x20];      /* 0xA8 */
} TextQueue;

/* More about a weapon, armor or accessory. */
typedef struct {
    u32 users[2];       /* characters that can use it */
    u8 p8[2];
    u8 kind;
    u8 bB;
} EquipmentUse;

/* A line in the list of the movies. */
typedef struct { s32 first, w4, last, kind, file, volume; } MovieInfo;

typedef struct {
    SVECTOR corners[4];
    DR_TWIN window;
    POLY_FT4 poly;
    RECT texWindow;
} WindowPart;

typedef struct { SPRT s[224]; } SpritePage;

/* A window with a dialogue. */
typedef struct {
    DR_MODE mode[2];
    RECT texWindow[2]; /* 0x18 */
    SPRT *letters;    /* 0x28 */
    s16 *w2C;         /* a 0 for each letter, not used */
    RECT area[2];     /* 0x30, on the screen, for both frame buffers */
    RECT screen[2];
    WindowPart frame[10];      /* 0x50 */
    POLY_FT4 facePoly; /* 0x3E8 */
    DR_TWIN faceWindow;
    u8 dots[0x60];    /* 0x41C, letters on their way to the VRAM */
    s16 x, y;         /* 0x47C */
    s16 letterX, letterY; /* 0x480, the next letter */
    s16 columns, rows;
    s16 texX, texY;   /* 0x488, place of the next letter in the VRAM */
    s16 width;
    s16 h48E;
    s16 nletters;
    u16 plane;        /* 0x492, low 2 bits: each place in the VRAM holds four letters, a bit of the color for each */
    s16 row;
    s16 firstTexX;
    s16 *lineEnds;    /* 0x498, letters up to the end of each line */
    u8 *text;         /* 0x49C, the next letter */
    u8 *textEnd;
    u8 *next, *nextEnd; /* 0x4A4, what goes on after a name or word in the text; */
    u8 *next2, *nextEnd2; /* what goes on after one inside that */
    s16 scroll;       /* 0x4B4, frames until the lines have gone up */
    s16 pause;        /* frames, 0xFF: until a button is pressed */
    s16 speed;        /* 0x4B8, 0x80: a letter each frame */
    s16 speaker;
    s16 r, g, b;
    s16 order;        /* 0x4C2, 0: the newest */
    s16 object;       /* whose script opened it */
    s16 facePlace;    /* 0x4C6, which of the pictures in the VRAM */
    s32 size;         /* 0x1000: open */
    s32 stepX, stepY;
    Fixed offX, offY; /* 0x4D4, it comes from the speaker */
    u8 digits[8];     /* 0x4DC, the number that the player enters */
    s16 light;        /* 0x4E4, up to 0x80, then down again */
    s16 ndigits;
    s16 firstDigit;   /* 0x4E8, as a letter */
    s16 redLetter;    /* the chosen digit */
    struct { u16 u, v; s32 clut; } digitTex[10]; /* 0x4EC */
    s16 faceU, faceV; /* 0x53C */
    s16 progress;     /* 0x540, 0x80: the next letter comes */
    u8 pad542[2];
    u8 digit;         /* 0x544, the chosen one */
    u8 loading;       /* how many of the ten digits are still to be made */
    u8 firstChoice;   /* 0x546, line */
    u8 lastChoice;
    union {
        u32 w;
        u8 b[4];
        struct {
            u32 face : 1;      /* the face of the speaker is shown */
            s32 choice : 9;    /* 1: the chosen line */
            u32 nest : 2,      /* 10: the text is inside a name or word */
                side : 1,      /* 12: the face is on the right */
                noChoice : 1,  /* 13: 0: the player has to choose a line */
                busy : 1,      /* 14: the text is not at its end */
                scrolls : 1,   /* 15 */
                asks : 1,      /* 16: the chosen line is red */
                noFrame : 1,   /* 17 */
                fadesIn : 1, fades : 1, /* 18, 19: the letters */
                number : 1,    /* 20: the player enters a number */
                shadow : 1,    /* 21: the shadow of the letters stays black */
                waits : 1,     /* 22: for the player; 0: it closes by itself */
                under : 1,     /* 23: the window is under the speaker */
                stays : 1,     /* 24: also when the speaker is off the screen */
                b25 : 7;
        } bit;
    } w548;
} FieldWindow;

/* What the function that draws the windows keeps in the scratchpad (0x1F800100). */
typedef struct {
    SVECTOR rot;
    VECTOR scale;     /* 0x8 */
    MATRIX m;
    s32 scrolled;     /* 0x38, letters of the line that went */
    s32 redFrom, redTo; /* the chosen line */
    RECT rect;        /* 0x44 */
    s32 light;        /* 0x4C */
    u8 *prim, *shadow;
    s32 flag, p;      /* 0x58 */
    SVECTOR corners[4]; /* 0x60, of the face */
    s32 faceX;        /* 0x80 */
    s32 waits;        /* the arrow is shown */
    Glyph *glyph;     /* 0x88 */
    u8 *text;
    s32 width;        /* 0x90, of the letter */
    s32 number;
    s16 kind;         /* 0x98 */
    s16 value;
    u8 digits[8];     /* 0x9C */
} WindowWork;

/* A text of the area. */
typedef struct { u16 start, columns, rows, h6; } FieldText;

typedef struct { u8 b[18]; } NameText;

/* A model that is going to get other colors. */
typedef struct {
    s16 object;       /* -1: none */
    s16 colors;
} PaletteChange;

/* The scripts of an area. The code starts with the entrances (if its first byte is 0xFF). */
typedef struct {
    u32 isUnsigned[32]; /* a bit for each variable */
    s32 nobjects;     /* 0x80 */
    u16 entries[1][32]; /* 0x84, for each object: where its scripts begin */
} AreaScript;

/* A picture of the screen, made of five strips, to turn, scale and move it. */
typedef struct {
    s32 stp;          /* draw it with the bit for semitransparency */
    DR_STP stpOn[2], stpOff[2];
    DR_OFFSET offset[2], offset2[2];
    DR_MODE mode[5][2];
    RECT window[5][2];
    POLY_FT4 strips[5][2]; /* 0x12C */
    SVECTOR corners[5][4];
    SVECTOR rot;      /* 0x35C */
    VECTOR scale;
    s16 x, y, z;      /* 0x374 */
    s16 h37A;
    s32 step;         /* 0x37C */
    Fixed color;
} ScreenCopy;

/* A model that belongs to the area, and where its texture goes. */
typedef CharSlot AreaModel;

typedef struct { s32 w[0x2200]; } CharModel; /* room for a character's model */

typedef struct { Controller first, unused, second; } Controllers;
#define CONTROLLERS (*(Controllers *)&D_8007E9E8)

/* The stack in the scratchpad (faster memory) and back. */
#define SetSpadStack(addr) __asm__ volatile("move $8, %0\n\tsw $29, 0($8)\n\taddiu $8, $8, -4\n\tmove $29, $8" : : "r"(addr) : "$8", "memory")
#define ResetSpadStack() __asm__ volatile("addiu $29, $29, 4\n\tlw $29, 0($29)" : : : "memory")

/* A font made of textures: offsets of the letters. */
typedef struct {
    u8 pad0[0xC];
    u16 letters[1];
} Font;
typedef struct {
    u16 h0, h2;
    s16 x, y;
    u8 u, v;
    u16 clut;
    u8 w, h;
    u16 tpage;
} FontLetter;

/* main EXE; not in engine.h because some effects declare them with a type of their own */
extern MATRIX *D_800A1258;
void func_80011694(void *p);   /* start a TILE */
void func_800116B4(void *p);   /* start a LINE_F2 */
void actorSetDraw(Actor *, void *);
extern void *D_800E6968;         /* messages of the menus, "mess" */
extern s32 D_800E21EC;           /* number of the shop */
extern s32 D_800E21F0;
extern s32 D_800E21F4;
extern s32 D_800E21F8;           /* saving is not allowed here */
extern s32 D_800641B8, D_800641BC;   /* place in the list of files and card, for next time */
extern s32 D_800A1204;           /* how far a depth is shifted right for its place in the ordering table */
extern s32 D_80071C78;           /* settings, 1: remember the cursor */
extern s32 D_800641B4;           /* item of the menu, for next time */
extern u32 D_800641A4, D_800641A8, D_800641AC, D_800641B0;   /* actions of the buttons, 4 bits each */
extern u8 D_8006B456;
extern u8 D_8006B43D;            /* controller vibration is on */
extern u8 D_8006B43F;
extern s32 D_800641C0, D_800641C4;
extern s8 D_8006B458;
extern s32 D_8007E7A4;
extern u8 D_8007E9FC;
extern s8 D_8007E9FD;
extern s16 D_8007EE08;
extern SVECTOR D_800A1210;       /* direction of the light */
extern SVECTOR D_800A1218;       /* place of the eye, for highlights */
void func_8001B7D4(s32, u8 *, u8 *, u8 *);
void func_80020478(void);
void func_80020488(void);
s32 func_80022238(s32, s32 action);   /* the button for it */
void func_80029D70(s32);
void func_8003B13C(s32, s32);
void func_8003B2E8(void);
void func_8003B610(Resource *);
void func_8003D370(void *, s32 size);
void func_8004A428(s32 mono);
void modelCountFaces(Model *, s32 *);
void modelMoveTexture(Model *, s32 x, s32 y);
void modelSetClut(Model *, s32 x, s32 y);
void actorCountFaces(Actor *, s32 *);
void actorDrawWeapons(Actor *, u32 *ot);  /* draw its weapons */
s32 VectorNormalSS(SVECTOR *v0, SVECTOR *v1);
u8 *strtok(u8 *s, u8 *sep);
extern u8 D_8005783C[];          /* archive of texts */
extern u32 D_8007E9E8;           /* buttons */
#define PAD (*(Pad *)&D_8007E9E8)
extern u16 D_8007E9EE;           /* buttons just pressed, repeating */
void func_8001AA04(s32);         /* what comes next: 0: New Game, 1: Continue, 2: New Game+, 3: Continue+ */
void func_800221E0(void);        /* back to a new game's settings */
void func_8002BB70(s32 on);      /* set D_8006B43D */
s32 func_8004A33C(u32 voices);    /* 1: such a sound plays */
void func_800458F4(void);
s32 func_80018D44(s32 port);     /* _card_info */
s32 func_80018D54(s32 port);     /* _card_load */
s32 func_800225A4(s32 sjis);     /* find a letter in the BIOS font, or -1 */
void func_80022964(void);        /* EnterCriticalSection */
void func_80022974(void);        /* ExitCriticalSection */
s32 func_80029684(char *dst, const char *fmt, ...);   /* sprintf */
void func_80030680(void);
void func_8004A18C(s32 sound, s32 volume, s32, s32);
void modelSetFlags(Model *, s32);
void modelSetColor(Model *, CVECTOR *color);
void modelSetBlend(Model *, s32);
void modelSetDepth(Model *, s32);

extern u8 D_8006401C;
extern u8 D_8006417C;
extern void *D_8006B390;
extern u8 D_8006B3EE;
extern u8 D_8006B3F5;            /* running from the disc; 0: from the developers' PC */
extern u8 D_8006B3F7;
extern u8 D_8006B3F9;
extern u8 D_8006B457;
extern u8 D_8006B47A;            /* the disc that is in the drive */
extern s32 D_800712DC;
extern u8 D_800724E4;            /* the world map shows which world it is, home or another */
extern void *D_800724E8;
extern void *D_80072518;
extern VoiceSound D_80072530[8];
extern s32 *D_80072578;          /* images and sounds that are always needed in the field */
extern s32 D_800724FC;           /* what becomes of the picture of the last screen, -1: nothing */
extern s32 D_8007251C;
extern s32 D_80072520[];
extern s32 D_8007252C;
extern s32 D_8007257C;
extern s32 D_80076680, D_80076684, D_80076688;
extern u8 D_80076698[];          /* a part of the VRAM is kept here */
extern u8 D_8007E69C;
extern u16 D_8007E69E;
extern s16 D_8007E6A0;
extern s16 D_8007E6A8;           /* the area that is being loaded ahead, -1: none */
extern void *D_8007E698, *D_8007E6B0; /* the two files of an area */
extern s32 D_8007E6B8;
extern s32 D_8007E6CC;
extern s32 D_8007E6E4;
extern s32 D_8007E768[];
extern s32 D_8007E774;
extern s32 D_8007E784;
extern u8 D_8007E788;            /* that can be switched on and off in the pause screen */
extern u8 D_8006EBC0, D_8006EBC1; /* in a battle; its end */
extern u8 D_8007E7A8;
extern u16 D_8007E7AA;
extern u32 D_8007E7AC;
extern u8 D_8007E7B0;
extern s32 D_8007E7B4;
extern u8 D_8007E7B8, D_8007E7B9;
extern void *D_8007E6B4;
extern s32 D_800878F4;           /* how much of the file is still missing */
extern u16 D_8007E9F0;
extern u16 D_8007EDF8, D_8007EDFA;
extern u16 D_8007EE04;
extern s32 D_8007EE10;
extern void *D_80087950[];       /* tables of the files on the disc */
void func_800191D4(void);
void func_8001A06C(void);
void func_8001ABF0(void);
void func_8001AD30(void);
void func_8001B0F8(s32);
void func_8001B11C(s32);
void func_8001B13C(void);
void func_8001B50C(void);
s32 func_8001B8B0(s32);
s32 func_8001BF48(s32 song, s32, s32, s32 volume);
void func_80021C0C(s32);
s32 func_80028614(s32);          /* PCclose */
void func_80029CEC(void *, s32, s16);
u8 func_8002A040(s32 name);
void func_800307CC(u8);
void func_80032D78(s32);
void func_80033074(s32);
void func_800115F4(void *p);     /* start a SPRT_16 */
s32 func_80026C64(s32 sxy0, s32 sxy1, s32 sxy2);   /* NormalClip */
void func_800306AC(s32 x, s32 y);
void func_8003073C(s32, s32, s32, s32, s32, s32);
void func_80033530(s32 *tim);
void func_80033588(void *image, s32 clutX, s32 clutY, s32 x, s32 y);
u32 func_800339DC(void *);       /* size of the data in a file */
void func_8003A118(void);
void func_8003D8A8(s32);
void *func_8003D704(void *, s32);
s32 func_8003D9E0(void);         /* free memory */
void func_8003F63C(void);
void func_8003FA64(void);
void func_80044B0C(s32 mode);    /* CdlSetmode */
s32 func_80045E78(s32 sector, void *dst, s32 size, s32 how);
u32 func_8004A030(void *);
void func_8004A058(s32 song);    /* stop it */
s32 func_8004A0D0(void);         /* forget it */
void func_8004A1DC(void *, s32 voices, s32 pan, s32 volume);
void func_8004A26C(s32 tag, s32 voices);     /* stop sounds */
void func_8004A3A8(s32);         /* speed of the sounds: 2: four times, 0: normal, -1: half */
void func_8004A5E4(s32 tag, s32 voices, s32 volume);
void func_8004A6D0(s32 tag, s32 voices, s32 pan);
void func_8004A848(s32 song, s32 volume);
void actorFileToOffsets(void *);
void initActors(void);

/* field program */
extern u8 D_800E157C[][2];       /* the face for a speaker: if it looks to the right, to the left */
extern s16 D_800E1DC4[];         /* window pieces, 7 values each */
extern s16 *D_800E39E4;
extern u8 D_800E39E1;          /* a New Game+ is starting */
extern u8 D_800E3A12;
extern s32 D_800E3A44;         /* index of the frame buffer being filled */
extern FieldState D_800E3A50;
extern s16 D_800E3C6C;
extern s16 D_800E581E;
extern u8 D_800E4120;          /* a party screen is open */
extern SaveData *D_800E4184;   /* the finished game a New Game+ starts from */
extern u8 D_800E5464;
extern CharSlot D_800E5598[];
extern s32 D_800E14C4, D_800E14C8; /* scrolling by hand, for the developers */
extern u8 D_800E14E8[];        /* icons of the ailments, 4 values each: u, v, width, height */
extern u16 D_800E14F8[];       /* place in the VRAM for the texture of each party member: x, y */
extern u8 *D_800E14B8;         /* the code of the scripts */
extern Zone *D_800E14BC;       /* places of the area */
extern s16 D_800E14C0;         /* 320 */
extern u8 D_800E14E4;          /* the developers scroll by hand */
extern void *D_800E1504, *D_800E1508, *D_800E150C, *D_800E1510;
extern void *D_800E21E4;
extern u16 D_800E1514[30];   /* parts of the screen for D_800E3A50.waveCopy */
extern u8 D_800E2200[];        /* answer of the drive */
extern u32 D_800E2218[2][4];
extern void *D_800E2238;       /* picture that fades out */
extern TILE D_800E2248[2];
extern DR_MODE D_800E2268[2];
extern u8 D_800E2280;
extern s32 D_800E2284;
extern s32 D_800E2288, D_800E228C;
extern POLY_FT4 D_800E2298[3][2]; /* the marks for a game that runs fast or slow */
extern POLY_FT4 D_800E2388[4][2]; /* icons of the ailments */
extern u8 D_800E24C8[4];       /* those that are shown */
extern s32 D_800E24D8[3];
extern SoundSource D_800E24E8;
extern FieldMap D_800E2508;
extern MATRIX D_800E253C;      /* in D_800E2508 */
extern FieldObject *D_800E257C;
extern u16 *D_800E2588;
extern u8 D_800E25A8, D_800E25A9;
extern s32 D_800E39B8;
extern u16 D_800E39BC;
extern u8 D_800E39C0[0x20];
/* What the script or a button asked for, func_800A8ED0 does it: D_800E39E0 the menu, D_800E3A00 choose monsters (ov_monmenu), D_800E3A1A save after the end,
 * D_800E41A4 the start screen, D_800E41D2 the start of a New Game+, D_800E41D3 give a name, D_800E41D8 the menu (button), D_800E41D9 the element shop,
 * D_800E5049 the trader, D_800E5460 the smith, D_800E61F0 choose the party. */
extern u8 D_800E39E0, D_800E39E2, D_800E39E8;
extern s32 D_800E39F0[4];
extern u8 D_800E3A00, D_800E3A08;
extern s16 D_800E3A0A;
extern DVECTOR D_800E3A0C;     /* how far the picture is shaken */
extern s16 D_800E3A0E;         /* in it */
extern s16 D_800E3A10;
extern void *D_800E3A14;       /* a program that is loaded for a moment */
extern u8 D_800E3A18, D_800E3A19, D_800E3A1A;
extern TILE D_800E3A20[2];
extern u8 D_800E3A40;
extern AreaScript *D_800E3A48;
extern SoundList *D_800E3A4C;
extern s16 D_800E3A62, D_800E3A66; /* in D_800E3A50 */
extern s32 D_800E3C10;         /* there too */
extern s16 D_800E3C0E;         /* in D_800E3A50 */
extern u16 D_800E3C70, D_800E3C72;
extern s32 D_800E3D48;
extern s16 D_800E3D4C, D_800E3D50;
extern volatile u32 D_800E40F4;
extern u32 D_800E411C;
extern POLY_FT4 D_800E4128[2]; /* message while the disc is changed */
extern u16 D_800E417E, D_800E4180;   /* buttons held: of the first controller, the second */
extern u8 D_800E4182, D_800E4183;
extern u8 D_800E418D;
extern u8 D_800E41A4;
extern Resource *D_800E41A8;
extern s16 D_800E41AC;
extern s32 D_800E41B0;         /* how many in D_800E5638 */
extern u8 D_800E41B4;
extern s16 D_800E41C0[3];      /* place of the leader */
extern u8 D_800E41CC[];
extern u8 D_800E41D2, D_800E41D3;
extern s8 D_800E41D4;
extern s16 D_800E41D6;
extern u8 D_800E41D8, D_800E41D9;
extern volatile s32 D_800E41DC;
extern ScreenCopy D_800E41E0[2];
extern FileLoad D_800E48E8[4];
extern s32 D_800E4908;
extern s32 D_800E490C;
extern u8 D_800E4910;
extern u8 D_800E4914[];
extern u8 D_800E491A;
extern u8 D_800E491C[];
extern DR_MODE D_800E4928[2];
extern ScreenCopy D_800E4940[2];
extern u8 D_800E5048, D_800E5049;
extern AreaModel D_800E5050[];
extern s32 D_800E5450;
extern void *D_800E5454;
extern u8 D_800E5458, D_800E5460;
extern s16 D_800E5462;
extern s32 D_800E5468;
extern u8 D_800E546C;
extern BattleChar D_800E5470[6];
extern s16 D_800E5590;         /* how many models in D_800E5050 */
extern DVECTOR *D_800E55C8;
extern u8 D_800E5608;
extern void *D_800E560C;
extern s32 D_800E5610, D_800E5614;
extern u8 D_800E5618;
extern u16 D_800E5622;         /* the second controller: just pressed */
extern u8 D_800E5630;
extern SoundSource D_800E5638[9];
extern u8 D_800E575A;
extern u16 D_800E575C;
extern s16 D_800E5794;
extern u8 D_800E5798, D_800E5799, D_800E579B;
extern s16 D_800E57A0[0x400];  /* variables of the scripts; the first half is saved */
extern BattleChar D_800E5FA8[6], D_800E60D0[6];
extern u8 D_800E60C8;
extern u8 D_800E61F0;
extern DVECTOR D_800E61F8[2];
extern u16 *D_800E6200, *D_800E6204; /* layer and depth of each tile, while an area is set up */
extern DVECTOR D_800E6208[2], D_800E6210[2];
extern RECT D_800E6218[2][2];
extern u16 D_800E6238[2][2], D_800E6240[2][2];
extern DR_OFFSET D_800E6248[2], D_800E6260[2], D_800E6278[2], D_800E6290[2];
extern FloorHit D_800E62A8[8], *D_800E63A8[8];
extern s16 D_800E61F2;         /* frames until the buttons work again */
extern s32 D_800E673C;
extern s32 D_800E14D0, D_800E14D4;   /* objects that the leader runs into, -1: none; the first two are boxes */
extern s32 D_800E14D8, D_800E14DC, D_800E14E0;
extern s32 D_800E1554[], D_800E156C[];   /* ways to draw a model; bones of the feet */
extern u16 D_800E1550;
extern TrailPoint D_800E25B0[2][128];
extern s16 D_800E4118;           /* volume of the steps, 0x80 is normal */
extern Resource *D_800E63D0, *D_800E63D4, *D_800E63D8; /* particles: ripples, ripples at the feet, dust */
extern s32 D_800E63DC, D_800E63E0;
extern TilePair D_800E63E8;
extern s32 D_800E6474;           /* the object whose script runs */
extern AreaBits D_80072500[3];
extern s32 D_80072504;           /* in it */
extern FieldObject *D_1F800004;  /* the object whose script runs */
extern s32 D_800E6480;           /* 1: the script waits until the next frame */
extern s32 D_800E6470;           /* how many commands it can run in this one */
extern s32 D_800E6488, D_800E648C;   /* x, z of the leader when the party is called together */
extern s16 D_800E25A6;           /* how many in D_800E55C8 */
extern s16 D_800E3A60, D_800E3D4E;   /* in D_800E3A50 */
extern void *D_800E5FA0;
extern u16 D_8006EBBE;           /* the kind of battle */
extern s32 D_800719A8;
extern u8 D_80072404;
extern s32 D_80072570, D_80072574;
extern s32 D_8007E6C4, D_8007E6C8;   /* the second and third of D_8007E6C0 */
extern u8 *D_8008BE50;
extern s32 D_800E14CC;           /* the zone that the leader is in, -1: none */
extern s32 D_800E1E6C[], D_800E20AC[];   /* the movies of disc 1 and 2, 6 values each (MovieInfo) */
extern u8 (*D_800E256C)[4];      /* bytes that the scripts keep */
extern s32 D_800E3CB4;           /* in D_800E3A50 */
extern s16 D_800E3CCA;           /* there too */
extern u8 D_800E41C8;
extern FileLoad D_800E55D0[3];   /* a character's model and texture that are being loaded */
extern Movie D_800E5760;
extern s32 D_800E6478;
extern s32 D_800E6484;           /* 1: somebody new gets their object while the area goes on */
extern s32 D_800E66EC;           /* a movie of kind 4 */
extern s32 D_800E6738;
extern s32 D_800E6760;           /* 2: a movie of kind 3 or 4, else 1 */
extern u16 D_800E167C[16];       /* directions of the buttons */
extern s32 D_800E169C[];         /* place of the letters of each window in the VRAM */
extern FieldWindow *D_800E4190[5];
extern s32 D_800E3A1C, D_800E561C;   /* how far the stick is moved */
extern s32 D_800E640C, D_800E6410;   /* first and last line that can be chosen */
extern s16 D_800E5628[4];        /* the faces that are loaded, -1: none */
extern s32 D_800E545C;           /* the place for the next one */
extern s32 D_800E6414;           /* the one that is being loaded, -1: none */
extern u16 *D_800E646C;          /* its picture */
extern s32 D_800E6418;           /* 1: a new area, 0: back to the same one */
extern PaletteChange D_800E6428[32];
extern s32 D_800E6468;           /* the next place there */
extern s32 D_800E6728;           /* the frame that the movie is at */
extern s32 D_800E6408;           /* for the angle by which somebody with the flu goes astray */
extern s32 D_8007E6AC;           /* what the buttons do: 1: runs without the button, 2: the stick runs */
extern s32 D_800724F4, D_800724F8;   /* the second and third of D_800724F0 */
extern Vec3 D_800E40C8;          /* D_800E3A50.scale */
extern SVECTOR D_800E40D8, D_800E40F8;   /* D_800E3A50.rot, .ear */
extern s32 D_800E21E8;            /* who gets a name */
extern u8 D_800724E5;
extern u8 D_800E16B0[];
extern void (*D_800E16B8[])(void);
extern void (*D_800E18D0[])(void);
extern u8 D_800E3A04[5];          /* for each window: is it there, */
extern u8 D_800E4188[5];          /* 1: only capitals, */
extern u8 D_800E39B0[5];          /* 1: the next letter is a capital, 2: all, 3: the next one, but only for model 0x23, */
extern u8 D_800E4178[5];          /* 1: names get a y, 2: an i */
extern POLY_FT4 D_800E6510[4];    /* the hand of the player, for both frame buffers; then the arrow */
extern u8 D_800E1D10[][8];        /* numbers as text */
extern u8 D_800E1D8C[];           /* for each model: the row of its words */
extern s32 D_800E1D6C[8];         /* 10000000 ... 1 */
extern u8 D_800E1D50[][3];        /* the colors of the text */
extern u8 D_800E64F8[0x14];       /* a name that is changed */
extern FieldText *D_800E41B8;     /* the texts of the area */
extern u8 D_800E1CD0[0x40];       /* the key items in the order of the list */
extern u8 D_800E64A8[0x40];       /* those that are there, 0xFF: no more */
extern u8 D_800E64E8;
extern s16 D_800E64F0;            /* the list of the key items: the row at the top, */
extern s16 D_800E64F2;            /* 1: it scrolls down, 2: up, */
extern s16 D_800E64F4;            /* how far it still is below its place, */
extern s16 D_800E650C;            /* how fast it comes, */
extern void *D_800E65B0;            /* the picture behind it, */
extern s16 D_800E65B4, D_800E65B6 asm("D_800E65B4+2"); /* column and row of the hand, */
extern s16 D_800E65B8;            /* pixels that it has scrolled */
extern Resource *D_800E1E50;      /* the effect that belongs to the movie */
extern s32 D_800E1E54;            /* 1: the picture is not shown yet */
extern s32 D_800E1E58;            /* 1: the movie has 24 bits for each dot */
extern s32 D_800E65C0;            /* for func_800D6D04: bytes that are read, */
extern u32 D_800E65C4;            /* the word that is being read, */
extern u32 *D_800E65C8;           /* the next one, */
extern u32 *D_800E65CC;           /* where the next dots go */
extern u16 D_800E65D0[2][2], D_800E65D8[2][2], D_800E65E0[2][2], D_800E65E8[2][2];
extern u8 *D_800E65F0;            /* place in the saved state */
extern volatile s32 D_800E66F8;   /* 1: a new picture is ready to be shown */
extern MATRIX D_800E6708;         /* the camera of the movie */
extern s32 D_800E6804;            /* its projection distance */
/* the film player */
extern SoundStream D_8008E3A8;
extern volatile s32 D_8008E3DC;   /* D_8008E3A8.part */
extern volatile s32 D_800E1E5C;   /* 1: func_800DA288 does not start the disc again */
extern s32 D_800E1E60[];          /* func_800DA288 in the list of what every vertical blank calls */
extern MovieDecoder D_800E65F8;
extern void *D_800E6640;          /* the table for func_800A4154 */
extern s32 D_800E6644;            /* 1: the picture has 24 bits for each dot */
extern s32 D_800E6648, D_800E664C;   /* size of the picture */
extern s32 D_800E6650;            /* the directory that was open before */
extern s32 D_800E665C;
extern s32 D_800E6660;            /* 1: another place was asked for, */
extern s32 D_800E6664;            /* 1: it is in D_800E65F8.newRect */
extern s32 D_800E6668, D_800E666C, D_800E6670, D_800E6674;   /* x and y for both frame buffers, */
extern s32 D_800E6678;            /* 1: 24 bits for each dot */
extern u32 D_800E667C;            /* address of the picture that is being decoded */
extern s32 D_800E6680;
extern DISPENV D_800E6688;
extern s32 D_800E669C;            /* frames */
extern RECT D_800E66A8, D_800E66B0;
extern s32 D_800E66B8;
extern u8 D_800E66BC;    /* 1: the movie is on the PC of a developer */
extern s32 D_800E66C0;
extern s32 D_800E66C4;
extern MovieSector D_800E66C8;
extern volatile s32 D_800E66E8;   /* 1: the sound pauses */
extern s32 D_800E66F0;
extern volatile s32 D_800E66F4;   /* the next part of the sound for the SPU */
extern volatile s32 D_800E66FC;   /* the picture that scrolls: 1: it waits for more lines, */
extern volatile s32 D_800E6700;   /* the next line from the disc, */
extern u8 *D_800E6704;            /* its 0x110 lines of 0xD8 dots, */
extern volatile s32 D_800E672C;   /* the one at the top, */
extern volatile s32 D_800E674C;   /* lines that were not shown yet */
extern volatile s32 D_800E6730;   /* 1: func_800DA288 is running */
extern volatile s32 D_800E6734;   /* the next part of the sound from the disc */
extern MovieHeader *D_800E6740;
extern s32 D_800E6744;            /* the last frame */
extern volatile s32 D_800E6748;   /* pictures that have been read */
extern volatile s32 D_800E6750;   /* the next picture to decode */
extern u8 *D_800E6754;            /* memory of the pictures */
extern volatile u8 D_800E6758;    /* 1: the disc has a sector, but the MDEC was using the DMA */
extern volatile s32 D_800E675C;   /* 1: the picture is being decoded */
extern volatile s32 D_800E6764;   /* parts of the sound that have been read */
extern volatile u8 D_800E6768[8]; /* 1: there is a part of the sound */
extern MovieStream D_800E6770;
extern u8 D_800E6790;
extern u8 *D_800E6794;            /* 8 parts of the sound */
extern MovieBuffer D_800E6798[8];
extern volatile s32 D_800E67FC;   /* the picture that is being read */
extern s32 D_800E6800;            /* 1: the sound fades out */
extern volatile s32 D_800E6808;   /* 1: the sound has to wait for the disc */

extern s32 D_8006B4CC;            /* file on the PC */
/* the lists of the menus */
extern Fixed D_800E6810[];        /* for the arrows of a list: how far they have moved, << 16 */
extern s32 D_800E6838;            /* frames until the first text */
extern TextQueue D_800E6840;
extern ListLines D_800E6910;
/* drawing */
extern s8 D_8006B3EF;             /* 1: show the buttons that are held */
extern CVECTOR D_800A1244;        /* color of what is drawn; cd: 2: semitransparent, */
extern CVECTOR D_800A1250;        /* under water, */
extern u16 D_800A1228;            /* texture page */
extern u16 D_800E5620;         /* buttons just pressed, without repeat */
extern u16 D_800E5758;         /* buttons just pressed */
extern volatile u8 D_800E579A; /* a new picture is ready */
extern s32 D_800E647C;
extern s32 D_800E6490;
extern s32 D_800E64EC;
extern Font *D_800E6908;

void func_800A5C00(void);
void func_800A66A0(s32 kind);
void func_800A67EC(void);
void func_800A6F74(void);
void func_800A7164(void);
void func_800A71AC(void);
void func_800A735C(MATRIX *m);
void func_800A73D8(MATRIX *to, MATRIX *from);
void func_800A73FC(MATRIX *to, MATRIX *from);
void func_800A7468(void);
void func_800A8A30(s32 file);
s32 func_800A565C(s32 area);
void func_800A570C(void);
void func_800A58B4(void);
void func_800A8EA0(void);
s32 func_800A9CB0(void);
void func_800AA1C4(void);
void func_800AA3C8(void);
void func_800AA45C(void);
void func_800AA49C(void);
s32 func_800AA620(void);
void func_800AA830(void);
void func_800AAFE0(void);
void func_800AB15C(void);
void func_800AB328(s32 object, s32 volume, s32 frames);
void func_800AB3B0(s32 object, s32 sound, s32 x, s32 z, s32 y, s32 volume, s32 once);
void func_800AB4E8(void);
void *func_800AB584(s32 n);
void func_800AB5A8(s32 sound, s32 voices, s32 pan, s32 volume);
void func_800AB694(void);
s32 func_800ABDFC(s32 object, s32 *x, s32 *y, s32 dy);   /* where it is on the screen */
void func_800ABEF0(void);
void func_800AC01C(s32);
void func_800AC48C(void);
void func_800AC58C(Tile *, u32 *, s32);
void func_800AC794(s32 *);
void func_800ACA6C(void);
void func_800ACF60(s32);
void func_800AD03C(void);
void func_800AD2C0(s32 i, s32 frames, s32 r, s32 g, s32 b, s32 abr);
void func_800AD480(s32 frames);
void func_800AD4E0(s32 frames);
void func_800AD53C(Shadow *);
void func_800AD664(s32);
void func_800ADB44(void);
void func_800ADC54(void);
void func_800ADD68(s32, s32, s32, s32, s32, s32, s32 frames);
void func_800ADE24(u32 *ot);
void func_800AE748(void);
void func_800AE7B8(SVECTOR *a, SVECTOR *b, SVECTOR *c, SVECTOR *point, VECTOR *normal);
void func_800AE8FC(s32 triangle, s32 *out);
s32 func_800AEA18(s32 x, s32 z, SVECTOR *point, VECTOR *normal, s32 n, s32 mode);
s32 func_800AEEE0(FieldObject *, Vec3 *pos, Vec3 *move, SVECTOR *wall);
s32 func_800AF46C(s32 x, s32 y, s32 z);   /* length of a vector */
s32 func_800AF4B4(s32 x, s32 y);
s32 func_800AF4F4(s32 x);
s32 func_800AF528(s16 angle, SVECTOR *wall, VECTOR *move);
s32 func_800AFB84(void);
void func_800B02B0(void);
void func_800B0728(void);
void func_800B0968(u32 *ot);
void func_800B0FD4(SVECTOR *);   /* all 0 */
void func_800B35F8(u32 *ot);
void func_800B3864(void);
void func_800B4360(void);
void func_800B49A0(s32 object);
void func_800B5084(void);
void func_800B5440(void);
void func_800B58C8(s32 area);
void func_800B0FE4(VECTOR *);   /* all 0 */
s32 func_800B5B34(s32 variable);   /* of the scripts */
void func_800B5B98(s32 variable, s32 value);
s32 func_800B5C1C(s32 n);   /* argument of a script command */
s32 func_800BD8D0(void);
s32 func_800BD950(void);
s32 func_800BDC54(void);
void func_800C008C(FieldObject *, s32);
void func_800C7960(void);
void func_800C850C(void);
void func_800C882C(void);
void func_800C9728(void);
void func_800C978C(void);
void func_800CCB38(void);
void func_800CF088(void);
void func_800CF188(void);
s32 func_800CF354(void);
void func_800CF450(void);
void func_800CFFE0(u32 *ot, s32 buffer);
void func_800D1208(u32 *ot, s32 buffer);
void func_800D5BF4(void);
void func_800D664C(void);
s32 func_800D69B0(s32);
void func_800D6C18(s32 x, s32 y, s32 w, s32 h, s32 toX, s32 toY);   /* move a part of the VRAM */
void func_800D6F08(void);
void func_800D78BC(void);
void func_800D79C0(void);
void func_800D7C10(void);
void func_800D81DC(s32);
void func_800D8378(void);
void func_80032DD0(void);
void func_800D8E58(u8 color, s32 n);
void func_800D8EF0(void);
void func_800D8FB4(s32 abe, s32 blend, s32 frames);
void func_800D90A8(s32 abe, s32 blend, s32 x0, s32 y0, s32 x1, s32 y1, s32 n);   /* set up D_800E4940[n]: where the picture is in the VRAM, for both frame buffers */
void func_800D949C(s32 abe, s32 blend, s32 x0, s32 y0, s32 x1, s32 y1, s32 n);   /* ... D_800E41E0[n] */
void func_800D9890(u32 *ot, s32 n);   /* draw D_800E4940[n] */
void func_800D9D08(u32 *ot, s32 n);   /* ... D_800E41E0[n] */
s32 func_800DBF90(u32 mode, void *, void *);   /* the menu */

s32 func_800AF694(FieldObject *, s32 angle, s32 object);   /* try to move it; -1: cannot */
void func_800AFAF8(s32 x, s32 y, s32 z, s32 angle, Resource *kind);
void func_800AFBD0(s32 object, s32 keep);
void func_800B035C(s32 object, s32 width, s32 length, s32 angle);
s32 func_800B051C(s32 x, s32 z, s32 y, VECTOR *normal);
s32 func_800B054C(s32 x, s32 z, s32 n);
s32 func_800B057C(s32 object, s32 n);
void func_800B06E0(s32 object, s32 n);
s32 func_800B0888(s32 from, s32 to, s32 frames, s16 *speed);
s32 func_800B08D0(s32 from, s32 to, s32 step);   /* for angles */
s32 func_800B0928(s32 from, s32 to, s32 step);
void func_800B0F1C(s16 x0, s16 x1, s32 y0, s32 y1);
void func_800B0FF4(void);
void func_800B16B0(void);
void func_800B176C(void);
void func_800B1834(void);
void func_800B18F0(void);
void func_800B19B8(void);
void func_800B1E7C(void);
void func_800B2690(void);
s32 func_800B2864(s32 kind, s32 who, s32 n);
void func_800B28E0(s32 step, s32 ground, s32 object);
void func_800B2B3C(u32 *ot);
void func_800B323C(void);
void func_800B3310(void);
void func_800B33CC(void);
s32 func_800B36A8(s32 object);
void func_800B569C(s32 object, s32 n);
s16 func_800B589C(s32 pc);
void func_800B59EC(s32 n);
s32 func_800B5A0C(s32 n);
void func_800B5A34(s32 n);
s32 func_800B5AD0(s32 object, s32 entry);
s32 func_800B5AF4(s32 variable);
s16 func_800B5BB4(s32 n);
u16 func_800B5BEC(s32 n);
s32 func_800B5C54(s32 n, s32 flags, s32 mask);
s32 func_800B74B0(FieldObject *, s32 motion);
void func_800C0C98(s32, s32);
s32 func_800CF2E8(void);

/* script commands and what they use */
void func_800B5C98(void);
void func_800B5CF8(void);
void func_800B5D90(void);
void func_800B5E00(void);
void func_800B5F10(void);
void func_800B6020(void);
void func_800B60A4(void);
void func_800B6344(void);
void func_800B638C(void);
void func_800B64AC(void);
void func_800B64E8(void);
void func_800B6524(void);
void func_800B6560(void);
s32 func_800B65BC(FieldObject *);
void func_800B65F8(void);
void func_800B6FA8(void);
void func_800B74FC(void);
void func_800B78E0(void);
void func_800B7A24(void);
void func_800B7B58(void);
void func_800B7EF8(void);
void func_800B8020(void);
void func_800B82E0(void);
void func_800B857C(void);
void func_800B865C(void);
void func_800B878C(void);
void func_800B8854(void);
void func_800B8910(void);
void func_800B8A30(void);
void func_800B8B24(void);
void func_800B8B98(void);
void func_800B8BD8(void);
void func_800B8C38(void);
void func_800B8CF4(void);
void func_800B8D44(void);
void func_800B8D94(void);
void func_800B8E4C(void);
void func_800B8FAC(void);
void func_800B9020(void);
void func_800B91C4(void);
void func_800B9218(void);
void func_800B9254(void);
void func_800B9384(void);
s32 func_800B9408(s32 character);
s32 func_800B9450(s32 character);
s32 func_800B94A0(s32 character);
void func_800B950C(s32 character);
void func_800B954C(s32 character);
void func_800B9590(s32 character);
void func_800B95D0(s32 character);
void func_800B9614(s32 character);
void func_800B9654(s32 character);
void func_800B9698(void);
void func_800B96F4(void);
void func_800B9750(void);
void func_800B97AC(void);
void func_800B9808(void);
void func_800B984C(void);
void func_800B9890(void);
void func_800B9940(void);
void func_800B99EC(void);
void func_800B9A84(void);
void func_800B9B10(void);
void func_800B9C44(void);
void func_800B9D28(s32 flag);
void func_800B9E34(void);
void func_800B9E54(void);
s32 func_800B9E74(s32 n);
s32 func_800B9EB0(s32 n);
void func_800B9EEC(void);
void func_800B9FA4(void);
void func_800BA014(void);
void func_800BA07C(void);
void func_800BA0E4(void);
void func_800BA19C(void);
void func_800BA1F0(void);
void func_800BA25C(void);
void func_800BA2C8(void);
void func_800BA334(void);
void func_800BA3C8(void);
void func_800BA468(void);
void func_800BA4F8(void);
void func_800BA588(void);
void func_800BA618(void);
void func_800BA678(void);
void func_800BA6D8(void);
void func_800BA774(void);
void func_800BA80C(void);
void func_800BA89C(void);
void func_800BA92C(void);
void func_800BA974(void);
void func_800BA9BC(void);
s32 func_800BAA38(s32 character);
s32 func_800BAA90(s32 n);
void func_800BAB04(void);
void func_800BAB6C(void);
void func_800BABD4(void);
void func_800BAC9C(void);
void func_800BAD18(void);
void func_800BAF00(void);
void func_800BAF68(void);
void func_800BAFD0(void);
void func_800BB038(void);
void func_800BB0C0(void);
void func_800BB190(void);
void func_800BB1F0(void);
s32 func_800BB230(s32 n);
s32 func_800BB294(s32 id);
s32 func_800BB4CC(s32 id);
void func_800BB614(s32 n);
void func_800BB690(s32 a);
void func_800BB768(void);
void func_800BB7F8(void);
void func_800BB8A0(void);
void func_800BB928(void);
void func_800BBA0C(void);
void func_800BBA68(void);
void func_800BBAF4(void);
void func_800BBE10(void);
void func_800BBE88(void);
void func_800BBEE4(void);
void func_800BBFAC(void);
void func_800BBFF4(void);
void func_800BC034(void);
void func_800BC0B0(void);
void func_800BC0EC(void);
void func_800BC190(void);
void func_800BC254(void);
void func_800BC39C(void);
void func_800BC458(void);
s32 func_800BC4E4(void);
void func_800BC514(void);
void func_800BC7B8(void);
void func_800BCA6C(void);
void func_800BCAEC(void);
void func_800BCB68(void);
void func_800BCBA4(void);
void func_800BCBE4(void);
void func_800BCC2C(void);
void func_800BCC74(void);
void func_800BCCF0(void);
void func_800BCD38(void);
void func_800BCDB4(void);
void func_800BCDFC(void);
void func_800BCE78(void);
void func_800BCEF4(s32 length);
void func_800BD30C(s32 length);
void func_800C3994(s32 length);
void func_800C3E08(s32 length);
s32 func_800C6BA4(s32 n);   /* argument of a script command that means an object; 0xFF: none */
s32 func_800CFD04(s32 keyItem);   /* is it there */
void func_800CFD44(s32 keyItem, s32 on);
/* piece 5: 0: free, -1: busy */
s32 func_800BD774(void);
s32 func_800BD794(void);
s32 func_800BD7B4(void);
s32 func_800BD7D4(void);
s32 func_800BD7F4(void);
s32 func_800BD814(void);
s32 func_800BD834(void);
s32 func_800BD854(void);
s32 func_800BD88C(void);
s32 func_800BD8AC(void);
s32 func_800BD8F0(void);
s32 func_800BD910(void);
s32 func_800BD930(void);
s32 func_800BD970(void);
s32 func_800BD990(void);
s32 func_800BD9B0(void);
s32 func_800BD9D0(void);
void func_800BD9F0(void);
s32 func_800BDAA0(void);
s32 func_800BDC08(void);
void func_800BDCA0(void);
void func_800BDCFC(void);
void func_800BDDB8(void);
s32 func_800BDDE0(s32 a, s32 b, s32 c, s32 d, s32 point);
void func_800BDE84(void);
void func_800BDFE4(void);
void func_800BE0BC(void);
void func_800BE1DC(void);
void func_800BE2BC(void);
void func_800BE2E0(s32 buttons);
void func_800BE344(s32 buttons);
void func_800BE3A8(void);
void func_800BE3D0(void);
void func_800BE3F8(void);
void func_800BE420(void);
void func_800BE448(void);
void func_800BE534(void);
void func_800BE604(void);
void func_800BE770(void);
void func_800BE880(void);
void func_800BEABC(void);
void func_800BEAE4(void);
void func_800BEB24(void);
void func_800BEB8C(void);
void func_800BEBF4(void);
void func_800BEC5C(void);
void func_800BECC4(void);
void func_800BED28(void);
void func_800BED80(void);
void func_800BEDD8(void);
void func_800BEE68(void);
void func_800BEEDC(void);
void func_800BEFC0(void);
void func_800BF050(void);
void func_800BF0E4(void);
void func_800BF178(void);
void func_800BF21C(void);
void func_800BF2C0(void);
void func_800BF344(void);
s32 func_800BF3A4(s32 n, s32 i);
s32 func_800BF458(s32 n, s32 i, s32 value);
void func_800BF520(void);
void func_800BF588(void);
void func_800BF628(void);
void func_800BF6A8(void);
s32 func_800BF748(s32 character, s32 *slot);
void func_800BF90C(void);
void func_800BFA44(void);
void func_800BFAD4(void);
void func_800BFBC4(Actor *, FieldObject *);
Actor *func_800C0048(void *model, s32);
void func_800C02EC(void);
void func_800C04D4(void);
void func_800C093C(s32 a, s32 b);
void func_800C0A78(s32 a, s32 b);
void func_800C0E84(s32 slot);
void func_800C0F08(s32 a, s32 b);
void func_800C1160(void);
void func_800C14A8(void);
void func_800C1560(void);
void func_800C162C(void);
void func_800C1768(void);
void func_800C17D0(void);
void func_800C1834(void);
void func_800C1870(void);
void func_800C1A54(void);
void func_800C1C28(void);
void func_800C1D88(void);
void func_800C1E20(void);
void func_800C1E7C(void);
void func_800C1EBC(void);
void func_800C1F3C(void);
void func_800C21E4(void);
void func_800C2400(void);
void func_800C2468(void);
void func_800C24B4(void);
void func_800C250C(void);
void func_800C25AC(void);
void func_800C26C4(void);
void func_800C2B6C(void);
void func_800C2FE8(void);
void func_800C3030(void);
void func_800C34E0(void);
/* piece 6 */
void func_800C4224(void);
void func_800C4264(void);
void func_800C43BC(void);
void func_800C43FC(void);
void func_800C4438(void);
void func_800C452C(void);
void func_800C461C(void);
void func_800C471C(void);
void func_800C47CC(void);
void func_800C49E4(void);
void func_800C4A08(void);
void func_800C4A44(void);
void func_800C4ABC(void);
void func_800C4B84(void);
void func_800C4C50(void);
void func_800C4D00(void);
void func_800C4D48(void);
void func_800C4F4C(void);
void func_800C5198(void);
void func_800C533C(void);
void func_800C5370(void);
void func_800C540C(void);
void func_800C6550(void);
void func_800C659C(void);
void func_800C65BC(void);
void func_800C6614(void);
void func_800C6644(void);
void func_800C68E0(void);
void func_800C6958(void);
void func_800C69EC(void);
s32 func_800C6AEC(void);
s32 func_800C6C78(FieldObject *, s32 entry);   /* -1: it is running that script already */
void func_800C6CA8(void);
void func_800C6E9C(void);
void func_800C7218(void);
void func_800C7558(void);
void func_800C76C4(void);
void func_800C77F8(void);
void func_800C7898(void);
void func_800C7938(void);
s32 func_800C79A8(s32 object, s32 side);
s32 func_800C7A74(s32 *place, s32 object, s32 side);
s32 func_800C7D18(s32 object, s32);   /* it says something; -1: not yet */
void func_800C8478(void);
void func_800C8E54(void);
void func_800C8ECC(void);
void func_800C8F14(void);
void func_800C8F54(void);
void func_800C9210(void);
void func_800C9468(void);
void func_800C94BC(void);
void func_800C94FC(void);
void func_800C9564(void);
void func_800C9608(void);
void func_800C975C(s32 object, s32 colors);
void func_800C982C(void);
void func_800C99AC(void);
void func_800C9A14(void);
void func_800C9A7C(void);
void func_800C9AE4(void);
void func_800C9B40(void);
void func_800C9BB0(void);
void func_800C9C0C(void);
void func_800C9CB0(void);
void func_800C9D0C(void);
void func_800C9DAC(void);
void func_800C9F08(void);
void func_800C9F68(void);
void func_800C9FC8(void);
void func_800CA01C(void);
void func_800CA05C(void);
void func_800CA064(void);
void func_800CA0B8(void);
void func_800CA10C(void);
void func_800CA12C(void);
void func_800CA180(void);
void func_800CA1D8(void);
void func_800CA224(void);
void func_800CA268(void);
void func_800CA290(void);
void func_800CA2DC(void);
void func_800CA328(void);
void func_800CA3EC(void);
void func_800CA434(void);
void func_800CA460(void);
void func_800CA4AC(void);
void func_800CA4F8(void);
void func_800CA534(void);
void func_800CA60C(void);
void func_800CA6B4(void);
void func_800CA710(void);
void func_800CA768(void);
void func_800CA7C0(void);
void func_800CA81C(void);
void func_800CA8B4(void);
void func_800CA94C(void);
void func_800CA9A4(void);
void func_800CAA58(void);
void func_800CAAB4(void);
s32 func_800CF26C(void);
void func_800CF390(s32 window);  /* close it */
s32 func_800CF4DC(s32 object);   /* its window */
s32 func_800CF53C(s32 object);   /* 0: it has a window, -1: it has none */
s32 func_800CF59C(s32 object);
s32 func_800CF624(void);         /* a window that is free, or -1 */
void func_800D4A10(s16 window, s16 text, s16 x, s16 y, s16 columns, s16 rows, s16 texX, s16 texY, u16 flags, s16 speaker, s16 width, s32 fromX, s32 fromY, s32 place, s32 face, s32 under, s32 side);   /* open a window */
s32 func_800D5CC0(s32 text);     /* its columns */
u16 func_800D65A8(s32 text);     /* its rows */
s32 func_800D6194(s32 text, s32 speaker, s32 window);   /* its width in dots */

/* Of the library, but not in psyq.h: some effects declare them in another way. */
MATRIX *MulMatrix(MATRIX *m0, MATRIX *m1);
s32 RotTransPers(SVECTOR *v0, s32 *sxy, s32 *p, s32 *flag);
void actorClearMoreMotions(Actor *); /* back to its own motions */
Particle *func_80034024(ParticleGen *);      /* make a particle */
s32 func_8001B788(s32 song);
void func_8001B058(s32);
s32 func_8001BF6C(s32 song, s32, s32);
void func_80029C10(DVECTOR);
void func_80029C3C(RECT *);
void func_8003B550(Resource *, MATRIX *);
void func_8004A0B0();            /* remember where the song is, */
void func_8004A628(s32 tag, s32 voices, s32 frames, s32 volume);
void actorSetMoreMotions(Actor *, void *motions);
void *actorCreateAt(void *file, Actor *, void *);   /* make a character in this memory; returns what is behind it */
void func_80095A08(Actor *, s16 *size);
void actorFileMoveUvDown(void *model, s32, u16);
void actorFileMoveUvUp(void *model, s32, u16);
void func_800CED44(s32);
void actorMakeWhiteClut(Actor *, s32, s32, s32);
void func_8004A714(s32 tag, s32 voices, s32 frames, s32 pan);
void func_8004A800(s32 tag, s32 voices, s32 frames, s32 pitch);
void func_8004A87C(s32 song, s32 frames, s32 volume);
void func_8004A928(s32 song, s32 frames, s32 pan);
void func_8004AA18(s32 frames, s32 tempo);      /* of the song */
void func_8004AAB4(s32 frames, s32 halftones);  /* transpose it */
void func_800CABBC(void);
void func_800CADD8(void);
void func_800CB0B4(void);
void func_800CB2A0(void);
void func_800CB53C(void);
void func_800CB7EC(void);
void func_800CB9E0(void);
void func_800CBC68(void);
void func_800CBE44(void);
void func_800CBED0(void);
void func_800CBF20(void);
void func_800CBFE8(s32 arg0);
void func_800CC038(void);
void func_800CC1B0(s32 arg0, s32 arg1);
void func_800CC204(s32 arg0, s32 arg1);
void func_800CC260(void);
void func_800CC3F0(void);
void func_800CC594(void);
void func_800CC638(void);
void func_800CC6FC(void);
void func_800CC7B8(void);
void func_800CC8DC(void);
void func_800CC974(void);
void func_800CCA14(void);
void func_800CCA80(void);
void func_800CCAFC(void);
void func_800CCC18(void);
void func_800CCC9C(void);
void func_800CCD48(void);
void func_800CCE18(void);
void func_800CCE8C(void);
void func_800CCEEC(void);
void func_800CCF40(void);
void func_800CCF78(s32 arg0, s32 arg1, s32 arg2);
s32 func_800CD004(s32 arg0, s32 arg1);
void func_800CD074(s32 m);
void func_800CD138(void);
void func_800CD2A4(void);
void func_800CD2FC(void);
void func_800CD348(void);
void func_800CD38C(void);
void func_800CD3D8(void);
void func_800CD404(void);
void func_800CD45C(void);
void func_800CD498(void);
void func_800CD544(void);
void func_800CD5F0(void);
void func_800CD6F4(void);
void func_800CD754(void);
void func_800CD7C4(void);
void func_800CD898(void);
void func_800CD908(void);
void func_800CD9E0(void);
void func_800CDA20(void);
s32 func_800CDC78(void);
void func_800CDCDC(void);
void func_800CDD44(void);
void func_800CDDAC(void);
void func_800CDE14(void);
void func_800CDE7C(void);
void func_800CDED0(void);
void func_800CE030(void);
void func_800CE0D8(void);
void func_800CE128(void);
void func_800CE180(void);
void func_800CE1C8(void);
void func_800CE250(void);
void func_800CE2D8(void);
void func_800CE3DC(void);
s32 func_800CE48C(s32 arg0, s32 arg1);
void func_800CE4BC(void);
void func_800CE570(void);
void func_800CE610(s32 n);
void func_800CE774(void);
void func_800CE794(void);
void func_800CE7B4(void);
void func_800CE7D4(void);
void func_800CE870(void);
void func_800CE8B0(void);
void func_800CE904(void);
void func_800CE960(void);
void func_800CE9C8(void);
void func_800CEA1C(void);
void func_800CEA9C(void);
void func_800CEB08(void);
void func_800CEB60(void);
void func_800CEBA8(void);
void func_800CEC5C(void);
void func_800CECE4(void);
void *func_8003CD38(s32 size, s32);
void func_80019FE4(void);
u8 *func_800CEE8C(s32 n, s32);
void func_800CF4AC(FieldWindow *);
u8 *func_800CF834(s32 keyItem);   /* its name as text */
void func_800CF858(s32 keyItem);
s32 func_800CFCE8(s32 keyItem);
s32 func_800CFDB8(s32 n, u8 *list);
void func_800CFDEC(void);
void func_800D1164(POLY_FT4 *p, s32 u, s32 v, s32 w, s32 h);
s32 func_800D5CF0(u8 *text, s32 n);   /* bytes that n letters take */
s32 func_800D5D3C(s32 letter);        /* as a capital */
s32 func_800D5DA8(s32 group, s32 n, s32 window, s32 speaker);   /* width of a name or word */
void func_8002A200(void *program, u32 name);
void func_8002A300(void *task);
s32 func_8004A2D4(void);         /* the voices of the sounds that play */
void func_8004AFC4(s32 frames, s32 volume);  /* of a movie */
void func_8004B138(s32 frames);   /* all sounds get quiet */
void func_8004B16C(s32 frames);   /* and as loud as before */
s32 func_800A77C4(void);
void func_800D67B0(void);
void func_800D67DC(void);
void func_800D686C(void);
void func_800D6928(void);
void func_800D6CD0(void);
u32 func_800D6D04(void);
void func_800D6D68(void);
void func_800D794C(void);
void func_800D7A34(void);
void func_800D8D3C(s32 x, s32 y, s32 h);
void func_800DA9BC(void);
void func_800DAB50(s32 mode, s32 x0, s32 y0, s32 x1, s32 y1);
void func_800DB300(s32 file, s32 first, u16, u16 last, s32, u16 kind, s32 mode, u16, u16 x0, u16 y0, u16 x1, u16 y1, s32 volume);
void func_800DB70C(void);
void func_800DBEE0(void);
s32 func_800448C8(s32 file);      /* its first sector */
char *func_80044A88(s32 file);    /* its name on the PC */
s32 func_80044D9C(void);          /* 1: files come from the disc */
s32 func_800458BC(void);          /* the directory */
void func_8004A4AC(u32 what);     /* pause: 1: song, 2: sounds, 3: stream */
void func_8004A518(u32 what);     /* go on */
void func_8004AF74(void);         /* the sound of a movie: stop, */
void func_8004AF94(s32 volume);
s32 func_8004B048(void *data, s32 size);
s32 func_8004B0B4(void);
s32 *func_8003BAF0(s32);
void func_8003BB78(s32 *);
void func_800DA198(void);
void func_800DA1A0(void);
void func_800DA208(RECT *rect, u8 *dots);
void func_800DA288(void);
s32 func_800DA6C4(void);
void func_800DA6E0(void);
void func_800DA720(void);
void func_800DA874(void);
void func_800DA8BC(void);
void func_800DAB8C(void);
void func_800DAC38(void);
void func_800DAC58(s32 status, u8 *result);
s32 func_800DB230(void);
s32 func_800DB9A0(void **data, MovieHeader **header);
s32 func_800DBB74(void);
void *func_800DBB94(s32 last, MovieHeader **header);
void func_800DBE64(void);
void func_800DC4DC(s32 count, s32 n, s32 place);
u16 func_800DC64C(s32 n);
u16 func_800DC668(s32 n);
s32 func_800DC920(s32 n);
s32 func_800DC9B0(s32, s32, s32 n);
s32 func_800DCA10(s32, s32, s32 n);
s32 func_800DCB3C(s32 member, Element *);
void func_800DCCE8(u16 *ids, u8 *counts, s32 n);
void func_800DCD7C(u16 *ids, u8 *counts, s32 n);
s32 func_800DCE10(u16 *ids, u8 *counts, u16 *ids2, u8 *counts2, s32 first, s32 last, s32 down);
void func_800DD934(s16 *list);
void func_800DF244(Actor *, u32 *ot);
void func_800DF3DC(Actor *, u32 *ot);
void func_800DF768(Actor *, void *data, s32 count, u32 *ot);
void func_800DFA74(Actor *, void *data, s32 count, u32 *ot);
void func_800DFDA8(Actor *, void *data, s32 count, u32 *ot);
void func_800E0148(Actor *, void *data, s32 count, u32 *ot);
void func_800A4DB0(void);
void func_800DC4FC(void);
void func_800DC5B0(void);
s32 func_800DC63C(void);         /* what changed in the list, see ListLines */
s32 func_800DC684(u8 *);         /* go on to the next line that has to be made; 0: none */
s32 func_800DC738(u8 *);
s32 func_800DCA30(s32 character);   /* in the party or waiting */
s32 func_800DCF40(s32 mode, s32 character, Element *);   /* sort the elements; how many */
s32 func_800DD534(s32 kind, s32 character, ElementUse *, Element *, s16 *list);   /* make a list of elements; how many */
s32 func_800DD68C(s32 element);     /* take one away */
s32 func_800DD6F0(s32 element);     /* put one back */
s32 func_800DD798(s32 member, s32 level, s16 *list);   /* the elements of one level of the grid */
s32 func_800DD878(s32 member, s32 level, s32 n);       /* number of the slot */
s32 func_800DDA88(s32 kind, s32 side, s32 character, EquipmentUse *, Equipment *, s16 *list, s32 slot);   /* make a list of equipment; how many */
s32 func_800DDD44(s32 item);        /* take one away */
s32 func_800DDDA8(s32 item);        /* put one back */
void func_800DDE50(s32 x, s32 y, s32 n, s32 down, void *parts);   /* arrow of a list */
void func_800A4DE4(void);
void func_800A4E0C(void);
s32 func_800A4F44(void);
void func_800A5150(void);
void func_800A5188(void);
void func_800A52B0(MATRIX *m, SVECTOR *from, SVECTOR *at, SVECTOR *up);  /* camera */
void func_800A5490(u16 *clut, s32 n);
void func_800A54D4(void *image, s32 x, s32 y, s32 clutX, s32 clutY);
void func_800A550C(s32);
s32 func_800A5578(void);
void func_800A71F0(void);
void func_800A748C(void);
void func_800A74F0(void);
void func_800AB060(void);
void func_800ACACC(u32 *ot);
void func_800AD3C0(s32);
void func_800AD420(s32);
void func_800B6C28(void);
void func_800BB3EC(s32, s32 count, s32);
void func_800BB58C(s32 item, s32 count);
void func_800BF798(s32 character, s32 slot);
void func_800BFC20(s32);
void func_800C0658(s32 slot);
void func_800C08AC(s32 slot);
void func_800C08F4(s32 slot);
void func_800CEFC4(s32 x, s32 y, u32 *ot, s32 buffer, s32, s32);
void func_800CF120(s32, s32);
void func_800CF5FC(s32 sound);
void func_800CF664(s32 num, u8 *digits);
u8 *func_800CF764(s32, s32);     /* a name as text */
void func_800D489C(RECT *, RECT *);
void func_800D49D0(SVECTOR *v, s32 x, s32 y, s32 w, s32 h);
void func_800D65C4(void *dst, Glyph *glyph, s32);
void func_800D6900(void);
void func_800D6BD4(s32 x, s32 y, s32 w, s32 h);              /* clear part of the VRAM */
void func_800D6C58(s32 x, s32 y, s32 w, s32 h, void *p);     /* VRAM to memory */
void func_800D6C94(s32 x, s32 y, s32 w, s32 h, void *p);     /* memory to VRAM */
void func_800DC324(s32);
void func_800DC7EC(void *tim, s32 clutX, s32 clutY, s32 x, s32 y);   /* upload a texture */
void func_800DC308(void);
void func_800DC318(void);
void func_800DC498(s32 first, u16 count);
void func_800DC624(void);
/* A list of texts to turn into textures, one each frame. Only the Japanese messages of the
 * memory card and of the smith still use it, and the USA version just throws them away. */
void func_800DC8C8(void);        /* empty it */
void func_800DC8E8(char *sjis, s32 n);
s32 func_800DC930(void);         /* 1: all done */
s32 func_800DC9D0(void);
s32 func_800DC950(void);         /* do one */
s32 func_800DCA94(s32 character, s32 n);
void func_800DCADC(s32 character, s32 n, s32 v);
void func_800DDF50(s32 x, s32 y, void *parts);

#endif
