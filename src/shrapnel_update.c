/* shrapnel_update 0x1d4c50: byte for byte the original's (match_check.py: MATCH).
 * One update of a shrapnel piece. Counts time_left down by 1/30 (at 0 it deletes itself
 * and its linked actor); emits trail particles; pulls its velocity down by gravity, moves it one step along a ray
 * against the world (bouncing with 1 - bounce of the speed, or dying when bounce >= 1), spins it when it has a
 * model, and moves the linked actor along. */
#include "shrapnel.h"
#include "ammo.h"
#include "collision.h"
#include "system.h"

/* The frame is one block of 16-byte slots. */
typedef struct Slot16 { float f[4]; } Slot16;
#define FL(off)  (*(float *)((char *)F + (off)))
#define VEC(off) ((RwV3d *)((char *)F + (off)))
#define BY(off)  ((unsigned char *)F + (off))

static __inline__ void v3_copy(RwV3d *dst, RwV3d *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void shrapnel_update(Actor *actor)
{
    Slot16 F[11];
    ShrapnelData *d = SHRAPNEL(actor);
    RwV3d *base;
    RwV3d *pos;
    float time_left, gravity, param_a, param_b;
    float brightness, life;
    unsigned char *first;
    unsigned char *second;
    int red;
    int green;
    int blue;
    int four = 4;

    time_left = d->time_left - 0.033333335f;
    gravity = d->gravity * 0.033333335f;
    param_a = d->trail_size;
    param_b = d->trail_growth;
    d->time_left = time_left;
    if (time_left <= 0.0f) {
        actor_delete(actor);
        if (d->linked)
            actor_delete(d->linked);
        return;
    }
    if (d->colour) {
        brightness = 1.0f;
        if (actor->model)
            brightness = actor->tone_a + actor->tone_b;
        if (brightness < 0.0f)
            brightness = 0.0f;
        else if (1.0f < brightness)
            brightness = 1.0f;
        red = (int)((float)(d->colour & 0xff) * brightness);
        green = (int)((float)((d->colour & 0xff00) >> 8) * brightness);
        blue = (int)((float)((d->colour & 0xff0000) >> 16) * brightness);
        memset(BY(0), 0, four);
        first = BY(0);
        second = BY(16);
        first[3] = 128;
        first[0] = red;
        first[1] = green;
        first[2] = blue;
        memset(second, 0, four);
        BY(16)[0] = red;
        BY(17)[0] = green;
        BY(18)[0] = blue;
        particle_set_colour_range(first, second);
        life = d->trail_life;
        VEC(32)->x = d->velocity.x;
        VEC(32)->y = d->velocity.y;
        VEC(32)->z = d->velocity.z;
        FL(48) = 0.0f;
        FL(52) = -d->gravity;
        FL(56) = 0.0f;
        if (0.033333335f < life) {
            RwV3d *at;

            at = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
            particle_trail_emit(d->trail, at, VEC(32), VEC(48), d->trail_rate, life, param_a, param_b);
        }
    }
    base = &actor->pos;
    d->velocity.y = d->velocity.y - gravity;
    FL(0) = d->velocity.x * 0.033333335f;
    FL(4) = d->velocity.y * 0.033333335f;
    FL(8) = d->velocity.z * 0.033333335f;
    pos = actor->attach ? actor_target_position(actor->attach) : base;
    FL(16) = pos->x;
    FL(20) = pos->y;
    FL(24) = pos->z;
    FL(64) = FL(16) + FL(0);
    FL(68) = FL(20) + FL(4);
    FL(72) = FL(24) + FL(8);
    if (actor->model)
        actor_spin_x(actor, (int)((d->spin * 2048.0f) / 360.0f));
    VEC(112)->x = VEC(16)->x;
    VEC(112)->y = VEC(16)->y;
    VEC(112)->z = VEC(16)->z;
    VEC(128)->x = VEC(64)->x;
    VEC(128)->y = VEC(64)->y;
    VEC(128)->z = VEC(64)->z;
    if (collision_trace_ray_surface(VEC(112), VEC(128), VEC(80), VEC(96), 0, 0, 0, -1)) {
        if (d->bounce < 1.0f) {
            float k;
            float ox, oy, oz;
            float px, py, pz;
            float ex, ey, ez;

            VEC(144)->x = VEC(96)->x;
            VEC(144)->y = VEC(96)->y;
            VEC(144)->z = VEC(96)->z;
            VEC(112)->x = d->velocity.x;
            VEC(112)->y = d->velocity.y;
            VEC(112)->z = d->velocity.z;
            VEC(160)->x = d->velocity.x;
            VEC(160)->y = d->velocity.y;
            VEC(160)->z = d->velocity.z;
            vec3_reflect(VEC(128), VEC(144), VEC(160));
            k = 1.0f - d->bounce;
            ox = FL(128) * k;
            oy = FL(132) * k;
            oz = FL(136) * k;
            FL(128) = ox;
            FL(132) = oy;
            FL(136) = oz;
            d->velocity.x = ox;
            d->velocity.y = oy;
            d->velocity.z = oz;
            px = ox * 0.033333335f;
            py = oy * 0.033333335f;
            pz = oz * 0.033333335f;
            FL(160) = px;
            FL(164) = py;
            FL(168) = pz;
            ex = VEC(80)->x + px;
            ey = VEC(80)->y + py;
            ez = VEC(80)->z + pz;
            VEC(144)->x = ex;
            VEC(144)->y = ey;
            VEC(144)->z = ez;
            FL(64) = ex;
            FL(68) = ey;
            FL(72) = ez;
        } else {
            d->time_left = 0.0f;
        }
    }
    v3_copy(&actor->pos, VEC(64));
    actor->flags |= 0x2000000;
    if (d->linked) {
        v3_copy(&d->linked->pos, VEC(64));
        d->linked->flags |= 0x2000000;
    }
}
