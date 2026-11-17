/* shrapnel_update 0x1d4c50: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the three entry paths were given separate base assignments and the move block first velocity load, and the reflection products were pinned to the original float registers).
 * One update of a shrapnel piece. Counts its life down by 1/30 (at 0 it deletes itself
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

static __inline__ RwV3d *shrapnel_base(Actor *actor, float dummy)
{
    /* nudge: consume the x load without emitting code. */
    asm("" : : "f"(dummy));
    return &actor->pos;
}

void shrapnel_update(Actor *actor)
{
    Slot16 F[11];
    ShrapnelData *d = SHRAPNEL(actor);
    /* nudge: s0 is the original's shared base pointer (colour, actor position, final stores); s1 is its
     * copy_end / reflection output pointer. */
    register RwV3d *base asm("$16");
    RwV3d *endbase;
    RwV3d *pos;
    float time_left, gravity, param_a, param_b;
    float brightness, life;
    unsigned char *first;
    /* nudge: the original keeps the three colour channels in s5, s4 and s1. */
    register int red asm("$21");
    register int green asm("$20");
    register int blue asm("$17");
    int four = 4;

    time_left = d->trail_cap - 0.033333335f;
    gravity = d->gravity * 0.033333335f;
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
        base = (RwV3d *)BY(16);
        first[3] = 128;
        first[0] = red;
        first[1] = green;
        first[2] = blue;
        memset((unsigned char *)base, 0, four);
        BY(16)[0] = red;
        BY(17)[0] = green;
        BY(18)[0] = blue;
        particle_set_colour_range(first, (unsigned char *)base);
        life = d->life;
        VEC(32)->x = d->velocity.x;
        VEC(32)->y = d->velocity.y;
        VEC(32)->z = d->velocity.z;
        FL(48) = 0.0f;
        FL(52) = -d->gravity;
        FL(56) = 0.0f;
        if (0.033333335f < life) {
            RwV3d *at;

            base = &actor->pos;
            at = actor->attach ? actor_target_position(actor->attach) : base;

            particle_trail_emit(d->trail, at, VEC(32), VEC(48), d->trail_rate, life, param_a, param_b);
        } else {
            goto no_emit;
        }
    } else {
        base = shrapnel_base(actor, d->velocity.x);
    }
    goto move;
no_emit:
    base = &actor->pos;
move:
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
    endbase = VEC(128);
    VEC(128)->x = VEC(64)->x;
    VEC(128)->y = VEC(64)->y;
    VEC(128)->z = VEC(64)->z;
    if (collision_trace_ray_surface(VEC(112), endbase, VEC(80), VEC(96), 0, 0, 0, -1)) {
        if (d->bounce < 1.0f) {
            RwV3d *out = endbase;
            float k;
            /* nudge: these pins keep the reflection block's five live products in the
             * original's float registers; plain temporaries rotate the allocation. */
            register float ox asm("$f1");
            register float oy asm("$f2");
            register float oz asm("$f3");
            register float px asm("$f0");
            register float py asm("$f4");
            float pz, ex, ey, ez;

            VEC(144)->x = VEC(96)->x;
            VEC(144)->y = VEC(96)->y;
            VEC(144)->z = VEC(96)->z;
            VEC(112)->x = d->velocity.x;
            VEC(112)->y = d->velocity.y;
            VEC(112)->z = d->velocity.z;
            VEC(160)->x = d->velocity.x;
            VEC(160)->y = d->velocity.y;
            VEC(160)->z = d->velocity.z;
            vec3_reflect(out, VEC(144), VEC(160));
            k = 1.0f - d->bounce;
            ox = FL(128) * k;
            oy = FL(132) * k;
            oz = FL(136) * k;
            pz = oz * 0.033333335f;
            *(volatile float *)&FL(136) = oz;
            px = ox * 0.033333335f;
            *(volatile float *)&FL(128) = ox;
            py = oy * 0.033333335f;
            *(volatile float *)&FL(132) = oy;
            ex = VEC(80)->x + px;
            ey = VEC(80)->y + py;
            ez = VEC(80)->z + pz;
            *(volatile float *)&d->velocity.x = ox;
            d->velocity.y = oy;
            d->velocity.z = oz;
            VEC(144)->x = ex;
            VEC(144)->y = ey;
            VEC(144)->z = ez;
            FL(64) = ex;
            FL(68) = ey;
            FL(72) = ez;
            FL(160) = px;
            FL(164) = py;
            FL(168) = pz;
        } else {
            d->trail_cap = 0.0f;
        }
    }
    actor->pos.x = FL(64);
    base->y = FL(68);
    base->z = FL(72);
    actor->flags |= 0x2000000;
    if (d->linked) {
        RwV3d *linked_pos = &d->linked->pos;

        d->linked->pos.x = FL(64);
        d->linked->flags |= 0x2000000;
        linked_pos->y = FL(68);
        linked_pos->z = FL(72);
    }
}
