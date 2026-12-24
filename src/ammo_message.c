/* ammo_message 0x14eb30: byte for byte the original's (match_check.py: MATCH, 2026-12-23, since its vectors are
 * 16-byte locals moved by whole-vector inline helpers, the distance is maths.h's inline VU0 one, and MSG_USE's two
 * ends share one return).
 * The projectile's message handler. Message 1 (placed / thrown) sets up the type's effects and light, then moves it
 * to the sender's muzzle and sets its owner; 2 clears flag 0x40000000; 5 and 6 attach or pick it up (5: kills it,
 * with message 7 to the sender, when within 1.5 of it); 32 uses the grenade types and hands the copy to the player;
 * 46 and 47 set its position, or position and matrix; 100 aims a trace; the rest go to item_message. */
#include "ammo.h"
#include "attach.h"
#include "gameplay.h"
#include "item.h"
#include "inventory.h"
#include "rand.h"
#include "system.h"
#include "weapon.h"
#include "actor.h"
#include "maths.h"


/* The attacher of an item: the actor it hangs on, 0 when free or when its matrix is the world one. */
static __inline__ Actor *held_by(Actor *a)
{
    Attach *at = (Attach *)a->attach;

    if (at == 0)
        return 0;
    if (at->flags & ATTACH_FOLLOW)
        return 0;
    return at->parent;
}

/* Where the sender is: its attachment's position, or its own. */
static __inline__ RwV3d *sender_position(Actor *sender)
{
    if (sender->attach != 0)
        return actor_target_position(sender->attach);
    return &sender->pos;
}

/* A vector as the original keeps one: 16 bytes, the last word unused (inferred: the frame's slots, the actor's fields). */
typedef struct { RwV3d v; float unused; } PaddedVec;

static __inline__ void copy_vec3(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void copy_all(RwV3d *dst, RwV3d *src)
{
    float x = src->x;
    float y = src->y;
    float z = src->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void set_vec3(RwV3d *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void scale_vec3(RwV3d *dst, RwV3d *v, float k)
{
    dst->x = k * v->x;
    dst->y = k * v->y;
    dst->z = k * v->z;
}

static __inline__ void add_vec3(RwV3d *dst, RwV3d *a, RwV3d *b)
{
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

/* The distance between two points, each copied first. */
static __inline__ float point_distance(RwV3d *p, RwV3d *q)
{
    RwV3d a;
    RwV3d b;

    copy_vec3(&a, p);
    copy_vec3(&b, q);
    return vec3_distance_inline(&a, &b);
}

int ammo_message(Actor *actor, Actor *sender, int message, int data, void *reply)
{
    AmmoRecord *r = &((Ammo *)actor)->r;
    PaddedVec offset;

    set_vec3(&offset.v, 0.0f, 0.0f, 0.0f);

    switch (message) {
    case MSG_START:
        /* message 1: set up the type's effects */
        switch (r->type) {
        case 118: {
            Actor *light;

            muzzle_light_template(0xff0000, 100.0f, 1.0f);
            light = actor_spawn_attached(actor, &muzzle_light_record);
            ACTOR_FIELD(light, int, 0x1c0) = message;
            r->w98 = message;
            r->word6c = (int)light;
            break;
        }
        case 113: {
            char *effect_data;

            r->w98 = 1;
            r->word6c = 0;
            if (effect_container != 0) {
                effect_data = ACTOR_DATA((Actor *)effect_container);
                r->trail = effect_start(actor, *(int *)(effect_data + 104), sender_position(sender), 1, 0.0f, 0);
            }
            break;
        }
        case 112:
            r->life_frames = 0;
            break;
        case 110: {
            Actor *light;
            EffectContainer *cont;

            muzzle_light_template(255, 100.0f, 2.0f);
            light = actor_spawn_attached(actor, &muzzle_light_record);
            cont = (EffectContainer *)*(int *)&effect_container;   /* read as a word: the original keeps this before the stores (verified order) */
            r->word6c = (int)light;
            ACTOR_FIELD(light, int, 0x1c0) = 1;
            if (cont != 0 && r->w98 == 0) {
                char *effect_data = ACTOR_DATA((Actor *)cont);

                /* stored as a pointer: the original reads the next effect id before this store (verified order) */
                *(void **)&r->trail = (void *)effect_start(actor, *(int *)(effect_data + 84), 0, 1, 0.0f, 2);
                r->trail2 = effect_start(actor, *(int *)(effect_data + 92), 0, 1, 0.0f, 2);
            }
            break;
        }
        case 114:
        case 119: {
            float k = __builtin_fabsf(rand_bell());
            float x = r->velocity.x * k * (1.0f / 30.0f);
            float y = r->velocity.y * k * (1.0f / 30.0f);
            float z = r->velocity.z * k * (1.0f / 30.0f);

            offset.v.x = x;
            offset.v.y = y;
            offset.v.z = z;
            break;
        }
        case 117:
            if (effect_container != 0)
                r->trail = effect_start(actor, ACTOR_FIELD((Actor *)effect_container, int, 0x1c8), 0, 1, 1.75f, 2);
            break;
        case 123: {
            char *effect_data;

            if (effect_container != 0) {
                effect_data = ACTOR_DATA((Actor *)effect_container);
                r->trail = effect_start(actor, *(int *)(effect_data + 20), sender_position(sender), 1, 0.0f, 0);
            }
            break;
        }
        case 131:
            if (effect_container != 0) {
                char *effect_data = ACTOR_DATA((Actor *)effect_container);

                r->trail = effect_start(actor, *(int *)(effect_data + 36), sender_position(sender), 0, 2.0f, 0);
                effect_start(sender, *(int *)(effect_data + 48), sender_position(sender), 1, 0.0f, 0);
            }
            break;
        case 121:
        case 122:
            r->life_frames = 450;
            actor_play_sound(r->spawn_sound, actor, 0, offset.v.x, offset.v.x, 0);
            break;
        case 125:
            if (effect_container != 0) {
                char *effect_data = ACTOR_DATA((Actor *)effect_container);
                float scale = 1.0f;

                if (0.0f < r->f2c)
                    scale = 2.0f;
                r->trail = effect_start(actor, *(int *)(effect_data + 56), sender_position(sender), 0, scale, 0);
            } else {
                debug_printf("NO PARTICLE CONTAINER ON LEVEL!!!\n");
            }
            break;
        case 115:
        case 116:
        case 293:
            r->word6c = 0;
            break;

        case 126:
            if (effect_container != 0) {
                char *effect_data = ACTOR_DATA((Actor *)effect_container);
                float scale = 1.0f;

                if (0.0f < r->f2c)
                    scale = 2.0f;
                r->trail = effect_start(actor, *(int *)(effect_data + 64), sender_position(sender), 1, scale, 0);
            } else {
                debug_printf("NO PARTICLE CONTAINER ON LEVEL!!!\n");
            }
            break;
        default:
            break;
        }

        if (r->flags & 1) {
            if (AMMO_TARGET(actor) != 0)
                ammo_lob_at_target(actor, AMMO_TARGET(actor));
        }
        if ((unsigned int)(r->type - 121) >= 2)
            actor_set_owner(actor, sender);
        if (actor->type != 112) {
            PaddedVec muzzle;

            if (weapon_muzzle_position((Weapon *)sender, &muzzle.v) && scope_view_active == 0) {
                add_vec3(&muzzle.v, &muzzle.v, &offset.v);
                actor->flags |= 0x2000000;
                copy_vec3(&actor->pos, &muzzle.v);
            }
        }
        return 1;

    case MSG_STOP:
        r->flags &= 0xbfffffff;
        return 1;

    case 46: {
        RwV3d *p = (RwV3d *)data;
        RwV3d *pos = &actor->pos;

        actor->flags |= 0x2000000;
        copy_vec3(pos, p);
        return 1;
    }

    case 47: {
        RwMatrix *m = (RwMatrix *)data;

        copy_vec3(&actor->right, &m->right);
        copy_vec3(&actor->up, &m->up);
        copy_vec3(&actor->forward, &m->at);
        return 1;
    }

    case 100:
        weapon_aim_trace((void *)data);
        return 1;

    case 5:
        if (held_by(actor) != 0)
            break;
        {
            PaddedVec here;
            PaddedVec from;

            copy_vec3(&here.v, actor->attach ? actor_target_position(actor->attach) : &actor->pos);
            copy_vec3(&from.v, sender_position(sender));
            if (vec3_distance_inline(&here.v, &from.v) <= 1.5f) {
                r->life_frames = -1;
                actor_send_message(sender, actor, MSG_PICK_UP, 0, 0);
                return 1;
            }
        }
        break;

    case MSG_TAKE_ITEM:
        if (held_by(actor) != 0)
            break;
        attach_to_actor(actor, sender);
        actor->flags |= 8;
        return 1;

    case MSG_USE: {
        int local;
        Actor *item;

        if ((unsigned int)(actor->type - 121) >= 2)
            break;
        item_use(actor);
        local = 0;
        item = actor_spawn_item_at(actor);
        item->flags = (item->flags | 8) & 0xf7ffffff;
        actor_send_message(controlled_actor, actor, 16, (int)item, &local);
        if (local != 0) {
            inventory_remove((Weapon *)actor);
            actor_send_message(actor, 0, MSG_DELETE, 0, 0);
            if (reply != 0)
                *(int *)reply = 1;
        } else {
            actor_send_message(item, actor, MSG_DELETE, 0, 0);
        }
        return 1;
    }
    }
    return item_message(actor, sender, message, data, reply);
}
