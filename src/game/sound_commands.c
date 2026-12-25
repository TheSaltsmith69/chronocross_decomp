#include "common.h"
#include "akao.h"

/* The sound driver: its commands (enum SoundCommand). Each function with SoundArgs is one of them; soundCommand calls
 * them through the table gSoundCommands. */

extern s32 gTranspose;               /* halftones for all songs << 16 */
extern s32 gSeqSoundVoices; /* 1 and 2 in turns */
extern s32 gSoundVolumesBefore[NSOUNDS];      /* volume of each sound before SND_ALL_FADE_OUT */
extern s32 gSoundEvent;               /* event of the driver's timer */
extern SoundArgs gSoundCommandArgs;
extern void (*gSoundCommands[256])(SoundArgs *args);

extern int DisableEvent(s32 event);
extern int EnableEvent(s32 event);
extern void SpuSetReverb(s32 on);
extern void SpuSetReverbModeType(s32 mode);

/* Instruments 0x20 to 0x5F are in the memory of the SPU twice. A song with flag 0x20 uses the second ones, ... */
u16 instrumentUseSecond(s32 flags, SoundTrack *track) {
    if ((flags & 0x20) && (u32)(track->instrument - 0x20) < 0x40) {
        track->voice.start += 0x30000;
        track->voice.loop += 0x30000;
        track->instrument += 0x20;
    }
    return track->instrument;
}

/* ... back to the first ones. */
u16 instrumentUseFirst(s32 flags, SoundTrack *track) {
    if ((flags & 0x20) && (u32)(track->instrument - 0x20) < 0x40) {
        track->voice.start -= 0x30000;
        track->voice.loop -= 0x30000;
        track->instrument -= 0x20;
    }
    return track->instrument;
}

/* Free the voices with a fixed number that the new song needs. If the old one has the same number fixed it keeps it, except
 * when the track is important in the new song and not in the old one. */
void voicesFreeFixed(void) {
    Song *old;
    Song *new;
    u32 voices, r, v, x, b, k;
    s32 i, n;
    SoundTrack *track;

    old = gOldSong;
    if (old == 0) {
        return;
    }
    new = gSong;
    x = new->important;
    v = new->fixed;
    k = x & v;
    b = old->important & old->fixed;
    voices = old->fixed;
    i = ~k | b;
    voices = ~(voices & i);
    voices &= v;
    voices &= 0xFFFFFF;
    r = 0;
    for (i = 0; voices != 0; i++) {
        if (voices & (1 << i)) {
            n = 0x20;
            track = gOldSongTracks;
            do {
                if (track->voice.hw == i) {
                    track->voice.hw = NVOICES;
                    r |= 1 << i;
                }
                track++;
            } while (--n != 0);
            voices &= ~(1 << i);
        }
    }
    gSound.noteOff = r | gSound.noteOff;
}

/* How many tracks a song has. Not used. */
s32 songCountTracks(Song *song) {
    s32 n = 0;
    u32 trackBit = 1;
    if (song->tracks != 0) {
        u32 v = song->tracks;
        do {
            if (v & trackBit) {
                n++;
            }
            trackBit <<= 1;
        } while (trackBit != 0 && trackBit <= v);
    }
    return n;
}

/* A new sound: the state of its track. The song tracks get theirs in songStart. */
void soundTrackInit(SoundTrack *track, u8 *commands) {
    track->level = 0x6E00;
    track->volume.w = 0x32000000;
    track->next = commands;
    track->transpose = 0;
    track->fineTune = 0;
    track->glide = 0;
    track->slide.w = 0;
    track->slideBy = 0;
    track->slideTime = 0;
    track->fixedLength = 0;
    track->oldLength = 0;
    track->volumeTime = 0;
    track->detune = 0;
    track->random = 0;
    track->loop = 0;
    track->flags = 0;
    track->panWobble = 0;
    track->legato = 0;
    track->place = 0xFFFF;
    track->voice.scale = 0;
    track->panDepth = 0;
    track->tremoloDepth = 0;
    track->vibratoDepth = 0;
    track->panDepthTime = 0;
    track->tremoloDepthTime = 0;
    track->vibratoDepthTime = 0;
    track->panRateTime = 0;
    track->tremoloRateTime = 0;
    track->vibratoRateTime = 0;
    track->pitchModTime = 0;
    track->noiseTime = 0;
    trackSetInstrument(track, 0);
}

/* The voices that these tracks have. */
u32 voicesOfMask(SoundTrack *track, u32 mask) {
    u32 i;
    u32 r;
    i = 0;
    r = 0;
    for (; i < 32; i++, track++) {
        if (mask & (1 << i)) {
            u32 v = track->voice.hw;
            if (v < 24) {
                r |= 1 << v;
            }
        }
    }
    return r;
}

/* Start a song from its file, only these tracks. */
void songStart(SongFile *songFile, u32 msk) {
    SongFile *newSong = songFile;
    u32 act, bit, k;
    u8 *t, *y;
    s32 x, w, allVoices;
    u16 *startEntry;
    SoundTrack *track;
    u32 n;

    gSong->data = songFile;
    act = songFile->tracks;
    if (gOldSong) bit = voicesOfMask(gOldSongTracks, gOldSong->tracks);
    else bit = 0;
    allVoices = 0xFFFFFF;
    gSound.noteOff |= ~bit & (~(gSound.playing | gSoundStream.hwVoices) & allVoices);
    gSong->noteOff = 0;
    gSong->cut = 0;
    if (gSoundMode & 1) {
        gSong->tracks = 0;
        gSong->paused |= act & msk;
    } else {
        gSong->paused = 0;
        gSong->tracks |= act & msk;
    }
    gSong->important = newSong->important;
    gSong->fixed = newSong->fixed;
    gSong->flags &= ~0x33;
    x = newSong->zones;
    t = 0;
    y = (u8 *)newSong + (x + 0x30);
    if (x) t = y;
    gSong->zones = t;
    x = newSong->drums;
    t = 0;
    y = (u8 *)newSong + (x + 0x34);
    if (x) t = y;
    gSong->drums = t;
    gSong->firstVoice = 0;
    bit = gSeqSoundVoices = 1;
    n = 0;
    track = gSongTracks;
    startEntry = songFile->starts;
    for (; n < 0x20; n++) {
        if (act & bit & msk) {
            k = 4;
            track->next = (u8 *)startEntry + *startEntry;
            startEntry++;
            if (gSoundMode & 0x100) k = 0x1E4;
            track->gate = 2; track->level = 0x7F00; track->volume.w = 0x3FFF0000; track->fade = 0x4000; track->length = k;
            track->fineTune = 0; track->transpose = 0; track->glide = 0; track->slide.w = 0; track->slideBy = 0; track->slideTime = 0;
            track->fixedLength = 0; track->oldLength = 0; track->pan = 0x8000; track->panTime = 0; track->glide = 0; track->fadeTime = 0;
            track->volumeTime = 0; track->detune = 0; track->noteVolumeTime = 0; track->random = 0; track->legato = 0; track->panWobble = 0;
            track->loop = 0; track->flags = ((gSong->fixed & bit) == 0) << 6; track->panDepth = 0; track->tremoloDepth = 0;
            track->vibratoDepth = 0; track->panDepthTime = 0; track->tremoloDepthTime = 0; track->vibratoDepthTime = 0;
            track->panRateTime = 0; track->tremoloRateTime = 0; track->vibratoRateTime = 0; track->pitchModTime = 0;
            track->noiseTime = 0;
            trackSetInstrument(track, 0);
        } else {
            if ((act & bit) && !(bit & msk)) startEntry++;
            track->length = 3;
            track->gate = 1;
            track->next = gTrackDoesNothing;
            track->voice.changed |= 0x4400;
            track->voice.adsr2 = (track->voice.adsr2 & 0xFFE0) | 5;
        }
        track->voice.hw = NVOICES;
        act &= ~bit;
        track++;
        bit <<= 1;
    }
    gSong->tempo = 0xFFFF0000;
    gSong->time = 1;
    gSong->tempoTime = 0;
    gSong->reverbDepth = 0;
    gSong->reverbDepthTime = 0;
    gSong->reverbDepthStep = 0;
    gSoundState.changed = 0;
    gSong->tick = 0;
    gSong->ticks = 0;
    gSong->beat = 0;
    gSong->bar = 0;
    gSong->noise = 0;
    gSong->reverb = 0;
    gSong->pitchMod = 0;
    gSong->value = 0;
    gSong->notes = 0;
    gSong->noteOn = 0;
    gSoundState.changed |= 0x100;
}

/* Stop a song; number: only if it is this one, 0: always. */
void songEnd(Song *song, SoundTrack *track, u32 number) {
    if (song->tracks != 0 && (number == 0 || number == song->number)) {
        u32 i;
        Song **voiceSong;
        song->noteOff = -1;
        for (i = 32; i != 0; i--) {
            track->length = 3;
            track->gate = 1;
            track->next = gTrackDoesNothing;
            track++;
        }
        song->number = 0;
        song->notes = 0;
        song->noteOn = 0;
        voiceSong = gVoiceSongs;
        for (i = 0; i < 24; i++, voiceSong++) {
            if (*voiceSong == song) {
                *voiceSong = NULL;
                voiceSetRelease(i, 5, 3);
            }
        }
    }
}

/* Some sounds play to the end of their loop first. */
#define STOP_SOUND(ch, bit)                 \
    if (ch->flags & TRACK_FINISH) {         \
        ch->flags |= TRACK_STOPPING;        \
    } else {                                \
        gSound.noteOff |= bit;          \
        soundTrackEnd(ch, bit);             \
        ch->flags = 0;                      \
    }

/* Stop sounds. flags: voices as for SND_PLAY; negative: sound `id` (0 to 11) and the next one; STOP_OLDEST;
 * 0: those with the tag `id`, -1: all with a negative tag (they come from an address). */
void soundsEnd(s32 id, s32 flags) {
    u32 bit = FIRST_SOUND;
    SoundTrack *track = gSoundTracks;
    u32 mask = gSound.playing | gSound.paused;
    u32 i;
    s32 max;
    if (flags & 0x0FFFFFFF) {
        for (i = 0; i < NSOUNDS; i++, track++, bit <<= 1) {
            if ((mask & bit) && (track->voices & flags)) {
                STOP_SOUND(track, bit)
            }
        }
    } else if (flags < 0) {
        track = &gSoundTracks[id];
        bit <<= id;
        if (mask & bit) {
            soundsEnd(track->tag, 0);
        }
        bit <<= 1;
        track++;
        if (mask & bit) {
            soundsEnd(track->tag, 0);
        }
        return;
    } else if (flags & STOP_OLDEST) {
        for (i = 0; i < NSOUNDS; i++, track++, bit <<= 1) {
            if (track->voices != 0) {
                mask &= ~bit;
            }
        }
        track = gSoundTracks;
        bit = FIRST_SOUND;
        max = 0;
        for (i = 0; i < NSOUNDS; i++, track++, bit <<= 1) {
            if ((mask & bit) && max < track->age) {
                max = track->age;
            }
        }
        track = gSoundTracks;
        bit = FIRST_SOUND;
        for (i = 0; i < NSOUNDS; i++, track++, bit <<= 1) {
            if ((mask & bit) && max == track->age) {
                STOP_SOUND(track, bit)
            }
        }
    } else {
        for (i = 0; i < NSOUNDS; i++, track++, bit <<= 1) {
            if (mask & bit) {
                if (id == -1) {
                    if (track->tag < 0) {
                        STOP_SOUND(track, bit)
                    }
                } else if (track->tag == id) {
                    STOP_SOUND(track, bit)
                }
            }
        }
    }
    gSoundState.changed |= 0x110;
}

/* Put a sound in this track. During a pause it has to wait. */
void soundTrackStart(SoundTrack *track, SoundArgs *args, u32 bit, u8 *commands) {
    u32 i;

    track->tag = args->a0;
    track->voices = args->a1;
    track->panMove = (u8)args->a2 << 8;
    track->pan = 0x8000;
    track->panMoveTime = 0;
    track->panTime = 0;
    track->fade = ((u16)args->a3 & 0x7F) << 8;
    track->fadeTime = 0;
    track->length = 2;
    track->gate = 1;
    track->isSound = 1;
    track->age = -2;
    track->pitchChange = 0;
    track->pitchChangeTime = 0;
    soundTrackInit(track, commands);
    gVoiceSongs[track->voice.hw] = 0;
    voiceSetRelease(track->voice.hw, 5, 3);
    gSound.playing |= bit;
    gSound.noteOff |= bit;
    bit = ~bit;
    gSound.noteOn &= bit;
    gSound.notes &= bit;
    gSound.noise &= bit;
    gSound.reverb &= bit;
    gSound.pitchMod &= bit;
    if (gSoundMode & 2) {
        bit = FIRST_SOUND;
        track = gSoundTracks;
        for (i = NSOUNDS; i != 0; i--, track++, bit <<= 1) {
            u32 playing = gSound.playing;

            if ((playing & bit) && !(track->voices & SOUND_SYSTEM)) {
                gSound.playing = playing & ~bit;
                gSound.paused |= bit;
            }
        }
    }
}

/* Take a voice away from the song. */
void voiceTakeFromSong(SoundTrack *track, u32 voice) {
    u32 i;
    Song *cur;
    u32 k;
    if (voice < 24) {
        for (i = 0, k = 24, cur = gSong; i < 32; i++, track++) {
            if (track->voice.hw == voice) {
                track->voice.hw = k;
                cur->notes &= ~(1 << i);
            }
        }
    }
}

/* Play a sound: it has one or two tracks with these commands (0: none). keep: do not stop others with the same voices. It
 * looks from the last track to the first for a free one, for two they have to be neighbours; if there is none the oldest
 * sound has to stop. */
void soundStart(SoundArgs *args, u8 *first, u8 *second, s32 keep) {
    SoundTrack *track;
    u32 bit, taken;
    s32 i;

    if (first == 0 && second == 0) {
        return;
    }
    if (keep == 0 && args->a1 != 0) {
        soundsEnd(0, args->a1);
    }
    do {
        track = &gSoundTracks[11];
        bit = 0x800000;
        taken = gSound.playing | gSound.paused | gSoundStream.hwVoices;
        if (first != 0 && second != 0) {
            track--;
            bit = 0x400000;
            i = 11;
            while (1) {
                if (!(taken & (bit | (bit << 1)))) {
                    break;
                }
                i--;
                track--;
                bit >>= 1;
                if (i == 0) {
                    goto none;
                }
            }
        } else {
            i = 12;
            while (i != 0 && (taken & bit)) {
                i--;
                track--;
                bit >>= 1;
            }
        }
        if (i == 0) {
        none:
            soundsEnd(0, STOP_OLDEST);
            if (taken == (gSound.playing | gSound.paused | gSoundStream.hwVoices)) {
                return;
            }
        }
    } while (i == 0);
    if (first != 0) {
        soundTrackStart(track, args, bit, first);
        voiceTakeFromSong(gSongTracks, track->voice.hw);
    }
    if (second != 0) {
        if (first != 0) {
            track++;
            bit <<= 1;
        }
        soundTrackStart(track, args, bit, second);
        voiceTakeFromSong(gSongTracks, track->voice.hw);
        if (first != 0) {
            track->flags |= TRACK_SECOND;
        }
    }
    gSoundState.changed |= 0x110;
}

#define OFFSET(i) (gSoundOffsets[i] != 0xFFFF ? gSoundData + gSoundOffsets[i] : 0)
/* The commands of a sound: for its two tracks. */
void soundGetCommands(u8 **first, u8 **second, u32 sound) {
    sound &= 0x3FF;
    sound <<= 1;
    *first = OFFSET(sound);
    sound++;
    *second = OFFSET(sound);
}

/* Everything about the volume of the song has to be calculated again, ... */
void songVolumeChanged(Song *song, SoundTrack *track) {
    u32 mask;
    s32 bit;
    if (song->tracks != 0) {
        mask = song->tracks;
        bit = 1;
        do {
            if (mask & bit) {
                track->voice.changed |= VOICE_VOLUME;
                mask ^= bit;
            }
            track++;
            bit <<= 1;
        } while (mask != 0);
    }
}

/* ... of the sounds. */
void soundsVolumeChanged(void) {
    u32 playing;
    u32 bit;
    SoundTrack *track;
    if (gSound.playing != 0) {
        playing = gSound.playing;
        bit = FIRST_SOUND;
        track = gSoundTracks;
        do {
            if (playing & bit) {
                playing ^= bit;
                track->voice.changed |= VOICE_VOLUME;
            }
            track++;
            bit <<= 1;
        } while (playing != 0);
    }
}

/* Go on with the song that was kept. base: where its file is now, all addresses in it move with it. swap: keep the
 * current one in return. */
void songContinueKept(s32 base, s32 restore) {
    SoundTrack *track;
    u8 *dflt;
    s32 i, old, active, k;
    s32 mask;
    Song *song, *r;
    SoundState *state;

    if (restore == 0) {
        soundCopy(&gSongKept, gSong, sizeof(Song));
        soundCopy(gSongKeptTracks, gSongTracks, sizeof(gSongKeptTracks));
    } else {
        soundSwap(&gSongKept, gSong, sizeof(Song));
        soundSwap(gSongKeptTracks, gSongTracks, sizeof(gSongKeptTracks));
    }
    track = gSongTracks;
    i = 0x20;
    mask = 1;
    do { /* FAKE: only steers the instruction order */
        song = gSong;
    } while (0);
    dflt = gTrackDoesNothing;
    do { /* FAKE: only steers the instruction order */
        old = (s32)song->data;
        song->flags &= ~0x30;
        song->data = (void *)base;
        song->noteOn = 0;
        gSoundState.changed |= 0x90;
        base -= old;
    } while (0);
    active = song->tracks;
    song->zones += base;
    song->drums += base;
    song->noteOn = song->notes;
    do {
        if (active & mask) {
            track->next += base;
            track->zones += base;
            track->loops[0] += base;
            track->loops[1] += base;
            track->loops[2] += base;
            track->loops[3] += base;
            track->length += 2;
            track->gate += 2;
            track->voice.changed |= 0x1FF93;
            instrumentUseSecond(gSong->flags, track);
        } else {
            track->length = 4;
            track->gate = 2;
            track->next = dflt;
        }
        track->voice.hw = NVOICES;
        i--;
        track++;
        mask <<= 1;
    } while (i != 0);
    if (gOldSong != 0) {
        active = voicesOfMask(gOldSongTracks, gOldSong->tracks & gOldSong->important);
    } else {
        active = 0;
    }
    k = 0xFFFFFF;
    r = gSong;
    r->noteOff = 0;
    gSongKept.number = 0;
    state = &gSound;
    state->noteOff |= ~active & (~(state->playing | gSoundStream.hwVoices) & k);
    gSoundState.changed |= 0x100;
    if (gSoundMode & 1) {
        r->paused = r->tracks;
        r->tracks = 0;
    }
}

/* SND_SONG */
void cmdSong(SoundArgs *args) {
    if (gSongKept.number != 0 && gSongKept.number == args->a2) {
        songContinueKept(args->a0, 0);
    } else {
        songStart((SongFile *)args->a0, -1);
        gSong->number = args->a2;
    }
}

/* SND_SONG_TRACKS */
void cmdSongTracks(SoundArgs *args) {
    if (gSongKept.number != 0 && gSongKept.number == args->a2) {
        songContinueKept(args->a0, 0);
    } else {
        songStart((SongFile *)args->a0, args->a3);
        gSong->number = args->a2;
    }
}

/* SND_SONG_KEEP */
void cmdSongKeep(void) {
    if (gSong->tracks != 0) {
        u32 i;
        SoundTrack *track;

        soundCopy(gSong, &gSongKept, sizeof(Song));
        soundCopy(gSongTracks, gSongKeptTracks, sizeof(gSongKeptTracks));
        for (i = 0, track = gSongKeptTracks; i < 32u; i++, track++) {
            instrumentUseFirst(gSongKept.flags, track);
        }
        gSongKept.notes &= ~gSongKept.cut;
    }
}

/* SND_SONG_VOLUME */
void cmdSongVolume(SoundArgs *args) {
    Song *b = gSong;
    if (b->tracks != 0) {
        if (gOldSong == NULL || gOldSong->number == 0) {
            gOldSong = &gSongKept;
            gOldSongTracks = gSongKeptTracks;
            soundCopy(b, &gSongKept, sizeof(Song));
            soundCopy(gSongTracks, gOldSongTracks, sizeof(gSongKeptTracks));
        }
    }
    songStart((SongFile *)args->a0, -1);
    {
        Song *song = gSong;
        song->volume.w = (args->a4 & 0x7F) << 16;
        song->volumeTime = 0;
        song->number = args->a2;
    }
    voicesFreeFixed();
}

/* SND_SONG_CROSSFADE */
void cmdSongCrossfade(SoundArgs *args) {
    if (gSongKept.number != 0 && gSongKept.number == args->a2) {
        songContinueKept(args->a0, 1);
        gOldSong = &gSongKept;
        gOldSongTracks = gSongKeptTracks;
    } else {
        if (gSong->tracks != 0 && (gOldSong == 0 || gOldSong->number == 0)) {
            gOldSong = &gSongKept;
            gOldSongTracks = gSongKeptTracks;
            soundCopy(gSong, &gSongKept, sizeof(Song));
            soundCopy(gSongTracks, gOldSongTracks, sizeof(gSongKeptTracks));
        }
        songStart((SongFile *)args->a0, -1);
        gSong->number = args->a2;
    }
    if (gOldSong != 0) {
        s32 n = args->a4;
        s32 t = (s32)0xFF808000 / n;

        gOldSongFade.volume = 0x7F8000;
        gOldSongFade.time = n;
        gOldSongFade.step = t;
        gSoundState.mode |= 0x100;
    }
    gSong->volume.w = 0;
    gSong->volumeTime = args->a4;
    gSong->volumeStep = (u32)(((args->a5 & 0x7F) | 0x8000) << 16) / (u32)args->a4;
    voicesFreeFixed();
}

/* SND_SONG_FROM */
void cmdSongFrom(SoundArgs *args) {
    s32 r;
    cmdSong(args);
    if (args->a3 == 0) {
        r = 0;
    } else {
        r = args->a3 - 1;
    }
    gSongSkips = r;
}

/* SND_PLAY_SYSTEM_DATA */
void cmdPlaySystemData(SoundArgs *args) {
    u8 *firstData = (u8 *)args->a0;
    u8 *secondData = (u8 *)args->a1;
    args->a0 = 0x400;
    args->a1 = 0x1000000;
    args->a2 = 0x80;
    args->a3 = 0x7F;
    args->a4 = 0;
    soundStart(args, firstData, secondData, 0);
}

/* SND_PLAY_SYSTEM */
void cmdPlaySystem(SoundArgs *args) {
    u8 *firstData;
    u8 *secondData;
    u32 n = gSoundFollows[args->a0];
    s32 i;
    args->a1 = SOUND_SYSTEM;
    args->a2 = 0x80;
    args->a3 = 0x7F;
    args->a4 = 0;
    soundGetCommands(&firstData, &secondData, args->a0);
    soundStart(args, firstData, secondData, 0);
    if (n != 0) {
        i = 1;
        do {
            soundGetCommands(&firstData, &secondData, args->a0 + i);
            n--;
            soundStart(args, firstData, secondData, 1);
            i++;
        } while (n != 0);
    }
}

/* SND_PLAY */
void cmdPlay(SoundArgs *args) {
    u8 *firstData;
    u8 *secondData;
    u32 n = gSoundFollows[args->a0];
    s32 i;
    args->a4 = 0;
    soundGetCommands(&firstData, &secondData, args->a0);
    soundStart(args, firstData, secondData, 0);
    if (n != 0) {
        i = 1;
        do {
            soundGetCommands(&firstData, &secondData, args->a0 + i);
            n--;
            soundStart(args, firstData, secondData, 1);
            i++;
        } while (n != 0);
    }
}

/* SND_PLAY_DATA */
void cmdPlayData(SoundArgs *args) {
    u8 *h = (u8 *)args->a0;
    s32 *tbl;
    s32 n;
    u8 *base;
    u16 *offsets;
    u8 *firstData;
    u8 *secondData;
    args->a4 = 0;
    tbl = (s32 *)(h + 0x10);
    n = *(s32 *)(h + 4);
    base = (u8 *)tbl + n * 4;
    offsets = (u16 *)(base + *(s32 *)(h + 0x10));
    if (*offsets != 0xFFFF) {
        firstData = (u8 *)(*offsets + (s32)offsets) + 4;
    } else {
        firstData = NULL;
    }
    offsets++;
    if (*offsets != 0xFFFF) {
        secondData = (u8 *)(*offsets + (s32)offsets) + 2;
    } else {
        secondData = NULL;
    }
    soundStart(args, firstData, secondData, 0);
    for (n--; n != 0; n--) {
        tbl++;
        offsets = (u16 *)(base + *tbl);
        if (*offsets != 0xFFFF) {
            firstData = (u8 *)(*offsets + (s32)offsets) + 4;
        } else {
            firstData = NULL;
        }
        offsets++;
        if (*offsets != 0xFFFF) {
            secondData = (u8 *)(*offsets + (s32)offsets) + 2;
        } else {
            secondData = NULL;
        }
        soundStart(args, firstData, secondData, 1);
    }
}

/* SND_STOP */
void cmdStop(SoundArgs *args) {
    soundsEnd(args->a0, args->a1);
}

/* SND_SONG_SET_VOLUME */
void cmdSongSetVolume(SoundArgs *args) {
    u32 v = args->a0;
    Song *song;
    if (v == 0 || v == gSong->number) {
        gSong->volume.w = (args->a1 & 0x7F) << 16;
        gSong->volumeTime = 0;
        songVolumeChanged(gSong, gSongTracks);
    } else {
        song = gOldSong;
        if (song != NULL && v != 0 && v == song->number) {
            s32 t;
            SoundTrack *track = gOldSongTracks;
            t = (args->a1 & 0x7F) << 16;
            song->volumeTime = 0;
            song->volume.w = t;
            songVolumeChanged(song, track);
        }
    }
}

/* SND_SONG_FADE */
void cmdSongFade(SoundArgs *args) {
    s32 n = 1;
    Song *oldSong;
    s32 v;
    s32 cur;
    s32 song;
    if (args->a1 != 0) {
        n = args->a1;
    }
    v = ((args->a2 & 0x7F) << 16) | 0x8000;
    song = args->a0;
    if (song == 0 || song == gSong->number) {
        cur = gSong->volume.w;
        cur &= 0xFFFF0000;
        cur |= 0x8000;
        v -= cur;
        v /= n;
        gSong->volumeTime = n;
        gSong->volume.w = cur;
        gSong->volumeStep = v;
        songVolumeChanged(gSong, gSongTracks);
    } else {
        oldSong = gOldSong;
        if (oldSong != NULL && song != 0 && song == oldSong->number) {
            cur = oldSong->volume.w;
            cur &= 0xFFFF0000;
            cur |= 0x8000;
            v -= cur;
            v /= n;
            oldSong->volumeTime = n;
            oldSong->volume.w = cur;
            oldSong->volumeStep = v;
            songVolumeChanged(oldSong, gOldSongTracks);
        }
    }
}

/* SND_SONG_FADE_FROM */
void cmdSongFadeFrom(SoundArgs *args) {
    s32 n = 1;
    Song *song;
    SoundTrack *tbl;
    s32 v;
    if (args->a1 != 0) {
        n = args->a1;
    }
    if (args->a0 == 0 || args->a0 == gSong->number) {
        song = gSong;
        tbl = gSongTracks;
    } else if (gOldSong != NULL && args->a0 != 0 && args->a0 == gOldSong->number) {
        song = gOldSong;
        tbl = gOldSongTracks;
    } else {
        return;
    }
    v = ((args->a2 & 0x7F) << 16) | 0x8000;
    song->volume.w = v;
    song->volumeStep = ((((args->a3 & 0x7F) << 16) | 0x8000) - v) / n;
    song->volumeTime = n;
    songVolumeChanged(song, tbl);
}

/* SND_SONG_PAN */
void cmdSongPan(SoundArgs *args) {
    u32 v = args->a0;
    Song *song;
    if (v == 0 || v == gSong->number) {
        gSong->pan.w = (args->a1 & 0x7F) << 16;
        gSong->panTime = 0;
        songVolumeChanged(gSong, gSongTracks);
    } else {
        song = gOldSong;
        if (song != NULL && v != 0 && v == song->number) {
            s32 t;
            SoundTrack *track = gOldSongTracks;
            t = (args->a1 & 0x7F) << 16;
            song->panTime = 0;
            song->pan.w = t;
            songVolumeChanged(song, track);
        }
    }
}

/* SND_SONG_PAN_FADE */
void cmdSongPanFade(SoundArgs *args) {
    s32 t = 1;
    s32 v;
    Song *song;

    if (args->a1 != 0) {
        v = args->a1;
        t = v;
    }
    v = (args->a2 & 0x7F) << 16;
    if (args->a0 == 0 || args->a0 == gSong->number) {
        song = gSong;
        v -= song->pan.w;
v /= t;
        song->panStep = v;
song->panTime = t;
        songVolumeChanged(song, gSongTracks);
    } else {
        song = gOldSong;
        if (song != 0 && args->a0 != 0 && args->a0 == song->number) {
            v -= song->pan.w;
v /= t;
                song->panStep = v;
song->panTime = t;
            songVolumeChanged(song, gOldSongTracks);
        }
    }
}

/* SND_MASTER */
void cmdMaster(SoundArgs *args) {
    gMasterTime = 0;
    gMasterVolume.w = (u16)args->a0 << 16;
    masterVolumeWrite();
}

/* SND_MASTER_FADE */
void cmdMasterFade(SoundArgs *args) {
    s32 frames = 1;
    s32 step;
    if (args->a0 != 0) {
        frames = args->a0;
    }
    step = (((u16)args->a1 << 16) - gMasterVolume.w) / frames;
    gMasterTime = frames;
    gMasterStep = step;
}

/* SND_MASTER_FADE_FROM */
void cmdMasterFadeFrom(SoundArgs *args) {
    s32 frames = 1;
    s32 t;
    s32 step;
    if (args->a0 != 0) {
        frames = args->a0;
    }
    step = (((u16)args->a2 << 16) - (t = (u16)args->a1 << 16)) / frames;
    gMasterTime = frames;
    gMasterVolume.w = t;
    gMasterStep = step;
}

/* SND_VOLUME */
void cmdVolume(SoundArgs *args) {
    SoundTrack *track = gSoundTracks;
    u32 playing = gSound.playing;
    u32 bit = FIRST_SOUND;
    u32 i;
    if (args->a1 != 0) {
        for (i = 0; i < NSOUNDS; i++, track++, bit <<= 1) {
            if ((playing & bit) && (track->voices & args->a1)) {
                s32 v = (u16)args->a2;
                u32 w = track->voice.changed;
                track->fadeTime = 0;
                track->fade = (v & 0x7F) << 8;
                track->voice.changed = w | VOICE_VOLUME;
            }
        }
    } else {
        for (i = 0; i < NSOUNDS; i++, track++, bit <<= 1) {
            if ((playing & bit) && track->tag == args->a0) {
                s32 v = (u16)args->a2;
                u32 w = track->voice.changed;
                track->fadeTime = 0;
                track->fade = (v & 0x7F) << 8;
                track->voice.changed = w | VOICE_VOLUME;
            }
        }
    }
}

/* SND_VOLUME_FADE */
void cmdVolumeFade(SoundArgs *args) {
    SoundTrack *track = gSoundTracks;
    u32 bit = FIRST_SOUND;
    u32 playing = gSound.playing;
    u32 i;
    s16 t;

    if (args->a1 != 0) {
        for (i = 0; i < NSOUNDS; i++, track++, bit <<= 1) {
            if ((playing & bit) && (track->voices & args->a1)) {
                t = 1;
                if (args->a2 != 0) {
                    t = args->a2;
                }
                track->fadeStep = (s16)(((args->a3 & 0x7F) << 8) - track->fade) / t;
                track->fadeTime = t;
            }
        }
    } else {
        for (i = 0; i < NSOUNDS; i++, track++, bit <<= 1) {
            if ((playing & bit) && track->tag == args->a0) {
                t = 1;
                if (args->a2 != 0) {
                    t = args->a2;
                }
                track->fadeStep = (s16)(((args->a3 & 0x7F) << 8) - track->fade) / t;
                track->fadeTime = t;
            }
        }
    }
}

/* SND_ALL_VOLUME */
void cmdAllVolume(SoundArgs *args) {
    u32 bit = FIRST_SOUND;
    u32 playing = gSound.playing;
    u32 i;
    SoundTrack *track = gSoundTracks;
    for (i = 0; i < NSOUNDS; i++, track++, bit <<= 1) {
        if ((playing & bit) && !(track->voices & SOUND_SYSTEM)) {
            track->fade = ((u16)args->a0 & 0x7F) << 8;
            track->fadeTime = 0;
            track->voice.changed |= VOICE_VOLUME;
        }
    }
}

/* SND_ALL_VOLUME_FADE */
void cmdAllVolumeFade(SoundArgs *args) {
    u32 mask = FIRST_SOUND;
    s32 active = gSound.playing;
    u32 i;
    SoundTrack *track = gSoundTracks;
    s16 n;
    for (i = 0; i < NSOUNDS; i++, track++, mask <<= 1) {
        if ((active & mask) && !(track->voices & SOUND_SYSTEM)) {
            n = 1;
            if (args->a0 != 0) {
                n = args->a0;
            }
            track->fadeStep = (s16)((((u16)args->a1 & 0x7F) << 8) - track->fade) / n;
            track->fadeTime = n;
        }
    }
}

/* SND_PAN */
void cmdPan(SoundArgs *args) {
    SoundTrack *track = gSoundTracks;
    u32 playing = gSound.playing;
    u32 bit = FIRST_SOUND;
    u32 i;
    if (args->a1 != 0) {
        for (i = 0; i < NSOUNDS; i++, track++, bit <<= 1) {
            if ((playing & bit) && (track->voices & args->a1)) {
                s32 v = (u8)args->a2;
                u32 w = track->voice.changed;
                track->panMoveTime = 0;
                track->panMove = v << 8;
                track->voice.changed = w | VOICE_VOLUME;
            }
        }
    } else {
        for (i = 0; i < NSOUNDS; i++, track++, bit <<= 1) {
            if ((playing & bit) && track->tag == args->a0) {
                s32 v = (u8)args->a2;
                u32 w = track->voice.changed;
                track->panMoveTime = 0;
                track->panMove = v << 8;
                track->voice.changed = w | VOICE_VOLUME;
            }
        }
    }
}

/* SND_PAN_FADE */
void cmdPanFade(SoundArgs *args) {
    SoundTrack *track = gSoundTracks;
    u32 bit = FIRST_SOUND;
    u32 playing = gSound.playing;
    u32 i;
    s16 t;

    if (args->a1 != 0) {
        for (i = 0; i < NSOUNDS; i++, track++, bit <<= 1) {
            if ((playing & bit) && (track->voices & args->a1)) {
                t = 1;
                if (args->a2 != 0) {
                    t = args->a2;
                }
                track->panMoveStep = (s16)(((u8)args->a3 << 8) - track->panMove) / t;
                track->panMoveTime = t;
            }
        }
    } else {
        for (i = 0; i < NSOUNDS; i++, track++, bit <<= 1) {
            if ((playing & bit) && track->tag == args->a0) {
                t = 1;
                if (args->a2 != 0) {
                    t = args->a2;
                }
                track->panMoveStep = (s16)(((u8)args->a3 << 8) - track->panMove) / t;
                track->panMoveTime = t;
            }
        }
    }
}

/* SND_ALL_PAN */
void cmdAllPan(SoundArgs *args) {
    u32 bit = FIRST_SOUND;
    u32 playing = gSound.playing;
    u32 i;
    SoundTrack *track = gSoundTracks;
    for (i = 0; i < NSOUNDS; i++, track++, bit <<= 1) {
        if ((playing & bit) && !(track->voices & SOUND_SYSTEM)) {
            track->panMove = (u8)args->a0 << 8;
            track->panMoveTime = 0;
            track->voice.changed |= VOICE_VOLUME;
        }
    }
}

/* SND_ALL_PAN_FADE */
void cmdAllPanFade(SoundArgs *args) {
    s32 bit = FIRST_SOUND;
    s32 on = gSound.playing;
    u32 i;
    SoundTrack *track;

    for (i = 0, track = gSoundTracks; i < NSOUNDS; i++, track++, bit <<= 1) {
        if ((on & bit) && !(track->voices & SOUND_SYSTEM)) {
            s16 k = args->a0 != 0 ? args->a0 : 1;
            s16 t = ((u8)args->a1 << 8) - track->panMove;

            t /= k;
            track->panMoveStep = t;
            track->panMoveTime = k;
        }
    }
}

/* SND_PITCH */
void cmdPitch(SoundArgs *args) {
    SoundTrack *track = gSoundTracks;
    u32 playing = gSound.playing;
    u32 bit = FIRST_SOUND;
    u32 i;
    if (args->a1 != 0) {
        for (i = 0; i < NSOUNDS; i++, track++, bit <<= 1) {
            if ((playing & bit) && (track->voices & args->a1)) {
                s32 v = (u8)args->a2;
                u32 w = track->voice.changed;
                track->pitchChangeTime = 0;
                track->pitchChange = v << 8;
                track->voice.changed = w | VOICE_PITCH;
            }
        }
    } else {
        for (i = 0; i < NSOUNDS; i++, track++, bit <<= 1) {
            if ((playing & bit) && track->tag == args->a0) {
                s32 v = (u8)args->a2;
                u32 w = track->voice.changed;
                track->pitchChangeTime = 0;
                track->pitchChange = v << 8;
                track->voice.changed = w | VOICE_PITCH;
            }
        }
    }
}

/* SND_PITCH_FADE */
void cmdPitchFade(SoundArgs *args) {
    SoundTrack *track = gSoundTracks;
    u32 playing = gSound.playing;
    u32 trackBit = FIRST_SOUND;
    u32 i;
    s16 n;

    if (args->a1 != 0) {
        for (i = 0; i < NSOUNDS; i++, track++, trackBit <<= 1) {
            if (playing & trackBit) {
                if (track->voices & args->a1) {
                    n = 1;
                    if (args->a2 != 0) {
                        n = args->a2;
                    }
                    track->pitchChangeStep = (s16)((s16)(((u8)args->a3 << 8) - track->pitchChange) / n);
                    track->pitchChangeTime = n;
                }
            }
        }
    } else {
        for (i = 0; i < NSOUNDS; i++, track++, trackBit <<= 1) {
            if (playing & trackBit) {
                if (track->tag == args->a0) {
                    n = 1;
                    if (args->a2 != 0) {
                        n = args->a2;
                    }
                    track->pitchChangeStep = (s16)((s16)(((u8)args->a3 << 8) - track->pitchChange) / n);
                    track->pitchChangeTime = n;
                }
            }
        }
    }
}

/* SND_ALL_PITCH */
void cmdAllPitch(SoundArgs *args) {
    s32 i;
    SoundTrack *track = gSoundTracks;
    for (i = NSOUNDS; i != 0; i--, track++) {
        if (!(track->voices & SOUND_SYSTEM)) {
            track->pitchChange = (u8)args->a0 << 8;
            track->pitchChangeTime = 0;
            track->voice.changed |= VOICE_PITCH;
        }
    }
}

/* SND_ALL_PITCH_FADE */
void cmdAllPitchFade(SoundArgs *args) {
    s32 bit = FIRST_SOUND;
    s32 on = gSound.playing;
    u32 i;
    SoundTrack *track = gSoundTracks;

    for (i = 0; i < NSOUNDS; i++, track++, bit <<= 1) {
        if ((on & bit) && !(track->voices & SOUND_SYSTEM)) {
            s16 k = args->a0 != 0 ? args->a0 : 1;
            s16 t = ((u8)args->a1 << 8) - track->pitchChange;

            track->pitchChangeStep = (s16)(t / k);
            track->pitchChangeTime = k;
        }
    }
}

/* SND_TEMPO */
void cmdTempo(SoundArgs *args) {
    s32 v = (s8)args->a0;
    gTempoTime = 0;
    gTempoChange = v << 16;
}

/* SND_TEMPO_FADE */
void cmdTempoFade(SoundArgs *args) {
    s32 frames = 1;
    s32 step;
    if (args->a0 != 0) {
        frames = args->a0;
    }
    step = (((s8)args->a1 << 16) - gTempoChange) / frames;
    gTempoTime = frames;
    gTempoStep = step;
}

/* SND_TEMPO_FADE_FROM. Bug: it tests the wrong argument: a time of 0 frames divides by 0, and from 0 it takes 1 frame. */
void cmdTempoFadeFrom(SoundArgs *args) {
    s32 frames = 1;
    s32 t;
    s32 step;
    if (args->a1 != 0) {
        frames = args->a0;
    }
    t = (s8)args->a1 << 16;
    gTempoChange = t;
    step = (((s8)args->a2 << 16) - t) / frames;
    gTempoTime = frames;
    gTempoStep = step;
}

/* SND_TRANSPOSE */
void cmdTranspose(SoundArgs *args) {
    s32 v = (s8)args->a0;
    gTransposeTime = 0;
    gTranspose = v << 16;
}

/* SND_TRANSPOSE_FADE */
void cmdTransposeFade(SoundArgs *args) {
    s32 frames = 1;
    s32 step;
    if (args->a0 != 0) {
        frames = args->a0;
    }
    step = (((s8)args->a1 << 16) - gTranspose) / frames;
    gTransposeTime = frames;
    gTransposeStep = step;
}

/* SND_TRANSPOSE_FADE_FROM. The same bug. */
void cmdTransposeFadeFrom(SoundArgs *args) {
    s32 frames = 1;
    s32 t;
    s32 step;
    if (args->a1 != 0) {
        frames = args->a0;
    }
    t = (s8)args->a1 << 16;
    gTranspose = t;
    step = (((s8)args->a2 << 16) - t) / frames;
    gTransposeTime = frames;
    gTransposeStep = step;
}

/* SND_ALL_STOP_SONGS */
void cmdAllStopSongs(void) {
    songEnd(gSong, gSongTracks, 0);
    if (gOldSong != NULL) {
        songEnd(gOldSong, gOldSongTracks, 0);
    }
}

/* SND_SONG_STOP */
void cmdSongStop(SoundArgs *args) {
    songEnd(gSong, gSongTracks, args->a0);
    if (gOldSong != NULL && args->a0 != 0) {
        songEnd(gOldSong, gOldSongTracks, args->a0);
    }
}

/* SND_ALL_STOP_SOUNDS */
void cmdAllStopSounds(void) {
    SoundTrack *track = gSoundTracks;
    u32 bit = FIRST_SOUND;
    u32 i;
    for (i = 0; i < NSOUNDS; i++, track++, bit <<= 1) {
        if ((gSound.playing & bit) && !(track->voices & SOUND_SYSTEM)) {
            gSound.noteOff |= bit;
            soundTrackEnd(track, bit);
            track->flags = 0;
        }
    }
    gSoundState.changed |= 0x110;
}

/* SND_STEREO */
void cmdStereo(void) {
    gSoundState.mode = 1;
    songVolumeChanged(gSong, gSongTracks);
    if (gOldSong != NULL) {
        songVolumeChanged(gOldSong, gOldSongTracks);
    }
    soundsVolumeChanged();
}

/* SND_MONO */
void cmdMono(void) {
    gSoundState.mode = 2;
    songVolumeChanged(gSong, gSongTracks);
    if (gOldSong != NULL) {
        songVolumeChanged(gOldSong, gOldSongTracks);
    }
    soundsVolumeChanged();
}

/* SND_MUTE_TRACKS */
void cmdMuteTracks(SoundArgs *args) {
    u32 i;
    SoundTrack *track;
    gMutedTracks = args->a0;
    for (i = 0, track = gSongTracks; i < 32; i++, track++) {
        track->voice.changed |= VOICE_VOLUME;
    }
}

/* SND_SONG_VALUE */
void cmdSongValue(SoundArgs *args) {
    gSong->value = (u16)args->a0;
}

/* SND_PAUSE_SONG */
void cmdPauseSong(void) {
    if (gSong->tracks != 0) {
        u32 voices = ~(gSound.playing | gSoundStream.hwVoices) & 0xFFFFFF;
        if (voices != 0) {
            u32 bit = 1;
            s32 i = 0;
            do {
                if (voices & bit) {
                    voiceSetVolume(i, 0, 0, 0);
                    voiceSetPitch(i, 0);
                    voiceSetAttack(i, 0x7F, 1);
                    voiceSetSustainRate(i, 0x7F, 3);
                    voices &= ~bit;
                }
                bit <<= 1;
                i++;
            } while (voices != 0);
        }
        {
            Song *song = gSong;
            u32 t = song->tracks;
            song->tracks = 0;
            song->paused = t;
        }
    }
    gSoundMode |= 1;
}

/* SND_RESUME_SONG */
void cmdResumeSong(void) {
    u32 paused;
    u32 bit;
    SoundTrack *track;
    if (gSong->paused != 0) {
        paused = gSong->paused;
        bit = 1;
        track = gSongTracks;
        do {
            if (paused & bit) {
                paused &= ~bit;
                track->voice.changed |= 0x2B13;
            }
            bit <<= 1;
            track++;
        } while (paused != 0);
        {
            Song *song = gSong;
            u32 t = song->paused;
            song->paused = 0;
            song->tracks = t;
        }
        gSoundState.changed |= 0x100;
    }
    gSoundMode &= ~1;
}

/* SND_PAUSE_SOUNDS */
void cmdPauseSounds(void) {
    u32 playing;
    if (gSound.playing != 0) {
        u32 bit;
        u32 i;
        SoundTrack *track;
        s32 voice;
        playing = gSound.playing;
        track = gSoundTracks;
        bit = FIRST_SOUND;
        for (i = 0; i < NSOUNDS; i++, track++, bit <<= 1) {
            if ((playing & bit) && (track->voices & SOUND_SYSTEM)) {
                playing &= ~bit;
            }
        }
        bit = FIRST_SOUND;
        voice = 12;
        gSound.paused = playing;
        gSound.playing &= ~playing;
        while (playing != 0) {
            if (playing & bit) {
                voiceSetVolume(voice, 0, 0, 0);
                voiceSetPitch(voice, 0);
                voiceSetAttack(voice, 0x7F, 1);
                voiceSetSustainRate(voice, 0x7F, 3);
                playing &= ~bit;
            }
            bit <<= 1;
            voice++;
        }
    }
    gSoundMode |= 2;
}

/* SND_RESUME_SOUNDS */
void cmdResumeSounds(void *unused) {
    u32 paused;
    u32 bit;
    SoundTrack *track;
    if (gSound.paused != 0) {
        paused = gSound.paused;
        bit = FIRST_SOUND;
        track = gSoundTracks;
        do {
            if (paused & bit) {
                paused &= ~bit;
                track->voice.changed |= 0x2B13;
            }
            bit <<= 1;
            track++;
        } while (paused != 0);
        paused = gSound.paused;
        gSound.paused = 0;
        gSound.playing |= paused;
        gSoundState.changed |= 0x100;
    }
    gSoundMode &= ~2;
}

/* SND_PAUSE_STREAM */
void cmdPauseStream(void) {
    SoundStream *stream = &gSoundStream;
    if (stream->hwVoices != 0) {
        voiceSetPitch(stream->hwVoice, 0);
        voiceSetPitch(stream->hwVoice + 1, 0);
        voiceSetVolume(stream->hwVoice, 0, 0, 0);
        voiceSetVolume(stream->hwVoice + 1, 0, 0, 0);
    }
}

/* SND_RESUME_STREAM */
void cmdResumeStream(void) {
    SoundStream *stream = &gSoundStream;
    if (stream->hwVoices != 0) {
        s32 v;
        voiceSetPitch(stream->hwVoice, stream->pitch);
        voiceSetPitch(stream->hwVoice + 1, stream->pitch);
        v = (stream->volume << 15) >> 16;
        voiceSetVolume(stream->hwVoice, v, 0, 0);
        voiceSetVolume(stream->hwVoice + 1, 0, v, 0);
    }
}

/* SND_ALL_FADE_OUT */
void cmdAllFadeOut(SoundArgs *args) {
    u32 i;
    for (i = 0; i < NSOUNDS; i++) {
        gSoundVolumesBefore[i] = (s16)gSoundTracks[i].fade >> 8;
    }
    args->a1 = 0;
    cmdAllVolumeFade(args);
    if (gSound.playing != 0) {
        gSoundState.flags |= 0x10000;
    }
}

/* SND_ALL_FADE_IN */
void cmdAllFadeIn(SoundArgs *args) {
    u32 mask;
    s32 active;
    u32 i;
    SoundTrack *track;
    s16 n;
    gSoundState.flags &= ~0x10000;
    if (gSound.paused != 0) {
        gSoundState.flags &= ~0x10000;
        cmdResumeSounds(args);
        mask = FIRST_SOUND;
        track = gSoundTracks;
        n = 1;
        active = gSound.playing;
        if (args->a0 != 0) {
            n = args->a0;
        }
        for (i = 0; i < NSOUNDS; i++, track++, mask <<= 1) {
            if ((active & mask) && !(track->voices & SOUND_SYSTEM)) {
                track->fadeStep = (s16)((gSoundVolumesBefore[i] << 8) + 0x80) / n;
                track->fade = 0;
                track->fadeTime = n;
            }
        }
    }
}

/* All numbers without a command. */
void cmdNothing(void) {
}

/* Change the kind of reverb. */
void reverbSetMode(s32 wanted) {
    s32 mode;
    SpuGetReverbModeType(&mode);
    if (mode != wanted) {
        SpuSetReverb(0);
        SpuSetReverbModeType(wanted | 0x100);
        SpuSetReverb(1);
    }
}

/* Do a command; the interrupt of the driver has to wait. Returns the number of the song that starts, else see songPlay. */
s32 soundCommand(u32 command) {
    s32 ret = 0;
    SoundArgs *args;
    s32 *soundArgs;
    DisableEvent(gSoundEvent);
    command &= 0xFF;
    args = &gSoundCommandArgs;
    switch (command) {
    case SND_DOUBLE_BAR:
        gSoundMode ^= 0x100;
        break;
    case SND_SONG:
    case SND_SONG_FROM:
    case SND_SONG_TRACKS:
    case SND_SONG_VOLUME:
    case SND_SONG_CROSSFADE:
        soundArgs = gSoundArgs;
        if (soundFileCheck((void *)soundArgs[0]) == 0) {
            ret = soundArgs[0];
            if (gSong->number != ((SongFile *)ret)->number || (gOldSong != NULL && gOldSong->number != gSong->number)) {
                if (command != SND_SONG_VOLUME) {
                    reverbSetMode(((SongFile *)ret)->reverb);
                }
                args->a0 = ret;
                args->a2 = ((SongFile *)ret)->number;
                switch (command) {
                case SND_SONG_TRACKS:
                    args->a3 = soundArgs[1] != 0 ? soundArgs[1] | 1 : -1;
                    break;
                case SND_SONG_FROM:
                    args->a3 = soundArgs[1];
                    break;
                case SND_SONG_VOLUME:
                    args->a4 = soundArgs[1];
                    break;
                case SND_SONG_CROSSFADE:
                    args->a4 = soundArgs[1];
                    args->a5 = soundArgs[2];
                    break;
                }
                ret = ((SongFile *)ret)->number;
            } else {
                command = 0;
                ret = 0;
            }
        } else {
            command = 0;
            ret = -1;
        }
        break;
    case SND_SPEED:
        args->a0 = gSoundArgs[0];
        gSoundCommands[SND_TEMPO](args);
        command = SND_TRANSPOSE;
        break;
    case SND_SPEED_FADE:
        args->a0 = gSoundArgs[0];
        args->a1 = gSoundArgs[1];
        gSoundCommands[SND_TEMPO_FADE](args);
        command = SND_TRANSPOSE_FADE;
        break;
    case SND_SPEED_FADE_FROM:
        args->a0 = gSoundArgs[0];
        args->a1 = gSoundArgs[1];
        args->a2 = gSoundArgs[2];
        gSoundCommands[SND_TEMPO_FADE_FROM](args);
        command = SND_TRANSPOSE_FADE_FROM;
        break;
    case SND_PAUSE:
        gSoundCommands[SND_PAUSE_SONG](args);
        gSoundCommands[SND_PAUSE_SOUNDS](args);
        command = SND_PAUSE_STREAM;
        break;
    case SND_RESUME:
        gSoundCommands[SND_RESUME_SONG](args);
        gSoundCommands[SND_RESUME_SOUNDS](args);
        command = SND_RESUME_STREAM;
        break;
    default:
        args->a0 = gSoundArgs[0];
        args->a1 = gSoundArgs[1];
        args->a2 = gSoundArgs[2];
        args->a3 = gSoundArgs[3];
        args->a4 = gSoundArgs[4];
        args->a5 = gSoundArgs[5];
        break;
    }
    gSoundCommands[command](args);
    EnableEvent(gSoundEvent);
    return ret;
}
