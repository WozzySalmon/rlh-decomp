/* fx.h: the small effect pools of the 0x1bd000-0x1c7700 code: the burst
 * emitters, the spark bursts, the beams and the impact spray colour.
 * Addresses and offsets from the disassembly (verified); roles inferred
 * from the port's notes (docs/research/weapon-rules-2.md, match-checks.md)
 * unless marked. */
#ifndef FX_H
#define FX_H
#include "rlh.h"
#include "maths.h"

/* A burst emitter: 0xa0 bytes, 256 of them (the particle burst table). */
typedef struct BurstEmitter {
    RwV3d accel;                 /* +0x00 added to each particle's velocity every update (verified: fx_emitters_update) */
    float unknown_0c;
    float unknown_10;
    float colour_step[4];        /* +0x14 added to each particle's colour key (red, green, blue, alpha) every update, clamped 0..255 (verified) */
    int count;                   /* +0x24 particles it owns (verified) */
    int unknown_28;
    void *particles;             /* +0x2c its run of BurstParticle in the ring (verified) */
    char unknown_30[0x0c];
    int active;                  /* +0x3c cleared by fx_emitter_disable (verified) */
    char unknown_40[4];
    int per_update;              /* +0x44 particles spawned each update while ticks_left > 0 (verified) */
    int ticks_left;              /* +0x48 updates it still spawns for (verified) */
    char unknown_4c[4];
    RwV3d position;              /* +0x50 where spawned particles start (verified) */
    float unknown_5c;
    RwV3d velocity;              /* +0x60 the base velocity of a spawned particle, per second (verified) */
    float unknown_6c;
    float spread;                /* +0x70 degrees: each velocity component is scaled by 1 + a random in +-spread/180 (verified) */
    float spawn_f12;             /* +0x74 the first float argument handed to particle_burst_add (verified; role open) */
    char unknown_78[4];
    float colour[4];             /* +0x7c the vec4 handed to particle_burst_add (verified; role open) */
    char unknown_8c[4];
    float drag;                  /* +0x90 each update the velocity is scaled by 1 - drag (verified) */
    char unknown_94[0x0c];
} BurstEmitter;
extern BurstEmitter fx_emitters[256] AT(0x462f80);
void fx_emitter_disable(unsigned int index);               /* 0x1bdad8 */

/* One of the 256 spark particles (0x30 bytes at 0x481a30). A burst's
 * particle pointer addresses one of these (verified: impact_spark_streak_add). */
typedef struct SparkParticle {
    RwV3d position;              /* +0x00 the start point (verified) */
    float unknown_0c;
    RwV3d velocity;              /* +0x10 per update: the speed / 30 (verified) */
    float unknown_1c;
    struct SparkSegment *segments;   /* +0x20 the particle's four trail segments; set for a streak, not for a mote (verified) */
    char unknown_24[0x0c];
} SparkParticle;

/* A streak's trail segment: two vertices of 0x24 bytes (only the position
 * is known), 0x48 bytes; four per particle. */
typedef struct SparkSegment {
    RwV3d from;                  /* +0x00 set to the start point (verified) */
    char unknown_0c[0x18];
    RwV3d to;                    /* +0x24 set to the start point (verified) */
    char unknown_30[0x18];
} SparkSegment;

/* A vertex of a spark's trail or quad: 0x24 bytes (the RenderWare immediate
 * vertex; only the used fields are named; verified: sparks_update). */
typedef struct SparkVertex {
    RwV3d position;              /* +0x00 */
    unsigned char colour[4];     /* +0x0c red, green, blue, alpha bytes */
    char unknown_10[0x0c];
    float u;                     /* +0x1c set for a mote's quad: 0 or 0.25 (inferred as texture coordinates) */
    float v;                     /* +0x20 likewise */
} SparkVertex;

/* A spark burst: 0x90 bytes, 32 of them, one per impact_spark_streak_add. */
typedef struct SparkBurst {
    int active;                  /* +0x00 1 while it lives (verified) */
    SparkParticle *particle;     /* +0x04 (verified) */
    float colour[5][4];          /* +0x08 five colour keys, red green blue alpha, from the streak's head to its tail (verified) */
    int life_total;              /* +0x58 NB: this is the countdown: sparks_update decrements it each update, 0 = dead (verified) */
    int life;                    /* +0x5c NB: the start value, kept; sparks_update fades by life_total / life (verified) */
    int mote;                    /* +0x60 the argument that picks a mote (1) over a streak (0) (inferred); non-zero also skips the segment set-up (verified) */
    char unknown_64[0x0c];
    float accel_x;               /* +0x70 added to the velocity x each update; 0 for impact_spark_streak_add / impact_sparks (verified: sparks_update) */
    float gravity;               /* +0x74 -gravity / 900 added to the velocity y each update (verified) */
    float accel_z;               /* +0x78 added to the velocity z each update; 0 (verified) */
    char unknown_7c[0x04];
    void *texture;               /* +0x80 the particle texture pointer, set for a mote when the texture exists (verified) */
    void *raster;                /* +0x84 its first word (verified) */
    char unknown_88[0x08];
} SparkBurst;

extern SparkBurst spark_bursts[32] AT(0x38b2c0);
extern SparkParticle spark_particles[256] AT(0x481a30);
extern SparkSegment spark_segments[256][4] AT(0x484a30);
extern float spark_default_colours[5][4] AT(0x38b270);   /* the colour keys used when no colour is given (verified use) */
extern int spark_burst_next AT(0x41057c);                /* the next burst slot, 0 to 31 (gp-0x69f4; verified) */
extern int spark_particle_next AT(0x410580);             /* the next particle, 0 to 255 (gp-0x69f0; verified) */
extern void **particle_texture AT(0x3c1064);             /* the particle texture (its first word is used as the raster); 0 before it loads (inferred) */
extern void **beam_texture AT(0x3c1168);                 /* the beam texture, the same way (inferred) */

/* The spray colour impact_set_spray_colour stores: red, green, blue, alpha as floats (verified). */
extern float impact_spray_colour[4] AT(0x38b240);

void impact_set_spray_colour(unsigned int colour);                         /* 0x1c3090: colour 0xAARRGGBB */
void impact_random_perpendicular_pair(RwV3d *axis, RwV3d *a, RwV3d *b);    /* 0x1c2db8 */
void impact_spread_vectors(RwV3d *axis, RwV3d *a, RwV3d *b, float degrees);   /* 0x1c2fd0 */
void impact_player_hit_hook(void);                                         /* 0x1c36f0: empty */
void impact_spark_streak_add(RwV3d *position, RwV3d *velocity, unsigned char *colour, int rising, int mote, float seconds, float gravity);   /* 0x1c4a30 */
void impact_sparks(RwV3d *position, int count, int life, unsigned char *colour, RwV3d *incoming, RwV3d *surface, int mote, float speed, float gravity);   /* 0x1c43f0: a burst of count particles (verified); incoming / surface: reflected about when both given (inferred) */
void sparks_update(void);        /* 0x1c4df0 */
void fx_emitters_update(void);   /* 0x1bd6a0 */

/* A beam: 800 bytes, 32 of them in a ring (beam_create). */
typedef struct Beam {
    RwV3d start;                 /* +0x00 (verified) */
    float unknown_0c;
    float start_width;           /* +0x10 (verified) */
    float quarter_a;             /* +0x14 0.25 (verified) */
    int zero_18;                 /* +0x18 0 (verified) */
    float unknown_1c;
    RwV3d end;                   /* +0x20 (verified) */
    float unknown_2c;
    float end_width;             /* +0x30 (verified) */
    float quarter_b;             /* +0x34 0.25 (verified) */
    int zero_38;                 /* +0x38 0 (verified) */
    float unknown_3c;
    int wide;                    /* +0x40 1 when both widths are above 1e-6 (verified; role open) */
    void *texture_raster;        /* +0x44 the beam texture's first word, 0 when it isn't loaded (verified) */
    void *particle_raster;       /* +0x48 the particle texture's first word (verified) */
    int zero_4c;                 /* +0x4c (verified) */
    float row;                   /* +0x50 the texture row argument (0 or 1) x 0.5 (verified) */
    float repeat;                /* +0x54 the float argument stored as given (verified; role open) */
    int zero_58;                 /* +0x58 (verified) */
    float scroll;                /* +0x5c -5.0: the texture phase moves this much a second (beam_update_all) */
    int life;                    /* +0x60 updates left; the beam is dead at 0 (verified) */
    int life_total;              /* +0x64 life at the start, int(seconds x 30 + 0.5) (verified) */
    float colour[4];             /* +0x68 red, green, blue, alpha (verified) */
    float colour_start[4];       /* +0x78 the colour as created, restored by beam_set_endpoints (verified) */
    float fade;                  /* +0x88 added to the alpha each update: the argument / 30 (verified) */
    char unknown_8c[0x294];
} Beam;

extern Beam beams[32] AT(0x38c4c0);
extern int beam_next AT(0x410584);                     /* the next beam slot (gp-0x69ec; verified) */

int beam_create(RwV3d *start, RwV3d *end, unsigned int colour, int row, float start_width, float end_width, float repeat, float seconds, float fade);   /* 0x1c56d0: the slot index */
int beam_set_endpoints(int handle, RwV3d *start, RwV3d *end, int refresh);   /* 0x1c5978 */
void beam_release(int handle);                                             /* 0x1c6d48 */

#endif
