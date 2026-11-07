/* anim.h: an actor's animation record and the level's clip registry. */
#ifndef ANIM_H
#define ANIM_H
#include "rlh.h"
#include "maths.h"

/* The animation record, actor +0xd0: 0x80 bytes, made on the actor's
 * first model change (the port's docs/research/animation-rules.md). Two
 * layers: the lower (whole body) and the upper (spine up, the clips
 * 0x110-0x12c). */
typedef struct AnimState {
    int group;                   /* +0x00 model group (verified) */
    void *clump;                 /* +0x04 the model's clump; 0 none (inferred: anim_update) */
    void *instance;              /* +0x08 the model instance; 0 none (inferred: anim_clip_bind) */
    void *interp;                /* +0x0c the interpolator used without an instance (inferred) */
    int clip;                    /* +0x10 lower clip id (verified) */
    int playing;                 /* +0x14 lower clip playing: 0 once done (verified) */
    unsigned int mode;           /* +0x18 the start mode, ANIM_* (verified: anim_clip_bind) */
    unsigned int frame;          /* +0x1c lower frame counter, one step per update (verified) */
    struct ClipRecord *record;   /* +0x20 the clip's record (verified: anim_clip_find fills it) */
    void *root_frame;            /* +0x24 the root frame, for root motion (verified) */
    char unknown_28[0x08];
    RwV3d root_pos;              /* +0x30 the root frame's last sampled position (anim_root_sample; verified) */
    char unknown_3c[0x04];
    float blend_weight;          /* +0x40 move_blend's weight t (verified store; meaning inferred) */
    int blend_arg;               /* +0x44 move_blend's integer argument (verified store; meaning open) */
    float rate;                  /* +0x48 time-step scale, 1.0 by default (verified) */
    float root_scale;            /* +0x4c root-motion scale (verified) */
    int upper_clip;              /* +0x50 (verified) */
    int upper_playing;           /* +0x54 (verified) */
    unsigned int upper_mode;     /* +0x58 (verified) */
    unsigned int upper_frame;    /* +0x5c (verified) */
    void *upper_record;          /* +0x60 the upper clip's record (verified) */
    int state;                   /* +0x64 (rlh_trace's `state`; meaning open) */
    int fire_mode;               /* +0x68 set to 3 by player_aim_input when the upper machine starts firing (verified use; meaning open) */
    float upper_weight;          /* +0x6c the upper layer's blend weight, 0..1 (anim_upper_weight writes, anim_upper_blend reads; verified) */
    int has_model_flag;          /* +0x70 set to 1 when actor_change_model makes the record (verified; meaning open) */
    char unknown_74[0x0c];
} AnimState;

/* Start modes (+0x18), as anim_clip_bind reads them (verified for what
 * each does to the start time; names inferred). */
#define ANIM_LOOP_FLAG      0x001   /* anim_update reports flag 4 (meaning open) */
#define ANIM_FRAME_LIMIT    0x002   /* frame animations: don't step past the end (inferred) */
#define ANIM_FROM_END       0x004   /* start at the clip's end; also: count frames down */
#define ANIM_CROSSFADE      0x010   /* blend from the playing clip */
#define ANIM_CROSSFADE_BIND 0x020
#define ANIM_FROM_LOOP      0x040   /* start at the record's loop frame */
#define ANIM_UPPER          0x080
#define ANIM_BOUND          0x200   /* cleared on every bind (meaning open) */
#define ANIM_FROM_FRAME     0x400   /* start at the frame counter */
#define ANIM_FROM_LAST      0x800   /* start one frame before the end */
#define ANIM_STOP_AT_LOOP  0x1000   /* end when the counter reaches the loop frame (verified) */
#define ANIM_UPPER_BLEND   0x110    /* upper_mode: an upper layer is on (inferred) */

#define FRAME_TIME (1.0f / 30.0f)   /* a frame, seconds (verified: 0x3d088889) */

/* A clip's record (0x3c bytes; the port's animation-rules.md). */
typedef struct ClipRecord {
    char unknown_00[0x20];
    unsigned int loop_frame;     /* +0x20 where a looping clip restarts (verified) */
    char unknown_24[0x10];
    unsigned int event_frame;    /* +0x34 the frame the clip's event fires on (actor_clip_on_event_frame compares the frame with it; verified use) */
    void *track;                 /* +0x38 the clip's sound/event track (sound_track_frame's argument; verified) */
} ClipRecord;

/* The clip registry, filled per level by anim_clip_register: up to 512
 * entries (verified). */
typedef struct ClipEntry {
    void *animation;             /* +0x00 */
    int key;                     /* +0x04 set + clip x 0x10000 (verified) */
    int size;                    /* +0x08 */
    void *memory;                /* +0x0c */
    void *record;                /* +0x10 the clip's 0x3c-byte record */
} ClipEntry;

extern ClipEntry anim_clip_registry[512] AT(0x4323a0);

/* A model group's record: 0xc0 bytes (the port's animation-rules.md,
 * "the 0xc0-byte record at 0x365100 + group x 0xc0"). */
typedef struct ModelGroup {
    void *clump;                 /* +0x00 the group's loaded clump; 0 when none (verified: automap_explore, automap_open test it) */
    int frame_anims;             /* +0x04 the clump has frame animations (inferred: anim_update) */
    int interp;                  /* +0x08 it has an interpolator (inferred) */
    char unknown_0c[0x08];
    int root_motion;             /* +0x14 the root-motion flag (verified) */
    char unknown_18[0x04];
    int user_count;              /* +0x1c instances alive: anim_model_instance adds 1, model_instance_free takes 1 (verified) */
    char unknown_20[0x04];
    float scale;                 /* +0x24 (verified) */
    char unknown_28[0x0c];
    void *start_record;          /* +0x34 copied into AnimState.record when anim_bind_clip_hierarchy finishes (verified use; meaning open) */
    char unknown_38[0x08];
    float frame[3][4];           /* +0x40 the model frame's rows: root motion is turned by it (verified) */
    char unknown_70[0x50];
} ModelGroup;

extern ModelGroup model_groups[] AT(0x365100);

/* The box part of a model group's record, indexed by group: the same
 * 0xc0 stride, but starting 0x20 before model_groups' records (verified:
 * actor_size_from_model reads 0x3650e0 + group x 0xc0, and +0x44 there is
 * ModelGroup.scale). */
typedef struct ModelBox {
    RwV3d size;                  /* +0x00 box size (verified) */
    char unknown_0c[0x04];
    RwV3d centre;                /* +0x10 box centre (verified) */
    char unknown_1c[0x04];
    char unknown_20[0x14];
    int use_frame_ltm;           /* +0x34 nonzero: the joint's world pose is the frame's LTM (actor_joint_world_matrix / _position; verified branch, role inferred) */
    char unknown_38[0x0c];
    float scale;                 /* +0x44 the group's scale (verified: the same word as ModelGroup.scale) */
    char unknown_48[0x18];
    float joint_matrix[16];      /* +0x60 the model's 4x4 (rows of 4 floats, position row at +0x90) that actor_joint_world_* multiply the pose by (verified use) */
    char unknown_a0[0x20];
} ModelBox;
extern ModelBox model_boxes[] AT(0x3650e0);

/* The instance anim_clip_bind is binding (written there; readers open). */
extern void *anim_bind_instance AT(0x411294);

/* rw_frameanim_for_each_animation's callback that keeps the first
 * animation and stops the walk (verified: its two instructions). */
extern char frameanim_take_first[] AT(0x1c0ac8);
extern int clip_table_last;      /* the last used entry's index, -1 when none (inferred) */

int model_group_anim_set(int group);   /* 0x19a918 */
/* The animation record pool: anim_pool_count records of 0x80 bytes (an
 * AnimState each); a record is free while its +0x70 word is 0
 * (verified: anim_pool_alloc). */
extern AnimState anim_pool[] AT(0x41f7a0);
extern int anim_pool_count AT(0x4101a4);
/* anim_clip_special_rate's three stored words (read as ints; the caller
 * passes them on as a rate argument; values are floats' bits, inferred). */
extern int anim_rate_clip_104 AT(0x410180);   /* for clip 0x68 */
extern int anim_rate_clip_1 AT(0x410190);     /* for clip 1 */
extern int anim_rate_default AT(0x4101a0);    /* for any other clip */
int anim_clip_special_rate(int clip);                      /* 0x19a7d0 */
/* The hierarchy-record table: 128 records of 5 words (0x434ba0). */
extern int anim_hierarchy_records[128][5] AT(0x434ba0);
void *RpSkinGeometryGetSkin(void *geometry);               /* 0x1f2d88 */
void *anim_clip_find(int group, int clip, ClipRecord **record);   /* 0x19abc0 */

AnimState *anim_pool_alloc(void);                         /* 0x19a800 */
float anim_clip_length(AnimState *anim);                  /* 0x19deb8: the playing clip's length in seconds, 0 with none (verified: definition reads interp +8 -> clip +0xc) */
void model_instance_free(AnimState *anim);                /* 0x1c1ce0 */
void *anim_model_instance(AnimState *anim, int model, unsigned int class_flags);   /* 0x1c1a48: args inferred */
void anim_init_record(AnimState *anim, RwV3d *start);     /* 0x19dba0: args inferred */
void anim_set_root_matrix(AnimState *anim, RwMatrix *m);  /* 0x19d880 */
void anim_set_clip(AnimState *anim, int clip, int mode);
void anim_advance(AnimState *anim, int a1, float dt, float upper_dt);
void anim_bind_clip_hierarchy(AnimState *anim);   /* 0x19cc70 */
void anim_clip_start(AnimState *anim, const char *name);                                   /* 0x19ced0 */
void anim_crossfade_bind(AnimState *anim);
void anim_crossfade_start(AnimState *anim);
void anim_crossfade_weight(AnimState *anim);
void *anim_find_skin_cb(void *atomic, void **out);   /* 0x19b970 */
void *anim_find_upper_cb(void *atomic, void **out);   /* 0x19b058 */
void anim_free_hierarchy(AnimState *anim);   /* 0x19bd28 */
void anim_key_quat_read(float *out, char *anim, int index);      /* 0x1d1f58 */
void anim_key_quat_write(float *in, char *anim, int index);      /* 0x1d1fd8 */
int anim_locomotion_rates(AnimState *anim);   /* 0x19b7e0 */
void anim_rebind_if_pending(AnimState *anim);
int anim_setup_callbacks(AnimState *anim);               /* 0x19cbc0 */
void anim_update(AnimState *anim, RwV3d *moved, unsigned char *report);   /* 0x1c0ad8 */
void anim_upper_bind(AnimState *anim);         /* 0x19b250 */
void anim_upper_end_cb(void);                         /* 0x19c4a0 */
void anim_upper_reset(AnimState *anim);        /* 0x19b5c8 */
void anim_upper_start(AnimState *anim);           /* 0x19c170 */
void anim_upper_update(AnimState *anim);
void anim_upper_weight(AnimState *anim);

#endif
