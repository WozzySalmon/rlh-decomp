/* lightning.h: the Lightning actor (kind 78): bolts along a path, with a
 * travelling window and contact damage. Offsets from the disassembly of
 * lightning_update (verified); roles from the port's world-rules.md and
 * ch1-rules.md 5b ("words" are script words). */
#ifndef LIGHTNING_H
#define LIGHTNING_H
#include "rlh.h"
#include "actor.h"

typedef struct LightningByte { unsigned char value; char pad[3]; } LightningByte;   /* a word whose low byte is used */

typedef struct LightningData {
    char unknown_00[0x14];       /* +0x00 script words 0 to 4; the lightning code does not read them (verified:
                                  * lightning_init, lightning_update) */
    int trigger_a;               /* +0x14 (actor +0x17c) trigger flag; it is on while both flags are set (verified) */
    int trigger_b;               /* +0x18 (actor +0x180) second trigger flag (verified) */
    char unknown_1c[0x1c];       /* +0x1c words 7 to 13; the lightning code does not read them (verified, as +0x00) */
    LightningByte colour_a[4];   /* +0x38 (actor +0x1a0, words 14-17) core colour: byte 0 of the colour is word 17's (verified) */
    LightningByte colour_b[4];   /* +0x48 (actor +0x1b0, words 18-21) edge colour, same order (verified) */
    float half_width;            /* +0x58 (actor +0x1c0, word 22) bolt half-width (verified) */
    float step_base;             /* +0x5c (actor +0x1c4, word 23) bolt_set_step_base; role open */
    float shape;                 /* +0x60 (actor +0x1c8, word 24) bolt_set_shape (verified) */
    float jitter;                /* +0x64 (actor +0x1cc, word 25) bolt_set_jitter (verified) */
    float life;                  /* +0x68 (actor +0x1d0, word 26) bolt life in updates; passed /30 (verified) */
    float flicker_rate;          /* +0x6c (actor +0x1d4, word 27) added to the phase each update (verified) */
    float segment_updates;       /* +0x70 (word 28) updates the window takes per path segment: window_speed is 1 over
                                  * it, 1000 when 0 (verified: lightning_init) */
    float damage;                /* +0x74 (actor +0x1dc, word 29) damage per update (verified) */
    int path;                    /* +0x78 (actor +0x1e0, word 30) first path node index, -1 none (verified) */
    char unknown_7c[0x14];       /* +0x7c words 31 to 35; the lightning code does not read them (verified, as +0x00) */
    int damage_on;               /* +0x90 (actor +0x1f8, word 36) (verified) */
    char unknown_94[0x04];       /* +0x94 word 37; the lightning code does not read it (verified, as +0x00) */
    int sound;                   /* +0x98 (actor +0x200) the loop sound's handle (verified) */
    float window_speed;          /* +0x9c (actor +0x204) added to both window ends each update (verified use; set by lightning_init, open) */
    float phase;                 /* +0xa0 (actor +0x208) flicker phase: a bolt set each time it passes 1 (verified) */
    float head;                  /* +0xa4 (actor +0x20c) front of the travelling window, in path segments (verified) */
    float tail;                  /* +0xa8 (actor +0x210) back of the window (verified) */
    int was_on;                  /* +0xac (actor +0x214) on at the last update (verified) */
} LightningData;
#define LIGHTNING(a) ((LightningData *)((char *)(a) + 0x168))

/* The loop sound's two floats, read at gp-0x6830 and gp-0x682c (verified;
 * values and roles open: volume and fade, by how they are passed). */
extern float lightning_sound_volume AT(0x410740);
extern float lightning_sound_fade AT(0x410744);

void lightning_init(Actor *actor);                                                    /* 0x1d3520 */
void lightning_update(Actor *actor);                                                  /* 0x1d3820 */
/* What a bolt segment strikes (inferred from function-notes): writes the actor to *hit. */
int lightning_segment_hit(Actor *actor, RwV3d *start, RwV3d *end, Actor **hit, RwV3d *point, RwV3d *normal);   /* returns 0 (verified) */
float segment_param_xz(RwV3d *start, RwV3d *end, RwV3d *point);   /* the closest point's fraction along start -> end in x and z (inferred) */

#endif
