#include "effect.h"

/* The commands of this effect, with the names and parameters that the developers' effect editor shows (gEffectCommands, see
 * docs/effect_commands.md). */
enum {
    EFC_FLARE = 0x180,   /* s X POS, s Y POS, s X VELOCITY, s Y VELOCITY, s COLOR[R], s COLOR[G], s COLOR[B], s DUMMY */
};

typedef struct {
    s16 x, y;
    u16 speedX, speedY;
    s32 time, duration, color;    /* 0x08 */
} LensGlare;
typedef struct {
    s16 pad0;
    u16 count;
} GlareModel;
typedef struct {
    u8 t0, t1, t2, len, r0, g0, b0, code;
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
} PolyF4;
typedef struct {
    u8 t0, t1, t2, len;
    u32 code;
} DrawModePacket;

extern u8 gEffectCommands[];
extern BattleChar *gWho; /* the character being worked on */

void lensGlareTask(LensGlare *glare);
void commandFlare(EffectMsg *msg);
void programStart(void);
void programFrame(void);
void programEnd(void);
static __inline__ void *packetAlloc(s32 n);
void lensGlareDraw(GlareModel *glare, s32 x, s32 y, u32 *ot, u32 color);

/* Effect entry: mode 0 is the start, 1 every frame, 2 the end; EFC_FLARE runs the effect, others go to the default
 * handler. Modes 0, 1 and EFC_FLARE return `ret` unset (the original returns $s1). */
s32 programMain(s32 mode, EffectMsg *msg) {
    s32 ret;

    switch (mode) {
    case 0:
        programStart();
        break;
    case EFC_FLARE:
        commandFlare(msg);
        break;
    case 1:
        programFrame();
        break;
    case 2:
        programEnd();
        ret = effectCommand(2, msg);
        break;
    default:
        ret = effectCommand(mode, msg);
        break;
    }
    return ret;
}

/* A lens reflection ("renz") that moves across the screen. */
void lensGlareTask(LensGlare *glare) {
    Resource *res;
    glare->time += gFrames;
    res = resourceFind(0x15, 0x7A6E6572);
    if (res != 0) {
        lensGlareDraw(resourceData(res), glare->x, glare->y, gOt, glare->color);
    }
    glare->x += glare->speedX * (u16)gFrames;
    glare->y += glare->speedY * (u16)gFrames;
    if (glare->duration < glare->time) {
        taskFree(glare);
    }
}

/* Command FLARE: start the flare of light on the lens. */
void commandFlare(EffectMsg *msg) {
    LensGlare *glare;

    glare = taskAlloc(0x14, lensGlareTask);
    if (glare != NULL) {
        glare->time = 0;
        glare->x = msg->u[4];
        glare->y = msg->u[5];
        glare->speedX = msg->u[6];
        glare->speedY = msg->u[7];
        ((CVECTOR *)&glare->color)->r = msg->b[16];
        ((CVECTOR *)&glare->color)->g = msg->b[18];
        ((CVECTOR *)&glare->color)->b = msg->b[20];
        glare->duration = msg->h[2];
    }
}

/* Start: add the commands, get memory for the trails, start the script and let the caster play its script 0x80. */
void programStart(void) {
    BattleChar *caster;

    toolsAddCommands(gEffectCommands);
    effectScriptStart();
    trailsAlloc(1);
    trailsClear();
    caster = lookupCaster(0);
    gWho = caster;
    caster->motion = 0x80;
    scriptStart(caster->actor, 0x80, caster->partner);
}

/* Nothing to do every frame. */
void programFrame(void) {
}

/* End: take the commands away and give back the memory of the trails. */
void programEnd(void) {
    toolsRemoveCommands(gEffectCommands);
    trailsFree();
}

/* Take n bytes of the packet memory. */
static __inline__ void *packetAlloc(s32 n) {
    u8 *r = gPacket;
    gPacket = r + n;
    return r;
}

/* Draw the reflections in a line through the middle of the screen, and brighten the screen the more the closer the
 * light is to the middle. */
void lensGlareDraw(GlareModel *glare, s32 x, s32 y, u32 *ot, u32 color) {
    s32 n = glare->count;
    s32 dx, dy, sx, sy, i;

    if (x >= 0 && y >= 0 && x < 0x141 && y < 0xE1) {
        dx = 0x140 - x - x;
        sx = (dx << 12) / n;
        x <<= 12;
        dy = 0xE0 - y - y;
        sy = (dy << 12) / n;
        y <<= 12;
        for (i = 0; i < n; i++) {
            SetRotMatrix(gCameraMatrix);
            SetTransMatrix(gCameraMatrix);
            shapeDraw((s16)(x >> 12), (s16)(y >> 12), glare, i + 1, ot + 1, 2, 0x808080);
            x += sx;
            y += sy;
        }
        color &= 0xFFFFFF;
        if (color != 0) {
            s32 r, g, b, z;
            PolyF4 *poly;
            DrawModePacket *packet;
            PolyF4 *firstPoly;
            s32 reach;

            z = 0x25400;
            firstPoly = (PolyF4 *)gPacket;
            poly = firstPoly;
            gPacket = (u8 *)firstPoly + 24;
            b = color >> 16;
            g = (color >> 8) & 0xFF;
            r = color & 0xFF;
            reach = z - (dx * dx + dy * dy);
            if (r != 0) {
                r = z / r;
                r = reach / r;
            }
            if (g != 0) {
                g = z / g;
                g = reach / g;
            }
            if (b != 0) {
                b = z / b;
                b = reach / b;
            }
            poly->len = 5;
            poly->code = 0x28;
            poly->r0 = r;
            poly->g0 = g;
            poly->b0 = b;
            poly->x0 = 0;
            poly->y0 = 0;
            poly->x1 = 0x140;
            poly->y1 = 0;
            poly->x2 = 0;
            poly->y2 = 0xE0;
            poly->x3 = 0x140;
            poly->y3 = 0xE0;
            SetSemiTrans(poly, 1);
            AddPrim(ot, poly);
            packet = packetAlloc(sizeof(DrawModePacket));
            packet->len = 1;
            packet->code = 0xE1000220;
            AddPrim(ot, packet);
        }
    }
}
