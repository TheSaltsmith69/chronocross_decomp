#include "common.h"
#include "akao.h"

/* What the rest of the game calls of the sound driver; most of it only gives a command to func_8005134C. */

#define arguments D_8008BEE0

s32 soundPlaySystem(s32 sound);

/* Start the driver. */
s32 soundInit(void) {
    func_8004B750();
    return 0;
}

/* End it. */
s32 soundExit(void) {
    func_8004B840();
    return 0;
}

/* Use this file with sounds; 0 if it is one. */
s32 soundSetFile(u8 *file) {
    s32 r = func_8004B280(file);
    if (r == 0) {
        u8 *p;
        p = file + 0x10;
        D_8008BE1C = (u16 *)p;
        p = file + 0x410;
        D_8008BE24 = p;
        p = file + 0x610;
        D_8008E388 = (u16 *)p;
        p = file + 0x810;
        D_8008BE28 = p;
    }
    return r;
}

/* Songs. Those that start one return its number, 0: it is playing already, -1: that is not a song. */
s32 songPlay(s32 data) {
    arguments[0] = data;
    return func_8005134C(SND_SONG);
}

/* Stop it; 0: the current one. */
s32 songStop(s32 song) {
    arguments[0] = song;
    return func_8005134C(SND_SONG_STOP);
}

/* Only some tracks are heard; 0: all. */
s32 songPlayTracks(s32 data, s32 tracks) {
    arguments[0] = data;
    arguments[1] = tracks;
    return func_8005134C(SND_SONG_TRACKS);
}

/* Remember where the song is; it goes on there when it is started again. */
s32 songKeep(void) {
    return func_8005134C(SND_SONG_KEEP);
}

extern u16 D_8008ADB6;      /* D_8008AD48.number */
/* Forget it. */
s32 songForget(void) {
    if (D_8008ABF8 == 0) {
        D_8008ADB6 = 0;
    }
    return 0;
}

/* Start one and keep the old one. */
s32 songPlayKeepOld(s32 data, s32 volume) {
    arguments[0] = data;
    arguments[1] = volume & 0x7F;
    return func_8005134C(SND_SONG_VOLUME);
}

/* The old one gets quieter while the new one gets louder. */
s32 songCrossfade(s32 data, s32 frames, s32 volume) {
    arguments[0] = data;
    arguments[1] = frames;
    arguments[2] = volume & 0x7F;
    return func_8005134C(SND_SONG_CROSSFADE);
}

/* It starts at this place: everything before is skipped. */
s32 songPlayFrom(s32 data, s32 from) {
    arguments[0] = data;
    arguments[1] = from;
    return func_8005134C(SND_SONG_FROM);
}

/* Sounds. voices: one bit for each of 24 voices; a sound stops the others with one of its bits. */
s32 soundPlay(s32 sound, s32 voices, s32 pan, s32 volume) {
    arguments[0] = sound & 0x3FF;
    arguments[1] = voices & 0xFFFFFF;
    arguments[2] = pan & 0xFF;
    arguments[3] = volume & 0x7F;
    return func_8005134C(SND_PLAY);
}

/* One that is not in the file; if that is no sound: sound 0x18 instead. */
s32 soundPlayData(s32 data, s32 voices, s32 pan, s32 volume) {
    if (func_8004B280((void *)data)) {
        return soundPlaySystem(0x18);
    }
    arguments[0] = data;
    arguments[1] = voices & 0xFFFFFF;
    arguments[2] = pan & 0xFF;
    arguments[3] = volume & 0x7F;
    func_8005134C(SND_PLAY_DATA);
    return data;
}

/* Stop those with one of these voices; none given: those that were started with this tag (number or data). */
s32 soundStop(s32 tag, s32 voices) {
    arguments[0] = tag;
    arguments[1] = voices & 0xFFFFFF;
    return func_8005134C(SND_STOP);
}

/* A sound of the menus: it plays during a pause too and soundPlay does not stop it. */
s32 soundPlaySystem(s32 sound) {
    arguments[0] = sound & 0x3FF;
    return func_8005134C(SND_PLAY_SYSTEM);
}

/* The voices that play. */
u32 soundGetVoices(void) {
    u32 m;
    u32 r;
    u32 bit;
    SoundTrack *p;
    m = D_8008BEB0.playing;
    if (!m) {
        return 0;
    }
    p = D_80089E40;
    r = 0;
    bit = 0x1000;
    do {
        if (m & bit) {
            r |= p->voices;
        }
        bit <<= 1;
        p++;
    } while ((bit & 0xFFFFFF) != 0);
    r &= 0xFFFFFF;
    return r;
}

/* 1: a sound with exactly these voices plays. */
s32 soundIsPlaying(u32 voices) {
    u32 m;
    u32 bit;
    SoundTrack *p;
    if (voices == 0 || (m = D_8008BEB0.playing) == 0) {
        return 0;
    }
    p = D_80089E40;
    bit = 0x1000;
    do {
        if ((m & bit) && voices == p->voices) {
            return 1;
        }
        bit <<= 1;
        p++;
    } while (bit & 0xFFFFFF);
    return 0;
}

/* Speed of the sounds: -2: a quarter, -1: half, 1: twice, 2: four times. */
s32 soundSetSpeed(s32 speed) {
    u32 v = D_8008BEB0.speed & ~0xF;
    D_8008BEB0.speed = v;
    switch (speed) {
    case -2:
        D_8008BEB0.speed = v | 1;
        break;
    case -1:
        D_8008BEB0.speed = v | 2;
        break;
    case 1:
        D_8008BEB0.speed = v | 4;
        break;
    case 2:
        D_8008BEB0.speed = v | 8;
        break;
    default:
        speed = 0;
        break;
    }
    return speed;
}

/* 1: mono, others: stereo. */
void soundSetMono(s32 mono) {
    if (mono == 1) {
        func_8005134C(SND_MONO);
    } else {
        func_8005134C(SND_STEREO);
    }
}

/* These tracks are not heard. */
s32 songMuteTracks(s32 tracks) {
    arguments[0] = tracks;
    return func_8005134C(SND_MUTE_TRACKS);
}

/* A value that the song can ask for: it may go on somewhere else. */
s32 songSetValue(s32 value) {
    arguments[0] = value;
    return func_8005134C(SND_SONG_VALUE);
}

/* Pause. 1: the song, 2: the sounds, 3: the stream, others: all. */
s32 soundPause(u32 what) {
    s32 command;
    switch (what) {
    case 1:
        command = SND_PAUSE_SONG;
        break;
    case 2:
        command = SND_PAUSE_SOUNDS;
        break;
    case 3:
        command = SND_PAUSE_STREAM;
        break;
    default:
        command = SND_PAUSE;
        break;
    }
    return func_8005134C(command);
}

/* Go on. */
s32 soundResume(u32 what) {
    s32 command;
    switch (what) {
    case 1:
        command = SND_RESUME_SONG;
        break;
    case 2:
        command = SND_RESUME_SOUNDS;
        break;
    case 3:
        command = SND_RESUME_STREAM;
        break;
    default:
        command = SND_RESUME;
        break;
    }
    return func_8005134C(command);
}

/* Change sounds that play: all but those of soundPlaySystem, or those with these voices; none given: with this tag.
 * First the volume, ... */
s32 soundAllVolume(s32 volume) {
    arguments[0] = volume & 0x7F;
    return func_8005134C(SND_ALL_VOLUME);
}

/* ... in so many frames (so do all with Fade), ... */
s32 soundAllVolumeFade(s32 frames, s32 volume) {
    arguments[0] = frames;
    arguments[1] = volume & 0x7F;
    return func_8005134C(SND_ALL_VOLUME_FADE);
}

/* ... those with these voices or this tag, ... */
s32 soundVolume(s32 tag, s32 voices, s32 volume) {
    arguments[0] = tag;
    arguments[1] = voices & 0xFFFFFF;
    arguments[2] = volume & 0x7F;
    return func_8005134C(SND_VOLUME);
}

s32 soundVolumeFade(s32 tag, s32 voices, s32 frames, s32 volume) {
    arguments[0] = tag;
    arguments[1] = voices & 0xFFFFFF;
    arguments[2] = frames;
    arguments[3] = volume & 0x7F;
    return func_8005134C(SND_VOLUME_FADE);
}

/* ... where they come from (0x80: the middle), ... */
s32 soundAllPan(s32 pan) {
    arguments[0] = pan & 0xFF;
    return func_8005134C(SND_ALL_PAN);
}

s32 soundAllPanFade(s32 frames, s32 pan) {
    arguments[0] = frames;
    arguments[1] = pan & 0xFF;
    return func_8005134C(SND_ALL_PAN_FADE);
}

s32 soundPan(s32 tag, s32 voices, s32 pan) {
    arguments[0] = tag;
    arguments[1] = voices & 0xFFFFFF;
    arguments[2] = pan & 0xFF;
    return func_8005134C(SND_PAN);
}

s32 soundPanFade(s32 tag, s32 voices, s32 frames, s32 pan) {
    arguments[0] = tag;
    arguments[1] = voices & 0xFFFFFF;
    arguments[2] = frames;
    arguments[3] = pan & 0xFF;
    return func_8005134C(SND_PAN_FADE);
}

/* ... and how high they are. */
s32 soundAllPitch(s32 pitch) {
    arguments[0] = pitch & 0xFF;
    return func_8005134C(SND_ALL_PITCH);
}

s32 soundAllPitchFade(s32 frames, s32 pitch) {
    arguments[0] = frames;
    arguments[1] = pitch & 0xFF;
    return func_8005134C(SND_ALL_PITCH_FADE);
}

s32 soundPitch(s32 tag, s32 voices, s32 pitch) {
    arguments[0] = tag;
    arguments[1] = voices & 0xFFFFFF;
    arguments[2] = pitch & 0xFF;
    return func_8005134C(SND_PITCH);
}

s32 soundPitchFade(s32 tag, s32 voices, s32 frames, s32 pitch) {
    arguments[0] = tag;
    arguments[1] = voices & 0xFFFFFF;
    arguments[2] = frames;
    arguments[3] = pitch & 0xFF;
    return func_8005134C(SND_PITCH_FADE);
}

/* Volume of a song, then where it comes from (0x40: the middle). */
s32 songVolume(s32 song, s32 volume) {
    arguments[0] = song;
    arguments[1] = volume & 0x7F;
    return func_8005134C(SND_SONG_SET_VOLUME);
}

s32 songFade(s32 song, s32 frames, s32 volume) {
    arguments[0] = song;
    arguments[1] = frames;
    arguments[2] = volume & 0x7F;
    return func_8005134C(SND_SONG_FADE);
}

s32 songFadeFrom(s32 song, s32 frames, s32 from, s32 to) {
    arguments[0] = song;
    arguments[1] = frames;
    arguments[2] = from & 0x7F;
    arguments[3] = to & 0x7F;
    return func_8005134C(SND_SONG_FADE_FROM);
}

s32 songPan(s32 song, s32 pan) {
    arguments[0] = song;
    arguments[1] = pan & 0x7F;
    return func_8005134C(SND_SONG_PAN);
}

s32 songPanFade(s32 song, s32 frames, s32 pan) {
    arguments[0] = song;
    arguments[1] = frames;
    arguments[2] = pan & 0x7F;
    return func_8005134C(SND_SONG_PAN_FADE);
}

/* Volume of everything, up to 0x7FFF. */
s32 masterVolume(s32 volume) {
    arguments[0] = volume;
    return func_8005134C(SND_MASTER);
}

s32 masterFade(s32 frames, s32 volume) {
    arguments[0] = frames;
    arguments[1] = volume;
    return func_8005134C(SND_MASTER_FADE);
}

s32 masterFadeFrom(s32 frames, s32 from, s32 to) {
    arguments[0] = frames;
    arguments[1] = from;
    arguments[2] = to;
    return func_8005134C(SND_MASTER_FADE_FROM);
}

/* Change the speed of the song (a signed byte, 0: normal), ... */
s32 songTempo(s32 tempo) {
    arguments[0] = tempo & 0xFF;
    return func_8005134C(SND_TEMPO);
}

s32 songTempoFade(s32 frames, s32 tempo) {
    arguments[0] = frames;
    arguments[1] = tempo & 0xFF;
    return func_8005134C(SND_TEMPO_FADE);
}

s32 songTempoFadeFrom(s32 frames, s32 from, s32 to) {
    arguments[0] = frames;
    arguments[1] = from & 0xFF;
    arguments[2] = to & 0xFF;
    return func_8005134C(SND_TEMPO_FADE_FROM);
}

/* ... how high it is, ... */
s32 songTranspose(s32 halftones) {
    arguments[0] = halftones & 0xFF;
    return func_8005134C(SND_TRANSPOSE);
}

s32 songTransposeFade(s32 frames, s32 halftones) {
    arguments[0] = frames;
    arguments[1] = halftones & 0xFF;
    return func_8005134C(SND_TRANSPOSE_FADE);
}

s32 songTransposeFadeFrom(s32 frames, s32 from, s32 to) {
    arguments[0] = frames;
    arguments[1] = from & 0xFF;
    arguments[2] = to & 0xFF;
    return func_8005134C(SND_TRANSPOSE_FADE_FROM);
}

/* ... and both. */
s32 songSpeed(s32 speed) {
    arguments[0] = speed & 0xFF;
    return func_8005134C(SND_SPEED);
}

s32 songSpeedFade(s32 frames, s32 speed) {
    arguments[0] = frames;
    arguments[1] = speed & 0xFF;
    return func_8005134C(SND_SPEED_FADE);
}

s32 songSpeedFadeFrom(s32 frames, s32 from, s32 to) {
    arguments[0] = frames;
    arguments[1] = from & 0xFF;
    arguments[2] = to & 0xFF;
    return func_8005134C(SND_SPEED_FADE_FROM);
}

/* Stop all songs; all sounds. */
s32 songStopAll(void) {
    return func_8005134C(SND_ALL_STOP_SONGS);
}

s32 soundStopAll(void) {
    return func_8005134C(SND_ALL_STOP_SOUNDS);
}

/* Load a file with instruments (func_8004B3A0); it plays sound 0x18 if it is none. */
s32 instrumentsLoad(void *file, s32 wait) {
    s32 r;
    do {
        r = func_8004B3A0(file, wait);
    } while (r == 1);
    if (r == -1) {
        soundPlaySystem(0x18);
    }
    return r;
}

extern s32 D_8008BE20;
/* 1: the SPU is getting data. */
s32 instrumentsBusy(void) {
    return D_8008BE20;
}

/* The same piece by piece, while the file is being read. */
typedef struct {
    Instrument *dst;
    s32 spuAddr;                 /* 0: it starts */
    u32 size, tableSize;         /* what is missing */
} InstrumentLoad;
extern InstrumentLoad D_8008E468;
extern s32 D_8008E46C;           /* D_8008E468.spuAddr */
extern InstrumentFile D_8008BE70;    /* its start */
s32 instrumentsPartsBegin(void) {
    D_8008E46C = 0;
    D_8008E398.flags |= 1;
    return 0;
}

/* Take the next piece; returns how much is missing. */
s32 instrumentsPartsNext(s32 *src, u32 size, s32 wait) {
    u32 n;
    u32 m;
    if (D_8008E398.flags & 1) {
        if (D_8008E468.spuAddr == 0) {
            if (func_8004B280(src) == 0) {
                func_80051F44(src, &D_8008BE70, sizeof(InstrumentFile));
                src += sizeof(InstrumentFile) / 4;
                size -= sizeof(InstrumentFile);
                D_8008E468.spuAddr = D_8008BE70.spuAddr;
                D_8008BE70.first = D_8008BE70.first;    /* the game really does this */
                D_8008E468.size = D_8008BE70.size;
                D_8008E468.dst = &D_8008ADD0[D_8008BE70.first];
                D_8008E468.tableSize = D_8008BE70.count << 4;
            } else {
                soundPlaySystem(0x18);
                size = 0;
                D_8008E468.size = 0;
                D_8008E468.tableSize = 0;
            }
        }
        if (D_8008E468.tableSize != 0) {
            if (size == 0) {
                goto end;
            }
            n = D_8008E468.tableSize;
            if (n >= size) {
                n = size;
            }
            func_80051F44(src, D_8008E468.dst, n);
            src += n / 4;
            size -= n;
            D_8008E468.dst = (Instrument *)((s32 *)D_8008E468.dst + n / 4);
            D_8008E468.tableSize -= n;
            if (D_8008E468.tableSize == 0) {
                func_8004B230(&D_8008ADD0[D_8008BE70.first], &D_8008ADD0[D_8008BE70.first],
                              D_8008BE70.spuAddr, D_8008BE70.count);
            }
        }
        if (size == 0) {
            goto end;
        }
        if (D_8008E468.size == 0) {
            goto done;
        }
        m = D_8008E468.size;
        if (m >= size) {
            m = size;
        }
        size = m;
        SpuSetTransferStartAddr(D_8008E468.spuAddr);
        func_8004B2E8(src, size);
        D_8008E468.spuAddr += size;
        D_8008E468.size -= size;
        if (wait != 0) {
            func_8004B374();
        }
    end:
        if (D_8008E468.size != 0) {
            goto ret;
        }
    done:
        D_8008E398.flags &= ~1;
    }
ret:
    return D_8008E468.size;
}

/* The same as instrumentsLoad. */
s32 instrumentsLoad2(void *file, s32 unused, s32 wait) {
    return instrumentsLoad(file, wait);
}

extern u8 D_8008ABF0[4];         /* CdlATV: left to left, left to right, right to right, right to left */
/* Volume of the sound of the drive; in mono both sides get both channels, with 0.71 of it. */
s32 cdSetVolume(u32 volume) {
    if (D_8008E398.mode & 2) {
        u8 *p = D_8008ABF0;
        u8 v = (volume * 0xB570) >> 17;
        p[3] = v;
        p[1] = v;
        p[2] = v;
        p[0] = v;
    } else {
        u8 *p = D_8008ABF0;
        p[2] = volume;
        p[0] = volume;
        p[3] = 0;
        p[1] = 0;
    }
    CdMix(D_8008ABF0);
    return 0;
}

/* A sound that is played while it is being loaded (movies): stop it, ... */
s32 streamStop(void) {
    return func_8005134C(SND_STREAM_STOP);
}

/* ... its volume, ... */
s32 streamVolume(s32 volume) {
    arguments[0] = (volume & 0x7F) << 8;
    return func_8005134C(SND_STREAM_VOLUME);
}

s32 streamFade(s32 frames, s32 volume) {
    arguments[0] = frames;
    arguments[1] = (volume & 0x7F) << 8;
    return func_8005134C(SND_STREAM_FADE);
}

/* Put the silence back to its place in the memory of the SPU. */
s32 spuLoadSilence(s32 arg0) {
    SpuSetTransferMode(0);
    SpuSetTransferStartAddr(SPU_SILENCE);
    func_8004B2E8(D_8006B4FC, 0x40);
    func_8004B374();
    return arg0;
}

/* ... start it with this buffer (parts of 0x1000 bytes, one after the other, again and again), ... */
s32 streamStart(void *buffer, s32 size) {
    if (size == 0) {
        return -1;
    }
    arguments[0] = (s32)buffer;
    arguments[1] = size;
    func_8005134C(SND_STREAM_START);
    SpuSetTransferMode(0);
    SpuSetTransferStartAddr(0xF0C0);
    func_8004B2E8(D_8006B4FC, 0x40);
    func_8004B374();
    return 0;
}

/* ... one more part is there: it is heard from the second one on. Returns the part that is being played. */
s32 streamPartLoaded(void) {
    D_8008E3A8.loaded++;
    D_8008E3A8.part++;
    if (D_8008E3A8.nparts - 1 < D_8008E3A8.part) {
        D_8008E3A8.part = 0;
    }
    if ((D_8008E3A8.flags & 0x1000000) && D_8008E3A8.part >= 2) {
        func_80055F20();
    }
    return D_8008E3DC;
}

/* All sounds: get quiet, ... */
s32 soundAllFadeOut(s32 frames) {
    arguments[0] = frames;
    func_8005134C(SND_ALL_FADE_OUT);
    return frames;
}

/* ... and as loud as before. */
s32 soundAllFadeIn(s32 frames) {
    arguments[0] = frames;
    func_8005134C(SND_ALL_FADE_IN);
    return frames;
}
