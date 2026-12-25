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
    dir.vx = gLights[i].pos.vx - pos->vx; \
    dir.vy = gLights[i].pos.vy - pos->vy; \
    dir.vz = gLights[i].pos.vz - pos->vz; \
    n = SquareRoot0(dir.vx * dir.vx + dir.vy * dir.vy + dir.vz * dir.vz); \
    VectorNormalSS(&dir, &dir); \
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
    dir.vx = dir.vx * v >> 12; \
    dir.vy = dir.vy * v >> 12; \
    dir.vz = dir.vz * v >> 12; \
    if (reverse != 0) { \
        light.m[i][0] = -dir.vx; \
        light.m[i][1] = -dir.vy; \
        light.m[i][2] = -dir.vz; \
    } else { \
        light.m[i][0] = dir.vx; \
        light.m[i][1] = dir.vy; \
        light.m[i][2] = dir.vz; \
    }

/* Light something at pos with the three lights. */
void lightsApply(SVECTOR *pos, s32 reverse) {
    MATRIX light, color;
    SVECTOR dir;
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
    SVECTOR dir;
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
