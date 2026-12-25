/* What the overlays that run on top of the field program (party screens, menus) share with
 * it; the main EXE is in engine.h. Fields and functions without a known meaning keep their
 * offset or address. */
#ifndef FIELD_H
#define FIELD_H

#include "engine.h"

/* Where a character's model and texture go. */
typedef struct {
    void *model;
    s32 unused4;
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
    s32 count;        /* how many of these it has */
    s32 motions;
    s32 scripts;      /* 0x08 */
} MotionFile;

/* Whatever stands or moves in an area: characters, doors, places that do something. */
typedef struct {
    MATRIX m;
    SVECTOR rot;      /* 0x20 */
    SVECTOR handPos, handRot; /* 0x28, when another object holds this one */
    u32 flags;        /* 0x38, 0x10: gone, 0x20: hidden, 0x4000: no model, 0x8000: off the screen, 0x20000: skips this frame */
    Fixed x, y, z;    /* 0x3C */
    s32 lastY;        /* 0x48 */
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
    s32 windowFlags;  /* 0xCC, for what it says, see objectSay */
    s16 windowX, windowY; /* the middle; 0: near the object */
    s16 windowColumns, windowRows; /* 0: as the text needs */
    Actor *actor;     /* 0xD8 */
    Actor *actor2;    /* the part on the other side of a surface */
    s16 standMotion;  /* 0xE0, numbers of motions */
    s16 walkMotion, runMotion;
    s16 fallMotion;   /* 0xE6, second half of a jump */
    s16 pausedMotion; /* 0xE8, a motion that waits now and then, -1: none */
    s16 idleMotion;   /* 0xEA, sometimes, when nothing happens */
    s16 turnMotionA, turnMotionB; /* 0xEC, one for each side */
    s16 climbMotionA, climbMotionB;
    s16 motion, lastMotion; /* 0xF4 */
    u16 walkAngle;          /* 0xF8, where to go; 0x8000: nowhere */
    u16 angle;        /* 0xFA */
    u16 lookAngle;    /* 0xFC, where it looks */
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
    u8 pad23F;
    s16 oldTurnSpeed; /* 0x240 */
    s16 climbY;       /* 0x242, height in the last frame, on a ladder */
    s16 surface;      /* 0x244, x, y or z where the second actor begins */
    s16 wait;         /* 0x246 */
    s16 unused248, unused24A;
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
    s16 unused26A;
    u8 answer;        /* 0x26C, line that the player has chosen */
    u8 unused26D;
    u8 model;         /* 0x26E, which of gAreaModels */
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
                takesKeyItem : 1, usesKeyItem : 1,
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
                groundInAir : 1, unusedBit20 : 1,
                pushable : 1,      /* 21: the leader gets through after a while */
                noRipples : 1, noDust : 1,
                hasSteps : 1,      /* 24: its steps are heard */
                steers : 1,        /* 25: walks in curves */
                actor2Hidden : 1,
                drawKind4 : 1,
                ownModel2 : 1,     /* 28: actor2 has another model */
                leanNow : 1,       /* 29: at once, not slowly */
                drawKind5 : 1,
                ownLight : 1;      /* 31: not that of the floor */
        } bit;
    } state;
    union {
        u32 w;
        u8 b[4];
        struct {
            u32 blendHow : 8,
                newMotion : 1,
                everyFrame : 1,    /* 9: is never left out when the motions are worked out */
                actorFlag8 : 1,
                hidden : 1,
                unusedBits : 20;
        } bit;
    } state2;
} FieldObject;

/* A triangle of the floor. */
typedef struct {
    s16 v[3];         /* its corners */
    s16 next[3];      /* the triangles behind its sides, -1: none */
    u8 ground;        /* what kind of floor, index into FieldMap.grounds */
    u8 padD;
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
    s16 unused12;
} TrailPoint;

/* 32 switches of an area; those of the last three are remembered. */
typedef struct {
    s16 area;         /* -1: none */
    s16 pad2;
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
typedef struct { s16 sound, volume, pan, pitch; } VoiceSound;

/* The sounds of an area. */
typedef struct {
    u16 count, pad2;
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
    u16 *layerScroll;         /* 0x98, one for each layer, never 0 */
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

/* State of the field program. Some of it is also used by address (gFieldLeader and so on). */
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
    s32 unused64, unused68;
    CVECTOR colors[64]; /* 0x6C, of the layers */
    Fade fades[2];    /* 0x16C */
    s16 leader;       /* 0x21C, object of the party's leader */
    u16 leaderBefore; /* 0x21E, while the party is sorted */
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
        s32 padC;
        s16 done;
        u16 angle;
    } regroup[3];     /* 0x2BC, places around the leader after it */
    s32 waterDepth;   /* 0x2F8 */
    s16 fadedOut;     /* 0x2FC, the screen is black or white */
    s16 carrySpeed;   /* 0x2FE, of a floor that moves */
    s16 exitEffect;   /* 0x300, how the picture goes when the area is left */
    s16 frameTime;    /* 0x302, vertical blanks for one frame */
    BattleChar party[6], monsters[6], others[6]; /* 0x304, for the effects */
    u8 partyObject[6], monsterObject[6], otherObject[6]; /* 0x664, 0xFF: none */
    u8 pad676[2];
    Vec3 scale;       /* 0x678, of the picture gScreenCopies2[1] */
    u8 pad684[4];
    SVECTOR rot;      /* 0x688, of the same */
    s32 copyDepth;         /* 0x690, where it is in the ordering table */
    s32 shakeX, shakeY; /* 0x694, << 16, the picture shakes */
    s32 shakeStepX, shakeStepY;
    u32 voicesKept;   /* 0x6A4, a bit for each: goes on when the area is left */
    SVECTOR ear;      /* 0x6A8, where steps are heard from */
    s32 near, far;    /* 0x6B0, up to there they are loud; from there on silent */
    s16 shakeToX, shakeToY; /* 0x6B8 */
    s16 shakeLeft;    /* frames */
    s16 fighter;      /* 0x6BE, the object that a battle starts at, -1: the leader */
    s16 stepKind[4];  /* 0x6C0, for the four kinds of ground */
    s16 stepVolume;   /* 0x6C8 */
    s16 speakerTurn;         /* 0x6CA, added to the angles of those that speak, to choose the side of the window */
    union {
        u32 w;
        struct {
            u32 scriptScrolls : 1,
                leaderHeld : 1,    /* 1: the player cannot move the leader */
                windowAsks : 1,    /* 2: the player chooses or enters something in the newest window */
                gathers : 1, gatherRuns : 1, movieEffect : 1, partySorted : 1,
                leanNow : 1,       /* 7: all objects, at once with the floor */
                noBorders : 1,     /* 8: the picture may leave the area */
                scrollsAtOnce : 1, /* 9: not slowly */
                showsCopy : 1,     /* 10: gScreenCopies2[1] is drawn */
                noSwitch : 1,      /* 11: Select does not change the leader */
                noMenu : 1,        /* 12 */
                noItemWindow : 1,
                softReset : 1,     /* 14: is possible */
                alwaysRuns : 1,    /* 15 */
                ownName : 1,       /* 16: Serge's name and ... */
                ownFace : 1,       /* 17: ... face do not change when he looks like model 0x31 */
                otherFace : 1,     /* 18: Kid has face 0x5B */
                notBusyWhenHeld : 1, unusedBits : 12;
        } bit;
    } bits;           /* 0x6CC */
} FieldState;

/* A place with four corners; the scripts want to know who is in it. */
typedef struct {
    struct { s16 x, y, z; } v[4];
} Zone;

/* A movie that is going to be played. */
typedef struct {
    s32 area, entrance; /* where to go after it, if ownArea is not 0 */
    s32 file;
    s32 number;
    s16 x0, y0, x1, y1; /* 0x10, in the VRAM, for both frame buffers */
    s32 first, soundOffset, last; /* 0x18, frames */
    u16 kind;
    s16 unused26;     /* 0x26 */
    s16 mode;         /* 0x28, 0: only the movie, 1: the field goes on while it plays */
    s16 place;        /* 0x2A, see filmSetPlaces */
    s16 flags;        /* 0x2C, 0x200: buttons end it */
    s16 placeWanted, newPlace; /* 0x2E */
    s16 stop;         /* 0x32 */
    s16 ownArea;      /* 0x34, 1: evAreaAfterMovie has said where to go */
    s16 volume;
} Movie;

/* Where a movie is read from the disc. */
typedef struct {
    u8 *dest;
    volatile u32 sector, first, last;
    volatile s32 frame;
    volatile s32 mode;  /* 0x14, for CdlSetmode */
    volatile s32 unused18;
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
    volatile s16 unused2;
    volatile u16 state; /* 2: complete */
    volatile s16 unused6;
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
    u16 zeros[20];    /* 0x2A */
    u16 change;         /* 0x52, 0: none, 1: a line came at the top, 2: at the end, 3: all are new */
    u16 next;           /* 0x54, the line that has to be made */
} ListLines;

/* Texts to turn into textures (see textQueueClear). */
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
    u8 flags;           /* 0x20: cannot be taken apart, 0x80: cannot be sold */
} EquipmentUse;

/* A line in the list of the movies. */
typedef struct { s32 first, soundOffset, last, kind, file, volume; } MovieInfo;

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
    s16 *zeros;         /* 0x2C, a 0 for each letter, not used */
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
    s16 unused48E;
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
                unusedBits : 7;
        } bit;
    } state;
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
typedef struct { u16 start, columns, rows, width; } FieldText;    /* width: in pixels */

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
    s16 pad37A;
    s32 step;         /* 0x37C */
    Fixed color;
} ScreenCopy;

/* A model that belongs to the area, and where its texture goes. */
typedef CharSlot AreaModel;

typedef struct { s32 w[0x2200]; } CharModel; /* room for a character's model */

typedef struct { Controller first, unused, second; } Controllers;
#define CONTROLLERS (*(Controllers *)&gControllers)

/* The stack in the scratchpad (faster memory) and back. */
#define SetSpadStack(addr) __asm__ volatile("move $8, %0\n\tsw $29, 0($8)\n\taddiu $8, $8, -4\n\tmove $29, $8" : : "r"(addr) : "$8", "memory")
#define ResetSpadStack() __asm__ volatile("addiu $29, $29, 4\n\tlw $29, 0($29)" : : : "memory")

/* A font made of textures: offsets of the letters. */
typedef struct {
    u8 pad0[0xC];
    u16 letters[1];
} Font;
typedef struct {
    u16 pieces, pad2;  /* 0x00, 0: the letter does not exist */
    s16 x, y;
    u8 u, v;
    u16 clut;
    u8 w, h;
    u16 tpage;
} FontLetter;

/* main EXE; not in engine.h because some effects declare them with a type of their own */
extern MATRIX *gParentMatrix; /* if set, characters move and turn with it */
void SetTile(void *p);         /* start a TILE */
void SetLineF2(void *p);       /* start a LINE_F2 */
void actorSetDraw(Actor *, void *);
extern void *gMenuTexts;         /* messages of the menus, "mess" */
extern s32 gShopNumber;           /* number of the shop */
extern s32 gMenuResult; /* what the menu gives back, for variable 0x4C */
extern s32 gColumnIsActive; /* the letters are bright */
extern s32 gSaveForbidden;           /* saving is not allowed here */
extern s32 gCardBlockLast, gCardLast;   /* place in the list of files and card, for next time */
extern s32 gDepthShift;           /* how far a depth is shifted right for its place in the ordering table */
extern s32 gSaveSettings;           /* settings, 1: remember the cursor */
extern s32 gMenuItemLast;           /* item of the menu, for next time */
extern u32 gButtonsField, gButtonsFieldMore, gButtonsBattle, gButtonsBattleMore;   /* actions of the buttons, 4 bits each */
extern u8 gDevEndlessElements;
extern u8 gVibrationOn;            /* controller vibration is on */
extern u8 gResetAllowed;
extern s32 gButtonsUnmapped, gButtonsStandard;
extern s8 gVblankReadsButtons;
extern s32 gWindowFrame;
extern u8 gPadHasSticks;
extern s8 gPadVibration;
extern s16 gVblankButtons;
extern SVECTOR gLightDirection;       /* direction of the light */
extern SVECTOR gEyePlace;       /* place of the eye, for highlights */
void colorDarken(s32, u8 *, u8 *, u8 *);
void actorPlainOn(void);
void actorPlainOff(void);
s32 buttonForAction(s32, s32 action); /* the button for it */
void toolsNotify(s32);
void taskMemoryMake(s32, s32);
void taskMemoryFree(void);
void genStop(Resource *);
void memShrink(void *, s32 size);
void soundSetMono(s32 mono);
void modelCountFaces(Model *, s32 *);
void modelMoveTexture(Model *, s32 x, s32 y);
void modelSetClut(Model *, s32 x, s32 y);
void actorCountFaces(Actor *, s32 *);
void actorDrawWeapons(Actor *, u32 *ot);  /* draw its weapons */
s32 VectorNormalSS(SVECTOR *v0, SVECTOR *v1);
u8 *strtok(u8 *s, u8 *sep);
extern u8 gTextArchive[];          /* archive of texts */
extern u32 gControllers;           /* buttons */
#define PAD (*(Pad *)&gControllers)
extern u16 gPadRepeat;           /* buttons just pressed, repeating */
void startModeSet(s32);          /* what comes next: 0: New Game, 1: Continue, 2: New Game+, 3: Continue+ */
void settingsReset(void);        /* back to a new game's settings */
void controllerSetVibration(s32 isOn); /* set gVibrationOn */
s32 soundIsPlaying(u32 voices);   /* 1: such a sound plays */
void filesCancel(void);
s32 _card_info(s32 port);
s32 _card_load(s32 port);
s32 biosFontGet(s32 sjis);     /* find a letter in the BIOS font, or -1 */
void EnterCriticalSection(void);
void ExitCriticalSection(void);
s32 formatText(char *dst, const char *fmt, ...);      /* sprintf */
void dbgTextReset(void);
void soundPlay(s32 sound, s32 voices, s32 pan, s32 volume);
void modelSetFlags(Model *, s32);
void modelSetColor(Model *, CVECTOR *color);
void modelSetBlend(Model *, s32);
void modelSetDepth(Model *, s32);

extern u8 gBattleKeepsSong;
extern u8 gFieldStateSaved; /* a battle interrupts the field: its state is in gVramKept */
extern void *gUnusedLeaderPlace; /* only set */
extern u8 gOtShift;
extern u8 gFromDisc;            /* running from the disc; 0: from the developers' PC */
extern u8 gNoTestTools;
extern u8 gNoTestSettings;
extern u8 gTimeShifterAllowed;
extern u8 gDiscNumber;            /* the disc that is in the drive */
extern s32 gSaveKeyItems2; /* gSave.keyItems[1]; 0x20000000: Time Shifter */
extern u8 gShowsWorldName;            /* the world map shows which world it is, home or another */
extern void *gAreaTextureFile; /* third file of an area */
extern void *gWindowPictureFile;
extern VoiceSound gVoiceSounds[8];
extern s32 *gFieldCommonFile;          /* images and sounds that are always needed in the field */
extern s32 gScreenLeaveStep;           /* what becomes of the picture of the last screen, -1: nothing */
extern s32 gAilmentFrames;
extern s32 gPartyObjectsBefore[];
extern s32 gStartMode; /* from the title: 2, 4: New Game+ */
extern s32 gSongInPieces; /* the sounds of the next song are loaded piece by piece */
extern s32 gSongWanted, gSongHandle, gSongVolume;
extern u8 gVramKept[];          /* a part of the VRAM is kept here */
extern u8 gFieldInScene; /* story byte 0x36: no pause, menu or change of the leader */
extern u16 gLoadingBits; /* what is being loaded, as bits */
extern s16 gAreaAheadState; /* 0: the files loaded ahead are not wanted */
extern s16 gAreaAhead;           /* the area that is being loaded ahead, -1: none */
extern void *gAreaFile0, *gAreaFile1; /* the two files of an area */
extern s32 gSongSoundsNumber; /* the file of its sounds */
extern s32 gPoisonSteps; /* walking 2, running 5; at 0x80 poison hurts */
extern s32 gBurnFrames; /* every 0xF0 frames characters with bit 0 of their ailments lose 4 HP */
extern s32 gPartyBefore[];
extern s32 gSongNumber; /* the song, -1: none */
extern s32 gSongChangeStep; /* step of songChangeStep, -1: nothing to do */
extern u8 gWorldNameAllowed;            /* that can be switched on and off in the pause screen */
extern u8 gFieldBattle, gBattleResult; /* in a battle; its end */
extern u8 gAreaCommonLoaded;
extern u16 gBattleFlags; /* last argument of the battle command: 4: portraits are 0x3B, 0x10: no victory song, 0x20: the old song does not come back */
extern u32 gVoicesToStop; /* as bits */
extern u8 gFirstFieldStart;
extern s32 gAilmentRandom; /* 0 to 0x1FF, for the time of an ailment */
extern u8 gAreaLoaded, gSongFadesIn;
extern void *gFieldTextArchive;
extern s32 gCdBytesLeft;           /* how much of the file is still missing */
extern u16 gPadRaw;
extern u16 gCpuLines, gGpuLines;
extern u16 gUnusedPadAngle; /* only set */
extern s32 gLastFrameTime;
extern void *gDiscFiles[];       /* tables of the files on the disc */
void battleLoad(void);
void saveDataInitNewGame(void);
void areaLoad(void);
void areaLoadCommon(void);
void loadingSet(s32);
void loadingClear(s32);
void areaLoadAfterBattle(void);
void areaBitsClear(void);
s32 songChangeStep(s32);
s32 songChangeVolume(s32 song, s32, s32, s32 volume);
void lightOff(s32);
s32 PCclose(s32);
void toolsFileLoaded(void *, s32, s16);
u8 timelineIsRunning(s32 name);
void dbgSetNarrow(u8);
void cameraScriptEndByName(s32);
void cameraSetLens(s32);
void SetSprt16(void *p);         /* start a SPRT_16 */
s32 NormalClip(s32 sxy0, s32 sxy1, s32 sxy2);
void dbgFontLoad(s32 x, s32 y);
void dbgTextWindow(s32, s32, s32, s32, s32, s32);
void timLoad(s32 *tim);
void timLoadAt(void *file, s32 clutX, s32 clutY, s32 x, s32 y);
u32 unpackedSize(void *);        /* size of the data in a file */
void effectsReset(void);
void memSetKind(s32);
void *memMoveUp(void *, s32);
s32 memLargest(void);            /* free memory */
void softReset(void);
void instructionCacheClear(void);
void discSetMode(s32 mode);      /* CdlSetmode */
s32 sectorsLoad(s32 sector, void *dst, s32 size, s32 how);
u32 songPlay(void *);
void songStop(s32 song);         /* stop it */
s32 songForget(void);            /* forget it */
void soundPlayData(void *, s32 voices, s32 pan, s32 volume);
void soundStop(s32 tag, s32 voices);         /* stop sounds */
void soundSetSpeed(s32);         /* speed of the sounds: 2: four times, 0: normal, -1: half */
void soundVolume(s32 tag, s32 voices, s32 volume);
void soundPan(s32 tag, s32 voices, s32 pan);
void songVolume(s32 song, s32 volume);
void actorFileToOffsets(void *);
void initActors(void);

/* field program */
extern u8 gFaceOfModel[][2];       /* the face for a speaker: if it looks to the right, to the left */
extern s16 gWindowPieces[];         /* window pieces, 7 values each */
extern s16 *gLayerScroll; /* x, y of each layer of the background */
extern u8 gNewGamePlusStarting;          /* a New Game+ is starting */
extern u8 gMonsterMenuRuns;
extern s32 gBufferIndex;         /* index of the frame buffer being filled */
extern FieldState gField;
extern s16 gFieldLeader;
extern s16 gScriptVar3F;
extern u8 gPartyScreenOpen;          /* a party screen is open */
extern SaveData *gOldSave;   /* the finished game a New Game+ starts from */
extern u8 gPartyModelLoading;
extern CharSlot gCharSlots[];
extern s32 gDevScrollX, gDevScrollY; /* scrolling by hand, for the developers */
extern u8 gAilmentIcons[];        /* icons of the ailments, 4 values each: u, v, width, height */
extern u16 gPartyTexturePlaces[];       /* place in the VRAM for the texture of each party member: x, y */
extern u8 *gScriptCode;         /* the code of the scripts */
extern Zone *gZones;       /* places of the area */
extern s16 gBufferWidth;         /* 320 */
extern u8 gDevScrolls;          /* the developers scroll by hand */
extern void *gMenuProgram, *gMenuTextFile, *gMenuPictureFile, *gMenuPicture;
extern void *gMenuProgramPlace;
extern u16 gWaveCopyPlaces[30];   /* parts of the screen for gField.waveCopy */
extern u8 gDriveAnswer[];        /* answer of the drive */
extern u32 gDiscOt[2][4];
extern void *gFadeCopy;       /* picture that fades out */
extern TILE gFadeCopyTiles[2];
extern DR_MODE gFadeCopyModes[2];
extern u8 gAreaHasSounds;
extern s32 gPoisonPulse; /* frames that the picture still swells because of poison */
extern s32 gFrameStart, gFramesLost;
extern POLY_FT4 gSpeedMarks[3][2]; /* the marks for a game that runs fast or slow */
extern POLY_FT4 gAilmentPolys[4][2]; /* icons of the ailments */
extern u8 gAilmentsShown[4];       /* those that are shown */
extern s32 gPortraitsBefore[3];
extern SoundSource gSoundSourceNow;
extern FieldMap gFieldMap;
extern MATRIX gFieldCamera;      /* in gFieldMap */
extern FieldObject *gMapObjects; /* the objects of gFieldMap */
extern u16 *gFieldWaterDepth;
extern u8 gMotionsLoading, gStandInWanted;
extern s32 gDevFramedObject;
extern u16 gButtonsSince; /* all buttons since the script forgot them */
extern u8 gModelUvMoved[0x20]; /* models whose texture coordinates are moved already */
/* What the script or a button asked for, fieldMenuOpen does it: gMenuWanted the menu, gMonsterMenuWanted choose monsters (ov_monmenu), gSaveAtEndWanted save after the end,
 * gStartScreenWanted the start screen, gNewGamePlusWanted the start of a New Game+, gNameEntryWanted give a name, gMenuByPlayerWanted the menu (button), gElementShopWanted the element shop,
 * gTraderWanted the trader, gSmithWanted the smith, gPartyScreenWanted choose the party. */
extern u8 gMenuWanted, gDevFlagA6, gAreaChangeWanted;
extern s32 gDevScreenWindow[4]; /* part of the screen that command A6 shows: x, y, width, height */
extern u8 gMonsterMenuWanted, gKeyItemWindowIsOpen;
extern s16 gSwitchDelay; /* frames until the player may change the leader or open the menu */
extern DVECTOR gShake;     /* how far the picture is shaken */
extern s16 gShakeY;         /* in it */
extern s16 gAreaSoundCount; /* sounds of the area itself */
extern void *gSmallProgram;       /* a program that is loaded for a moment */
extern u8 gWavesOn, gEntrance, gSaveAtEndWanted;
extern TILE gDiscTiles[2];
extern u8 gBattleWanted;
extern AreaScript *gAreaScript;
extern SoundList *gAreaSounds;
extern s16 gFieldWavesEnd, gFieldWaveDepth; /* in gField */
extern s32 gFieldFadeLeft;         /* there too */
extern s16 gFieldFadeOn;         /* in gField */
extern u16 gFieldButtons, gFieldPadAngle;
extern s32 gFieldWaterDepthNow;
extern s16 gFieldFadedOut, gFieldExitEffect;
extern volatile u32 gFieldVoicesKept;
extern u32 gFieldBits;
extern POLY_FT4 gDiscMessage[2]; /* message while the disc is changed */
extern u16 gHeld, gHeld2;   /* buttons held: of the first controller, the second */
extern u8 gFaceWaits, gUnused4183;
extern u8 gFieldHidden; /* only the movie is drawn */
extern u8 gStartScreenWanted;
extern Resource *gFieldTools; /* file with the tools of the field */
extern s16 gZoneCount;
extern s32 gSoundSourceCount;         /* how many in gSoundSources */
extern u8 gMovieRuns;
extern s16 gLeaderPlace[3];      /* place of the leader */
extern u8 gOtherObjects[];
extern u8 gNewGamePlusWanted, gNameEntryWanted;
extern s8 gMenuDelay; /* frames until the menu may open */
extern s16 gFirstFrames; /* frames of a new area in which everything counts as visible */
extern u8 gMenuByPlayerWanted, gElementShopWanted;
extern volatile s32 gFrameLines;
extern ScreenCopy gScreenCopies[2];
extern FileLoad gMenuFileLoads[4];
extern s32 gLeaderDepth;
extern s32 gFieldVoices; /* voices of the sound chip that the field uses, as bits */
extern u8 gKeyItemListRuns;
extern u8 gPartyObjectNumbers[];
extern u8 gDiscChangeWanted;
extern u8 gMonsterObjects[];
extern DR_MODE gDiscModes[2];
extern ScreenCopy gScreenCopies2[2];
extern u8 gDevView, gTraderWanted;
extern AreaModel gAreaModels[];
extern s32 gDrawStartLine;
extern void *gDiscPicture;
extern u8 gMovieWanted, gSmithWanted;
extern s16 gGatherTimeLeft; /* frames that evPartyWait waits at most */
extern s32 gAreaVar34;
extern u8 gAreaIsSetUp; /* the scripts run for the first time: loading waits at once */
extern BattleChar gOtherChars[6];
extern s16 gAreaModelCount;         /* how many models in gAreaModels */
extern DVECTOR *gLayerSpeeds;
extern u8 gBattlePrepared;
extern void *gAreaTools; /* file with the area's tools */
extern s32 gMonsterCount, gAreaSongVolume;
extern u8 gBattleSongLoading;
extern u16 gJustPressed2;         /* the second controller: just pressed */
extern u8 gGathering; /* the party is called together */
extern SoundSource gSoundSources[9];
extern u8 gBattleStarts; /* the area ends with a battle */
extern u16 gPressed2;
extern s16 gAreaRunStops;
extern u8 gSoundsLoading, gWindowPictureLoading, gKeyItemUsed;
extern s16 gScriptVars[0x400];  /* variables of the scripts; the first half is saved */
extern BattleChar gPartyChars[6], gMonsterChars[6];
extern u8 gAreaSongWanted;
extern u8 gPartyScreenWanted;
extern DVECTOR gDrawOffsets[2];
extern u16 *gTileLayers, *gTileDepths; /* layer and depth of each tile, while an area is set up */
extern DVECTOR gBgOffsets[2], gLayerOffsets[2];
extern RECT gFadeWindows[2][2];
extern u16 gWaveOffsets[2][2], gWaveBackOffsets[2][2];
extern DR_OFFSET gDrawOffsetPrims[2], gWaveBackPrims[2], gWaveOffsetPrims[2], gDrawOffsetPrims2[2];
extern FloorHit gFloorHits[8], *gFloorHitOrder[8];
extern s16 gButtonsOffFrames;         /* frames until the buttons work again */
extern s32 gFilmShows24Bit; /* the picture on the screen has 24 bits for each dot */
extern s32 gTouchedBox1, gTouchedBox2;   /* objects that the leader runs into, -1: none; the first two are boxes */
extern s32 gTouched1, gTouched2, gTouched3;
extern s32 gModelDrawKinds[], gFootBones[];   /* ways to draw a model; bones of the feet */
extern u16 gObjectFrames;
extern TrailPoint gTrails[2][128];
extern s16 gFieldStepVolume;           /* volume of the steps, 0x80 is normal */
extern Resource *gRipples, *gFootRipples, *gFootDust; /* particles: ripples, ripples at the feet, dust */
extern s32 gVisibleChecks, gStepVoice;
extern TilePair gDevFrameTiles;
extern s32 gScriptObjectIndex;           /* the object whose script runs */
extern AreaBits gAreaSwitches[3];
extern s32 gAreaSwitchesNow;           /* in it */
extern FieldObject *gScriptObject;  /* the object whose script runs */
extern s32 gScriptWaits;           /* 1: the script waits until the next frame */
extern s32 gCommandsLeft;           /* how many commands it can run in this one */
extern s32 gGatherX, gGatherZ;   /* x, z of the leader when the party is called together */
extern s16 gFieldLayerCount;           /* how many in gLayerSpeeds */
extern s16 gFieldWaves, gFieldCarrySpeed;   /* in gField */
extern void *gSoundsFile;
extern u16 gEncounter;           /* the kind of battle */
extern s32 gSaveMoney;
extern u8 gBattleGround;
extern s32 gSongBefore, gSongPlaceBefore;
extern s32 gPartyChar1, gPartyChar2;   /* the second and third of gParty */
extern u8 *gSong;
extern s32 gLeaderZone;           /* the zone that the leader is in, -1: none */
extern s32 gMoviesDisc1[], gMoviesDisc2[];   /* the movies of disc 1 and 2, 6 values each (MovieInfo) */
extern u8 (*gScriptBytes)[4];      /* bytes that the scripts keep */
extern s32 gFieldFollowDy;           /* in gField */
extern s16 gFieldFollowed;           /* there too */
extern u8 gFaceLoading;
extern FileLoad gCharFileLoads[3];   /* a character's model and texture that are being loaded */
extern Movie gMovie;
extern s32 gScriptStops; /* 1: the script is done for this frame */
extern s32 gJoinsInArea;           /* 1: somebody new gets their object while the area goes on */
extern s32 gFilmScrolls;           /* a movie of kind 4 */
extern s32 gMovieUnused6738;
extern s32 gFilmSpeed;           /* 2: a movie of kind 3 or 4, else 1 */
extern u16 gButtonAngles[16];       /* directions of the buttons */
extern s32 gWindowLetterPlaces[];         /* place of the letters of each window in the VRAM */
extern FieldWindow *gWindows[5];
extern s32 gStickDistance, gStickDistanceNow;   /* how far the stick is moved */
extern s32 gChoiceFirst, gChoiceLast;   /* first and last line that can be chosen */
extern s16 gFacesLoaded[4];        /* the faces that are loaded, -1: none */
extern s32 gFaceSlotNext;           /* the place for the next one */
extern s32 gFaceWanted;           /* the one that is being loaded, -1: none */
extern u16 *gFacePicture;          /* its picture */
extern s32 gAreaIsNew;           /* 1: a new area, 0: back to the same one */
extern PaletteChange gWhiteList[32];
extern s32 gWhiteListNext;           /* the next place there */
extern s32 gFilmFrame;           /* the frame that the movie is at */
extern s32 gFluAngle;           /* for the angle by which somebody with the flu goes astray */
extern s32 gRunSettings;           /* what the buttons do: 1: runs without the button, 2: the stick runs */
extern s32 gPartyObject1, gPartyObject2;   /* the second and third of gPartyObjects */
extern Vec3 gFieldCopyScale;          /* gField.scale */
extern SVECTOR gFieldCopyRot, gFieldEar;   /* gField.rot, .ear */
extern s32 gNameEntryWho;            /* who gets a name */
extern u8 gMonsterChoiceRow;
extern u8 gMojoName[];
extern void (*gMoreCommands[])(void);
extern void (*gScriptCommands[])(void);
extern u8 gWindowIsOpen[5];          /* for each window: is it there, */
extern u8 gAllCapitals[5];          /* 1: only capitals, */
extern u8 gWordCase[5];          /* 1: the next letter is a capital, 2: all, 3: the next one, but only for model 0x23, */
extern u8 gNameEndings[5];          /* 1: names get a y, 2: an i */
extern POLY_FT4 gHandPolys[4];    /* the hand of the player, for both frame buffers; then the arrow */
extern u8 gNumberTexts[][8];        /* numbers as text */
extern u8 gDialectOfModel[];           /* for each model: the row of its words */
extern s32 gPowersOfTen[8];         /* 10000000 ... 1 */
extern u8 gTextColors[][3];        /* the colors of the text */
extern u8 gNameEdited[0x14];       /* a name that is changed */
extern FieldText *gAreaTexts;     /* the texts of the area */
extern u8 gKeyItemOrder[0x40];       /* the key items in the order of the list */
extern u8 gKeyItemList[0x40];       /* those that are there, 0xFF: no more */
extern u8 gPartyChangeAllowed; /* the Tele-porter and so on work here */
extern s16 gKeyItemTop;            /* the list of the key items: the row at the top, */
extern s16 gKeyItemScrolls;            /* 1: it scrolls down, 2: up, */
extern s16 gKeyItemSlide;            /* how far it still is below its place, */
extern s16 gKeyItemSlideSpeed;            /* how fast it comes, */
extern void *gKeyItemBackground;            /* the picture behind it, */
extern s16 gKeyItemColumn, gKeyItemRow asm("gKeyItemColumn+2"); /* column and row of the hand, */
extern s16 gKeyItemScrolled;            /* pixels that it has scrolled */
extern Resource *gMovieEffect;      /* the effect that belongs to the movie */
extern s32 gMovieNotShownYet;            /* 1: the picture is not shown yet */
extern s32 gMovieIs24Bit;            /* 1: the movie has 24 bits for each dot */
extern s32 gBitsRead;            /* for movieNextColor5: bytes that are read, */
extern u32 gBitWord;            /* the word that is being read, */
extern u32 *gBitNext;           /* the next one, */
extern u32 *gBitDots;           /* where the next dots go */
extern u16 gCopyOffsets[2][2], gCopyBackOffsets[2][2], gCopy2Offsets[2][2], gCopy2BackOffsets[2][2];
extern u8 *gStatePointer;            /* place in the saved state */
extern volatile s32 gFilmPictureNew;   /* 1: a new picture is ready to be shown */
extern MATRIX gMovieCamera;         /* the camera of the movie */
extern s32 gMovieDistance;            /* its projection distance */
/* the film player */
extern SoundStream gSoundStream;
extern volatile s32 gStreamPart;   /* gSoundStream.part */
extern volatile s32 gFilmNoRestart;   /* 1: filmVblank does not start the disc again */
extern s32 gFilmVblankCall[];          /* filmVblank in the list of what every vertical blank calls */
extern MovieDecoder gMovieDecoder;
extern void *gVlcTable;          /* the table for DecDCTvlc */
extern s32 gFilmDecodes24Bit;            /* 1: the picture has 24 bits for each dot */
extern s32 gFilmWidth, gFilmHeight;   /* size of the picture */
extern s32 gFilmOldDirectory;            /* the directory that was open before */
extern s32 gFilmSoundOffset; /* with the first frame 1: the sound starts loud, else it fades in */
extern s32 gFilmPlacesWanted;            /* 1: another place was asked for, */
extern s32 gFilmPlacesNew;            /* 1: it is in gMovieDecoder.newRect */
extern s32 gFilmX0, gFilmY0, gFilmX1, gFilmY1;   /* x and y for both frame buffers, */
extern s32 gFilmIs24Bit;            /* 1: 24 bits for each dot */
extern u32 gFilmPicture;            /* address of the picture that is being decoded */
extern s32 gFilmUnused6680;
extern DISPENV gFilmDispEnv;
extern s32 gFilmFrames;            /* frames */
extern RECT gFilmScroll1, gFilmScroll2;
extern s32 gFilmLines;
extern u8 gFilmOnDevPc;    /* 1: the movie is on the PC of a developer */
extern s32 gFilmUnused66C0;
extern s32 gFilmSectors;
extern MovieSector gFilmSector;
extern volatile s32 gFilmSoundPauses;   /* 1: the sound pauses */
extern s32 gFilmUnused66F0;
extern volatile s32 gFilmSoundNext;   /* the next part of the sound for the SPU */
extern volatile s32 gFilmWaitsForLines;   /* the picture that scrolls: 1: it waits for more lines, */
extern volatile s32 gFilmLineRead;   /* the next line from the disc, */
extern u8 *gFilmScrollDots;            /* its 0x110 lines of 0xD8 dots, */
extern volatile s32 gFilmTopLine;   /* the one at the top, */
extern volatile s32 gFilmLinesWaiting;   /* lines that were not shown yet */
extern volatile s32 gFilmVblankRuns;   /* 1: filmVblank is running */
extern volatile s32 gFilmSoundRead;   /* the next part of the sound from the disc */
extern MovieHeader *gFilmHeader;
extern s32 gFilmLast;            /* the last frame */
extern volatile s32 gFilmPicturesRead;   /* pictures that have been read */
extern volatile s32 gFilmDecodeNext;   /* the next picture to decode */
extern u8 *gFilmMemory;            /* memory of the pictures */
extern volatile u8 gFilmSectorWaits;    /* 1: the disc has a sector, but the MDEC was using the DMA */
extern volatile s32 gFilmDecodes;   /* 1: the picture is being decoded */
extern volatile s32 gFilmSoundCount;   /* parts of the sound that have been read */
extern volatile u8 gFilmSoundThere[8]; /* 1: there is a part of the sound */
extern MovieStream gMovieStream;
extern u8 gFilmUnused6790;
extern u8 *gFilmSoundBuffer;            /* 8 parts of the sound */
extern MovieBuffer gFilmBuffers[8];
extern volatile s32 gFilmReadNow;   /* the picture that is being read */
extern s32 gFilmFadesOut;            /* 1: the sound fades out */
extern volatile s32 gFilmSoundWaits;   /* 1: the sound has to wait for the disc */

extern s32 gPcFile;            /* file on the PC */
/* the lists of the menus */
extern Fixed gListArrows[];        /* for the arrows of a list: how far they have moved, << 16 */
extern s32 gTextQueueDelay;            /* frames until the first text */
extern TextQueue gTextQueue;
extern ListLines gListLines;
/* drawing */
extern s8 gDevKeysShown;             /* 1: show the buttons that are held */
extern CVECTOR gModelColor;        /* color of what is drawn; cd: 2: semitransparent, */
extern CVECTOR gModelWaterColor;        /* under water, */
extern u16 gModelTPage;            /* texture page */
extern u16 gJustPressed;         /* buttons just pressed, without repeat */
extern u16 gPressed;         /* buttons just pressed */
extern volatile u8 gPictureReady; /* a new picture is ready */
extern s32 gLoadingSlot; /* place in the party whose model is being loaded */
extern s32 gLoadingCharacter;
extern s32 gHandFrame; /* 0 to 31, for the moving hand */
extern Font *gMenuFont; /* font of the menus */

void areaSetUp(void);
void fightersClear(s32 list);
void fieldStateClear(void);
void areaFree(void);
void fieldButtonsClear(void);
void areaPrepare(void);
void matrixUnit(MATRIX *matrix);
void matrixCopyMove(MATRIX *matrix, MATRIX *from);
void matrixCopyTurn(MATRIX *matrix, MATRIX *from);
void frameTimeStart(void);
void menuProgramLoad(s32 program);
s32 areaLoadAhead(s32 area);
void partyModelsLoad(void);
void partyModelsFree(void);
void newGamePlusInit(void);
s32 areaRun(void);
void areaChangeFrame(void);
void partyRestore(void);
void areaThirdFileUnpack(void);
void areaShow(void);
s32 areaLeave(void);
void fieldInit(void);
void areaMemoryMake(void);
void fieldFilesUnpack(void);
void placeSoundVolume(s32 id, s32 target, s32 frames);
void placeSoundAdd(s32 object, s32 sound, s32 x, s32 z, s32 y, s32 volume, s32 once);
void placeSoundsClear(void);
void *areaSoundGet(s32 n);
void fieldSoundPlay(s32 sound, s32 voices, s32 pan, s32 volume);
void placeSoundsStep(void);
s32 objectToScreen(s32 object, s32 *x, s32 *y, s32 dy);  /* where it is on the screen */
void drawOffsetSet(void);
void scrollStep(s32);
void bgTilesJoin(void);
void bgTileMake(Tile *, u32 *, s32);
void bgMake(s32 *);
void bgFree(void);
void screenFadeInit(s32);
void screenFadesDraw(void);
void screenFadeStart(s32 i, s32 frames, s32 r, s32 g, s32 b, s32 abr);
void fadeInFromWhite(s32 frames);
void fadeOutToWhite(s32 frames);
void shadowMake(Shadow *);
void wavesStart(s32);
void bgStpOn(void);
void bgStpOff(void);
void wavesChange(s32, s32, s32, s32, s32, s32, s32 frames);
void wavesDraw(u32 *ot);
void wavesStop(void);
void planeHeight(SVECTOR *corner0, SVECTOR *corner1, SVECTOR *corner2, SVECTOR *point, VECTOR *normal);
void triangleCenter(s32 triangle, s32 *out);
s32 floorFind(s32 x, s32 z, SVECTOR *outPoint, VECTOR *outNormal, s32 wanted, s32 mode);
s32 floorWalk(FieldObject *, Vec3 *pos, Vec3 *move, SVECTOR *out);
s32 length3(s32 x, s32 y, s32 z);         /* length of a vector */
s32 length2(s32 x, s32 y);
s32 length1(s32 x);
s32 wallSlide(s16 angle, SVECTOR *wall, VECTOR *move);
s32 playerIsBusy(void);
void objectsAlloc(void);
void objectsFree(void);
void shadowsDraw(u32 *ot);
void svectorClear(SVECTOR *);    /* all 0 */
void objectsFrame(u32 *ot);
void objectsMove(void);
void objectsTurn(void);
void leaderTouch(s32 object);
void objectsPrepare(void);
void leaderChange(void);
void areaBitsSelect(s32 area);
void vectorClear(VECTOR *);     /* all 0 */
s32 variableGet(s32 variable);     /* of the scripts */
void variableSet(s32 variable, s32 value);
s32 scriptArg(s32 n);       /* argument of a script command */
s32 busyAreaChange(void);
s32 busyBattle(void);
s32 busyAny(void);
void objectSetPartyModel(FieldObject *, s32);
void facesClear(void);
void scriptsRunAll(void);
void scriptsStartArea(void);
void whiteListClear(void);
void whiteListApply(void);
void evGameReset(void);
void windowWhiteClutMake(void);
void windowsInit(void);
s32 windowIsOpen(void);
void windowsCloseAll(void);
void keyItemListRun(u32 *ot, s32 buffer);
void windowsRun(u32 *ot, s32 buffer);
void windowsNumber(void);
void keyItemListCheck(void);
s32 movieBehindField(s32);
void vramMove(s32 x, s32 y, s32 w, s32 h, s32 toX, s32 toY);        /* move a part of the VRAM */
void movieRun(void);
void fieldSoundsHush(void);
void fieldSoundsFadeIn(void);
void fieldStateSave(void);
void scriptRunAtOnce(s32);
void fieldStateRestore(void);
void cameraFreePaths(void);
void screenCopyColor(u8 color, s32 n);
void drawAndShowNow(void);
void screenCopyFadeStart(s32 abe, s32 blend, s32 frames);
void screenCopySetUp(s32 abe, s32 blend, s32 x0, s32 y0, s32 x1, s32 y1, s32 n); /* set up gScreenCopies2[n]: where the picture is in the VRAM, for both frame buffers */
void screenCopy2SetUp(s32 abe, s32 blend, s32 x0, s32 y0, s32 x1, s32 y1, s32 n); /* ... gScreenCopies[n] */
void screenCopyDraw(u32 *ot, s32 n);  /* draw gScreenCopies2[n] */
void screenCopy2Draw(u32 *ot, s32 n); /* ... gScreenCopies[n] */
s32 menuProgramRun(u32 mode, void *, void *);  /* the menu */

s32 objectTryMove(FieldObject *, s32 angle, s32 object);   /* try to move it; -1: cannot */
void groundParticleMake(s32 x, s32 y, s32 z, s32 angle, Resource *kind);
void objectReset(s32 object, s32 keep);
void objectBoxCorners(s32 object, s32 width, s32 length, s32 angle);
s32 floorHeightAbove(s32 x, s32 z, s32 y, VECTOR *normal);
s32 floorHeight(s32 x, s32 z, s32 n);
s32 objectFindFloor(s32 object, s32 n);
void objectToFloor(s32 object, s32 n);
s32 objectTurnSpeed(s32 from, s32 to, s32 frames, s16 *speed);
s32 turnStep(s32 from, s32 to, s32 step);        /* for angles */
s32 numberStep(s32 from, s32 to, s32 step);
void dbgObjectFrame(s16 x0, s16 x1, s32 y0, s32 y1);
void objectsCheckVisible(void);
void objectsBones(void);
void objectsHeldBones(void);
void objectsWorldBones(void);
void objectsHeldWorldBones(void);
void objectsPutInHands(void);
void objectsPlace(void);
void objectsMotionSpeed(void);
s32 stepSoundNumber(s32 kind, s32 who, s32 n);
void stepSoundPlay(s32 step, s32 ground, s32 object);
void objectsDraw(u32 *ot);
void objectsBlendMotions(void);
void objectsAdvanceMotions(void);
void objectsUpdateMotions(void);
s32 objectHitsBox(s32 number);
void trailAdd(s32 object, s32 n);
s16 scriptReadShort(s32 offset);
void areaBitSet(s32 n);
s32 areaBitIsSet(s32 n);
void leaderToEntrance(s32 n);
s32 scriptGetEntry(s32 object, s32 entry);
s32 variableIsUnsigned(s32 variable);
s16 scriptArgS16(s32 n);
u16 scriptArgU16(s32 n);
s32 scriptArgFlag(s32 n, s32 flags, s32 mask);
s32 objectMotionNumber(FieldObject *, s32 motion);
void partyExchange(s32, s32);
s32 windowWaitsForPlayer(void);

/* script commands and what they use */
void evPictureOffset(void);
void evVoiceFade(void);
void evVoiceStop(void);
void evVoicePlay(void);
void evSoundAtPlace(void);
void evSoundAtObject(void);
void evFacePart(void);
void evLeanWithFloor(void);
void evObjectRotate(void);
void evRotateX(void);
void evRotateY(void);
void evRotateZ(void);
void evDrawDepth(void);
s32 objectGetSpeed(FieldObject *);
void evPartyWalk(void);
void evPartyGather(void);
void evPartyMotionsLoad(void);
void evPartyMotionsFree(void);
void evSoundsLoad(void);
void evMotionFileLoad(void);
void evPartyWait(void);
void evPartyPlaces(void);
void evPartyPlacesEach(void);
void evScrollLimits(void);
void evPlaceAt(void);
void evPlaceOnFloor(void);
void evVarSin(void);
void evSongPlayVolume(void);
void evSongPlay(void);
void evSongLoad(void);
void evSongWait(void);
void evWaterColor(void);
void evVarCos(void);
void evObjectSize(void);
void evObjectBox(void);
void evObjectSolid(void);
void evLayerStp(void);
void evGetScroll(void);
void evLayerColor(void);
void evStateBit5(void);
void evWavesStart(void);
void evWavesControl(void);
void evIfInParty(void);
s32 charWasFriend(s32 character);
s32 charIsOrWasFriend(s32 character);
s32 charFromLastGame(s32 character);
void charJoin(s32 character);
void charLeave(s32 character);
void charSetGone(s32 character);
void charSetBack(s32 character);
void charPin(s32 character);
void charUnpin(s32 character);
void evIfJoined(void);
void evIfWasFriend(void);
void evIfIsOrWasFriend(void);
void evIfFromLastGame(void);
void evCharJoin(void);
void evCharLeave(void);
void evVarPartyPlace(void);
void evTaskEnd(void);
void evTaskStart(void);
void evParticlesStart(void);
void evParticlesAtBone(void);
void evParticlesAtObject(void);
void scriptParticlesEnd(s32 atOnce);
void evParticlesKill(void);
void evParticlesStop(void);
s32 objectPartyPlace(s32 object);
s32 objectPartyPlaceOld(s32 object);
void evIfNotThisChar(void);
void evVarPartyChar(void);
void evNoShadow(void);
void evFlag100(void);
void evVarAngle(void);
void evVarRand(void);
void evVarRandMax(void);
void evVarShiftRight(void);
void evVarShiftLeft(void);
void evVarMul(void);
void evVarDiv(void);
void evVarXor(void);
void evVarOr(void);
void evVarAnd(void);
void evVarDec(void);
void evVarInc(void);
void evVarClearBit(void);
void evVarSetBit(void);
void evVarSub(void);
void evVarAdd(void);
void evVarZero(void);
void evVarOne(void);
void evVarSet(void);
s32 charPartyPlace(s32 character);
s32 scriptCharNumber(s32 n);
void evLook8(void);
void evLookAngle(void);
void evTurnBy(void);
void evDraw(void);
void evObjectExists(void);
void evTouchable(void);
void evTouchStarts(void);
void evTalkable(void);
void evFadeBlack(void);
void evDbgScreenWindow(void);
void evUnusedFlag(void);
void evFloorCarrySpeed(void);
s32 thingOwned(s32 thing);
s32 thingFindOrMakeLine(s32 thing);
s32 thingFindLine(s32 thing);
void thingGive(s32 thing);
void thingTake(s32 thing);
void evIfMoney(void);
void evMoney(void);
void evThingGiveTake(void);
void evVarThingCount(void);
void evIfThing(void);
void evIfOnScreen(void);
void evPartySort(void);
void evFall(void);
void evHeight(void);
void evLayerSpeed(void);
void evTakesKeyItem(void);
void evWaterDepth(void);
void evObjectTurnSpeed(void);
void evTurnSpeed(void);
void evMotionWait(void);
void evMotion(void);
void evObjectMotion(void);
void evObjectColor(void);
void evBattleResult(void);
s32 songGetPlace(void);
void evBattle200(void);
void evBattle(void);
void evObjectSpeed16(void);
void evObjectSpeed(void);
void evSpeed(void);
void evSpeed16(void);
void evFlyTo(void);
void evWalkTo(void);
void evWalkToTime(void);
void evWalkToObject(void);
void evWalkToObjectTime(void);
void evFlyToObject(void);
void evFlyToObjectTime(void);
void evFlyToTime(void);
void objectFlyToObject(s32 length);
void objectFlyTo(s32 length);
void objectWalkTo(s32 length);
void objectWalkToObject(s32 length);
s32 scriptArgObject(s32 n); /* argument of a script command that means an object; 0xFF: none */
s32 keyItemOwned(s32 keyItem);    /* is it there */
void keyItemSet(s32 keyItem, s32 isOwned);
/* piece 5: 0: free, -1: busy */
s32 busyMenu(void);
s32 busySaveAtEnd(void);
s32 busyMenuByPlayer(void);
s32 busyNameEntry(void);
s32 busyElementShop(void);
s32 busyTrader(void);
s32 busySmith(void);
s32 busyStartScreen(void);
s32 busyPartyModel(void);
s32 busySong(void);
s32 busyMovie(void);
s32 busyFace(void);
s32 busyMotions(void);
s32 busyWindowPicture(void);
s32 busyPartyScreen(void);
s32 busyMonsterScreen(void);
s32 busySounds(void);
void busyTellScripts(void);
s32 busyButSongOrFace(void);
s32 busyButFace(void);
void evAreaAfterMovie(void);
void evAreaChange(void);
void evMoreCommands(void);
s32 pointInCorners(s32 corner0, s32 corner1, s32 corner2, s32 corner3, s32 point);
void evZoneCall(void);
void evZoneHeightCall(void);
void evIfInZone(void);
void evIfInZoneHeight(void);
void evButtonsForget(void);
void scriptIfAnyButton(s32 buttons);
void scriptIfButtons(s32 buttons);
void evIfButtonsSince(void);
void evIfButtonsNow(void);
void evIfAnyButtonSince(void);
void evIfAnyButtonNow(void);
void evVarObjectDistance(void);
void evVarObjectDistance2D(void);
void evVarPointDistance(void);
void evVarPointDistance2D(void);
void evScrollTo(void);
void evScrollFollowLeader(void);
void evScrollFollowObject(void);
void evIfVar0Less(void);
void evIfVar0LessEqual(void);
void evIfVar0Greater(void);
void evIfVar0GreaterEqual(void);
void evIfVar0Equal(void);
void evVar0Set(void);
void evVar0Get(void);
void evVarSwap(void);
void evVarTableByte(void);
void evVarTableShort(void);
void evFlagBitSet(void);
void evFlagBitClear(void);
void evIfFlagBit(void);
void evScreenColor(void);
void evGroundLights(void);
void evWaterHeight(void);
void evFollowOffset(void);
s32 scriptByteGet(s32 n, s32 i);
s32 scriptByteSet(s32 n, s32 i, s32 value);
void evByteSet(void);
void evByteOr(void);
void evVarByte(void);
void evByteAnd(void);
s32 partyFindFree(s32 character, s32 *slot);
void evCharModel(void);
void evVarCharModel(void);
void evPartyAdd(void);
void objectSizeFromModel(Actor *, FieldObject *);
Actor *actorMakeFixed(void *model, s32);
void evCharModelWait(void);
void evPartyAddWait(void);
void partyModelMove(s32 to, s32 from);
void partyModelsExchange(s32 one, s32 other);
void partyObjectRemove(s32 slot);
void partyObjectPlaceAt(s32 who, s32 other);
void evPartyRemove(void);
void evIfOnGround(void);
void evIfNear(void);
void evIfNearInFront(void);
void evSwitchOff(void);
void evSwitchOn(void);
void evMovieWait(void);
void evMoviePlay(void);
void evMoviePlayFlags(void);
void evObjectScale(void);
void evObjectMotionSpeed(void);
void evMotionSpeed(void);
void evButtonsTurn(void);
void evWindowPlace(void);
void evScrollToObject(void);
void evScrollToLeader(void);
void evDbgPrintVar(void);
void evVarLeaderDepth(void);
void evVarOwnAngle(void);
void evVarObjectAngle(void);
void evVarObjectPlace(void);
void evJumpToFloor(void);
void evJumpTo(void);
void evKeepAngle(void);
void evWalkAngle(void);
void evFlyAngle(void);
/* piece 6 */
void evJumpTable(void);
void evMotionFor(void);
void objectStandStill(void);
void evStandStill(void);
void evObjectDraw(void);
void evCarriedBy(void);
void evObjectTurnToObject(void);
void evObjectTurnTo(void);
void evStroll(void);
void evNoSpeaker(void);
void evSpeaker(void);
void evWindowClose(void);
void evTurnToObject(void);
void evWait(void);
void evControlOn(void);
void evControlOff(void);
void evModel(void);
void evMonster(void);
void evIsCharacter(void);
void idleWaitStart(void);
void evIfStickStill(void);
void evPartyControl(void);
void evPartyControlLoop(void);
void evNothing(void);
void evEnd(void);
void evGoto(void);
void evIf(void);
void evCall(void);
void evReturn(void);
void evRestart(void);
s32 evEndAll(void);
s32 objectHasScript(FieldObject *, s32 entry); /* -1: it is running that script already */
void evObjectRun(void);
void evObjectRunWait(void);
void evObjectRunStarted(void);
void evSayWait(void);
void evSayChoice(void);
void evObjectSayLong(void);
void evObjectSay(void);
void evSay(void);
s32 faceNumber(s32 object, s32 side);
s32 faceFind(s32 *place, s32 object, s32 side);
s32 objectSay(s32 object, s32);       /* it says something; -1: not yet */
void leaderHeldCheck(void);
void evLeanNow(void);
void evAlwaysDrawn(void);
void evExitEffect(void);
void evSurfaceModel(void);
void evSurface(void);
void evScrollNoBorders(void);
void evFrameTime(void);
void evMoveThrough(void);
void evTurnSteps(void);
void evObjectTurnSteps(void);
void whiteListAdd(s32 object, s32 colors);
void evObjectWhite(void);
void evFighterOther(void);
void evFighterParty(void);
void evFighterMonster(void);
void evFightersClear(void);
void evBattleWait(void);
void evScrollAtOnce(void);
void evAllObjectsScale(void);
void evTurnWait(void);
void evObjectTurnWait(void);
void evTurnBeforeWalk(void);
void evCopyScale(void);
void evCopyAngles(void);
void evCopyShow(void);
void evCopyDepth(void);
void evUnusedFE16(void);
void evNoLeaderChange(void);
void evNoMenu(void);
void evNoMenu2(void);
void evNoItemWindow(void);
void evNotBusyWhenHeld(void);
void evGroundInAir(void);
void evMoviePlace(void);
void evMovieStop(void);
void evNoRipples(void);
void evNoDust(void);
void evStepSounds(void);
void evSteer(void);
void evSteerEnd(void);
void evPushable(void);
void evSurfacePartHide(void);
void evAreaBitsClear(void);
void evWindowPictureLoad(void);
void evWindowPictureWait(void);
void evSongVolume(void);
void evSongTranspose(void);
void evSongTempo(void);
void evSongPan(void);
void evVoicePan(void);
void evVoicePitch(void);
void evVarMovieLeft(void);
void evShake(void);
void evVoiceKeep(void);
void evStepsEar(void);
s32 windowNewestPlace(void);
void fieldWindowClose(s32 window); /* close it */
s32 windowOfObject(s32 object);  /* its window */
s32 objectHasWindow(s32 object); /* 0: it has a window, -1: it has none */
s32 windowOfObject2(s32 object);
s32 windowFindFree(void);        /* a window that is free, or -1 */
void fieldWindowOpen(s16 window, s16 text, s16 x, s16 y, s16 columns, s16 rows, s16 texX, s16 texY, u16 flags, s16 speaker, s16 width, s32 fromX, s32 fromY, s32 place, s32 face, s32 under, s32 side); /* open a window */
s32 textColumns(s32 text);       /* its columns */
u16 textRows(s32 text);          /* its rows */
s32 textWidth(s32 text, s32 speaker, s32 window);       /* its width in dots */

/* Of the library, but not in psyq.h: some effects declare them in another way. */
MATRIX *MulMatrix(MATRIX *m0, MATRIX *m1);
s32 RotTransPers(SVECTOR *v0, s32 *sxy, s32 *p, s32 *flag);
void actorClearMoreMotions(Actor *); /* back to its own motions */
Particle *particleMakeAll(ParticleGen *);    /* make a particle */
s32 songNeedsPieces(s32 song);
void battleSongLoad(s32);
s32 songChange(s32 song, s32, s32);
void toolsSetPoint(DVECTOR);
void toolsSetArea(RECT *);
void genSetMatrix(Resource *, MATRIX *);
void songKeep();                 /* remember where the song is, */
void soundVolumeFade(s32 tag, s32 voices, s32 frames, s32 volume);
void actorSetMoreMotions(Actor *, void *motions);
void *actorCreateAt(void *file, Actor *, void *);   /* make a character in this memory; returns what is behind it */
void actorGetModelSize(Actor *, s16 *size);
void actorFileMoveUvDown(void *file, s32, u16);
void actorFileMoveUvUp(void *file, s32, u16);
void scriptRunCommands(s32);
void actorMakeWhiteClut(Actor *, s32, s32, s32);
void soundPanFade(s32 tag, s32 voices, s32 frames, s32 pan);
void soundPitchFade(s32 tag, s32 voices, s32 frames, s32 pitch);
void songFade(s32 song, s32 frames, s32 volume);
void songPanFade(s32 song, s32 frames, s32 pan);
void songTempoFade(s32 frames, s32 tempo);      /* of the song */
void songTransposeFade(s32 frames, s32 halftones); /* transpose it */
void evHeadSide(void);
void evObjectHeadSide(void);
void evHeadUpDown(void);
void evObjectHeadUpDown(void);
void evObjectLookAtPoint(void);
void evLookAtPoint(void);
void evObjectLookAtObject(void);
void evLookAtObject(void);
void evLookEnd(void);
void evBattleFighter(void);
void evObjectLookEnd(void);
void partyMemberHeal(s32 slot);
void evHeal(void);
void partyMemberMakeIll(s32 slot, s32 ailments);
void partyMemberCure(s32 slot, s32 ailments);
void evMakeIll(void);
void evCure(void);
void evVarHp(void);
void evHpSet(void);
void evHpAdd(void);
void evHpSub(void);
void evVarAilments(void);
void evObjectActorFlag(void);
void evSongInPieces(void);
void evObjectHeadEase(void);
void evHeadEase(void);
void evGameNew(void);
void evPartySteps(void);
void evObjectStepSound(void);
void evStepsLike(void);
void evOwnSoundVolume(void);
void evSoftReset(void);
void evPadShake(void);
void gridUsesWrite(s32 place, s32 character, s32 uses);
s32 gridUsesRead(s32 place, s32 character);
void gridTakeAllOut(s32 character);
void evPartyBreakUp(void);
void evOwnName(void);
void evVarSong(void);
void evBattleVarBit5Off(void);
void evVarStars(void);
void evSummonStarsBack(void);
void evOwnFace(void);
void evDrawWait(void);
void evHandPlace(void);
void evHandAngles(void);
void evVarBonePlace(void);
void evAreaAsLeft(void);
void evPlaceRemember(void);
void evLeader(void);
void evInvisible(void);
void evPartyFirst(void);
void evSpeakerSideTurn(void);
void evKidElements(void);
s32 scriptNotNow(void);
void evNameEntry(void);
void evElementShop(void);
void evTrader(void);
void evSmith(void);
void evMenu(void);
void evSaveAtEnd(void);
void evNewGamePlus(void);
void evStartScreen(void);
void evAlwaysRun(void);
void evEveryFrame(void);
void evCharPin(void);
void evCharGone(void);
void evScreensWait(void);
void evTrailsReset(void);
s32 bitsCountBoth(s32 bits, s32 mask);
void evCharStrip(void);
void evCharWeapon(void);
void scriptGridPutLast(s32 level);
void evGridLevel7(void);
void evGridLevel5(void);
void evGridLevel3(void);
void evDiscChange(void);
void evButtonsAllowed(void);
void evVarSongPlace(void);
void evSergeColor(void);
void evIfWindowPicture(void);
void evWindowPictureFound(void);
void evMonsterScreen(void);
void evPartyScreen(void);
void evKidFace(void);
void evOwnLight(void);
void evDrawMode(void);
void evMojoRename(void);
void evMore(void);
void *memTake(s32 size, s32);
void saveDataInitAtStart(void);
u8 *textOfVariable(s32 n, s32);
void windowLinesUp(FieldWindow *);
u8 *keyItemName(s32 keyItem);     /* its name as text */
void keyItemLettersMake(s32 keyItem);
s32 keyItemNameNumber(s32 keyItem);
s32 listHas(s32 n, u8 *list);
void keyItemListMake(void);
void polySetUv(POLY_FT4 *poly, s32 u, s32 v, s32 w, s32 h);
s32 textBytes(u8 *text, s32 n);       /* bytes that n letters take */
s32 letterToCapital(s32 letter);      /* as a capital */
s32 wordWidth(s32 group, s32 n, s32 window, s32 speaker);       /* width of a name or word */
void timelineStartNow(void *script, u32 name);
void timelineFrame(void *timeline);
s32 soundGetVoices(void);        /* the voices of the sounds that play */
void streamFade(s32 frames, s32 volume);     /* of a movie */
void soundAllFadeOut(s32 frames); /* all sounds get quiet */
void soundAllFadeIn(s32 frames);  /* and as loud as before */
s32 fieldFrame(void);
void movieEffectEnd(void);
void movieEffectStart(void);
void movieEffectAgain(void);
void movieCameraUse(void);
void movieSetKind(void);
u32 movieNextColor5(void);
void moviePictureTo16(void);
void fieldSoundsRestart(void);
void objectsMotionFilesFree(void);
void vramStpSet(s32 x, s32 y, s32 h);
void filmInit(void);
void filmSetPlaces(s32 mode, s32 x0, s32 y0, s32 x1, s32 y1);
void filmStart(s32 file, s32 first, u16, u16 last, s32, u16 kind, s32 mode, u16, u16 x0, u16 y0, u16 x1, u16 y1, s32 volume);
void filmPictureShow(void);
void filmEnd(void);
s32 fileSector(s32 file);         /* its first sector */
char *fileNameOnPc(s32 file);     /* its name on the PC */
s32 filesFromDisc(void);          /* 1: files come from the disc */
s32 fileGetDirectory(void);       /* the directory */
void soundPause(u32 what);        /* pause: 1: song, 2: sounds, 3: stream */
void soundResume(u32 what);       /* go on */
void streamStop(void);            /* the sound of a movie: stop, */
void streamVolume(s32 volume);
s32 streamStart(void *buffer, s32 size);
s32 streamPartLoaded(void);
s32 *tasksPutAway(s32);
void tasksBringBack(s32 *);
void filmEmpty4(void);
void filmKeepReading(void);
void filmScrollDraw(RECT *rect, u8 *dots);
void filmVblank(void);
s32 filmPicturesReady(void);
void filmDiscStop(void);
void filmStripDone(void);
void filmMemFree(void);
void filmMemMake(void);
void filmPictureUsed(void);
void filmPictureUsed2(void);
void filmSectorArrived(s32 status, u8 *result);
s32 filmReadStart(void);
s32 filmPictureFind(void **data, MovieHeader **header);
s32 filmSoundReady(void);
void *filmPictureNext(s32 last, MovieHeader **header);
void filmStop(void);
void lineListSet(s32 count, s32 n, s32 place);
u16 lineListPlace(s32 n);
u16 lineListZero(s32 n);
s32 textQueueIsDone(s32 n);
s32 textQueueIsDone2(s32, s32, s32 n);
s32 textQueueIsDone3(s32, s32, s32 n);
s32 gridRefill(s32 member, Element *);
void listSortUp(u16 *ids, u8 *counts, s32 n);
void listSortDown(u16 *ids, u8 *counts, s32 n);
s32 elementsTakeRange(u16 *ids, u8 *counts, u16 *ids2, u8 *counts2, s32 first, s32 last, s32 down);
void listEmptyLast(s16 *list);
void fieldActorDraw(Actor *, u32 *ot);
void fieldModelDraw(Actor *, u32 *ot);
void fieldModelDrawFT3(Actor *, void *data, s32 count, u32 *ot);
void fieldModelDrawFT3Far(Actor *, void *data, s32 count, u32 *ot);
void fieldModelDrawFT4(Actor *, void *data, s32 count, u32 *ot);
void fieldModelDrawFT4Far(Actor *, void *data, s32 count, u32 *ot);
void fieldResetCheck(void);
void lineListDown(void);
void lineListUp(void);
s32 lineListChange(void);        /* what changed in the list, see ListLines */
s32 lineListNext(u8 *);          /* go on to the next line that has to be made; 0: none */
s32 lineListNextShop(u8 *);
s32 charIsAvailable(s32 character); /* in the party or waiting */
s32 elementsSort(s32 mode, s32 character, Element *);    /* sort the elements; how many */
s32 elementListMake(s32 kind, s32 character, ElementUse *, Element *, s16 *list); /* make a list of elements; how many */
s32 elementTakeOne(s32 id);    /* take one away */
s32 elementAddOne(s32 id);     /* put one back */
s32 gridLevelList(s32 member, s32 level, s16 *list);   /* the elements of one level of the grid */
s32 gridPlaceIndex(s32 member, s32 level, s32 column);      /* number of the slot */
s32 equipmentListMake(s32 kind, s32 side, s32 character, EquipmentUse *, Equipment *, s16 *list, s32 slot); /* make a list of equipment; how many */
s32 equipmentTakeOne(s32 id);     /* take one away */
s32 equipmentAddOne(s32 id);      /* put one back */
void listArrowDraw(s32 x, s32 y, s32 n, s32 down, void *parts);   /* arrow of a list */
void fadeCopyFree(void);
void fadeCopyBegin(void);
s32 fadeCopyStep(void);
void screenSetClip(void);
void screenBuffersInit(void);
void cameraLookAt(MATRIX *matrix, SVECTOR *from, SVECTOR *target, SVECTOR *upward);   /* camera */
void clutClearStp(u16 *clut, s32 n);
void imageClutLoad(void *image, s32 x, s32 y, s32 clutX, s32 clutY);
void areaThirdFileLoad(s32);
s32 areaThirdFileReady(void);
void fieldButtonsRead(void);
void screenBufferSwap(void);
void fieldFrameBegin(void);
void areaTexturesLoad(void);
void bgDraw(u32 *ot);
void fadeInFromBlack(s32);
void fadeOutToBlack(s32);
void partyPlaceBeside(void);
void elementsGive(s32, s32 count, s32);
void itemsGive(s32 item, s32 count);
void partyModelLoad(s32 character, s32 slot);
void partyObjectStart(s32);
void partyActorsFree(s32 slot);
void partyModelReady(s32 slot);
void partyModelUnready(s32 slot);
void handDraw(s32 x, s32 y, u32 *ot, s32 buffer, s32, s32);
void handSetClut(s32, s32);
void menuSoundPlay(s32 sound);
void numberToDigits(s32 v, u8 *out);
u8 *fieldTextGet(s32, s32);      /* a name as text */
void rectClip(RECT *, RECT *);
void rectCorners(SVECTOR *corners, s32 x, s32 y, s32 w, s32 h);
void glyphToPicture(void *dst, Glyph *glyph, s32);
void drawAndVblankWait(void);
void vramClear(s32 x, s32 y, s32 w, s32 h);                  /* clear part of the VRAM */
void vramStore(s32 x, s32 y, s32 w, s32 h, void *dst);         /* VRAM to memory */
void vramLoad(s32 x, s32 y, s32 w, s32 h, void *src);          /* memory to VRAM */
void settingsUse(s32);
void timToVram(void *file, s32 clutX, s32 clutY, s32 x, s32 y);       /* upload a texture */
void columnActive(void);
void columnInactive(void);
void lineListStart(s32 first, u16 count);
void lineListAllNew(void);
/* A list of texts to turn into textures, one each frame. Only the Japanese messages of the
 * memory card and of the smith still use it, and the USA version just throws them away. */
void textQueueClear(void);       /* empty it */
void textQueueAdd(char *text, s32 h);
s32 textQueueAllDone(void);      /* 1: all done */
s32 textQueueStepNoWait(void);
s32 textQueueStep(void);         /* do one */
s32 gridUsesGet(s32 character, s32 n);
void gridUsesSet(s32 character, s32 n, s32 v);
void dbgPadDraw(s32 x, s32 y, void *parts);

#endif
