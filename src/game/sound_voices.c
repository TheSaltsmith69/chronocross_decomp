#include "common.h"
#include "akao.h"

/* The sound driver: from the tracks to the voices of the SPU. */

#define SPU_VOICE(voice) ((u16 *)(0x1F801C00 + voice * 16))

extern u32 gStreamVoices;                       /* gSoundStream.hwVoices */
extern s32 SpuGetVoiceEnvelope(s32 voice, s16 *out);
extern void SpuSetNoiseClock(s32 clock);
void voiceTakeAway(SoundTrack *track, u32 voice);
void voicesOfSongs(u32 *out, u32 oldMask, u32 newMask, u32 extra);

/* Start these voices, ... */
void spuKeyOn(u32 voices) {
    *(u16 *)0x1F801D88 = voices;
    *(u16 *)0x1F801D8A = voices >> 16;
}

/* ... let them end; ... */
void spuKeyOff(u32 voices) {
    *(u16 *)0x1F801D8C = voices;
    *(u16 *)0x1F801D8E = voices >> 16;
}

/* ... they have reverb, ... */
void spuSetReverbVoices(u32 voices) {
    *(u16 *)0x1F801D98 = voices;
    *(u16 *)0x1F801D9A = voices >> 16;
}

/* ... noise in place of the sample, ... */
void spuSetNoiseVoices(u32 voices) {
    *(u16 *)0x1F801D94 = voices;
    *(u16 *)0x1F801D96 = voices >> 16;
}

/* ... the voice before each changes its pitch. */
void spuSetPitchModVoices(u32 voices) {
    *(u16 *)0x1F801D90 = voices;
    *(u16 *)0x1F801D92 = voices >> 16;
}

/* Values of one voice: volume; scale >> 7, 0: none, ... */
void voiceSetVolume(s32 voice, u32 left, u32 right, u32 scale) {
    u16 *regs;
    if (scale != 0) {
        left *= scale;
        left >>= 7;
        right *= scale;
        right >>= 7;
    }
    regs = SPU_VOICE(voice);
    regs[0] = left & 0x7FFF;
    regs[1] = right & 0x7FFF;
}

/* ... pitch, ... */
void voiceSetPitch(s32 voice, u32 pitch) {
    ((u16 *)0x1F801C04)[voice * 8] = pitch;
}

/* ... where the sample starts, ... */
void voiceSetStart(s32 voice, u32 addr) {
    ((u16 *)0x1F801C06)[voice * 8] = addr >> 3;
}

/* ... and repeats, ... */
void voiceSetLoop(s32 voice, u32 addr) {
    ((u16 *)0x1F801C0E)[voice * 8] = addr >> 3;
}

/* ... the envelope: all of it, ... */
void voiceSetAdsr1(s32 voice, u16 adsr1) {
    u16 *regs = (u16 *)0x1F801C08;
    regs[voice * 8] = adsr1;
}

/* ... the second half of it (sustain rate and release), ... */
void voiceSetAdsr2(s32 voice, u16 adsr2) {
    ((u16 *)0x1F801C0A)[voice * 8] = adsr2;
}

/* ... attack (mode 5: exponential, 1: linear), ... */
void voiceSetAttack(s32 voice, s32 rate, u32 mode) {
    u16 *reg = &((u16 *)0x1F801C08)[voice * 8];
    *reg = (*reg & 0xFF) | (((mode >> 2) << 15) | (rate << 8));
}

/* ... decay, ... */
void voiceSetDecay(s32 voice, s32 rate) {
    u16 *reg = &((u16 *)0x1F801C08)[voice * 8];
    *reg = (*reg & 0xFF0F) | (rate << 4);
}

/* ... sustain level, ... */
void voiceSetSustainLevel(s32 voice, s32 level) {
    u16 *reg = &((u16 *)0x1F801C08)[voice * 8];
    *reg = (*reg & 0xFFF0) | level;
}

/* ... sustain rate (mode as above, 3 and 7: it gets quieter), ... */
void voiceSetSustainRate(s32 voice, s32 rate, u32 mode) {
    u16 *reg = &((u16 *)0x1F801C0A)[voice * 8];
    *reg = (*reg & 0x3F) | (((mode >> 1) << 14) | (rate << 6));
}

/* ... and release (mode 3: linear, 7: exponential). */
void voiceSetRelease(s32 voice, s32 rate, u32 mode) {
    u16 *reg = &((u16 *)0x1F801C0A)[voice * 8];
    *reg = (*reg & 0xFFC0) | (((mode >> 2) << 5) | rate);
}

/* Write all of it, ... */
void voiceWriteAll(s32 voice, Voice *v, s32 scale) {
    u16 *regs;
    s32 level;
    s32 r;
    v->changed = 0;
    regs = SPU_VOICE(voice);
    if (scale == 0) {
        level = v->left;
        r = v->right;
    } else {
        level = v->left * scale;
        r = v->right * scale;
        level >>= 7;
        r >>= 7;
    }
    *regs = level & 0x7FFF;
    regs++;
    *regs = r & 0x7FFF;
    regs++;
    *regs = v->pitch;
    regs++;
    *regs = v->start >> 3;
    regs++;
    *regs = v->adsr1;
    regs++;
    *regs = v->adsr2;
    regs += 2;
    *regs = v->loop >> 3;
}

/* ... only what has changed. */
void voiceWriteChanged(s32 voice, Voice *values, u32 flags) {
    u32 changed = values->changed;
    if (changed == 0) {
        return;
    }
    values->changed = 0;
    if (changed & 0x10) {
        changed &= ~0x10;
        voiceSetPitch(voice, values->pitch);
        if (changed == 0) {
            return;
        }
    }
    if (changed & 3) {
        changed &= ~3;
        voiceSetVolume(voice, values->left, values->right, values->scale);
        if (changed == 0) {
            return;
        }
    }
    if (changed & 0x80) {
        changed &= ~0x80;
        voiceSetStart(voice, values->start);
        if (changed == 0) {
            return;
        }
    }
    if (changed & 0x10000) {
        changed &= ~0x10000;
        voiceSetLoop(voice, values->loop);
        if (changed == 0) {
            return;
        }
    }
    if (changed & 0x6600) {
        changed &= ~0x6600;
        voiceSetAdsr2(voice, values->adsr2);
        if (changed == 0) {
            return;
        }
    }
    if (changed & 0x9900) {
        voiceSetAdsr1(voice, values->adsr1);
    }
}

/* One frame: all values that change little by little. isSound: 0: a track of a song. */
void trackUpdateFades(SoundTrack *track, u32 bit, s32 isSound) {
    s32 v;
    s16 *waveEntry;
    u16 t;
    u32 k;
    if (track->volumeTime != 0) {
        track->volumeTime--;
        v = track->volume.w + track->volumeStep;
        if ((v & 0xFFE00000) != (track->volume.w & 0xFFE00000)) {
            track->voice.changed |= VOICE_VOLUME;
        }
        track->volume.w = v;
    }
    if (isSound == 0 && track->levelTime != 0) {
        track->levelTime--;
        v = track->level + track->levelStep;
        if ((v & 0x7F00) != (track->level & 0x7F00)) {
            track->voice.changed |= VOICE_VOLUME;
        }
        track->level = v;
    }
    if (track->panTime != 0) {
        track->panTime--;
        v = track->pan + track->panStep;
        if ((v & 0xFF00) != (track->pan & 0xFF00)) {
            track->voice.changed |= VOICE_VOLUME;
        }
        track->pan = v;
    }
    if (track->vibratoWait != 0) {
        track->vibratoWait--;
    }
    if (track->tremoloWait != 0) {
        track->tremoloWait--;
    }
    if (track->vibratoRateTime != 0) {
        track->vibratoRateTime--;
        track->vibratoRate += track->vibratoRateStep;
    }
    if (track->tremoloRateTime != 0) {
        track->tremoloRateTime--;
        track->tremoloRate += track->tremoloRateStep;
    }
    if (track->panRateTime != 0) {
        track->panRateTime--;
        track->panRate += track->panRateStep;
    }
    if (track->noiseTime != 0) {
        if (--track->noiseTime == 0) {
            if (isSound == 0) {
                gSong->noise ^= bit;
            } else {
                gSound.noise ^= bit;
            }
            gSoundState.changed |= 0x110;
        }
    }
    if (track->pitchModTime != 0) {
        if (--track->pitchModTime == 0) {
            if (isSound == 0) {
                gSong->pitchMod ^= bit;
            } else {
                gSound.pitchMod ^= bit;
            }
            gSoundState.changed |= 0x100;
        }
    }
    if (track->vibratoDepthTime != 0) {
        track->vibratoDepthTime--;
        t = track->vibratoDepth + track->vibratoDepthStep;
        track->vibratoDepth = t;
        k = (t & 0x7F00) >> 8;
        if (t & 0x8000) {
            t = (k * track->pitch) >> 7;
        } else {
            t = (k * ((track->pitch * 15) >> 8)) >> 7;
        }
        track->vibratoSize = t;
        if (track->vibratoWait == 0 && track->vibratoNext != 1) {
            waveEntry = track->vibratoWave;
            if (waveEntry[0] == 0 && waveEntry[1] == 0) {
                waveEntry += waveEntry[2];
            }
            v = (track->vibratoSize * *waveEntry) >> 16;
            if (v != track->vibrato) {
                track->vibrato = v;
                track->voice.changed |= VOICE_PITCH;
                if (v >= 0) {
                    track->vibrato = v << 1;
                }
            }
        }
    }
    if (track->tremoloDepthTime != 0) {
        track->tremoloDepthTime--;
        track->tremoloDepth += track->tremoloDepthStep;
        if (track->tremoloWait == 0 && track->tremoloNext != 1) {
            waveEntry = track->tremoloWave;
            if (waveEntry[0] == 0 && waveEntry[1] == 0) {
                waveEntry += waveEntry[2];
            }
            v = (s16)((((track->volume.h.hi * (track->level >> 8)) >> 7) * (track->tremoloDepth >> 8)) >> 7);
            v = (v * *waveEntry) >> 15;
            if (v != track->tremolo) {
                track->tremolo = v;
                track->voice.changed |= VOICE_VOLUME;
            }
        }
    }
    if (track->panDepthTime != 0) {
        track->panDepthTime--;
        track->panDepth += track->panDepthStep;
        if (track->panNext != 1) {
            waveEntry = track->panWave;
            if (waveEntry[0] == 0 && waveEntry[1] == 0) {
                waveEntry += waveEntry[2];
            }
            v = ((track->panDepth >> 8) * *waveEntry) >> 15;
            if (v != track->panWobble) {
                track->panWobble = v;
                track->voice.changed |= VOICE_VOLUME;
            }
        }
    }
    if (track->slideTime != 0) {
        track->slideTime--;
        v = track->slide.w + track->slideStep;
        if ((v & 0xFFFF0000) != (track->slide.w & 0xFFFF0000)) {
            track->voice.changed |= VOICE_PITCH;
        }
        track->slide.w = v;
    }
}

extern u32 gTranspose;                       /* halftones for all songs << 16, see songTranspose */
extern s16 gPanMono;                       /* gPanTable[0x80], for mono: 0.71 */

/* The next values of the waves, then volume and pitch of the voice: for a track of a song, ... */
void trackUpdateVoice(SoundTrack *track, u32 bit) {
    u32 flags;
    s32 vol;
    s32 v;
    s32 waveValue;
    s16 *waveEntry;
    vol = (track->volume.h.hi * (track->level >> 8)) >> 7;
    flags = track->flags;
    if (flags & TRACK_VIBRATO) {
        if (track->vibratoWait == 0) {
            if (--track->vibratoNext == 0) {
                track->vibratoNext = track->vibratoRate >> 10;
                waveEntry = track->vibratoWave;
                if (waveEntry[0] == 0 && waveEntry[1] == 0) {
                    track->vibratoWave = waveEntry + waveEntry[2];
                }
                waveValue = *track->vibratoWave++;
                v = (track->vibratoSize * waveValue) >> 16;
                if (v != track->vibrato) {
                    track->vibrato = v;
                    track->voice.changed |= VOICE_PITCH;
                    if (v >= 0) {
                        track->vibrato = v << 1;
                    }
                }
            }
        }
    }
    if (flags & TRACK_TREMOLO) {
        if (track->tremoloWait == 0) {
            if (--track->tremoloNext == 0) {
                track->tremoloNext = track->tremoloRate >> 10;
                waveEntry = track->tremoloWave;
                if (waveEntry[0] == 0 && waveEntry[1] == 0) {
                    track->tremoloWave = waveEntry + waveEntry[2];
                }
                v = (s16)((vol * (track->tremoloDepth >> 8)) >> 7);
                waveValue = *track->tremoloWave++;
                v = (v * waveValue) >> 15;
                if (v != track->tremolo) {
                    track->tremolo = v;
                    track->voice.changed |= VOICE_VOLUME;
                }
            }
        }
    }
    if (flags & TRACK_PAN_WAVE) {
        if (--track->panNext == 0) {
            track->panNext = track->panRate >> 10;
            waveEntry = track->panWave;
            if (waveEntry[0] == 0 && waveEntry[1] == 0) {
                track->panWave = waveEntry + waveEntry[2];
            }
            waveValue = *track->panWave++;
            v = ((track->panDepth >> 8) * waveValue) >> 15;
            if (v != track->panWobble) {
                track->panWobble = v;
                track->voice.changed |= VOICE_VOLUME;
            }
        }
    }
    if (flags & TRACK_VOLUME_MOD) {
        vol = ((s16)((track - 1)->voice.pitch << 1) * (track->level >> 8)) >> 7;
        track->voice.changed |= VOICE_VOLUME;
    }
    if (track->voice.changed & VOICE_VOLUME) {
        vol += track->tremolo;
        vol = (vol * (gSong->volume.h.hi & 0x7F)) >> 7;
        v = (track->pan >> 8) + track->panWobble;
        v = (v + gSong->pan.h.hi - 0x40) & 0xFF;
        if (gSoundState.mode & 2) {
            track->voice.left = track->voice.right = (vol * gPanMono) >> 15;
        } else {
            track->voice.left = (vol * gPanTable[v]) >> 15;
            track->voice.right = (vol * gPanTable[v ^ 0xFF]) >> 15;
        }
    }
    if (flags & TRACK_PITCH_MOD) {
        waveValue = (track - 1)->voice.pitch + track->vibrato + track->slide.h.hi;
        v = gTranspose & 0xFF0000;
        if (v != 0) {
            v >>= 16;
            if (v < 0x80) {
                waveValue += (waveValue * v) >> 7;
            } else {
                waveValue = (waveValue * v) >> 8;
            }
        }
        track->voice.pitch = (track->detune + waveValue) & 0x3FFF;
        track->voice.changed |= VOICE_PITCH;
    } else if (track->voice.changed & VOICE_PITCH) {
        waveValue = track->pitch + track->vibrato + track->slide.h.hi;
        v = gTranspose & 0xFF0000;
        if (v != 0) {
            v >>= 16;
            if (v < 0x80) {
                waveValue += (waveValue * v) >> 7;
            } else {
                waveValue = (waveValue * v) >> 8;
            }
        }
        track->voice.pitch = (track->detune + waveValue) & 0x3FFF;
    }
}

/* ... for a sound. */
void soundUpdateVoice(SoundTrack *track, u32 bit) {
    s32 flags, vol, v, waveValue;
    s16 *waveEntry;

    vol = (track->volume.h.hi * (track->level >> 8)) >> 7;
    flags = track->flags;
    if (flags & TRACK_VIBRATO) {
        if (--track->vibratoNext == 0) {
            track->vibratoNext = track->vibratoRate >> 10;
            waveEntry = track->vibratoWave;
            if (waveEntry[0] == 0 && waveEntry[1] == 0) {
                track->vibratoWave = waveEntry + waveEntry[2];
            }
            waveValue = *track->vibratoWave++;
            v = (track->vibratoSize * waveValue) >> 16;
            if (v != track->vibrato) {
                track->vibrato = v;
                track->voice.changed |= VOICE_PITCH;
                if (v >= 0) {
                    track->vibrato = v << 1;
                }
            }
        }
    }
    if (flags & TRACK_TREMOLO) {
        if (--track->tremoloNext == 0) {
            track->tremoloNext = track->tremoloRate >> 10;
            waveEntry = track->tremoloWave;
            if (waveEntry[0] == 0 && waveEntry[1] == 0) {
                track->tremoloWave = waveEntry + waveEntry[2];
            }
            v = (s16)((vol * (track->tremoloDepth >> 8)) >> 7);
            waveValue = *track->tremoloWave++;
            v = (v * waveValue) >> 15;
            if (v != track->tremolo) {
                track->tremolo = v;
                track->voice.changed |= VOICE_VOLUME;
            }
        }
    }
    if (flags & TRACK_PAN_WAVE) {
        if (--track->panNext == 0) {
            track->panNext = track->panRate >> 10;
            waveEntry = track->panWave;
            if (waveEntry[0] == 0 && waveEntry[1] == 0) {
                track->panWave = waveEntry + waveEntry[2];
            }
            waveValue = *track->panWave++;
            v = ((track->panDepth >> 8) * waveValue) >> 15;
            if (v != track->panWobble) {
                track->panWobble = v;
                track->voice.changed |= VOICE_VOLUME;
            }
        }
    }
    if (flags & TRACK_VOLUME_MOD) {
        vol = ((s16)((track - 1)->voice.pitch << 1) * (track->level >> 8)) >> 7;
        track->voice.changed |= VOICE_VOLUME;
    }
    if (track->voice.changed & VOICE_VOLUME) {
        vol += track->tremolo;
        if (track->voices & 0x2000000) {
            v = 0x80;
        } else {
            vol = (vol * (s8)(track->fade >> 8)) >> 7;
            v = (((track->pan + track->panMove) >> 8) + track->panWobble + 0x80);
            v &= 0xFF;
        }
        if (gSoundState.mode & 2) {
            track->voice.left = track->voice.right = (vol * gPanMono) >> 15;
        } else {
            track->voice.left = (vol * gPanTable[v]) >> 15;
            track->voice.right = (vol * gPanTable[v ^ 0xFF]) >> 15;
        }
    }
    if (flags & TRACK_PITCH_MOD) {
        waveValue = (track - 1)->voice.pitch + track->vibrato + track->slide.h.hi;
        v = track->pitchChange & 0xFF00;
        if (!(track->voices & 0x2000000) && v != 0) {
            v >>= 8;
            if (v < 0x80) {
                waveValue += (waveValue * v) >> 7;
            } else {
                waveValue = (waveValue * v) >> 8;
            }
        }
        track->voice.pitch = (track->detune + waveValue) & 0x3FFF;
        track->voice.changed |= VOICE_PITCH;
    } else if (track->voice.changed & VOICE_PITCH) {
        waveValue = track->pitch + track->vibrato + track->slide.h.hi;
        v = track->pitchChange & 0xFF00;
        if (!(track->voices & 0x2000000) && v != 0) {
            v >>= 8;
            if (v < 0x80) {
                waveValue += (waveValue * v) >> 7;
            } else {
                waveValue = (waveValue * v) >> 8;
            }
        }
        track->voice.pitch = (track->detune + waveValue) & 0x3FFF;
    }
}

/* All voices are in use: take the one that is the most quiet; 24: every one has just started.
 * important: from all of them, else only from firstVoice on. */
s32 voiceSteal(s32 important) {
    s32 i;
    s16 best;
    s32 idx;
    VoiceState *state;
    if (important != 0) {
        i = 0;
    } else {
        i = gSong->firstVoice;
    }
    best = 0x7FFF;
    idx = NVOICES;
    state = &gVoices[i];
    do {
        if (state->envelope < best) {
            best = state->envelope;
            idx = i;
        }
        i++;
        state++;
    } while (i < NVOICES);
    if (best == 0x7FFF) {
        return NVOICES;
    }
    voiceTakeAway(gSongTracks, idx);
    return idx;
}

/* A free voice, 24: there is none. */
s32 voiceFindFree(s32 important) {
    s32 i;
    VoiceState *state;
    if (important != 0) {
        i = 0;
    } else {
        i = gSong->firstVoice;
    }
    state = &gVoices[i];
    while (state->envelope != 0) {
        i++;
        if (i >= NVOICES) {
            break;
        }
        state++;
    }
    return i;
}

/* Give voices to the notes that start and write what has changed. mask: these tracks, fixed: those that get the voice
 * with their own number; out: the voices that start. */
void voicesStartNotes(SoundTrack *track, u32 mask, u32 fixed, u32 *out_) {
    u32 *out = out_;
    u32 bit = 1;
    s32 i = 0;
    u32 noteOn = mask & gSong->noteOn;
    s32 important;
    s32 v;
    do {
        if (mask & bit) {
            trackUpdateVoice(track, bit);
            if (track->voice.changed != 0) {
                if (gMutedTracks & bit) {
                    track->voice.right = 0;
                    track->voice.left = 0;
                }
                if (noteOn & bit) {
                    if (fixed & bit) {
                        *out |= 1 << i;
                        track->voice.hw = i;
                    } else {
                        important = (gSong->important & bit) != 0;
                        v = voiceFindFree(important);
                        if (v == NVOICES) {
                            gSong->flags |= 2;
                            v = voiceSteal(important);
                        }
                        if (v == NVOICES) {
                            track->voice.hw = v;
                            gSong->flags |= 1;
                        } else {
                            *out |= 1 << v;
                            track->voice.hw = v;
                            gVoices[v].envelope = 0x7FFF;
                        }
                    }
                    if (track->voice.hw < NVOICES) {
                        voiceWriteAll(track->voice.hw, &track->voice, track->voice.scale);
                        gVoiceSongs[track->voice.hw] = gSong;
                        gSoundState.changed |= 0x100;
                    }
                } else {
                    if (track->voice.hw < NVOICES) {
                        voiceWriteChanged(track->voice.hw, &track->voice, track->flags);
                    }
                }
            }
            mask &= ~bit;
        }
        bit <<= 1;
        track++;
        i++;
    } while (mask != 0);
}

/* No track has this voice any more. */
void voiceTakeAway(SoundTrack *track, u32 voice) {
    u32 i;
    for (i = 0; i < 32; i++, track++) {
        if (voice == track->voice.hw) {
            track->voice.hw = NVOICES;
        }
    }
    if (gOldSong != 0) {
        track = gOldSongTracks;
        for (i = 0; i < 32; i++, track++) {
            if (voice == track->voice.hw) {
                track->voice.hw = NVOICES;
            }
        }
    }
}

/* Look how loud each voice is; those that are silent are free. used: not these. */
void voicesReadLevels(u32 used) {
    Song *song = gSong;
    Song *t;
    u32 mask = (song->tracks & song->fixed) | used;
    u32 i;
    VoiceState *state;
    t = gOldSong;
    if (t != NULL) {
        mask |= t->tracks & t->fixed;
    }
    state = gVoices;
    for (i = 0; i < NVOICES; i++, state++) {
        if (mask & (1 << i)) {
            state->envelope = 0x7FFF;
        } else {
            SpuGetVoiceEnvelope(i, &state->envelope);
            if (state->envelope == 0) {
                voiceTakeAway(gSongTracks, i);
            }
        }
    }
}

/* The volume of the old song during a crossfade, only for the time of soundUpdateSpu; ... */
void songOldVolumeSet(Song *song, SoundTrack *tracks) {
    s32 v;
    gOldSongFade.saved = v = song->volume.w;
    v >>= 16;
    v *= gOldSongFade.volume >> 8;
    v /= 127;
    v <<= 8;
    song->volume.w = v;
}

/* ... then its own again. */
void songOldVolumeRestore(Song *song, SoundTrack *tracks) {
    song->volume.w = gOldSongFade.saved;
}

#define IMPORTANT(song) (*(volatile u32 *)&(song)->important)    /* FAKE: volatile, only to read it again */
/* Start these notes and take the tracks off the two lists. */
#define START_IMPORTANT(ch, which, fixed, tracks)       \
    do {                                                \
        if (which != 0) {                               \
            voicesStartNotes(ch, which, fixed, &r);        \
            tracks &= ~IMPORTANT(gSong);           \
            gSong->noteOn &= ~IMPORTANT(gSong); \
        }                                               \
    } while (0)

/* Once per tick, after the commands of all tracks: everything goes to the SPU. */
void soundUpdateSpu(void) {
    u32 r;
    u32 x, y, starting, taken, bit, importantOld, importantNew, important;
    SoundTrack *track;

    taken = gSound.playing | gSound.paused | gStreamVoices;
    r = 0;
    if ((gSong->tracks & gSong->noteOn) || (gOldSong != 0 && (gOldSong->tracks & gOldSong->noteOn))) {
        voicesReadLevels(taken);
    }
    if (gOldSong != 0) {
        if (gSoundState.mode & 0x100) {
            songOldVolumeSet(gOldSong, gOldSongTracks);
        }
        /* The important tracks of the old song, then of the new one, then the others of both. */
        gSong = gOldSong;
        x = gSong->tracks & gSong->notes & ~(gSong->fixed & taken);
        y = x & gSong->fixed & ~taken;
        importantOld = x & IMPORTANT(gSong);
        START_IMPORTANT(gOldSongTracks, importantOld, y, x);
        gSong = &gSongMain;
        starting = gSong->tracks & gSong->notes & ~(gSong->fixed & (y | taken));
        taken = starting & gSong->fixed & ~(y | taken);
        importantNew = starting & IMPORTANT(gSong);
        START_IMPORTANT(gSongTracks, importantNew, taken, starting);
        do { /* FAKE: only steers register allocation */
            if (x != 0) {
                gSong = gOldSong;
                y &= ~taken;
                voicesStartNotes(gOldSongTracks, x, y, &r);
                gSong->noteOn = 0;
                gSong = &gSongMain;
            }
        } while (0);
        if (starting != 0) {
            voicesStartNotes(gSongTracks, starting, taken, &r);
            gSong->noteOn = 0;
        }
        if (gSoundState.mode & 0x100) {
            songOldVolumeRestore(gOldSong, gOldSongTracks);
        }
    } else {
        starting = gSong->tracks & gSong->notes & ~(gSong->fixed & taken);
        taken = starting & gSong->fixed & ~taken;
        important = starting & IMPORTANT(gSong);
        START_IMPORTANT(gSongTracks, important, taken, starting);
        if (starting != 0) {
            voicesStartNotes(gSongTracks, starting, taken, &r);
            gSong->noteOn = 0;
        }
    }
    starting = gSound.playing & gSound.notes;
    if (starting != 0) {
        r |= gSound.noteOn;
        bit = 0x1000;
        track = gSoundTracks;
        do {
            if (starting & bit) {
                soundUpdateVoice(track, bit);
                do { /* FAKE: only steers register allocation */
                    if (track->voice.changed != 0) {
                        voiceWriteChanged(track->voice.hw, &track->voice, track->flags);
                    }
                } while (0);
                starting &= ~bit;
            }
            bit <<= 1;
            track++;
        } while (starting != 0);
        gSound.noteOn = 0;
    }
    starting = gSoundState.changed;
    if (starting & 0x80) {
        SpuSetReverbModeDepth((gSong->reverbDepth << 4) >> 16, (gSong->reverbDepth << 4) >> 16);
        gSoundState.changed &= ~0x80;
    }
    if (starting & 0x10) {
        SpuSetNoiseClock(gSound.playing != 0 ? gSound.noiseClock : gSong->noiseClock);
        gSoundState.changed &= ~0x10;
    }
    if (starting & 0x100) { /* gOldSong can be 0 here: it reads the start of the memory, but voicesOfSongs does not use that. */
        voicesOfSongs(&gVoiceEffects.noise, gOldSong->noise, gSong->noise, gSound.noise);
        voicesOfSongs(&gVoiceEffects.reverb, gOldSong->reverb, gSong->reverb, gSound.reverb);
        voicesOfSongs(&gVoiceEffects.pitchMod, gOldSong->pitchMod, gSong->pitchMod, gSound.pitchMod);
        spuSetReverbVoices(gVoiceEffects.reverb);
        spuSetNoiseVoices(gVoiceEffects.noise);
        spuSetPitchModVoices(gVoiceEffects.pitchMod);
        gSoundState.changed &= ~0x100;
    }
    if (r != 0) {
        spuKeyOn(r);
    }
}

/* The voices of these tracks. */
void voicesOfTracks(SoundTrack *track, u32 *out, u32 mask, u32 keep) {
    u32 bit = 1;
    do {
        if (mask & bit) {
            if (track->voice.hw < NVOICES) {
                *out |= 1 << track->voice.hw;
            }
        }
        mask &= ~bit;
        track++;
        bit <<= 1;
    } while (mask != 0);
    *out &= keep;
}

/* Let the notes end whose time is over; sounds and the stream keep their voices. */
void voicesEndNotes(void) {
    u32 acc;
    u32 keep;
    u32 oldNotes;
    u32 noteOff;
    u32 act = gSound.playing | gSound.paused;
    oldNotes = 0;
    acc = 0;
    keep = ~(act | gStreamVoices);
    if (gOldSong != 0) {
        oldNotes = gOldSong->noteOff;
        if (oldNotes & gOldSong->important) {
            voicesOfTracks(gOldSongTracks, &acc, oldNotes & gOldSong->important, keep);
            gOldSong->noteOff &= ~gOldSong->important;
            oldNotes &= ~gOldSong->important;
        }
    }
    noteOff = gSong->noteOff;
    if (noteOff & gSong->important) {
        voicesOfTracks(gSongTracks, &acc, noteOff & gSong->important, keep);
        gSong->noteOff &= ~gSong->important;
        noteOff &= ~gSong->important;
    }
    if (gOldSong != 0 && oldNotes != 0) {
        voicesOfTracks(gOldSongTracks, &acc, oldNotes, keep);
        gOldSong->noteOff = 0;
    }
    if (noteOff != 0) {
        voicesOfTracks(gSongTracks, &acc, noteOff, keep);
        gSong->noteOff = 0;
    }
    acc |= gSound.noteOff;
    gSound.noteOff = 0;
    if (acc != 0) {
        spuKeyOff(acc);
    }
}

/* From masks of tracks (oldMask: of the old song, newMask: of the new one) to one of voices; with `extra` of the sounds. */
void voicesOfSongs(u32 *out, u32 oldMask, u32 newMask, u32 extra) {
    u32 acc;
    u32 keep;
    u32 oldTracks;
    u32 newTracks;
    u32 act = gSound.playing | gSound.paused;
    oldTracks = 0;
    acc = 0;
    keep = ~(act | gStreamVoices);
    if (gOldSong != 0) {
        oldTracks = gOldSong->tracks & oldMask;
        if (oldTracks & gOldSong->important) {
            voicesOfTracks(gOldSongTracks, &acc, oldTracks & gOldSong->important, keep);
            oldTracks &= ~gOldSong->important;
        }
    }
    newTracks = gSong->tracks & newMask;
    if (newTracks & gSong->important) {
        voicesOfTracks(gSongTracks, &acc, newTracks & gSong->important, keep);
        newTracks &= ~gSong->important;
    }
    if (gOldSong != 0 && oldTracks != 0) {
        voicesOfTracks(gOldSongTracks, &acc, oldTracks, keep);
    }
    if (newTracks != 0) {
        voicesOfTracks(gSongTracks, &acc, newTracks, keep);
    }
    acc |= extra;
    *out = acc;
    gSoundState.changed |= 0x100;
}
