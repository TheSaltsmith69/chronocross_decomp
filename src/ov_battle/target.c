#include "battle.h"
#include "ov_battle/battle_parts.h"

/* Choosing a target. */

typedef struct { BattleChar *c; s32 angle; } CharAngle;

/* FAKE: the fighters by way of the other address */
#define FIGHTERS ((Fighter *)((u8 *)gFighterStates - 0x16C))

/* The next target to the left (dir 0) or right on the screen; kind: 1: dead ones, 4: only itself, 0x40:
 * party, 0x80: enemies. */
s32 targetNextOnScreen(u8 from, u8 dir, u8 kind) {
    u8 ok[48];
    SVECTOR o;
    SVECTOR v[9];
    s32 i;
    s32 k;
    s32 lo, hi;
    s16 best;
    u8 a = from;
    FighterStates *w;
    s32 dead;

    w = &gFighterStates[a];
    ApplyMatrixSV(gCameraMatrix, &w->s.middle, &o);
    o.vx += gCameraMatrix->t[0];
    i = 0;
    dead = kind & 1;
    k = 0;
    for (; i < 9; k += 8, i++) {
        u8 *f = &ok[i];

        *f = 0;
        if (dead) {
            if (hasFighterBit(gTakingPart, i) != 0 && ((FIGHTERS[i].s.status & 0x80) || FIGHTERS[i].c.hp == 0)) {
                SVECTOR *q = (SVECTOR *)((u8 *)v + k);

                w = &gFighterStates[i];
                ApplyMatrixSV(gCameraMatrix, &w->s.middle, q);
                q->vx += gCameraMatrix->t[0];
                *f = 1;
            }
        } else if (fighterIsAlive(i) != 0 && FIGHTERS[i].s.noTarget == 0 && hasFighterBit(gCommands[18].kind /* FAKE: is gTakingPart; one struct once? */, i) != 0) {
            SVECTOR *q = (SVECTOR *)((u8 *)v + k);

            w = &gFighterStates[i];
            ApplyMatrixSV(gCameraMatrix, &w->s.middle, q);
            q->vx += gCameraMatrix->t[0];
            *f = 1;
        }
    }
    if ((kind & 0xC0) == 0xC0) {
        lo = 0;
        hi = 9;
    } else if (kind & 4) {
        lo = hi = 0;
    } else if (kind & 0x40) {
        lo = 0;
        hi = 3;
    } else {
        lo = 3;
        hi = 9;
    }
    ok[a] = 0;
    for (i = lo; i < hi; i++) {
        if (ok[i] != 0) {
            ok[i] = 0;
            switch (dir) {
            case 0:
                if (v[i].vx > o.vx) {
                    ok[i] = 1;
                }
                break;
            case 1:
                if (v[i].vx < o.vx) {
                    ok[i] = 1;
                }
                break;
            }
        }
    }
    best = -0x8000;
    if (dir == 0) {
        best = 0x7FFF;
    }
    for (i = lo; i < hi; i++) {
        if (ok[i] != 0) {
            switch (dir) {
            case 0:
                if (v[i].vx <= best) {
                    a = i;
                    best = v[i].vx;
                }
                break;
            case 1:
                if (v[i].vx >= best) {
                    a = i;
                    best = v[i].vx;
                }
                break;
            }
        }
    }
    return a;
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
    BattleChar *self, *res, *prev, *c;
    s32 lo, i, j, k, n, hi;

    res = 0;
    if (gMiddleView == 0) {
        return targetNextOnScreen(from, dir, kind);
    }
    self = &gBattleChars[from];
    if ((kind & 0xC0) == 0xC0) {
        lo = 0;
        hi = 9;
    } else if (kind & 0x40) {
        lo = 0;
        hi = 3;
    } else {
        lo = 3;
        hi = 9;
    }
    if (!(kind & 4)) {
        n = 0;
        for (i = lo; i < hi; i++) {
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
        while ((c = battleCharAt(ids[i])) != 0) {
            cur.c = c;
            cur.angle = -ratan2(c->pos.vz, c->pos.vx);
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
    u16 m;
    s32 k = from;
    u8 f = kind;
    s32 i;

    if ((kind & 0xC0) == 0xC0) {
        m = gTakingPart & 0x1FF & gCanBeChosen;
    } else if (kind & 0x40) {
        m = gTakingPart & 7;
    } else {
        m = gTakingPart & 0x1F8 & gCanBeChosen;
    }
    if (!(f & 0x10)) {
        switch (dir) {
        case 0:
            while (1) {
                k = targetNextAround(k, 0, f);
                if (f & 1) {
                    m = 0;
                    if (hasFighterBit(gTakingPart, k) != 0 && ((gFighters[k].s.status & 0x80) || gFighters[k].c.hp == 0)) {
                        m = fighterBit(k);
                        break;
                    }
                } else if (fighterIsAlive(k) != 0 && gFighters[k].s.noTarget == 0) {
                    if (hasFighterBit(gTakingPart, k) != 0) {
                        m = fighterBit(k);
                    }
                    break;
                }
            }
            break;
        case 1:
            while (1) {
                k = targetNextAround(k, 1, f);
                if (f & 1) {
                    m = 0;
                    if (hasFighterBit(gTakingPart, k) != 0 && ((gFighters[k].s.status & 0x80) || gFighters[k].c.hp == 0)) {
                        m = fighterBit(k);
                        break;
                    }
                } else if (fighterIsAlive(k) != 0 && gFighters[k].s.noTarget == 0) {
                    if (hasFighterBit(gTakingPart, k) != 0) {
                        m = fighterBit(k);
                    }
                    break;
                }
            }
            break;
        }
    }
    fighterTurnTo(gBattle.fighter, k);
    gBattle.target = k;
    gBattle.targetBits = m;
    gBattle.targetKind = f & 0xF0;
    for (i = 0; i < 9; i++) {
        if (hasFighterBit(m, i) != 0) {
            gBattle.targetKind++;
        }
    }
    if (!(f & 0x10)) {
        targetFadeOthers();
    }
}

/* Choose a target to start with: the last one if it can still be chosen (kind as above, 2: the first
 * fighter, 4: itself). 1: nobody is dead. */
u8 targetChooseFirst(u8 kind, s32 b, u8 last, u8 show) {
    s32 i, k, lo, hi;
    s32 cnt = 0;
    u16 m, m2;
    u8 none = 0;

    gBattle.noTarget = 0;
    if ((kind & 0xC0) == 0xC0) {
        lo = 0;
        k = 2;
        m = gTakingPart & 0x1FF & gCanBeChosen;
        hi = 9;
        if (kind & 2) {
            k = -1;
        }
    } else if (kind & 4) {
        lo = 0;
        hi = 0;
        m = fighterBit(gBattle.fighter);
        k = gBattle.fighter;
    } else if (kind & 0x40) {
        lo = 0;
        hi = 3;
        m = 0;
        for (i = 0; i < 3; i++) {
            if (hasFighterBit(gTakingPart, i) != 0 && fighterIsAlive(i) != 0) {
                m |= fighterBit(i);
            }
        }
        k = -1;
    } else {
        lo = 3;
        hi = 9;
        m = gTakingPart & 0x1F8 & gCanBeChosen;
        k = 2;
        if (last != 0xFF) {
            k = last - 1;
        }
    }
    if (kind & 1) {
        m = 0;
        m2 = 0;
        for (i = 0; i < 3; i++) {
            if (hasFighterBit(gTakingPart, i) != 0 && ((gFighters[i].s.status & 0x80) || gFighters[i].c.hp == 0)) {
                m |= fighterBit(i);
            }
        }
        if (m == 0) {
            k = gBattle.fighter;
            none = 1;
            m = fighterBit(k);
        } else {
            for (i = 0; i < 3; i++) {
                if (hasFighterBit(m, i) != 0) {
                    k = i;
                    m2 |= fighterBit(i);
                    break;
                }
            }
        }
        if (!(kind & 0x10)) {
            m = m2;
        }
    } else if (!(kind & 4)) {
        while (1) {
            k++;
            if (k >= hi) {
                k = lo;
            }
            if (fighterIsAlive(k) != 0 && gFighters[k].s.noTarget == 0) {
                if (hasFighterBit(gTakingPart, k) != 0 && !(kind & 0x10)) {
                    m = fighterBit(k);
                }
                break;
            }
            cnt++;
            if (cnt >= 10) {
                gBattle.noTarget = 1;
                k = 0;
                m = 1;
                break;
            }
        }
    }
    fighterTurnTo(gBattle.fighter, k);
    gBattle.target = k;
    gBattle.targetBits = m;
    gBattle.targetKind = kind & 0xF0;
    for (i = 0; i < 9; i++) {
        if (hasFighterBit(m, i) != 0) {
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
    s32 dp, z, flag;
    s32 k, j;
    s32 col, i;
    s16 ox, oy;
    s32 abr;
    FontSprite *f;
    POLY_FT4 *p;
    SVECTOR **v;

    col = 0x80808080;
    ox = oy = 0;
    abr = 3;
    f = (FontSprite *)(gMarkerSprites[(gBattleFrame >> 2) & 3] + 4);
    SetRotMatrix(matrix);
    SetTransMatrix(matrix);
    v = gMarkerCorners;
    for (i = 0; i <= 0; i++) {
        p = (POLY_FT4 *)gPacket;
        gPacket = (u8 *)(p + 1);
        *(s32 *)&p->r0 = col;
        *(u32 *)&p->u0 = *(u32 *)&f->u;
        j = *(u16 *)&f->u;
        k = (*(u32 *)&f->w & 0xFFFF00FF) | (abr << 21);
        j += k;
        *(u32 *)&p->u1 = j;
        p->u2 = f->u;
        p->v2 = f->v + f->h;
        p->u3 = f->u + f->w;
        p->v3 = f->v + f->h;
        setPolyFT4(p);
        p->x0 = p->x2 = ox + f->x;
        p->x1 = p->x3 = ox + f->x + f->w;
        p->y0 = p->y1 = oy + f->y;
        p->y2 = p->y3 = oy + f->y + f->h;
        if (RotAverageNclip4(v[0], v[1], v[2], v[3], (s32 *)&p->x0, (s32 *)&p->x1, (s32 *)&p->x3, (s32 *)&p->x2, &dp, &z, &flag) > 0) {
            z >>= 2;
            if (z > 0 && z < 0x1000) {
                AddPrim(&gDrawBuffer->ot[z], p);
            }
        }
    }
}

/* The name of the target, and its HP and elements if they are known (0x400: seen through, 0x400000:
 * of the party). */
void targetDrawName(void) {
    u16 name[16];
    u16 *p;
    u8 *w;
    s32 ox;
    u16 *s;
    s32 n;
    s32 j;
    s32 i, x, off, c, f, x2;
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
        s = name;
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
        s = name;
        n = 0;
    }
    do {
    } while (s[n++]);
    fontSelect(4);
    do { /* FAKE: only steers register allocation */
        x = 0;
        i = 0;
        ox = 10;
        w = gGlyphWidths;
    again:
        p = &name[i];
        fontDrawPlain(x + ox, 0xA9, *p);
        if (*p) {
            x += w[*p - 0x5A];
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
            c = 0x808080;
            if (gFighters[gBattle.target].c.maxHp / 4 >= gFighters[gBattle.target].c.hp) {
                c = 0x4080;
            }
            if (gFighters[gBattle.target].c.maxHp / 8 >= gFighters[gBattle.target].c.hp) {
                c = 0x3080;
            }
            fontSelect(0x10);
            fontDrawColored(0x37, 0xBB, 0xB, c);
            splitDigits(gFighters[gBattle.target].c.hp);
            for (j = 0, f = 0; j < 6; j++) {
                if (gDigits[j + 3] != 0 || f != 0 || j == 5) {
                    fontDrawColored(j * 8 + 5, 0xBB, gDigits[j + 3] + 1, c);
                }
                f++;
            }
            splitDigits(gFighters[gBattle.target].c.maxHp);
            for (j = 0, f = 0, x2 = 0x3F0000; j < 6; j++) {
                if (gDigits[j + 3] != 0xFF || f != 0) {
                    fontDrawColored(x2 >> 16, 0xBB, gDigits[j + 3] + 1, c);
                    f++;
                    x2 += 0x80000;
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
    MATRIX m, m2;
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
                RotMatrixZYX_gte(&r, &m);
                getMark(gFighters[i].s.actor, 0xE, &mark, &bone);
                m.t[0] = gFighters[i].s.actor->pos.vx >> 12;
                m.t[1] = gFighters[i].s.actor->pos.vy >> 12;
                m.t[2] = gFighters[i].s.actor->pos.vz >> 12;
                SetRotMatrix(bone);
                SetTransMatrix(bone);
                n++;
                RotTrans(mark, &gTargetPlace, &flag);
                m.t[0] = RESULT.v.vx;
                m.t[1] = RESULT.v.vy;
                m.t[2] = RESULT.v.vz;
                CompMatrix(gActorCamera, &m, &m2);
                RotMatrixZYX_gte(&r, &m2);
                targetDrawMarker(&m2);
            }
        }
        PopMatrix();
        return n;
    }
}
