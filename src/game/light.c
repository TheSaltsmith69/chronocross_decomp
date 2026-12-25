#include "field.h"
#include "game.h"

/* Lights at a place. */

/* Set a light. (A mistake: without pos it is turned off, but then read from address 0 all the same.) */
void lightSet(s32 light, VECTOR *pos, CVECTOR *color, s32 brightness, s32 falloff) {
    if (light < 3) {
        if (pos == NULL) {
            lightOff(light);
        }
        gLights[light].pos = *pos;
        gLights[light].color = *color;
        gLights[light].brightness = brightness;
        gLights[light].falloff = falloff;
    }
}

/* Turn one off. */
void lightOff(s32 light) {
    if (light < 3) {
        gLights[light].brightness = 0;
    }
}

/* Row i of the light matrix: from p to light i, as long as it is bright there. */
#define LIGHT_ROW() \
    s32 n, unused, v; \
    \
    d.vx = gLights[i].pos.vx - pos->vx; \
    d.vy = gLights[i].pos.vy - pos->vy; \
    d.vz = gLights[i].pos.vz - pos->vz; \
    n = SquareRoot0(d.vx * d.vx + d.vy * d.vy + d.vz * d.vz); \
    VectorNormalSS(&d, &d); \
    if (gProgramKind == 0) { \
        v = gLights[i].brightness - (n * (gLights[i].falloff << 3) >> 12); \
    } else { \
        v = gLights[i].brightness - (n * gLights[i].falloff >> 12); \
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

/* Light something at pos with the three lights. */
void lightsApply(SVECTOR *pos, s32 reverse) {
    MATRIX light, color;
    SVECTOR d;
    s32 i;

    memset(&light, 0, sizeof(MATRIX));
    memset(&color, 0, sizeof(MATRIX));
    for (i = 0; i < 3; i++) {
        LIGHT_ROW();
        color.m[0][i] = gLights[i].color.r << 4;
        color.m[1][i] = gLights[i].color.g << 4;
        color.m[2][i] = gLights[i].color.b << 4;
    }
    SetLightMatrix(&light);
    SetColorMatrix(&color);
}

/* The same for something that matrix turns. (A mistake: the first rows are turned more than once.) */
void lightsApplyTurned(SVECTOR *pos, MATRIX *matrix, s32 reverse) {
    MATRIX light, color;
    SVECTOR d;
    s32 i;

    memset(&light, 0, sizeof(MATRIX));
    memset(&color, 0, sizeof(MATRIX));
    for (i = 0; i < 3; i++) {
        LIGHT_ROW();
        PushMatrix();
        MulMatrix(&light, matrix);
        PopMatrix();
        color.m[0][i] = gLights[i].color.r << 4;
        color.m[1][i] = gLights[i].color.g << 4;
        color.m[2][i] = gLights[i].color.b << 4;
    }
    SetLightMatrix(&light);
    SetColorMatrix(&color);
}
