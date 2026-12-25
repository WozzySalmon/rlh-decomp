/* weapon_throw 0x1460b8: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Throws the weapon (types 0x125 and 0x71, the thrown kinds; verified from the disassembly, roles inferred): makes a
 * kind 19 actor at the holder's position with a 204-byte data block (word 1 = -1, word 3 = the weapon's type), owned by
 * the weapon's holder (its attach record's parent) and oriented like the holder. Type 0x125 gets a random spin (-15 to
 * 15, at record offset 124), model 113 and clip 104 (play once); type 0x71 model 114; any other model 113. Then it is
 * placed at the holder's position. Returns the new actor. The holder test reads the weapon's attach record again
 * rather than the local the owner test used: the compiler then loads it once and copies it to a second register (the
 * original's a1) instead of merging the two tests. */
#include "weapon.h"
#include "actor_kind.h"
#include "player.h"
#include "actor_create.h"
#include "attach.h"
#include "rand.h"
#include "system.h"

/* the data block actor_create copies into the thrown actor (204 bytes) */
typedef struct ThrownData {
    int model;                   /* +0x00 0: AmmoRecord's model word, item_init reads it; set by actor_change_model
                                  * after (verified) */
    int section;                 /* +0x04 -1: the world section, none yet (verified) */
    char unknown_08[0x04];       /* +0x08 0; AmmoRecord +0x08, which ammo_init clears (verified) */
    int type;                    /* +0x0c the weapon's type */
    char unknown_10[0x04];       /* +0x10 nothing uses it by name; its meaning is open */
    int stack_count;             /* +0x14 as AmmoRecord, 0 (verified: offsets) */
    float pickup_size;           /* +0x18 as AmmoRecord, 0 (verified: offsets) */
    int damage;                  /* +0x1c as AmmoRecord, 0 (verified: offsets) */
    int hit_type;                /* +0x20 as AmmoRecord, 0 (verified: offsets) */
    int damage2;                 /* +0x24 as AmmoRecord, 0 (verified: offsets) */
    int hit_type2;               /* +0x28 as AmmoRecord, 0 (verified: offsets) */
    float blast_radius;          /* +0x2c as AmmoRecord, 0 (verified: offsets) */
    float blast_inner;           /* +0x30 as AmmoRecord, 0 (verified: offsets) */
    int falloff;                 /* +0x34 as AmmoRecord, 0 (verified: offsets) */
    int range;                   /* +0x38 as AmmoRecord, 0 (verified: offsets) */
    float speed;                 /* +0x3c as AmmoRecord, 0 (verified: offsets) */
    float life_seconds;          /* +0x40 as AmmoRecord, 0 (verified: offsets) */
    unsigned int flags;          /* +0x44 as AmmoRecord, 0 (verified: offsets) */
    unsigned int tint;           /* +0x48 as AmmoRecord, 0 (verified: offsets) */
    float lob_angle;             /* +0x4c as AmmoRecord, 0 (verified: offsets) */
    float fx_amount;             /* +0x50 as AmmoRecord, 0 (verified: offsets) */
    float heading_weight;        /* +0x54 as AmmoRecord, 0 (verified: offsets) */
    float beam_length;           /* +0x58 as AmmoRecord, 0 (verified: offsets) */
    float beam_width;            /* +0x5c as AmmoRecord, 0 (verified: offsets) */
    int spawn_sound;             /* +0x60 as AmmoRecord, 0 (verified: offsets) */
    int hit_sound;               /* +0x64 as AmmoRecord, 0 (verified: offsets) */
    int life_frames;             /* +0x68 as AmmoRecord, 0 (verified: offsets) */
    int light;                   /* +0x6c as AmmoRecord, 0 (verified: offsets) */
    RwV3d velocity;              /* +0x70 as AmmoRecord, 0 (verified: offsets) */
    float spin;                  /* +0x7c type 0x125: random -15 to 15 */
    int trail;                   /* +0x80 as AmmoRecord, 0 (verified: offsets) */
    int trail2;                  /* +0x84 as AmmoRecord, 0 (verified: offsets) */
    float distance_flown;        /* +0x88 as AmmoRecord, 0 (verified: offsets) */
    int beam;                    /* +0x8c as AmmoRecord, 0 (verified: offsets) */
    char unknown_90[0x04];       /* +0x90 nothing uses it by name; its meaning is open */
    struct Actor *homing_target; /* +0x94 as AmmoRecord, 0 (verified: offsets) */
    int alt_shot;                /* +0x98 as AmmoRecord, 0 (verified: offsets) */
    char unknown_9c[0x04];       /* +0x9c nothing uses it by name; its meaning is open */
    int alt_hit_sound;           /* +0xa0 as AmmoRecord, 0 (verified: offsets) */
    int creature_hit_sound;      /* +0xa4 as AmmoRecord, 0 (verified: offsets) */
    int alt_creature_hit_sound;  /* +0xa8 as AmmoRecord, 0 (verified: offsets) */
    int flight_sound;            /* +0xac as AmmoRecord, 0 (verified: offsets) */
    int sound_loop;              /* +0xb0 as AmmoRecord, 0 (verified: offsets) */
    char unknown_b4[0x0c];       /* +0xb4 nothing uses it by name; its meaning is open */
    int fx_a;                    /* +0xc0 as AmmoRecord, 0 (verified: offsets) */
    int fx_b;                    /* +0xc4 as AmmoRecord, 0 (verified: offsets) */
    float fx_scale;              /* +0xc8 as AmmoRecord, 0 (verified: offsets) */
} ThrownData;

Actor *weapon_throw(Weapon *weapon)
{
    char *d = ACTOR_DATA(weapon);
    RwV3d pos;
    ThrownData rec;
    RwV3d *p;
    Actor *owner;
    Actor *parent;
    RwMatrix *matrix;
    Actor *thrown;

    p = weapon->actor.attach ? actor_target_position(weapon->actor.attach) : &weapon->actor.pos;
    pos.x = p->x;
    pos.y = p->y;
    pos.z = p->z;
    memset(&rec, 0, sizeof(rec));
    rec.section = -1;
    rec.type = *(int *)(d + 12);
    owner = weapon->actor.attach ? ((Attach *)weapon->actor.attach)->parent : 0;
    parent = ((Attach *)weapon->actor.attach) ? ((Attach *)weapon->actor.attach)->parent : 0;
    matrix = parent->attach ? path_point_position(parent->attach) : (RwMatrix *)&parent->right;
    thrown = actor_create(KIND_AMMO, 0, &pos, matrix, &rec, (int)owner, 0);
    switch (*(int *)(d + 12)) {
    case 0x125:
        rec.spin = rand_float_range(-15.0f, 15.0f);
        actor_change_model(thrown, 113);
        actor_start_clip(thrown, 104, 2);
        break;
    case 0x71:
        actor_change_model(thrown, 114);
        break;
    default:
        actor_change_model(thrown, 113);
        break;
    }
    actor_set_body_position(thrown, &pos);
    return thrown;
}
