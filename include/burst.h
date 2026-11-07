/* burst.h: the particle bursts (256 records at 0x462f80, particles in a
 * 1024-entry ring at 0x46ef80) and the 16 flash records at 0x462a80
 * (src/particle_burst_*, flash_add). Offsets from the disassembly (verified);
 * roles inferred. The burst table is also fx_emitters (fx.h). */
#ifndef BURST_H
#define BURST_H
#include "rlh.h"
#include "maths.h"
#include "actor.h"

typedef struct Vec4f { float v[4]; } Vec4f;

/* One particle: 64 bytes in the ring. */
typedef struct BurstParticle {
    RwV3d position;              /* +0x00 (verified: particle_burst_add) */
    float unknown_0c;
    RwV3d velocity;              /* +0x10 per update: per-second values / 30 (verified) */
    float unknown_1c;
    Vec4f vec4;                  /* +0x20 copied from the argument, role open */
    float unknown_30;            /* +0x30 the first float argument (verified; role open) */
    float size;                  /* +0x34 (inferred) */
    short life;                  /* +0x38 updates (verified) */
    short life_start;            /* +0x3a a copy of life at the start (verified) */
    short spin_a;                /* +0x3c (inferred: degrees x 2048 / 360) */
    short spin_b;                /* +0x3e (inferred) */
} BurstParticle;
extern BurstParticle burst_particles[1024] AT(0x46ef80);

/* A burst: 0xa0 bytes. */
typedef struct ParticleBurst {
    RwV3d position;              /* +0x00 (verified) */
    float unknown_0c;
    float size_rate;             /* +0x10 the argument / 30 (verified) */
    Vec4f rates;                 /* +0x14 four per-second values / 30 (verified; roles open) */
    int count;                   /* +0x24 particles it owns (verified) */
    int cursor;                  /* +0x28 the next particle particle_burst_add fills (verified) */
    BurstParticle *particles;    /* +0x2c its run in the ring (verified) */
    void *raster;                /* +0x30 the particle texture's first word, if loaded (verified) */
    float arg_b;                 /* +0x34 float argument 3 (verified; role open) */
    float arg_c;                 /* +0x38 float argument 4 (verified; role open) */
    unsigned int stamp;          /* +0x3c update_counter when last used; 0 = free (verified) */
    short life;                  /* +0x40 seconds x 30 + 0.5 (verified) */
    char unknown_42[0x36];
    float unknown_78;            /* +0x78 (verified use in particle_burst_add; role open) */
    char unknown_7c[0x14];
    float arg_e;                 /* +0x90 float argument 5 (verified; role open) */
    char unknown_94;
    signed char locked;             /* +0x95 nonzero: the slot is never reused (inferred) */
    char unknown_96[0x0a];
} ParticleBurst;
extern ParticleBurst particle_bursts[256] AT(0x462f80);
extern int particle_system_ready AT(0x4104f4);     /* 1 once particle_burst_reset has run (verified) */
extern int burst_ring_next AT(0x4104f8);           /* the ring's next free particle (verified) */
extern int flash_next AT(0x4104fc);                /* the next flash slot to take (verified) */

/* A flash: 80 bytes, 16 of them (flash_add). */
typedef struct FlashRecord {
    void *owner;                 /* +0x00 who it belongs to (verified) */
    char unknown_04[0x0c];
    RwV3d position;              /* +0x10 (verified) */
    float unknown_1c;
    unsigned char colour[4];     /* +0x20 (verified) */
    unsigned int stamp;          /* +0x24 update_counter at the last add (verified) */
    void *raster;                /* +0x28 the notes texture's first word (verified) */
    int unknown_2c;              /* +0x2c cleared (verified) */
    int unknown_30;              /* +0x30 cleared (verified) */
    float unknown_34;            /* +0x34 1.0 (verified) */
    float unknown_38;            /* +0x38 1.0 (verified) */
    float strength;              /* +0x3c (verified) */
    int fresh;                   /* +0x40 set to 5 when the last add was older than the previous update (verified) */
    char unknown_44[0x0c];
} FlashRecord;
extern FlashRecord flash_records[16] AT(0x462a80);
extern void **notes_texture AT(0x3c1170);          /* the notes texture; its first word is the raster (inferred) */

void particle_burst_reset(void);   /* 0x1bcb30 */
int particle_burst_alloc(int count, RwV3d *position, Vec4f *rates, float size_rate, float life, float arg_b, float arg_c, float arg_e);   /* 0x1bcb98: the slot */
void particle_burst_set(unsigned int index, RwV3d *position, float *size, Vec4f *rates, RwV3d *velocity, float *life);   /* 0x1bcfb8 */
void particle_burst_add(unsigned int index, RwV3d *position, RwV3d *velocity, Vec4f *vec4, int keep_size, float f12, float size_rate, float life_spread, float f15, float f16);   /* 0x1bd210 */
void flash_add(float strength, Actor *actor, RwV3d *at, unsigned char *colour);   /* 0x1bd520 */

#endif
