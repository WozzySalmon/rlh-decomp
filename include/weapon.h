/* weapon.h: the weapon actor, the per-type weapon rows and the inventory
 * tables of the player's weapons. Offsets are from the disassembly
 * (verified) unless marked. Several helpers add to this file: re-read it
 * before editing and split the unknown_ padding to name a field. */
#ifndef WEAPON_H
#define WEAPON_H
#include "rlh.h"
#include "actor.h"
#include "gameplay.h"
#include "ammo.h"   /* AmmoRecord (weapon_spawn_projectile) */

#define WEAPON_FIRST_TYPE 0x11f   /* weapon types run 0x11f.. (pistol 0x11f, rifle 0x120; the port's player-rules.md) */
#define WEAPON_TYPE_COUNT 20      /* slots of the tables below (verified: 0x14 bound in player_cycle_weapon) */
#define WEAPON_FLAG_HIDDEN 0x8    /* actor flags bit 3: set when a weapon is holstered / hidden (verified) */

/* A weapon actor: an Actor, then its data block from +0x168. */
typedef struct Weapon {
    Actor actor;
    char actor_size_check[0x168 - sizeof(Actor)];   /* +0x168 compile-time guard of size 0: a negative size means Actor grew
                                                * past +0x168 (verified) */
    int model;                   /* +0x168 the weapon's model, handed to actor_change_model by weapon_init (verified) */
    int section;                 /* +0x16c the world section it is in, -1 none: actor.h ACTOR_WORLD_SECTION (verified) */
    char unknown_170[0x04];      /* +0x170 nothing uses it by name; its meaning is open */
    int kind;                    /* +0x174 weapon type, indexes the tables below like actor.type (verified use in player_reload) */
    struct Actor *spawner;       /* +0x178 the spawner that made it: spawner.h SPAWNED_BY, stored by spawn_copy in
                                  * every copy (inferred: no weapon code reads it) */
    int stack_count;             /* +0x17c an item held more than once: inventory_add_item adds 1; inventory_remove refuses to remove it while nonzero (verified; role inferred) */
    float pickup_size;           /* +0x180 an item's pickup size: the largest of its model group's three extents (item_init; verified) */
    unsigned int mode_flags;     /* +0x184 bit 0: the raised hold pose (player_walk_clip picks 0x34 / 0x35); for an ammo item: the amount it adds (verified) */
    unsigned int tint;           /* +0x188 packed colour (low three bytes) of the muzzle flash light and smoke trail (weapon_muzzle_fx; verified use, role inferred) */
    int ammo;                    /* +0x18c rounds loaded (inferred: reload sends capacity - ammo); an ammo pickup's weapon adds it to the reserve */
    int cost;                    /* +0x190 rounds one shot spends (weapon_spend_rounds; verified use, role inferred) */
    int damage;                  /* +0x194 damage of a shot (word 11 of the BFG notes; saved by weapon_serialize; verified read in weapon_fire_feedback as the rumble's base, role inferred) */
    int hit_kind;                /* +0x198 9 = the hit leaves a dark decal from fixed colours (verified branch in weapon_world_impact; role inferred) */
    float lock_range;            /* +0x19c the range the player's lock-on search uses (player_find_lock_target; verified use, role inferred) */
    float inner_radius;          /* +0x1a0 full-damage radius of a shot: copied to the projectile's blast_inner (+0x30)
                                  * (verified: weapon_spawn_projectile, ammo_detonate) */
    float falloff;               /* +0x1a4 damage lost per unit beyond the inner radius: truncated into the
                                  * projectile's +0x34; weapon_area_fire uses it the same way (verified) */
    float fire_rate;             /* +0x1a8 shots per second: wait = 1 / fire_rate after a shot (weapon_spend_rounds; verified use, role inferred) */
    int capacity;                /* +0x1ac magazine size (inferred) */
    int burst_limit;             /* +0x1b0 with mode_flags bit 3: shots allowed before burst_shots stops npc_state_shoot; 0 or less: no limit (verified use, role inferred) */
    float fire_range;            /* +0x1b4 how far a shot goes when above 0, else 30 (player_fire; verified use, role inferred) */
    int projectile_type;         /* +0x1b8 the projectile type handed to ammo_create, 0 none; 0x71 also picks shell
                                  * model 0x77 (verified: weapon_spawn_projectile, weapon_eject_shell) */
    char unknown_1bc[0x04];      /* +0x1bc saved and loaded by weapon_serialize; no other code found reading it
                                  * (verified) */
    int alt_cost;                /* +0x1c0 rounds one alternate shot spends (weapon_spend_rounds; verified use, role inferred) */
    int alt_damage;              /* +0x1c4 the same for the alternate fire (saved; verified read, role inferred) */
    int alt_hit_kind;            /* +0x1c8 the alternate fire's hit_kind, copied when nonzero (weapon_spawn_projectile; verified) */
    float alt_lock_range;        /* +0x1cc the alternate fire's lock_range, the range creature_weapon_lob_range returns for a non-lobbing alternate (verified use, role inferred) */
    float alt_inner_radius;      /* +0x1d0 the alternate fire's inner_radius; weapon_area_fire uses it for both fires
                                  * (verified: weapon_spawn_projectile, weapon_area_fire) */
    float alt_falloff;           /* +0x1d4 the alternate fire's falloff (verified: weapon_spawn_projectile,
                                  * weapon_area_fire) */
    float alt_fire_rate;         /* +0x1d8 the same for the alternate fire (weapon_spend_rounds; verified use, role inferred) */
    char unknown_1dc[0x04];      /* +0x1dc nothing in the game's code found touching it (inferred) */
    int alt_burst_limit;         /* +0x1e0 the alternate fire's limit, as burst_limit (verified use: player_try_fire) */
    float alt_fire_range;        /* +0x1e4 the alternate fire's fire_range (weapon_area_fire; verified use) */
    int alt_projectile_type;     /* +0x1e8 the alternate fire's projectile type handed to ammo_create, 0 none; 0x71
                                  * also picks shell model 0x77 (verified: weapon_spawn_projectile, weapon_eject_shell) */
    char unknown_1ec[0x04];      /* +0x1ec nothing in the game's code found touching it (inferred) */
    float knockback;             /* +0x1f0 answered to MSG_KNOCKBACK, which creature_on_hit sends the weapon that hit
                                  * (verified: weapon_message) */
    int max_damage;              /* +0x1f4 message 0x7d mode 1: the most damage may reach (it also raises alt_damage) (verified; role inferred) */
    int max_capacity;            /* +0x1f8 mode 3: the most capacity may reach (verified; role inferred) */
    int max_burst_limit;         /* +0x1fc mode 2: the most burst_limit may reach (verified; role inferred) */
    int fire_effect;             /* +0x200 effect id started at the muzzle by a shot (weapon_muzzle_fx; verified use) */
    int alt_fire_effect;         /* +0x204 the same for an alternate shot (verified use) */
    int fire_sound;              /* +0x208 sound of a shot (verified: weapon_fire_feedback) */
    int alt_fire_sound;          /* +0x20c sound of an alternate shot (verified) */
    int reload_sound;            /* +0x210 sound of the reload refill (verified: weapon_play_reload_sound) */
    int hit_sound;               /* +0x214 first of three world-hit sounds (verified: weapon_world_impact) */
    int alt_hit_sound;           /* +0x218 used instead when mode_flags is negative and it is set (verified) */
    int creature_hit_sound;      /* +0x21c sound of a hit on a creature (class_flags 4), used instead of hit_sound
                                  * (verified: weapon_lock_on, weapon_area_fire, ammo_update) */
    int alt_creature_hit_sound;  /* +0x220 the same for the alternate fire; 0 falls back to creature_hit_sound
                                  * (verified: weapon_lock_on) */
    int recharge_rate;           /* +0x224 rounds it recharges per second while not firing; 0 none (verified:
                                  * weapon_recharge, weapon_update) */
    float lock_duration;         /* +0x228 seconds the lock reticle takes to close (weapon_lock_reticle; verified use, role inferred) */
    char unknown_22c[0x04];      /* +0x22c nothing in the game's code found touching it (inferred) */
    float wait;                  /* +0x230 seconds until the next shot; 1/30 off each update while above 0 (verified: weapon_update) */
    float alt_wait;              /* +0x234 the same for the alternate fire (verified) */
    int burst_shots;             /* +0x238 shots fired in the current burst: weapon_message counts it up, checked
                                  * against burst_limit, cleared when firing stops (verified: npc_state_shoot,
                                  * player_try_fire, player_upper_update) */
    int alt_counter;             /* +0x23c the alternate fire's counter, as burst_shots (verified use: player_try_fire) */
    Actor *effect_actor;         /* +0x240 an effect actor it made; deleted when effect_timer runs out (verified: weapon_update, weapon_delete) */
    float effect_timer;          /* +0x244 seconds left of it (verified) */
    int effect_handle;           /* +0x248 a running particle effect, stopped when the weapon is deleted (verified) */
    unsigned char slot;          /* +0x24c inventory slot of the weapon's class (inventory_weapon_count at pickup; verified) */
    char pad_24d[0x03];          /* +0x24d alignment */
    int beam;                    /* +0x250 a beam's handle plus one; 0 none (verified: weapon_update) */
    int shots_fired;             /* +0x254 counted up by weapon_message each unaimed, non-area shot (verified; role inferred) */
    Actor *last_hit;             /* +0x258 the actor the last lock-on shot hit (weapon_lock_on; verified write, role inferred) */
    float lock_timer;            /* +0x25c seconds left of the lock reticle closing (weapon_lock_reticle; verified use, role inferred) */
    int reload_pending;          /* +0x260 set to -1 each update the holder does not answer message 0x5a (open meaning) */
    unsigned int state_flags;    /* +0x264 bit 0 effect_handle running, bit 1 (verified: weapon_update for type 0x129; roles open) */
    struct ActorArmor *armor;    /* +0x268 actor.h ACTOR_ARMOR (verified) */
    short health;                /* +0x26c actor.h ACTOR_HEALTH (verified) */
    char unknown_26e[0x02];      /* +0x26e nothing uses it by name; its meaning is open */
    int state;                   /* +0x270 actor state: item_init sets 2 (verified: ACTOR_STATE) */
    char unknown_274[0x04];      /* +0x274 nothing uses it by name; its meaning is open */
    struct Actor *attached_child;   /* +0x278 actor.h ACTOR_ATTACHED_CHILD (verified) */
    Actor *lock_target;          /* +0x27c the actor the weapon is locked on to (weapon_lock_reticle; verified use) */
} Weapon;

/* The per-type weapon rows, 0x20 bytes from 0x2b82a0 for type - 0x11f
 * (the port's player-rules.md; each word read in the callers). */
typedef struct WeaponRow {
    int aim_clip;                /* +0x00 aim / fire cycle clip, upper layer (verified) */
    int fire_clip;               /* +0x04 (open: not read by this batch) */
    int reload_clip;             /* +0x08 (verified) */
    int draw_clip;               /* +0x0c draw / holster clip (verified) */
    int attach_frame;            /* +0x10 frame at which a drawn weapon attaches to the hand (verified) */
    int hide_frame;              /* +0x14 frame at which a holstered weapon is hidden (verified) */
    int pending_reload;          /* +0x18 the count a pending reload sends (verified: player_reload_pending) */
    int eject_frame;             /* +0x1c the fire clip frame at or after which a shot's spent shell is ejected: player_try_fire sends the weapon message 0x61 once the upper clip reaches it (verified use; role inferred from weapon_eject_shell) */
} WeaponRow;

extern WeaponRow weapon_rows[WEAPON_TYPE_COUNT] AT(0x2b82a0);
/* The weapon actor held for each type, 0 none (verified). */
extern Weapon *weapon_slots[WEAPON_TYPE_COUNT] AT(0x2b8aa0);
/* Rounds in reserve for each type; ammo items add to the same array by
 * type - 0x135 (verified: player_add_inventory_item). */
extern int ammo_reserve[WEAPON_TYPE_COUNT] AT(0x2b8af0);
/* The inventory slot taken by each of the three weapon classes, -1 free
 * (verified: player_add_inventory_item, player_cycle_weapon). */
extern int weapon_class_slots[3] AT(0x2b8b40);

Weapon *inventory_take_into_slot(Weapon *item, int slot);   /* 0x1b3b98 */
int weapon_hitscan(Weapon *weapon, RwV3d *from, RwV3d *direction, Actor *target, int a4);   /* 0x148f10 (verified: its definition; callers holding the weapon as an Actor * cast it) */
int attach_to_joint(Actor *owner, Actor *item, int joint);   /* 0x192bd0: 1 attached, 0 when the owner has no such joint (verified: definition) */

/* ---- muzzle, trace, impacts and feedback ---- */

/* The projectile-style record muzzle_light_template fills (words as in the
 * port's weapon-rules-2.md "projectile records"; only the words it writes
 * are named). */
typedef struct MuzzleLightRecord {
    int word0;                   /* +0x00 cleared; LightData does not read it; the clear is stored through a pointer
                                  * type for the match (verified) */
    int section;                 /* +0x04 -1: the world section, none yet (verified: LightData.section) */
    char unknown_08[0x04];       /* +0x08 not set; LightData does not read it (verified) */
    int kind;                    /* +0x0c 0x55 (inferred: the projectile type) */
    char unknown_10[0x04];       /* +0x10 nothing reads it for a light (verified: LightData) */
    int flag_a;                  /* +0x14 first trigger, 0: always set */
    int flag_b;                  /* +0x18 second trigger */
    int flags;                   /* +0x1c 3: LightData.flags, lights models and the world (verified: LIGHT_FLAG_WORLD) */
    int colour;                  /* +0x20 the first argument: the light's colour, three packed bytes (verified:
                                  * LightData.colour) */
    int colour2;                 /* +0x24 LightData.colour2, not set (verified: offsets) */
    float intensity;             /* +0x28 the second argument: LightData.intensity (verified: offsets) */
    float min_brightness;        /* +0x2c LightData.min_brightness, not set (verified: offsets) */
    float radius;                /* +0x30 the third argument: LightData.radius (verified: offsets) */
    int cone;                    /* +0x34 LightData.cone, 0 */
    int anim;                    /* +0x38 LightData.anim, 0: steady */
    int flicker;                 /* +0x3c LightData.flicker, not set (verified: offsets) */
    int phase_length[4];         /* +0x40 LightData.phase_length; int as the zero stores are */
    int phase_time;              /* +0x50 LightData.phase_time */
    char unknown_54[0x04];       /* +0x54 nothing uses it by name; its meaning is open */
    int refresh_only_global;     /* +0x58 as LightData (verified: offsets) */
    int one_shot;                /* +0x5c as LightData (verified: offsets) */
    int link;                    /* +0x60 as LightData (verified: offsets) */
    int start_effect;            /* +0x64 as LightData (verified: offsets) */
    char unknown_68[0x10];       /* +0x68 nothing uses it by name; its meaning is open */
    int link_id;                 /* +0x78 as LightData (verified: offsets) */
    int mono;                    /* +0x7c as LightData (verified: offsets) */
    int on_sound;                /* +0x80 as LightData (verified: offsets) */
    int off_sound;               /* +0x84 as LightData (verified: offsets) */
    int exclude_kinds[3];        /* +0x88 as LightData (verified: offsets) */
    int exclude_kind_4;          /* +0x94 word 37: the fourth actor kind the light does not light; 0x30 also skips the
                                  * room-ambient multiply (verified: actor_select_lights, light_update) */
    char unknown_98[0x10];       /* +0x98 nothing uses it by name; its meaning is open */
    int skip_decl[4];            /* +0xa8 declarations not lit, -1 empty */
    int packed_colour;           /* +0xb8 LightData.packed_colour (verified: offsets) */
    int world_light;             /* +0xbc LightData.world_light, 0 none yet */
    int on;                      /* +0xc0 LightData.on, 0 off */
    int sound_handle;            /* +0xc4 LightData.sound_handle (verified: offsets) */
    char unknown_c8[0x08];       /* +0xc8 nothing uses it by name; its meaning is open */
} MuzzleLightRecord;
void muzzle_light_template(int word8, float word10, float word12);   /* 0x145280 (verified: src/muzzle_light_template.c) */
extern MuzzleLightRecord muzzle_light_record AT(0x412e80);

/* Rumble tuning floats read by weapon_fire_feedback (values at boot: 1.5, 0, 0.4, 0.0023; verified addresses). */
extern float rumble_strength_scale AT(0x40f86c);
extern float rumble_duration_base AT(0x40f870);
extern float rumble_duration_cap AT(0x40f874);
extern float rumble_duration_scale AT(0x40f878);
/* The sound handle of the loop type 0x129 plays (stopped by weapon_update; inferred). */
extern int weapon_loop_sound AT(0x40f850);
/* Nonzero while the scope view is on: weapon_update leaves a beam alone (inferred; was named weapon_beam_suspended). */
extern int scope_view_active AT(0x40f738);
/* Two 4-byte colours (RGBA) weapon_world_impact uses for hit kind 9 (verified addresses). */
extern unsigned char impact_colour_a[4] AT_ABS(0x40f898);
extern unsigned char impact_colour_b[4] AT_ABS(0x40f8a0);

/* The lock reticle's memory (weapon_lock_reticle): the weapon and target it
 * is tracking and the update_counter of the last call (verified addresses). */
extern Weapon *reticle_weapon AT(0x40f8a8);
extern Actor *reticle_target AT(0x40f8a4);
extern unsigned int reticle_tick AT(0x40f8ac);
extern RwV3d hud_reticle_position AT(0x41dfd0);   /* the lock-on's world position, stored by hud_reticle_set and projected by hud_reticle_project (verified from both) */
void hud_reticle_set(float closed, float f13, RwV3d *position);   /* 0x1724c8: the reticle's world position, closed fraction f12 (inferred) */

int weapon_muzzle_position(Weapon *weapon, RwV3d *out);   /* 0x1452f0: 1 if a frame gave it */
int weapon_trace(Actor *shooter, RwV3d *from, RwV3d *to, int *actor_hit, RwV3d *actor_point, RwV3d *point, int flag, int flag2);   /* 0x145430 */
void weapon_play_impact(RwV3d *position, int sound);    /* 0x145660 */
void weapon_play_impact_variant(Actor *actor, int sound);  /* 0x145618: no return value, the original ends in a tail jump to actor_play_sound (match_check) */
void weapon_recharge(void *data);                       /* 0x145a10: takes the weapon's data block (actor +0x168) */
void rumble_large(int pad, int strength, float seconds, float f13);   /* 0x1ac990 */

/* Three 16-byte rows (a vector and a pad) weapon_spawn_projectile hands to
 * RwMatrixMultiply as the right, up and at of a type 128 shot's wave
 * matrix (verified addresses; meaning open). */
/* Three globals, not an array: the original builds each address (verified: weapon_area_fire). */
extern PaddedV3 wave_row_right AT(0x2b8bc0);
extern PaddedV3 wave_row_up AT(0x2b8bd0);
extern PaddedV3 wave_row_at AT(0x2b8be0);
void weapon_aim_trace(void *data);                                   /* 0x1481d0 */
/* The aim record weapon_aim_trace fills (message 0x64's data; layout from its words, roles inferred). */
typedef struct AimRecord {
    RwV3d from;                  /* +0x00 where the ray starts (verified read) */
    char pad_0c[0x04];           /* +0x0c the vector's unused fourth word */
    RwV3d direction;             /* +0x10 the ray's direction, unit (verified read; scaled by 500 for the world trace) */
    char unknown_1c[0x04];       /* +0x1c nothing uses it by name; its meaning is open */
    RwV3d right;                 /* +0x20 the camera's right unit vector: the record is hud.h's ScopeView sent with
                                  * message 100 (verified: player_fire_shot) */
    char unknown_2c[0x04];       /* +0x2c nothing uses it by name; its meaning is open */
    RwV3d point;                 /* +0x30 where the ray hit (verified write) */
    char pad_3c[0x04];           /* +0x3c unused fourth word of point (verified) */
    RwV3d normal;                /* +0x40 the surface normal at the hit (verified write) */
    char pad_4c[0x04];           /* +0x4c the vector's unused fourth word */
    float distance;              /* +0x50 from `from` to `point` (verified write) */
    Actor *target;               /* +0x54 the actor hit, 0 none (verified write) */
} AimRecord;
int aim_trace_find_actor(void *camera, int a1, int a2, Actor **actor_out, RwV3d *point, int a5);   /* 0x1a0918: traces the aim line and finds the actor owning what it hit; nonzero when it found one (args inferred from weapon_aim_trace) */
void weapon_alert_noise(Weapon *weapon, float radius);     /* 0x145ff0 */
void weapon_area_fire(Weapon *weapon, int alt, Actor *holder);   /* 0x147000 (args from this call) */
void weapon_eject_shell(Weapon *weapon);                   /* 0x147d60 */
void weapon_contact(void);                                 /* 0x145ec8: empty (verified) */
void weapon_empty_click(Weapon *weapon);                   /* 0x1455f8 */
void weapon_fire_feedback(Weapon *weapon, int rumble, int alt);   /* 0x1456c8 */
void weapon_fire_shot(Weapon *weapon, void *a1, void *a2, void *a3, int a4);   /* 0x1490f0 (args from this call) */
void weapon_lock_on(Weapon *weapon, Actor *hit, int a2, RwV3d *point, int a4);   /* 0x146ad8 (args inferred) */
void weapon_lock_reticle(Weapon *weapon);                  /* 0x1480b8 */
void weapon_muzzle_fx(Weapon *weapon, int alt);            /* 0x1479e0 */
void weapon_play_reload_sound(Weapon *weapon);              /* 0x1456a8 */
int weapon_ready(Weapon *weapon);                          /* 0x145af0 */
void weapon_shot_trail(Weapon *weapon, RwV3d *normal, RwV3d *from, RwV3d *point);   /* 0x146230 (args inferred) */
void weapon_spend_rounds(Weapon *weapon);                         /* 0x148408 */
Actor *weapon_throw(Weapon *weapon);                       /* 0x1460b8: returns the thrown actor (verified) */
void weapon_world_impact(Weapon *weapon, RwV3d *position, RwV3d *normal, int kind);   /* 0x1468a8 */
void weapon_draw_hook(Weapon *weapon);                    /* 0x145a08: empty (verified); the world draw passes the controlled player's held weapon, +0x1dc */
int actor_is_weapon(void *actor);   /* 0x1b3eb8: non-null and class (+0x20) 0xc */
Actor *weapon_spawn_projectile(Weapon *w, Actor *target, RwV3d *position, RwV3d *dir, AmmoRecord *tmpl);   /* 0x148558 (args inferred) */

/* A muzzle flash actor's record at actor +0x168 (muzzle_flash_update; offsets verified from the words, roles inferred). */
typedef struct MuzzleFlashRecord {
    char unknown_00[0x14];       /* +0x00 the record's head; muzzle_flash_update reads none of it and no code here
                                  * fills it (verified) */
    Weapon *weapon;              /* +0x14 the weapon whose effect_actor follows the flash's position */
    Actor *linked;               /* +0x18 an actor flagged for removal together with the flash, 0 none */
    float timer;                 /* +0x1c seconds left; 1/30 off per update */
} MuzzleFlashRecord;
void muzzle_flash_update(Actor *actor);   /* 0x14f9e0: counts the flash down; follows the attach point; on expiry flags itself and its linked actor 0xc */
void lock_marker_set(Actor *actor, unsigned char *colour, int add, float radius, float turn);   /* 0x1dfbf8: gives an actor the lock marker (colour RGBA bytes, radius, turn rate in degrees a second) when `add` is nonzero, or finds it; called by actor_draw in pass 0 (args from that call) */

/* d = -s, z first. */
static __inline__ void shell_direction(RwV3d *d, RwV3d *s)
{
    float x = s->x;
    float y = s->y;
    float z = s->z;

    d->z = -z;
    d->x = -x;
    d->y = -y;
}

#endif
