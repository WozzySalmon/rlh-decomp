/* footprint.h: footprint trails and the puddle actor that feeds them. A
 * trail ties one creature to one puddle; there are 8 (verified: 0x350908,
 * 0x1bb4 bytes each). Offsets from the disassembly (verified); roles
 * inferred from function-notes.tsv. */
#ifndef FOOTPRINT_H
#define FOOTPRINT_H
#include "rlh.h"
#include "actor.h"

/* One footprint's mesh: six vertices of 36 bytes, each with its position at +0x00 and its RGBA colour bytes at
 * +0x0c (verified: footprint_set_quad stores them; footprint_puddle_update recolours them; +0x10 is open). */
typedef struct FootprintVertex {
    RwV3d pos;                   /* +0x00 the vertex position (verified: footprint_set_quad copies x, y, z here) */
    unsigned char r, g, b, a;    /* +0x0c the vertex colour (verified) */
    RwV3d normal;                /* +0x10 the vertex normal of RenderWare's RwIm3DVertex; no code writes it (inferred:
                                  * the 36-byte layout) */
    float u;                     /* +0x1c a float footprint_set_quad stores; the texture u (verified store, inferred role) */
    float v;                     /* +0x20 the same for the texture v (verified store, inferred role) */
} FootprintVertex;
typedef struct FootprintPrint { FootprintVertex vertex[6]; } FootprintPrint;   /* 216 bytes */

typedef struct FootprintTrail {
    Actor *creature;             /* +0x00 who leaves the prints (verified) */
    Actor *puddle;               /* +0x04 the puddle actor (verified) */
    float step;                  /* +0x08 copied from the puddle data +0x20; the wetness one message uses up (inferred) */
    float fade_rate;             /* +0x0c taken off each print's age every update; copied from the puddle data +0x1c
                                  * (verified: footprint_puddle_update) */
    unsigned char colour_b;      /* +0x10 from puddle data +0x16 (colour, inferred) */
    unsigned char colour_g;      /* +0x11 from puddle data +0x15 */
    unsigned char colour_r;      /* +0x12 from puddle data +0x14 */
    unsigned char colour_a;      /* +0x13 from puddle data +0x18 */
    int *print_effect;           /* +0x14 per creature kind / type: the word a footprint-effect global holds; 0 none (verified) */
    int print_effect_value;      /* +0x18 what that points at (verified) */
    float age[32];               /* +0x1c each print's remaining strength, 1.0 new; footprint_puddle_update takes fade_rate off it each update and clears the print below 0.004 (verified) */
    FootprintPrint prints[32];   /* +0x9c the prints' meshes (verified) */
    int next_print;              /* +0x1b9c the slot the next print takes, 0 to 31 (verified: footprint_add) */
    int print_count;             /* +0x1ba0 prints laid, counted up to 31; cleared when claimed (verified:
                                  * footprint_add) */
    unsigned int claimed_at;     /* +0x1ba4 the update counter when it was claimed; the oldest is taken first (verified) */
    float wetness;               /* +0x1ba8 what is left of the puddle for this trail (inferred) */
    int in_use;                  /* +0x1bac 1 on the trail just found or claimed, 0 on the others the search passed (verified) */
    int has_effect;              /* +0x1bb0 1 when the trail was claimed with a print effect; footprint_add does
                                  * nothing when 0 (verified) */
} FootprintTrail;

#define FOOTPRINT_TRAILS 8
extern FootprintTrail footprint_trails[FOOTPRINT_TRAILS] AT(0x350908);

/* Puddle actor data (actor +0x168 on): only the words footprint_trail_for copies. */
#define PUDDLE_STEP(a)      ACTOR_FIELD(a, float, 0x168 + 0x20)
#define PUDDLE_FIELD_0C(a)  ACTOR_FIELD(a, float, 0x168 + 0x1c)
#define PUDDLE_COLOUR_R(a)  ACTOR_FIELD(a, unsigned char, 0x168 + 0x14)
#define PUDDLE_COLOUR_G(a)  ACTOR_FIELD(a, unsigned char, 0x168 + 0x15)
#define PUDDLE_COLOUR_B(a)  ACTOR_FIELD(a, unsigned char, 0x168 + 0x16)
#define PUDDLE_COLOUR_A(a)  ACTOR_FIELD(a, unsigned char, 0x168 + 0x18)
#define PUDDLE_DECAY(a)     ACTOR_FIELD(a, float, 0x194)   /* wetness lost each update (verified) */
#define PUDDLE_REGION(a)    ACTOR_FIELD(a, int, 0x18c)     /* a region id, else 0: creatures inside it step in the puddle (verified use) */
#define PUDDLE_RANGE(a)     ACTOR_FIELD(a, float, 0x190)   /* creatures within this distance step in it (verified use) */
#define PUDDLE_WETNESS(a)   ACTOR_FIELD(a, float, 0x198)   /* remaining wetness, 1.0 at init (verified) */

/* The footprint-effect words per creature kind / type (0x3c111c...: data the
 * game fills; their meaning is open). */
extern int *footprint_effect_player AT_ABS(0x3c111c);   /* kind 5 */
extern int *footprint_effect_type3 AT_ABS(0x3c1120);    /* type 3 */
extern int *footprint_effect_type1a AT_ABS(0x3c1124);   /* type 0x1a */
extern int *footprint_effect_type19 AT_ABS(0x3c1128);   /* type 0x19 */

/* A vertex colour passed by value, in memory order b, g, r, a (inferred from footprint_set_quad). */
typedef struct FootprintColour { unsigned char b, g, r, a; } FootprintColour;
void footprint_set_quad(FootprintVertex *vertex, FootprintColour colour, float u, float v, float x, float y, float z);   /* 0x1b24c0: fills a vertex's pos, colour, u and v (inferred) */
FootprintTrail *footprint_trail_for(Actor *creature, Actor *puddle);   /* 0x1b2520 */
void footprint_add(Actor *creature, FootprintTrail *trail, int data);   /* 0x1b26e0 */
void footprint_puddle_update(Actor *puddle);                             /* 0x1b2d48 */
void footprint_puddle_delete(Actor *puddle);                           /* 0x1b2b60 */
void footprint_puddle_init(Actor *puddle);                             /* 0x1b2c40 */
void footprint_puddle_free(void);                                      /* 0x1b2c50 */
int footprint_puddle_message(Actor *puddle, Actor *creature, int message, int data);   /* 0x1b2c68 */

#endif
