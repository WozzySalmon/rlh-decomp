/* effect.h: the particle-effect system (src/effect_*, emitter_*) and the
 * effect-zone entity (kind 66, src/spawn_closest2_*). Addresses and
 * offsets from the disassembly (verified); meanings from the port's
 * particles.rs and effect_zone.rs (inferred) unless marked. */
#ifndef EFFECT_H
#define EFFECT_H
#include "rlh.h"
#include "maths.h"
#include "actor.h"
#include "path.h"
#include "renderware.h"

/* One part of an effect: an emitter with the particle it throws (8 bytes,
 * effect definition +0x24; verified: effect_create). */
typedef struct EffectPart {
    int particle;                /* +0x00 index into the particle definitions (verified) */
    int emitter;                 /* +0x04 index into the emitter definitions (verified) */
} EffectPart;

/* An effect definition: 44 bytes, sorted by name (verified: effect_find). */
typedef struct EffectDef {
    char name[32];               /* +0x00 compared by effect_name_compare (verified) */
    int part_count;              /* +0x20 (verified) */
    EffectPart *parts;           /* +0x24 (verified) */
    unsigned int flags;          /* +0x28 bit 0 is copied into the instance's flags (verified); meaning open */
} EffectDef;

/* A keyframe curve: a count and the keys (8 bytes for curve_scalar: time, value; 12 for curve_range: time, a, b; 16 for curve_vector: x, y, z, time). The keys are sorted by time (verified: the three lookups). */
typedef struct Curve {
    int count;                   /* +0x00 (verified) */
    float *keys;                 /* +0x04 (verified) */
} Curve;

/* An emitter definition: 0xac bytes (verified: effect_emitter_def_by_index). */
typedef struct EmitterDef {
    char name[0x20];             /* +0x00 the emitter's name in the pack; no game code reads it (inferred: the port's
                                  * mpps.rs reads it, and the disc's packs hold names) */
    float offset[3];             /* +0x20 the emitter's place in the effect's frame (verified: emitter_spawn) */
    Curve velocity;              /* +0x2c the particles' velocity over the run's life (verified: emitter_spawn) */
    float velocity_jitter[3];    /* +0x34..+0x3c each velocity axis jittered this far either way (verified: emitter_spawn) */
    Curve velocity_spread;       /* +0x40 the same random value added to all three velocity axes (verified: emitter_spawn) */
    float box_min[3];            /* +0x48 the spawn box's first corner; with flags bit 0, +0x48 and +0x54 are a sphere's two radii (verified: emitter_spawn) */
    float box_max[3];            /* +0x54 the other corner (verified: emitter_spawn) */
    Curve rate;                  /* +0x60 particles a second (verified: emitter_spawn) */
    float base;                  /* +0x68 first timer value, plus a random share of range (verified) */
    float range;                 /* +0x6c (verified) */
    Curve lifetime;              /* +0x70 a particle's lifetime (verified: emitter_spawn) */
    Curve start_size;            /* +0x78 a particle's start size (verified: emitter_spawn) */
    Curve spin;                  /* +0x80 a particle's spin, in degrees (verified: emitter_spawn) */
    Curve unused_scalar_curve;   /* +0x88 relocated by mpps_load as a scalar curve; nothing else reads it (verified) */
    Curve unused_vector_curve;   /* +0x90 relocated as a vector curve; nothing else reads it (verified) */
    char unknown_98[0x10];       /* +0x98 nothing in the game's code reads it */
    unsigned int flags;          /* +0xa8 bit 0: particles start on a sphere rather than in the box; bit 1: the emitter starts over when its timer runs out, rather than ending (verified: effect_update, emitter_spawn) */
} EmitterDef;

float curve_scalar(Curve *curve, float t);                   /* 0x17de60: the value at t, interpolated between the two keys around it */
float curve_range(Curve *curve, float t);                    /* 0x17def8: a random value between the two interpolated values (VU0's R register) */
void curve_vector(Curve *curve, float t, float *out);        /* 0x17dfe8: out[0..2] interpolated */

/* A particle definition: 0x60 bytes (verified: effect_particle_def_by_index). */
typedef struct ParticleDef {
    char name[0x20];             /* +0x00 the particle's name in the pack; no game code reads it (inferred: the port's
                                  * mpps.rs) */
    float gravity;               /* +0x20 y acceleration is -gravity x 4.9 (verified: particle_step; role inferred) */
    float drag;                  /* +0x24 the drag factor: particle_step loads it into its VU vector's second word (vf1.y), and the size factor (flags bits 3-4) times it scales the velocity (verified use; role inferred from the port's mpps.rs) */
    float frame_rate;            /* +0x28 frames a second, scaled by the particle's age (verified use) */
    float angle_min;             /* +0x2c the base rotation is a random value from here up to angle_max, in degrees (verified: emitter_spawn) */
    float angle_max;             /* +0x30 (verified: emitter_spawn) */
    Curve size_curve;            /* +0x34 the size over the particle's life (count +0x34, keys +0x38; verified) */
    Curve rotation_curve;        /* +0x3c scalar curve over the life that scales the particle's rotation (verified use in particle_upload; role inferred) */
    Curve alpha_curve;           /* +0x44 scalar curve of the particle's fourth colour value (verified use; role inferred) */
    Curve colour_curve;          /* +0x4c vector curve of its colour (verified use; role inferred) */
    unsigned int flags;          /* +0x54 bits 10-11 (0xc00) pick the packet's second kind (particle_upload; verified), bits 1-2 drag by speed (1: |v|, 2/3: |v|^2), bits 3-4 the size factor (1: x size, 2: x size^2), bit 5 the frame follows the life (verified: particle_step; meanings inferred) */
    int frame_set_count;         /* +0x58 how many FrameSets frame_sets holds (verified: mpps_load relocates each one's texture list; role inferred) */
    struct FrameSet *frame_sets; /* +0x5c the flipbooks: FrameSets of 8 bytes, a pack offset until mpps_load relocates it (verified use) */
} ParticleDef;

/* An emitter running in an effect: 0x20 bytes from the free list (verified). */
typedef struct EmitterRun {
    EmitterDef *def;             /* +0x00 (verified) */
    ParticleDef *particle;       /* +0x04 (verified) */
    float timer_a;               /* +0x08 both set to base + a random share of range (verified) */
    float timer_b;               /* +0x0c (verified) */
    int zero;                    /* +0x10 cleared at start (verified); role open */
    struct EmitterRun *next;     /* +0x14 next in the instance's list or in the free list (verified) */
    char unknown_18[0x08];       /* +0x18 nothing touches it; the pool's records are 0x20 bytes (verified:
                                  * effects_init_pools) */
} EmitterRun;

/* A live particle: only the link is known (verified: effect_stop). */
/* A texture record of the effect system: 20 bytes, one from the pack's texture table. */
typedef struct EffectTexture {
    int raster;                  /* +0x00 the pack's pixel offset until mpps_load stores the raster there; what RwRenderStateSet(1, ...) binds after that (verified: mpps_load, effects_draw_particles) */
    int width;                   /* +0x04 pixels (verified: mpps_load's RwImageCreate and stride) */
    int height;                  /* +0x08 (verified: the same) */
    int depth;                   /* +0x0c bits a pixel; 8 means indices after a 0x400-byte palette (verified: mpps_load) */
    unsigned int used : 1;       /* +0x10 bit 0: used by a visible particle this frame (verified); a one-bit field
                                    (inferred: as a bit-field the stores to it may alias the table's pointer, so
                                    GCC reloads effect_system.textures after them as the original does) */
    unsigned int flags_rest : 31; /* +0x10 bits 1..31: unknown, never seen used */
} EffectTexture;

typedef struct FrameSet {
    int count;                   /* +0x00 the number of frames (verified: particle_step) */
    int *textures;               /* +0x04 per frame, an index into the texture table (EffectSystem.textures; verified: effect_depth_sort) */
} FrameSet;
typedef struct Particle {
    RwV3d position;              /* +0x00 (verified) */
    float life;                  /* +0x0c seconds left; 0 = ended (verified: particle_step) */
    RwV3d velocity;              /* +0x10 (verified) */
    float life_total;            /* +0x1c (verified) */
    float view_position[3];      /* +0x20 the position in view or world space, written by effect_depth_sort (verified) */
    int frame_offset;            /* +0x2c (verified: particle_step; role inferred) */
    int frame;                   /* +0x30 the current frame (verified) */
    float base_size;             /* +0x34 (verified) */
    float size;                  /* +0x38 base_size x the size curve at the age, not below 0 (verified) */
    float rotation_scale;        /* +0x3c times the rotation curve; the rotation is that plus rotation_base, in degrees (verified use in particle_upload; role inferred) */
    float rotation_base;         /* +0x40 */
    ParticleDef *def;            /* +0x44 (verified) */
    FrameSet *frames;            /* +0x48 (verified) */
    struct Particle *next;       /* +0x4c next in the instance's particle list (verified) */
    struct Particle **prev_link; /* +0x50 the pointer that points at this one (verified: particle_free) */
    /* +0x54 three one-bit flags. The original reads and writes them as bits 32-34 of a 64-bit load or store of
     * +0x50 (ld/sd; verified: particle_upload, emitter_spawn). GCC does that for unsigned int bit-fields in an
     * 8-byte-aligned record, so the record is aligned(8) below (verified: the match of particle_upload). */
    unsigned int flip_u : 1;     /* set at random when the definition's flag 0x100 is set (verified: emitter_spawn);
                                  * with flip_v, the packet's fourth position word (particle_upload). U flip: inferred */
    unsigned int flip_v : 1;     /* the same for flag 0x200 (verified). V flip: inferred */
    unsigned int spin_negative : 1;   /* the same for flag 0x80; when set, rotation_scale is negated (verified) */
    char pad_58[0x08];           /* +0x58 rounds the record to 0x60 bytes; only particle_alloc's clearing writes it
                                  * (verified) */
} __attribute__((aligned(8))) Particle;   /* 8-aligned: see +0x54 */

#define EFFECT_PREV_VALID 2      /* flags: prev_pos holds a position (verified: effect_set_matrix) */
#define EFFECT_NO_SECTION 4      /* flags: made with section -1 (verified: effect_create) */
#define EFFECT_IN_FRAME 1        /* flags: the particles stay in the effect's frame, so the instance's matrix and scale are not applied to their places (verified: effect_create copies the effect's bit 0, emitter_spawn branches on it) */

/* A live effect: 0x70 bytes in the instance table. A handle is the
 * generation in the high half and the table index in the low (verified). */
typedef struct EffectInstance {
    float matrix[16];            /* +0x00 4x4, identity at creation (verified) */
    float prev_pos[4];           /* +0x40 the position of the update before (verified) */
    float scale;                 /* +0x50 1.0 at creation (verified) */
    EmitterRun *emitters;        /* +0x54 (verified) */
    Particle *particles;         /* +0x58 (verified) */
    struct EffectInstance *next; /* +0x5c next in the active list, or in the free list (verified) */
    struct EffectInstance *prev; /* +0x60 (verified) */
    struct EffectInstance *sort_next;   /* +0x64 the other chain effect_depth_sort can walk (verified use; role open) */
    int section;                 /* +0x68 the world section it is in, kept as a hint (verified) */
    unsigned short generation;   /* +0x6c 1 to 0x7fff, 0 when free (verified) */
    unsigned short flags;        /* +0x6e EFFECT_* (verified) */
} EffectInstance;

/* A visible particle with its depth: what effect_depth_sort collects (8 bytes; verified). */
typedef struct DepthEntry {
    float depth;
    Particle *particle;
} DepthEntry;

/* The system's tables and lists, at 0x313038 (verified offsets). */
typedef struct EffectSystem {
    int particle_def_count;      /* +0x00 */
    int emitter_def_count;       /* +0x04 */
    int effect_count;            /* +0x08 */
    int texture_count;           /* +0x0c the number of records in `textures` (verified: effects_draw_particles) */
    ParticleDef *particle_defs;  /* +0x10 */
    EmitterDef *emitter_defs;    /* +0x14 */
    EffectDef *effects;          /* +0x18 sorted by name */
    EffectTexture *textures;     /* +0x1c table (verified: effect_depth_sort) */
    int particle_count;          /* +0x20 the size of the particle pool (verified: particle_alloc) */
    unsigned int emitter_count;  /* +0x24 the size of the emitter pool, 0x20 bytes each (verified: effects_init_pools, effects_shutdown) */
    unsigned int instance_count; /* +0x28 */
    void *mpps_data;             /* +0x2c the loaded mpps pack's copy (mem_alloc_tracked), which the definition tables point into; freed by effects_unload_assets (verified: mpps_load) */
    Particle *particle_pool;     /* +0x30 (verified) */
    EmitterRun *emitter_pool;    /* +0x34 the emitter pool (verified: effects_init_pools, effects_shutdown) */
    EffectInstance *instances;   /* +0x38 */
    Particle *particle_free;     /* +0x3c free list (verified) */
    EmitterRun *emitter_free;    /* +0x40 free list */
    EffectInstance *instance_free; /* +0x44 free list */
    struct DepthEntry *sorted;   /* +0x48 effect_depth_sort writes (depth, particle) pairs here (verified) */
    EffectInstance *active;      /* +0x4c head of the active list (newest first) */
} EffectSystem;
extern EffectSystem effect_system AT(0x313038);
/* The next generation stamp (1 to 0x7fff; verified: effect_instance_alloc). */
extern int effect_generation AT(0x410010);
extern int effect_solo_emitter AT(0x410028);    /* an emitter definition index; when not negative only emitters of that definition spawn particles (effect_update; verified use, role inferred) */
extern int particle_random_seed AT(0x410004);   /* the pseudo-random seed particle_alloc steps (verified) */
extern float particle_live AT(0x410014);        /* particle_free subtracts 1.0 from it (verified; the matching add is elsewhere) */
extern int particle_velocity_swap AT(0x410024); /* 1, 2 or 3 swaps two of a particle's velocity axes when it spawns, 0 leaves them (verified: emitter_spawn); role open */

EffectDef *effect_find(const char *name);                    /* 0x17ef80 */
int effect_name_compare(const char *a, const char *b);       /* 0x17de20 */
EffectInstance *effect_instance_alloc(void);                 /* 0x17f088 */
void effect_instance_free(EffectInstance *instance);         /* 0x17f100 */
EmitterDef *effect_emitter_def_by_index(int index);          /* 0x17e458 */
ParticleDef *effect_particle_def_by_index(int index);        /* 0x17e0c0 */
EmitterRun *emitter_run_init(void);                          /* 0x17e490 */
void emitter_free(EmitterRun *run);                          /* 0x17e4e0 */
void particle_free(Particle *particle);                      /* 0x17e1c0 */
Particle *particle_alloc(void);                              /* 0x17e0f8 */
void particle_step(Particle *particle, float step);          /* 0x17e208 */
int effect_depth_sort(float threshold, EffectInstance *first, RwMatrix *camera, long walk_other);   /* 0x17d468: counts the particles at or past the depth; returns the count */
int effect_create(const char *name, int section);            /* 0x17d610: a handle, 0 on failure */
int effect_handle_from_ptr(EffectInstance *instance);        /* 0x17cb68 */
EffectInstance *effect_ptr_from_handle(int handle);          /* 0x17cbc0 */
int effect_set_matrix(int handle, RwMatrix *matrix);         /* 0x17d910: 0, or 2 for a dead handle */
int effect_set_scale(int handle, float scale);               /* 0x17dae0: 0, or 2 for a dead handle */
void effect_stop(int handle, int particles_too);   /* 0x17d840 */
int effect_zone_test(Actor *zone, Actor *player);            /* 0x17c700 */
/* effect_start 0x17c480 is declared in effect_start.h. */
#include "effect_start.h"

/* The effect-zone entity's data, from actor +0x168 (the port's
 * effect_zone.rs: the words are numbered from 0). */
typedef struct EffectZoneData {
    char unknown_00[0x04];       /* +0x00 word 0; the zone's code does not read it (verified: effect_zone_test,
                                  * spawn_closest2_*) */
    int section;                 /* +0x04 word 1: saved by spawn_closest2_serialize; also what effect_start reads (actor +0x16c) (verified) */
    char unknown_08[0x0c];       /* +0x08 words 2 to 4; the zone's code does not read them (verified, as +0x00) */
    int flag_a;                  /* +0x14 word 5: a trigger flag that must be set for the zone to run, 255 none
                                  * (verified: effect_zone_test) */
    int flag_b;                  /* +0x18 word 6: the second trigger flag, 255 none; tested only when word 5 is not 255
                                  * (verified: effect_zone_test) */
    int flag_set;                /* +0x1c word 7: set when the effect starts (verified) */
    char unknown_20[0x04];       /* +0x20 word 8; the zone's code does not read it (verified, as +0x00) */
    int flag_clear;              /* +0x24 word 9: cleared when the effect starts (verified) */
    float distance;              /* +0x28 word 10: the player must be within this; 0 none (verified) */
    char unknown_2c[0x0c];       /* +0x2c words 11 to 13; the zone's code does not read them (verified, as +0x00) */
    int effect;                  /* +0x38 word 14: the effect id for effect_start; 0 none (verified) */
    int region;                  /* +0x3c word 15: region the player must be in; 0 none (verified) */
    float scale;                 /* +0x40 word 16 (verified) */
    int handle;                  /* +0x44 the running effect's handle; 0 none (verified) */
} EffectZoneData;
#define EFFECT_ZONE_DATA(actor) ((EffectZoneData *)((char *)(actor) + 0x168))

int spawn_closest2_message(Actor *actor, int a1, int message, int *data, int *reply);   /* 0x17c950 */
void spawn_closest2_update(Actor *actor);                    /* 0x17c958 */
void spawn_closest2_init(Actor *actor);                      /* 0x17ca20 */
void spawn_closest2_free(Actor *actor);                      /* 0x17ca28 */
int spawn_closest2_serialize(Actor *actor, int mode, char *buffer);   /* 0x17ca60 */

/* One effect that follows an actor (the follow table, 64 of 16 bytes at 0x41e640). */
typedef struct EffectFollow {
    Actor *actor;                /* +0x00 (verified) */
    int joint;                   /* +0x04 the joint it follows; 0 none (verified) */
    int handle;                  /* +0x08 (verified) */
    int active;                  /* +0x0c (verified) */
} EffectFollow;
extern EffectFollow effect_follow[64] AT(0x41e640);

typedef struct EffectRecord {
    char *name;                  /* +0x00 */
    char unknown_04[0x04];       /* +0x04 nothing in the game's code reads it (verified: effect_start, level_world_load
                                  * use +0x00, +0x08 and +0x0c on) */
    int id;                      /* +0x08 */
    int pack_offset;             /* +0x0c the level file position of the particle pack, read from the first record; 0
                                  * none (verified: level_world_load) */
    int pack_size;               /* +0x10 the pack's bytes (verified) */
    char unknown_14[0x08];       /* +0x14 nothing uses it by name; its meaning is open */
    int emitter_pool_count;      /* +0x1c effects_init_pools' emitters (verified) */
    int instance_pool_count;     /* +0x20 its instances (verified) */
    char unknown_24[0x10];       /* +0x24 nothing uses it by name; its meaning is open */
    int particle_pool_count;     /* +0x34 its particles (verified) */
    char unknown_38[0x04];       /* +0x38 nothing uses it by name; its meaning is open */
} EffectRecord;
extern int effect_record_count AT(0x4109e8);
extern EffectRecord *effect_records AT(0x4109b4);


int effect_alive(int handle);                                /* 0x17db18: 0 live, 2 dead */
int effect_random_seed(int seed);                            /* 0x17caa8: returns 1 */
void effect_sine_table_init(void);                           /* 0x17cae8: fills particle_sin_table */
void effects_unload_assets(void);                            /* 0x17d238 */
int effect_follow_update(void);                              /* 0x17c310: returns 0 */
void effects_update(float step);                             /* 0x17d3d8 */
extern void *particle_pipeline AT(0x40f970);                /* the particles' RenderWare pipeline; 0 until particle_pipeline_create (verified use) */
extern Ps2ClusterDef particle_cluster_user1 AT(0x413100);   /* copies of the library's user clusters, made by particle_pipeline_create (verified) */
extern Ps2ClusterDef particle_cluster_user2 AT(0x413110);
extern Ps2ClusterDef particle_cluster_user3 AT(0x413120);
extern Ps2ClusterDef particle_cluster_user4 AT(0x413140);
extern char particle_private_table[] AT(0x2ced40);   /* data handed to the pipeline node as its second private word; size and layout open (verified: only the address is used) */
int particle_pipeline_create(void);   /* 0x152cf8: builds the particle pipeline; 0 on success, 1 on failure (verified) */
void particle_pipeline_destroy(void);   /* 0x152f30 */
extern DepthEntry *particle_submitted AT(0x40f974);         /* the list particle_pipeline_submit last drew (verified: stored) */
extern RwMatrix *particle_matrix AT(0x40f97c);              /* the identity matrix it draws with, made on first use (verified) */
void particle_pipeline_submit(DepthEntry *list, int count);   /* 0x152f58: draws the particles of the list (argument types inferred from effects_draw_particles) */
void effects_draw_particles(DepthEntry **list, int first, int count);   /* 0x17db78: draws count entries from first on */
void effect_update(EffectInstance *instance, float step);    /* 0x17f120 */
void emitter_spawn(EmitterRun *run, float step, EffectInstance *instance);   /* 0x17e4f8 */

/* The 2048-step sine table particle_upload turns a rotation with (verified: indexed by degrees x 2048 / 360; filled elsewhere). */
extern float particle_sin_table[2048] AT(0x311038);
/* Offset of the PS2 raster data in a RwRaster; its words +8 and +0xc are copied into each particle's packet (verified use in particle_upload; role inferred). */
extern int raster_gs_offset AT(0x410fa0);

/* What particle_upload fills: the draw lists' count and the output arrays, one entry per particle (offsets verified; roles inferred). */
typedef struct ParticleCount {
    char unknown_00[0x04];       /* +0x00 nothing reads it; only the count at +0x04 is used (verified: particle_upload) */
    unsigned int count;          /* +0x04 */
} ParticleCount;
typedef struct ParticleUpload {
    ParticleCount **header;      /* +0x00 the first word of what it points at is a ParticleCount */
    char unknown_04[0x04];       /* +0x04 nothing in particle_upload reads it (verified) */
    float *positions;            /* +0x08 4 words a particle: x, y, z, and flip_v << 1 | flip_u */
    float *colours;              /* +0x0c 4 floats: the colour curve's x, y, z, then the alpha curve */
    float *shapes;               /* +0x10 4 floats: cos, sin of the rotation, then the size x 0.5 twice */
    unsigned long long *packets; /* +0x14 16 bytes a particle: a tag, then the raster words */
} ParticleUpload;
int particle_upload(ParticleUpload *upload);                  /* 0x152980: returns 1 */
#endif
