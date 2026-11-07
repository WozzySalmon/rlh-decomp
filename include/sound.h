/* sound.h: the clip sound tracks anim_tick plays. */
#ifndef SOUND_H
#define SOUND_H
#include "rlh.h"
#include "maths.h"

/* A sound record (the same format as a clip's event track, the port's
 * docs/research/sound-camera-rules.md item 1); only what anim_tick reads. */
typedef struct SoundRecord {
    char unknown_00[0x08];
    int id;                      /* +0x08 the sound id oneshot_prefetch matches (verified) */
    char unknown_0c[0x14];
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

/* The one-shot sounds prefetched into 8 slots (oneshot_prefetch;
 * verified), and the record list they are looked up in. */
extern int oneshot_handles[8] AT(0x341840);
extern SoundRecord *sound_records AT(0x4109b8);      /* sound_record_count of them, 0x3c bytes each (verified) */
extern int sound_record_count AT(0x4109ec);
int sound_handle_status(int handle);                 /* 0x160ae0: nonzero while the handle is valid (inferred) */
void sound_handle_stop(int handle);                  /* 0x1604c8 */
void sound_handle_start(int handle);                 /* 0x160428 */
int sound_descriptor_volume(void *descriptor, int volume);   /* 0x15fca0: a handle for the track descriptor (inferred) */
void sound_track_frame(void *owner, RwV3d *pos, int sound, void *track, int frame, int flag, float volume);
void clip_event_sound(int sound, int id, float volume);   /* volume scaled (f12, verified) */
int sound_slot_count(int slot);
void sound_duck_release(int slot);
/* The next serial of a queued track; actor_play_sound stamps SoundTrack.sound with it (verified). */
extern int sound_serial AT(0x410108);
int sound_descriptor_priority(void *track);          /* 0x155fe8: the channel group of a track (inferred) */
void sound_duck_apply(int slot);                      /* 0x156008: ducks the group's other sounds from a track's start (inferred) */
/* 0x155e28: stops the sounds of `owner` (a track serial) whose category is
 * `category` (0x265 matches any), fading over `seconds` (x 1000 ms; verified). */
void sound_stop_matching(int owner, int category, float seconds);
int sound_actor_playing(int sound);
void voice_over_tick(void);
void sound_reap_finished(void);

/* The sound listener's matrix, built by sound_listener_from_camera from
 * the camera: the eye, then the camera matrix's first two rows, then the
 * third negated (verified: 0x1adb98). The fourth word of each row is
 * copied as it stands, whatever camera_rotation left there. */
typedef struct SoundListener {
    RwV3d eye; float eye_w;          /* +0x00 the camera's eye, w = 1.0 */
    RwV3d row0; unsigned int row0_w; /* +0x10 camera_rotation's row 0 */
    RwV3d row1; unsigned int row1_w; /* +0x20 its row 1 */
    RwV3d row2_negated; unsigned int row2_w;   /* +0x30 its row 2 negated; w as it stands */
} SoundListener;

void sound_listener_from_camera(void *camera, SoundListener *out);   /* 0x1adb98: nothing when camera is 0 */
void camera_rotation(void *camera, RwMatrix *out);                   /* 0x1a0538: writes the camera's three rows, leaving the fourth words of rows 0 to 2 unwritten (verified) */
void camera_eye_position(RwV3d *out, void *camera);                  /* 0x1a0588 */
int sound_owner_present(void *owner);                                /* 0x1adb90 */

#endif
