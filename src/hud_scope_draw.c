/* hud_scope_draw 0x170ed8: UNCHECKED (match_check.py: NO MATCH, 359 words differ, ours 370 words, original 370; the frame is 416 bytes against 384 and every offset shifts, with one more saved register; controlled_actor and scope_opaque_colour are other files' globals here (header declarations: the original reads each both gp-relative, in delay slots, and absolutely); the aim-vector part differs: ours keeps the 1.0 constant in a callee-saved float register across acosf (frame 416 against 384) and the VU0 normalise pointer in another register). draws the sniper-scope HUD. The first time it files the scope model's atomics (hud_scope_models_draw); then it draws
 * the scope model (372) on the reticle matrix moved to z -0.1, the range ("%6.2fm", "999.99m" from 1000 up) at 25, 20, the held weapon's
 * rounds (message 19: two counts, shown as "%5d/%5d" with the second added to the first) at 10, 408, the zoom ("%4.1fx" below 10, else
 * "%4.0fx") at 452, 73, the two angle readouts at 477, 20 and 477, 35, the name of the target in the sights (string_lookup in item_names) at
 * 25, 35, in red for target kind 6, the ready bar (scope_ready_bar), and the offset gauge and centre lamp: with a target, the angle between
 * the controlled actor's facing (the unit vectors from scope_forward) and the direction from it to the target gives the offset (acos of
 * the dot product with the first vector, times 10, capped at 1, negative when the dot product with the second is), the lamp is on when
 * the target is kind 6; with none the gauge gets 1000 (verified from the words; roles inferred). */
#include "hud.h"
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
    float offset;
    float side_dot;
    float forward_dot;
    RwV3d *from;
    RwV3d *to;
    RwV3d *w = &work.v;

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
        actor_send_message((Actor *)((Player *)controlled_actor)->weapon, 0, 19, &rounds[0], &rounds[1]);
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
        if (target->kind == 6)
            text_draw_hud_string(string_lookup(item_names, target->type), 25, 35, red, 0);
        else
            text_draw_hud_string(string_lookup(item_names, target->type), 25, 35, colour, 0);
    }
    scope_ready_bar(scope_view.ready);
    if (scope_view.target != 0 && (scope_view.target->flags2 & 0x40)) {
        from = &controlled_actor->pos;
        if (controlled_actor->attach != 0)
            from = actor_target_position(controlled_actor->attach);
        to = &scope_view.target->pos;
        if (scope_view.target->attach != 0)
            to = actor_target_position(scope_view.target->attach);
        to_target.v.x = from->x - to->x;
        to_target.v.y = 0.0f;
        to_target.v.z = from->z - to->z;
        forward.v.x = scope_forward[0];
        forward.v.y = 0.0f;
        forward.v.z = scope_forward[2];
        side.v.x = scope_forward[4];
        side.v.y = 0.0f;
        side.v.z = scope_forward[6];
        work.v.x = to_target.v.x;
        work.v.y = to_target.v.y;
        work.v.z = to_target.v.z;
        unit_vector(w);
        to_target.v.x = work.v.x;
        to_target.v.y = w->y;
        to_target.v.z = w->z;
        work.v.x = forward.v.x;
        work.v.y = forward.v.y;
        work.v.z = forward.v.z;
        unit_vector(w);
        forward.v.x = work.v.x;
        forward.v.y = w->y;
        forward.v.z = w->z;
        work.v.x = side.v.x;
        work.v.y = side.v.y;
        work.v.z = side.v.z;
        unit_vector(w);
        side.v.x = work.v.x;
        side.v.y = w->y;
        side.v.z = w->z;
        forward_dot = to_target.v.x * forward.v.x + to_target.v.y * forward.v.y + to_target.v.z * forward.v.z;
        side_dot = to_target.v.x * side.v.x + to_target.v.y * side.v.y + to_target.v.z * side.v.z;
        if (1.0f <= fabsf(forward_dot)) {
            offset = 0.0f;
        } else {
            offset = acosf(fabsf(forward_dot)) * 10.0f;
            if (1.0f < offset)
                offset = 1.0f;
        }
        if (side_dot < 0.0f)
            offset = -offset;
        scope_offset_gauge(offset);
        scope_centre_lamp(scope_view.target->kind == 6, offset);
    } else {
        offset = 1000.0f;
        scope_offset_gauge(offset);
        scope_centre_lamp(0, offset);
    }
}
