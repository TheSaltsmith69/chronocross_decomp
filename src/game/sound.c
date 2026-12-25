#include "common.h"
#include "akao.h"

/* What the rest of the game calls of the sound driver; most of it only gives a command to soundCommand. */

#define arguments gSoundArgs

s32 soundPlaySystem(s32 sound);

/* Start the driver. */
s32 soundInit(void) {
    soundDriverStart();
    return 0;
}

/* End it. */
s32 soundExit(void) {
    soundDriverStop();
    return 0;
}

/* Use this file with sounds; 0 if it is one. */
s32 soundSetFile(u8 *file) {
    s32 r = soundFileCheck(file);
    if (r == 0) {
        u8 *offsets;
        offsets = file + 0x10;
        gSoundOffsets = (u16 *)offsets;
        offsets = file + 0x410;
        gUnusedSoundTable = offsets;
        offsets = file + 0x610;
        gSoundFollows = (u16 *)offsets;
        offsets = file + 0x810;
        gSoundData = offsets;
    }
    return r;
}

/* Songs. Those that start one return its number, 0: it is playing already, -1: that is not a song. */
s32 songPlay(s32 data) {
    arguments[0] = data;
    return soundCommand(SND_SONG);
}

/* Stop it; 0: the current one. */
s32 songStop(s32 song) {
    arguments[0] = song;
    return soundCommand(SND_SONG_STOP);
}

/* Only some tracks are heard; 0: all. */
s32 songPlayTracks(s32 data, s32 tracks) {
    arguments[0] = data;
    arguments[1] = tracks;
    return soundCommand(SND_SONG_TRACKS);
}

/* Remember where the song is; it goes on there when it is started again. */
s32 songKeep(void) {
    return soundCommand(SND_SONG_KEEP);
}

extern u16 gSongKeptNumber;      /* gSongKept.number */
/* Forget it. */
s32 songForget(void) {
    if (gOldSong == 0) {
        gSongKeptNumber = 0;
    }
    return 0;
}

/* Start one and keep the old one. */
s32 songPlayKeepOld(s32 data, s32 volume) {
    arguments[0] = data;
    arguments[1] = volume & 0x7F;
    return soundCommand(SND_SONG_VOLUME);
}

/* The old one gets quieter while the new one gets louder. */
s32 songCrossfade(s32 data, s32 frames, s32 volume) {
    arguments[0] = data;
    arguments[1] = frames;
    arguments[2] = volume & 0x7F;
    return soundCommand(SND_SONG_CROSSFADE);
}

/* It starts at this place: everything before is skipped. */
s32 songPlayFrom(s32 data, s32 from) {
    arguments[0] = data;
    arguments[1] = from;
    return soundCommand(SND_SONG_FROM);
}

/* Sounds. voices: one bit for each of 24 voices; a sound stops the others with one of its bits. */
s32 soundPlay(s32 sound, s32 voices, s32 pan, s32 volume) {
    arguments[0] = sound & 0x3FF;
    arguments[1] = voices & 0xFFFFFF;
    arguments[2] = pan & 0xFF;
    arguments[3] = volume & 0x7F;
    return soundCommand(SND_PLAY);
}

/* One that is not in the file; if that is no sound: sound 0x18 instead. */
s32 soundPlayData(s32 data, s32 voices, s32 pan, s32 volume) {
    if (soundFileCheck((void *)data)) {
        return soundPlaySystem(0x18);
    }
    arguments[0] = data;
    arguments[1] = voices & 0xFFFFFF;
    arguments[2] = pan & 0xFF;
    arguments[3] = volume & 0x7F;
    soundCommand(SND_PLAY_DATA);
    return data;
}

/* Stop those with one of these voices; none given: those that were started with this tag (number or data). */
s32 soundStop(s32 tag, s32 voices) {
    arguments[0] = tag;
    arguments[1] = voices & 0xFFFFFF;
    return soundCommand(SND_STOP);
}

/* A sound of the menus: it plays during a pause too and soundPlay does not stop it. */
s32 soundPlaySystem(s32 sound) {
    arguments[0] = sound & 0x3FF;
    return soundCommand(SND_PLAY_SYSTEM);
}

/* The voices that play. */
u32 soundGetVoices(void) {
    u32 playing;
    u32 r;
    u32 bit;
    SoundTrack *track;
    playing = gSound.playing;
    if (!playing) {
        return 0;
    }
    track = gSoundTracks;
    r = 0;
    bit = 0x1000;
    do {
        if (playing & bit) {
            r |= track->voices;
        }
        bit <<= 1;
        track++;
    } while ((bit & 0xFFFFFF) != 0);
    r &= 0xFFFFFF;
    return r;
}

/* 1: a sound with exactly these voices plays. */
s32 soundIsPlaying(u32 voices) {
    u32 playing;
    u32 bit;
    SoundTrack *track;
    if (voices == 0 || (playing = gSound.playing) == 0) {
        return 0;
    }
    track = gSoundTracks;
    bit = 0x1000;
    do {
        if ((playing & bit) && voices == track->voices) {
            return 1;
        }
        bit <<= 1;
        track++;
    } while (bit & 0xFFFFFF);
    return 0;
}

/* Speed of the sounds: -2: a quarter, -1: half, 1: twice, 2: four times. */
s32 soundSetSpeed(s32 speed) {
    u32 v = gSound.speed & ~0xF;
    gSound.speed = v;
    switch (speed) {
    case -2:
        gSound.speed = v | 1;
        break;
    case -1:
        gSound.speed = v | 2;
        break;
    case 1:
        gSound.speed = v | 4;
        break;
    case 2:
        gSound.speed = v | 8;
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
        soundCommand(SND_MONO);
    } else {
        soundCommand(SND_STEREO);
    }
}

/* These tracks are not heard. */
s32 songMuteTracks(s32 tracks) {
    arguments[0] = tracks;
    return soundCommand(SND_MUTE_TRACKS);
}

/* A value that the song can ask for: it may go on somewhere else. */
s32 songSetValue(s32 value) {
    arguments[0] = value;
    return soundCommand(SND_SONG_VALUE);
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
    return soundCommand(command);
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
    return soundCommand(command);
}

/* Change sounds that play: all but those of soundPlaySystem, or those with these voices; none given: with this tag.
 * First the volume, ... */
s32 soundAllVolume(s32 volume) {
    arguments[0] = volume & 0x7F;
    return soundCommand(SND_ALL_VOLUME);
}

/* ... in so many frames (so do all with Fade), ... */
s32 soundAllVolumeFade(s32 frames, s32 volume) {
    arguments[0] = frames;
    arguments[1] = volume & 0x7F;
    return soundCommand(SND_ALL_VOLUME_FADE);
}

/* ... those with these voices or this tag, ... */
s32 soundVolume(s32 tag, s32 voices, s32 volume) {
    arguments[0] = tag;
    arguments[1] = voices & 0xFFFFFF;
    arguments[2] = volume & 0x7F;
    return soundCommand(SND_VOLUME);
}

/* ... in so many frames, ... */
s32 soundVolumeFade(s32 tag, s32 voices, s32 frames, s32 volume) {
    arguments[0] = tag;
    arguments[1] = voices & 0xFFFFFF;
    arguments[2] = frames;
    arguments[3] = volume & 0x7F;
    return soundCommand(SND_VOLUME_FADE);
}

/* ... where they come from (0x80: the middle), ... */
s32 soundAllPan(s32 pan) {
    arguments[0] = pan & 0xFF;
    return soundCommand(SND_ALL_PAN);
}

/* ... in so many frames, ... */
s32 soundAllPanFade(s32 frames, s32 pan) {
    arguments[0] = frames;
    arguments[1] = pan & 0xFF;
    return soundCommand(SND_ALL_PAN_FADE);
}

/* ... for those with these voices or this tag, ... */
s32 soundPan(s32 tag, s32 voices, s32 pan) {
    arguments[0] = tag;
    arguments[1] = voices & 0xFFFFFF;
    arguments[2] = pan & 0xFF;
    return soundCommand(SND_PAN);
}

/* ... in so many frames, ... */
s32 soundPanFade(s32 tag, s32 voices, s32 frames, s32 pan) {
    arguments[0] = tag;
    arguments[1] = voices & 0xFFFFFF;
    arguments[2] = frames;
    arguments[3] = pan & 0xFF;
    return soundCommand(SND_PAN_FADE);
}

/* ... and how high they are. */
s32 soundAllPitch(s32 pitch) {
    arguments[0] = pitch & 0xFF;
    return soundCommand(SND_ALL_PITCH);
}

/* ... in so many frames, ... */
s32 soundAllPitchFade(s32 frames, s32 pitch) {
    arguments[0] = frames;
    arguments[1] = pitch & 0xFF;
    return soundCommand(SND_ALL_PITCH_FADE);
}

/* ... for those with these voices or this tag, ... */
s32 soundPitch(s32 tag, s32 voices, s32 pitch) {
    arguments[0] = tag;
    arguments[1] = voices & 0xFFFFFF;
    arguments[2] = pitch & 0xFF;
    return soundCommand(SND_PITCH);
}

/* ... in so many frames. */
s32 soundPitchFade(s32 tag, s32 voices, s32 frames, s32 pitch) {
    arguments[0] = tag;
    arguments[1] = voices & 0xFFFFFF;
    arguments[2] = frames;
    arguments[3] = pitch & 0xFF;
    return soundCommand(SND_PITCH_FADE);
}

/* Volume of a song, then where it comes from (0x40: the middle). */
s32 songVolume(s32 song, s32 volume) {
    arguments[0] = song;
    arguments[1] = volume & 0x7F;
    return soundCommand(SND_SONG_SET_VOLUME);
}

/* ... in so many frames, ... */
s32 songFade(s32 song, s32 frames, s32 volume) {
    arguments[0] = song;
    arguments[1] = frames;
    arguments[2] = volume & 0x7F;
    return soundCommand(SND_SONG_FADE);
}

/* ... and from this volume. */
s32 songFadeFrom(s32 song, s32 frames, s32 from, s32 to) {
    arguments[0] = song;
    arguments[1] = frames;
    arguments[2] = from & 0x7F;
    arguments[3] = to & 0x7F;
    return soundCommand(SND_SONG_FADE_FROM);
}

/* Where a song comes from (0x40: the middle), ... */
s32 songPan(s32 song, s32 pan) {
    arguments[0] = song;
    arguments[1] = pan & 0x7F;
    return soundCommand(SND_SONG_PAN);
}

/* ... in so many frames. */
s32 songPanFade(s32 song, s32 frames, s32 pan) {
    arguments[0] = song;
    arguments[1] = frames;
    arguments[2] = pan & 0x7F;
    return soundCommand(SND_SONG_PAN_FADE);
}

/* Volume of everything, up to 0x7FFF. */
s32 masterVolume(s32 volume) {
    arguments[0] = volume;
    return soundCommand(SND_MASTER);
}

/* ... in so many frames, ... */
s32 masterFade(s32 frames, s32 volume) {
    arguments[0] = frames;
    arguments[1] = volume;
    return soundCommand(SND_MASTER_FADE);
}

/* ... and from this volume. */
s32 masterFadeFrom(s32 frames, s32 from, s32 to) {
    arguments[0] = frames;
    arguments[1] = from;
    arguments[2] = to;
    return soundCommand(SND_MASTER_FADE_FROM);
}

/* Change the speed of the song (a signed byte, 0: normal), ... */
s32 songTempo(s32 tempo) {
    arguments[0] = tempo & 0xFF;
    return soundCommand(SND_TEMPO);
}

/* ... in so many frames, ... */
s32 songTempoFade(s32 frames, s32 tempo) {
    arguments[0] = frames;
    arguments[1] = tempo & 0xFF;
    return soundCommand(SND_TEMPO_FADE);
}

/* ... and from this tempo. */
s32 songTempoFadeFrom(s32 frames, s32 from, s32 to) {
    arguments[0] = frames;
    arguments[1] = from & 0xFF;
    arguments[2] = to & 0xFF;
    return soundCommand(SND_TEMPO_FADE_FROM);
}

/* ... how high it is, ... */
s32 songTranspose(s32 halftones) {
    arguments[0] = halftones & 0xFF;
    return soundCommand(SND_TRANSPOSE);
}

/* ... in so many frames, ... */
s32 songTransposeFade(s32 frames, s32 halftones) {
    arguments[0] = frames;
    arguments[1] = halftones & 0xFF;
    return soundCommand(SND_TRANSPOSE_FADE);
}

/* ... and from this one. */
s32 songTransposeFadeFrom(s32 frames, s32 from, s32 to) {
    arguments[0] = frames;
    arguments[1] = from & 0xFF;
    arguments[2] = to & 0xFF;
    return soundCommand(SND_TRANSPOSE_FADE_FROM);
}

/* ... and both. */
s32 songSpeed(s32 speed) {
    arguments[0] = speed & 0xFF;
    return soundCommand(SND_SPEED);
}

/* ... in so many frames, ... */
s32 songSpeedFade(s32 frames, s32 speed) {
    arguments[0] = frames;
    arguments[1] = speed & 0xFF;
    return soundCommand(SND_SPEED_FADE);
}

/* ... and from this speed. */
s32 songSpeedFadeFrom(s32 frames, s32 from, s32 to) {
    arguments[0] = frames;
    arguments[1] = from & 0xFF;
    arguments[2] = to & 0xFF;
    return soundCommand(SND_SPEED_FADE_FROM);
}

/* Stop all songs; all sounds. */
s32 songStopAll(void) {
    return soundCommand(SND_ALL_STOP_SONGS);
}

/* Stop all sounds. */
s32 soundStopAll(void) {
    return soundCommand(SND_ALL_STOP_SOUNDS);
}

/* Load a file with instruments (soundInstrumentsLoad); it plays sound 0x18 if it is none. */
s32 instrumentsLoad(void *file, s32 wait) {
    s32 r;
    do {
        r = soundInstrumentsLoad(file, wait);
    } while (r == 1);
    if (r == -1) {
        soundPlaySystem(0x18);
    }
    return r;
}

extern s32 gSpuTransfer;
/* 1: the SPU is getting data. */
s32 instrumentsBusy(void) {
    return gSpuTransfer;
}

/* The same piece by piece, while the file is being read. */
typedef struct {
    Instrument *dst;
    s32 spuAddr;                 /* 0: it starts */
    u32 size, tableSize;         /* what is missing */
} InstrumentLoad;
extern InstrumentLoad gInstrumentPart;
extern s32 gInstrumentPartSpu;           /* gInstrumentPart.spuAddr */
extern InstrumentFile gInstrumentFile;    /* its start */
s32 instrumentsPartsBegin(void) {
    gInstrumentPartSpu = 0;
    gSoundState.flags |= 1;
    return 0;
}

/* Take the next piece; returns how much is missing. */
s32 instrumentsPartsNext(s32 *src, u32 size, s32 wait) {
    u32 n;
    u32 left;
    if (gSoundState.flags & 1) {
        if (gInstrumentPart.spuAddr == 0) {
            if (soundFileCheck(src) == 0) {
                soundCopy(src, &gInstrumentFile, sizeof(InstrumentFile));
                src += sizeof(InstrumentFile) / 4;
                size -= sizeof(InstrumentFile);
                gInstrumentPart.spuAddr = gInstrumentFile.spuAddr;
                gInstrumentFile.first = gInstrumentFile.first;    /* the game really does this */
                gInstrumentPart.size = gInstrumentFile.size;
                gInstrumentPart.dst = &gInstruments[gInstrumentFile.first];
                gInstrumentPart.tableSize = gInstrumentFile.count << 4;
            } else {
                soundPlaySystem(0x18);
                size = 0;
                gInstrumentPart.size = 0;
                gInstrumentPart.tableSize = 0;
            }
        }
        if (gInstrumentPart.tableSize != 0) {
            if (size == 0) {
                goto end;
            }
            n = gInstrumentPart.tableSize;
            if (n >= size) {
                n = size;
            }
            soundCopy(src, gInstrumentPart.dst, n);
            src += n / 4;
            size -= n;
            gInstrumentPart.dst = (Instrument *)((s32 *)gInstrumentPart.dst + n / 4);
            gInstrumentPart.tableSize -= n;
            if (gInstrumentPart.tableSize == 0) {
                soundInstrumentsSet(&gInstruments[gInstrumentFile.first], &gInstruments[gInstrumentFile.first],
                              gInstrumentFile.spuAddr, gInstrumentFile.count);
            }
        }
        if (size == 0) {
            goto end;
        }
        if (gInstrumentPart.size == 0) {
            goto done;
        }
        left = gInstrumentPart.size;
        if (left >= size) {
            left = size;
        }
        size = left;
        SpuSetTransferStartAddr(gInstrumentPart.spuAddr);
        soundSpuWrite(src, size);
        gInstrumentPart.spuAddr += size;
        gInstrumentPart.size -= size;
        if (wait != 0) {
            soundSpuWait();
        }
    end:
        if (gInstrumentPart.size != 0) {
            goto ret;
        }
    done:
        gSoundState.flags &= ~1;
    }
ret:
    return gInstrumentPart.size;
}

/* The same as instrumentsLoad. */
s32 instrumentsLoad2(void *file, s32 unused, s32 wait) {
    return instrumentsLoad(file, wait);
}

extern u8 gCdVolumes[4];         /* CdlATV: left to left, left to right, right to right, right to left */
/* Volume of the sound of the drive; in mono both sides get both channels, with 0.71 of it. */
s32 cdSetVolume(u32 volume) {
    if (gSoundState.mode & 2) {
        u8 *cdVolumes = gCdVolumes;
        u8 v = (volume * 0xB570) >> 17;
        cdVolumes[3] = v;
        cdVolumes[1] = v;
        cdVolumes[2] = v;
        cdVolumes[0] = v;
    } else {
        u8 *cdVolumes = gCdVolumes;
        cdVolumes[2] = volume;
        cdVolumes[0] = volume;
        cdVolumes[3] = 0;
        cdVolumes[1] = 0;
    }
    CdMix(gCdVolumes);
    return 0;
}

/* A sound that is played while it is being loaded (movies): stop it, ... */
s32 streamStop(void) {
    return soundCommand(SND_STREAM_STOP);
}

/* ... its volume, ... */
s32 streamVolume(s32 volume) {
    arguments[0] = (volume & 0x7F) << 8;
    return soundCommand(SND_STREAM_VOLUME);
}

/* ... in so many frames. */
s32 streamFade(s32 frames, s32 volume) {
    arguments[0] = frames;
    arguments[1] = (volume & 0x7F) << 8;
    return soundCommand(SND_STREAM_FADE);
}

/* Put the silence back to its place in the memory of the SPU. */
s32 spuLoadSilence(s32 value) {
    SpuSetTransferMode(0);
    SpuSetTransferStartAddr(SPU_SILENCE);
    soundSpuWrite(gSpuSilence, 0x40);
    soundSpuWait();
    return value;
}

/* ... start it with this buffer (parts of 0x1000 bytes, one after the other, again and again), ... */
s32 streamStart(void *buffer, s32 size) {
    if (size == 0) {
        return -1;
    }
    arguments[0] = (s32)buffer;
    arguments[1] = size;
    soundCommand(SND_STREAM_START);
    SpuSetTransferMode(0);
    SpuSetTransferStartAddr(0xF0C0);
    soundSpuWrite(gSpuSilence, 0x40);
    soundSpuWait();
    return 0;
}

/* ... one more part is there: it is heard from the second one on. Returns the part that is being played. */
s32 streamPartLoaded(void) {
    gSoundStream.loaded++;
    gSoundStream.part++;
    if (gSoundStream.nparts - 1 < gSoundStream.part) {
        gSoundStream.part = 0;
    }
    if ((gSoundStream.flags & 0x1000000) && gSoundStream.part >= 2) {
        streamBegin();
    }
    return gStreamPart;
}

/* All sounds: get quiet, ... */
s32 soundAllFadeOut(s32 frames) {
    arguments[0] = frames;
    soundCommand(SND_ALL_FADE_OUT);
    return frames;
}

/* ... and as loud as before. */
s32 soundAllFadeIn(s32 frames) {
    arguments[0] = frames;
    soundCommand(SND_ALL_FADE_IN);
    return frames;
}
