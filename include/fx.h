/* fx.h: the small effect pools of the 0x1bd000-0x1c7700 code: the burst
 * emitters, the spark bursts, the beams and the impact spray colour.
 * Addresses and offsets from the disassembly (verified); roles inferred
 * from the port's notes (docs/research/weapon-rules-2.md, match-checks.md)
 * unless marked. */
#ifndef FX_H
#define FX_H
#include "rlh.h"
#include "maths.h"
#include "renderware.h"

/* The burst emitters are the particle bursts (burst.h, particle_bursts at 0x462f80). */
void fx_emitter_disable(unsigned int index);               /* 0x1bdad8 */

/* One of the 256 spark particles (0x30 bytes at 0x481a30). A burst's
 * particle pointer addresses one of these (verified: impact_spark_streak_add). */
typedef struct SparkParticle {
    RwV3d position;              /* +0x00 the start point (verified) */
    float pad_0c;                /* +0x0c the position vector's unused fourth word (inferred) */
    RwV3d velocity;              /* +0x10 per update: the speed / 30 (verified) */
    float pad_1c;                /* +0x1c the velocity vector's unused fourth word (inferred) */
    struct SparkSegment *segments;   /* +0x20 the particle's four trail segments; set for a streak, not for a mote (verified) */
    char pad_24[0x0c];           /* +0x24 rounds the record to 0x30 bytes (inferred) */
} SparkParticle;

/* A streak's trail segment: two vertices of 0x24 bytes, 0x48 bytes; four per
 * particle. A vertex's colour is the first word of the 0x18 bytes after its
 * position, which sparks_update writes through a SparkVertex cast (verified);
 * the rest of those bytes is its normal and texture coordinates, which a trail
 * leaves alone (inferred from Im3DVertex's layout). */
typedef struct SparkSegment {
    RwV3d from;                  /* +0x00 set to the start point (verified) */
    unsigned char from_colour[4];   /* +0x0c the vertex's colour (verified: sparks_update) */
    RwV3d from_normal;           /* +0x10 Im3D normal, never set (inferred) */
    float from_u;                /* +0x1c texture coordinates a trail leaves alone (inferred) */
    float from_v;                /* +0x20 */
    RwV3d to;                    /* +0x24 set to the start point (verified) */
    unsigned char to_colour[4];  /* +0x30 the second vertex's colour (verified: sparks_update) */
    RwV3d to_normal;             /* +0x34 */
    float to_u;                  /* +0x40 */
    float to_v;                  /* +0x44 */
} SparkSegment;

/* A vertex of a spark's trail or quad: 0x24 bytes (the RenderWare immediate
 * vertex; only the used fields are named; verified: sparks_update). */
typedef struct SparkVertex {
    RwV3d position;              /* +0x00 */
    unsigned char colour[4];     /* +0x0c red, green, blue, alpha bytes */
    RwV3d normal;                /* +0x10 the Im3D vertex's normal; nothing writes it (inferred: Im3DVertex's layout) */
    float u;                     /* +0x1c set for a mote's quad: 0 or 0.25 (inferred as texture coordinates) */
    float v;                     /* +0x20 likewise */
} SparkVertex;

/* A spark burst: 0x90 bytes, 32 of them, one per impact_spark_streak_add. */
typedef struct SparkBurst {
    int particle_count;          /* +0x00 how many particles the burst has (verified: impact_sparks,
                                  * impact_spark_streak_add, sparks_update, sparks_draw) */
    SparkParticle *particle;     /* +0x04 (verified) */
    float colour[5][4];          /* +0x08 five colour keys, red green blue alpha, from the streak's head to its tail (verified) */
    int life;                    /* +0x58 the countdown: sparks_update decrements it each update, 0 = dead (verified) */
    int life_total;              /* +0x5c the start value, kept; sparks_update fades by life / life_total (verified) */
    int mote;                    /* +0x60 the argument that picks a mote (1) over a streak (0) (inferred); non-zero also skips the segment set-up (verified) */
    char pad_64[0x0c];           /* +0x64 alignment before the acceleration vector at +0x70 (inferred) */
    float accel_x;               /* +0x70 added to the velocity x each update; 0 for impact_spark_streak_add / impact_sparks (verified: sparks_update) */
    float gravity;               /* +0x74 -gravity / 900 added to the velocity y each update (verified) */
    float accel_z;               /* +0x78 added to the velocity z each update; 0 (verified) */
    char pad_7c[0x04];           /* +0x7c the acceleration vector's unused fourth word (inferred) */
    void *texture;               /* +0x80 the particle texture pointer, set for a mote when the texture exists (verified) */
    void *raster;                /* +0x84 its first word (verified) */
    char pad_88[0x08];           /* +0x88 rounds the record to 0x90 bytes (inferred) */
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
void impact_sparks(RwV3d *position, int count, float speed, int life, float gravity, unsigned char *colour, RwV3d *incoming, RwV3d *surface, int mote);   /* 0x1c43f0: a burst of count particles (verified); speed comes between count and life (verified: weapon_area_fire matches only so; where gravity goes is not told apart); incoming / surface: reflected about when both given (inferred) */
void sparks_update(void);        /* 0x1c4df0 */
void sparks_draw(void);          /* 0x1c5568: draws the spark trails (inferred: the caller's note) */
void fx_emitters_update(void);   /* 0x1bd6a0 */

/* A beam: 800 bytes, 32 of them in a ring (beam_create). */
typedef struct Beam {
    RwV3d start;                 /* +0x00 (verified) */
    float pad_0c;                /* +0x0c the unused fourth word of the 16-byte group before it (inferred) */
    float start_width;           /* +0x10 (verified) */
    float quarter_a;             /* +0x14 0.25 (verified) */
    int zero_18;                 /* +0x18 written 0.0; the start's counterpart of cap_v, but beam_update_all gives the
                                  * start square literal coordinates (verified) */
    float pad_1c;                /* +0x1c the unused fourth word of the 16-byte group before it (inferred) */
    RwV3d end;                   /* +0x20 (verified) */
    float pad_2c;                /* +0x2c the unused fourth word of the 16-byte group before it (inferred) */
    float end_width;             /* +0x30 (verified) */
    float quarter_b;             /* +0x34 0.25 (verified) */
    float cap_v;                 /* +0x38 where the end square's texture cell starts down the sheet: 0 (verified: beam_update_all) */
    float pad_3c;                /* +0x3c the unused fourth word of the 16-byte group before it (inferred) */
    int wide;                    /* +0x40 1 when both widths are above 1e-6 (verified; role open) */
    void *texture_raster;        /* +0x44 the beam texture's first word, 0 when it isn't loaded (verified) */
    void *particle_raster;       /* +0x48 the particle texture's first word (verified) */
    int zero_4c;                 /* +0x4c written 0.0 by beam_create; nothing reads it (verified) */
    float row;                   /* +0x50 the texture row argument (0 or 1) x 0.5 (verified) */
    float repeat;                /* +0x54 the float argument stored as given (verified; role open) */
    float phase;                 /* +0x58 how far along the texture has moved, 0 to 1 (verified: beam_update_all) */
    float scroll;                /* +0x5c -5.0: the texture phase moves this much a second (beam_update_all) */
    int life;                    /* +0x60 updates left; the beam is dead at 0 (verified) */
    int life_total;              /* +0x64 life at the start, int(seconds x 30 + 0.5) (verified) */
    float colour[4];             /* +0x68 in the drawn vertex's order, red, green, blue, alpha; beam_create fills [0]
                                  * from the argument's .blue member and [2] from .red (verified: beam_create,
                                  * beam_update_all) */
    float colour_start[4];       /* +0x78 the colour as created, restored by beam_set_endpoints (verified) */
    float fade;                  /* +0x88 added to the alpha each update: the argument / 30 (verified) */
    SparkVertex vertices[18];    /* +0x8c the draw's vertices: the 6 of the start's square, the 6 of the end's, then the body's 6 (verified: beam_update_all writes them and beam_draw_all draws 12 then 6 of them as triangle lists) */
    char pad_314[0x0c];          /* +0x314 rounds the record to 0x320 bytes (inferred) */
} Beam;

extern Beam beams[32] AT(0x38c4c0);
extern int beam_next AT(0x410584);                     /* the next beam slot (gp-0x69ec; verified) */

int beam_create(RwV3d *start, float start_width, RwV3d *end, float end_width, RwRGBA colour, float repeat, int row, float seconds, float fade);   /* 0x1c56d0: the slot index; each end with its width (verified: weapon_shot_trail and prop_beam_update match only so); colour anywhere from after start_width to after repeat (not told apart) */
int beam_set_endpoints(int handle, RwV3d *start, RwV3d *end, int refresh);   /* 0x1c5978 */
void beam_update_all(void);   /* 0x1c5a28: one update of every beam slot: the strip points, colour and life (inferred from its words) */
int beam_active(int handle);   /* 0x1c6d70 */
void beam_release(int handle);   /* 0x1c6d48 */
void beam_draw_all(void);     /* 0x1c6b88: draws every live beam, its wide strip (particle texture) then its narrow one (beam texture) */
void fx_draw_shot_effects(void);   /* 0x1c7428: draws the shot effects: the shot trails and effects, then the spinning sparks (inferred from the two calls and the tail call it makes) */

typedef struct SmokeTrailPoint {
    RwV3d pos;
    float unused;                /* the fourth word (open) */
} SmokeTrailPoint;

/* A smoke trail (112 bytes, 32 of them at 0x3928c0; smoke_trail_alloc, smoke_trail_emit). */
typedef struct SmokeTrail {
    int fresh;                   /* +0x00 1 from smoke_trail_alloc until the first smoke_trail_emit, which clears it and sets all four points to the position given (verified from the words) */
    int burst;                   /* +0x04 the particle burst its particles go into: particle_burst_alloc's slot (verified) */
    char pad_08[0x08];           /* +0x08 alignment before the 16-byte points (inferred) */
    SmokeTrailPoint points[4];   /* +0x10 the last four trail points, 16 bytes apart, newest last (inferred from smoke_trail_emit) */
    float colour_start[4];       /* +0x50 the start colour as floats, in the order blue, green, red, alpha (verified: smoke_trail_alloc) */
    float colour_end[4];         /* +0x60 the end colour, the same order (verified) */
} SmokeTrail;
extern SmokeTrail smoke_trails[32] AT(0x3928c0);
void effect_pools_clear(void);   /* 0x1c2d98: clears the spark pool then the beam pool (verified) */
void particle_pool_clear(void);   /* 0x1c43d8: zeroes the 32 spark bursts, 0x1200 bytes (verified) */
void beam_pool_clear(void);   /* 0x1c56b8: zeroes the 32 beams, 0x6400 bytes (verified) */
void fx_statics_init(void);   /* 0x1c7568: the counting loop of a 10-object array constructor whose body is empty (inferred) */
void script_effects_statics_init(void);   /* 0x1c7490: the counting loops of four array constructors (256, 32, 31 x 2, 31 x 4 objects) whose bodies are empty (inferred) */
void fx_quads_draw(void);   /* 0x1e02b8: steps the slots (fx_quads_update) when game_sub_mode is -1 or 0, then draws every active streak whose delay is over, one batch per run of the same texture (verified) */
void fx_quads_statics_init(void);   /* 0x1e0458: the counting loops (95 x 6) of an array constructor whose body is empty (inferred) */
void fx_quads_update(void);   /* 0x1dfe10: steps the 96 smoke streak slots: the lock markers (slots 0 to 15) turn and follow their actors; the others (16 to 95) drift and fade (verified) */
/* colour_ramp_fill 0x1e04a0: fills ramp[start .. end-1] (16-bit colours; start and end swapped if reversed) by interpolating each channel
 * from its first to its second value, per channel only when both are 0 or more: red bits 0-4, green 5-9, blue 10-14 (the value >> 3), alpha bit 15
 * (the value >> 7). A channel's step is its difference, or 1 when that is not above 0 (verified from the words; the colours' roles inferred). */
void colour_ramp_fill(unsigned short *ramp, int start, int end, int r0, int g0, int b0, int a0, int r1, int g1, int b1, int a1);
/* The four colour ramps fx_colour_ramps_init builds (0x400 bytes each; the ramp is filled as 256 16-bit entries by colour_ramp_fill, and the
 * constructor loop stores the word 0x8000 at each ramp'"'"'s start: verified from the words; the rest of each ramp'"'"'s size and roles are open). */
extern unsigned int fx_colour_ramp_0[256] AT_ABS(0x3c1188);   /* separate objects: the constructor reaches each from its own lui (verified) */
extern unsigned int fx_colour_ramp_1[256] AT_ABS(0x3c1588);
extern unsigned int fx_colour_ramp_2[256] AT_ABS(0x3c1988);
extern unsigned int fx_colour_ramp_3[256] AT_ABS(0x3c1d88);
void fx_colour_ramps_init(void);   /* 0x1e06d8: clears the bitmap slots and the level dictionary word, builds the four ramps, then destroys the current texture dictionary (a tail call; the result is unused by the one caller, game_init: inferred void) */
#endif
