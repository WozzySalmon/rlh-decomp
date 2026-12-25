/* bfg.h: the BFG, the boss weapon (actor kind 0x4a = 74; src/bfg_*): a gun actor held by a boss creature and driven
 * by messages. Its data block starts at actor +0x168; offsets here are from that start. The "words" are the port's
 * numbering of the data block (word N at +4N; docs/research/weapon-rules-2.md). Offsets are from the disassembly
 * (verified); roles from the port's notes (inferred). */
#ifndef BFG_H
#define BFG_H
#include "rlh.h"
#include "actor.h"
#include "actor_kind.h"
#include "effect.h"
#include "anim.h"

typedef struct BfgData {
    char unknown_00[0x14];
    float beam_time;             /* +0x14 word 5: seconds a full charge's beam lasts; bfg_beam_update drains the charge by 1/30 s over it (verified use) */
    float beam_charge_time;      /* +0x18 word 6: the charge's fill time in mode 0, seconds; also the overcharge's (verified use) */
    int beam_damage;             /* +0x1c word 7: the beam's damage per update (inferred) */
    int beam_stun;               /* +0x20 word 8: the beam's stun (inferred) */
    int beam_colour;             /* +0x24 word 9: the beam effect's colour (inferred) */
    float beam_width;            /* +0x28 word 10: half the beam's effect size (inferred) */
    int darts_per_charge;        /* +0x2c word 11: darts a full charge gives; a dart's cost and the fire threshold are 1/this (verified use) */
    char unknown_30[0x04];
    float other_charge_time;     /* +0x34 word 13: the charge's fill time in modes other than 0, seconds (verified use) */
    char unknown_38[0x04];
    int dart_damage;             /* +0x3c word 15 (verified use: copied into the dart gun and its record) */
    int dart_damage2;            /* +0x40 word 16: the dart's second damage (inferred) */
    int dart_tint;               /* +0x44 word 17: the dart record's tint, also the dart gun's word 8 (inferred) */
    float dart_word_18;          /* +0x48 word 18: copied to the dart record's word 23 (verified use; role open) */
    float dart_word_19;          /* +0x4c word 19: copied to the dart record's word 22 (verified use; role open) */
    float dart_speed;            /* +0x50 word 20 (inferred) */
    float dart_range;            /* +0x54 word 21 (inferred) */
    int shot_damage;             /* +0x58 word 22 (inferred) */
    float shot_radius;           /* +0x5c word 23: the shot's blast radius (inferred) */
    char unknown_60[0x08];
    float shot_speed;            /* +0x68 word 26 (inferred) */
    int missile_damage;          /* +0x6c word 27 (inferred) */
    float missile_radius;        /* +0x70 word 28: the blast radius (inferred) */
    float missile_speed;         /* +0x74 word 29 (inferred) */
    char unknown_78[0x04];
    float missile_word_31;       /* +0x7c word 31: copied to the missile record's word 21 (verified use; role open) */
    char unknown_80[0x04];
    int mode;                    /* +0x84 0 beam, 1 darts, 2 shot, 3 missile (the port's notes; cleared by bfg_init) */
    float charge;                /* +0x88 the charge, 0..1 (the port's notes); cleared by bfg_init */
    float overcharge;            /* +0x8c the overcharge (the port's notes; not touched by bfg_init) */
    int glow_effect;             /* +0x90 particle-effect handle of the glow; -1 none (verified: bfg_stop_effects) */
    int spark_effect;            /* +0x94 handle of the sparks; -1 none (verified: bfg_stop_effects) */
    int overcharge_effect;       /* +0x98 handle of the overcharge glow; -1 none (verified: bfg_stop_effects) */
    Actor *beam;                 /* +0x9c the beam Prop; 0 none (verified: bfg_make_beam stores it) */
    Actor *dart_gun;             /* +0xa0 the mode-1 gun actor (verified: bfg_make_dart_gun) */
    Actor *shot_gun;             /* +0xa4 the mode-2 gun actor (verified: bfg_make_shot_gun) */
    Actor *missile_gun;          /* +0xa8 the mode-3 gun actor (verified: bfg_make_missile_gun) */
    int missiles_in_flight;      /* +0xac mode-3 missiles in flight; bfg_missile_free lowers it (verified) */
} BfgData;
#define BFG(a) ((BfgData *)((char *)(a) + 0x168))

/* The same 64 bytes as a RwMatrix, 8-aligned, so a copy is ld/sd pairs as in the original (the trial's rule). */
typedef struct BfgAlignedMatrix {
    long align8[0];
    RwMatrix matrix;
} BfgAlignedMatrix;

/* The creation data of the beam, a Prop (kind 21, 0xac bytes zeroed first; bfg_make_beam). Unlisted words stay 0.
 * The words are the Prop's own (the port's numbering: word N at +4N). */
typedef struct BfgBeamCreate {
    int word_00;                 /* +0x00 0 (verified) */
    int word_04;                 /* +0x04 -1 (verified; role open) */
    char unknown_08[0x14];
    int word_1c;                 /* +0x1c 0 (verified; role open) */
    char unknown_20[0x30];
    int is_beam;                 /* +0x50 word 20: 1, the Prop is a beam (inferred) */
    float width;                 /* +0x54 word 21: twice the BFG's word 10 (inferred) */
    int colour;                  /* +0x58 word 22: the BFG's word 9 (inferred) */
    int hits_world;              /* +0x5c word 23: 1 (inferred) */
    int damage;                  /* +0x60 word 24: the BFG's word 7 (inferred) */
    int stuns;                   /* +0x64 word 25: 1 (inferred) */
    int stun;                    /* +0x68 word 26: the BFG's word 8 (inferred) */
    int sound_on;                /* +0x6c word 27: 441 (verified) */
    int sound_off;               /* +0x70 word 28: 440 (verified) */
    int sound_29;                /* +0x74 word 29: 435 (verified) */
    int sound_world_loop;        /* +0x78 word 30: 436 (verified) */
    int sound_victim;            /* +0x7c word 31: 437 (verified) */
    char unknown_80[0x18];
    int word_98;                 /* +0x98 0 (verified; role open) */
    int word_9c;                 /* +0x9c -1 (verified; role open) */
    char unknown_a0[0x0c];
} BfgBeamCreate;                 /* 0xac bytes */

/* The creation data of one of the BFG's gun actors (kind 12, type 0; 0x100 bytes zeroed first). Unlisted words stay 0.
 * Words as in GunFireData (creature.h), which has too few fields for these. */
typedef struct BfgGunCreate {
    int word_00;                 /* +0x00 0 (verified) */
    int word_04;                 /* +0x04 -1 (verified; role open) */
    char unknown_08[0x04];
    int word_0c;                 /* +0x0c 306 (verified; role open) */
    char unknown_10[0x0c];
    int word_1c;                 /* +0x1c 32 (verified; role open) */
    int tint;                    /* +0x20 the dart / missile gun: the BFG's word 17 (verified use; role open) */
    int word_24;                 /* +0x24 10 (verified; role open) */
    char unknown_28[0x04];
    int damage;                  /* +0x2c the BFG's dart damage (dart and missile guns) or shot damage (shot gun) (verified use) */
    int word_30;                 /* +0x30 0 (verified) */
    float word_34;               /* +0x34 100.0 (verified; role open) */
    char unknown_38[0x08];
    float word_40;               /* +0x40 0.5 (verified; role open) */
    int word_44;                 /* +0x44 1 (verified; role open) */
    int word_48;                 /* +0x48 1 (verified; role open) */
    char unknown_4c[0x04];
    int fire_setting;            /* +0x50 the projectile: 133 dart, 129 missile, 131 shot (verified; role open) */
    char unknown_54[0x4c];
    int word_a0;                 /* +0xa0 308 dart, 310 missile, 309 shot (verified; role open) */
    int word_a4;                 /* +0xa4 0, 389 for the shot gun (verified; role open) */
    int word_a8;                 /* +0xa8 0, 472 for the shot gun (verified; role open) */
    int word_ac;                 /* +0xac 383 dart, 392 missile, 389 shot (verified; role open) */
    int word_b0;                 /* +0xb0 0, 389 for the shot gun (verified; role open) */
    int word_b4;                 /* +0xb4 386 dart, 0 missile, 389 shot (verified; role open) */
    int word_b8;                 /* +0xb8 0, 389 for the shot gun (verified; role open) */
    char unknown_bc[0x44];
} BfgGunCreate;                  /* 0x100 bytes */

/* The numbers below are enums, each a type of its own (verified: the three gun makers' store orders depend on it;
 * the names are ours). */
typedef enum ProjectileModel {
    PROJECTILE_MODEL_NONE = 0,
    PROJECTILE_MODEL_MISSILE = 127
} ProjectileModel;
typedef enum ProjectileType {
    PROJECTILE_MISSILE = 129,
    PROJECTILE_SHOT = 131,
    PROJECTILE_DART = 133
} ProjectileType;
typedef enum ProjectileWord01 {   /* its role is open: every record written has -1 */
    PROJECTILE_WORD_01_NONE = -1
} ProjectileWord01;
typedef enum HitType {            /* the type a hit is reported with (inferred); named by number, the meanings are open */
    HIT_TYPE_1 = 1,               /* the dart */
    HIT_TYPE_4 = 4,               /* the missile */
    HIT_TYPE_11 = 11,             /* the shot */
    HIT_TYPE_12 = 12              /* every record's second hit */
} HitType;

/* A projectile record the BFG hands weapon_hitscan, 52 words; the three are filled by the gun makers (the port's
 * weapon-rules-2.md "Projectile records"). Only the words they write are named. */
typedef struct BfgProjectileRecord {
    ProjectileModel model;       /* +0x00 (verified) */
    ProjectileWord01 word_01;    /* +0x04 -1 (verified; role open) */
    char unknown_08[0x04];
    ProjectileType type;         /* +0x0c the projectile type: 133 dart, 129 missile, 131 shot (verified) */
    char unknown_10[0x0c];
    int damage;                  /* +0x1c (verified) */
    HitType hit_type;            /* +0x20 (inferred) */
    int damage2;                 /* +0x24 (inferred) */
    HitType hit_type2;           /* +0x28 (inferred) */
    float blast_radius;          /* +0x2c (inferred) */
    float blast_inner;           /* +0x30 (inferred) */
    int falloff;                 /* +0x34 (inferred) */
    int range;                   /* +0x38 (inferred) */
    float speed;                 /* +0x3c (verified use) */
    char unknown_40[0x04];
    int flags;                   /* +0x44 (inferred) */
    int tint;                    /* +0x48 (inferred) */
    float word_19;               /* +0x4c (verified; role open) */
    char unknown_50[0x04];
    float word_21;               /* +0x54 (verified; role open) */
    float word_22;               /* +0x58 (verified; role open) */
    float word_23;               /* +0x5c (verified; role open) */
    char unknown_60[0x04];
    int effect;                  /* +0x64 (shot gun: 389; verified, role inferred) */
    int lifetime;                /* +0x68 updates (inferred) */
    char unknown_6c[0x10];
    float word_31;               /* +0x7c 0 (verified; a float: the store orders depend on it) */
    int word_32;                 /* +0x80 -1 (verified) */
    char unknown_84[0x20];
    int word_41;                 /* +0xa4 (shot gun: 389; verified, role open) */
    char unknown_a8[0x04];
    int word_43;                 /* +0xac (missile: 463, the flight sound; verified use) */
    char unknown_b0[0x20];
} BfgProjectileRecord;           /* 0xd0 bytes */
extern BfgProjectileRecord bfg_dart_record AT_ABS(0x411580);      /* the mode-1 gun's */
extern BfgProjectileRecord bfg_missile_record AT_ABS(0x411650);   /* the mode-3 gun's */
extern BfgProjectileRecord bfg_shot_record AT_ABS(0x411720);      /* the mode-2 gun's */

void bfg_missile_free(Actor *missile);                 /* 0x105100 (a missile's free hook, actor +0xcc) */
void bfg_init(Actor *actor);                           /* 0x105130 */
RwV3d *bfg_bone_position(RwV3d *out, Actor *actor, int bone);   /* 0x105168: the position of the model frame with that id, else the actor's own (verified) */
void bfg_make_beam(Actor *actor);                      /* 0x105208 */
void bfg_make_dart_gun(Actor *actor);                  /* 0x105350 */
void bfg_make_missile_gun(Actor *actor);               /* 0x105568 */
void bfg_make_shot_gun(Actor *actor);                  /* 0x105788 */
void bfg_glow(Actor *actor);                           /* 0x1059a0 */
void bfg_stop_effects(Actor *actor);                   /* 0x105f80 */
/* Batch 48 of the matching run. */
void bfg_idle(Actor *actor);                           /* 0x105ff0: state 0 */
void bfg_charge(Actor *actor);                         /* 0x1060f8: state 1 (the export's range goes on into the unexported state 2 routine at 0x106218) */
void bfg_eject_shell(Actor *actor, int model, int bone);   /* 0x106430: throws a spent shell (kind 0x1b) from the model frame with that id */
void bfg_shot_recoil(Actor *actor);                    /* 0x1066c8: state 4 */
void bfg_missile_recoil(Actor *actor);                 /* 0x106720: state 3 */
int bfg_ready(Actor *actor);                           /* 0x1070f0: 1 when the weapon may fire in its current mode (verified) */
void bfg_fire_beam(Actor *actor);                      /* 0x1069f8: mode 0 */
void bfg_fire_dart(Actor *actor);                      /* 0x106b50: mode 1 */
void bfg_fire_missile(Actor *actor);                   /* 0x106d48: mode 3 */
void bfg_fire_shot(Actor *actor);                      /* 0x106f30: mode 2 */
int bfg_message(Actor *actor, Actor *sender, int message, int data, void *reply);   /* 0x1071c0: the kind's message handler (data is a pointer to an int for messages 0x49, 0x4a and 0x8d) */
void bfg_update(Actor *actor);                         /* 0x1068f0 */
void bfg_beam_update(Actor *actor) AT_FN(0x106218);    /* state 2, the beam firing: the routine the export merged into bfg_charge's range (written in bfg_charge.c) */
/* The two colours (RGBA bytes) of the missile exhaust bfg_missile_recoil hands particle_set_colour_range (verified
 * addresses; the bytes are read as a 4-byte struct, which the original copies unaligned). */
typedef struct BfgColour { unsigned char rgba[4]; } BfgColour;
extern BfgColour bfg_exhaust_colour_a AT_ABS(0x40f550);
extern BfgColour bfg_exhaust_colour_b AT_ABS(0x40f558);

#endif
