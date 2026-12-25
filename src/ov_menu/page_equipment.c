#include "menu.h"
#include "ov_menu/menu_parts.h"

/* The page of the equipment. */

/* Equip page: start to load the tables. */
void equipBeginLoad(void) {
    fileSetDirectory(9);
    gMenu.equipment = memAlloc(fileSize(8), 0, 6);
    gEquipUses = memAlloc(fileSize(0xA), 0, 6);
    gEquipTexts = memAlloc(fileSize(0xB), 0, 6);
    gEquipLoads[0].file = 8;
    gEquipLoads[0].dst = gMenu.equipment;
    gEquipLoads[1].file = 0xA;
    gEquipLoads[1].dst = gEquipUses;
    gEquipLoads[2].file = 0xB;
    gEquipLoads[2].dst = gEquipTexts;
    gEquipLoads[3].dst = 0;
    fileListLoad(gEquipLoads, 0);
}

/* Set up the equip page. */
void equipPageInit(void) {
    s32 unused[8]; /* FAKE: unused stack slot */
    RECT r = { 0x220, 0, 0x20, 0x100 };
    s32 i;

    menuLoadFirstPortrait(1);
    gEquipList = memAlloc(0x300, 0, 6);
    filesWait(0);
    menuClearOffsets();
    menuPortraitKeep(gMenu.member);
    gMenu.top = 0;
    gMenu.listFrames = 0;
    lineListStart(0x10, 0xB);
    lineListAllNew();
    gMenu.last[0] = 4;
    gMenu.last[1] = 0xA;
    gMenu.delay = 2;
    gMenuBrightness = 0x80;
    gMenu.listFrames = 0;
    gMenu.page = 0;
    gMenu.line[1] = 0;
    gMenu.line[0] = 0;
    gMenu.frames = 0;
    gMenu.count = equipmentListMake(0, 0, gSave.party[gMenu.member], gEquipUses, gMenu.equipment, gEquipList, 0);
    for (i = 0; i < 3; i++) {
        gMenu.texts[i + 0xC] = 0;
        gMenu.texts[i + 0x1C] = 0;
    }
    equipDrawAll();
    equipDrawHalfLater(2, 2);
}

/* Draw only the left half for two frames. */
void equipDrawLeft(void) {
    gEquipDrawsLeft = 1;
    gMenu.frames = 2;
    setRECT(&gDrawBuffers[0].draw.clip, 0, 0, 0x100, 0x1C0);
    setRECT(&gDrawBuffers[1].draw.clip, 0, 0, 0x100, 0x1C0);
}

/* Draw only the right half, until equipDrawRightEnd. */
void equipDrawRight(void) {
    gEquipDrawsRight = 1;
    gMenu.frames = 0;
    setRECT(&gDrawBuffers[0].draw.clip, 0x100, 0, 0x100, 0x1C0);
    setRECT(&gDrawBuffers[1].draw.clip, 0x100, 0, 0x100, 0x1C0);
}

/* Draw the whole screen again. */
void equipDrawAll(void) {
    gEquipDrawsRight = 0;
    gEquipDrawsLeft = 0;
    setRECT(&gDrawBuffers[0].draw.clip, 0, 0, 0x200, 0x1C0);
    setRECT(&gDrawBuffers[1].draw.clip, 0, 0, 0x200, 0x1C0);
}

/* Draw only one half (half 1: left, 2: right) after delay frames. */
void equipDrawHalfLater(s32 half, s32 delay) {
    gEquipHalfWanted = half;
    gEquipHalfDelay = delay;
}

/* ... count them. */
void equipDrawHalfCount(void) {
    s32 v = gEquipHalfWanted;

    if (v != 0) {
        if (gEquipHalfDelay == 0) {
            switch (v) {
            case 1:
                equipDrawLeft();
                break;
            case 2:
                equipDrawRight();
                break;
            }
            gEquipHalfWanted = 0;
        } else {
            gEquipHalfDelay--;
        }
    }
}

/* End of equipDrawLeft. */
void equipDrawLeftEnd(void) {
    if (gEquipDrawsLeft != 0) {
        if (gMenu.frames == 0) {
            gEquipDrawsLeft = 0;
            setRECT(&gDrawBuffers[0].draw.clip, 0, 0, 0x200, 0x1C0);
            setRECT(&gDrawBuffers[1].draw.clip, 0, 0, 0x200, 0x1C0);
        } else {
            gMenu.frames--;
        }
    }
}

/* End of equipDrawRight: when the list is complete. */
void equipDrawRightEnd(void) {
    if (gEquipDrawsRight != 0 && gMenu.listFrames >= 0x11) {
        gEquipDrawsRight = 0;
        setRECT(&gDrawBuffers[0].draw.clip, 0, 0, 0x200, 0x1C0);
        setRECT(&gDrawBuffers[1].draw.clip, 0, 0, 0x200, 0x1C0);
    }
}

/* Glenn with the second Einlanzer (0x40): he gets another portrait and model, and his own
 * SonicSword and Dive&Drive are swapped with the versions for two swords (and back without it). */
void equipGlennSwords(s32 portrait) {
    u16 *grid = gSave.chars[0x13].grid;
    s32 i;

    if (portrait != 0x13)
        return;
    if (gSave.chars[0x13].weapon == 0x40) {
        gSave.chars[0x13].portrait = 0x32;
        for (i = 0; i < 0x30; i++) {
            if ((grid[i] & 0x3FFF) == 0xDA)
                grid[i] = (grid[i] & 0x4000) | 0x9A;
            if ((grid[i] & 0x3FFF) == 0xDB)
                grid[i] = (grid[i] & 0x4000) | 0x9B;
        }
    } else {
        gSave.chars[0x13].portrait = portrait;
        for (i = 0; i < 0x30; i++) {
            if ((grid[i] & 0x3FFF) == 0x9A)
                grid[i] = (grid[i] & 0x4000) | 0xDA;
            if ((grid[i] & 0x3FFF) == 0x9B)
                grid[i] = (grid[i] & 0x4000) | 0xDB;
        }
    }
}

/* Put together what the character's five pieces of equipment do. */
void equipAddEffects(s32 character) {
    s32 t[3];
    s32 i;
    u32 n, armor;
    s32 h, statusBits2;

    n = gSave.chars[character].weapon;
    armor = gSave.chars[character].armor;
    t[0] = gSave.chars[character].accessories[0];
    t[1] = gSave.chars[character].accessories[1];
    t[2] = gSave.chars[character].accessories[2];
    h = 0;
    statusBits2 = 0;
    if (n != 0) {
        h = gMenu.equipment[n].status;
        statusBits2 = gMenu.equipment[n].status2;
    }
    if (armor != 0) {
        h |= gMenu.equipment[armor].status;
        statusBits2 |= gMenu.equipment[armor].status2;
    }
    for (i = 0; i < 3; i++) {
        if (t[i] != 0) {
            h |= gMenu.equipment[t[i]].status;
            statusBits2 |= gMenu.equipment[t[i]].status2;
        }
    }
    gSave.chars[character].itemStatus = (gSave.chars[character].itemStatus & 0x400400) | h;
    gSave.chars[character].itemStatus2 = statusBits2;
}

/* Equip page: stats before and after, item list, pad input. */
s32 equipPage(void) {
    s32 px[2] = { 0x2A, 0xFD };
    s32 py[6] = { 0x2A, 0xC4, 0xF4, 0x124, 0x13C, 0x154 };
    static const u8 fmt3[] = "%3d"; /* own copy: this was a separate object file */
    s32 old[3];
    s32 fresh[3];
    u8 buf[0x10];
    u8 buf2[0x10];
    s32 i, weapon, armor, newWeapon, newArmor, os18, os19, os1C, os1D, os1A, os1B, shownHit, shownEvade, ns18, ns19, ns1A, ns1B, ns1C, ns1D, k, n, arrow, t, equipList, item, y, *oldPiece, hitLimited, evadeLimited, col, piece, barCount, place;

    equipDrawHalfCount();
    equipDrawLeftEnd();
    equipDrawRightEnd();
    if (gMenu.delay != 0) {
        gMenu.delay--;
    }
    weapon = gSave.chars[gSave.party[gMenu.member]].weapon;
    armor = gSave.chars[gSave.party[gMenu.member]].armor;
    old[0] = gSave.chars[gSave.party[gMenu.member]].accessories[0];
    old[1] = gSave.chars[gSave.party[gMenu.member]].accessories[1];
    old[2] = gSave.chars[gSave.party[gMenu.member]].accessories[2];
    os18 = gSave.chars[gSave.party[gMenu.member]].strength;
    os19 = gSave.chars[gSave.party[gMenu.member]].resistance;
    os1A = gSave.chars[gSave.party[gMenu.member]].accuracy;
    os1B = gSave.chars[gSave.party[gMenu.member]].agility;
    os1C = gSave.chars[gSave.party[gMenu.member]].magic;
    os1D = gSave.chars[gSave.party[gMenu.member]].magicResistance;
    for (i = 0; i < 3; i++) {
        s32 piece = old[i];
        Equipment *equipment = (Equipment *)(piece * 28 + (s32)gMenu.equipment);
        s32 bonuses = equipment->bonuses;

        if (piece != 0) {
            if (bonuses & 0x20) {
                os18 += equipment->power;
                os1C += equipment->magic;
                os1A += equipment->aim / 3;
            } else if (bonuses & 0x40) {
                os19 += equipment->power;
                os1D += equipment->magic;
                os1B += equipment->aim;
            }
        }
    }
    os18 += gMenu.equipment[weapon].power;
    os19 += gMenu.equipment[armor].power;
    os1C += gMenu.equipment[weapon].magic;
    os1D += gMenu.equipment[armor].magic;
    os1A = (os1A * 2) / 3 + gMenu.equipment[weapon].aim / 3;
    os1B += gMenu.equipment[armor].aim;
    gEquipShowsChange = 0;
    gEquipCanPut = 0;
    equipList = gEquipList[gMenu.top + gMenu.line[1]];
    item = gSave.items[equipList & 0x3FFF];
    if (equipList & 0x8000) {
        gEquipShowsChange = 1;
        gEquipCanPut = 1;
    } else if (equipList & 0x4000) {
        item = 0;
    }
    newWeapon = weapon;
    newArmor = armor;
    fresh[0] = old[0];
    fresh[1] = old[1];
    fresh[2] = old[2];
    switch (gMenu.line[0]) {
    case 0:
        newWeapon = item;
        break;
    case 1:
        newArmor = item;
        break;
    case 2:
    case 3:
    case 4:
        fresh[gMenu.line[0] - 2] = item;
        if (item == 0 && old[gMenu.line[0] - 2] != 0) {
            gEquipShowsChange = 1;
            gEquipCanPut = 1;
        }
        break;
    }
    ns18 = gSave.chars[gSave.party[gMenu.member]].strength;
    ns19 = gSave.chars[gSave.party[gMenu.member]].resistance;
    ns1A = gSave.chars[gSave.party[gMenu.member]].accuracy;
    ns1B = gSave.chars[gSave.party[gMenu.member]].agility;
    ns1C = gSave.chars[gSave.party[gMenu.member]].magic;
    ns1D = gSave.chars[gSave.party[gMenu.member]].magicResistance;
    for (i = 0; i < 3; i++) {
        s32 piece = fresh[i];
        Equipment *equipment = (Equipment *)(piece * 28 + (s32)gMenu.equipment);
        s32 bonuses = equipment->bonuses;

        if (piece != 0) {
            if (bonuses & 0x20) {
                ns18 += equipment->power;
                ns1C += equipment->magic;
                ns1A += equipment->aim / 3;
            } else if (bonuses & 0x40) {
                ns19 += equipment->power;
                ns1D += equipment->magic;
                ns1B += equipment->aim;
            }
        }
    }
    ns18 += gMenu.equipment[newWeapon].power;
    ns19 += gMenu.equipment[newArmor].power;
    ns1C += gMenu.equipment[newWeapon].magic;
    ns1D += gMenu.equipment[newArmor].magic;
    ns1A = (ns1A * 2) / 3 + gMenu.equipment[newWeapon].aim / 3;
    ns1B += gMenu.equipment[newArmor].aim;
    if ((PAD.repeat & PAD_UP) && gMenu.listFrames >= 11) {
        gMenu.line[gMenu.page]--;
        if (gMenu.page == 0) {
            gEquipListNew = 1;
        } else {
            gMenu.listFrames = 11;
            equipDrawHalfLater(2, 0);
        }
        menuPlaySound(1);
    }
    if ((PAD.repeat & PAD_DOWN) && gMenu.listFrames >= 11) {
        gMenu.line[gMenu.page]++;
        if (gMenu.page == 0) {
            gEquipListNew = 1;
        } else {
            gMenu.listFrames = 11;
            equipDrawHalfLater(2, 0);
        }
        menuPlaySound(1);
    }
    if (gEquipListNew != 0) {
        equipDrawAll();
        equipDrawHalfLater(2, 2);
        gMenu.listFrames = 0;
        lineListAllNew();
    }
    if (gMenu.page != 0) {
        n = gMenu.count;
        if (n < 11) {
            n = 11;
        }
        if (gMenu.line[gMenu.page] < 0) {
            gMenu.line[gMenu.page] = 0;
            if (gMenu.listFrames >= 11 && gMenu.top > 0) {
                gMenu.top--;
                gMenu.listFrames = 0;
                lineListUp();
            }
        } else if (gMenu.line[gMenu.page] > gMenu.last[gMenu.page]) {
            gMenu.line[gMenu.page] = gMenu.last[gMenu.page];
            if (gMenu.listFrames >= 11 && gMenu.top < n - 11) {
                gMenu.top++;
                gMenu.listFrames = 0;
                lineListDown();
            }
        }
    } else {
        if (gMenu.line[gMenu.page] < 0) {
            gMenu.line[gMenu.page] = gMenu.last[gMenu.page];
        } else if (gMenu.line[gMenu.page] > gMenu.last[gMenu.page]) {
            gMenu.line[gMenu.page] = 0;
        }
    }
    if (gEquipDrawsRight == 0) {
        shownHit = 99;
        if (os1A < 100) {
            shownHit = os1A;
        }
        shownEvade = 99;
        if (os1B < 100) {
            shownEvade = os1B;
        }
        formatText(buf, fmt3, os18);
        menuDrawSmallDigitsWhite(px[0] + 0x3A, py[0] + 0x5F, buf, gOt + 5);
        formatText(buf, fmt3, os19);
        menuDrawSmallDigitsWhite(px[0] + 0x3A, py[0] + 0x6F, buf, gOt + 5);
        formatText(buf, fmt3, os1C);
        menuDrawSmallDigitsWhite(px[0] + 0x3A, py[0] + 0x7F, buf, gOt + 5);
        formatText(buf, fmt3, os1D);
        menuDrawSmallDigitsWhite(px[0] + 0x88, py[0] + 0x7F, buf, gOt + 5);
        formatText(buf, fmt3, shownHit);
        menuDrawSmallDigitsWhite(px[0] + 0x88, py[0] + 0x5F, buf, gOt + 5);
        formatText(buf, fmt3, shownEvade);
        menuDrawSmallDigitsWhite(px[0] + 0x88, py[0] + 0x6F, buf, gOt + 5);
        if (gMenu.page != 0 && gEquipShowsChange != 0) {
            s32 colors[6] = { 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080 };
            u8 unused[0x18]; /* FAKE: unused stack slot */

            if (os18 < ns18) {
                colors[0] = 0x4E77;
            } else if (ns18 < os18) {
                colors[0] = 0x9F6D00;
            }
            if (os19 < ns19) {
                colors[1] = 0x4E77;
            } else if (ns19 < os19) {
                colors[1] = 0x9F6D00;
            }
            if (os1C < ns1C) {
                colors[2] = 0x4E77;
            } else if (ns1C < os1C) {
                colors[2] = 0x9F6D00;
            }
            if (os1D < ns1D) {
                colors[3] = 0x4E77;
            } else if (ns1D < os1D) {
                colors[3] = 0x9F6D00;
            }
            if (os1A < ns1A) {
                colors[4] = 0x4E77;
            } else if (ns1A < os1A) {
                colors[4] = 0x9F6D00;
            }
            if (os1B < ns1B) {
                colors[5] = 0x4E77;
            } else if (ns1B < os1B) {
                colors[5] = 0x9F6D00;
            }
            hitLimited = 99;
            if (ns1A < 100) {
                hitLimited = ns1A;
            }
            ns1A = hitLimited;
            evadeLimited = 99;
            if (ns1B < 100) {
                evadeLimited = ns1B;
            }
            ns1B = evadeLimited;
            formatText(buf2, fmt3, ns18);
            menuDrawSmallDigits(px[0] + 0x3A, py[0] + 0x2F, buf2, colors[0], gOt + 5);
            formatText(buf2, fmt3, ns19);
            menuDrawSmallDigits(px[0] + 0x3A, py[0] + 0x3F, buf2, colors[1], gOt + 5);
            formatText(buf2, fmt3, ns1C);
            menuDrawSmallDigits(px[0] + 0x3A, py[0] + 0x4F, buf2, colors[2], gOt + 5);
            formatText(buf2, fmt3, ns1D);
            menuDrawSmallDigits(px[0] + 0x88, py[0] + 0x4F, buf2, colors[3], gOt + 5);
            formatText(buf2, fmt3, ns1A);
            menuDrawSmallDigits(px[0] + 0x88, py[0] + 0x2F, buf2, colors[4], gOt + 5);
            formatText(buf2, fmt3, ns1B);
            menuDrawSmallDigits(px[0] + 0x88, py[0] + 0x3F, buf2, colors[5], gOt + 5);
        }
        i = 0;
        y = 0x10;
        oldPiece = old;
        menuDrawMember(px[0], py[0], gMenu.member, gMenu.page + 2, gOt + 5);
        menuDrawName(menuArchiveText(0, weapon), px[0] + 0x28, py[1] + y, 0x808080);
        menuDrawName(menuArchiveText(0, armor), px[0] + 0x28, py[2] + y, 0x808080);
        for (; i < 3; i++) {
            menuDrawName(menuArchiveText(0, *oldPiece), px[0] + 0x28, py[3] + y, 0x808080);
            oldPiece++;
            y += 0x18;
        }
        menuDrawCursor(px[0] + 0xA, py[gMenu.line[0] + 1] + 0x10, gMenu.page == 0, gOt + 4);
        menuDrawPart(px[0], py[1], gMenuWindowParts[0], 0x31, gOt + 5, 0, 0x808080);
        menuDrawPart(px[0], py[2], gMenuWindowParts[0], 0x32, gOt + 5, 0, 0x808080);
        menuDrawPart(px[0], py[3], gMenuWindowParts[0], 0x33, gOt + 5, 0, 0x808080);
        switch (gMenu.member) {
        case 0:
            menuDrawPortrait(3, 0x10, 0, gOt + 0xA, 0x404040);
            break;
        case 1:
        case 2:
            menuDrawPortrait(gMenu.member, 0x10, 0, gOt + 0xA, 0x404040);
            break;
        }
    }
    if (gMenu.page == 1) {
        menuDrawCursor(px[1] + 0x14, gMenu.line[1] * 24 + 0x2B, 1, gOt + 4);
    }
    k = gMenu.line[0];
    if (k >= 3) {
        k = 2;
    }
    if (gEquipListNew != 0) {
        s32 u = gMenu.line[0] - 2;

        t = gMenu.count = equipmentListMake(k, 0, gSave.party[gMenu.member], gEquipUses, gMenu.equipment, gEquipList, u);
        gEquipListNew = 0;
        if (gMenu.page != 0) {
            if (gMenu.top + gMenu.line[1] > t) {
                gMenu.line[1]--;
                if (gMenu.line[1] < 0) {
                    gMenu.top--;
                    gMenu.line[1] = 0;
                }
                if (gMenu.top < 0) {
                    gMenu.top = 0;
                }
            }
        } else if (gMenu.top + gMenu.line[1] > t) {
            if (t < 11) {
                gMenu.top = 0;
                gMenu.line[1] = t;
            } else {
                gMenu.line[1] = 10;
                gMenu.top = t - 10;
            }
        }
    }
    menuDrawPart(px[1], 0x1B, gMenuWindowParts[0], k + 0x3A, gOt + 5, 0, 0x808080);
    menuDrawPart(0xFD, 0x14C, gMenuWindowParts[0], 0x36, gOt + 5, 0, 0x808080);
    if (menuFirstMember() == -1) {
        menuDrawPart(0x32, 0x182, gMenuWindowParts[0], buttonForAction(0, 4) + 0x7C, gOt + 5, 0, 0x808080);
        menuDrawPart(0xB9, 0x182, gMenuWindowParts[0], buttonForAction(0, 5) + 0x7C, gOt + 5, 0, 0x808080);
    }
    menuDrawColumn(gMenu.item, gOt + 5, 0, 0);
    barCount = gMenu.count;
    if (barCount < 11) {
        barCount = 11;
    }
    arrow = gEquipScrollArrow >> 16;
    if (gMenu.top > 0) {
        menuDrawPart(px[1] + 0xE8, 0x23 - arrow, gMenuWindowParts[7], 5, gOt + 4, 0, 0x808080);
    }
    if (gMenu.top + 11 < barCount) {
        menuDrawPart(px[1] + 0xE8, arrow + 0x137, gMenuWindowParts[7], 7, gOt + 4, 0, 0x808080);
    }
    if (gEquipScrollArrow > 0x40000) {
        gEquipScrollArrow = 0;
    } else {
        gEquipScrollArrow += 0x3000;
    }
    if ((PAD.pressed & PAD_OK) && gMenu.delay == 0) {
        switch (gMenu.page) {
        case 0:
            menuPlaySound(1);
            gMenu.page++;
            if (gMenu.listFrames >= 12) {
                gMenu.listFrames = 11;
            }
            equipDrawHalfLater(2, 0);
            break;
        case 1:
            if (gEquipCanPut != 0) {
                if (gMenu.listFrames >= 17) {
                    switch (gMenu.line[0]) {
                    case 0:
                        gSave.chars[gSave.party[gMenu.member]].weapon = newWeapon;
                        equipGlennSwords(gSave.party[gMenu.member]);
                        equipmentTakeOne(newWeapon);
                        equipmentAddOne(weapon);
                        menuPlaySound(0x48);
                        break;
                    case 1:
                        gSave.chars[gSave.party[gMenu.member]].armor = newArmor;
                        equipmentTakeOne(newArmor);
                        equipmentAddOne(armor);
                        menuPlaySound(0x48);
                        break;
                    case 2:
                    case 3:
                    case 4:
                        place = gMenu.line[0] - 2;
                        gSave.chars[gSave.party[gMenu.member]].accessories[place] = fresh[place];
                        if (fresh[place] != 0) {
                            equipmentTakeOne(fresh[place]);
                        } else {
                            gMenu.unusedSlots[gMenu.line[0]] = 0;
                        }
                        if (old[place] != 0) {
                            equipmentAddOne(old[place]);
                        }
                        menuPlaySound(0x48);
                        break;
                    }
                    equipAddEffects(gSave.party[gMenu.member]);
                    gEquipListNew = 1;
                    gMenu.page--;
                }
            } else if (gMenu.listFrames >= 17) {
                menuPlaySound(0x18);
            }
            break;
        }
    }
    if (gEquipDrawsLeft == 0) {
        u8 buf3[0x18];
        static const u8 fmt2[] = "%2d"; /* own copy, as fmt3 */
        u8 tmp[0x70];

        for (i = 0; i < 11; i++) {
            col = 0x808080;
            if (gMenu.top + i >= gMenu.count) {
                break;
            }
            barCount = gEquipList[gMenu.top + i];
            if (!(barCount & 0x4000)) {
                s32 id = barCount & 0x7FFF;

                if (!(barCount & 0x8000)) {
                    col = 0x404040;
                }
                menuDrawName(menuArchiveText(0, gSave.items[id]), px[1] + 0x34, i * 24 + 0x2B, col);
                if (gSave.items[id] == 0x40) {
                    formatText(buf3, fmt2, 2);
                } else {
                    formatText(buf3, fmt2, gSave.itemCounts[id]);
                }
                menuDrawFontDigits(px[1] + 0xC4, i * 24 + 0x2B, buf3, (s32)(gOt + 5), col);
            }
        }
        piece = 0;
        if (gMenu.page == 0) {
            switch (gMenu.line[0]) {
            case 0:
                piece = weapon;
                break;
            case 1:
                piece = armor;
                break;
            case 2:
            case 3:
            case 4:
                piece = old[gMenu.line[0] - 2];
                break;
            }
        } else {
            piece = gEquipList[gMenu.top + gMenu.line[1]];
            if (piece & 0x4000) {
                piece = 0;
            } else {
                piece = gSave.items[piece & 0x3FFF];
            }
        }
        if (piece != 0) {
            menuDrawName(menuMessage(gEquipTexts, piece * 3), 0x120, 0x154, 0x808080);
            menuDrawName(menuMessage(gEquipTexts, piece * 3 + 1), 0x120, 0x164, 0x808080);
            menuDrawName(menuMessage(gEquipTexts, piece * 3 + 2), 0x120, 0x174, 0x808080);
        }
        if (gEquipDrawsRight != 0) {
            if (gMenu.listFrames < 11) {
                lineListChange();
                lineListChange();
                tmp[0] = 0;
                if (lineListNext(tmp) == 0) {
                    gMenu.listFrames = 11;
                } else {
                    gMenu.listFrames++;
                }
            } else if (gMenu.listFrames < 17) {
                gMenu.listFrames++;
            }
        }
    }
    if (gMenu.frames == 0 && gMenu.delay == 0 && gMenu.listFrames == 17) {
        if (PAD.pressed & PAD_CANCEL) {
            menuPlaySound(6);
            if (gMenu.page == 0) {
                memFree(gEquipUses);
                memFree(gMenu.equipment);
                memFree(gEquipList);
                memFree(gEquipTexts);
                gMenu.item = 2;
                gMenuLeavesPage = 1;
                gMenu.firstPage = 1;
                return 1;
            }
            gMenu.page = 0;
            gMenu.listFrames = 11;
            equipDrawHalfLater(2, 2);
        }
        if (menuFirstMember() == -1) {
            if (PAD.pressed & 4) {
                menuPlaySound(1);
                memFree(gEquipUses);
                memFree(gMenu.equipment);
                memFree(gEquipList);
                memFree(gEquipTexts);
                equipBeginLoad();
                gMenuLeavesPage = 1;
                gMenu.member--;
                if (gMenu.member < 0) {
                    gMenu.member = gPartyCount - 1;
                }
                return 4;
            }
            if (PAD.pressed & 8) {
                menuPlaySound(1);
                memFree(gEquipUses);
                memFree(gMenu.equipment);
                memFree(gEquipList);
                memFree(gEquipTexts);
                equipBeginLoad();
                gMenuLeavesPage = 1;
                gMenu.member++;
                if (gMenu.member >= gPartyCount) {
                    gMenu.member = 0;
                }
                return 4;
            }
        }
    }
    return 0;
}
