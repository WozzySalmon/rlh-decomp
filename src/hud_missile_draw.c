/* hud_missile_draw 0x171e60: UNCHECKED (match_check.py: NO MATCH, 263 words differ, ours 401 words, original 410; the heading logic has the right shape but the float register allocation and the order of its stores differ, and everything after shifts). Draws the guided-missile HUD (shown while the player flies a guided projectile): the first time it files the model's
 * materials (hud_missile_models_draw); then it draws the missile model (373) on the reticle matrix scaled by 2.5 and moved to z -0.1,
 * lights the heading lamps from the view heading (-scope_view.zoom; -999.9 or less means none): the heading is wrapped to within 60 of the spin
 * (missile_spin), the spin steps toward it by at most 2 a draw (missile_spin_step is its direction), the lamp is chosen by the heading modulo
 * 45 (under 7.5 or over 37.5: 2; from 22.5: 1; else 0) and blended by 1 - |step| / 60; lights the lock lamps from the target's lock progress
 * (the range against the projectile's two floats at +0x194 and +0x198) and the range lamp from the distance between the projectile and the
 * controlled actor, and draws the second model (374) on the matrix turned about y by the spin and scaled by 1.1 (verified from the words;
 * roles inferred). */
#include "hud.h"
#include "ui_draw.h"
#include "screen.h"
#include "actor.h"
#include "gameplay.h"
#include "player.h"
#include "maths.h"

OWN(0x40fdb8, int missile_ready);
OWN(0x40fe70, float missile_spin);        /* the spin angle the compass lamps follow, degrees */
OWN(0x40fe74, float missile_spin_step);   /* its direction, 1 or -1 */

typedef struct { RwV3d v; } Aligned3 __attribute__((aligned(16)));

#define PROJECTILE_FLOAT(offset) (*(float *)((char *)guided_projectile + (offset)))

void hud_missile_draw(void)
{
    RwMatrix place;
    RwMatrix scale;
    RwMatrix turned;
    Aligned3 from, to;
    RwV3d *p;
    float heading;
    float blend;
    float angle;
    float next;
    float fold;
    float value;
    float distance;
    int selected;

    if (missile_ready == 0) {
        hud_missile_models_draw();
        missile_ready = 1;
    }
    matrix_copy(&place, &hud_reticle_matrix);
    matrix_identity(&scale);
    scale.right.x = 2.5f;
    scale.up.y = 2.5f;
    scale.at.z = 2.5f;
    matrix_multiply(&place, &scale, &hud_reticle_matrix);
    place.pos.x = 0.0f;
    place.pos.y = 0.0f;
    place.pos.z = -0.1f;
    ui_model_render(&place, MODEL_CLUMP(373), 1);

    blend = 1.0f;
    selected = 4;
    heading = -scope_view.zoom;
    if (-999.9f < heading) {
        if (heading < 0.0f)
            heading += 360.0f;
        while (missile_spin + 60.0f < heading)
            heading -= 120.0f;
        while (heading < missile_spin - 60.0f)
            heading += 120.0f;
        if (!(fabsf(missile_spin - heading) < 2.0f)) {
            if (missile_spin < heading)
                next = missile_spin + 2.0f;
            else
                next = missile_spin + -2.0f;
            if (missile_spin < heading)
                missile_spin_step = 1.0f;
            else
                missile_spin_step = -1.0f;
        } else
            next = heading;
        fold = heading;
        if (next < 0.0f)
            next += 360.0f;
        else if (next > 360.0f)
            next -= 360.0f;
        while (fold > 45.0f)
            fold -= 45.0f;
        heading = next - heading;
        missile_spin = next;
        angle = next;
        if (fold < 7.5 || fold > 37.5)
            selected = 2;
        else
            selected = fold >= 22.5;
        blend = 1.0f - fabsf(heading) / 60.0f;
    } else {
        angle = missile_spin + missile_spin_step * (1.0f / 30.0f) * 60.0f * 0.25f;
        missile_spin = angle;
    }
    missile_heading_lamps(selected, blend);

    if (scope_view.target != 0 && (scope_view.target->flags2 & 0x40) && guided_projectile != 0) {
        if (scope_view.range < PROJECTILE_FLOAT(0x198))
            value = 1.0f;
        else if (PROJECTILE_FLOAT(0x194) < scope_view.range)
            value = 0.0f;
        else
            value = 1.0f - (scope_view.range - PROJECTILE_FLOAT(0x198)) / (PROJECTILE_FLOAT(0x194) - PROJECTILE_FLOAT(0x198));
        missile_lock_lamps(1, value);
    } else
        missile_lock_lamps(0, 0.0f);

    if (guided_projectile == 0)
        missile_range_lamp(0.0f);
    else {
        Actor *projectile = (Actor *)guided_projectile;

        p = &projectile->pos;
        if (projectile->attach != 0)
            p = actor_target_position(projectile->attach);
        from.v = *p;
        p = &controlled_actor->pos;
        if (controlled_actor->attach != 0)
            p = actor_target_position(controlled_actor->attach);
        to.v = *p;
        __asm__ __volatile__(
            "lqc2 $vf4, 0(%1)\n\t"
            "lqc2 $vf5, 0(%2)\n\t"
            "vsub.xyz $vf5, $vf5, $vf4\n\t"
            "vmul.xyz $vf4, $vf5, $vf5\n\t"
            "vaddy.x $vf4, $vf4, $vf4\n\t"
            "vaddz.x $vf4, $vf4, $vf4\n\t"
            "vsqrt Q, $vf4x\n\t"
            "vwaitq\n\t"
            "cfc2 $8, $vi22\n\t"
            "mtc1 $8, %0"
            : "=f"(distance) : "r"(&from), "r"(&to) : "$8", "memory");
        if (distance < PROJECTILE_FLOAT(0x198))
            value = 1.0f;
        else if (PROJECTILE_FLOAT(0x194) < distance)
            value = 0.0f;
        else
            value = 1.0f - (distance - PROJECTILE_FLOAT(0x198)) / (PROJECTILE_FLOAT(0x194) - PROJECTILE_FLOAT(0x198));
        missile_range_lamp(value);
    }

    turned = place;
    matrix_turn_y(&turned, &place, (int)(angle * 2048.0f / 360.0f));
    matrix_scale(&place, &turned, 1.1f);
    ui_model_render(&place, MODEL_CLUMP(374), 1);
}
