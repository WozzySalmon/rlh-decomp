/* anim.h: an actor's animation record and the level's clip registry. */
#ifndef ANIM_H
#define ANIM_H
#include "rlh.h"
#include "maths.h"

/* A model group's number. An enumeration (verified, 2026-12-24: weapon_lob_for_creature and actor_build_model_instance
 * match only with AnimState's `group` as a type of its own, and every other file that uses it or Actor.model still
 * matches; the original's names for the values are gone). */
typedef enum ModelGroupId { MODEL_GROUP_NONE, MODEL_GROUP_LAST = 0x7fffffff } ModelGroupId;

/* The animation record, actor +0xd0: 0x80 bytes, made on the actor's
 * first model change (the port's docs/research/animation-rules.md). Two
 * layers: the lower (whole body) and the upper (spine up, the clips
 * 0x110-0x12c). */
typedef struct AnimState {
    ModelGroupId group;          /* +0x00 model group (verified) */
    void *clump;                 /* +0x04 the model's clump; 0 none (inferred: anim_update) */
    void *instance;              /* +0x08 the model instance; 0 none (inferred: anim_clip_bind) */
    void *interp;                /* +0x0c the interpolator used without an instance (inferred) */
    int clip;                    /* +0x10 lower clip id (verified) */
    int playing;                 /* +0x14 lower clip playing: 0 once done (verified) */
    unsigned int mode;           /* +0x18 the start mode, ANIM_* (verified: anim_clip_bind) */
    unsigned int frame;          /* +0x1c lower frame counter, one step per update (verified) */
    struct ClipRecord *record;   /* +0x20 the clip's record (verified: anim_clip_find fills it) */
    void *root_frame;            /* +0x24 the root frame, for root motion (verified) */
    char pad_28[0x08];           /* +0x28 unused: brings root_pos to a 16-byte boundary (inferred) */
    RwV3d root_pos;              /* +0x30 the root frame's last sampled position (anim_root_sample; verified) */
    char pad_3c[0x04];           /* +0x3c the vector's unused fourth word */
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
    char pad_74[0x0c];           /* +0x74 the record's tail up to its 0x80 bytes (inferred) */
} __attribute__((aligned(8))) AnimState;   /* 8-aligned: the original copies it whole with ld/sd (creature_clip_travel_length and _offset; verified) */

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
    const char *path;            /* +0x00 the animation file, read from disc when there is no memory chunk (verified:
                                  * anim_clip_register) */
    char unknown_04[0x04];       /* +0x04 nothing reads it (verified: by name) */
    int clip;                    /* +0x08 the clip id; 0 none (verified: anim_clip_register) */
    int chunk_offset;            /* +0x0c nonzero: the animation is in the level file, from here (verified:
                                  * level_world_load) */
    int chunk_size;              /* +0x10 the chunk's bytes (verified: level_world_load) */
    char unknown_14[0x08];       /* +0x14 nothing reads it (verified: by name) */
    int group;                   /* +0x1c the model group the clip is for (verified: anim_clip_register,
                                  * model_group_anim_set's argument) */
    unsigned int loop_frame;     /* +0x20 where a looping clip restarts (verified) */
    char unknown_24[0x10];       /* +0x24 nothing reads it (verified: by name) */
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

/* A model group's record: 0xc0 bytes, one per group at 0x3650c0 + group x
 * 0xc0 (the port's animation-rules.md and match-log.md: model_group_load
 * copies the name to its start, builds the axis matrix at +0x80, measures
 * the box and copies the archive record's scale in). The notes counted the
 * group part from 0x365100 (+0x40 here) and the box part from 0x3650e0
 * (+0x20): this is the one definition of the fields (verified: the offsets
 * are those of ModelGroup and ModelBox moved by 0x40 and 0x20; the words
 * they shared are one field each). */
typedef struct ModelRecord {
    char name[0x14];             /* +0x00 the model's name, at most 19 characters (verified: model_group_load) */
    char unknown_14[0x0c];       /* +0x14 only model_tables_init's clear writes it; model_instance_copy skips it
                                  * (verified) */
    RwV3d size;                  /* +0x20 box size (verified: actor_size_from_model) */
    char pad_2c[0x04];           /* +0x2c the vector's unused fourth word */
    RwV3d centre;                /* +0x30 box centre (verified) */
    char pad_3c[0x04];           /* +0x3c the vector's unused fourth word */
    void *clump;                 /* +0x40 the group's loaded clump; 0 when none (verified: automap_explore, automap_open test it) */
    int frame_anims;             /* +0x44 the clump has frame animations (inferred: anim_update) */
    int interp;                  /* +0x48 it has an interpolator (inferred) */
    int multi_morph;             /* +0x4c 1 when the clump has two or more morph targets, else 0 (verified store: model_group_load; no reader found) */
    char unknown_50[0x04];       /* +0x50 model_instance_copy copies it; nothing else reads or writes it (verified: by
                                  * name) */
    int root_motion;             /* +0x54 the root-motion flag (verified: anim_update); the same word actor_joint_world_matrix / _position test as "the joint's world pose is the frame's LTM" (verified branch, role inferred) */
    int keep_loaded;             /* +0x58 nonzero: model_group_free leaves the group loaded; model_group_load stores 0
                                  * and nothing stores another value (verified) */
    int user_count;              /* +0x5c instances alive: anim_model_instance adds 1, model_instance_free takes 1 (verified) */
    int load_bytes;              /* +0x60 the bytes the model's load took from memory layer 9 (verified: model_group_load stores the layer's use after the load minus before) */
    float scale;                 /* +0x64 the group's scale (verified: actor_size_from_model, actor_change_model) */
    char unknown_68[0x0c];       /* +0x68 three floats from the level's model record words 10-12 (model_group_load),
                                  * copied by model_instance_copy; nothing reads them (verified) */
    void *start_record;          /* +0x74 copied into AnimState.record when anim_bind_clip_hierarchy finishes (verified use; meaning open) */
    char pad_78[0x08];           /* +0x78 unused: brings the matrix to a 16-byte boundary; model_instance_copy does not
                                  * copy it (verified) */
    float frame[4][4];           /* +0x80 the model's axis matrix (rows of 4 floats, position row at +0xb0): root motion is turned by its first three rows (verified: anim_update) and actor_joint_world_* multiply the pose by it (verified use) */
} ModelRecord;

extern ModelRecord model_records[] AT(0x3650c0);

/* Two views of the same record for the code that was compiled against them.
 * The game addresses a group's words from 0x365100 (+0x40 in the record)
 * and the box words from 0x3650e0 (+0x20); a field read through the record
 * base builds different address constants, so the files that read these
 * words keep these views (verified: the linked bytes differ otherwise).
 * Each field below is the ModelRecord field at the offset noted; new code
 * should use model_records. */
typedef struct ModelGroup {
    void *clump;                 /* record +0x40 clump */
    int frame_anims;             /* +0x04 = record +0x44 */
    int interp;                  /* +0x08 = record +0x48 */
    int multi_morph;             /* +0x0c = record +0x4c multi_morph */
    char unknown_10[0x04];       /* +0x10 = record +0x50 (verified: offset) */
    int root_motion;             /* +0x14 = record +0x54 root_motion */
    char unknown_18[0x04];       /* +0x18 = record +0x58 keep_loaded (verified: offset) */
    int user_count;              /* +0x1c = record +0x5c */
    int load_bytes;              /* +0x20 = record +0x60 load_bytes */
    float scale;                 /* +0x24 = record +0x64 */
    char unknown_28[0x0c];       /* +0x28 = record +0x68, three floats nothing reads (verified: offset) */
    void *start_record;          /* +0x34 = record +0x74 */
    char unknown_38[0x08];       /* +0x38 = record +0x78, unused (verified: offset) */
    float frame[3][4];           /* +0x40 = record +0x80 frame (its first three rows) */
    float frame_pos[4];          /* +0x70 = record +0xb0, the frame's position row (verified: offset) */
    char pad_80[0x40];           /* +0x80 the next record's start: only the stride matters (verified) */
} ModelGroup;
extern ModelGroup model_groups[] AT(0x365100);

typedef struct ModelBox {
    RwV3d size;                  /* +0x00 = record +0x20 size */
    char pad_0c[0x04];           /* +0x0c the vector's unused fourth word */
    RwV3d centre;                /* +0x10 = record +0x30 centre */
    char pad_1c[0x04];           /* +0x1c the vector's unused fourth word */
    void *clump;                 /* +0x20 = record +0x40 (verified: offset) */
    int frame_anims;             /* +0x24 = record +0x44 */
    int interp;                  /* +0x28 = record +0x48 */
    int multi_morph;             /* +0x2c = record +0x4c */
    char unknown_30[0x04];       /* +0x30 = record +0x50 */
    int use_frame_ltm;           /* +0x34 = record +0x54 root_motion (actor_joint_world_matrix / _position test it; verified branch, role inferred) */
    int keep_loaded;             /* +0x38 = record +0x58 (verified: offset) */
    int user_count;              /* +0x3c = record +0x5c */
    int load_bytes;              /* +0x40 = record +0x60 */
    float scale;                 /* +0x44 = record +0x64 */
    float vector_48[3];          /* +0x48 = record +0x68, three floats nothing reads (verified: offset) */
    void *start_record;          /* +0x54 = record +0x74 */
    char pad_58[0x08];           /* +0x58 = record +0x78, unused */
    float joint_matrix[16];      /* +0x60 = record +0x80 frame (all four rows; position row at +0x90) that actor_joint_world_* multiply the pose by (verified use) */
    char pad_a0[0x20];           /* +0xa0 = the next record's start: only the stride matters (verified) */
} ModelBox;
extern ModelBox model_boxes[] AT(0x3650e0);

/* The instance anim_clip_bind is binding (written there; readers open). */
extern void *anim_bind_instance AT(0x411294);

/* rw_frameanim_for_each_animation's callback that keeps the first
 * animation in *out and stops the walk (verified: its words; written in
 * model_groups_free_all.c). */
void *frameanim_take_first(void *animation, void *flag, void **out) AT_FN(0x1c0ac8);
extern int clip_table_last AT(0x41129c);      /* the last used entry's index, -1 when none (inferred) */

int model_group_anim_set(int group);   /* 0x19a918 */
void anim_clip_statics_init(void);   /* 0x19dee0: the counting loop of a 600-object array constructor whose body is empty (inferred) */
void *anim_compress_keys(void *animation);   /* 0x1d2ff0: a compressed copy of an RtAnim animation (inferred) */
/* The animation record pool: anim_pool_count records of 0x80 bytes (an
 * AnimState each); a record is free while its +0x70 word is 0
 * (verified: anim_pool_alloc). */
extern AnimState anim_pool[] AT(0x41f7a0);
extern int anim_pool_count AT(0x4101a4);
/* The three animation names anim_clip_special_rate chooses from: pointers to
 * the strings "Open" (0x410178), "Idle" (0x410188) and "default" (0x410198)
 * (verified: the words in the image). The frame animation they name is
 * started by name in anim_bind_clip_hierarchy. */
extern const char *anim_name_clip_104 AT(0x410180);   /* for clip 0x68: "Open" */
extern const char *anim_name_clip_1 AT(0x410190);     /* for clip 1: "Idle" */
extern const char *anim_name_default AT(0x4101a0);    /* for any other clip: "default" */
/* The export's name says "rate" but it returns the frame animation's name
 * (verified: anim_bind_clip_hierarchy passes the result as the name to
 * rw_frameanim_start_named; the export name is kept). */
const char *anim_clip_special_rate(int clip);              /* 0x19a7d0 */
/* The hierarchy-record table: 128 records of 5 words (0x434ba0). */
extern int anim_hierarchy_records[128][5] AT(0x434ba0);
void *anim_clip_find(int group, int clip, ClipRecord **record);   /* 0x19abc0 */

AnimState *anim_pool_alloc(void);                         /* 0x19a800 */
float anim_clip_length(AnimState *anim);                  /* 0x19deb8: the playing clip's length in seconds, 0 with none (verified: definition reads interp +8 -> clip +0xc) */
void model_instance_free(AnimState *anim);                /* 0x1c1ce0 */
void *anim_model_instance(AnimState *anim, int model, unsigned int class_flags);   /* 0x1c1a48: args inferred */
void anim_init_record(AnimState *anim, RwV3d *start);     /* 0x19dba0: args inferred */
void *model_instance_bounds(AnimState *anim, void *out, void *clump, unsigned int class_flags);   /* 0x1c1b80: builds the model instance of a clump into the record (and measures its box into *out; args from actor_build_model_instance, roles inferred); returns the instance (stored at AnimState.clump) */
void anim_set_root_matrix(AnimState *anim, RwMatrix *m);  /* 0x19d880 */
void anim_set_clip(AnimState *anim, int clip, int mode);
void anim_advance(AnimState *anim, float dt, int flag, float upper_dt);   /* 0x19d8d8 (parameter order verified: anim_update sets its registers in this order) */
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
void *anim_upper_end_cb(void *obj, void *frame, AnimState *anim, float time);   /* 0x19c4a0: the upper track's end-of-clip callback; returns obj */
void anim_upper_reset(AnimState *anim);        /* 0x19b5c8 */
void anim_upper_start(AnimState *anim);           /* 0x19c170 */
void anim_upper_update(AnimState *anim);
void anim_upper_weight(AnimState *anim);
void clip_table_clear(void);                  /* 0x19b8f8 */
void clip_table_trim(void);                   /* 0x19bd60: recomputes clip_table_last */
void clip_table_free_group(int group);        /* 0x19bda0: frees the registry entries of the model group's animation set */

/* The actor's clip counters (Actor.anim; verified: the definitions). Actor is
 * only named here, since actor.h includes this header. */
struct Actor;
int actor_clip_frame(struct Actor *actor);                 /* 0x192110: the lower clip's frame counter */
int actor_upper_clip_frame(struct Actor *actor);           /* 0x192120: the upper clip's frame counter */
int actor_clip_on_event_frame(struct Actor *actor);        /* 0x192140: 1 when the lower clip is playing and on its record's event frame */
int anim_clip_lookup(int clip, int group);                 /* 0x19de48: whether the level registered `clip` for the group's animation set */
void *anim_find_frame_by_id(AnimState *anim, int id);      /* 0x19cf88: a joint's frame (a model frame) of the animation's clump, 0 none (verified use) */
void frame_world_position(void *frame, RwV3d *out);        /* 0x1cfcb0: the world position of a RenderWare frame (verified: definition) */
void anim_reset_skins(void *clump);                         /* 0x19dc80 (argument: the animation's clump, as bfg_glow passes it; role inferred) */
void *anim_reset_skin_cb(void *atomic, void *data);          /* 0x19dc08: anim_reset_skins' RpClumpForAllAtomics callback: the atomic while it has no skin, else 0 (verified from the words; data unused) */

#endif
