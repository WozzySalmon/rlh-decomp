/* egg_sack_burst 0x12e840: a landed egg sack bursts. It starts its effect (or an explosion of its radius), stops
 * its sound and plays the burst sound, sets flag 0x80, and sends hit message 10 (burst_damage, type 4) to every
 * actor of filter 0xa7 within its radius that has a clear line (the height clamped into the actor's). The camera
 * shakes by how close it is. If it has a hatchling declaration and fewer than hatch_limit hatchlings exist, it
 * makes up to hatch_count of them in a ring 1.5 round the sack, each only where the player can see it (clear
 * lines), facing the player, told message 0x6d with its spot, destroyed through egg_hatchling_delete. Last it puts
 * the sack back at its start, marks it moved, clears its table slot's dropped word and sets state 1. (verified
 * from the disassembly) */
#include "egg.h"
#include "creature.h"
#include "camera.h"
#include "camera_actor.h"
#include "collision.h"
#include "player.h"
#include "maths.h"
#include "sound.h"
#include "system.h"

/* a vector in a 16-byte slot, as the original's frame has them (the pad word is read by the callees, zero) */
typedef struct Slot { RwV3d v; float pad; } Slot;

void egg_sack_burst(Actor *actor)
{
    EggSack *sack = (EggSack *)actor;
    Slot pos, dir, ang, c, centre, player, floor_pt, a, b, cl;
    RwV3d *p;
    CreatureHit hit;
    ActorQuery query;
    Actor *other;
    float radius = sack->burst_radius;
    int hatch;

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    pos.pad = 0.0f; centre.pad = 0.0f; floor_pt.pad = 0.0f;
    pos.v.x = p->x; pos.v.y = p->y; pos.v.z = p->z;
    pos.v.y = pos.v.y + 0.1f;
    hit.damage = sack->burst_damage;
    if (sack->burst_effect != 0) {
        effect_start(actor, sack->burst_effect, 0.0f, &pos.v, 0, 0);
    } else {
        Slot v1, v2, v3, p2;

        v1.v.x = 0.0f; v1.v.y = 0.1f; v1.v.z = 0.0f; v1.pad = 0.0f;
        v2.v.x = 0.0f; v2.v.y = 0.5f; v2.v.z = 0.0f; v2.pad = 0.0f;
        v3.v.x = 0.0f; v3.v.y = 0.0f; v3.v.z = 0.0f; v3.pad = 0.0f;
        p2 = pos;
        explosion_spawn(radius, 0.333f, 1.0f, &p2.v, 0, &v1.v, &v2.v,
                        *(unsigned int *)egg_burst_colour_a, *(unsigned int *)egg_burst_colour_b, &v3.v, 0, 0);
    }
    actor_sound_stop(sack->sound, 0.0f);
    actor_play_sound(0x120, actor, 0, 0.0f, 0.0f, 0);
    actor->flags |= 0x80;
    hit.type = 4;
    hit.joint = 0;
    actor_query_set_options(actor_query_init_ret(&query, 0, &pos.v, radius, 360.0f), 1);
    actor_query_set_filter(&query, 0xa7);
    while ((other = actor_query_iterate(&query)) != 0) {
        if (other == actor)
            continue;
        p = other->attach ? actor_target_position(other->attach) : &other->pos;
        c.v.x = p->x; c.v.y = p->y; c.v.z = p->z;
        if (c.v.y < pos.v.y) {
            float top = c.v.y + other->height;

            if (top < pos.v.y)
                c.v.y = top;
            else
                c.v.y = pos.v.y;
        }
        if (collision_line_clear(&c.v, &pos.v)) {
            a = pos;
            b = c;
            if (vu0_distance(&a.v, &b.v) <= radius)
                actor_send_message(other, actor, MSG_HIT, (int)&hit, 0);
        }
    }

    p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    camera_eye_position(&centre.v, &game_camera);
    {
        float dx = p->x - centre.v.x;
        float dz = p->z - centre.v.z;
        float d2 = dx * dx + dz * dz;
        float amp;

        if (d2 < 1.0f)
            d2 = 1.0f;
        amp = (1.0f - d2 / 100.0f) * 0.05f;
        if (0.0f < amp)
            camera_shake(&game_camera, amp, 0.1f, 0.5f, 1.0f);   /* the 4th float is a literal 1.0 (verified: lui at,0x3f80; mtc1 at,$f15 at 0x12ec44) */
    }

    hatch = sack->hatch_decl;
    if (hatch >= 0 && sack->hatch_count > 0 && egg_hatchling_count < sack->hatch_limit) {
        int n = sack->hatch_limit - egg_hatchling_count;
        int step, angle = 0, i;
        Actor *decl;
        RwV3d *pp;
        Slot fwd, right;

        if (sack->hatch_count < n)
            n = sack->hatch_count;
        step = 0x7ff / n;
        decl = actor_by_decl_index(hatch);
        p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        centre.v.x = p->x; centre.v.y = p->y; centre.v.z = p->z;
        pp = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;
        player.v.x = pp->x; player.v.y = pp->y; player.v.z = pp->z;
        dir.v.x = player.v.x - centre.v.x;
        dir.v.y = 0.0f;
        dir.v.z = player.v.z - centre.v.z;
        camera_vu0_normalize(&dir.v);
        fwd.v.x = dir.v.x * 1.5f; fwd.v.y = dir.v.y * 1.5f; fwd.v.z = dir.v.z * 1.5f;
        right.v.x = -fwd.v.z; right.v.y = 0.0f; right.v.z = fwd.v.x;
        for (i = 0; i < n; i++) {
            float s = sin_table[angle & 0x7ff];
            float co = cos_table[angle & 0x7ff];
            RwV3d off;
            RwMatrix m;
            Actor *h;

            off.x = s * right.v.x + co * fwd.v.x;
            off.y = s * right.v.y + co * fwd.v.y;
            off.z = s * right.v.z + co * fwd.v.z;
            floor_pt.v.x = centre.v.x + off.x;
            floor_pt.v.y = centre.v.y + off.y;
            floor_pt.v.z = centre.v.z + off.z;
            a.v.x = floor_pt.v.x; a.v.y = floor_pt.v.y + 0.5f; a.v.z = floor_pt.v.z;
            b.v.x = player.v.x; b.v.y = player.v.y + 0.5f; b.v.z = player.v.z;
            cl.v.x = centre.v.x; cl.v.y = centre.v.y + 0.5f; cl.v.z = centre.v.z;
            if (collision_line_clear(&b.v, &a.v) && collision_line_clear(&b.v, &cl.v)) {
                ang.v.x = player.v.x - floor_pt.v.x;
                ang.v.y = player.v.y - floor_pt.v.y;
                ang.v.z = player.v.z - floor_pt.v.z;
                camera_vu0_normalize(&ang.v);
                matrix_from_direction(&m, &ang.v);
                h = actor_create(decl->kind, 0, &centre.v, &m, ACTOR_DATA(decl), 0, 0);
                actor_send_message(h, 0, 0x6d, (int)&floor_pt.v, 0);
                if (egg_hatchling_callback == 0)
                    egg_hatchling_callback = h->destroy;
                h->destroy = egg_hatchling_delete;
                ((Creature *)h)->life_flags |= 0x10000000;
                egg_last_hatchling = h;
                egg_hatchling_count = egg_hatchling_count + 1;
                angle += step;
                egg_drop_timer = 60.0f;
            }
        }
    }

    {
        int slot = egg_sack_slot(actor);

        if (slot < 0x20) {
            centre.v = sack->start;
            actor_set_body_position(actor, &centre.v);
            actor->flags2 |= 0x40000;
            egg_sack_table[slot].dropped = 0;
            sack->state = 1;
        }
    }
}
