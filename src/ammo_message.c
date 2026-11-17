/* ammo_message 0x14eb30: byte for byte the original's (match_check.py: MATCH, 2026-11-17, a0 pinned to the case's
 * actor copy and used as an extra input of the tied message asm, so reorg skips the redundant a0 reload and fills
 * the MSG_USE branch delay slot with a1).
 * The projectile's message handler. Message 1 (placed / thrown) sets up the type's effects
 * and light, then moves it to the sender's muzzle and sets its owner; 2 clears flag 0x40000000; 5 and 6 attach or
 * pick it up (5: kills it, with message 7 to the sender, when within 1.5 of it); 32 uses the grenade types and
 * hands the copy to the player; 46 and 47 set its position, or position and matrix; 100 aims a trace; the rest go
 * to item_message. */
#include "ammo.h"
#include "attach.h"
#include "gameplay.h"
#include "item.h"
#include "inventory.h"
#include "rand.h"
#include "system.h"
#include "weapon.h"
#include "actor.h"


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

/* The VU0 distance as this file inlines it: one 16-byte-aligned float[8] filled through a pinned pointer,
 * so the two points are read back from their stack copies in the original's order. */
static __inline__ float ammo_distance(RwV3d *a, RwV3d *b)
{
    float v[8] __attribute__((aligned(16)));
    register float *pa asm("$2");   /* nudge: the original reaches the first vector through v0 */
    float r;

    pa = v;
    pa[0] = a->x; pa[1] = a->y; pa[2] = a->z;
    pa[4] = b->x; pa[5] = b->y; pa[6] = b->z;
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\t"
        "vsub.xyz $vf5, $vf5, $vf4\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vsqrt Q, $vf4x\n\t"
        "vwaitq\n\t"
        "cfc2 $2, $vi22\n\t"
        "mtc1 $2, %0"
        : "=f"(r) : "r"(pa), "r"(v + 4) : "$2", "memory");
    return r;
}

int ammo_message(Actor *actor, Actor *sender, int message, int data, void *reply)
{
    register AmmoRecord *r asm("$18") = &((Ammo *)actor)->r; /* nudge: original record base in s2 */
    float offset[3];
    RwV3d muzzle;

    *(int *)&offset[0] = 0;
    *(int *)&offset[1] = 0;
    *(int *)&offset[2] = 0;

    switch (message) {
    case MSG_START: {
        /* message 1: set up the type's effects */
        {
        int ty;
        asm volatile("" ::: "$18");   /* nudge: break cse without a dependent load */
        ty = r->type;
        switch (ty) {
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
                effect_data = ACTOR_DATA(effect_container);
                r->trail = ((int (*)(Actor *, int, RwV3d *, int, float, int))effect_start)(actor, *(int *)(effect_data + 104), sender_position(sender), 1, 0.0f, 0);
            }
            break;
        }
        case 112:
            r->life_frames = 0;
            break;
        case 110: {
            Actor *light;
            Actor *cont;

            muzzle_light_template(255, 100.0f, 2.0f);
            light = actor_spawn_attached(actor, &muzzle_light_record);
            cont = effect_container;
            asm("" : "=&r"(cont) : "0"(cont));   /* nudge: rank the container load above the two stores */
            r->word6c = (int)light;
            ACTOR_FIELD(light, int, 0x1c0) = 1;
            if (cont != 0 && r->w98 == 0) {
                char *effect_data = ACTOR_DATA(cont);

                *(void **)&r->trail = (void *)((int (*)(Actor *, int, RwV3d *, int, float, int))effect_start)(actor, *(int *)(effect_data + 84), 0, 1, 0.0f, 2);
                *(void **)&r->trail2 = (void *)((int (*)(Actor *, int, RwV3d *, int, float, int))effect_start)(actor, *(int *)(effect_data + 92), 0, 1, 0.0f, 2);
            }
            break;
        }
        case 114:
        case 119: {
            float k = __builtin_fabsf(rand_bell());
            float vx = r->velocity.x, vy = r->velocity.y, vz = r->velocity.z;
            float inv = 1.0f / 30.0f;

            offset[0] = vx * k * inv;
            offset[1] = vy * k * inv;
            offset[2] = vz * k * inv;
            break;
        }
        case 117:
            if (effect_container != 0)
                r->trail = ((int (*)(Actor *, int, RwV3d *, int, float, int))effect_start)(actor, ACTOR_FIELD(effect_container, int, 0x1c8), 0, 1, 1.75f, 2);
            break;
        case 123: {
            char *effect_data;

            if (effect_container != 0) {
                effect_data = ACTOR_DATA(effect_container);
                r->trail = ((int (*)(Actor *, int, RwV3d *, int, float, int))effect_start)(actor, *(int *)(effect_data + 20), sender_position(sender), 1, 0.0f, 0);
            }
            break;
        }
        case 131:
            if (effect_container != 0) {
                char *effect_data = ACTOR_DATA(effect_container);

                r->trail = ((int (*)(Actor *, int, RwV3d *, int, float, int))effect_start)(actor, *(int *)(effect_data + 36), sender_position(sender), 0, 2.0f, 0);
                ((int (*)(Actor *, int, RwV3d *, int, float, int))effect_start)(sender, *(int *)(effect_data + 48), sender_position(sender), 1, 0.0f, 0);
            }
            break;
        case 121:
        case 122:
            r->life_frames = 450;
            actor_play_sound(r->spawn_sound, actor, 0, offset[0], offset[0], 0);
            break;
        case 125:
            if (effect_container != 0) {
                char *effect_data = ACTOR_DATA(effect_container);
                float scale = 1.0f;

                if (0.0f < r->f2c)
                    scale = 2.0f;
                r->trail = ((int (*)(Actor *, int, RwV3d *, int, float, int))effect_start)(actor, *(int *)(effect_data + 56), sender_position(sender), 0, scale, 0);
            } else {
                debug_printf("NO PARTICLE CONTAINER ON LEVEL!!!\n");
                asm volatile("" ::: "memory");  /* nudge: keep the two print blocks apart */
            }
            break;
        case 115:
        case 116:
        case 293:
            r->word6c = 0;
            break;

        case 126:
            if (effect_container != 0) {
                char *effect_data = ACTOR_DATA(effect_container);
                float scale = 1.0f;

                if (0.0f < r->f2c)
                    scale = 2.0f;
                r->trail = ((int (*)(Actor *, int, RwV3d *, int, float, int))effect_start)(actor, *(int *)(effect_data + 64), sender_position(sender), 1, scale, 0);
            } else {
                debug_printf("NO PARTICLE CONTAINER ON LEVEL!!!\n");
            }
            break;
        default:
            break;
        }
        }

        if (r->flags & 1) {
            if (AMMO_TARGET(actor) != 0)
                ammo_lob_at_target(actor, AMMO_TARGET(actor));
        }
        if ((unsigned int)(r->type - 121) >= 2)
            actor_set_owner(actor, sender);
        if (actor->type != 112 && weapon_muzzle_position((Weapon *)sender, &muzzle)
            && scope_view_active == 0) {
            RwV3d *pos = &actor->pos;
            register float fx asm("$f1"), fy asm("$f2"), fz asm("$f0");
            register float ox asm("$f3"), oy asm("$f4"), oz asm("$f5");

            int fl;
            ox = offset[0];
            fx = muzzle.x + ox;
            oy = offset[1];
            fy = muzzle.y + oy;
            muzzle.x = fx;
            asm("" : "=m"(muzzle.x) : "0"(muzzle.x), "r"(sender));   /* nudge: rank the muzzle.x store above the flags OR */
            pos->x = fx;
            pos->y = fy;
            muzzle.y = fy;
            oz = offset[2];
            fz = muzzle.z + oz;
            asm("" : "=f"(fz) : "0"(fz));
            asm("" : "=f"(fz) : "0"(fz));
            fl = actor->flags;
            fl |= 0x2000000;
            asm("" : "=r"(fl) : "0"(fl));   /* nudge: raise the flags OR */
            muzzle.z = fz;
            asm volatile("" ::: "memory");   /* nudge */
            asm("" : "=m"(muzzle.z) : "0"(muzzle.z), "r"(fl));   /* nudge */
            pos->z = muzzle.z;
            actor->flags = fl;
        }
        return 1;
    }

    case MSG_STOP:
        asm volatile("" ::: "$18");   /* nudge: break cse at the switch join */
        r->flags &= 0xbfffffff;
        return 1;

    case 46: {
        RwV3d *p = (RwV3d *)data;
        RwV3d *pos = &actor->pos;

        pos->x = p->x;
        actor->flags |= 0x2000000;
        pos->y = p->y;
        pos->z = p->z;
        return 1;
    }

    case 47: {
        RwV3d *m = (RwV3d *)data;
        RwV3d *dr = &actor->right, *du = &actor->up, *df = &actor->forward;
        RwV3d *sr = &m->x, *su = (RwV3d *)((float *)m + 4), *sf = (RwV3d *)((float *)m + 8);

        dr->x = sr->x; dr->y = sr->y; dr->z = sr->z;
        du->x = su->x; du->y = su->y; du->z = su->z;
        df->x = sf->x; df->y = sf->y; df->z = sf->z;
        return 1;
    }

    case 100:
        weapon_aim_trace((void *)data);
        return 1;

    case 5:
        if (held_by(actor) != 0)
            return item_message(actor, sender, message, data, reply);
        {
            RwV3d a;

            {
                RwV3d *here = actor->attach != 0 ? actor_target_position(actor->attach) : &actor->pos;

                muzzle.x = here->x; muzzle.y = here->y; muzzle.z = here->z;
            }
            {
                RwV3d *from = sender_position(sender);

                a.x = from->x; a.y = from->y; a.z = from->z;
            }
            if (!(ammo_distance(&muzzle, &a) <= 1.5f))
                return item_message(actor, sender, message, data, reply);
        }
        r->life_frames = -1;
        actor_send_message(sender, actor, MSG_PICK_UP, 0, 0);
        asm volatile("" ::: "memory");   /* nudge: keep this tail apart from the same call in MSG_USE */
        return 1;

    case MSG_TAKE_ITEM:
        if (held_by(actor) != 0)
            return item_message(actor, sender, message, data, reply);
        attach_to_actor(actor, sender);
        actor->flags |= 8;
        return 1;

    case MSG_USE: {
        int local;
        Actor *item;
        register int lv asm("$2");  /* nudge: the flag test is in v0 */

        { register Actor *pa0 asm("$4"); pa0 = actor;
          asm("" : "=r"(message) : "0"(message), "r"(pa0));   /* nudge: a0 live over the test */
        }
        if ((unsigned int)(actor->type - 121) >= 2)
            return item_message(actor, sender, message, data, reply);
        item_use(actor);
        local = 0;
        item = actor_spawn_item_at(actor);
        item->flags = (item->flags | 8) & 0xf7ffffff;
        actor_send_message(controlled_actor, actor, 16, (int)item, &local);
        lv = local;
        if (lv != 0) {
            inventory_remove((Weapon *)actor);
            actor_send_message(actor, 0, MSG_DELETE, 0, 0);
            if (reply != 0)
                *(int *)reply = 1;
            return 1;
        }
        asm("" : "=r"(lv) : "0"(lv));   /* nudge: end the flag register's life */
        actor_send_message(item, actor, MSG_DELETE, 0, 0);
        return 1;
    }

    default:
        return item_message(actor, sender, message, data, reply);
    }
}
