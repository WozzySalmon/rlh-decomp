/* explosion_update 0x1d5f90: one update of an explosion actor. It first follows its source (the actor or joint it was made on): the particle burst and the actor move by how far the source moved. Then by type: 0 fades the flash actor out over `lead` seconds and, when the ramp ends, stops the puffs growing; 2 to 4 stop the puffs growing and fade them out when the ramp ends; 5 adds four fire particles each update from curves of time. At the end it deletes the actor once its life has passed and adds 1/30 to its time. Written from the disassembly; roles inferred. */
#include "explosion.h"
#include "burst.h"
#include "rand.h"
#include "creature.h"

RwV3d *actor_target_position(void *attach);   /* 0x1929b8 */
void *memset(void *dst, int value, unsigned int size);   /* 0x28c468 */
void actor_delete(Actor *actor);   /* 0x18bdc8 */
void particle_burst_move(int index, RwV3d *delta);   /* 0x1bd190: moves the burst's particles by delta (inferred) */
void particle_burst_set_colour(int index, Vec4f *colour);   /* 0x1bd108: sets the burst's colour (inferred) */

#define DT 0.033333335f      /* 0x3d088889: one update (1/30 s) */

void explosion_update(Actor *actor)
{
    ExplosionData *e = EXPLOSION(actor);
    float time, life;
    int kind;

    if (e->source) {
        RwV3d old, cur, delta, *base;

        old = e->follow_pos;
        if (e->joint) {
            actor_joint_world_position(e->source, e->joint, &cur);   /* the result is not tested (verified) */
        } else {
            base = e->source->attach ? actor_target_position(e->source->attach) : &e->source->pos;
            cur = *base;
        }
        delta.x = cur.x - old.x;
        delta.y = cur.y - old.y;
        delta.z = cur.z - old.z;
        particle_burst_move(e->burst, &delta);
        e->follow_pos = cur;
        base = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        actor->pos.x = base->x + delta.x;
        actor->pos.y = base->y + delta.y;
        actor->pos.z = base->z + delta.z;
        actor->flags |= 0x2000000;
    }

    kind = e->kind;
    time = e->time;
    switch (kind) {
    case 0:
        if (time < e->lead) {
            if (time < e->ramp) {
                if (e->ramp <= time + DT) {
                    float size = 0.0f;
                    RwV3d velocity = e->drift2;

                    particle_burst_set(e->burst, 0, &size, 0, &velocity, 0);
                }
            } else if (e->lead <= time + DT) {
                Vec4f rates;
                float left = e->life - e->lead;

                memset(&rates, 0, 16);
                rates.v[3] = -(float)(unsigned int)e->colour_b[3] / left;
                particle_burst_set(e->burst, 0, 0, &rates, 0, &left);
                if (e->flash)
                    actor_delete(e->flash);
            } else {
                ACTOR_FIELD(e->flash, float, 400) = (1.0f - time / e->lead) * 2.5f;
            }
        }
        break;
    case 2:
    case 3:
    case 4:
        if (time < e->ramp) {
            if (e->ramp <= time + DT) {
                Vec4f rates;
                float size = 0.0f;
                float left = e->life - e->ramp;
                RwV3d velocity = e->drift2;

                memset(&rates, 0, 16);
                rates.v[3] = -(float)(unsigned int)e->colour_b[3] / left;
                particle_burst_set(e->burst, 0, &size, &rates, &velocity, &left);
            }
        }
        break;
    case 5: {
        /* fire: colour and particle curves of time / ramp (the constants are the original's rodata, verified) */
        float colour_keys[3] = {0.0f, 0.776f, 1.0f};
        float red_values[3] = {255.0f, 255.0f, 255.0f};
        float green_values[3] = {255.0f, 246.0f, 123.0f};
        float blue_values[3] = {255.0f, 118.0f, 0.0f};
        float alpha_values[3] = {255.0f, 255.0f, 0.0f};
        float alpha_keys[3] = {0.0f, 0.618f, 1.0f};
        float size_values[4] = {1.68f, 1.65f, 0.963f, 0.173f};
        float size_keys[4] = {0.0f, 0.239f, 0.381f, 1.0f};
        float speed_values[4] = {5.07f, 5.59f, 11.8f, 19.6f};
        float speed_keys[4] = {0.0f, 0.264f, 0.45f, 1.0f};
        Vec4f colour;
        float window = 0.15f;       /* kept out of constant folding: the EE's divide truncates */
        float x;

        __asm__("" : "+f"(window));
        x = time / window;
        colour.v[0] = explosion_curve_value(x, 2, colour_keys, red_values);
        colour.v[1] = explosion_curve_value(x, 2, colour_keys, green_values);
        colour.v[2] = explosion_curve_value(x, 2, colour_keys, blue_values);
        colour.v[3] = explosion_curve_value(x, 2, alpha_keys, alpha_values);
        if (e->time < e->ramp) {
            int i;

            for (i = 0; i < 4; i++) {
                float offset = (float)i * 0.008333334f;   /* 0x3c088889 */
                float u = (e->time + offset) / e->ramp;
                float strength, speed, scale;
                RwV3d velocity, position, *base;

                strength = explosion_curve_value(u, 3, size_keys, size_values);
                speed = explosion_curve_value(u, 3, speed_keys, speed_values) / 4.0f;
                velocity.z = speed * e->drift.z;
                velocity.x = speed * e->drift.x;
                velocity.y = speed * e->drift.y;
                base = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
                position.z = base->z + (e->time + offset) * velocity.z;
                position.x = base->x + (e->time + offset) * velocity.x;
                position.y = base->y + (e->time + offset) * velocity.y;
                position.x = position.x + rand_bell() * 0.01f;
                position.y = position.y + rand_bell() * 0.01f;
                position.z = position.z + rand_bell() * 0.01f;
                scale = 0.5f / window;
                scale = scale * strength;
                scale = scale * 0.5f;
                particle_burst_add(e->burst, &position, &velocity, &colour, 0, (DT - offset) * scale, scale,
                                   -(window - offset), 0.0f, 0.0f);
            }
        }
        particle_burst_set_colour(e->burst, &colour);
        break;
    }
    default:
        break;
    }

    life = e->life;
    if (life < e->time)
        actor_delete(actor);
    e->time = e->time + DT;
}
