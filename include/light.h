/* light.h: the Light actors (kind 17, types 0x54-0x59) and the Ambience
 * volumes (kind 34): their data blocks, which start at actor +0x168, and the
 * RenderWare light calls. Property word N is at block offset 4N (the port's
 * world-rules.md, "Light and atmosphere"). Offsets are from the disassembly
 * (verified) unless marked. */
#ifndef LIGHT_H
#define LIGHT_H
#include "rlh.h"
#include "actor.h"
#include "gameplay.h"
#include "trigger.h"
#include "path.h"
#include "camera_actor.h"
#include "world.h"
#include "system.h"

#define LIGHT_TYPE_POINT     0x55   /* RenderWare point light (verified) */
#define LIGHT_TYPE_SPOT      0x56   /* spot light, cone angle in degrees (verified) */
#define LIGHT_TYPE_SOFT_SPOT 0x57   /* soft spot (verified) */
#define LIGHT_TYPE_AMBIENT   0x59   /* the room ambient colour (verified) */

#define LIGHT_FLAG_WORLD     0x2    /* word 7 bit 1: a RenderWare light in its world section (verified) */

typedef struct LightData {
    char unknown_00[0x04];       /* +0x00 word 0, the model word of the common block head; nothing reads it for a light
                                  * (verified: no use) */
    int section;                 /* +0x04 world section the light is in; -1 none yet (verified) */
    char unknown_08[0x04];       /* +0x08 word 2, the draw flags of the common block head; nothing reads it through
                                  * this view (verified: no use) */
    int type;                    /* +0x0c LIGHT_TYPE_* (verified; same as actor.type) */
    char unknown_10[0x04];       /* +0x10 word 4: nothing reads it (verified: no use) */
    int flag_a;                  /* +0x14 trigger that must be set (verified) */
    int flag_b;                  /* +0x18 second trigger that must be set (verified) */
    unsigned int flags;          /* +0x1c word 7, LIGHT_FLAG_* (verified bit 2) */
    int colour;                  /* +0x20 word 8: three packed bytes (verified) */
    int colour2;                 /* +0x24 word 9: the dim colour; written by light_message (verified) */
    float intensity;             /* +0x28 word 10 (verified) */
    float min_brightness;        /* +0x2c word 11 (inferred) */
    float radius;                /* +0x30 word 12 (verified) */
    int cone;                    /* +0x34 word 13: cone angle in degrees, an int (verified) */
    int anim;                    /* +0x38 word 14: animation start phase, 0 steady (verified) */
    int flicker;                 /* +0x3c word 15: nonzero: each phase end repeats the phase only 4 times in 100 by chance (light_animate; verified use, role inferred) */
    float phase_length[4];       /* +0x40 seconds of animation phases 1..4 (light_phase_duration; verified) */
    float phase_time;            /* +0x50 seconds into the current phase (light_phase_intensity; verified use, role inferred) */
    char unknown_54[0x04];       /* +0x54 word 21: nothing in the game's code reads or writes it (verified: no use) */
    int refresh_only_global;     /* +0x58 word 22: when set the world light's colour is refreshed only while light_refresh_flag is (inferred) */
    int one_shot;                /* +0x5c word 23: nonzero: when a phase ends while on, the light plays its off sound, switches itself off and wakes its linked light (light_animate; verified use, role inferred) */
    int link;                    /* +0x60 declaration index of a light that takes over when this ambient goes off; -1 none (verified use, role inferred) */
    int start_effect;            /* +0x64 word 25: nonzero: entering the lit phase starts effect-container effect (light_animate; verified use, role inferred) */
    char unknown_68[0x10];       /* +0x68 words 26 to 29: nothing reads them (verified: no use) */
    int link_id;                 /* +0x78 the id matanim_cmd_link_actor_entry matches a colour entry's link value against (verified use; role inferred) */
    int mono;                    /* +0x7c nonzero: matanim_rgb_update's mode 3 takes the brightest channel for all three (verified use; role inferred) */
    int on_sound;                /* +0x80 word 32: the looping sound started when the lit phase begins (light_animate; verified use, role inferred) */
    int off_sound;               /* +0x84 word 33: played when the lit phase ends (verified use, role inferred) */
    int exclude_kinds[3];        /* +0x88 words 34-36: the first three of the four actor kinds the light does not
                                  * light, word 37 (+0x94) the fourth (verified use: actor_select_lights reads
                                  * words 34-45 this way) */
    int exclude_kind_4;          /* +0x94 word 37: the fourth actor kind the light does not light; 0x30 also skips the
                                  * room-ambient multiply (verified: actor_select_lights, light_update) */
    int exclude_types[4];        /* +0x98 words 38 to 41: actor types it does not light, 0 an unused slot (verified:
                                  * actor_select_lights) */
    int skip_decl[4];            /* +0xa8 words 42-45 the declaration indices the light does not light, -1 an empty slot (verified use: actor_select_lights reads them; weapon_muzzle_fx sets all four to -1) */
    int packed_colour;           /* +0xb8 colour last given to the world light, bytes 0xBBGGRR (verified) */
    void *world_light;           /* +0xbc the RenderWare light; 0 none (verified) */
    int on;                      /* +0xc0 (verified) */
    int sound_handle;            /* +0xc4 the looping sound (verified) */
} LightData;

typedef struct AmbienceData {
    char unknown_00[0x14];       /* +0x00..+0x13 the block's first five words (model, world section, draw flags, type,
                                  * spawner in the kinds that use them); nothing reads them through this view
                                  * (verified) */
    int flag_a;                  /* +0x14 word 5: trigger that must be set (verified) */
    int flag_b;                  /* +0x18 second trigger that must be set (verified) */
    int flags;                   /* +0x1c word 7: passed to the room ambient (verified) */
    int target;                  /* +0x20 word 8: declaration index of the only actor it lights; -1 any (verified) */
    int colour;                  /* +0x24 word 9 (verified) */
    float intensity;             /* +0x28 word 10 (verified) */
    float radius;                /* +0x2c word 11: 0 = the whole room (verified) */
    float inner;                 /* +0x30 word 12: inner fraction (verified) */
    int skip_kinds[4];           /* +0x34 words 13-16: kinds the volume does not light, 0 an unused slot (verified: ambience_for_actor) */
    int skip_types[4];           /* +0x44 words 17-20: actor types it does not light, 0 an unused slot (verified: ambience_for_actor compares them with Actor.type) */
    int skip_actors[4];          /* +0x54 words 21-24: declaration indices it does not light, -1 an unused slot (verified: ambience_for_actor) */
    int on;                      /* +0x64 (verified) */
} AmbienceData;

/* The room ambient record set_room_ambient takes (0x18 bytes; the field
 * roles are the port's notes: colour, intensity, radius 20.0, flags, owner). */
typedef struct RoomAmbient {
    int colour;                  /* +0x00 (verified) */
    float intensity;             /* +0x04 (verified) */
    float radius;                /* +0x08 20.0 (verified) */
    float intensity2;            /* +0x0c the intensity again (verified) */
    int flags;                   /* +0x10 (verified) */
    Actor *owner;                /* +0x14 (verified) */
} RoomAmbient;

/* The record message 0xc of an ambience fills in for the actor that asks
 * (ambience_for_actor 0x128b28 sends it; verified from ambience_message). */
typedef struct AmbienceQuery {
    int colour;                  /* +0x00 out: the volume's colour (verified) */
    float intensity;             /* +0x04 out: its intensity at the actor (verified) */
    float radius;                /* +0x08 in: the best radius so far; out: this volume's (verified) */
    float outside_intensity;     /* +0x0c in: the intensity to fade towards (verified) */
} AmbienceQuery;

extern RoomAmbient default_room_ambient AT(0x412520);
extern float room_ambient_colour[3] AT(0x2cecb0);   /* the global ambient colour set_ambient_colour writes (the port's notes) */
extern int light_refresh_flag AT(0x40f960);         /* gp-0x7610; read by light_update, writer unknown (open) */
extern int ambient_colour_locked AT(0x40f964);      /* gp-0x760c; while nonzero set_ambient_colour changes nothing (verified; who sets it open) */

/* A RenderWare object header: type, subtype, flags, private flags, parent. */
typedef struct RwObject {
    unsigned char type, subtype, flags, private_flags;
    void *parent;                /* +0x04 the frame (verified: light_release) */
} RwObject;

void *RwFrameCreate(void);                                   /* 0x243700 */
int RwFrameDestroy(void *frame);                             /* 0x243758: returns RenderWare's success flag (verified: declared void, world_lights_destroy is 2 words off) */
void *RwFrameTranslate(void *frame, RwV3d *translation, int combine);   /* 0x243160 */
void frame_set_matrix(RwMatrix *source, void *frame_matrix); /* 0x1cfc18: copies a matrix into a frame's (inferred) */
void *RpLightCreate(int type);                               /* 0x21f238 */
void RpLightDestroy(void *light);                            /* 0x21f318 */
void RpLightSetRadius(void *light, float radius);            /* 0x21f378 */
void *RpLightSetColor(void *light, RwV3d *colour);           /* 0x21f3b8: returns the light (RenderWare) */
void RpLightSetConeAngle(void *light, float degrees);        /* 0x21f418 */
void rw_object_set_frame(void *light, void *frame);          /* 0x2481c0 */
void *RpWorldForAllLights(void *world, void *(*callback)(void *light, void *data), void *data);   /* 0x2244b8: calls callback on each light of the world until it returns 0 (inferred) */
void *light_find_ambient_cb(void *light, void *data) AT_FN(0x1e87f0);   /* the second routine in light_current_colour's export range (0x1e87f0): stores the light in found_ambient_light and returns 0 when its subtype byte (+1) is 2 (ambient, RpLightCreate(2)), else returns the light (verified: disassembly) */
extern void *found_ambient_light AT(0x4112f4);               /* the ambient light light_find_ambient_cb found; section_set_ambient_light clears it before the search (verified) */
void *light_find_any_cb(void *light, void *data) AT_FN(0x1e8810);   /* the third routine in light_current_colour's export range (0x1e8810): stores the light in found_ambient_light (the same global) and returns 0, so RpWorldForAllLights stops at the first light of any kind; section_remove_lights uses it (verified: disassembly) */
void *RpWorldAddLight(void *world, void *light);             /* 0x2257b0 */
void *RpWorldRemoveLight(void *world, void *light);          /* 0x225850 */

RwV3d *light_current_colour(RwV3d *out, int colour, float intensity);   /* 0x1e86a0: packed colour x intensity / 255 (inferred) */
void set_ambient_colour(int refresh, float red, float green, float blue);   /* 0x152178 */
void set_room_ambient(RoomAmbient *record);                  /* 0x1e9fd8 */
void light_set_ambience_colour(void *light, int colour, float intensity);   /* 0x1e93d0: when the light is not 0, gives it the colour light_current_colour makes from colour and intensity, each channel then scaled by room_ambient_colour (verified: disassembly; ambience_set_current passes the fifth world light, its colour and intensity on to it) */
void section_remove_lights(int section);                     /* 0x1e8d98: removes and destroys every light of the section's world (verified) */
void sections_set_ambient_light_all(int swap);               /* 0x1e8918: section_set_ambient_light for every section that has a world, with the current room ambient (argument: the flag section_set_ambient_light takes; roles inferred) */
void section_ambient_light_create(void *world);              /* 0x1e8820: creates an ambient RenderWare light (colour black, flag byte 0) and adds it to the world (verified) */
void RwFrameAddChild(void *parent, void *child);             /* library 0x243558 */
void camera_light_setup(void);                               /* 0x1e8fd0 */
extern RoomAmbient room_ambient AT(0x517040);                /* the room ambient set_room_ambient keeps (verified: it copies its record here) */
void section_set_ambient_light(void *world, int swap, int colour, float intensity);   /* 0x1e8888: sets the ambient light of a section's world (arguments from set_room_ambient's call: a0 world, a1 flag, a2 colour, f12 intensity; verified; roles inferred) */
void lights_statics_init(void);                              /* 0x1e8400: the emptied static constructor of a 64 x 3 array; only its counting loops are left (inferred) */
void ambience_copy_default(RoomAmbient *out);                /* 0x1e8448: copies the default record at 0x517040 into *out (verified) */
void ambience_set_current(int colour, float intensity);        /* 0x1e9fa0: sets the current ambience colour and intensity (arguments verified from its disassembly: a0 stored, f12 stored and passed on) */
void ambience_init(Actor *actor);                            /* 0x128630 */
void ambience_release(Actor *actor);                         /* 0x128a80 */
void ambience_for_actor(Actor *actor, RoomAmbient *out);     /* 0x128b28: fills *out with the colour, the intensity at the actor and the radius of the first volume that lights it (the record is the room ambient's shape; only the first three words are read on) */
void actor_apply_ambience(Actor *actor);                     /* 0x18eb08: gives the actor the ambience volume that lights it (ambience_for_actor, then ambience_set_current with its colour and intensity) */
float light_phase_duration(int phase, LightData *data);      /* 0x127698 */
int light_next_phase(Actor *actor);                          /* 0x1276e0 */
float light_phase_intensity(Actor *actor, float seconds);    /* 0x1277a0 */
void light_mix_colour(RwV3d *a, RwV3d *b, RwV3d *out, int ambient, float t, float unused, float u);   /* f13 is passed (the light's intensity) and never read (verified) */   /* 0x127850 */
void light_animate(Actor *actor);                            /* 0x127910 */
float colour_luminance(float a, float b, float c);          /* 0x128ae8: a*0.59 + b*0.3 + c*0.11 (verified) */

int light_make_world_light(Actor *actor);                    /* 0x127d50 */
void light_release(Actor *actor);                            /* 0x1285a0 */
int light_message(Actor *actor, Actor *sender, int message, int *data, int data2);   /* 0x128350 */

/* One of the four light slots the actors share, 24 bytes at 0x2b7858: the RenderWare lights of each kind
 * the winner of the slot may set, and the frame they sit in (actor_light_slot_setup; verified offsets). */
typedef struct LightSlot {
    void *light;                 /* +0x00 the light of the kind in use this frame; 0 none */
    void *point;                 /* +0x04 the point light (type 0x55) */
    void *directional;           /* +0x08 the directional light (type 0x54) */
    void *spot;                  /* +0x0c the spot light (type 0x56) */
    void *soft_spot;             /* +0x10 the soft spot light (type 0x57) */
    void *frame;                 /* +0x14 the frame all of them are in */
} LightSlot;
extern LightSlot actor_light_slots[4] AT(0x2b7858);
extern void *extra_world_light AT(0x410954);   /* a fifth light world_lights_for_atomic adds after the slots' (role open) */

float actor_light_slot_setup(int slot, Actor *light, unsigned int tint);   /* 0x129218: sets slot's light from the Light actor, times tint (bytes 0xBBGGRR); returns its intensity x luminance, 0 when the slot has no light of its kind (verified) */
void actor_select_lights(Actor *self);                     /* 0x129618: chooses the lights nearest an actor's model and gives them the actor's slots (src/actor_select_lights.c) */
void world_lights_create(void);                             /* 0x129008: makes the four slots' frame and lights when the base world is loaded (verified) */
void world_lights_destroy(void);                            /* 0x129150: destroys them (verified) */
void world_lights_for_atomic(RwMatrix *inverse, void *sphere, float scale, float inverse_scale);   /* 0x128f48: applies the world lights to an atomic (arguments from atomic_apply_world_lights; roles inferred) */

/* One of the four lights kept: the Light actor and its score (for a box, the squared distance from its
 * centre), lower first (verified: the comparison, the insert and the memmove below). */
typedef struct LightNear {
    Actor *light;                /* +0x00 the Light actor */
    float score;                 /* +0x04 lower is nearer */
} LightNear;

/* The original's one 16-byte scratch slot: the vector to the light while the
 * lights are scored, then the light colour the slots are cleared with. */
typedef union LightScratch {
    RwV3d offset;
    RwRGBAReal colour;
} LightScratch;

#endif
