#include "field.h"
#include "ov_field/field_parts.h"

/* Sounds that come from a place in the area. */

/* Change the volume of the sound that comes from an object, over some frames. */
void placeSoundVolume(s32 id, s32 target, s32 frames) {
    s32 i;

    if (frames == 0) {
        frames = 1;
    }
    for (i = 0; i < gSoundSourceCount; i++) {
        if (gSoundSources[i].object == id) {
            gSoundSources[i].step = -((gSoundSources[i].volume - target) << 16) / frames;
            gSoundSources[i].fading = 1;
            gSoundSources[i].left = frames;
            gSoundSources[i].fade = gSoundSources[i].volume << 16;
        }
    }
}

/* Add a sound that comes from an object, or from a place if object is -1. At most 8. */
void placeSoundAdd(s32 object, s32 sound, s32 x, s32 z, s32 y, s32 volume, s32 once) {
    s32 i;

    if (gSoundSourceCount < 8) {
        if (object != -1) {
            for (i = 0; i < gSoundSourceCount; i++) {
                if (gSoundSources[i].object == object) {
                    gSoundSources[i].object = object;
                    gSoundSources[i].sound = sound;
                    gSoundSources[i].distance = 0x7FFF;
                    gSoundSources[i].x = x;
                    gSoundSources[i].y = y;
                    gSoundSources[i].z = z;
                    gSoundSources[i].volume = volume;
                    gSoundSources[i].once = once;
                    gSoundSources[i].started = 0;
                    gSoundSources[i].fading = 0;
                    soundStop(0, 1 << gSoundSources[i].voice);
                    return;
                }
            }
        }
        gSoundSources[gSoundSourceCount].voice = gSoundSourceCount + 0x10;
        gSoundSources[gSoundSourceCount].object = object;
        gSoundSources[gSoundSourceCount].sound = sound;
        gSoundSources[gSoundSourceCount].distance = 0x7FFF;
        gSoundSources[gSoundSourceCount].x = x;
        gSoundSources[gSoundSourceCount].y = y;
        gSoundSources[gSoundSourceCount].z = z;
        gSoundSources[gSoundSourceCount].volume = volume;
        gSoundSources[gSoundSourceCount].once = once;
        gSoundSources[gSoundSourceCount].started = 0;
        gSoundSources[gSoundSourceCount].fading = 0;
        soundStop(0, 1 << gSoundSources[gSoundSourceCount].voice);
        gSoundSourceCount++;
    }
}

/* Forget all sounds of the last area. */
void placeSoundsClear(void) {
    s32 i;

    gSoundSourceCount = 0;
    for (i = 0; i < 9; i++) {
        gSoundSources[i].object = -1;
        gSoundSources[i].voice = 0;
        gSoundSources[i].sound = 0xFF;
        gSoundSources[i].distance = 0x7FFF;
        gSoundSources[i].fading = 0;
    }
    gAreaSoundCount = gAreaSounds->count;
    if (gFieldStateSaved == 0) {
        for (i = 0; i < 8; i++) {
            gVoiceSounds[i].sound = 0xFF;
            gVoiceSounds[i].pitch = 0;
            gVoiceSounds[i].pan = 0;
            gVoiceSounds[i].volume = 0;
        }
    }
}

/* Address of sound n of the area. */
void *areaSoundGet(s32 n) {
    s32 i = n * 4;
    u8 *entry = (u8 *)gAreaSounds;
    s32 four = 4; /* FAKE: `return (u8 *)gAreaSounds + gAreaSounds->offsets[n];` */

    entry = entry + four + i;
    return (void *)((s32)gAreaSounds + *(s32 *)entry);
}

/* Play a sound: 0xFF: none, 0x100 and up: from the sounds that are always loaded. */
void fieldSoundPlay(s32 sound, s32 voices, s32 pan, s32 volume) {
    if (gAreaHasSounds != 0) {
        ((void (*)(s32))soundStop)(0); /* FAKE: the second argument is missing */
        if (gFieldStateSaved == 0 && sound != 0xFF) {
            if (!(sound & 0x100)) {
                gFieldVoices |= voices;
                if (sound < gAreaSoundCount) {
                    soundPlayData(areaSoundGet(sound), voices, pan, volume);
                }
            } else {
                gFieldVoices &= voices ^ 0xFFFFFF;
                soundPlay(sound & 0xFF, voices, pan, volume);
            }
        }
    }
}

/* Per frame: volume and direction of the sounds in the area. Only the four that are nearest to the leader are heard. */
void placeSoundsStep(void) {
    SVECTOR r;
    MATRIX matrix, w;
    s32 xy, depthPart, flag, x, y, z, i, j, pan, vol, id, distance, used;

    if (busyBattle() == -1) {
        return;
    }
    x = gMapObjects[gFieldLeader].x.h.hi;
    y = gMapObjects[gFieldLeader].y.h.hi;
    z = gMapObjects[gFieldLeader].z.h.hi;
    for (i = 0; i < gSoundSourceCount; i++) {
        if (gSoundSources[i].object == -1) {
            gSoundSources[i].distance = length3(x - gSoundSources[i].x, y - gSoundSources[i].y, z - gSoundSources[i].z);
        } else if ((s32)gMapObjects[gSoundSources[i].object].flags & 0x10) {
            if (soundIsPlaying(1 << gSoundSources[i].voice) != 0) {
                soundStop(0, 1 << gSoundSources[i].voice);
            }
            gSoundSources[i].distance = 0x7FFF;
            gSoundSources[i].sound = 0xFF;
            gSoundSources[i].volume = 0;
        } else {
            gSoundSources[i].distance = length3(x - gMapObjects[gSoundSources[i].object].x.h.hi, y - gMapObjects[gSoundSources[i].object].y.h.hi, z - gMapObjects[gSoundSources[i].object].z.h.hi);
        }
        if (gSoundSources[i].fading != 0) {
            for (j = 0; j < gFrames; j++) {
                if (gSoundSources[i].left > 0) {
                    gSoundSources[i].fade += gSoundSources[i].step;
                    gSoundSources[i].volume = gSoundSources[i].fade >> 16;
                    if (gSoundSources[i].volume >= 0x80) {
                        gSoundSources[i].volume = 0x7F;
                    }
                    if (gSoundSources[i].volume < 0) {
                        gSoundSources[i].volume = 0;
                    }
                } else {
                    gSoundSources[i].fading = 0;
                }
                gSoundSources[i].left--;
            }
        }
    }
    for (i = 0; i < gSoundSourceCount; i++) {
        for (j = 0; j < gSoundSourceCount - 1; j++) {
            if (gSoundSources[j].distance > gSoundSources[j + 1].distance) {
                gSoundSourceNow = (gSoundSources + 1)[j];
                (gSoundSources + 1)[j] = gSoundSources[j];
                gSoundSources[j] = gSoundSourceNow;
            }
        }
    }
    used = 0;
    svectorClear(&r);
    RotMatrix(&r, &w);
    for (i = 0; i < 4; i++) {
        if (i >= gSoundSourceCount) {
            break;
        }
        if (gSoundSources[i].object == -1) {
            w.t[0] = gSoundSources[i].x;
            w.t[1] = gSoundSources[i].y;
            w.t[2] = gSoundSources[i].z;
        } else {
            w.t[0] = gMapObjects[gSoundSources[i].object].x.h.hi;
            w.t[1] = gMapObjects[gSoundSources[i].object].y.h.hi;
            w.t[2] = gMapObjects[gSoundSources[i].object].z.h.hi;
        }
        CompMatrix(&gFieldCamera, &w, &matrix);
        SetRotMatrix(&matrix);
        SetTransMatrix(&matrix);
        RotTransPers(&r, (s32 *)&xy, &depthPart, &flag);
        pan = (((*(s16 *)&xy + gLayerScroll[0]) * 0x6666) >> 16) + 0x40;
        if (pan >= 0x100) {
            pan = 0xFF;
        }
        if (pan < 0) {
            pan = 0;
        }
        distance = gSoundSources[i].distance;
        id = gSoundSources[i].sound;
        if (distance > 0x900) {
            vol = 0;
        } else if (distance < 0x100) {
            vol = 0x7F;
        } else {
            vol = (0x900 - distance) >> 4;
        }
        if (vol >= 0x80) {
            vol = 0x7F;
        }
        if (gAreaHasSounds != 0) {
            vol = (vol * gSoundSources[i].volume) >> 7;
            if (soundIsPlaying(1 << gSoundSources[i].voice) == 0) {
                if (gSoundSources[i].started == 0) {
                    soundStop(0, 1 << gSoundSources[i].voice);
                    if (id != 0xFF) {
                        if (!(id & 0x100)) {
                            gFieldVoices |= 1 << gSoundSources[i].voice;
                            if (id < gAreaSoundCount) {
                                soundPlayData(areaSoundGet(id), 1 << gSoundSources[i].voice, pan, vol);
                            }
                        } else {
                            gFieldVoices &= ~(1 << gSoundSources[i].voice);
                            soundPlay(id & 0xFF, 1 << gSoundSources[i].voice, pan, vol);
                        }
                        gSoundSources[i].started = 1;
                    }
                } else if (gSoundSources[i].once == 0) {
                    soundStop(0, 1 << gSoundSources[i].voice);
                    if (id != 0xFF) {
                        if (!(id & 0x100)) {
                            if (id < gAreaSoundCount) {
                                gFieldVoices |= 1 << gSoundSources[i].voice;
                                soundStop(0, 1 << gSoundSources[i].voice);
                                soundPlayData(areaSoundGet(id), 1 << gSoundSources[i].voice, pan, vol);
                            }
                        } else {
                            gFieldVoices &= (1 << gSoundSources[i].voice) ^ 0xFFFFFF;
                            soundPlay(id & 0xFF, 1 << gSoundSources[i].voice, pan, vol);
                        }
                        gSoundSources[i].started = 1;
                    }
                } else {
                    soundStop(0, 1 << gSoundSources[i].voice);
                    gSoundSources[i].distance = 0x7FFF;
                    gSoundSources[i].sound = 0xFF;
                    gSoundSources[i].volume = 0;
                }
            } else if (id == 0xFF) {
                soundStop(0, 1 << gSoundSources[i].voice);
            } else {
                soundPan(0, 1 << gSoundSources[i].voice, pan);
                soundVolume(0, 1 << gSoundSources[i].voice, vol);
            }
        }
        used |= 1 << gSoundSources[i].voice;
    }
    if ((used ^ 0xFF0000) != 0) {
        soundStop(0, used ^ 0xFF0000);
    }
}
