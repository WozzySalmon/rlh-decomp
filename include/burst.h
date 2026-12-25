/* burst.h: the particle bursts (256 records at 0x462f80, particles in a
 * 1024-entry ring at 0x46ef80) and the 16 flash records at 0x462a80
 * (src/particle_burst_*, flash_add). Offsets from the disassembly (verified);
 * roles inferred. The emitter code reads the same records. */
#ifndef BURST_H
#define BURST_H
#include "rlh.h"
#include "maths.h"
#include "actor.h"
#include "renderware.h"

/* One particle: 64 bytes in the ring. */
typedef struct BurstParticle {
    RwV3d position;              /* +0x00 (verified: particle_burst_add) */
    float pad_0c;                /* +0x0c unused fourth word of position (verified: particle_burst_add leaves it) */
    RwV3d velocity;              /* +0x10 per update: per-second values / 30 (verified) */
    float pad_1c;                /* +0x1c unused fourth word of velocity (verified) */
    Vec4f colour;                /* +0x20 red, green, blue, alpha, 0 to 255: fx_emitters_update adds the burst's
                                  * colour_step and flashes_draw draws with it (verified) */
    float current_size;          /* +0x30 the particle's size now: particle_burst_add starts it at its first float argument, fx_emitters_update adds `size` to it every update and kills the particle once it is below 0, and flashes_draw draws its quad with it (verified use) */
    float size;                  /* +0x34 the step current_size gains every update (verified: fx_emitters_update) */
    short life;                  /* +0x38 updates (verified) */
    short life_start;            /* +0x3a a copy of life at the start (verified) */
    short spin_a;                /* +0x3c (inferred: degrees x 2048 / 360) */
    short spin_b;                /* +0x3e (inferred) */
} BurstParticle;
extern BurstParticle burst_particles[1024] AT(0x46ef80);

/* A burst: 0xa0 bytes, 256 of them at 0x462f80. The one record the emitter
 * code (fx_emitters_update, fx_emitter_disable) and the particle_burst_*
 * routines both use: they read the same words under two names, merged here.
 * The emitter words at +0x44..+0x8c are read by fx_emitters_update; nothing
 * decompiled writes them (open). */
typedef struct ParticleBurst {
    RwV3d accel;                 /* +0x00 particle_burst_alloc stores its position argument x 1/900 (a per-second^2 scale, so likely an acceleration; inferred; particle_burst_set stores its argument unscaled); fx_emitters_update adds it to each particle's velocity every update (verified) */
    float pad_0c;                /* +0x0c unused fourth word of accel (verified: not touched) */
    float size_rate;             /* +0x10 the argument / 30 (verified) */
    Vec4f colour_step;           /* +0x14 four per-second values / 30 (particle_burst_alloc, verified); fx_emitters_update adds them to each particle's colour key (red, green, blue, alpha) every update, clamped 0..255 (verified) */
    int count;                   /* +0x24 particles it owns (verified) */
    int cursor;                  /* +0x28 the next particle particle_burst_add fills (verified) */
    BurstParticle *particles;    /* +0x2c its run in the ring (verified) */
    void *raster;                /* +0x30 the particle texture's first word, if loaded (verified) */
    float tex_u;                 /* +0x34 the u of the particles' texture corner, a 0.25 square when the burst has no
                                  * cell count (verified: flashes_draw) */
    float tex_v;                 /* +0x38 its v (verified: flashes_draw) */
    unsigned int stamp;          /* +0x3c update_counter when last used; 0 = free (verified); fx_emitter_disable clears it and fx_emitters_update skips a burst with 0 (the same word) */
    short life;                  /* +0x40 seconds x 30 + 0.5 (verified) */
    char pad_42[0x02];           /* +0x42 alignment */
    int per_update;              /* +0x44 emitter: particles spawned each update while ticks_left > 0 (verified use) */
    int ticks_left;              /* +0x48 emitter: updates it still spawns for (verified use) */
    char pad_4c[4];              /* +0x4c alignment before spawn_position (inferred: not touched) */
    RwV3d spawn_position;        /* +0x50 emitter: where spawned particles start (verified use) */
    float pad_5c;                /* +0x5c unused fourth word of spawn_position (verified) */
    RwV3d spawn_velocity;        /* +0x60 emitter: the base velocity of a spawned particle, per second (verified use) */
    float pad_6c;                /* +0x6c unused fourth word of spawn_velocity (verified) */
    float spread;                /* +0x70 emitter: degrees; each velocity component is scaled by 1 + a random in +-spread/180 (verified use) */
    float spawn_f12;             /* +0x74 emitter: the first float argument handed to particle_burst_add (verified use; role open) */
    float size_step;             /* +0x78 the size step a spawned particle gets when particle_burst_add is given no size rate (verified use); nothing decompiled writes it (open) */
    float spawn_colour[4];       /* +0x7c emitter: the colour handed to particle_burst_add (verified use; role open) */
    char unknown_8c[4];          /* +0x8c nothing in the game's code touches it (inferred) */
    float drag;                  /* +0x90 particle_burst_alloc's last argument (arg_e there); fx_emitters_update scales each velocity by 1 - drag every update (verified use) */
    char atlas_first_cell;       /* +0x94 the burst texture's first atlas cell: flashes_draw adds it to the cell a particle's age picks, and particle_burst_create sets it from its first flag byte (verified). The cell count that goes with it is `cell_count` at +0x95 for a flash burst; particle_burst_alloc only tests that byte as nonzero (verified use) */
    signed char cell_count;      /* +0x95 the number of atlas cells a particle steps through over its life, 0 none;
                                  * nonzero also keeps the slot from being reused (verified: flashes_draw,
                                  * particle_burst_alloc) */
    char unknown_96[0x0a];       /* +0x96 to the record's end at 0xa0; nothing in the game's code touches it (inferred) */
} ParticleBurst;
extern ParticleBurst particle_bursts[256] AT(0x462f80);
void particle_burst_move(int index, RwV3d *delta);   /* 0x1bd190: moves the burst's particles by delta (inferred) */
void particle_burst_set_colour(int index, Vec4f *colour);   /* 0x1bd108: sets the burst's colour (inferred) */
extern int particle_system_ready AT(0x4104f4);     /* 1 once particle_burst_reset has run (verified) */
extern int burst_ring_next AT(0x4104f8);           /* the ring's next free particle (verified) */
extern int flash_next AT(0x4104fc);                /* the next flash slot to take (verified) */

/* A flash: 80 bytes, 16 of them (flash_add). */
typedef struct FlashRecord {
    void *owner;                 /* +0x00 who it belongs to (verified) */
    char pad_04[0x0c];           /* +0x04 alignment before position (verified: not touched) */
    RwV3d position;              /* +0x10 (verified) */
    float pad_1c;                /* +0x1c unused fourth word of position (verified) */
    unsigned char colour[4];     /* +0x20 (verified) */
    unsigned int stamp;          /* +0x24 update_counter at the last add (verified) */
    void *raster;                /* +0x28 the notes texture's first word (verified) */
    int tex_u0;                  /* +0x2c the flash quad's first texture corner, u0: flash_add clears it, and flashes_draw reads it as a float and passes it in flash_quad_draw's $f13 (verified: the call's words, which take +0x2c, +0x30, +0x34 and +0x38 as u0, v0, u1, v1) */
    int tex_v0;                  /* +0x30 v0, cleared the same way (verified) */
    float tex_u1;                /* +0x34 u1: 1.0, the far corner of the notes texture (verified) */
    float tex_v1;                /* +0x38 v1: 1.0 (verified) */
    float strength;              /* +0x3c (verified) */
    int fresh;                   /* +0x40 set to 5 when the last add was older than the previous update (verified) */
    char pad_44[0x0c];           /* +0x44 tail padding to 80 bytes (inferred) */
} FlashRecord;
extern FlashRecord flash_records[16] AT(0x462a80);
extern void **notes_texture AT(0x3c1170);          /* the notes texture; its first word is the raster (inferred) */

/* A second, 128-entry ring of particles (64 bytes each) that particle_burst_create points a burst at instead of the main ring (verified: its stores). */
extern BurstParticle burst_alt_particles[128] AT(0x46cf80);
extern int burst_alt_next AT(0x410500);            /* the next free entry of that ring (verified) */
void particle_burst_reset(void);   /* 0x1bcb30 */
void flashes_statics_init(void);   /* 0x1be468 */
int particle_burst_alloc(int count, RwV3d *position, float size_rate, Vec4f *rates, float life, float arg_b, float arg_c, float arg_e);   /* 0x1bcb98: the slot */
void particle_burst_set(unsigned int index, RwV3d *position, float *size, Vec4f *rates, RwV3d *velocity, float *life);   /* 0x1bcfb8 */
void particle_burst_add(unsigned int index, RwV3d *position, RwV3d *velocity, float f12, Vec4f *vec4, float size_rate, float life_spread, float f15, float f16, int keep_size);   /* 0x1bd210 */
void flash_add(float strength, Actor *actor, RwV3d *at, unsigned char *colour);   /* 0x1bd520: colour is r, g, b, a (inferred from actor_aim_at_target) */
void flashes_draw(void);   /* 0x1bdf30: draws the flash records (inferred: the name and fx_draw_shot_effects' call) */
void particle_atlas_cell(int cell, float *u, float *v);   /* 0x1bce80: the u, v of cell (row-major, 8 cells a row) of the effects' atlas: (cell % 8) / 8 and (cell / 8) / 8 (verified: its words, one call in flashes_draw) */
struct Im3DVertex;   /* renderware.h */
/* One flash's billboarded quad, as six immediate-mode vertices at `vertices` (0x24 bytes each): its corners are
 * `position` plus and minus two half axes from the camera matrix's first two columns, scaled by size times the
 * sine and cosine of `spin` (a table step; 0 or below means sine 0, cosine 1). The colour, four floats 0 to 255
 * each, goes in as bytes; the atlas cells are u0,v0 / u1,v0 / u1,v1 / u0,v1 (verified: the role of every
 * argument and store; one call in flashes_draw). */
void flash_quad_draw(struct Im3DVertex *vertices, int spin, RwV3d *position, Vec4f *colour,
                     float size, float u0, float v0, float u1, float v1, RwMatrix *matrix);   /* 0x1bdb00 */

/* The immediate-mode vertices flashes_draw fills, six per quad (verified: it advances its write
 * pointer 6 x 0x24 and flushes at 300). */
extern Im3DVertex flash_vertices[] AT_ABS(0x47ef80);

#endif
