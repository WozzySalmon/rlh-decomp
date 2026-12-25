/* ammo.h: the projectile ("ammo") actor, kind 0x13. Its record follows the
 * Actor from +0x168; ammo_create builds it as a 0xcc-byte template that
 * actor_create copies there, ammo_defaults fills the per-type defaults and
 * ammo_init finishes it. Offsets below are from the record's start (add
 * 0x168 for the actor); verified from the disassembly unless marked. */
#ifndef AMMO_H
#define AMMO_H
#include "rlh.h"
#include "actor.h"
#include "renderware.h"
#include "maths.h"

#define AMMO_RECORD_SIZE 0xcc   /* verified: ammo_create clears 204 bytes */

typedef struct AmmoRecord {
    int model;                   /* +0x00 model group, chosen by ammo_create from the type (110->115, 113->114,
                                  * 114->122, 115->112, 116->123, 118->125, 119->116, 129->127, 293->113, else 0)
                                  * (verified: item_init) */
    int section;                 /* +0x04 the actor's world section (actor +0x16c); ammo_init sets -1, none yet
                                  * (verified: ACTOR_WORLD_SECTION) */
    int word2;                   /* +0x08 (actor +0x170) cleared by ammo_init; no projectile code reads it (verified) */
    int type;                    /* +0x0c the projectile type, 110..293 (ammo_create stores it; ammo_defaults switches on it) */
    char unknown_10[0x04];       /* +0x10 nothing uses it by name; its meaning is open */
    int stack_count;             /* +0x14 an item's stack count: item_message, which ammo_message falls back to, reads
                                  * it (inferred) */
    float pickup_size;           /* +0x18 set by item_init, which ammo_init calls (verified) */
    int damage;                  /* +0x1c damage of a hit (verified: ammo_detonate) */
    int hit_type;                /* +0x20 type of the hit message (verified: ammo_detonate) */
    int damage2;                 /* +0x24 second hit's damage, sent with flag 0x20000000 (verified: ammo_detonate) */
    int hit_type2;               /* +0x28 second hit's type (verified: ammo_detonate) */
    float blast_radius;          /* +0x2c blast radius; 0 or less: a direct hit only (verified: ammo_detonate) */
    float blast_inner;           /* +0x30 radius of full damage (verified: ammo_detonate) */
    int falloff;                 /* +0x34 damage lost per unit beyond blast_inner (verified: ammo_detonate) */
    int range;                   /* +0x38 how far it flies (units); ammo_init: life in updates = range / speed * 30 (inferred) */
    float speed;                 /* +0x3c speed (verified use: velocity = speed * direction) */
    char life_seconds[0x04];     /* +0x40 the shot's life in seconds, a float word: weapon_lob_for_creature stores its life argument here and, as updates, in life_frames; nothing reads it (inferred) */
    unsigned int flags;          /* +0x44 behaviour bits: 1 aimed along the holder's forward (with 8: a bell-curve arc 45 degrees up, else 15), 2 no velocity, 0x80 no life limit, 0x800 sets class bit 0x40 on the actor (verified tests; meanings inferred) */
    unsigned int tint;           /* +0x48 packed colour the shot carries: the weapon's tint, or 0xffffff for a plain one (weapon_spawn_projectile; verified, role inferred) */
    float lob_angle;             /* +0x4c degrees up a lobbed shot flies at (verified: ammo_lob_at_target) */
    float fx_amount;             /* +0x50 amount of the model's material effect with flag 0x800 (verified:
                                  * weapon_projectile_first_update) */
    float heading_weight;        /* +0x54 weight of the current heading against the way to the target when steering
                                  * (verified: ammo_steer_to_target) */
    float beam_length;           /* +0x58 longest the shot's beam is drawn (verified: ammo_update,
                                  * weapon_projectile_first_update) */
    float beam_width;            /* +0x5c the shot's beam width (verified: weapon_projectile_first_update) */
    int spawn_sound;             /* +0x60 the sound ammo_message plays when types 121 and 122 are placed (verified use; role inferred) */
    int hit_sound;               /* +0x64 impact sound (verified: ammo_update) */
    int life_frames;             /* +0x68 updates it lives (ammo_init), -1 for ever (verified) */
    int light;                   /* +0x6c the light actor that travels with the shot (types 110 and 118), 0 none; moved
                                  * with it and deleted when it ends (verified: ammo_message, ammo_move_*, ammo_update) */
    RwV3d velocity;              /* +0x70 per-update move: speed times the direction (verified: ammo_init) */
    int spin;                    /* +0x7c degrees of spin per update, read as a float (verified: ammo_move_ballistic) */
    int trail;                   /* +0x80 handle of its particle / smoke trail, -1 none (verified: ammo_init stores particle_trail_alloc / smoke_trail_alloc results) */
    int trail2;                  /* +0x84 second effect handle ammo_release stops (effect_stop); set elsewhere (verified use, role inferred) */
    int distance_flown;          /* +0x88 a float: units flown, plus speed/30 each straight update; also the longest
                                  * the beam is drawn (verified: ammo_move_straight, ammo_update) */
    int beam;                    /* +0x8c beam handle + 1, 0 none; ammo_release calls beam_release(beam - 1) (verified) */
    char unknown_90[0x04];       /* +0x90 nothing in the game's code found touching it (inferred) */
    Actor *homing_target;        /* +0x94 the actor a homing projectile (flag 0x1000) circles to; weapon_nearest_target sets it, 0 clears the flag (verified use) */
    int alt_shot;                /* +0x98 nonzero for an alternate shot, so the alt_ impact sounds are tried first;
                                  * ammo_message also sets 1 for types 113 and 118 (verified) */
    char unknown_9c[0x04];       /* +0x9c nothing in the game's code found touching it (inferred) */
    int alt_hit_sound;           /* +0xa0 impact sound when alt_shot (verified: ammo_update) */
    int creature_hit_sound;      /* +0xa4 impact sound on an NPC or creature (verified: ammo_update) */
    int alt_creature_hit_sound;  /* +0xa8 the same when alt_shot (verified: ammo_update) */
    int flight_sound;            /* +0xac sound started on the shot into sound_loop and stopped when it ends (verified:
                                  * weapon_spawn_projectile, ammo_update) */
    int sound_loop;              /* +0xb0 handle of the flight sound, stopped by ammo_update when the projectile ends (verified use) */
    int word_b4;                     /* +0xb4 707 for type 128 only; role open */
    int word_b8;                     /* +0xb8 1 for type 128 only; role open */
    float field_bc;                   /* +0xbc 1.5 for type 128 only; role open */
    int fx_a;                    /* +0xc0 special_fx_spawn's second argument at release when flags & 0x20000 (verified; role open) */
    int fx_b;                    /* +0xc4 its first argument (verified; role open) */
    float fx_scale;              /* +0xc8 its float argument (verified; role open) */
} AmmoRecord;

typedef struct Ammo {
    Actor actor;
    AmmoRecord r;                /* +0x168 */
} Ammo;

/* Colours (RGBA bytes) of the trails ammo_init starts (verified addresses). */
extern unsigned char ammo_colour_type127_a[4] AT(0x40f8f8);
extern unsigned char ammo_colour_type127_b[4] AT(0x40f900);
extern unsigned char ammo_colour_type119_a[4] AT(0x40f908);
extern unsigned char ammo_colour_type119_b[4] AT(0x40f910);
extern unsigned char ammo_smoke_colour_a[4] AT(0x40f918);
extern unsigned char ammo_smoke_colour_b[4] AT(0x40f920);

void ammo_defaults(AmmoRecord *record);    /* 0x14a558 */
/* The per-type default sets ammo_defaults tail-calls: one routine for each type, unnamed in the export (each sits
 * between weapon_message's end and ammo_defaults, reached only by the switch's j; verified: the jump table at
 * 0x3f6bc0 and each routine's stores; their C is in src/weapon_message.c, which holds the whole range).
 * The address is the table's entry for the type. */
void ammo_defaults_110(AmmoRecord *record) AT_FN(0x14a388);   /* range 600, flight_sound 464, flags 0x8500 (verified: its words) */
void ammo_defaults_112(AmmoRecord *record) AT_FN(0x14a540);   /* creature_hit_sound = hit_sound = 291, flags 2 (verified: its words) */
void ammo_defaults_113(AmmoRecord *record) AT_FN(0x14a320);   /* verified: its words */
void ammo_defaults_114(AmmoRecord *record) AT_FN(0x14a4f8);   /* verified: its words */
void ammo_defaults_115(AmmoRecord *record) AT_FN(0x14a0c8);   /* verified: its words */
void ammo_defaults_116(AmmoRecord *record) AT_FN(0x14a120);   /* verified: its words */
void ammo_defaults_117(AmmoRecord *record) AT_FN(0x149ec0);   /* verified: its words */
void ammo_defaults_118(AmmoRecord *record) AT_FN(0x149f08);   /* verified: its words */
void ammo_defaults_119(AmmoRecord *record) AT_FN(0x14a3f8);   /* verified: its words */
void ammo_defaults_120(AmmoRecord *record) AT_FN(0x14a1c0);   /* verified: its words */
void ammo_defaults_123(AmmoRecord *record) AT_FN(0x14a4b0);   /* verified: its words */
void ammo_defaults_125(AmmoRecord *record) AT_FN(0x14a288);   /* verified: its words */
void ammo_defaults_126(AmmoRecord *record) AT_FN(0x14a2d0);   /* verified: its words */
void ammo_defaults_127(AmmoRecord *record) AT_FN(0x14a228);   /* verified: its words */
void ammo_defaults_128(AmmoRecord *record) AT_FN(0x14a440);   /* verified: its words */
void ammo_defaults_129(AmmoRecord *record) AT_FN(0x14a058);   /* verified: its words */
void ammo_defaults_131(AmmoRecord *record) AT_FN(0x149f70);   /* verified: its words */
void ammo_defaults_133(AmmoRecord *record) AT_FN(0x149fd8);   /* verified: its words */
void ammo_defaults_293(AmmoRecord *record) AT_FN(0x14a168);   /* verified: its words */
Actor *ammo_create(int type, RwV3d *position, void *matrix);   /* 0x14b6f8 */
void ammo_init(Ammo *ammo);                /* 0x14bb20 */


void ammo_release(Actor *actor);           /* 0x14f448 */
void ammo_update(Actor *actor);            /* 0x14ddb0 */
void ammo_detonate(Actor *actor, AmmoRecord *record);   /* 0x14aa88 */
void ammo_move_straight(Actor *actor);     /* 0x14d068 */
void ammo_move_ballistic(Actor *actor);    /* 0x14c060 */
void weapon_projectile_first_update(Actor *actor);   /* 0x14d758 */
/* Fields past the record that ammo code reads (the actor is bigger than Ammo; verified offsets). */
#define AMMO_ACTOR_0X270(a)     ACTOR_FIELD(a, unsigned int, 0x270)   /* ammo_update: under 2 picks the smoke trail's strength (role open) */
#define AMMO_TARGET(a)          ACTOR_FIELD(a, Actor *, 0x27c)        /* the actor it homes on / hit; its life running out clears it (verified use) */
#define AMMO_DISTANCE_FLOWN(r)          (*(float *)&(r)->distance_flown)              /* +0x88 read as a float (the beam length; verified use) */
#define AMMO_AIM_POINT(a)       ACTOR_FIELD(a, RwV3d, 0x280)          /* the tangent point a homing projectile steers to (weapon_projectile_first_update; verified) */
extern unsigned int ammo_last_tint AT(0x40f8d4);   /* the tint last painted into a type 114 model's vertices (verified use) */
int anim_copy_pose(void *from, void *to);    /* 0x1c18a8: 1 when it copied, else 0 (verified); args from weapon_lob_for_creature's one call: the creature's animation, then the shot's (roles inferred) */
void ammo_contact(Actor *ammo, Actor *other);   /* 0x14f818: contact handler (args inferred) */
void weapon_nearest_target(Actor *ammo);                /* 0x14a638 */
int tangent_points_to_circle_xz(RwV3d *from, RwV3d *centre, RwV3d *out_a, RwV3d *out_b, float radius);   /* 0x1b9818 (args inferred) */
void actor_fx_pipeline_set(void *model, float amount, unsigned int colour);   /* 0x1c2690 (args inferred) */
extern RwRGBA ammo_blast_colour_a AT_ABS(0x40f8b0);   /* the colours of a blast with no tint (verified use: ammo_detonate) */
extern RwRGBA ammo_blast_colour_b AT_ABS(0x40f8b8);
extern RwRGBA ammo_blast24_colour_a AT_ABS(0x40f8c0);   /* the same for type 124 */
extern RwRGBA ammo_blast24_colour_b AT_ABS(0x40f8c8);
void weapon_detonation_effects(Actor *ammo);            /* 0x14a7b0 */
extern RwRGBA ammo_colour_impact AT_ABS(0x40f8d0);   /* the decal colour of a wall hit (verified use: ammo_move_straight) */
extern unsigned char ammo_colour_default_a[4] AT(0x40f8e8);
extern unsigned char ammo_colour_default_b[4] AT(0x40f8f0);
void particle_set_colour_range(unsigned char *a, unsigned char *b);   /* 0x1c36f8: stores the two colours (r, g, b, a bytes) as floats in the particle colour range below, in b, g, r, a order (verified) */
extern float particle_colour_range_a[4] AT(0x38b250);   /* the range's start, floats b, g, r, a (verified: particle_set_colour_range) */
extern float particle_colour_range_b[4] AT(0x38b260);   /* the range's end (verified) */
int smoke_trail_alloc(int a0, float f12, float f13, unsigned char *a, unsigned char *b);   /* 0x1c6da0 (args inferred) */
void particle_trail_emit(int handle, RwV3d *position, RwV3d *velocity, RwV3d *accel, int count, float f12, float f13, float f14);   /* 0x1c3e80: adds `count` particles to burst `handle` along one update of a point moving with velocity and accel (verified: its definition; the floats are the particles' first three float arguments, roles open) */
void smoke_trail_emit(int handle, RwV3d *position, int count, float f12, float f13, float f14);   /* 0x1c6fd0 (args inferred) */
int particle_missile_exhaust(float cone, float life, float size, float size_rate, RwV3d *position, RwV3d *direction, int count, int handle);   /* 0x1c37b0: adds `count` exhaust particles at position, spread in a cone of `cone` degrees about direction, into burst `handle` (a new burst when negative); returns the burst (arguments verified from the words, roles inferred) */
RwV3d *ammo_homing_move(RwV3d *out, Actor *ammo);      /* 0x14c760: the step of a homing projectile; returns out (verified; args inferred) */
RwV3d *ammo_steer_to_target(RwV3d *out, Actor *ammo);  /* 0x14c538: the step steered at its target; returns out (verified; args inferred) */
void weapon_orient_to_direction(Actor *actor, RwV3d *direction);   /* 0x14bf20 (args inferred) */
void shot_smoke_streak(RwV3d *position, RwV3d *direction, unsigned char *colour, float size, float life, float delay, float growth, float alpha_rate, float u, RwV3d *drift, float v);   /* 0x1df3f8 (verified: src/shot_smoke_streak.c); the pointers come before the floats, and drift before v (verified: explosion_spawn and weapon_muzzle_fx match only so); drift is 0 or a velocity added to every corner's */
int weapon_any_actor_near(RwV3d *position, int owner_is_kind7, float radius);   /* 0x14b548 (args inferred) */
/* special_fx_spawn 0x1d4928: spawns a special-fx actor (ammo_release's after-effect); the integer arguments are AmmoRecord.fx_b and fx_a, then a position, a matrix and the projectile; the float is AmmoRecord.fx_scale (roles open). */
Actor *special_fx_spawn(int fx_b, int fx_a, RwV3d *position, RwV3d *matrix, Actor *source, float duration);   /* 0x1d4928: returns the new actor (verified) */

/* A spent cartridge (kind 0x1b actor; made by weapon_eject_shell), the
 * record at +0x168; ammo_cartridge_update bounces it on its floor. */
typedef struct CartridgeRecord {
    int model;                   /* +0x00 0 from the shell throwers, which set the model after (inferred) */
    int section;                 /* +0x04 world section, -1 from the throwers (verified) */
    char unknown_08[0x0c];       /* +0x08 nothing uses it by name; its meaning is open */
    RwV3d velocity;              /* +0x14 per-update move; y falls by 0.01088889 each update (verified) */
    char unknown_20[0x04];       /* +0x20 both shell throwers store 0; ammo_cartridge_update does not read it
                                  * (verified) */
    float spin;                  /* +0x24 degrees per update about X (2048 steps to a turn; verified) */
    float floor_height;          /* +0x28 it bounces when y goes below (verified) */
    int bounces;                 /* +0x2c bounces so far, deleted at the third floor hit; negative: a delay that counts up to 0 first (verified) */
    int sound;                   /* +0x30 sound played at the first bounce, 0 none (verified) */
} CartridgeRecord;

typedef struct Cartridge {
    Actor actor;
    CartridgeRecord r;           /* +0x168 */
} Cartridge;

void ammo_cartridge_update(Cartridge *cartridge);   /* 0x14f850 */
void ammo_lob_at_target(Actor *actor, Actor *target);   /* 0x14e830: aims the lobbed shot at the point `target` answers message 0x7e with (verified: ammo_message passes AMMO_TARGET) */
int particle_trail_alloc(int count, float life, float size_rate);   /* 0x1c3d78: a particle_burst_alloc slot of `count` particles whose colour steps go from the colour range's start to its end over `life` (verified: its definition) */
void impact_spray(float degrees, RwV3d *position, RwV3d *dir, int count);   /* 0x1c30f8: a spray of `count` particles from position around dir within a cone of `degrees`, then a flash (verified: its definition) */

/* The data block weapon_detonation_effects hands actor_create for the kind 0x35 actor it makes at a
 * blast (0x5c bytes). Kind 0x35 is the Fire (verified: the class table at 0x2b7710, +0x35 x 4, points
 * to the record at 0x2b6fe0 named "Fire", init fire_init and update fire_update), so the block is a
 * fire's record: fire.h's FIRE_ macros name the same words at +0x168 from the actor, and fire_update
 * reads every one of them (verified: its disassembly). The mark is a fire that burns for one second,
 * fades over the next four and then deletes itself: it deals 2/5 of the shot's damage an update to
 * Nick, characters, creatures and vermin within the blast radius, and has no region, no spline and no
 * alarm radius. */
typedef struct DetonationMarkData {
    char unknown_00[0x14];       /* +0x00 the record's head (model, section, ...), left 0 by weapon_detonation_effects'
                                  * memset; fire code names none of it (verified) */
    int trigger_a;               /* +0x14 the fire's trigger A; 0 = always set (verified: trigger_get) */
    int trigger_b;               /* +0x18 the fire's trigger B; 0 = always set (verified: trigger_get) */
    int trigger_c;               /* +0x1c the fire's trigger C, which must be clear: 0xff = never set (verified: fire_update) */
    char alarm_radius[0x04];     /* +0x20 the fire's alarm radius, a float word: 0, so no creature is alarmed (verified: fire_update) */
    float heat_radius;           /* +0x24 the fire's heat radius: the shot's blast radius blast_radius, the reach that burns (verified) */
    char region[0x04];           /* +0x28 the fire's region id: 0, so it burns by radius (verified: fire_update) */
    int burn_count;              /* +0x2c the fire's damage an update: damage / 5 x 2 rounded (verified: FIRE_BURN_COUNT) */
    int burn_value;              /* +0x30 the second word of its message 10: 11, the hit type (verified: FIRE_BURN_VALUE) */
    float lifetime;              /* +0x34 seconds it burns before it fades: 1.0 (verified: FIRE_LIFETIME) */
    int spline;                  /* +0x38 fire.h FIRE_SPLINE, 0: it does not travel (verified) */
    float speed;                 /* +0x3c fire.h FIRE_SPEED (verified) */
    int class_mask;              /* +0x40 the classes it burns: 15 = Nick, characters, creatures, vermin (verified: FIRE_CLASS_MASK) */
    char ramp_up[0x04];          /* +0x44 the ramp-up seconds, a float word: 0, so it starts at full strength (verified: FIRE_RAMP_UP) */
    float duration;              /* +0x48 seconds of the fade: 4.0 (verified: FIRE_DURATION) */
    float timer;                 /* +0x4c fire.h FIRE_TIMER (verified) */
    int flags;                   /* +0x50 fire.h FIRE_FLAGS (verified) */
    float spline_point;          /* +0x54 fire.h FIRE_RAMP: the spline point index (verified) */
    float burn_time;             /* +0x58 fire.h FIRE_BURN_TIME (verified) */
} DetonationMarkData;

float ammo_ballistic_speed(float max_speed, float range, float angle, float height);   /* 0x14e618: the launch speed that covers `range` with the target `height` below the shooter at `angle` degrees under gravity 9.8, by bisection below max_speed (verified) */

#endif
