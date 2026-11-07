/* ammo.h: the projectile ("ammo") actor, kind 0x13. Its record follows the
 * Actor from +0x168; ammo_create builds it as a 0xcc-byte template that
 * actor_create copies there, ammo_defaults fills the per-type defaults and
 * ammo_init finishes it. Offsets below are from the record's start (add
 * 0x168 for the actor); verified from the disassembly unless marked. */
#ifndef AMMO_H
#define AMMO_H
#include "rlh.h"
#include "actor.h"
#include "maths.h"

#define AMMO_RECORD_SIZE 0xcc   /* verified: ammo_create clears 204 bytes */

typedef struct AmmoRecord {
    int shape;                   /* +0x00 set by ammo_create from the type (110->115, 113->114, 114->122, 115->112, 116->123, 118->125, 119->116, 129->127, 293->113, else 0); role open (a model / behaviour code, inferred) */
    int word1;                   /* +0x04 ammo_init sets -1 */
    int word2;                   /* +0x08 ammo_init clears */
    int type;                    /* +0x0c the projectile type, 110..293 (ammo_create stores it; ammo_defaults switches on it) */
    char unknown_10[0x0c];
    int w1c;                     /* +0x1c set by ammo_defaults (0 to 250); role open */
    int w20;                     /* +0x20 set by ammo_defaults (1 to 11); role open */
    int w24;                     /* +0x24 1 for type 133 only; role open */
    int w28;                     /* +0x28 12 for type 133 only; role open */
    float f2c;                   /* +0x2c ammo_defaults (0 to 4); role open */
    float f30;                   /* +0x30 ammo_defaults (0 to 1); role open */
    int w34;                     /* +0x34 ammo_defaults (0, 15 or 20); role open */
    int range;                   /* +0x38 how far it flies (units); ammo_init: life in updates = range / speed * 30 (inferred) */
    float speed;                 /* +0x3c speed (verified use: velocity = speed * direction) */
    char unknown_40[0x04];
    unsigned int flags;          /* +0x44 behaviour bits: 1 aimed along the holder's forward (with 8: a bell-curve arc 45 degrees up, else 15), 2 no velocity, 0x80 no life limit, 0x800 sets class bit 0x40 on the actor (verified tests; meanings inferred) */
    char unknown_48[0x04];
    float f4c;                   /* +0x4c ammo_defaults (15 to 45); role open */
    float f50;                   /* +0x50 0.03 for type 128 only; role open */
    float f54;                   /* +0x54 5.0 for types 110 and 129; role open */
    float f58;                   /* +0x58 ammo_defaults types 120 and 133; role open */
    float f5c;                   /* +0x5c ammo_defaults types 120 and 133; role open */
    char unknown_60[0x04];
    int w64;                     /* +0x64 291 for type 112 only; role open */
    int life_frames;             /* +0x68 updates it lives (ammo_init), -1 for ever (verified) */
    int word6c;                  /* +0x6c ammo_init clears */
    RwV3d velocity;              /* +0x70 per-update move: speed times the direction (verified: ammo_init) */
    int w7c;                     /* +0x7c ammo_defaults clears it for most types */
    int trail;                   /* +0x80 handle of its particle / smoke trail, -1 none (verified: ammo_init stores particle_trail_alloc / smoke_trail_alloc results) */
    int trail2;                  /* +0x84 second effect handle ammo_release stops (effect_stop); set elsewhere (verified use, role inferred) */
    int word88;                  /* +0x88 ammo_init clears */
    int beam;                    /* +0x8c beam handle + 1, 0 none; ammo_release calls beam_release(beam - 1) (verified) */
    char unknown_90[0x14];
    int wa4;                     /* +0xa4 291 for type 112 only; role open */
    char unknown_a8[0x04];
    int wac;                     /* +0xac ammo_defaults (157 to 466) for types with a value; role open */
    char unknown_b0[0x04];
    int wb4;                     /* +0xb4 707 for type 128 only; role open */
    int wb8;                     /* +0xb8 1 for type 128 only; role open */
    float fbc;                   /* +0xbc 1.5 for type 128 only; role open */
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
Actor *ammo_create(int type, RwV3d *position, void *matrix);   /* 0x14b6f8 */
void ammo_init(Ammo *ammo);                /* 0x14bb20 */


void ammo_release(Actor *actor);           /* 0x14f448 */
/* special_fx_spawn 0x1d4928: spawns a special-fx actor (ammo_release's after-effect); the integer arguments are AmmoRecord.fx_b and fx_a, then a position, a matrix and the projectile; the float is AmmoRecord.fx_scale (roles open). */
void special_fx_spawn(float scale, int fx_b, int fx_a, RwV3d *position, RwV3d *matrix, Actor *source);
void beam_release(int handle);             /* 0x1c6d48 */

/* A spent cartridge (kind 0x1b actor; made by weapon_eject_shell), the
 * record at +0x168; ammo_cartridge_update bounces it on its floor. */
typedef struct CartridgeRecord {
    char unknown_00[0x14];
    RwV3d velocity;              /* +0x14 per-update move; y falls by 0.01088889 each update (verified) */
    char unknown_20[0x04];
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

#endif
