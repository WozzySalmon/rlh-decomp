/* effect.h: the particle-effect system (src/effect_*, emitter_*) and the
 * effect-zone entity (kind 66, src/spawn_closest2_*). Addresses and
 * offsets from the disassembly (verified); meanings from the port's
 * particles.rs and effect_zone.rs (inferred) unless marked. */
#ifndef EFFECT_H
#define EFFECT_H
#include "rlh.h"
#include "maths.h"
#include "actor.h"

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

/* An emitter definition: 0xac bytes (verified: effect_emitter_def_by_index). */
typedef struct EmitterDef {
    char unknown_00[0x68];
    float base;                  /* +0x68 first timer value, plus a random share of range (verified) */
    float range;                 /* +0x6c (verified) */
    char unknown_70[0x3c];
} EmitterDef;

/* A particle definition: 0x60 bytes (verified: effect_particle_def_by_index). */
typedef struct ParticleDef { char unknown_00[0x60]; } ParticleDef;

/* An emitter running in an effect: 0x20 bytes from the free list (verified). */
typedef struct EmitterRun {
    EmitterDef *def;             /* +0x00 (verified) */
    ParticleDef *particle;       /* +0x04 (verified) */
    float timer_a;               /* +0x08 both set to base + a random share of range (verified) */
    float timer_b;               /* +0x0c (verified) */
    int zero;                    /* +0x10 cleared at start (verified); role open */
    struct EmitterRun *next;     /* +0x14 next in the instance's list or in the free list (verified) */
    char unknown_18[0x08];
} EmitterRun;

/* A live particle: only the link is known (verified: effect_stop). */
typedef struct Particle {
    char unknown_00[0x4c];
    struct Particle *next;       /* +0x4c next in the instance's particle list (verified) */
    char unknown_50[0x10];       /* open: the record's size is not known here */
} Particle;

#define EFFECT_PREV_VALID 2      /* flags: prev_pos holds a position (verified: effect_set_matrix) */
#define EFFECT_NO_SECTION 4      /* flags: made with section -1 (verified: effect_create) */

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
    char unknown_64[0x04];
    int section;                 /* +0x68 the world section it is in, kept as a hint (verified) */
    unsigned short generation;   /* +0x6c 1 to 0x7fff, 0 when free (verified) */
    unsigned short flags;        /* +0x6e EFFECT_* (verified) */
} EffectInstance;

/* The system's tables and lists, at 0x313038 (verified offsets). */
typedef struct EffectSystem {
    int particle_def_count;      /* +0x00 */
    int emitter_def_count;       /* +0x04 */
    int effect_count;            /* +0x08 */
    char unknown_0c[0x04];
    ParticleDef *particle_defs;  /* +0x10 */
    EmitterDef *emitter_defs;    /* +0x14 */
    EffectDef *effects;          /* +0x18 sorted by name */
    char unknown_1c[0x0c];
    unsigned int instance_count; /* +0x28 */
    char unknown_2c[0x0c];
    EffectInstance *instances;   /* +0x38 */
    char unknown_3c[0x04];
    EmitterRun *emitter_free;    /* +0x40 free list */
    EffectInstance *instance_free; /* +0x44 free list */
    char unknown_48[0x04];
    EffectInstance *active;      /* +0x4c head of the active list (newest first) */
} EffectSystem;
extern EffectSystem effect_system AT(0x313038);
/* The next generation stamp (1 to 0x7fff; verified: effect_instance_alloc). */
extern int effect_generation AT(0x410010);

EffectDef *effect_find(const char *name);                    /* 0x17ef80 */
int effect_name_compare(const char *a, const char *b);       /* 0x17de20 */
EffectInstance *effect_instance_alloc(void);                 /* 0x17f088 */
void effect_instance_free(EffectInstance *instance);         /* 0x17f100 */
EmitterDef *effect_emitter_def_by_index(int index);          /* 0x17e458 */
ParticleDef *effect_particle_def_by_index(int index);        /* 0x17e0c0 */
EmitterRun *emitter_run_init(void);                          /* 0x17e490 */
void emitter_free(EmitterRun *run);                          /* 0x17e4e0 */
void particle_free(Particle *particle);                      /* 0x17e1c0 */
int effect_create(const char *name, int section);            /* 0x17d610: a handle, 0 on failure */
int effect_handle_from_ptr(EffectInstance *instance);        /* 0x17cb68 */
EffectInstance *effect_ptr_from_handle(int handle);          /* 0x17cbc0 */
int effect_set_matrix(int handle, RwMatrix *matrix);         /* 0x17d910: 0, or 2 for a dead handle */
int effect_set_scale(int handle, float scale);               /* 0x17dae0: 0, or 2 for a dead handle */
void effect_stop(int handle, int particles_too);             /* 0x17d840 */
int effect_zone_test(Actor *zone, Actor *player);            /* 0x17c700 */
/* effect_start 0x17c480 is declared in item.h. */

/* The effect-zone entity's data, from actor +0x168 (the port's
 * effect_zone.rs: the words are numbered from 0). */
typedef struct EffectZoneData {
    char unknown_00[0x04];
    int section;                 /* +0x04 word 1: saved by spawn_closest2_serialize; also what effect_start reads (actor +0x16c) (verified) */
    char unknown_08[0x0c];
    int flag_a;                  /* +0x14 word 5: must be set (255 none; verified) */
    int flag_b;                  /* +0x18 word 6: must be set (255 none; verified) */
    int flag_set;                /* +0x1c word 7: set when the effect starts (verified) */
    char unknown_20[0x04];
    int flag_clear;              /* +0x24 word 9: cleared when the effect starts (verified) */
    float distance;              /* +0x28 word 10: the player must be within this; 0 none (verified) */
    char unknown_2c[0x0c];
    int effect;                  /* +0x38 word 14: the effect id for effect_start; 0 none (verified) */
    int region;                  /* +0x3c word 15: region the player must be in; 0 none (verified) */
    float scale;                 /* +0x40 word 16 (verified) */
    int handle;                  /* +0x44 the running effect's handle; 0 none (verified) */
} EffectZoneData;
#define EFFECT_ZONE_DATA(actor) ((EffectZoneData *)((char *)(actor) + 0x168))

int region_contains_point(float height, RwV3d *point, int region);   /* 0x193348 */
int spawn_closest2_message(Actor *actor, int a1, int message, int *data, int *reply);   /* 0x17c950 */
void spawn_closest2_update(Actor *actor);                    /* 0x17c958 */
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
    char unknown_04[0x04];
    int id;                      /* +0x08 */
    char unknown_0c[0x30];
} EffectRecord;
extern int effect_record_count AT(0x4109e8);
extern EffectRecord *effect_records AT(0x4109b4);


#endif
