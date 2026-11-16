/* shrapnel_update 0x1d4c50: one update of a shrapnel piece. Counts its life down by 1/30 (at 0 it deletes itself
 * and its linked actor); emits trail particles; pulls its velocity down by gravity, moves it one step along a ray
 * against the world (bouncing with 1 - bounce of the speed, or dying when bounce >= 1), spins it when it has a
 * model, and moves the linked actor along. */
#include "shrapnel.h"
#include "ammo.h"
#include "collision.h"
#include "system.h"

void shrapnel_update(Actor *actor)
{
    ShrapnelData *d = SHRAPNEL(actor);
    RwV3d step, start, end, hit, normal, copy_start, copy_end, accel, vel;
    RwV3d *pos;
    float dt = 0.033333335f;
    float time_left, gravity, param_a, param_b;
    float brightness;
    unsigned int colour;
    unsigned char first[4], last[4];
    int red, green, blue;

    time_left = d->trail_cap - dt;
    gravity = d->gravity * dt;
    param_a = d->fade;
    param_b = d->trail_param;
    d->trail_cap = time_left;
    if (time_left <= 0.0f) {
        actor_delete(actor);
        if (d->linked)
            actor_delete(d->linked);
        return;
    }
    if (d->colour) {
        colour = d->colour;
        brightness = 1.0f;
        if (actor->model)
            brightness = actor->tone_a + actor->tone_b;
        if (brightness < 0.0f)
            brightness = 0.0f;
        else if (1.0f < brightness)
            brightness = 1.0f;
        memset(first, 0, 4);
        red = (int)((float)(colour & 0xff) * brightness);
        green = (int)((float)((colour & 0xff00) >> 8) * brightness);
        blue = (int)((float)((colour & 0xff0000) >> 16) * brightness);
        first[0] = red;
        first[1] = green;
        first[2] = blue;
        first[3] = 128;
        memset(last, 0, 4);
        last[0] = red;
        last[1] = green;
        last[2] = blue;
        particle_set_colour_range(first, last);
        vel = d->velocity;
        accel.x = 0.0f;
        accel.y = -d->gravity;
        accel.z = 0.0f;
        if (dt < d->life) {
            RwV3d *at = actor->attach ? actor_target_position(actor->attach) : &actor->pos;

            particle_trail_emit(d->trail, at, &vel, &accel, d->trail_rate, d->life, param_a, param_b);
        }
    }
    d->velocity.y = d->velocity.y - gravity;
    step.x = d->velocity.x * dt;
    step.y = d->velocity.y * dt;
    step.z = d->velocity.z * dt;
    pos = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
    start.x = pos->x;
    start.y = pos->y;
    start.z = pos->z;
    end.x = start.x + step.x;
    end.y = start.y + step.y;
    end.z = start.z + step.z;
    if (actor->model)
        actor_spin_x(actor, (int)((d->spin * 2048.0f) / 360.0f));
    copy_start = start;
    copy_end = end;
    if (collision_trace_ray_surface(&copy_start, &copy_end, &hit, &normal, 0, 0, 0, -1)) {
        if (d->bounce < 1.0f) {
            RwV3d out;
            float k;

            vel = d->velocity;
            vec3_reflect(&out, &normal, &vel);
            k = 1.0f - d->bounce;
            out.x = out.x * k;
            out.y = out.y * k;
            out.z = out.z * k;
            d->velocity = out;
            end.x = hit.x + out.x * dt;
            end.y = hit.y + out.y * dt;
            end.z = hit.z + out.z * dt;
        } else {
            d->trail_cap = 0.0f;
        }
    }
    actor->pos.x = end.x;
    actor->pos.y = end.y;
    actor->pos.z = end.z;
    actor->flags |= 0x2000000;
    if (d->linked) {
        d->linked->pos.x = end.x;
        d->linked->flags |= 0x2000000;
        d->linked->pos.y = end.y;
        d->linked->pos.z = end.z;
    }
}
