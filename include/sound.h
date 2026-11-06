/* sound.h: the clip sound tracks anim_tick plays. */
#ifndef SOUND_H
#define SOUND_H
#include "rlh.h"

/* A sound record (the same format as a clip's event track, the port's
 * docs/research/sound-camera-rules.md item 1); only what anim_tick reads. */
typedef struct SoundRecord {
    char unknown_00[0x20];
    unsigned short loop_frame;   /* +0x20 (read as a halfword; verified) */
    char unknown_22[0x12];
    unsigned int last_frame;     /* +0x34 the track loops after this frame; 1: plays while the sound does (inferred) */
    void *track;                 /* +0x38 the event track */
} SoundRecord;

/* A playing sound track: 0x40 bytes (verified: anim_tick's stride). */
typedef struct SoundTrack {
    SoundRecord *record;         /* +0x00 */
    void *owner;                 /* +0x04 */
    char unknown_08[0x08];       /* not moved when an entry is removed (verified) */
    RwV3d pos;                   /* +0x10 */
    char unknown_1c[0x04];       /* not moved (verified) */
    int sound;                   /* +0x20 the sound (clip_event_sound's id) */
    unsigned short slot;         /* +0x24 channel group */
    unsigned short frame;        /* +0x26 */
    float volume_change;         /* +0x28 pending; applied once, then 0 */
    float volume;                /* +0x2c */
    unsigned int flags;          /* +0x30 bit 0 moved with the entry, the rest kept (verified) */
    char unknown_34[0x0c];
} SoundTrack;

extern SoundTrack sound_tracks[] AT(0x333230);
extern int sound_track_count AT(0x410114);

void sound_track_frame(void *owner, RwV3d *pos, int sound, void *track, int frame, int flag, float volume);
void clip_event_sound(int sound, int id, float volume);   /* volume scaled (f12, verified) */
int sound_slot_count(int slot);
void sound_duck_release(int slot);
int sound_actor_playing(int sound);
void voice_over_tick(void);
void sound_reap_finished(void);

#endif
