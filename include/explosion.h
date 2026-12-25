/* explosion.h: the explosion actor's data block (from actor +0x168) and the
 * functions of its puff clouds. Offsets from the disassembly of
 * explosion_puff_cloud_start (verified); roles from the port's notes. */
#ifndef EXPLOSION_H
#define EXPLOSION_H
#include "rlh.h"
#include "actor.h"
#include "burst.h"
#include "renderware.h"

typedef struct ExplosionData {
    int word_00;                 /* +0x00 0 (the record head's model word); nothing reads it for an explosion
                                  * (verified) */
    int section;                 /* +0x04 -1: the world section (actor +0x16c), none yet (verified:
                                  * ACTOR_WORLD_SECTION) */
    char unknown_08[0x04];       /* +0x08 zeroed by explosion_spawn after its memset; nothing reads it (verified) */
    int template_type;           /* +0x0c the kind template's type word: actor_init reads it as the actor's type when its type argument is 0 (verified); explosion_spawn zeroes it */
    char unknown_10[0x04];       /* +0x10 zeroed by explosion_spawn's memset; nothing reads it (verified) */
    float time;                  /* +0x14 seconds since it started; explosion_update adds 1/30 each update and deletes the actor when it passes life (verified) */
    float life;                  /* +0x18 (actor +0x180) a puff's life in seconds (verified use: passed to particle_burst_alloc) */
    float lead;                  /* +0x1c (actor +0x184) the blast's seconds when type is 0, else 0 (verified in explosion_spawn; role open: explosion_smoke_puffs gets it) */
    float ramp;                  /* +0x20 (actor +0x188) seconds the puffs grow and the colour fades over (verified use) */
    char unknown_24[0x04];       /* +0x24 0 from the memset; nothing reads it (verified) */
    RwV3d drift;                 /* +0x28 (actor +0x190, words 10-12) added to every puff's velocity (verified use) */
    RwV3d drift2;                /* +0x34 the second vector explosion_spawn is given (verified; role open) */
    Actor *flash;                /* +0x40 the flash actor type 0 makes (verified) */
    int kind;                    /* +0x44 the explosion's type, 0 to 5 (verified: explosion_spawn's jump table) */
    int burst;                   /* +0x48 (actor +0x1b0) the puff cloud's particle burst slot (verified) */
    unsigned char colour_a[4];   /* +0x4c (actor +0x1b4) starting colour, 4 bytes, each used as a float (verified use) */
    unsigned char colour_b[4];   /* +0x50 (actor +0x1b8) final colour (verified use) */
    Actor *source;               /* +0x54 the actor it follows; 0 none (verified: explosion_spawn) */
    int joint;                   /* +0x58 the joint it follows; 0 none or not found (verified) */
    RwV3d follow_pos;            /* +0x5c the source's position (or joint's) at the start (verified) */
    char unknown_68[0x08];       /* +0x68 0 from the memset to the record's end; nothing reads it (verified) */
} ExplosionData;               /* 0x70 bytes: explosion_spawn clears 0x70 and actor_create copies it */
#define EXPLOSION(a) ((ExplosionData *)((char *)(a) + 0x168))

void explosion_puff_cloud_start(float size, Actor *actor, int count);   /* 0x1d5228 */
void explosion_debris_particles(Actor *actor, int count, RwV3d *direction, float size, float speed);   /* 0x1d5868 (args from explosion_spawn's one call; roles inferred) */
void explosion_smoke_puffs(Actor *actor, float size, float lead);   /* 0x1d5d50 (args inferred) */
extern Vec4f explosion_smoke_colour AT(0x3fb6a0);   /* the colour of the smoke puffs (16 bytes of the game's data; values open) */
void random_perpendicular_basis(RwV3d *dir, RwV3d *a, RwV3d *b);   /* 0x1d5650: random_cross_axes's twin (verified: same code) */
void explosion_flash_setup(unsigned int colour, float size, float scale);   /* 0x1d51b8: fills explosion_flash_record (colour in the integer slot; the floats' roles open) */

/* The creation record for an explosion's flash actor (kind 0x11, type
 * 0x55), static at 0x4ce870, filled by explosion_flash_setup (verified). */
typedef struct ExplosionFlashRecord {
    int word_00;                 /* +0x00 0; LightData does not read it (verified) */
    int section;                 /* +0x04 -1: the world section, none yet (verified: LightData.section) */
    int word_08;                 /* +0x08 0; LightData does not read it (verified) */
    int type;                    /* +0x0c 85 (verified) */
    char unknown_10[0x04];       /* +0x10 nothing reads it for a light (verified: LightData) */
    int flag_a;                  /* +0x14 LightData.flag_a, the first trigger, 0: always set (verified: light_init) */
    int flag_b;                  /* +0x18 LightData.flag_b, the second trigger, 0: always set (verified: light_init) */
    int flags;                   /* +0x1c 3: LightData.flags, lights models and the world (verified: LIGHT_FLAG_WORLD) */
    unsigned int colour;         /* +0x20 the colour argument (verified) */
    int colour2;                 /* +0x24 LightData.colour2, not set (verified: offsets) */
    float intensity;             /* +0x28 LightData.intensity (verified: light_update) */
    float min_brightness;        /* +0x2c LightData.min_brightness, not set (verified: offsets) */
    float radius;                /* +0x30 LightData.radius (verified: light_make_world_light) */
    int cone;                    /* +0x34 LightData.cone, 0 (verified: offsets) */
    int anim;                    /* +0x38 LightData.anim, 0: steady (verified: offsets) */
    int flicker;                 /* +0x3c LightData.flicker, not set (verified: offsets) */
    int phase_length[4];         /* +0x40 LightData.phase_length, 0; int as the zero stores are (verified: offsets) */
    int phase_time;              /* +0x50 LightData.phase_time, 0 (verified: offsets) */
    char unknown_54[0x04];       /* +0x54 nothing uses it by name; its meaning is open */
    int refresh_only_global;     /* +0x58 as LightData (verified: offsets) */
    int one_shot;                /* +0x5c as LightData (verified: offsets) */
    int link;                    /* +0x60 as LightData (verified: offsets) */
    int start_effect;            /* +0x64 as LightData (verified: offsets) */
    char unknown_68[0x10];       /* +0x68 nothing uses it by name; its meaning is open */
    int link_id;                 /* +0x78 as LightData (verified: offsets) */
    int mono;                    /* +0x7c as LightData (verified: offsets) */
    int on_sound;                /* +0x80 as LightData (verified: offsets) */
    int off_sound;               /* +0x84 as LightData (verified: offsets) */
    int exclude_kinds[3];        /* +0x88 as LightData (verified: offsets) */
    int exclude_kind_4;          /* +0x94 word 37: the fourth actor kind the light does not light; 0x30 also skips the
                                  * room-ambient multiply (verified: actor_select_lights, light_update) */
    char unknown_98[0x20];       /* +0x98 nothing uses it by name; its meaning is open */
    int packed_colour;           /* +0xb8 as LightData (verified: offsets) */
    int world_light;             /* +0xbc LightData.world_light, 0: none yet (verified: offsets) */
    int on;                      /* +0xc0 LightData.on, 0: off (verified: offsets) */
} ExplosionFlashRecord;
extern ExplosionFlashRecord explosion_flash_record AT(0x4ce870);

int particle_burst_create(int a0, RwV3d *position, void *colour, int a3, int a4, int a5, float f12, float f13);   /* 0x1bced0 */   /* args from explosion_spawn's one call; roles open */
float explosion_curve_value(float x, int count, float *keys, float *values);   /* 0x1d5ef0 (src/explosion_curve_value.c may define it) */
void explosion_update(Actor *actor);   /* 0x1d5f90 */

/* The blast the creature leaves: explosion_spawn 0x1d6870 (args from the
 * one call here: radius, two floats, the position, 4, three vectors, two
 * packed colours, a zero; the roles are open). */
Actor *explosion_spawn(RwV3d *pos, int type, float radius, float f13, float life, RwV3d *v1, RwV3d *v2,
                     RwRGBA colour_a, RwRGBA colour_b, RwV3d *v3, Actor *source, int joint);   /* 0x1d6870; pos and type come before the radius (verified: creature_death_blast matches only so); source: the actor the blast follows (0 none), at the joint (verified: explosion_spawn) */

#endif
