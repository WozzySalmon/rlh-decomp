/* hud_scope_draw 0x170ed8: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the original's aim block rebuilds the scope_view base from s5 in each place it needs one, and writing the from position as an if/else, so the aim block's join has two entries, keeps GCC's cse from carrying the earlier base across the jump).
 * draws the sniper-scope HUD. The first time it files the scope model's atomics (hud_scope_models_draw); then it
 * draws
 * the scope model (372) on the reticle matrix moved to z -0.1, the range ("%6.2fm", "999.99m" from 1000 up) at 25, 20, the held weapon's
 * rounds (message 19: two counts, shown as "%5d/%5d" with the second added to the first) at 10, 408, the zoom ("%4.1fx" below 10, else
 * "%4.0fx") at 452, 73, the two angle readouts at 477, 20 and 477, 35, the name of the target in the sights (string_lookup in item_names) at
 * 25, 35, in red for target kind 6, the ready bar (scope_ready_bar), and the offset gauge and centre lamp: with a target, the angle between
 * the controlled actor's facing (the unit vectors from scope_forward) and the direction from it to the target gives the offset (acos of
 * the dot product with the first vector, times 10, capped at 1, negative when the dot product with the second is), the lamp is on when
 * the target is kind 6; with none the gauge gets 1000 (verified from the words; roles inferred). */
#include "hud.h"
#include "actor_kind.h"
#include "ui_draw.h"
#include "screen.h"
#include "text.h"
#include "strings.h"
#include "system.h"
#include "container.h"
#include "gameplay.h"
#include "player.h"
#include "maths.h"

OWN(0x40fdbc, int scope_ready);
OWN(0x40fdd8, unsigned char scope_opaque_colour[4]);

/* unit vector on VU0 (vrsqrt), as the original does inline, in place on a 16-byte aligned vector (verified) */
static inline void unit_vector(RwV3d *v)
{
    __asm__ __volatile__(
        "lqc2 $vf5, 0(%0)\n\t"
        "vmul.xyz $vf4, $vf5, $vf5\n\t"
        "vaddy.x $vf4, $vf4, $vf4\n\t"
        "vaddz.x $vf4, $vf4, $vf4\n\t"
        "vrsqrt Q, $vf0w, $vf4x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf5, $vf5, Q\n\t"
        "vnop\n\t"
        "sqc2 $vf5, 0(%0)\n\t"
        : : "r"(v) : "memory");
}

typedef struct { RwV3d v; } Aligned3 __attribute__((aligned(16)));

void hud_scope_draw(void)
{
    RwMatrix place;
    unsigned char colour[4];
    unsigned char red[4];
    char line[80];
    Aligned3 to_target, forward, side, work;
    int rounds[2];
    struct Actor *target;
    /* nudge: the aim block's scope_view base is rebuilt into v0 (an identity asm below), and the aim
       target it loads in v0 as the original does */
    register ScopeView *sv2 asm("$2");
    register struct Actor *aim asm("$2");
    float offset;
    float side_dot;
    float forward_dot;
    RwV3d *from;
    RwV3d *to;
    /* nudge: the lamp's scope_view base is rebuilt into v1 as the original does */
    register ScopeView *sv3 asm("$3");
    /* nudge: the work pointer lives in v0 inside the VU0 block, with no call in between */
    register RwV3d *w asm("$2");
    /* nudge: the two aim differences keep the original's float registers */
    register float dz asm("$f2");
    register float sz asm("$f5");
    register float dx asm("$f1");
    register float fz asm("$f2");
    register float tx asm("$f3");
    register float tz asm("$f0");
    register float fx asm("$f1");

    if (scope_ready == 0) {
        hud_scope_models_draw();
        scope_ready = 1;
    }
    matrix_copy(&place, &hud_reticle_matrix);
    place.pos.x = 0.0f;
    place.pos.y = 0.0f;
    place.pos.z = -0.1f;
    ui_model_render(&place, MODEL_CLUMP(372), 1);
    colour[0] = scope_opaque_colour[0];
    colour[1] = scope_opaque_colour[1];
    colour[2] = scope_opaque_colour[2];
    colour[3] = scope_opaque_colour[3];
    red[0] = 240;
    red[2] = red[1] = 76;
    red[3] = colour[3];
    if (scope_view.range < 1000.0f)
        sprintf(line, "%6.2fm", scope_view.range);
    else
        sprintf(line, "999.99m");
    text_draw_hud_string(line, 25, 20, colour, 0);
    if (((Player *)controlled_actor)->weapon != 0)
        actor_send_message((Actor *)((Player *)controlled_actor)->weapon, 0, MSG_AMMO, &rounds[0], &rounds[1]);
    sprintf(line, "%5d/%5d", rounds[0], rounds[0] + rounds[1]);
    text_draw_hud_string(line, 10, 408, colour, 0);
    if (scope_view.zoom < 10.0f)
        sprintf(line, "%4.1fx", scope_view.zoom);
    else
        sprintf(line, "%4.0fx", scope_view.zoom);
    text_draw_hud_string(line, 452, 73, colour, 1);
    sprintf(line, "%5.1f", -scope_view.angle_a);
    text_draw_hud_string(line, 477, 20, colour, 1);
    sprintf(line, "%5.1f", scope_view.angle_b);
    text_draw_hud_string(line, 477, 35, colour, 1);
    target = scope_view.target;
    if (target != 0 && (target->flags2 & 0x40)) {
        if (target->kind == KIND_NPC)
            text_draw_hud_string(string_lookup(item_names, target->type), 25, 35, red, 0);
        else
            text_draw_hud_string(string_lookup(item_names, target->type), 25, 35, colour, 0);
    }
    scope_ready_bar(scope_view.ready);
    if (scope_view.target != 0 && (scope_view.target->flags2 & 0x40)) {
        if (controlled_actor->attach != 0)
            from = actor_target_position(controlled_actor->attach);
        else
            from = &controlled_actor->pos;
        /* an identity asm, so the base is built again here, as the original rebuilds it */
        asm("" : "=r"(sv2) : "0"(&scope_view));
        aim = sv2->target;
        to = &aim->pos;
        if (aim->attach != 0)
            to = actor_target_position(aim->attach);
        w = &work.v;
        fx = from->x;
        tz = to->x;
        fz = from->z;
        tx = to->z;
        dz = fz - tx;
        dx = fx - tz;
        to_target.v.z = dz;
        to_target.v.x = dx;
        forward.v.z = scope_forward[2];
        forward.v.x = scope_forward[0];
        side.v.x = scope_forward[4];
        sz = scope_forward[6];
        side.v.z = sz;
        to_target.v.y = forward.v.y = side.v.y = 0.0f;
        w->x = to_target.v.x;
        w->y = to_target.v.y;
        w->z = to_target.v.z;
        unit_vector(w);
        to_target.v.x = w->x;
        to_target.v.y = w->y;
        to_target.v.z = w->z;
        w->x = forward.v.x;
        w->y = forward.v.y;
        w->z = forward.v.z;
        unit_vector(w);
        forward.v.x = w->x;
        forward.v.y = w->y;
        forward.v.z = w->z;
        w->x = side.v.x;
        w->y = side.v.y;
        w->z = side.v.z;
        unit_vector(w);
        side.v.x = w->x;
        side.v.y = w->y;
        side.v.z = w->z;
        forward_dot = to_target.v.x * forward.v.x + to_target.v.y * forward.v.y + to_target.v.z * forward.v.z;
        side_dot = to_target.v.x * side.v.x + to_target.v.y * side.v.y + to_target.v.z * side.v.z;
        {
            register float limit asm("$f3") = 1.0f;

            if (limit <= fabsf(forward_dot))
                offset = 0.0f;
            else
                offset = acosf(fabsf(forward_dot)) * 10.0f;
            {
                register float one asm("$f0") = 1.0f;

                if (one < offset)
                    offset = one;
            }
        }
        if (side_dot < 0.0f)
            offset = -offset;
        scope_offset_gauge(offset);
        /* an identity asm, so the base is built again here, as the original rebuilds it */
        asm("" : "=r"(sv3) : "0"(&scope_view));
        scope_centre_lamp(sv3->target->kind == KIND_NPC, offset);
    } else {
        offset = 1000.0f;
        scope_offset_gauge(offset);
        scope_centre_lamp(0, offset);
    }
}
