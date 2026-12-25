#include "field.h"

typedef struct { u8 b[0x4000]; } SoundData;
typedef struct { s16 v[0x200]; } StoryFlags;       /* what is saved of the script variables ... */
typedef struct { u8 b[0x3D0]; } StoryFlagsPart;    /* ... and what of it is copied in each frame */

typedef struct { u8 b[8]; } StoryFlagsHead;

/* Two corners in one register each, for func_80026C64 and gte_ldsxy3. */
#define PACK_XZ(x, z) (((x) << 16) + (z))
#define CORNER(p) (((p).z << 16) + (p).x)

/* One bit of a word, read as a bitfield: `== 1` is other code than with a shift. */
#define BIT_OF(x, n) (((struct { u32 lo : n, bit : 1; } *)&(x))->bit)

/* A rectangle that is copied as two words. */
typedef struct { s32 xy, wh; } RectWords;

/* What the main program runs next. */
typedef struct { u32 lo : 4, next : 4; } NextMode;

/* First part of the file of an area. */
typedef struct {
    s16 camera[9], cameraX, cameraY, cameraZ;
    u16 distance;
    s16 maxX, minX, maxY, minY, nobjects, nlayers;
    s16 h26;
    struct { u16 h0, h2; } layers[1];
} AreaHeader;

extern u8 D_8002C1C8[];
extern u8 D_800567D0[];
extern NextMode D_8006CE2C;
/* the library in libpress.c */
void func_800A39B4(void *table);                 /* DecDCTvlcBuild */
void func_800A3AA4(s32 mode);                    /* DecDCTReset */
void func_800A3BFC(void *codes, s32 mode);       /* DecDCTin */
void func_800A3C78(void *dots, s32 size);        /* DecDCTout */
void func_800A3D34(void (*done)(void));          /* DecDCToutCallback */
void func_800A4124(s32 size);                    /* DecDCTvlcSize2 */
s32 func_800A4154(void *picture, void *codes, void *table);   /* DecDCTvlc2 */
extern volatile u32 D_1F801098;                  /* control of the DMA from the MDEC */
extern s32 D_80072398;
extern SoundData *D_8007240C;
extern SoundData D_80072680;
extern FileLoad D_8007E6F0[3];
extern u8 D_8007EDEC[4], D_8007EDF0[4];
/* triangles and quadrangles of a model, with everything (slow) */
void func_800205B0(Actor *, void *data, s32 count, u32 *ot);
void func_8002096C(Actor *, void *data, s32 count, u32 *ot);
void func_801D2804(s32);
void func_801D2900(s32);
void func_801D2C1C(s32);
void func_801D3034(s32);
void func_801D3174(s32);
void func_801EE0B0(void);
void func_801F07BC(void);
void func_801F0A84(void);
void func_801F0CD8(void);
/* parts of the developers' tools, not on the disc */
s32 func_8031A4DC(void **data, MovieHeader **header);   /* func_800DB9A0 and ... */
void func_8031A5D8(void);                              /* func_800DA1A0 for a movie on the PC */
void func_80315DE8(void);
void func_80317888(char *name);
void func_80317904(s32 r, s32 g, s32 b, s32 abr, s32 frames);
void func_803197C0(void);
void func_803198FC(u32 *ot, u32 *ot2, s32 buffer);



void func_800A44A4(void) {
    if (D_8006B3F5 != 0) {
        ((void (*)(s32))func_800458F4)(0);
        func_80044EE0(0);
        func_80044B0C(0);
        func_80044EE0(0);
        VSync(3);
        do {
            VSync(3);
        } while (CdControlB(8, 0, D_800E2200) == 0);
    }
}

/* Read a file from the PC of the developers. */
void func_800A4518(char *name, void *dst, s32 size) {
    s32 fd;

    fd = PCopen(name, 0, 0);
    PCread(fd, dst, size);
    func_80028614(fd);
}

/* Load the file tables of disc n; returns 0 if fine, 2 for a wrong disc type, 3 for the other disc. */
s32 func_800A4574(s32 n) {
    s32 buf[0xC];
    u8 loc[8];
    s32 r;

    func_80044EE0(0);
    if (D_8006B3F5 == 0) {
        r = 0;
        if (n == 1) {
            func_800A4518("c:\\work\\cdrom.mdg", D_80087950[0], 0x60E0);
            func_800A4518("c:\\work\\cdrom.fid", D_80087950[1], 0x22);
            func_800A4518("c:\\work\\cdrom.fnd", D_80087950[2], 0x60E00);
        } else {
            func_800A4518("c:\\work\\cdrom2.mdg", D_80087950[0], 0x60E0);
            func_800A4518("c:\\work\\cdrom2.fid", D_80087950[1], 0x22);
            func_800A4518("c:\\work\\cdrom2.fnd\0A    ", D_80087950[2], 0x60E00);
        }
        D_8006B47A = n;
    } else {
        CdIntToPos(0, loc);
        do {
            VSync(3);
            CdControlB(1, 0, D_800E2200);
        } while (!(D_800E2200[0] & 0x10));
        do {
            VSync(3);
            CdControlB(1, 0, D_800E2200);
        } while (D_800E2200[0] & 0x10);
        do {
            VSync(3);
            r = CdControlB(1, 0, D_800E2200);
        } while (!(D_800E2200[0] & 2) || r == 0);
        do {
            VSync(3);
        } while (CdControlB(0x13, 0, D_800E2200) == 0);
        do {
            VSync(3);
        } while (CdControlB(2, loc, D_800E2200) == 0);
        VSync(3);
        r = CdControlB(0x15, 0, D_800E2200);
        VSync(3);
        if (((D_800E2200[0] & 1) && (D_800E2200[1] & 0x40)) || r == 0) {
            return 2;
        }
        func_80044B0C(0xA0);
        func_80044EE0(0);
        VSync(3);
        VSync(3);
        func_80045E78(0x17, buf, 0x2C, 0);
        func_80044EE0(0);
        r = 2;
        if (buf[8] == 0x4F524843 && buf[9] == 0x52434F4E) {
            r = 3;
            if (*(u8 *)buf == n) {
                func_80045E78(0x18, D_80087950[0], 0x60E0, 0);
                r = 0;
                func_80044EE0(0);
                func_80045E78(0x25, D_80087950[1], 0x22, 0);
                func_80044EE0(0);
            }
        }
    }
    if (r == 0) {
        D_8006B47A = n;
    }
    return r;
}

/* Draw the icons of the active ailments, right-aligned at x = 0x130. */
void func_800A4874(u32 *ot, s32 n) {
    s32 w = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_800E24C8[i] != 0) {
            w += D_800E14E8[i * 4 + 2];
            (*(D_800E2388 + i))[n].x0 = 0x130 - w; /* FAKE: `D_800E2388[i][n]` */
            D_800E2388[i][n].y0 = D_800E14E8[i * 4 + 1] + 8;
            D_800E2388[i][n].x1 = D_800E14E8[i * 4 + 2] + 0x130 - w;
            D_800E2388[i][n].y1 = D_800E14E8[i * 4 + 1] + 8;
            D_800E2388[i][n].x2 = 0x130 - w;
            D_800E2388[i][n].y2 = D_800E14E8[i * 4 + 1] + 8 + D_800E14E8[i * 4 + 3];
            D_800E2388[i][n].x3 = D_800E14E8[i * 4 + 2] + 0x130 - w;
            D_800E2388[i][n].y3 = D_800E14E8[i * 4 + 1] + 8 + D_800E14E8[i * 4 + 3];
            AddPrim(ot, &D_800E2388[i][n]);
        }
    }
}

/* Draw the mark for a slowed down (on = 0) or sped up game at x, y. */
void func_800A49E4(s32 x, s32 y, u32 *ot, s32 n, s32 on) {
    s32 i;

    for (i = 0; i < 3; i++) {
        D_800E2298[i][n].x0 = x;
        D_800E2298[i][n].y0 = y;
        D_800E2298[i][n].x1 = x + 0x3C;
        D_800E2298[i][n].y1 = y;
        D_800E2298[i][n].x2 = x;
        D_800E2298[i][n].y2 = y + 0xF;
        D_800E2298[i][n].x3 = x + 0x3C;
        D_800E2298[i][n].y3 = y + 0xF;
    }
    if (on == 0) {
        AddPrim(ot, &D_800E2298[1][n]);
    } else {
        AddPrim(ot, &D_800E2298[2][n]);
    }
    AddPrim(ot, &D_800E2298[0][n]);
}

/* Prepare the polygons of the ailment icons. */
void func_800A4AC4(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        POLY_FT4 *p = &D_800E2388[i][0];
        POLY_FT4 *q = &D_800E2388[i][1];

        func_80011574(p);
        p->u0 = D_800E14E8[i * 4];
        p->v0 = D_800E14E8[i * 4 + 1] + 0x70;
        p->u1 = D_800E14E8[i * 4] + D_800E14E8[i * 4 + 2];
        p->v1 = D_800E14E8[i * 4 + 1] + 0x70;
        p->u2 = D_800E14E8[i * 4];
        p->v2 = D_800E14E8[i * 4 + 1] + 0x70 + D_800E14E8[i * 4 + 3];
        p->u3 = D_800E14E8[i * 4] + D_800E14E8[i * 4 + 2];
        p->v3 = D_800E14E8[i * 4 + 1] + 0x70 + D_800E14E8[i * 4 + 3];
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->clut = GetClut(0x30, 0xFB);
        p->tpage = GetTPage(0, 0, 0x380, 0x70);
        *q = *p;
    }
}

/* Prepare the polygons of the ailment icons and of the game speed marks. */
void func_800A4C4C(void) {
    s32 i;

    func_800A4AC4();
    for (i = 0; i < 3; i++) {
        POLY_FT4 *p = &D_800E2298[i][0];
        POLY_FT4 *q = &D_800E2298[i][1];

        func_80011574(p);
        p->u0 = 0xA0;
        p->v0 = i * 15 + 0x80;
        p->u1 = 0xDC;
        p->v1 = i * 15 + 0x80;
        p->u2 = 0xA0;
        p->v2 = i * 15 + 0x8F;
        p->u3 = 0xDC;
        p->v3 = i * 15 + 0x8F;
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->clut = GetClut(0x40, 0xFB);
        if (i == 0) {
            p->tpage = GetTPage(0, 2, 0x3A8, 0x80);
            p->code |= 2;
        } else {
            p->tpage = GetTPage(0, 0, 0x3A8, 0x80);
        }
        *q = p[0];
    }
}

/* Soft reset when L1, L2, R1, R2, Select and Start are held. */
void func_800A4DB0(void) {
    if ((D_8007E9F0 & 0x90F) == 0x90F) {
        func_8003F63C();
    }
}

/* Free the copy of the picture made for the fade below. */
void func_800A4DE4(void) {
    func_8003D504(D_800E2238);
}

/* Start a fade to black: keep a copy of the picture on the screen and prepare the darkening tiles. */
void func_800A4E0C(void) {
    void *p; /* FAKE: not used again */

    D_800E2238 = p = func_8003D8F4(0x28000, 1, 2);
    func_800D6C58(D_800E3A44 * 320, 0, 320, 0xE0, D_800E2238);
    func_80011694(&D_800E2248[0]);
    D_800E2248[0].r0 = 0;
    D_800E2248[0].g0 = 0;
    D_800E2248[0].b0 = 0;
    D_800E2248[0].y0 = 0;
    D_800E2248[0].x0 = 0;
    D_800E2248[0].w = 320;
    D_800E2248[0].h = 0xE0;
    D_800E2248[0].code |= 2;
    D_800E2248[1] = D_800E2248[0];
    SetDrawMode(&D_800E2268[0], 0, 0, GetTPage(0, 2, 0, 0), 0);
    SetDrawMode(&D_800E2268[1], 0, 0, GetTPage(0, 2, 0, 0), 0);
    DrawSync(0);
}

/* One step of the fade to black; -1 while it is still running, 0 at the end. */
s32 func_800A4F44(void) {
    func_800A748C();
    ClearOTagR(D_80086FB4->ot2, 8);
    addPrim(D_80086FB4->ot2, &D_800E2248[D_800E3A44]);
    addPrim(D_80086FB4->ot2, &D_800E2268[D_800E3A44]);
    func_800D6900();
    D_8007EE88[D_800E3A44].draw.ofs[0] = D_800E3A44 * 320;
    D_8007EE88[D_800E3A44].draw.ofs[1] = 0;
    PutDrawEnv(&D_80086FB4->draw);
    PutDispEnv(&D_80086FB4->disp);
    SetDispMask(1);
    if (D_800E2248[D_800E3A44].r0 == 0xFC || D_800E2248[D_800E3A44].r0 == 0xFF) {
        ClearImage(&D_80086FB4->draw.clip, 0, 0, 0);
        D_800E2248[D_800E3A44].r0 = D_800E2248[D_800E3A44].g0 = D_800E2248[D_800E3A44].b0 = 0xFF;
        return 0;
    }
    D_800E2248[D_800E3A44].r0 += 12;
    D_800E2248[D_800E3A44].g0 += 12;
    D_800E2248[D_800E3A44].b0 += 12;
    func_800D6C94(D_800E3A44 * 320, 0, 320, 224, D_800E2238);
    DrawOTag(&D_80086FB4->ot2[7]);
    return -1;
}

/* Set the visible part of both screen buffers. */
void func_800A5150(void) {
    D_8007EE88[0].disp.screen.y = 10;
    D_8007EE88[1].disp.screen.y = 10;
    D_8007EE88[0].disp.screen.w = 0x100;
    D_8007EE88[1].disp.screen.w = 0x100;
    D_8007EE88[0].disp.screen.x = 0;
    D_8007EE88[1].disp.screen.x = 0;
    D_8007EE88[0].disp.screen.h = 0xD8;
    D_8007EE88[1].disp.screen.h = 0xD8;
}

/* Set up both screen buffers. */
void func_800A5188(void) {
    SetDefDrawEnv(&D_8007EE88[0].draw, 0, 0, 0x140, 0xE0);
    SetDefDrawEnv(&D_8007EE88[1].draw, 0x140, 0, 0x140, 0xE0);
    SetDefDispEnv(&D_8007EE88[0].disp, 0x140, 0, 0x140, 0xE0);
    SetDefDispEnv(&D_8007EE88[1].disp, 0, 0, 0x140, 0xE0);
    func_800A5150();
    VSync(0);
    PutDrawEnv(&D_80086FB4->draw);
    PutDispEnv(&D_80086FB4->disp);
}

/* Set up the graphics hardware for the field. */
void func_800A5240(void) {
    ResetGraph(1);
    InitGeom();
    func_80026784(0xA0, 0x78);
    func_800267A4(0x80);
    func_800A5188();
    SetFarColor(0xFF, 0xFF, 0xFF);
    SetFogNear(0xBB8, 0x500);
    SetBackColor(0, 0, 0);
}

/* Make the camera matrix that looks from one point at another. */
void func_800A52B0(MATRIX *m, SVECTOR *from, SVECTOR *at, SVECTOR *up) {
    VECTOR v, z, x, y;

    v.vx = up->vx;
    v.vy = up->vy;
    v.vz = up->vz;
    VectorNormal(&v, &y);
    v.vx = at->vx - from->vx;
    v.vy = at->vy - from->vy;
    v.vz = at->vz - from->vz;
    VectorNormal(&v, &z);
    OuterProduct12(&y, &z, &v);
    VectorNormal(&v, &x);
    OuterProduct12(&z, &x, &v);
    VectorNormal(&v, &y);
    m->m[0][0] = x.vx;
    m->m[0][1] = x.vy;
    m->m[0][2] = x.vz;
    m->m[1][0] = y.vx;
    m->m[1][1] = y.vy;
    m->m[1][2] = y.vz;
    m->m[2][0] = z.vx;
    m->m[2][1] = z.vy;
    m->m[2][2] = z.vz;
    PushMatrix();
    ApplyMatrix(m, from, &v);
    m->t[0] = -v.vx;
    m->t[1] = -v.vy;
    m->t[2] = -v.vz;
    PopMatrix();
}

/* Set the semi-transparency bit in the colors of a palette. */
void func_800A544C(u32 *clut, s32 n) {
    n = n / 2;
    while (--n != -1) {
        *clut++ |= 0x80008000;
    }
}

/* Clear the semi-transparency bit in the colors of a palette. */
void func_800A5490(u16 *clut, s32 n) {
    u32 *p = (u32 *)clut;

    n = n / 2;
    while (--n != -1) {
        *p++ &= 0x7FFF7FFF;
    }
}

/* Copy an image and its palette to video memory. */
void func_800A54D4(void *image, s32 x, s32 y, s32 clutX, s32 clutY) {
    func_80033588(image, clutX, clutY, x, y);
    DrawSync(0);
}

/* Start loading the third file of area a. */
void func_800A550C(s32 a) {
    s32 n;
    u8 *p;

    func_8004582C(5);
    n = a * 3 + 0x85;
    p = func_8003D8F4(func_80044924(n), 1, 2);
    D_800724E8 = p;
    func_80045F14(n, p, 0);
}

/* Is that file loaded? 0 if yes, -1 if not. */
s32 func_800A5578(void) {
    if (func_80044DD4() != 0) {
        return -1;
    }
    D_8007E6A8 = -1;
    return 0;
}

/* Start loading the first two files of area n. */
void func_800A55B4(s32 n) {
    s32 unused[2]; /* FAKE: unused stack slot */
    s32 f;

    func_8004582C(5);
    f = n * 3;
    D_8007E6F0[0].file = f + 0x83;
    D_8007E6F0[0].dst = D_8007E698 = func_8003D8F4(func_80044924(f + 0x83), 1, 2);
    D_8007E6F0[1].file = f + 0x84;
    D_8007E6F0[1].dst = D_8007E6B0 = func_8003D8F4(func_80044924(f + 0x84), 1, 2);
    D_8007E6F0[2].file = 0;
    D_8007E6F0[2].dst = 0;
    func_80046698(D_8007E6F0, 0);
}

/* Load the files of area n ahead; 0 when they are there, -1 while loading. Files of another area are thrown away. */
s32 func_800A565C(s32 n) {
    func_8004582C(5);
    if (func_80044DD4() != 0) {
        return -1;
    }
    if (n == D_8007E6A8) {
        return 0;
    }
    if (D_8007E6A0 == 0) {
        func_8003D504(D_8007E698);
        func_8003D504(D_8007E6B0);
        return D_8007E6A0 = -1;
    }
    func_800A55B4(n);
    D_8007E6A8 = n;
    return -1;
}

/* Load the models of the party. */
void func_800A570C(void) {
    s32 i;

    func_8004582C(5);
    for (i = 0; i < 3; i++) {
        CharSlot *e = &D_800E5598[i];

        e->model = func_8003D8F4(0x8800, 0, 2);
        e->x = D_800E14F8[i * 2];
        e->y = D_800E14F8[i * 2 + 1];
        e->clutX = 0;
        e->clutY = i + 0xF0;
    }
    for (i = 0; i < 3; i++) {
        if (D_8007E6C0[i] == 0xFF) {
            break;
        }
        *(CharModel *)D_800E5598[i].model = *(CharModel *)D_8007E6D8[i];
        func_8003D504(D_8007E6D8[i]);
    }
    for (i = 0; i < 3; i++) {
        if (D_8007E6C0[i] == 0xFF) {
            break;
        }
        func_800A54D4(D_8007E778[i], D_800E5598[i].x, D_800E5598[i].y, D_800E5598[i].clutX, D_800E5598[i].clutY);
        func_8003D504(D_8007E778[i]);
        func_800C08AC(i);
    }
}

void func_800A58B4(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (D_8007E6C0[i] != 0xFF) {
            actorFileToOffsets(D_800E5598[i].model);
        }
        func_8003D504(D_800E5598[i].model);
    }
}

BattleChar *func_800A593C(s32 a) {
    if (a < 0) {
        a = ~a;
        if (a >= 6) {
            return 0;
        }
        if (D_800E4914[a] == 0xFF) {
            return 0;
        }
        D_800E5FA8[a].actor = D_800E257C[D_800E4914[a]].actor;
        return &D_800E5FA8[a];
    }
    if (a >= 6) {
        return 0;
    }
    if (D_800E3A50.partyObject[a] == 0xFF) {
        return 0;
    }
    D_800E3A50.party[a].actor = D_800E257C[D_800E3A50.partyObject[a]].actor;
    return &D_800E3A50.party[a];
}

BattleChar *func_800A5A28(s32 a) {
    if (a < 0) {
        a = ~a;
        if (a >= 6) {
            return 0;
        }
        if (D_800E491C[a] == 0xFF) {
            return 0;
        }
        D_800E60D0[a].actor = D_800E257C[D_800E491C[a]].actor;
        return &D_800E60D0[a];
    }
    if (a >= 6) {
        return 0;
    }
    if (D_800E3A50.monsterObject[a] == 0xFF) {
        return 0;
    }
    D_800E3A50.monsters[a].actor = D_800E257C[D_800E3A50.monsterObject[a]].actor;
    return &D_800E3A50.monsters[a];
}

BattleChar *func_800A5B14(s32 a) {
    if (a < 0) {
        a = ~a;
        if (a >= 6) {
            return 0;
        }
        if (D_800E41CC[a] == 0xFF) {
            return 0;
        }
        D_800E5470[a].actor = D_800E257C[D_800E41CC[a]].actor;
        return &D_800E5470[a];
    }
    if (a >= 6) {
        return 0;
    }
    if (D_800E3A50.otherObject[a] == 0xFF) {
        return 0;
    }
    D_800E3A50.others[a].actor = D_800E257C[D_800E3A50.otherObject[a]].actor;
    return &D_800E3A50.others[a];
}

#define START ((u8 *)file + *part)
#define PART(T) ((T *)(*part + (s32)file))

/* Set up the area from its files: camera, limits, layers, script, dialogue, sounds and models. */
void func_800A5C00(void) {
    u8 unused[0x30]; /* FAKE: unused stack slot */
    s32 *file, *part, *q, *t;
    s32 cnt, base, i, len;
    void *a, *b, *src;
    s32 m;
    void *c;

    func_800308F8(func_800A5A28);
    func_80030904(func_800A593C);
    func_800308E0(func_800A5B14);
    initActors();
    D_800A1204 = 2;
    D_8006B3EE = 2;
    D_1F800000 = 3;
    func_8004582C(5);
    D_800E560C = c = func_8003D8F4(func_80044924(D_8007E6E8 * 3 + 0x84), 0, 1);
    src = D_8007E6B0;
    memcpy(c, src, func_80044924(D_8007E6E8 * 3 + 0x84));
    func_8003D504(D_8007E6B0);
    func_80029CEC(D_800E560C, 5, D_8007E6E8 * 3 + 0x84);
    func_80041AEC(D_800E560C);
    func_80042004(D_800E560C);
    func_80041FD4(D_800E560C);
    func_80042214(D_800E560C);
    file = D_8007E698;
    base = 9;
    cnt = file[0];
    func_8003D8A8(2);
    func_8004582C(5);
    part = file + 1;
    D_800E2508.camera.m[0][0] = ((s16 *)(START))[0];
    D_800E2508.camera.m[0][1] = ((s16 *)(START))[1];
    D_800E2508.camera.m[0][2] = PART(AreaHeader)->camera[2];
    D_800E2508.camera.m[1][0] = PART(AreaHeader)->camera[3];
    D_800E2508.camera.m[1][1] = PART(AreaHeader)->camera[4];
    D_800E2508.camera.m[1][2] = PART(AreaHeader)->camera[5];
    D_800E2508.camera.m[2][0] = PART(AreaHeader)->camera[6];
    D_800E2508.camera.m[2][1] = PART(AreaHeader)->camera[7];
    D_800E2508.camera.m[2][2] = PART(AreaHeader)->camera[8];
    D_800E2508.camera.t[0] = PART(AreaHeader)->cameraX;
    D_800E2508.camera.t[1] = PART(AreaHeader)->cameraY;
    D_800E2508.camera.t[2] = PART(AreaHeader)->cameraZ;
    D_800E2508.distance = PART(AreaHeader)->distance;
    D_800E3A50.maxX = PART(AreaHeader)->maxX;
    D_800E3A50.minX = PART(AreaHeader)->minX;
    D_800E3A50.maxY = PART(AreaHeader)->maxY;
    D_800E3A50.minY = PART(AreaHeader)->minY;
    D_800E2508.nobjects = PART(AreaHeader)->nobjects;
    D_800E2508.nlayers = PART(AreaHeader)->nlayers;
    i = 0;
    D_800E2508.w98 = func_8003D8F4(D_800E2508.nlayers * 12, 0, 2);
    D_800E39E4 = (s16 *)D_800E2508.w98;
    D_800E55C8 = (DVECTOR *)D_800E2508.w98;
    D_800E3A50.flags[0] = 0;
    D_800E3A50.flags[1] = 0;
    D_800E3A50.w64 = 0;
    D_800E3A50.w68 = 0;
    D_800E39E4 += D_800E2508.nlayers * 2;
    D_800E55C8 += D_800E2508.nlayers * 2;
    D_800E3A50.minY -= 0x18;
    for (i = 0; i < 0x40; i++) {
        D_800E3A50.colors[i].r = D_800E3A50.colors[i].g = D_800E3A50.colors[i].b = 0x80;
    }
    for (i = 0; i < D_800E2508.nlayers; i++) {
        D_800E2508.w98[i] = *(u16 *)((u8 *)file + i * 4 + *part + 0x28);
        if (D_800E2508.w98[i] == 0) {
            D_800E2508.w98[i]++;
        }
    }
    part++;
    func_800D6C94(0, 0xE0, 0x100, 0x10, START);
    part++;
    D_800E41AC = func_800339DC(START) / 24;
    D_800E14BC = (Zone *)func_80033974(START, 0);
    part++;
    {
        s32 k;
        u8 *u;

        u = (u8 *)(D_800E3A48 = (AreaScript *)func_80033974(START, 0));
        k = *(s32 *)(u + 0x80);
        D_800E14B8 = u += 0x84;
        D_800E14B8 += k * 64;
    }
    part++;
    {
        s32 n;

        D_800E2508.ntriangles = *(s32 *)(START);
        n = D_800E2508.ntriangles * 14;
        D_800E2508.triangles = func_8003D8F4(n, 0, 2);
        memcpy(D_800E2508.triangles, (void *)(*part + (s32)file + 4), n);
        part++;
    }
    {
        s32 n;

        n = *(u32 *)(START) / 8;
        n *= 8;
        D_800E2508.vertices = func_8003D8F4(n, 0, 2);
        memcpy(D_800E2508.vertices, (void *)(*part + (s32)file + 4), n);
        part++;
    }
    D_800E2508.grounds = func_8003D8F4(0x400, 0, 2);
    __builtin_memcpy(D_800E2508.grounds, START, 0x400);
    part++;
    len = func_800339DC(START);
    a = func_80033974(START, 1);
    part++;
    D_800E41B8 = (FieldText *)func_80033974(START, 0);
    part++;
    D_800E2280 = 0;
    if (*(s32 *)(START) == 0x31736F79) {
        s32 n;

        n = ((s32 *)(START))[1];
        D_800E2280 = 1;
        D_800E3A4C = func_8003D8F4(n, 0, 2);
        memcpy(D_800E3A4C, (void *)(*part + (s32)file + 8), n);
        part++;
        n = *(s32 *)(*part + (s32)file + 4);
        if ((u32)n > 16) {
            q = (s32 *)((u8 *)file + (*part + 8));
            t = q;
            m = *t;
            for (i = 0; i < m; i++) {
                t++;
                func_8004AC00((u8 *)q + *t, 1);
            }
        }
        base = 11;
    } else {
        part--;
    }
    D_800E5590 = 0;
    for (i = 0; i < cnt - base; i++) {
        s32 n;

        part++;
        n = *(s32 *)(START);
        D_800E5050[i].model = func_8003D8F4(n, 0, 2);
        D_800E5050[i].x = *(u16 *)(*part + (s32)file + 4);
        D_800E5050[i].y = *(u16 *)(*part + (s32)file + 6);
        D_800E5050[i].clutX = *(u16 *)(*part + (s32)file + 8);
        D_800E5050[i].clutY = *(u16 *)(*part + (s32)file + 10);
        memcpy(D_800E5050[i].model, (void *)(*part + (s32)file + 12), n);
        actorFileToPointers(D_800E5050[i].model);
        D_800E5590++;
    }
    func_800B58C8(D_8007E6E8);
    for (i = 0; i < D_800E2508.nlayers; i++) {
        ((DVECTOR *)D_800E39E4)[i].vx = ((DVECTOR *)D_800E39E4)[i].vy = 0;
        D_800E55C8[i].vx = D_800E55C8[i].vy = 0;
    }
    func_800A67EC();
    for (i = 0; i < 0x200; i++) {
        D_800E57A0[i + 0x200] = 0;
    }
    func_800B5B98(0x3C, 0);
    func_800B5B98(0x46, 1);
    if (PadInfoAct(0, -1, 1) == 0) {
        func_800B5B98(0x38, 1);
    } else {
        func_800B5B98(0x38, 0);
    }
    func_800ACF60(0);
    func_800ACF60(1);
    if (D_8006B3F4) {
        func_80315DE8();
    }
    func_800B02B0();
    func_800CF188();
    func_8003D504(D_8007E698);
    b = func_8003D8F4(len, 1, 2);
    memcpy(b, a, len);
    func_8003D504(a);
    func_800AC794(b);
    func_8003D504(b);
    func_80033074(D_800E2508.distance);
    func_800267A4(D_800E2508.distance);
    func_800B5B98(6, D_8007E6E8);
    if (D_8006B456 == 0 && D_8006B3F7 != 0) {
        func_800B5B98(0x34, 1);
        D_800E5468 = 1;
    } else {
        func_800B5B98(0x34, 0);
        D_800E5468 = 0;
    }
    D_800E3D48 = *D_800E2588;
    D_800E546C = 1;
    func_800C882C();
    D_800E546C = 0;
    D_8006B390 = (u8 *)D_800E41C0;
    func_800307CC(1);
    D_800724E4 = func_800B5B34(0x52);
    if (D_8006417C == 0 && D_800E60C8 != 0) {
        D_8007257C = 1;
        func_8001BF48(D_800E5614, 0, 0, D_80076688);
    }
}

/* Clear one of the six lists of characters used by the effects. */
void func_800A66A0(s32 k) {
    s32 i;

    for (i = 0; i < 6; i++) {
        switch (k) {
        case 0:
            D_800E3A50.party[i].actor = 0;
            D_800E3A50.partyObject[i] = 0xFF;
            D_800E3A50.party[i].w14 &= ~2;
            break;
        case 1:
            D_800E3A50.monsters[i].actor = 0;
            D_800E3A50.monsterObject[i] = 0xFF;
            D_800E3A50.monsters[i].w14 &= ~2;
            break;
        case 2:
            D_800E3A50.others[i].actor = 0;
            D_800E3A50.otherObject[i] = 0xFF;
            D_800E3A50.others[i].w14 &= ~2;
            break;
        case 3:
            D_800E5FA8[i].actor = 0;
            D_800E4914[i] = 0xFF;
            D_800E5FA8[i].w14 &= ~2;
            break;
        case 4:
            D_800E60D0[i].actor = 0;
            D_800E491C[i] = 0xFF;
            D_800E60D0[i].w14 &= ~2;
            break;
        case 5:
            D_800E5470[i].actor = 0;
            D_800E41CC[i] = 0xFF;
            D_800E5470[i].w14 &= ~2;
            break;
        }
    }
}

/* Clear the field state before a new area is loaded. */
void func_800A67EC(void) {
    s32 i, *v;

    for (i = 0; i < 6; i++) {
        func_800A66A0(i);
    }
    for (i = 0; i < 4; i++) {
        D_800E3A50.stepKind[i] = 0xFF;
    }
    for (i = 0; i < 8; i++) {
        D_800E3A50.watched[i] = -1;
    }
    for (i = 0; i < 3; i++) {
        func_80021C0C(i);
    }
    for (i = 0; i < 3; i++) {
        D_800E3A50.gather[i].state = 0;
    }
    for (i = 0; i < 0x20; i++) {
        D_800E39C0[i] = 0;
    }
    func_800C9728();
    func_800A4C4C();
    D_8007E69E = 0;
    func_8001B0F8(1);
    D_800E3A0A = 0x18;
    D_800E41D4 = 0;
    D_800E41D6 = 0;
    D_800E3A18 = 0;
    D_800E25A8 = 0;
    D_800E3A00 = 0;
    D_800E39E0 = 0;
    D_800E3A1A = 0;
    D_800E41D8 = 0;
    D_800E41D3 = 0;
    D_800E5460 = 0;
    D_800E5049 = 0;
    D_800E41D9 = 0;
    D_800E41D2 = 0;
    D_800E41A4 = 0;
    D_800E5799 = 0;
    D_800E3A50.wave[5] = 0;
    D_800E3A50.wave[4] = 0;
    D_800E3A50.wave[3] = 0;
    D_800E3A50.wave[2] = 0;
    D_800E3A50.wave[1] = 0;
    D_800E3A50.wave[0] = 0;
    D_800E3A50.waveFrames = 0;
    D_800E3A50.wavesEnd = 0;
    D_800E3A50.waveStep[5] = 0;
    D_800E3A50.waveStep[4] = 0;
    D_800E3A50.waveStep[3] = 0;
    D_800E3A50.waveStep[2] = 0;
    D_800E3A50.waveStep[1] = 0;
    D_800E3A50.waveStep[0] = 0;
    D_800E3A50.h2FC = 0;
    D_800E3A50.bits.w |= 0x4000;
    D_800E5798 = 0;
    D_800E3A50.bits.w &= ~0x400;
    D_800E3A50.bits.w &= ~0x20000;
    D_800E3A50.bits.w &= ~0x10000;
    D_800E3A50.bits.w &= ~0x20;
    D_800E3A50.bits.w &= ~0x200;
    D_800E3A50.bits.w &= ~0x100;
    D_800E3A50.bits.w &= ~0x40;
    D_800E3A50.bits.w &= ~0x10;
    D_800E3A50.bits.w &= ~0x8;
    D_800E3A50.bits.w &= ~0x4;
    D_800E3A50.bits.w &= ~0x2;
    D_800E3A50.bits.w &= ~0x1;
    D_800E3A50.bits.w &= ~0x80;
    D_800E3A50.bits.w &= ~0x2000;
    D_800E3A50.bits.w &= ~0x1000;
    D_800E3A50.bits.w &= ~0x800;
    D_800E3A50.bits.w &= ~0x8000;
    D_800E3A50.bits.w &= ~0x40000;
    D_800E3A50.bits.w &= ~0x80000;
    D_800E418D = 0;
    D_800E575A = 0;
    D_800E41B4 = 0;
    D_800E4910 = 0;
    D_800E579B = 0;
    D_800E39E2 = 0;
    D_800E5610 = 0;
    D_800E61F0 = 0;
    D_800E60C8 = 0;
    D_800E490C = 0;
    D_800E3A10 = 0;
    D_800E5618 = 0;
    D_800E4120 = 0;
    D_800E3A50.h6CA = 0;
    D_800E3A50.trailPoint[1] = 0;
    D_800E3A50.trailPoint[0] = 0;
    D_800E3A50.trailEnd[1] = 0;
    D_800E3A50.trailEnd[0] = 0;
    D_800E3A50.followDy = 0;
    D_800E3A50.padAngle = 0;
    D_800E3A50.scrollY.w = 0;
    D_800E3A50.scrollX.w = 0;
    D_800E3A50.leader = 0;
    D_800E3A50.shakeLeft = 0;
    D_800E3A50.shakeToY = 0;
    D_800E3A50.shakeToX = 0;
    D_800E3A50.shakeY = 0;
    D_800E3A50.shakeX = 0;
    D_800E3A50.shakeStepY = 0;
    D_800E3A50.shakeStepX = 0;
    D_800E3A50.w690 = 0;
    D_800E3A50.w6A4 = 0;
    D_8007257C = 0;
    D_800E491A = 0;
    D_800E5794 = 0;
    D_8007E7B9 = 0;
    D_800E5608 = 0;
    D_800E4183 = 0;
    D_800E579A = 0;
    D_800E3A50.fighter = -1;
    D_800E39F0[0] = D_800E39F0[1] = 0;
    D_800E39F0[2] = 0x140;
    D_800E39F0[3] = 0xD8;
    D_8006401C = 0xFF;
    D_800E39B8 = -1;
    D_800E3A50.frameTime = 2;
    D_800E3A50.stepVolume = 0x7F;
    D_800E5462 = D_800E39E1 = D_800E5630 = D_800E3A40 = D_800E4182 = D_800E5048 = D_800E3A12 = D_800E579A;
    func_800B0FD4(&D_800E3A50.rot);
    v = &D_800E3A50.scale.vx;
    v[2] = v[1] = D_800E3A50.scale.vx = 0x1000;
    D_800E3A50.buttons = 0xFFFF;
    D_800E3A50.followed = 0xFF;
    D_800E3A50.water[0] = D_800E3A50.water[1] = D_800E3A50.water[2] = 0xA;
    D_800E5458 = 0;
    D_800E3A50.carrySpeed = 5;
    func_800B0FD4(&D_800E3A50.ear);
    D_800E3A50.near = D_800E3A50.far = 0x7FFF;
    D_800E3A50.waterColor.r = i;
    D_800E3A50.waterColor.g = i;
    D_800E3A50.waterColor.b = 0xB4;
    func_800C7960();
    for (i = 0; i < 16; i++) {
        D_800E3A50.light[i].r = D_800E3A50.light[i].g = D_800E3A50.light[i].b = 0x80;
    }
    func_800AB4E8();
    func_80011574(&D_800E4128[0]);
    D_800E4128[0].r0 = 0x80;
    D_800E4128[0].g0 = 0x80;
    D_800E4128[0].b0 = 0x80;
    D_800E4128[0].tpage = GetTPage(0, 0, 0x380, 0xC8);
    D_800E4128[0].clut = GetClut(0x20, 0xFB);
    D_800E4128[1] = D_800E4128[0];
    func_80011694(&D_800E3A20[0]);
    D_800E3A20[0].r0 = 0x80;
    D_800E3A20[0].g0 = 0x80;
    D_800E3A20[0].b0 = 0x80;
    D_800E3A20[0].y0 = 0;
    D_800E3A20[0].x0 = 0;
    D_800E3A20[0].w = 0x140;
    D_800E3A20[0].h = 0xE0;
    func_80011474(&D_800E3A20[0], 1);
    D_800E3A20[1] = D_800E3A20[0];
    for (i = 0; i < 2; i++) {
        SetDrawMode(&D_800E4928[i], 0, 0, GetTPage(0, 2, 0, 0), 0);
    }
    func_800B5B98(0x3A, func_800B5B34(2));
    func_800B5B98(0x34, 0);
    D_8007E788 = 0;
    func_800B5B98(0x50, 0);
}

/* Show the message of a disc change: k = 0 or 1 is the disc wanted, 2 the message after a wrong disc. */
void func_800A6E0C(s32 k) {
    POLY_FT4 *q;

    if (k == 2) {
        D_800E4128[0].x0 = 0x6D;
        D_800E4128[0].y0 = 0x68;
        D_800E4128[0].x1 = 0xED;
        D_800E4128[0].y1 = 0x68;
        D_800E4128[0].x2 = 0x6D;
        D_800E4128[0].y2 = 0x78;
        D_800E4128[0].x3 = 0xED;
        D_800E4128[0].y3 = 0x78;
        D_800E4128[0].u0 = 0;
        D_800E4128[0].v0 = 0xD8;
        D_800E4128[0].u1 = 0x80;
        D_800E4128[0].v1 = 0xD8;
        D_800E4128[0].u2 = 0;
        D_800E4128[0].v2 = 0xE8;
        D_800E4128[0].u3 = 0x80;
        D_800E4128[0].v3 = 0xE8;
    } else {
        D_800E4128[0].x0 = 0x48;
        D_800E4128[0].y0 = 0x68;
        D_800E4128[0].x1 = 0x147;
        D_800E4128[0].y1 = 0x68;
        D_800E4128[0].x2 = 0x48;
        D_800E4128[0].y2 = 0x78;
        D_800E4128[0].x3 = 0x147;
        D_800E4128[0].y3 = 0x78;
        D_800E4128[0].u0 = 0;
        D_800E4128[0].v0 = 0xC8;
        D_800E4128[0].u1 = 0xFF;
        D_800E4128[0].v1 = 0xC8;
        D_800E4128[0].u2 = 0;
        D_800E4128[0].v2 = 0xD8;
        D_800E4128[0].u3 = 0xFF;
        D_800E4128[0].v3 = 0xD8;
        if (k == 0) {
            func_800D6C18(0x3A3, 0xD8, 3, 0x10, 0x3A8, 0xC8);
        } else {
            func_800D6C18(0x3A7, 0xD8, 3, 0x10, 0x3A8, 0xC8);
        }
    }
    q = &D_800E4128[1];
    *q = q[-1]; /* FAKE: `D_800E4128[1] = D_800E4128[0]` */
}

/* Free everything that belongs to the area. */
void func_800A6F74(void) {
    s32 i;
    u32 m;

    func_8003D504(D_800E2508.triangles);
    func_8003D504(D_800E2508.vertices);
    func_800B0728();
    for (i = 0; i < D_800E5590; i++) {
        actorFileToOffsets(D_800E5050[i].model);
        func_8003D504(D_800E5050[i].model);
    }
    func_800ACA6C();
    func_80041C0C(D_800E560C);
    func_8003A118();
    func_8003B2E8();
    func_800D6900();
    func_8003CCB0();
    D_8007E7AC = (D_800E40F4 ^ 0xFF00) | (m = (u32)D_800E490C | 0xFF00FF);
    if (D_800E575A == 1) {
        func_8004A26C(0, 0xFFFFFE);
    } else {
        func_8004A26C(0, D_8007E7AC);
    }
    D_8007E7AC ^= 0xFFFFFF;
    if (D_8007E6E8 == 8) {
        func_8004A26C(0, 0xFFFFFF);
    }
    if (D_800E2280 != 0) {
        func_8003D504(D_800E3A4C);
    }
    func_8003D504(D_800E2508.w98);
    func_8003D504(D_800E14BC);
    func_8003D504(D_800E3A48);
    func_8003D504(D_800E41B8);
    func_8003D504(D_800E560C);
    func_8003D504(D_800E2508.grounds);
    func_800CF450();
}

/* Forget all buttons. */
void func_800A7164(void) {
    D_800E417E = 0;
    D_800E4180 = 0;
    D_800E5620 = 0;
    D_800E5622 = 0;
    D_800E5758 = 0;
    D_800E575C = 0;
    D_800E39BC = 0;
    D_800E61F2 = 0x18;
}

/* Get ready for a new area. */
void func_800A71AC(void) {
    D_800E39E8 = 0;
    D_800E5464 = 0;
    D_800E3A44 = 0;
    func_800A7164();
    func_800A5C00();
    func_800D8378();
}

/* Read the controllers. The confirm and cancel buttons also count as the ones used in the menus. */
void func_800A71F0(void) {
    if (D_800E61F2 != 0) {
        D_800E417E = 0;
        D_800E4180 = 0;
        D_800E5620 = 0;
        D_800E5622 = 0;
        D_800E5758 = 0;
        D_800E575C = 0;
        D_800E39BC = 0;
        CONTROLLERS.first.stickX = 0x80;
        CONTROLLERS.first.stickY = 0x80;
        D_800E61F2--;
        return;
    }
    D_800E417E = CONTROLLERS.first.held & D_800E3C70;
    D_800E4180 = CONTROLLERS.second.held & D_800E3C70;
    D_800E5620 = CONTROLLERS.first.pressed & D_800E3C70;
    D_800E5622 = CONTROLLERS.second.pressed & D_800E3C70;
    D_800E5758 = CONTROLLERS.first.repeat & D_800E3C70;
    D_800E575C = CONTROLLERS.second.repeat & D_800E3C70;
    if (D_800E417E & 0x200) {
        D_800E417E |= 0x20;
    }
    if (D_800E5620 & 0x200) {
        D_800E5620 |= 0x20;
    }
    if (D_800E5758 & 0x200) {
        D_800E5758 |= 0x20;
    }
    if (D_800E417E & 0x400) {
        D_800E417E |= 0x40;
    }
    if (D_800E5620 & 0x400) {
        D_800E5620 |= 0x40;
    }
    if (D_800E5758 & 0x400) {
        D_800E5758 |= 0x40;
    }
    D_800E39BC |= D_800E417E;
}

/* Unit matrix without movement. */
void func_800A735C(MATRIX *m) {
    SVECTOR v;

    func_800B0FD4(&v);
    RotMatrix_gte(&v, m);
    m->t[2] = 0;
    m->t[1] = 0;
    m->t[0] = 0;
}

void func_800A739C(MATRIX *to, MATRIX *from) {
    func_800A73FC(to, from);
    func_800A73D8(to, from);
}

void func_800A73D8(MATRIX *to, MATRIX *from) {
    to->t[0] = from->t[0];
    to->t[1] = from->t[1];
    to->t[2] = from->t[2];
}

void func_800A73FC(MATRIX *to, MATRIX *from) {
    u16 *d = (u16 *)to->m;
    u16 *s = (u16 *)from->m;

    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
    d[7] = s[7];
    d[8] = s[8];
}

void func_800A7468(void) {
    D_800E41DC = VSync(1);
}

/* Switch to the other screen buffer. */
void func_800A748C(void) {
    D_800E3A44 = 1 - D_800E3A44;
    D_80086FB4 = &D_8007EE88[D_800E3A44];
}

void func_800A74CC(s16 *to, s32 *from) {
    to[0] = from[0] >> 16;
    to[1] = from[1] >> 16;
    to[2] = from[2] >> 16;
}

/* Start a frame: controllers, screen buffer and empty drawing lists. */
void func_800A74F0(void) {
    SetSpadStack(0x1F8003FC);
    func_800267A4(D_8006B230);
    if (D_800E3A12 == 0) {
        func_800A71F0();
    }
    func_800A748C();
    ClearOTagR(D_80086FB4->ot, 0x1000);
    ClearOTagR(D_80086FB4->ot2, 8);
    D_8007EE0C = D_80086FB4->ot;
    D_8007EDFC = D_80086FB4->ot;
    func_800307F8(&D_80086FB4->ot[2]);
    D_8007EDFC = D_80086FB4->ot2;
    func_800307F8(&D_80086FB4->ot2[2]);
    func_800307F8(D_80086FB4->ot2);
    func_8003CC2C(D_800E3A44);
    func_80032FAC(&D_800E253C);
    ResetSpadStack();
    __asm__("nop"); /* one more instruction in the original here */
}

/* One step of screen fade i. */
void func_800A75EC(s32 i) {
    if (D_800E3A50.fades[i].on == 0) {
        return;
    }
    if (D_800E3A50.fades[i].left <= 0) {
        Fade *p = &D_800E3A50.fades[i];

        D_800E3A50.fades[i].left = 0;
        if (p == 0) {
            return;
        }
        if (D_800E3A50.fades[i].color[0].h.hi == 0 && D_800E3A50.fades[i].color[1].h.hi == 0 && D_800E3A50.fades[i].color[2].h.hi == 0) {
            D_800E3A50.fades[i].on = 0;
        }
        return;
    }
    D_800E3A50.fades[i].color[0].w += D_800E3A50.fades[i].step[0];
    if ((D_800E3A50.fades[i].color[0].w >> 16) >= 0x100) {
        D_800E3A50.fades[i].color[0].w = 0xFF0000;
    }
    if (D_800E3A50.fades[i].color[0].w < 0) {
        D_800E3A50.fades[i].color[0].w = 0;
    }
    D_800E3A50.fades[i].color[1].w += D_800E3A50.fades[i].step[1];
    if ((D_800E3A50.fades[i].color[1].w >> 16) >= 0x100) {
        D_800E3A50.fades[i].color[1].w = 0xFF0000;
    }
    if (D_800E3A50.fades[i].color[1].w < 0) {
        D_800E3A50.fades[i].color[1].w = 0;
    }
    D_800E3A50.fades[i].color[2].w += D_800E3A50.fades[i].step[2];
    if ((D_800E3A50.fades[i].color[2].w >> 16) >= 0x100) {
        D_800E3A50.fades[i].color[2].w = 0xFF0000;
    }
    if (D_800E3A50.fades[i].color[2].w < 0) {
        D_800E3A50.fades[i].color[2].w = 0;
    }
    D_800E3A50.fades[i].left--;
}

/* May the menu be opened now? 0 if yes, -1 if not. */
s32 func_800A773C(void) {
    if (D_800E3A0A != 0) {
        return -1;
    }
    if (D_800E41D4 != 0) {
        return -1;
    }
    if (D_800E61F2 != 0) {
        return -1;
    }
    if (D_800E3A08 != 0) {
        return -1;
    }
    if (func_800CF354() != 0) {
        return -1;
    }
    if (func_800AFB84() == 0) {
        return 0;
    }
    return -1;
}

/* One field frame: scroll and menu checks, game logic (once per elapsed step), scene building, then wait for the vertical blank and show the frame. */
s32 func_800A77C4(void) {
    s32 x, y, z, i, j;
    u8 *p;
    u32 t, hh, mm, ss, fl;

    func_8004582C(10);
    D_8007E69C = func_800B5B34(0x36);
    x = D_800E257C[D_800E3C6C].x.h.hi;
    D_800E41C0[0] = x;
    y = D_800E257C[D_800E3C6C].y.h.hi;
    D_800E41C0[1] = y;
    z = D_800E257C[D_800E3C6C].z.h.hi;
    D_800E41C0[2] = z;
    func_800A74F0();
    if ((D_800E5622 & 2) && D_8006B3F9 == 0) {
        D_800E5048 ^= 1;
    }
    if (D_800E5048 != 0) {
        if (CONTROLLERS.second.repeat & PAD_DOWN) {
            D_800E14C8 -= 4;
        }
        if (CONTROLLERS.second.repeat & PAD_UP) {
            D_800E14C8 += 4;
        }
        if (CONTROLLERS.second.repeat & PAD_LEFT) {
            D_800E14C4 += 4;
        }
        if (CONTROLLERS.second.repeat & PAD_RIGHT) {
            D_800E14C4 -= 4;
        }
        D_800E39E4[0] = D_800E14C4;
        D_800E39E4[1] = D_800E14C8;
        if (D_800E39E4[0] > D_800E3A50.maxX) {
            D_800E39E4[0] = D_800E3A50.maxX;
        }
        if (D_800E39E4[0] < D_800E3A50.minX) {
            D_800E39E4[0] = D_800E3A50.minX;
        }
        if (D_800E39E4[1] > D_800E3A50.maxY) {
            D_800E39E4[1] = D_800E3A50.maxY;
        }
        if (D_800E39E4[1] < D_800E3A50.minY) {
            D_800E39E4[1] = D_800E3A50.minY;
        }
    }
    if (D_8007E69C == 0 && D_800E3A0A == 0 && !((D_800E411C >> 13) & 1) && D_800E3A08 != 0 && func_800AFB84() == 0 && func_800BDC54() == 0 && func_800CF354() == 0) {
        func_8002B6C0();
        func_800A4DB0();
        func_800CFFE0(&D_80086FB4->ot2[4], D_800E3A44);
        D_8007EE88[D_800E3A44 & 1].draw.ofs[0] = (D_800E3A44 & 1) * 0x140;
        D_8007EE88[D_800E3A44 & 1].draw.ofs[1] = 0;
        PutDrawEnv(&D_80086FB4->draw);
        PutDispEnv(&D_80086FB4->disp);
        DrawOTag(&D_80086FB4->ot2[7]);
        return 1;
    }
    if (D_800E579B != 0) {
        if (func_800B5B34(0x2A) == 0x401 || func_800B5B34(0x2A) == 0x43D) {
            if (func_800B5B34(0x46) == 1 && func_800B5B34(0x3C) == 1) {
                if (func_800B5B34(0x2A) == 0x401) {
                    D_800E25A9 = 0;
                } else {
                    D_800E25A9 = 1;
                }
                D_800E61F0 = 1;
            }
            D_800E579B = 0;
        }
        if (func_800B5B34(0x2A) == 0x43F) {
            if (func_800B5B34(0x46) == 1 && func_800B5B34(0x3C) == 1) {
                D_800E21EC = func_800B5B34(0x4A);
                func_800A8A30(0xBD);
                D_800E5460 = 1;
            }
            D_800E579B = 0;
        }
    }
    if (D_8006B3F4 != 0) {
        func_80317888("INIT    ");
    }
    if (D_8007E69C == 0) {
        func_800B5440();
    }
    D_800E228C = 0;
    if (D_8006B457 != 0) {
        if (D_8007E69C == 0 && D_8007E6E8 != 8 && D_8007E6E8 != 9 && func_800BD8D0() == 0 && D_800E5458 == 0 && D_800724FC == -1) {
            if (D_800E417E & 2) {
                func_800A49E4(0xEC, 0xB4, &D_80086FB4->ot2[7], D_800E3A44, 0);
                D_8007EE10 = VSync(-1) - 8;
                func_8004A3A8(2);
            } else if (D_800E417E & 1) {
                func_800A49E4(0x10, 0xB4, &D_80086FB4->ot2[7], D_800E3A44, 1);
                D_8007EE10 = VSync(-1) - 1;
                func_8004A3A8(-1);
            } else {
                func_8004A3A8(0);
            }
        } else {
            func_8004A3A8(0);
        }
    }
    if (!((D_800E411C >> 1) & 1) && D_800724FC == -1 && func_800BD8D0() == 0) {
        func_800A4874(&D_80086FB4->ot2[7], D_800E3A44);
    }
    func_8003E444();
    if (D_8006B3F4 != 0) {
        func_80317888("YMIDLE  ");
    }
    SetSpadStack(0x1F8003FC);
    if (PadInfoAct(0, -1, 1) == 0) {
        func_800B5B98(0x38, 0);
    } else {
        func_800B5B98(0x38, 1);
    }
    for (i = 0; i < D_800E2508.nobjects; i++) {
        D_800E2508.objects[i].w270.w &= ~0x10000;
    }
    for (i = 0; i < D_1F800010; i++) {
        func_800C850C();
        func_800B3864();
        func_800B49A0(D_800E3A50.leader);
        func_800D664C();
        func_800A75EC(0);
        func_800A75EC(1);
        func_800B5B98(0x12, D_800E2508.objects[D_800E3A50.leader].x.h.hi);
        func_800B5B98(0x16, D_800E2508.objects[D_800E3A50.leader].y.h.hi);
        func_800B5B98(0x14, D_800E2508.objects[D_800E3A50.leader].z.h.hi);
        func_800B5B98(0xA, D_800E2508.objects[D_800E3A50.leader].angle & 0xFFF);
        func_800B5B98(0xC, D_8007E6C0[0]);
        func_800B5B98(0xE, D_8007E6C0[1]);
        func_800B5B98(0x10, D_8007E6C0[2]);
        func_800AC01C(0);
        if (!((D_800E3A50.bits.w >> 1) & 1)) {
            D_8007251C++;
            if (D_8007251C > D_8007E7B4 + 0x100) {
                D_8007251C = 0;
                D_8007E7B4 = rand() & 0x1FF;
                for (j = 0; j < 3; j++) {
                    if (D_8007E6C0[j] != 0xFF) {
                        if ((D_8006EBC8.chars[D_8007E6C0[j]].wA8 | D_8006EBC8.chars[D_8007E6C0[j]].wB0) & 0x20) {
                            func_800B5B98(0x40, 1);
                        }
                    }
                }
            }
            D_8007E6E4++;
            if (D_8007E6E4 > 0xF0) {
                D_8007E6E4 = 0;
                for (j = 0; j < 3; j++) {
                    if (D_8007E6C0[j] != 0xFF) {
                        if ((D_8006EBC8.chars[D_8007E6C0[j]].wA8 | D_8006EBC8.chars[D_8007E6C0[j]].wB0) & 1) {
                            D_8006EBC8.chars[D_8007E6C0[j]].hB8 -= 4;
                            if (D_8006EBC8.chars[D_8007E6C0[j]].hB8 <= 0) {
                                D_8006EBC8.chars[D_8007E6C0[j]].hB8 = 1;
                            }
                        }
                    }
                }
            }
            if (D_8007E6CC > 0x80) {
                D_8007E6CC -= 0x80;
                D_800E2284 = 8;
                for (j = 0; j < 3; j++) {
                    if (D_8007E6C0[j] != 0xFF) {
                        if ((D_8006EBC8.chars[D_8007E6C0[j]].wA8 | D_8006EBC8.chars[D_8007E6C0[j]].wB0) & 8) {
                            D_8006EBC8.chars[D_8007E6C0[j]].hB8 -= 4;
                        } else {
                            D_8006EBC8.chars[D_8007E6C0[j]].hB8 -= 2;
                        }
                        if (D_8006EBC8.chars[D_8007E6C0[j]].hB8 <= 0) {
                            D_8006EBC8.chars[D_8007E6C0[j]].hB8 = 1;
                        }
                    }
                }
            }
        }
    }
    i = 3;
    p = D_800E24C8 + i;
    for (; i >= 0; i--) {
        *p-- = 0;
    }
    for (j = 0; j < 3; j++) {
        if (D_8007E6C0[j] != 0xFF) {
            fl = D_8006EBC8.chars[D_8007E6C0[j]].wA8 | D_8006EBC8.chars[D_8007E6C0[j]].wB0;
            if (fl & 1) {
                D_800E24C8[3] = 1;
            }
            if (fl & 0x10) {
                D_800E24C8[2] = 1;
            }
            if (fl & 8) {
                D_800E24C8[1] = 1;
            }
            if (fl & 0x20) {
                D_800E24C8[0] = 1;
            }
        }
    }
    for (i = 0; i < 8; i++) {
        if (D_800E3A50.watched[i] != -1) {
            func_800B5B98(i * 6 + 0x300, D_800E2508.objects[D_800E3A50.watched[i]].x.h.hi);
            func_800B5B98(i * 6 + 0x302, D_800E2508.objects[D_800E3A50.watched[i]].z.h.hi);
            func_800B5B98(i * 6 + 0x304, D_800E2508.objects[D_800E3A50.watched[i]].angle);
        }
    }
    func_800B5B98(0x330, D_800E39E4[0]);
    func_800B5B98(0x332, D_800E39E4[1]);
    D_8007E788 = func_800B5B34(0x50);
    func_800B5B98(0x52, D_800724E4);
    t = D_8006B488;
    hh = t / 216000;
    t -= hh * 216000;
    mm = t / 3600;
    t -= mm * 3600;
    ss = t / 60;
    func_800B5B98(0x2C, hh);
    func_800B5B98(0x2E, mm);
    func_800B5B98(0x30, ss);
    if (D_8006B3F4 != 0) {
        func_80317888("EVENT   ");
    }
    if (D_800E673C != 0 && D_800E41B4 != 0) {
        ResetSpadStack();
    } else {
        func_800B4360();
        if (D_8006B3F4 != 0) {
            func_80317888("OBJANIM ");
        }
        if (D_800E418D == 0) {
            func_800ACACC(D_80086FB4->ot);
            func_800ADE24(D_80086FB4->ot);
            if (D_8006B3F4 != 0) {
                func_80317888("MAP     ");
            }
        }
        func_800B35F8(&D_80086FB4->ot[2]);
        func_800B0968(&D_80086FB4->ot[4]);
        if (D_8006B3F4 != 0) {
            func_80317888("OBJECT  ");
        }
        func_800AA1C4();
        func_800AD03C();
        ResetSpadStack();
        func_800D5BF4();
        func_800D1208(&D_80086FB4->ot2[4], D_800E3A44);
        if (D_8006B3F4 != 0) {
            func_80317888("MESSAGE ");
        }
        func_800ABEF0();
        if (D_800E2284 > 0) {
            D_800E2284 -= D_1F800010;
            if (D_800E3C0E == 0) {
                D_800E41E0[1].rot.vz = ((func_80025044(D_800E2284 << 5) << 5) >> 12) + 0x1000;
                D_800E41E0[1].rot.vy = D_800E41E0[1].rot.vz = D_800E41E0[1].rot.vx = 0x1000;
                D_800E41E0[1].scale.vz = 0x1000;
                D_800E41E0[1].scale.vy = D_800E41E0[1].scale.vx = ((func_80025044(D_800E2284 << 7) << 4) >> 12) + 0x1010;
                D_800E41E0[1].x = (u32)func_80025044(D_800E2284 << 6) >> 10;
                D_800E41E0[1].y = (u32)func_80025114(D_800E2284 * 57) >> 10;
                D_800E41E0[1].stp = 1;
                func_800D9D08(D_80086FB4->ot, 1);
            }
        }
        if (((D_800E3A50.bits.w >> 10) & 1) && D_800E41D4 == 0) {
            SVECTOR *d = &D_800E4940[1].rot;
            SVECTOR *s = &D_800E3A50.rot;
            VECTOR *d2 = &D_800E4940[1].scale;
            Vec3 *s2 = &D_800E3A50.scale;

            D_800E4940[1].stp = 1;
            d->vx = s->vx;
            d->vy = s->vy;
            d->vz = s->vz;
            d2->vx = s2->vx;
            d2->vy = s2->vy;
            d2->vz = s2->vz;
            func_800D9890(&D_80086FB4->ot[D_800E3A50.w690], 1);
        }
        func_800AB694();
        if (D_8006B3F4 != 0) {
            SetSpadStack(0x1F8003FC);
            func_803198FC(D_80086FB4->ot, D_80086FB4->ot2, D_800E3A44);
            ResetSpadStack();
        }
    }
    D_800E5450 = VSync(1);
    D_8007EDF8 = D_800E5450;
    DrawSync(0);
    D_8007EDFA = D_800E41DC;
    func_8001B8B0(0);
    while (VSync(-1) < D_800E2288 + D_800E3A50.frameTime + ~-D_800E228C) { /* FAKE: `~-n` is `n - 1`, written so that the sum keeps its order */
    }
    if (D_800E3A12 != 0) {
        D_800E579A = 1;
        VSync(0);
    } else {
        VSync(0);
        D_8007EE88[D_800E3A44].draw.ofs[0] = D_800E39E4[0] + (D_800E3A44 & 1) * 0x140;
        D_8007EE88[D_800E3A44].draw.ofs[1] = D_800E39E4[1];
        func_800D69B0(3);
        PutDrawEnv(&D_80086FB4->draw);
        PutDispEnv(&D_80086FB4->disp);
    }
    D_800E2288 = VSync(-1);
    D_800E5450 = VSync(1);
    SetSpadStack(0x1F8003FC);
    SetDispMask(1);
    if (!((D_800E411C >> 5) & 1)) {
        ClearImage(&D_80086FB4->draw.clip, 0, 0, 0);
    }
    ResetSpadStack();
    func_800D69B0(0);
    SetSpadStack(0x1F8003FC);
    if (D_800E673C == 0 || D_800E41B4 == 0) {
        DrawOTag(&D_80086FB4->ot[0xFFF]);
        DrawOTag(&D_80086FB4->ot2[7]);
    }
    D_8007EE04 = D_800E3C72;
    if (D_800E41D6 != 0) {
        D_800E41D6--;
    }
    ResetSpadStack();
    return 0;
}
__asm__(".section .rodata\n\t.word 0\n\t.text"); /* zero word between the strings and the next jump table */

s32 func_800A89EC(void) {
    if (func_80044DD4() != 0) {
        return -1;
    }
    if (func_8002A040(0x74636E65) == 0) {
        return 0;
    }
    return -1;
}

/* Start loading menu program a and the two files all menus share. */
void func_800A8A30(s32 a) {
    func_80032DD0();
    func_8004582C(9);
    D_800E1504 = func_8003D070(func_80044924(a), D_800E21E4);
    D_800E48E8[0].file = a;
    D_800E48E8[0].dst = D_800E1504;
    D_800E48E8[1].file = 4;
    D_800E1508 = func_8003D8F4(func_80044924(4), 1, 2);
    D_800E48E8[1].dst = D_800E1508;
    D_800E48E8[2].file = 5;
    D_800E150C = func_8003D8F4(func_80044924(5), 1, 2);
    D_800E48E8[2].dst = D_800E150C;
    D_800E48E8[3].file = 0;
    D_800E48E8[3].dst = 0;
    func_80046698((FileLoad *)&D_800E48E8[0].file, 0);
}

void func_800A8B00(void) {
    Resource *p = 0;

    while ((p = func_8004208C(p, 10, 0)) != 0) {
        func_8003BEC4(func_80041F6C(p), 1);
        func_8003B8C8(p);
    }
    func_80032D78(0);
    func_80029F58(0);
    D_8007EDEC[0] = 0;
    D_8007EDEC[1] = 0;
    D_8007EDEC[2] = 0;
    D_8007EDF0[0] = 0;
    D_8007EDF0[1] = 0;
    D_8007EDF0[2] = 0;
    func_8002C9C0(D_8002C1C8);
}

void func_800A8BA4(void) {
    s32 f = (D_800E411C >> 14) & 1;

    if (f == 1 && D_8007E69E == 0 && func_800BDC54() == 0 && D_8007E6E8 != 9 && D_8007E6E8 != 8 && D_8007E69C == 0) {
        D_8006B43E = f;
    } else {
        D_8006B43E = 0;
    }
}

/* Load the models of party members again whose looks changed. */
void func_800A8C3C(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        s32 c = D_8007E6C0[i];

        if (c == 0xFF) {
            return;
        }
        if (D_800E24D8[i] != D_8006EBC8.chars[c].portrait) {
            func_800BF798(i, i);
            func_80044EE0(0);
            func_800C0658(i);
            *(CharModel *)D_800E5598[i].model = *(CharModel *)D_8007E6D8[i];
            func_8003D504(D_8007E6D8[i]);
            func_800A54D4(D_8007E778[i], D_800E5598[i].x, D_800E5598[i].y, D_800E5598[i].clutX, D_800E5598[i].clutY);
            func_8003D504(D_8007E778[i]);
            func_800C08AC(i);
            func_800C008C(&D_800E2508.objects[D_800724F0[i]], i);
        }
    }
}

/* Load small program n to 0x801EE000. */
void func_800A8DF4(s32 n) {
    void *p;

    func_8001B0F8(3);
    func_8004582C(5);
    n += 0x719;
    p = func_8003D070(func_80044924(n), (void *)0x801EE000);
    D_800E3A14 = p;
    func_80045F14(n, p, 0);
    func_80044EE0(0);
    func_8003FA64();
}

/* Free that small program. */
void func_800A8E68(void) {
    func_800D6900();
    func_8003D504(D_800E3A14);
    func_8003FA64();
}

void func_800A8EA0(void) {
    func_800A8DF4(3);
    func_801EE0B0();
    func_800A8E68();
}

/* Open the main menu, or the menu, shop or other screen that the script asked for. */
s32 func_800A8ED0(void) {
    s32 mode, i;
    void *a, *b;
    s32 old;
    void *src, *dst;
    s32 k;
    RECT unused; /* FAKE: only its place on the stack */

    if (D_800E41D4 > 0) {
        D_800E41D4 -= D_1F800010;
    } else {
        D_800E41D4 = 0;
        func_8001B11C(3);
    }
    if (D_800724FC == -1) {
        mode = 0;
        if (func_800BDC54() == 0 && func_800A773C() == 0 && (D_800E5620 & 0x10) && !((D_800E411C >> 12) & 1) && func_8003D9E0() > 0x50FFF) {
            func_800A8A30(3);
            D_800E41D8 = 1;
        }
        if (D_800E3A00 != 0 || D_800E61F0 != 0) {
            if (D_800E3A00 != 0) {
                k = 1;
            } else {
                k = (D_800E25A9 != 0) * 4;
            }
            func_8004A3A8(0);
            func_800A8DF4(k);
            if (D_800E3A00 != 0) {
                D_800E3A00 = 0;
                func_801F07BC();
            } else {
                D_800E61F0 = 0;
                if (D_800E25A9 == 0) {
                    func_801F0CD8();
                } else {
                    func_801F0A84();
                }
                D_800E25A9 = 0;
            }
            func_800A8E68();
            func_800C7960();
            if (D_800E3A00 == 0) {
                func_800D81DC(3);
            }
            func_8001B11C(3);
            return -1;
        }
        if (D_800E41D8 == 1 || D_800E41D2 == 1 || D_800E41A4 == 1 || D_800E41D3 == 1 || D_800E41D9 == 1 || D_800E5049 == 1 || D_800E39E0 == 1 || D_800E3A1A == 1 || D_800E5460 == 1) {
            if (D_800E41A4 == 1) {
                func_800A8B00();
            }
            func_8001B0F8(3);
            func_800D6900();
            ResetGraph(1);
            func_8003CCB0();
            func_8004A3A8(0);
            func_800A4E0C();
            while (func_800A4F44() == -1) {
            }
            while (D_800E3A44 == 0) {
                func_800A4F44();
            }
            DrawSyncCallback(0);
            func_800D6900();
            SetDispMask(0);
            func_80044EE0(0);
            func_800A4DE4();
            func_800D78BC();
            for (i = 0; i < 3; i++) {
                D_8006EBC8.b2DE4[i] = D_8007E6C0[i];
            }
            a = func_8003D8F4(0x38000, 0, 2);
            b = func_8003D8F4(0x1000, 0, 2);
            if (D_800E41A4 != 0 || D_800E41D2 != 0) {
                func_800D6900();
                func_800D6C58(0x280, 0, 0x180, 0x100, a);
            } else {
                func_800D6C58(0, 0x100, 0x1C0, 0x100, a);
            }
            func_800D6C58(0x1C0, 0x100, 0x40, 0x100, D_80076698);
            func_800D6C58(0x200, 0xE0, 0x40, 0x20, b);
            func_800D6C18(0, 0xE0, 0x200, 0x20, 0, 0x1E0);
            D_8007252C = 0;
            old = D_8007E7A4;
            func_8004582C(9);
            D_800E1510 = dst = func_8003D8F4(func_80044924(5), 0, 2);
            src = D_800E150C;
            memcpy(dst, src, func_80044924(5));
            func_8003D504(D_800E150C);
            if (D_800E41A4 != 0 || D_800E41D2 != 0) {
                func_800D6BD4(0x200, 0, 0x80, 0x1E0);
                if (D_800E41D2 != 0) {
                    mode = 0x30;
                } else {
                    mode = 3;
                }
            }
            if (D_800E41D3 != 0) {
                mode = 0x10;
            }
            if (D_800E41D8 != 0 || D_800E39E0 != 0) {
                mode = func_800B5B34(0x3C) != 1;
            }
            if (D_800E41D9 != 0) {
                mode = 0x20;
            }
            if (D_800E5049 != 0) {
                mode = 0x21;
            }
            if (D_800E5460 != 0) {
                mode = 0x22;
            }
            if (D_800E3A1A != 0) {
                mode = 4;
            }
            for (i = 0; i < 3; i++) {
                D_800E24D8[i] = D_8006EBC8.chars[D_8007E6C0[i]].portrait;
            }
            func_800D6900();
            func_800D6BD4(0, 0, 0x200, 0x1E0);
            func_800B5B98(0x4C, func_800DBF90(mode, D_800E1508, D_800E1510));
            func_800D6900();
            ResetGraph(1);
            SetDispMask(0);
            DrawSyncCallback(func_800A7468);
            func_800D79C0();
            func_8003D504(D_800E1504);
            func_800A5188();
            func_800D6BD4(0, 0, 0x200, 0x1E0);
            func_800D6BD4(0x200, 0, 0x40, 0xE0);
            func_800D6900();
            func_80026784(0xA0, 0x78);
            func_800267A4(D_800E2508.distance);
            func_80033074(D_800E2508.distance);
            func_800D6C18(0, 0x1E0, 0x200, 0x20, 0, 0xE0);
            func_800D6C94(0x200, 0xE0, 0x40, 0x20, b);
            func_800D6C94(0x1C0, 0x100, 0x40, 0x100, D_80076698);
            if (D_800E41A4 != 0 || D_800E41D2 != 0) {
                func_800D6C94(0x280, 0, 0x180, 0x100, a);
            } else {
                func_800D6C94(0, 0x100, 0x1C0, 0x100, a);
            }
            func_8003D504(a);
            func_8003D504(b);
            if (old != D_8007E7A4) {
                func_800CF088();
            }
            func_8003CB78(0x1C000, 0);
            func_800C7960();
            D_800E3D4C = 1;
            func_800A71F0();
            func_800A7164();
            D_800E61F2 = 4;
            D_800E41D4 = 0x18;
            func_800D6BD4(0, 0, 0x280, 0xE0);
            if (D_8007252C == 2 || D_8007252C == 4) {
                func_8004A0D0();
                if (D_80076684 != 0) {
                    func_8004A058(D_80076684);
                    D_80076684 = 0;
                }
                func_8004A26C(0, 0xFFFFFF);
                func_800D6900();
                func_800D6BD4(0, 0x100, 0x380, 0x100);
                *(StoryFlags *)D_800E57A0 = *(StoryFlags *)D_8006EBC8.h2310;
                D_800E41D8 = 0;
                D_800E3A1A = 0;
                D_800E39E0 = 0;
                return 0;
            }
            switch (mode) {
            case 3:
            case 0x30:
                if (D_800E39E1 != 0) {
                    func_800CCB38();
                    func_8001A06C();
                    D_8006EBC8.recruited[0] = 0;
                    func_800A8EA0();
                    D_8006EBC8.recruited[0] = 1;
                }
                func_8004A0D0();
                if (D_80076684 != 0) {
                    func_8004A058(D_80076684);
                    D_80076684 = 0;
                }
                func_8004A26C(0, 0xFFFFFF);
                func_800D6900();
                func_800D6BD4(0, 0x100, 0x380, 0x100);
                func_800B5B98(0x42, 0);
                D_8006EBC8.h2310[0x21] = 0;
                D_800E41A4 = 0;
                D_800E41D2 = 0;
                func_800AD3C0(0x10);
                break;
            case 0x10:
                D_800E41D3 = 0;
                func_800AD3C0(0x10);
                break;
            case 0:
            case 1:
            case 4:
                func_800A8C3C();
                D_800E41D8 = 0;
                D_800E39E0 = 0;
                D_800E3A1A = 0;
                func_800B5B98(0x44, D_8007E7A4);
                func_800AD3C0(0x10);
                break;
            case 0x20:
                D_800E41D9 = 0;
                func_800AD3C0(0x10);
                break;
            case 0x21:
                D_800E5049 = 0;
                func_800AD3C0(0x10);
                break;
            case 0x22:
                D_800E5460 = 0;
                func_800AD3C0(0x10);
                break;
            }
        }
    }
    return -1;
}

const s32 jtbl_800A344C_pad = 0;

/* Draw one frame of the disc change screen: a darkened copy of the picture and the message. */
void func_800A9930(s32 brightness, s32 noMessage) {
    func_800A748C();
    ClearOTagR(D_800E2218[D_800E3A44], 2);
    D_800E3A20[0].r0 = brightness;
    D_800E3A20[0].g0 = brightness;
    D_800E3A20[0].b0 = brightness;
    (D_800E3A20 + 1)->r0 = brightness; /* FAKE: written like this the address gets a register */
    (D_800E3A20 + 1)->g0 = brightness;
    (D_800E3A20 + 1)->b0 = brightness;
    if (!noMessage) {
        addPrim(D_800E2218[D_800E3A44], &D_800E4128[D_800E3A44]);
    }
    addPrim(D_800E2218[D_800E3A44], &D_800E3A20[D_800E3A44]);
    addPrim(D_800E2218[D_800E3A44], &D_800E4928[D_800E3A44]);
    func_800D6900();
    PutDrawEnv(&D_80086FB4->draw);
    PutDispEnv(&D_80086FB4->disp);
    func_800D6C94(D_800E3A44 * 0x140, 0, 0x140, 0xE0, D_800E5454);
    DrawOTag(&D_800E2218[D_800E3A44][1]);
}

/* Ask for the other disc if the script needs it and wait until the right one is in the drive. */
void func_800A9AFC(void) {
    s32 k = func_800B5B34(0x42);
    s32 old, i;

    if (k + 1 == D_8006B47A) {
        D_800E491A = 0;
        return;
    }
    old = D_800E3A44;
    func_800D6900();
    func_800A5188();
    SetDispMask(1);
    D_800E5454 = func_8003D8F4(0x28000, 0, 2);
    func_800D6C58(D_800E3A44 * 0x140, 0, 0x140, 0xE0, D_800E5454);
    func_800A6E0C(k);
    for (i = 0; i < 0x20; i++) {
        func_800A9930(i * 4, 0);
    }
    while (1) {
        if (func_800A4574(k + 1) == 0) {
            for (i = 0; i < 0x1F; i++) {
                func_800A9930((0x1F - i) * 4, 1);
            }
            func_800D6900();
            func_8003D504(D_800E5454);
            if (old != D_800E3A44) {
                func_800A748C();
            }
            D_1F800010 = -1;
            return;
        }
        func_800A6E0C(2);
        for (i = 0; i < 0x7E; i++) {
            func_800A9930(0x80, 0);
        }
        func_800A6E0C(k);
        for (i = 0; i < 4; i++) {
            func_800A9930(0x80, 0);
        }
    }
}

/* Main loop of an area; ends when the area is left. */
s32 func_800A9CB0(void) {
    D_800E41D6 = 2;
    if (D_8006B3F4 != 0) {
        func_803197C0();
    }
    func_800AA49C();
    func_800B5084();
    func_800AC01C(1);
    func_800AC01C(1);
    D_1F800010 = -1;
    D_800E2288 = VSync(-1);
    D_800E5450 = VSync(1);
    while (1) {
        if (D_8006B3F7 != 0 && (D_800712DC & 0x20000000) == 0 && D_8006B456 == 0) {
            D_8006B457 = 0;
        } else {
            D_8006B457 = 1;
        }
        func_800A8BA4();
        if (func_800A77C4() == 1) {
            continue;
        }
        *(StoryFlagsPart *)D_8006EBC8.h2310 = *(StoryFlagsPart *)D_800E57A0;
        if (func_800A8ED0() == 0) {
            func_800A9AFC();
            break;
        }
        func_800A9AFC();
        if (D_800E3A44 != 1) {
            continue;
        }
        if (D_800724FC != -1) {
            continue;
        }
        if (func_800AA620() == 0) {
            func_800B5B98(2, D_800E3A19);
            break;
        }
        if (D_800E5458 == 1 && func_80044EE0(1) == 0) {
            func_8004A3A8(0);
            func_8001B0F8(5);
            func_80044EE0(0);
            func_800D6F08();
            D_1F800010 = -1;
            D_800E5458 = 0;
            func_800C7960();
            if (D_800E5794 != 0) {
                break;
            }
            func_8001B11C(5);
        }
        if (D_800E575A != 1) {
            continue;
        }
        func_8001B0F8(5);
        if (func_80044DD4() != 0) {
            continue;
        }
        if (D_800E5618 == 1) {
            if (D_80076684 != 0) {
                func_8004A058(D_80076684);
            }
            D_80072680 = *D_8007240C;
            func_8004AC00((void *)D_80072398, 1);
            D_8007E784 = -1;
            D_8007E6B8 = 2;
            D_80076680 = 2;
            D_8007E774 = 2;
            D_80076684 = (s32)func_8004A030(&D_80072680);
            func_8004A848(0, 0x7F);
            func_8003D504(D_8007240C);
            func_8003D504((void *)D_80072398);
            D_800E5618 = 0;
            D_8006401C = 0xFF;
            if (D_8006B456 == 0) {
                func_800191D4();
            }
            continue;
        }
        if (func_800A89EC() != 0) {
            continue;
        }
        func_800D7C10();
        break;
    }
    *(StoryFlagsPart *)D_8006EBC8.h2310 = *(StoryFlagsPart *)D_800E57A0;
    func_800D6900();
    func_800A6F74();
    func_800AE748();
}

/* One frame of the change from the last picture to the new area: it fades, slides away to the right (5) or down (6), and its part of the VRAM is put back at the end. */
void func_800AA1C4(void) {
    s32 unused[2]; /* FAKE: unused stack slot */

    switch (D_800724FC) {
    case 0:
    case 2:
    case 0x82:
        D_800724FC = -1;
        break;
    case 6:
        D_800E4940[0].y += D_1F800010 * 12;
        if (D_800E4940[0].y > 0xF0) {
            D_800724FC = 0x81;
        }
        func_800D9890(D_80086FB4->ot2, 0);
        break;
    case 5:
        D_800E4940[0].x += D_1F800010 * 12;
        if (D_800E4940[0].x > 0x140) {
            D_800724FC = 0x81;
        }
        func_800D9890(D_80086FB4->ot2, 0);
        break;
    case 0x81:
        D_800724FC = 0x80;
        func_800D8E58(0, 0);
        func_800D9890(D_80086FB4->ot2, 0);
        break;
    case 1:
    case 3:
    case 4:
        D_800E4940[0].color.w -= D_800E4940[0].step * D_1F800010;
        if (D_800E4940[0].color.w < 0) {
            D_800E4940[0].color.w = 0;
            D_800724FC = 0x81;
        }
        ((void (*)(s16, s32))func_800D8E58)(/* FAKE: declared like this here */ D_800E4940[0].color.h.hi, 0);
        func_800D9890(D_80086FB4->ot2, 0);
        break;
    case 0x80:
        func_800D6C94(0x380, 0, 0x40, 0x100, D_80076698);
        D_800724FC = 0x82;
        break;
    case -1:
        func_8001B11C(1);
        break;
    }
}

/* Put the party back together after a scene that split it up. */
void func_800AA3C8(void) {
    s32 i;

    if ((D_800E411C >> 6) & 1) {
        for (i = 0; i < 3; i++) {
            D_800724F0[i] = D_80072520[i];
            D_8007E6C0[i] = D_8007E768[i];
        }
        D_800E3A50.leader = D_800E3A50.h21E;
        D_800E3A50.bits.w &= ~0x40;
    }
}

/* Wait for the third file of the area and unpack it. */
void func_800AA45C(void) {
    func_80044EE0(0);
    func_800A5578();
    DrawSync(0);
    func_800AB060();
    func_800AAFE0();
}

/* Start showing a new area, in the way the area before was left (D_800724FC). */
void func_800AA49C(void) {
    s32 lim, n;
    s32 unused[2]; /* FAKE: unused stack slot */

    switch (D_800724FC) {
    case 5:
    case 6:
        func_800AA45C();
        func_800AD3C0(0);
        break;
    case 0:
    case 4:
        func_800AA45C();
        func_800AD3C0(0x30);
        break;
    case 2:
        func_800AA45C();
        func_800AD480(0x20);
        break;
    case 1:
    case 3:
        if (D_800724FC == 1) {
            lim = 0x20000;
            n = 0x30;
        } else {
            lim = 0x30000;
            n = 0x20;
        }
        while (1) {
            func_800A74F0();
            D_1F800010 = 1;
            if (D_800878F4 < lim) {
                break;
            }
            func_800D9890(D_80086FB4->ot2, 0);
            func_800D8EF0();
        }
        func_800AA1C4();
        func_800D8EF0();
        while (func_800A5578() == -1) {
            func_800A74F0();
            D_1F800010 = 1;
            func_800AA1C4();
            func_800D8EF0();
        }
        DrawSync(0);
        func_800AB060();
        func_800AAFE0();
        func_800AD3C0(n);
        break;
    }
}

__asm__(".section .rodata\n.align 3\n.section .text"); /* the next jump table starts at a multiple of 8 */

/* Leave the area: 0: fade to black, 2: to white, 1, 3 and 4: the picture fades into the next one, 5 and 6: it slides away. -1 while it is not finished. */
s32 func_800AA620(void) {
    RECT r;
    s32 a, b, c;

    if (D_800E39E8 != 1) {
        return -1;
    }
    func_8001B0F8(4);
    if (D_800E3A50.waves) {
        D_800E3A50.exitEffect = 0;
    }
    switch (D_800E3A50.exitEffect) {
    case 0:
        func_800AD420(0x50);
        if (func_800A565C(D_8007E6E8)) {
            return -1;
        }
        if (D_800E3C10) {
            return -1;
        }
        func_800D6BD4(0, 0, 0x280, 0xE0);
        break;
    case 2:
        func_800AD4E0(0x40);
        if (func_800A565C(D_8007E6E8)) {
            return -1;
        }
        if (D_800E3C10) {
            return -1;
        }
        r.x = 0;
        r.y = 0;
        r.w = 0x280;
        r.h = 0xE0;
        ClearImage(&r, 0xFF, 0xFF, 0xFF);
        DrawSync(0);
        break;
    case 1:
        a = 1;
        b = 1;
        c = 0x60;
        goto common;
    case 3:
    case 4:
        a = 1;
        b = 1;
        c = 0x20;
        goto common;
    case 5:
    case 6:
        a = 0;
        b = 0;
        c = 0;
    common:
        if (func_800A565C(D_8007E6E8)) {
            return -1;
        }
        func_800D6C58(0x380, 0, 0x40, 0x100, D_80076698);
        func_800D6C18(0x140, 0, 0x140, 0xE0, 0x280, 0);
        func_800D8FB4(a, b, c);
        break;
    default:
        goto fail;
    }
    func_800AA3C8();
    D_800724FC = D_800E3A50.exitEffect;
    D_800E3A50.exitEffect = 0;
    return 0;
fail:
    return -1;
}

/* Get the field ready: party without doubles, files that are always needed, the first area. */
void func_800AA830(void) {
    if (D_8006EBC8.b2DE4[2] == D_8006EBC8.b2DE4[1]) {
        D_8006EBC8.b2DE4[2] = 0xFF;
    }
    if (D_8006EBC8.b2DE4[2] == D_8006EBC8.b2DE4[0]) {
        D_8006EBC8.b2DE4[2] = 0xFF;
    }
    if (D_8006EBC8.b2DE4[1] == D_8006EBC8.b2DE4[0]) {
        D_8006EBC8.b2DE4[1] = 0xFF;
    }
    func_800A5240();
    func_8001AD30();
    func_80044EE0(0);
    func_800AB15C();
    func_800A570C();
    D_8007E7A8 = 0;
    D_800724FC = 0;
    D_800E3D50 = 0;
    D_1F800010 = -1;
    *(StoryFlags *)D_800E57A0 = *(StoryFlags *)D_8006EBC8.h2310;
    func_800306AC(0x380, 0xF0);
    func_8003073C(0x10, 0x10, 0x140, 0xF0, 0, 0x200);
    func_8001ABF0();
    while (func_800A565C(D_8007E6E8) == -1) {
    }
    func_80044EE0(0);
    D_8007E7B8 = 0;
    if (D_8006417C) {
        D_800724E8 = func_8003D704(D_800724E8, 1);
        D_8007E698 = func_8003D704(D_8007E698, 1);
    }
    func_800A71AC();
}

/* Main loop of the field: runs until the game leaves it. */
void func_800AAA20(void) {
    s32 i, n;
    void *a, *b;

    func_8004A26C(0, 0xFFFFFF);
    func_8004582C(5);
    D_8006B479 = 0;
    func_800D6900();
    if (D_8007E7B0) {
        D_8007E7B0 = 0;
        func_800A3AA4(0);
    }
    if (D_8006417C && (D_8007E7AA & 4)) {
        for (i = 0; i < 3; i++) {
            if (D_8006EBC8.b2DE4[i] == 0xFF) {
                break;
            }
            if (D_8006EBC8.b2DE4[i] != 0xC && D_8006EBC8.b2DE4[i] != 0x1B && (D_8007E7AA & 4)) {
                D_8006EBC8.chars[D_8006EBC8.b2DE4[i]].portrait = 0x3B;
            }
        }
    }
    func_80044EE0(0);
    D_8007E6D0 = (Glyph *)D_800567D0;
    D_8007E6B4 = D_8005783C;
    DrawSyncCallback(func_800A7468);
    func_800AA830();
    if (D_8006B3F4) {
        func_80029D70(2);
    }
    for (;;) {
        func_800D90A8(1, 0, 0x140, 0, 0, 0, 1);
        func_800D949C(1, 0, 0x140, 0, 0, 0, 1);
        func_800A9CB0();
        func_800A71F0();
        func_800A7164();
        if (D_8007252C == 2 || D_8007252C == 4) {
            if (D_800E39E1) {
                func_800A8EA0();
                D_8006EBC8.w2710[1] |= 0x100000;
            }
            func_800D6900();
            func_80041C0C(D_800E41A8);
            func_8003D504(D_800E41A8);
            func_800A58B4();
            func_8001B50C();
            D_800E3D50 = 0;
            func_800B5B98(2, func_800B5B34(0x3A));
            *(StoryFlagsHead *)D_8006EBC8.h2310 = *(StoryFlagsHead *)D_800E57A0;
            if (D_80076684) {
                func_8004A058(D_80076684);
                D_80076684 = 0;
            }
            func_8004A26C(0, 0xFFFFFF);
            D_8007E6E8 = func_800B5B34(6);
            D_8007E7A8 = 0;
            D_8007E7B8 = 0;
            D_8007E774 = -1;
            D_8007E6B8 = -1;
            D_80076680 = -1;
            D_8007E784 = -1;
            D_8007E7A4 = func_800B5B34(0x44);
            D_80076684 = 0;
            D_8007252C = 0;
            func_800AA830();
        } else if (D_800E575A != 1) {
            func_8004582C(5);
            n = func_80044924(D_8007E6E8 * 3 + 0x83);
            a = func_8003D8F4(n, 0, 2);
            memcpy(a, D_8007E698, n);
            func_8003D504(D_8007E698);
            n = func_80044924(D_8007E6E8 * 3 + 0x84);
            b = func_8003D8F4(n, 0, 2);
            memcpy(b, D_8007E6B0, n);
            func_8003D504(D_8007E6B0);
            func_8004582C(5);
            func_800A550C(D_8007E6E8);
            n = func_80044924(D_8007E6E8 * 3 + 0x83);
            D_8007E698 = func_8003D8F4(n, 1, 2);
            memcpy(D_8007E698, a, n);
            func_8003D504(a);
            n = func_80044924(D_8007E6E8 * 3 + 0x84);
            D_8007E6B0 = func_8003D8F4(n, 1, 2);
            memcpy(D_8007E6B0, b, n);
            func_8003D504(b);
            func_800A71AC();
        } else {
            break;
        }
    }
    func_800D6900();
    func_80041C0C(D_800E41A8);
    func_8003D504(D_800E41A8);
    func_800A58B4();
    DrawSyncCallback(0);
    func_800D6900();
    for (i = 0; i < 3; i++) {
        D_8006EBC8.b2DE4[i] = *(u8 *)&D_8007E6C0[i];
    }
    if (D_800E575A == 1) {
        if (func_8001C09C(D_8006EBC8.b2DE4[3])) {
            D_8006EBC8.b2DE4[3] = 0xFF;
        }
        D_8006EBC1 = 0;
        D_8006EBC0 = 1;
        if (D_8006B456 == 0) {
            D_8006CE2C.next = 8;
        } else {
            func_8001B13C();
            D_8006CE2C.next = 2;
        }
    }
}

/* Make room in the sprite memory; area 8 gets more. */
void func_800AAFE0(void) {
    s32 a;

    if (D_8007E6E8 == 8) {
        func_8003B13C(0xC000, 0);
        a = 0x20000;
    } else {
        func_8003B13C(0x4000, 0);
        a = 0x1C000;
    }
    func_8003CB78(a, 0);
    if (func_80041F0C(0x10, 0x706F6F6C) != 0) {
        func_8002A228(0x706F6F6C);
    }
    func_8003D8A8(2);
}

/* Copy the textures of the area to the VRAM; some are packed. */
void func_800AB060(void) {
    s32 *p = (s32 *)D_800724E8;
    s32 n = p[0];
    s32 *q = p;
    s32 i;

    if (n != 0x1201) {
        for (i = 0; i < n; i++) {
            s32 *e;

            q++;
            e = (s32 *)((u8 *)p + *q);
            if (*e != 0x6C7A7373) {
                func_80033530(e);
                DrawSync(0);
            } else {
                void *r = func_80033974(e, 0);

                func_80033530(r);
                DrawSync(0);
                func_8003D504(r);
            }
        }
    }
    DrawSync(0);
    func_8003D504(D_800724E8);
    func_800C978C();
}

/* Unpack the images and the sounds that are always needed in the field. */
void func_800AB15C(void) {
    typedef struct { s32 w; } W1;
    s32 *p = D_80072578;
    s32 *file, q, r;

    func_800A54D4((void *)((s32)p + p[1]), 0x200, 0xE0, 0, 0xFB);
    func_800A54D4((void *)((s32)p + p[2]), 0x390, 0xA0, 0x10, 0xFB);
    func_800A54D4((void *)((s32)p + p[3]), 0x3A0, 0x80, 0x100, 0xF4);
    func_8004582C(5);
    file = (s32 *)&D_800E41A8; /* FAKE: read both ways */
    q = (((W1 *)&D_800E41A8)->w = (s32)func_8003D8F4(func_80044924(0x714), 0, 2)); /* FAKE: stored as part of a struct */
    r = (s32)p + p[4];
    memcpy((void *)q, (void *)r, func_80044924(0x714));
    func_80041AEC((Resource *)*file);
    func_80042004(D_800E41A8);
    func_80041FD4((Resource *)*file);
    func_80042214(D_800E41A8);
    func_800A54D4((void *)((s32)p + p[5]), 0x380, 0x80, 0x380, 0xC0);
    func_800A54D4((void *)((s32)p + p[6]), 0x380, 0xC8, 0x20, 0xFB);
    func_800A54D4((void *)((s32)p + p[7]), 0x3A8, 0x80, 0x40, 0xFB);
    func_800A54D4((void *)((s32)p + p[8]), 0x380, 0x70, 0x30, 0xFB);
    func_8003D504(D_80072578);
    func_800A54D4(D_80072518, 0x380, 0, 0x100, 0xFD);
    func_8003D504(D_80072518);
}

/* Change the volume of the sound that comes from an object, over some frames. */
void func_800AB328(s32 id, s32 target, s32 n) {
    s32 i;

    if (n == 0) {
        n = 1;
    }
    for (i = 0; i < D_800E41B0; i++) {
        if (D_800E5638[i].object == id) {
            D_800E5638[i].step = -((D_800E5638[i].volume - target) << 16) / n;
            D_800E5638[i].fading = 1;
            D_800E5638[i].left = n;
            D_800E5638[i].fade = D_800E5638[i].volume << 16;
        }
    }
}

/* Add a sound that comes from an object, or from a place if object is -1. At most 8. */
void func_800AB3B0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    s32 i;

    if (D_800E41B0 < 8) {
        if (a0 != -1) {
            for (i = 0; i < D_800E41B0; i++) {
                if (D_800E5638[i].object == a0) {
                    D_800E5638[i].object = a0;
                    D_800E5638[i].sound = a1;
                    D_800E5638[i].distance = 0x7FFF;
                    D_800E5638[i].x = a2;
                    D_800E5638[i].y = a4;
                    D_800E5638[i].z = a3;
                    D_800E5638[i].volume = a5;
                    D_800E5638[i].once = a6;
                    D_800E5638[i].started = 0;
                    D_800E5638[i].fading = 0;
                    func_8004A26C(0, 1 << D_800E5638[i].voice);
                    return;
                }
            }
        }
        D_800E5638[D_800E41B0].voice = D_800E41B0 + 0x10;
        D_800E5638[D_800E41B0].object = a0;
        D_800E5638[D_800E41B0].sound = a1;
        D_800E5638[D_800E41B0].distance = 0x7FFF;
        D_800E5638[D_800E41B0].x = a2;
        D_800E5638[D_800E41B0].y = a4;
        D_800E5638[D_800E41B0].z = a3;
        D_800E5638[D_800E41B0].volume = a5;
        D_800E5638[D_800E41B0].once = a6;
        D_800E5638[D_800E41B0].started = 0;
        D_800E5638[D_800E41B0].fading = 0;
        func_8004A26C(0, 1 << D_800E5638[D_800E41B0].voice);
        D_800E41B0++;
    }
}

/* Forget all sounds of the last area. */
void func_800AB4E8(void) {
    s32 i;

    D_800E41B0 = 0;
    for (i = 0; i < 9; i++) {
        D_800E5638[i].object = -1;
        D_800E5638[i].voice = 0;
        D_800E5638[i].sound = 0xFF;
        D_800E5638[i].distance = 0x7FFF;
        D_800E5638[i].fading = 0;
    }
    D_800E3A10 = D_800E3A4C->count;
    if (D_8006417C == 0) {
        for (i = 0; i < 8; i++) {
            D_80072530[i].sound = 0xFF;
            D_80072530[i].h6 = 0;
            D_80072530[i].pan = 0;
            D_80072530[i].volume = 0;
        }
    }
}

/* Address of sound n of the area. */
void *func_800AB584(s32 n) {
    s32 i = n * 4;
    u8 *p = (u8 *)D_800E3A4C;
    s32 four = 4; /* FAKE: `return (u8 *)D_800E3A4C + D_800E3A4C->offsets[n];` */

    p = p + four + i;
    return (void *)((s32)D_800E3A4C + *(s32 *)p);
}

/* Play a sound: 0xFF: none, 0x100 and up: from the sounds that are always loaded. */
void func_800AB5A8(s32 sound, s32 voices, s32 pan, s32 volume) {
    if (D_800E2280 != 0) {
        ((void (*)(s32))func_8004A26C)(0); /* FAKE: the second argument is missing */
        if (D_8006417C == 0 && sound != 0xFF) {
            if (!(sound & 0x100)) {
                D_800E490C |= voices;
                if (sound < D_800E3A10) {
                    func_8004A1DC(func_800AB584(sound), voices, pan, volume);
                }
            } else {
                D_800E490C &= voices ^ 0xFFFFFF;
                func_8004A18C(sound & 0xFF, voices, pan, volume);
            }
        }
    }
}

/* Per frame: volume and direction of the sounds in the area. Only the four that are nearest to the leader are heard. */
void func_800AB694(void) {
    SVECTOR r;
    MATRIX m, w;
    s32 xy, p, flag, x, y, z, i, j, pan, vol, id, d, used;

    if (func_800BD950() == -1) {
        return;
    }
    x = D_800E257C[D_800E3C6C].x.h.hi;
    y = D_800E257C[D_800E3C6C].y.h.hi;
    z = D_800E257C[D_800E3C6C].z.h.hi;
    for (i = 0; i < D_800E41B0; i++) {
        if (D_800E5638[i].object == -1) {
            D_800E5638[i].distance = func_800AF46C(x - D_800E5638[i].x, y - D_800E5638[i].y, z - D_800E5638[i].z);
        } else if ((s32)D_800E257C[D_800E5638[i].object].w38 & 0x10) {
            if (func_8004A33C(1 << D_800E5638[i].voice) != 0) {
                func_8004A26C(0, 1 << D_800E5638[i].voice);
            }
            D_800E5638[i].distance = 0x7FFF;
            D_800E5638[i].sound = 0xFF;
            D_800E5638[i].volume = 0;
        } else {
            D_800E5638[i].distance = func_800AF46C(x - D_800E257C[D_800E5638[i].object].x.h.hi, y - D_800E257C[D_800E5638[i].object].y.h.hi, z - D_800E257C[D_800E5638[i].object].z.h.hi);
        }
        if (D_800E5638[i].fading != 0) {
            for (j = 0; j < D_1F800010; j++) {
                if (D_800E5638[i].left > 0) {
                    D_800E5638[i].fade += D_800E5638[i].step;
                    D_800E5638[i].volume = D_800E5638[i].fade >> 16;
                    if (D_800E5638[i].volume >= 0x80) {
                        D_800E5638[i].volume = 0x7F;
                    }
                    if (D_800E5638[i].volume < 0) {
                        D_800E5638[i].volume = 0;
                    }
                } else {
                    D_800E5638[i].fading = 0;
                }
                D_800E5638[i].left--;
            }
        }
    }
    for (i = 0; i < D_800E41B0; i++) {
        for (j = 0; j < D_800E41B0 - 1; j++) {
            if (D_800E5638[j].distance > D_800E5638[j + 1].distance) {
                D_800E24E8 = (D_800E5638 + 1)[j];
                (D_800E5638 + 1)[j] = D_800E5638[j];
                D_800E5638[j] = D_800E24E8;
            }
        }
    }
    used = 0;
    func_800B0FD4(&r);
    RotMatrix(&r, &w);
    for (i = 0; i < 4; i++) {
        if (i >= D_800E41B0) {
            break;
        }
        if (D_800E5638[i].object == -1) {
            w.t[0] = D_800E5638[i].x;
            w.t[1] = D_800E5638[i].y;
            w.t[2] = D_800E5638[i].z;
        } else {
            w.t[0] = D_800E257C[D_800E5638[i].object].x.h.hi;
            w.t[1] = D_800E257C[D_800E5638[i].object].y.h.hi;
            w.t[2] = D_800E257C[D_800E5638[i].object].z.h.hi;
        }
        CompMatrix(&D_800E253C, &w, &m);
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        RotTransPers(&r, (s32 *)&xy, &p, &flag);
        pan = (((*(s16 *)&xy + D_800E39E4[0]) * 0x6666) >> 16) + 0x40;
        if (pan >= 0x100) {
            pan = 0xFF;
        }
        if (pan < 0) {
            pan = 0;
        }
        d = D_800E5638[i].distance;
        id = D_800E5638[i].sound;
        if (d > 0x900) {
            vol = 0;
        } else if (d < 0x100) {
            vol = 0x7F;
        } else {
            vol = (0x900 - d) >> 4;
        }
        if (vol >= 0x80) {
            vol = 0x7F;
        }
        if (D_800E2280 != 0) {
            vol = (vol * D_800E5638[i].volume) >> 7;
            if (func_8004A33C(1 << D_800E5638[i].voice) == 0) {
                if (D_800E5638[i].started == 0) {
                    func_8004A26C(0, 1 << D_800E5638[i].voice);
                    if (id != 0xFF) {
                        if (!(id & 0x100)) {
                            D_800E490C |= 1 << D_800E5638[i].voice;
                            if (id < D_800E3A10) {
                                func_8004A1DC(func_800AB584(id), 1 << D_800E5638[i].voice, pan, vol);
                            }
                        } else {
                            D_800E490C &= ~(1 << D_800E5638[i].voice);
                            func_8004A18C(id & 0xFF, 1 << D_800E5638[i].voice, pan, vol);
                        }
                        D_800E5638[i].started = 1;
                    }
                } else if (D_800E5638[i].once == 0) {
                    func_8004A26C(0, 1 << D_800E5638[i].voice);
                    if (id != 0xFF) {
                        if (!(id & 0x100)) {
                            if (id < D_800E3A10) {
                                D_800E490C |= 1 << D_800E5638[i].voice;
                                func_8004A26C(0, 1 << D_800E5638[i].voice);
                                func_8004A1DC(func_800AB584(id), 1 << D_800E5638[i].voice, pan, vol);
                            }
                        } else {
                            D_800E490C &= (1 << D_800E5638[i].voice) ^ 0xFFFFFF;
                            func_8004A18C(id & 0xFF, 1 << D_800E5638[i].voice, pan, vol);
                        }
                        D_800E5638[i].started = 1;
                    }
                } else {
                    func_8004A26C(0, 1 << D_800E5638[i].voice);
                    D_800E5638[i].distance = 0x7FFF;
                    D_800E5638[i].sound = 0xFF;
                    D_800E5638[i].volume = 0;
                }
            } else if (id == 0xFF) {
                func_8004A26C(0, 1 << D_800E5638[i].voice);
            } else {
                func_8004A6D0(0, 1 << D_800E5638[i].voice, pan);
                func_8004A5E4(0, 1 << D_800E5638[i].voice, vol);
            }
        }
        used |= 1 << D_800E5638[i].voice;
    }
    if ((used ^ 0xFF0000) != 0) {
        func_8004A26C(0, used ^ 0xFF0000);
    }
}

/* Where an object is on the screen; returns the depth. */
s32 func_800ABDFC(s32 i, s32 *x, s32 *y, s32 dy) {
    MATRIX m0, m1;
    struct { SVECTOR v; DVECTOR sxy; s32 p, flag; } w;
    s32 z;

    func_800A735C(&m0);
    m0.t[0] = D_800E2508.objects[i].x.h.hi;
    m0.t[1] = D_800E2508.objects[i].y.h.hi + dy;
    m0.t[2] = D_800E2508.objects[i].z.h.hi;
    CompMatrix(&D_800E2508.camera, &m0, &m1);
    SetRotMatrix(&m1);
    SetTransMatrix(&m1);
    func_800B0FD4(&w.v);
    z = RotTransPers(&w.v, (s32 *)&w.sxy, &w.p, &w.flag);
    *y = w.sxy.vy;
    *x = w.sxy.vx;
    return z >> D_800A1204;
}

/* Move the drawing origin to the buffer that is drawn now. */
void func_800ABEF0(void) {
    DrawBuffer *buf;
    DR_OFFSET *p, *q;

    D_800E61F8[D_800E3A44].vx = D_800E3A44 * D_800E14C0;
    D_800E61F8[D_800E3A44].vy = 0;
    SetDrawOffset(&D_800E6248[D_800E3A44], (u16 *)&D_800E61F8[D_800E3A44]);
    SetDrawOffset(&D_800E6290[D_800E3A44], (u16 *)&D_800E61F8[D_800E3A44]);
    p = &D_800E6248[D_800E3A44];
    q = &D_800E6290[D_800E3A44];
    buf = D_80086FB4;
    *(u32 *)&p->tag = (*(u32 *)&p->tag & 0xFF000000) | (buf->ot[0] & 0xFFFFFF);
    buf->ot[0] = (buf->ot[0] & 0xFF000000) | ((u32)p & 0xFFFFFF);
    *(u32 *)&q->tag = (*(u32 *)&q->tag & 0xFF000000) | (buf->ot2[0] & 0xFFFFFF);
    buf->ot2[0] = (buf->ot2[0] & 0xFF000000) | ((u32)q & 0xFFFFFF);
}

/* Per frame: let the picture follow the leader (1/12 of the way each time) or what the script wants, within the borders of the area, and shake it. */
void func_800AC01C(s32 a0) {
    s32 x, y, px, py, i;

    if (D_800E14E4 == 0) {
        if (D_800E3A50.followed == 0xFF) {
            if (!D_800E3A50.bits.bit.b0) {
                if (!D_800E3A50.bits.bit.leaderHeld || a0 == 1) {
                    D_800E4908 = func_800ABDFC(D_800E3A50.leader, &x, &y, D_800E3A50.followDy);
                    py = 0x78 - y;
                    px = 0xA0 - x;
                } else {
                    py = D_800E39E4[1];
                    px = D_800E39E4[0];
                }
            } else {
                px = D_800E3A50.scrollX.h.hi;
                py = D_800E3A50.scrollY.h.hi;
            }
        } else {
            func_800ABDFC(D_800E3A50.followed, &x, &y, D_800E3A50.followDy);
            py = 0x78 - y;
            px = 0xA0 - x;
        }
    } else {
        py = D_800E14C8;
        px = D_800E14C4;
    }
    if (D_800E3A50.shakeLeft != 0) {
        D_800E3A50.shakeLeft--;
        D_800E3A50.shakeX += D_800E3A50.shakeStepX;
        D_800E3A50.shakeY += D_800E3A50.shakeStepY;
    } else {
        D_800E3A50.shakeX = D_800E3A50.shakeToX << 16;
        D_800E3A50.shakeY = D_800E3A50.shakeToY << 16;
    }
    if (!D_800E3A50.bits.bit.noBorders) {
        if (px > D_800E3A50.maxX) {
            px = D_800E3A50.maxX;
        }
        if (px < D_800E3A50.minX) {
            px = D_800E3A50.minX;
        }
        if (py > D_800E3A50.maxY) {
            py = D_800E3A50.maxY;
        }
        if (py < D_800E3A50.minY) {
            py = D_800E3A50.minY;
        }
    }
    if (D_800E41D6 != 0) {
        for (i = 0; i < 0x40; i++) {
            D_800E39E4[1] -= (D_800E39E4[1] - py) / 12;
            D_800E39E4[0] -= (D_800E39E4[0] - px) / 12;
        }
        return;
    }
    if (!((D_800E411C >> 9) & 1)) {
        D_800E39E4[1] -= (D_800E39E4[1] - py) / 12;
        D_800E39E4[0] -= (D_800E39E4[0] - px) / 12;
    } else {
        D_800E39E4[1] = py;
        D_800E39E4[0] = px;
    }
    if (D_800E3A50.shakeX != 0) {
        D_800E3A0C.vx = ((rand() * (D_800E3A50.shakeX >> 16) + 1) >> 15) - (D_800E3A50.shakeX >> 16) / 2;
        if (!D_800E3A50.bits.bit.noBorders) {
            if (D_800E39E4[0] + D_800E3A0C.vx > D_800E3A50.maxX) {
                D_800E39E4[0] = D_800E3A50.maxX;
            }
            if (D_800E39E4[0] + D_800E3A0C.vx < D_800E3A50.minX) {
                D_800E39E4[0] = D_800E3A50.minX;
            }
        }
    } else {
        D_800E3A0C.vx = 0;
    }
    if (D_800E3A50.shakeY != 0) {
        D_800E3A0C.vy = ((rand() * (D_800E3A50.shakeY >> 16) + 1) >> 15) - (D_800E3A50.shakeY >> 16) / 2;
        if (!D_800E3A50.bits.bit.noBorders) {
            if (D_800E39E4[1] + D_800E3A0C.vy > D_800E3A50.maxY) {
                D_800E39E4[1] = D_800E3A50.maxY;
            }
            if (D_800E39E4[1] + D_800E3A0C.vy < D_800E3A50.minY) {
                D_800E39E4[1] = D_800E3A50.minY;
            }
        }
    } else {
        D_800E3A0E = 0;
    }
}

/* Join the tiles of each run to one list. */
void func_800AC48C(void) {
    s32 i, j;

    for (i = 0; i < D_800E2508.nruns; i++) {
        for (j = D_800E2508.runStart[i]; j < D_800E2508.runStart[i + 1] - 1; j++) {
            CatPrim(&D_800E2508.tiles[j].p[0], &D_800E2508.tiles[j + 1].p[0]);
            CatPrim(&D_800E2508.tiles[j].p[1], &D_800E2508.tiles[j + 1].p[1]);
        }
    }
}

/* Make a tile of the background from its three words in the file. */
void func_800AC58C(Tile *tile, u32 *d, s32 idx) {
    u32 w0, w1, w2;
    s32 h, x, y, cx, cy, u, v, tp, abr, w, st;

    w0 = *d++;
    w2 = d[1];
    w1 = d[0];
    h = w2 >> 16;
    x = w0 & 0xFFFF;
    y = w0 >> 16;
    cx = (w1 >> 11) & 0x1F;
    cy = (w1 >> 27) + 0xE0;
    u = w1 & 0x7FF;
    v = ((w1 >> 16) & 0x7FF) + 0x100;
    tp = (w2 >> 13) & 3;
    abr = (w2 >> 11) & 3;
    w = w2 & 0xFF;
    st = (w2 >> 15) & 1;
    if (h < 8) {
        h = 8;
    }
    D_800E6200[idx] = w;
    D_800E6204[idx] = h;
    SetDrawMode(&tile->p[0].mode, 0, 0, GetTPage(tp, abr, w1 & 0x7C0, 0x100), 0);
    SetDrawMode(&tile->p[1].mode, 0, 0, GetTPage(tp, abr, w1 & 0x7C0, 0x100), 0);
    func_800115F4(&tile->p[0].sprite);
    func_800115F4(&tile->p[1].sprite);
    tile->p[0].sprite.x0 = x;
    tile->p[1].sprite.x0 = x;
    tile->p[0].sprite.y0 = y;
    tile->p[1].sprite.y0 = y;
    if (!tp) {
        tile->p[0].sprite.u0 = u << 2;
        tile->p[1].sprite.u0 = u << 2;
    } else {
        tile->p[0].sprite.u0 = (u << 1) & 0x7F;
        tile->p[1].sprite.u0 = (u << 1) & 0x7F;
    }
    tile->p[0].sprite.v0 = v;
    tile->p[1].sprite.v0 = v;
    tile->p[0].sprite.r0 = 0x80;
    tile->p[0].sprite.g0 = 0x80;
    tile->p[0].sprite.b0 = 0x80;
    tile->p[1].sprite.r0 = 0x80;
    tile->p[1].sprite.g0 = 0x80;
    tile->p[1].sprite.b0 = 0x80;
    tile->p[0].sprite.clut = GetClut(cx, cy);
    tile->p[1].sprite.clut = GetClut(cx, cy);
    func_80011474(&tile->p[0].sprite, st);
    func_80011474(&tile->p[1].sprite, st);
    MargePrim(&tile->p[0].mode, &tile->p[0].sprite);
    MargePrim(&tile->p[1].mode, &tile->p[1].sprite);
}

/* Make all tiles of the background. */
void func_800AC794(s32 *p) {
    s32 i = 0;

    D_800E2508.nruns = *p;
    D_800E2508.runStart = func_8003D8F4((D_800E2508.nruns + 1) * 2, 0, 2);
    D_800E2508.runLayer = func_8003D8F4((D_800E2508.nruns + 1) * 2, 0, 2);
    D_800E2508.runDepth = func_8003D8F4((D_800E2508.nruns + 1) * 2, 0, 2);
    p++;
    for (; i < D_800E2508.nruns; i++) {
        D_800E2508.runStart[i] = *p++;
    }
    D_800E2508.offset2[1] = D_800E2508.offset2[0] = D_800E2508.offset[1] = D_800E2508.offset[0] = func_8003D8F4((D_800E2508.nruns + 1) * 48, 0, 2);
    D_800E2508.offset[1] = &D_800E2508.offset[0][D_800E2508.nruns + 1];
    D_800E2508.offset2[0] = &D_800E2508.offset[0][(D_800E2508.nruns + 1) * 2];
    D_800E2508.offset2[1] = &D_800E2508.offset[0][(D_800E2508.nruns + 1) * 3];
    D_800E2508.ntiles = (u16)*p++;
    D_800E2508.runStart[D_800E2508.nruns] = D_800E2508.ntiles;
    D_800E2508.tiles = func_8003D8F4(D_800E2508.ntiles * 56, 0, 2);
    D_800E6200 = func_8003D8F4(D_800E2508.ntiles * 2, 0, 2);
    D_800E6204 = func_8003D8F4(D_800E2508.ntiles * 2, 0, 2);
    for (i = 0; i < D_800E2508.ntiles; i++) {
        func_800AC58C(&D_800E2508.tiles[i], (u32 *)p, i);
        p += 3;
    }
    for (i = 0; i < D_800E2508.nruns; i++) {
        D_800E2508.runLayer[i] = D_800E6200[D_800E2508.runStart[i]];
        D_800E2508.runDepth[i] = D_800E6204[D_800E2508.runStart[i]];
    }
    func_8003D504(D_800E6200);
    func_8003D504(D_800E6204);
    func_800AC48C();
}

/* Free the background. */
void func_800ACA6C(void) {
    func_8003D504(D_800E2508.runStart);
    func_8003D504(D_800E2508.runLayer);
    func_8003D504(D_800E2508.runDepth);
    func_8003D504(D_800E2508.offset[0]);
    func_8003D504(D_800E2508.tiles);
}

/* Draw the background. Its layers scroll at different speeds, and each of them can be hidden. */
void func_800ACACC(u32 *ot) {
    u8 hidden[0x40];
    s32 i;
    u32 a, b;

    a = D_800E3A50.flags[0];
    b = D_800E3A50.flags[1];
    for (i = 0; i < 0x20; i++) {
        hidden[i] = a & 1;
        a >>= 1;
        hidden[i + 0x20] = b & 1;
        b >>= 1;
    }
    for (i = 0; i < D_800E2508.nlayers; i++) {
        ((DVECTOR *)D_800E39E4)[i].vx = D_800E55C8[i].vx + (((DVECTOR *)D_800E39E4)->vx << 12) / D_800E2508.w98[i];
        ((DVECTOR *)D_800E39E4)[i].vy = D_800E55C8[i].vy + (((DVECTOR *)D_800E39E4)->vy << 12) / D_800E2508.w98[i];
    }
    for (i = 0; i < D_800E2508.nruns; i++) {
        D_800E6208[D_800E3A44].vx = ((DVECTOR *)D_800E39E4)->vx + D_800E3A44 * D_800E14C0 + D_800E3A0C.vx;
        D_800E6208[D_800E3A44].vy = ((DVECTOR *)D_800E39E4)->vy + D_800E3A0C.vy;
        SetDrawOffset(&D_800E2508.offset2[D_800E3A44][i], (u16 *)&D_800E6208[D_800E3A44]);
        setaddr(&D_800E2508.offset2[D_800E3A44][i], getaddr(&ot[D_800E2508.runDepth[i] - 2]));
        setaddr(&ot[D_800E2508.runDepth[i] - 2], &D_800E2508.offset2[D_800E3A44][i]);
        if (hidden[D_800E2508.runLayer[i]] == 0) {
            setaddr(&D_800E2508.tiles[D_800E2508.runStart[i + 1] - 1].p[D_800E3A44], getaddr(&ot[D_800E2508.runDepth[i]]));
            setaddr(&ot[D_800E2508.runDepth[i]], &D_800E2508.tiles[D_800E2508.runStart[i]].p[D_800E3A44]);
        }
    }
    for (i = 0; i < D_800E2508.nruns; i++) {
        D_800E6210[D_800E3A44].vx = ((DVECTOR *)D_800E39E4)[D_800E2508.runLayer[i]].vx + D_800E3A44 * D_800E14C0 + D_800E3A0C.vx;
        D_800E6210[D_800E3A44].vy = ((DVECTOR *)D_800E39E4)[D_800E2508.runLayer[i]].vy + D_800E3A0C.vy;
        SetDrawOffset(&D_800E2508.offset[D_800E3A44][i], (u16 *)&D_800E6210[D_800E3A44]);
        setaddr(&D_800E2508.offset[D_800E3A44][i], getaddr(&ot[D_800E2508.runDepth[i]]));
        setaddr(&ot[D_800E2508.runDepth[i]], &D_800E2508.offset[D_800E3A44][i]);
    }
}

/* Set up fade layer i: a black screen-sized tile per buffer. */
void func_800ACF60(s32 i) {
    TILE *t = &D_800E3A50.fades[i].tile[0];

    func_80011694(t);
    t->r0 = 0;
    t->g0 = 0;
    t->b0 = 0;
    func_80011474(t, 1);
    D_800E3A50.fades[i].tile[0].y0 = 0;
    D_800E3A50.fades[i].tile[0].x0 = 0;
    D_800E3A50.fades[i].tile[0].w = D_800E14C0;
    D_800E3A50.fades[i].tile[0].h = 0xE0;
    *(TILE *)((s32)&D_800E3A50.fades[0].tile[1] + i * sizeof(Fade)) = *t; /* FAKE: `D_800E3A50.fades[i].tile[1]` */
    D_800E3A50.fades[i].abr = 2;
    D_800E3A50.fades[i].left = 0;
    D_800E3A50.fades[i].on = 0;
    D_800E3A50.fades[i].color[2].w = 0;
    D_800E3A50.fades[i].color[1].w = 0;
    D_800E3A50.fades[i].color[0].w = 0;
    D_800E3A50.h2FC = 1;
}

/* Draw the two fades of the screen. */
void func_800AD03C(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (D_800E3A50.fades[i].on != 0) {
            D_800E6218[D_800E3A44][i].y = 0;
            D_800E6218[D_800E3A44][i].x = 0;
            D_800E6218[D_800E3A44][i].w = 0xFF;
            D_800E6218[D_800E3A44][i].h = 0xFF;
            SetDrawMode(&D_800E3A50.fades[i].mode[D_800E3A44], 0, 0, GetTPage(0, D_800E3A50.fades[i].abr, 0, 0), &D_800E6218[D_800E3A44][i]);
            setRGB0(&D_800E3A50.fades[i].tile[D_800E3A44], D_800E3A50.fades[i].color[0].w >> 16, D_800E3A50.fades[i].color[1].w >> 16, D_800E3A50.fades[i].color[2].w >> 16);
            if (i == 0) {
                addPrim((u8 *)D_80086FB4 + 0x4070, &D_800E3A50.fades[0].tile[D_800E3A44]);
                addPrim((u8 *)D_80086FB4 + 0x4070, &D_800E3A50.fades[0].mode[D_800E3A44]);
            } else {
                addPrim((u8 *)D_80086FB4 + 0x70, &D_800E3A50.fades[1].tile[D_800E3A44]);
                addPrim((u8 *)D_80086FB4 + 0x70, &D_800E3A50.fades[1].mode[D_800E3A44]);
            }
        }
    }
}

/* Start to fade the screen to a color. */
void func_800AD2C0(s32 i, s32 n, s32 r, s32 g, s32 b, s32 abr) {
    s32 dr, dg, db;

    if (D_8006B3F4) {
        func_80317904(r, g, b, abr, n);
    }
    if (n == 0) {
        n = 1;
    }
    dr = ((r << 16) - D_800E3A50.fades[i].color[0].w) / n;
    dg = ((g << 16) - D_800E3A50.fades[i].color[1].w) / n;
    db = ((b << 16) - D_800E3A50.fades[i].color[2].w) / n;
    D_800E3A50.fades[i].abr = abr;
    D_800E3A50.fades[i].left = n;
    D_800E3A50.fades[i].on = 1;
    D_800E3A50.fades[i].step[0] = dr;
    D_800E3A50.fades[i].step[1] = dg;
    D_800E3A50.fades[i].step[2] = db;
}

/* Fade in from black. */
void func_800AD3C0(s32 frames) {
    if (D_800E3A50.h2FC != 0) {
        D_800E3A50.fades[0].color[0].w = D_800E3A50.fades[0].color[1].w = D_800E3A50.fades[0].color[2].w = 0xFF0000;
        D_800E3A50.h2FC = 0;
        func_800AD2C0(0, frames, 0, 0, 0, 2);
    }
}

/* Fade out to black. */
void func_800AD420(s32 frames) {
    if (D_800E3A50.h2FC != 1) {
        D_800E3A50.h2FC = 1;
        D_800E3A50.fades[0].color[0].w = D_800E3A50.fades[0].color[1].w = D_800E3A50.fades[0].color[2].w = 0;
        func_800AD2C0(0, frames, 0xFF, 0xFF, 0xFF, 2);
    }
}

/* Fade in from white. */
void func_800AD480(s32 frames) {
    if (D_800E3A50.h2FC != 0) {
        D_800E3A50.fades[0].color[0].w = D_800E3A50.fades[0].color[1].w = D_800E3A50.fades[0].color[2].w = 0xFF0000;
        D_800E3A50.h2FC = 0;
        func_800AD2C0(0, frames, 0, 0, 0, 1);
    }
}

/* Fade out to white. */
void func_800AD4E0(s32 frames) {
    if (D_800E3A50.h2FC != 1) {
        D_800E3A50.h2FC = 1;
        D_800E3A50.fades[0].color[0].w = D_800E3A50.fades[0].color[1].w = D_800E3A50.fades[0].color[2].w = 0;
        func_800AD2C0(0, frames, 0xFF, 0xFF, 0xFF, 1);
    }
}

/* Prepare a round shadow. */
void func_800AD53C(Shadow *s) {
    POLY_FT4 *p = &s->poly[0];
    POLY_FT4 *q = &s->poly[1];

    func_80011574(p);
    s->v[3].vx = -0x200;
    s->v[3].vy = 0;
    s->v[3].vz = -0x200;
    s->v[2].vx = 0x200;
    s->v[2].vy = 0;
    s->v[2].vz = -0x200;
    s->v[1].vx = -0x200;
    s->v[1].vy = 0;
    s->v[1].vz = 0x200;
    s->v[0].vx = 0x200;
    s->v[0].vy = 0;
    s->v[0].vz = 0x200;
    p->r0 = 0x40;
    p->g0 = 0x40;
    p->b0 = 0x40;
    p->tpage = GetTPage(0, 2, 0x200, 0xE0);
    p->clut = GetClut(0, 0xFB);
    func_80011474(p, 1);
    p->u0 = 0;
    p->v0 = 0xE0;
    p->u1 = 0x1E;
    p->v1 = 0xE0;
    p->u2 = 0;
    p->v2 = 0xFE;
    p->u3 = 0x1E;
    p->v3 = 0xFE;
    *q = *p;
}

/* Let the picture move in waves: it becomes a net of 20 * 17 squares. 0: values from the script, 0xFF: usual ones. */
void func_800AD664(s32 a) {
    RECT r;
    s32 i, j;
    POLY_FT4 *p, *q;
    s32 t0, t1, t2, t3, t4, t5, u, v, w, yb, ya;

    D_800E3A50.waves = 1;
    if (D_800E3A18 == 0) {
        D_800E3A50.waveCopy[0] = func_8003D8F4(0x180, 0, 2);
        D_800E3A50.waveCopy[1] = func_8003D8F4(0x180, 0, 2);
        D_800E3A50.wavePolys[0] = func_8003D8F4(0x3840, 0, 2);
        D_800E3A50.wavePolys[1] = func_8003D8F4(0x3840, 0, 2);
        D_800E3A50.waveDepth = 7;
        D_800E3A18 = 1;
        for (j = 0, yb = -0x450, ya = -0x460; j < 17; j++) {
            for (i = 0; i < 20; i++) {
                p = &D_800E3A50.wavePolys[0][i + j * 20];
                q = &D_800E3A50.wavePolys[1][i + j * 20];
                func_80011574(p);
                func_80011474(p, 0);
                p->r0 = 0x80;
                p->g0 = 0x80;
                p->b0 = 0x80;
                p->x0 = i * 16;
                p->y0 = j * 16;
                p->x1 = i * 16 + 16;
                p->y1 = j * 16;
                p->x2 = i * 16;
                p->y2 = j * 16 + 16;
                p->x3 = i * 16 + 16;
                p->y3 = j * 16 + 16;
                if (j >= 14) {
                    u = (i * 16) & 0x3F;
                    v = (i >> 2) * 16 + ya;
                    w = (i >> 2) * 16 + yb;
                    p->u0 = u;
                    p->v0 = v;
                    p->u1 = u + 16;
                    p->v1 = v;
                    p->u2 = u;
                    p->v2 = w;
                    p->u3 = u + 16;
                    p->v3 = w;
                    p->tpage = GetTPage(2, 0, 0x340, 0);
                    *q = *p;
                } else {
                    p->u0 = (i * 16) & 0x3F;
                    p->v0 = j * 16;
                    p->u1 = ((i * 16) & 0x3F) + 16;
                    p->v1 = j * 16;
                    p->u2 = (i * 16) & 0x3F;
                    p->v2 = j * 16 + 16;
                    p->u3 = ((i * 16) & 0x3F) + 16;
                    p->v3 = j * 16 + 16;
                    p->tpage = GetTPage(2, 0, (i * 16) & 0xFFC0, 0);
                    *q = *p;
                    q->tpage = GetTPage(2, 0, ((i * 16) & 0xFFC0) + 0x140, 0);
                }
            }
            yb += 80;
            ya += 80;
        }
        r.x = 0;
        r.y = 0x20;
        r.w = 0x140;
        r.h = 0xC0;
        SetDrawMove(&D_800E3A50.waveCopy[0][0], &r, 0, 0);
        r.x = 0x140;
        r.y = 0x20;
        r.w = 0x140;
        r.h = 0xC0;
        SetDrawMove(&D_800E3A50.waveCopy[1][0], &r, 0x140, 0);
        r.w = 0x40;
        r.h = 0x10;
        for (j = 0; j < 15; j++) {
            r.x = D_800E1514[j * 2];
            r.y = D_800E1514[j * 2 + 1];
            SetDrawMove(&D_800E3A50.waveCopy[0][j + 1], &r, 0x340, j * 16);
            r.x = D_800E1514[j * 2] + 0x140;
            SetDrawMove(&D_800E3A50.waveCopy[1][j + 1], &r, 0x340, j * 16);
        }
    }
    if (a == 0) {
        t0 = func_800B5C1C(1);
        t1 = func_800B5C1C(3);
        t2 = func_800B5C1C(5);
        t3 = func_800B5C1C(7);
        t4 = func_800B5C1C(9);
        t5 = func_800B5C1C(11);
        func_800ADD68(t0, t1, t2, t3, t4, t5, func_800B5C1C(13));
        D_800E3A66 = func_800B5C1C(15);
    } else if (a == 0xFF) {
        func_800ADD68(4, 4, 0x139, 0x100, 0x70, 0x82, 0x10);
        func_800ADB44();
    }
    D_800E3A62 = 0;
}

/* Make the whole background semitransparent. */
void func_800ADB44(void) {
    RECT r;
    s32 i;
    u8 *buf = func_8003D8F4(0x1800, 0, 2);

    r.x = 0;
    r.y = 0xF0;
    r.w = 0x100;
    r.h = 0xC;
    StoreImage(&r, buf);
    DrawSync(0);
    func_800A544C((u32 *)buf, 0x100);
    LoadImage(&r, buf);
    DrawSync(0);
    D_800E3A50.bits.w |= 0x20;
    for (i = 0; i < D_800E2508.ntiles; i++) {
        func_80011474(&D_800E2508.tiles[i].p[0].sprite, 1);
        func_80011474(&D_800E2508.tiles[i].p[1].sprite, 1);
    }
    func_8003D504(buf);
}

/* ... and solid again. */
void func_800ADC54(void) {
    RECT r;
    s32 i;
    u8 *buf = func_8003D8F4(0x1800, 0, 2);

    r.x = 0;
    r.y = 0xF0;
    r.w = 0x100;
    r.h = 0xC;
    StoreImage(&r, buf);
    DrawSync(0);
    func_800A5490((u16 *)buf, 0x100);
    LoadImage(&r, buf);
    DrawSync(0);
    D_800E3A50.bits.w &= ~0x20;
    for (i = 0; i < D_800E2508.ntiles; i++) {
        func_80011474(&D_800E2508.tiles[i].p[0].sprite, 0);
        func_80011474(&D_800E2508.tiles[i].p[1].sprite, 0);
    }
    func_8003D504(buf);
}

/* Change the waves over n frames: height across and down, how close, how fast. */
void func_800ADD68(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 n) {
    s32 t0, t1, t2, t3, t4, t5;

    if (n == 0) {
        n = 1;
    }
    t0 = ((a0 << 16) - D_800E3A50.wave[0]) / n;
    t1 = ((a1 << 16) - D_800E3A50.wave[1]) / n;
    t2 = ((a2 << 16) - D_800E3A50.wave[2]) / n;
    t3 = ((a3 << 16) - D_800E3A50.wave[3]) / n;
    t4 = ((a4 << 16) - D_800E3A50.wave[4]) / n;
    t5 = ((a5 << 16) - D_800E3A50.wave[5]) / n;
    D_800E3A50.waveFrames = n;
    D_800E3A50.waveStep[0] = t0;
    D_800E3A50.waveStep[1] = t1;
    D_800E3A50.waveStep[2] = t2;
    D_800E3A50.waveStep[3] = t3;
    D_800E3A50.waveStep[4] = t4;
    D_800E3A50.waveStep[5] = t5;
}

/* Draw the waves. */
void func_800ADE24(u32 *ot) {
    s32 ax, ay, dx, dy, pri, i, j, a, b, x, y;
    POLY_FT4 *p;

    if (D_800E3A50.waves == 0) {
        return;
    }
    pri = D_800E3A50.waveDepth;
    if (pri < 7) {
        pri = 7;
    }
    D_800E6238[D_800E3A44][0] = D_800E39E4[0] + D_800E3A44 * D_800E14C0;
    D_800E6238[D_800E3A44][1] = D_800E39E4[1];
    SetDrawOffset(&D_800E6278[D_800E3A44], D_800E6238[D_800E3A44]);
    addPrim(&ot[pri], &D_800E6278[D_800E3A44]);
    for (i = 0; i < D_1F800010; i++) {
        if (D_800E3A50.wavesEnd == 0) {
            if (D_800E3A50.waveFrames > 0) {
            step:
                D_800E3A50.wave[0] += D_800E3A50.waveStep[0];
                D_800E3A50.wave[1] += D_800E3A50.waveStep[1];
                D_800E3A50.wave[2] += D_800E3A50.waveStep[2];
                D_800E3A50.wave[3] += D_800E3A50.waveStep[3];
                D_800E3A50.wave[4] += D_800E3A50.waveStep[4];
                D_800E3A50.wave[5] += D_800E3A50.waveStep[5];
                D_800E3A50.waveFrames--;
            }
        } else {
            if (D_800E3A50.waveFrames > 0) {
                goto step;
            }
            D_800E3A50.wave[5] = 0;
            D_800E3A50.wave[4] = 0;
            D_800E3A50.wave[3] = 0;
            D_800E3A50.wave[2] = 0;
            D_800E3A50.wave[1] = 0;
            D_800E3A50.wave[0] = 0;
            D_800E3A50.waves = 0;
        }
        D_800E3A50.phaseX += D_800E3A50.wave[4] >> 16;
        D_800E3A50.phaseY += D_800E3A50.wave[5] >> 16;
    }
    ax = D_800E3A50.wave[0] >> 16;
    ay = D_800E3A50.wave[1] >> 16;
    dy = D_800E3A50.wave[3] >> 16;
    dx = D_800E3A50.wave[2] >> 16;
    b = (s16)D_800E3A50.phaseY + dy * 11;
    for (i = 14; i < 17; i++) {
        y = (func_80025114(b) * ay) >> 12;
        b += dy;
        a = (s16)D_800E3A50.phaseX;
        for (j = 0; j < 20; j++) {
            x = (func_80025114(a) * ax) >> 12;
            a += dx;
            p = &D_800E3A50.wavePolys[D_800E3A44][i * 20 + j];
            if (j != 0) {
                p->x0 = p->x2 = (p - 1)->x1 = (p - 1)->x3 = j * 16 + x;
                if (j == 19) {
                    D_800E3A50.wavePolys[D_800E3A44][i * 20 + j].x1 = D_800E3A50.wavePolys[D_800E3A44][i * 20 + j].x3 = 0x141;
                }
            } else {
                D_800E3A50.wavePolys[D_800E3A44][i * 20 + j].x0 = D_800E3A50.wavePolys[D_800E3A44][i * 20 + j].x2 = 0;
            }
            D_800E3A50.wavePolys[D_800E3A44][i * 20 + j].y0 = D_800E3A50.wavePolys[D_800E3A44][i * 20 + j].y1 = D_800E3A50.wavePolys[D_800E3A44][i * 20 + j - 20].y2 = D_800E3A50.wavePolys[D_800E3A44][i * 20 + j - 20].y3 = i * 16 + y - 0x30;
            if (i == 16) {
                D_800E3A50.wavePolys[D_800E3A44][i * 20 + j].y2 = D_800E3A50.wavePolys[D_800E3A44][i * 20 + j].y3 = 0xE0;
            }
            addPrim(&ot[pri], p);
        }
    }
    addPrim(&ot[pri], D_800E3A50.waveCopy[D_800E3A44]);
    b = (s16)D_800E3A50.phaseY;
    for (i = 0; i < 14; i++) {
        y = (func_80025114(b) * ay) >> 12;
        b += dy;
        a = (s16)D_800E3A50.phaseX;
        for (j = 0; j < 20; j++) {
            x = (func_80025114(a) * ax) >> 12;
            a += dx;
            p = &D_800E3A50.wavePolys[D_800E3A44][i * 20 + j];
            if (i != 0) {
                if (i == 13) {
                    D_800E3A50.wavePolys[D_800E3A44][i * 20 + j - 20].y2 = D_800E3A50.wavePolys[D_800E3A44][i * 20 + j - 20].y3 = D_800E3A50.wavePolys[D_800E3A44][i * 20 + j].y0 = D_800E3A50.wavePolys[D_800E3A44][i * 20 + j].y1 = y + 0xF0;
                    y = (func_80025114(b) * ay) >> 12;
                    D_800E3A50.wavePolys[D_800E3A44][i * 20 + j].y2 = D_800E3A50.wavePolys[D_800E3A44][i * 20 + j].y3 = y + 0xF0;
                } else {
                    p->y0 = p->y1 = (p - 20)->y2 = (p - 20)->y3 = i * 16 + 0x20 + y;
                }
            } else {
                D_800E3A50.wavePolys[D_800E3A44][j].y0 = D_800E3A50.wavePolys[D_800E3A44][j].y1 = 0x20;
            }
            if (j != 0) {
                D_800E3A50.wavePolys[D_800E3A44][i * 20 + j].x0 = D_800E3A50.wavePolys[D_800E3A44][i * 20 + j].x2 = D_800E3A50.wavePolys[D_800E3A44][i * 20 + j - 1].x1 = D_800E3A50.wavePolys[D_800E3A44][i * 20 + j - 1].x3 = j * 16 + x;
                if (j == 19) {
                    D_800E3A50.wavePolys[D_800E3A44][i * 20 + j].x1 = D_800E3A50.wavePolys[D_800E3A44][i * 20 + j].x3 = 0x141;
                }
            } else {
                D_800E3A50.wavePolys[D_800E3A44][i * 20 + j].x0 = D_800E3A50.wavePolys[D_800E3A44][i * 20 + j].x2 = 0;
            }
            addPrim(&ot[pri], p);
        }
    }
    for (i = 0; i < 15; i++) {
        addPrim(&ot[pri], &D_800E3A50.waveCopy[D_800E3A44][i + 1]);
    }
    D_800E6240[D_800E3A44][0] = D_800E3A44 * D_800E14C0;
    D_800E6240[D_800E3A44][1] = 0;
    SetDrawOffset(&D_800E6260[D_800E3A44], D_800E6240[D_800E3A44]);
    addPrim(&ot[pri], &D_800E6260[D_800E3A44]);
}

/* Stop the waves and free them. */
void func_800AE748(void) {
    D_800E3A50.waves = 0;
    if (D_800E3A18 != 0) {
        func_8003D504(D_800E3A50.waveCopy[0]);
        func_8003D504(D_800E3A50.waveCopy[1]);
        func_8003D504(D_800E3A50.wavePolys[0]);
        func_8003D504(D_800E3A50.wavePolys[1]);
        D_800E3A18 = 0;
    }
}

/* Height of the plane through three points at p, and its normal. */
void func_800AE7B8(SVECTOR *o, SVECTOR *a, SVECTOR *b, SVECTOR *p, VECTOR *n) {
    VECTOR na, nb, d;

    d.vx = a->vx - o->vx;
    d.vy = a->vy - o->vy;
    d.vz = a->vz - o->vz;
    VectorNormal(&d, &na);
    d.vx = b->vx - o->vx;
    d.vy = b->vy - o->vy;
    d.vz = b->vz - o->vz;
    VectorNormal(&d, &nb);
    OuterProduct12(&na, &nb, n);
    if (n->vy == 0) {
        p->vy = 0;
        return;
    }
    p->vy = o->vy + (-(n->vx * (p->vx - o->vx)) - n->vz * (p->vz - o->vz)) / n->vy;
}

/* Centre of a triangle, 16.16. */
void func_800AE8FC(s32 n, s32 *out) {
    FieldMap *w = &D_800E2508;
    Triangle *t = (Triangle *)(n * 14 + (s32)w->triangles);
    SVECTOR *v = w->vertices;

    out[0] = ((v[t->v[0]].vx + v[t->v[1]].vx + v[t->v[2]].vx) / 3) << 16;
    out[1] = ((v[t->v[0]].vy + v[t->v[1]].vy + v[t->v[2]].vy) / 3) << 16;
    out[2] = ((v[t->v[0]].vz + v[t->v[1]].vz + v[t->v[2]].vz) / 3) << 16;
}

/* Find the floor at x, z. Floors can lie on top of each other: mode 0 takes the n-th from below, mode 1 the first that is not below height n. Returns the triangle or -1. */
s32 func_800AEA18(s32 x, s32 z, SVECTOR *os, VECTOR *ov, s32 k, s32 md) {
    s32 unused[0xC]; /* FAKE: unused stack slot */
    SVECTOR a, b, c;
    s32 f0, f1, f2;
    Triangle *t = D_800E2508.triangles;
    SVECTOR *v = D_800E2508.vertices;
    s32 n = 0;
    s32 i, j, p0, p1, p2;
    s32 p = (x << 16) + z;
    s32 kk;
    FloorHit *h, *g;
    SVECTOR *ps;

    for (i = 0; i < D_800E2508.ntriangles; i++) {
        p0 = (v[t[i].v[0]].vx << 16) + v[t[i].v[0]].vz;
        p1 = (v[t[i].v[1]].vx << 16) + v[t[i].v[1]].vz;
        p2 = (v[t[i].v[2]].vx << 16) + v[t[i].v[2]].vz;
        gte_ldsxy3(p0, p1, p);
        gte_nclip();
        gte_stopz(&f0);
        if (f0 < 0) {
            continue;
        }
        gte_ldsxy3(p1, p2, p);
        gte_nclip();
        gte_stopz(&f1);
        if (f1 < 0) {
            continue;
        }
        gte_ldsxy3(p2, p0, p);
        gte_nclip();
        gte_stopz(&f2);
        if (f2 < 0) {
            continue;
        }
        a.vx = v[t[i].v[0]].vx;
        a.vy = v[t[i].v[0]].vy;
        a.vz = v[t[i].v[0]].vz;
        b.vx = v[t[i].v[1]].vx;
        b.vy = v[t[i].v[1]].vy;
        b.vz = v[t[i].v[1]].vz;
        c.vx = v[t[i].v[2]].vx;
        c.vy = v[t[i].v[2]].vy;
        c.vz = v[t[i].v[2]].vz;
        ps = &D_800E62A8[n].point;
        ps->vx = x;
        ps->vy = 0;
        ps->vz = z;
        func_800AE7B8(&a, &b, &c, ps, &D_800E62A8[n].normal);
        D_800E62A8[n].triangle = i;
        n++;
        if (n >= 8) {
            break;
        }
    }
    kk = k;
    if (kk >= n) {
        kk = 0;
    }
    if (n == 0) {
        func_800B0FD4(os);
        func_800B0FE4(ov);
        return -1;
    }
    for (i = 0; i < n; i++)
        D_800E63A8[i] = &D_800E62A8[i];
    if (n != 1) {
        for (i = 0; i < n; i++) {
            for (j = 0; j < n - 1; j++) {
                h = D_800E63A8[j];
                g = D_800E63A8[j + 1];
                if (h->point.vy < g->point.vy) {
                    D_800E63A8[j + 1] = h;
                    D_800E63A8[j] = g;
                }
            }
        }
    }
    if (md == 0) {
        ov->vx = D_800E63A8[kk]->normal.vx;
        ov->vy = D_800E63A8[kk]->normal.vy;
        ov->vz = D_800E63A8[kk]->normal.vz;
        os->vx = D_800E63A8[kk]->point.vx;
        os->vy = D_800E63A8[kk]->point.vy;
        os->vz = D_800E63A8[kk]->point.vz;
        return D_800E63A8[kk]->triangle;
    } else {
        for (i = 0; i < n; i++) {
            if (kk >= D_800E63A8[i]->point.vy) {
                goto found;
            }
        }
        i = n - 1;
    found:
        ov->vx = D_800E63A8[i]->normal.vx;
        ov->vy = D_800E63A8[i]->normal.vy;
        ov->vz = D_800E63A8[i]->normal.vz;
        os->vx = D_800E63A8[i]->point.vx;
        os->vy = D_800E63A8[i]->point.vy;
        os->vz = D_800E63A8[i]->point.vz;
        return D_800E63A8[i]->triangle;
    }
}

/* Walk the floor mesh from o's triangle along the move d. Returns the new triangle, or -1 with the wall edge in out. */
s32 func_800AEEE0(FieldObject *o, Vec3 *pos, Vec3 *d, SVECTOR *out) {
    s32 tri = o->triangle;
    Triangle *tris = D_800E2508.triangles;
    SVECTOR *vt = D_800E2508.vertices;
    s32 from, cnt, flags, to, last, side, a, b, c;
    u32 at;

    if (tri == -1) {
        return -1;
    }
    cnt = 0;
    flags = (s32)o->w38 & 0x600000;
    to = PACK_XZ((pos->vx + d->vx) >> 16, (pos->vz + d->vz) >> 16);
    from = PACK_XZ(pos->vx >> 16, pos->vz >> 16);
    do {
        last = tri;
        a = PACK_XZ(vt[tris[last].v[0]].vx, vt[tris[last].v[0]].vz);
        b = PACK_XZ(vt[tris[last].v[1]].vx, vt[tris[last].v[1]].vz);
        c = PACK_XZ(vt[tris[last].v[2]].vx, vt[tris[last].v[2]].vz);
        side = (u32)func_80026C64(a, b, to) >> 31;
        if (func_80026C64(b, c, to) < 0) {
            side |= 2;
        }
        if (func_80026C64(c, a, to) < 0) {
            side |= 4;
        }
        switch (side) {
        case 0:
            cnt = 0xFF;
            break;
        case 1:
            tri = tris[tri].next[0];
            break;
        case 2:
            tri = tris[tri].next[1];
            break;
        case 3:
            if (func_80026C64(b, to, from) < 0) {
                tri = tris[tri].next[0];
                side = 1;
            } else {
                tri = tris[tri].next[1];
                side = 2;
            }
            break;
        case 4:
            tri = tris[tri].next[2];
            break;
        case 5:
            if (func_80026C64(a, to, from) < 0) {
                tri = tris[tri].next[2];
                side = 4;
            } else {
                tri = tris[tri].next[0];
                side = 1;
            }
            break;
        case 6:
            if (func_80026C64(c, to, from) < 0) {
                tri = tris[tri].next[1];
                side = 2;
            } else {
                tri = tris[tri].next[2];
                side = 4;
            }
            break;
        case 7:
            tri = -1;
            break;
        }
        at = D_800E2508.grounds[D_800E2508.triangles[tri].ground];
        if (at & flags) {
            tri = -1;
            break;
        }
        if (at & 0x800000) {
            tri = -1;
            break;
        }
        if (tri == -1) {
            break;
        }
    } while (++cnt < 0x40);
    if (tri != -1 && cnt != 0x80) {
        return tri;
    }
    switch (side) {
    case 1:
        out[0].vx = vt[tris[last].v[0]].vx;
        out[0].vy = vt[tris[last].v[0]].vy;
        out[0].vz = vt[tris[last].v[0]].vz;
        out[1].vx = vt[tris[last].v[1]].vx;
        out[1].vy = vt[tris[last].v[1]].vy;
        out[1].vz = vt[tris[last].v[1]].vz;
        break;
    case 2:
        out[0].vx = vt[tris[last].v[1]].vx;
        out[0].vy = vt[tris[last].v[1]].vy;
        out[0].vz = vt[tris[last].v[1]].vz;
        out[1].vx = vt[tris[last].v[2]].vx;
        out[1].vy = vt[tris[last].v[2]].vy;
        out[1].vz = vt[tris[last].v[2]].vz;
        break;
    case 4:
        out[0].vx = vt[tris[last].v[2]].vx;
        out[0].vy = vt[tris[last].v[2]].vy;
        out[0].vz = vt[tris[last].v[2]].vz;
        out[1].vx = vt[tris[last].v[0]].vx;
        out[1].vy = vt[tris[last].v[0]].vy;
        out[1].vz = vt[tris[last].v[0]].vz;
        break;
    }
    return -1;
}

/* Length of a vector. */
s32 func_800AF46C(s32 x, s32 y, s32 z) {
    VECTOR in, out;

    in.vx = x;
    in.vy = y;
    in.vz = z;
    Square0(&in, &out);
    return SquareRoot0(out.vx + out.vy + out.vz);
}

/* The same with two parts. */
s32 func_800AF4B4(s32 x, s32 y) {
    VECTOR in, out;

    in.vx = x;
    in.vy = y;
    in.vz = 0;
    Square0(&in, &out);
    return SquareRoot0(out.vx + out.vy);
}

/* The same with one. */
s32 func_800AF4F4(s32 x) {
    VECTOR in, out;

    in.vx = x;
    Square0(&in, &out);
    return SquareRoot0(out.vx);
}

/* Turn a move so it slides along the wall v[0]-v[1]; returns the new heading. */
s32 func_800AF528(s16 angle, SVECTOR *wall, VECTOR *move) {
    VECTOR d, n;
    s32 len, t, r;
    s16 along, ret;

    r = (0xC00 - angle) & 0xFFF;
    t = -func_80027684(wall[1].vz - wall[0].vz, wall[1].vx - wall[0].vx) & 0xFFF;
    along = t;
    ret = t;
    r = (r + along) & 0xFFF;
    if ((u32)(r - 0x80) > 0xF00) {
        func_800B0FE4(move);
        return along;
    }
    if (r < 0x800) {
        t += 0x800;
        ret = t & 0xFFF;
        d.vx = wall[0].vx - wall[1].vx;
        d.vy = 0;
        d.vz = wall[0].vz - wall[1].vz;
    } else {
        d.vx = wall[1].vx - wall[0].vx;
        d.vy = 0;
        d.vz = wall[1].vz - wall[0].vz;
    }
    VectorNormal(&d, &n);
    len = func_800AF4B4(move->vx / 4096, move->vz / 4096);
    move->vx = n.vx * len;
    move->vy = 0;
    move->vz = n.vz * len;
    return ret;
}

/* Try to move an object. A wall makes it slide along; on a slope the way over the ground stays as long as on a plane. -1: it cannot move. */
s32 func_800AF694(FieldObject *p, s32 angle, s32 object) {
    VECTOR d, w;
    SVECTOR sv;
    VECTOR v, n;
    s16 res = angle;
    VECTOR *wp = &w;
    s32 r, k, m;
    s32 ang = (s16)angle;
    SVECTOR *vt;
    Triangle *t;

    k = ang - 0x200;
    k &= 0xFFF;
    d.vx = p->move.vx + (func_80025114(k) << 7);
    d.vz = p->move.vz - (func_80025044(k) << 7);
    if (func_800AEEE0(p, (Vec3 *)&p->x, (Vec3 *)&d, (SVECTOR *)&w) == -1) {
        goto hit;
    }
    k = ang + 0x200;
    k &= 0xFFF;
    d.vx = p->move.vx + (func_80025114(k) << 7);
    d.vz = p->move.vz - (func_80025044(k) << 7);
    if (func_800AEEE0(p, (Vec3 *)&p->x, (Vec3 *)&d, (SVECTOR *)&w) == -1) {
        goto hit;
    }
    do {
        k = angle & 0xFFF;
    } while (0);
    d.vx = p->move.vx + (func_80025114(k) << 7);
    d.vz = p->move.vz - (func_80025044(k) << 7);
    if (func_800AEEE0(p, (Vec3 *)&p->x, (Vec3 *)&d, (SVECTOR *)&w) == -1) {
    hit:
        d.vx = p->move.vx;
        d.vy = p->move.vy;
        d.vz = p->move.vz;
        res = func_800AF528(ang, (SVECTOR *)wp, &d);
    } else {
        d.vx = p->move.vx;
        d.vy = p->move.vy;
        d.vz = p->move.vz;
    }
    if (d.vx == 0 && d.vy == 0 && d.vz == 0) {
        return -1;
    }
    r = func_800AEEE0(p, (Vec3 *)&p->x, (Vec3 *)&d, (SVECTOR *)&w);
    if (r == -1) {
        return -1;
    }
    sv.vx = (p->x.w + d.vx) >> 16;
    sv.vy = 0;
    sv.vz = (p->z.w + d.vz) >> 16;
    t = D_800E2508.triangles;
    vt = D_800E2508.vertices;
    func_800AE7B8(&vt[t[r].v[0]], &vt[t[r].v[1]], &vt[t[r].v[2]], &sv, &p->normal);
    v.vx = -d.vx / 256;
    v.vy = ((sv.vy << 16) - p->y.w) / 256;
    v.vz = -d.vz / 256;
    VectorNormal(&v, &n);
    m = func_800AF4B4(d.vx / 4096, d.vz / 4096);
    d.vx = -(m * n.vx);
    d.vy = m * n.vy;
    d.vz = -(m * n.vz);
    r = func_800AEEE0(p, (Vec3 *)&p->x, (Vec3 *)&d, (SVECTOR *)&w);
    if (r == -1) {
        return -1;
    }
    sv.vx = (p->x.w + d.vx) >> 16;
    sv.vy = 0;
    sv.vz = (p->z.w + d.vz) >> 16;
    func_800AE7B8(&vt[t[r].v[0]], &vt[t[r].v[1]], &vt[t[r].v[2]], &sv, &p->normal);
    p->move.vx = d.vx;
    p->move.vz = d.vz;
    p->move.vy = (sv.vy << 16) - p->y.w;
    p->nextTriangle = r;
    if (!((s32)p->ground & 0x800) && !p->w270.bit.toTrail) {
        do {
            p->angle = res;
        } while (0);
    }
    return 0;
}

/* Start a particle on the ground: a ripple or dust. */
void func_800AFAF8(s32 x, s32 y, s32 z, s32 angle, Resource *kind) {
    if (D_800E5048 == 0) {
        Particle *p = func_80034024(func_80041F6C(kind));

        if (p != 0) {
            p->x = x << 16;
            p->y = y << 16;
            p->z = z << 16;
            p->h60 = -angle;
        }
    }
}

/* 0: the player may do something now. */
s32 func_800AFB84(void) {
    u32 x = D_800E411C;

    if (!((x >> 19) & 1) && ((x >> 1) & 1)) {
        return -1;
    }
    if (D_800724FC != -1) {
        return -1;
    }
    return 0;
}

/* Set a character back to its starting state. */
void func_800AFBD0(s32 i, s32 keep) {
    Vec3 v;
    s32 j;

    func_800AD53C(&D_800E2508.floors[i].shadow);
    D_800E2508.objects[i].w38 = 0x4000;
    if (!keep) {
        D_800E2508.objects[i].ground = 0;
        func_800AE8FC(0, (s32 *)&v);
        D_800E2508.objects[i].x.w = v.vx;
        D_800E2508.objects[i].y.w = v.vy;
        D_800E2508.objects[i].z.w = v.vz;
        func_800B0FE4(&D_800E2508.objects[i].move);
        func_800B0FD4(&D_800E2508.objects[i].rot);
        D_800E2508.objects[i].normal.vx = 0x1000;
        D_800E2508.objects[i].normal.vy = 0x1000;
        D_800E2508.objects[i].normal.vz = 0x1000;
        D_800E2508.objects[i].angle = 0;
        D_800E2508.objects[i].hFC = 0;
        D_800E2508.objects[i].hF8 = 0x8000;
    }
    func_800A735C(&D_800E2508.objects[i].m);
    func_800A735C(&D_800E2508.floors[i].lean);
    D_800E2508.objects[i].scale.vx = 0x200;
    D_800E2508.objects[i].scale.vy = 0x200;
    D_800E2508.objects[i].scale.vz = 0x200;
    func_800B0FD4(&D_800E2508.objects[i].handPos);
    func_800B0FD4(&D_800E2508.objects[i].handRot);
    D_800E2508.objects[i].stepSounds[0] = D_800E2508.objects[i].stepSounds[1] = 0xFF;
    D_800E2508.objects[i].waitMotion = 4;
    D_800E2508.objects[i].headEase = 0xE00;
    D_800E2508.objects[i].speed = 0x50;
    D_800E2508.objects[i].turnMotionA = 6;
    D_800E2508.objects[i].turnMotionB = 7;
    D_800E2508.objects[i].walkMotion = 3;
    D_800E2508.objects[i].runMotion = 2;
    D_800E2508.objects[i].idleMotion = 4;
    D_800E2508.objects[i].standMotion = 1;
    D_800E2508.objects[i].motion = -1;
    D_800E2508.objects[i].fallMotion = 0;
    D_800E2508.objects[i].climbMotionA = 5;
    D_800E2508.objects[i].climbMotionB = 3;
    D_800E2508.objects[i].hE8 = -1;
    D_800E2508.objects[i].w270.bit.leanNow = D_800E2508.objects[i].w270.bit.noDust = 1;
    D_800E2508.objects[i].w274.bit.b0 = D_800E2508.objects[i].ripples = D_800E2508.objects[i].wait = D_800E2508.objects[i].h248 = D_800E2508.objects[i].h24A = D_800E2508.objects[i].dy = D_800E2508.objects[i].surface = D_800E2508.objects[i].lastTime = D_800E2508.objects[i].surfaceAxis = D_800E2508.objects[i].depth = D_800E2508.objects[i].pc = D_800E2508.objects[i].slot = 0;
    D_800E2508.objects[i].w270.bit.ownLight = D_800E2508.objects[i].w270.bit.b30 = D_800E2508.objects[i].w270.bit.b27 = D_800E2508.objects[i].w270.bit.hasSteps = D_800E2508.objects[i].w270.bit.holdsLeader = D_800E2508.objects[i].w270.bit.running = D_800E2508.objects[i].w270.bit.strolls = D_800E2508.objects[i].w270.bit.upright = D_800E2508.objects[i].w274.bit.hidden = D_800E2508.objects[i].w274.bit.b10 = D_800E2508.objects[i].w274.bit.everyFrame = D_800E2508.objects[i].w274.bit.newMotion = D_800E2508.objects[i].w270.bit.b7 = D_800E2508.objects[i].w270.bit.actor2Hidden = D_800E2508.objects[i].w270.bit.split = D_800E2508.objects[i].w270.bit.ownModel2 = D_800E2508.objects[i].w270.bit.noRipples = D_800E2508.objects[i].w270.bit.leans = D_800E2508.objects[i].w270.bit.alwaysDrawn = D_800E2508.objects[i].w270.bit.backwards = D_800E2508.objects[i].w270.bit.hasMotionFile = D_800E2508.objects[i].w270.bit.b20 = D_800E2508.objects[i].w270.bit.turns = D_800E2508.objects[i].w270.bit.turnStart = D_800E2508.objects[i].w270.bit.turning = D_800E2508.objects[i].w270.bit.b6 = D_800E2508.objects[i].ncalls = D_800E2508.objects[i].b26D = 0;
    D_800E2508.objects[i].model = 0;
    D_800E2508.objects[i].w270.bit.strollSide = rand();
    D_800E2508.objects[i].w270.bit.steers = D_800E2508.objects[i].w270.bit.toTrail = D_800E2508.objects[i].w270.bit.onTrail = 0;
    D_800E2508.objects[i].w270.bit.b19 = 0;
    D_800E2508.objects[i].w270.bit.pushable = 0;
    D_800E2508.objects[i].lastMotion = -1;
    D_800E2508.objects[i].height = 0x12C;
    D_800E2508.objects[i].radius = D_800E2508.objects[i].width = D_800E2508.objects[i].length = 0x26;
    D_800E2508.objects[i].bumped = 0;
    D_800E2508.objects[i].idleWait = (rand() & 0xFF) + 0xFF;
    D_800E2508.objects[i].idleLeft = (rand() & 0xFF) + 0xFF;
    D_800E2508.objects[i].motionSpeed = 0x1000;
    D_800E2508.objects[i].oldTurnSpeed = D_800E2508.objects[i].turnSpeed = D_800E2508.objects[i].steer = 0x80;
    D_800E2508.objects[i].r = D_800E2508.objects[i].g = D_800E2508.objects[i].b = 0x80;
    D_800E2508.objects[i].color[0] = D_800E2508.objects[i].color[1] = D_800E2508.objects[i].color[2] = D_800E2508.objects[i].light[0] = D_800E2508.objects[i].light[1] = D_800E2508.objects[i].light[2] = 0x80;
    D_800E2508.objects[i].shadowColor = 0x40;
    D_800E2508.objects[i].character = D_800E2508.objects[i].speaker = -1;
    for (j = 0; j < 8; j++) {
        D_800E2508.objects[i].scripts[j].wait = D_800E2508.objects[i].scripts[j].callState = D_800E2508.objects[i].scripts[j].awaited = D_800E2508.objects[i].scripts[j].keepAngle = 0;
        D_800E2508.objects[i].scripts[j].priority = 0xF;
        D_800E2508.objects[i].scripts[j].left = -1;
        D_800E2508.objects[i].scripts[j].pc = 0xFFFF;
        D_800E2508.objects[i].scripts[j].entry = 0xFF;
        D_800E2508.objects[i].scripts[j].calledSlot = 0;
    }
    D_800E2508.objects[i].actor = 0;
    D_800E2508.objects[i].actor2 = 0;
    D_800E2508.objects[i].windowX = D_800E2508.objects[i].windowY = D_800E2508.objects[i].windowColumns = D_800E2508.objects[i].windowRows = D_800E2508.objects[i].windowFlags = D_800E2508.objects[i].holder = 0;
    D_800E2508.objects[i].strollTime = (rand() & 0x1F) + 0x20;
    func_800B035C(i, D_800E2508.objects[i].width, D_800E2508.objects[i].length, D_800E2508.objects[i].hFC);
}

/* Memory for the objects of the area. */
void func_800B02B0(void) {
    s32 i;

    D_800E2508.objects = func_8003D8F4(D_800E2508.nobjects * sizeof(FieldObject), 0, 2);
    D_800E2508.floors = func_8003D8F4(D_800E2508.nobjects * sizeof(ObjectFloor), 0, 2);
    for (i = 0; i < D_800E2508.nobjects; i++) {
        func_800AFBD0(i, 0);
        func_800B06E0(i, 0);
    }
}

/* Work out the corners of an object that is a box, turned by its angle. */
void func_800B035C(s32 object, s32 width, s32 length, s32 angle) {
    SVECTOR v[8];
    VECTOR r;
    MATRIX m;
    s32 flg, i, x, z;

    v[0].vx = 0;
    v[0].vy = angle + 0x400;
    v[0].vz = 0;
    RotMatrix_gte(&v[0], &m);
    m.t[0] = m.t[1] = m.t[2] = 0;
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    v[0].vx = -width;
    v[0].vy = 0;
    v[0].vz = length;
    v[1].vx = width;
    v[1].vy = 0;
    v[1].vz = length;
    v[2].vx = width;
    v[2].vy = 0;
    v[2].vz = -length;
    v[3].vx = -width;
    v[3].vy = 0;
    v[3].vz = -length;
    width += 0x20;
    length += 0x20;
    v[4].vx = -width;
    v[4].vy = 0;
    v[4].vz = length;
    v[5].vx = width;
    v[5].vy = 0;
    v[5].vz = length;
    v[6].vx = width;
    v[6].vy = 0;
    v[6].vz = -length;
    v[7].vx = -width;
    v[7].vy = 0;
    v[7].vz = -length;
    x = (D_800E2508.objects[object].x.w + D_800E2508.objects[object].move.vx) >> 16;
    z = (D_800E2508.objects[object].z.w + D_800E2508.objects[object].move.vz) >> 16;
    for (i = 0; i < 8; i++) {
        gte_ldv0(&v[i]);
        gte_rt();
        gte_stlvnl(&r);
        gte_stflg(&flg);
        r.vx += x;
        r.vz += z;
        D_800E2508.objects[object].corners[i] = (r.vz << 16) + r.vx;
    }
}

/* Height of the first floor at x, z that is not below y. */
s32 func_800B051C(s32 x, s32 z, s32 y, VECTOR *normal) {
    SVECTOR point;

    func_800AEA18(x, z, &point, normal, y, 1);
    return point.vy;
}

/* Height of floor n at x, z. */
s32 func_800B054C(s32 x, s32 z, s32 n) {
    SVECTOR point;
    VECTOR normal;

    func_800AEA18(x, z, &point, &normal, n, 0);
    return point.vy;
}

/* Find the floor triangle under actor n; returns its height. */
s32 func_800B057C(s32 object, s32 n) {
    SVECTOR point;

    D_800E2508.objects[object].triangle = func_800AEA18((D_800E2508.objects[object].x.w + D_800E2508.objects[object].move.vx) >> 16, (D_800E2508.objects[object].z.w + D_800E2508.objects[object].move.vz) >> 16, &point, &D_800E2508.objects[object].normal, n, 0);
    if (D_800E2508.objects[object].triangle == -1) {
        D_800E2508.objects[object].triangle = D_800E2508.objects[object].normal.vx = D_800E2508.objects[object].normal.vz = 0;
        D_800E2508.objects[object].normal.vy = 0x1000;
        D_800E2508.objects[object].w38 |= 0x40000;
    } else {
        D_800E2508.objects[object].w38 &= ~0x40000;
    }
    D_800E2508.objects[object].ground = D_800E2508.grounds[D_800E2508.triangles[D_800E2508.objects[object].triangle].ground];
    return point.vy << 16;
}

/* Put an object on the floor. */
void func_800B06E0(s32 object, s32 n) {
    D_800E257C[object].y.w = func_800B057C(object, n);
}

/* Free all objects. */
void func_800B0728(void) {
    s32 i;

    for (i = 0; i < D_800E2508.nobjects; i++) {
        if (!(D_800E2508.objects[i].w38 & 0x4000)) {
            if ((D_800E2508.objects[i].w270.w >> 12) & 1) {
                actorClearMoreMotions(D_800E2508.objects[i].actor);
            }
            actorFree(D_800E2508.objects[i].actor);
            if ((D_800E2508.objects[i].w270.w >> 11) & 1) {
                if ((D_800E2508.objects[i].w270.w >> 12) & 1) {
                    actorClearMoreMotions(D_800E2508.objects[i].actor2);
                }
                actorFree(D_800E2508.objects[i].actor2);
            }
            if ((D_800E2508.objects[i].w270.w >> 12) & 1) {
                func_8003D504(D_800E2508.objects[i].motionFile);
            }
        }
    }
    func_8003D504(D_800E2508.objects);
    func_8003D504(D_800E2508.floors);
}

/* Speed to turn from one angle to another in some frames. -1: it is less than 28 degrees. */
s32 func_800B0888(s32 from, s32 to, s32 frames, s16 *speed) {
    s32 d;
    s32 t = (from - to) & 0xFFF;

    if (t < 0x800) {
        d = t;
    } else {
        d = (to - from) & 0xFFF;
    }
    *speed = d / frames;
    if (d < 0x140) {
        return -1;
    }
    return 1;
}

/* Turn an angle by one step the shorter way. */
s32 func_800B08D0(s32 from, s32 to, s32 step) {
    if (((from - to) & 0xFFF) < 0x800) {
        from -= step;
        if (((from - to) & 0xFFF) >= 0x800) {
            from = to;
        }
    } else {
        from += step;
        if (((from - to) & 0xFFF) < 0x801) {
            from = to;
        }
    }
    return from & 0xFFF;
}

/* Go one step from a number towards another. */
s32 func_800B0928(s32 from, s32 to, s32 step) {
    if (from == to) {
        return from;
    }
    if (from < to) {
        from += step;
        if (to < from) {
            from = to;
        }
    } else {
        from -= step;
        if (from < to) {
            from = to;
        }
    }
    return from;
}

/* Draw the shadows, as they lie on the floor. They vanish on water and ladders. */
void func_800B0968(u32 *ot) {
    VECTOR nx, nz, up, tv;
    MATRIX m, m2;
    s32 otz, z, i;
    FieldObject *c, *e;
    ObjectFloor *q;

    up.vx = 0;
    up.vy = 0;
    up.vz = 0x1000;
    for (i = 0; i < D_800E2508.nobjects; i++) {
        c = (FieldObject *)(i * sizeof(FieldObject) + (u32)D_800E2508.objects) /* FAKE: &D_800E2508.objects[i] */;
        if (!(c->w38 & 0x10C420)) {
            e = &D_800E2508.objects[i];
            q = &D_800E2508.floors[i];
            if (!(c->ground & 0x6E000)) {
                c->shadowColor = func_800B0928(c->shadowColor, (c->r + c->g + c->b) / 6, 4);
            } else {
                c->shadowColor = func_800B0928(c->shadowColor, 0, 4);
            }
            D_800E2508.floors[i].shadow.poly[D_800E3A44].r0 = D_800E2508.floors[i].shadow.poly[D_800E3A44].g0 = D_800E2508.floors[i].shadow.poly[D_800E3A44].b0 = e->shadowColor;
            gte_ldopv1(&up);
            gte_ldopv2(&e->normal);
            gte_op12();
            gte_stlvnl(&tv);
            VectorNormal(&tv, &nz);
            gte_ldopv1(&nz);
            gte_ldopv2(&e->normal);
            gte_op12();
            gte_stlvnl(&tv);
            VectorNormal(&tv, &nx);
            m.m[0][0] = nz.vx;
            m.m[0][1] = nz.vy;
            m.m[0][2] = nz.vz;
            m.m[1][0] = e->normal.vx;
            m.m[1][1] = e->normal.vy;
            m.m[1][2] = e->normal.vz;
            m.m[2][0] = nx.vx;
            m.m[2][1] = nx.vy;
            m.m[2][2] = nx.vz;
            m.t[0] = e->x.h.hi;
            m.t[1] = e->shadowY;
            m.t[2] = e->z.h.hi;
            gte_SetRotMatrix(&D_800E253C);
            gte_ldclmv(&m.m[0][0]);
            gte_rtir();
            gte_stclmv(&m2.m[0][0]);
            gte_ldclmv(&m.m[0][1]);
            gte_rtir();
            gte_stclmv(&m2.m[0][1]);
            gte_ldclmv(&m.m[0][2]);
            gte_rtir();
            gte_stclmv(&m2.m[0][2]);
            gte_SetTransMatrix(&D_800E253C);
            gte_ldlv0(&m.t[0]);
            gte_rt();
            gte_stlvnl(&m2.t[0]);
            ScaleMatrix(&m2, &D_800E2508.objects[i].scale);
            gte_SetRotMatrix(&m2);
            gte_SetTransMatrix(&m2);
            gte_ldv3(&q->shadow.v[0], &q->shadow.v[1], &q->shadow.v[2]);
            gte_rtpt();
            gte_ldv0(&q->shadow.v[3]);
            gte_stsxy3(&q->shadow.poly[D_800E3A44].x0, &q->shadow.poly[D_800E3A44].x1, &q->shadow.poly[D_800E3A44].x2);
            gte_stszotz(&otz);
            gte_rtps();
            gte_stsxy(&q->shadow.poly[D_800E3A44].x3);
            otz >>= D_800A1204;
            if (!D_800E5048) {
                ((OT_TAG *)&q->shadow.poly[D_800E3A44])->addr = ((OT_TAG *)(D_800E2508.objects[i].depth * 4 + ((u32)ot + otz * 4)))->addr;
                ((OT_TAG *)(D_800E2508.objects[i].depth * 4 + ((u32)ot + otz * 4)))->addr = (u32)&q->shadow.poly[D_800E3A44];
            }
        } else {
            c->shadowColor = 0;
        }
    }
}

/* For the developers: the frame around an object. */
void func_800B0F1C(s16 x0, s16 x1, s32 y0, s32 y1) {
    TilePair *r;
    s32 a = x0 + D_800E39E4[0];
    s32 b = x1 + D_800E39E4[0];
    s32 c = (y0 >> 16) + D_800E39E4[1];
    s32 d = (y1 >> 16) + D_800E39E4[1];
    s32 w;

    if (a < b) {
        r = &D_800E63E8;
        w = b - a;
        r->p[0].x0 = a;
        r->p[0].w = w;
        r->p[1].x0 = a;
    } else {
        r = &D_800E63E8;
        w = a - b;
        r->p[0].x0 = b;
        r->p[0].w = w;
        r->p[1].x0 = b;
    }
    r->p[1].w = w;
    if (c < d) {
        r = &D_800E63E8;
        w = d - c;
        r->p[0].y0 = c;
        r->p[0].h = w;
        r->p[1].y0 = c;
        r->p[1].h = w;
    } else {
        r = &D_800E63E8;
        w = c - d;
        r->p[0].y0 = d;
        r->p[0].h = w;
        r->p[1].y0 = d;
        r->p[1].h = w;
    }
}

void func_800B0FD4(SVECTOR *v) {
    v->vx = 0;
    v->vy = 0;
    v->vz = 0;
}

void func_800B0FE4(VECTOR *v) {
    v->vx = 0;
    v->vy = 0;
    v->vz = 0;
}

/* Which objects are on the screen (the others are not drawn), and the light that the floor gives them. */
void func_800B0FF4(void) {
    MATRIX m2, m;
    SVECTOR v[4];
    SVECTOR s;
    DVECTOR xy[4];
    s32 i, x0, x1;

    func_800B0FD4(&v[0]);
    func_800B0FD4(&v[1]);
    func_800B0FD4(&v[2]);
    func_800B0FD4(&v[3]);
    for (i = 0; i < D_800E2508.nobjects; i++) {
        D_800E2508.objects[i].w38 &= 0xFFFF7FFF;
        if (D_800E2508.objects[i].w38 & 0x4020) {
            continue;
        }
        if ((D_800E2508.objects[i].w270.bit.alwaysDrawn != 1 && D_800E41D6 == 0) || ((D_800E2508.objects[i].w270.w >> 24) & 1)) {
            m.t[0] = D_800E2508.objects[i].x.h.hi;
            m.t[1] = D_800E2508.objects[i].y.h.hi + D_800E2508.objects[i].dy;
            m.t[2] = D_800E2508.objects[i].z.h.hi;
            s.vx = D_800E2508.objects[i].rot.vx;
            s.vy = 0;
            s.vz = D_800E2508.objects[i].rot.vz;
            RotMatrix_gte(&s, &m);
            ScaleMatrix(&m, &D_800E2508.objects[i].scale);
            gte_SetRotMatrix(&D_800E253C);
            gte_ldclmv(&m.m[0][0]);
            gte_rtir();
            gte_stclmv(&m2.m[0][0]);
            gte_ldclmv(&m.m[0][1]);
            gte_rtir();
            gte_stclmv(&m2.m[0][1]);
            gte_ldclmv(&m.m[0][2]);
            gte_rtir();
            gte_stclmv(&m2.m[0][2]);
            gte_SetTransMatrix(&D_800E253C);
            gte_ldlv0(&m.t[0]);
            gte_rt();
            gte_stlvnl(&m2.t[0]);
            gte_SetRotMatrix(&m2);
            gte_SetTransMatrix(&m2);
            v[0].vx = v[2].vz = -(D_800E2508.objects[i].modelWidth / 2);
            v[1].vx = v[3].vz = D_800E2508.objects[i].modelWidth / 2;
            v[3].vy = -D_800E2508.objects[i].modelHeight;
            gte_ldv3(&v[0], &v[1], &v[2]);
            gte_rtpt();
            gte_stsxy3(&xy[0], &xy[1], &xy[2]);
            gte_ldv0(&v[3]);
            gte_rtps();
            gte_stsxy(&xy[3]);
            if (D_8006B3F4 && D_800E39B8 == i) {
                ((void (*)(s32, s32, s32, s32))func_800B0F1C)(/* FAKE: declared like this here */ *(s32 *)&xy[0], *(s32 *)&xy[1], *(s32 *)&xy[2], *(s32 *)&xy[3]);
            }
            x0 = xy[0].vx;
            x1 = xy[1].vx;
            D_800E2508.objects[i].screenX = (x0 + D_800E39E4[0] + (x1 + D_800E39E4[0])) / 2;
            if (x0 + D_800E39E4[0] > 320 || x1 + D_800E39E4[0] < 0 || xy[2].vy + D_800E39E4[1] < 0 || xy[3].vy + D_800E39E4[1] > 224) {
                goto hide;
            }
        }
        D_800E2508.objects[i].color[0] = func_800B0928(D_800E2508.objects[i].color[0], D_800E2508.objects[i].light[0], 16);
        D_800E2508.objects[i].color[1] = func_800B0928(D_800E2508.objects[i].color[1], D_800E2508.objects[i].light[1], 16);
        D_800E2508.objects[i].color[2] = func_800B0928(D_800E2508.objects[i].color[2], D_800E2508.objects[i].light[2], 16);
        if ((s32)D_800E2508.objects[i].w270.w < 0) {
            D_800E2508.objects[i].light[0] = D_800E2508.objects[i].light[1] = D_800E2508.objects[i].light[2] = 128;
        } else {
            D_800E2508.objects[i].light[0] = D_800E3A50.light[(s32)D_800E2508.objects[i].ground & 0xF].r;
            D_800E2508.objects[i].light[1] = D_800E3A50.light[(s32)D_800E2508.objects[i].ground & 0xF].g;
            D_800E2508.objects[i].light[2] = D_800E3A50.light[(s32)D_800E2508.objects[i].ground & 0xF].b;
        }
        D_800E2508.objects[i].actor->color.r = (D_800E2508.objects[i].color[0] * D_800E2508.objects[i].r) / 128;
        D_800E2508.objects[i].actor->color.g = (D_800E2508.objects[i].color[1] * D_800E2508.objects[i].g) / 128;
        D_800E2508.objects[i].actor->color.b = (D_800E2508.objects[i].color[2] * D_800E2508.objects[i].b) / 128;
        continue;
    hide:
        if (!(D_800E2508.objects[i].w38 & 0x400000) && !(D_800E2508.objects[i].w270.b[3] & 1)) {
            D_800E2508.objects[i].w38 |= 0x8000;
        }
    }
    D_800E63DC++;
}

/* Per frame: work out the motions; not of what is in a hand. */
void func_800B16B0(void) {
    s32 i;

    for (i = 0; i < D_800E2508.nobjects; i++) {
        if (!((s32)D_800E2508.objects[i].w38 & 0x83C020)) {
            actorBoneMatrices(D_800E2508.objects[i].actor);
            if ((D_800E2508.objects[i].w270.w >> 11) & 1) {
                actorBoneMatrices(D_800E2508.objects[i].actor2);
            }
        }
    }
}

/* ... of what is in a hand. */
void func_800B176C(void) {
    s32 i;

    for (i = 0; i < D_800E2508.nobjects; i++) {
        s32 f = D_800E2508.objects[i].w38;

        if (!(f & 0x3C020)) {
            if (f & 0x800000) {
                actorBoneMatrices(D_800E2508.objects[i].actor);
                if ((D_800E2508.objects[i].w270.w >> 11) & 1) {
                    actorBoneMatrices(D_800E2508.objects[i].actor2);
                }
            }
        }
    }
}

/* ... and the bones. */
void func_800B1834(void) {
    s32 i;

    for (i = 0; i < D_800E2508.nobjects; i++) {
        if (!((s32)D_800E2508.objects[i].w38 & 0x81C020)) {
            D_800A1258 = (MATRIX *)&D_800E2508.objects[i];
            actorWorldMatrices(D_800E2508.objects[i].actor);
            if ((D_800E2508.objects[i].w270.w >> 11) & 1) {
                actorWorldMatrices(D_800E2508.objects[i].actor2);
            }
        }
    }
}

/* ... of what is in a hand. */
void func_800B18F0(void) {
    s32 i;

    for (i = 0; i < D_800E2508.nobjects; i++) {
        s32 f = D_800E2508.objects[i].w38;

        if (!(f & 0x1C020)) {
            if (f & 0x800000) {
                D_800A1258 = (MATRIX *)&D_800E2508.objects[i];
                actorWorldMatrices(D_800E2508.objects[i].actor);
                if ((D_800E2508.objects[i].w270.w >> 11) & 1) {
                    actorWorldMatrices(D_800E2508.objects[i].actor2);
                }
            }
        }
    }
}

/* Put things into the hands that hold them. */
void func_800B19B8(void) {
    MATRIX m, m2;
    VECTOR v;
    SVECTOR s, *ps;
    MATRIX *pm;
    s32 i, t0, t1, t2;

    for (i = 0; i < D_800E2508.nobjects; i++) {
        if (D_800E2508.objects[i].w38 & 0x1C020) {
            continue;
        }
        if (!(D_800E2508.objects[i].w38 & 0x800000)) {
            continue;
        }
        RotMatrix_gte(&D_800E2508.objects[i].handRot, &m);
        actorGetPoint(D_800E2508.objects[D_800E2508.objects[i].holder].actor, D_800E2508.objects[i].bone, (s32 *)&ps, &pm);
        m.t[0] = ps->vx + D_800E2508.objects[i].handPos.vx;
        m.t[1] = ps->vy + D_800E2508.objects[i].handPos.vy;
        m.t[2] = ps->vz + D_800E2508.objects[i].handPos.vz;
        gte_SetRotMatrix(pm);
        gte_ldclmv(&m.m[0][0]);
        gte_rtir();
        gte_stclmv(&m2.m[0][0]);
        gte_ldclmv(&m.m[0][1]);
        gte_rtir();
        gte_stclmv(&m2.m[0][1]);
        gte_ldclmv(&m.m[0][2]);
        gte_rtir();
        gte_stclmv(&m2.m[0][2]);
        gte_SetTransMatrix(pm);
        gte_ldlv0(&m.t[0]);
        gte_rt();
        gte_stlvnl(&m2.t[0]);
        D_800E2508.objects[i].m = m2;
        v.vx = m2.t[0] << 12;
        v.vy = m2.t[1] << 12;
        v.vz = m2.t[2] << 12;
        func_800B0FD4(&s);
        actorSetPos(D_800E2508.objects[i].actor, &v);
        actorSetRot(D_800E2508.objects[i].actor, &s);
        t0 = D_800E2508.objects[i].scale.vx << 3;
        s.vx = t0;
        t1 = D_800E2508.objects[i].scale.vy << 3;
        s.vy = t1;
        t2 = D_800E2508.objects[i].scale.vz << 3;
        s.vz = t2;
        D_800E2508.objects[i].actor->scale.vx = s.vx;
        D_800E2508.objects[i].actor->scale.vy = s.vy;
        D_800E2508.objects[i].actor->scale.vz = s.vz;
        if ((D_800E2508.objects[i].w270.w >> 11) & 1) {
            switch (D_800E2508.objects[i].surfaceAxis) {
            case 4:
                v.vx = (D_800E2508.objects[i].surface - D_800E2508.objects[i].x.h.hi) << 12;
                break;
            case 16:
                v.vz = (D_800E2508.objects[i].surface - D_800E2508.objects[i].z.h.hi) << 12;
                break;
            case 8:
                v.vy = (D_800E2508.objects[i].surface - D_800E2508.objects[i].y.h.hi) << 12;
                break;
            }
            actorSetPos(D_800E2508.objects[i].actor2, &v);
            actorSetRot(D_800E2508.objects[i].actor2, &s);
            D_800E2508.objects[i].actor2->scale.vx = D_800E2508.objects[i].scale.vx;
            D_800E2508.objects[i].actor2->scale.vy = D_800E2508.objects[i].scale.vy;
            D_800E2508.objects[i].actor2->scale.vz = D_800E2508.objects[i].scale.vz;
        }
    }
}

/* Place all objects. Some lean with the floor, slowly. */
void func_800B1E7C(void) {
    MATRIX m2, m, m3;
    VECTOR v;
    SVECTOR s, s1;
    VECTOR up, a, cr;
    VECTOR vec[3];
    VECTOR cr2, nn;
    MATRIX m4;
    s32 i, j, k, r, best, idx;
    FieldObject *e;

    for (i = 0; i < D_800E2508.nobjects; i++) {
        e = (FieldObject *)(i * sizeof(FieldObject) + (u32)D_800E2508.objects) /* FAKE: &D_800E2508.objects[i] */;
        if (e->w38 & 0x81C020) {
            continue;
        }
        m3.t[0] = m3.t[1] = m3.t[2] = 0;
        m.t[0] = m.t[1] = m.t[2] = 0;
        m2.t[0] = m2.t[1] = m2.t[2] = 0;
        if (!e->w270.bit.upright) {
            if (e->w270.bit.leans == 1 || BIT_OF(D_800E411C, 7) == 1) {
                up.vx = 0;
                up.vy = 0;
                up.vz = 0x1000;
                gte_ldopv1(&up);
                gte_ldopv2(&e->normal);
                gte_op12();
                gte_stlvnl(&cr);
                VectorNormal(&cr, &a);
                gte_ldopv1(&a);
                gte_ldopv2(&e->normal);
                gte_op12();
                gte_stlvnl(&cr);
                VectorNormal(&cr, &up);
                m3.m[0][0] = a.vx;
                m3.m[0][1] = a.vy;
                m3.m[0][2] = a.vz;
                m3.m[1][0] = e->normal.vx;
                m3.m[1][1] = e->normal.vy;
                m3.m[1][2] = e->normal.vz;
                m3.m[2][0] = up.vx;
                m3.m[2][1] = up.vy;
                m3.m[2][2] = up.vz;
                MatrixNormal(&m3, &m);
                if (D_800E41D6 == 0 && !D_800E2508.objects[i].w270.bit.leanNow) {
                    for (j = 0; j < 3; j++) {
                        for (k = 0; k < 3; k++) {
                            m.m[j][k] = func_800B0928(D_800E2508.floors[i].lean.m[j][k], m.m[j][k], 0xAA);
                        }
                    }
                }
                {
                    FieldObject *f = (FieldObject *)(i * sizeof(FieldObject) + (u32)D_800E2508.objects) /* FAKE: &D_800E2508.objects[i] */;

                    f->w270.bit.leanNow = 0;
                    D_800E2508.floors[i].lean = m;
                    for (j = 0; j < 3; j++) {
                        vec[j].vx = m.m[j][0];
                        vec[j].vy = m.m[j][1];
                        vec[j].vz = m.m[j][2];
                    }
                }
                best = -1;
                idx = -1;
                OuterProduct12(&vec[0], &vec[1], &cr2);
                r = VectorNormal(&cr2, &nn);
                if (r > best) {
                    best = r;
                    idx = 2;
                }
                OuterProduct12(&vec[1], &vec[2], &cr2);
                r = VectorNormal(&cr2, &nn);
                if (r > best) {
                    best = r;
                    idx = 0;
                }
                OuterProduct12(&vec[0], &vec[2], &cr2);
                if (VectorNormal(&cr2, &nn) > best) {
                    idx = 1;
                }
                switch (idx) {
                case 0:
                    m4.m[1][0] = vec[1].vx;
                    m4.m[1][1] = vec[1].vy;
                    m4.m[1][2] = vec[1].vz;
                    m4.m[2][0] = vec[2].vx;
                    m4.m[2][1] = vec[2].vy;
                    m4.m[2][2] = vec[2].vz;
                    MatrixNormal_1(&m4, &m);
                    break;
                case 1:
                    m4.m[0][0] = vec[0].vx;
                    m4.m[0][1] = vec[0].vy;
                    m4.m[0][2] = vec[0].vz;
                    m4.m[2][0] = vec[2].vx;
                    m4.m[2][1] = vec[2].vy;
                    m4.m[2][2] = vec[2].vz;
                    MatrixNormal_2(&m4, &m);
                    break;
                case 2:
                    m4.m[0][0] = vec[0].vx;
                    m4.m[0][1] = vec[0].vy;
                    m4.m[0][2] = vec[0].vz;
                    m4.m[1][0] = vec[1].vx;
                    m4.m[1][1] = vec[1].vy;
                    m4.m[1][2] = vec[1].vz;
                    MatrixNormal_0(&m4, &m);
                    break;
                }
                {
                    SVECTOR *p = &((FieldObject *)(i * sizeof(FieldObject) + (u32)D_800E2508.objects) /* FAKE: &D_800E2508.objects[i] */)->rot;

                    s.vx = p->vx;
                    s.vy = p->vy;
                    s.vz = p->vz;
                }
                s1.vx = 0;
                s1.vy = D_800E2508.objects[i].hFC - 0x800;
                s1.vz = 0;
                RotMatrix_gte(&s1, &m3);
                MulMatrix(&m, &m3);
            } else {
                {
                    SVECTOR *p = &((FieldObject *)(i * sizeof(FieldObject) + (u32)D_800E2508.objects) /* FAKE: &D_800E2508.objects[i] */)->rot;

                    s.vx = p->vx;
                    s.vy = p->vy;
                    s.vz = p->vz;
                }
                s1.vx = 0;
                s1.vy = D_800E2508.objects[i].hFC;
                s1.vz = 0;
                RotMatrix_gte(&s1, &m);
            }
        } else {
            func_800B0FD4(&s);
            s1.vx = D_800E2508.objects[i].rot.vx;
            s1.vy = D_800E2508.objects[i].hFC;
            s1.vz = D_800E2508.objects[i].rot.vz;
            RotMatrix_gte(&s1, &m);
        }
        D_800E2508.objects[i].m = m;
        v.vx = D_800E2508.objects[i].x.w >> 4;
        v.vy = (D_800E2508.objects[i].y.w >> 4) + (D_800E2508.objects[i].dy << 12);
        v.vz = D_800E2508.objects[i].z.w >> 4;
        actorSetPos(D_800E2508.objects[i].actor, &v);
        actorSetRot(D_800E2508.objects[i].actor, &s);
        D_800E2508.objects[i].actor->scale.vx = D_800E2508.objects[i].scale.vx;
        D_800E2508.objects[i].actor->scale.vy = D_800E2508.objects[i].scale.vy;
        D_800E2508.objects[i].actor->scale.vz = D_800E2508.objects[i].scale.vz;
        if (D_800E2508.objects[i].w270.bit.split) {
            switch (D_800E2508.objects[i].surfaceAxis) {
            case 4:
                v.vx = (D_800E2508.objects[i].surface - D_800E2508.objects[i].x.h.hi) << 12;
                break;
            case 16:
                v.vz = (D_800E2508.objects[i].surface - D_800E2508.objects[i].z.h.hi) << 12;
                break;
            case 8:
                v.vy = (D_800E2508.objects[i].surface - D_800E2508.objects[i].y.h.hi) << 12;
                break;
            }
            actorSetPos(D_800E2508.objects[i].actor2, &v);
            actorSetRot(D_800E2508.objects[i].actor2, &s);
            D_800E2508.objects[i].actor2->scale.vx = D_800E2508.objects[i].scale.vx;
            D_800E2508.objects[i].actor2->scale.vy = D_800E2508.objects[i].scale.vy;
            D_800E2508.objects[i].actor2->scale.vz = D_800E2508.objects[i].scale.vz;
        }
    }
}

/* Speed of the motions. On a ladder they stop, or run backwards, with the way up and down. */
void func_800B2690(void) {
    s32 i, v;
    s16 s;
    s32 w;

    for (i = 0; i < D_800E2508.nobjects; i++) {
        if (!(D_800E2508.objects[i].w38 & 0x1C020)) {
            if ((s32)D_800E2508.objects[i].ground & 0xC000) {
                if (D_800E2508.objects[i].h242 == D_800E2508.objects[i].y.h.hi) {
                    v = 0;
                } else {
                    if (D_800E2508.objects[i].y.h.hi < D_800E2508.objects[i].h242) {
                        v = (D_1F800010 * (D_800E2508.objects[i].motionSpeed << 6)) / 4096;
                    } else {
                        v = -(D_1F800010 * (D_800E2508.objects[i].motionSpeed << 6)) / 4096;
                    }
                }
                w = D_800E2508.objects[i].y.h.hi;
                D_800E2508.objects[i].h242 = w;
            } else {
                if (!((D_800E2508.objects[i].w270.w >> 10) & 1)) {
                    v = (D_1F800010 * (D_800E2508.objects[i].motionSpeed << 6)) / 4096;
                } else {
                    v = -(D_1F800010 * (D_800E2508.objects[i].motionSpeed << 6)) / 4096;
                }
            }
            s = v;
            actorSetMotionSpeed(D_800E2508.objects[i].actor, s);
            if ((D_800E2508.objects[i].w270.w >> 11) & 1) {
                actorSetMotionSpeed(D_800E2508.objects[i].actor2, s);
            }
        }
    }
}

/* Number of the sound of a step: Poshul (0xC) and Starky (0x19) have steps of their own. */
s32 func_800B2864(s32 kind, s32 who, s32 n) {
    switch (kind) {
    case 0:
    case 1:
        if (who == 0xC) {
            return n + 0x12E;
        }
        if (who == 0x19) {
            return n + 0x1BB;
        }
        if (kind == 0) {
            return n + 0x102;
        }
        return n + 0x12A;
    case 2:
        return n + 0x12C;
    case 3:
        return n;
    case 4:
        return n + 2;
    }
    return 0;
}

/* Sound of a step, for the leader and those that are marked. The first argument of func_800AF46C is the place itself, not the distance to ear.vx: a mistake of the original. */
void func_800B28E0(s32 step, s32 ground, s32 object) {
    s32 k, v, d, n, lo, hi;

    if (object == D_800E3A50.leader || (D_800E257C[object].w270.b[3] & 1)) {
        if (step & 0x30) {
            s32 t0 = (s16)D_800E257C[object].stepSounds[((step >> 4) - 1) & 1];

            if (t0 == 0xFF) {
                s32 t = D_800E3A50.stepKind[ground & 3];

                if (t == 0xFF) {
                    return;
                }
                if (D_800E257C[object].character == -1) {
                    return;
                }
                k = func_800B2864(t, D_800E257C[object].character & 0x3F, step & 1);
            } else {
                k = t0;
            }
            v = ((D_800E257C[object].screenX * 0x6666) >> 16) + 0x40;
            if (v > 0xFF) {
                v = 0xFF;
            }
            if (v < 0) {
                v = 0;
            }
            d = func_800AF46C(D_800E257C[object].x.h.hi, D_800E3A50.ear.vy - D_800E257C[object].y.h.hi, D_800E3A50.ear.vz - D_800E257C[object].z.h.hi);
            hi = D_800E3A50.far;
            lo = D_800E3A50.near;
            n = 0;
            if (hi >= d) {
                if (d < lo) {
                    n = 0x7F;
                } else {
                    s32 r = hi - lo;
                    s32 e = d - lo;

                    if (r == 0) {
                        r = 1;
                    }
                    n = (e * (0x800000 / r)) >> 16;
                    if (n >= 0x80) {
                        n = 0x7F;
                    }
                    n = 0x7F - n;
                }
            }
            n = (n * ((D_800E4118 << 16) / 128)) >> 16;
            func_800AB5A8(k, 1 << ((D_800E63E0 & 1) + 6), v, n);
            D_800E63E0++;
        }
    }
}

/* Draw all objects, with ripples or dust at their feet. */
void func_800B2B3C(u32 *ot) {
    VECTOR v;
    s32 i, j, k, a, b, f, m;

    for (i = 0; i < D_800E2508.nobjects; i++) {
        if (D_800E2508.objects[i].w38 & 0x10C020) {
            continue;
        }
        if (D_800E2508.objects[i].ground & 0x60000) {
            D_800E2508.objects[i].actor->water = D_800E3A50.water[((D_800E2508.objects[i].ground & 0x60000) >> 17) - 1];
            D_800E2508.objects[i].actor->waterDepth = D_800E3A50.waterDepth;
            D_800E2508.objects[i].actor->waterColor.r = D_800E3A50.waterColor.r;
            D_800E2508.objects[i].actor->waterColor.g = D_800E3A50.waterColor.g;
            D_800E2508.objects[i].actor->waterColor.b = D_800E3A50.waterColor.b;
            f = 1;
            a = 1;
            b = 1;
            if (!D_800E2508.objects[i].w270.bit.noRipples) {
                if (D_800E2508.objects[i].motion == D_800E2508.objects[i].runMotion || D_800E2508.objects[i].motion == D_800E2508.objects[i].walkMotion) {
                    m = 3;
                } else {
                    m = 15;
                }
                if (D_800E2508.objects[i].actor->water - D_800E2508.objects[i].y.h.hi < -40) {
                    if (!(D_800E2508.objects[i].ripples & m)) {
                        func_800AFAF8(D_800E2508.objects[i].x.h.hi, D_800E2508.objects[i].actor->water, D_800E2508.objects[i].z.h.hi, D_800E2508.objects[i].hFC, D_800E63D0);
                    }
                } else {
                    k = D_800E2508.objects[i].actor->vars[1];
                    for (j = 0; j < 4; j++) {
                        if (k & 1) {
                            actorGetPointPos(D_800E2508.objects[i].actor, D_800E156C[j], &v);
                            func_800AFAF8(v.vx, D_800E2508.objects[i].y.h.hi, v.vz, D_800E2508.objects[i].hFC, D_800E63D4);
                        }
                        k >>= 1;
                    }
                }
                D_800E2508.objects[i].ripples++;
            }
            if (D_800E2508.objects[i].w270.bit.split) {
                actorSetFlags(D_800E2508.objects[i].actor2, 8);
            }
        } else {
            D_800E2508.objects[i].actor->waterDepth = 0;
            D_800E2508.objects[i].actor->water = 0;
            f = 0;
            if (D_800E2508.objects[i].w270.bit.split) {
                D_800E2508.objects[i].actor2->waterDepth = 0;
                D_800E2508.objects[i].actor2->water = 0;
            }
            if (!D_800E2508.objects[i].w270.bit.noDust) {
                k = D_800E2508.objects[i].actor->vars[1];
                for (j = 0; j < 4; j++) {
                    if (k & 1) {
                        actorGetPointPos(D_800E2508.objects[i].actor, D_800E156C[j], &v);
                        func_800AFAF8(v.vx, D_800E2508.objects[i].y.h.hi, v.vz, D_800E2508.objects[i].hFC, D_800E63D8);
                    }
                    k >>= 1;
                }
            }
            if (D_800E2508.objects[i].w270.bit.split) {
                actorClearFlags(D_800E2508.objects[i].actor2, 8);
                actorClearFlags(D_800E2508.objects[i].actor2, 4);
                actorClearFlags(D_800E2508.objects[i].actor2, 16);
                actorSetFlags(D_800E2508.objects[i].actor2, D_800E2508.objects[i].surfaceAxis);
                a = 0;
                b = 3;
            } else {
                b = 0;
                a = 0;
            }
            if (D_800E2508.objects[i].w270.bit.b27) {
                a = 4;
            }
        }
        if (D_800E2508.objects[i].w270.bit.b30) {
            switch (D_800E2508.objects[i].w274.bit.b0) {
            case 2:
                actorSetFlags(D_800E2508.objects[i].actor, 0x40);
                break;
            case 3:
                actorSetFlags(D_800E2508.objects[i].actor, 0x20);
                break;
            }
            a = 5;
        }
        if (!(D_800E2508.objects[i].ground & 0xC000)) {
            func_800B28E0(D_800E2508.objects[i].actor->vars[1], f, i);
        }
        D_800E2508.objects[i].actor->vars[1] = 0;
        if (D_800E2508.objects[i].w274.bit.b10) {
            actorSetFlags(D_800E2508.objects[i].actor, 0x100);
        }
        if (D_800E5048 == 1 && (D_800E2508.objects[i].w274.bit.hidden == 1 || (D_800E4180 & 0x40))) {
            continue;
        }
        gte_SetRotMatrix(D_800A1274);
        gte_SetTransMatrix(D_800A1274);
        actorSetDraw(D_800E2508.objects[i].actor, (void *)D_800E1554[a]);
        actorDraw(D_800E2508.objects[i].actor, ot + D_800E2508.objects[i].depth);
        if (D_800E2508.objects[i].w270.bit.split && !D_800E2508.objects[i].w270.bit.actor2Hidden) {
            gte_SetRotMatrix(D_800A1274);
            gte_SetTransMatrix(D_800A1274);
            actorSetDraw(D_800E2508.objects[i].actor2, (void *)D_800E1554[b]);
            actorDraw(D_800E2508.objects[i].actor2, ot + D_800E3A50.waterDepth + D_800E2508.objects[i].depth);
        }
    }
}

/* Motions that change into others. */
void func_800B323C(void) {
    s32 i;

    for (i = 0; i < D_800E2508.nobjects; i++) {
        if (!((s32)D_800E2508.objects[i].w38 & 0x1C020) && D_800E2508.objects[i].actor->scripts != 0) {
            D_800A1258 = (MATRIX *)&D_800E2508.objects[i];
            if ((D_800E2508.objects[i].w270.w >> 11) & 1) {
                scriptRun(D_800E2508.objects[i].actor2);
            }
            scriptRun(D_800E2508.objects[i].actor);
        }
    }
}

/* Advance the motions. */
void func_800B3310(void) {
    s32 i;

    for (i = 0; i < D_800E2508.nobjects; i++) {
        if (!((s32)D_800E2508.objects[i].w38 & 0x1C020)) {
            actorUpdateMotion(D_800E2508.objects[i].actor);
            if ((D_800E2508.objects[i].w270.w >> 11) & 1) {
                actorUpdateMotion(D_800E2508.objects[i].actor2);
            }
        }
    }
}

/* To save time only every other object gets new motions in a frame, if it neither walks nor runs. Now and then those that stand do their waiting motion. */
void func_800B33CC(void) {
    s32 i, odd;

    odd = D_800E1550 & 1;
    for (i = 0; i < D_800E2508.nobjects; i++) {
        if (D_800E2508.objects[i].w38 & 0xC020) {
            continue;
        }
        if ((i & 1) == odd || D_800E2508.objects[i].motion == D_800E2508.objects[i].walkMotion || D_800E2508.objects[i].motion == D_800E2508.objects[i].runMotion || D_800E2508.objects[i].actor->blendTime != 0) {
            D_800E2508.objects[i].w38 &= ~0x20000;
        } else {
            D_800E2508.objects[i].w38 |= 0x20000;
        }
        if (D_800E2508.objects[i].motion == D_800E2508.objects[i].hE8) {
            D_800E2508.objects[i].actor->loop = 0;
            if (D_800E2508.objects[i].lastTime != D_800E2508.objects[i].actor->time) {
                D_800E2508.objects[i].lastTime = D_800E2508.objects[i].actor->time;
            } else if (D_800E2508.objects[i].wait) {
                D_800E2508.objects[i].w38 |= 0x10000;
                D_800E2508.objects[i].wait--;
                goto skip;
            } else {
                D_800E2508.objects[i].wait = (rand() & 0x3F) + 0x40;
                D_800E2508.objects[i].actor->time = 0;
                D_800E2508.objects[i].lastTime = -1;
            }
        }
        D_800E2508.objects[i].w38 &= ~0x10000;
    skip:
        if ((D_800E2508.objects[i].w274.w >> 9) & 1) {
            D_800E2508.objects[i].w38 &= ~0x20000;
        }
    }
}

/* Per frame: move and draw all objects. */
void func_800B35F8(u32 *a) {
    D_800A1274 = &D_800E253C;
    func_800B0FF4();
    func_800B33CC();
    func_800B1E7C();
    func_800B2690();
    func_800B323C();
    func_800B3310();
    func_800B16B0();
    func_800B1834();
    func_800B19B8();
    func_800B176C();
    func_800B18F0();
    allocVertexBuffer(0x800, 0);
    func_800B2B3C(a);
    freeVertexBuffer();
    D_800E1550++;
}

/* -1: the object would be inside a box. */
s32 func_800B36A8(s32 a) {
    s32 t, i, xy, x, z;

    x = (D_800E2508.objects[a].x.w + D_800E2508.objects[a].move.vx) >> 16;
    z = (D_800E2508.objects[a].z.w + D_800E2508.objects[a].move.vz) >> 16;
    xy = (z << 16) + x;
    for (i = 0; i < D_800E2508.nobjects; i++) {
        if (!(D_800E2508.objects[i].w38 & 0x400050) && i != a && (D_800E2508.objects[i].w38 & 0x200)) {
            gte_ldsxy3(D_800E2508.objects[i].corners[0], D_800E2508.objects[i].corners[1], xy);
            gte_nclip();
            gte_stopz(&t);
            gte_ldsxy0(D_800E2508.objects[i].corners[1]);
            gte_ldsxy1(D_800E2508.objects[i].corners[2]);
            gte_nclip();
            if (t > 0) {
                continue;
            }
            gte_stopz(&t);
            gte_ldsxy0(D_800E2508.objects[i].corners[2]);
            gte_ldsxy1(D_800E2508.objects[i].corners[3]);
            gte_nclip();
            if (t > 0) {
                continue;
            }
            gte_stopz(&t);
            gte_ldsxy0(D_800E2508.objects[i].corners[3]);
            gte_ldsxy1(D_800E2508.objects[i].corners[0]);
            gte_nclip();
            if (t > 0) {
                continue;
            }
            gte_stopz(&t);
            if (t <= 0) {
                return -1;
            }
        }
    }
    return 0;
}

/* Per frame: move everything. Running is 2.5 times as fast as walking. Whoever stands in the way of the leader is an obstacle; some are pushed, some let the leader through after 64 frames. */
void func_800B3864(void) {
    VECTOR d, d2;
    VECTOR unused[2]; /* FAKE: unused stack slot */
    VECTOR v;
    s32 op, i, p, x, z, y, y2, xz, n, a0, a1, b, ang, s0;
    u32 fl;

    D_800E14D4 = -1;
    D_800E14D0 = -1;
    D_800E14D8 = -1;
    D_800E14E0 = -1;
    D_800E14DC = -1;
    p = D_800E3A50.leader;
    n = D_800E2508.nobjects;
    for (i = 0; i < n; i++) {
        D_800E2508.objects[i].nextTriangle = D_800E2508.objects[i].triangle;
        if (D_800E2508.objects[i].w38 & 0x50) {
            continue;
        }
        a0 = D_800E2508.objects[i].ground;
        ang = D_800E2508.objects[i].hF8;
        if ((a0 & 0x800) && !D_800E2508.objects[i].w270.bit.toTrail && !(i == p && D_800E3A50.bits.bit.leaderHeld == 1) && (!(D_800E2508.objects[i].w38 & 0x40) || D_800E2508.objects[i].w270.bit.b19)) {
            a1 = a0 & 0x700;
            a1 <<= 1;
            b = a1 & 0xFFF;
            s0 = D_800E3A50.carrySpeed * 12;
            D_800E2508.objects[i].move.vx += func_80025114(b) * s0;
            D_800E2508.objects[i].move.vz -= func_80025044(b) * s0;
            ang = a1;
            if (!(D_800E2508.objects[i].hF8 & 0x8000)) {
                if (!D_800E2508.objects[i].w270.bit.running) {
                    s0 = D_800E2508.objects[i].speed;
                } else {
                    s0 = D_800E2508.objects[i].speed * 2 + (D_800E2508.objects[i].speed >> 1);
                }
                D_800E2508.objects[i].move.vx += func_80025114(D_800E2508.objects[i].hF8 & 0xFFF) * s0;
                D_800E2508.objects[i].move.vz -= func_80025044(D_800E2508.objects[i].hF8 & 0xFFF) * s0;
                D_800E2508.objects[i].angle = D_800E2508.objects[i].hF8;
            }
        } else if (!(ang & 0x8000)) {
            a0 = ang & 0xFFF;
            if (!D_800E2508.objects[i].w270.bit.running) {
                s0 = D_800E2508.objects[i].speed;
            } else {
                s0 = D_800E2508.objects[i].speed * 2 + (D_800E2508.objects[i].speed >> 1);
            }
            D_800E2508.objects[i].move.vx += func_80025114(a0) * s0;
            D_800E2508.objects[i].move.vz -= func_80025044(a0) * s0;
            D_800E2508.objects[i].angle = ang;
        } else {
            ang = D_800E2508.objects[i].angle;
        }
        if (D_800E2508.objects[i].ground & 0x1000) {
            D_800E2508.objects[i].move.vx >>= 1;
            D_800E2508.objects[i].move.vz >>= 1;
        }
        if (i == p) {
            VECTOR *q = &((FieldObject *)(i * sizeof(FieldObject) + (u32)D_800E2508.objects) /* FAKE: &D_800E2508.objects[i] */)->move;

            v.vx = q->vx;
            v.vy = q->vy;
            v.vz = q->vz;
        }
        if (D_800E2508.objects[i].move.vx != 0 || D_800E2508.objects[i].move.vy != 0 || D_800E2508.objects[i].move.vz != 0) {
            if (func_800AF694(&D_800E2508.objects[i], ang, i)) {
                func_800B0FE4(&D_800E2508.objects[i].move);
            } else {
                D_800E2508.objects[i].w270.bit.moved = 1;
            }
        }
        D_800E2508.objects[i].hF8 |= 0x8000;
    }
    s0 = 0;
    y = (D_800E2508.objects[p].y.w + D_800E2508.objects[p].move.vy) >> 16;
    y2 = (y - D_800E2508.objects[p].height) << 16;
    x = (D_800E2508.objects[p].x.w + D_800E2508.objects[p].move.vx) >> 16;
    z = (D_800E2508.objects[p].z.w + D_800E2508.objects[p].move.vz) >> 16;
    xz = (z << 16) + x;
    for (i = 0; i < n; i++) {
        if (i == p) {
            continue;
        }
        fl = D_800E2508.objects[i].w38;
        if (fl & 0x10) {
            goto move;
        }
        if (!(fl & 0x100)) {
            goto move;
        }
        if (D_800E2508.objects[i].y.w >= y2 && (D_800E2508.objects[i].y.w >> 16) - D_800E2508.objects[i].height <= y) {
            if (!(fl & 0x200)) {
                d.vx = ((D_800E2508.objects[i].x.w + D_800E2508.objects[i].move.vx) >> 16) - x;
                d.vz = ((D_800E2508.objects[i].z.w + D_800E2508.objects[i].move.vz) >> 16) - z;
                d.vy = D_800E2508.objects[i].radius + D_800E2508.objects[D_800E3A50.leader].radius;
                gte_ldlvl(&d);
                gte_sqr0();
                gte_stlvnl(&d2);
                if (d2.vx + d2.vz < d2.vy) {
                    if (!D_800E2508.objects[i].w270.bit.pushable || D_800E2508.objects[i].bumped < 0x40) {
                        s0++;
                    }
                    D_800E14E0 = i;
                    goto hit;
                }
            } else {
                if (((D_800E2508.objects[i].hFC + 0x400) & 0xFFF) != (D_800E2508.objects[i].angle & 0xFFF) || D_800E2508.objects[i].w270.bit.moved) {
                    func_800B035C(i, D_800E2508.objects[i].width, D_800E2508.objects[i].length, D_800E2508.objects[i].hFC);
                }
                gte_ldsxy3(D_800E2508.objects[i].corners[0], D_800E2508.objects[i].corners[1], xz);
                gte_nclip();
                gte_stopz(&op);
                gte_ldsxy0(D_800E2508.objects[i].corners[1]);
                gte_ldsxy1(D_800E2508.objects[i].corners[2]);
                gte_nclip();
                if (op > 0) {
                    goto move;
                }
                gte_stopz(&op);
                gte_ldsxy0(D_800E2508.objects[i].corners[2]);
                gte_ldsxy1(D_800E2508.objects[i].corners[3]);
                gte_nclip();
                if (op > 0) {
                    goto move;
                }
                gte_stopz(&op);
                gte_ldsxy0(D_800E2508.objects[i].corners[3]);
                gte_ldsxy1(D_800E2508.objects[i].corners[0]);
                gte_nclip();
                if (op > 0) {
                    goto move;
                }
                gte_stopz(&op);
                if (op > 0) {
                    goto move;
                }
                D_800E14D0 = i;
                if (!D_800E2508.objects[i].w270.bit.pushable || D_800E2508.objects[i].bumped < 0x40) {
                    s0++;
                }
                goto hit;
            }
        }
    move:
        D_800E2508.objects[i].bumped = 0;
        D_800E2508.objects[i].triangle = D_800E2508.objects[i].nextTriangle;
        D_800E2508.objects[i].x.w += D_800E2508.objects[i].move.vx;
        D_800E2508.objects[i].z.w += D_800E2508.objects[i].move.vz;
        D_800E2508.objects[i].y.w += D_800E2508.objects[i].move.vy;
        if ((fl & 0xC0) != 0x40) {
            D_800E2508.objects[i].ground = D_800E2508.grounds[D_800E2508.triangles[D_800E2508.objects[i].triangle].ground];
        } else if (D_800E2508.objects[i].w270.bit.b19) {
            D_800E2508.objects[i].ground = D_800E2508.grounds[D_800E2508.triangles[D_800E2508.objects[i].triangle].ground];
        } else {
            D_800E2508.objects[i].ground = 0;
        }
        func_800B0FE4(&D_800E2508.objects[i].move);
        continue;
    hit:
        D_800E2508.objects[i].bumped++;
        D_800E2508.objects[i].w38 |= 0x80000;
        if (D_800E2508.objects[i].w38 & 0x2000) {
            D_800E2508.objects[i].move.vx = v.vx;
            D_800E2508.objects[i].move.vy = v.vy;
            D_800E2508.objects[i].move.vz = v.vz;
            if (func_800B36A8(i)) {
                func_800B0FE4(&D_800E2508.objects[i].move);
            }
        } else {
            func_800B0FE4(&D_800E2508.objects[i].move);
        }
    }
    if (s0 == 0) {
        D_800E2508.objects[p].triangle = D_800E2508.objects[p].nextTriangle;
        D_800E2508.objects[p].x.w += D_800E2508.objects[p].move.vx;
        D_800E2508.objects[p].z.w += D_800E2508.objects[p].move.vz;
        D_800E2508.objects[p].y.w += D_800E2508.objects[p].move.vy;
        D_800E2508.objects[p].ground = D_800E2508.grounds[D_800E2508.triangles[D_800E2508.objects[p].nextTriangle].ground];
    }
    func_800B0FE4(&D_800E2508.objects[p].move);
}

/* Per frame: turn every character towards its goal and pick its animation. */
void func_800B4360(void) {
    s32 i, r, turned, dir;

    for (i = 0; i < D_800E2508.nobjects; i++) {
        turned = 0;
        if (!(D_800E2508.objects[i].w38 & 0x10)) {
            if (D_800E2508.objects[i].ground & 0xC000) {
                D_800E2508.objects[i].angle = func_80027684(-D_800E2508.objects[i].normal.vz, D_800E2508.objects[i].normal.vx);
            }
            if ((D_800E2508.objects[i].w38 & 0x200) && (((D_800E2508.objects[i].hFC + 0x400) & 0xFFF) != (D_800E2508.objects[i].angle & 0xFFF) || D_800E2508.objects[i].w270.bit.moved)) {
                turned = 1;
            }
            if (!(D_800E2508.objects[i].w38 & 0x4000)) {
                D_800E2508.objects[i].w274.bit.newMotion |= D_800E2508.objects[i].actor->vars[0];
                if (D_800E2508.objects[i].w270.bit.turns == 1) {
                    if (D_800E2508.objects[i].w270.bit.turnStart == 1) {
                        D_800E2508.objects[i].w274.bit.newMotion = 1;
                        if (!D_800E2508.objects[i].w270.bit.turning) {
                            D_800E2508.objects[i].oldTurnSpeed = D_800E2508.objects[i].turnSpeed;
                        }
                        r = func_800B0888(D_800E2508.objects[i].hFC + 0x400, D_800E2508.objects[i].angle, 0x30, &D_800E2508.objects[i].turnSpeed);
                        if (D_800E2508.objects[i].turnSpeed == 0) {
                            D_800E2508.objects[i].w270.bit.turnStart = 0;
                            D_800E2508.objects[i].hFC = D_800E2508.objects[i].angle - 0x400;
                            goto back;
                        } else {
                            if (r != -1) {
                                dir = D_800E2508.objects[i].angle - 0x400;
                                if (((D_800E2508.objects[i].hFC - dir) & 0xFFF) < 0x800) {
                                    D_800E2508.objects[i].motion = D_800E2508.objects[i].turnMotionB;
                                } else {
                                    D_800E2508.objects[i].motion = D_800E2508.objects[i].turnMotionA;
                                }
                                D_800E2508.objects[i].w274.bit.newMotion = 1;
                                D_800E2508.objects[i].lastMotion = -1;
                            }
                            D_800E2508.objects[i].w270.bit.turnStart = 0;
                            D_800E2508.objects[i].w270.bit.turning = 1;
                        }
                    } else if (D_800E2508.objects[i].w270.bit.turning == 1) {
                        if (((D_800E2508.objects[i].hFC + 0x400) & 0xFFF) == (D_800E2508.objects[i].angle & 0xFFF)) {
                        back:
                            D_800E2508.objects[i].w270.bit.turnStart = 0;
                            D_800E2508.objects[i].turnSpeed = D_800E2508.objects[i].oldTurnSpeed;
                            D_800E2508.objects[i].w270.bit.turning = 0;
                        }
                    }
                } else if (D_800E2508.objects[i].w270.bit.turning == 1) {
                    D_800E2508.objects[i].turnSpeed = D_800E2508.objects[i].oldTurnSpeed;
                    D_800E2508.objects[i].w270.bit.turning = 0;
                    D_800E2508.objects[i].w270.bit.turnStart = 0;
                }
                if (D_800E2508.objects[i].ground & 0xC000) {
                    if (D_800E2508.objects[i].ground & 0x8000) {
                        D_800E2508.objects[i].motion = D_800E2508.objects[i].climbMotionB;
                    } else {
                        D_800E2508.objects[i].motion = D_800E2508.objects[i].climbMotionA;
                    }
                    if (D_800E2508.objects[i].motion != D_800E2508.objects[i].lastMotion) {
                        D_800E2508.objects[i].w274.bit.newMotion = 1;
                    }
                }
                if (D_800E2508.objects[i].motion != D_800E2508.objects[i].lastMotion && (D_800E2508.objects[i].motion != D_800E2508.objects[i].standMotion || D_800E2508.objects[i].actor->blendTime == 0)) {
                    if (D_800E2508.objects[i].actor->scripts == 0) {
                        actorStartMotion(D_800E2508.objects[i].actor, func_800B74B0(&D_800E2508.objects[i], D_800E2508.objects[i].motion), 0x20);
                    } else {
                        scriptStart(D_800E2508.objects[i].actor, func_800B74B0(&D_800E2508.objects[i], D_800E2508.objects[i].motion), 0);
                    }
                    if (D_800E2508.objects[i].w270.bit.split) {
                        if (D_800E2508.objects[i].actor2->scripts == 0) {
                            actorStartMotion(D_800E2508.objects[i].actor2, func_800B74B0(&D_800E2508.objects[i], D_800E2508.objects[i].motion), 0x20);
                        } else {
                            scriptStart(D_800E2508.objects[i].actor2, func_800B74B0(&D_800E2508.objects[i], D_800E2508.objects[i].motion), 0);
                        }
                    }
                    D_800E2508.objects[i].lastMotion = D_800E2508.objects[i].motion;
                }
            } else {
                D_800E2508.objects[i].w274.bit.newMotion = 1;
            }
            if (D_800E41D6 == 0) {
                if (D_800E2508.objects[i].turnSpeed) {
                    D_800E2508.objects[i].hFC = func_800B08D0(D_800E2508.objects[i].hFC + 0x400, D_800E2508.objects[i].angle, D_800E2508.objects[i].turnSpeed * D_1F800010) - 0x400;
                }
            } else if (D_800E2508.objects[i].turnSpeed) {
                D_800E2508.objects[i].hFC = D_800E2508.objects[i].angle - 0x400;
            }
            if (turned) {
                func_800B035C(i, D_800E2508.objects[i].width, D_800E2508.objects[i].length, D_800E2508.objects[i].hFC);
            }
        }
    }
}

/* What the leader touches or talks to: starts its script. To talk, the leader must look at it. */
void func_800B49A0(s32 n) {
    VECTOR d, d2, r, r2;
    s32 op, ra, rb, y, y2, x, z, t, xz, i, j, k, st, dist, ang;

    y = D_800E2508.objects[n].y.h.hi;
    y2 = y - D_800E2508.objects[n].height;
    ra = D_800E2508.objects[n].radius + 0x10;
    rb = D_800E2508.objects[n].radius + 0x30;
    z = D_800E2508.objects[n].z.h.hi;
    x = D_800E2508.objects[n].x.h.hi;
    xz = (z << 16) + x;
    t = func_800CF2E8();
    st = 0;
    for (i = 1; i < D_800E2508.nobjects; i++) {
        k = 0xFF;
        if (!(D_800E2508.objects[i].w38 & 0x400012) && D_800E2508.objects[i].y.h.hi >= y2 && D_800E2508.objects[i].y.h.hi - D_800E2508.objects[i].height <= y) {
            if (!(D_800E2508.objects[i].w38 & 0x200)) {
                d.vx = D_800E2508.objects[i].x.h.hi - x;
                d.vz = D_800E2508.objects[i].z.h.hi - z;
                gte_ldlvl(&d);
                gte_sqr0();
                gte_stlvnl(&d2);
                r.vx = ra + D_800E2508.objects[i].radius;
                r.vz = rb + D_800E2508.objects[i].radius;
                dist = d2.vx + d2.vz;
                gte_ldlvl(&r);
                gte_sqr0();
                gte_stlvnl(&r2);
                if (dist < r2.vz && D_800E2508.objects[i].w270.bit.b6 == 1 && D_800E579B == 1) {
                    k = 4;
                    st = 2;
                } else {
                    if (dist < r2.vz) {
                        D_800E14D8 = i;
                    }
                    if (dist < r2.vx) {
                        D_800E14DC = i;
                    }
                    if (dist < r2.vz && (D_800E5620 & 0x20) && !((D_800E411C >> 1) & 1) && !(D_800E2508.objects[i].w38 & 8)) {
                        if (t == 0) {
                            ang = -func_80027684(d.vz, d.vx);
                            ang = ((D_800E2508.objects[n].angle & 0xFFF) - ((ang + 0x800) & 0xFFF)) & 0xFFF;
                            if (ang >= 0x545 && ang < 0xABC) {
                                D_800E5620 = 0;
                                k = 2;
                                st = 3;
                            }
                        }
                    } else if (dist < r2.vx) {
                        if (!(D_800E2508.objects[i].w38 & 4)) {
                            k = 3;
                            st = 4;
                        }
                    }
                }
            } else {
                gte_ldsxy3(D_800E2508.objects[i].outer[0], D_800E2508.objects[i].outer[1], xz);
                gte_nclip();
                gte_stopz(&op);
                if (op <= 0) {
                    gte_ldsxy3(D_800E2508.objects[i].outer[1], D_800E2508.objects[i].outer[2], xz);
                    gte_nclip();
                    gte_stopz(&op);
                    if (op <= 0) {
                        gte_ldsxy3(D_800E2508.objects[i].outer[2], D_800E2508.objects[i].outer[3], xz);
                        gte_nclip();
                        gte_stopz(&op);
                        if (op <= 0) {
                            gte_ldsxy3(D_800E2508.objects[i].outer[3], D_800E2508.objects[i].outer[0], xz);
                            gte_nclip();
                            gte_stopz(&op);
                            if (op <= 0) {
                                D_800E14D4 = i;
                                if (D_800E2508.objects[i].w270.bit.b6 == 1 && D_800E579B == 1) {
                                    k = 4;
                                    st = 2;
                                } else if ((D_800E5620 & 0x20) && !((D_800E411C >> 1) & 1) && !(D_800E2508.objects[i].w38 & 8)) {
                                    if (t == 0) {
                                        if (!(D_800E2508.objects[i].w38 & 0x1000)) {
                                            D_800E5620 = 0;
                                            k = 2;
                                            st = 3;
                                        } else {
                                            d.vx = D_800E2508.objects[i].x.h.hi - x;
                                            d.vz = D_800E2508.objects[i].z.h.hi - z;
                                            ang = -func_80027684(d.vz, d.vx);
                                            ang = ((D_800E2508.objects[n].angle & 0xFFF) - ((ang + 0x800) & 0xFFF)) & 0xFFF;
                                            if (ang >= 0x545 && ang < 0xABC) {
                                                k = 2;
                                                st = 3;
                                            }
                                        }
                                    }
                                } else if (!(D_800E2508.objects[i].w38 & 4)) {
                                    k = 3;
                                    st = 4;
                                }
                            }
                        }
                    }
                }
            }
        }
        if (k != 0xFF) {
            for (j = 0; j < 8; j++) {
                if (D_800E2508.objects[i].scripts[j].entry == (k & 0xFF)) {
                    break;
                }
            }
            if (j == 8) {
                for (j = 0; j < 8; j++) {
                    if (D_800E2508.objects[i].scripts[j].priority == 15 && D_800E2508.objects[i].scripts[j].awaited == 0) {
                        D_800E2508.objects[i].scripts[j].pc = func_800B5AD0(i, k);
                        D_800E2508.objects[i].scripts[j].priority = st;
                        D_800E2508.objects[i].scripts[j].entry = k;
                        if (k == 2) {
                            D_800E2508.objects[i].w270.bit.b7 = 1;
                        }
                        break;
                    }
                }
            }
        }
    }
    D_800E579B = 0;
}

/* Get the objects of a new area ready. */
void func_800B5084(void) {
    s32 i, j;

    D_800E63D0 = func_80041F0C(0xA, 0x31307A6D);
    D_800E63D4 = func_80041F0C(0xA, 0x32307A6D);
    D_800E63D8 = func_80041F0C(0xA, 0x31697361);
    D_800A1274 = &D_800E2508.camera;
    for (i = 0; i < 2; i++) {
        D_1F800010 = (rand() & 0xF) + 1;
        func_800B33CC();
        func_800B1E7C();
        func_800B2690();
        func_800B3310();
        func_800B323C();
        func_800B16B0();
        for (j = 0; j < D_800E2508.nobjects; j++) {
            D_800E2508.objects[j].lastMotion = -1;
        }
        func_800B4360();
    }
    D_1F800010 = 1;
    for (i = 0; i < D_800E2508.nobjects; i++) {
        if (!((s32)D_800E2508.objects[i].w38 & 0x4000)) {
            if (D_800E2508.objects[i].w270.bit.ownLight) {
                D_800E2508.objects[i].light[0] = D_800E2508.objects[i].light[1] = D_800E2508.objects[i].light[2] = 0x80;
            } else {
                D_800E2508.objects[i].light[0] = D_800E3A50.light[(s32)D_800E2508.objects[i].ground & 0xF].r;
                D_800E2508.objects[i].light[1] = D_800E3A50.light[(s32)D_800E2508.objects[i].ground & 0xF].g;
                D_800E2508.objects[i].light[2] = D_800E3A50.light[(s32)D_800E2508.objects[i].ground & 0xF].b;
            }
            D_800E2508.objects[i].color[0] = D_800E2508.objects[i].light[0];
            D_800E2508.objects[i].color[1] = D_800E2508.objects[i].light[1];
            D_800E2508.objects[i].color[2] = D_800E2508.objects[i].light[2];
            D_800E2508.objects[i].actor->color.r = (D_800E2508.objects[i].color[0] * D_800E2508.objects[i].r) / 128;
            D_800E2508.objects[i].actor->color.g = (D_800E2508.objects[i].color[1] * D_800E2508.objects[i].g) / 128;
            D_800E2508.objects[i].actor->color.b = (D_800E2508.objects[i].color[2] * D_800E2508.objects[i].b) / 128;
            D_800E2508.objects[i].actor->lastTime = D_800E2508.objects[i].actor->blendTime = 0;
            D_800E2508.objects[i].actor->time = (((D_800E2508.objects[i].actor->length >> 8) * rand()) >> 15) << 8;
            if (D_800E2508.objects[i].w270.bit.split) {
                D_800E2508.objects[i].actor2->blendTime = D_800E2508.objects[i].actor2->lastTime = 0;
                D_800E2508.objects[i].actor2->time = D_800E2508.objects[i].actor->time;
            }
        }
    }
}

/* Select: another member of the party becomes the leader. */
void func_800B5440(void) {
    s32 i, t;

    if (D_800E3A0A > 0) {
        D_800E3A0A--;
        return;
    }
    if (!(D_800E5620 & 0x100)) {
        return;
    }
    if (func_800BDC54() == -1) {
        return;
    }
    if (D_8007E6C0[1] == 0xFF) {
        return;
    }
    if ((D_800E411C >> 11) & 1) {
        return;
    }
    if ((D_800E411C >> 1) & 1) {
        return;
    }
    if ((D_800E411C >> 6) & 1) {
        return;
    }
    DrawSync(0);
    func_800C0658(0);
    func_800C0658(1);
    func_800C0658(2);
    func_800C0C98(0, 1);
    func_800C0C98(1, 2);
    if (D_8007E6C0[2] == 0xFF) {
        t = D_8007E6C0[0];
        D_8007E6C0[0] = D_8007E6C0[1];
        D_8007E6C0[1] = t;
    } else {
        t = D_8007E6C0[0];
        D_8007E6C0[0] = D_8007E6C0[1];
        D_8007E6C0[1] = D_8007E6C0[2];
        D_8007E6C0[2] = t;
    }
    for (i = 0; i < 3; i++) {
        if (D_800724F0[i] != 0xFF) {
            func_800C008C(&D_800E2508.objects[D_800724F0[i]], i);
        }
    }
    func_800B1E7C();
    func_800B3310();
    for (i = 0; i < 3; i++) {
        if (D_800724F0[i] != 0xFF && !(D_800E2508.objects[D_800724F0[i]].w38 & 0x1C020)) {
            actorUpdateMotion(D_800E2508.objects[D_800724F0[i]].actor);
            if ((D_800E2508.objects[D_800724F0[i]].w270.w >> 11) & 1) {
                actorUpdateMotion(D_800E2508.objects[D_800724F0[i]].actor2);
            }
        }
    }
    func_800B16B0();
    func_800B1834();
}

/* Remember where the leader is, for those behind. */
void func_800B569C(s32 object, s32 n) {
    D_800E25B0[n][D_800E3A50.trailEnd[n]].x = D_800E2508.objects[object].x.w >> 16;
    D_800E25B0[n][D_800E3A50.trailEnd[n]].y = D_800E2508.objects[object].y.w >> 16;
    D_800E25B0[n][D_800E3A50.trailEnd[n]].z = D_800E2508.objects[object].z.w >> 16;
    D_800E25B0[n][D_800E3A50.trailEnd[n]].normalX = *(u16 *)&D_800E2508.objects[object].normal.vx;
    D_800E25B0[n][D_800E3A50.trailEnd[n]].normalY = *(u16 *)&D_800E2508.objects[object].normal.vy;
    D_800E25B0[n][D_800E3A50.trailEnd[n]].normalZ = *(u16 *)&D_800E2508.objects[object].normal.vz;
    D_800E25B0[n][D_800E3A50.trailEnd[n]].triangle = *(u16 *)&D_800E2508.objects[object].triangle;
    D_800E25B0[n][D_800E3A50.trailEnd[n]].angle = D_800E2508.objects[object].angle;
    D_800E25B0[n][D_800E3A50.trailEnd[n]].motion = D_800E2508.objects[object].motion;
    D_800E25B0[n][D_800E3A50.trailEnd[n]].h12 = 0;
    D_800E3A50.trailEnd[n] = (D_800E3A50.trailEnd[n] + 1) & 0x7F;
}

/* Number in the code of the scripts. */
s16 func_800B589C(s32 pc) {
    u8 *p = D_800E14B8 + pc;

    return p[0] + (p[1] << 8);
}

/* The switches of an area are kept until three others have been visited. */
void func_800B58C8(s32 area) {
    AreaBits tmp[3];
    s32 i, n;

    for (i = 0; i < 3; i++) {
        tmp[i].area = -1;
        tmp[i].bits = 0;
    }
    i = 0;
    n = 0;
    for (; i < 3; i++) {
        if (D_8007E6E8 == D_80072500[i].area) {
            n++;
            tmp[0] = D_80072500[i];
            D_80072500[i].area = -1;
            break;
        }
    }
    i = 0;
    if (n == 0) {
        n = 1;
        D_80072500[2].area = -1;
        tmp[0].area = D_8007E6E8;
    }
    for (; i < 3; i++) {
        if (D_80072500[i].area != -1) {
            tmp[n++] = D_80072500[i];
        }
    }
    for (i = 0; i < 3; i++) {
        D_80072500[i] = tmp[i];
    }
}

/* Turn on a switch of this area. */
void func_800B59EC(s32 n) {
    D_80072500[0].bits |= 1 << n;
}

/* -1: it is on. */
s32 func_800B5A0C(s32 n) {
    s32 m, *p;

    p = &D_80072504;
    m = 1 << n;
    if (!(D_80072504 & m)) {
        return 0;
    }
    return -1;
}

/* Put the leader at entrance n of the area. */
void func_800B5A34(s32 n) {
    if (D_800E14B8[0] == 0xFF) {
        s32 b = n << 3;
        s32 v;

        D_1F800004->x.w = func_800B589C(b | 1) << 16;
        D_1F800004->z.w = func_800B589C(b | 3) << 16;
        v = func_800B589C(b | 5) & 0xFFF;
        D_1F800004->angle = D_1F800004->hFC = v;
        func_800B06E0(D_800E6474, func_800B589C(b | 7));
    }
}

/* Where a script of an object begins. */
s32 func_800B5AD0(s32 object, s32 entry) {
    return D_800E3A48->entries[0][(object << 5) + entry]; /* FAKE: `entries[object][entry]` */
}

/* -1: the variable has no sign. */
s32 func_800B5AF4(s32 variable) {
    if (!(((u32 *)D_800E3A48)[variable >> 6] & (1 << ((variable >> 1) & 0x1F)))) { /* FAKE: `D_800E3A48->isUnsigned[...]` */
        return 0;
    }
    return -1;
}

/* Value of a variable. */
s32 func_800B5B34(s32 variable) {
    if (!(((u32 *)D_800E3A48)[variable >> 6] & (1 << ((variable >> 1) & 0x1F)))) { /* FAKE: `D_800E3A48->isUnsigned[...]` */
        return D_800E57A0[variable >> 1];
    }
    return (u16)D_800E57A0[variable >> 1];
}

/* Set a variable. */
void func_800B5B98(s32 variable, s32 value) {
    s32 i, i2;
    s16 v;

    i2 = variable >> 1;
    if (v || variable /* FAKE: both ways do the same */) {
        v = (s16)value;
        i = variable >> 1;
        D_800E57A0[i] = v;
    } else {
        v = (s16)value;
        i = i2;
        D_800E57A0[i] = v;
    }
}

/* Number after the command that runs. */
s16 func_800B5BB4(s32 n) {
    u8 *p = D_800E14B8 + (D_1F800004->pc + n);

    return p[0] + (p[1] << 8);
}

/* ... without sign. */
u16 func_800B5BEC(s32 n) {
    u8 *p = D_800E14B8 + (D_1F800004->pc + n);

    return p[0] | (p[1] << 8);
}

/* Argument of a command: a number with 0x8000, or a variable. */
s32 func_800B5C1C(s32 n) {
    u16 v = func_800B5BEC(n);

    if (v & 0x8000) {
        return v & 0x7FFF;
    }
    return func_800B5B34(v);
}

/* Argument of a command: a number if the flag is set, or a variable. */
s32 func_800B5C54(s32 n, s32 flags, s32 mask) {
    if (!(flags & mask)) {
        return func_800B5B34(func_800B5BEC(n));
    }
    return func_800B5BB4(n);
}

/* Command AB: Move the whole picture on the screen. */
void func_800B5C98(void) {
    DVECTOR p;

    p.vx = func_800B5C1C(1);
    p.vy = func_800B5C1C(3);
    func_80029C10(p);
    D_1F800004->pc += 5;
}

/* Command FE 22: Volume of a voice, reached after some frames. */
void func_800B5CF8(void) {
    s32 ch = func_800B5C1C(1);
    s32 a;

    D_80072530[ch].volume = func_800B5C1C(5);
    a = func_800B5C1C(3);
    func_8004A628(0, 1 << (ch + 8), a, func_800B5C1C(5));
    D_1F800004->pc += 7;
}

/* Command C7: Stop a voice. */
void func_800B5D90(void) {
    s32 v = func_800B5C1C(1) & 7;

    func_8004A26C(0, 1 << (v + 8));
    D_80072530[v].sound = 0xFF;
    D_80072530[v].volume = 0;
    D_1F800004->pc += 3;
}

/* Command C6: Play a sound on one of eight voices. */
void func_800B5E00(void) {
    s32 sound;
    s32 pan = 0x80;
    s32 volume, ch;

    if (D_800E14B8[D_1F800004->pc + 1] == 0) {
        volume = 0x7F;
        sound = func_800B5C1C(2);
        ch = func_800B5C1C(4);
        D_1F800004->pc += 6;
    } else {
        sound = func_800B5C1C(2);
        pan = func_800B5C1C(4);
        volume = func_800B5C1C(6);
        ch = func_800B5C1C(8);
        D_1F800004->pc += 10;
    }
    ch &= 7;
    D_80072530[ch].sound = sound;
    D_80072530[ch].volume = volume;
    D_80072530[ch].pan = pan;
    D_80072530[ch].h6 = 0;
    func_800AB5A8(sound, 1 << (ch + 8), pan, volume);
}

/* Command C8: A sound that comes from a place: the nearer the leader, the louder. */
void func_800B5F10(void) {
    s32 x = func_800B5C54(3, D_800E14B8[D_1F800004->pc + 9], 0x40);
    s32 z = func_800B5C54(5, D_800E14B8[D_1F800004->pc + 9], 0x20);
    s32 y = func_800B5C54(7, D_800E14B8[D_1F800004->pc + 9], 0x10);
    s32 sound = func_800B5C1C(1);
    s32 volume = func_800B5C1C(10);
    s32 once = func_800B5C1C(12);

    func_800AB3B0(-1, sound, x, z, y, volume, once);
    D_1F800004->pc += 0xE;
}

/* Command C5: ... that comes from the object itself. */
void func_800B6020(void) {
    s32 sound = func_800B5C1C(1);
    s32 volume = func_800B5C1C(3);
    s32 once = func_800B5C1C(5);

    func_800AB3B0(D_800E6474, sound, 0, 0, 0, volume, once);
    D_1F800004->pc += 7;
}

/* Command AC: Change the part of the texture that an object shows (faces, for example); 0: the normal one. */
void func_800B60A4(void) {
    s32 i, n, k;

    i = func_800C6BA4(1);
    if (i != 0xFF) {
        n = func_800B5C1C(2);
        if (!(D_800E2508.objects[i].w38 & 0x4000)) {
            if (n == 0) {
                actorClearFlags(D_800E2508.objects[i].actor, ACTOR_TRANSLUCENT);
                if (D_800E2508.objects[i].w270.bit.split) {
                    actorClearFlags(D_800E2508.objects[i].actor2, ACTOR_TRANSLUCENT);
                }
            } else {
                actorSetFlags(D_800E2508.objects[i].actor, ACTOR_TRANSLUCENT);
                n--;
                if (D_800E2508.objects[i].w270.bit.split) {
                    actorSetFlags(D_800E2508.objects[i].actor2, ACTOR_TRANSLUCENT);
                }
                if (!((D_800E411C >> 6) & 1)) {
                    k = func_800B9E74(i);
                } else {
                    k = func_800B9EB0(i);
                }
                if (k != -1) {
                    actorSetTexture(D_800E2508.objects[i].actor, 1, n, D_800E5598[k].x, D_800E5598[k].y);
                    if (D_800E2508.objects[i].w270.bit.split) {
                        actorSetTexture(D_800E2508.objects[i].actor2, 1, n, D_800E5598[k].x, D_800E5598[k].y);
                    }
                } else {
                    actorSetTexture(D_800E2508.objects[i].actor, 1, n, D_800E5050[D_800E2508.objects[i].model].x, D_800E5050[D_800E2508.objects[i].model].y);
                    if (D_800E2508.objects[i].w270.bit.split) {
                        actorSetTexture(D_800E2508.objects[i].actor2, 1, n, D_800E5050[D_800E2508.objects[i].model].x, D_800E5050[D_800E2508.objects[i].model].y);
                    }
                }
            }
        }
    }
    D_1F800004->pc += 4;
}

/* Command AD: Lean with the floor or not. */
void func_800B6344(void) {
    D_1F800004->w270.bit.upright = D_800E14B8[D_1F800004->pc + 1];
    D_1F800004->pc += 2;
}

/* Command AA: Turn an object around x, y or z. */
void func_800B638C(void) {
    s32 n = func_800C6BA4(2);

    if (n != 0xFF) {
        s32 v = func_800B5C1C(3);

        switch (D_800E14B8[D_1F800004->pc + 1]) {
        case 0:
            D_800E257C[n].rot.vx = v;
            break;
        case 1:
            D_800E257C[n].rot.vy = v;
            break;
        case 2:
            D_800E257C[n].rot.vz = v;
            break;
        }
    }
    D_1F800004->pc += 5;
}

/* Command 27: Turn around x. */
void func_800B64AC(void) {
    s16 v = func_800B5C1C(1);

    D_1F800004->rot.vx = v;
    D_1F800004->pc += 3;
}

/* Command 28: Turn around y. */
void func_800B64E8(void) {
    s16 v = func_800B5C1C(1);

    D_1F800004->rot.vy = v;
    D_1F800004->pc += 3;
}

/* Command 29: Turn around z. */
void func_800B6524(void) {
    s16 v = func_800B5C1C(1);

    D_1F800004->rot.vz = v;
    D_1F800004->pc += 3;
}

/* Command 2A: Draw it further in front or behind. */
void func_800B6560(void) {
    D_1F800004->depth = func_800B5C54(1, D_800E14B8[D_1F800004->pc + 3], 0x80);
    D_1F800004->pc += 4;
}

/* How far an object goes in a frame; running is 2.5 times as fast. */
s32 func_800B65BC(FieldObject *object) {
    if (!(object->w270.bit.running)) {
        return object->speed;
    }
    return object->speed * 2 + (object->speed >> 1);
}

/* Command 85: Walk the party to the places that command DF or 84 chose. Those behind the leader follow the trail first. */
void func_800B65F8(void) {
    VECTOR in, out;
    s32 dist, i, id, cnt;
    s32 hit = 0;
    s32 j, n, idx, dx, dz, y, spd;
    FieldObject *a;
    FieldMap *mh = &D_800E2508;

    cnt = 0;
    for (i = 0; i < 3; i++) {
        id = D_800724F0[i];
        if (id != 0xFF) {
            a = &mh->objects[id];
            spd = a->speed;
            switch (D_800E3A50.gather[i].state) {
            case 0:
                dx = a->x.h.hi;
                dz = a->z.h.hi;
                y = a->y.h.hi;
                dist = func_800AF4B4(D_800E6488 - dx, D_800E648C - dz);
                n = i - 1;
                idx = (D_800E3A50.trailEnd[n] - 1) & 0x7F;
                for (j = 0; j < 0x80; j++) {
                    if (func_800AF46C(dx - D_800E25B0[n][idx].x, y - D_800E25B0[n][idx].y, dz - D_800E25B0[n][idx].z) < 0x32) {
                        hit = 1;
                        break;
                    }
                    idx = (idx - 1) & 0x7F;
                }
                in.vx = D_800E25B0[n][idx].x - a->x.h.hi;
                in.vy = D_800E25B0[n][idx].y - a->y.h.hi;
                in.vz = D_800E25B0[n][idx].z - a->z.h.hi;
                VectorNormal(&in, &out);
                a->x.w += out.vx * spd;
                a->y.w += out.vy * spd;
                a->z.w += out.vz * spd;
                dx = D_800E25B0[n][idx].x - a->x.h.hi;
                dz = D_800E25B0[n][idx].z - (a->z.w >> 16);
                if (a->scripts[D_1F800004->slot].keepAngle == 0 && a->turnSpeed) {
                    a->angle = a->hF8 = -func_80027684(dz, dx) & 0xFFF;
                }
                a->triangle = D_800E25B0[n][idx].triangle;
                a->normal.vx = D_800E25B0[n][idx].normalX;
                a->normal.vy = D_800E25B0[n][idx].normalY;
                a->normal.vz = D_800E25B0[n][idx].normalZ;
                a->motion = a->runMotion;
                a->w274.w |= 0x100;
                if (dist < 0x78 || !hit) {
                    D_800E3A50.gather[i].state = 1;
                }
                if (i == 1) {
                    func_800B569C(id, 1);
                }
                break;
            case 1:
                if ((func_800AF4B4(D_800E3A50.gather[i].x - a->x.h.hi, D_800E3A50.gather[i].z - a->z.h.hi) << 4) <= spd * 2) {
                    a->x.w = D_800E3A50.gather[i].x << 16;
                    a->y.w = D_800E3A50.gather[i].y << 16;
                    a->z.w = D_800E3A50.gather[i].z << 16;
                    func_800B06E0(id, D_800E3A50.gather[i].n);
                    a->y.w = D_800E3A50.gather[i].y << 16;
                    a->motion = a->standMotion;
                    if (a->scripts[D_1F800004->slot].keepAngle == 0 && a->turnSpeed) {
                        a->angle = D_800E3A50.gather[i].angle | 0x8000;
                    }
                    D_800E3A50.gather[i].state = 2;
                } else {
                    in.vx = D_800E3A50.gather[i].x - a->x.h.hi;
                    in.vy = D_800E3A50.gather[i].y - a->y.h.hi;
                    in.vz = D_800E3A50.gather[i].z - a->z.h.hi;
                    VectorNormal(&in, &out);
                    a->x.w += out.vx * spd;
                    a->y.w += out.vy * spd;
                    a->z.w += out.vz * spd;
                    a->motion = a->walkMotion;
                    dx = D_800E3A50.gather[i].x - a->x.h.hi;
                    dz = D_800E3A50.gather[i].z - a->z.h.hi;
                    if (a->scripts[D_1F800004->slot].keepAngle == 0 && a->turnSpeed) {
                        a->angle = (-func_80027684(dz, dx) & 0xFFF) | 0x8000;
                    }
                }
                break;
            case 2:
                cnt++;
                break;
            }
            func_800B057C(id, D_800E3A50.gather[i].n);
        } else {
            cnt++;
        }
    }
    if (cnt == 3) {
        D_1F800004->pc++;
        D_800E3A50.bits.w &= ~8;
    }
    D_800E6480 = 1;
}

/* Put the others next to the leader, 45 degrees to each side, and begin new trails. */
void func_800B6C28(void) {
    VECTOR a, b;
    s32 r, i;

    D_800E3A50.trailEnd[1] = 0;
    D_800E3A50.trailEnd[0] = 0;
    r = D_800E2508.objects[D_800E3A50.leader].angle & 0xFFF;
    a.vx = D_800E2508.objects[D_800E3A50.leader].x.w - (func_80025114(r + 0x200) << 11);
    a.vy = D_800E2508.objects[D_800E3A50.leader].y.w;
    a.vz = D_800E2508.objects[D_800E3A50.leader].z.w + (func_80025044(r + 0x200) << 11);
    b.vx = D_800E2508.objects[D_800E3A50.leader].x.w - (func_80025114(r - 0x200) << 11);
    b.vy = D_800E2508.objects[D_800E3A50.leader].y.w;
    b.vz = D_800E2508.objects[D_800E3A50.leader].z.w + (func_80025044(r - 0x200) << 11);
    if (D_800724F0[1] != 0xFF) {
        D_800E2508.objects[D_800724F0[1]].x.w = a.vx;
        D_800E2508.objects[D_800724F0[1]].y.w = a.vy;
        D_800E2508.objects[D_800724F0[1]].z.w = a.vz;
        D_800E2508.objects[D_800724F0[1]].hFC = r - 0x400;
        D_800E2508.objects[D_800724F0[1]].angle = r;
    }
    if (D_800724F0[2] != 0xFF) {
        D_800E2508.objects[D_800724F0[2]].x.w = b.vx;
        D_800E2508.objects[D_800724F0[2]].y.w = b.vy;
        D_800E2508.objects[D_800724F0[2]].z.w = b.vz;
        D_800E2508.objects[D_800724F0[2]].hFC = r - 0x400;
        D_800E2508.objects[D_800724F0[2]].angle = r;
    }
    for (i = 0; i < 0x80; i++)
        func_800B569C(D_800E3A50.leader, 0);
    if (D_800724F0[1] != 0xFF) {
        for (i = 0; i < 0x80; i++)
            func_800B569C(D_800724F0[1], 1);
    }
}

/* Command 86: After a scene: the party goes back to the leader. First call: choose the places. */
void func_800B6FA8(void) {
    VECTOR v, o;
    s32 i, n, d, ang, spd;
    FieldObject *p;
    Vec3 *a, *b, *c, *e;

    n = 0;
    if (D_800E14B8[D_1F800004->pc + 1] != 1) {
        D_800E3A50.bits.w |= 0x10;
        for (i = 0; i < 3; i++) {
            D_800E3A50.regroup[i].angle = D_800E2508.objects[D_800E3A50.leader].angle & 0xFFF;
            if (D_800724F0[i] != 0xFF) {
                D_800E3A50.regroup[i].done = 0;
            } else {
                D_800E3A50.regroup[i].done = 1;
            }
        }
        D_800E3A50.regroup[0].done = 1;
        a = &D_800E3A50.regroup[0].pos;
        ang = D_800E2508.objects[D_800E3A50.leader].angle & 0xFFF;
        b = (Vec3 *)&D_800E2508.objects[D_800E3A50.leader].x.w;
        a->vx = b->vx;
        a->vy = b->vy;
        a->vz = b->vz;
        c = &D_800E3A50.regroup[1].pos;
        c->vx = D_800E2508.objects[D_800E3A50.leader].x.w - func_80025114(ang + 0x200) * 0x800;
        c->vy = D_800E2508.objects[D_800E3A50.leader].y.w;
        c->vz = D_800E2508.objects[D_800E3A50.leader].z.w + func_80025044(ang + 0x200) * 0x800;
        e = &D_800E3A50.regroup[2].pos;
        e->vx = D_800E2508.objects[D_800E3A50.leader].x.w - func_80025114(ang - 0x200) * 0x800;
        e->vy = D_800E2508.objects[D_800E3A50.leader].y.w;
        e->vz = D_800E2508.objects[D_800E3A50.leader].z.w + func_80025044(ang - 0x200) * 0x800;
        D_1F800004->pc += 2;
    } else {
        for (i = 0; i < 3; i++) {
            if (D_800724F0[i] != 0xFF) {
                p = &D_800E2508.objects[D_800724F0[i]];
                p->w274.w |= 0x100;
                spd = p->speed;
                switch (D_800E3A50.regroup[i].done) {
                case 0:
                    d = func_800AF4B4((D_800E3A50.regroup[i].pos.vx - p->x.w) >> 16, (D_800E3A50.regroup[i].pos.vz - p->z.w) >> 16) << 4;
                    if (!(spd * 2 < d)) {
                        Vec3 *q = &D_800E3A50.regroup[i].pos;

                        p->x.w = q->vx;
                        p->y.w = q->vy;
                        p->z.w = q->vz;
                        p->motion = p->standMotion;
                        p->angle = D_800E3A50.regroup[i].angle | 0x8000;
                        D_800E3A50.regroup[i].done = 1;
                    } else {
                        v.vx = (D_800E3A50.regroup[i].pos.vx - p->x.w) >> 16;
                        v.vy = (D_800E3A50.regroup[i].pos.vy - p->y.w) >> 16;
                        v.vz = (D_800E3A50.regroup[i].pos.vz - p->z.w) >> 16;
                        VectorNormal(&v, &o);
                        p->x.w += o.vx * spd;
                        p->y.w += o.vy * spd;
                        p->z.w += o.vz * spd;
                        p->motion = p->walkMotion;
                        p->angle = (-func_80027684((D_800E3A50.regroup[i].pos.vz - p->z.w) >> 16, (D_800E3A50.regroup[i].pos.vx - p->x.w) >> 16) & 0xFFF) | 0x8000;
                    }
                    break;
                case 1:
                    p->motion = p->standMotion;
                    n++;
                    p->angle = D_800E3A50.regroup[i].angle | 0x8000;
                    break;
                }
            } else {
                n++;
            }
        }
    }
    if (n == 3) {
        func_800B6C28();
        D_800E3A50.bits.w &= ~0x10;
        D_1F800004->pc += 2;
    }
    D_800E6480 = 1;
}

/* Motions from 0x80 on are in the motion file: without one, the standing motion. */
s32 func_800B74B0(FieldObject *object, s32 motion) {
    u16 stand;

    if (object->w270.bit.hasMotionFile) {
        return motion;
    }
    if (!(motion & 0x80)) {
        return motion;
    }
    stand = object->standMotion;
    if (!(stand & 0x80)) {
        return (s16)stand;
    }
    return 1;
}

/* Command BF: Load the special motions of somebody in the party. The second call waits until they are there. */
void func_800B74FC(void) {
    s32 n, k, id;
    MotionFile *f;

    if (D_800E14B8[D_1F800004->pc + 1] == 0) {
        if (func_800BDC54() == -1) {
            D_800E6480 = 1;
            return;
        }
        n = func_800C6BA4(2);
        if (n != 0xFF && (k = func_800B9E74(n)) != -1) {
            if (D_800E2508.objects[n].w270.bit.hasMotionFile) {
                func_80044EE0(0);
                D_800E2508.objects[n].motion = D_800E2508.objects[n].standMotion;
                D_800E2508.objects[n].w274.w |= 0x100;
                actorStartMotion(D_800E2508.objects[n].actor, func_800B74B0(&D_800E2508.objects[n], D_800E2508.objects[n].standMotion), 0);
                actorUpdateMotion(D_800E2508.objects[n].actor);
                if (D_800E2508.objects[n].w270.bit.split) {
                    actorStartMotion(D_800E2508.objects[n].actor2, func_800B74B0(&D_800E2508.objects[n], D_800E2508.objects[n].standMotion), 0);
                    actorUpdateMotion(D_800E2508.objects[n].actor2);
                }
                func_8003D504(D_800E2508.objects[n].motionFile);
            }
            id = D_8006EBC8.chars[D_8007E6C0[k]].portrait + 0x795;
            D_800E25A8 = 1;
            func_80044EE0(0);
            func_8004582C(5);
            D_800E2508.objects[n].motionFile = func_8003D8F4(0x8000, 0, 2);
            D_800E2508.objects[n].w270.bit.hasMotionFile = 1;
            func_80045F14(id, D_800E2508.objects[n].motionFile, 0);
            D_1F800004->pc += 3;
        } else {
            D_800E6480 = 1;
            D_1F800004->pc += 5;
        }
    } else {
        if (D_800E546C != 0) {
            func_80044EE0(0);
        }
        if (func_80044EE0(1) != 0) {
            D_800E6480 = 1;
            return;
        }
        func_80044EE0(0);
        n = func_800C6BA4(-1);
        f = D_800E2508.objects[n].motionFile;
        actorSetMoreMotions(D_800E2508.objects[n].actor, (void *)((s32)f + f->motions));
        scriptSetMore(D_800E2508.objects[n].actor, (u8 *)f + f->w8);
        if (D_800E2508.objects[n].w270.bit.split) {
            f = D_800E2508.objects[n].motionFile;
            actorSetMoreMotions(D_800E2508.objects[n].actor2, (void *)((s32)f + f->motions));
            scriptSetMore(D_800E2508.objects[n].actor2, (u8 *)f + f->w8);
        }
        D_800E25A8 = 0;
        D_1F800004->pc += 2;
    }
}

/* Command C0: Give the motions back. */
void func_800B78E0(void) {
    s32 n;

    if (func_800BDC54() == -1) {
        D_800E6480 = 1;
        return;
    }
    n = func_800C6BA4(1);
    if (n != 0xFF) {
        FieldMap *g = &D_800E2508;

        if (g->objects[n].w270.bit.hasMotionFile) {
            if (((u16)g->objects[n].lastMotion & 0x80) || g->objects[n].actor->blendTime != 0) {
                D_800E6480 = 1;
                return;
            }
            actorClearMoreMotions(g->objects[n].actor);
            if (g->objects[n].w270.bit.split) {
                actorClearMoreMotions(g->objects[n].actor2);
            }
            func_8003D504(g->objects[n].motionFile);
            g->objects[n].w270.bit.hasMotionFile = 0;
        }
    }
    D_1F800004->pc += 2;
}

/* Command DD: Load more sounds; the second call waits. */
void func_800B7A24(void) {
    s32 id;

    if (D_800E14B8[D_1F800004->pc + 1] == 0) {
        if (func_800BDC54() == -1) {
            D_800E6480 = 1;
            return;
        }
        id = func_800B5C1C(2) + 0x8B;
        func_80044EE0(0);
        func_8004582C(10);
        func_80045F14(id, D_800E5FA0 = func_8003D8F4(func_80044924(id), 0, 2), 0);
        func_8004582C(5);
        D_800E5798 = 1;
        D_1F800004->pc += 4;
        return;
    }
    if (func_80044EE0(1) != 0) {
        D_800E6480 = 1;
        return;
    }
    func_80044EE0(0);
    func_8004AC00(D_800E5FA0, 1);
    func_8003D504(D_800E5FA0);
    D_800E5798 = 0;
    D_1F800004->pc += 2;
}

/* Command C1: Load motions from a file by number. */
void func_800B7B58(void) {
    s32 id, k, sz;
    MotionFile *h;

    if (D_800E14B8[D_1F800004->pc + 1] == 0) {
        if (func_800BDC54() == -1) {
            D_800E6480 = 1;
            return;
        }
        id = func_800C6BA4(2);
        k = func_800B5C1C(3);
        if (!(k & 0x100)) {
            k = (k & 0xFF) + 0x7D6;
            sz = 0xC000;
        } else {
            k = (k & 0xFF) + 0x795;
            sz = 0x8000;
        }
        if (id != 0xFF) {
            if (D_800E2508.objects[id].w270.bit.hasMotionFile) {
                D_800E2508.objects[id].motion = D_800E2508.objects[id].standMotion;
                D_800E2508.objects[id].w274.w |= 0x100;
                actorStartMotion(D_800E2508.objects[id].actor, func_800B74B0(&D_800E2508.objects[id], D_800E2508.objects[id].standMotion), 0);
                actorUpdateMotion(D_800E2508.objects[id].actor);
                if (D_800E2508.objects[id].w270.bit.split) {
                    actorStartMotion(D_800E2508.objects[id].actor2, func_800B74B0(&D_800E2508.objects[id], D_800E2508.objects[id].standMotion), 0);
                    actorUpdateMotion(D_800E2508.objects[id].actor2);
                }
                func_8003D504(D_800E2508.objects[id].motionFile);
            }
            D_800E25A8 = 1;
            func_80044EE0(0);
            func_8004582C(5);
            D_800E2508.objects[id].motionFile = func_8003D8F4(sz, 0, 2);
            D_800E2508.objects[id].w270.bit.hasMotionFile = 1;
            func_80045F14(k, D_800E2508.objects[id].motionFile, 0);
            D_1F800004->pc += 5;
        } else {
            D_800E6480 = 1;
            D_1F800004->pc += 7;
        }
    } else {
        if (func_80044EE0(1) != 0) {
            D_800E6480 = 1;
            return;
        }
        func_80044EE0(0);
        id = func_800C6BA4(-3);
        h = D_800E2508.objects[id].motionFile;
        actorSetMoreMotions(D_800E2508.objects[id].actor, (void *)((s32)h + h->motions));
        scriptSetMore(D_800E2508.objects[id].actor, (u8 *)h + h->w8);
        if (D_800E2508.objects[id].w270.bit.split) {
            h = D_800E2508.objects[id].motionFile;
            actorSetMoreMotions(D_800E2508.objects[id].actor2, (void *)((s32)h + h->motions));
            scriptSetMore(D_800E2508.objects[id].actor2, (u8 *)h + h->w8);
        }
        D_800E25A8 = 0;
        D_1F800004->pc += 2;
    }
}

/* Command BE: Wait until the party stands still, but not longer than 240 frames. */
void func_800B7EF8(void) {
    s32 i, n;

    if (!((D_800E411C >> 3) & 1)) {
        if (D_800E5630 == 0) {
            D_800E5462 = 0xF0;
        } else {
            D_800E5462--;
        }
        D_800E5630 = 1;
        for (i = 0, n = 0; i < 3; i++) {
            if (D_800724F0[i] == 0xFF) {
                n++;
            } else if (D_800E2508.objects[D_800724F0[i]].motion != 2) {
                if (D_800E2508.objects[D_800724F0[i]].motion != 3) {
                    n++;
                }
            }
        }
        if (n == 3 || D_800E5462 == 0) {
            D_800E3A50.bits.w |= 0x10;
            D_1F800004->pc += 1;
            D_800E5630 = 0;
        }
    }
    D_800E6480 = 1;
}

/* Command DF: Choose places for the party: the leader at x, z, the others behind. */
void func_800B8020(void) {
    SVECTOR a, c, unused; /* FAKE: `unused` sets the frame size */
    s16 r;
    s32 ang;
    s32 i = 0;
    s32 z;

    if (D_800E3A50.bits.bit.b3 == 0) {
        D_800E3A50.bits.bit.b3 = 1;
        D_800E3A50.bits.bit.b4 = 1;
        D_800E6488 = D_800E2508.objects[D_800E3A50.leader].x.h.hi;
        D_800E648C = D_800E2508.objects[D_800E3A50.leader].z.h.hi;
        r = func_800B5C1C(6);
        D_800E3A50.gather[2].angle = D_800E3A50.gather[1].angle = D_800E3A50.gather[0].angle = r;
        ang = r;
        D_800E3A50.gather[2].n = D_800E3A50.gather[1].n = D_800E3A50.gather[0].n = D_800E14B8[D_1F800004->pc + 8];
        D_800E3A50.gather[0].x = func_800B5C54(1, D_800E14B8[D_1F800004->pc + 5], 0x80);
        D_800E3A50.gather[0].z = func_800B5C54(3, D_800E14B8[D_1F800004->pc + 5], 0x40);
        D_800E3A50.gather[1].x = ((D_800E3A50.gather[0].x << 16) - (func_80025114(ang + 0x200) << 11)) >> 16;
        D_800E3A50.gather[1].z = ((D_800E3A50.gather[0].z << 16) + (func_80025044(ang + 0x200) << 11)) >> 16;
        D_800E3A50.gather[2].x = ((D_800E3A50.gather[0].x << 16) - (func_80025114(ang - 0x200) << 11)) >> 16;
        D_800E3A50.gather[2].z = ((D_800E3A50.gather[0].z << 16) + (func_80025044(ang - 0x200) << 11)) >> 16;
        for (; i < 3; i++) {
            if (D_800724F0[i] != 0xFF) {
                D_800E3A50.gather[i].state = 0;
                if (func_800AEA18(D_800E3A50.gather[i].x, D_800E3A50.gather[i].z, &a, (VECTOR *)&c, D_800E3A50.gather[i].n, 0) != -1) {
                    D_800E3A50.gather[i].y = a.vy;
                } else {
                    D_800E3A50.gather[i].y = D_800E2508.objects[D_800E3A50.leader].y.w >> 16;
                }
            } else {
                D_800E3A50.gather[i].state = 1;
            }
        }
        {
            s16 one, q;

            do { /* FAKE: only steers register allocation */
                one = 1;
                q = D_800E3A50.bits.bit.b4;
            } while (0);
            D_800E3A50.gather[0].state = one;
            if (q == 1) {
                D_800E3A50.gather[2].state = q;
                D_800E3A50.gather[1].state = q;
                asm volatile("" : : "r"(one)); /* FAKE: keeps `one` alive */
            }
        }
        D_1F800004->pc += 9;
    }
    D_800E6480++;
}

/* Command 84: ... each with a place of its own. */
void func_800B82E0(void) {
    FieldState *p;
    SVECTOR a, c, unused; /* FAKE: `unused` sets the frame size */
    s32 i;
    s16 one, q;

    if (D_800E3A50.bits.bit.b3 == 0) {
        D_800E3A50.bits.bit.b3 = 1;
        D_800E3A50.bits.bit.b4 = 1;
        D_800E6488 = D_800E257C[D_800E3A50.leader].x.h.hi;
        D_800E648C = D_800E257C[D_800E3A50.leader].z.h.hi;
        D_800E3A50.gather[0].x = func_800B5C54(1, D_800E14B8[D_1F800004->pc + 0xD], 0x80);
        D_800E3A50.gather[0].z = func_800B5C54(3, D_800E14B8[D_1F800004->pc + 0xD], 0x40);
        D_800E3A50.gather[1].x = func_800B5C54(5, D_800E14B8[D_1F800004->pc + 0xD], 0x20);
        D_800E3A50.gather[1].z = func_800B5C54(7, D_800E14B8[D_1F800004->pc + 0xD], 0x10);
        D_800E3A50.gather[2].x = func_800B5C54(9, D_800E14B8[D_1F800004->pc + 0xD], 0x8);
        D_800E3A50.gather[2].z = func_800B5C54(11, D_800E14B8[D_1F800004->pc + 0xD], 0x4);
        D_800E3A50.gather[0].angle = func_800B5C1C(0xE);
        D_800E3A50.gather[1].angle = func_800B5C1C(0x10);
        D_800E3A50.gather[2].angle = func_800B5C1C(0x12);
        D_800E3A50.gather[0].n = D_800E14B8[D_1F800004->pc + 0x14];
        D_800E3A50.gather[1].n = D_800E14B8[D_1F800004->pc + 0x15];
        D_800E3A50.gather[2].n = D_800E14B8[D_1F800004->pc + 0x16];
        for (i = 0; i < 3; i++) {
            if (D_800724F0[i] != 0xFF) {
                D_800E3A50.gather[i].state = 0;
                func_800AEA18(D_800E3A50.gather[i].x, D_800E3A50.gather[i].z, &a, (VECTOR *)&c, D_800E3A50.gather[i].n, 0);
                do { /* FAKE: only steers scheduling */
                    D_800E3A50.gather[i].y = a.vy;
                } while (0);
            } else {
                D_800E3A50.gather[i].state = 1;
            }
        }
        p = &D_800E3A50;
        one = 1;
        q = p->bits.bit.b4;
        p->gather[0].state = one;
        if (q == 1) {
            p->gather[2].state = q;
            p->gather[1].state = q;
            __asm__("" : : "r"(one)); /* FAKE: keeps the two constants 1 apart */
        }
        D_1F800004->pc += 0x17;
    }
    if (p) { /* FAKE: leaves no code, decides the delay slot of the first branch */
        i = 1;
    }
    D_800E6480++;
}

/* Command 83: How far the picture scrolls. */
void func_800B857C(void) {
    D_800E3A50.maxX = func_800B5C54(1, D_800E14B8[D_1F800004->pc + 9], 0x80);
    D_800E3A50.minX = func_800B5C54(3, D_800E14B8[D_1F800004->pc + 9], 0x40);
    D_800E3A50.maxY = func_800B5C54(5, D_800E14B8[D_1F800004->pc + 9], 0x20);
    D_800E3A50.minY = func_800B5C54(7, D_800E14B8[D_1F800004->pc + 9], 0x10);
    D_1F800004->pc += 10;
}

/* Command 26: Put the object at x, z, y. */
void func_800B865C(void) {
    s32 v;
    FieldObject *c;

    D_1F800004->x.w = func_800B5C54(1, D_800E14B8[D_1F800004->pc + 7], 0x80) << 16;
    D_1F800004->z.w = func_800B5C54(3, D_800E14B8[D_1F800004->pc + 7], 0x40) << 16;
    v = func_800B5C54(5, D_800E14B8[D_1F800004->pc + 7], 0x20);
    c = D_1F800004;
    c->w38 |= 0x40;
    c->y.w = v << 16;
    v = c->y.w;
    if (D_800E546C != 0) {
        func_800B06E0(D_800E6474, 0);
    } else if (c->w270.bit.b19) {
        func_800B057C(D_800E6474, 0);
    }
    D_1F800004->y.w = v;
    D_1F800004->w270.w |= 0x10000;
    D_1F800004->pc += 8;
}

/* Command 25: Put it at x, z on a floor. */
void func_800B878C(void) {
    D_1F800004->x.w = func_800B5C54(1, D_800E14B8[D_1F800004->pc + 5], 0x80) << 16;
    D_1F800004->z.w = func_800B5C54(3, D_800E14B8[D_1F800004->pc + 5], 0x40) << 16;
    D_1F800004->w38 &= ~0x40;
    func_800B06E0(D_800E6474, func_800B5C1C(6));
    D_1F800004->w270.w |= 0x10000;
    D_1F800004->pc += 8;
}

/* Command 22: variable = sine * number */
void func_800B8854(void) {
    s32 v = func_800B5BEC(1) & 0xFFFF;
    s32 a = func_800B5C54(3, D_800E14B8[D_1F800004->pc + 7], 0x40);
    s32 b = func_800B5C54(5, D_800E14B8[D_1F800004->pc + 7], 0x20);

    func_800B5B98(v, (func_80025044(a) * b) >> 12);
    D_1F800004->pc += 8;
}

/* Command FE 78: Play music with a volume. */
void func_800B8910(void) {
    s32 a;

    if (D_800E546C != 0) {
        D_80076688 = func_800B5C1C(3);
        D_800E60C8 = 1;
        D_800E5614 = func_800B5C1C(1);
        D_1F800004->pc += 5;
        return;
    }
    if (func_800BDC54() == -1) {
        D_800E6480 = 1;
        D_1F800004->pc--;
        return;
    }
    a = func_800B5C1C(1);
    D_8007257C = 1;
    if (func_8001BF48(a, 0, 0, func_800B5C1C(3)) == 0) {
        D_800E6470++;
        D_1F800004->pc += 5;
        return;
    }
    D_800E6480 = 1;
    D_1F800004->pc--;
}

/* Command 88: Play music. 0xFF: none. */
void func_800B8A30(void) {
    s32 a;

    if (D_800E546C != 0) {
        D_80076688 = 0x7F;
        D_800E60C8 = 1;
        D_800E5614 = func_800B5C1C(1);
        D_1F800004->pc += 3;
        return;
    }
    if (func_800BDC54() != -1) {
        a = func_800B5C1C(1);
        if (a != 0xFF) {
            s32 r = func_8001B788(a);

            if (r == 1) {
                D_8007257C = r;
            }
        }
        if (func_8001BF6C(a, 0, 0) == 0) {
            D_800E6470++;
            D_1F800004->pc += 3;
            return;
        }
    }
    D_800E6480 = 1;
}

/* Command 89: Load music for later. */
void func_800B8B24(void) {
    if (func_800BDC54() != -1 && func_8001BF6C(func_800B5C1C(1), 0, 0) == 0) {
        D_1F800004->pc += 5;
    } else {
        D_800E6480 = 1;
    }
}

/* Command 8A: Wait until no music is being loaded. */
void func_800B8B98(void) {
    if (D_8007E784 == -1) {
        D_1F800004->pc++;
        return;
    }
    D_800E6480 = 1;
}

/* Command 87: Color of the water. */
void func_800B8BD8(void) {
    D_800E3A50.waterColor.r = func_800B5C1C(1);
    D_800E3A50.waterColor.g = func_800B5C1C(3);
    D_800E3A50.waterColor.b = func_800B5C1C(5);
    D_1F800004->pc += 7;
}

/* Command 23: variable = cosine * number */
void func_800B8C38(void) {
    s32 v = func_800B5BEC(1) & 0xFFFF;
    s32 a = func_800B5C54(3, D_800E14B8[D_1F800004->pc + 7], 0x40);
    s32 b = func_800B5C54(5, D_800E14B8[D_1F800004->pc + 7], 0x20);

    func_800B5B98(v, (func_80025114(a) * b) >> 12);
    D_1F800004->pc += 8;
}

/* Command 8B: Radius and height of the object. */
void func_800B8CF4(void) {
    D_1F800004->radius = func_800B5C1C(1);
    D_1F800004->height = func_800B5C1C(3);
    D_1F800004->pc += 5;
}

/* Command 8C: It is a box, this wide and long. */
void func_800B8D44(void) {
    D_1F800004->width = func_800B5C1C(1);
    D_1F800004->length = func_800B5C1C(3);
    D_1F800004->pc += 5;
}

/* Command 8D: Whether it is in the way: 0: yes, 1: no; 2 and 3: with flag 0x1000 too, to talk to it from any side. */
void func_800B8D94(void) {
    FieldObject *c = D_1F800004;

    switch (D_800E14B8[c->pc + 1]) {
    case 0:
        c->w38 |= 0x200;
        break;
    case 1:
        c->w38 &= ~0x200;
        break;
    case 2:
        c->w38 |= 0x1200;
        break;
    case 3:
        c->w38 &= ~0x1200;
        break;
    }
    D_1F800004->pc += 2;
}

/* Command 92: Make a layer of the background semitransparent. */
void func_800B8E4C(void) {
    s32 b = D_800E14B8[D_1F800004->pc + 1];
    s32 id = func_800B5C1C(2);
    s32 i, j;

    DrawSync(0);
    for (i = 0; i < D_800E2508.nruns; i++) {
        if (D_800E2508.runLayer[i] == id) {
            for (j = D_800E2508.runStart[i]; j < D_800E2508.runStart[i + 1]; j++) {
                func_80011474(&D_800E2508.tiles[j].p[0].sprite, b);
                func_80011474(&D_800E2508.tiles[j].p[1].sprite, b);
            }
        }
    }
    D_1F800004->pc += 4;
}

/* Command C3: variables = how far the picture has scrolled */
void func_800B8FAC(void) {
    func_800B5B98(func_800B5BEC(1), D_800E39E4[0]);
    func_800B5B98(func_800B5BEC(3), D_800E39E4[1]);
    D_1F800004->pc += 5;
}

/* Command C2: Color of a layer. */
void func_800B9020(void) {
    s32 id = func_800B5C1C(1);
    s32 r = func_800B5C1C(3);
    s32 g = func_800B5C1C(5);
    s32 b = func_800B5C1C(7);
    s32 i, j;

    D_800E3A50.colors[id].r = r;
    D_800E3A50.colors[id].g = g;
    D_800E3A50.colors[id].b = b;
    DrawSync(0);
    for (i = 0; i < D_800E2508.nruns; i++) {
        if (D_800E2508.runLayer[i] == id) {
            for (j = D_800E2508.runStart[i]; j < D_800E2508.runStart[i + 1]; j++) {
                D_800E2508.tiles[j].p[0].sprite.r0 = r;
                D_800E2508.tiles[j].p[0].sprite.g0 = g;
                D_800E2508.tiles[j].p[0].sprite.b0 = b;
                D_800E2508.tiles[j].p[1].sprite.r0 = r;
                D_800E2508.tiles[j].p[1].sprite.g0 = g;
                D_800E2508.tiles[j].p[1].sprite.b0 = b;
            }
        }
    }
    D_1F800004->pc += 9;
    D_800E6480 = 1;
}

/* Command 91: Switch bit 5 of the state. */
void func_800B91C4(void) {
    D_800E3A50.bits.bit.b5 = D_800E14B8[D_1F800004->pc + 1];
    D_1F800004->pc += 2;
}

/* Command 8F: Let the picture move in waves. */
void func_800B9218(void) {
    func_800AD664(0);
    D_1F800004->pc += 0x11;
}

/* Command 90: Waves in the picture: let them become flat, wait for it, stop them, begin. */
void func_800B9254(void) {
    switch (D_800E14B8[D_1F800004->pc + 1]) {
    case 0:
        func_800ADD68(0, 0, 0, 0, 0, 0, func_800B5C1C(2));
        D_800E3A50.wavesEnd = 1;
        D_1F800004->pc += 4;
        break;
    case 1:
        if (D_800E3A50.waves == 0) {
            D_1F800004->pc += 2;
        }
        break;
    case 2:
        D_800E3A50.waves = 0;
        DrawSync(0);
        D_1F800004->pc += 2;
        break;
    case 3:
        DrawSync(0);
        func_800AE748();
        D_1F800004->pc += 2;
        break;
    }
    D_800E6480 = 1;
}

/* Command 94: If somebody is in the party (not: go to the number that follows; so do all the `if` commands). */
void func_800B9384(void) {
    s32 v = func_800B5C1C(1);
    s32 i = 0;
    FieldObject *c = D_1F800004;
    s32 *t = D_8007E6C0;

    for (; i < 3; i++, t++) {
        if (v == *t) {
            c->pc += 5;
            return;
        }
    }
    D_1F800004->pc = func_800B5BEC(3);
}

/* 0: the bit in w37BC is set. */
s32 func_800B9408(s32 character) {
    if (character < 0x2C) {
        if (D_8006EBC8.w37BC[character >> 5] & (1 << (character & 0x1F))) {
            return 0;
        }
    }
    return -1;
}

/* 0: is there, or the bit in w37BC is set. */
s32 func_800B9450(s32 character) {
    if (character < 0x2C) {
        if ((D_8006EBC8.w37BC[character >> 5] | (u32)D_8006EBC8.recruited[character >> 5]) & (1 << (character & 0x1F))) {
            return 0;
        }
    }
    return -1;
}

/* 0: the bit in w37C8 was set and the character is not there; the bit is cleared. */
s32 func_800B94A0(s32 character) {
    if (character < 0x2C) {
        if ((D_8006EBC8.w37C8[character >> 5] & ~(u32)D_8006EBC8.recruited[character >> 5]) & (1 << (character & 0x1F))) {
            D_8006EBC8.w37C8[character >> 5] &= ~(1 << (character & 0x1F));
            return 0;
        }
        D_8006EBC8.w37C8[character >> 5] &= ~(1 << (character & 0x1F));
    }
    return -1;
}

/* Somebody joins ... */
void func_800B950C(s32 character) {
    if (character < 0x2C) {
        D_8006EBC8.recruited[character >> 5] |= 1 << (character & 0x1F);
    }
}

/* ... leaves. */
void func_800B954C(s32 character) {
    if (character < 0x2C) {
        D_8006EBC8.recruited[character >> 5] &= ~(1 << (character & 0x1F));
    }
}

/* Is not available for now ... */
void func_800B9590(s32 character) {
    if (character < 0x2C) {
        D_8006EBC8.gone[character >> 5] |= 1 << (character & 0x1F);
    }
}

/* ... is again. */
void func_800B95D0(s32 character) {
    if (character < 0x2C) {
        D_8006EBC8.gone[character >> 5] &= ~(1 << (character & 0x1F));
    }
}

/* Set a bit for a character in w3794. */
void func_800B9614(s32 character) {
    if (character < 0x2C) {
        D_8006EBC8.w3794[character >> 5] |= 1 << (character & 0x1F);
    }
}

/* Clear it. */
void func_800B9654(s32 character) {
    if (character < 0x2C) {
        D_8006EBC8.w3794[character >> 5] &= ~(1 << (character & 0x1F));
    }
}

/* Command 95: If a character has joined. */
void func_800B9698(void) {
    if (func_8001C09C(func_800B5C1C(1)) == 0) {
        D_1F800004->pc += 5;
    } else {
        D_1F800004->pc = func_800B5BEC(3);
    }
}

/* Command E5: If the bit in w37BC is set. */
void func_800B96F4(void) {
    if (func_800B9408(func_800B5C1C(1)) == 0) {
        D_1F800004->pc += 5;
    } else {
        D_1F800004->pc = func_800B5BEC(3);
    }
}

/* Command E6: If a character has joined, or the bit in w37BC is set. */
void func_800B9750(void) {
    if (func_800B9450(func_800B5C1C(1)) == 0) {
        D_1F800004->pc += 5;
    } else {
        D_1F800004->pc = func_800B5BEC(3);
    }
}

/* Command E8: If the bit in w37C8 was set. */
void func_800B97AC(void) {
    if (func_800B94A0(func_800B5C1C(1)) == 0) {
        D_1F800004->pc += 5;
    } else {
        D_1F800004->pc = func_800B5BEC(3);
    }
}

/* Command 96: Somebody joins. */
void func_800B9808(void) {
    func_800B950C(func_800B5C1C(1));
    D_1F800004->pc += 3;
}

/* Command 97: Somebody leaves. */
void func_800B984C(void) {
    func_800B954C(func_800B5C1C(1));
    D_1F800004->pc += 3;
}

/* Command 98: variable = place in the party, -1: not in it */
void func_800B9890(void) {
    s32 v = func_800B5C1C(3);
    s32 i;

    for (i = 0; i < 3; i++) {
        if (v == D_8007E6C0[i]) {
            func_800B5B98(func_800B5BEC(1), i);
            D_1F800004->pc += 5;
            return;
        }
    }
    func_800B5B98(func_800B5BEC(1), -1);
    D_1F800004->pc += 5;
}

/* Command D7: End a program (an effect) with this name of four letters, "0000": all. */
void func_800B9940(void) {
    s32 pc = D_1F800004->pc;
    s32 key;
    Resource *res;

    key = D_800E14B8[pc + 1];
    key |= D_800E14B8[pc + 2] << 8;
    key |= D_800E14B8[pc + 3] << 16;
    key |= D_800E14B8[pc + 4] << 24;
    if (key == 0x30303030) {
        func_80032D78(0);
        func_80029F58(0);
    } else {
        res = func_80041F0C(0x10, key);
        if (res != 0) {
            func_80029F58(res);
        }
    }
    D_1F800004->pc += 5;
}

/* Command D3: Start a program with this name. */
void func_800B99EC(void) {
    s32 pc = D_1F800004->pc;
    s32 key;

    key = D_800E14B8[pc + 1];
    key |= D_800E14B8[pc + 2] << 8;
    key |= D_800E14B8[pc + 3] << 16;
    key |= D_800E14B8[pc + 4] << 24;
    if (func_80041F0C(0x10, key) != 0) {
        func_8002A228(key);
    }
    D_1F800004->pc += 5;
}

/* Command B6: Start the particles with this name of four letters. */
void func_800B9A84(void) {
    s32 pc = D_1F800004->pc;
    s32 key;
    Resource *res;

    key = D_800E14B8[pc + 1];
    key |= D_800E14B8[pc + 2] << 8;
    key |= D_800E14B8[pc + 3] << 16;
    key |= D_800E14B8[pc + 4] << 24;
    res = func_80041F0C(10, key);
    if (res != 0) {
        func_8003B594(res);
    }
    D_1F800004->pc += 5;
}

/* Command DE: ... at a bone of an object. */
void func_800B9B10(void) {
    SVECTOR *place;
    MATRIX *m;
    s32 n = func_800C6BA4(5);

    if (n != 0xFF) {
        s32 pc = D_1F800004->pc;
        s32 key;
        Resource *res;

        key = D_800E14B8[pc + 1];
        key |= D_800E14B8[pc + 2] << 8;
        key |= D_800E14B8[pc + 3] << 16;
        key |= D_800E14B8[pc + 4] << 24;
        res = func_80041F0C(10, key);
        if (res != 0) {
            actorGetPoint(D_800E257C[n].actor, func_800B5C1C(6), (s32 *)&place, &m);
            m->t[0] += place->vx;
            m->t[1] += place->vy;
            m->t[2] += place->vz;
            func_8003B550(res, m);
            func_8003B594(res);
        }
    }
    D_1F800004->pc += 8;
}

/* Command 9B: ... at the object. */
void func_800B9C44(void) {
    s32 i = func_800C6BA4(5);
    s32 key;
    Resource *res;

    if (i != 0xFF) {
        s32 pc = D_1F800004->pc;

        key = D_800E14B8[pc + 1];
        key |= D_800E14B8[pc + 2] << 8;
        key |= D_800E14B8[pc + 3] << 16;
        key |= D_800E14B8[pc + 4] << 24;
        res = func_80041F0C(10, key);
        if (res != 0) {
            func_8003B550(res, (MATRIX *)((s32)D_800E257C[i].actor->bones + 0x24));
            func_8003B594(res);
        }
    }
    D_1F800004->pc += 6;
}

/* End particles, "0000": all. Those in the air vanish at once, or only no new ones come. */
void func_800B9D28(s32 atOnce) {
    s32 pc = D_1F800004->pc;
    s32 key;
    Resource *res;

    key = D_800E14B8[pc + 1];
    key |= D_800E14B8[pc + 2] << 8;
    key |= D_800E14B8[pc + 3] << 16;
    key |= D_800E14B8[pc + 4] << 24;
    res = 0;
    if (key == 0x30303030) {
        while ((res = func_8004208C(res, 10, 0)) != 0) {
            func_8003B8C8(res);
            func_8003BEC4(func_80041F6C(res), 1);
        }
    } else {
        res = func_80041F0C(10, key);
        if (res != 0) {
            if (atOnce == 0) {
                func_8003B610(res);
            } else {
                func_8003B8C8(res);
            }
        }
    }
    D_1F800004->pc += 5;
}

/* Command E7: End particles at once. */
void func_800B9E34(void) {
    func_800B9D28(1);
}

/* Command 9C: Make no new particles. */
void func_800B9E54(void) {
    func_800B9D28(0);
}

/* Which of the party an object is, -1: none. */
s32 func_800B9E74(s32 object) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (D_800724F0[i] == object) {
            return i;
        }
    }
    return -1;
}

/* ... in the party as it was before it was sorted for a scene. */
s32 func_800B9EB0(s32 object) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (D_80072520[i] == object) {
            return i;
        }
    }
    return -1;
}

/* Command 9A: If this object is somebody in the party, but not this character. */
void func_800B9EEC(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (D_800724F0[i] == D_800E6474) {
            if (D_8007E6C0[i] == func_800B5C1C(1)) {
                D_1F800004->pc = func_800B5BEC(3);
            } else {
                D_1F800004->pc += 5;
            }
            return;
        }
    }
    D_1F800004->pc += 5;
}

/* Command 99: variable = character at a place of the party */
void func_800B9FA4(void) {
    s32 v = func_800B5BEC(1) & 0xFFFF;

    func_800B5B98(v, D_8007E6C0[func_800B5C1C(3)]);
    D_1F800004->pc += 5;
}

/* Command 93: 0: it has a shadow, 1: it has none. */
void func_800BA014(void) {
    FieldObject *c = D_1F800004;

    if (D_800E14B8[c->pc + 1] == 0) {
        c->w38 &= ~0x400;
    } else {
        c->w38 |= 0x400;
    }
    D_1F800004->pc += 2;
}

/* Command 8E: Flag 0x100; nothing that uses it has been found. */
void func_800BA07C(void) {
    FieldObject *c = D_1F800004;

    if (D_800E14B8[c->pc + 1] == 0) {
        c->w38 |= 0x100;
    } else {
        c->w38 &= ~0x100;
    }
    D_1F800004->pc += 2;
}

/* Command 24: variable = angle of a direction */
void func_800BA0E4(void) {
    s32 v = func_800B5BEC(1) & 0xFFFF;
    s32 a = func_800B5C54(3, D_800E14B8[D_1F800004->pc + 7], 0x40);
    s32 b = func_800B5C54(5, D_800E14B8[D_1F800004->pc + 7], 0x20);

    func_800B5B98(v, (s16)func_80027684(a, b));
    D_1F800004->pc += 8;
}

/* Command 1E: variable = random, 0 to 0x7FFF */
void func_800BA19C(void) {
    s32 v = func_800B5BEC(1) & 0xFFFF;

    func_800B5B98(v, rand());
    D_1F800004->pc += 3;
}

/* Command 1F: variable = random, 0 to n */
void func_800BA1F0(void) {
    s32 r = rand();
    s32 v = (r * (func_800B5C1C(3) + 1)) >> 15;

    func_800B5B98(func_800B5BEC(1), v);
    D_1F800004->pc += 5;
}

/* Command 1D: variable >>= n */
void func_800BA25C(void) {
    s32 x = func_800B5B34(func_800B5BEC(1));

    x >>= func_800B5C1C(3);
    func_800B5B98(func_800B5BEC(1), x);
    D_1F800004->pc += 5;
}

/* Command 1C: variable <<= n */
void func_800BA2C8(void) {
    s32 x = func_800B5B34(func_800B5BEC(1));

    x <<= func_800B5C1C(3);
    func_800B5B98(func_800B5BEC(1), x);
    D_1F800004->pc += 5;
}

/* Command 20: variable *= n */
void func_800BA334(void) {
    s32 x = func_800B5B34(func_800B5BEC(1));

    x *= func_800B5C54(3, D_800E14B8[D_1F800004->pc + 5], 0x40);
    func_800B5B98(func_800B5BEC(1), x);
    D_1F800004->pc += 6;
}

/* Command 21: variable /= n; by 0 is by 1 */
void func_800BA3C8(void) {
    s32 x = func_800B5B34(func_800B5BEC(1));
    s32 d = func_800B5C54(3, D_800E14B8[D_1F800004->pc + 5], 0x40);

    if (d == 0) {
        d = 1;
    }
    x /= d;
    func_800B5B98(func_800B5BEC(1), x);
    D_1F800004->pc += 6;
}

/* Command 1B: variable ^= n */
void func_800BA468(void) {
    s32 x = func_800B5B34(func_800B5BEC(1));

    x ^= func_800B5C54(3, D_800E14B8[D_1F800004->pc + 5], 0x40);
    func_800B5B98(func_800B5BEC(1), x);
    D_1F800004->pc += 6;
}

/* Command 1A: variable |= n */
void func_800BA4F8(void) {
    s32 x = func_800B5B34(func_800B5BEC(1));

    x |= func_800B5C54(3, D_800E14B8[D_1F800004->pc + 5], 0x40);
    func_800B5B98(func_800B5BEC(1), x);
    D_1F800004->pc += 6;
}

/* Command 19: variable &= n */
void func_800BA588(void) {
    s32 x = func_800B5B34(func_800B5BEC(1));

    x &= func_800B5C54(3, D_800E14B8[D_1F800004->pc + 5], 0x40);
    func_800B5B98(func_800B5BEC(1), x);
    D_1F800004->pc += 6;
}

/* Command 18: variable-- */
void func_800BA618(void) {
    s32 v = func_800B5B34(func_800B5BEC(1)) - 1;

    func_800B5B98(func_800B5BEC(1), v);
    D_1F800004->pc += 3;
}

/* Command 17: variable++ */
void func_800BA678(void) {
    s32 v = func_800B5B34(func_800B5BEC(1)) + 1;

    func_800B5B98(func_800B5BEC(1), v);
    D_1F800004->pc += 3;
}

/* Command 16: Clear a bit of a variable. */
void func_800BA6D8(void) {
    s32 x = func_800B5B34(func_800B5BEC(1));

    x &= ~(1 << func_800B5C54(3, D_800E14B8[D_1F800004->pc + 5], 0x40));
    func_800B5B98(func_800B5BEC(1), x);
    D_1F800004->pc += 6;
}

/* Command 15: Set a bit of a variable. */
void func_800BA774(void) {
    s32 x = func_800B5B34(func_800B5BEC(1));

    x |= 1 << func_800B5C54(3, D_800E14B8[D_1F800004->pc + 5], 0x40);
    func_800B5B98(func_800B5BEC(1), x);
    D_1F800004->pc += 6;
}

/* Command 14: variable -= n */
void func_800BA80C(void) {
    s32 x = func_800B5B34(func_800B5BEC(1));

    x -= func_800B5C54(3, D_800E14B8[D_1F800004->pc + 5], 0x40);
    func_800B5B98(func_800B5BEC(1), x);
    D_1F800004->pc += 6;
}

/* Command 13: variable += n */
void func_800BA89C(void) {
    s32 x = func_800B5B34(func_800B5BEC(1));

    x += func_800B5C54(3, D_800E14B8[D_1F800004->pc + 5], 0x40);
    func_800B5B98(func_800B5BEC(1), x);
    D_1F800004->pc += 6;
}

/* Command 12: variable = 0 */
void func_800BA92C(void) {
    func_800B5B98(func_800B5BEC(1), 0);
    D_1F800004->pc += 3;
}

/* Command 11: variable = 1 */
void func_800BA974(void) {
    func_800B5B98(func_800B5BEC(1), 1);
    D_1F800004->pc += 3;
}

/* Command 10: variable = n */
void func_800BA9BC(void) {
    s32 v = func_800B5BEC(1) & 0xFFFF;

    func_800B5B98(v, func_800B5C54(3, D_800E14B8[D_1F800004->pc + 5], 0x40));
    D_1F800004->pc += 6;
}

/* Place in the party of a character, -1: none. */
s32 func_800BAA38(s32 character) {
    s32 i;

    if (character == 0xFF) {
        return -1;
    }
    for (i = 0; i < 3; i++) {
        if (D_8007E6C0[i] == 0xFF) {
            return -1;
        }
        if (D_8007E6C0[i] == character) {
            return i;
        }
    }
    return -1;
}

/* Character that an argument means: 0xFF, 0xFE, 0xFD: the third, second, first of the party. */
s32 func_800BAA90(s32 n) {
    if (n == 0xFF) {
        return D_8007E6C8;
    }
    if (n == 0xFE) {
        return D_8007E6C4;
    }
    if (n == 0xFD) {
        return D_8007E6C0[0];
    }
    if (n == 0xFC) {
        return 0xFF;
    }
    if (n < 0x2C) {
        return n;
    }
    return 0xFF;
}

/* Command 2F: Look in one of eight directions. */
void func_800BAB04(void) {
    FieldObject *c = D_1F800004;
    s32 f;
    s32 v = D_800E14B8[c->pc + 1];

    f = D_800E546C;
    c->angle = ((v << 9) & 0xFFF) | 0x8000;
    if (f == 0) {
        c->w270.w |= 0x4000;
    }
    D_1F800004->pc += 2;
}

/* Command 30: Look in a direction. */
void func_800BAB6C(void) {
    FieldObject *p, *q;
    s32 v;

    v = func_800B5C1C(1);
    p = D_1F800004;
    p->angle = (s16)((v & 0xFFF) | 0x8000);
    if (D_800E546C == 0) {
        p->w270.w = (s32)p->w270.w | 0x4000;
    }
    q = D_1F800004;
    q->pc = q->pc + 3;
}

/* Command 32: Turn right or left. */
void func_800BABD4(void) {
    s32 a = func_800B5C1C(2);
    FieldObject *c;

    if (a >= 0x800) {
        a -= 2;
    }
    c = D_1F800004;
    if (D_800E14B8[c->pc + 1] == 0) {
        c->angle = ((c->angle + a) & 0xFFF) | 0x8000;
    } else {
        c->angle = ((c->angle - a) & 0xFFF) | 0x8000;
    }
    if (D_800E546C == 0) {
        D_1F800004->w270.w |= 0x4000;
    }
    D_1F800004->pc += 4;
}

/* Command 34: Draw it or not; it is there all the same. */
void func_800BAC9C(void) {
    FieldObject *c = D_1F800004;

    if (D_800E14B8[c->pc + 1] == 0) {
        c->w270.w |= 0x20000000;
        c->w38 &= ~0x20;
    } else {
        c->w38 |= 0x20;
    }
    D_1F800004->pc += 2;
}

/* Command 36: An object is there or not; its motion starts anew. */
void func_800BAD18(void) {
    s32 id = func_800C6BA4(2);

    if (id != 0xFF) {
        if (D_800E14B8[D_1F800004->pc + 1]) {
            D_800E2508.objects[id].w38 &= ~0x10;
            if (!(D_800E2508.objects[id].w38 & 0x4000)) {
                D_800E2508.objects[id].motion = D_800E2508.objects[id].standMotion;
                D_800E2508.objects[id].w274.w |= 0x100;
                D_800E2508.objects[id].lastMotion = 0;
                actorStartMotion(D_800E2508.objects[id].actor, func_800B74B0(&D_800E2508.objects[id], D_800E2508.objects[id].standMotion), 8);
                actorUpdateMotion(D_800E2508.objects[id].actor);
                if (D_800E2508.objects[id].w270.bit.split) {
                    actorStartMotion(D_800E2508.objects[id].actor2, func_800B74B0(&D_800E2508.objects[id], D_800E2508.objects[id].standMotion), 8);
                    actorUpdateMotion(D_800E2508.objects[id].actor2);
                }
            }
        } else {
            D_800E257C[id].w38 |= 0x10;
        }
    }
    D_1F800004->pc += 3;
}

/* Command 37: 1: the leader can touch it. */
void func_800BAF00(void) {
    FieldObject *c = D_1F800004;

    if (D_800E14B8[c->pc + 1] == 0) {
        c->w38 |= 0x2;
    } else {
        c->w38 &= ~0x2;
    }
    D_1F800004->pc += 2;
}

/* Command 38: 1: touching it starts its script. */
void func_800BAF68(void) {
    FieldObject *c = D_1F800004;

    if (D_800E14B8[c->pc + 1] == 0) {
        c->w38 |= 0x4;
    } else {
        c->w38 &= ~0x4;
    }
    D_1F800004->pc += 2;
}

/* Command 39: 1: one can talk to it. */
void func_800BAFD0(void) {
    FieldObject *c = D_1F800004;

    if (D_800E14B8[c->pc + 1] == 0) {
        c->w38 |= 0x8;
    } else {
        c->w38 &= ~0x8;
    }
    D_1F800004->pc += 2;
}

/* Command A8: Let the picture appear, or turn it black, in some frames. */
void func_800BB038(void) {
    if (D_800E14B8[D_1F800004->pc + 1] == 0) {
        func_800AD3C0(func_800B5C1C(2));
    } else {
        func_800AD420(func_800B5C1C(2));
    }
    D_1F800004->pc += 4;
}

/* Command A7: For the developers: move the window with the picture. */
void func_800BB0C0(void) {
    DVECTOR v;
    RECT r;

    if (D_8006B3F4 != 0) {
        D_800E39F0[0] = func_800B5C1C(1);
        D_800E39F0[1] = func_800B5C1C(3);
        D_800E39F0[2] = func_800B5C1C(5);
        D_800E39F0[3] = func_800B5C1C(7);
        r.x = D_800E39F0[0];
        r.y = D_800E39F0[1];
        r.w = D_800E39F0[2];
        r.h = D_800E39F0[3];
        func_80029C3C(&r);
        v.vx = D_800E39F0[0];
        v.vy = D_800E39F0[1];
        func_80029C10(v);
    }
    D_1F800004->pc += 9;
}

/* Command A6: D_800E39E2 off or on. */
void func_800BB190(void) {
    if (D_800E14B8[D_1F800004->pc + 1] == 0) {
        D_800E39E2 = 1;
    } else {
        D_800E39E2 = 0;
    }
    D_1F800004->pc += 2;
}

/* Command B5: Speed at which the floors carry somebody. */
void func_800BB1F0(void) {
    D_800E3A50.carrySpeed = func_800B5C1C(1);
    D_1F800004->pc += 3;
}

/* 0: the party has it. Below 0x200: an item, below 0x400: an element, below 0x440: a key item. */
s32 func_800BB230(s32 thing) {
    if (thing < 0x400) {
        if (func_800BB4CC(thing) != -1) {
            return 0;
        }
        return -1;
    }
    if (thing < 0x440) {
        if (func_800CFD04(thing - 0x401) != 0) {
            return 0;
        }
    }
    return -1;
}

/* Its line in the list, or a free one. */
s32 func_800BB294(s32 thing) {
    s32 i;

    if (thing < 0x200) {
        if (thing == 0) {
            return -1;
        }
        for (i = 0; i < 0x180; i++) {
            if (D_8006EBC8.h2718[i] == thing && D_8006EBC8.b2A18[i] != 0) {
                return i;
            }
        }
        for (i = 0; i < 0x180; i++) {
            if (D_8006EBC8.h2718[i] == 0) {
                D_8006EBC8.b2A18[i] = 0;
                return i;
            }
            if (D_8006EBC8.b2A18[i] == 0) {
                D_8006EBC8.h2718[i] = 0;
                return i;
            }
        }
        return -1;
    }
    if (thing == 0x200) {
        return -1;
    }
    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8.h2B98[i] == thing - 0x200 && D_8006EBC8.b2D18[i] != 0) {
            return i;
        }
    }
    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8.h2B98[i] == 0) {
            D_8006EBC8.b2D18[i] = 0;
            return i;
        }
        if (D_8006EBC8.b2D18[i] == 0) {
            D_8006EBC8.h2B98[i] = 0;
            return i;
        }
    }
    return -1;
}

/* Give elements, 99 at most. */
void func_800BB3EC(s32 element, s32 count, s32 atLeastOne) {
    s32 i;
    u32 n;

    if (element != -1) {
        i = func_800BB294(element + 0x200);
        if (i != -1) {
            D_8006EBC8.h2B98[i] = element;
            if (atLeastOne != 0) {
                n = (u16)element;
                do { } while (0); /* FAKE */
                if (!((D_8006EBC8.b37A4[n >> 3] >> (n & 7)) & 1)) {
                    count = 1;
                }
            }
            D_8006EBC8.b2D18[i] += count;
            if (D_8006EBC8.b2D18[i] >= 99) {
                D_8006EBC8.b2D18[i] = 99;
            }
            if (D_8006EBC8.b2D18[i] == 0) {
                D_8006EBC8.h2B98[i] = 0;
            }
        }
    }
}

/* Its line in the list, -1: none; 0x200 more for elements. */
s32 func_800BB4CC(s32 thing) {
    s32 i;

    if (thing < 0x200) {
        if (thing == 0) {
            return -1;
        }
        for (i = 0; i < 0x180; i++) {
            if (D_8006EBC8.h2718[i] == thing && D_8006EBC8.b2A18[i] != 0) {
                return i;
            }
        }
        return -1;
    }
    if (thing == 0x200) {
        return -1;
    }
    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8.h2B98[i] == thing - 0x200 && D_8006EBC8.b2D18[i] != 0) {
            return i + 0x200;
        }
    }
    return -1;
}

/* Give items, 99 at most. */
void func_800BB58C(s32 item, s32 count) {
    if (item != -1) {
        s32 i = func_800BB294(item);

        if (i != -1) {
            D_8006EBC8.h2718[i] = item;
            if ((u8)(D_8006EBC8.b2A18[i] += count) >= 100) {
                D_8006EBC8.b2A18[i] = 99;
            }
        }
    }
}

/* Give one thing; of the elements 0x61 to 0x6B five. */
void func_800BB614(s32 thing) {
    if (thing < 0x200) {
        func_800BB58C(thing, 1);
    } else if (thing < 0x400) {
        if (thing >= 0x261 && thing < 0x26C) {
            func_800BB3EC(thing - 0x200, 5, 0);
        } else {
            func_800BB3EC(thing - 0x200, 1, 0);
        }
    } else if (thing < 0x440) {
        func_800CFD44(thing - 0x400, 1);
    }
}

/* Take one away. */
void func_800BB690(s32 thing) {
    s32 i;

    if (thing < 0x200) {
        i = func_800BB4CC(thing);
        if (i != -1) {
            if (D_8006EBC8.b2A18[i] == 1) {
                D_8006EBC8.h2718[i] = 0;
                D_8006EBC8.b2A18[i] = 0;
            } else {
                D_8006EBC8.b2A18[i]--;
            }
        }
    } else if (thing < 0x400) {
        i = func_800BB4CC(thing);
        if (i != -1) {
            i -= 0x200;
            if (D_8006EBC8.b2D18[i] == 1) {
                D_8006EBC8.h2B98[i] = 0;
                D_8006EBC8.b2D18[i] = 0;
            } else {
                D_8006EBC8.b2D18[i]--;
            }
        }
    } else if (thing < 0x440) {
        func_800CFD44(thing - 0x400, 0);
    }
}

/* Command BC: If D_800719A8 has reached a number. */
void func_800BB768(void) {
    FieldObject *c = D_1F800004;
    s32 pc = c->pc;
    s32 key;

    key = D_800E14B8[pc + 1];
    key += D_800E14B8[pc + 2] << 8;
    key += D_800E14B8[pc + 3] << 16;
    key += D_800E14B8[pc + 4] << 24;
    if (D_800719A8 >= key) {
        c->pc = pc + 7;
    } else {
        D_1F800004->pc = func_800B5BEC(5);
    }
}

/* Command BD: Give or take money, 9999999 at most. */
void func_800BB7F8(void) {
    s32 a = func_800B5C1C(2);
    SaveData *p = &D_8006EBC8;
    s32 v;

    v = p->money;
    if (D_800E14B8[D_1F800004->pc + 1] == 0) {
        v += a;
        if (0x98967F < v) {
            v = 0x98967F;
        }
    } else {
        v -= a;
        if (v < 0) {
            v = 0;
        }
    }
    p->money = v;
    __asm__ volatile("" ::: "memory"); /* FAKE: keeps the order */
    D_1F800004->pc += 4;
}

/* Command BB: Give or take a thing. */
void func_800BB8A0(void) {
    if (D_800E14B8[D_1F800004->pc + 1] == 0) {
        func_800BB614(func_800B5C1C(2));
    } else {
        func_800BB690(func_800B5C1C(2));
    }
    D_1F800004->pc += 4;
}

/* Command D5: variable = how many of a thing */
void func_800BB928(void) {
    s32 r = 0;
    s32 a = func_800B5C1C(3);
    s32 i;

    if (a < 0x200) {
        i = func_800BB4CC(a);
        if (i != -1) {
            r = D_8006EBC8.b2A18[i];
        }
    } else if (a < 0x400) {
        i = func_800BB4CC(a);
        if (i != -1) {
            r = D_8006EBC8.b2D18[i - 0x200];
        }
    } else if (a < 0x440) {
        if (func_800CFD04(a - 0x401)) {
            r = 1;
        }
    }
    func_800B5B98(func_800B5BEC(1), r);
    D_1F800004->pc += 5;
}

/* Command B4: If the party has a thing. */
void func_800BBA0C(void) {
    if (func_800BB230(func_800B5C1C(1)) == 0) {
        D_1F800004->pc += 5;
    } else {
        D_1F800004->pc = func_800B5BEC(3);
    }
}

/* Command B3: If an object is on the screen. */
void func_800BBA68(void) {
    s32 v = func_800C6BA4(1);

    if (v != 0xFF && !(D_800E257C[v].w38 & 0x8000)) {
        D_1F800004->pc += 4;
    } else {
        D_1F800004->pc = func_800B5BEC(2);
    }
}

/* Command B2: Sort the party by number of the character, with one of them in front, for a scene; and back. */
void func_800BBAF4(void) {
    s32 i, j, t, u;

    if (D_800E14B8[D_1F800004->pc + 1] == 0) {
        if (D_800E3A50.bits.bit.b6 == 0) {
            D_1F800004->pc += 2;
            return;
        }
        for (i = 0; i < 3; i++) {
            D_800724F0[i] = D_80072520[i];
            D_8007E6C0[i] = D_8007E768[i];
        }
        D_800E3A50.leader = D_800E3A50.h21E;
        D_800E3A50.bits.bit.b6 = 0;
        D_1F800004->pc += 2;
    } else {
        if (D_800E3A50.bits.bit.b6 == 1) {
            D_1F800004->pc += 4;
            return;
        }
        D_800E3A50.bits.bit.b6 = 1;
        t = func_800B5C1C(2);
        for (i = 0; i < 3; i++) {
            D_80072520[i] = D_800724F0[i];
            D_8007E768[i] = D_8007E6C0[i];
        }
        for (j = 0; j < 3; j++) {
            for (i = 0; i < 2; i++) {
                if (D_8007E6C0[i + 1] == t || (D_8007E6C0[i] != t && D_8007E6C0[i + 1] < D_8007E6C0[i])) {
                    u = D_800724F0[i + 1];
                    D_800724F0[i + 1] = D_800724F0[i];
                    D_800724F0[i] = u;
                    u = D_8007E6C0[i + 1];
                    D_8007E6C0[i + 1] = D_8007E6C0[i];
                    D_8007E6C0[i] = u;
                }
            }
        }
        D_800E3A50.h21E = D_800E3A50.leader;
        D_1F800004->pc += 4;
    }
    for (i = 0; i < 3; i++) {
        if (D_800724F0[i] != 0xFF) {
            D_800E2508.objects[D_800724F0[i]].w38 &= ~1;
            if (D_800E2508.objects[D_800724F0[i]].character == D_8007E6C0[0]) {
                D_800E3A50.leader = D_800724F0[i];
                D_800E2508.objects[D_800724F0[i]].w38 |= 1;
            }
        }
    }
}

/* Command B1: Fall to the floor, faster and faster. The first call sets the speed to 0. */
void func_800BBE10(void) {
    FieldObject *c = D_1F800004;

    if (D_800E14B8[c->pc + 1] == 0) {
        c->fall = 0;
        c->pc += 2;
    } else {
        c->fall += 0x4000;
        c->dy += c->fall >> 16;
        if (c->dy > 0) {
            c->dy = 0;
            c->pc += 2;
        }
    }
}

/* Command B0: Height above the floor. */
void func_800BBE88(void) {
    D_1F800004->dy = func_800B5C54(1, D_800E14B8[D_1F800004->pc + 3], 0x80);
    D_1F800004->pc += 4;
}

/* Command AF: How a layer of the background moves by itself. */
void func_800BBEE4(void) {
    s32 a = func_800B5C54(1, D_800E14B8[D_1F800004->pc + 5], 0x80);
    s32 b = func_800B5C54(3, D_800E14B8[D_1F800004->pc + 5], 0x40);
    s32 i = func_800B5C1C(6);

    if (i < D_800E25A6) {
        D_800E55C8[i].vx = a;
        D_800E55C8[i].vy = b;
    }
    D_1F800004->pc += 8;
}

/* Command AE: Bit 6 of the object. */
void func_800BBFAC(void) {
    D_1F800004->w270.bit.b6 = D_800E14B8[D_1F800004->pc + 1];
    D_1F800004->pc += 2;
}

/* Command A4: Depth of the water. */
void func_800BBFF4(void) {
    D_800E3A50.waterDepth = func_800B5C1C(1);
    D_1F800004->pc += 3;
}

/* Command CF: How fast an object turns. */
void func_800BC034(void) {
    s32 v = func_800C6BA4(1);

    if (v != 0xFF) {
        D_800E257C[v].turnSpeed = func_800B5C1C(2);
    }
    D_1F800004->pc += 4;
}

/* Command A5: How fast it turns. */
void func_800BC0B0(void) {
    s16 v = func_800B5C1C(1);

    D_1F800004->turnSpeed = v;
    D_1F800004->pc += 3;
}

/* Command C4: Wait until the motion of an object is over. */
void func_800BC0EC(void) {
    s32 v = func_800C6BA4(1);

    if (v != 0xFF && !(D_800E257C[v].w38 & 0x4000) && !((D_800E257C[v].w274.w >> 8) & 1)) {
        D_800E6480 = 1;
    } else {
        D_1F800004->pc += 2;
    }
}

/* Command 3C: Start a motion. */
void func_800BC190(void) {
    s32 v;
    FieldObject *c;

    if (D_800E41D6 != 0) {
        D_800E6480 = 1;
        return;
    }
    v = func_800B5C1C(1);
    if (v == 0xFF) {
        D_1F800004->lastMotion = -1;
    } else {
        D_1F800004->motion = v;
    }
    c = D_1F800004;
    if (!((s32)c->w38 & 0x4000)) {
        s32 n = D_800E6470;

        c->actor->vars[0] = 0;
        D_800E6470 = n + 1;
        c->w274.w &= ~0x100;
    }
    D_1F800004->pc += 3;
}

/* Command A9: Start a motion of another object. */
void func_800BC254(void) {
    s32 n, v;

    if (D_800E41D6 != 0) {
        D_800E6480 = 1;
        return;
    }
    n = func_800C6BA4(1);
    if (n != 0xFF) {
        FieldMap *g;

        v = func_800B5C1C(2);
        if (v == 0xFF) {
            D_800E257C[n].lastMotion = -1;
        } else {
            D_800E257C[n].motion = v;
        }
        g = &D_800E2508;
        if (!(g->objects[n].w38 & 0x4000)) {
            g->objects[n].actor->vars[0] = 0;
            g->objects[n].w274.w &= ~0x100;
        }
        D_800E6470++;
    }
    D_1F800004->pc += 4;
}

/* Command A1: Color of an object. */
void func_800BC39C(void) {
    s32 i = func_800C6BA4(1);

    if (i != 0xFF) {
        D_800E2508.objects[i].r = func_800B5C1C(2);
        D_800E2508.objects[i].g = func_800B5C1C(4);
        D_800E2508.objects[i].b = func_800B5C1C(6);
    }
    D_1F800004->pc += 8;
}

/* Command D2: After a battle: if it is won, the object vanishes and its switch is turned on. */
void func_800BC458(void) {
    D_800E6470 += 0x40;
    if (D_8006EBC1 < 2) {
        FieldObject *c = D_1F800004;

        c->w38 |= 0x30;
        c->pc += 4;
        func_800B59EC(c->beaten);
    } else {
        D_1F800004->pc += 1;
    }
}

/* Where the music is now. */
s32 func_800BC4E4(void) {
    if (D_8007E774 == -1) {
        return 0;
    }
    return *(s16 *)(D_8008BE50 + 0x56);
}

/* Command C9: Battle by its number + 0x200: which, where, flags (1: the music goes on, 0x40: song 0x31 and not 0x14). */
void func_800BC514(void) {
    s32 flags;

    if (D_800E4182 == 1) {
        D_800E6480 = 1;
        return;
    }
    D_800E3A40 = 1;
    if (func_800BDC54() == -1) {
        D_800E6480 = 1;
        return;
    }
    D_1F800004->w270.w |= 1;
    D_800E3A50.bits.w |= 2;
    D_8007E7AA = flags = func_800B5C1C(5);
    if (D_800E5608 == 0) {
        if ((func_8001B788(0x14) == 1 || (flags & 0x40)) && !(flags & 1)) {
            D_8007257C = 1;
            D_80072574 = func_800BC4E4();
            D_80072570 = D_8007E774;
            func_8004A0B0();
            if (flags & 0x40) {
                func_8001BF6C(0x31, 0, 0);
            } else {
                func_8001BF6C(0x14, 0, 0);
            }
            D_800E5608 = 1;
            D_800E6480 = 1;
            D_800E5618 = 0;
            return;
        }
    }
    func_800D78BC();
    func_8004A26C(0, 0xFFFFFE);
    if (D_800E5608 == 0) {
        D_80072574 = func_800BC4E4();
        D_80072570 = D_8007E774;
        if (!(flags & 1)) {
            func_8004A0B0();
            D_8006401C = 0;
            func_8001B058(2);
            D_800E5618 = 1;
        } else {
            D_8006401C = 0xFF;
            D_800E5618 = 0;
            if (D_8006B456 == 0) {
                func_800191D4();
            }
        }
    } else {
        func_8004A848(0, 0x7F);
        D_8006401C = 0xFF;
        if (D_8006B456 == 0) {
            func_800191D4();
        }
    }
    D_800E4914[0] = *(u8 *)&D_800E6474;
    if (D_800E3A50.fighter == -1) {
        D_800E491C[0] = *(u8 *)&D_800E3A50.leader;
    } else {
        D_800E491C[0] = *(u8 *)&D_800E3A50.fighter;
    }
    if (func_80041F0C(0x10, 0x74636E65 /* "enct" */) != 0) {
        func_8002A228(0x74636E65);
    }
    D_800E575A = 1;
    D_8006EBBE = func_800B5C1C(1) + 0x200;
    D_80072404 = func_800B5C1C(3);
    D_800E6480 = 1;
    D_1F800004->pc += 7;
}

/* Command A3: ... by its number. */
void func_800BC7B8(void) {
    s32 flags;

    if (D_800E4182 == 1) {
        D_800E6480 = 1;
        return;
    }
    D_800E3A40 = 1;
    if (func_800BDC54() == -1) {
        D_800E6480 = 1;
        return;
    }
    D_1F800004->w270.w |= 1;
    D_800E3A50.bits.w |= 2;
    D_8007E7AA = flags = func_800B5C1C(5);
    if (D_800E5608 == 0) {
        if ((func_8001B788(0x14) == 1 || (flags & 0x40)) && !(flags & 1)) {
            D_8007257C = 1;
            D_80072574 = func_800BC4E4();
            D_80072570 = D_8007E774;
            func_8004A0B0();
            if (flags & 0x40) {
                func_8001BF6C(0x31, 0, 0);
            } else {
                func_8001BF6C(0x14, 0, 0);
            }
            D_800E5608 = 1;
            D_800E6480 = 1;
            D_800E5618 = 0;
            return;
        }
    }
    func_800D78BC();
    func_8004A26C(0, 0xFFFFFE);
    if (D_800E5608 == 0) {
        D_80072574 = func_800BC4E4();
        D_80072570 = D_8007E774;
        if (!(flags & 1)) {
            func_8004A0B0();
            D_8006401C = 0;
            func_8001B058(2);
            D_800E5618 = 1;
        } else {
            D_8006401C = 0xFF;
            D_800E5618 = 0;
            if (D_8006B456 == 0) {
                func_800191D4();
            }
        }
    } else {
        D_8006401C = 0xFF;
        D_800E5618 = 0;
        func_8004A848(0, 0x7F);
        if (D_8006B456 == 0) {
            func_800191D4();
        }
    }
    D_800E4914[0] = *(u8 *)&D_800E6474;
    if (D_800E3A50.fighter == -1) {
        D_800E491C[0] = *(u8 *)&D_800E3A50.leader;
    } else {
        D_800E491C[0] = *(u8 *)&D_800E3A50.fighter;
    }
    if (func_80041F0C(0x10, 0x74636E65 /* "enct" */) != 0) {
        func_8002A228(0x74636E65);
    }
    D_800E575A = 1;
    D_8006EBBE = func_800B5C1C(1);
    D_80072404 = func_800B5C1C(3);
    D_800E6480 = 1;
    D_1F800004->pc += 7;
}

/* Command A2: Speed of an object, * 16. */
void func_800BCA6C(void) {
    s32 v = func_800C6BA4(1);

    if (v != 0xFF) {
        D_800E257C[v].speed = func_800B5C1C(2) << 4;
    }
    D_1F800004->pc += 4;
}

/* Command FE 0F: Speed of an object. */
void func_800BCAEC(void) {
    s32 v = func_800C6BA4(1);

    if (v != 0xFF) {
        D_800E257C[v].speed = func_800B5C1C(2);
    }
    D_1F800004->pc += 4;
}

/* Command FE 0E: Speed. */
void func_800BCB68(void) {
    s16 v = func_800B5C1C(1);

    D_1F800004->speed = v;
    D_1F800004->pc += 3;
}

/* Command 41: Speed, * 16. */
void func_800BCBA4(void) {
    s32 v = func_800B5C1C(1);

    D_1F800004->speed = v << 4;
    D_1F800004->pc += 3;
}

/* Command 3F: Walk to x, z, y; the ways are in func_800BD30C, func_800C3994, func_800C3E08 and func_800BCEF4. */
void func_800BCBE4(void) {
    FieldObject *c = D_1F800004;

    c->scripts[c->slot].left = -1;
    func_800BD30C(9);
}

/* Command 42: Walk to x, z. */
void func_800BCC2C(void) {
    FieldObject *c = D_1F800004;

    c->scripts[c->slot].left = -1;
    func_800C3994(9);
}

/* Command 43: ... for some frames at most. */
void func_800BCC74(void) {
    if (D_800E14B8[D_1F800004->pc + 1] != 1) {
        s32 v = func_800B5C1C(7);
        FieldObject *c = D_1F800004;

        c->scripts[c->slot].left = v;
    }
    func_800C3994(0xB);
}

/* Command 44: Walk to an object. */
void func_800BCCF0(void) {
    FieldObject *c = D_1F800004;

    c->scripts[c->slot].left = -1;
    func_800C3E08(3);
}

/* Command 45: ... for some frames at most. */
void func_800BCD38(void) {
    if (D_800E14B8[D_1F800004->pc + 1] != 1) {
        s32 v = func_800B5C1C(3);
        FieldObject *c = D_1F800004;

        c->scripts[c->slot].left = v;
    }
    func_800C3E08(5);
}

/* Command B8: Walk to an object, up and down too. */
void func_800BCDB4(void) {
    FieldObject *c = D_1F800004;

    c->scripts[c->slot].left = -1;
    func_800BCEF4(3);
}

/* Command B9: ... for some frames at most. */
void func_800BCDFC(void) {
    if (D_800E14B8[D_1F800004->pc + 1] != 1) {
        s32 v = func_800B5C1C(3);
        FieldObject *c = D_1F800004;

        c->scripts[c->slot].left = v;
    }
    func_800BCEF4(5);
}

/* Command 40: Walk to x, z, y, for some frames at most. */
void func_800BCE78(void) {
    if (D_800E14B8[D_1F800004->pc + 1] != 1) {
        s32 v = func_800B5C1C(9);
        FieldObject *c = D_1F800004;

        c->scripts[c->slot].left = v;
    }
    func_800BD30C(0xB);
}

/* Fly to an object, until the two circles touch. `length`: of the whole command. Its last two bytes (01 and the kind) are run again in each frame. */
void func_800BCEF4(s32 length) {
    VECTOR v, o;
    s32 speed, n, d, dx, dy, dz;

    speed = func_800B65BC(D_1F800004);
    D_1F800004->w38 |= 0x40;
    D_1F800004->w270.bit.moved = 1;
    n = func_800C6BA4(2);
    if (n != 0xFF) {
        if (D_800E14B8[D_1F800004->pc + 1] != 1) {
            D_1F800004->pc += length;
            return;
        }
        dx = D_800E257C[n].x.h.hi;
        dz = D_800E257C[n].z.h.hi;
        dy = D_800E257C[n].y.h.hi;
        (D_1F800004->goals + D_1F800004->slot)->vx = dx;
        (D_1F800004->goals + D_1F800004->slot)->vy = dy;
        (D_1F800004->goals + D_1F800004->slot)->vz = dz;
        dx -= ((s16 *)&D_1F800004->x.w)[1];
        dz -= ((s16 *)&D_1F800004->z.w)[1];
        if (D_1F800004->scripts[D_1F800004->slot].keepAngle == 0 && D_1F800004->turnSpeed != 0) {
            D_1F800004->angle = (-func_80027684(dz, dx) & 0xFFF) | 0x8000;
        }
        D_1F800004->motion = D_1F800004->walkMotion;
        D_1F800004->w274.w |= 0x100;
        d = func_800AF46C(D_1F800004->goals[D_1F800004->slot].vx - ((s16 *)&D_1F800004->x.w)[1], D_1F800004->goals[D_1F800004->slot].vy - ((s16 *)&D_1F800004->y.w)[1], D_1F800004->goals[D_1F800004->slot].vz - ((s16 *)&D_1F800004->z.w)[1]) << 4;
        if (!(speed * 2 + (D_800E257C[n].radius + D_1F800004->radius * 16) < d)) {
            D_1F800004->motion = D_1F800004->standMotion;
            D_1F800004->w274.w |= 0x100;
            if (D_1F800004->w270.bit.b19) {
                func_800B057C(D_800E6474, 0);
            }
            D_1F800004->pc += 3;
        } else {
            v.vx = D_1F800004->goals[D_1F800004->slot].vx - ((s16 *)&D_1F800004->x.w)[1];
            v.vy = D_1F800004->goals[D_1F800004->slot].vy - ((s16 *)&D_1F800004->y.w)[1];
            v.vz = D_1F800004->goals[D_1F800004->slot].vz - ((s16 *)&D_1F800004->z.w)[1];
            VectorNormal(&v, &o);
            D_1F800004->x.w += o.vx * speed;
            D_1F800004->y.w += o.vy * speed;
            D_1F800004->z.w += o.vz * speed;
            if (D_1F800004->w270.bit.b19) {
                func_800B057C(D_800E6474, 0);
            }
            D_800E6480++;
            if (D_1F800004->scripts[D_1F800004->slot].left == 0) {
                D_1F800004->motion = D_1F800004->standMotion;
                D_1F800004->w274.w |= 0x100;
                D_1F800004->pc += 3;
            }
        }
        D_1F800004->scripts[D_1F800004->slot].left--;
    } else {
        if (D_800E14B8[D_1F800004->pc + 1] != 1) {
            s32 k = D_1F800004->pc + 3;

            D_1F800004->pc = k + length;
        } else {
            D_1F800004->pc += 3;
        }
        D_1F800004->motion = D_1F800004->standMotion;
        D_1F800004->w274.w |= 0x100;
    }
}

/* Fly to x, z, y (kind 2: that far from here). */
void func_800BD30C(s32 length) {
    VECTOR v, o;
    s32 speed, x, y, z, d;

    speed = func_800B65BC(D_1F800004);
    D_1F800004->w38 |= 0x40;
    D_1F800004->w270.bit.moved = 1;
    if (D_800E14B8[D_1F800004->pc + 1] != 1) {
        x = func_800B5C54(2, D_800E14B8[D_1F800004->pc + 8], 0x80);
        z = func_800B5C54(4, D_800E14B8[D_1F800004->pc + 8], 0x40);
        y = func_800B5C54(6, D_800E14B8[D_1F800004->pc + 8], 0x20);
        if (D_800E14B8[D_1F800004->pc + 1] == 2) {
            x += ((s16 *)&D_1F800004->x.w)[1];
            y += ((s16 *)&D_1F800004->y.w)[1];
            z += ((s16 *)&D_1F800004->z.w)[1];
        }
        (D_1F800004->goals + D_1F800004->slot)->vx = x;
        (D_1F800004->goals + D_1F800004->slot)->vy = y;
        (D_1F800004->goals + D_1F800004->slot)->vz = z;
        D_1F800004->pc += length;
        if (D_1F800004->scripts[D_1F800004->slot].keepAngle == 0 && D_1F800004->turnSpeed != 0) {
            D_1F800004->angle = (-func_80027684(z - ((s16 *)&D_1F800004->z.w)[1], x - ((s16 *)&D_1F800004->x.w)[1]) & 0xFFF) | 0x8000;
        }
        D_1F800004->goalAngles[D_1F800004->slot] = D_1F800004->angle;
        return;
    }
    D_1F800004->angle = D_1F800004->goalAngles[D_1F800004->slot];
    D_1F800004->motion = D_1F800004->walkMotion;
    D_1F800004->w274.w |= 0x100;
    d = func_800AF46C(D_1F800004->goals[D_1F800004->slot].vx - ((s16 *)&D_1F800004->x.w)[1], D_1F800004->goals[D_1F800004->slot].vy - ((s16 *)&D_1F800004->y.w)[1], D_1F800004->goals[D_1F800004->slot].vz - ((s16 *)&D_1F800004->z.w)[1]) << 4;
    if (!(speed < d)) {
        D_1F800004->x.w = D_1F800004->goals[D_1F800004->slot].vx << 16;
        D_1F800004->y.w = D_1F800004->goals[D_1F800004->slot].vy << 16;
        D_1F800004->z.w = D_1F800004->goals[D_1F800004->slot].vz << 16;
        D_1F800004->motion = D_1F800004->standMotion;
        D_1F800004->w274.w |= 0x100;
        D_1F800004->pc += 2;
        if (D_1F800004->w270.bit.b19) {
            func_800B057C(D_800E6474, 0);
        }
    } else {
        v.vx = D_1F800004->goals[D_1F800004->slot].vx - ((s16 *)&D_1F800004->x.w)[1];
        v.vy = D_1F800004->goals[D_1F800004->slot].vy - ((s16 *)&D_1F800004->y.w)[1];
        v.vz = D_1F800004->goals[D_1F800004->slot].vz - ((s16 *)&D_1F800004->z.w)[1];
        VectorNormal(&v, &o);
        D_1F800004->x.w += o.vx * speed;
        D_1F800004->y.w += o.vy * speed;
        D_1F800004->z.w += o.vz * speed;
        if (D_1F800004->w270.bit.b19) {
            func_800B057C(D_800E6474, 0);
        }
        D_800E6480++;
        if (D_1F800004->scripts[D_1F800004->slot].left == 0) {
            D_1F800004->motion = D_1F800004->standMotion;
            D_1F800004->w274.w |= 0x100;
            D_1F800004->pc += 2;
        }
    }
    D_1F800004->scripts[D_1F800004->slot].left--;
}

/* Is D_800E39E0 busy? Each of these returns -1 (yes) or 0. */
s32 func_800BD774(void) {
    if (D_800E39E0 == 1) {
        return -1;
    }
    return 0;
}

/* ... D_800E3A1A */
s32 func_800BD794(void) {
    if (D_800E3A1A == 1) {
        return -1;
    }
    return 0;
}

/* ... D_800E41D8 */
s32 func_800BD7B4(void) {
    if (D_800E41D8 == 1) {
        return -1;
    }
    return 0;
}

/* ... D_800E41D3 */
s32 func_800BD7D4(void) {
    if (D_800E41D3 == 1) {
        return -1;
    }
    return 0;
}

/* ... D_800E41D9 */
s32 func_800BD7F4(void) {
    if (D_800E41D9 == 1) {
        return -1;
    }
    return 0;
}

/* ... D_800E5049 */
s32 func_800BD814(void) {
    if (D_800E5049 == 1) {
        return -1;
    }
    return 0;
}

/* ... D_800E5460 */
s32 func_800BD834(void) {
    if (D_800E5460 == 1) {
        return -1;
    }
    return 0;
}

/* ... D_800E41A4, D_800E41D2 */
s32 func_800BD854(void) {
    if (D_800E41A4 == 1) {
        return -1;
    }
    if (D_800E41D2 == 1) {
        return -1;
    }
    return 0;
}

/* ... a character's model is being loaded */
s32 func_800BD88C(void) {
    if (D_800E5464 != 0) {
        return -1;
    }
    return 0;
}

/* ... D_8007E784 */
s32 func_800BD8AC(void) {
    if (D_8007E784 != -1) {
        return -1;
    }
    return 0;
}

/* ... the area changes */
s32 func_800BD8D0(void) {
    if (D_800E39E8 == 1) {
        return -1;
    }
    return 0;
}

/* ... a movie */
s32 func_800BD8F0(void) {
    if (D_800E5458 == 1) {
        return -1;
    }
    return 0;
}

/* ... D_800E41C8 */
s32 func_800BD910(void) {
    if (D_800E41C8 != 0) {
        return -1;
    }
    return 0;
}

/* ... D_800E25A8 */
s32 func_800BD930(void) {
    if (D_800E25A8 != 0) {
        return -1;
    }
    return 0;
}

/* ... D_800E575A */
s32 func_800BD950(void) {
    if (D_800E575A != 0) {
        return -1;
    }
    return 0;
}

/* ... D_800E5799 */
s32 func_800BD970(void) {
    if (D_800E5799 != 0) {
        return -1;
    }
    return 0;
}

/* ... D_800E61F0 */
s32 func_800BD990(void) {
    if (D_800E61F0 != 0) {
        return -1;
    }
    return 0;
}

/* ... D_800E3A00 */
s32 func_800BD9B0(void) {
    if (D_800E3A00 != 0) {
        return -1;
    }
    return 0;
}

/* ... D_800E5798 */
s32 func_800BD9D0(void) {
    if (D_800E5798 != 0) {
        return -1;
    }
    return 0;
}

/* Tell the scripts in variable 0x4E what is busy, one bit each. */
void func_800BD9F0(void) {
    s16 f = func_800BD8D0() == -1;

    if (func_800BD8AC() == -1) {
        f |= 2;
    }
    if (func_800BD88C() == -1) {
        f |= 4;
    }
    if (func_800BD950() == -1) {
        f |= 8;
    }
    if (func_800BD910() == -1) {
        f |= 0x10;
    }
    if (func_800BD930() == -1) {
        f |= 0x20;
    }
    func_800B5B98(0x4E, f);
}

/* All of them but two. */
s32 func_800BDAA0(void) {
    if (D_800E546C != 0) {
        func_80044EE0(0);
    }
    if (func_800BD8D0() == -1) {
        return -1;
    }
    if (func_800BD88C() == -1) {
        return -1;
    }
    if (func_800BD950() == -1) {
        return -1;
    }
    if (func_800BD990() == -1) {
        return -1;
    }
    if (func_800BD970() == -1) {
        return -1;
    }
    if (func_800BD9B0() == -1) {
        return -1;
    }
    if (func_800BD9D0() == -1) {
        return -1;
    }
    if (func_800BD814() == -1) {
        return -1;
    }
    if (func_800BD834() == -1) {
        return -1;
    }
    if (func_800BD7B4() == -1) {
        return -1;
    }
    if (func_800BD774() == -1) {
        return -1;
    }
    if (func_800BD794() == -1) {
        return -1;
    }
    if (func_800BD7D4() == -1) {
        return -1;
    }
    if (func_800BD7F4() == -1) {
        return -1;
    }
    if (func_800BD854() == -1) {
        return -1;
    }
    if (func_800BD8F0() == -1) {
        return -1;
    }
    if (func_800BD930() == -1) {
        return -1;
    }
    return 0;
}

/* ... but one. */
s32 func_800BDC08(void) {
    if (func_800BDAA0() == -1) {
        return -1;
    }
    if (func_800BD8AC() == -1) {
        return -1;
    }
    return 0;
}

/* ... all of them. */
s32 func_800BDC54(void) {
    if (func_800BDC08() == -1) {
        return -1;
    }
    if (func_800BD910() == -1) {
        return -1;
    }
    return 0;
}

/* Command DC: Where to go after a movie: area, entrance. */
void func_800BDCA0(void) {
    D_800E5760.area = func_800B5C1C(1);
    D_800E5760.entrance = func_800B5C1C(3);
    D_800E5760.h34 = 1;
    D_1F800004->pc += 5;
}

/* Command 5A: Go to another area, as soon as nothing is busy: area, entrance. Variable 8 becomes the area left. */
void func_800BDCFC(void) {
    FieldObject *c;
    s32 v;

    D_1F800004->w270.w |= 1;
    D_800E3A50.bits.w |= 2;
    if (func_800BDC54() == -1) {
        D_800E6480 = 1;
        return;
    }
    func_800B5B98(8, D_8007E6E8);
    D_800E39E8 = 1;
    D_8007E6E8 = func_800B5C1C(1);
    v = func_800B5C1C(3);
    c = D_1F800004;
    {
        s32 pc = c->pc;

        D_800E3A19 = v;
        c->pc = pc + 5;
    }
}

/* Command 59: Run 64 more commands in this frame. */
void func_800BDDB8(void) {
    D_800E6470 += 0x40;
    D_1F800004->pc++;
}

/* 0: the point is inside the four corners, -1: it is not. */
s32 func_800BDDE0(s32 a, s32 b, s32 c, s32 d, s32 point) {
    if (func_80026C64(a, b, point) < 0) {
        return -1;
    }
    if (func_80026C64(b, c, point) < 0) {
        return -1;
    }
    if (func_80026C64(c, d, point) < 0) {
        return -1;
    }
    if (func_80026C64(d, a, point) >= 0) {
        return 0;
    }
    return -1;
}

/* Command 57: If the leader is in the zone, call a part of the script; up to four calls deep. */
void func_800BDE84(void) {
    s32 k = D_800E14B8[D_1F800004->pc + 1];

    if (func_800BDDE0(CORNER(D_800E14BC[k].v[0]), CORNER(D_800E14BC[k].v[1]), CORNER(D_800E14BC[k].v[2]), CORNER(D_800E14BC[k].v[3]), (D_800E257C[D_800E3A50.leader].z.h.hi << 16) + D_800E257C[D_800E3A50.leader].x.h.hi) == 0 && D_1F800004->ncalls != 4) {
        D_800E14CC = k;
        D_1F800004->calls[D_1F800004->ncalls] = D_1F800004->pc + 4;
        D_1F800004->pc = func_800B5BEC(2);
        D_1F800004->ncalls++;
    } else {
        D_1F800004->pc += 4;
        D_800E6470++;
    }
}

/* Command 58: ... and the height of the zone is between feet and head. */
void func_800BDFE4(void) {
    u8 *pc = (u8 *)(D_1F800004->pc + (s32)D_800E14B8);
    FieldObject *q = D_800E257C;
    FieldObject *o = (FieldObject *)(D_800E3A50.leader * sizeof(FieldObject) + (u32)q); /* FAKE: &D_800E257C[D_800E3A50.leader] */

    if (o->y.h.hi > D_800E14BC[pc[1]].v[0].y && o->y.h.hi - o->height < D_800E14BC[pc[1]].v[0].y) {
        func_800BDE84();
    } else {
        D_1F800004->pc += 4;
        D_800E6470++;
    }
}

/* Command 55: If the leader is in the zone. */
void func_800BE0BC(void) {
    s32 k = D_800E14B8[D_1F800004->pc + 1];

    if (func_800BDDE0(CORNER(D_800E14BC[k].v[0]), CORNER(D_800E14BC[k].v[1]), CORNER(D_800E14BC[k].v[2]), CORNER(D_800E14BC[k].v[3]), (D_800E257C[D_800E3A50.leader].z.h.hi << 16) + D_800E257C[D_800E3A50.leader].x.h.hi) == 0) {
        D_800E14CC = k;
        D_1F800004->pc += 4;
        return;
    }
    D_1F800004->pc = func_800B5BEC(2);
    D_800E6470++;
}

/* Command 56: ... and the height of the zone is between feet and head. */
void func_800BE1DC(void) {
    s32 k = D_800E14B8[D_1F800004->pc + 1];

    if (D_800E257C[D_800E3A50.leader].y.h.hi > D_800E14BC[k].v[0].y && D_800E257C[D_800E3A50.leader].y.h.hi - D_800E257C[D_800E3A50.leader].height < D_800E14BC[k].v[0].y) {
        func_800BE0BC();
    } else {
        D_1F800004->pc = func_800B5BEC(2);
        D_800E6470++;
    }
}

/* Command 54: Forget the buttons that were pressed so far. */
void func_800BE2BC(void) {
    D_800E39BC = 0;
    D_1F800004->pc++;
}

/* If one of these buttons is among the pressed ones. */
void func_800BE2E0(s32 buttons) {
    if ((u16)(func_800B5BEC(1) & buttons) != 0) {
        D_1F800004->pc += 5;
    } else {
        D_1F800004->pc = func_800B5BEC(3);
    }
}

/* If exactly these buttons are pressed. */
void func_800BE344(s32 buttons) {
    if (func_800B5BEC(1) == (u16)buttons) {
        D_1F800004->pc += 5;
    } else {
        D_1F800004->pc = func_800B5BEC(3);
    }
}

/* Command 53: If exactly these buttons were held since command 54. */
void func_800BE3A8(void) {
    func_800BE344(D_800E39BC);
}

/* Command 52: ... are held now. */
void func_800BE3D0(void) {
    func_800BE344(D_800E417E);
}

/* Command 51: If one of these buttons was held since command 54. */
void func_800BE3F8(void) {
    func_800BE2E0(D_800E39BC);
}

/* Command 50: ... is held now. */
void func_800BE420(void) {
    func_800BE2E0(D_800E417E);
}

/* Command 4F: variable = distance of two objects */
void func_800BE448(void) {
    s32 i = func_800C6BA4(3);
    s32 j = func_800C6BA4(4);
    s32 x0 = D_800E257C[i].x.h.hi;
    s32 z0 = D_800E257C[i].z.h.hi;
    s32 y0 = D_800E257C[i].y.h.hi;
    s32 x1 = D_800E257C[j].x.h.hi;
    s32 z1 = D_800E257C[j].z.h.hi;
    s32 y1 = D_800E257C[j].y.h.hi;
    s32 v = func_800B5BEC(1) & 0xFFFF;

    func_800B5B98(v, func_800AF46C(x1 - x0, y1 - y0, z1 - z0));
    D_1F800004->pc += 5;
}

/* Command 4E: ... without the height */
void func_800BE534(void) {
    s32 a = func_800C6BA4(3);
    s32 b = func_800C6BA4(4);
    s32 ax = D_800E257C[a].x.h.hi;
    s32 az = D_800E257C[a].z.h.hi;
    s32 bx = D_800E257C[b].x.h.hi;
    s32 bz = D_800E257C[b].z.h.hi;
    s32 v = func_800B5BEC(1) & 0xFFFF;

    func_800B5B98(v, func_800AF4B4(bx - ax, bz - az));
    D_1F800004->pc += 5;
}

/* Command 4D: variable = distance of two points */
void func_800BE604(void) {
    s32 a = func_800B5C54(3, D_800E14B8[D_1F800004->pc + 0xF], 0x40);
    s32 b = func_800B5C54(5, D_800E14B8[D_1F800004->pc + 0xF], 0x20);
    s32 c = func_800B5C54(7, D_800E14B8[D_1F800004->pc + 0xF], 0x10);
    s32 d = func_800B5C54(9, D_800E14B8[D_1F800004->pc + 0xF], 8);
    s32 e = func_800B5C54(0xB, D_800E14B8[D_1F800004->pc + 0xF], 4);
    s32 f = func_800B5C54(0xD, D_800E14B8[D_1F800004->pc + 0xF], 2);
    s32 var = (u16)func_800B5BEC(1);

    func_800B5B98(var, func_800AF46C(d - a, f - c, e - b));
    D_1F800004->pc += 0x10;
}

/* Command 4C: ... without the height */
void func_800BE770(void) {
    s32 a = func_800B5C54(3, D_800E14B8[D_1F800004->pc + 0xB], 0x40);
    s32 b = func_800B5C54(5, D_800E14B8[D_1F800004->pc + 0xB], 0x20);
    s32 c = func_800B5C54(7, D_800E14B8[D_1F800004->pc + 0xB], 0x10);
    s32 d = func_800B5C54(9, D_800E14B8[D_1F800004->pc + 0xB], 0x8);
    s32 v = func_800B5BEC(1) & 0xFFFF;

    func_800B5B98(v, func_800AF4B4(c - a, d - b));
    D_1F800004->pc += 0xC;
}

/* Command 5D: Move the picture to x, y in some frames. 0: at once, 0x7FFF: one dot per frame. */
void func_800BE880(void) {
    s32 tx, ty, n, x0, y0;

    D_800E3A50.bits.w |= 1;
    if (D_800E14B8[D_1F800004->pc + 1] == 0) {
        tx = func_800B5C54(2, D_800E14B8[D_1F800004->pc + 8], 0x80) << 16;
        ty = func_800B5C54(4, D_800E14B8[D_1F800004->pc + 8], 0x40) << 16;
        n = func_800B5C54(6, D_800E14B8[D_1F800004->pc + 8], 0x20);
        D_800E3A50.scrollLeft = n;
        if (n == 0) {
            D_800E3A50.scrollX.w = tx;
            D_800E3A50.scrollY.w = ty;
            D_1F800004->pc += 11;
        } else {
            x0 = D_800E39E4[0] << 16;
            y0 = D_800E39E4[1] << 16;
            D_800E3A50.scrollX.w = x0;
            D_800E3A50.scrollY.w = y0;
            if (n == 0x7FFF) {
                n = func_800AF4B4((tx - x0) >> 16, (ty - y0) >> 16);
            }
            D_800E3A50.scrollLeft = n;
            D_800E3A50.scrollStepX = (tx - x0) / n + 1;
            D_800E3A50.scrollStepY = (ty - y0) / n + 1;
            D_1F800004->pc += 9;
        }
    } else if (D_800E3A50.scrollLeft < 0) {
        D_800E3A50.scrollX.w = func_800B5C54(-7, D_800E14B8[D_1F800004->pc - 1], 0x80) << 16;
        D_800E3A50.scrollY.w = func_800B5C54(-5, D_800E14B8[D_1F800004->pc - 1], 0x40) << 16;
        D_800E3A50.scrollStepY = 0;
        D_800E3A50.scrollStepX = 0;
        D_1F800004->pc += 2;
    } else {
        D_800E3A50.scrollX.w += D_800E3A50.scrollStepX;
        D_800E3A50.scrollY.w += D_800E3A50.scrollStepY;
    }
    D_800E3A50.scrollLeft--;
    D_800E6480 = 1;
}

/* Command 60: The picture follows the leader. */
void func_800BEABC(void) {
    D_800E3A50.followed = 0xFF;
    D_1F800004->pc++;
}

/* Command 5F: The picture follows an object. */
void func_800BEAE4(void) {
    D_800E3A50.followed = func_800C6BA4(1);
    D_1F800004->pc += 2;
}

/* Command 69: If variable 0 < n (0x69 to 0x6D work with variable 0). */
void func_800BEB24(void) {
    s32 v = func_800B5C1C(1);

    if (func_800B5B34(0) < v) {
        D_1F800004->pc += 5;
    } else {
        D_1F800004->pc = func_800B5BEC(3);
    }
}

/* Command CD: If variable 0 <= n. */
void func_800BEB8C(void) {
    s32 v = func_800B5C1C(1);

    if (v >= func_800B5B34(0)) {
        D_1F800004->pc += 5;
    } else {
        D_1F800004->pc = func_800B5BEC(3);
    }
}

/* Command 6A: If variable 0 > n. */
void func_800BEBF4(void) {
    s32 v = func_800B5C1C(1);

    if (v < func_800B5B34(0)) {
        D_1F800004->pc += 5;
    } else {
        D_1F800004->pc = func_800B5BEC(3);
    }
}

/* Command CE: If variable 0 >= n. */
void func_800BEC5C(void) {
    s32 v = func_800B5C1C(1);

    if (func_800B5B34(0) >= v) {
        D_1F800004->pc += 5;
    } else {
        D_1F800004->pc = func_800B5BEC(3);
    }
}

/* Command 6B: If variable 0 == n. */
void func_800BECC4(void) {
    s32 v = func_800B5C1C(1);

    if (func_800B5B34(0) == v) {
        D_1F800004->pc += 5;
    } else {
        D_1F800004->pc = func_800B5BEC(3);
    }
}

/* Command 6C: variable 0 = n; and 32 more commands in this frame. */
void func_800BED28(void) {
    D_800E6470 += 0x20;
    func_800B5B98(0, func_800B5C1C(1));
    D_1F800004->pc += 3;
}

/* Command 6D: variable = variable 0 */
void func_800BED80(void) {
    s32 v = func_800B5BEC(1) & 0xFFFF;

    func_800B5B98(v, func_800B5B34(0));
    D_1F800004->pc += 3;
}

/* Command 6E: Exchange two variables. */
void func_800BEDD8(void) {
    s32 a = func_800B5B34(func_800B5BEC(1));
    s32 b = func_800B5B34(func_800B5BEC(3));

    func_800B5B98(func_800B5BEC(3), a);
    func_800B5B98(func_800B5BEC(1), b);
    D_1F800004->pc += 5;
}

/* Command 6F: variable = byte of a table in the script */
void func_800BEE68(void) {
    u16 v = func_800B5BEC(1) + func_800B5C1C(5);

    func_800B5B98(func_800B5BEC(3), D_800E14B8[v]);
    D_1F800004->pc += 7;
}

/* Command 70: variable = two bytes of a table in the script (0: without sign) */
void func_800BEEDC(void) {
    u16 off = func_800B5BEC(1) + func_800B5C1C(5);

    if (D_800E14B8[D_1F800004->pc + 7] == 0) {
        func_800B5B98(func_800B5BEC(3), D_800E14B8[off] | (D_800E14B8[off + 1] << 8));
    } else {
        func_800B5B98(func_800B5BEC(3), (s16)(D_800E14B8[off] + (D_800E14B8[off + 1] << 8)));
    }
    D_1F800004->pc += 8;
}

/* Command 71: Set a bit: number of the variable * 16 + bit. */
void func_800BEFC0(void) {
    u32 v = func_800B5C54(1, D_800E14B8[D_1F800004->pc + 3], 0x80);
    u32 idx = v >> 4;
    s32 bit = 1 << (v & 0xF);

    func_800B5B98(idx, func_800B5B34(idx) | bit);
    D_1F800004->pc += 4;
}

/* Command 72: Clear it. */
void func_800BF050(void) {
    u32 v = func_800B5C54(1, D_800E14B8[D_1F800004->pc + 3], 0x80);
    u32 idx = v >> 4;
    s32 bit = 1 << (v & 0xF);

    func_800B5B98(idx, func_800B5B34(idx) & ~bit);
    D_1F800004->pc += 4;
}

/* Command 73: If it is set. */
void func_800BF0E4(void) {
    u32 v = func_800B5C54(1, D_800E14B8[D_1F800004->pc + 3], 0x80);
    s32 bit = 1 << (v & 0xF);

    if (func_800B5B34(v >> 4) & bit) {
        D_1F800004->pc += 6;
    } else {
        D_1F800004->pc = func_800B5BEC(4);
    }
}

/* Command 68: Change the color of the screen: how, r, g, b, frames. */
void func_800BF178(void) {
    s32 a = func_800B5C1C(9);
    s32 b = func_800B5C1C(3) & 0xFF;
    s32 c = func_800B5C1C(5) & 0xFF;
    s32 d = func_800B5C1C(7) & 0xFF;

    func_800AD2C0(1, a, b, c, d, func_800B5C1C(1));
    D_1F800004->pc += 0xB;
}

/* Command 67: Colors of the light on the 16 kinds of floor, from a table in the script. */
void func_800BF21C(void) {
    s32 i;
    u16 r = func_800B5BEC(1);

    for (i = 0; i < 16; i++) {
        D_800E3A50.light[i].r = D_800E14B8[i * 4 + r];
        D_800E3A50.light[i].g = D_800E14B8[i * 4 + r + 1];
        D_800E3A50.light[i].b = D_800E14B8[i * 4 + r + 2];
    }
    D_1F800004->pc += 3;
}

/* Command 66: Height of the water of kind 0 to 2. */
void func_800BF2C0(void) {
    s32 v = func_800B5C54(2, D_800E14B8[D_1F800004->pc + 4], 0x80);

    D_800E3A50.water[D_800E14B8[D_1F800004->pc + 1]] = v;
    D_1F800004->pc += 5;
}

/* Command 64: How much lower the picture follows. */
void func_800BF344(void) {
    D_800E3A50.followDy = func_800B5C54(1, D_800E14B8[D_1F800004->pc + 3], 0x80);
    D_1F800004->pc += 4;
}

/* One of the bytes that the scripts keep. */
s32 func_800BF3A4(s32 n, s32 i) {
    switch (i) {
    case 0:
        return D_800E256C[n][0];
    case 1:
        return D_800E256C[n][1];
    case 2:
        return D_800E256C[n][2];
    case 3:
        return D_800E256C[n][3];
    }
    return 0;
}

/* Change it. (Returns nothing, but was declared as if.) */
s32 func_800BF458(s32 n, s32 i, s32 value) {
    switch (i) {
    case 0:
        ((s32 *)D_800E256C)[n] = (((s32 *)D_800E256C)[n] & ~0xFF) | value;
        break;
    case 1:
        value <<= 8;
        ((s32 *)D_800E256C)[n] = (((s32 *)D_800E256C)[n] & 0xFFFF00FF) | value;
        break;
    case 2:
        value <<= 16;
        ((s32 *)D_800E256C)[n] = (((s32 *)D_800E256C)[n] & 0xFF00FFFF) | value;
        break;
    case 3:
        value <<= 24;
        ((s32 *)D_800E256C)[n] = (((s32 *)D_800E256C)[n] & 0x00FFFFFF) | value;
        break;
    }
}

/* Command 75: byte = n */
void func_800BF520(void) {
    s32 v = func_800B5C1C(3);

    func_800BF458(D_800E14B8[D_1F800004->pc + 1], D_800E14B8[D_1F800004->pc + 2], v);
    D_1F800004->pc += 5;
}

/* Command 76: byte |= n */
void func_800BF588(void) {
    s32 v = func_800BF3A4(D_800E14B8[D_1F800004->pc + 1], D_800E14B8[D_1F800004->pc + 2]);

    v |= func_800B5C1C(3);
    func_800BF458(D_800E14B8[D_1F800004->pc + 1], D_800E14B8[D_1F800004->pc + 2], v);
    D_1F800004->pc += 5;
}

/* Command 77: variable = byte */
void func_800BF628(void) {
    s32 v = func_800BF3A4(D_800E14B8[D_1F800004->pc + 1], D_800E14B8[D_1F800004->pc + 2]);

    func_800B5B98(func_800B5BEC(3), v);
    D_1F800004->pc += 5;
}

/* Command 78: byte &= n */
void func_800BF6A8(void) {
    s32 v = func_800BF3A4(D_800E14B8[D_1F800004->pc + 1], D_800E14B8[D_1F800004->pc + 2]);

    v &= func_800B5C1C(3);
    func_800BF458(D_800E14B8[D_1F800004->pc + 1], D_800E14B8[D_1F800004->pc + 2], v);
    D_1F800004->pc += 5;
}

/* Look for a free place in the party. -1: none, or already in it. */
s32 func_800BF748(s32 character, s32 *slot) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (D_8007E6C0[i] == character) {
            return -1;
        }
        if (D_8007E6C0[i] == 0xFF) {
            *slot = i;
            return 0;
        }
    }
    return -1;
}

/* Begin to load the model and the texture of somebody in the party. */
void func_800BF798(s32 character, s32 slot) {
    s32 size;

    func_8004582C(5);
    func_80044EE0(0);
    D_800E55D0[0].file = D_8006EBC8.chars[D_8007E6C0[slot]].portrait * 2 + 2;
    D_800E55D0[0].dst = D_8007E6D8[slot] = func_8003D8F4(0x8800, 1, 2);
    size = func_80044924(D_8006EBC8.chars[D_8007E6C0[slot]].portrait * 2 + 3);
    D_800E55D0[1].file = D_8006EBC8.chars[D_8007E6C0[slot]].portrait * 2 + 3;
    D_800E55D0[1].dst = D_8007E778[slot] = func_8003D8F4(size, 1, 2);
    D_800E55D0[2].dst = 0;
    D_800E55D0[2].file = 0;
    func_80046698(D_800E55D0, 0);
    D_800E6490 = character;
    D_800E647C = slot;
}

/* Command D9: Give a character another model (clothes, for example). The second part waits for it. */
void func_800BF90C(void) {
    s32 portrait, character, slot;
    Character *p;

    if (func_800BDC54() == -1) {
        D_800E6480 = 1;
        return;
    }
    portrait = func_800B5C1C(3);
    character = func_800BAA90(func_800B5C1C(1));
    if (character != 0xFF) {
        {
            Character *base = D_8006EBC8.chars; /* FAKE: `p = &D_8006EBC8.chars[character]` */

            p = base + character;
        }
        if (p->portrait != portrait) {
            slot = func_800BAA38(character);
            if (slot != -1) {
                if (D_800E5464 == 0) {
                    p->portrait = portrait;
                    DrawSync(0);
                    D_800E5464 = 1;
                    func_800BF798(character, slot);
                    D_800E6480 = 1;
                    D_1F800004->pc += 5;
                } else {
                    D_800E6480 = 1;
                }
                return;
            }
            p->portrait = portrait;
        }
    }
    D_1F800004->pc += 6;
}

/* Command DB: variable = number of the model of a character */
void func_800BFA44(void) {
    s32 i = func_800BAA90(func_800B5C1C(1));
    s32 v = 0;

    if (i != 0xFF) {
        v = D_8006EBC8.chars[i].portrait;
    }
    func_800B5B98(func_800B5BEC(3), v);
    D_1F800004->pc += 5;
}

/* Command 7B: Put a character into the party. */
void func_800BFAD4(void) {
    s32 a, slot;

    if (func_800BDC54() != -1 && D_800E5464 == 0) {
        func_80044EE0(0);
        a = func_800B5C1C(1);
        if (a < 0x2C) {
            func_800B950C(a);
            if (func_800BF748(a, &slot) == 0) {
                D_800E5464 = 1;
                D_8007E6C0[slot] = a;
                func_800BF798(a, slot);
                D_1F800004->pc += 3;
                return;
            }
        }
        D_1F800004->pc += 4;
    } else {
        D_800E6480 = 1;
    }
}

/* Width and height of the model. */
void func_800BFBC4(Actor *actor, FieldObject *object) {
    s16 size[4];

    func_80095A08(actor, size);
    if (size[0] < size[2]) {
        object->modelWidth = size[2];
    } else {
        object->modelWidth = size[0];
    }
    object->modelHeight = size[1];
}

/* Somebody new in the party: start the object that says (with command 0E) that it is this character anew, at the leader's place. */
void func_800BFC20(s32 character) {
    s32 i, pc, oldObject, oldPc, old6478;
    FieldObject *old;

    if (D_800E546C == 0) {
        old6478 = D_800E6478;
        old = D_1F800004;
        oldPc = old->pc;
        oldObject = D_800E6474;
        for (i = 0; i < D_800E2508.nobjects; i++) {
            D_1F800004 = &D_800E2508.objects[i];
            D_800E6474 = i;
            pc = func_800B5AD0(i, 0);
            D_1F800004->pc = pc;
            if (D_800E14B8[pc] == 0xE && func_800BAA90(D_800E14B8[pc + 1]) == character) {
                func_800AFBD0(i, 1);
                D_1F800004 = &D_800E2508.objects[i];
                D_800E6474 = i;
                pc = func_800B5AD0(i, 2);
                D_1F800004->pc = pc;
                if (D_800E14B8[pc] == 0) {
                    D_1F800004->w38 |= 8;
                }
                pc = func_800B5AD0(i, 3);
                D_1F800004->pc = pc;
                if (D_800E14B8[pc] == 0) {
                    D_1F800004->w38 |= 4;
                }
                D_1F800004->pc = func_800B5AD0(i, 0);
                D_800E6478 = 0;
                D_800E6484 = 1;
                func_800CED44(0xFFFF);
                D_1F800004->x.w = D_800E2508.objects[D_800E3A50.leader].x.w;
                D_1F800004->y.w = D_800E2508.objects[D_800E3A50.leader].y.w;
                D_1F800004->z.w = D_800E2508.objects[D_800E3A50.leader].z.w;
                D_1F800004->normal.vx = D_800E2508.objects[D_800E3A50.leader].normal.vx;
                D_1F800004->normal.vy = D_800E2508.objects[D_800E3A50.leader].normal.vy;
                D_1F800004->normal.vz = D_800E2508.objects[D_800E3A50.leader].normal.vz;
                D_1F800004->ground = D_800E2508.objects[D_800E3A50.leader].ground;
                D_1F800004->triangle = D_800E2508.objects[D_800E3A50.leader].triangle;
                D_1F800004->hF8 = D_800E2508.objects[D_800E3A50.leader].hF8;
                D_1F800004->angle = D_800E2508.objects[D_800E3A50.leader].angle;
                D_1F800004->hFC = D_800E2508.objects[D_800E3A50.leader].hFC;
                D_800E6484 = 0;
                break;
            }
        }
        D_800E6478 = old6478;
        D_1F800004 = old;
        old->pc = oldPc;
        D_800E6474 = oldObject;
    }
}

/* Make an actor from a model. */
Actor *func_800C0048(void *model, s32 mode) {
    Actor *actor = func_8003D8F4(0x1000, mode, 2);

    actorCreateAt(model, actor, (u8 *)actor + 0x1000);
    return actor;
}

/* Give an object the model of somebody in the party. */
void func_800C008C(FieldObject *object, s32 slot) {
    Actor *actor;

    actor = func_800C0048(D_800E5598[slot].model, 0);
    object->actor = actor;
    actorClearFlags(actor, ACTOR_SHADOW);
    actorSetTexture(object->actor, 1, 0, D_800E5598[slot].x, D_800E5598[slot].y);
    actorSetClut(object->actor, D_800E5598[slot].clutX, D_800E5598[slot].clutY);
    actorStartMotion(object->actor, func_800B74B0(object, object->standMotion), 0);
    actorUpdateMotion(object->actor);
    actorBoneMatrices(object->actor);
    D_800A1258 = (MATRIX *)object;
    actorWorldMatrices(object->actor);
    func_800BFBC4(object->actor, object);
    object->lastMotion = -1;
    object->b26D = 0;
    object->w274.w |= 0x100;
    object->w38 &= ~0x4000;
    object->character = D_8007E6C0[slot];
    object->speaker = D_8007E6C0[slot];
    if (object->w270.bit.split) {
        if (!((object->w270.w >> 28) & 1)) {
            actor = func_800C0048(D_800E5598[slot].model, 0);
            object->actor2 = actor;
            actorClearFlags(actor, ACTOR_SHADOW);
            actorSetTexture(object->actor2, 1, 0, D_800E5598[slot].x, D_800E5598[slot].y);
            actorSetClut(object->actor2, D_800E5598[slot].clutX, D_800E5598[slot].clutY);
        } else {
            actor = actorCreate(D_800E5050[object->model2].model, 0);
            object->actor2 = actor;
            actorClearFlags(actor, ACTOR_SHADOW);
            actorSetTexture(object->actor2, 1, 0, D_800E5050[object->model2].x, D_800E5050[object->model2].y);
            actorSetClut(object->actor2, D_800E5050[object->model2].clutX, D_800E5050[object->model2].clutY);
        }
        actorSetFlags(object->actor2, object->surfaceAxis);
        actorStartMotion(object->actor2, func_800B74B0(object, object->standMotion), 0);
        actorUpdateMotion(object->actor2);
        actorBoneMatrices(object->actor2);
        D_800A1258 = (MATRIX *)object;
        actorWorldMatrices(object->actor2);
    }
}

/* Command DA: The second part of D9: wait until the model is there, then use it. */
void func_800C02EC(void) {
    s32 n, m;

    if (func_80044EE0(1) == 0) {
        func_80044EE0(0);
        func_800C0658(D_800E647C);
        *(CharModel *)D_800E5598[D_800E647C].model = *(CharModel *)D_8007E6D8[D_800E647C];
        func_8003D504(D_8007E6D8[D_800E647C]);
        func_800A54D4(D_8007E778[D_800E647C], D_800E5598[D_800E647C].x, D_800E5598[D_800E647C].y, D_800E5598[D_800E647C].clutX, D_800E5598[D_800E647C].clutY);
        func_8003D504(D_8007E778[D_800E647C]);
        func_800C08AC(D_800E647C);
        D_1F800004->pc -= 5;
        n = func_800BAA90(func_800B5C1C(1));
        if (n != 0xFF) {
            m = func_800BAA38(n);
            if (m != -1 && D_800724F0[m] != 0xFF) {
                func_800C008C(&D_800E257C[D_800724F0[m]], m);
            }
        }
        D_800E5464 = 0;
        D_1F800004->pc += 6;
    } else {
        D_800E6480 = 1;
    }
}

/* Command 7C: The second part of 7B: wait until the model is there, then bring the character into the area. */
void func_800C04D4(void) {
    if (D_800E546C != 0) {
        func_80044EE0(0);
    }
    if (func_80044EE0(1) == 0) {
        func_80044EE0(0);
        *(CharModel *)D_800E5598[D_800E647C].model = *(CharModel *)D_8007E6D8[D_800E647C];
        func_8003D504(D_8007E6D8[D_800E647C]);
        func_800A54D4(D_8007E778[D_800E647C], D_800E5598[D_800E647C].x, D_800E5598[D_800E647C].y, D_800E5598[D_800E647C].clutX, D_800E5598[D_800E647C].clutY);
        func_8003D504(D_8007E778[D_800E647C]);
        func_800C08AC(D_800E647C);
        func_800BFC20(D_800E6490);
        func_800B6C28();
        D_1F800004->pc += 1;
        D_800E5464 = 0;
    } else {
        D_800E6480 = 1;
    }
}

/* Take the actors away from the object of somebody in the party. */
void func_800C0658(s32 slot) {
    s32 object = D_800724F0[slot];

    if (object == 0xFF) {
        return;
    }
    if (D_800E2508.objects[object].w38 & 0x4000) {
        return;
    }
    D_800E2508.objects[object].motion = D_800E2508.objects[object].standMotion;
    D_800E2508.objects[object].w274.w |= 0x100;
    if (D_800E2508.objects[object].w270.bit.hasMotionFile) {
        actorStartMotion(D_800E2508.objects[object].actor, func_800B74B0(&D_800E2508.objects[object], D_800E2508.objects[object].standMotion), 0);
        actorUpdateMotion(D_800E2508.objects[object].actor);
        actorClearMoreMotions(D_800E2508.objects[object].actor);
    }
    actorFree(D_800E2508.objects[object].actor);
    if (D_800E2508.objects[object].w270.bit.split) {
        if (D_800E2508.objects[object].w270.bit.hasMotionFile) {
            actorStartMotion(D_800E2508.objects[object].actor2, func_800B74B0(&D_800E2508.objects[object], D_800E2508.objects[object].standMotion), 0);
            actorUpdateMotion(D_800E2508.objects[object].actor2);
            actorClearMoreMotions(D_800E2508.objects[object].actor2);
        }
        actorFree(D_800E2508.objects[object].actor2);
    }
    if (D_800E2508.objects[object].w270.bit.hasMotionFile) {
        func_8003D504(D_800E2508.objects[object].motionFile);
    }
    D_800E2508.objects[object].w270.w &= ~0x1000;
    D_800E2508.objects[object].w38 |= 0x4000;
}

/* Make the model at a place ready ... */
void func_800C08AC(s32 slot) {
    actorFileToPointers(D_800E5598[slot].model);
    actorFileMoveUvDown(D_800E5598[slot].model, 0, D_800E5598[slot].y);
}

/* ... undo it, so that it can be moved. */
void func_800C08F4(s32 slot) {
    actorFileMoveUvUp(D_800E5598[slot].model, 0, D_800E5598[slot].y);
    actorFileToOffsets(D_800E5598[slot].model);
}

/* Move the model and texture of b to a. */
void func_800C093C(s32 a, s32 b) {
    if (D_8007E6C0[a] != 0xFF) {
        func_800C08F4(a);
    }
    if (D_8007E6C0[b] != 0xFF) {
        func_800C08F4(b);
        *(CharModel *)D_800E5598[a].model = *(CharModel *)D_800E5598[b].model;
        func_800D6C18(D_800E5598[b].x, D_800E5598[b].y, 0x40, 0x80, D_800E5598[a].x, D_800E5598[a].y);
        func_800D6C18(D_800E5598[b].clutX, D_800E5598[b].clutY, 0x100, 1, D_800E5598[a].clutX, D_800E5598[a].clutY);
        func_800C08AC(a);
    }
}

/* Exchange them. */
void func_800C0A78(s32 a, s32 b) {
    void *buf;

    buf = func_8003D8F4(0x4000, 0, 2);
    func_800D6C58(D_800E5598[b].x, D_800E5598[b].y, 0x40, 0x80, buf);
    func_800D6C18(D_800E5598[a].x, D_800E5598[a].y, 0x40, 0x80, D_800E5598[b].x, D_800E5598[b].y);
    func_800D6C94(D_800E5598[a].x, D_800E5598[a].y, 0x40, 0x80, buf);
    func_800D6C58(D_800E5598[b].clutX, D_800E5598[b].clutY, 0x100, 1, buf);
    func_800D6C18(D_800E5598[a].clutX, D_800E5598[a].clutY, 0x100, 1, D_800E5598[b].clutX, D_800E5598[b].clutY);
    func_800D6C94(D_800E5598[a].clutX, D_800E5598[a].clutY, 0x100, 1, buf);
    func_8003D504(buf);
    buf = func_8003D8F4(0x8800, 0, 2);
    *(CharModel *)buf = *(CharModel *)D_800E5598[b].model;
    *(CharModel *)D_800E5598[b].model = *(CharModel *)D_800E5598[a].model;
    *(CharModel *)D_800E5598[a].model = *(CharModel *)buf;
    func_8003D504(buf);
}

/* Exchange two characters of the party. */
void func_800C0C98(s32 a, s32 b) {
    s32 t;
    u16 h;

    if (D_8007E6C0[b] != 0xFF) {
        h = D_8006EBC8.h2310[a + 0xB8];
        D_8006EBC8.h2310[a + 0xB8] = D_8006EBC8.h2310[b + 0xB8];
        D_8006EBC8.h2310[b + 0xB8] = h;
        D_800E57A0[0xB8] = D_8006EBC8.h2310[0xB8];
        D_800E57A0[0xB9] = D_8006EBC8.h2310[0xB9];
        D_800E57A0[0xBA] = D_8006EBC8.h2310[0xBA];
        func_800C08F4(b);
        func_800C08F4(a);
        func_800C0A78(b, a);
        func_800C08AC(a);
        func_800C08AC(b);
        t = D_800E2508.objects[D_800724F0[b]].model2;
        D_800E2508.objects[D_800724F0[b]].model2 = D_800E2508.objects[D_800724F0[a]].model2;
        D_800E2508.objects[D_800724F0[a]].model2 = t;
        t = D_800E2508.objects[D_800724F0[b]].w270.bit.ownModel2;
        D_800E2508.objects[D_800724F0[b]].w270.bit.ownModel2 = D_800E2508.objects[D_800724F0[a]].w270.bit.ownModel2;
        D_800E2508.objects[D_800724F0[a]].w270.bit.ownModel2 = t;
    }
}

/* The object of somebody in the party goes away. */
void func_800C0E84(s32 slot) {
    if (D_800724F0[slot] != 0xFF) {
        func_800AFBD0(D_800724F0[slot], 1);
        D_800E257C[D_800724F0[slot]].w38 |= 0x10;
        D_800724F0[slot] = 0xFF;
    }
}

/* Put the object of a where that of b is. */
void func_800C0F08(s32 a, s32 b) {
    if (b == 0xFF || a == 0xFF) {
        return;
    }
    D_800E2508.objects[D_800724F0[a]].x.w = D_800E2508.objects[D_800724F0[b]].x.w;
    D_800E2508.objects[D_800724F0[a]].y.w = D_800E2508.objects[D_800724F0[b]].y.w;
    D_800E2508.objects[D_800724F0[a]].z.w = D_800E2508.objects[D_800724F0[b]].z.w;
    D_800E2508.objects[D_800724F0[a]].ground = D_800E2508.objects[D_800724F0[b]].ground;
    D_800E2508.objects[D_800724F0[a]].triangle = D_800E2508.objects[D_800724F0[b]].triangle;
    D_800E2508.objects[D_800724F0[a]].hF8 = D_800E2508.objects[D_800724F0[b]].hF8;
    D_800E2508.objects[D_800724F0[a]].angle = D_800E2508.objects[D_800724F0[b]].angle;
    D_800E2508.objects[D_800724F0[a]].hFC = D_800E2508.objects[D_800724F0[b]].hFC;
}

/* Command 7D: Take a character out of the party; those behind move up. */
void func_800C1160(void) {
    s32 n, *q;

    if (D_800E5464 == 0) {
        n = func_800BAA38(func_800BAA90(D_800E14B8[D_1F800004->pc + 1]));
        if (D_800E546C != 0) {
            switch (n) {
            case 0:
                func_800C093C(0, 1);
                D_8007E6C0[0] = D_8007E6C0[1];
                D_8007E6C0[1] = 0xFF;
                func_800C093C(1, 2);
                D_8007E6C0[1] = D_8007E6C0[2];
                D_8007E6C0[2] = 0xFF;
                break;
            case 1:
                func_800C093C(1, 2);
                D_8007E6C0[1] = D_8007E6C0[2];
                D_8007E6C0[2] = 0xFF;
                break;
            case 2:
                func_800C08F4(2);
                D_8007E6C0[2] = 0xFF;
                break;
            }
        } else if (n != -1) {
            DrawSync(0);
            q = D_800724F0;
            switch (n) {
            case 0:
                func_800C0658(0);
                func_800C0658(1);
                func_800C0658(2);
                func_800C093C(0, 1);
                D_8007E6C0[0] = D_8007E6C0[1];
                D_8007E6C0[1] = 0xFF;
                func_800C093C(1, 2);
                D_8007E6C0[1] = D_8007E6C0[2];
                D_8007E6C0[2] = 0xFF;
                if (q[1] == 0xFF) {
                    func_800C0E84(0);
                } else {
                    func_800C008C(&D_800E2508.objects[q[0]], 0);
                    if (q[2] == 0xFF) {
                        func_800C0E84(1);
                    } else {
                        func_800C008C(&D_800E2508.objects[q[1]], 1);
                        func_800C0F08(1, 2);
                        func_800C0E84(2);
                    }
                }
                break;
            case 1:
                func_800C0658(1);
                func_800C0658(2);
                func_800C093C(1, 2);
                D_8007E6C0[1] = D_8007E6C0[2];
                D_8007E6C0[2] = 0xFF;
                if (q[2] == 0xFF) {
                    func_800C0E84(1);
                } else {
                    func_800C008C(&D_800E2508.objects[q[1]], 1);
                    func_800C0F08(1, 2);
                    func_800C0E84(2);
                }
                break;
            case 2:
                func_800C0658(2);
                func_800C08F4(2);
                D_8007E6C0[2] = 0xFF;
                func_800C0E84(2);
                break;
            }
        }
        D_1F800004->pc += 2;
    } else {
        D_800E6480 = 1;
    }
}

/* Command 7A: If an object stands on this kind of floor. */
void func_800C14A8(void) {
    s32 i = func_800C6BA4(1);

    if (i != 0xFF && func_800B5C1C(2) == D_800E2508.triangles[D_800E2508.objects[i].triangle].ground) {
        D_1F800004->pc += 6;
    } else {
        D_1F800004->pc = func_800B5BEC(4);
    }
}

/* Command 79: If an object is nearer than n. */
void func_800C1560(void) {
    s32 i = func_800C6BA4(1);

    if (i != 0xFF) {
        FieldObject *a = &D_800E257C[i];
        FieldObject *c = D_1F800004;
        s32 d = func_800AF46C(c->x.h.hi - a->x.h.hi, c->y.h.hi - a->y.h.hi, c->z.h.hi - a->z.h.hi);

        if (d < func_800B5C1C(2)) {
            D_1F800004->pc += 6;
            return;
        }
    }
    D_1F800004->pc = func_800B5BEC(4);
}

/* Command D8: ... and in front, up to this angle to each side. */
void func_800C162C(void) {
    s32 n = func_800C6BA4(1);

    if (n != 0xFF) {
        FieldObject *a = &D_800E257C[n];
        s32 d = func_800AF46C(D_1F800004->x.h.hi - a->x.h.hi, D_1F800004->y.h.hi - a->y.h.hi, D_1F800004->z.h.hi - a->z.h.hi);

        if (d < func_800B5C1C(2)) {
            s32 ang, lim;
            s32 dx = a->x.h.hi - D_1F800004->x.h.hi;

            ang = (-func_80027684(a->z.h.hi - D_1F800004->z.h.hi, dx) - 0x400) & 0xFFF;
            ang = (ang - D_1F800004->hFC) & 0xFFF;
            lim = func_800B5C1C(4);
            if (ang < lim || (-lim & 0xFFF) < ang) {
                D_1F800004->pc += 8;
                return;
            }
        }
    }
    D_1F800004->pc = func_800B5BEC(6);
}

/* Command 80: Turn off one of 64 switches. */
void func_800C1768(void) {
    s32 v = func_800B5C1C(1);

    D_800E3A50.flags[v >> 5] &= ~(1 << (v & 0x1F));
    D_1F800004->pc += 3;
}

/* Command 81: Turn it on. */
void func_800C17D0(void) {
    s32 v = func_800B5C1C(1);

    D_800E3A50.flags[v >> 5] |= 1 << (v & 0x1F);
    D_1F800004->pc += 3;
}

/* Command 7F: Wait until the movie is over. */
void func_800C1834(void) {
    if (D_800E5458 == 1) {
        D_800E6480 = 1;
        return;
    }
    D_1F800004->pc++;
}

/* Command 7E: Play a movie: its number, 0: only the movie, 1: the field goes on. */
void func_800C1870(void) {
    s32 r, n, k;

    if (func_800BDC54() == -1) {
        D_800E6480 = 1;
        return;
    }
    D_800E6738 = 1;
    D_800E6760 = 1;
    r = func_800B5C1C(1);
    D_800E5760.number = n = r & 0xFF;
    k = n * 6;
    D_800E5760.h2A = 1;
    if (D_8006B47A == 1) {
        D_800E5760.first = D_800E1E6C[k];
        D_800E5760.w1C = D_800E1E6C[k + 1];
        D_800E5760.last = D_800E1E6C[k + 2];
        D_800E5760.kind = D_800E1E6C[k + 3];
        D_800E5760.file = D_800E1E6C[k + 4];
        D_800E5760.volume = D_800E1E6C[k + 5];
    } else {
        D_800E5760.first = D_800E20AC[k];
        D_800E5760.w1C = D_800E20AC[k + 1];
        D_800E5760.last = D_800E20AC[k + 2];
        D_800E5760.kind = D_800E20AC[k + 3];
        D_800E5760.file = D_800E20AC[k + 4];
        D_800E5760.volume = D_800E20AC[k + 5];
    }
    if (D_800E5760.kind == 3) {
        D_800E6760 = 2;
        D_800E5760.kind = 0;
        D_800E66EC = 0;
    }
    if (D_800E5760.kind == 4) {
        D_800E6760 = 2;
        D_800E5760.kind = 0;
        D_800E66EC = 1;
    }
    D_800E5760.mode = r >> 8;
    D_800E5760.flags = 0;
    D_800E5760.h2E = 0;
    D_800E5760.stop = 0;
    D_800E5458 = 1;
    if (D_800E5760.h34 != 0) {
        D_800E5760.flags = 8;
    }
    D_1F800004->pc += 3;
}

/* Command D4: ... with flags as well; the low two bits: the same as in 7E. */
void func_800C1A54(void) {
    s32 r, n, k;

    if (func_800BDC54() == -1) {
        D_800E6480 = 1;
        return;
    }
    D_800E6738 = 1;
    D_800E6760 = 1;
    D_800E5760.file = D_800E5760.number = n = func_800B5C1C(1) & 0xFF;
    k = n * 6;
    D_800E5760.h2A = 1;
    if (D_8006B47A == 1) {
        D_800E5760.first = D_800E1E6C[k];
        D_800E5760.w1C = D_800E1E6C[k + 1];
        D_800E5760.last = D_800E1E6C[k + 2];
        D_800E5760.kind = D_800E1E6C[k + 3];
        D_800E5760.file = D_800E1E6C[k + 4];
        D_800E5760.volume = D_800E1E6C[k + 5];
    } else {
        D_800E5760.first = D_800E20AC[k];
        D_800E5760.w1C = D_800E20AC[k + 1];
        D_800E5760.last = D_800E20AC[k + 2];
        D_800E5760.kind = D_800E20AC[k + 3];
        D_800E5760.file = D_800E20AC[k + 4];
        D_800E5760.volume = D_800E20AC[k + 5];
    }
    D_800E5760.h2E = 0;
    D_800E5760.stop = 0;
    r = func_800B5C1C(3);
    D_800E5760.mode = r & 3;
    D_800E5458 = 1;
    D_800E5760.flags = r;
    if (D_800E5760.kind == 3) {
        D_800E6760 = 2;
        D_800E5760.kind = 0;
        D_800E66EC = 0;
    }
    if (D_800E5760.kind == 4) {
        D_800E6760 = 2;
        D_800E5760.kind = 0;
        D_800E66EC = 1;
    }
    if (D_800E5760.h34 != 0) {
        D_800E5760.flags = r | 8;
    }
    D_1F800004->pc += 5;
}

/* Command 82: Size of an object. 1: x, 2: y, 4: z. */
void func_800C1C28(void) {
    s32 a = func_800C6BA4(2);

    if (a != 0xFF) {
        if (D_800E14B8[D_1F800004->pc + 1] & 1) {
            D_800E257C[a].scale.vx = func_800B5C1C(3);
        }
        if (D_800E14B8[D_1F800004->pc + 1] & 2) {
            D_800E257C[a].scale.vy = func_800B5C1C(3);
        }
        if (D_800E14B8[D_1F800004->pc + 1] & 4) {
            D_800E257C[a].scale.vz = func_800B5C1C(3);
        }
    }
    D_1F800004->pc += 5;
}

/* Command 74: Speed of the motion of an object. */
void func_800C1D88(void) {
    s32 v = func_800C6BA4(4);

    if (v != 0xFF) {
        D_800E257C[v].motionSpeed = func_800B5C54(1, D_800E14B8[D_1F800004->pc + 3], 0x80);
    }
    D_1F800004->pc += 5;
}

/* Command B7: Speed of its own motion. */
void func_800C1E20(void) {
    D_1F800004->motionSpeed = func_800B5C54(1, D_800E14B8[D_1F800004->pc + 3], 0x80);
    D_1F800004->pc += 4;
}

/* Command 63: By how much the directions of the buttons are turned. */
void func_800C1E7C(void) {
    D_800E3A50.padAngle = func_800B5C1C(1);
    D_1F800004->pc += 3;
}

/* Command 62: Place, size and flags of the windows for what the object says: x, y, columns, rows, flags. */
void func_800C1EBC(void) {
    D_1F800004->windowX = func_800B5C1C(1);
    D_1F800004->windowY = func_800B5C1C(3);
    D_1F800004->windowColumns = func_800B5C1C(5);
    D_1F800004->windowRows = func_800B5C1C(7);
    D_1F800004->windowFlags = func_800B5C1C(9);
    D_1F800004->pc += 0xB;
}

/* Command 61: Move the picture so that an object is in the middle, in some frames. */
void func_800C1F3C(void) {
    s32 x, y, i, n, a, b;

    D_800E3A50.bits.w |= 1;
    if (D_800E14B8[D_1F800004->pc + 1] == 0) {
        i = func_800C6BA4(2);
        if (i != 0xFF) {
            func_800ABDFC(i, &x, &y, 0);
            y = 0x78 - y;
            x = 0xA0 - x;
            if (!((D_800E3A50.bits.w >> 8) & 1)) {
                if (D_800E3A50.maxX < x) {
                    x = D_800E3A50.maxX;
                }
                if (x < D_800E3A50.minX) {
                    x = D_800E3A50.minX;
                }
                if (D_800E3A50.maxY < y) {
                    y = D_800E3A50.maxY;
                }
                if (y < D_800E3A50.minY) {
                    y = D_800E3A50.minY;
                }
            }
            x <<= 16;
            y <<= 16;
            n = func_800B5C1C(3);
            if (n == 0) {
                D_800E3A50.scrollX.w = x;
                D_800E3A50.scrollY.w = y;
                D_1F800004->pc += 7;
            } else {
                a = D_800E39E4[0] << 16;
                b = D_800E39E4[1] << 16;
                D_800E3A50.scrollX.w = a;
                D_800E3A50.scrollY.w = b;
                if (n == 0x7FFF) {
                    n = func_800AF4B4((x - a) >> 16, (y - b) >> 16);
                }
                D_800E3A50.scrollLeft = n;
                D_800E3A50.scrollStepX = (x - a) / n + 1;
                D_800E3A50.scrollStepY = (y - b) / n + 1;
                D_1F800004->pc += 5;
            }
        } else {
            D_1F800004->pc += 7;
        }
    } else if (D_800E3A50.scrollLeft < 0) {
        D_800E3A50.scrollStepY = 0;
        D_800E3A50.scrollStepX = 0;
        D_1F800004->pc += 2;
    } else {
        D_800E3A50.scrollX.w += D_800E3A50.scrollStepX;
        D_800E3A50.scrollY.w += D_800E3A50.scrollStepY;
    }
    D_800E3A50.scrollLeft--;
    D_800E6480 = 1;
}

/* Command 5E: Move the picture back to the leader, in some frames. */
void func_800C21E4(void) {
    s32 x, y, a, b, tx, ty, n;

    if (D_800E14B8[D_1F800004->pc + 1] == 0) {
        D_800E3A50.scrollX.w = a = D_800E39E4[0] << 16;
        D_800E3A50.scrollY.w = b = D_800E39E4[1] << 16;
        D_800E3A50.bits.w |= 1;
        func_800ABDFC(D_800E3A50.leader, &x, &y, D_800E3A50.followDy);
        tx = (0xA0 - x) << 16;
        ty = (0x78 - y) << 16;
        n = func_800B5C1C(2);
        if (n == 0) {
            D_1F800004->pc += 6;
            D_800E3A50.scrollStepY = 0;
            D_800E3A50.scrollStepX = 0;
            D_800E3A50.bits.w &= ~1;
            func_800AC01C(0);
        } else {
            if (n == 0x7FFF) {
                n = func_800AF4B4((tx - a) >> 16, (ty - b) >> 16);
            }
            D_800E3A50.scrollLeft = n;
            D_800E3A50.scrollStepX = (tx - a) / n + 1;
            D_800E3A50.scrollStepY = (ty - b) / n + 1;
            D_1F800004->pc += 4;
        }
    } else if (D_800E3A50.scrollLeft < 0) {
        D_800E3A50.scrollStepY = 0;
        D_800E3A50.scrollStepX = 0;
        D_800E3A50.bits.w &= ~1;
        func_800AC01C(0);
        D_1F800004->pc += 2;
    } else {
        D_800E3A50.scrollX.w += D_800E3A50.scrollStepX;
        D_800E3A50.scrollY.w += D_800E3A50.scrollStepY;
    }
    D_800E3A50.scrollLeft--;
    D_800E6480 = 1;
}

/* Command 4B: For the developers: print a variable. */
void func_800C2400(void) {
    s32 v = func_800B5B34(func_800B5BEC(1));

    if (D_8006B3F9 == 0) {
        func_8002FE30("DEBUG=%xh %d \n", v, v);
    }
    D_1F800004->pc += 3;
}

/* Command 65: variable = D_800E4908 */
void func_800C2468(void) {
    func_800B5B98(func_800B5BEC(1), D_800E4908);
    D_1F800004->pc += 3;
}

/* Command 49: variable = angle of the object */
void func_800C24B4(void) {
    u16 v = func_800B5BEC(1);

    func_800B5B98(v, D_1F800004->angle & 0xFFF);
    D_1F800004->pc += 3;
}

/* Command 4A: variable = angle of another object */
void func_800C250C(void) {
    s32 v = func_800C6BA4(1);

    if (v != 0xFF) {
        func_800B5B98(func_800B5BEC(2), D_800E257C[v].angle & 0xFFF);
    } else {
        func_800B5B98(func_800B5BEC(2), 0);
    }
    D_1F800004->pc += 4;
}

/* Command 48: variables = place of an object: x, z, y */
void func_800C25AC(void) {
    s32 i = func_800C6BA4(1);

    if (i != 0xFF) {
        func_800B5B98(func_800B5BEC(2), D_800E2508.objects[i].x.h.hi);
        func_800B5B98(func_800B5BEC(4), D_800E2508.objects[i].z.h.hi);
        func_800B5B98(func_800B5BEC(6), D_800E2508.objects[i].y.h.hi);
    } else {
        func_800B5B98(func_800B5BEC(2), 0);
        func_800B5B98(func_800B5BEC(4), 0);
        func_800B5B98(func_800B5BEC(6), 0);
    }
    D_1F800004->pc += 8;
}

/* Command 5C: Jump to x, z on a floor. Kind 0: in so many frames, 1: this fast, 2: this high; 3: under way. */
void func_800C26C4(void) {
    s32 n, x, y, z, g;

    switch (D_800E14B8[D_1F800004->pc + 1] & 3) {
    case 0:
        n = func_800B5C54(6, D_800E14B8[D_1F800004->pc + 8], 0x20);
    common:
        if (n == 0) {
            n = 1;
        }
        x = func_800B5C54(2, D_800E14B8[D_1F800004->pc + 8], 0x80);
        z = func_800B5C54(4, D_800E14B8[D_1F800004->pc + 8], 0x40);
        y = func_800B054C(x, z, func_800B5C1C(9));
        y = ((y << 16) - D_1F800004->y.w) / n;
        D_1F800004->fall = -(n << 16);
        D_1F800004->jumpFrames = n;
        D_1F800004->jumpFrame = 0;
        D_1F800004->fall += y;
        D_1F800004->jumpX = ((x << 16) - D_1F800004->x.w) / (n + 1);
        D_1F800004->jumpZ = ((z << 16) - D_1F800004->z.w) / (n + 1);
        if (D_1F800004->scripts[D_1F800004->slot].keepAngle == 0 && D_1F800004->turnSpeed != 0) {
            D_1F800004->angle = (-func_80027684(((z << 16) - D_1F800004->z.w) >> 16, ((x << 16) - D_1F800004->x.w) >> 16) & 0xFFF) | 0x8000;
        }
        D_1F800004->pc += 0xB;
        break;
    case 1:
        x = (func_800B5C54(2, D_800E14B8[D_1F800004->pc + 8], 0x80) << 16) - D_1F800004->x.w;
        z = (func_800B5C54(4, D_800E14B8[D_1F800004->pc + 8], 0x40) << 16) - D_1F800004->z.w;
        n = func_800AF4B4(x >> 16, z >> 16) / func_800B5C54(6, D_800E14B8[D_1F800004->pc + 8], 0x20);
        goto common;
    case 2:
        x = func_800B5C54(2, D_800E14B8[D_1F800004->pc + 8], 0x80);
        z = func_800B5C54(4, D_800E14B8[D_1F800004->pc + 8], 0x40);
        n = func_800B054C(x, z, func_800B5C1C(9)) - ((s16 *)&D_1F800004->y.w)[1];
        z = -func_800B5C54(6, D_800E14B8[D_1F800004->pc + 8], 0x20);
        x = SquareRoot0(z);
        g = z - n;
        if (g < 0) {
            n = x - SquareRoot0(-g);
        } else {
            n = x + SquareRoot0(g);
        }
        if (n < 0) {
            n = -n;
        }
        goto common;
    case 3:
        if (D_1F800004->jumpFrame < D_1F800004->jumpFrames) {
            D_1F800004->x.w += D_1F800004->jumpX;
            D_1F800004->z.w += D_1F800004->jumpZ;
            D_1F800004->y.w += D_1F800004->fall;
            D_1F800004->fall += 0x20000;
            D_1F800004->shadowY = func_800B051C(((s16 *)&D_1F800004->x.w)[1], ((s16 *)&D_1F800004->z.w)[1], ((s16 *)&D_1F800004->y.w)[1], &D_1F800004->normal);
            if (D_1F800004->fall > 0 && D_1F800004->motion != D_1F800004->fallMotion) {
                D_1F800004->motion = D_1F800004->fallMotion;
                D_1F800004->w274.w |= 0x100;
            }
        } else {
            D_1F800004->x.w = func_800B5C54(-9, D_800E14B8[D_1F800004->pc - 3], 0x80) << 16;
            D_1F800004->z.w = func_800B5C54(-7, D_800E14B8[D_1F800004->pc - 3], 0x40) << 16;
            D_1F800004->y.w = func_800B054C(((s16 *)&D_1F800004->x.w)[1], ((s16 *)&D_1F800004->z.w)[1], func_800B5C1C(-2)) << 16;
            D_1F800004->pc += 2;
        }
        D_1F800004->jumpFrame++;
        break;
    }
    D_800E6480 = 1;
}

/* Command 5B: Jump to x, z, y; the same kinds. */
void func_800C2B6C(void) {
    s32 n, x, y, z, k, g;

    D_1F800004->w38 |= 0x40;
    switch (D_800E14B8[D_1F800004->pc + 1] & 3) {
    case 0:
        n = func_800B5C54(8, D_800E14B8[D_1F800004->pc + 10], 0x10);
    common:
        if (n == 0) {
            n = 1;
        }
        x = func_800B5C54(2, D_800E14B8[D_1F800004->pc + 10], 0x80);
        z = func_800B5C54(4, D_800E14B8[D_1F800004->pc + 10], 0x40);
        y = func_800B5C54(6, D_800E14B8[D_1F800004->pc + 10], 0x20);
        y = ((y << 16) - D_1F800004->y.w) / n;
        D_1F800004->fall = -(n << 16);
        D_1F800004->jumpFrames = n;
        D_1F800004->jumpFrame = 0;
        D_1F800004->fall += y;
        D_1F800004->jumpX = ((x << 16) - D_1F800004->x.w) / (n + 1);
        D_1F800004->jumpZ = ((z << 16) - D_1F800004->z.w) / (n + 1);
        if (D_1F800004->scripts[D_1F800004->slot].keepAngle == 0 && D_1F800004->turnSpeed != 0) {
            D_1F800004->angle = (-func_80027684(z - ((s16 *)&D_1F800004->z.w)[1], x - ((s16 *)&D_1F800004->x.w)[1]) & 0xFFF) | 0x8000;
        }
        D_1F800004->pc += 0xB;
        break;
    case 1:
        x = (func_800B5C54(2, D_800E14B8[D_1F800004->pc + 10], 0x80) << 16) - D_1F800004->x.w;
        z = (func_800B5C54(4, D_800E14B8[D_1F800004->pc + 10], 0x40) << 16) - D_1F800004->z.w;
        n = func_800AF4B4(x >> 16, z >> 16) / func_800B5C54(8, D_800E14B8[D_1F800004->pc + 10], 0x10);
        goto common;
    case 2:
        n = ((func_800B5C54(6, D_800E14B8[D_1F800004->pc + 10], 0x20) << 16) - D_1F800004->y.w) >> 16;
        k = -func_800B5C54(8, D_800E14B8[D_1F800004->pc + 10], 0x10);
        z = SquareRoot0(k);
        g = k - n;
        if (g < 0) {
            n = z - SquareRoot0(-g);
        } else {
            n = z + SquareRoot0(g);
        }
        if (n < 0) {
            n = -n;
        }
        goto common;
    case 3:
        if (D_1F800004->jumpFrame < D_1F800004->jumpFrames) {
            D_1F800004->x.w += D_1F800004->jumpX;
            D_1F800004->z.w += D_1F800004->jumpZ;
            D_1F800004->y.w += D_1F800004->fall;
            D_1F800004->fall += 0x20000;
            if (D_1F800004->fall > 0 && D_1F800004->motion != D_1F800004->fallMotion) {
                D_1F800004->motion = D_1F800004->fallMotion;
                D_1F800004->w274.w |= 0x100;
            }
        } else {
            D_1F800004->x.w = func_800B5C54(-9, D_800E14B8[D_1F800004->pc - 1], 0x80) << 16;
            D_1F800004->z.w = func_800B5C54(-7, D_800E14B8[D_1F800004->pc - 1], 0x40) << 16;
            D_1F800004->y.w = func_800B5C54(-5, D_800E14B8[D_1F800004->pc - 1], 0x20) << 16;
            D_1F800004->pc += 2;
        }
        if (D_1F800004->w270.bit.b19) {
            func_800B057C(D_800E6474, 0);
        }
        D_1F800004->jumpFrame++;
        break;
    }
    D_800E6480 = 1;
}

/* Command 47: Do not turn while walking. */
void func_800C2FE8(void) {
    D_1F800004->scripts[D_1F800004->slot].keepAngle = D_800E14B8[D_1F800004->pc + 1];
    D_1F800004->pc += 2;
}

/* Command 46: Walk in a direction for some frames. */
void func_800C3030(void) {
    VECTOR v, o;
    s32 speed, x, z, d, k, angle, r;

    if (D_800E14B8[D_1F800004->pc + 1] != 1) {
        D_1F800004->scripts[D_1F800004->slot].left = func_800B5C1C(4);
    }
    speed = func_800B65BC(D_1F800004);
    if (D_800E14B8[D_1F800004->pc + 1] != 1) {
        angle = func_800B5C1C(2);
        x = (((func_80025114(angle) * speed) / 16) * D_1F800004->scripts[D_1F800004->slot].left * 2) / 0x1000 + ((s16 *)&D_1F800004->x.w)[1];
        z = -(((func_80025044(angle) * speed) / 16) * D_1F800004->scripts[D_1F800004->slot].left * 2) / 0x1000 + ((s16 *)&D_1F800004->z.w)[1];
        (D_1F800004->goals + D_1F800004->slot)->vx = x;
        (D_1F800004->goals + D_1F800004->slot)->vy = 0;
        (D_1F800004->goals + D_1F800004->slot)->vz = z;
        D_1F800004->pc += 6;
        if (D_1F800004->scripts[D_1F800004->slot].keepAngle == 0 && D_1F800004->turnSpeed != 0) {
            D_1F800004->angle = (-func_80027684(z - ((s16 *)&D_1F800004->z.w)[1], x - ((s16 *)&D_1F800004->x.w)[1]) & 0xFFF) | 0x8000;
        }
        D_1F800004->goalAngles[D_1F800004->slot] = D_1F800004->angle;
        return;
    }
    D_1F800004->angle = D_1F800004->goalAngles[D_1F800004->slot];
    D_1F800004->motion = D_1F800004->walkMotion;
    D_1F800004->w274.w |= 0x100;
    d = func_800AF4B4(D_1F800004->goals[D_1F800004->slot].vx - ((s16 *)&D_1F800004->x.w)[1], D_1F800004->goals[D_1F800004->slot].vz - ((s16 *)&D_1F800004->z.w)[1]) << 4;
    if (!(speed * 2 < d)) {
        D_1F800004->motion = D_1F800004->standMotion;
        D_1F800004->w274.w |= 0x100;
        D_1F800004->pc += 2;
    } else {
        if (D_1F800004->w270.bit.steers) {
            x = D_1F800004->goals[D_1F800004->slot].vx - ((s16 *)&D_1F800004->x.w)[1];
            z = D_1F800004->goals[D_1F800004->slot].vz - ((s16 *)&D_1F800004->z.w)[1];
            r = func_800B08D0(D_1F800004->ways[D_1F800004->slot], -func_80027684(z, x) & 0xFFF, D_1F800004->steer);
            angle = (s16)r;
            k = angle & 0xFFF;
            D_1F800004->ways[D_1F800004->slot] = r;
            D_1F800004->hFC = angle + 0x400;
            D_1F800004->move.vx += func_80025114(k) * speed;
            D_1F800004->move.vz -= func_80025044(k) * speed;
        } else {
            v.vx = D_1F800004->goals[D_1F800004->slot].vx - ((s16 *)&D_1F800004->x.w)[1];
            v.vy = 0;
            v.vz = D_1F800004->goals[D_1F800004->slot].vz - ((s16 *)&D_1F800004->z.w)[1];
            VectorNormal(&v, &o);
            D_1F800004->move.vx = o.vx * speed;
            D_1F800004->move.vz = o.vz * speed;
        }
        D_800E6480++;
        if (D_1F800004->scripts[D_1F800004->slot].left == 0) {
            D_1F800004->motion = D_1F800004->standMotion;
            D_1F800004->w274.w |= 0x100;
            D_1F800004->pc += 2;
        }
    }
    D_1F800004->scripts[D_1F800004->slot].left--;
}

/* Command BA: Fly in a direction for some frames: angle, angle up. (n << 13 should be n * 2, as for x and z: the goal is 4096 times too high.) */
void func_800C34E0(void) {
    VECTOR v, o;
    s32 m, speed, x, y, z, d, angle, n;

    n = 1;
    if (D_800E14B8[D_1F800004->pc + 1] != 1) {
        n = D_1F800004->scripts[D_1F800004->slot].left = func_800B5C1C(6);
    }
    speed = func_800B65BC(D_1F800004);
    D_1F800004->w38 |= 0x40;
    if (D_800E14B8[D_1F800004->pc + 1] != 1) {
        angle = func_800B5C1C(2);
        x = (((func_80025114(angle) * speed) / 16) * (m = n * 2)) / 0x1000 + ((s16 *)&D_1F800004->x.w)[1];
        z = -(((func_80025044(angle) * speed) / 16) * m) / 0x1000 + ((s16 *)&D_1F800004->z.w)[1];
        y = (((func_80025044(func_800B5C1C(4)) * speed) / 16) * (n << 13)) / 0x1000 + ((s16 *)&D_1F800004->y.w)[1];
        (D_1F800004->goals + D_1F800004->slot)->vx = x;
        (D_1F800004->goals + D_1F800004->slot)->vy = y;
        (D_1F800004->goals + D_1F800004->slot)->vz = z;
        D_1F800004->pc += 8;
        if (D_1F800004->scripts[D_1F800004->slot].keepAngle == 0 && D_1F800004->turnSpeed != 0) {
            do { /* FAKE: only steer register allocation */
                do {
                    D_1F800004->angle = (-func_80027684(z - ((s16 *)&D_1F800004->z.w)[1], x - ((s16 *)&D_1F800004->x.w)[1]) & 0xFFF) | 0x8000;
                } while (0);
            } while (0);
        }
        D_1F800004->goalAngles[D_1F800004->slot] = D_1F800004->angle;
        return;
    }
    D_1F800004->angle = D_1F800004->goalAngles[D_1F800004->slot];
    D_1F800004->motion = D_1F800004->walkMotion;
    D_1F800004->w274.w |= 0x100;
    d = func_800AF46C(D_1F800004->goals[D_1F800004->slot].vx - ((s16 *)&D_1F800004->x.w)[1], D_1F800004->goals[D_1F800004->slot].vy - ((s16 *)&D_1F800004->y.w)[1], D_1F800004->goals[D_1F800004->slot].vz - ((s16 *)&D_1F800004->z.w)[1]) << 4;
    if (!(speed * 2 < d)) {
        D_1F800004->motion = D_1F800004->standMotion;
        D_1F800004->w274.w |= 0x100;
        D_1F800004->pc += 2;
        if (D_1F800004->w270.bit.b19) {
            func_800B057C(D_800E6474, 0);
        }
    } else {
        v.vx = D_1F800004->goals[D_1F800004->slot].vx - ((s16 *)&D_1F800004->x.w)[1];
        v.vy = D_1F800004->goals[D_1F800004->slot].vy - ((s16 *)&D_1F800004->y.w)[1];
        v.vz = D_1F800004->goals[D_1F800004->slot].vz - ((s16 *)&D_1F800004->z.w)[1];
        VectorNormal(&v, &o);
        D_1F800004->x.w += o.vx * speed;
        D_1F800004->y.w += o.vy * speed;
        D_1F800004->z.w += o.vz * speed;
        if (D_1F800004->w270.bit.b19) {
            func_800B057C(D_800E6474, 0);
        }
        D_800E6480++;
        if (D_1F800004->scripts[D_1F800004->slot].left == 0) {
            D_1F800004->motion = D_1F800004->standMotion;
            D_1F800004->w274.w |= 0x100;
            D_1F800004->pc += 2;
        }
    }
    D_1F800004->scripts[D_1F800004->slot].left--;
}

/* Walk to x, z (kind 2: that far from here). */
void func_800C3994(s32 length) {
    VECTOR v, o;
    s32 speed, x, z, d, k, angle, r;

    speed = func_800B65BC(D_1F800004);
    D_1F800004->w270.bit.moved = 1;
    if (D_800E14B8[D_1F800004->pc + 1] != 1) {
        x = func_800B5C54(2, D_800E14B8[D_1F800004->pc + 6], 0x80);
        z = func_800B5C54(4, D_800E14B8[D_1F800004->pc + 6], 0x40);
        if (D_800E14B8[D_1F800004->pc + 1] == 2) {
            x += ((s16 *)&D_1F800004->x.w)[1];
            z += ((s16 *)&D_1F800004->z.w)[1];
        }
        (D_1F800004->goals + D_1F800004->slot)->vx = x;
        (D_1F800004->goals + D_1F800004->slot)->vy = 0;
        (D_1F800004->goals + D_1F800004->slot)->vz = z;
        D_1F800004->pc += length;
        if (D_1F800004->scripts[D_1F800004->slot].keepAngle == 0 && D_1F800004->turnSpeed != 0) {
            D_1F800004->angle = (-func_80027684(z - ((s16 *)&D_1F800004->z.w)[1], x - ((s16 *)&D_1F800004->x.w)[1]) & 0xFFF) | 0x8000;
        }
        D_1F800004->goalAngles[D_1F800004->slot] = D_1F800004->angle;
        D_1F800004->ways[D_1F800004->slot] = D_1F800004->hFC + 0x400;
        return;
    }
    D_1F800004->angle = D_1F800004->goalAngles[D_1F800004->slot];
    D_1F800004->motion = D_1F800004->walkMotion;
    D_1F800004->w274.w |= 0x100;
    d = func_800AF4B4(D_1F800004->goals[D_1F800004->slot].vx - ((s16 *)&D_1F800004->x.w)[1], D_1F800004->goals[D_1F800004->slot].vz - ((s16 *)&D_1F800004->z.w)[1]) << 4;
    if (!(speed * 2 < d)) {
        D_1F800004->x.w = D_1F800004->goals[D_1F800004->slot].vx << 16;
        D_1F800004->z.w = D_1F800004->goals[D_1F800004->slot].vz << 16;
        func_800B0FE4(&D_1F800004->move);
        D_1F800004->motion = D_1F800004->standMotion;
        D_1F800004->w274.w |= 0x100;
        D_1F800004->pc += 2;
    } else {
        if (D_1F800004->w270.bit.steers) {
            x = D_1F800004->goals[D_1F800004->slot].vx - ((s16 *)&D_1F800004->x.w)[1];
            z = D_1F800004->goals[D_1F800004->slot].vz - ((s16 *)&D_1F800004->z.w)[1];
            r = func_800B08D0(D_1F800004->ways[D_1F800004->slot], -func_80027684(z, x) & 0xFFF, D_1F800004->steer);
            angle = (s16)r;
            k = angle & 0xFFF;
            D_1F800004->ways[D_1F800004->slot] = r;
            D_1F800004->hFC = angle - 0x400;
            D_1F800004->move.vx += func_80025114(k) * speed;
            D_1F800004->move.vz -= func_80025044(k) * speed;
        } else {
            v.vx = D_1F800004->goals[D_1F800004->slot].vx - ((s16 *)&D_1F800004->x.w)[1];
            v.vy = 0;
            v.vz = D_1F800004->goals[D_1F800004->slot].vz - ((s16 *)&D_1F800004->z.w)[1];
            VectorNormal(&v, &o);
            D_1F800004->move.vx = o.vx * speed;
            D_1F800004->move.vz = o.vz * speed;
        }
        D_800E6480++;
        if (D_1F800004->scripts[D_1F800004->slot].left == 0) {
            D_1F800004->motion = D_1F800004->standMotion;
            D_1F800004->w274.w |= 0x100;
            D_1F800004->pc += 2;
        }
    }
    D_1F800004->scripts[D_1F800004->slot].left--;
}

/* Walk to an object, until the two circles touch. */
void func_800C3E08(s32 length) {
    VECTOR v, o;
    s32 speed, n, d, dx, dz, angle, t;

    speed = func_800B65BC(D_1F800004);
    n = func_800C6BA4(2);
    if (n != 0xFF) {
        if (D_800E14B8[D_1F800004->pc + 1] != 1) {
            D_1F800004->pc += length;
            return;
        }
        D_1F800004->motion = D_1F800004->walkMotion;
        D_1F800004->w274.w |= 0x100;
        dx = D_800E257C[n].x.h.hi;
        dz = D_800E257C[n].z.h.hi;
        (D_1F800004->goals + D_1F800004->slot)->vx = dx;
        (D_1F800004->goals + D_1F800004->slot)->vy = 0;
        (D_1F800004->goals + D_1F800004->slot)->vz = dz;
        dx -= ((s16 *)&D_1F800004->x.w)[1];
        dz -= ((s16 *)&D_1F800004->z.w)[1];
        if (D_1F800004->scripts[D_1F800004->slot].keepAngle == 0 && D_1F800004->turnSpeed != 0) {
            D_1F800004->angle = (-func_80027684(dz, dx) & 0xFFF) | 0x8000;
        }
        d = func_800AF4B4(D_1F800004->goals[D_1F800004->slot].vx - ((s16 *)&D_1F800004->x.w)[1], D_1F800004->goals[D_1F800004->slot].vz - ((s16 *)&D_1F800004->z.w)[1]) << 4;
        if (!(speed * 2 + (D_800E257C[n].radius + D_1F800004->radius * 16) < d)) {
            D_1F800004->motion = D_1F800004->standMotion;
            D_1F800004->w274.w |= 0x100;
            D_1F800004->pc += 3;
        } else {
            if (D_1F800004->w270.bit.steers) {
                dx = D_1F800004->goals[D_1F800004->slot].vx - ((s16 *)&D_1F800004->x.w)[1];
                t = D_1F800004->goals[D_1F800004->slot].vz - ((s16 *)&D_1F800004->z.w)[1];
                dz = t;
                t = D_1F800004->ways[D_1F800004->slot] = func_800B08D0(D_1F800004->ways[D_1F800004->slot], -func_80027684(dz, dx) & 0xFFF, D_1F800004->steer);
                D_1F800004->hFC = t;
                angle = t & 0xFFF;
                D_1F800004->move.vx += func_80025114(angle) * speed;
                D_1F800004->move.vz -= func_80025044(angle) * speed;
            } else {
                v.vx = D_1F800004->goals[D_1F800004->slot].vx - ((s16 *)&D_1F800004->x.w)[1];
                v.vy = 0;
                v.vz = D_1F800004->goals[D_1F800004->slot].vz - ((s16 *)&D_1F800004->z.w)[1];
                VectorNormal(&v, &o);
                D_1F800004->move.vx = o.vx * speed;
                D_1F800004->move.vz = o.vz * speed;
            }
            D_800E6480++;
            if (D_1F800004->scripts[D_1F800004->slot].left == 0) {
                D_1F800004->motion = D_1F800004->standMotion;
                D_1F800004->w274.w |= 0x100;
                D_1F800004->pc += 3;
            }
        }
        D_1F800004->scripts[D_1F800004->slot].left--;
    } else {
        if (D_800E14B8[D_1F800004->pc + 1] != 1) {
            s32 k = D_1F800004->pc + 3;

            D_1F800004->pc = k + length;
        } else {
            D_1F800004->pc += 3;
        }
        D_1F800004->motion = D_1F800004->standMotion;
        D_1F800004->w274.w |= 0x100;
    }
}

/* Command 3E: Go on n commands of three bytes (01 address) further: a table of places to jump to. */
void func_800C4224(void) {
    s32 n = func_800B5C1C(1);

    D_1F800004->pc += 3;
    D_1F800004->pc += n * 3;
}

/* Command 3D: Which motion the object shows when it: 0 stands, 1 walks, 2 runs, 3 falls, 4, 6 climbs, 5 waits for long, 7, 8 turns. */
void func_800C4264(void) {
    switch (D_800E14B8[D_1F800004->pc + 1]) {
    case 0:
        D_1F800004->standMotion = func_800B5C1C(2);
        break;
    case 1:
        D_1F800004->walkMotion = func_800B5C1C(2);
        break;
    case 2:
        D_1F800004->runMotion = func_800B5C1C(2);
        break;
    case 3:
        D_1F800004->fallMotion = func_800B5C1C(2);
        break;
    case 4:
        D_1F800004->climbMotionA = func_800B5C1C(2);
        break;
    case 5:
        D_1F800004->idleMotion = func_800B5C1C(2);
        break;
    case 6:
        D_1F800004->climbMotionB = func_800B5C1C(2);
        break;
    case 7:
        D_1F800004->turnMotionA = func_800B5C1C(2);
        break;
    case 8:
        D_1F800004->turnMotionB = func_800B5C1C(2);
        break;
    }
    D_1F800004->pc += 4;
}

/* Command 3B: Stand still from now on (for ever). */
void func_800C43BC(void) {
    D_1F800004->hF8 |= 0x8000;
    func_800B0FE4(&D_1F800004->move);
    D_800E6480 = 1;
}

/* Command 3A: Stand still. */
void func_800C43FC(void) {
    func_800C43BC();
    D_1F800004->pc++;
}

/* Command 35: 0: show an object, 1: do not draw it. */
void func_800C4438(void) {
    s32 object = func_800C6BA4(2);

    if (object != 0xFF) {
        if (D_800E14B8[D_1F800004->pc + 1] == 0) {
            D_800E2508.objects[object].w38 &= ~0x20;
            D_800E2508.objects[object].w270.w |= 0x20000000;
        } else {
            D_800E257C[object].w38 |= 0x20;
        }
    }
    D_1F800004->pc += 3;
}

/* Command D6: The object that runs this is carried by another one (at this bone). 0: not any more. */
void func_800C452C(void) {
    s32 object;

    if (D_800E14B8[D_1F800004->pc + 1] == 0) {
        D_1F800004->holder = 0;
        D_1F800004->w38 &= ~0x800000;
    } else {
        object = func_800C6BA4(1);
        if (object != 0xFF) {
            D_800E257C[object].w270.w |= 0x200;
            D_1F800004->holder = object;
            D_1F800004->w270.w |= 0x200;
            D_1F800004->bone = func_800B5C1C(2);
            D_1F800004->w38 |= 0x800000;
        }
    }
    D_1F800004->pc += 4;
}

/* Command 33: Turn an object towards another one. */
void func_800C461C(void) {
    s32 object = func_800C6BA4(1);
    s32 other = func_800C6BA4(2);

    if (object != 0xFF) {
        D_800E2508.objects[object].angle = (-func_80027684((D_800E2508.objects[other].z.w - D_800E2508.objects[object].z.w) >> 16, (D_800E2508.objects[other].x.w - D_800E2508.objects[object].x.w) >> 16) & 0xFFF) | 0x8000;
        if (D_800E546C == 0) {
            D_800E2508.objects[object].w270.w |= 0x4000;
        }
    }
    D_1F800004->pc += 3;
}

/* Command 31: Turn an object to an angle. */
void func_800C471C(void) {
    s32 object = func_800C6BA4(1);

    if (object != 0xFF) {
        D_800E2508.objects[object].angle = (func_800B5C1C(2) & 0xFFF) | 0x8000;
        if (D_800E546C == 0) {
            D_800E2508.objects[object].w270.w |= 0x4000;
        }
    }
    D_1F800004->pc += 4;
}

/* Command A0: Stroll about. 1: does not stand still in between. */
void func_800C47CC(void) {
    s32 step;

    if (--D_1F800004->strollTime < 0) {
        D_1F800004->w270.w = (D_1F800004->w270.w & ~4) | ((rand() & 1) << 2);
        D_1F800004->strollTime = (rand() & 0x1F) + 0x20;
    }
    if (!(D_1F800004->w270.bit.strolls)) {
        D_1F800004->hF8 = D_1F800004->angle | 0x8000;
        D_1F800004->motion = D_1F800004->standMotion;
        D_1F800004->w274.w |= 0x100;
        if (D_800E14B8[D_1F800004->pc + 1] != 1) {
            goto end;
        }
    }
    D_1F800004->motion = D_1F800004->walkMotion;
    D_1F800004->w274.w |= 0x100;
    if (!(rand() & 0xFF)) {
        D_1F800004->w270.w = (D_1F800004->w270.w & ~8) | ((rand() & 1) << 3);
    }
    if (D_1F800004->w270.bit.strollSide) {
        step = 0x80;
    } else {
        step = -0x80;
    }
    if (!(rand() & 0xF)) {
        if (rand() & 7) {
            D_1F800004->hF8 = (D_1F800004->angle + step) & 0xFFF;
        } else {
            D_1F800004->hF8 = (D_1F800004->angle - step) & 0xFFF;
        }
        D_1F800004->motion = D_1F800004->walkMotion;
        D_1F800004->w274.w |= 0x100;
    } else {
        D_1F800004->hF8 = D_1F800004->angle & 0xFFF;
        D_1F800004->motion = D_1F800004->walkMotion;
        D_1F800004->w274.w |= 0x100;
    }
end:
    D_1F800004->pc += 2;
}

/* Command 9F: The object has no face and no name. */
void func_800C49E4(void) {
    D_1F800004->speaker = -1;
    D_1F800004->pc++;
}

/* Command 9E: Whose face and name are shown when the object says something. */
void func_800C4A08(void) {
    s16 speaker = func_800B5C1C(1);

    D_1F800004->speaker = speaker;
    D_1F800004->pc += 3;
}

/* Command 9D: Close the window of an object. */
void func_800C4A44(void) {
    s32 object = func_800C6BA4(1);

    if (object != 0xFF) {
        s32 window = func_800CF4DC(object);

        if (window != -1) {
            DrawSync(0);
            func_800CF390(window);
        }
    }
    D_1F800004->pc += 2;
}

/* Command 2E: Turn towards an object. */
void func_800C4ABC(void) {
    s32 object = func_800C6BA4(1);

    if (object != 0xFF) {
        D_1F800004->angle = (-func_80027684((D_800E257C[object].z.w - D_1F800004->z.w) >> 16, (D_800E257C[object].x.w - D_1F800004->x.w) >> 16) & 0xFFF) | 0x8000;
        if (D_800E546C == 0) {
            D_1F800004->w270.w |= 0x4000;
        }
    }
    D_1F800004->pc += 2;
}

/* Command 2D: Wait some frames. */
void func_800C4B84(void) {
    if (D_1F800004->scripts[D_1F800004->slot].wait == 0) {
        D_1F800004->scripts[D_1F800004->slot].wait = func_800B5C1C(1);
    } else {
        D_1F800004->scripts[D_1F800004->slot].wait--;
    }
    if (D_1F800004->scripts[D_1F800004->slot].wait == 0) {
        D_1F800004->pc += 3;
    }
    D_800E6480 = 1;
}

/* Command 2B: The player can move the leader again, as far as this object is concerned. 1: no object holds it any more. */
void func_800C4C50(void) {
    FieldObject *c = D_1F800004;
    s32 i;

    if (D_800E14B8[c->pc + 1] == 0) {
        c->w270.w &= ~1;
    } else {
        for (i = 0; i < D_800E2508.nobjects; i++) {
            D_800E2508.objects[i].w270.w &= ~1;
        }
    }
    D_1F800004->pc += 2;
}

/* Command 2C: The player cannot move the leader until 2B. */
void func_800C4D00(void) {
    FieldObject *p = D_1F800004;

    p->w270.w |= 1;
    D_800E3A50.bits.w |= 2;
    D_800E6470 += 0x40;
    p->pc++;
}

/* Command 0F: The object gets a model of the area. */
void func_800C4D48(void) {
    s32 n;
    Actor *actor;

    n = func_800B5C1C(1);
    actor = actorCreate(D_800E5050[n].model, 0);
    D_1F800004->actor = actor;
    actorClearFlags(actor, ACTOR_SHADOW);
    actorSetTexture(D_1F800004->actor, 1, 0, D_800E5050[n].x, D_800E5050[n].y);
    actorSetClut(D_1F800004->actor, D_800E5050[n].clutX, D_800E5050[n].clutY);
    if (!D_800E39C0[n]) {
        actorMoveUvDown(D_1F800004->actor);
        D_800E39C0[n] = 1;
    }
    if (D_1F800004->actor->scripts == 0) {
        D_1F800004->standMotion = 0;
        D_1F800004->motion = 0;
        D_1F800004->w274.w |= 0x100;
    } else {
        D_1F800004->w274.w |= 0x800;
    }
    actorSetMotionSpeed(D_1F800004->actor, 0x80);
    actorStartMotion(D_1F800004->actor, func_800B74B0(D_1F800004, D_1F800004->standMotion), 0);
    actorUpdateMotion(D_1F800004->actor);
    actorBoneMatrices(D_1F800004->actor);
    D_800A1258 = (MATRIX *)D_1F800004;
    actorWorldMatrices(D_1F800004->actor);
    func_800BFBC4(D_1F800004->actor, D_1F800004);
    func_800B06E0(D_800E6474, 0);
    D_1F800004->b26D = 0;
    D_1F800004->model = n;
    D_1F800004->w38 = (D_1F800004->w38 & ~0x4000) | 0x200100;
    D_1F800004->pc += 3;
}

/* Command D1: The same for a monster: it is there only until it has been beaten. */
void func_800C4F4C(void) {
    s32 n;
    Actor *actor;

    n = func_800B5C1C(1);
    actor = actorCreate(D_800E5050[n].model, 0);
    D_1F800004->actor = actor;
    actorClearFlags(actor, ACTOR_SHADOW);
    actorSetTexture(D_1F800004->actor, 1, 0, D_800E5050[n].x, D_800E5050[n].y);
    actorSetClut(D_1F800004->actor, D_800E5050[n].clutX, D_800E5050[n].clutY);
    if (!D_800E39C0[n]) {
        actorMoveUvDown(D_1F800004->actor);
        D_800E39C0[n] = 1;
    }
    if (D_1F800004->actor->scripts == 0) {
        D_1F800004->standMotion = 0;
        D_1F800004->motion = 0;
        D_1F800004->w274.w |= 0x100;
    }
    actorSetMotionSpeed(D_1F800004->actor, 0x80);
    actorStartMotion(D_1F800004->actor, func_800B74B0(D_1F800004, D_1F800004->standMotion), 0);
    actorUpdateMotion(D_1F800004->actor);
    actorBoneMatrices(D_1F800004->actor);
    D_800A1258 = (MATRIX *)D_1F800004;
    actorWorldMatrices(D_1F800004->actor);
    func_800BFBC4(D_1F800004->actor, D_1F800004);
    func_800B06E0(D_800E6474, 0);
    D_1F800004->model = n;
    D_1F800004->w38 = (D_1F800004->w38 & ~0x4000) | 0x200100;
    if (func_800B5A0C(D_800E5610)) {
        D_1F800004->w38 |= 0x200030;
    }
    D_1F800004->beaten = D_800E5610;
    D_1F800004->w274.w |= 0x800;
    D_1F800004->w270.w |= 0x100000;
    D_1F800004->b26D = 0;
    D_800E5610++;
    D_1F800004->pc += 3;
}

/* Command 0E: The object is this character. If it is not in the party, the object goes away. */
void func_800C5198(void) {
    u32 place = func_800BAA38(func_800BAA90(func_800B5C1C(1)));
    s32 i;

    if (place != -1) {
        D_1F800004->b26D = 0;
        if (place == 0) {
            D_800E3A50.leader = D_800E6474;
            D_1F800004->w38 |= 1;
        }
        D_1F800004->character = D_1F800004->speaker = *(u16 *)&D_8007E6C0[place];
        D_800724F0[place] = D_800E6474;
        func_800C008C(D_1F800004, place);
        if (D_800E6484 == 0) {
            func_800B5A34(func_800B5B34(2));
        }
        if (place < 2) {
            for (i = 0; i < 0x80; i++) {
                D_800E25B0[place][i].x = D_1F800004->x.w >> 16;
                D_800E25B0[place][i].y = D_1F800004->y.w >> 16;
                D_800E25B0[place][i].z = D_1F800004->z.w >> 16;
            }
        }
        D_1F800004->w38 |= 0x400000;
    } else {
        D_800E6478 = 1;
        D_800E6480 = 1;
        D_1F800004->w38 |= 0x30;
    }
    D_1F800004->w274.w |= 0x800;
    D_1F800004->pc += 3;
}

/* The object has just moved: some time until it may show idleMotion. */
void func_800C533C(void) {
    D_1F800004->idleWait = (rand() & 0x3FF) + 0x200;
}

/* Command D0: If the stick is not moved (much). */
void func_800C5370(void) {
    s32 moved = 0;

    if (CONTROLLERS.first.analog == 1) {
        if ((u32)(CONTROLLERS.first.stickY - 0x4C) >= 0x69 || CONTROLLERS.first.stickX < 0x4C || CONTROLLERS.first.stickX >= 0xB5) {
            moved = 1;
        }
    }
    if (moved) {
        D_1F800004->pc += 3;
    } else {
        D_1F800004->pc = func_800B5BEC(1);
    }
}

/* Command 0A: Each frame for the party. The leader goes where the player wants: a sprain (0x10) keeps it from running, the flu (0x20) leads it astray. The others follow on its trail; on ladders exactly. */
void func_800C540C(void) {
    VECTOR a, b;
    s32 i, sprained, flu, trail, point, angle, x, y, z, d, d2, speed, locked, triangle;

    sprained = 0;
    flu = 0;
    for (i = 0; i < 3; i++) {
        s32 id = D_8007E6C0[i];

        if (id != 0xFF) {
            s32 f = D_8006EBC8.chars[id].wA8 | (s32)D_8006EBC8.chars[id].wB0;

            if (f & 0x10) {
                sprained++;
            }
            if (f & 0x20) {
                flu++;
            }
        }
    }
    locked = D_800E61F2;
    if ((D_1F800004->w38 & 1) && (D_1F800004->ground & 0xC800)) {
        locked = 0;
    }
    if (!(D_800E3A50.bits.bit.b4) && locked == 0) {
        if (D_1F800004->w38 & 1) {
            if (!(D_800E3A50.bits.w & 6)) {
                if ((D_800E417E & 0x40) && sprained == 0) {
                    if (!(D_8007E6AC & 1)) {
                        D_1F800004->motion = D_1F800004->runMotion;
                        D_1F800004->w274.w |= 0x100;
                        D_1F800004->w270.w |= 2;
                    } else {
                        D_1F800004->motion = D_1F800004->walkMotion;
                        D_1F800004->w274.w |= 0x100;
                        D_1F800004->w270.w &= ~2;
                    }
                } else {
                    if ((D_8007E6AC & 1) && sprained == 0) {
                        D_1F800004->motion = D_1F800004->runMotion;
                        D_1F800004->w274.w |= 0x100;
                        D_1F800004->w270.w |= 2;
                    } else {
                        D_1F800004->motion = D_1F800004->walkMotion;
                        D_1F800004->w274.w |= 0x100;
                        D_1F800004->w270.w &= ~2;
                    }
                }
                if (CONTROLLERS.first.analog == 1) {
                    D_800E3A1C = func_800AF4B4(0x7F - CONTROLLERS.first.stickY, CONTROLLERS.first.stickX - 0x7F);
                    D_800E561C = D_800E3A1C;
                    if (CONTROLLERS.first.stickY >= 0x4C && CONTROLLERS.first.stickY <= 0xB4 && CONTROLLERS.first.stickX >= 0x4C && CONTROLLERS.first.stickX <= 0xB4) {
                        D_1F800004->hF8 = D_800E167C[(D_800E417E >> 12) ^ 0xF];
                        D_800E3A1C = 0;
                        D_800E561C = 0;
                    } else {
                        D_1F800004->hF8 = -func_80027684(0x7F - CONTROLLERS.first.stickY, CONTROLLERS.first.stickX - 0x7F) & 0xFFF;
                        if (D_800E3A1C >= 0x7D && (D_8007E6AC & 2)) {
                            if ((D_800E417E & 0x40) && (D_8007E6AC & 1)) {
                            walk:
                                D_1F800004->motion = D_1F800004->walkMotion;
                                D_1F800004->w274.w |= 0x100;
                                D_1F800004->w270.w &= ~2;
                            } else {
                                if (sprained != 0) {
                                    goto walk;
                                }
                                D_1F800004->motion = D_1F800004->runMotion;
                                D_1F800004->w274.w |= 0x100;
                                D_1F800004->w270.w |= 2;
                            }
                        }
                    }
                    if (!(CONTROLLERS.first.rightY >= 0x4C && CONTROLLERS.first.rightY <= 0xB4 && CONTROLLERS.first.rightX >= 0x4C && CONTROLLERS.first.rightX <= 0xB4)) {
                        D_1F800004->angle = (-func_80027684(0x7F - CONTROLLERS.first.rightY, CONTROLLERS.first.rightX - 0x7F) & 0xFFF) | 0x8000;
                    }
                } else {
                    D_1F800004->hF8 = D_800E167C[(D_800E417E >> 12) ^ 0xF];
                }
                if (D_1F800004->ground & 0xC800) {
                    D_1F800004->motion = D_1F800004->walkMotion;
                    D_1F800004->w274.w |= 0x100;
                    D_1F800004->w270.w &= ~2;
                }
                if (D_800E3A50.bits.bit.alwaysRuns) {
                    D_1F800004->motion = D_1F800004->runMotion;
                    D_1F800004->w274.w |= 0x100;
                    D_1F800004->w270.w |= 2;
                }
                if (D_800E39E8 == 1) {
                    D_1F800004->hF8 |= 0x8000;
                }
                if (!(D_1F800004->hF8 & 0x8000) && flu != 0) {
                    D_1F800004->hF8 = (D_1F800004->hF8 + ((func_80025044(D_800E6408) << 9) >> 12)) & 0xFFF;
                }
                if (!(D_1F800004->hF8 & 0x8000) || (D_1F800004->ground & 0x800)) {
                    if (D_1F800004->ground & 0x10000) {
                        if (!(D_1F800004->w270.bit.running)) {
                            D_8007E6CC += 2;
                        } else {
                            D_8007E6CC += 5;
                        }
                    } else {
                        D_8007E6CC = 0;
                    }
                    func_800C533C();
                    if (!(D_1F800004->hF8 & 0x8000)) {
                        D_1F800004->hF8 = (D_1F800004->hF8 + D_800E3A50.padAngle) & 0xFFF;
                    } else {
                        D_1F800004->motion = D_1F800004->standMotion;
                        D_1F800004->w274.w |= 0x100;
                    }
                    func_800B569C(D_800E6474, 0);
                }
            } else {
                D_1F800004->hF8 = D_1F800004->hFC | 0x8000;
                D_1F800004->motion = D_1F800004->standMotion;
                D_1F800004->w274.w |= 0x100;
            }
        } else {
            D_1F800004->w38 |= 0xC0;
            x = D_1F800004->x.w >> 16;
            z = D_1F800004->z.w >> 16;
            y = D_1F800004->y.w >> 16;
            d = func_800AF46C(x - (D_800E2508.objects[D_800E3A50.leader].x.w >> 16), y - (D_800E2508.objects[D_800E3A50.leader].y.w >> 16), z - (D_800E2508.objects[D_800E3A50.leader].z.w >> 16));
            if (D_800724F4 == D_800E6474) {
                d2 = d;
                trail = 0;
            } else {
                trail = 1;
                d2 = func_800AF46C(x - (D_800E2508.objects[D_800724F4].x.w >> 16), y - (D_800E2508.objects[D_800724F4].y.w >> 16), z - (D_800E2508.objects[D_800724F4].z.w >> 16));
            }
            if (D_1F800004->w270.bit.toTrail == 1) {
                point = D_1F800004->trailPoint;
                goto found;
            } else if (D_1F800004->w270.bit.onTrail == 1) {
                point = D_1F800004->trailPoint;
                D_1F800004->x.w = D_800E25B0[trail][point].x << 16;
                D_1F800004->y.w = D_800E25B0[trail][point].y << 16;
                D_1F800004->z.w = D_800E25B0[trail][point].z << 16;
                D_1F800004->angle = D_1F800004->hF8 = D_800E25B0[trail][point].angle;
                D_1F800004->motion = D_800E25B0[trail][point].motion;
                D_1F800004->w274.w |= 0x100;
                if (!(D_800E2508.grounds[D_800E2508.triangles[D_800E25B0[trail][point].triangle].ground] & 0x800) || point == ((D_800E3A50.trailEnd[trail] - 1) & 0x7F)) {
                    D_1F800004->w270.w &= ~0x20000;
                } else {
                    D_1F800004->trailPoint = (D_1F800004->trailPoint + 1) & 0x7F;
                }
                goto done;
            } else if (d < 0x50 && D_800E5630 == 0) {
                speed = D_1F800004->speed;
                x = D_800E2508.objects[D_800E3A50.leader].x.w;
                z = D_800E2508.objects[D_800E3A50.leader].z.w;
                x = (x >> 16) - (D_1F800004->x.w >> 16);
                z = (z >> 16) - (D_1F800004->z.w >> 16);
                angle = func_80027684(z, x) & 0xFFF;
                if ((((D_800E2508.objects[D_800E3A50.leader].angle & 0xFFF) + angle) & 0xFFF) > trail + 0x7FF) {
                    angle += 0x80;
                } else {
                    angle -= 0x80;
                }
                x = -func_80025114(angle) << 11;
                z = func_80025044(angle) << 11;
                x += D_800E2508.objects[D_800E3A50.leader].x.w;
                y = D_800E2508.objects[D_800E3A50.leader].y.w;
                z = D_800E2508.objects[D_800E3A50.leader].z.w - z;
                a.vx = (x >> 16) - (D_1F800004->x.w >> 16);
                a.vy = (y >> 16) - (D_1F800004->y.w >> 16);
                a.vz = (z >> 16) - (D_1F800004->z.w >> 16);
                VectorNormal(&a, &b);
                D_1F800004->x.w += b.vx * speed;
                D_1F800004->y.w += b.vy * speed;
                D_1F800004->z.w += b.vz * speed;
                D_1F800004->angle = D_1F800004->hF8 = -func_80027684(z, x) & 0xFFF;
                D_1F800004->angle = D_1F800004->hF8 = -angle & 0xFFF;
                D_1F800004->w270.w |= 0x400;
                D_1F800004->motion = D_1F800004->walkMotion;
                D_1F800004->w274.w |= 0x100;
                func_800C533C();
                if (trail == 0) {
                    func_800B569C(D_800E6474, 1);
                }
            } else if (d2 > 0xC8) {
                point = (D_800E3A50.trailEnd[trail] - 1) & 0x7F;
                angle = 0x64;
                if (!(D_800E2508.grounds[D_800E2508.triangles[D_800E25B0[trail][point].triangle].ground] & 0xC800) && !(D_1F800004->ground & 0xC800)) {
                    angle = 0x32;
                }
                for (i = 0; i < 0x80; i++) {
                    a.vx = x - D_800E25B0[trail][point].x;
                    a.vy = y - D_800E25B0[trail][point].y;
                    a.vz = z - D_800E25B0[trail][point].z;
                    gte_ldlvl(&a);
                    gte_sqr0();
                    gte_stlvnl(&b);
                    if (SquareRoot0(b.vx + b.vy + b.vz) < angle) {
                        break;
                    }
                    point = (point - 1) & 0x7F;
                }
            found:
                D_800E3A50.trailPoint[trail] = point;
                speed = D_1F800004->speed - ((trail + 1) << 4);
                if (d2 > 0xE6) {
                    speed += D_1F800004->speed >> 1;
                    speed += 0x20;
                    D_1F800004->motion = D_1F800004->runMotion;
                    D_1F800004->w274.w |= 0x100;
                }
                if (d2 > 0x15E) {
                    speed = D_1F800004->speed * 3;
                    D_1F800004->motion = D_1F800004->runMotion;
                    D_1F800004->w274.w |= 0x100;
                } else if (d2 < 0xFA) {
                    D_1F800004->motion = D_1F800004->walkMotion;
                    D_1F800004->w274.w |= 0x100;
                }
                if (!(D_1F800004->w270.bit.toTrail)) {
                    if (D_800E2508.grounds[D_800E2508.triangles[D_800E25B0[trail][point].triangle].ground] & 0x800) {
                        D_1F800004->trailPoint = point;
                        D_1F800004->w270.w |= 0x20000;
                        D_1F800004->w270.w |= 0x40000;
                    }
                } else {
                    d2 = func_800AF46C(D_800E25B0[trail][point].x - (D_1F800004->x.w >> 16), D_800E25B0[trail][point].y - (D_1F800004->y.w >> 16), D_800E25B0[trail][point].z - (D_1F800004->z.w >> 16));
                    if ((d2 << 4) <= speed * 2) {
                        D_1F800004->w270.w &= ~0x40000;
                    }
                }
                a.vx = D_800E25B0[trail][point].x - (D_1F800004->x.w >> 16);
                a.vy = D_800E25B0[trail][point].y - (D_1F800004->y.w >> 16);
                a.vz = D_800E25B0[trail][point].z - (D_1F800004->z.w >> 16);
                VectorNormal(&a, &b);
                D_1F800004->x.w += b.vx * speed;
                D_1F800004->y.w += b.vy * speed;
                D_1F800004->z.w += b.vz * speed;
                D_1F800004->angle = D_1F800004->hF8 = -func_80027684(D_800E25B0[trail][point].z - (D_1F800004->z.w >> 16), D_800E25B0[trail][point].x - (D_1F800004->x.w >> 16)) & 0xFFF;
            done:
                D_1F800004->triangle = triangle = D_800E25B0[trail][point].triangle;
                D_1F800004->ground = D_800E2508.grounds[D_800E2508.triangles[triangle].ground];
                D_1F800004->normal.vx = D_800E25B0[trail][point].normalX;
                D_1F800004->normal.vy = D_800E25B0[trail][point].normalY;
                D_1F800004->normal.vz = D_800E25B0[trail][point].normalZ;
                if (trail == 0) {
                    func_800B569C(D_800E6474, 1);
                }
                func_800C533C();
            } else {
                D_1F800004->motion = D_1F800004->standMotion;
                D_1F800004->w274.w |= 0x100;
            }
        }
        if ((D_1F800004->hF8 & 0x8000) && !(D_1F800004->w270.w & 0x60000)) {
            D_1F800004->motion = D_1F800004->standMotion;
            D_1F800004->w274.w |= 0x100;
        }
    } else {
        D_1F800004->hF8 = D_1F800004->hFC | 0x8000;
    }
    if (!(D_800E3A50.bits.w & 6) && !(D_1F800004->w270.w & 0x60000)) {
        if (D_1F800004->idleWait > 0) {
            D_1F800004->idleWait--;
        } else {
            D_1F800004->motion = D_1F800004->waitMotion;
            D_1F800004->w274.w |= 0x100;
            if (D_1F800004->idleLeft > 0) {
                D_1F800004->idleLeft--;
            } else {
                D_1F800004->idleLeft = (rand() & 0x3FF) + 0x100;
                if (rand() & 1) {
                    D_1F800004->waitMotion = D_1F800004->idleMotion;
                } else {
                    D_1F800004->waitMotion = D_1F800004->standMotion;
                }
            }
        }
    }
    D_1F800004->pc++;
}

/* Command 0B: The same, for ever. */
void func_800C6550(void) {
    s32 pc = D_1F800004->pc;

    func_800C540C();
    D_1F800004->pc = pc;
    D_800E6480 = 1;
}

/* Command FF: Does nothing. */
void func_800C659C(void) {
    D_1F800004->pc++;
}

/* Command 00: The end of a script. */
void func_800C65BC(void) {
    FieldObject *c = D_1F800004;

    D_800E6480 = 1;
    c->scripts[c->slot].priority = 0xF;
    D_800E6478 = 1;
    c->scripts[c->slot].entry = 0xFF;
}

/* Command 01: Go on at another place. */
void func_800C6614(void) {
    D_1F800004->pc = func_800B5BEC(1);
}

__asm__(".section .rodata\n.align 3\n.section .text"); /* the next jump table starts at a multiple of 8, and so does the one after it */

#define COMMAND ((u8 *)(D_1F800004->pc + (s32)D_800E14B8)) /* FAKE: D_800E14B8[D_1F800004->pc + n] */

/* Command 02: If: two values (byte 5, upper half: which of them are variables), the comparison (lower half), where to go on if it is not true. */
void func_800C6644(void) {
    s32 b = 0;
    s32 a = b;
    s32 yes;

    switch (COMMAND[5] & 0xF0) {
    case 0:
        a = func_800B5B34(func_800B5BEC(1));
        b = func_800B5B34(func_800B5BEC(3));
        if (func_800B5AF4(func_800B5BEC(1)) != 0) {
            b &= 0xFFFF;
        } else {
            b = (s16)b;
        }
        break;
    case 0x40:
        a = func_800B5B34(func_800B5BEC(1));
        b = func_800B5BB4(3);
        if (func_800B5AF4(func_800B5BEC(1)) != 0) {
            b &= 0xFFFF;
        }
        break;
    case 0x80:
        a = func_800B5BB4(1);
        b = func_800B5B34(func_800B5BEC(3));
        if (func_800B5AF4(func_800B5BEC(3)) != 0) {
            a &= 0xFFFF;
        }
        break;
    case 0xC0:
        a = func_800B5BB4(1);
        b = func_800B5BB4(3);
        break;
    }
    yes = 0;
    switch (COMMAND[5] & 0xF) {
    case 0:
        if (a == b) {
            yes++;
        }
        break;
    case 1:
        if (a != b) {
            yes++;
        }
        break;
    case 2:
        if (a > b) {
            yes++;
        }
        break;
    case 3:
        if (a < b) {
            yes++;
        }
        break;
    case 4:
        if (a >= b) {
            yes++;
        }
        break;
    case 5:
        if (a <= b) {
            yes++;
        }
        break;
    case 6:
        if (a & b) {
            yes++;
        }
        break;
    case 7:
        if (a != b) {
            yes++;
        }
        break;
    case 8:
        if (a | b) {
            yes++;
        }
        break;
    case 9:
        if (a & b) {
            yes++;
        }
        break;
    case 10:
        if (~a & b) {
            yes++;
        }
        break;
    }
    if (yes == 1) {
        D_1F800004->pc += 8;
    } else {
        D_1F800004->pc = func_800B5BEC(6);
    }
}

__asm__(".section .rodata\n.align 3\n.section .text");

/* Command 05: Call a part of the script; up to four calls deep. */
void func_800C68E0(void) {
    FieldObject *c = D_1F800004;

    if (c->ncalls != 4) {
        c->calls[c->ncalls] = c->pc + 3;
        D_1F800004->pc = func_800B5BEC(1);
        D_1F800004->ncalls++;
    } else {
        D_800E6480 = 1;
    }
}

/* Command 0D: Return from it; or the end of the script. */
void func_800C6958(void) {
    FieldObject *c = D_1F800004;
    u8 n = c->ncalls;

    if (n == 0) {
        D_800E6478 = 1;
        c->scripts[c->slot].priority = 0xF;
        D_800E6480 = 1;
        c->scripts[c->slot].entry = 0xFF;
    } else {
        FieldObject *d;

        c->ncalls = n - 1;
        d = D_1F800004;
        d->pc = d->calls[d->ncalls];
    }
}

/* Command 03: The end of the script, and script 1 (what the object always does) starts from the beginning. */
void func_800C69EC(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (D_1F800004->scripts[i].priority == 7) {
            s32 v = func_800B5AD0(D_800E6474, 1);
            FieldObject *c = D_1F800004;

            c->scripts[i].pc = v;
            c->scripts[i].priority = 0xF;
            c->scripts[i].left = -1;
            c->scripts[i].pc = 0xFFFF;
            c->scripts[i].awaited = 0;
            c->scripts[i].callState = 0;
            c->scripts[i].wait = 0;
            c->scripts[i].keepAngle = 0;
            c->scripts[i].entry = 0xFF;
        }
    }
    D_1F800004->scripts[D_1F800004->slot].priority = 0xF;
    D_800E6480 = 1;
    D_1F800004->scripts[D_1F800004->slot].entry = 0xFF;
}

/* Command 04: End all scripts of the object. */
s32 func_800C6AEC(void) {
    s32 i;
    FieldObject *q, *c, **pp;

    for (i = 0; i < 8; i++) {
        D_1F800004->scripts[i].awaited = 0;
        D_1F800004->scripts[i].callState = 0;
        D_1F800004->scripts[i].wait = 0;
        D_1F800004->scripts[i].keepAngle = 0;
        D_1F800004->scripts[i].priority = 0xF;
        D_1F800004->scripts[i].left = -1;
        D_1F800004->scripts[i].pc = 0xFFFF;
        D_1F800004->scripts[i].entry = 0xFF;
        D_1F800004->scripts[i].calledSlot = 0;
    }
    c = D_1F800004;
    pp = &D_800E257C;
    q = (FieldObject *)(i * sizeof(FieldObject) + (s32)*pp); /* one behind the last: i is 8 here; FAKE: written so that the order stays */
    q->ncalls = 0;
    D_800E6480 = 1;
    q->w270.w &= ~0x80;
    c->slot = 0;
    c->pc = 0;
    c->w270.w &= ~1;
}

/* Argument of a script command that means an object. 0xFF, 0xFE, 0xFD: the first, second, third of the party, 0xFB: itself, from 0x80 on: a character. Returns 0xFF if there is none. */
s32 func_800C6BA4(s32 n) {
    s32 v = D_800E14B8[D_1F800004->pc + n];

    if (v == 0xFF) {
        v = D_800724F0[0];
    } else if (v == 0xFE) {
        v = D_800724F4;
    } else if (v == 0xFD) {
        v = D_800724F8;
    } else {
        if (v == 0xFB) {
            v = D_800E6474;
        }
        if (v >= 0x80) {
            v = func_800BAA38(v - 0x80);
            if (v == -1) {
                v = 0xFF;
            } else {
                v = D_800724F0[v];
            }
        }
    }
    return v;
}

/* -1: the object has that script to run already. */
s32 func_800C6C78(FieldObject *object, s32 entry) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (entry == object->scripts[i].entry) {
            return -1;
        }
    }
    return 0;
}

/* Command 07: Another object has to run one of its scripts: object, script (5 bits) and priority. Goes on at once. */
void func_800C6CA8(void) {
    s32 id;
    FieldObject *object;
    s32 i;

    id = func_800C6BA4(1);
    if (func_800BDAA0() == -1) {
        D_800E6480 = 1;
        return;
    }
    if (id != 0xFF) {
        object = &D_800E257C[id];
        if (object->w38 & 0x10) {
            D_1F800004->scripts[D_1F800004->slot].callState = 0;
            object->scripts[D_1F800004->scripts[D_1F800004->slot].calledSlot].awaited = 0;
        } else if (func_800C6C78(object, D_800E14B8[D_1F800004->pc + 2] & 0x1F) != -1) {
            for (i = 0; i < 8; i++) {
                if (object->scripts[i].priority == 15 && object->scripts[i].awaited == 0) {
                    object->scripts[i].pc = func_800B5AD0(id, D_800E14B8[D_1F800004->pc + 2] & 0x1F);
                    object->scripts[i].priority = D_800E14B8[D_1F800004->pc + 2] >> 5;
                    object->scripts[i].entry = D_800E14B8[D_1F800004->pc + 2] & 0x1F;
                    D_1F800004->pc += 3;
                    return;
                }
            }
            return;
        }
    }
    D_1F800004->pc += 3;
}

/* Command 09: ... waits until it is done. */
void func_800C6E9C(void) {
    s32 id = func_800C6BA4(1);
    s32 i, slot;
    FieldObject *object;

    if (func_800BDAA0() == -1) {
        D_800E6480 = 1;
        return;
    }
    if (id != 0xFF) {
        object = &D_800E2508.objects[id];
        if (object->w38 & 0x10) {
            D_1F800004->scripts[D_1F800004->slot].callState = 0;
            object->scripts[D_1F800004->scripts[D_1F800004->slot].calledSlot].awaited = 0;
        } else {
            switch (D_1F800004->scripts[D_1F800004->slot].callState) {
            case 0:
                if (func_800C6C78(object, D_800E14B8[D_1F800004->pc + 2] & 0x1F) == -1) {
                    break;
                }
                for (i = 0; i < 8; i++) {
                    if (object->scripts[i].priority == 15 && object->scripts[i].awaited == 0) {
                        object->scripts[i].pc = func_800B5AD0(id, D_800E14B8[D_1F800004->pc + 2] & 0x1F);
                        object->scripts[i].priority = D_800E14B8[D_1F800004->pc + 2] >> 5;
                        object->scripts[i].entry = D_800E14B8[D_1F800004->pc + 2] & 0x1F;
                        D_1F800004->scripts[D_1F800004->slot].calledSlot = i;
                        object->scripts[D_1F800004->scripts[D_1F800004->slot].calledSlot].awaited = 1;
                        D_1F800004->scripts[D_1F800004->slot].callState = 1;
                        return;
                    }
                }
                return;
            case 1:
                slot = D_1F800004->scripts[D_1F800004->slot].calledSlot;
                if (object->slot == slot || object->scripts[slot].priority == 15) {
                    D_1F800004->scripts[D_1F800004->slot].callState = 2;
                } else {
                    D_800E6480 = 1;
                }
                return;
            case 2:
                if (object->scripts[D_1F800004->scripts[D_1F800004->slot].calledSlot].priority == 15) {
                    D_1F800004->scripts[D_1F800004->slot].callState = 0;
                    object->scripts[D_1F800004->scripts[D_1F800004->slot].calledSlot].awaited = 0;
                    D_1F800004->pc += 3;
                } else {
                    D_800E6480 = 1;
                }
                return;
            default:
                return;
            }
        }
    }
    D_1F800004->pc += 3;
}

/* Command 08: ... waits until it has begun. */
void func_800C7218(void) {
    s32 id, i;
    FieldObject *object;

    if (func_800BDAA0() == -1) {
        D_800E6480 = 1;
        return;
    }
    id = func_800C6BA4(1);
    if (id != 0xFF) {
        object = &D_800E257C[id];
        if ((s32)object->w38 & 0x10) {
            D_1F800004->scripts[D_1F800004->slot].callState = 0;
            object->scripts[D_1F800004->scripts[D_1F800004->slot].calledSlot].awaited = 0;
        } else {
            switch (D_1F800004->scripts[D_1F800004->slot].callState) {
            case 0:
                if (func_800C6C78(object, D_800E14B8[D_1F800004->pc + 2] & 0x1F) == -1) {
                    break;
                }
                for (i = 0; i < 8; i++) {
                    if (object->scripts[i].priority == 0xF && object->scripts[i].awaited == 0) {
                        object->scripts[i].pc = func_800B5AD0(id, D_800E14B8[D_1F800004->pc + 2] & 0x1F);
                        object->scripts[i].priority = D_800E14B8[D_1F800004->pc + 2] >> 5;
                        object->scripts[i].entry = D_800E14B8[D_1F800004->pc + 2] & 0x1F;
                        D_1F800004->scripts[D_1F800004->slot].calledSlot = i;
                        object->scripts[D_1F800004->scripts[D_1F800004->slot].calledSlot].awaited = 1;
                        D_1F800004->scripts[D_1F800004->slot].callState = 1;
                        return;
                    }
                }
                return;
            case 1:
                if (object->slot == D_1F800004->scripts[D_1F800004->slot].calledSlot || object->scripts[D_1F800004->scripts[D_1F800004->slot].calledSlot].priority == 0xF) {
                    D_1F800004->pc += 3;
                    D_1F800004->scripts[D_1F800004->slot].callState = 0;
                    object->scripts[D_1F800004->scripts[D_1F800004->slot].calledSlot].awaited = 0;
                } else {
                    D_800E6480 = 1;
                }
                return;
            default:
                return;
            }
        }
    }
    D_1F800004->pc += 3;
}

/* Command E2: Wait until the window is closed; variable 4 is the line that was chosen. The window closes if the object goes off the screen. */
void func_800C7558(void) {
    s32 window;

    if (func_800CF53C(D_800E6474) == -1) {
        D_800E6470 += 0x20;
        func_800B5B98(4, D_1F800004->answer);
        D_800E6480 = 1;
        D_1F800004->pc += 1;
        return;
    }
    if (D_1F800004->w38 & 0x8000) {
        window = func_800CF59C(D_800E6474);
        if (window != -1) {
            if (!(D_800E4190[window]->w548.b[3] & 1)) {
                FieldObject *c;

                window = func_800CF4DC(D_800E6474);
                if (window != -1) {
                    DrawSync(0);
                    func_800CF390(window);
                }
                c = D_1F800004;
                c->scripts[c->slot].priority = 0xF;
                D_800E6480 = 1;
                c->scripts[c->slot].entry = 0xFF;
            }
        }
    }
    D_800E6480 = 1;
}

/* Command E1: The player can choose a line in the window: the first, the last one. */
void func_800C76C4(void) {
    if (func_800CF53C(D_800E6474) == 0) {
        s32 window = func_800CF4DC(D_800E6474);

        D_800E4190[window]->w548.bit.noChoice = 0;
        D_800E4190[window]->w548.bit.choice = D_800E4190[window]->firstChoice = D_800E14B8[D_1F800004->pc + 1] >> 4;
        D_800E4190[window]->lastChoice = D_800E14B8[D_1F800004->pc + 1] & 0xF;
        D_800E4190[window]->w548.bit.asks = 1;
        D_800E640C = D_800E14B8[D_1F800004->pc + 1] >> 4;
        D_800E6410 = D_800E14B8[D_1F800004->pc + 1] & 0xF;
    }
    D_1F800004->pc += 2;
    D_800E6480 = 1;
}

/* Command E4: An object says something: object, text, flags, 4 bytes more. */
void func_800C77F8(void) {
    s32 object = func_800C6BA4(1);

    if (object != 0xFF) {
        D_1F800004->pc += 1;
        if (func_800C7D18(object, 1) == -1) {
            D_1F800004->pc -= 1;
        }
        D_800E6480 = 1;
    } else {
        D_1F800004->pc += 8;
    }
}

/* Command E3: An object says something: object, text, flags, 2 bytes more. */
void func_800C7898(void) {
    s32 object = func_800C6BA4(1);

    if (object != 0xFF) {
        D_1F800004->pc += 1;
        if (func_800C7D18(object, 1) == -1) {
            D_1F800004->pc -= 1;
        }
        D_800E6480 = 1;
    } else {
        D_1F800004->pc += 6;
    }
}

/* Command E0: The object says something: text, flags. */
void func_800C7938(void) {
    func_800C7D18(D_800E6474, 0);
}

/* No faces are loaded. */
void func_800C7960(void) {
    s32 i;
    s16 v = -1;

    D_800E41C8 = 0;
    D_800E545C = 0;
    D_800E6414 = -1;
    for (i = 3; i >= 0; i--) {
        D_800E5628[i] = v;
    }
}

/* Which face an object has in a window. Pip (43) changes its face with its form; two flags change those of Serge and Kid. */
s32 func_800C79A8(s32 object, s32 side) {
    u16 t;
    u8 face;

    face = D_800E157C[0][D_800E257C[object].speaker * 2 + side];
    if (face == 0x2B && (u32)(D_8006EBC8.chars[0x2B].portrait - 0x2B) < 6) {
        t = D_8006EBC8.chars[0x2B].portrait;
        face = t;
    }
    if (((D_800E411C >> 18) & 1) && face == 1) {
        face = 0x5B;
    }
    if (face == 0 && !((D_800E411C >> 17) & 1) && D_8006EBC8.chars[0].portrait == 0x31) {
        face = 0x31;
    }
    return face;
}

/* Find the face of an object in the VRAM; there are 4 places. If it is not there, start to load it (-1: wait). `place` is -1 if it has no face. */
s32 func_800C7A74(s32 *place, s32 object, s32 side) {
    s32 unused[2]; /* FAKE: unused stack slot */
    s32 face, i;
    u16 *p;

    if (D_800E257C[object].speaker == -1) {
        *place = -1;
        return 0;
    }
    if (func_800BDC08() == -1) {
        return -1;
    }
    face = func_800C79A8(object, side);
    if (D_800E41C8 != 0) {
        if (D_800E6414 != face) {
            return -1;
        }
        if (func_80044EE0(1) != 0) {
            return -1;
        }
        func_80044EE0(0);
        func_800A54D4(D_800E646C, ((D_800E545C & 1) << 5) | 0x300, (D_800E545C >> 1) << 6, 0, D_800E545C + 0xF3);
        func_800D6C58(0, D_800E545C + 0xF3, 0x100, 1, D_800E646C);
        func_800A544C((u32 *)D_800E646C, 0x100);
        func_800D6C94(0, D_800E545C + 0xF3, 0x100, 1, D_800E646C);
        p = D_800E646C;
        for (i = 0; i < 0x100; i++) {
            if (p[i] & 0x7FFF) {
                p[i] = 0xFFFF;
            }
        }
        func_800D6C94(0, D_800E545C + 0xF7, 0x100, 1, D_800E646C);
        func_8003D504(D_800E646C);
        D_800E5628[D_800E545C] = D_800E6414;
        D_800E41C8 = 0;
        D_800E6414 = -1;
        D_800E545C = (D_800E545C + 1) & 3;
    }
    for (i = 0; i < 4; i++) {
        if (face == D_800E5628[i]) {
            *place = i;
            return 0;
        }
    }
    if (D_800E6414 == -1) {
        D_800E6414 = face;
        func_8004582C(5);
        D_800E646C = (u16 *)func_8003D8F4(func_80044924(D_800E6414 + 0x736), 0, 2);
        func_80045F14(D_800E6414 + 0x736, D_800E646C, 0);
        D_800E41C8 = 1;
    }
    return -1;
}

/* An object says something. -1: not possible yet.
 * Flags: 1: the window does not open from where the object is, 2: a big one in the middle (4: at the bottom),
 * bits 2 and 3: 0: above or below the object as there is room, 1: below, 2: above, 3: in the middle,
 * 0x40: without the face, 0x800, 0x1000: the face for left, for right, 0x400: stays when the object is off the screen. */
s32 func_800C7D18(s32 object, s32 unused) {
    s32 place, x, y, px, py, x2, y2, t, text, face, under, angle, flags, side, window, columns, rows, width;

    face = 0;
    under = 0;
    if (func_800BDC08() == -1 || D_800724FC != -1 || D_800E3A40 != 0) {
        return -1;
    }
    D_800E4182 = 1;
    angle = (D_800E257C[object].angle + D_800E3A50.h6CA + D_800E257C[object].rot.vy) & 0xFFF;
    if (((u8 *)D_1F800004->pc + (s32)D_800E14B8)[3] == 0) {
        flags = D_1F800004->windowFlags;
    } else {
        flags = ((u8 *)D_1F800004->pc + (s32)D_800E14B8)[3] | (D_1F800004->windowFlags & 0xFF00);
    }
    {
        u32 k = angle - 0x401;

        side = k < 0x800;
    }
    if (flags & 0x1000) {
        side = 0;
    }
    if (flags & 0x800) {
        side = 1;
    }
    if (func_800C7A74(&place, object, side) == -1) {
        return -1;
    }
    D_800E4182 = 0;
    if (func_800CF53C(D_800E6474) != -1) {
        return -1;
    }
    window = func_800CF624();
    if (window != -1) {
        text = func_800B5BEC(1);
        columns = func_800D5CC0(text);
        rows = ((s32 (*)(s32))func_800D65A8)(text);
        width = func_800D6194(text, D_800E2508.objects[object].speaker, window);
        if ((D_800E2508.objects[object].angle & 0xFFF) < 0x800) {
            D_800E2508.objects[object].w270.w |= 0x10;
        } else {
            D_800E2508.objects[object].w270.w &= ~0x10;
        }
        if (((u8 *)D_1F800004->pc + (s32)D_800E14B8)[3] == 0) {
            flags = D_1F800004->windowFlags;
        } else {
            flags = ((u8 *)D_1F800004->pc + (s32)D_800E14B8)[3] | (D_1F800004->windowFlags & 0xFF00);
        }
        if (flags & 2) {
            columns = 0x14;
            rows = 4;
            width = 0xF0;
        }
        if (D_1F800004->windowColumns != 0) {
            columns = D_1F800004->windowColumns;
            width = columns * 12;
        }
        if (D_1F800004->windowRows != 0) {
            rows = D_1F800004->windowRows;
        }
        if (!(flags & 0x40) && place != -1) {
            face = 1;
            rows = 4;
            if (!(flags & 2)) {
                width += 0x40;
            }
        }
        func_800ABDFC(object, &x, &y, -(D_800E2508.objects[object].height / 2));
        func_800ABDFC(D_800E3A50.leader, &px, &py, 0);
        angle = (D_800E2508.objects[object].angle + D_800E3A50.h6CA + D_800E2508.objects[object].rot.vy) & 0xFFF;
        {
            u32 k = angle - 0x401;

            side = k < 0x800;
        }
        x += D_800E39E4[0] - width / 2;
        y += D_800E39E4[1] - (rows * 13) / 2;
        switch ((flags >> 2) & 3) {
        case 0:
            if (!(D_800E2508.objects[object].w270.bit.looksDown)) {
                switch (func_800CF26C()) {
                case -1:
                case 0:
                    goto below;
                case 1:
                    goto above;
                default:
                    goto below;
                }
            } else {
                switch (func_800CF26C()) {
                case 0:
                    goto below;
                case -1:
                case 1:
                    goto above;
                default:
                    goto below;
                }
            }
        case 1:
        below:
            func_800ABDFC(object, &x2, &y2, 0);
            under = 1;
            t = y2 + 8;
            y2 = t + D_800E39E4[1];
            break;
        case 2:
        above:
            func_800ABDFC(object, &x2, &y2, -D_800E257C[object].height);
            y2 += -8 + (D_800E39E4[1] - rows * 13);
            break;
        case 3:
            x = 0xA0 - width / 2;
            y2 = 0x6C - (rows * 13) / 2;
            break;
        }
        x2 = x;
        if (D_1F800004->windowX != 0) {
            x2 = D_1F800004->windowX - width / 2;
        }
        if (D_1F800004->windowY != 0) {
            y2 = D_1F800004->windowY - (rows * 13) / 2;
        }
        if (flags & 2) {
            x2 = 0xA0 - width / 2;
            if (!((flags >> 2) & 1)) {
                y2 = 0x41 - (rows * 13) / 2;
            } else {
                y2 = 0xB7 - (rows * 13) / 2;
            }
        }
        if (flags & 1) {
            x = x2;
            y = y2;
        }
        if (y2 < 0x14) {
            y2 = 0x14;
        }
        if (y2 > 0xC4 - rows * 13) {
            y2 = 0xC4 - rows * 13;
        }
        if (x2 < 0x20) {
            x2 = 0x20;
        }
        if (x2 > 0x120 - width) {
            x2 = 0x120 - width;
        }
        ((void (*)())func_800D4A10)(window, text, x2, y2, columns, rows, 0x280, D_800E169C[window], flags, object, width, x, y, place, face, under, side); /* FAKE: the parameters were not known to be s16 */
        D_1F800004->pc += 4;
        return 0;
    }
    return -1;
}

/* Does any object hold the leader? */
void func_800C8478(void) {
    s32 i;

    D_800E3A50.bits.bit.leaderHeld = 0;
    for (i = 0; i < D_800E2508.nobjects; i++) {
        if (!(D_800E2508.objects[i].w38 & 0x10)) {
            D_800E3A50.bits.bit.leaderHeld |= D_800E2508.objects[i].w270.bit.holdsLeader;
        }
    }
}

/* Run the scripts of all objects for this frame. Of the scripts of an object the one with the lowest priority number runs, up to 8 commands; script 1 if there is none. */
void func_800C850C(void) {
    s32 i, j, m;

    D_800E14CC = -1;
    D_800E6408 += (rand() & 0x1F) + 0x20;
    func_800C8478();
    for (i = 0; i < D_800E2508.nobjects; i++) {
        if (i == D_800724F0[0] || i == D_800724F0[1] || i == D_800724F0[2]) {
            D_800E2508.objects[i].w38 &= 0xFFF7FF3F;
        } else {
            D_800E2508.objects[i].w38 &= 0xFFF7FF7F;
        }
        {
            FieldObject *q = (FieldObject *)(i * sizeof(FieldObject) + (s32)D_800E2508.objects); /* FAKE: &D_800E2508.objects[i] */

            q->w270.bit.backwards = 0;
            q->w270.bit.running = 0;
        }
        D_800E2508.objects[i].w48 = D_800E2508.objects[i].y.w;
        D_800E2508.objects[i].shadowY = D_800E2508.objects[i].y.w >> 16;
    }
    for (i = 0; i < D_800E2508.nobjects; i++) {
        if (!(D_800E2508.objects[i].w38 & 0x10)) {
            if (D_800E3A50.bits.bit.b3 == 0 || (i != D_800724F0[0] && i != D_800724F0[1] && i != D_800724F0[2])) {
                D_1F800004 = &D_800E2508.objects[i];
                D_800E6474 = i;
                m = 15;
                for (j = 0; j < 8; j++) {
                    if (D_1F800004->scripts[j].priority <= m) {
                        m = D_1F800004->scripts[j].priority;
                        D_1F800004->slot = j;
                    }
                }
                if (m == 15) {
                    D_1F800004->scripts[0].pc = func_800B5AD0(i, 1);
                    D_1F800004->scripts[0].priority = 7;
                    D_1F800004->slot = 0;
                }
                D_1F800004->pc = D_1F800004->scripts[D_1F800004->slot].pc;
                D_800E6478 = 1;
                if (D_1F800004->w270.bit.b7 == 1 && D_1F800004->scripts[D_1F800004->slot].entry == 2) {
                    D_1F800004->w270.bit.b7 = 0;
                }
                func_800CED44(8);
                D_1F800004->scripts[D_1F800004->slot].pc = D_1F800004->pc;
            }
        }
    }
    func_800C8478();
}

/* A new area: start the scripts of all objects (script 0 runs until it ends) and place the party. */
void func_800C882C(void) {
    s32 i, object;

    D_800E3A50.leader = 0;
    D_800E6484 = 0;
    D_800724F0[0] = D_800724F0[1] = D_800724F0[2] = 0xFF;
    D_1F800010 = 0x20;
    D_800E6418 = 1;
    for (i = 0; i < D_800E2508.nobjects; i++) {
        D_800E6474 = i;
        D_1F800004 = &D_800E2508.objects[i];
        D_1F800004->pc = func_800B5AD0(i, 2);
        if (D_800E14B8[D_1F800004->pc] == 0 || i == 0) {
            D_1F800004->w38 |= 8;
        }
        D_1F800004->pc = func_800B5AD0(i, 3);
        if (D_800E14B8[D_1F800004->pc] == 0 || i == 0) {
            D_1F800004->w38 |= 4;
        }
        D_1F800004->pc = func_800B5AD0(i, 0);
    }
    for (i = 0; i < D_800E2508.nobjects; i++) {
        D_800E6474 = i;
        D_800E6478 = 0;
        D_1F800004 = &D_800E2508.objects[i];
        func_800CED44(0xFFFF);
        if (D_800E2508.objects[i].motion == -1) {
            D_800E2508.objects[i].motion = D_800E2508.objects[i].standMotion;
            D_800E2508.objects[i].w274.w |= 0x100;
        }
        D_800E2508.objects[i].hFC = D_800E2508.objects[i].angle - 0x400;
        func_800B035C(i, D_800E2508.objects[i].width, D_800E2508.objects[i].length, D_800E2508.objects[i].hFC);
    }
    if (D_800E3A50.leader == 0) {
        for (i = 0; i < 3; i++) {
            if (D_800724F0[i] != 0xFF) {
                D_800E3A50.leader = D_800724F0[i];
                D_800E2508.objects[D_800724F0[i]].w38 |= 1;
                break;
            }
        }
    }
    if (D_800E6418) {
        func_800AC01C(0);
        func_800B6C28();
        return;
    }
    D_800E3A50.trailEnd[0] = D_800E3A50.trailEnd[1] = 0;
    for (i = 0; i < 8; i++) {
        object = D_800E3A50.watched[i];
        if (object != -1) {
            D_800E2508.objects[object].x.w = func_800B5B34(i * 6 + 0x300) << 16;
            D_800E2508.objects[object].z.w = func_800B5B34(i * 6 + 0x302) << 16;
            D_800E2508.objects[object].angle = func_800B5B34(i * 6 + 0x304);
            func_800B06E0(object, 0);
        }
    }
    if (D_800724F0[1] != 0xFF && D_800E2508.objects[D_800724F0[1]].triangle == 0) {
        D_800E2508.objects[D_800724F0[1]].y.w = D_800E2508.objects[D_800E3A50.leader].y.w;
        D_800E2508.objects[D_800724F0[1]].ground = D_800E2508.objects[D_800E3A50.leader].ground;
        D_800E2508.objects[D_800724F0[1]].triangle = D_800E2508.objects[D_800E3A50.leader].triangle;
    }
    if (D_800724F0[2] != 0xFF && D_800E2508.objects[D_800724F0[2]].triangle == 0) {
        D_800E2508.objects[D_800724F0[2]].y.w = D_800E2508.objects[D_800E3A50.leader].y.w;
        D_800E2508.objects[D_800724F0[2]].ground = D_800E2508.objects[D_800E3A50.leader].ground;
        D_800E2508.objects[D_800724F0[2]].triangle = D_800E2508.objects[D_800E3A50.leader].triangle;
    }
    for (i = 0; i < 0x80; i++) {
        func_800B569C(D_800E3A50.leader, 0);
    }
    if (D_800724F0[1] != 0xFF) {
        for (i = 0; i < 0x80; i++) {
            func_800B569C(D_800724F0[1], 1);
        }
    }
}

/* Command FE 00: 0: the object leans with the floor, 1: all of them do. */
void func_800C8E54(void) {
    FieldObject *c = D_1F800004;

    if (D_800E14B8[c->pc + 1] == 0) {
        c->w270.w |= 0x20000100;
    } else {
        D_800E3A50.bits.bit.leanNow = 1;
    }
    D_1F800004->pc += 2;
}

/* Command FE 01: 1: never leave the object out as off the screen. */
void func_800C8ECC(void) {
    D_1F800004->w270.bit.alwaysDrawn = D_800E14B8[D_1F800004->pc + 1];
    D_1F800004->pc += 2;
}

/* Command FE 02: How the picture goes away when the area is left. */
void func_800C8F14(void) {
    D_800E3A50.exitEffect = func_800B5C1C(1);
    D_1F800004->pc += 3;
}

/* Command FE 51: The part behind the surface gets another model. 0xFF: its own again. */
void func_800C8F54(void) {
    s32 model, n;

    if (D_1F800004->w270.bit.split) {
        DrawSync(0);
        actorFree(D_1F800004->actor2);
        n = func_800B5C1C(1);
        if (n == 0xFF) {
            D_1F800004->w270.bit.ownModel2 = 0;
            if (D_1F800004->w38 & 0x400000) {
                model = func_800B9E74(D_800E6474);
                if (model == -1) {
                    goto end;
                }
                {
                    D_1F800004->actor2 = func_800C0048(D_800E5598[model].model, 0);
                    actorClearFlags(D_1F800004->actor2, ACTOR_SHADOW);
                    actorSetTexture(D_1F800004->actor2, 1, 0, D_800E5598[model].x, D_800E5598[model].y);
                    actorSetClut(D_1F800004->actor2, D_800E5598[model].clutX, D_800E5598[model].clutY);
                }
            } else {
                model = D_1F800004->model;
                D_1F800004->actor2 = actorCreate(D_800E5050[model].model, 0);
                actorClearFlags(D_1F800004->actor2, ACTOR_SHADOW);
                actorSetTexture(D_1F800004->actor2, 1, 0, D_800E5050[model].x, D_800E5050[model].y);
                actorSetClut(D_1F800004->actor2, D_800E5050[model].clutX, D_800E5050[model].clutY);
            }
            actorStartMotion(D_1F800004->actor2, func_800B74B0(D_1F800004, D_1F800004->standMotion), 0);
        } else {
            D_1F800004->model2 = n;
            D_1F800004->w270.bit.ownModel2 = 1;
            D_1F800004->actor2 = actorCreate(D_800E5050[(s16)n].model, 0);
            actorClearFlags(D_1F800004->actor2, ACTOR_SHADOW);
            actorSetTexture(D_1F800004->actor2, 1, 0, D_800E5050[D_1F800004->model2].x, D_800E5050[D_1F800004->model2].y);
            actorSetClut(D_1F800004->actor2, D_800E5050[D_1F800004->model2].clutX, D_800E5050[D_1F800004->model2].clutY);
            actorStartMotion(D_1F800004->actor2, func_800B74B0(D_1F800004, D_1F800004->standMotion), 0);
        }
        actorSetFlags(D_1F800004->actor2, D_1F800004->surfaceAxis);
        actorUpdateMotion(D_1F800004->actor2);
        actorBoneMatrices(D_1F800004->actor2);
        D_800A1258 = (MATRIX *)D_1F800004;
        actorWorldMatrices(D_1F800004->actor2);
        D_1F800004->lastMotion = -1;
    }
end:
    D_1F800004->pc += 3;
}

/* Command FE 03: Something of the object is behind a surface (in water, for example): which axis, where. That part becomes an actor of its own. */
void func_800C9210(void) {
    s32 s; /* FAKE: an object, a number and a CharSlot, one after the other in the same register */
    s32 r;

    s = (s32)D_1F800004;
    if (!((FieldObject *)s)->w270.bit.split) {
        if (((FieldObject *)s)->w38 & 0x400000) {
            s = func_800B9E74(D_800E6474);
            if (s == -1) {
                goto end;
            }
            {
                s32 t = (s32)D_800E5598;

                do { /* FAKE: only steers register allocation */
                    s = s * 16;
                } while (0);
                s = s + t;
            }
            r = (s32)func_800C0048(((CharSlot *)s)->model, 0);
            D_1F800004->actor2 = (Actor *)r;
            actorClearFlags((Actor *)r, ACTOR_SHADOW);
            actorSetTexture(D_1F800004->actor2, 1, 0, ((CharSlot *)s)->x, ((CharSlot *)s)->y);
            actorSetClut(D_1F800004->actor2, ((CharSlot *)s)->clutX, ((CharSlot *)s)->clutY);
        } else {
            s = ((FieldObject *)s)->model;
            {
                s32 t = (s32)D_800E5050;

                do { /* FAKE: only steers register allocation */
                    s = s * 16;
                } while (0);
                s = s + t;
            }
            r = (s32)actorCreate(((CharSlot *)s)->model, 0);
            D_1F800004->actor2 = (Actor *)r;
            actorClearFlags((Actor *)r, ACTOR_SHADOW);
            actorSetTexture(D_1F800004->actor2, 1, 0, ((CharSlot *)s)->x, ((CharSlot *)s)->y);
            actorSetClut(D_1F800004->actor2, ((CharSlot *)s)->clutX, ((CharSlot *)s)->clutY);
        }
        D_1F800004->w270.bit.split = 1;
        switch (D_800E14B8[D_1F800004->pc + 1]) {
        case 0:
            D_1F800004->surfaceAxis = 4;
            break;
        case 1:
            D_1F800004->surfaceAxis = 8;
            break;
        case 2:
            D_1F800004->surfaceAxis = 0x10;
            break;
        }
        actorSetFlags(D_1F800004->actor2, D_1F800004->surfaceAxis);
        actorSetMotionSpeed(D_1F800004->actor2, 0x80);
        actorStartMotion(D_1F800004->actor2, func_800B74B0(D_1F800004, D_1F800004->standMotion), 0);
        actorUpdateMotion(D_1F800004->actor2);
        actorBoneMatrices(D_1F800004->actor2);
        D_800A1258 = (MATRIX *)D_1F800004;
        actorWorldMatrices(D_1F800004->actor2);
        D_1F800004->surface = func_800B5C54(2, D_800E14B8[D_1F800004->pc + 4], 0x80) * 2;
    }
end:
    D_1F800004->pc += 5;
}

/* Command FE 04: 1: the picture may leave the area. */
void func_800C9468(void) {
    D_800E3A50.bits.bit.noBorders = D_800E14B8[D_1F800004->pc + 1];
    D_1F800004->pc += 2;
}

/* Command FE 05: Vertical blanks for one frame. */
void func_800C94BC(void) {
    D_800E3A50.frameTime = func_800B5C1C(1);
    D_1F800004->pc += 3;
}

/* Command FE 06: Bit 0x2000 of w38: 0 sets it, 1 clears it. */
void func_800C94FC(void) {
    FieldObject *c = D_1F800004;

    if (D_800E14B8[c->pc + 1] == 0) {
        c->w38 |= 0x2000;
    } else {
        c->w38 &= ~0x2000;
    }
    D_1F800004->pc += 2;
}

/* Command FE 07: Does the object make steps while it turns? */
void func_800C9564(void) {
    FieldObject *c = D_1F800004;

    c->w270.bit.turns = D_800E14B8[c->pc + 1];
    if (!c->w270.bit.turns) {
        if (c->w270.bit.turning == 1) {
            c->turnSpeed = c->oldTurnSpeed;
        }
        D_1F800004->w270.bit.turning = 0;
        D_1F800004->w270.bit.turnStart = 0;
    }
    D_1F800004->pc += 2;
}

/* Command FE 0C: ... another object. */
void func_800C9608(void) {
    s32 object = func_800C6BA4(2);

    if (object != 0xFF) {
        FieldMap *map = &D_800E2508;

        map->objects[object].w270.bit.turns = D_800E14B8[D_1F800004->pc + 1] & 1;
        if (!map->objects[object].w270.bit.turns) {
            if (map->objects[object].w270.bit.turning == 1) {
                map->objects[object].turnSpeed = map->objects[object].oldTurnSpeed;
            }
            map->objects[object].w270.bit.turning = 0;
            map->objects[object].w270.bit.turnStart = 0;
        }
    }
    D_1F800004->pc += 3;
}

/* Nothing waits for other colors. */
void func_800C9728(void) {
    s16 m;
    s32 i;

    D_800E6468 = 0;
    m = -1;
    for (i = 15; i >= 0; i--) {
        D_800E6428[i].object = m;
    }
}

/* A model shall get other colors, as soon as func_800C978C runs. */
void func_800C975C(s32 object, s32 colors) {
    D_800E6428[D_800E6468].object = object;
    D_800E6428[D_800E6468].colors = colors;
    D_800E6468 = (D_800E6468 + 1) & 0x1F;
}

/* Give the models that wait their new colors. (Looks at 16 of the 32 places only.) */
void func_800C978C(void) {
    s32 i;

    for (i = 0; i < 16; i++) {
        if (D_800E6428[i].object != -1) {
            actorMakeWhiteClut(D_800E2508.objects[D_800E6428[i].object].actor, 0, 0x100, D_800E6428[i].colors + 0xF5);
            D_800E6428[i].object = -1;
        }
    }
}

/* Command FE 45: Give an object other colors; 0: only clear the flag. */
void func_800C982C(void) {
    s32 object = func_800C6BA4(2);

    if (object != 0xFF) {
        if (!(D_800E2508.objects[object].w38 & 0x4000) && D_800E14B8[D_1F800004->pc + 1] != 0) {
            s32 colors = func_800B5C1C(3);

            if (D_800E546C != 0) {
                func_800C975C(object, colors);
            } else {
                actorMakeWhiteClut(D_800E2508.objects[object].actor, 0, 0x100, colors + 0xF5);
            }
        }
        D_800E257C[object].w270.w = (D_800E257C[object].w270.w & 0xF7FFFFFF) | ((D_800E14B8[D_1F800004->pc + 1] & 1) << 27);
    }
    if (D_800E14B8[D_1F800004->pc + 1] != 0) {
        D_1F800004->pc += 5;
    } else {
        D_1F800004->pc += 3;
    }
}

/* Command FE 08: Tell the effects which object is number n of the others. */
void func_800C99AC(void) {
    s32 object = func_800C6BA4(1);

    if (object != 0xFF) {
        D_800E3A50.otherObject[func_800B5C1C(2)] = object;
    }
    D_1F800004->pc += 4;
}

/* Command FE 09: ... of the party. */
void func_800C9A14(void) {
    s32 object = func_800C6BA4(1);

    if (object != 0xFF) {
        D_800E3A50.partyObject[func_800B5C1C(2)] = object;
    }
    D_1F800004->pc += 4;
}

/* Command FE 0A: ... of the monsters. */
void func_800C9A7C(void) {
    s32 object = func_800C6BA4(1);

    if (object != 0xFF) {
        D_800E3A50.monsterObject[func_800B5C1C(2)] = object;
    }
    D_1F800004->pc += 4;
}

/* Command FE 0B: Clear one of the lists of the effects. */
void func_800C9AE4(void) {
    func_800A66A0(D_800E14B8[D_1F800004->pc + 1]);
    D_1F800004->pc += 2;
}

/* Command FE 10: Wait until D_800E575A is 0; then the object does not hold the leader any more. */
void func_800C9B40(void) {
    D_800E6470 += 0x40;
    if (D_800E575A == 0) {
        D_1F800004->pc++;
        D_1F800004->w270.w &= ~1;
    } else {
        D_800E6480 = 1;
        D_1F800004->pc--;
    }
}

/* Command FE 11: 1: the picture moves at once, not slowly. */
void func_800C9BB0(void) {
    D_800E3A50.bits.bit.scrollsAtOnce = func_800B5C1C(1);
    D_1F800004->pc += 3;
}

/* Command FE 0D: Size of all objects (0x1000 is normal). */
void func_800C9C0C(void) {
    s32 scale = func_800B5C1C(1);
    s32 i;

    for (i = 0; i < D_800E2508.nobjects; i++) {
        D_800E2508.objects[i].scale.vx = scale;
        D_800E2508.objects[i].scale.vy = scale;
        D_800E2508.objects[i].scale.vz = scale;
    }
    D_1F800004->pc += 3;
}

/* Command CB: Wait until the object looks where it should. */
void func_800C9CB0(void) {
    FieldObject *c = D_1F800004;

    if ((c->ground & 0xC000) || ((c->hFC + 0x400) & 0xFFF) == (c->angle & 0xFFF)) {
        c->pc++;
    }
    D_800E6480 = 1;
}

/* Command CC: ... another object. */
void func_800C9D0C(void) {
    s32 object = func_800C6BA4(1);

    if (object == 0xFF || (D_800E257C[object].ground & 0xC000) || ((D_800E257C[object].hFC + 0x400) & 0xFFF) == (D_800E257C[object].angle & 0xFFF)) {
        D_1F800004->pc += 2;
    }
    D_800E6480 = 1;
}

/* Command CA: Look where the walking command that follows leads to, before it starts. */
void func_800C9DAC(void) {
    if (!(D_1F800004->w270.bit.turnStart)) {
        s32 x = func_800B5C54(4, D_800E14B8[D_1F800004->pc + 8], 0x80);
        s32 z = func_800B5C54(6, D_800E14B8[D_1F800004->pc + 8], 0x40);

        if (D_800E14B8[D_1F800004->pc + 3] == 2) {
            x += D_1F800004->x.h.hi;
            z += D_1F800004->z.h.hi;
        }
        if (D_1F800004->scripts[D_1F800004->slot].keepAngle == 0 && D_1F800004->turnSpeed != 0) {
            D_1F800004->angle = (-func_80027684(z - D_1F800004->z.h.hi, x - D_1F800004->x.h.hi) & 0xFFF) | 0x8000;
        }
        D_1F800004->w270.w |= 0x6000;
    } else {
        D_1F800004->pc += 1;
    }
    D_800E6480 = 1;
}

/* Command FE 12: Scale of the copied picture. */
void func_800C9F08(void) {
    D_800E40C8.vx = func_800B5C1C(1);
    D_800E40C8.vy = func_800B5C1C(3);
    D_800E40C8.vz = func_800B5C1C(5);
    D_1F800004->pc += 7;
}

/* Command FE 13: ... its angles. */
void func_800C9F68(void) {
    D_800E40D8.vx = func_800B5C1C(1);
    D_800E40D8.vy = func_800B5C1C(3);
    D_800E40D8.vz = func_800B5C1C(5);
    D_1F800004->pc += 7;
}

/* Command FE 14: ... 1: draw it. */
void func_800C9FC8(void) {
    D_800E3A50.bits.bit.showsCopy = D_800E14B8[D_1F800004->pc + 1];
    D_1F800004->pc += 2;
}

/* Command FE 15: ... its place in the ordering table. */
void func_800CA01C(void) {
    D_800E3A50.w690 = func_800B5C1C(1);
    D_1F800004->pc += 3;
}

/* Command FE 16: Not used, does nothing. */
void func_800CA05C(void) {
}

/* Command FE 17: 1: Select does not change the leader. */
void func_800CA064(void) {
    D_800E3A50.bits.bit.noSwitch = D_800E14B8[D_1F800004->pc + 1];
    D_1F800004->pc += 2;
}

/* Command FE 18: 1: no menu. */
void func_800CA0B8(void) {
    D_800E3A50.bits.bit.noMenu = D_800E14B8[D_1F800004->pc + 1];
    D_1F800004->pc += 2;
}

/* Command FE 7F: The same. */
void func_800CA10C(void) {
    func_800CA0B8();
}

/* Command FE 80: State bit 13. */
void func_800CA12C(void) {
    D_800E3A50.bits.bit.b13 = D_800E14B8[D_1F800004->pc + 1];
    D_1F800004->pc += 2;
}

/* Command FE 81: State bit 19. */
void func_800CA180(void) {
    D_800E3A50.bits.bit.b19 = D_800E14B8[D_1F800004->pc + 1];
    D_1F800004->pc += 2;
}

/* Command FE 19: Object bit 19. */
void func_800CA1D8(void) {
    D_1F800004->w270.bit.b19 = D_800E14B8[D_1F800004->pc + 1];
    D_1F800004->pc += 2;
}

/* Command FE 26: Sets h2E and h30 of the movie. */
void func_800CA224(void) {
    Movie *movie = &D_800E5760;
    FieldObject *c = D_1F800004;
    s32 v = D_800E14B8[c->pc + 1];

    movie->h2E = 1;
    movie->h30 = v;
    c->pc += 2;
}

/* Command FE 27: Stop the movie. */
void func_800CA268(void) {
    D_800E5760.stop = 1;
    D_1F800004->pc++;
}

/* Command FE 2A: 1: no ripples in water. */
void func_800CA290(void) {
    D_1F800004->w270.bit.noRipples = D_800E14B8[D_1F800004->pc + 1];
    D_1F800004->pc += 2;
}

/* Command FE 2C: 1: no dust. */
void func_800CA2DC(void) {
    D_1F800004->w270.bit.noDust = D_800E14B8[D_1F800004->pc + 1];
    D_1F800004->pc += 2;
}

/* Command FE 2B: 0x10: volume of the steps, 0x11, 0x12: the sound of the steps on two kinds of ground. */
void func_800CA328(void) {
    switch (D_800E14B8[D_1F800004->pc + 1]) {
    case 0x10:
        D_800E3A50.stepVolume = func_800B5C1C(2);
        break;
    case 0x11:
        D_800E3A50.stepKind[0] = func_800B5C1C(2);
        break;
    case 0x12:
        D_800E3A50.stepKind[1] = func_800B5C1C(2);
        break;
    }
    D_1F800004->pc += 4;
}

/* Command FE 2D: Walk in curves from now on: how far it turns in a frame. */
void func_800CA3EC(void) {
    s16 v = func_800B5C1C(1);

    D_1F800004->steer = v;
    D_1F800004->w270.w |= 0x2000000;
    D_1F800004->pc += 3;
}

/* Command FE 2E: ... not any more. */
void func_800CA434(void) {
    D_1F800004->w270.w &= ~0x02000000;
    D_1F800004->pc++;
}

/* Command FE 25: 1: the leader gets through when it pushes for a while. */
void func_800CA460(void) {
    D_1F800004->w270.bit.pushable = D_800E14B8[D_1F800004->pc + 1];
    D_1F800004->pc += 2;
}

/* Command FE 33: 1: do not draw the part behind the surface. */
void func_800CA4AC(void) {
    D_1F800004->w270.bit.actor2Hidden = D_800E14B8[D_1F800004->pc + 1];
    D_1F800004->pc += 2;
}

/* Command FE 1A: func_8001B50C. */
void func_800CA4F8(void) {
    func_8001B50C();
    D_1F800004->pc++;
}

/* Command FE 1B: Begin to load another picture for the windows. */
void func_800CA534(void) {
    if (func_800BDC54() == -1) {
        FieldObject *c = D_1F800004;
        s32 pc = c->pc;

        D_800E6480 = 1;
        c->pc = pc - 1;
        return;
    }
    func_80044EE0(0);
    D_800E5799 = 1;
    func_800B5B98(0x44, D_8007E7A4 = func_800B5C1C(1));
    func_8004582C(5);
    func_80045F14(D_8007E7A4 + 0x725, D_80072518 = func_8003D8F4(func_80044924(D_8007E7A4 + 0x725), 1, 2), 0);
    D_1F800004->pc += 3;
}

/* Command FE 1C: ... wait for it and use it. */
void func_800CA60C(void) {
    if (func_80044EE0(1) != 0) {
        D_800E6480 = 1;
        D_1F800004->pc--;
    } else {
        func_80044EE0(0);
        func_800A54D4(D_80072518, 0x380, 0, 0x100, 0xFD);
        func_8003D504(D_80072518);
        func_800CF088();
        D_800E5799 = 0;
        D_1F800004->pc++;
    }
}

/* Command FE 1D: Volume of the music: in how many frames, how much. */
void func_800CA6B4(void) {
    s32 frames = func_800B5C1C(1);
    s32 value = func_800B5C1C(3);

    func_8004A87C(0, frames, value);
    D_1F800004->pc += 5;
}

/* Command FE 1E: ... command D5 of the sound driver (probably the pitch). */
void func_800CA710(void) {
    s32 frames = func_800B5C1C(1);
    s32 value = func_800B5C1C(3);

    func_8004AAB4(frames, value);
    D_1F800004->pc += 5;
}

/* Command FE 1F: ... D1 (probably the speed). */
void func_800CA768(void) {
    s32 frames = func_800B5C1C(1);
    s32 value = func_800B5C1C(3);

    func_8004AA18(frames, value);
    D_1F800004->pc += 5;
}

/* Command FE 20: ... C5. */
void func_800CA7C0(void) {
    s32 frames = func_800B5C1C(1);
    s32 value = func_800B5C1C(3);

    func_8004A928(0, frames, value);
    D_1F800004->pc += 5;
}

/* Command FE 23: Where a sound is, left or right: voice, frames, value. */
void func_800CA81C(void) {
    s32 voice = func_800B5C1C(1);
    s32 frames;

    D_80072530[voice].pan = func_800B5C1C(5);
    frames = func_800B5C1C(3);
    func_8004A714(0, 1 << (voice + 8), frames, func_800B5C1C(5));
    D_1F800004->pc += 7;
}

/* Command FE 24: ... command A5 of the sound driver (probably the pitch). */
void func_800CA8B4(void) {
    s32 voice = func_800B5C1C(1);
    s32 frames;

    D_80072530[voice].h6 = func_800B5C1C(5);
    frames = func_800B5C1C(3);
    func_8004A800(0, 1 << (voice + 8), frames, func_800B5C1C(5));
    D_1F800004->pc += 7;
}

/* Command FE 28: variable = frames that the movie still has */
void func_800CA94C(void) {
    u16 variable = func_800B5BEC(1);

    func_800B5B98(variable, D_800E5760.last - D_800E6728);
    D_1F800004->pc += 3;
}

/* Command FE 21: Shake the picture: how much across and down, in how many frames. */
void func_800CA9A4(void) {
    s16 left;
    s32 frames;

    D_800E3A50.shakeLeft = left = func_800B5C1C(5) + 1;
    frames = left;
    D_800E3A50.shakeStepX = ((func_800B5C1C(1) << 16) - D_800E3A50.shakeX) / frames;
    D_800E3A50.shakeStepY = ((func_800B5C1C(3) << 16) - D_800E3A50.shakeY) / frames;
    D_800E3A50.shakeToX = func_800B5C1C(1);
    D_800E3A50.shakeToY = func_800B5C1C(3);
    (*(FieldObject **)0x1F800004)->pc += 7; /* FAKE: D_1F800004 */
}

/* Command FE 29: Set one of 8 bits in w6A4 (func_800A6F74 uses it). */
void func_800CAA58(void) {
    s32 v = func_800B5C1C(1);

    D_800E3A50.w6A4 |= 1 << ((v & 7) + 8);
    D_1F800004->pc += 3;
}

/* Command FE 34: From where the steps are heard: x, z, y, and how far. */
void func_800CAAB4(void) {
    SVECTOR *v;
    FieldState *s;

    D_800E40F8.vx = func_800B5C54(1, COMMAND[0xB], 0x80);
    v = &D_800E40F8;
    v->vy = func_800B5C54(5, COMMAND[0xB], 0x20);
    v->vz = func_800B5C54(3, COMMAND[0xB], 0x40);
    s = (FieldState *)((u8 *)v - 0x6A8); /* FAKE: &D_800E3A50 */
    s->near = func_800B5C54(7, COMMAND[0xB], 0x10);
    s->far = func_800B5C54(9, COMMAND[0xB], 8);
    D_1F800004->pc += 0xC;
}

/* Command FE 49: The head looks to a side: height, angle. */
void func_800CABBC(void) {
    VECTOR v;
    s32 angle;

    if (!(D_1F800004->w38 & 0x4000)) {
        angle = (func_800B5C54(3, D_800E14B8[D_1F800004->pc + 5], 0x40) + D_1F800004->hFC + 0x400) & 0xFFF;
        v.vx = (func_80025114(angle) << 12) >> 12;
        v.vy = func_800B5C54(1, D_800E14B8[D_1F800004->pc + 5], 0x80);
        v.vz = -(func_80025044(angle) << 12) >> 12;
        D_1F800004->actor->look.vx = v.vx;
        D_1F800004->actor->look.vy = v.vy;
        D_1F800004->actor->look.vz = v.vz;
        actorStartLook(D_1F800004->actor, (MATRIX *)D_1F800004, D_1F800004->headEase);
        if (D_1F800004->w270.bit.split) {
            switch (D_1F800004->surfaceAxis) {
            case 4:
                v.vx = D_1F800004->surface - v.vx;
                break;
            case 16:
                v.vz = D_1F800004->surface - v.vz;
                break;
            case 8:
                v.vy = D_1F800004->surface - v.vy;
                break;
            }
            D_1F800004->actor2->look.vx = v.vx;
            D_1F800004->actor2->look.vy = v.vy;
            D_1F800004->actor2->look.vz = v.vz;
            actorStartLook(D_1F800004->actor2, (MATRIX *)D_1F800004, D_1F800004->headEase);
        }
    }
    D_1F800004->pc += 6;
}

/* Command FE 53: ... of an object. */
void func_800CADD8(void) {
    VECTOR v;
    s32 i, angle;

    i = func_800C6BA4(6);
    if (i != 0xFF && !(D_800E2508.objects[i].w38 & 0x4000)) {
        angle = (func_800B5C54(3, D_800E14B8[D_1F800004->pc + 5], 0x40) + D_800E2508.objects[i].hFC + 0x400) & 0xFFF;
        v.vx = (func_80025114(angle) << 12) >> 12;
        v.vy = func_800B5C54(1, D_800E14B8[D_1F800004->pc + 5], 0x80);
        v.vz = -(func_80025044(angle) << 12) >> 12;
        D_800E2508.objects[i].actor->look.vx = v.vx;
        D_800E2508.objects[i].actor->look.vy = v.vy;
        D_800E2508.objects[i].actor->look.vz = v.vz;
        actorStartLook(D_800E2508.objects[i].actor, (MATRIX *)&D_800E2508.objects[i], D_800E2508.objects[i].headEase);
        if (D_800E2508.objects[i].w270.bit.split) {
            switch (D_800E2508.objects[i].surfaceAxis) {
            case 4:
                v.vx = D_800E2508.objects[i].surface - v.vx;
                break;
            case 16:
                v.vz = D_800E2508.objects[i].surface - v.vz;
                break;
            case 8:
                v.vy = D_800E2508.objects[i].surface - v.vy;
                break;
            }
            D_800E2508.objects[i].actor2->look.vx = v.vx;
            D_800E2508.objects[i].actor2->look.vy = v.vy;
            D_800E2508.objects[i].actor2->look.vz = v.vz;
            actorStartLook(D_800E2508.objects[i].actor2, (MATRIX *)&D_800E2508.objects[i], D_800E2508.objects[i].headEase);
        }
    }
    D_1F800004->pc += 7;
}

/* Command FE 35: The head looks up or down: height. */
void func_800CB0B4(void) {
    VECTOR v;
    s32 angle;

    if (!(D_1F800004->w38 & 0x4000)) {
        angle = (D_1F800004->hFC + 0x400) & 0xFFF;
        v.vx = (func_80025114(angle) << 12) >> 12;
        v.vy = func_800B5C54(1, D_800E14B8[D_1F800004->pc + 3], 0x80);
        v.vz = -(func_80025044(angle) << 12) >> 12;
        D_1F800004->actor->look.vx = v.vx;
        D_1F800004->actor->look.vy = v.vy;
        D_1F800004->actor->look.vz = v.vz;
        actorStartLook(D_1F800004->actor, (MATRIX *)D_1F800004, D_1F800004->headEase);
        if (D_1F800004->w270.bit.split) {
            switch (D_1F800004->surfaceAxis) {
            case 4:
                v.vx = D_1F800004->surface - v.vx;
                break;
            case 16:
                v.vz = D_1F800004->surface - v.vz;
                break;
            case 8:
                v.vy = D_1F800004->surface - v.vy;
                break;
            }
            D_1F800004->actor2->look.vx = v.vx;
            D_1F800004->actor2->look.vy = v.vy;
            D_1F800004->actor2->look.vz = v.vz;
            actorStartLook(D_1F800004->actor2, (MATRIX *)D_1F800004, D_1F800004->headEase);
        }
    }
    D_1F800004->pc += 4;
}

/* Command FE 57: ... of an object. */
void func_800CB2A0(void) {
    VECTOR v;
    s32 i, angle;

    i = func_800C6BA4(4);
    if (i != 0xFF && !(D_800E2508.objects[i].w38 & 0x4000)) {
        angle = (D_800E2508.objects[i].hFC + 0x400) & 0xFFF;
        v.vx = (func_80025114(angle) << 12) >> 12;
        v.vy = func_800B5C54(1, D_800E14B8[D_1F800004->pc + 3], 0x80);
        v.vz = -(func_80025044(angle) << 12) >> 12;
        D_800E2508.objects[i].actor->look.vx = v.vx;
        D_800E2508.objects[i].actor->look.vy = v.vy;
        D_800E2508.objects[i].actor->look.vz = v.vz;
        actorStartLook(D_800E2508.objects[i].actor, (MATRIX *)&D_800E2508.objects[i], D_800E2508.objects[i].headEase);
        if (D_800E2508.objects[i].w270.bit.split) {
            switch (D_800E2508.objects[i].surfaceAxis) {
            case 4:
                v.vx = D_800E2508.objects[i].surface - v.vx;
                break;
            case 16:
                v.vz = D_800E2508.objects[i].surface - v.vz;
                break;
            case 8:
                v.vy = D_800E2508.objects[i].surface - v.vy;
                break;
            }
            D_800E2508.objects[i].actor2->look.vx = v.vx;
            D_800E2508.objects[i].actor2->look.vy = v.vy;
            D_800E2508.objects[i].actor2->look.vz = v.vz;
            actorStartLook(D_800E2508.objects[i].actor2, (MATRIX *)&D_800E2508.objects[i], D_800E2508.objects[i].headEase);
        }
    }
    D_1F800004->pc += 5;
}

/* Command FE 54: An object looks at a point: x, z, y. */
void func_800CB53C(void) {
    VECTOR v;
    s32 i;

    i = func_800C6BA4(8);
    if (i != 0xFF && !(D_800E2508.objects[i].w38 & 0x4000)) {
        v.vx = func_800B5C54(1, D_800E14B8[D_1F800004->pc + 7], 0x80);
        v.vy = func_800B5C54(5, D_800E14B8[D_1F800004->pc + 7], 0x20);
        v.vz = func_800B5C54(3, D_800E14B8[D_1F800004->pc + 7], 0x40);
        D_800E2508.objects[i].actor->look.vx = v.vx;
        D_800E2508.objects[i].actor->look.vy = v.vy;
        D_800E2508.objects[i].actor->look.vz = v.vz;
        actorStartLook(D_800E2508.objects[i].actor, (MATRIX *)&D_800E2508.objects[i], D_1F800004->headEase);
        if (D_800E2508.objects[i].w270.bit.split) {
            switch (D_800E2508.objects[i].surfaceAxis) {
            case 4:
                v.vx = D_800E2508.objects[i].surface - v.vx;
                break;
            case 16:
                v.vz = D_800E2508.objects[i].surface - v.vz;
                break;
            case 8:
                v.vy = D_800E2508.objects[i].surface - v.vy;
                break;
            }
            D_800E2508.objects[i].actor2->look.vx = v.vx;
            D_800E2508.objects[i].actor2->look.vy = v.vy;
            D_800E2508.objects[i].actor2->look.vz = v.vz;
            actorStartLook(D_800E2508.objects[i].actor2, (MATRIX *)&D_800E2508.objects[i], D_800E2508.objects[i].headEase);
        }
    }
    D_1F800004->pc += 9;
}

/* Command FE 30: The object looks at a point: x, z, y. */
void func_800CB7EC(void) {
    VECTOR v;

    if (!(D_1F800004->w38 & 0x4000)) {
        v.vx = func_800B5C54(1, D_800E14B8[D_1F800004->pc + 7], 0x80);
        v.vy = func_800B5C54(5, D_800E14B8[D_1F800004->pc + 7], 0x20);
        v.vz = func_800B5C54(3, D_800E14B8[D_1F800004->pc + 7], 0x40);
        D_1F800004->actor->look.vx = v.vx;
        D_1F800004->actor->look.vy = v.vy;
        D_1F800004->actor->look.vz = v.vz;
        actorStartLook(D_1F800004->actor, (MATRIX *)D_1F800004, D_1F800004->headEase);
        if (D_1F800004->w270.bit.split) {
            switch (D_1F800004->surfaceAxis) {
            case 4:
                v.vx = D_1F800004->surface - v.vx;
                break;
            case 16:
                v.vz = D_1F800004->surface - v.vz;
                break;
            case 8:
                v.vy = D_1F800004->surface - v.vy;
                break;
            }
            D_1F800004->actor2->look.vx = v.vx;
            D_1F800004->actor2->look.vy = v.vy;
            D_1F800004->actor2->look.vz = v.vz;
            actorStartLook(D_1F800004->actor2, (MATRIX *)D_1F800004, D_1F800004->headEase);
        }
    }
    D_1F800004->pc += 8;
}

/* Command FE 55: An object, the second one, looks at the first one. */
void func_800CB9E0(void) {
    VECTOR v;
    s32 object, other;

    object = func_800C6BA4(1);
    other = func_800C6BA4(2);
    if (other != 0xFF && object != 0xFF && !(D_800E2508.objects[other].w38 & 0x4000) && !(D_800E2508.objects[object].w38 & 0x4000)) {
        actorGetPointPos(D_800E2508.objects[object].actor, 1, &v);
        D_800E2508.objects[other].actor->look.vx = v.vx;
        D_800E2508.objects[other].actor->look.vy = v.vy;
        D_800E2508.objects[other].actor->look.vz = v.vz;
        actorStartLook(D_800E2508.objects[other].actor, (MATRIX *)&D_800E2508.objects[other], D_800E2508.objects[other].headEase);
        if (D_800E2508.objects[other].w270.bit.split) {
            switch (D_800E2508.objects[other].surfaceAxis) {
            case 4:
                v.vx = D_800E2508.objects[other].surface - v.vx;
                break;
            case 16:
                v.vz = D_800E2508.objects[other].surface - v.vz;
                break;
            case 8:
                v.vy = D_800E2508.objects[other].surface - v.vy;
                break;
            }
            D_800E2508.objects[other].actor2->look.vx = v.vx;
            D_800E2508.objects[other].actor2->look.vy = v.vy;
            D_800E2508.objects[other].actor2->look.vz = v.vz;
            actorStartLook(D_800E2508.objects[other].actor2, (MATRIX *)&D_800E2508.objects[other], D_800E2508.objects[other].headEase);
        }
    }
    D_1F800004->pc += 3;
}

/* Command FE 31: The object looks at another one. */
void func_800CBC68(void) {
    VECTOR v;
    s32 object = func_800C6BA4(1);

    if (object != 0xFF && !(D_1F800004->w38 & 0x4000) && !(D_800E257C[object].w38 & 0x4000)) {
        actorGetPointPos(D_800E257C[object].actor, 1, &v);
        D_1F800004->actor->look.vx = v.vx;
        D_1F800004->actor->look.vy = v.vy;
        D_1F800004->actor->look.vz = v.vz;
        actorStartLook(D_1F800004->actor, (MATRIX *)D_1F800004, D_1F800004->headEase);
        if (D_1F800004->w270.bit.split) {
            switch (D_1F800004->surfaceAxis) {
            case 4:
                v.vx = D_1F800004->surface - v.vx;
                break;
            case 16:
                v.vz = D_1F800004->surface - v.vz;
                break;
            case 8:
                v.vy = D_1F800004->surface - v.vy;
                break;
            }
            D_1F800004->actor2->look.vx = v.vx;
            D_1F800004->actor2->look.vy = v.vy;
            D_1F800004->actor2->look.vz = v.vz;
            actorStartLook(D_1F800004->actor2, (MATRIX *)D_1F800004, D_1F800004->headEase);
        }
    }
    D_1F800004->pc += 2;
}

/* Command FE 32: The object looks straight ahead again. */
void func_800CBE44(void) {
    FieldObject *p = D_1F800004;

    if (!(p->w38 & 0x4000)) {
        actorStopLook(p->actor, &p->m);
        if (D_1F800004->w270.bit.split) {
            actorStopLook(D_1F800004->actor2, (MATRIX *)D_1F800004);
        }
    }
    D_1F800004->pc += 1;
}

/* Command FE 70: The object that the next battle starts at. */
void func_800CBED0(void) {
    s32 object = func_800C6BA4(1);

    if (object != 0xFF) {
        D_800E3A50.fighter = object;
    }
    D_1F800004->pc += 2;
}

/* Command FE 56: ... another object. */
void func_800CBF20(void) {
    s32 i = func_800C6BA4(1);

    if (i != 0xFF) {
        if (!(D_800E2508.objects[i].w38 & 0x4000)) {
            actorStopLook(D_800E2508.objects[i].actor, (MATRIX *)&D_800E2508.objects[i]);
            if (D_800E2508.objects[i].w270.bit.split) {
                actorStopLook(D_800E2508.objects[i].actor2, (MATRIX *)&D_800E2508.objects[i]);
            }
        }
    }
    D_1F800004->pc += 2;
}

/* All HP for one of the party. */
void func_800CBFE8(s32 slot) {
    s32 character = D_8007E6C0[slot];

    if (character != 0xFF) {
        D_8006EBC8.chars[character].hB8 = D_8006EBC8.chars[character].h16;
    }
}

/* Command FE 36: All HP: 0xF9: for everybody, 0xFA: for the party, 0xFD, 0xFE, 0xFF: for the first, second, third of it, below 0x2C: for a character. */
void func_800CC038(void) {
    s32 who = func_800B5C1C(1);
    s32 i;

    switch (who) {
    case 0xF9: {
        u32 a = D_8006EBC8.recruited[0];
        u32 b = D_8006EBC8.recruited[1];

        for (i = 0; i < 0x20; i++) {
            if (a & 1) {
                D_8006EBC8.chars[i].hB8 = D_8006EBC8.chars[i].h16;
            }
            if ((b & 1) && i + 0x20 < 0x2C) {
                D_8006EBC8.chars[i + 0x20].hB8 = D_8006EBC8.chars[i + 0x20].h16;
            }
            a >>= 1;
            b >>= 1;
        }
        break;
    }
    case 0xFA:
        for (i = 0; i < 3; i++) {
            func_800CBFE8(i);
        }
        break;
    case 0xFD:
        func_800CBFE8(0);
        break;
    case 0xFE:
        func_800CBFE8(1);
        break;
    case 0xFF:
        func_800CBFE8(2);
        break;
    default:
        if (who < 0x2C) {
            D_8006EBC8.chars[who].hB8 = D_8006EBC8.chars[who].h16;
        }
        break;
    }
    D_1F800004->pc += 3;
}

/* Give ailments to one of the party. */
void func_800CC1B0(s32 slot, s32 ailments) {
    s32 character = D_8007E6C0[slot];

    if (character != 0xFF) {
        D_8006EBC8.chars[character].wB0 |= ailments;
    }
}

/* Take ailments (the low 8 bits) from one of the party. */
void func_800CC204(s32 slot, s32 ailments) {
    s32 character = D_8007E6C0[slot];

    if (character != 0xFF) {
        D_8006EBC8.chars[character].wB0 &= (ailments ^ 0xFF) | ~0xFF;
    }
}

__asm__(".section .rodata\n.align 3\n.section .text"); /* as above, for this and the next one */

/* Command FE 3D: Give ailments: to whom (as in FE 36), which. */
void func_800CC260(void) {
    s32 who = func_800B5C1C(1);
    s32 ailments = func_800B5C1C(3);
    s32 i;

    switch (who) {
    case 0xF9: {
        u32 a = D_8006EBC8.recruited[0];
        u32 b = D_8006EBC8.recruited[1];

        for (i = 0; i < 0x20; i++) {
            if (a & 1) {
                D_8006EBC8.chars[i].wB0 |= ailments;
            }
            if ((b & 1) && i + 0x20 < 0x2C) {
                D_8006EBC8.chars[i + 0x20].wB0 |= ailments;
            }
            a >>= 1;
            b >>= 1;
        }
        break;
    }
    case 0xFA:
        for (i = 0; i < 3; i++) {
            func_800CC1B0(i, ailments);
        }
        break;
    case 0xFD:
        func_800CC1B0(0, ailments);
        break;
    case 0xFE:
        func_800CC1B0(1, ailments);
        break;
    case 0xFF:
        func_800CC1B0(2, ailments);
        break;
    default:
        if (who < 0x2C) {
            D_8006EBC8.chars[who].wB0 |= ailments;
        }
        break;
    }
    D_1F800004->pc += 5;
}

__asm__(".section .rodata\n.align 3\n.section .text");

/* Command FE 3E: Take ailments away: from whom, which. */
void func_800CC3F0(void) {
    s32 who = func_800B5C1C(1);
    s32 ailments = func_800B5C1C(3);
    s32 i;

    switch (who) {
    case 0xF9: {
        u32 a = D_8006EBC8.recruited[0];
        u32 b = D_8006EBC8.recruited[1];

        for (i = 0; i < 0x20; i++) {
            if (a & 1) {
                D_8006EBC8.chars[i].wB0 &= (ailments ^ 0xFF) | ~0xFF;
            }
            if ((b & 1) && i + 0x20 < 0x2C) {
                D_8006EBC8.chars[i + 0x20].wB0 &= (ailments ^ 0xFF) | ~0xFF;
            }
            a >>= 1;
            b >>= 1;
        }
        break;
    }
    case 0xFA:
        for (i = 0; i < 3; i++) {
            func_800CC204(i, ailments);
        }
        break;
    case 0xFD:
        func_800CC204(0, ailments);
        break;
    case 0xFE:
        func_800CC204(1, ailments);
        break;
    case 0xFF:
        func_800CC204(2, ailments);
        break;
    default:
        if (who < 0x2C) {
            D_8006EBC8.chars[who].wB0 &= (ailments ^ 0xFF) | ~0xFF;
        }
        break;
    }
    D_1F800004->pc += 5;
}

/* Command FE 37: variable = HP of a character. */
void func_800CC594(void) {
    s32 character = func_800BAA90(func_800B5C1C(3));

    if (character != 0xFF) {
        func_800B5B98(func_800B5BEC(1), D_8006EBC8.chars[character].hB8);
    } else {
        func_800B5B98(func_800B5BEC(1), 0);
    }
    D_1F800004->pc += 5;
}

/* Command FE 38: HP of a character: at least 1, not above the maximum. */
void func_800CC638(void) {
    s32 character = func_800BAA90(func_800B5C1C(3));

    if (character != 0xFF) {
        s32 hp = func_800B5C54(1, D_800E14B8[D_1F800004->pc + 5], 0x80);

        if (hp <= 0) {
            hp = 1;
        }
        if (D_8006EBC8.chars[character].h16 < hp) {
            hp = D_8006EBC8.chars[character].h16;
        }
        D_8006EBC8.chars[character].hB8 = hp;
    }
    D_1F800004->pc += 6;
}

/* Command FE 39: More HP for a character. */
void func_800CC6FC(void) {
    s32 character = func_800BAA90(func_800B5C1C(3));

    if (character != 0xFF) {
        s32 hp = func_800B5C54(1, D_800E14B8[D_1F800004->pc + 5], 0x80) + D_8006EBC8.chars[character].hB8;

        if (D_8006EBC8.chars[character].h16 < hp) {
            hp = D_8006EBC8.chars[character].h16;
        }
        D_8006EBC8.chars[character].hB8 = hp;
    }
    D_1F800004->pc += 6;
}

/* Command FE 3A: Less HP for a character, at least 1 is left; twice as much with burns (8). */
void func_800CC7B8(void) {
    s32 character = func_800BAA90(func_800B5C1C(3));
    s32 hp;

    if (character != 0xFF) {
        if (((s32)D_8006EBC8.chars[character].wA8 | D_8006EBC8.chars[character].wB0) & 8) {
            hp = D_8006EBC8.chars[character].hB8 - func_800B5C54(1, D_800E14B8[D_1F800004->pc + 5], 0x80) * 2;
        } else {
            hp = D_8006EBC8.chars[character].hB8 - func_800B5C54(1, D_800E14B8[D_1F800004->pc + 5], 0x80);
        }
        if (hp <= 0) {
            hp = 1;
        }
        D_8006EBC8.chars[character].hB8 = hp;
    }
    D_1F800004->pc += 6;
}

/* Command FE 3B: variable = ailments of a character. */
void func_800CC8DC(void) {
    s32 character = func_800BAA90(func_800B5C1C(3));

    if (character != 0xFF) {
        func_800B5B98(func_800B5BEC(1), (D_8006EBC8.chars[character].wA8 | (s32)D_8006EBC8.chars[character].wB0) & 0xFF);
    }
    D_1F800004->pc += 5;
}

/* Command FE 64: Object bit 10 of w274: actorSetFlags(actor, 0x100). */
void func_800CC974(void) {
    s32 object = func_800C6BA4(2);

    if (object != 0xFF) {
        D_800E257C[object].w274.bit.b10 = D_800E14B8[D_1F800004->pc + 1];
    }
    D_1F800004->pc += 3;
}

/* Command FE 63: Set D_8007257C, when nothing is being loaded. */
void func_800CCA14(void) {
    if (func_800BDC54() == -1) {
        D_800E6480 = 1;
        D_1F800004->pc--;
    } else {
        D_8007257C = 1;
        D_1F800004->pc++;
    }
}

/* Command FE 62: How slowly the head of an object turns. */
void func_800CCA80(void) {
    s32 object = func_800C6BA4(1);

    if (object != 0xFF) {
        D_800E257C[object].headEase = func_800B5C1C(2);
    }
    D_1F800004->pc += 4;
}

/* Command FE 3C: How slowly the head turns. */
void func_800CCAFC(void) {
    s16 v = func_800B5C1C(1);

    D_1F800004->headEase = v;
    D_1F800004->pc += 3;
}

/* Command FE 2F: A new game: the save data and all variables as at the start, but variable 0x34 stays. */
void func_800CCB38(void) {
    u16 kept = D_800E57A0[0x1A];
    s32 i, v;

    func_80019FE4();
    func_800221E0();
    D_8007E6E8 = 8;
    func_800B5B98(6, 8);
    func_8001B5A0();
    for (i = 0x1E7; i >= 0; i--) {
        D_800E57A0[i] = 0;
    }
    for (i = 0; i < 0x200; i++) {
        D_800E57A0[i + 0x200] = 0;
    }
    D_800E57A0[0x1A] = kept;
    D_8006EBC8.h2310[0x1A] = kept;
    v = D_8006B47A - 1;
    D_800E57A0[0x21] = v;
    D_8006EBC8.h2310[0x21] = v;
    D_1F800004->pc += 1;
}

/* Command FE 3F: A new game begins. After the end of an old one the things of that one stay. */
void func_800CCC18(void) {
    if (D_8006EBC8.h2310[0x3F] == 0) {
        func_8001A06C();
        func_8001B53C();
        D_8006EBC8.h37C4 = 0x203;
    } else {
        func_8001B53C();
        D_8006EBC8.w2710[1] |= 0x30000000;
    }
    D_1F800004->pc += 1;
}

/* Command FE 41: 1: the steps of the whole party are heard. */
void func_800CCC9C(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (D_800724F0[i] != 0xFF) {
            D_800E2508.objects[D_800724F0[i]].w270.bit.hasSteps = D_800E14B8[D_1F800004->pc + 1];
        }
    }
    D_1F800004->pc += 2;
}

/* Command FE 5C: The sound of the steps of an object: which of the two, sound (0xFF: from the ground). (Its bit is set in the object that runs this, not in the other one: probably a mistake.) */
void func_800CCD48(void) {
    s32 object = func_800C6BA4(2);
    s32 sound;

    if (object != 0xFF) {
        sound = func_800B5C1C(3);
        D_800E257C[object].stepSounds[D_800E14B8[D_1F800004->pc + 1]] = sound;
        if (sound == 0xFF) {
            D_1F800004->w270.w &= ~0x1000000;
        } else {
            D_1F800004->w270.w |= 0x1000000;
        }
    }
    D_1F800004->pc += 5;
}

/* Command FE 40: The steps of the object are heard: like those of which character. Not for the party. */
void func_800CCE18(void) {
    if (!(D_1F800004->w38 & 0x400000)) {
        D_1F800004->character = func_800B5C1C(1);
        D_1F800004->w270.w |= 0x1000000;
    }
    D_1F800004->pc += 3;
}

/* Command FE 43: The volume of the sound that comes from the object: volume, frames. */
void func_800CCE8C(void) {
    s32 volume = func_800B5C1C(1);
    s32 frames = func_800B5C1C(3);

    func_800AB328(D_800E6474, volume, frames);
    D_1F800004->pc += 5;
}

/* Command FE 42: 1: a reset with the controller is possible. */
void func_800CCEEC(void) {
    D_800E3A50.bits.bit.softReset = D_800E14B8[D_1F800004->pc + 1];
    D_1F800004->pc += 2;
}

/* Command FE 4D: 1: the controller may shake. */
void func_800CCF40(void) {
    D_8006B43D = D_800E14B8[D_1F800004->pc + 1];
    D_1F800004->pc += 2;
}

/* How often an element in a grid can be used: write it. */
void func_800CCF78(s32 place, s32 character, s32 uses) {
    if (!(place & 1)) {
        D_8006EBC8.b3374[(place >> 1) + character * 22] = uses | (D_8006EBC8.b3374[(place >> 1) + character * 22] & 0xF0);
    } else {
        D_8006EBC8.b3374[(place >> 1) + character * 22] = (D_8006EBC8.b3374[(place >> 1) + character * 22] & 0xF) | (uses << 4);
    }
}

/* ... read it. */
s32 func_800CD004(s32 place, s32 character) {
    if (!(place & 1)) {
        return D_8006EBC8.b3374[(place >> 1) + character * 22] & 0xF;
    }
    return D_8006EBC8.b3374[(place >> 1) + character * 22] >> 4;
}

/* Take all elements out of a grid, back to the others. */
void func_800CD074(s32 character) {
    s32 i;

    for (i = 0; i < 0x30; i++) {
        if ((D_8006EBC8.chars[character].h40[i] & 0x1FF) < 0x80) {
            u8 uses = func_800CD004(i, character);

            func_800BB3EC(D_8006EBC8.chars[character].h40[i] & 0x1FF, uses, 1);
            D_8006EBC8.chars[character].h40[i] &= 0xC000;
            func_800CCF78(i, character, 0);
        }
    }
}

/* Command FE 6F: 0: Serge alone is left: the elements and armor of all go back, who was there is remembered. 1: all are there again. */
void func_800CD138(void) {
    s32 i, j;

    if (D_800E14B8[D_1F800004->pc + 1] == 0) {
        u32 a, b;

        for (i = 0; i < 0x2C; i++) {
            if ((u32)D_8006EBC8.recruited[i >> 5] & (1 << (i & 0x1F))) {
                func_800CD074(i);
                for (j = 0; j < 3; j++) {
                    if (D_8006EBC8.chars[i].h24[j] != 0) {
                        func_800BB614(D_8006EBC8.chars[i].h24[j]);
                        D_8006EBC8.chars[i].h24[j] = 0;
                    }
                }
            }
        }
        a = D_8006EBC8.recruited[0];
        b = D_8006EBC8.recruited[1];
        D_8006EBC8.recruited[0] = 1;
        D_8006EBC8.recruited[1] = 0;
        D_8006EBC8.w3794[1] = 0;
        D_8006EBC8.gone[0] = 0;
        D_8006EBC8.gone[1] = 0;
        D_8006EBC8.w3794[0] = 1;
        D_8006EBC8.w37BC[0] = a;
        D_8006EBC8.w37BC[1] = b;
    } else {
        D_8006EBC8.recruited[0] |= D_8006EBC8.w37BC[0];
        D_8006EBC8.recruited[1] |= D_8006EBC8.w37BC[1];
    }
    D_1F800004->pc += 2;
}

/* Command FE 6B: 1: Serge's name stays although he looks different. */
void func_800CD2A4(void) {
    D_800E3A50.bits.bit.ownName = D_800E14B8[D_1F800004->pc + 1];
    D_1F800004->pc += 2;
}

/* Command FE 6E: variable = song that plays. */
void func_800CD2FC(void) {
    func_800B5B98(func_800B5BEC(1), D_8007E774);
    D_1F800004->pc += 3;
}

/* Command FE 83: Clear bit 0x20 of variable 0x3D2. */
void func_800CD348(void) {
    D_8006EBC8.h2310[0x1E9] &= ~0x20;
    D_800E57A0[0x1E9] &= ~0x20;
    D_1F800004->pc++;
}

/* Command FE 82: variable = level stars. */
void func_800CD38C(void) {
    func_800B5B98(func_800B5BEC(1), D_8006EBC8.h30AC);
    D_1F800004->pc += 3;
}

/* Command FE 6D: All level stars can be used for summons again. */
void func_800CD3D8(void) {
    D_8006EBC8.h30AE = D_8006EBC8.h30AC;
    D_1F800004->pc++;
}

/* Command FE 6C: 1: Serge's face stays although he looks different. */
void func_800CD404(void) {
    D_800E3A50.bits.bit.ownFace = D_800E14B8[D_1F800004->pc + 1];
    D_1F800004->pc += 2;
}

/* Command FE 44: Wait until the drawing is done. */
void func_800CD45C(void) {
    DrawSync(0);
    D_1F800004->pc++;
}

/* Command FE 46: Where the object is in the hand of the one that carries it: x, z, y. */
void func_800CD498(void) {
    D_1F800004->handPos.vx = func_800B5C54(1, D_800E14B8[D_1F800004->pc + 7], 0x80);
    D_1F800004->handPos.vy = func_800B5C54(5, D_800E14B8[D_1F800004->pc + 7], 0x20);
    D_1F800004->handPos.vz = func_800B5C54(3, D_800E14B8[D_1F800004->pc + 7], 0x40);
    D_1F800004->pc += 8;
}

/* Command FE 47: ... its angles. */
void func_800CD544(void) {
    D_1F800004->handRot.vx = func_800B5C54(1, D_800E14B8[D_1F800004->pc + 7], 0x80);
    D_1F800004->handRot.vy = func_800B5C54(5, D_800E14B8[D_1F800004->pc + 7], 0x20);
    D_1F800004->handRot.vz = func_800B5C54(3, D_800E14B8[D_1F800004->pc + 7], 0x40);
    D_1F800004->pc += 8;
}

/* Command FE 48: variables = place of a bone: object, bone, x, z, y. */
void func_800CD5F0(void) {
    VECTOR v;
    s32 object = func_800C6BA4(1);

    if (object != 0xFF) {
        actorGetPointPos(D_800E257C[object].actor, func_800B5C1C(2), &v);
        func_800B5B98(func_800B5BEC(4), v.vx);
        func_800B5B98(func_800B5BEC(6), v.vz);
        func_800B5B98(func_800B5BEC(8), v.vy);
    } else {
        func_800B5B98(func_800B5BEC(4), 0);
        func_800B5B98(func_800B5BEC(6), 0);
        func_800B5B98(func_800B5BEC(8), 0);
    }
    D_1F800004->pc += 10;
}

/* Command FE 50: The area looks as it was left: the objects of FE 4F and the picture are where they were. */
void func_800CD6F4(void) {
    D_800E6418 = 0;
    D_800E39E4[0] = func_800B5B34(0x330);
    D_800E39E4[1] = func_800B5B34(0x332);
    D_1F800004->pc++;
}

/* Command FE 4F: The place of an object is remembered: object, which of 8. */
void func_800CD754(void) {
    s32 object = func_800C6BA4(1);

    if (object != 0xFF) {
        D_800E3A50.watched[func_800B5C1C(2) & 7] = object;
    }
    D_1F800004->pc += 4;
}

/* Command FE 4C: This object is the leader now. */
void func_800CD7C4(void) {
    s32 object = func_800C6BA4(1);
    s32 i;

    if (object != 0xFF) {
        for (i = 0; i < D_800E2508.nobjects; i++) {
            D_800E2508.objects[i].w38 &= ~1;
        }
        D_800E3A50.leader = object;
        ((FieldObject *)(object * sizeof(FieldObject) + (s32)D_800E257C))->w38 |= 1; /* FAKE: D_800E257C[object] */
    }
    D_1F800004->pc += 2;
}

/* Command FE 4B: Object bit 0x100000 of w38. */
void func_800CD898(void) {
    FieldObject *c = D_1F800004;

    if (D_800E14B8[c->pc + 1] == 0) {
        c->w38 &= ~0x100000;
    } else {
        c->w38 |= 0x100000;
    }
    D_1F800004->pc += 2;
}

/* Command FE 52: This character goes to the first place of the party. */
void func_800CD908(void) {
    s32 character = func_800B5C1C(1);
    s32 i, t;

    for (i = 0; i < 3; i++) {
        if (D_8007E6C0[i] == character) {
            break;
        }
    }
    if ((u32)(i - 1) < 2) {
        func_800C08F4(i);
        func_800C08F4(0);
        func_800C0A78(i, 0);
        func_800C08AC(0);
        func_800C08AC(i);
        t = D_8007E6C0[0];
        D_8007E6C0[0] = D_8007E6C0[i];
        D_8007E6C0[i] = t;
    }
    D_1F800004->pc += 3;
}

/* Command FE 6A: Turn the angles that decide if a speaker looks left or right. */
void func_800CD9E0(void) {
    D_800E3A50.h6CA = func_800B5C1C(1);
    D_1F800004->pc += 3;
}

/* Command FE 69: 0: put Kid's elements away (into the variables 0x334 and 0x394), 1: give them back to the others. A mistake of the original: how often they can be used is stored as 4 bits, two in a variable, but looked up at i and not at i / 2. */
void func_800CDA20(void) {
    s32 i;
    u16 element;
    s32 uses;

    if (D_800E14B8[D_1F800004->pc + 1] == 0) {
        for (i = 0; i < 0x18; i++) {
            D_8006EBC8.h2310[0x1CA + i] = D_800E57A0[0x1CA + i] = 0;
            D_8006EBC8.h2310[0x19A + i] = D_800E57A0[0x19A + i] = 0;
        }
        for (i = 0; i < 0x30; i++) {
            element = D_8006EBC8.chars[1].h40[i] & 0x1FF;
            if (element < 0x80) {
                D_800E57A0[0x19A + i] = element;
                D_8006EBC8.h2310[0x19A + i] = element;
                D_8006EBC8.chars[1].h40[i] &= 0xC000;
                uses = func_800CD004(i, 1);
                func_800CCF78(i, 1, 0);
                if (!(i & 1)) {
                    D_8006EBC8.h2310[0x1CA + (i >> 1)] = D_800E57A0[0x1CA + (i >> 1)] |= uses & 0xFF;
                } else {
                    D_8006EBC8.h2310[0x1CA + (i >> 1)] = D_800E57A0[0x1CA + (i >> 1)] |= (uses & 0xFF) << 4;
                }
            }
        }
    } else {
        for (i = 0; i < 0x30; i++) {
            func_800BB3EC(D_8006EBC8.h2310[0x19A + i], (D_8006EBC8.h2310[0x1CA + i] >> ((i & 1) << 2)) & 0xF, 1);
            D_8006EBC8.h2310[0x19A + i] = 0;
            D_800E57A0[0x19A + i] = 0;
        }
        for (i = 0; i < 0x18; i++) {
            D_800E57A0[0x1CA + i] = D_8006EBC8.h2310[0x1CA + i] = 0;
        }
    }
    D_1F800004->pc += 2;
}

/* Not now (1)? Something is being loaded or a window is open; then the command is tried again. */
s32 func_800CDC78(void) {
    D_800E6480 = 1;
    if (func_800BDC54() == -1 || func_800CF354() != 0) {
        D_1F800004->pc--;
        return 1;
    }
    return 0;
}

/* Command FE 4A: Give a character a name. */
void func_800CDCDC(void) {
    if (func_800CDC78() == 0) {
        D_800E21E8 = func_800B5C1C(1);
        D_800E41D3 = 1;
        func_800A8A30(0x1);
        D_1F800004->pc += 3;
    }
}

/* Command FE 5E: The element shop: which. */
void func_800CDD44(void) {
    if (func_800CDC78() == 0) {
        D_800E21EC = func_800B5C1C(1);
        D_800E41D9 = 1;
        func_800A8A30(0xBD);
        D_1F800004->pc += 3;
    }
}

/* Command FE 67: The trader: which. */
void func_800CDDAC(void) {
    if (func_800CDC78() == 0) {
        D_800E21EC = func_800B5C1C(1);
        D_800E5049 = 1;
        func_800A8A30(0xBD);
        D_1F800004->pc += 3;
    }
}

/* Command FE 68: The smith: which. */
void func_800CDE14(void) {
    if (func_800CDC78() == 0) {
        D_800E21EC = func_800B5C1C(1);
        D_800E5460 = 1;
        func_800A8A30(0xBD);
        D_1F800004->pc += 3;
    }
}

/* Command FE 72: The menu. */
void func_800CDE7C(void) {
    if (func_800CDC78() == 0) {
        D_800E39E0 = 1;
        func_800A8A30(3);
        D_1F800004->pc++;
    }
}

/* Command FE 85: After the end: all equipment and elements go back, then the game can be saved. */
void func_800CDED0(void) {
    s32 i, j;

    if (func_800CDC78() == 0) {
        for (i = 0; i < 0x2C; i++) {
            if (((u32)D_8006EBC8.recruited[i >> 5] | D_8006EBC8.w37BC[i >> 5]) & (1 << (i & 0x1F))) {
                func_800CD074(i);
                if (D_8006EBC8.chars[i].h20 != 0) {
                    func_800BB614(D_8006EBC8.chars[i].h20);
                    D_8006EBC8.chars[i].h20 = 0;
                }
                if (D_8006EBC8.chars[i].h22 != 0) {
                    func_800BB614(D_8006EBC8.chars[i].h22);
                    D_8006EBC8.chars[i].h22 = 0;
                }
                for (j = 0; j < 3; j++) {
                    if (D_8006EBC8.chars[i].h24[j] != 0) {
                        func_800BB614(D_8006EBC8.chars[i].h24[j]);
                        D_8006EBC8.chars[i].h24[j] = 0;
                    }
                }
            }
        }
        D_800E57A0[0x3F] = 3;
        D_8006EBC8.h2310[0x3F] = 3;
        func_800A8A30(3);
        {
            FieldObject *c = D_1F800004;
            s32 pc = c->pc;

            D_800E3A1A = 1;
            c->pc = pc + 1;
        }
    }
}

/* Command FE 84: New Game+: keep the save data and choose a saved game. */
void func_800CE030(void) {
    if (func_800CDC78() == 0) {
        SaveData *p;
        FieldObject *c;
        s32 t;

        D_800E39E1 = 1;
        p = func_8003CD38(0x37D0, 0);
        D_800E4184 = p;
        *p = D_8006EBC8;
        func_800A8A30(3);
        c = D_1F800004;
        t = c->pc;
        D_800E41D2 = 1;
        c->pc = t + 1;
    }
}

/* Command FE 59: The start screen. */
void func_800CE0D8(void) {
    if (func_800CDC78() == 0) {
        func_800A8A30(3);
        D_800E41A4 = 1;
        D_1F800004->pc++;
    }
}

/* Command FE 4E: 1: the leader always runs. */
void func_800CE128(void) {
    D_800E3A50.bits.bit.alwaysRuns = D_800E14B8[D_1F800004->pc + 1];
    D_1F800004->pc += 2;
}

/* Command FE 5F: 1: never leave out the motions of the object. */
void func_800CE180(void) {
    D_1F800004->w274.bit.everyFrame = D_800E14B8[D_1F800004->pc + 1];
    D_1F800004->pc += 2;
}

/* Command FE 5D: 0: set the bit of a character in w3794, 1: clear it. */
void func_800CE1C8(void) {
    if (D_800E14B8[D_1F800004->pc + 1] == 0) {
        func_800B9614(func_800B5C1C(2));
    } else {
        func_800B9654(func_800B5C1C(2));
    }
    D_1F800004->pc += 4;
}

/* Command FE 60: 0: a character is gone for now, 1: is there again. */
void func_800CE250(void) {
    if (D_800E14B8[D_1F800004->pc + 1] == 0) {
        func_800B9590(func_800B5C1C(2));
    } else {
        func_800B95D0(func_800B5C1C(2));
    }
    D_1F800004->pc += 4;
}

/* Command FE 61: Wait until the menu, shop and so on are over. */
void func_800CE2D8(void) {
    if (D_800E61F0 == 0 && D_800E3A00 == 0 && D_800E41D3 == 0 && D_800E41D9 == 0 && D_800E5049 == 0 && D_800E39E0 == 0 && D_800E3A1A == 0 && D_800E5460 == 0 && D_800E41A4 == 0 && D_800E41D2 == 0) {
        D_1F800004->pc += 1;
    } else {
        D_800E6480 = 1;
        D_1F800004->pc -= 1;
    }
}

/* Command FE 66: The trail begins anew here. */
void func_800CE3DC(void) {
    s32 i;

    if (D_800724F0[0] != 0xFF) {
        for (i = 0; i < 0x80; i++) {
            func_800B569C(D_800E3A50.leader, 0);
        }
    }
    if (D_800724F0[1] != 0xFF) {
        for (i = 0; i < 0x80; i++) {
            func_800B569C(D_800724F0[1], 1);
        }
    }
    D_1F800004->pc += 1;
}

/* How many bits are set in both? */
s32 func_800CE48C(s32 bits, s32 mask) {
    s32 n = 0;
    u16 x = bits & mask;
    s32 i;

    for (i = 15; i >= 0; i--) {
        if (x & 1) {
            n++;
        }
        x >>= 1;
    }
    return n;
}

/* Command FE 7D: Take elements, armor and accessories from a character. */
void func_800CE4BC(void) {
    s32 character = func_800B5C1C(1);
    s32 i;

    func_800CD074(character);
    for (i = 0; i < 3; i++) {
        if (D_8006EBC8.chars[character].h24[i] != 0) {
            func_800BB614(D_8006EBC8.chars[character].h24[i]);
            D_8006EBC8.chars[character].h24[i] = 0;
        }
    }
    D_1F800004->pc += 3;
}

/* Command FE 7C: Give a character another weapon. */
void func_800CE570(void) {
    s32 weapon = func_800B5C1C(3);

    func_800BB58C(D_8006EBC8.chars[func_800B5C1C(1)].h20, 1);
    D_8006EBC8.chars[func_800B5C1C(1)].h20 = weapon;
    D_1F800004->pc += 5;
}

/* Put an element into the last place of a level; what is there goes back to the others. */
void func_800CE610(s32 level) {
    s32 i, place;
    s32 character = func_800B5C1C(1);
    s32 old;

    i = 0;
    place = 0;
    for (; i < level; i++) {
        if (i == level - 1) {
            place += func_800CE48C(D_8006EBC8.chars[character].h30[i], 0xFF);
        } else {
            place += func_800CE48C(D_8006EBC8.chars[character].h30[i], 0xFFFF);
        }
    }
    place--;
    old = D_8006EBC8.chars[character].h40[place] & 0x1FF;
    if (old != 0 && old < 0x80) {
        func_800BB3EC(old, 1, 1);
    }
    D_8006EBC8.chars[character].h40[place] = (func_800B5C1C(3) - 0x200) | (D_8006EBC8.chars[character].h40[place] & 0xC000);
    D_1F800004->pc += 5;
}

/* Command FE 73: An element at the end of level 7: character, element. */
void func_800CE774(void) {
    func_800CE610(7);
}

/* Command FE 74: ... of level 5. */
void func_800CE794(void) {
    func_800CE610(5);
}

/* Command FE 79: ... of level 3. */
void func_800CE7B4(void) {
    func_800CE610(3);
}

/* Command FE 65: 0: another disc is needed: which. Else: wait until it is there. */
void func_800CE7D4(void) {
    FieldObject *c = D_1F800004;
    s32 pc = c->pc;

    D_800E6480 = 1;
    if (D_800E14B8[pc + 1] == 0) {
        D_800E491A = 1;
        func_800B5B98(0x42, func_800B5C1C(2));
        D_1F800004->pc += 4;
    } else {
        c->pc = D_800E491A ? pc - 1 : pc + 2;
    }
}

/* Command FE 77: The buttons that work. */
void func_800CE870(void) {
    D_800E3A50.buttons = func_800B5BEC(1);
    D_1F800004->pc += 3;
}

/* Command FE 76: variable = place in the song. */
void func_800CE8B0(void) {
    s32 variable = func_800B5BEC(1) & 0xFFFF;

    func_800B5B98(variable, func_800BC4E4());
    D_1F800004->pc += 3;
}

/* Command FE 7B: The color of Serge. */
void func_800CE904(void) {
    s32 element = func_800B5C1C(1);

    D_8006EBC8.chars[0].element = (D_8006EBC8.chars[0].element & 7) | (1 << (element + 3));
    D_1F800004->pc += 3;
}

/* Command E9: If picture n for the windows has been found; else go on at another place. */
void func_800CE960(void) {
    s32 n = func_800B5C1C(1);

    if ((D_8006EBC8.h37C4 >> n) & 1) {
        D_1F800004->pc += 5;
    } else {
        D_1F800004->pc = func_800B5BEC(3);
    }
}

/* Command FE 7A: Picture n for the windows has been found. */
void func_800CE9C8(void) {
    s32 n = func_800B5C1C(1);

    D_8006EBC8.h37C4 |= 1 << n;
    D_1F800004->pc += 3;
}

/* Command FE 75: Choose three monsters: which row. */
void func_800CEA1C(void) {
    if (func_800BDC54() == -1) {
        D_1F800004->pc--;
    } else {
        FieldObject *c;
        s32 t;

        D_800724E5 = func_800B5C1C(1);
        c = D_1F800004;
        t = c->pc;
        D_800E3A00 = 1;
        c->pc = t + 3;
    }
    D_800E6480 = 1;
}

/* Command FE 5B: Choose the party. */
void func_800CEA9C(void) {
    if (func_800BDC54() == -1) {
        D_1F800004->pc--;
    } else {
        D_800E61F0 = 1;
        D_1F800004->pc++;
    }
    D_800E6480 = 1;
}

/* Command FE 71: 1: Kid has another face (0x5B). */
void func_800CEB08(void) {
    D_800E3A50.bits.bit.otherFace = D_800E14B8[D_1F800004->pc + 1];
    D_1F800004->pc += 2;
}

/* Command FE 5A: 1: the light of the object does not depend on the floor. */
void func_800CEB60(void) {
    D_1F800004->w270.bit.ownLight = D_800E14B8[D_1F800004->pc + 1];
    D_1F800004->pc += 2;
}

/* Command FE 58: 0, 1: clear, set object bit 30. Else: set it, and the low byte of w274. */
void func_800CEBA8(void) {
    FieldObject *c = D_1F800004;

    switch (D_800E14B8[c->pc + 1]) {
    case 0:
        c->w270.w &= ~0x40000000;
        break;
    case 1:
        c->w270.w |= 0x40000000;
        break;
    default:
        D_1F800004->w270.w |= 0x40000000;
        D_1F800004->w274.b[0] = D_800E14B8[D_1F800004->pc + 1];
        break;
    }
    D_1F800004->pc += 2;
}

/* Command FE 7E: If Mojo still has this name, he is called Mojoy now. */
void func_800CEC5C(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_8006EBC8.names[0x1B].b[i] != D_800E16B0[i]) {
            D_1F800004->pc++;
            return;
        }
    }
    D_8006EBC8.names[0x1B].b[4] = 100;
    D_8006EBC8.names[0x1B].b[5] = 0;
    D_1F800004->pc += 1;
}

/* Command FE: The next byte is the number of another command. */
void func_800CECE4(void) {
    s32 pc = ++D_1F800004->pc;

    D_800E16B8[D_800E14B8[pc]]();
}

/* Run up to n commands of the script of D_1F800004. In the first run (D_800E6478 is 0) there is no limit. */
void func_800CED44(s32 n) {
    s32 i;

    D_800E6480 = 0;
    D_800E6470 = n;
    func_800BD9F0();
    for (i = 0; i < D_800E6470; i++) {
        FieldObject *c = D_1F800004;
        u8 *p = D_800E14B8;

        p += c->pc;
        if (*p == 0) {
            c->scripts[c->slot].priority = 0xF;
            c->scripts[c->slot].entry = 0xFF;
            return;
        }
        D_800E18D0[*p]();
        if (D_800E6478 == 0) {
            i = 0;
            D_800E6470 = 0xFFFF;
        } else if (i >= 0x41) {
            return;
        }
        if (D_800E6480 == 1 && D_800E6478 == 1) {
            return;
        }
    }
}

/* A variable (0x1A, 0x1C ...) as text. The second argument chooses one of two kinds of digits. */
u8 *func_800CEE8C(s32 n, s32 b) {
    s32 x = func_800B5B34(n * 2 + 0x1A);
    s32 add, c, i, j;

    func_800CF664(x, D_800E1D10[n + b]);
    if (b == 0) {
        add = 0xD0;
        c = 0xF6;
    } else {
        add = 0x28;
        c = 0x23;
    }
    j = 0;
    for (i = 0; i < 4; i++) {
        if (D_800E1D10[n + b][i + 1] != 0) {
            break;
        }
        j++;
    }
    for (i = 0; i < 5; i++) {
        D_800E1D10[n + b][i + 1] += add;
    }
    if (x < 0) {
        D_800E1D10[n + b][j] = c;
        return &D_800E1D10[n + b][j];
    }
    return &D_800E1D10[n + b][j + 1];
}

/* Draw the hand of the player (or the arrow). */
void func_800CEFC4(s32 x, s32 y, u32 *ot, s32 buffer, s32 frame, s32 arrow) {
    POLY_FT4 *p = &D_800E6510[buffer + arrow];

    p->x0 = x;
    p->y0 = y;
    p->x1 = x + 16;
    p->y1 = y;
    p->x2 = x;
    p->y2 = y + 16;
    p->x3 = x + 16;
    p->y3 = y + 16;
    p->u0 = frame * 16 + arrow * 32;
    p->v0 = 0x50;
    p->u1 = frame * 16 + 16 + arrow * 32;
    p->v1 = 0x50;
    p->u2 = frame * 16 + arrow * 32;
    p->v2 = 0x60;
    p->u3 = frame * 16 + 16 + arrow * 32;
    p->v3 = 0x60;
    addPrim(ot, p);
}

/* A copy of the colors of the windows where every color is white, for the light parts. */
void func_800CF088(void) {
    u16 *buf = (u16 *)func_8003D8F4(0x200, 0, 2);
    s32 i;

    func_800D6C58(0x100, 0xFD, 0x100, 1, buf);
    for (i = 0; i < 0x100; i++) {
        if (buf[i] != 0) {
            buf[i] = 0xFFFF;
        }
    }
    func_800D6C94(0x100, 0xFE, 0x100, 1, buf);
    func_8003D504(buf);
}

/* Other colors for the hand and the arrow. */
void func_800CF120(s32 x, s32 y) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_800E6510[i].clut = GetClut(x, y);
    }
}

/* No windows are open. */
void func_800CF188(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        D_800E3A04[i] = 0;
        D_800E4188[i] = 0;
        D_800E39B0[i] = 0;
        D_800E4178[i] = 0;
    }
    func_800CF088();
    for (i = 0; i < 4; i++) {
        func_80011574(&D_800E6510[i]);
        D_800E6510[i].r0 = 0x80;
        D_800E6510[i].g0 = 0x80;
        D_800E6510[i].b0 = 0x80;
        D_800E6510[i].clut = GetClut(0x100, 0xFD);
        D_800E6510[i].tpage = GetTPage(1, 0, 0x380, 0x50);
    }
    D_800E64EC = 0;
}

/* 1: a window is under its speaker, 0: windows are open, but not there, -1: none is open. */
s32 func_800CF26C(void) {
    s32 r = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_800E3A04[i] != 0) {
            r = 1;
            if (D_800E4190[i]->w548.bit.under == 1) {
                return r;
            }
        }
    }
    if (r == 1) {
        return 0;
    }
    return -1;
}

/* Is there a window that waits for the player? */
s32 func_800CF2E8(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_800E3A04[i] != 0 && D_800E4190[i]->w548.bit.waits == 1) {
            return 1;
        }
    }
    return 0;
}

/* Is any window open? */
s32 func_800CF354(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_800E3A04[i] != 0) {
            return 1;
        }
    }
    return 0;
}

/* Close a window. */
void func_800CF390(s32 i) {
    func_8003D504(D_800E4190[i]->lineEnds);
    func_8003D504(D_800E4190[i]->letters);
    func_8003D504(D_800E4190[i]->w2C);
    func_8003D504(D_800E4190[i]);
    D_800E3A04[i] = 0;
    D_800E4188[i] = 0;
    D_800E39B0[i] = 0;
    D_800E4178[i] = 0;
}

/* Close all windows. */
void func_800CF450(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        if (D_800E3A04[i] != 0) {
            func_800CF390(i);
        }
    }
}

/* If the window is full, its lines go up. */
void func_800CF4AC(FieldWindow *window) {
    if (window->row >= window->rows) {
        window->scroll = 6;
        window->w548.w |= 0x8000;
    }
}

/* The window that an object has opened, -1: none. */
s32 func_800CF4DC(s32 object) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_800E3A04[i] != 0 && D_800E4190[i]->object == object) {
            return i;
        }
    }
    return -1;
}

/* 0: an object has a window, -1: not. */
s32 func_800CF53C(s32 object) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_800E3A04[i] != 0 && D_800E4190[i]->object == object) {
            return 0;
        }
    }
    return -1;
}

/* The same as func_800CF4DC. */
s32 func_800CF59C(s32 object) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_800E3A04[i] != 0 && D_800E4190[i]->object == object) {
            return i;
        }
    }
    return -1;
}

/* Play a sound of the menus. */
void func_800CF5FC(s32 sound) {
    func_8004A18C(sound, 1, 0x80, 0x7F);
}

/* A window that is free, -1: none. */
s32 func_800CF624(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_800E3A04[i] == 0) {
            return i;
        }
    }
    return -1;
}

/* A number as five digits, from out[1] on. */
void func_800CF664(s32 v, u8 *out) {
    s32 a, b, c, d;

    out[0] = 0;
    if (v < 0) {
        v = -v;
    }
    a = v / 10000;
    v -= a * 10000;
    b = v / 1000;
    v -= b * 1000;
    c = v / 100;
    v -= c * 100;
    d = v / 10;
    v -= d * 10;
    out[6] = 0;
    out[1] = a;
    out[2] = b;
    out[3] = c;
    out[4] = d;
    out[5] = v;
}

/* Text n of a group. In group 0 the numbers from 0x200 on are elements (group 4), from 0x400 on key items (group 5).
 * Group 1: the names of the characters as the player has given them. Groups from 7 on: a word as each character says it; n: the model of the character. */
u8 *func_800CF764(s32 group, s32 n) {
    u8 *p, *q;
    s32 base;

    if (group == 0 && n >= 0x200) {
        if (n < 0x400) {
            group = 4;
            n -= 0x200;
        } else {
            n -= 0x400;
            group = 5;
        }
    }
    if (group == 1) {
        if (n < 0x2C) {
            return D_8006EBC8.names[n].b;
        }
        n = 0x31;
    } else if (group >= 7) {
        if (group == 0x26) {
            n++;
        } else {
            n = D_800E1D8C[n] + 1;
        }
    }
    q = *(u8 *volatile *)&D_8007E6B4; /* FAKE: volatile and the integer copy keep the two loads apart */
    base = (s32)*(u8 *volatile *)&D_8007E6B4;
    p = (u8 *)base;
    q += group * 4 + 4;
    p += *(s32 *)q;
    return p + *(u16 *)(n * 2 + p);
}

/* The name of a key item. */
u8 *func_800CF834(s32 keyItem) {
    return func_800CF764(5, keyItem);
}

/* Make the 16 letters of a key item for the list. Three key items cannot be used here and are dark. */
void func_800CF858(s32 keyItem) {
    RECT r;
    s32 i, j, width, k;
    u32 c;
    u16 *src;

    for (i = 0; i < 16; i++) {
        width = 0;
        if ((D_800E4190[4]->plane & 3) == 0) {
            for (j = 0; j < 0x60; j++) {
                D_800E4190[4]->dots[j] = 0;
            }
        }
        if (*D_800E4190[4]->text < 0x20) {
            src = (u16 *)D_8007E6D0;
        } else {
            src = (u16 *)D_800E4190[4]->text;
            c = *(u8 *)src;
            width = D_80072580[(u8)(c - 0x20)];
            if (c < 0xF8) {
                D_800E4190[4]->text = (u8 *)src + 1;
                src = (u16 *)D_8007E6D0 + (c - 0x20) * 11;
            } else {
                k = ((u8 *)src)[1] - 0x20;
                D_800E4190[4]->text = (u8 *)src + 2;
                src = (u16 *)D_8007E6D0 + (((c - 0xF7) << 8) + k) * 11;
            }
        }
        func_800D65C4(D_800E4190[4]->dots, (Glyph *)src, D_800E4190[4]->plane & 3);
        r.x = D_800E4190[4]->texX;
        r.y = D_800E4190[4]->texY;
        r.w = 4;
        r.h = 0xC;
        LoadImage(&r, D_800E4190[4]->dots);
        if ((D_800E4190[4]->plane & 3) == 3) {
            DrawSync(0);
        }
        D_800E4190[4]->letters[D_800E4190[4]->nletters].u0 = D_800E4190[4]->texX * 4;
        D_800E4190[4]->letters[D_800E4190[4]->nletters].v0 = D_800E4190[4]->texY;
        D_800E4190[4]->letters[D_800E4190[4]->nletters].clut = GetClut(((D_800E4190[4]->plane & 3) << 4) | 0x380, 0xF8);
        D_800E4190[4]->letters[D_800E4190[4]->nletters].x0 = D_800E4190[4]->letterX;
        D_800E4190[4]->letters[D_800E4190[4]->nletters].y0 = D_800E4190[4]->letterY;
        D_800E4190[4]->letterX += width;
        D_800E4190[4]->plane++;
        if ((D_800E4190[4]->plane & 3) == 0) {
            D_800E4190[4]->texX += 3;
        }
        if (D_800E4190[4]->firstTexX + 0x3B < D_800E4190[4]->texX) {
            D_800E4190[4]->texX = D_800E4190[4]->firstTexX;
            D_800E4190[4]->texY += 0xC;
        }
        if ((keyItem == 0 || keyItem == 0x3E || keyItem == 0x3C) && D_800E64E8 == 0) {
            D_800E4190[4]->letters[D_800E4190[4]->nletters].r0 = 0x40;
            D_800E4190[4]->letters[D_800E4190[4]->nletters].g0 = 0x40;
            D_800E4190[4]->letters[D_800E4190[4]->nletters].b0 = 0x40;
        } else {
            D_800E4190[4]->letters[D_800E4190[4]->nletters].r0 = D_800E4190[4]->r;
            D_800E4190[4]->letters[D_800E4190[4]->nletters].g0 = D_800E4190[4]->g;
            D_800E4190[4]->letters[D_800E4190[4]->nletters].b0 = D_800E4190[4]->b;
        }
        D_800E4190[4]->nletters++;
    }
}

/* Number of its name; 0: empty. */
s32 func_800CFCE8(s32 keyItem) {
    if (keyItem == 0xFF) {
        return 0;
    }
    return keyItem + 1;
}

/* Is a key item there? Number of its name, 0: no. */
s32 func_800CFD04(s32 keyItem) {
    if (!(D_8006EBC8.w2710[keyItem >> 5] & (1 << (keyItem & 0x1F)))) {
        return 0;
    }
    return keyItem + 1;
}

/* Give or take a key item (counted from 1). */
void func_800CFD44(s32 keyItem, s32 on) {
    if (on == 0) {
        keyItem--;
        D_8006EBC8.w2710[keyItem >> 5] &= ~(1 << (keyItem & 0x1F));
    } else {
        keyItem--;
        D_8006EBC8.w2710[keyItem >> 5] |= 1 << (keyItem & 0x1F);
    }
}

/* Is n in a list of 64? */
s32 func_800CFDB8(s32 n, u8 *list) {
    s32 i;

    for (i = 0; i < 0x40; i++) {
        if (list[i] == n) {
            return 1;
        }
    }
    return 0;
}

/* Make the list of the key items that are there, in their order, and all their letters. */
void func_800CFDEC(void) {
    u8 there[0x40];
    s32 i, j;

    for (i = 0; i < 64; i++) {
        there[i] = 0xFF;
        D_800E64A8[i] = 0xFF;
    }
    i = j = 0;
    for (; j < 64; j++) {
        if (D_8006EBC8.w2710[j >> 5] & (1 << (j & 0x1F))) {
            there[i++] = j;
        }
    }
    j = 0;
    for (i = 0; i < 64; i++) {
        if (func_800CFDB8(D_800E1CD0[i], there) == 1) {
            D_800E64A8[j++] = D_800E1CD0[i];
        }
    }
    for (j = 0; j < 32; j++) {
        D_800E4190[4]->letterX += 0x14;
        D_800E4190[4]->text = func_800CF834(func_800CFCE8(D_800E64A8[j * 2]));
        func_800CF858(D_800E64A8[j * 2]);
        D_800E4190[4]->letterX = 0xB2;
        D_800E4190[4]->text = func_800CF834(func_800CFCE8(D_800E64A8[j * 2 + 1]));
        func_800CF858(D_800E64A8[j * 2 + 1]);
        D_800E4190[4]->letterX = D_800E4190[4]->x;
        D_800E4190[4]->letterY += 0xD;
    }
    DrawSync(0);
}

/* The list of the key items that opens in the area: the player shows or uses one (variable 0x2A: its number + 0x401). */
void func_800CFFE0(u32 *ot, s32 buffer) {
    s32 unused[4]; /* FAKE: unused stack slot */
    MATRIX m;
    SVECTOR rot;
    s32 unused2[2]; /* FAKE: unused stack slot */
    s32 pz, flag, i, n;
    s32 dx, dy; /* FAKE: keep the constant with the half size */
    u8 *p, *item, *sp2;

    if (func_800B5B34(0x46) == 1 && func_800B5B34(0x3C) == 1) {
        D_800E64E8 = 1;
    } else {
        D_800E64E8 = 0;
    }
    D_800E64EC++;
    if (D_800E64EC >= 32) {
        D_800E64EC = 0;
    }
    if (D_800E3A08 == 0) {
        return;
    }
    if (D_800E4910 == 0) {
        D_8006B3E4 = 20;
        D_8006B3E8 = 3;
        D_800E65B8 = 0;
        D_800E64F0 = 0;
        D_800E65B6 = 0;
        D_800E65B4 = 0;
        D_800E64F2 = 0;
        D_800E65B0 = func_8003D8F4(0x28000, 0, 2);
        func_800D6C58(((buffer + 1) & 1) * 320, 0, 320, 224, D_800E65B0);
        func_800D6C94((buffer & 1) * 320, 0, 320, 224, D_800E65B0);
        D_800E4910 = 1;
        func_800CFDEC();
        D_800E64F4 = 0x68;
        D_800E650C = 0x13;
    }
    D_1F800010 = 1;
    for (i = 0; i < D_1F800010; i++) {
        FieldWindow **w = D_800E4190;
        u8 *items = D_800E64A8;

        if (w[4]->size != 0x1000) {
            w[4]->size += 0x100;
            w[4]->offX.w += w[4]->stepX;
            w[4]->offY.w += w[4]->stepY;
        } else if (D_800E5620 & 0xE0) {
            if (D_800E5620 & 0x20) {
                item = &items[D_800E65B4 + D_800E65B6 * 2 + D_800E64F0 * 2];
                if (*item != 0xFF) {
                    D_800E579B = 1;
                    func_800B5B98(0x2A, *item + 0x401);
                    if ((func_800B5B34(0x2A) != 0x401 && func_800B5B34(0x2A) != 0x43F && func_800B5B34(0x2A) != 0x43D) || D_800E64E8 == 1) {
                        func_800CF5FC(8);
                        goto done;
                    }
                }
                func_800CF5FC(24);
            } else {
                func_800CF5FC(6);
            done:
                D_800E4910 = 0;
                DrawSync(0);
                func_8003D504(D_800E65B0);
                func_800CF390(4);
                func_800A7164();
                D_800E61F2 = 8;
                D_1F800010 = -1;
                D_8006B3E4 = 20;
                D_8006B3E8 = 0;
                return;
            }
        }
    }
    func_800267A4(0x80);
    if (D_800E64F4 > 0) {
        D_800E64F4 -= D_800E650C;
        if (D_800E650C >= 2) {
            D_800E650C -= 2;
        }
    } else {
        func_800CEFC4(D_800E4190[4]->x + D_800E65B4 * 120, D_800E4190[4]->y + D_800E65B6 * 13 - 2, ot, buffer, D_800E64EC >> 3, 0);
    }
    D_8006B3E8 = 3;
    for (i = 0; i < 2; i++) {
        switch (D_800E64F2) {
        case 0:
            if ((D_800E5758 & 0x8000) && i == 0) {
                if (D_800E65B4 != 0) {
                    func_800CF5FC(1);
                    D_800E65B4--;
                } else if (D_800E64F0 != 0) {
                    func_800CF5FC(1);
                    D_800E65B4 = 1;
                    goto up;
                } else if (D_800E65B6 != 0) {
                    func_800CF5FC(1);
                    D_800E65B4 = 1;
                    D_800E65B6--;
                }
            }
            if ((D_800E5758 & 0x2000) && i == 0) {
                if (D_800E65B4 != 1) {
                    func_800CF5FC(1);
                    D_800E65B4++;
                } else if (D_800E64F0 != 26) {
                    func_800CF5FC(1);
                    D_800E65B4 = 0;
                    goto down;
                } else if (D_800E65B6 != 5) {
                    func_800CF5FC(1);
                    D_800E65B4 = 0;
                    D_800E65B6++;
                }
            }
            if (D_800E5758 & 0x4000) {
            down:
                if (D_800E65B6 == 5) {
                    if (D_800E64F0 < 26) {
                        func_800CF5FC(1);
                        D_800E64F2 = 1;
                        goto scroll;
                    }
                } else {
                    D_800E5758 = 0;
                    func_800CF5FC(1);
                    if (i == 0) {
                        D_800E65B6++;
                    }
                }
            }
            if (D_800E5758 & 0x1000) {
            up:
                if (D_800E65B6 == 0) {
                    if (D_800E64F0 != 0) {
                        func_800CF5FC(1);
                        D_800E64F0--;
                        D_800E65B8 = 12;
                        D_800E64F2 = 2;
                        goto back;
                    }
                } else {
                    D_800E5758 = 0;
                    func_800CF5FC(1);
                    if (i == 0) {
                        D_800E65B6--;
                    }
                }
            }
            break;
        case 1:
        scroll:
            D_800E65B8++;
            if (D_800E65B8 >= 13) {
                D_800E65B8 = 0;
                D_800E64F2 = 0;
                D_800E64F0++;
            } else {
                D_8006B3E8 = 0;
            }
            break;
        case 2:
        back:
            if (D_800E65B8 <= 0) {
                D_800E65B8 = 0;
                D_800E64F2 = 0;
            } else {
                D_8006B3E8 = 0;
            }
            D_800E65B8--;
            break;
        }
    }
    p = D_1F800014;
    D_1F800014 = p + 0xC;
    SetDrawArea((DR_AREA *)p, &D_800E4190[4]->screen[buffer]);
    addPrim(ot, p);
    p = D_1F800014;
    sp2 = p + 0x1180;
    D_1F800014 = p + 0x2300;
    *(SpritePage *)p = *(SpritePage *)(D_800E4190[4]->letters + D_800E64F0 * 32);
    *(SpritePage *)sp2 = *(SpritePage *)(D_800E4190[4]->letters + D_800E64F0 * 32);
    n = 192;
    if (D_800E64F4 == 0) {
        n = 224;
    }
    for (i = 0; i < n; i++, p += 20) {
        ((SPRT *)p)->y0 -= D_800E64F0 * 13 + D_800E65B8 - D_800E64F4;
        addPrim(ot, p);
    }
    p = D_1F800014;
    D_1F800014 = p + 0xC;
    *(DR_MODE *)p = D_800E4190[4]->mode[0];
    addPrim(ot, p);
    for (i = 0; i < n; i++, sp2 += 20) {
        ((SPRT *)sp2)->x0++;
        ((SPRT *)sp2)->y0++;
        ((SPRT *)sp2)->y0 -= D_800E64F0 * 13 + D_800E65B8 - D_800E64F4;
        ((SPRT *)sp2)->r0 = 0;
        ((SPRT *)sp2)->g0 = 0;
        ((SPRT *)sp2)->b0 = 0;
        addPrim(ot, sp2);
    }
    p = D_1F800014;
    D_1F800014 = p + 0xC;
    *(DR_MODE *)p = D_800E4190[4]->mode[1];
    addPrim(ot, p);
    p = D_1F800014;
    D_1F800014 = p + 0xC;
    if (D_800E64F4 == 0) {
        SetDrawArea((DR_AREA *)p, &D_800E4190[4]->area[buffer]);
        addPrim(ot, p);
    }
    func_800B0FD4(&rot);
    RotMatrix_gte(&rot, &m);
    m.t[0] = D_800E4190[4]->x + (dx = D_800E4190[4]->width / 2 - 160) + D_800E4190[4]->offX.h.hi;
    m.t[1] = D_800E4190[4]->y + (dy = (D_800E4190[4]->rows * 13) / 2 - 120) + D_800E4190[4]->offY.h.hi;
    m.t[2] = 128;
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    for (i = 0; i < 10; i++) {
        (D_800E4190[4]->frame + i)->poly.r0 = 0x80;
        (D_800E4190[4]->frame + i)->poly.g0 = 0x80;
        (D_800E4190[4]->frame + i)->poly.b0 = 0x80;
    }
    for (i = 0; i < 8; i++) {
        RotTransPers4(&D_800E4190[4]->frame[i].corners[0], &D_800E4190[4]->frame[i].corners[1], &D_800E4190[4]->frame[i].corners[2], &D_800E4190[4]->frame[i].corners[3], (s32 *)&D_800E4190[4]->frame[i].poly.x0, (s32 *)&D_800E4190[4]->frame[i].poly.x1, (s32 *)&D_800E4190[4]->frame[i].poly.x2, (s32 *)&D_800E4190[4]->frame[i].poly.x3, &pz, &flag);
        D_800E4190[4]->frame[i].poly.y0 += D_800E64F4;
        D_800E4190[4]->frame[i].poly.y1 += D_800E64F4;
        D_800E4190[4]->frame[i].poly.y2 += D_800E64F4;
        D_800E4190[4]->frame[i].poly.y3 += D_800E64F4;
        p = D_1F800014;
        D_1F800014 = p + 0x28;
        *(POLY_FT4 *)p = (D_800E4190[4]->frame + i)->poly;
        addPrim(ot, p);
        p = D_1F800014;
        D_1F800014 = p + 0x28;
        *(POLY_FT4 *)p = (D_800E4190[4]->frame + i)->poly;
        ((POLY_FT4 *)p)->tpage = GetTPage(1, 2, 0x380, 0);
        ((POLY_FT4 *)p)->clut = GetClut(0x100, 0xFE);
        addPrim(ot, p);
        p = D_1F800014;
        D_1F800014 = p + 0xC;
        *(DR_TWIN *)p = (D_800E4190[4]->frame + i)->window;
        addPrim(ot, p);
    }
    for (i = 8; i < 10; i++) {
        RotTransPers4(&D_800E4190[4]->frame[i].corners[0], &D_800E4190[4]->frame[i].corners[1], &D_800E4190[4]->frame[i].corners[2], &D_800E4190[4]->frame[i].corners[3], (s32 *)&D_800E4190[4]->frame[i].poly.x0, (s32 *)&D_800E4190[4]->frame[i].poly.x1, (s32 *)&D_800E4190[4]->frame[i].poly.x2, (s32 *)&D_800E4190[4]->frame[i].poly.x3, &pz, &flag);
        D_800E4190[4]->frame[i].poly.y0 += D_800E64F4;
        D_800E4190[4]->frame[i].poly.y1 += D_800E64F4;
        D_800E4190[4]->frame[i].poly.y2 += D_800E64F4;
        D_800E4190[4]->frame[i].poly.y3 += D_800E64F4;
        p = D_1F800014;
        D_1F800014 = p + 0x28;
        *(POLY_FT4 *)p = (D_800E4190[4]->frame + i)->poly;
        func_8001B7D4(D_8007E7A4, &((POLY_FT4 *)p)->r0, &((POLY_FT4 *)p)->g0, &((POLY_FT4 *)p)->b0);
        addPrim(ot, p);
        p = D_1F800014;
        D_1F800014 = p + 0x28;
        *(POLY_FT4 *)p = (D_800E4190[4]->frame + i)->poly;
        ((POLY_FT4 *)p)->tpage = GetTPage(1, 2, 0x380, 0);
        ((POLY_FT4 *)p)->clut = GetClut(0x100, 0xFE);
        func_8001B7D4(D_8007E7A4, &((POLY_FT4 *)p)->r0, &((POLY_FT4 *)p)->g0, &((POLY_FT4 *)p)->b0);
        addPrim(ot, p);
        p = D_1F800014;
        D_1F800014 = p + 0xC;
        *(DR_TWIN *)p = (D_800E4190[4]->frame + i)->window;
        addPrim(ot, p);
    }
    DrawSync(0);
    VSync(0);
    func_800D6C94((buffer & 1) * 320, 0, 320, 224, D_800E65B0);
    func_800267A4(D_8006B230);
}

/* Set the part of the texture for a polygon; if it is seen from behind it needs a pixel less. (`u + h` should be `v + h`: a mistake of the original.) */
void func_800D1164(POLY_FT4 *p, s32 u, s32 v, s32 w, s32 h) {
    s32 dx = p->x3 - p->x0;
    s32 dy = p->y3 - p->y0;

    if (dx < 0) {
        u--;
        if (u < 0) {
            u = 0;
            w--;
        }
    }
    if (dy < 0) {
        v--;
        if (v < 0) {
            v = 0;
            h--;
        }
    }
    if (u + w >= 0x100) {
        w--;
    }
    if (u + h >= 0x100) {
        h--;
    }
    p->u0 = u;
    p->v0 = v;
    p->u1 = u + w;
    p->v1 = v;
    p->u2 = u;
    p->v2 = v + h;
    p->u3 = u + w;
    p->v3 = v + h;
}

/* Run and draw the windows of the speech, the newest first. In the text a byte below 0x20 is a command, the rest are letters: 0x32 to 0x4B: A to Z, 0x4C to 0x65: a to z.
 * Each letter goes into the VRAM as it appears; the player presses a button to go on, chooses a line or enters a number (variable 0x18).
 * A name may get a y or an i at its end ("Sergey"), if it does not have one yet. */
void func_800D1208(u32 *ot, s32 buffer) {
    WindowWork *s = (WindowWork *)0x1F800100;
    s32 i, j, num, n, k, id, end, letter;
    s32 dx, dy; /* FAKE: keep the constant with the half size */
    u8 n8;

    s->redFrom = s->redTo = 0;
    D_800E3A50.bits.bit.windowAsks = 0;
    func_800267A4(0x80);
    for (i = 0; i < D_1F800010; i++) {
        D_800E64EC++;
        if (D_800E64EC >= 32) {
            D_800E64EC = 0;
        }
    }
    num = D_1F800010;
    for (j = 0; j < 4; j++) {
        for (i = 0; i < 4; i++) {
            s->waits = 0;
            if (D_800E3A04[i] == 0 || D_800E4190[i]->order != j) {
                continue;
            }
            if (!D_800E4190[i]->w548.bit.noChoice && D_800E4190[i]->order == 0) {
                D_800E3A50.bits.bit.windowAsks = 1;
            }
            if (D_800E4190[i]->w548.bit.number == 1 && D_800E4190[i]->order == 0) {
                D_800E3A50.bits.bit.windowAsks = 1;
            }
            if (D_800E4190[i]->size == 0x1000) {
                if (D_800E4190[i]->w548.bit.number == 1 && D_800E4190[i]->order == 0) {
                    if (D_800E5758 & 0x1000) {
                        if (D_800E4190[i]->digits[D_800E4190[i]->digit] < 9) {
                            D_800E4190[i]->digits[D_800E4190[i]->digit]++;
                        } else {
                            D_800E4190[i]->digits[D_800E4190[i]->digit] = 0;
                        }
                    }
                    if (D_800E5758 & 0x4000) {
                        if (D_800E4190[i]->digits[D_800E4190[i]->digit] == 0) {
                            D_800E4190[i]->digits[D_800E4190[i]->digit] = 9;
                        } else {
                            D_800E4190[i]->digits[D_800E4190[i]->digit]--;
                        }
                    }
                    if (D_800E5758 & 0x8000) {
                        if (D_800E4190[i]->digit == 0) {
                            D_800E4190[i]->digit = D_800E4190[i]->ndigits - 1;
                        } else {
                            D_800E4190[i]->digit--;
                        }
                    }
                    if (D_800E5758 & 0x2000) {
                        if (D_800E4190[i]->digit < D_800E4190[i]->ndigits - 1) {
                            D_800E4190[i]->digit++;
                        } else {
                            D_800E4190[i]->digit = 0;
                        }
                    }
                    D_800E4190[i]->redLetter = D_800E4190[i]->firstDigit + D_800E4190[i]->digit;
                    s->number = 0;
                    for (k = 0; k < D_800E4190[i]->ndigits; k++) {
                        s->number += D_800E4190[i]->digits[k] * D_800E1D6C[k + (8 - D_800E4190[i]->ndigits)];
                    }
                    func_800B5B98(0x18, s->number);
                }
                if (!D_800E4190[i]->w548.bit.noChoice && D_800E4190[i]->order == 0 && !D_800E4190[i]->w548.bit.busy) {
                    if (D_800E5758 & 0x1000) {
                        D_800E4190[i]->w548.bit.choice--;
                        if (D_800E4190[i]->w548.bit.choice < D_800E4190[i]->firstChoice) {
                            D_800E4190[i]->w548.bit.choice = D_800E4190[i]->lastChoice;
                        }
                    }
                    if (D_800E5758 & 0x4000) {
                        D_800E4190[i]->w548.bit.choice++;
                        if (D_800E4190[i]->w548.bit.choice > D_800E4190[i]->lastChoice) {
                            D_800E4190[i]->w548.bit.choice = D_800E4190[i]->firstChoice;
                        }
                    }
                }
                if (D_800E4190[i]->w548.bit.fadesIn) {
                    if (D_800E4190[i]->light < 0x80) {
                        D_800E4190[i]->light += D_1F800010 * 2;
                    }
                }
                for (n = 0; n < D_1F800010; n++) {
                    if (D_800E4190[i]->w548.bit.scrolls) {
                        if (D_800E4190[i]->scroll != 0) {
                            for (k = 0; k < D_800E4190[i]->nletters; k++) {
                                D_800E4190[i]->letters[k].y0 -= 2;
                            }
                            D_800E4190[i]->scroll--;
                            break;
                        }
                        D_800E4190[i]->nletters -= D_800E4190[i]->lineEnds[0];
                        memcpy(D_800E4190[i]->letters, (SPRT *)(D_800E4190[i]->lineEnds[0] * sizeof(SPRT) + (s32)D_800E4190[i]->letters), D_800E4190[i]->nletters * sizeof(SPRT));
                        memcpy(D_800E4190[i]->w2C, (u16 *)(D_800E4190[i]->lineEnds[0] * sizeof(u16) + (s32)D_800E4190[i]->w2C), D_800E4190[i]->nletters * sizeof(u16));
                        s->scrolled = D_800E4190[i]->lineEnds[0];
                        for (k = 0; k < D_800E4190[i]->rows - 1; k++) {
                            D_800E4190[i]->lineEnds[k] = D_800E4190[i]->lineEnds[k + 1] - s->scrolled;
                        }
                        D_800E4190[i]->row--;
                        D_800E4190[i]->letterY -= 13;
                        D_800E4190[i]->w548.bit.scrolls = 0;
                        break;
                    }
                    if (D_800E4190[i]->pause > 0) {
                        if (D_800E4190[i]->pause != 0xFF) {
                            D_800E4190[i]->pause -= D_1F800010;
                        }
                        if (!D_800E4190[i]->w548.bit.busy) {
                            goto wait;
                        }
                        break;
                    }
                    if (D_800E4190[i]->text >= D_800E4190[i]->textEnd) {
                        if (D_800E4190[i]->w548.bit.fades) {
                            D_800E4190[i]->w548.bit.fadesIn = 0;
                            D_800E4190[i]->light += D_1F800010 * 2;
                            if (D_800E4190[i]->light < 0x100) {
                                break;
                            }
                        }
                        func_800CF390(i);
                        goto next;
                    }
                    if (*D_800E4190[i]->text < 0x20) {
                        switch (*D_800E4190[i]->text) {
                        case 0x00: /* end of the text: back to the text around it, or wait for a button */
                            n--;
                        wait:
                            if (D_800E4190[i]->w548.bit.nest != 0) {
                                if (D_800E4190[i]->w548.bit.nest == 1) {
                                    D_800E4190[i]->text = D_800E4190[i]->next;
                                    D_800E4190[i]->textEnd = D_800E4190[i]->nextEnd;
                                    D_800E4190[i]->w548.bit.nest = 0;
                                    D_800E39B0[i] = 0;
                                    D_800E4178[i] = 0;
                                } else {
                                    D_800E4190[i]->text = D_800E4190[i]->next2;
                                    D_800E4190[i]->textEnd = D_800E4190[i]->nextEnd2;
                                    D_800E4190[i]->w548.bit.nest = 1;
                                }
                                break;
                            }
                            if (D_800E4190[i]->order != 0) {
                                goto out;
                            }
                            if (D_800E4190[i]->w548.bit.number) {
                                for (k = 0; k < D_800E4190[i]->ndigits; k++) {
                                    D_800E4190[i]->letters[D_800E4190[i]->firstDigit + k].u0 = D_800E4190[i]->digitTex[D_800E4190[i]->digits[k]].u;
                                    D_800E4190[i]->letters[D_800E4190[i]->firstDigit + k].v0 = D_800E4190[i]->digitTex[D_800E4190[i]->digits[k]].v;
                                    D_800E4190[i]->letters[D_800E4190[i]->firstDigit + k].clut = D_800E4190[i]->digitTex[D_800E4190[i]->digits[k]].clut;
                                }
                            }
                            D_800E4190[i]->w548.bit.busy = 0;
                            s->waits = 1;
                            if (!(D_800E5620 & 0x20)) {
                                goto out;
                            }
                            if (!D_800E4190[i]->w548.bit.noChoice && D_800E4190[i]->order == 0 && !D_800E4190[i]->w548.bit.busy) {
                                D_800E257C[D_800E4190[i]->object].answer = D_800E4190[i]->w548.bit.choice;
                            }
                            D_800E4190[i]->pause = 0;
                            s->waits = 0;
                            D_800E4190[i]->textEnd = D_800E4190[i]->text;
                            goto out;
                        case 0x01: /* new line */
                            D_800E4190[i]->text++;
                            D_800E4190[i]->letterX = D_800E4190[i]->x;
                            D_800E4190[i]->letterY += 13;
                            D_800E4190[i]->lineEnds[D_800E4190[i]->row] = D_800E4190[i]->nletters;
                            D_800E4190[i]->row++;
                            func_800CF4AC(D_800E4190[i]);
                            break;
                        case 0x02: /* wait for a button, then empty the window */
                            if (D_800E4190[i]->order != 0) {
                                goto out;
                            }
                            s->waits = 1;
                            if (!(D_800E5620 & 0x20)) {
                                goto out;
                            }
                            D_800E4190[i]->text++;
                            D_800E4190[i]->text++;
                            D_800E4190[i]->letterX = D_800E4190[i]->x;
                            D_800E4190[i]->letterY = D_800E4190[i]->y;
                            D_800E4190[i]->lineEnds[0] = 0;
                            D_800E4190[i]->nletters = 0;
                            D_800E4190[i]->row = 0;
                            s->waits = 0;
                            goto out;
                        case 0x03: /* wait for a button */
                            if (D_800E4190[i]->order != 0) {
                                goto out;
                            }
                            s->waits = 1;
                            if (!(D_800E5620 & 0x20)) {
                                goto out;
                            }
                            D_800E4190[i]->text++;
                            s->waits = 0;
                            goto out;
                        case 0x16: /* wait until variable 0x22 has a value */
                            D_800E4190[i]->text++;
                            s->value = func_800B5B34(0x22);
                            if (*D_800E4190[i]->text == s->value) {
                                D_800E4190[i]->text++;
                            } else {
                                D_800E4190[i]->text--;
                            }
                            goto out;
                        case 0x17: /* set variable 0x22 */
                            D_800E4190[i]->text++;
                            func_800B5B98(0x22, *D_800E4190[i]->text);
                            D_800E4190[i]->text++;
                            n--;
                            break;
                        case 0x04: /* pause */
                            D_800E4190[i]->text++;
                            D_800E4190[i]->pause = *D_800E4190[i]->text;
                            D_800E4190[i]->text++;
                            n = 0xFF;
                            break;
                        case 0x05: /* speed */
                            D_800E4190[i]->text++;
                            D_800E4190[i]->speed = *D_800E4190[i]->text;
                            n--;
                            if (D_800E4190[i]->speed == -1) {
                                D_800E4190[i]->speed = 0xFF;
                            }
                            if (D_800E4190[i]->speed == 0xFF) {
                                D_1F800010 = 0xFF;
                            }
                            D_800E4190[i]->text++;
                            break;
                        case 0x06: /* pause, then close */
                            D_800E4190[i]->text++;
                            D_800E4190[i]->pause = *D_800E4190[i]->text;
                            D_800E4190[i]->text = D_800E4190[i]->textEnd + 1;
                            D_800E4190[i]->text++;
                            n = 0xFF;
                            if (!D_800E4190[i]->w548.bit.noChoice) {
                                D_800E4190[i]->w548.bit.busy = 0;
                            } else {
                                D_800E4190[i]->w548.bit.waits = 0;
                            }
                            break;
                        case 0x1B: /* name of a button */
                            D_800E4190[i]->text++;
                            D_800E4190[i]->w548.bit.nest = 1;
                            s->text = func_800CF764(3, func_80022238(0, *D_800E4190[i]->text));
                            D_800E4190[i]->text++;
                            D_800E4190[i]->next = D_800E4190[i]->text;
                            D_800E4190[i]->nextEnd = D_800E4190[i]->textEnd;
                            n--;
                            D_800E4190[i]->text = s->text;
                            D_800E4190[i]->textEnd = s->text + 0x100;
                            break;
                        case 0x19: /* name of the thing in a variable */
                            D_800E4190[i]->text++;
                            D_800E4190[i]->w548.bit.nest = 1;
                            s->text = func_800CF764(0, func_800B5B34(*D_800E4190[i]->text * 2 + 0x1A));
                            D_800E4190[i]->text++;
                            D_800E4190[i]->next = D_800E4190[i]->text;
                            D_800E4190[i]->nextEnd = D_800E4190[i]->textEnd;
                            n--;
                            D_800E4190[i]->text = s->text;
                            D_800E4190[i]->textEnd = s->text + 0x100;
                            break;
                        case 0x07: /* name of a thing */
                            D_800E4190[i]->text++;
                            D_800E4190[i]->w548.bit.nest = 1;
                            s->text = func_800CF764(0, D_800E4190[i]->text[0] | (D_800E4190[i]->text[1] << 8));
                            D_800E4190[i]->text++;
                            D_800E4190[i]->text++;
                            D_800E4190[i]->next = D_800E4190[i]->text;
                            D_800E4190[i]->nextEnd = D_800E4190[i]->textEnd;
                            n--;
                            D_800E4190[i]->text = s->text;
                            D_800E4190[i]->textEnd = s->text + 0x100;
                            break;
                        case 0x08: /* name of a character; 0x80 + n: the first n letters of Serge's, 0x83: 3 of Razzly's */
                            D_800E4190[i]->text++;
                            id = *D_800E4190[i]->text;
                            n8 = id;
                            n--;
                            if (id & 0x80) {
                                if (n8 == 0x83) {
                                    s->text = func_800CF764(1, 0xD);
                                    *(CharName *)D_800E64F8 = *(CharName *)s->text;
                                    D_800E64F8[func_800D5CF0(s->text, 3)] = 0;
                                    s->text = D_800E64F8;
                                } else {
                                    if (D_8006EBC8.chars[0].portrait == 0x31 && D_800E3A50.bits.bit.ownName == 0) {
                                        s->text = func_800CF764(1, 0x31);
                                    } else {
                                        s->text = func_800CF764(1, 0);
                                    }
                                    *(CharName *)D_800E64F8 = *(CharName *)s->text;
                                    D_800E64F8[func_800D5CF0(s->text, *D_800E4190[i]->text - 0x80)] = 0;
                                    s->text = D_800E64F8;
                                }
                            } else if (id < 0x2C) {
                                if (D_8006EBC8.chars[id].portrait == 0x31 && D_800E3A50.bits.bit.ownName == 0) {
                                    s->text = func_800CF764(1, 0x31);
                                } else {
                                    s->text = func_800CF764(1, id);
                                }
                            } else {
                                s->text = func_800CF764(1, 0);
                            }
                            if (D_800E4178[i] != 0) {
                                *(CharName *)D_800E64F8 = *(CharName *)s->text;
                                end = func_800D5CF0(s->text, 6);
                                letter = D_800E64F8[end - 1];
                                if ((u8)letter != 0x3A && (u8)letter != 0x4A && (u8)letter != 0x54 && (u8)letter != 0x64) {
                                    if ((u32)(letter - 0x32) < 0x1A) {
                                        if (D_800E4178[i] == 1) {
                                            D_800E64F8[end] = 0x4A;
                                        } else {
                                            D_800E64F8[end] = 0x3A;
                                        }
                                    } else {
                                        if (D_800E4178[i] == 1) {
                                            D_800E64F8[end] = 0x64;
                                        } else {
                                            D_800E64F8[end] = 0x54;
                                        }
                                    }
                                    D_800E64F8[end + 1] = 0;
                                    s->text = D_800E64F8;
                                }
                            }
                            D_800E4190[i]->text++;
                            if (D_800E4190[i]->w548.bit.nest == 0) {
                                D_800E4190[i]->next = D_800E4190[i]->text;
                                D_800E4190[i]->nextEnd = D_800E4190[i]->textEnd;
                                D_800E4190[i]->w548.bit.nest = 1;
                                D_800E4190[i]->text = s->text;
                                D_800E4190[i]->textEnd = s->text + 0x100;
                            } else {
                                D_800E4190[i]->next2 = D_800E4190[i]->text;
                                D_800E4190[i]->nextEnd2 = D_800E4190[i]->textEnd;
                                D_800E4190[i]->w548.bit.nest = 2;
                                D_800E4190[i]->text = s->text;
                                D_800E4190[i]->textEnd = s->text + 0x100;
                            }
                            break;
                        case 0x15: /* name of the character in a variable */
                            D_800E4190[i]->text++;
                            D_800E4190[i]->w548.bit.nest = 1;
                            n--;
                            id = func_800B5B34(*D_800E4190[i]->text * 2 + 0x1A);
                            if (id < 0x2C) {
                                if (D_8006EBC8.chars[id].portrait == 0x31 && D_800E3A50.bits.bit.ownName == 0) {
                                    s->text = func_800CF764(1, 0x31);
                                } else {
                                    s->text = func_800CF764(1, id);
                                }
                            } else {
                                s->text = func_800CF764(1, 0);
                            }
                            if (D_800E4178[i] != 0) {
                                *(CharName *)D_800E64F8 = *(CharName *)s->text;
                                end = func_800D5CF0(s->text, 6);
                                letter = D_800E64F8[end - 1];
                                if ((u8)letter != 0x3A && (u8)letter != 0x4A && (u8)letter != 0x54 && (u8)letter != 0x64) {
                                    if ((u32)(letter - 0x32) < 0x1A) {
                                        if (D_800E4178[i] == 1) {
                                            D_800E64F8[end] = 0x4A;
                                        } else {
                                            D_800E64F8[end] = 0x3A;
                                        }
                                    } else {
                                        if (D_800E4178[i] == 1) {
                                            D_800E64F8[end] = 0x64;
                                        } else {
                                            D_800E64F8[end] = 0x54;
                                        }
                                    }
                                    D_800E64F8[end + 1] = 0;
                                    s->text = D_800E64F8;
                                }
                            }
                            D_800E4190[i]->text++;
                            D_800E4190[i]->next = D_800E4190[i]->text;
                            D_800E4190[i]->nextEnd = D_800E4190[i]->textEnd;
                            D_800E4190[i]->text = s->text;
                            D_800E4190[i]->textEnd = s->text + 0x100;
                            break;
                        case 0x18: /* name of a party member */
                            D_800E4190[i]->text++;
                            D_800E4190[i]->w548.bit.nest = 1;
                            n--;
                            id = D_8007E6C0[*D_800E4190[i]->text];
                            if (id == 0xFF) {
                                id = 0;
                            }
                            if (D_8006EBC8.chars[id].portrait == 0x31 && D_800E3A50.bits.bit.ownName == 0) {
                                s->text = func_800CF764(1, 0x31);
                            } else {
                                s->text = func_800CF764(1, id);
                            }
                            if (D_800E4178[i] != 0) {
                                *(CharName *)D_800E64F8 = *(CharName *)s->text;
                                end = func_800D5CF0(s->text, 6);
                                letter = D_800E64F8[end - 1];
                                if ((u8)letter != 0x3A && (u8)letter != 0x4A && (u8)letter != 0x54 && (u8)letter != 0x64) {
                                    if ((u32)(letter - 0x32) < 0x1A) {
                                        if (D_800E4178[i] == 1) {
                                            D_800E64F8[end] = 0x4A;
                                        } else {
                                            D_800E64F8[end] = 0x3A;
                                        }
                                    } else {
                                        if (D_800E4178[i] == 1) {
                                            D_800E64F8[end] = 0x64;
                                        } else {
                                            D_800E64F8[end] = 0x54;
                                        }
                                    }
                                    D_800E64F8[end + 1] = 0;
                                    s->text = D_800E64F8;
                                }
                            }
                            D_800E4190[i]->text++;
                            D_800E4190[i]->next = D_800E4190[i]->text;
                            D_800E4190[i]->nextEnd = D_800E4190[i]->textEnd;
                            D_800E4190[i]->text = s->text;
                            D_800E4190[i]->textEnd = s->text + 0x100;
                            break;
                        case 0x1C: /* capitals */
                            D_800E4190[i]->text++;
                            D_800E39B0[i] = *D_800E4190[i]->text + 1;
                            D_800E4190[i]->text++;
                            n--;
                            break;
                        case 0x1E: /* the next names end in y or i */
                            D_800E4190[i]->text++;
                            D_800E4178[i] = *D_800E4190[i]->text + 1;
                            D_800E4190[i]->text++;
                            n--;
                            break;
                        case 0x0A: /* number in a variable */
                        case 0x0B: /* number, the second kind of digits */
                            n--;
                            if (*D_800E4190[i]->text == 0xA) {
                                s->kind = 0;
                            } else {
                                s->kind = 4;
                            }
                            D_800E4190[i]->text++;
                            D_800E4190[i]->w548.bit.nest = 1;
                            s->text = func_800CEE8C(*D_800E4190[i]->text, s->kind);
                            D_800E4190[i]->text++;
                            D_800E4190[i]->next = D_800E4190[i]->text;
                            D_800E4190[i]->nextEnd = D_800E4190[i]->textEnd;
                            D_800E4190[i]->text = s->text;
                            D_800E4190[i]->textEnd = s->text + 0x100;
                            break;
                        case 0x12: /* a word as the speaker says it */
                            D_800E4190[i]->text++;
                            D_800E4190[i]->w548.bit.nest = 1;
                            s->text = func_800CF764(*D_800E4190[i]->text + 6, D_800E257C[D_800E4190[i]->speaker].speaker);
                            D_800E4190[i]->text++;
                            D_800E4190[i]->next = D_800E4190[i]->text;
                            D_800E4190[i]->nextEnd = D_800E4190[i]->textEnd;
                            n--;
                            D_800E4190[i]->text = s->text;
                            D_800E4190[i]->textEnd = s->text + 0x100;
                            break;
                        case 0x0E: /* color */
                            D_800E4190[i]->text++;
                            D_800E4190[i]->r = D_800E1D50[*D_800E4190[i]->text][0];
                            D_800E4190[i]->g = D_800E1D50[*D_800E4190[i]->text][1];
                            D_800E4190[i]->b = D_800E1D50[*D_800E4190[i]->text][2];
                            D_800E4190[i]->text++;
                            n--;
                            break;
                        case 0x1F: /* nothing */
                            D_800E4190[i]->text++;
                            n--;
                            break;
                        case 0x10: /* the player enters a number */
                            D_800E4190[i]->text++;
                            D_800E4190[i]->ndigits = *D_800E4190[i]->text;
                            D_800E4190[i]->text++;
                            D_800E4190[i]->loading = 10;
                            D_800E4190[i]->digit = D_800E4190[i]->ndigits - 1;
                            D_800E4190[i]->firstDigit = D_800E4190[i]->nletters;
                            n--;
                            D_800E4190[i]->w548.bit.number = 1;
                            for (k = 0; k < 8; k++) {
                                D_800E4190[i]->digits[k] = 0;
                            }
                            func_800CF664(func_800B5B34(0x18), s->digits);
                            for (k = 0; k < D_800E4190[i]->ndigits; k++) {
                                D_800E4190[i]->digits[k] = s->digits[k + (6 - D_800E4190[i]->ndigits)];
                                D_800E4190[i]->text[k + 10] = D_800E4190[i]->digits[k] + 0x28;
                            }
                            D_800E4190[i]->redLetter = D_800E4190[i]->nletters;
                            break;
                        }
                    } else {
                        D_800E4190[i]->progress += D_800E4190[i]->speed;
                        if (D_800E4190[i]->progress >= 0x80) {
                            D_800E4190[i]->progress -= 0x80;
                            if ((D_800E4190[i]->plane & 3) == 0) {
                                for (k = 0; k < 0x60; k++) {
                                    D_800E4190[i]->dots[k] = 0;
                                }
                            }
                            if (D_800E4188[i] == 1) {
                                s->width = D_80072580[(u8)(func_800D5D3C(*D_800E4190[i]->text) - 0x20)];
                                s->glyph = (Glyph *)((u16 *)D_8007E6D0 + (func_800D5D3C(*D_800E4190[i]->text) - 0x20) * 11);
                                D_800E4190[i]->text++;
                            } else {
                                switch (D_800E39B0[i]) {
                                case 0:
                                plain:
                                    s->width = D_80072580[(u8)(*D_800E4190[i]->text - 0x20)];
                                    s->glyph = (Glyph *)((u16 *)D_8007E6D0 + (*D_800E4190[i]->text - 0x20) * 11);
                                    D_800E4190[i]->text++;
                                    break;
                                case 1:
                                    s->width = D_80072580[(u8)(func_800D5D3C(*D_800E4190[i]->text) - 0x20)];
                                    s->glyph = (Glyph *)((u16 *)D_8007E6D0 + (func_800D5D3C(*D_800E4190[i]->text) - 0x20) * 11);
                                    D_800E39B0[i] = 0;
                                    D_800E4190[i]->text++;
                                    break;
                                case 2:
                                    s->width = D_80072580[(u8)(func_800D5D3C(*D_800E4190[i]->text) - 0x20)];
                                    s->glyph = (Glyph *)((u16 *)D_8007E6D0 + (func_800D5D3C(*D_800E4190[i]->text) - 0x20) * 11);
                                    D_800E4190[i]->text++;
                                    break;
                                case 3:
                                    if (D_800E257C[D_800E4190[i]->speaker].speaker != 0x23) {
                                        goto plain;
                                    }
                                    s->width = D_80072580[(u8)(func_800D5D3C(*D_800E4190[i]->text) - 0x20)];
                                    s->glyph = (Glyph *)((u16 *)D_8007E6D0 + (func_800D5D3C(*D_800E4190[i]->text) - 0x20) * 11);
                                    D_800E39B0[i] = 0;
                                    D_800E4190[i]->text++;
                                    break;
                                }
                            }
                            func_800D65C4(D_800E4190[i]->dots, s->glyph, D_800E4190[i]->plane & 3);
                            s->rect.x = D_800E4190[i]->texX;
                            s->rect.y = D_800E4190[i]->texY;
                            s->rect.w = 4;
                            s->rect.h = 0xC;
                            LoadImage(&s->rect, D_800E4190[i]->dots);
                            if ((D_800E4190[i]->plane & 3) == 3) {
                                DrawSync(0);
                            }
                            if (D_800E4190[i]->loading != 0) {
                                D_800E4190[i]->digitTex[10 - D_800E4190[i]->loading].u = D_800E4190[i]->texX * 4;
                                D_800E4190[i]->digitTex[10 - D_800E4190[i]->loading].v = D_800E4190[i]->texY;
                                D_800E4190[i]->digitTex[10 - D_800E4190[i]->loading].clut = GetClut(((D_800E4190[i]->plane & 3) << 4) | 0x380, 0xF8);
                                n--;
                                D_800E4190[i]->loading--;
                            } else {
                                D_800E4190[i]->letters[D_800E4190[i]->nletters].u0 = D_800E4190[i]->texX * 4;
                                D_800E4190[i]->letters[D_800E4190[i]->nletters].v0 = D_800E4190[i]->texY;
                                D_800E4190[i]->letters[D_800E4190[i]->nletters].clut = GetClut(((D_800E4190[i]->plane & 3) << 4) | 0x380, 0xF8);
                                D_800E4190[i]->w2C[D_800E4190[i]->nletters] = 0;
                                if (D_800E4190[i]->w548.bit.face == 1 && D_800E4190[i]->w548.bit.side == 0) {
                                    D_800E4190[i]->letters[D_800E4190[i]->nletters].x0 = D_800E4190[i]->letterX + 0x40;
                                } else {
                                    D_800E4190[i]->letters[D_800E4190[i]->nletters].x0 = D_800E4190[i]->letterX;
                                }
                                D_800E4190[i]->letters[D_800E4190[i]->nletters].y0 = D_800E4190[i]->letterY;
                                D_800E4190[i]->letterX += s->width;
                                if (D_800E4190[i]->x + D_800E4190[i]->width < D_800E4190[i]->letterX) {
                                    if (*D_800E4190[i]->text == 1) {
                                        D_800E4190[i]->text++;
                                    }
                                    D_800E4190[i]->letterX = D_800E4190[i]->x;
                                    D_800E4190[i]->letterY += 13;
                                    D_800E4190[i]->lineEnds[D_800E4190[i]->row] = D_800E4190[i]->nletters + 1;
                                    D_800E4190[i]->row++;
                                    func_800CF4AC(D_800E4190[i]);
                                }
                                D_800E4190[i]->letters[D_800E4190[i]->nletters].r0 = D_800E4190[i]->r;
                                D_800E4190[i]->letters[D_800E4190[i]->nletters].g0 = D_800E4190[i]->g;
                                D_800E4190[i]->letters[D_800E4190[i]->nletters].b0 = D_800E4190[i]->b;
                                D_800E4190[i]->nletters++;
                            }
                            D_800E4190[i]->plane++;
                            if ((D_800E4190[i]->plane & 3) == 0) {
                                D_800E4190[i]->texX += 3;
                            }
                            if (D_800E4190[i]->firstTexX + 0x3B < D_800E4190[i]->texX) {
                                D_800E4190[i]->texX = D_800E4190[i]->firstTexX;
                                D_800E4190[i]->texY += 0xC;
                            }
                        }
                    }
                }
            out:
                if (!D_800E4190[i]->w548.bit.noChoice && D_800E4190[i]->order == 0 && !D_800E4190[i]->w548.bit.busy) {
                    if (D_800E4190[i]->w548.bit.face == 1 && D_800E4190[i]->w548.bit.side == 0) {
                        func_800CEFC4(D_800E4190[i]->x + 0x51, D_800E4190[i]->y + D_800E4190[i]->w548.bit.choice * 13 - 2, ot, buffer, D_800E64EC >> 3, 0);
                    } else {
                        func_800CEFC4(D_800E4190[i]->x + 0x11, D_800E4190[i]->y + D_800E4190[i]->w548.bit.choice * 13 - 2, ot, buffer, D_800E64EC >> 3, 0);
                    }
                } else if (s->waits != 0 && !D_800E4190[i]->w548.bit.noFrame) {
                    if (D_800E4190[i]->w548.bit.face == 1 && D_800E4190[i]->w548.bit.side == 0) {
                        func_800CEFC4(D_800E4190[i]->letterX + 0x40, D_800E4190[i]->letterY + 4, ot, buffer, D_800E64EC >> 3, 2);
                    } else {
                        func_800CEFC4(D_800E4190[i]->letterX, D_800E4190[i]->letterY + 4, ot, buffer, D_800E64EC >> 3, 2);
                    }
                }
                D_800E4190[i]->lineEnds[D_800E4190[i]->row] = D_800E4190[i]->nletters;
                s->prim = D_1F800014;
                D_1F800014 += 0xC;
                if (D_1F80000C < s->prim + (D_800E4190[i]->nletters * 40 + 0x754)) {
                    continue;
                }
                SetDrawArea((DR_AREA *)s->prim, &D_800E4190[i]->screen[buffer]);
                addPrim(ot, s->prim);
                s->prim = D_1F800014;
                D_1F800014 += D_800E4190[i]->nletters * 40;
                s->shadow = s->prim + D_800E4190[i]->nletters * 20;
                memcpy(s->prim, D_800E4190[i]->letters, D_800E4190[i]->nletters * 20);
                memcpy(s->shadow, D_800E4190[i]->letters, D_800E4190[i]->nletters * 20);
                if (D_800E4190[i]->w548.bit.asks) {
                    if (!(D_800E4190[i]->w548.w & 0x3FE)) {
                        s->redFrom = 0;
                    } else {
                        s->redFrom = D_800E4190[i]->lineEnds[D_800E4190[i]->w548.bit.choice - 1];
                    }
                    s->redTo = D_800E4190[i]->lineEnds[D_800E4190[i]->w548.bit.choice];
                }
                if (!(D_800E4190[i]->light & 0x80)) {
                    s->light = D_800E4190[i]->light;
                } else {
                    s->light = 0x80 - (D_800E4190[i]->light & 0x7F);
                }
                for (k = 0; k < D_800E4190[i]->nletters; k++) {
                    if (D_800E4190[i]->w548.bit.fades) {
                        ((SPRT *)s->prim)->r0 = s->light;
                        ((SPRT *)s->prim)->g0 = s->light;
                        ((SPRT *)s->prim)->b0 = s->light;
                    }
                    if (((D_800E4190[i]->w548.bit.noChoice) ? (1) : (!D_800E4190[i]->w548.bit.busy)) && D_800E4190[i]->w548.bit.asks && k >= s->redFrom && k < s->redTo && (u32)(s->light - 0x7D) < 7) {
                        ((SPRT *)s->prim)->r0 = 0x80;
                        ((SPRT *)s->prim)->g0 = 0x50;
                        ((SPRT *)s->prim)->b0 = 0x28;
                    }
                    if (D_800E4190[i]->redLetter == k) {
                        ((SPRT *)s->prim)->r0 = 0x80;
                        ((SPRT *)s->prim)->g0 = 0x50;
                        ((SPRT *)s->prim)->b0 = 0x28;
                    }
                    addPrim(ot, s->prim);
                    s->prim += 20;
                }
                s->prim = D_1F800014;
                D_1F800014 += 0xC;
                *(DR_MODE *)s->prim = D_800E4190[i]->mode[0];
                addPrim(ot, s->prim);
                if (D_800E4190[i]->w548.bit.shadow) {
                    s->light = 0;
                }
                for (k = 0; k < D_800E4190[i]->nletters; k++) {
                    ((SPRT *)s->shadow)->x0++;
                    ((SPRT *)s->shadow)->y0++;
                    ((SPRT *)s->shadow)->r0 = s->light;
                    ((SPRT *)s->shadow)->g0 = s->light;
                    ((SPRT *)s->shadow)->b0 = s->light;
                    addPrim(ot, s->shadow);
                    s->shadow += 20;
                }
                s->prim = D_1F800014;
                D_1F800014 += 0xC;
                *(DR_MODE *)s->prim = D_800E4190[i]->mode[1];
                addPrim(ot, s->prim);
                s->prim = D_1F800014;
                D_1F800014 += 0xC;
                SetDrawArea((DR_AREA *)s->prim, &D_800E4190[i]->area[buffer]);
                addPrim(ot, s->prim);
            }
            for (k = 0; k < D_1F800010; k++) {
                if (D_800E4190[i]->size != 0x1000) {
                    D_800E4190[i]->size += 0x100;
                    D_800E4190[i]->offX.w += D_800E4190[i]->stepX;
                    D_800E4190[i]->offY.w += D_800E4190[i]->stepY;
                }
            }
            if (!D_800E4190[i]->w548.bit.noFrame) {
                s->scale.vx = D_800E4190[i]->size;
                s->scale.vy = D_800E4190[i]->size;
                s->scale.vz = 0x1000;
                func_800B0FD4(&s->rot);
                RotMatrix_gte(&s->rot, &s->m);
                s->m.t[0] = D_800E4190[i]->x + (dx = D_800E4190[i]->width / 2 - 160) + D_800E4190[i]->offX.h.hi;
                s->m.t[1] = D_800E4190[i]->y + (dy = (D_800E4190[i]->rows * 13) / 2 - 120) + D_800E4190[i]->offY.h.hi;
                s->m.t[2] = 128;
                ScaleMatrix(&s->m, &s->scale);
                SetRotMatrix(&s->m);
                SetTransMatrix(&s->m);
                for (k = 0; k < 10; k++) {
                    if (D_800E4190[i]->frame[k].poly.r0 + D_1F800010 * 6 < 0x80) {
                        D_800E4190[i]->frame[k].poly.r0 += D_1F800010 * 6;
                        D_800E4190[i]->frame[k].poly.g0 += D_1F800010 * 6;
                        D_800E4190[i]->frame[k].poly.b0 += D_1F800010 * 6;
                    } else {
                        (D_800E4190[i]->frame + k)->poly.r0 = 0x80;
                        (D_800E4190[i]->frame + k)->poly.g0 = 0x80;
                        (D_800E4190[i]->frame + k)->poly.b0 = 0x80;
                    }
                }
                for (k = 0; k < 8; k++) {
                    RotTransPers4(&D_800E4190[i]->frame[k].corners[0], &D_800E4190[i]->frame[k].corners[1], &D_800E4190[i]->frame[k].corners[2], &D_800E4190[i]->frame[k].corners[3], (s32 *)&D_800E4190[i]->frame[k].poly.x0, (s32 *)&D_800E4190[i]->frame[k].poly.x1, (s32 *)&D_800E4190[i]->frame[k].poly.x2, (s32 *)&D_800E4190[i]->frame[k].poly.x3, &s->p, &s->flag);
                    s->prim = D_1F800014;
                    D_1F800014 += 0x28;
                    *(POLY_FT4 *)s->prim = (D_800E4190[i]->frame + k)->poly;
                    addPrim(ot, s->prim);
                    s->prim = D_1F800014;
                    D_1F800014 += 0x28;
                    *(POLY_FT4 *)s->prim = (D_800E4190[i]->frame + k)->poly;
                    ((POLY_FT4 *)s->prim)->tpage = GetTPage(1, 2, 0x380, 0);
                    ((POLY_FT4 *)s->prim)->clut = GetClut(0x100, 0xFE);
                    addPrim(ot, s->prim);
                    s->prim = D_1F800014;
                    D_1F800014 += 0xC;
                    *(DR_TWIN *)s->prim = (D_800E4190[i]->frame + k)->window;
                    addPrim(ot, s->prim);
                }
                if (D_800E4190[i]->w548.bit.face == 1 && D_800E4190[i]->w548.bit.side == 0) {
                    s->faceX = -D_800E4190[i]->width / 2 + 0x1A;
                    s->corners[0].vx = s->faceX + 0x20;
                    s->corners[0].vy = -0x20;
                    s->corners[0].vz = 0;
                    s->corners[1].vx = s->faceX - 0x20;
                    s->corners[1].vy = -0x20;
                    s->corners[1].vz = 0;
                    s->corners[2].vx = s->faceX + 0x20;
                    s->corners[2].vy = 0x20;
                    s->corners[2].vz = 0;
                    s->corners[3].vx = s->faceX - 0x20;
                    s->corners[3].vy = 0x20;
                    s->corners[3].vz = 0;
                } else {
                    s->faceX = D_800E4190[i]->width / 2 - 0x1B;
                    s->corners[0].vx = s->faceX - 0x20;
                    s->corners[0].vy = -0x20;
                    s->corners[0].vz = 0;
                    s->corners[1].vx = s->faceX + 0x20;
                    s->corners[1].vy = -0x20;
                    s->corners[1].vz = 0;
                    s->corners[2].vx = s->faceX - 0x20;
                    s->corners[2].vy = 0x20;
                    s->corners[2].vz = 0;
                    s->corners[3].vx = s->faceX + 0x20;
                    s->corners[3].vy = 0x20;
                    s->corners[3].vz = 0;
                }
                func_800D1164(&D_800E4190[i]->facePoly, D_800E4190[i]->faceU, D_800E4190[i]->faceV, 0x40, 0x40);
                if (D_800E4190[i]->w548.bit.face) {
                    RotTransPers4(&s->corners[0], &s->corners[1], &s->corners[2], &s->corners[3], (s32 *)&D_800E4190[i]->facePoly.x0, (s32 *)&D_800E4190[i]->facePoly.x1, (s32 *)&D_800E4190[i]->facePoly.x2, (s32 *)&D_800E4190[i]->facePoly.x3, &s->p, &s->flag);
                    if (D_800E4190[i]->facePoly.r0 + D_1F800010 * 6 < 0x80) {
                        D_800E4190[i]->facePoly.r0 += D_1F800010 * 6;
                        D_800E4190[i]->facePoly.g0 += D_1F800010 * 6;
                        D_800E4190[i]->facePoly.b0 += D_1F800010 * 6;
                    } else {
                        D_800E4190[i]->facePoly.r0 = 0x80;
                        D_800E4190[i]->facePoly.g0 = 0x80;
                        D_800E4190[i]->facePoly.b0 = 0x80;
                    }
                    s->prim = D_1F800014;
                    D_1F800014 += 0x28;
                    *(POLY_FT4 *)s->prim = D_800E4190[i]->facePoly;
                    addPrim(ot, s->prim);
                    s->prim = D_1F800014;
                    D_1F800014 += 0x28;
                    *(POLY_FT4 *)s->prim = D_800E4190[i]->facePoly;
                    ((POLY_FT4 *)s->prim)->tpage = GetTPage(1, 2, 0x300, 0);
                    ((POLY_FT4 *)s->prim)->clut = GetClut(0, D_800E4190[i]->facePlace + 0xF7);
                    addPrim(ot, s->prim);
                    s->prim = D_1F800014;
                    D_1F800014 += 0xC;
                    *(DR_TWIN *)s->prim = D_800E4190[i]->faceWindow;
                    addPrim(ot, s->prim);
                }
                for (k = 8; k < 10; k++) {
                    RotTransPers4(&D_800E4190[i]->frame[k].corners[0], &D_800E4190[i]->frame[k].corners[1], &D_800E4190[i]->frame[k].corners[2], &D_800E4190[i]->frame[k].corners[3], (s32 *)&D_800E4190[i]->frame[k].poly.x0, (s32 *)&D_800E4190[i]->frame[k].poly.x1, (s32 *)&D_800E4190[i]->frame[k].poly.x2, (s32 *)&D_800E4190[i]->frame[k].poly.x3, &s->p, &s->flag);
                    s->prim = D_1F800014;
                    D_1F800014 += 0x28;
                    *(POLY_FT4 *)s->prim = (D_800E4190[i]->frame + k)->poly;
                    func_8001B7D4(D_8007E7A4, &((POLY_FT4 *)s->prim)->r0, &((POLY_FT4 *)s->prim)->g0, &((POLY_FT4 *)s->prim)->b0);
                    addPrim(ot, s->prim);
                    s->prim = D_1F800014;
                    D_1F800014 += 0x28;
                    *(POLY_FT4 *)s->prim = (D_800E4190[i]->frame + k)->poly;
                    ((POLY_FT4 *)s->prim)->tpage = GetTPage(1, 2, 0x380, 0);
                    ((POLY_FT4 *)s->prim)->clut = GetClut(0x100, 0xFE);
                    func_8001B7D4(D_8007E7A4, &((POLY_FT4 *)s->prim)->r0, &((POLY_FT4 *)s->prim)->g0, &((POLY_FT4 *)s->prim)->b0);
                    addPrim(ot, s->prim);
                    s->prim = D_1F800014;
                    D_1F800014 += 0xC;
                    *(DR_TWIN *)s->prim = (D_800E4190[i]->frame + k)->window;
                    addPrim(ot, s->prim);
                }
            }
        next:;
        }
    }
    func_800267A4(D_8006B230);
    D_1F800010 = num;
}

/* Cut a rectangle so that it is inside another one. */
void func_800D489C(RECT *rect, RECT *limit) {
    if (rect->x >= limit->x + limit->w) {
        rect->x = limit->x;
        rect->y = limit->y;
        rect->w = 0;
        rect->h = 0;
        return;
    }
    if (rect->y >= limit->y + limit->h) {
        rect->x = limit->x;
        rect->y = limit->y;
        rect->w = 0;
        rect->h = 0;
        return;
    }
    if (rect->x < limit->x) {
        rect->w -= limit->x - rect->x;
        rect->x = limit->x;
    }
    if (rect->y < limit->y) {
        rect->h -= limit->y - rect->y;
        rect->y = limit->y;
    }
    if (rect->x + rect->w > limit->x + limit->w) {
        rect->w = limit->x + limit->w - rect->x;
    }
    if (rect->y + rect->h > limit->y + limit->h) {
        rect->h = limit->y + limit->h - rect->y;
    }
}

/* The corners of a rectangle. */
void func_800D49D0(SVECTOR *p, s32 x, s32 y, s32 w, s32 h) {
    p[0].vx = *(s16 *)&x;
    p[0].vy = *(s16 *)&y;
    p[0].vz = 0;
    p[1].vx = *(s16 *)&x + *(s16 *)&w;
    p[1].vy = *(s16 *)&y;
    p[1].vz = 0;
    p[2].vx = *(s16 *)&x;
    p[2].vy = *(s16 *)&y + *(s16 *)&h;
    p[2].vz = 0;
    p[3].vx = *(s16 *)&x + *(s16 *)&w;
    p[3].vy = *(s16 *)&y + *(s16 *)&h;
    p[3].vz = 0;
}

/* Open a window with a text. Window 4 is the list of the key items.
 * flags: 0x10: no frame, 0x20: it is open at once, 0x100, 0x200: the letters fade in, out, 0x400: it stays when the speaker is off the screen, 0x800, 0x1000: the face is on the right, left.
 * It grows from (fromX, fromY), where the speaker is. The frame has ten parts (table D_800E1DC4): four corners, four sides and two halves of the inside. */
void func_800D4A10(s16 window, s16 text, s16 x, s16 y, s16 columns, s16 rows, s16 texX, s16 texY, u16 flags, s16 speaker, s16 width, s32 fromX, s32 fromY, s32 place, s32 face, s32 under, s32 side) {
    s32 i, j, n, vx, vy, du, dv, px, py, dw, dh;
    RECT rc;
    POLY_FT4 *q;

    if (window != 4) {
        func_800D5BF4();
        for (i = 0; i < 4; i++) {
            if (D_800E3A04[i] != 0) {
                D_800E4190[i]->order++;
            }
        }
    }
    D_800E3A04[window] = 1;
    D_800E4190[window] = func_8003D8F4(0x54C, 0, 2);
    if (window != 4) {
        D_800E4190[window]->letters = func_8003D8F4(columns * ((rows * 5) << 2) * 4, 0, 2);
        D_800E4190[window]->w2C = func_8003D8F4(columns * (rows << 1) * 4, 0, 2);
        n = columns * rows * 2;
    } else {
        D_800E4190[4]->letters = func_8003D8F4(0x5280, 0, 2);
        D_800E4190[4]->w2C = func_8003D8F4(0x840, 0, 2);
        n = 0x420;
    }
    D_800E4190[window]->lineEnds = func_8003D8F4((rows + 2) * 2, 0, 2);
    for (j = 0; j < rows + 1; j++) {
        D_800E4190[window]->lineEnds[j] = 0;
    }
    D_800E4190[window]->letterX = D_800E4190[window]->x = x;
    D_800E4190[window]->letterY = D_800E4190[window]->y = y;
    D_800E4190[window]->columns = columns;
    D_800E4190[window]->rows = rows;
    D_800E4190[window]->texX = D_800E4190[window]->firstTexX = texX;
    D_800E4190[window]->texY = texY;
    D_800E4190[window]->row = D_800E4190[window]->loading = D_800E4190[window]->progress = D_800E4190[window]->w548.bit.scrolls = D_800E4190[window]->w548.bit.asks = D_800E4190[window]->pause = D_800E4190[window]->w548.bit.number = D_800E4190[window]->w548.bit.shadow = D_800E4190[window]->w548.bit.nest = 0;
    D_800E4190[window]->w548.bit.under = under;
    D_800E4190[window]->redLetter = -1;
    D_800E4190[window]->speed = 0x80;
    D_800E4190[window]->speaker = speaker;
    D_800E4190[window]->object = D_800E6474;
    D_800E4190[window]->width = width;
    D_800E4190[window]->w548.bit.noChoice = 1;
    D_800E4190[window]->w548.bit.busy = 1;
    D_800E4190[window]->w548.bit.face = face;
    D_800E4190[window]->w548.bit.side = side;
    if (flags & 0x1000) {
        D_800E4190[window]->w548.bit.side = 0;
    }
    if (flags & 0x800) {
        D_800E4190[window]->w548.bit.side = 1;
    }
    D_800E4190[window]->r = D_800E4190[window]->g = D_800E4190[window]->b = 0x80;
    D_800E4190[window]->w548.bit.waits = 1;
    D_800E4190[window]->order = 0;
    if (!(flags & 0x400)) {
        D_800E4190[window]->w548.bit.stays = 0;
    } else {
        D_800E4190[window]->w548.bit.stays = 1;
    }
    D_800E4190[window]->texWindow[0].x = 0;
    D_800E4190[window]->texWindow[0].y = 0;
    D_800E4190[window]->texWindow[0].w = 0xFF;
    D_800E4190[window]->texWindow[0].h = 0xFF;
    D_800E4190[window]->texWindow[1].x = 0;
    D_800E4190[window]->texWindow[1].y = 0;
    D_800E4190[window]->texWindow[1].w = 0xFF;
    D_800E4190[window]->texWindow[1].h = 0xFF;
    if (flags & 0x300) {
        SetDrawMode(&D_800E4190[window]->mode[0], 0, 0, GetTPage(0, 1, texX, 0), &D_800E4190[window]->texWindow[0]);
        SetDrawMode(&D_800E4190[window]->mode[1], 0, 0, GetTPage(0, 2, texX, 0), &D_800E4190[window]->texWindow[1]);
    } else {
        SetDrawMode(&D_800E4190[window]->mode[0], 0, 0, GetTPage(0, 0, texX, 0), &D_800E4190[window]->texWindow[0]);
        SetDrawMode(&D_800E4190[window]->mode[1], 0, 0, GetTPage(0, 0, texX, 0), &D_800E4190[window]->texWindow[1]);
        D_800E4190[window]->w548.bit.shadow = 1;
    }
    D_800E4190[window]->area[0].x = x;
    D_800E4190[window]->area[0].y = y;
    D_800E4190[window]->area[0].w = width;
    D_800E4190[window]->area[0].h = rows * 13;
    D_800E4190[window]->area[1].x = x + 0x140;
    D_800E4190[window]->area[1].y = y;
    D_800E4190[window]->area[1].w = width;
    D_800E4190[window]->area[1].h = rows * 13;
    D_800E4190[window]->screen[0].x = 0;
    D_800E4190[window]->screen[0].y = 0;
    D_800E4190[window]->screen[0].w = 0x140;
    D_800E4190[window]->screen[0].h = 0xE0;
    D_800E4190[window]->screen[1].x = 0x140;
    D_800E4190[window]->screen[1].y = 0;
    D_800E4190[window]->screen[1].w = 0x140;
    D_800E4190[window]->screen[1].h = 0xE0;
    func_800D489C(&D_800E4190[window]->area[0], &D_800E4190[window]->screen[0]);
    func_800D489C(&D_800E4190[window]->area[1], &D_800E4190[window]->screen[1]);
    if (!(flags & 0x20)) {
        D_800E4190[window]->size = 0;
        vx = (fromX - x) << 16;
        D_800E4190[window]->offX.w = vx;
        vy = (fromY - y) << 16;
        D_800E4190[window]->offY.w = vy;
        D_800E4190[window]->stepX = -vx / 16;
        D_800E4190[window]->stepY = -vy / 16;
    } else {
        D_800E4190[window]->size = 0x1000;
        D_800E4190[window]->offX.w = D_800E4190[window]->offY.w = D_800E4190[window]->stepX = D_800E4190[window]->stepY = 0;
    }
    D_800E4190[window]->light = 0x7F;
    D_800E4190[window]->facePlace = place;
    q = &D_800E4190[window]->facePoly;
    func_80011574(q);
    q->r0 = 0;
    q->g0 = 0;
    q->b0 = 0;
    q->tpage = GetTPage(1, 1, 0x300, 0);
    q->clut = GetClut(0, place + 0xF3);
    func_80011474(q, 1);
    D_800E4190[window]->faceU = (place & 1) << 6;
    D_800E4190[window]->faceV = (place >> 1) << 6;
    rc.x = 0;
    rc.y = 0;
    rc.w = 0xFF;
    rc.h = 0xFF;
    SetTexWindow(&D_800E4190[window]->faceWindow, &rc);
    if (!(flags & 0x100)) {
        D_800E4190[window]->w548.bit.fadesIn = 0;
    } else {
        D_800E4190[window]->w548.bit.fadesIn = 1;
        D_800E4190[window]->light = 0;
    }
    if (!(flags & 0x200)) {
        D_800E4190[window]->w548.bit.fades = 0;
    } else {
        D_800E4190[window]->w548.bit.fades = 1;
    }
    if (!(flags & 0x10)) {
        D_800E4190[window]->w548.bit.noFrame = 0;
    } else {
        D_800E4190[window]->w548.bit.noFrame = 1;
    }
    D_800E257C[D_800E6474].answer = 0xFF;
    for (j = 0; j < n; j++) {
        func_80011614(&D_800E4190[window]->letters[j]);
        (D_800E4190[window]->letters + j)->r0 = 0;
        (D_800E4190[window]->letters + j)->g0 = 0;
        (D_800E4190[window]->letters + j)->b0 = 0;
        D_800E4190[window]->w2C[j] = 0;
        (D_800E4190[window]->letters + j)->w = (D_800E4190[window]->letters + j)->h = 0xB;
        if (flags & 0x300) {
            func_80011474(&D_800E4190[window]->letters[j], 1);
        }
    }
    width += 8;
    D_800E4190[window]->text = (u8 *)D_800E41B8 + D_800E41B8[text].start;
    D_800E4190[window]->textEnd = (u8 *)D_800E41B8 + D_800E41B8[text + 1].start;
    D_800E4190[window]->nletters = 0;
    D_800E4190[window]->plane = 0;
    for (i = 0; i < 10; i++) {
        dv = 0;
        du = 0;
        j = i * 7;
        (D_800E4190[window]->frame + i)->texWindow.x = D_800E1DC4[j];
        (D_800E4190[window]->frame + i)->texWindow.y = D_800E1DC4[j + 1];
        (D_800E4190[window]->frame + i)->texWindow.w = D_800E1DC4[j + 2];
        (D_800E4190[window]->frame + i)->texWindow.h = D_800E1DC4[j + 3];
        func_80011574(&(D_800E4190[window]->frame + i)->poly);
        (D_800E4190[window]->frame + i)->poly.r0 = 0;
        (D_800E4190[window]->frame + i)->poly.g0 = 0;
        (D_800E4190[window]->frame + i)->poly.b0 = 0;
        D_800E4190[window]->frame[i].poly.clut = GetClut(0x100, 0xFD);
        D_800E4190[window]->frame[i].poly.tpage = GetTPage(1, 1, 0x380, 0);
        func_80011474(&(D_800E4190[window]->frame + i)->poly, 1);
        px = 0;
        dh = 0;
        dw = 0;
        py = -4;
        switch (D_800E1DC4[j + 6]) {
        case 0:
            (D_800E4190[window]->frame + i)->texWindow.x = 0;
            (D_800E4190[window]->frame + i)->texWindow.y = 0;
            (D_800E4190[window]->frame + i)->texWindow.w = 0xFF;
            (D_800E4190[window]->frame + i)->texWindow.h = 0xFF;
            if (rows == 1) {
                dh -= 5;
            }
            break;
        case 1:
            (D_800E4190[window]->frame + i)->texWindow.x = 0;
            (D_800E4190[window]->frame + i)->texWindow.y = 0;
            (D_800E4190[window]->frame + i)->texWindow.w = 0xFF;
            (D_800E4190[window]->frame + i)->texWindow.h = 0xFF;
            px = width;
            if (rows == 1) {
                dh -= 5;
            }
            break;
        case 2:
            (D_800E4190[window]->frame + i)->texWindow.x = 0;
            (D_800E4190[window]->frame + i)->texWindow.y = 0;
            (D_800E4190[window]->frame + i)->texWindow.w = 0xFF;
            (D_800E4190[window]->frame + i)->texWindow.h = 0xFF;
            py = rows * 13 + 4;
            if (rows == 1) {
                py += 6;
                dh -= 6;
                dv = 6;
            }
            break;
        case 3:
            (D_800E4190[window]->frame + i)->texWindow.x = 0;
            (D_800E4190[window]->frame + i)->texWindow.y = 0;
            (D_800E4190[window]->frame + i)->texWindow.w = 0xFF;
            (D_800E4190[window]->frame + i)->texWindow.h = 0xFF;
            px = width;
            py = rows * 13 + 4;
            if (rows == 1) {
                py += 6;
                dh -= 6;
                dv = 6;
            }
            break;
        case 4:
            px += 0x10;
            dw = width - D_800E1DC4[j + 2] - 0x20;
            break;
        case 5:
            px += 0x10;
            py = rows * 13 + 4;
            dw = width - D_800E1DC4[j + 2] - 0x20;
            break;
        case 6:
            py += 0x10;
            dh = rows * 13 - D_800E1DC4[j + 3] - 0x18;
            if (rows == 1) {
                dh = -0x10;
            }
            break;
        case 7:
            py += 0x10;
            px = width;
            dh = rows * 13 - D_800E1DC4[j + 3] - 0x18;
            if (rows == 1) {
                dh = -0x10;
            }
            break;
        case 8:
            px -= 4;
            py -= 4;
            dw = (width + 8) / 2 - D_800E1DC4[j + 2];
            dh = rows * 13 - D_800E1DC4[j + 3] + 0x10;
            break;
        case 9:
            py -= 4;
            px = (width + 8) / 2 - 4;
            du = (width + 8) / 2;
            dw = du - D_800E1DC4[j + 2];
            dh = rows * 13 - D_800E1DC4[j + 3] + 0x10;
            break;
        default:
            px = 0;
            py = 0;
            break;
        }
        SetTexWindow(&D_800E4190[window]->frame[i].window, &D_800E4190[window]->frame[i].texWindow);
        func_800D49D0(D_800E4190[window]->frame[i].corners, px + (D_800E1DC4[j] - D_800E1DC4[j + 4]) - width / 2, py + (D_800E1DC4[j + 1] - D_800E1DC4[j + 5]) - (rows * 13) / 2, D_800E1DC4[j + 2] + dw, D_800E1DC4[j + 3] + dh);
        (D_800E4190[window]->frame + i)->poly.u0 = D_800E1DC4[j] + du;
        (D_800E4190[window]->frame + i)->poly.v0 = D_800E1DC4[j + 1] + dv;
        (D_800E4190[window]->frame + i)->poly.u1 = D_800E1DC4[j] + D_800E1DC4[j + 2] + dw + du;
        (D_800E4190[window]->frame + i)->poly.v1 = D_800E1DC4[j + 1] + dv;
        (D_800E4190[window]->frame + i)->poly.u2 = D_800E1DC4[j] + du;
        (D_800E4190[window]->frame + i)->poly.v2 = D_800E1DC4[j + 1] + D_800E1DC4[j + 3] + dh + dv;
        (D_800E4190[window]->frame + i)->poly.u3 = D_800E1DC4[j] + D_800E1DC4[j + 2] + dw + du;
        (D_800E4190[window]->frame + i)->poly.v3 = D_800E1DC4[j + 1] + D_800E1DC4[j + 3] + dh + dv;
    }
}

/* Number the open windows again, the newest is 0. */
void func_800D5BF4(void) {
    s16 list[4];
    s32 n = 0;
    s32 k, j;

    for (k = 0; k < 4; k++) {
        for (j = 0; j < 4; j++) {
            if (D_800E3A04[j] != 0 && D_800E4190[j]->order == k) {
                list[n++] = j;
            }
        }
    }
    for (k = 0; k < n; k++) {
        D_800E4190[list[k]]->order = k;
    }
}

/* Columns of a text, at most 22. */
s32 func_800D5CC0(s32 text) {
    s32 columns = D_800E41B8[text].columns;

    if (columns >= 0x17) {
        columns = 0x16;
    }
    return columns;
}

/* Bytes that the first n letters of a text take. A letter from 0xF8 on has two bytes. */
s32 func_800D5CF0(u8 *text, s32 n) {
    s32 off = 0;
    s32 i = 0;

    do {
        u8 c = text[off];

        if (c < 0x20) {
            break;
        }
        if (c < 0xF8) {
            off++;
        } else {
            off += 2;
        }
    } while (++i < n);
    return off;
}

/* A letter as a capital. */
s32 func_800D5D3C(s32 letter) {
    if ((u32)(letter - 0x4C) < 0x1A) {
        letter -= 0x1A;
    } else {
        switch (letter) {
        case 0x90:
            letter = 0x85;
            break;
        case 0x9D:
            letter = 0x8C;
            break;
        case 0xA1:
            letter = 0x8A;
            break;
        case 0x95:
            letter = 0x88;
            break;
        case 0x99:
            letter = 0xA6;
            break;
        }
    }
    return letter;
}

/* The first n letters of a name. */
static __inline__ void cutName(u8 *p, s32 n) {
    *(NameText *)D_800E64F8 = *(NameText *)p;
    D_800E64F8[func_800D5CF0(p, n)] = 0;
}

/* Width of a name or word in dots, as the window will show it (see func_800D1208). */
s32 func_800D5DA8(s32 group, s32 n, s32 window, s32 speaker) {
    s32 width = 0;
    u8 *s;
    s32 end, letter;

    if (group == 1) {
        if (n & 0x80) {
            if (n == 0x83) {
                s = func_800CF764(group, 0xD);
                cutName(s, 3);
            } else {
                if (D_8006EBC8.chars[0].portrait == 0x31 && D_800E3A50.bits.bit.ownName == 0) {
                    s = func_800CF764(group, 0x31);
                } else {
                    s = func_800CF764(group, 0);
                }
                cutName(s, n - 0x80);
            }
            s = D_800E64F8;
        } else {
            s = func_800CF764(group, n);
        }
        if (D_800E4178[window] != 0) {
            *(CharName *)D_800E64F8 = *(CharName *)s;
            end = func_800D5CF0(s, 6);
            letter = D_800E64F8[end - 1];
            if ((u8)letter != 0x3A && (u8)letter != 0x4A && (u8)letter != 0x54 && (u8)letter != 0x64) {
                if ((u32)(letter - 0x32) < 0x1A) {
                    if (D_800E4178[window] == 1) {
                        D_800E64F8[end] = 0x4A;
                    } else {
                        D_800E64F8[end] = 0x3A;
                    }
                } else {
                    if (D_800E4178[window] == 1) {
                        D_800E64F8[end] = 0x64;
                    } else {
                        D_800E64F8[end] = 0x54;
                    }
                }
                D_800E64F8[end + 1] = 0;
                s = D_800E64F8;
            }
            D_800E4178[window] = 0;
        }
    } else {
        s = func_800CF764(group, n);
    }
    while (1) {
        if (*s < 0x20) {
            switch (*s) {
            case 8:
                s++;
                width += func_800D5DA8(1, *s, window, speaker);
                s++;
                break;
            case 4:
            case 5:
            case 0xE:
            case 0xF:
            case 0x16:
            case 0x17:
            case 0x1C:
            case 0x1E:
                s += 2;
                break;
            default:
                D_800E39B0[window] = 0;
                D_800E4178[window] = 0;
                return width;
            }
        } else {
            if (D_800E4188[window] == 1) {
                goto kana;
            }
            switch (D_800E39B0[window]) {
            case 0:
            plain:
                width += D_80072580[(*s - 0x20) & 0xFF];
                s++;
                break;
            case 2:
            kana:
                width += D_80072580[(func_800D5D3C(*s) - 0x20) & 0xFF];
                s++;
                break;
            case 3:
                if (speaker != 0x23) {
                    goto plain;
                }
            case 1:
                width += D_80072580[(func_800D5D3C(*s++) - 0x20) & 0xFF];
                D_800E39B0[window] = 0;
                break;
            }
        }
    }
}

__asm__(".section .rodata\n.word 0\n.section .text"); /* the next jump table is in the file of the game after a word that nothing uses */

/* Width of the longest line of a text in dots. Character 8 speaks in capitals only. */
s32 func_800D6194(s32 text, s32 speaker, s32 window) {
    u8 *s, *end;
    s32 max, width, n;

    s = (u8 *)D_800E41B8 + D_800E41B8[text].start;
    end = (u8 *)D_800E41B8 + D_800E41B8[text + 1].start;
    D_800E39B0[window] = 0;
    D_800E4178[window] = 0;
    if (speaker == 8) {
        D_800E4188[window] = 1;
    } else {
        D_800E4188[window] = 0;
    }
    max = 0;
    width = 0;
    do {
        if (*s < 0x20) {
            switch (*s) {
            case 0:
            case 2:
                width += 12;
            case 1:
                if (width >= max) {
                    max = width;
                }
                width = 0;
                s++;
                break;
            case 3:
            case 0x1F:
                s++;
                break;
            case 6:
                if (width >= max) {
                    max = width;
                }
                width = 0;
            case 4:
            case 5:
            case 0xE:
            case 0xF:
            case 0x16:
            case 0x17:
            skip2:
                s += 2;
                break;
            case 7:
                s++;
                width += func_800D5DA8(0, s[0] | (s[1] << 8), window, speaker);
                s += 2;
                break;
            case 0x19:
                s++;
                width += func_800D5DA8(0, func_800B5B34(*s * 2 + 0x1A), window, speaker);
                s++;
                break;
            case 0x1B:
                s++;
                width += func_800D5DA8(3, func_80022238(0, *s), window, speaker);
                s++;
                break;
            case 8:
                s++;
                width += func_800D5DA8(1, *s, window, speaker);
                s++;
                break;
            case 0x15:
                s++;
                n = func_800B5B34(*s * 2 + 0x1A);
                if (n < 0x2C) {
                    if (D_8006EBC8.chars[n].portrait == 0x31 && D_800E3A50.bits.bit.ownName == 0) {
                        n = 0x31;
                    }
                } else {
                    n = 0;
                }
                width += func_800D5DA8(1, n, window, speaker);
                s++;
                break;
            case 0x18:
                s++;
                n = D_8007E6C0[*s];
                if (n == 0xFF) {
                    n = 0;
                }
                if (D_8006EBC8.chars[n].portrait == 0x31 && D_800E3A50.bits.bit.ownName == 0) {
                    width += func_800D5DA8(1, 0x31, window, speaker);
                } else {
                    width += func_800D5DA8(1, D_8007E6C0[*s], window, speaker);
                }
                s++;
                break;
            case 9:
                s += 3;
                break;
            case 0xA:
                width += 0x48;
                goto skip2;
            case 0xB:
                width += 0x30;
                goto skip2;
            case 0x10:
                width -= 0x50;
                goto skip2;
            case 0x1C:
                s++;
                D_800E39B0[window] = *s++ + 1;
                break;
            case 0x1E:
                s++;
                D_800E4178[window] = *s++ + 1;
                break;
            case 0x12:
                s++;
                width += func_800D5DA8(*s + 6, speaker, window, speaker);
                s++;
                break;
            }
        } else {
            if (D_800E4188[window] == 1) {
                width += D_80072580[(func_800D5D3C(*s) - 0x20) & 0xFF];
            } else {
                width += D_80072580[(*s - 0x20) & 0xFF];
            }
            s++;
        }
    } while (s < end);
    return max;
}

/* Rows of a text. */
u16 func_800D65A8(s32 text) {
    return D_800E41B8[text].rows;
}

/* Put a letter of the font (11 x 12, a bit for each dot) into a picture with 4 bits for each dot, in one of its four planes. */
void func_800D65C4(void *dst, Glyph *glyph, s32 plane) {
    u16 *src = (u16 *)glyph;
    s32 hi = 0x10 << plane;
    s32 lo = 1 << plane;
    s32 i, j;

    for (i = 0; i < 12; i++) {
        u32 bits = *src;

        for (j = 0; j < 11; j++) {
            if (bits & 0x8000) {
                if (j & 1) {
                    ((u8 *)dst)[i * 8 + (j >> 1)] |= hi;
                } else {
                    ((u8 *)dst)[i * 8 + (j >> 1)] |= lo;
                }
            }
            bits <<= 1;
        }
        src++;
    }
}

/* Square opens the list of the key items, if nothing else is going on. */
void func_800D664C(void) {
    if (D_800E3A08 == 0 && func_800CF2E8() == 0 && func_800CF354() == 0 && !((D_800E411C >> 1) & 1) && D_800E39E0 == 0 && D_800E3A1A == 0 && D_800E41D8 == 0 && D_800E41D3 == 0
        && D_800E41D9 == 0 && D_800E5049 == 0 && D_800E5460 == 0 && D_800E41D2 == 0 && D_800E41A4 == 0 && (D_800E5620 & 0x80)) {
        func_800D4A10(4, 0, 0x28, 0x78, 0x14, 6, 0x280, 0x4E, 0, 0, 0xF0, 0x28, 0x78, 0xFF, 0, 0, 0);
    }
}

/* End the effect that belongs to the movie. */
void func_800D67B0(void) {
    if (D_800E1E50 != 0) {
        func_80029F58(D_800E1E50);
    }
}

/* Start the effect that belongs to the movie, if there is one ("mo1" or "mo2" and a letter). */
void func_800D67DC(void) {
    s32 name = 0x61326F6D;
    Resource *res;

    D_800E1E50 = 0;
    if (D_8006B47A == 1) {
        name = 0x61316F6D;
    }
    res = func_80041F0C(0x10, name + (D_800E5760.number << 24));
    D_800E1E50 = res;
    if (res != 0) {
        D_1F800010 = 4;
        func_8002A200(func_80041F6C(res), res->name);
    }
}

/* Run the effect again for the picture that comes now. */
void func_800D686C(void) {
    void *task = 0;

    if (D_800E1E50 != 0) {
        D_1F800010 = 4;
        while ((task = func_8003BE00(task, func_8002A300)) != 0) {
            if (((void **)task)[1] == func_80041F6C(D_800E1E50)) {
                func_8002A300(task);
            }
        }
    }
}

/* Wait until everything is drawn and for the next frame. */
void func_800D6900(void) {
    DrawSync(0);
    VSync(0);
}

/* Use the camera of the movie. */
void func_800D6928(void) {
    FieldMap *map = &D_800E2508;
    s32 h = D_800E6804;

    map->camera = D_800E6708;
    map->distance = h;
    func_800267A4(h);
    func_80033074(map->distance);
}

/* A movie that plays while the field goes on.
 * 0: the next picture and its camera, 3: which part of the VRAM is shown; a line of a picture with 24 bits for each dot is 480 wide there and not 320. */
s32 func_800D69B0(s32 mode) {
    s32 mode2, w;
    s32 unused[2]; /* FAKE: unused stack slot */

    if (D_800E41B4 == 0) {
        return;
    }
    switch (mode) {
    case 0:
        if (D_800E5760.mode != 1) {
            return;
        }
        if (D_1F800010) {
            func_800DB70C();
        }
        func_800D6928();
        if (D_800E5760.h2E) {
            func_800DAB50(D_800E5760.h30, 0, 0, 0x140, 0);
            D_800E5760.h2E = 0;
        } else if ((D_800E673C & 1) && !(D_800E6728 < D_800E5760.last - 8)) {
            func_800DAB50(0, 0, 0, 0x140, 0);
        }
        break;
    case 3:
        mode2 = D_800E5760.mode;
        if (mode2 != 1) {
            return;
        }
        if (D_800E1E58) {
            w = 0x1E0;
        } else {
            w = 0x140;
        }
        D_800E14C0 = w;
        if (D_800E1E54 == 0) {
            D_8007EE88[D_800E3A44].disp.isrgb24 = D_800E673C & 1;
            SetDefDrawEnv(&D_8007EE88[D_800E3A44].draw, w * D_800E3A44, 0, 0x140, 0xE0);
            D_8007EE88[D_800E3A44].draw.ofs[0] = D_800E39E4[0] + w * D_800E3A44;
            D_8007EE88[D_800E3A44].draw.ofs[1] = D_800E39E4[1];
            D_8007EE88[D_800E3A44].disp.disp.x = (mode2 - D_800E3A44) * w;
        } else {
            D_800E1E54--;
        }
        break;
    }
}

/* Clear a part of the VRAM. */
void func_800D6BD4(s32 x, s32 y, s32 w, s32 h) {
    RECT r;

    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
}

/* Move a part of the VRAM. */
void func_800D6C18(s32 x, s32 y, s32 w, s32 h, s32 toX, s32 toY) {
    RECT r;

    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    MoveImage(&r, toX, toY);
    DrawSync(0);
}

/* Copy a part of the VRAM to memory. */
void func_800D6C58(s32 x, s32 y, s32 w, s32 h, void *p) {
    RECT r;

    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    StoreImage(&r, p);
    DrawSync(0);
}

/* Copy a part of the VRAM back from memory. */
void func_800D6C94(s32 x, s32 y, s32 w, s32 h, void *p) {
    RECT r;

    r.x = x;
    r.y = y;
    r.w = w;
    r.h = h;
    LoadImage(&r, p);
    DrawSync(0);
}

/* Tell the CD code which kind of movie comes. */
void func_800D6CD0(void) {
    if (D_800E5760.kind == 0) {
        func_8004582C(2);
    } else {
        func_8004582C(3);
    }
}

/* The next color of a picture with 24 bits for each dot, as 5 bits. */
u32 func_800D6D04(void) {
    s32 n = D_800E65C0;
    u32 v, r;

    if (!(n & 3)) {
        D_800E65C4 = *D_800E65C8++;
    }
    v = D_800E65C4;
    D_800E65C0 = n + 1;
    r = v & 0xFF;
    D_800E65C4 = v >> 8;
    if (r != 0) {
        r >>= 3;
    }
    return r;
}

/* Change the last picture of the movie from 24 to 15 bits for each dot, 5 strips of 64 dots. */
void func_800D6D68(void) {
    RECT r;
    DR_STP stp;
    u32 *film, *dots;
    s32 i, j;

    SetDrawStp(&stp, 0);
    DrawPrim(&stp);
    DrawSync(0);
    film = (u32 *)func_8003D8F4(0xA800, 0, 2);
    dots = (u32 *)func_8003D8F4(0x7000, 0, 2);
    for (i = 0; i < 5; i++) {
        r.x = i * 0x60 + 0x1E0;
        r.y = 0;
        r.w = 0x60;
        r.h = 0xE0;
        StoreImage((void *)&r, film);
        DrawSync(0);
        D_800E65C8 = film;
        D_800E65CC = dots;
        D_800E65C0 = 0;
        for (j = 0; j < 0x1C00; j++) {
            u32 v = func_800D6D04();

            v |= func_800D6D04() << 5;
            v |= func_800D6D04() << 10;
            v |= func_800D6D04() << 16;
            v |= func_800D6D04() << 21;
            v |= func_800D6D04() << 26;
            *D_800E65CC = v;
            D_800E65CC++;
        }
        r.x = i << 6;
        r.y = 0;
        r.w = 0x40;
        r.h = 0xE0;
        LoadImage((void *)&r, dots);
        DrawSync(0);
    }
    func_8003D504(film);
    func_8003D504(dots);
}

/* Play the movie D_800E5760. Mode 1: the field goes on behind it (camera and objects), 0: only the movie.
 * flags: 4: D_800E418D stays 0, 8: the area comes slowly out of the last picture, 0x40: the picture is cleared each frame, 0x200: a button ends it after 8 frames. All buttons of the soft reset together start the game again. */
void func_800D6F08(void) {
    RECT r;
    MATRIX save;
    s32 old, ends, left;

    func_800D6900();
    func_8004B138(0x20);
    ends = 0;
    left = 8;
    D_800E6728 = 0;
    D_800E6804 = D_800E2508.distance;
    save = D_800E2508.camera;
    D_800E6708 = D_800E2508.camera;
    D_800E5760.h26 = 0;
    old = D_800E2508.distance;
    func_800D6CD0();
    D_800E673C = 1;
    D_800E1E58 = 0;
    if (D_800E5760.h34 != 0) {
        D_800E5760.flags |= 8;
    }
    switch (D_800E5760.mode) {
    case 1:
        D_800E673C = 0;
        D_800E5760.h2A = 0;
        func_800D6900();
        func_800D6C58(0x380, 0, 0x40, 0x100, D_80076698);
        D_800E5760.x0 = 0;
        D_800E5760.y0 = 0;
        D_800E5760.x1 = 0x140;
        D_800E5760.y1 = 0;
        func_800DA9BC();
        func_800D6CD0();
        D_800E1E58 = 1;
        func_800DB300(D_800E5760.file + 2, D_800E5760.first, D_800E5760.w1C, D_800E5760.last, 1, D_800E5760.kind, D_800E5760.h2A, D_800E5760.h26, D_800E5760.x0, D_800E5760.y0, D_800E5760.x1, D_800E5760.y1, D_800E5760.volume);
        D_800E41B4 = 1;
        D_800E1E54 = 1;
        func_800D67DC();
        if (!(D_800E5760.flags & 0x40)) {
            D_800E3A50.bits.w |= 0x20;
        } else {
            D_800E3A50.bits.w &= ~0x20;
        }
        if (!(D_800E5760.flags & 4)) {
            D_800E418D = 1;
        } else {
            D_800E418D = 0;
        }
        D_1F800010 = -1;
        do {
            D_8007EE10 = VSync(-1) - 4;
            func_800A77C4();
            if (ends != 0) {
                if (left != 0) {
                    left--;
                } else {
                    D_800E5760.stop = 1;
                }
            }
            if (((D_800E5760.flags & 0x200) || D_8006B3F4) && D_800E5620 != 0 && ends == 0) {
                ends = 1;
                func_8004AFC4(0x14, 0);
            }
            if (D_800E5760.stop != 0) {
                if (!(D_800E673C & 1)) {
                    func_800A77C4();
                    break;
                }
                func_800DAB50(0, 0, 0, 0x140, 0);
            }
        } while (D_800E6728 < D_800E5760.last - 2);
        func_800D6900();
        func_800DBEE0();
        func_800D6900();
        if (D_800E1E58 != 0) {
            r.x = 0;
            r.y = 0;
            r.w = 0x3C0;
            r.h = 0xE0;
        } else {
            r.x = 0;
            r.y = 0;
            r.w = 0x280;
            r.h = 0xE0;
        }
        func_800D6900();
        D_800E3A44 = 0;
        func_800A748C();
        D_800E14C0 = 0x140;
        func_800A5188();
        r.x = 0;
        r.y = 0;
        r.w = 0x140;
        r.h = 0xE0;
        MoveImage(&r, 0x140, 0);
        func_800D6C94(0x380, 0, 0x40, 0x100, D_80076698);
        D_800E41B4 = 0;
        D_800E418D = 0;
        D_800E3A50.bits.w &= ~0x20;
        func_8004B16C(0x20);
        break;
    case 0:
        func_800D6C58(0x380, 0, 0x40, 0x100, D_80076698);
        func_8003CCB0();
        D_800E5760.x0 = 0x140;
        D_800E5760.y0 = 0;
        D_800E5760.x1 = 0;
        D_800E5760.y1 = 0;
        D_800E1E58 = 1;
        D_800E5760.h2A = 1;
        func_800DA9BC();
        D_1F800010 = -1;
        func_800D67DC();
        func_800DB300(D_800E5760.file + 2, D_800E5760.first, D_800E5760.w1C, D_800E5760.last, 1, D_800E5760.kind, D_800E5760.h2A, D_800E5760.h26, D_800E5760.x0, D_800E5760.y0, D_800E5760.x1, D_800E5760.y1, D_800E5760.volume);
        while (1) {
            func_800DB70C();
            if (D_800E6760 != 2) {
                func_800D686C();
            }
            func_8002B6C0();
            func_800A71F0();
            DrawSync(0);
            D_800E66F8 = 1;
            while (D_800E66F8 != 0) {
            }
            if (ends != 0) {
                if (left == 0) {
                    break;
                }
                left--;
            }
            if (((D_800E5760.flags & 0x200) || D_8006B3F4) && D_800E5620 != 0 && ends == 0) {
                ends = 1;
                func_8004AFC4(0x14, 0);
            }
            if (D_800E6728 >= D_800E5760.last - 2) {
                break;
            }
            if ((D_8007E9F0 & 0x90F) == 0x90F) {
                func_8004B16C(0);
                func_800D6900();
                func_8004A26C(0, 0xFFFFFF);
                func_800DBEE0();
                func_8003CB78(0x1C000, 0);
                func_800A7164();
                func_800D6900();
                func_800D67B0();
                func_8003F63C();
            }
        }
        func_800D6900();
        func_800DBEE0();
        if (D_8007E6E8 == 8) {
            func_8003CB78(0x20000, 0);
        } else {
            func_8003CB78(0x1C000, 0);
        }
        func_800D6900();
        if (!(D_800E5760.flags & 8)) {
            func_8004B16C(0x20);
            r.x = 0;
            r.y = 0;
            r.w = 0x3C0;
            r.h = 0xE0;
            ClearImage(&r, 0, 0, 0);
            func_800D6900();
            func_800A5188();
            func_800D6C94(0x380, 0, 0x40, 0x100, D_80076698);
        } else {
            if (D_800E3A44 == 1) {
                r.x = 0;
                r.y = 0;
                r.w = 0x1E0;
                r.h = 0xE0;
                MoveImage2(&r, 0x1E0, 0);
                func_800D6900();
                func_800A748C();
                D_8007EE88[D_800E3A44].disp.isrgb24 = D_800E673C & 1;
                D_8007EE88[D_800E3A44].disp.disp.x = ((D_800E3A44 + 1) & 1) * 480;
                PutDispEnv(&D_80086FB4->disp);
            }
            func_800D6D68();
            func_800D6900();
            func_800A748C();
            func_800D6900();
            func_800A5188();
            r.x = 0;
            r.y = 0;
            r.w = 0x140;
            r.h = 0xE0;
            MoveImage2(&r, 0x140, 0);
            MoveImage2(&r, 0x280, 0);
            if (D_800E5760.h34 != 0) {
                func_8004B16C(0);
                func_800D6900();
                func_8004A26C(0, 0xFFFFFF);
                func_800B5B98(8, D_8007E6E8);
                D_800E39E8 = 1;
                D_8007E6E8 = D_800E5760.area;
                D_800E3A19 = D_800E5760.entrance;
                func_800B5B98(2, D_800E5760.entrance);
                while (func_800A565C(D_8007E6E8) != 0) {
                }
                func_8001B0F8(1);
                func_800D8FB4(1, 1, 0xA0);
                D_800724FC = 1;
                D_800E3D50 = 0;
                func_800AA3C8();
            } else {
                func_8004B16C(0x20);
                func_8001B0F8(1);
                func_800D8FB4(1, 1, 0x60);
                D_800724FC = 1;
                func_800AD420(0);
                func_800AD3C0(0x60);
            }
        }
        break;
    default:
        func_8004B16C(0x20);
        break;
    }
    func_800D6900();
    func_800D67B0();
    func_800A7164();
    func_8004582C(5);
    D_800E2508.camera = save;
    D_800E2508.distance = old;
    func_800267A4(old);
    func_80033074(D_800E2508.distance);
}

/* Forget the sounds that have ended, and let the others become silent in 32 frames. */
void func_800D78BC(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (func_8004A33C(1 << (i + 8)) == 0) {
            D_80072530[i].sound = 0xFF;
            D_80072530[i].volume = 0;
        }
    }
    func_8004A628(0, func_8004A2D4(), 0x20, 0);
}

/* Start the sounds again that were kept. */
void func_800D794C(void) {
    s32 i;

    func_8004A26C(0, func_8004A2D4());
    for (i = 0; i < 8; i++) {
        if (D_80072530[i].sound != 0xFF) {
            func_800AB5A8(D_80072530[i].sound, 1 << (i + 8), D_80072530[i].pan, D_80072530[i].volume);
        }
    }
}

/* The sounds that were kept get their volume back in 30 frames. */
void func_800D79C0(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (D_80072530[i].sound != 0xFF) {
            func_8004A628(0, 1 << (i + 8), 0x1E, D_80072530[i].volume);
        }
    }
}

/* Give all objects their own motions back and free the motion files. */
void func_800D7A34(void) {
    s32 i;

    for (i = 0; i < D_800E2508.nobjects; i++) {
        if ((D_800E2508.objects[i].w270.w >> 12) & 1) {
            actorStartMotion(D_800E2508.objects[i].actor, func_800B74B0(&D_800E2508.objects[i], D_800E2508.objects[i].standMotion), 0);
            actorUpdateMotion(D_800E2508.objects[i].actor);
            actorClearMoreMotions(D_800E2508.objects[i].actor);
            if (D_800E2508.objects[i].standMotion & 0x80) {
                D_800E2508.objects[i].standMotion = 1;
            }
            D_800E2508.objects[i].motion = D_800E2508.objects[i].standMotion;
            D_800E2508.objects[i].w274.w |= 0x100;
            D_800E2508.objects[i].w270.w &= ~0x1000;
            if ((D_800E2508.objects[i].w270.w >> 11) & 1) {
                actorStartMotion(D_800E2508.objects[i].actor2, func_800B74B0(&D_800E2508.objects[i], D_800E2508.objects[i].standMotion), 0);
                actorUpdateMotion(D_800E2508.objects[i].actor2);
                actorClearMoreMotions(D_800E2508.objects[i].actor2);
            }
            func_8003D504(D_800E2508.objects[i].motionFile);
        }
    }
}

/* Save the state of the area before a battle or a menu: variables, bytes of the scripts, layers, trail, state, sounds, objects. */
void func_800D7C10(void) {
    s32 i;

    D_800E65F0 = D_80076698;
    __builtin_memcpy(D_800E65F0, D_800E57A0, sizeof(D_800E57A0));
    D_800E65F0 += sizeof(D_800E57A0);
    __builtin_memcpy(D_800E65F0, D_800E256C, 0x200);
    D_800E65F0 += 0x200;
    memcpy(D_800E65F0, D_800E2508.w98, D_800E2508.nlayers * 12);
    D_800E65F0 += D_800E2508.nlayers * 12;
    __builtin_memcpy(D_800E65F0, D_800E25B0[0], sizeof(D_800E25B0[0]));
    D_800E65F0 += sizeof(D_800E25B0[0]);
    __builtin_memcpy(D_800E65F0, D_800E25B0[1], sizeof(D_800E25B0[0]));
    D_800E65F0 += sizeof(D_800E25B0[0]);
    __builtin_memcpy(D_800E65F0, &D_800E3A50, sizeof(FieldState));
    D_800E65F0 += sizeof(FieldState);
    __builtin_memcpy(D_800E65F0, D_800E5638, sizeof(D_800E5638));
    D_800E65F0 += sizeof(D_800E5638);
    __builtin_memcpy(D_800E65F0, &D_800E41B0, 4);
    D_800E65F0 += 4;
    func_800D7A34();
    for (i = 0; i < D_800E2508.nobjects; i++) {
        s32 at = i * sizeof(FieldObject);
        FieldObject *src = (FieldObject *)(at + (s32)D_800E2508.objects);

        __builtin_memcpy(D_800E65F0, src, sizeof(FieldObject));
        D_800E65F0 += sizeof(FieldObject);
    }
    D_8006417C = 1;
}

/* Run a script of the area at once and to its end, with the leader as the object; the leader stays as it was. */
void func_800D81DC(s32 script) {
    FieldObject save;
    FieldObject *leader = D_800E257C;
    MotionFile *file = leader->motionFile;
    Actor *actor = leader->actor;
    Actor *actor2 = leader->actor2;
    s32 hasFile = leader->w270.bit.hasMotionFile;

    save = *leader;
    D_800E6478 = 0;
    D_800E6474 = 0;
    D_800E546C = 1;
    D_1F800004 = D_800E2508.objects;
    D_1F800004->pc = func_800B5AD0(0, script);
    func_800CED44(0xFFFF);
    D_800E546C = 0;
    *D_800E2508.objects = save;
    D_800E2508.objects->actor = actor;
    D_800E2508.objects->actor2 = actor2;
    D_800E2508.objects->w270.bit.hasMotionFile = hasFile;
    D_800E2508.objects->motionFile = file;
}

/* The opposite of func_800D7C10. The last 24 variables come from the saved game, so that a battle can change them. */
void func_800D8378(void) {
    s32 i, j;

    if (D_8006417C) {
        D_800E65F0 = D_80076698;
        __builtin_memcpy(D_800E57A0, D_800E65F0, sizeof(D_800E57A0));
        D_800E65F0 += sizeof(D_800E57A0);
        for (i = 0; i < 24; i++) {
            D_800E57A0[i + 0x1E8] = D_8006EBC8.h2310[i + 0x1E8];
        }
        __builtin_memcpy(D_800E256C, D_800E65F0, 0x200);
        D_800E65F0 += 0x200;
        memcpy(D_800E2508.w98, D_800E65F0, D_800E2508.nlayers * 12);
        D_800E65F0 += D_800E2508.nlayers * 12;
        __builtin_memcpy(D_800E25B0[0], D_800E65F0, sizeof(D_800E25B0[0]));
        D_800E65F0 += sizeof(D_800E25B0[0]);
        __builtin_memcpy(D_800E25B0[1], D_800E65F0, sizeof(D_800E25B0[0]));
        D_800E65F0 += sizeof(D_800E25B0[0]);
        __builtin_memcpy(&D_800E3A50, D_800E65F0, sizeof(FieldState));
        D_800E65F0 += sizeof(FieldState);
        __builtin_memcpy(D_800E5638, D_800E65F0, sizeof(D_800E5638));
        D_800E65F0 += sizeof(D_800E5638);
        __builtin_memcpy(&D_800E41B0, D_800E65F0, 4);
        D_800E65F0 += 4;
        for (i = 0; i < D_800E41B0; i++) {
            D_800E5638[i].started = 0;
        }
        for (i = 0; i < D_800E2508.nobjects; i++) {
            s32 at = i * sizeof(FieldObject);
            FieldObject *object = (FieldObject *)(at + (s32)D_800E2508.objects);
            u32 hasFile = object->w270.bit.hasMotionFile;
            MotionFile *file = object->motionFile;
            Actor *actor = object->actor;
            Actor *actor2 = object->actor2;

            __builtin_memcpy(object, D_800E65F0, sizeof(FieldObject));
            D_800E2508.objects[i].actor = actor;
            D_800E2508.objects[i].actor2 = actor2;
            D_800E2508.objects[i].w270.bit.hasMotionFile = hasFile;
            D_800E65F0 += sizeof(FieldObject);
            D_800E2508.objects[i].motionFile = file;
        }
        for (i = 0; i < D_800E2508.nobjects; i++) {
            if (!(D_800E2508.objects[i].w38 & 0x4000)) {
                D_800E2508.objects[i].w274.w |= 0x100;
                if (D_800E2508.objects[i].actor->scripts == 0) {
                    actorStartMotion(D_800E2508.objects[i].actor, func_800B74B0(&D_800E2508.objects[i], D_800E2508.objects[i].motion), 0);
                    if (D_800E2508.objects[i].w270.bit.split) {
                        actorStartMotion(D_800E2508.objects[i].actor2, func_800B74B0(&D_800E2508.objects[i], D_800E2508.objects[i].motion), 0);
                    }
                } else {
                    scriptStart(D_800E2508.objects[i].actor, func_800B74B0(&D_800E2508.objects[i], D_800E2508.objects[i].motion), 0);
                    if (D_800E2508.objects[i].w270.bit.split) {
                        scriptStart(D_800E2508.objects[i].actor2, func_800B74B0(&D_800E2508.objects[i], D_800E2508.objects[i].motion), 0);
                    }
                }
            }
        }
        D_800E3D4C = 1;
        func_800B5B98(0x32, D_8006EBC1);
        D_8006417C = 0;
        func_800D794C();
        func_800D81DC(2);
        D_8007E774 = D_80072570;
        if (D_80072570 == -1) {
            D_8007E774 = 0xFF;
        } else {
            D_8007E7B9 = 1;
        }
        D_8007257C = 1;
        if (!(D_8007E7AA & 0x20)) {
            func_8001BF48(D_8007E774, 0, 0, D_80072574);
        }
        while (func_8001B8B0(1)) {
            func_800D6900();
        }
        for (i = 0; i < D_800E2508.nruns; i++) {
            u8 r = D_800E3A50.colors[D_800E2508.runLayer[i]].r;
            u8 g = D_800E3A50.colors[D_800E2508.runLayer[i]].g;
            u8 b = D_800E3A50.colors[D_800E2508.runLayer[i]].b;

            for (j = D_800E2508.runStart[i]; j < D_800E2508.runStart[i + 1]; j++) {
                D_800E2508.tiles[j].p[0].sprite.r0 = r;
                D_800E2508.tiles[j].p[0].sprite.g0 = g;
                D_800E2508.tiles[j].p[0].sprite.b0 = b;
                D_800E2508.tiles[j].p[1].sprite.r0 = r;
                D_800E2508.tiles[j].p[1].sprite.g0 = g;
                D_800E2508.tiles[j].p[1].sprite.b0 = b;
            }
        }
        D_800E61F2 = 0;
    }
}

/* Set the bit for semitransparency of each dot in a part of the VRAM, 64 dots wide. */
void func_800D8D3C(s32 x, s32 y, s32 h) {
    u32 *dots = (u32 *)func_8003D8F4(h << 7, 1, 2);
    u32 *p;
    s32 i;

    func_800D6C58(x, y, 0x40, h, dots);
    p = dots;
    for (i = 0; i < (h << 5); i += 8) {
        p[0] |= 0x80008000;
        p[1] |= 0x80008000;
        p[2] |= 0x80008000;
        p[3] |= 0x80008000;
        p[4] |= 0x80008000;
        p[5] |= 0x80008000;
        p[6] |= 0x80008000;
        p[7] |= 0x80008000;
        p += 8;
    }
    func_800D6C94(x, y, 0x40, h, dots);
    func_8003D504(dots);
}

/* Color of a copy of the screen. */
void func_800D8E58(u8 color, s32 n) {
    s32 i;
    /* FAKE: D_800E4940[n].strips[i] */
    for (i = 0; i < 5; i++) {
        ((POLY_FT4 *)((s32)D_800E4940[0].strips + n * sizeof(ScreenCopy) + i * sizeof(D_800E4940[0].strips[0])))[D_800E3A44].r0 = color;
        ((POLY_FT4 *)((s32)D_800E4940[0].strips + n * sizeof(ScreenCopy) + i * sizeof(D_800E4940[0].strips[0])))[D_800E3A44].g0 = color;
        ((POLY_FT4 *)((s32)D_800E4940[0].strips + n * sizeof(ScreenCopy) + i * sizeof(D_800E4940[0].strips[0])))[D_800E3A44].b0 = color;
    }
}

/* Draw everything now and show it. */
void func_800D8EF0(void) {
    DrawSync(0);
    VSync(0);
    if (!((D_800E411C >> 5) & 1)) {
        ClearImage(&D_80086FB4->draw.clip, 0, 0, 0);
    }
    D_8007EE88[D_800E3A44 & 1].draw.ofs[0] = (D_800E3A44 & 1) * 320;
    D_8007EE88[D_800E3A44 & 1].draw.ofs[1] = 0;
    PutDrawEnv(&D_80086FB4->draw);
    PutDispEnv(&D_80086FB4->disp);
    DrawOTag(&D_80086FB4->ot2[7]);
}

/* The last picture goes slowly away over the new one: set it up and draw it twice, for both frame buffers. */
void func_800D8FB4(s32 abe, s32 blend, s32 frames) {
    s32 i, x;

    func_800D90A8(abe, blend, 0x280, 0, 0x280, 0, 0);
    frames = 0x800000 / frames;
    D_800E4940[0].color.w = 0x800000;
    D_800E4940[0].step = frames;
    for (i = 0; i < 2; i++) {
        func_800A74F0();
        func_800D9890(D_80086FB4->ot2, 0);
        func_800D8EF0();
    }
    x = 0x280;
    for (i = 0; i < 5; i++) {
        func_800D8D3C(x, 0, 0xE0);
        x += 0x40;
    }
    for (i = 0; i < 2; i++) {
        func_800A74F0();
        func_800D9890(D_80086FB4->ot2, 0);
        func_800D8EF0();
    }
}

/* Set up a copy of the screen, five strips of 64 dots. */
void func_800D90A8(s32 abe, s32 blend, s32 x0, s32 y0, s32 x1, s32 y1, s32 n) {
    s32 i;
    POLY_FT4 *strip, *strip2;
    SVECTOR *corners;
    RECT *window, *window2;

    D_800E4940[n].stp = 0;
    func_800B0FD4(&D_800E4940[n].rot);
    {
        VECTOR *scale = &D_800E4940[n].scale;
        s16 *pos = &D_800E4940[n].x;

        scale->vx = 0x1000;
        scale->vy = 0x1000;
        scale->vz = 0x1000;
        pos[0] = 0;
        pos[1] = 0;
        pos[2] = 0x200;
    }
    SetDrawStp(&D_800E4940[n].stpOn[0], 1);
    SetDrawStp(&D_800E4940[n].stpOn[1], 1);
    SetDrawStp(&D_800E4940[n].stpOff[0], 0);
    SetDrawStp(&D_800E4940[n].stpOff[1], 0);
    for (i = 0; i < 5; i++) {
        strip = D_800E4940[n].strips[i];
        corners = D_800E4940[n].corners[i];
        func_80011574(strip);
        strip2 = strip + 1;
        func_80011574(strip2);
        corners[0].vx = i * 0x40 - 0xA0;
        corners[0].vy = -0x78;
        corners[0].vz = 0;
        corners[1].vx = i * 0x40 - 0x60;
        corners[1].vy = -0x78;
        corners[1].vz = 0;
        corners[2].vx = i * 0x40 - 0xA0;
        corners[2].vy = 0x67;
        corners[2].vz = 0;
        corners[3].vx = i * 0x40 - 0x60;
        corners[3].vy = 0x67;
        corners[3].vz = 0;
        window = (RECT *)(i * sizeof(D_800E4940[0].window[0]) + n * sizeof(ScreenCopy) + (s32)&D_800E4940[0].window[0][0]);
        window->x = 0;
        window->y = 0;
        window->w = 0xFF;
        window->h = 0xFF;
        window2 = (RECT *)(i * sizeof(D_800E4940[0].window[0]) + n * sizeof(ScreenCopy) + (s32)&D_800E4940[0].window[0][1]);
        window2->x = 0;
        window2->y = 0;
        window2->w = 0xFF;
        window2->h = 0xFF;
        SetDrawMode(&D_800E4940[n].mode[i][0], 0, 0, GetTPage(2, blend, x0 + i * 0x40, y0), &D_800E4940[n].window[i][1]);
        SetDrawMode(&D_800E4940[n].mode[i][1], 0, 0, GetTPage(2, blend, x1 + i * 0x40, y1), &D_800E4940[n].window[i][0]);
        strip->r0 = 0x80;
        strip->g0 = 0x80;
        strip->b0 = 0x80;
        func_80011474(strip, abe);
        if (i == 4) {
            strip->u0 = 0;
            strip->v0 = 0;
            strip->u1 = 0x40;
            strip->v1 = 0;
            strip->u2 = 0;
            strip->v2 = 0xDF;
            strip->u3 = 0x40;
            strip->v3 = 0xDF;
            corners[1].vx = 0xA0;
            corners[1].vy = -0x78;
            corners[1].vz = 0;
            corners[3].vx = 0xA0;
            corners[3].vy = 0x67;
            corners[3].vz = 0;
        } else {
            strip->u0 = 0;
            strip->v0 = 0;
            strip->u1 = 0x40;
            strip->v1 = 0;
            strip->u2 = 0;
            strip->v2 = 0xDF;
            strip->u3 = 0x40;
            strip->v3 = 0xDF;
        }
        *strip2 = *strip;
        strip->tpage = GetTPage(2, blend, x0 + i * 0x40, y0);
        strip2->tpage = GetTPage(2, blend, x1 + i * 0x40, y1);
    }
}

/* The same as func_800D90A8 for the other two. */
void func_800D949C(s32 abe, s32 blend, s32 x0, s32 y0, s32 x1, s32 y1, s32 n) {
    s32 i;
    POLY_FT4 *strip, *strip2;
    SVECTOR *corners;
    RECT *window, *window2;

    D_800E41E0[n].stp = 0;
    func_800B0FD4(&D_800E41E0[n].rot);
    {
        VECTOR *scale = &D_800E41E0[n].scale;
        s16 *pos = &D_800E41E0[n].x;

        scale->vx = 0x1000;
        scale->vy = 0x1000;
        scale->vz = 0x1000;
        pos[0] = 0;
        pos[1] = 0;
        pos[2] = 0x200;
    }
    SetDrawStp(&D_800E41E0[n].stpOn[0], 1);
    SetDrawStp(&D_800E41E0[n].stpOn[1], 1);
    SetDrawStp(&D_800E41E0[n].stpOff[0], 0);
    SetDrawStp(&D_800E41E0[n].stpOff[1], 0);
    for (i = 0; i < 5; i++) {
        strip = D_800E41E0[n].strips[i];
        corners = D_800E41E0[n].corners[i];
        func_80011574(strip);
        strip2 = strip + 1;
        func_80011574(strip2);
        corners[0].vx = i * 0x40 - 0xA0;
        corners[0].vy = -0x78;
        corners[0].vz = 0;
        corners[1].vx = i * 0x40 - 0x60;
        corners[1].vy = -0x78;
        corners[1].vz = 0;
        corners[2].vx = i * 0x40 - 0xA0;
        corners[2].vy = 0x67;
        corners[2].vz = 0;
        corners[3].vx = i * 0x40 - 0x60;
        corners[3].vy = 0x67;
        corners[3].vz = 0;
        window = (RECT *)(i * sizeof(D_800E4940[0].window[0]) + n * sizeof(ScreenCopy) + (s32)&D_800E41E0[0].window[0][0]);
        window->x = 0;
        window->y = 0;
        window->w = 0xFF;
        window->h = 0xFF;
        window2 = (RECT *)(i * sizeof(D_800E4940[0].window[0]) + n * sizeof(ScreenCopy) + (s32)&D_800E41E0[0].window[0][1]);
        window2->x = 0;
        window2->y = 0;
        window2->w = 0xFF;
        window2->h = 0xFF;
        SetDrawMode(&D_800E41E0[n].mode[i][0], 0, 0, GetTPage(2, blend, x0 + i * 0x40, y0), &D_800E41E0[n].window[i][1]);
        SetDrawMode(&D_800E41E0[n].mode[i][1], 0, 0, GetTPage(2, blend, x1 + i * 0x40, y1), &D_800E41E0[n].window[i][0]);
        strip->r0 = 0x80;
        strip->g0 = 0x80;
        strip->b0 = 0x80;
        func_80011474(strip, abe);
        if (i == 4) {
            strip->u0 = 0;
            strip->v0 = 0;
            strip->u1 = 0x40;
            strip->v1 = 0;
            strip->u2 = 0;
            strip->v2 = 0xDF;
            strip->u3 = 0x40;
            strip->v3 = 0xDF;
            corners[1].vx = 0xA0;
            corners[1].vy = -0x78;
            corners[1].vz = 0;
            corners[3].vx = 0xA0;
            corners[3].vy = 0x67;
            corners[3].vz = 0;
        } else {
            strip->u0 = 0;
            strip->v0 = 0;
            strip->u1 = 0x40;
            strip->v1 = 0;
            strip->u2 = 0;
            strip->v2 = 0xDF;
            strip->u3 = 0x40;
            strip->v3 = 0xDF;
        }
        *strip2 = *strip;
        strip->tpage = GetTPage(2, blend, x0 + i * 0x40, y0);
        strip2->tpage = GetTPage(2, blend, x1 + i * 0x40, y1);
    }
}

/* Draw a copy of the screen. */
void func_800D9890(u32 *ot, s32 n) {
    MATRIX m;
    s32 unused[2]; /* FAKE: unused stack slot */
    s32 p, flag, i;

    if (D_800E4940[n].stp) {
        addPrim(ot, &D_800E4940[n].stpOff[D_800E3A44]);
    }
    D_800E65D0[D_800E3A44][0] = D_800E39E4[0] + D_800E3A44 * 320;
    D_800E65D0[D_800E3A44][1] = D_800E39E4[1];
    SetDrawOffset(&D_800E4940[n].offset2[D_800E3A44], D_800E65D0[D_800E3A44]);
    addPrim(ot, &D_800E4940[n].offset2[D_800E3A44]);
    func_800267A4(0x200);
    RotMatrix_gte(&D_800E4940[n].rot, &m);
    m.t[0] = D_800E4940[n].x;
    m.t[1] = D_800E4940[n].y;
    m.t[2] = D_800E4940[n].z;
    ScaleMatrix(&m, &D_800E4940[n].scale);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    for (i = 0; i < 5; i++) {
        RotTransPers4(&D_800E4940[n].corners[i][0], &D_800E4940[n].corners[i][1], &D_800E4940[n].corners[i][2], &D_800E4940[n].corners[i][3], (s32 *)&D_800E4940[n].strips[i][D_800E3A44].x0, (s32 *)&D_800E4940[n].strips[i][D_800E3A44].x1, (s32 *)&D_800E4940[n].strips[i][D_800E3A44].x2, (s32 *)&D_800E4940[n].strips[i][D_800E3A44].x3, &p, &flag);
        addPrim(ot, &D_800E4940[n].strips[i][D_800E3A44]);
        addPrim(ot, &D_800E4940[n].mode[i][D_800E3A44]);
    }
    if (D_800E4940[n].stp) {
        addPrim(ot, &D_800E4940[n].stpOn[D_800E3A44]);
    }
    D_800E65D8[D_800E3A44][0] = D_800E3A44 * 320;
    D_800E65D8[D_800E3A44][1] = 0;
    SetDrawOffset(&D_800E4940[n].offset[D_800E3A44], D_800E65D8[D_800E3A44]);
    addPrim(ot, &D_800E4940[n].offset[D_800E3A44]);
    func_800267A4(D_8006B230);
}

/* The same as func_800D9890 for the other two. */
void func_800D9D08(u32 *ot, s32 n) {
    MATRIX m;
    s32 unused[2]; /* FAKE: unused stack slot */
    s32 p, flag, i;

    if (D_800E41E0[n].stp) {
        addPrim(ot, &D_800E41E0[n].stpOff[D_800E3A44]);
    }
    D_800E65E0[D_800E3A44][0] = D_800E39E4[0] + D_800E3A44 * 320;
    D_800E65E0[D_800E3A44][1] = D_800E39E4[1];
    SetDrawOffset(&D_800E41E0[n].offset2[D_800E3A44], D_800E65E0[D_800E3A44]);
    addPrim(ot, &D_800E41E0[n].offset2[D_800E3A44]);
    func_800267A4(0x200);
    RotMatrix_gte(&D_800E41E0[n].rot, &m);
    m.t[0] = D_800E41E0[n].x;
    m.t[1] = D_800E41E0[n].y;
    m.t[2] = D_800E41E0[n].z;
    ScaleMatrix(&m, &D_800E41E0[n].scale);
    SetRotMatrix(&m);
    SetTransMatrix(&m);
    for (i = 0; i < 5; i++) {
        RotTransPers4(&D_800E41E0[n].corners[i][0], &D_800E41E0[n].corners[i][1], &D_800E41E0[n].corners[i][2], &D_800E41E0[n].corners[i][3], (s32 *)&D_800E41E0[n].strips[i][D_800E3A44].x0, (s32 *)&D_800E41E0[n].strips[i][D_800E3A44].x1, (s32 *)&D_800E41E0[n].strips[i][D_800E3A44].x2, (s32 *)&D_800E41E0[n].strips[i][D_800E3A44].x3, &p, &flag);
        addPrim(ot, &D_800E41E0[n].strips[i][D_800E3A44]);
        addPrim(ot, &D_800E41E0[n].mode[i][D_800E3A44]);
    }
    if (D_800E41E0[n].stp) {
        addPrim(ot, &D_800E41E0[n].stpOn[D_800E3A44]);
    }
    D_800E65E8[D_800E3A44][0] = D_800E3A44 * 320;
    D_800E65E8[D_800E3A44][1] = 0;
    SetDrawOffset(&D_800E41E0[n].offset[D_800E3A44], D_800E65E8[D_800E3A44]);
    addPrim(ot, &D_800E41E0[n].offset[D_800E3A44]);
    func_800267A4(D_8006B230);
}

void func_800DA180(void) {
}

void func_800DA188(void) {
}

void func_800DA190(void) {
}

void func_800DA198(void) {
}

/* If the disc has stopped and the movie is not at its end, go on reading. */
void func_800DA1A0(void) {
    if (D_800E6770.reading == 0 && CdSync(1, 0) == 2 && D_800E6770.sector < D_800E6770.last) {
        func_800DB230();
    }
}

/* Show lines of the picture that scrolls; the first 60 of the screen stay free. */
void func_800DA208(RECT *rect, u8 *dots) {
    s32 y, h;

    y = rect->y;
    if (y < 0x3C) {
        h = (u16)rect->h;
        rect->y = 0x3C;
        h = h - 0x3C;
        h = h + y;
        rect->h = h;
        dots += (0x3C - y) * (0xD8 * 2);
        if ((s16)h <= 0) {
            return;
        }
    }
    rect->y = rect->y - 0x3C;
    LoadImage2(rect, dots);
}

/* In every vertical blank while a movie runs: show the new picture, scroll the picture next to it (movies of kind 3 and 4),
 * give the SPU the next part of the sound, and see that the disc is read. */
void func_800DA288(void) {
    s32 i, right;

    if (D_800E6730 == 0) {
        D_800E6730 = 1;
        D_800E669C++;
        if (D_800E66F8 != 0) {
            func_800A748C();
            if (D_800E6760 == 2) {
                D_8007EE88[D_800E3A44].disp.screen.h = 0xD0;
            }
            D_8007EE88[D_800E3A44].disp.isrgb24 = D_800E673C & 1;
            D_8007EE88[D_800E3A44].disp.disp.x = ((D_800E3A44 + 1) & 1) * 480;
            PutDispEnv(&D_80086FB4->disp);
            D_800E66F8 = 0;
        }
        if (D_800E6760 == 2) {
            GetDispEnv(&D_800E6688);
            right = D_800E6688.disp.x != 0;
            if (D_800E66FC == 0) {
                while (IsIdleGPU(1) == -1) {
                }
                if (D_800E672C != 0x110) {
                    D_800E66A8.x = right * 480;
                    D_800E66A8.w = 0xD8;
                    D_800E66A8.y = 0x110 - D_800E672C;
                    D_800E66A8.h = D_800E672C;
                    func_800DA208(&D_800E66A8, D_800E6704);
                }
                D_800E66B0.x = right * 480;
                D_800E66B0.y = 0;
                D_800E66B0.w = 0xD8;
                D_800E66B0.h = 0x110 - D_800E672C;
                func_800DA208(&D_800E66B0, D_800E6704 + D_800E672C * (0xD8 * 2));
            }
            if (D_800E66FC != 0) {
                if (D_800E674C >= 5) {
                    D_800E66FC = 0;
                }
            } else if (D_800E674C == 0) {
                D_800E66FC = 1;
            }
            if ((D_800E669C & 1) && D_800E66FC == 0) {
                D_800E674C--;
                D_800E672C++;
                D_800E66B8++;
                if (D_800E672C >= 0x110) {
                    D_800E672C = 0;
                }
            }
        }
        if (D_8008E3A8.frame * D_800E6760 >= (u32)D_800E6744) {
            func_8004AF74();
        } else if (D_800E6764 - D_8008E3A8.frame <= 0) {
            D_800E6808 = 1;
        } else if ((u32)(D_800E6764 - D_8008E3A8.frame) >= 5) {
            D_800E6808 = 0;
        }
        if (D_800E6808 == 0) {
            for (i = 0; i < 8; i++) {
                if (D_800E6768[D_800E66F4] != 0) {
                    func_8004B0B4();
                    D_800E6768[D_800E66F4] = 0;
                    D_800E66F4++;
                    if (D_800E66F4 >= 8) {
                        D_800E66F4 = 0;
                    }
                    break;
                }
            }
        }
        D_800E6730 = 0;
    }
    if (D_800E66BC != 0) {
        func_8031A5D8();
    } else if (D_800E1E5C == 0) {
        for (i = 0; i < 8; i++) {
            func_800DA1A0();
        }
    }
}

/* Four pictures are there. */
s32 func_800DA6C4(void) {
    return D_800E6798[4].state == 2;
}

/* Stop the disc. */
void func_800DA6E0(void) {
    CdSyncCallback(0);
    CdReadyCallback(0);
    CdFlush();
    CdControl(9, 0, 0);
}

/* The MDEC has finished a strip: copy it to the VRAM and take the next one. */
void func_800DA720(void) {
    MovieDecoder *decoder;
    RECT r;

    if (D_800E66BC == 0 && D_800E6758 != 0) {
        func_800DAC58(0xFF, 0);
        D_800E6758 = 0;
    }
    if (D_800E6760 == 2) {
        r.x = D_800E65F8.slice.x + 0xE4;
        r.y = D_800E65F8.slice.y + 0x50;
        r.w = D_800E65F8.slice.w;
        r.h = D_800E65F8.slice.h;
        LoadImage(&r, D_800E65F8.strip[D_800E65F8.stripNow]);
    } else {
        LoadImage(&D_800E65F8.slice, D_800E65F8.strip[D_800E65F8.stripNow]);
    }
    decoder = &D_800E65F8;
    decoder->slice.x += decoder->slice.w;
    decoder->stripNow = 1 - decoder->stripNow;
    if (decoder->slice.x >= decoder->rect[decoder->codesNow].w) {
        D_800E675C = 0;
    } else {
        func_800A3C78(decoder->strip[decoder->stripNow], (decoder->slice.w * decoder->slice.h) / 2);
    }
}

/* Free the memory of the stream. */
void func_800DA874(void) {
    func_8003D504(D_800E6754);
    D_800E6754 = 0;
    if (D_800E6794 != 0) {
        func_8003D504(D_800E6794);
    }
}

/* Memory for 8 pictures and 8 parts of the sound. */
void func_800DA8BC(void) {
    s32 i;
    u8 *p;

    D_800E6794 = 0;
    D_800E6750 = 0;
    D_800E67FC = 0;
    D_800E6734 = 0;
    D_800E66F4 = 0;
    D_800E6764 = 0;
    D_800E66F0 = 0;
    D_800E66C0 = 0;
    D_800E66F8 = 0;
    D_800E6680 = 0;
    D_800E6794 = func_8003D8F4(0x8000, 0, 2);
    func_8004B048(D_800E6794, 0x8000);
    D_8008E3A8.frame = 0;
    p = func_8003CD38(0x20000, 0);
    D_800E6754 = p;
    for (i = 0; i < 8; i++) {
        D_800E6768[i] = 0;
        D_800E6798[i].data = (MovieHeader *)p;
        p += 0x4000;
        D_800E6798[i].sector = 0;
        D_800E6798[i].last = 0xFF;
        D_800E6798[i].h2 = 0;
        D_800E6798[i].state = 0;
        D_800E6798[i].h6 = 0;
    }
}

/* Set up the film player. */
void func_800DA9BC(void) {
    RECT r;
    s32 i, *dots;

    if (func_80044D9C() != 0) {
        D_800E66BC = 0;
    } else {
        D_800E66BC = 1;
    }
    func_800A3D34(0);
    func_800A3AA4(0);
    D_800E6640 = func_8003D8F4(0x11000, 0, 2);
    func_800A39B4(D_800E6640);
    D_800E65F8.codes[0] = func_8003CD38(0x14000, 0);
    D_800E65F8.codes[1] = func_8003CD38(0x14000, 0);
    D_800E65F8.codesNow = 0;
    D_800E65F8.strip[0] = func_8003CD38(0x3000, 0);
    D_800E65F8.strip[1] = func_8003CD38(0x3000, 0);
    D_800E65F8.stripNow = 0;
    if (D_800E6760 == 2) {
        dots = (s32 *)(D_800E6704 = func_8003CD38(0x1CB00, 0));
        for (i = 0x72BF; i >= 0; i--) {
            *dots++ = 0;
        }
        r.x = 0;
        r.y = 0;
        r.w = 0x3C0;
        r.h = 0xE0;
        ClearImage(&r, 0, 0, 0);
    }
    D_800E674C = 0;
    D_800E6700 = 0;
    D_800E672C = 0;
    D_800E66FC = 1;
    func_800DA8BC();
    D_800E6770.dest = 0;
    D_800E6770.mode = 0;
    D_800E6770.reading = 0;
    D_800E6770.sector = 0;
    D_800E6808 = 0;
    D_800E66E8 = 0;
    D_800E6758 = 0;
    D_800E6790 = 0;
}

/* Set where the pictures go in the VRAM, from the next one on. */
void func_800DAB50(s32 mode, s32 x0, s32 y0, s32 x1, s32 y1) {
    D_800E6660 = 1;
    D_800E6678 = mode;
    D_800E6668 = x0;
    D_800E666C = y0;
    D_800E6670 = x1;
    D_800E6674 = y1;
}

/* The picture has been used; its place is free again. */
void func_800DAB8C(void) {
    D_800E6798[D_800E6750].sector = 0;
    D_800E6798[D_800E6750].last = 0xFF;
    D_800E6798[D_800E6750].h2 = 0;
    D_800E6798[D_800E6750].state = 0;
    D_800E6750 ++;
    if ((u32)D_800E6750 >= 8U) {
        D_800E6750 = 0;
    }
}

void func_800DAC38(void) {
    func_800DAB8C();
}

/* The disc has read a sector (CdReadyCallback): put it where it belongs. */
void func_800DAC58(s32 status, u8 *result) {
    u8 loc[0xC];

    if (D_1F801098 & 0x1000000) {
        D_800E6758 = 1;
        return;
    }
    if ((CdReady(1, result) & 0xFF) == 1 && D_800E6770.reading != 0) {
        CdGetSector(loc, 3);
        if (CdPosToInt(loc) != D_800E6770.sector) {
            D_800E6770.reading = 0;
        }
        if (D_800E6770.reading != 0) {
            D_800E6770.sector++;
            CdGetSector(&D_800E66C8, 2);
            if (D_8006B47A == 2) {
                if (!(D_800E66C8.type & 0x100)) {
                    D_800E6770.sector--;
                    D_800E6770.reading = 0;
                    goto next;
                }
            } else if (D_800E66C8.type & 0x100) {
                D_800E6770.sector--;
                D_800E6770.reading = 0;
                goto next;
            }
            {
                switch (D_800E66C8.type) {
                case 0:
                case 0x100:
                    CdGetSector(D_800E6794 + (D_800E6734 * 0x1000 + 8), 0x1FE);
                    break;
                case 1:
                case 0x101:
                    CdGetSector(D_800E6794 + (D_800E6734 * 0x1000 + 0x808), 0x1FE);
                    D_800E6768[D_800E6734] = 1;
                    D_800E6734++;
                    if (D_800E6734 >= 8) {
                        D_800E6734 = 0;
                    }
                    D_800E6764++;
                    if (D_800E6768[D_800E6734] != 0 || D_800E6734 == D_8008E3DC) {
                        func_800DA6E0();
                        D_800E6770.reading = 0;
                        return;
                    }
                    break;
                case 3:
                case 0x103:
                    D_800E66C4++;
                    CdGetSector(D_800E6704 + D_800E6700 * (0xD8 * 2), 6);
                    if (D_800E66EC) {
                        CdGetSector(D_800E6704 + D_800E6700 * (0xD8 * 2), 0x6C);
                    }
                    CdGetSector(D_800E6704 + D_800E6700 * (0xD8 * 2), 0x6C);
                    D_800E674C++;
                    D_800E6700++;
                    if (D_800E6700 >= 0x110) {
                        D_800E6700 = 0;
                    }
                    break;
                case 0x8001:
                case 0x8101:
                    if (D_800E66C8.sector.h == 0) {
                        CdGetSector(D_800E6770.dest + 8, 0x1FE);
                        D_800E6770.dest += 0x800;
                    } else {
                        CdGetSector(D_800E6770.dest, 6);
                        CdGetSector(D_800E6770.dest, 0x1F8);
                        D_800E6770.dest += 0x7E0;
                    }
                    D_800E6798[D_800E67FC].sector = D_800E66C8.sector.b;
                    D_800E6798[D_800E67FC].last = D_800E66C8.nsectors - 1;
                    break;
                default:
                    D_800E6770.sector--;
                    D_800E6770.reading = 0;
                    break;
                case 2:
                case 4:
                case 0x102:
                case 0x104:
                    break;
                }
                if (D_800E6798[D_800E67FC].sector == D_800E6798[D_800E67FC].last) {
                    D_800E6748++;
                    D_800E67FC; /* FAKE: read once more */
                    D_800E6798[D_800E67FC].state = 2;
                    D_800E67FC++;
                    if ((u32)D_800E67FC >= 8) {
                        D_800E67FC = 0;
                    }
                    D_800E6770.dest = (u8 *)D_800E6798[D_800E67FC].data;
                    if (D_800E6798[D_800E67FC].state != 0) {
                        func_800DA6E0();
                        D_800E6770.reading = 0;
                        return;
                    }
                }
            }
        }
    } else {
        D_800E6770.reading = 0;
    }
next:
    if (D_800E6770.reading == 0) {
        func_800DB230();
    }
    if (D_800E6770.sector >= D_800E6770.last) {
        func_800DA6E0();
    }
}

/* Seek to the stream and start reading; returns 1 on success. */
s32 func_800DB230(void) {
    u8 param[8];
    u8 loc[4];
    s32 mode;

    D_800E6770.reading = 0;
    CdSyncCallback(0);
    CdReadyCallback(0);
    mode = D_800E6770.mode;
    param[0] = mode;
    if ((mode & 0xFF) != CdMode()) {
        if (CdControl(0xE, param, 0) == 0) {
            return 0;
        }
    }
    CdFlush();
    CdIntToPos(D_800E6770.sector, loc);
    if (CdControl(2, loc, 0) == 0) {
        return 0;
    }
    CdReadyCallback(func_800DAC58);
    CdControlF(6, 0);
    D_800E6770.reading = 1;
    return 1;
}

/* Start a movie from the disc, or from the PC of a developer. */
void func_800DB300(s32 file, s32 first, u16 w1C, u16 last, s32 a5, u16 kind, s32 mode, u16 h26, u16 x0, u16 y0, u16 x1, u16 y1, s32 volume) {
    u8 param[8];
    s16 v;

    D_800E6650 = func_800458BC();
    D_800E65F8.codesNow = 0;
    D_800E6648 = 0;
    D_800E664C = 0;
    D_800E6728 = 0;
    D_800E6660 = 0;
    D_800E6664 = 0;
    D_800E675C = 0;
    D_800E6800 = 0;
    D_800E669C = 0;
    D_800E66B8 = 0;
    D_800E66C4 = 0;
    D_800E665C = w1C;
    D_800E6744 = last;
    D_800E6748 = first;
    func_800DAB50(mode, x0, y0, x1, y1);
    D_800E1E5C = 0;
    func_8004582C(D_800E6650);
    D_800E6770.mode = 0xA0;
    D_800E6770.dest = (u8 *)D_800E6798[D_800E67FC].data;
    D_800E6770.reading = 0;
    D_800E6770.sector = func_800448C8(file) + first * 10;
    D_800E6770.frame = first;
    D_800E6770.first = func_800448C8(file);
    D_800E6770.last = D_800E6770.sector + last * 10;
    D_800E6764 = D_800E6770.frame;
    D_8008E3A8.frame = D_800E6764;
    v = volume;
    if (*(volatile u8 *)&D_800E66BC == 0) {
        CdSyncCallback(0);
        CdReadyCallback(0);
        D_800E6730 = 1;
        while (CdControlB(9, 0, 0) == 0) {
        }
        while (CdControlB(0xE, param, 0) == 0) {
        }
        VSync(3);
        while (func_800DB230() == 0) {
        }
        if (D_800E665C + D_800E6770.frame == 1) {
            func_8004AF94(v);
        } else {
            func_8004AF94(0);
            func_8004AFC4(0x28, v);
        }
        VSync(0);
        func_8003F920(D_800E1E60);
        func_800A3D34(func_800DA720);
        func_800A4124(0);
        while (func_800DA6C4() == 0) {
        }
        D_800E6730 = 0;
    } else {
        D_8006B4CC = PCopen(func_80044A88(file), 0, 0);
        PClseek(D_8006B4CC, first * 10 * 2048, 0);
        D_800E6770.reading = 1;
        func_800A3D34(func_800DA720);
        func_800A4124(0);
        VSync(0);
        D_800E6730 = 0;
        if (D_800E665C + D_800E6770.frame == 1) {
            do { /* FAKE: steers register allocation */
                do {
                    do {
                        func_8004AF94((s16)volume);
                    } while (0);
                } while (0);
            } while (0);
        } else {
            func_8004AF94(0);
            func_8004AFC4(0x28, (s16)volume);
        }
        func_8003F920(D_800E1E60);
    }
again:
    while ((D_800E667C = (s32)func_800DBB94(D_800E6744, &D_800E6740)) == 0) {
    }
    if (func_800A4154((void *)D_800E667C, D_800E65F8.codes[D_800E65F8.codesNow], D_800E6640) == -1) {
        func_800DAC38();
        goto again;
    }
    func_800DAC38();
}

/* Show the next picture: decode the one that is prepared and prepare the one after it. */
void func_800DB70C(void) {
    s32 t;
    u32 *d;

    if (D_800E6664 != 0) {
        D_800E65F8.rect[0] = D_800E65F8.newRect[0];
        D_800E65F8.rect[1] = D_800E65F8.newRect[1];
        *(RectWords *)&D_800E65F8.slice = *(RectWords *)&D_800E65F8.newSlice;
        D_800E6664 = 0;
        D_800E6644 = D_800E6678;
    }
    D_800E65F8.slice.x = D_800E65F8.rect[D_800E65F8.codesNow].x;
    D_800E65F8.slice.y = D_800E65F8.rect[D_800E65F8.codesNow].y;
    D_800E675C = 1;
    func_800A3BFC(D_800E65F8.codes[D_800E65F8.codesNow], D_800E6644);
    func_800A3C78(D_800E65F8.strip[D_800E65F8.stripNow], (D_800E65F8.slice.w * D_800E65F8.slice.h) / 2);
top:
    while (d = &D_800E667C, (*d = (s32)func_800DBB94(D_800E6744, &D_800E6740)) == 0) {
        D_800E1E5C = 1;
        func_800DA1A0();
        func_800DA1A0();
        D_800E1E5C = 0;
        if (D_800E6748 >= D_800E6744) {
            goto out;
        }
    }
    if (func_800A4154((void *)D_800E667C, D_800E65F8.codes[1 - D_800E65F8.codesNow], D_800E6640) == -1) {
        func_800DAC38();
        goto top;
    }
    func_800DAC38();
out:
    t = VSync(-1) + 60;
    while (D_800E675C != 0) {
        if (t < VSync(-1)) {
            func_800A3AA4(1);
            D_800E675C = 0;
            break;
        }
        D_800E1E5C = 1;
        func_800DA1A0();
        D_800E1E5C = 0;
    }
    D_800E65F8.codesNow = 1 - D_800E65F8.codesNow;
    D_800E673C = D_800E6644;
    D_800E6728 = D_800E6748;
}

/* Find the next picture. 0: here it is, 1: there is none yet. Pictures that come too late for the sound are left out. */
s32 func_800DB9A0(void **data, MovieHeader **header) {
    MovieHeader *now;
    u32 heard, frame;

    D_800E1E5C = 1;
    func_800DA1A0();
    D_800E1E5C = 0;
    if (D_800E6798[D_800E6750].state == 2) {
        *header = D_800E6798[D_800E6750].data;
        *data = D_800E6798[D_800E6750].data + 1;
        now = D_800E6798[D_800E6750].data;
        if (D_8008E3A8.frame * D_800E6760 >= (u32)D_800E6744 - 5 && D_800E6800 == 0) {
            D_800E6800 = 1;
            func_8004AFC4(0x14, 0);
        }
        frame = now->frame;
        if (frame + 1 >= D_8008E3A8.frame) {
            return 0;
        }
        heard = D_8008E3A8.frame - 1;
        if ((s32)(heard - frame) < 3) {
            return 0;
        }
        func_800DAB8C();
    one:
        return 1;
    }
    if (!(CdStatus() & 0x10)) {
        goto one;
    }
    D_8008E3A8.frame = D_800E6764;
    D_800E6808 = 1;
    D_800E6770.reading = 0;
    CdControlF(1, 0);
    {
        register s32 r __asm__("$2") = 1; /* FAKE: keeps this return apart from the one above */
        __asm__("" : : "r"(r));
        return r;
    }
}

/* All parts of the sound are full. */
s32 func_800DBB74(void) {
    return D_800E6768[D_800E6734] != 0;
}

/* The next picture, 0: none yet. Sets the places in the VRAM when they or its size change. */
void *func_800DBB94(s32 last, MovieHeader **header) {
    void *data;
    MovieHeader *now;
    s32 none, x0, x1, width;

    if (D_800E6808 == 1) {
        if (D_800E66E8 == 0) {
            func_8004A4AC(3);
            D_800E66E8 = 1;
        }
    } else if (D_800E66E8 == 1) {
        func_8004A518(3);
        D_800E66E8 = 0;
    }
    if (D_800E66BC) {
        none = func_8031A4DC(&data, &now);
    } else {
        none = func_800DB9A0(&data, &now);
    }
    if (none != 0) {
        return 0;
    }
    if (D_800E6748 >= last) {
        return 0;
    }
    if (D_800E6648 != now->width || D_800E664C != now->height || D_800E6660 == 1) {
        D_800E6648 = now->width;
        D_800E664C = now->height;
        if (D_800E6678 & 1) {
            D_800E65F8.newSlice.w = 0x18;
            x0 = (D_800E6668 * 3) / 2;
            D_800E65F8.newRect[0].x = x0;
            x1 = (D_800E6670 * 3) / 2;
            width = (D_800E6648 * 3) / 2;
            D_800E65F8.newRect[1].x = x1;
            D_800E65F8.newRect[0].w = x0 + width;
            D_800E65F8.newRect[1].w = x1 + width;
        } else {
            if (D_800E1E58) {
                D_800E65F8.newRect[0].x = (D_800E6668 * 3) / 2;
                D_800E65F8.newRect[1].x = (D_800E6670 * 3) / 2;
            } else {
                D_800E65F8.newRect[0].x = D_800E6668;
                D_800E65F8.newRect[1].x = D_800E6670;
            }
            D_800E65F8.newSlice.w = 0x10;
            D_800E65F8.newRect[0].w = D_800E65F8.newRect[0].x + D_800E6648;
            D_800E65F8.newRect[1].w = D_800E65F8.newRect[1].x + D_800E6648;
        }
        D_800E6664 = 1;
        D_800E6660 = 0;
        D_800E65F8.newRect[0].y = D_800E666C;
        D_800E65F8.newRect[1].y = D_800E6674;
        D_800E65F8.newRect[0].h = D_800E666C + D_800E664C;
        D_800E65F8.newRect[1].h = D_800E6674 + D_800E664C;
        D_800E65F8.newSlice.h = D_800E664C;
    }
    *header = now;
    return data;
}

/* Stop the movie. */
void func_800DBE64(void) {
    VSync(0);
    func_8003F8C4(D_800E1E60);
    VSync(0);
    func_800A3D34(0);
    func_800A3AA4(0);
    VSync(0);
    if (D_800E66BC == 0) {
        func_800DA6E0();
    } else {
        func_80028614(D_8006B4CC);
    }
}

/* Stop the movie and free its memory. */
void func_800DBEE0(void) {
    func_800DBE64();
    DrawSync(0);
    VSync(0);
    func_8004AF74();
    func_8003D504(D_800E65F8.codes[0]);
    func_8003D504(D_800E65F8.codes[1]);
    func_8003D504(D_800E65F8.strip[0]);
    func_8003D504(D_800E65F8.strip[1]);
    func_8003D504(D_800E6640);
    func_800DA874();
    if (D_800E6760 == 2) {
        func_8003D504(D_800E6704);
    }
    D_800E65F8.codes[1] = 0;
    D_800E65F8.codes[0] = 0;
}

/* Run a menu that is a program of its own: 0 to 4: the menu, 0x10: a name, 0x20 to 0x22: the shops and the smith.
 * file4 and file5: resources with those numbers; both are unpacked and freed here. For developers: held L1 gives items, L2 all pictures for the windows, Cross an element. */
s32 func_800DBF90(u32 mode, void *file4, void *file5) {
    RECT r;
    s32 i, old;
    s32 *heap;

    D_8006B479 = 2;
    old = D_8006B3E8;
    D_8006B3E8 = 2;
    D_800E21F8 = 0;
    D_800E21F0 = 0;
    if (D_8006B3F4 | D_8006B456) {
        if (PAD.held & 4) {
            for (i = 0; i < 0x100; i++) {
                D_8006EBC8.h2718[i] = i + 1;
                D_8006EBC8.b2A18[i] = rand() % 100;
            }
        }
        if (PAD.held & 1) {
            D_8006EBC8.h37C4 = 0xFFFF;
        }
        if (PAD.held & 0x40) {
            func_800DD6F0(0x72);
        }
    }
    switch (mode) {
    case 1:
        if (!(D_8006B3F4 | D_8006B456)) {
            D_800E21F8 = 1;
        }
        break;
    case 0:
    case 2:
    case 3:
    case 4:
    case 0x10:
    case 0x20:
    case 0x21:
    case 0x22:
        break;
    }
    func_80041AEC(file4);
    func_80042004(file4);
    func_80041C0C(file4);
    func_8003D504(file4);
    if (D_8006EBC8.b2DE4[0] == 0) {
        r.x = 0x2C0;
        r.y = 0;
        r.w = 0x40;
        r.h = 0xE0;
        MoveImage2(&r, 0x240, 0);
        r.x = 0;
        r.y = 0x1C2;
        r.w = 0x100;
        r.h = 1;
        MoveImage2(&r, 0, 0x1C0);
    } else if (D_8006EBC8.b2DE4[1] == 0) {
        r.x = 0x2C0;
        r.y = 0;
        r.w = 0x40;
        r.h = 0xE0;
        MoveImage2(&r, 0x280, 0);
        r.x = 0;
        r.y = 0x1C2;
        r.w = 0x100;
        r.h = 1;
        MoveImage2(&r, 0, 0x1C1);
    }
    func_80041AEC(file5);
    func_80042004(file5);
    __asm__(".section .rodata\n.word 0\n.section .text"); /* FAKE: pads the first jump table to 8 bytes */
    func_80042214(file5);
    heap = func_8003BAF0(0);
    func_8003FA64();
    VSync(0);
    switch (mode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 0x30:
        SetDispMask(0);
        func_801D3174(mode);
        break;
    case 0x10:
        func_801D2900(D_800E21E8);
        break;
    case 0x20:
        func_801D2804(D_800E21EC);
        break;
    case 0x21:
        func_801D2C1C(D_800E21EC);
        break;
    case 0x22:
        func_801D3034(D_800E21EC);
        break;
    }
    ResetGraph(1);
    func_8003BB78(heap);
    func_80041C0C(file5);
    func_8003D504(file5);
    D_8006B3E8 = old;
    D_8006B479 = 0;
    return D_800E21F0;
}

/* Set D_800E21F4. */
void func_800DC308(void) {
    D_800E21F4 = 1;
}

/* Clear it. */
void func_800DC318(void) {
    D_800E21F4 = 0;
}

/* Use the saved settings; load: also the picture for the windows. */
void func_800DC324(s32 load) {
    s32 settings = D_80071C78;
    void *image;

    D_8007E6AC = 0;
    if (settings & 0x200) {
        D_8007E6AC = 1;
    }
    if (settings & 0x800) {
        D_8007E6AC |= 2;
    }
    if (settings & 0x400) {
        func_8002BB70(1);
    } else {
        func_8002BB70(0);
    }
    if (D_80071C78 & 4) {
        func_8004A428(1);
    } else {
        func_8004A428(0);
    }
    if (D_80071C78 & 0x100) {
        D_800641C4 = 0;
    } else {
        D_800641C4 = 1;
    }
    if (!((u32)D_8006EBC8.w30B0 & 8)) {
        D_8007E7A4 = 0;
    }
    if (load) {
        func_8004582C(5);
        image = func_8003D8F4(func_80044924(D_8007E7A4 + 0x725), 0, 6);
        func_80045F14(D_8007E7A4 + 0x725, image, 0);
        func_80044EE0(0);
        func_800DC7EC(image, 0x100, 0x1FD, 0x380, 0);
        func_8003D504(image);
    }
    D_8006EBC8.h2310[0x22] = D_8007E7A4;
}

/* Start a list of `count` lines whose textures begin at `first`. */
void func_800DC498(s32 first, u16 count) {
    s32 i;

    D_800E6910.count = count;
    for (i = 0; i < D_800E6910.count; i++) {
        D_800E6910.place[i] = first + i;
        D_800E6910.h2A[i] = 0;
    }
}

/* Set the texture of one line. */
void func_800DC4DC(s32 count, s32 n, s32 place) {
    D_800E6910.count = count;
    D_800E6910.place[n] = place;
    D_800E6910.h2A[n] = 0;
}

/* The list goes down one line: the first texture is free and gets the new last line. */
void func_800DC4FC(void) {
    u16 place = D_800E6910.place[0];
    u16 h2A = D_800E6910.h2A[0];
    s32 i;

    for (i = 0; i < D_800E6910.count - 1; i++) {
        D_800E6910.place[i] = D_800E6910.place[i + 1];
        D_800E6910.h2A[i] = D_800E6910.h2A[i + 1];
    }
    D_800E6910.place[D_800E6910.count - 1] = place;
    D_800E6910.h2A[D_800E6910.count - 1] = h2A;
    D_800E6910.change = 2;
    D_800E6910.next = D_800E6910.count - 1;
}

/* The list goes up one line: the last texture gets the new first line. */
void func_800DC5B0(void) {
    s32 i, j;
    u16 place, h2A;

    j = D_800E6910.count - 1;
    place = D_800E6910.place[j];
    h2A = D_800E6910.h2A[j];
    i = j;
    while (i > 0) {
        D_800E6910.place[i] = D_800E6910.place[i - 1];
        D_800E6910.h2A[i] = D_800E6910.h2A[i - 1];
        j = i - 1;
        i = j;
    }
    D_800E6910.place[0] = place;
    D_800E6910.h2A[0] = h2A;
    D_800E6910.change = 1;
    D_800E6910.next = 0;
}

/* All lines have to be made again. */
void func_800DC624(void) {
    D_800E6910.change = 3;
    D_800E6910.next = 0;
}

/* What changed. */
s32 func_800DC63C(void) {
    return D_800E6910.change;
}

/* The texture of a line. */
u16 func_800DC64C(s32 n) {
    return D_800E6910.place[n];
}

/* Always 0. */
u16 func_800DC668(s32 n) {
    return D_800E6910.h2A[n];
}

/* Go on to the next line that has to be made; 0: that was the last one. */
s32 func_800DC684(u8 *unused) {
    s32 change = D_800E6910.change;

    switch (change) {
    case 0:
        return 0;
    case 1:
    case 2:
        D_800E6910.change = 0;
        break;
    case 3:
        if (D_800E6910.next < D_800E6910.count) {
            D_800E6910.change = change;
        } else {
            D_800E6910.change = 0;
        }
        break;
    }
    func_800DC64C(D_800E6910.next);
    D_800E6910.next++;
    return D_800E6910.change;
}

/* The same again, for the shops. */
s32 func_800DC738(u8 *unused) {
    s32 change = D_800E6910.change;

    switch (change) {
    case 0:
        return 0;
    case 1:
    case 2:
        D_800E6910.change = 0;
        break;
    case 3:
        if (D_800E6910.next < D_800E6910.count) {
            D_800E6910.change = change;
        } else {
            D_800E6910.change = 0;
        }
        break;
    }
    func_800DC64C(D_800E6910.next);
    D_800E6910.next++;
    return D_800E6910.change;
}

/* Copy a TIM to the VRAM. x and y, and clutX and clutY: another place than the one in the file, if they are not 0. */
void func_800DC7EC(void *tim, s32 clutX, s32 clutY, s32 x, s32 y) {
    RECT r;
    s32 *p = (s32 *)tim + 2;

    if (((s32 *)tim)[1] & 8) {
        p = (s32 *)((u8 *)p + ((s32 *)tim)[2]);
        r = *(RECT *)((s32 *)tim + 3);
        if (clutX | clutY) {
            r.x = clutX;
            r.y = clutY;
        }
        LoadImage(&r, (s32 *)tim + 5);
        DrawSync(0);
    }
    clutX = (s32)p; /* FAKE: only steers register allocation */
    r = *(RECT *)((s32 *)clutX + 1);
    if (x | y) {
        r.x = x;
        r.y = y;
    }
    LoadImage(&r, (s32 *)clutX + 3);
    DrawSync(0);
}

/* Empty the list of texts. */
void func_800DC8C8(void) {
    D_800E6840.done = 0;
    D_800E6840.count = 0;
    D_800E6838 = 2;
}

/* Add a text. */
void func_800DC8E8(char *text, s32 h) {
    s32 i = D_800E6840.count;

    D_800E6840.texts[i] = text;
    D_800E6840.h[i] = h;
    D_800E6840.count++;
}

/* Text n is done. */
s32 func_800DC920(s32 n) {
    return n < D_800E6840.done;
}

/* All texts are done. */
s32 func_800DC930(void) {
    return D_800E6840.done >= D_800E6840.count;
}

/* Do one text (this version does nothing with it). */
s32 func_800DC950(void) {
    if (D_800E6838 != 0) {
        D_800E6838--;
        return 0;
    }
    if (D_800E6840.done >= D_800E6840.count) {
        return 1;
    }
    D_800E6840.busy[D_800E6840.done] = 0;
    D_800E6840.done++;
    return 0;
}

/* Text n is done. */
s32 func_800DC9B0(s32 a, s32 b, s32 n) {
    return func_800DC920(n) != 0;
}

/* The same as func_800DC950 without the wait at the start. */
s32 func_800DC9D0(void) {
    if (D_800E6840.done >= D_800E6840.count) {
        return 1;
    }
    D_800E6840.busy[D_800E6840.done] = 0;
    D_800E6840.done++;
    return 0;
}

/* The same. */
s32 func_800DCA10(s32 a, s32 b, s32 n) {
    return func_800DC920(n) != 0;
}

/* The character is there: has joined and has not left. */
s32 func_800DCA30(s32 character) {
    if (character < 0x20) {
        return ((u32)D_8006EBC8.recruited[0] & ~(u32)D_8006EBC8.gone[0]) & (1 << character);
    }
    return ((u32)D_8006EBC8.recruited[1] & ~(u32)D_8006EBC8.gone[1]) & (1 << (character - 0x20));
}

/* How often element n of the grid can still be used. */
s32 func_800DCA94(s32 character, s32 n) {
    u8 both = D_8006EBC8.b3374[character * 24 + n / 2];

    if (!(n & 1)) {
        return both & 0xF;
    }
    return both >> 4;
}

/* Set that. */
void func_800DCADC(s32 character, s32 n, s32 v) {
    s32 bits;

    if (n & 1) {
        bits = v << 4;
        v = 0xF;
    } else {
        bits = v & 0xF;
        v = 0xF0;
    }
    D_8006EBC8.b3374[character * 24 + n / 2] = (D_8006EBC8.b3374[character * 24 + n / 2] & v) | bits;
}

/* Fill up the elements in the grid of a member that are used up when they are used, from those that are left.
 * It cannot work: 0xC000 and 0xC0 should be 0x3FFF, n * member is no place, and full is 10 here but the array has 4 bits for each. */
s32 func_800DCB3C(s32 member, Element *elements) {
    s32 n = 0;
    s32 level, j, character;
    u16 *grid, *open, element;

    character = D_8006EBC8.b2DE4[member];
    grid = D_8006EBC8.chars[character].h40;
    open = D_8006EBC8.chars[character].h30;
    for (level = 0; level < 8; level++) {
        for (j = 0; j < 11; j++) {
            if ((open[level] >> j) & 1) {
                element = grid[n];
                if (!(element & 0x4000) && ((u32)elements[element & 0xC000].flags & 0x30) == 0x10) {
                    while (D_8006EBC8.b3374[n * member] < 10) {
                        if (func_800DD68C(grid[n] & 0xC0) == 0) {
                            break;
                        }
                    }
                }
                n++;
            }
        }
    }
    return 0;
}

/* Sort by number, empty places at the end. */
void func_800DCCE8(u16 *ids, u8 *counts, s32 n) {
    s32 i, j;

    for (i = 0; i < n - 1; i++) {
        for (j = i; j < n; j++) {
            u16 a = ids[i];
            u16 b = ids[j];

            if (b < a || a == 0) {
                u8 t;

                ids[i] = b;
                ids[j] = a;
                t = counts[i];
                counts[i] = counts[j];
                counts[j] = t;
            }
        }
    }
}

/* The other way round. */
void func_800DCD7C(u16 *ids, u8 *counts, s32 n) {
    s32 i, j;

    for (i = 0; i < n - 1; i++) {
        for (j = i; j < n; j++) {
            u16 a = ids[i];
            u16 b = ids[j];

            if (a < b || a == 0) {
                u8 t;

                ids[i] = b;
                ids[j] = a;
                t = counts[i];
                counts[i] = counts[j];
                counts[j] = t;
            }
        }
    }
}

/* Take the elements with numbers from `first` to `last` out of the inventory, sorted. Returns how many. */
s32 func_800DCE10(u16 *ids, u8 *counts, u16 *ids2, u8 *counts2, s32 first, s32 last, s32 down) {
    s32 i, j, n;

    for (n = i = 0; i < 0xC0; i++) {
        s32 id = D_8006EBC8.h2B98[i];

        if (id >= first && id <= last) {
            ids2[n] = id;
            counts2[n] = D_8006EBC8.b2D18[i];
            n++;
            D_8006EBC8.h2B98[i] = 0;
            D_8006EBC8.b2D18[i] = 0;
        }
    }
    if (down) {
        func_800DCD7C(ids2, counts2, n);
    } else {
        func_800DCCE8(ids2, counts2, n);
    }
    for (j = i = 0; i < n; i++) {
        ids[j] = ids2[i];
        counts[j++] = counts2[i];
    }
    return j;
}

/* Sort the elements in the inventory.
 * 0: first the color of the character, then the others, then the opposite color, 1: ones that are used up first, 2: by kind. */
s32 func_800DCF40(s32 mode, s32 character, Element *elements) {
    s32 n = 0;
    s32 i, m, color, opposite, id;
    u16 *ids, *ids2;
    u8 *counts, *counts2;

    color = D_8006EBC8.chars[character].element & 0xFC;
    switch (color) {
    case 4:
        opposite = 0x40;
        break;
    case 8:
        opposite = 0x10;
        break;
    case 0x10:
        opposite = 8;
        break;
    case 0x20:
        opposite = 0x80;
        break;
    case 0x40:
        opposite = 4;
        break;
    case 0x80:
        opposite = 0x20;
        break;
    }
    ids = func_8003D8F4(0x180, 0, 6);
    counts = func_8003D8F4(0xC0, 0, 6);
    for (i = 0; i < 0xC0; i++) {
        ids[i] = 0;
        counts[i] = 0;
    }
    ids2 = func_8003D8F4(0x180, 0, 6);
    counts2 = func_8003D8F4(0xC0, 0, 6);
    for (i = 0; i < 0xC0; i++) {
        ids2[i] = 0;
        counts2[i] = 0;
    }
    switch (mode) {
    case 0:
        for (i = 0, m = 0; i < 0xC0; i++) {
            if (D_8006EBC8.h2B98[i] != 0) {
                id = D_8006EBC8.h2B98[i];
                if (!(elements[id].color & color)) {
                    continue;
                }
                ids2[m] = id;
                counts2[m] = D_8006EBC8.b2D18[i];
                m++;
                D_8006EBC8.h2B98[i] = 0;
                D_8006EBC8.b2D18[i] = 0;
            }
        }
        func_800DCCE8(ids2, counts2, m);
        n = 0;
        for (i = 0; i < m; i++) {
            ids[n] = ids2[i];
            counts[n] = counts2[i];
            n++;
        }
        for (i = 0, m = 0; i < 0xC0; i++) {
            if (D_8006EBC8.h2B98[i] != 0) {
                id = D_8006EBC8.h2B98[i];
                if (!(elements[id].color & opposite)) {
                    continue;
                }
                ids2[m] = id;
                counts2[m] = D_8006EBC8.b2D18[i];
                m++;
                D_8006EBC8.h2B98[i] = 0;
                D_8006EBC8.b2D18[i] = 0;
            }
        }
        func_800DCCE8(D_8006EBC8.h2B98, D_8006EBC8.b2D18, 0xC0);
        for (i = 0; i < 0xC0; i++) {
            if (D_8006EBC8.h2B98[i] != 0) {
                ids[n] = D_8006EBC8.h2B98[i];
                counts[n] = D_8006EBC8.b2D18[i];
                n++;
                D_8006EBC8.h2B98[i] = 0;
                D_8006EBC8.b2D18[i] = 0;
            }
        }
        for (i = 0; i < m; i++) {
            ids[n] = ids2[i];
            counts[n] = counts2[i];
            n++;
        }
        n += func_800DCE10(&ids[n], &counts[n], ids2, counts2, 49, 9999, 0);
        break;
    case 1:
        n += func_800DCE10(&ids[n], &counts[n], ids2, counts2, 1, 48, 1);
        n += func_800DCE10(&ids[n], &counts[n], ids2, counts2, 49, 9999, 0);
        break;
    case 2:
        n += func_800DCE10(&ids[n], &counts[n], ids2, counts2, 128, 128, 0);
        n += func_800DCE10(&ids[n], &counts[n], ids2, counts2, 85, 107, 0);
        n += func_800DCE10(&ids[n], &counts[n], ids2, counts2, 49, 84, 0);
        n += func_800DCE10(&ids[n], &counts[n], ids2, counts2, 1, 48, 1);
        n += func_800DCE10(&ids[n], &counts[n], ids2, counts2, 108, 125, 1);
        n += func_800DCE10(&ids[n], &counts[n], ids2, counts2, 1, 9999, 0);
        break;
    }
    for (i = 0; i < 0xC0; i++) {
        D_8006EBC8.h2B98[i] = ids[i];
        D_8006EBC8.b2D18[i] = counts[i];
    }
    func_8003D504(ids);
    func_8003D504(counts);
    func_8003D504(ids2);
    func_8003D504(counts2);
    return n;
}

/* List the elements in the inventory. kind 0: only those with bit 0x80, else all, after two empty lines. 0x4000: the character can use it. Returns the length. */
s32 func_800DD534(s32 kind, s32 character, ElementUse *use, Element *elements, s16 *list) {
    s32 n = 0;
    s32 mask = 0x80;
    s32 none = -1;
    s32 i;
    u32 bit;

    for (i = 0xBF; i >= 0; i--) {
        list[i] = none;
    }
    if (kind) {
        n += 2;
        list[0] = -1;
        list[1] = -1;
    }
    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8.h2B98[i] != 0) {
            if ((use[D_8006EBC8.h2B98[i]].bB & mask) || kind) {
                list[n] = i;
                if (character < 0x20) {
                    bit = use[D_8006EBC8.h2B98[i]].users[0] >> character;
                } else {
                    bit = use[D_8006EBC8.h2B98[i]].users[1] >> (character - 0x20);
                }
                if (bit & 1) {
                    list[n] = i | 0x4000;
                }
                if (elements[D_8006EBC8.h2B98[i]].flags < 0 && elements[D_8006EBC8.h2B98[i]].color != D_8006EBC8.chars[character].element) {
                    list[n] = i;
                }
                n++;
            }
        }
    }
    return n;
}

/* Take one away; 0: there is none. */
s32 func_800DD68C(s32 id) {
    s32 found = 0;
    s32 i;

    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8.h2B98[i] == id) {
            if (D_8006EBC8.b2D18[i] != 0) {
                D_8006EBC8.b2D18[i]--;
                found = 1;
                if (D_8006EBC8.b2D18[i] == 0) {
                    D_8006EBC8.h2B98[i] = 0;
                }
                break;
            }
        }
    }
    return found;
}

/* Add one, up to 99. */
s32 func_800DD6F0(s32 id) {
    s32 found = 0;
    s32 i;

    for (i = 0; i < 0xC0; i++) {
        if (D_8006EBC8.h2B98[i] == id) {
            if (D_8006EBC8.b2D18[i] < 99) {
                D_8006EBC8.b2D18[i]++;
            }
            found = 1;
            break;
        }
    }
    if (!found) {
        for (i = 0; i < 0xC0; i++) {
            if (D_8006EBC8.h2B98[i] == 0) {
                D_8006EBC8.h2B98[i] = id;
                D_8006EBC8.b2D18[i] = 1;
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* List the elements in one level of the grid of a member, -1: empty place. Returns how many. */
s32 func_800DD798(s32 member, s32 level, s16 *list) {
    s32 n = 0;
    s32 count = 0;
    s32 none = -1;
    s32 i, j;
    u16 *open, *grid;

    open = D_8006EBC8.chars[D_8006EBC8.b2DE4[member]].h30;
    grid = D_8006EBC8.chars[D_8006EBC8.b2DE4[member]].h40;
    for (j = 10; j >= 0; j--) {
        list[j] = none;
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 11; j++) {
            if ((open[i] >> j) & 1) {
                if (!(grid[n] & 0x4000) && i == level) {
                    list[j] = grid[n] & 0x3FFF;
                    count++;
                }
                n++;
            }
        }
    }
    return count;
}

/* The number in Character.h40 of a place in the grid. */
s32 func_800DD878(s32 member, s32 level, s32 at) {
    u8 *base = (u8 *)&D_8006EBC8 + member;
    u8 *grid, *open;
    u16 *element;
    s32 off = base[0x2DE4] * sizeof(Character);
    s32 n = 0;
    s32 best = n;
    s32 i = n;
    s32 j = 0;
    s32 bits;

    grid = (u8 *)D_8006EBC8.chars[0].h40 + off;
    open = (u8 *)D_8006EBC8.chars[0].h30 + off;
    for (; i < 8; i++) {
        j = 0;
        bits = *(u16 *)open;
        element = (u16 *)(n * 2 + (u32)grid);
        for (; j < 11; j++) {
            if ((bits >> j) & 1) {
                if (!(*element & 0x4000) && i == level && at == j) {
                    best = n;
                }
                element += 1;
                n += 1;
            }
        }
        open += 2;
    }
    return best;
}

/* Put the lines with items below 0x20 at the end of the list. */
void func_800DD934(s16 *list) {
    s32 n = 0;
    u16 *sorted = func_8003D8F4(0x300, n, 6);
    s32 i;
    u16 none = 0x4000;

    for (i = 0x17F; i >= 0; i--) {
        sorted[i] = none;
    }
    n++;
    for (i = 0; i < 0x17F; i++) {
        if (list[i] != 0x4000 && D_8006EBC8.h2718[list[i] & 0x3FFF] >= 0x20) {
            sorted[n++] = list[i];
        }
    }
    for (i = 0; i < 0x17F; i++) {
        if (list[i] != 0x4000 && D_8006EBC8.h2718[list[i] & 0x3FFF] < 0x20) {
            sorted[n++] = list[i];
        }
    }
    for (i = 0; i < 0x180; i++) {
        list[i] = sorted[i];
    }
    func_8003D504(sorted);
}

/* List the equipment in the inventory. kind: of equipment, side: which half of EquipmentUse.kind it is in, slot: of the character, for accessories.
 * 0x8000: the character can use it, and has no other accessory that does the same. 0x4000: empty line. */
s32 func_800DDA88(s32 kind, s32 side, s32 character, EquipmentUse *use, Equipment *equipment, s16 *list, s32 slot) {
    s32 i, j, n;
    s16 none;
    s32 mask = 0;

    switch (side) {
    case 0:
        mask = 0xF;
        break;
    case 1:
        mask = 0xF0;
        break;
    case 2:
        mask = 0xFF;
        break;
    }
    none = 0x4000;
    for (i = 0x17F; i >= 0; i--) {
        list[i] = none;
    }
    slot = D_8006EBC8.chars[character].h24[slot];
    for (i = 0, n = 0; i < 0x180; i++) {
        if (D_8006EBC8.h2718[i] != 0 && ((kind == 2 && D_8006EBC8.h2718[i] < 0x20) || (use[D_8006EBC8.h2718[i]].kind & mask) == kind)) {
            list[n] = i;
            if (character < 0x20) {
                if ((use[D_8006EBC8.h2718[i]].users[0] >> character) & 1) {
                    s32 can = -0x8000;

                    list[n] = i | can;
                }
            } else {
                u32 users = use[D_8006EBC8.h2718[i]].users[1];

                if ((users >> (character - 0x20)) & 1) {
                    s32 can = -0x8000;

                    list[n] = i | can;
                }
            }
            if (kind == 2) {
                equipment[0].hA = 0;
                if ((equipment[slot].hA & equipment[D_8006EBC8.h2718[i]].hA) == 0) {
                    for (j = 0; j < 3; j++) {
                        if (equipment[D_8006EBC8.chars[character].h24[j]].hA & equipment[D_8006EBC8.h2718[i]].hA) {
                            list[n] &= 0x7FFF;
                        }
                    }
                }
            }
            n++;
        }
    }
    if (kind == 2) {
        func_800DD934(list);
    }
    return n + 1;
}

/* Take one away; 0: there is none. */
s32 func_800DDD44(s32 id) {
    s32 found = 0;
    s32 i;

    for (i = 0; i < 0x180; i++) {
        if (D_8006EBC8.h2718[i] == id) {
            if (D_8006EBC8.b2A18[i] != 0) {
                D_8006EBC8.b2A18[i]--;
                found = 1;
                if (D_8006EBC8.b2A18[i] == 0) {
                    D_8006EBC8.h2718[i] = 0;
                }
                break;
            }
        }
    }
    return found;
}

/* Add one, up to 99. */
s32 func_800DDDA8(s32 id) {
    s32 found = 0;
    s32 i;

    for (i = 0; i < 0x180; i++) {
        if (D_8006EBC8.h2718[i] == id) {
            if (D_8006EBC8.b2A18[i] < 99) {
                D_8006EBC8.b2A18[i]++;
            }
            found = 1;
            break;
        }
    }
    if (!found) {
        for (i = 0; i < 0x180; i++) {
            if (D_8006EBC8.h2718[i] == 0) {
                D_8006EBC8.h2718[i] = id;
                D_8006EBC8.b2A18[i] = 1;
                found = 1;
                break;
            }
        }
    }
    return found;
}

/* Draw an arrow of a list, which moves up or down again and again. */
void func_800DDE50(s32 x, s32 y, s32 n, s32 down, void *parts) {
    s32 way = D_800E6810[n].h.hi;

    switch (down) {
    case 0:
        func_8004257C((s16)x, (s16)(y - way), parts, 5, D_8007EE0C + 4, 0, 0x808080);
        break;
    case 1:
        func_8004257C((s16)x, (s16)(y + way), parts, 7, D_8007EE0C + 4, 0, 0x808080);
        break;
    }
    if (D_800E6810[n].w > 0x40000) {
        D_800E6810[n].w = 0;
    } else {
        D_800E6810[n].w += D_1F800010 * 0x3000;
    }
}

/* For developers: show the controller and light up the buttons that are held. */
void func_800DDF50(s32 x, s32 y, void *parts) {
    s32 buttons[0xE] = { 4, 1, 0x8000, 0x2000, 0x1000, 0x4000, 0x100, 0x800, 0x20, 0x40, 0x80, 0x10, 8, 2 };
    s32 colors[0xE];
    s32 i, left;

    if (D_1F800014 + 0x320 <= D_1F80000C && D_8006B3EF != 0) {
        for (i = 0; i < 14; i++) {
            if (PAD.held & buttons[i]) {
                colors[i] = 0x808080;
            } else {
                colors[i] = 0x303030;
            }
        }
        left = x + 0x10;
        func_8004257C((s16)left, (s16)(y + 0x20), parts, 0xA9, D_8007EE0C, 0, colors[0]);
        func_8004257C((s16)left, (s16)(y + 0x20), parts, 0xAA, D_8007EE0C, 0, colors[1]);
        func_8004257C((s16)left, (s16)(y + 0x40), parts, 0xA3, D_8007EE0C, 0, colors[2]);
        func_8004257C((s16)left, (s16)(y + 0x40), parts, 0xA4, D_8007EE0C, 0, colors[3]);
        func_8004257C((s16)left, (s16)(y + 0x40), parts, 0xA5, D_8007EE0C, 0, colors[4]);
        func_8004257C((s16)left, (s16)(y + 0x40), parts, 0xA6, D_8007EE0C, 0, colors[5]);
        left = x + 0x2E;
        func_8004257C((s16)left, (s16)(y + 0x50), parts, 0xA7, D_8007EE0C, 0, colors[6]);
        func_8004257C((s16)(x + 0x42), (s16)(y + 0x50), parts, 0xA8, D_8007EE0C, 0, colors[7]);
        left = x + 0x4C;
        func_8004257C((s16)(x + 0x74), (s16)(y + 0x34), parts, 0x7C, D_8007EE0C, 0, colors[8]);
        func_8004257C((s16)(x + 0x60), (s16)(y + 0x48), parts, 0x7D, D_8007EE0C, 0, colors[9]);
        func_8004257C((s16)left, (s16)(y + 0x34), parts, 0x7E, D_8007EE0C, 0, colors[0xA]);
        func_8004257C((s16)(x + 0x60), (s16)(y + 0x20), parts, 0x7F, D_8007EE0C, 0, colors[0xB]);
        func_8004257C((s16)(x + 0x6A), (s16)(y + 0x20), parts, 0xAB, D_8007EE0C, 0, colors[0xC]);
        func_8004257C((s16)(x + 0x6A), (s16)(y + 0x20), parts, 0xAC, D_8007EE0C, 0, colors[0xD]);
    }
}

INCLUDE_ASM("asm/ov_field/nonmatchings/field_800A39B4", func_800DE330);

INCLUDE_ASM("asm/ov_field/nonmatchings/field_800A39B4", func_800DEA18);

/* Draw a character of the field. */
void func_800DF244(Actor *actor, u32 *ot) {
    VECTOR pos;
    SVECTOR lightPos;
    s32 i, n;
    u8 flags;

    D_800A1270 = D_800A126C = D_800A123C;
    D_800A122C = D_800A1224 = D_800A1240;
    if (!(actor->flags & 1)) {
        actorGetPointPos(actor, 9, &pos);
        lightPos.vx = pos.vx;
        lightPos.vy = pos.vy;
        lightPos.vz = pos.vz;
        func_80021C38(&lightPos, 0);
        if (actor->flags & 0x160) {
            func_80020E94(actor, D_800A1270, D_800A122C);
        } else {
            n = actorFileCountMeshes(actor->model);
            for (i = 0, flags = 0; i < n; i++) {
                flags |= actor->colors[i].cd;
            }
            if (flags & 0x60) {
                func_80020E94(actor, D_800A1270, D_800A122C);
            } else {
                actorTransformVerts(actor, &D_800A1270);
            }
        }
        gte_SetRotMatrix(D_800A1274);
        gte_SetTransMatrix(D_800A1274);
        func_800DF3DC(actor, ot);
    }
}

/* Draw the parts of a model: groups of triangles (0x24) and quadrangles (0x2C), with a function for each kind. */
void func_800DF3DC(Actor *actor, u32 *ot) {
    s32 i, n, kind, data, count;
    CVECTOR c;
    s32 *p;

    for (i = *actor->model->meshes - 1; i >= 0; i--) {
        actorMeshPrims(actor, i, &p);
        n = *p++;
        c = actor->colors[i];
        D_800A1244.r = (actor->color.r * c.r) / 128;
        D_800A1244.g = (actor->color.g * c.g) / 128;
        D_800A1244.b = (actor->color.b * c.b) / 128;
        D_800A1250.r = (actor->waterColor.r * c.r) / 128;
        D_800A1250.g = (actor->waterColor.g * c.g) / 128;
        D_800A1250.b = (actor->waterColor.b * c.b) / 128;
        D_800A1244.cd = D_800A1250.cd = (c.cd | actor->flags) & 2;
        if (actor->flags & 2) {
            D_800A1228 = actor->tpage;
        } else {
            D_800A1228 = (actor->tpage & 0xFF9F) | ((c.cd & 0xC) << 3);
        }
        if (!(c.cd & 1)) {
            do {
                kind = *p++;
                data = *p++;
                count = kind >> 16;
                kind &= 0xFFFF;
                D_800A1244.cd = (c.cd | actor->flags) & 2;
                switch (kind) {
                case 0x24:
                    if ((actor->flags & 0x160) || (c.cd & 0x60)) {
                        D_800A1244.cd = c.cd;
                        func_800205B0(actor, (void *)data, count, ot);
                    } else if (D_1F800014 + count * 32 < D_1F80000C) {
                        if (c.cd & 0x10) {
                            func_800DFA74(actor, (void *)data, count, ot);
                        } else {
                            func_800DF768(actor, (void *)data, count, ot);
                        }
                    }
                    break;
                case 0x2C:
                    if ((actor->flags & 0x160) || (c.cd & 0x60)) {
                        D_800A1244.cd = c.cd;
                        func_8002096C(actor, (void *)data, count, ot);
                    } else if (D_1F800014 + count * 40 < D_1F80000C) {
                        if (c.cd & 0x10) {
                            func_800E0148(actor, (void *)data, count, ot);
                        } else {
                            func_800DFDA8(actor, (void *)data, count, ot);
                        }
                    }
                    break;
                }
            } while (--n != 0);
        }
    }
}

INCLUDE_ASM("asm/ov_field/nonmatchings/field_800A39B4", func_800DF768);

INCLUDE_ASM("asm/ov_field/nonmatchings/field_800A39B4", func_800DFA74);

INCLUDE_ASM("asm/ov_field/nonmatchings/field_800A39B4", func_800DFDA8);

INCLUDE_ASM("asm/ov_field/nonmatchings/field_800A39B4", func_800E0148);
