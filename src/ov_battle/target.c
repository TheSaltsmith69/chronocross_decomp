#include "battle.h"
#include "ov_battle/battle_parts.h"

/* Choosing a target. */

typedef struct { BattleChar *c; s32 angle; } CharAngle;

/* FAKE: the fighters by way of the other address */
#define FIGHTERS ((Fighter *)((u8 *)gFighterStates - 0x16C))

/* The next target to the left (dir 0) or right on the screen; kind: 1: dead ones, 4: only itself, 0x40:
 * party, 0x80: enemies. */
s32 targetNextOnScreen(u8 from, u8 dir, u8 kind) {
    u8 choosable[48];
    SVECTOR ownPos;
    SVECTOR v[9];
    s32 i;
    s32 k;
    s32 first, end;
    s16 best;
    u8 chosen = from;
    FighterStates *w;
    s32 dead;

    w = &gFighterStates[chosen];
    ApplyMatrixSV(gCameraMatrix, &w->s.middle, &ownPos);
    ownPos.vx += gCameraMatrix->t[0];
    i = 0;
    dead = kind & 1;
    k = 0;
    for (; i < 9; k += 8, i++) {
        u8 *entry = &choosable[i];

        *entry = 0;
        if (dead) {
            if (hasFighterBit(gTakingPart, i) != 0 && ((FIGHTERS[i].s.status & 0x80) || FIGHTERS[i].c.hp == 0)) {
                SVECTOR *screenPos = (SVECTOR *)((u8 *)v + k);

                w = &gFighterStates[i];
                ApplyMatrixSV(gCameraMatrix, &w->s.middle, screenPos);
                screenPos->vx += gCameraMatrix->t[0];
                *entry = 1;
            }
        } else if (fighterIsAlive(i) != 0 && FIGHTERS[i].s.noTarget == 0 && hasFighterBit(gCommands[18].kind /* FAKE: is gTakingPart; one struct once? */, i) != 0) {
            SVECTOR *screenPos = (SVECTOR *)((u8 *)v + k);

            w = &gFighterStates[i];
            ApplyMatrixSV(gCameraMatrix, &w->s.middle, screenPos);
            screenPos->vx += gCameraMatrix->t[0];
            *entry = 1;
        }
    }
    if ((kind & 0xC0) == 0xC0) {
        first = 0;
        end = 9;
    } else if (kind & 4) {
        first = end = 0;
    } else if (kind & 0x40) {
        first = 0;
        end = 3;
    } else {
        first = 3;
        end = 9;
    }
    choosable[chosen] = 0;
    for (i = first; i < end; i++) {
        if (choosable[i] != 0) {
            choosable[i] = 0;
            switch (dir) {
            case 0:
                if (v[i].vx > ownPos.vx) {
                    choosable[i] = 1;
                }
                break;
            case 1:
                if (v[i].vx < ownPos.vx) {
                    choosable[i] = 1;
                }
                break;
            }
        }
    }
    best = -0x8000;
    if (dir == 0) {
        best = 0x7FFF;
    }
    for (i = first; i < end; i++) {
        if (choosable[i] != 0) {
            switch (dir) {
            case 0:
                if (v[i].vx <= best) {
                    chosen = i;
                    best = v[i].vx;
                }
                break;
            case 1:
                if (v[i].vx >= best) {
                    chosen = i;
                    best = v[i].vx;
                }
                break;
            }
        }
    }
    return chosen;
}

/* The character in place i; 0xFF: none. */
BattleChar *battleCharAt(u8 i) {
    if (i == 0xFF) {
        return 0;
    }
    return &gBattleChars[i];
}

/* The same in a fight seen from the middle (gMiddleView): by the angle, going round. */
u8 targetNextAround(u8 from, u8 dir, u8 kind) {
    s32 ids[12];
    CharAngle arr[32];
    CharAngle cur;
    BattleChar *self, *res, *prev, *who;
    s32 first, i, j, k, n, end;

    res = 0;
    if (gMiddleView == 0) {
        return targetNextOnScreen(from, dir, kind);
    }
    self = &gBattleChars[from];
    if ((kind & 0xC0) == 0xC0) {
        first = 0;
        end = 9;
    } else if (kind & 0x40) {
        first = 0;
        end = 3;
    } else {
        first = 3;
        end = 9;
    }
    if (!(kind & 4)) {
        n = 0;
        for (i = first; i < end; i++) {
            if (kind & 1) {
                if (hasFighterBit(gTakingPart, i) != 0) {
                    if ((gFighters[i].s.status & 0x80) || gFighters[i].c.hp == 0) {
                        ids[n] = i;
                        n++;
                    }
                }
            } else {
                if (fighterIsAlive(i) != 0 && gFighters[i].s.noTarget == 0 && hasFighterBit(gTakingPart, i) != 0) {
                    ids[n] = i;
                    n++;
                }
            }
        }
        for (; n < 10; n++) {
            ids[n] = 0xFF;
        }
        /* sort them */
        i = 0;
        n = i;
        while ((who = battleCharAt(ids[i])) != 0) {
            cur.c = who;
            cur.angle = -ratan2(who->pos.vz, who->pos.vx);
            for (j = 0; j != n; j++) {
                if (arr[j].angle < cur.angle) {
                    for (k = n; k >= j; k--) {
                        arr[k + 1] = arr[k];
                    }
                    arr[j] = cur;
                    n++;
                    goto next;
                }
            }
            arr[n] = cur;
            n++;
        next:
            i++;
        }
        switch (dir) {
        case 0:
            for (j = 0; j != n; j++) {
                if (arr[j].c == self) {
                    break;
                }
                prev = arr[j].c;
            }
            if (prev == 0 && n != 0) {
                res = arr[n - 1].c;
            } else {
                res = prev;
            }
            break;
        case 1:
            for (j = 0; j != n; j++) {
                if (arr[j].c == self) {
                    break;
                }
            }
            j++;
            if (j >= n) {
                if (n != 0) {
                    res = arr[0].c;
                }
            } else {
                res = arr[j].c;
            }
            break;
        }
        for (i = 0; i < 9; i++) {
            if (res == &gBattleChars[i]) {
                break;
            }
        }
    } else {
        i = from;
    }
    return i;
}
/* Choose the next target to the left (dir 0) or right; kind: 1: dead ones, 0x10: all of them, 0x40:
 * party, 0x80: enemies. */
void targetMove(u8 from, s32 kind, u8 dir) {
    u16 allowed;
    s32 k = from;
    u8 flags = kind;
    s32 i;

    if ((kind & 0xC0) == 0xC0) {
        allowed = gTakingPart & 0x1FF & gCanBeChosen;
    } else if (kind & 0x40) {
        allowed = gTakingPart & 7;
    } else {
        allowed = gTakingPart & 0x1F8 & gCanBeChosen;
    }
    if (!(flags & 0x10)) {
        switch (dir) {
        case 0:
            while (1) {
                k = targetNextAround(k, 0, flags);
                if (flags & 1) {
                    allowed = 0;
                    if (hasFighterBit(gTakingPart, k) != 0 && ((gFighters[k].s.status & 0x80) || gFighters[k].c.hp == 0)) {
                        allowed = fighterBit(k);
                        break;
                    }
                } else if (fighterIsAlive(k) != 0 && gFighters[k].s.noTarget == 0) {
                    if (hasFighterBit(gTakingPart, k) != 0) {
                        allowed = fighterBit(k);
                    }
                    break;
                }
            }
            break;
        case 1:
            while (1) {
                k = targetNextAround(k, 1, flags);
                if (flags & 1) {
                    allowed = 0;
                    if (hasFighterBit(gTakingPart, k) != 0 && ((gFighters[k].s.status & 0x80) || gFighters[k].c.hp == 0)) {
                        allowed = fighterBit(k);
                        break;
                    }
                } else if (fighterIsAlive(k) != 0 && gFighters[k].s.noTarget == 0) {
                    if (hasFighterBit(gTakingPart, k) != 0) {
                        allowed = fighterBit(k);
                    }
                    break;
                }
            }
            break;
        }
    }
    fighterTurnTo(gBattle.fighter, k);
    gBattle.target = k;
    gBattle.targetBits = allowed;
    gBattle.targetKind = flags & 0xF0;
    for (i = 0; i < 9; i++) {
        if (hasFighterBit(allowed, i) != 0) {
            gBattle.targetKind++;
        }
    }
    if (!(flags & 0x10)) {
        targetFadeOthers();
    }
}

/* Choose a target to start with: the last one if it can still be chosen (kind as above, 2: the first
 * fighter, 4: itself). 1: nobody is dead. */
u8 targetChooseFirst(u8 kind, s32 b, u8 last, u8 show) {
    s32 i, k, first, end;
    s32 cnt = 0;
    u16 allowed, alive;
    u8 none = 0;

    gBattle.noTarget = 0;
    if ((kind & 0xC0) == 0xC0) {
        first = 0;
        k = 2;
        allowed = gTakingPart & 0x1FF & gCanBeChosen;
        end = 9;
        if (kind & 2) {
            k = -1;
        }
    } else if (kind & 4) {
        first = 0;
        end = 0;
        allowed = fighterBit(gBattle.fighter);
        k = gBattle.fighter;
    } else if (kind & 0x40) {
        first = 0;
        end = 3;
        allowed = 0;
        for (i = 0; i < 3; i++) {
            if (hasFighterBit(gTakingPart, i) != 0 && fighterIsAlive(i) != 0) {
                allowed |= fighterBit(i);
            }
        }
        k = -1;
    } else {
        first = 3;
        end = 9;
        allowed = gTakingPart & 0x1F8 & gCanBeChosen;
        k = 2;
        if (last != 0xFF) {
            k = last - 1;
        }
    }
    if (kind & 1) {
        allowed = 0;
        alive = 0;
        for (i = 0; i < 3; i++) {
            if (hasFighterBit(gTakingPart, i) != 0 && ((gFighters[i].s.status & 0x80) || gFighters[i].c.hp == 0)) {
                allowed |= fighterBit(i);
            }
        }
        if (allowed == 0) {
            k = gBattle.fighter;
            none = 1;
            allowed = fighterBit(k);
        } else {
            for (i = 0; i < 3; i++) {
                if (hasFighterBit(allowed, i) != 0) {
                    k = i;
                    alive |= fighterBit(i);
                    break;
                }
            }
        }
        if (!(kind & 0x10)) {
            allowed = alive;
        }
    } else if (!(kind & 4)) {
        while (1) {
            k++;
            if (k >= end) {
                k = first;
            }
            if (fighterIsAlive(k) != 0 && gFighters[k].s.noTarget == 0) {
                if (hasFighterBit(gTakingPart, k) != 0 && !(kind & 0x10)) {
                    allowed = fighterBit(k);
                }
                break;
            }
            cnt++;
            if (cnt >= 10) {
                gBattle.noTarget = 1;
                k = 0;
                allowed = 1;
                break;
            }
        }
    }
    fighterTurnTo(gBattle.fighter, k);
    gBattle.target = k;
    gBattle.targetBits = allowed;
    gBattle.targetKind = kind & 0xF0;
    for (i = 0; i < 9; i++) {
        if (hasFighterBit(allowed, i) != 0) {
            gBattle.targetKind++;
        }
    }
    if (show != 0 && !(kind & 0x10)) {
        targetFadeOthers();
    }
    return none;
}

/* Draw the marker above a target. */
void targetDrawMarker(MATRIX *matrix) {
    s32 depthPart, z, flag;
    s32 k, j;
    s32 col, i;
    s16 offsetX, offsetY;
    s32 abr;
    FontSprite *sprite;
    POLY_FT4 *poly;
    SVECTOR **v;

    col = 0x80808080;
    offsetX = offsetY = 0;
    abr = 3;
    sprite = (FontSprite *)(gMarkerSprites[(gBattleFrame >> 2) & 3] + 4);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    v = gMarkerCorners;
    for (i = 0; i <= 0; i++) {
        poly = (POLY_FT4 *)gPacket;
        gPacket = (u8 *)(poly + 1);
        *(s32 *)&poly->r0 = col;
        *(u32 *)&poly->u0 = *(u32 *)&sprite->u;
        j = *(u16 *)&sprite->u;
        k = (*(u32 *)&sprite->w & 0xFFFF00FF) | (abr << 21);
        j += k;
        *(u32 *)&poly->u1 = j;
        poly->u2 = sprite->u;
        poly->v2 = sprite->v + sprite->h;
        poly->u3 = sprite->u + sprite->w;
        poly->v3 = sprite->v + sprite->h;
        setPolyFT4(poly);
        poly->x0 = poly->x2 = offsetX + sprite->x;
        poly->x1 = poly->x3 = offsetX + sprite->x + sprite->w;
        poly->y0 = poly->y1 = offsetY + sprite->y;
        poly->y2 = poly->y3 = offsetY + sprite->y + sprite->h;
        if (RotAverageNclip4(v[0], v[1], v[2], v[3], (s32 *)&poly->x0, (s32 *)&poly->x1, (s32 *)&poly->x3, (s32 *)&poly->x2, &depthPart, &z, &flag) > 0) {
            z >>= 2;
            if (z > 0 && z < 0x1000) {
                AddPrim(&gDrawBuffer->ot[z], poly);
            }
        }
    }
}

/* The name of the target, and its HP and elements if they are known (0x400: seen through, 0x400000:
 * of the party). */
void targetDrawName(void) {
    u16 name[16];
    u16 *letter;
    u8 *w;
    s32 offsetX;
    u16 *str;
    s32 n;
    s32 j;
    s32 i, x, off, color, shown, fineX;
    u8 one;
    Battle *battle;

    one = 0;
    battle = &gBattle;
    do { /* FAKE: only steers register allocation */
    } while (0);
    if ((battle->targetKind & 0xF) == 1) {
        for (i = 0; i < 15; i++) {
            name[i] = gFighters[gBattle.target].nameGlyphs[i];
        }
        if (gBattleScripts->namesLettered == 0) {
            for (i = 0; i < 15; i++) {
                if (name[i] == 100) {
                    name[i] = 0;
                    name[i + 1] = 0;
                    break;
                }
            }
        }
        one = 1;
        str = name;
        n = 0;
    } else {
        if ((battle->targetKind & 0xC0) == 0xC0) {
            off = 0;
        } else if (battle->targetKind & 0x80) {
            off = 15;
        } else {
            off = 30;
        }
        for (i = 0; i < 15; i++) {
            name[i] = gTargetAllNames[off + i];
        }
        str = name;
        n = 0;
    }
    do {
    } while (str[n++]);
    fontSelect(4);
    do { /* FAKE: only steers register allocation */
        x = 0;
        i = 0;
        offsetX = 10;
        w = gGlyphWidths;
    again:
        letter = &name[i];
        fontDrawPlain(x + offsetX, 0xA9, *letter);
        if (*letter) {
            x += w[*letter - 0x5A];
        } else {
            x += 4;
        }
        i++;
        if (i < 15)
            goto again;
    } while (0);
    if (one) {
        if (gFighters[gBattle.target].s.status & 0x400) {
            fontSelect(0x10);
            fontDrawPlain(0xA, 0xB3, 0xC);
            if (!(gFighters[gBattle.target].s.status & 0x400000)) {
                fontDrawPlain(0x37, 0xBB, 0xB);
            }
            fontSelect(0x7C);
            fontDrawPlain(0x1E, 0xC5, gFighters[gBattle.target].c.sex >> 14);
            fontDrawPlain(0x30, 0xC6, 3);
            fontDrawPlain(0x48, 0xC5, gColorGlyphs[gColorNumber[gFighters[gBattle.target].c.element >> 2]]);
            if (gFighters[gBattle.target].s.status2 & 0x3F) {
                fontDrawPlain(0x50, 0xC5, gColorGlyphs[gColorNumber[gFighters[gBattle.target].s.status2 & 0x3F]]);
            }
        }
        if (gFighters[gBattle.target].s.status & 0x400000) {
            color = 0x808080;
            if (gFighters[gBattle.target].c.maxHp / 4 >= gFighters[gBattle.target].c.hp) {
                color = 0x4080;
            }
            if (gFighters[gBattle.target].c.maxHp / 8 >= gFighters[gBattle.target].c.hp) {
                color = 0x3080;
            }
            fontSelect(0x10);
            fontDrawColored(0x37, 0xBB, 0xB, color);
            splitDigits(gFighters[gBattle.target].c.hp);
            for (j = 0, shown = 0; j < 6; j++) {
                if (gDigits[j + 3] != 0 || shown != 0 || j == 5) {
                    fontDrawColored(j * 8 + 5, 0xBB, gDigits[j + 3] + 1, color);
                }
                shown++;
            }
            splitDigits(gFighters[gBattle.target].c.maxHp);
            for (j = 0, shown = 0, fineX = 0x3F0000; j < 6; j++) {
                if (gDigits[j + 3] != 0xFF || shown != 0) {
                    fontDrawColored(fineX >> 16, 0xBB, gDigits[j + 3] + 1, color);
                    shown++;
                    fineX += 0x80000;
                }
            }
        } else {
            /* "????/????" */
            fontSelect(4);
            for (j = 0; j < 4; j++) {
                fontDrawPlain(j * 6 + 0x1F, 0xBB, 5);
                fontDrawPlain(j * 6 + 0x3F, 0xBB, 5);
            }
        }
    }
    fontSelect(0x74);
    fontDraw(6, 0xA5, 3, 3, 0x80808080);
    if (gMonsterListStep == 0) {
        fontSelect(0x84);
        fontDrawPlain(0xF6, 0xE, gMiddleView + 5);
        fontDrawPlain(0xF6, 0xE, gButtonGlyphs[buttonForAction(2, 3)]);
    }
}

/* FAKE: gTargetPlace as a part of a bigger struct */
typedef struct {
    u8 pad0[8];
    VECTOR v;
} RotResult;
#define RESULT (*(RotResult *)((u8 *)&gTargetPlace - 8))
/* Show the targets that are chosen; gives their number less 1. */
s16 targetsShow(void) {
    MATRIX matrix, whole;
    SVECTOR r;
    SVECTOR *mark;
    MATRIX *bone;
    s32 flag;
    s32 i, n;

    memset(&r, 0, 8);
    targetDrawName();
    n = -1;
    if (gMiddleView != 1 || gBattle.cameraShot == 2) {
        PushMatrix();
        for (i = 0; i < 9; i++) {
            if (hasFighterBit(gBattle.targetBits, i)) {
                RotMatrixZYX_gte(&r, &matrix);
                getMark(gFighters[i].s.actor, 0xE, &mark, &bone);
                matrix.t[0] = gFighters[i].s.actor->pos.vx >> 12;
                matrix.t[1] = gFighters[i].s.actor->pos.vy >> 12;
                matrix.t[2] = gFighters[i].s.actor->pos.vz >> 12;
                SetRotMatrix(bone);
                SetTransMatrix(bone);
                n++;
                RotTrans(mark, &gTargetPlace, &flag);
                matrix.t[0] = RESULT.v.vx;
                matrix.t[1] = RESULT.v.vy;
                matrix.t[2] = RESULT.v.vz;
                CompMatrix(gActorCamera, &matrix, &whole);
                RotMatrixZYX_gte(&r, &whole);
                targetDrawMarker(&whole);
            }
        }
        PopMatrix();
        return n;
    }
}
