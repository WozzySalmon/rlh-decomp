/* ammo_message 0x14eb30: the projectile's message handler. Message 1 (placed / thrown) sets up the type's effects and light, then moves it to the sender's muzzle and sets its owner; 2 clears flag 0x40000000; 5 and 6 attach or pick it up (5: kills it, with message 7 to the sender, when within 1.5 of it); 32 uses the grenade types and hands the copy to the player; 46 and 47 set its position, or position and matrix; 100 aims a trace; the rest go to item_message. */
#include "ammo.h"
#include "attach.h"
#include "gameplay.h"
#include "item.h"
#include "inventory.h"
#include "rand.h"
#include "system.h"
#include "weapon.h"

void muzzle_light_template(int word8, float word10, float word12);   /* 0x145280 */
Actor *actor_spawn_attached(Actor *parent, void *record);            /* 0x1933d8: returns the new actor */
void weapon_aim_trace(void *data);                                   /* 0x1481d0 */
void ammo_lob_at_target(Actor *actor);                               /* 0x14e830 */
void actor_set_owner(Actor *actor, Actor *owner);                    /* 0x192cb8 */
int actor_play_sound(int sound, Actor *actor, int a2, int a3, float f12, float f13);   /* 0x195028 */

/* A word of the effect container's record (the effect ids; at +0x168 + offset; verified offsets). */
#define CONTAINER_WORD(off) (*(int *)((char *)effect_container + 0x168 + (off)))

/* The attacher of an item: the actor it hangs on, 0 when free or when its matrix is the world one. */
static Actor *held_by(Actor *a)
{
    Attach *at = (Attach *)a->attach;

    if (at == 0)
        return 0;
    if (at->flags & ATTACH_FOLLOW)
        return 0;
    return at->parent;
}

/* Where the sender is: its attachment's position, or its own. */
static RwV3d *sender_position(Actor *sender)
{
    if (sender->attach != 0)
        return actor_target_position(sender->attach);
    return &sender->pos;
}

int ammo_message(Actor *actor, Actor *sender, int message, int data, void *reply)
{
    AmmoRecord *r = &((Ammo *)actor)->r;
    float offset[3];
    RwV3d muzzle;

    offset[0] = 0.0f;
    offset[1] = 0.0f;
    offset[2] = 0.0f;

    switch (message) {
    case 6:
        if (held_by(actor) != 0)
            return item_message(actor, sender, message, data, reply);
        attach_to_actor(actor, sender);
        actor->flags |= 8;
        return 1;

    case 2:
        r->flags &= 0xbfffffff;
        return 1;

    case 5:
        if (held_by(actor) != 0)
            return item_message(actor, sender, message, data, reply);
        {
            RwV3d *here = actor->attach != 0 ? actor_target_position(actor->attach) : &actor->pos;
            RwV3d a, b;

            a.x = here->x; a.y = here->y; a.z = here->z;
            here = sender_position(sender);
            b.x = here->x; b.y = here->y; b.z = here->z;
            if (!(vu0_distance(&a, &b) <= 1.5f))
                return item_message(actor, sender, message, data, reply);
        }
        r->life_frames = -1;
        actor_send_message(sender, actor, 7, 0, 0);
        return 1;

    case 46:
        actor->pos.x = ((RwV3d *)data)->x;
        actor->flags |= 0x2000000;
        actor->pos.y = ((RwV3d *)data)->y;
        actor->pos.z = ((RwV3d *)data)->z;
        return 1;

    case 47: {
        float *m = (float *)data;

        actor->right.x = m[0];
        actor->right.y = m[1];
        actor->right.z = m[2];
        actor->body_pos.x = m[4];
        actor->body_pos.y = m[5];
        actor->body_pos.z = m[6];
        actor->forward.x = m[8];
        actor->forward.y = m[9];
        actor->forward.z = m[10];
        return 1;
    }

    case 100:
        weapon_aim_trace((void *)data);
        return 1;

    case 32: {
        int local = 0;
        Actor *item;

        if ((unsigned int)(actor->type - 121) >= 2)
            return item_message(actor, sender, message, data, reply);
        item_use(actor);
        item = actor_spawn_item_at(actor);
        item->flags = (item->flags | 8) & 0xf7ffffff;
        actor_send_message(controlled_actor, actor, 16, (int)item, &local);
        if (local != 0) {
            inventory_remove((Weapon *)actor);
            actor_send_message(actor, 0, 18, 0, 0);
            if (reply != 0)
                *(int *)reply = 1;
            return 1;
        }
        actor_send_message(item, actor, 18, 0, 0);
        return 1;
    }

    case 1:
        break;

    default:
        return item_message(actor, sender, message, data, reply);
    }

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
    case 113:
        r->w98 = 1;
        r->word6c = 0;
        if (effect_container != 0)
            r->trail = effect_start(actor, CONTAINER_WORD(104), 0.0f, sender_position(sender), 1, 0);
        break;
    case 112:
        r->life_frames = 0;
        break;
    case 110: {
        Actor *light;

        muzzle_light_template(255, 100.0f, 2.0f);
        light = actor_spawn_attached(actor, &muzzle_light_record);
        r->word6c = (int)light;
        ACTOR_FIELD(light, int, 0x1c0) = 1;
        if (effect_container != 0 && r->w98 == 0) {
            r->trail = effect_start(actor, CONTAINER_WORD(84), 0.0f, 0, 1, 2);
            r->trail2 = effect_start(actor, CONTAINER_WORD(92), 0.0f, 0, 1, 2);
        }
        break;
    }
    case 114:
    case 119: {
        float k = rand_bell();

        if (k < 0.0f)
            k = -k;
        offset[0] = r->velocity.x * k * (1.0f / 30.0f);
        offset[2] = r->velocity.z * k * (1.0f / 30.0f);
        offset[1] = r->velocity.y * k * (1.0f / 30.0f);
        break;
    }
    case 115:
    case 116:
    case 293:
        r->word6c = 0;
        break;
    case 117:
        if (effect_container != 0)
            r->trail = effect_start(actor, ACTOR_FIELD(effect_container, int, 0x1c8), 1.75f, 0, 1, 2);
        break;
    case 121:
    case 122:
        r->life_frames = 450;
        actor_play_sound(r->spawn_sound, actor, 0, 0, 0.0f, 0.0f);
        break;
    case 123:
        if (effect_container != 0)
            r->trail = effect_start(actor, CONTAINER_WORD(20), 0.0f, sender_position(sender), 1, 0);
        break;
    case 125:
        if (effect_container == 0) {
            debug_printf("NO PARTICLE CONTAINER ON LEVEL!!!\n");
        } else {
            float scale = 1.0f;

            if (0.0f < r->f2c)
                scale = 2.0f;
            r->trail = effect_start(actor, CONTAINER_WORD(56), scale, sender_position(sender), 0, 0);
        }
        break;
    case 126:
        if (effect_container == 0) {
            debug_printf("NO PARTICLE CONTAINER ON LEVEL!!!\n");
        } else {
            float scale = 1.0f;

            if (0.0f < r->f2c)
                scale = 2.0f;
            r->trail = effect_start(actor, CONTAINER_WORD(64), scale, sender_position(sender), 1, 0);
        }
        break;
    case 131:
        if (effect_container != 0) {
            r->trail = effect_start(actor, CONTAINER_WORD(36), 2.0f, sender_position(sender), 0, 0);
            effect_start(sender, CONTAINER_WORD(48), 0.0f, sender_position(sender), 1, 0);
        }
        break;
    default:
        break;
    }

    if (r->flags & 1) {
        if (AMMO_TARGET(actor) != 0)
            ammo_lob_at_target(actor);
    }
    if ((unsigned int)(r->type - 121) >= 2)
        actor_set_owner(actor, sender);
    if (actor->type == 112)
        return 1;
    if (!weapon_muzzle_position((Weapon *)sender, &muzzle))
        return 1;
    if (weapon_beam_suspended != 0)
        return 1;
    muzzle.x += offset[0];
    muzzle.y += offset[1];
    muzzle.z += offset[2];
    actor->pos.x = muzzle.x;
    actor->pos.y = muzzle.y;
    actor->flags |= 0x2000000;
    actor->pos.z = muzzle.z;
    return 1;
}
