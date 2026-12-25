/* weapon_message 0x1492e0: byte for byte the original's (match_check.py: MATCH, 2026-12-24, since the call that
 * locks on what the unaimed shot hit stands in both arms of a test).
 * The message handler of a weapon actor. The
 * holder is the attach record's parent, else the actor's owner. Handles:
 *   1    fire (a trigger pull; data = a target actor or 0): a thrown type
 *        0x125 takes the holder's matrix and is thrown; else, if the weapon
 *        is ready and has the rounds, it spends them, kicks, flashes, makes
 *        a noise and shoots: a projectile, an area burst, a lock-on shot at
 *        the target, or an unaimed traced shot with a little spread; then
 *        counts the shot and reloads an empty magazine by asking the holder
 *        (message 0x18) unless it is a pistol;
 *   5    near-pickup touch: a holderless weapon within 1.5 of the sender
 *        sends it message 7;
 *   6    taken: attach to the sender, reload sound, flag 8;
 *   0xd  answers its kind; 0x13 answers its ammo (and its reserve);
 *   0x19 sets the ammo; 0x2e sets the position; 0x2f the three axes;
 *   0x49 answers weapon_ready; 0x57 sets the lock target; 0x5b answers
 *   whether the last hit was the sender; 0x60 asks for a reload; 0x61
 *   ejects shells; 0x63 fires a shot from a record; 0x64 aim trace;
 *   0x7a / 0x7c answers; 0x7d raises a limit; 0x7e the muzzle position.
 * Everything else goes to item_message. */
#define BUILT_AS_CXX
#include "weapon.h"
#include "actor_kind.h"
#include "ammo.h"
#include "attach.h"
#include "item.h"
#include "player.h"
#include "rand.h"
#include "maths.h"
#include "inventory.h"


/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } __attribute__((aligned(16))) PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void add_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    dst->x = k * v->x;
    dst->y = k * v->y;
    dst->z = k * v->z;
}

/* o = the forward axis of the actor's matrix, or of what it is attached to. */
static __inline__ void actor_forward(RwV3d *o, Actor *a)
{
    if (a->attach)
        copy_vec3(o, &((RwMatrix *)path_point_position(a->attach))->at);
    else
        copy_vec3(o, &a->forward);
}

/* The weapon's data block at actor +0x168, only the words this function reads (weapon.h's Weapon has the same fields). */
typedef struct WeaponData {
    int model;                   /* +0x00 as weapon.h's Weapon at this offset (verified: offsets) */
    int section;                 /* +0x04 as weapon.h's Weapon at this offset (verified: offsets) */
    char unknown_08[0x04];       /* +0x08 nothing uses it by name; its meaning is open */
    int kind;                    /* +0x0c (+0x174) */
    char unknown_10[0x04];       /* +0x10 nothing uses it by name; its meaning is open */
    int stack_count;             /* +0x14 as weapon.h's Weapon at this offset (verified: offsets) */
    float pickup_size;           /* +0x18 as weapon.h's Weapon at this offset (verified: offsets) */
    unsigned int mode_flags;     /* +0x1c (+0x184) */
    unsigned int tint;           /* +0x20 as weapon.h's Weapon at this offset (verified: offsets) */
    int ammo;                    /* +0x24 (+0x18c) */
    int cost;                    /* +0x28 (+0x190) */
    int damage;                  /* +0x2c (+0x194) */
    int hit_kind;                /* +0x30 (+0x198) */
    float lock_range;            /* +0x34 (+0x19c) */
    float inner_radius;          /* +0x38 as weapon.h's Weapon at this offset (verified: offsets) */
    float falloff;               /* +0x3c as weapon.h's Weapon at this offset (verified: offsets) */
    float fire_rate;             /* +0x40 as weapon.h's Weapon at this offset (verified: offsets) */
    int capacity;                /* +0x44 (+0x1ac) */
    int burst_limit;             /* +0x48 (+0x1b0) */
    float fire_range;            /* +0x4c as weapon.h's Weapon at this offset (verified: offsets) */
    int projectile_type;         /* +0x50 the projectile type handed to ammo_create, 0 none; 0x71 also picks shell
                                  * model 0x77 (verified: weapon_spawn_projectile, weapon_eject_shell) */
    char unknown_54[0x04];       /* +0x54 nothing uses it by name; its meaning is open */
    int alt_cost;                /* +0x58 (+0x1c0) */
    int alt_damage;              /* +0x5c (+0x1c4) */
    int alt_hit_kind;            /* +0x60 (+0x1c8) */
    float alt_lock_range;        /* +0x64 as weapon.h's Weapon at this offset (verified: offsets) */
    float alt_inner_radius;         /* +0x68 as weapon.h's Weapon at this offset (verified: offsets) */
    float alt_falloff;         /* +0x6c as weapon.h's Weapon at this offset (verified: offsets) */
    float alt_fire_rate;         /* +0x70 as weapon.h's Weapon at this offset (verified: offsets) */
    char unknown_74[0x04];       /* +0x74 nothing uses it by name; its meaning is open */
    int alt_burst_limit;         /* +0x78 as weapon.h's Weapon at this offset (verified: offsets) */
    float alt_fire_range;        /* +0x7c as weapon.h's Weapon at this offset (verified: offsets) */
    int alt_projectile_type;     /* +0x80 the alternate fire's projectile type handed to ammo_create, 0 none; 0x71 also
                                  * picks shell model 0x77 (verified: weapon_spawn_projectile, weapon_eject_shell) */
    char unknown_84[0x04];       /* +0x84 nothing uses it by name; its meaning is open */
    float knockback;             /* +0x88 (+0x1f0) answered to MSG_KNOCKBACK (verified) */
    int max_damage;              /* +0x8c (+0x1f4) */
    int max_capacity;            /* +0x90 (+0x1f8) */
    int max_burst_limit;         /* +0x94 (+0x1fc) */
    int fire_effect;             /* +0x98 as weapon.h's Weapon at this offset (verified: offsets) */
    int alt_fire_effect;         /* +0x9c as weapon.h's Weapon at this offset (verified: offsets) */
    int fire_sound;              /* +0xa0 as weapon.h's Weapon at this offset (verified: offsets) */
    int alt_fire_sound;          /* +0xa4 as weapon.h's Weapon at this offset (verified: offsets) */
    int reload_sound;            /* +0xa8 as weapon.h's Weapon at this offset (verified: offsets) */
    int hit_sound;               /* +0xac as weapon.h's Weapon at this offset (verified: offsets) */
    int alt_hit_sound;           /* +0xb0 as weapon.h's Weapon at this offset (verified: offsets) */
    int creature_hit_sound;      /* +0xb4 as weapon.h's Weapon at this offset (verified: offsets) */
    int alt_creature_hit_sound;  /* +0xb8 as weapon.h's Weapon at this offset (verified: offsets) */
    int recharge_rate;           /* +0xbc (+0x224) rounds recharged per second, 0 none; a recharging weapon asks no
                                  * reload (verified) */
    float lock_duration;         /* +0xc0 as weapon.h's Weapon at this offset (verified: offsets) */
    char unknown_c4[0x04];       /* +0xc4 nothing uses it by name; its meaning is open */
    float wait;                  /* +0xc8 as weapon.h's Weapon at this offset (verified: offsets) */
    float alt_wait;              /* +0xcc as weapon.h's Weapon at this offset (verified: offsets) */
    int burst_shots;             /* +0xd0 (+0x238) shots fired in the current burst (verified) */
    int alt_counter;             /* +0xd4 as weapon.h's Weapon at this offset (verified: offsets) */
    Actor *effect_actor;         /* +0xd8 as weapon.h's Weapon at this offset (verified: offsets) */
    float effect_timer;          /* +0xdc as weapon.h's Weapon at this offset (verified: offsets) */
    int effect_handle;           /* +0xe0 as weapon.h's Weapon at this offset (verified: offsets) */
    char unknown_e4[0x04];       /* +0xe4 nothing uses it by name; its meaning is open */
    int beam;                    /* +0xe8 as weapon.h's Weapon at this offset (verified: offsets) */
    int shots_fired;             /* +0xec (+0x254) */
    Actor *last_hit;             /* +0xf0 (+0x258) */
} WeaponData;

#define POSITION(a) ((a)->attach ? actor_target_position((a)->attach) : &(a)->pos)
/* What this weapon hangs on; 0 when nothing. */
#define PARENT() (w->actor.attach ? ((Attach *)w->actor.attach)->parent : 0)

#define PARENT_NOW() (w->actor.attach ? ((Attach *)w->actor.attach)->parent : 0)

int weapon_message(Weapon *w, Actor *sender, int message, int data, void *reply)
{
    WeaponData *d = (WeaponData *)ACTOR_DATA(w);
    Actor *holder = PARENT();

    if (!holder)
        holder = w->actor.owner;
    switch (message) {
    case MSG_START:
        if (holder) {
            Actor *target = (Actor *)data;
            int alt = d->mode_flags >> 31;
            int shoots = 0;
            int cost;

            if ((!alt && (d->mode_flags & 0x20)) || (alt && (d->mode_flags & 0x40)))
                shoots = 1;
            cost = !alt ? d->cost : d->alt_cost;
            if (d->kind == 0x125) {
                RwMatrix *m = (RwMatrix *)(holder->attach ? path_point_position(holder->attach) : (void *)&holder->right);

                copy_vec3(&w->actor.right, &m->right);
                copy_vec3(&w->actor.up, &m->up);
                copy_vec3(&w->actor.forward, &m->at);
                actor_rotate_y(&w->actor, 0x200);
                weapon_throw(w);
            } else if (weapon_ready(w)) {
                int rounds = d->mode_flags & 0x4000 ? ACTOR_HEALTH(sender) : d->ammo;

                if (rounds < cost) {
                    weapon_empty_click(w);
                } else {
                    float radius;
                    int kind;
                    int area;
                    Actor *hit;

                    weapon_spend_rounds(w);
                    weapon_fire_feedback(w, sender == controlled_actor, alt);
                    weapon_muzzle_fx(w, alt);
                    d->mode_flags |= 0x40000000;
                    radius = -1.0f;
                    if (d->kind == 0x11f)
                        radius = 10.0f;
                    else if (d->kind == 0x120 || d->kind == 0x121)
                        radius = 15.0f;
                    else if (d->kind == 0x124)
                        radius = 20.0f;
                    else if (d->kind == 0x12f)
                        radius = 5.0f;
                    if (0.0f < radius)
                        weapon_alert_noise(w, radius);
                    kind = alt ? d->alt_hit_kind : d->hit_kind;
                    area = 0;
                    if (kind == 7 || kind == 8 || kind == 10)
                        area = 1;
                    hit = 0;
                    if (shoots) {
                        weapon_spawn_projectile(w, target, 0, 0, 0);
                    } else {
                        d->shots_fired++;
                        if (area) {
                            weapon_area_fire(w, alt, holder);
                        } else {
                            if (target) {
                                PaddedVec end;
                                PaddedVec here;
                                PaddedVec aim;

                                copy_vec3(&here.v, POSITION(&w->actor));
                                actor_send_message(target, &w->actor, MSG_AIM_POINT, (int)&aim, 0);
                                hit = actor_segment_query(sender, &here.v, &aim.v, &end.v, 0x3a, d->lock_range);
                                if (hit) {
                                    weapon_lock_on(w, hit, alt, &end.v, 0);
                                } else if (target->kind != KIND_HOLO_TARGET && target->body_shape == 1) {
                                    copy_vec3(&end.v, &aim.v);
                                    weapon_lock_on(w, target, alt, &aim.v, 0);
                                    hit = target;
                                }
                            }
                            if (!hit) {
                                PaddedVec dir;
                                PaddedVec point;
                                PaddedVec to;
                                PaddedVec normal;
                                float range;
                                float spread;
                                int what;

                                {
                                    PaddedVec forward;

                                    actor_forward(&forward.v, &w->actor);
                                    copy_vec3(&dir.v, &forward.v);
                                }
                                {
                                    PaddedVec from;
                                    PaddedVec far;

                                    copy_vec3(&from.v, POSITION(&w->actor));
                                    range = d->lock_range;
                                    {
                                        PaddedVec step;

                                        scale_vec3(&step.v, &dir.v, range);
                                        add_vec3(&far.v, &from.v, &step.v);
                                    }
                                    spread = range / 50.0f;
                                    copy_vec3(&to.v, &far.v);
                                    to.v.x += rand_bell() * spread;
                                    to.v.y += rand_bell() * spread;
                                    to.v.z += rand_bell() * spread;
                                    hit = actor_segment_query(sender, POSITION(&w->actor), &to.v, &far.v, 0x3a, 1e37f);
                                    what = weapon_trace(sender, &from.v, &to.v, (int *)&hit, &point.v, &normal.v, 0, 0);
                                    if (what == 1) {
                                        /* nudge: the call stands here twice, once for each arm of a test (verified: the
                                         * registers need its second use, and GCC then makes the two one); that the
                                         * test is this one is inferred */
                                        if (holder == sender)
                                            weapon_lock_on(w, hit, alt, &far.v, 0);
                                        else
                                            weapon_lock_on(w, hit, alt, &far.v, 0);
                                    } else if (what) {
                                        PaddedVec trail;

                                        copy_vec3(&trail.v, &point.v);
                                        weapon_shot_trail(w, &trail.v, 0, &normal.v);
                                        weapon_world_impact(w, &point.v, &normal.v, what);
                                    } else {
                                        PaddedVec trail;

                                        copy_vec3(&trail.v, &to.v);
                                        weapon_shot_trail(w, &trail.v, 0, 0);
                                    }
                                }
                            }
                        }
                    }
                    if (d->ammo == 0 && cost > 0 && d->recharge_rate == 0) {
                        if (d->kind == 0x11f)
                            d->ammo = 0x7fff;
                        else
                            actor_send_message(holder, &w->actor, 0x18, (int)&d->capacity, 0);
                    }
                }
                d->burst_shots++;
            }
        }
        break;
    case 5:
        if (!holder) {
            PaddedVec here;
            PaddedVec there;

            copy_vec3(&here.v, w->actor.attach ? actor_target_position(w->actor.attach) : &w->actor.pos);
            copy_vec3(&there.v, POSITION(sender));
            if (vec3_distance_inline(&here.v, &there.v) <= 1.5f)
                actor_send_message(sender, &w->actor, MSG_PICK_UP, 0, 0);
        }
        break;
    case MSG_TAKE_ITEM:
        if (!holder) {
            attach_to_actor(&w->actor, sender);
            weapon_play_reload_sound(w);
            w->actor.flags |= 8;
        }
        break;
    case 0xd:
        *(int *)data = d->kind;
        break;
    case MSG_SET_AMMO:
        d->ammo = *(int *)data;
        weapon_play_reload_sound(w);
        break;
    case 0x2e:
        copy_vec3(&w->actor.pos, (RwV3d *)data);
        w->actor.flags |= ACTOR_MOVED;
        break;
    case 0x2f:
        copy_vec3(&w->actor.right, &((RwMatrix *)data)->right);
        copy_vec3(&w->actor.up, &((RwMatrix *)data)->up);
        copy_vec3(&w->actor.forward, &((RwMatrix *)data)->at);
        break;
    case MSG_AMMO: {
        int type = w->actor.type;

        if (type == 0x125) {
            *(int *)data = 1;
        } else if (d->mode_flags & 0x4000) {
            Actor *feeds;
            int left;

            if (w->actor.attach && ((Attach *)w->actor.attach)->parent) {
                feeds = ((Attach *)w->actor.attach)->parent;
            } else {
                feeds = w->actor.owner;
                if (!feeds)
                    feeds = &w->actor;
            }
            left = ACTOR_HEALTH(feeds) - 1;
            d->ammo = left / d->cost;
            *(int *)data = left;
        } else {
            if (d->mode_flags & 2)
                *(int *)data = d->ammo;
            else
                *(int *)data = d->ammo;
            if (reply)
                *(int *)reply = ((struct ItemAndWeaponTables *)item_table)->ammo_reserve[type - WEAPON_FIRST_TYPE];
        }
        break;
    }
    case 0x57:
        w->lock_target = (Actor *)data;
        weapon_lock_reticle(w);
        break;
    case 0x60:
        if (d->ammo == 0) {
            Actor *asked;

            if (!w->actor.attach)
                asked = 0;
            else if (((Attach *)w->actor.attach)->flags & 4)
                asked = 0;
            else
                asked = ((Attach *)w->actor.attach)->parent;
            if (asked) {
                int empty;

                if (d->recharge_rate > 0)
                    empty = 0;
                if (w->actor.type == 0x120 || w->actor.type == 0x121)
                    empty = 1;
                else
                    actor_send_message(PARENT(), &w->actor, 0x5f, (int)&empty, 0);
                if (empty)
                    actor_send_message(PARENT(), &w->actor, 0x18, (int)&d->capacity, 0);
            }
        }
        break;
    case 0x61:
        weapon_eject_shell(w);
        if (d->kind == 0x124 && (int)d->mode_flags < 0 && d->ammo)
            weapon_eject_shell(w);
        break;
    case MSG_KNOCKBACK:
        *(float *)data = d->knockback;
        break;
    case 0x64:
        weapon_aim_trace((void *)data);
        break;
    case 0x63:
        if (((int *)data)[17])
            d->mode_flags |= 0x80000000;
        else
            d->mode_flags &= 0x7fffffff;
        weapon_fire_shot(w, (void *)data, (char *)data + 16, (char *)data + 32, ((int *)data)[16]);
        break;
    case 0x7c:
        if (*(int *)data == 1)
            *(int *)data = d->burst_limit;
        break;
    case 0x7d:
        item_template_find(w->actor.type);
        switch (data) {
        case 2:
            if (d->max_burst_limit < d->burst_limit + *(int *)reply)
                *(int *)reply = 0;
            else
                d->burst_limit += *(int *)reply;
            break;
        case 3:
            if (d->max_capacity < d->capacity + *(int *)reply)
                *(int *)reply = 0;
            else
                d->capacity += *(int *)reply;
            break;
        case 1:
            if (d->max_damage < d->damage + *(int *)reply) {
                *(int *)reply = 0;
            } else {
                d->damage += *(int *)reply;
                d->alt_damage += *(int *)reply;
            }
            break;
        }
        break;
    case MSG_AIM_POINT:
        weapon_muzzle_position(w, (RwV3d *)data);
        break;
    case 0x5b:
        *(int *)data = d->last_hit == sender;
        d->last_hit = 0;
        break;
    case 0x49:
        *(int *)data = weapon_ready(w);
        break;
    default:
        return item_message(&w->actor, sender, message, data, reply);
    }
    return 1;
}

/* The per-type default sets ammo_defaults jumps to (no export entry: the export folds them into weapon_message's
 * range, after its end; each is compared at its own address, include/ammo.h). One routine a projectile type: it
 * stores that type's range, speed, flags and other parameters into the record (verified: the jump table at
 * 0x3f6bc0 and each routine's stores; the stores' order is the original's). Written in run r1129. */
void ammo_defaults_117(AmmoRecord *r)
{
    r->range = 150;
    r->hit_type = 1;
    r->speed = 45.0f;
    r->trail = -1;
    r->damage = 0;
    r->blast_radius = 0.0f;
    r->blast_inner = 0.0f;
    r->falloff = 0;
    r->spin = 0;
    r->flags = 32768;
}

void ammo_defaults_118(AmmoRecord *r)
{
    r->range = 150;
    r->hit_type = 4;
    r->blast_radius = 4.0f;
    r->blast_inner = 1.0f;
    r->falloff = 15;
    r->speed = 15.0f;
    r->lob_angle = 45.0f;
    r->trail = -1;
    r->damage = 0;
    r->spin = 0;
    r->flags = 32769;
}

void ammo_defaults_131(AmmoRecord *r)
{
    r->range = 150;
    r->hit_type = 11;
    r->blast_radius = 2.0f;
    r->blast_inner = 0.5f;
    r->falloff = 15;
    r->speed = 19.0f;
    r->lob_angle = 15.0f;
    r->flags = 33537;
    r->damage = 0;
    r->spin = 0;
    r->flight_sound = 462;
}

void ammo_defaults_133(AmmoRecord *r)
{
    r->hit_type = 1;
    r->range = 150;
    r->damage = 10;
    r->damage2 = 1;
    r->hit_type2 = 12;
    r->speed = 15.0f;
    r->trail = -1;
    r->flags = 536871236;
    r->beam_length = 3.0f;
    r->beam_width = 0.600000024f;
    r->blast_radius = 0.0f;
    r->blast_inner = 0.0f;
    r->falloff = 0;
    r->spin = 0;
    r->flight_sound = 461;
}

void ammo_defaults_129(AmmoRecord *r)
{
    r->range = 250;
    r->hit_type = 4;
    r->blast_radius = 4.0f;
    r->blast_inner = 1.0f;
    r->falloff = 15;
    r->speed = 8.0f;
    r->trail = -1;
    r->heading_weight = 5.0f;
    r->flags = 28928;
    r->damage = 0;
    r->spin = 0;
    r->flight_sound = 463;
}

void ammo_defaults_115(AmmoRecord *r)
{
    r->range = 150;
    r->hit_type = 4;
    r->blast_radius = 4.0f;
    r->blast_inner = 1.0f;
    r->falloff = 15;
    r->speed = 25.0f;
    r->trail = -1;
    r->damage = 0;
    r->spin = 0;
    r->flags = 256;
}

void ammo_defaults_116(AmmoRecord *r)
{
    r->range = 150;
    r->hit_type = 10;
    r->speed = 25.0f;
    r->trail = -1;
    r->damage = 0;
    r->blast_radius = 0.0f;
    r->blast_inner = 0.0f;
    r->falloff = 0;
    r->spin = 0;
    r->flags = 256;
}

void ammo_defaults_293(AmmoRecord *r)
{
    r->range = 30;
    r->damage = 90;
    r->hit_type = 4;
    r->blast_radius = 4.0f;
    r->blast_inner = 1.0f;
    r->falloff = 15;
    r->speed = 10.0f;
    r->trail = -1;
    r->flags = 73;
}

void ammo_defaults_120(AmmoRecord *r)
{
    r->range = 150;
    r->damage = 10;
    r->hit_type = 1;
    r->speed = 15.0f;
    r->trail = -1;
    r->flags = 260;
    r->beam_length = 0.25f;
    r->blast_radius = 0.0f;
    r->blast_inner = 0.0f;
    r->falloff = 0;
    r->spin = 0;
    r->beam_width = 0.0500000007f;
}

void ammo_defaults_127(AmmoRecord *r)
{
    r->range = 150;
    r->hit_type = 11;
    r->blast_radius = 2.0f;
    r->blast_inner = 0.5f;
    r->falloff = 15;
    r->speed = 21.0f;
    r->lob_angle = 30.0f;
    r->damage = 0;
    r->spin = 0;
    r->flags = 769;
}

void ammo_defaults_125(AmmoRecord *r)
{
    r->range = 150;
    r->hit_type = 1;
    r->speed = 30.0f;
    r->trail = -1;
    r->damage = 0;
    r->blast_radius = 0.0f;
    r->blast_inner = 0.0f;
    r->falloff = 0;
    r->spin = 0;
    r->flags = 33024;
}

void ammo_defaults_126(AmmoRecord *r)
{
    r->range = 150;
    r->hit_type = 1;
    r->speed = 20.0f;
    r->trail = -1;
    r->flags = 33024;
    r->damage = 0;
    r->blast_radius = 0.0f;
    r->blast_inner = 0.0f;
    r->falloff = 0;
    r->spin = 0;
    r->flight_sound = 466;
}

void ammo_defaults_113(AmmoRecord *r)
{
    r->range = 150;
    r->damage = 90;
    r->hit_type = 4;
    r->blast_radius = 4.0f;
    r->blast_inner = 1.0f;
    r->falloff = 15;
    r->speed = 19.0f;
    r->lob_angle = 15.0f;
    r->flags = 33089;
    r->spin = 0;
    r->flight_sound = 157;
}

void ammo_defaults_110(AmmoRecord *r)
{
    r->range = 600;
    r->damage = 250;
    r->hit_type = 4;
    r->blast_radius = 4.0f;
    r->blast_inner = 1.0f;
    r->falloff = 20;
    r->speed = 25.0f;
    r->trail = -1;
    r->heading_weight = 5.0f;
    r->flags = 34048;
    r->spin = 0;
    r->flight_sound = 464;
}

void ammo_defaults_119(AmmoRecord *r)
{
    r->range = 150;
    r->damage = 10;
    r->hit_type = 1;
    r->speed = 25.0f;
    r->trail = -1;
    r->blast_radius = 0.0f;
    r->blast_inner = 0.0f;
    r->falloff = 0;
    r->spin = 0;
    r->flags = 256;
}

void ammo_defaults_128(AmmoRecord *r)
{
    r->word_b8 = 1;
    r->word_b4 = 707;
    r->field_bc = 1.5f;
    r->range = 150;
    r->hit_type = 1;
    r->speed = 15.0f;
    r->trail = -1;
    r->flags = 1378560;
    r->damage = 0;
    r->blast_radius = 0.0f;
    r->blast_inner = 0.0f;
    r->falloff = 0;
    r->spin = 0;
    r->fx_amount = 0.0299999993f;
}

void ammo_defaults_123(AmmoRecord *r)
{
    r->range = 150;
    r->damage = 10;
    r->hit_type = 1;
    r->speed = 25.0f;
    r->trail = -1;
    r->blast_radius = 0.0f;
    r->blast_inner = 0.0f;
    r->falloff = 0;
    r->spin = 0;
    r->flags = 33024;
}

void ammo_defaults_114(AmmoRecord *r)
{
    r->range = 150;
    r->hit_type = 1;
    r->speed = 30.0f;
    r->trail = -1;
    r->damage = 0;
    r->blast_radius = 0.0f;
    r->blast_inner = 0.0f;
    r->falloff = 0;
    r->spin = 0;
    r->flags = 256;
}

void ammo_defaults_112(AmmoRecord *r)
{
    r->flags = 2;
    r->hit_sound = 291;
    r->creature_hit_sound = 291;
}
