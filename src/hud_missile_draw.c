/* hud_missile_draw 0x171e60: byte for byte the original's (match_check.py: MATCH, 2026-11-21, since the VU0
 * distance is written out at the call with maths.h's VU0_DISTANCE_T8 on the frame's aligned eight floats).
 * The locals are one 224-byte frame of 16-byte slots (the position copies take the slots the last matrices reuse;
 * the original's layout, verified from the offsets); the matrices are 8-aligned structs so the copy is ld/sd; each
 * position choice is one conditional expression; the projectile record is built once off ACTOR_DATA; the blend is
 * 1 - |next - heading| / 60. Open: the overlapping slots point to inline helpers in the original rather than a
 * hand-laid frame (an attempt with inline helpers got the frame but not the registers).
 * Draws the guided-missile HUD (shown while the player flies a guided projectile): the first time it files the
 * model's
 * materials (hud_missile_models_draw); then it draws the missile model (373) on the reticle matrix scaled by 2.5 and moved to z -0.1,
 * lights the heading lamps from the view heading (-scope_view.zoom; -999.9 or less means none): the heading is wrapped to within 60 of the spin
 * (missile_spin), the spin steps toward it by at most 2 a draw (missile_spin_step is its direction), the lamp is chosen by the heading modulo
 * 45 (under 7.5 or over 37.5: 2; from 22.5: 1; else 0) and blended by 1 - |next - heading| / 60; lights the lock lamps from the target's lock
 * progress (the range against the projectile's ammo record +0x30, full lock, and +0x2c, none) and the range lamp from the distance between the
 * projectile and the controlled actor, and draws the second model (374) on the matrix turned about y by the spin and scaled by 1.1 (verified
 * from the words; roles inferred). */
#include "hud.h"
#include "ui_draw.h"
#include "screen.h"
#include "actor.h"
#include "ammo.h"
#include "gameplay.h"
#include "player.h"
#include "maths.h"

OWN(0x40fdb8, int missile_ready);
OWN(0x40fe70, float missile_spin);        /* the spin angle the compass lamps follow, degrees */
OWN(0x40fe74, float missile_spin_step);   /* its direction, 1 or -1 */

/* The same 64 bytes as a RwMatrix, 8-aligned, so a copy is ld/sd pairs as in the original (the trial's rule). */
typedef struct AlignedMatrix {
    long align8[0];
    RwMatrix matrix;
} AlignedMatrix;

/* The original's locals are one 224-byte frame of 16-byte slots, the vector ones reused for the last matrices
 * (verified: the offsets of the disassembly). */
#define PLACE   ((AlignedMatrix *)(frame + 0))
#define SCALE   ((AlignedMatrix *)(frame + 64))
#define TURNED  ((AlignedMatrix *)(frame + 128))
#define FROM    ((RwV3d *)(frame + 128))
#define TO      ((RwV3d *)(frame + 144))
#define SLOT0   ((RwV3d *)(frame + 160))
#define SLOT1   ((RwV3d *)(frame + 176))
#define T       ((float *)(frame + 192))

void hud_missile_draw(void)
{
    char frame[224] __attribute__((aligned(16)));
    RwV3d *p;
    AmmoRecord *record;
    float heading;
    float blend;
    float fold;
    float next;
    float value;
    float distance;
    int selected;

    if (missile_ready == 0) {
        hud_missile_models_draw();
        missile_ready = 1;
    }
    matrix_copy(&PLACE->matrix, &hud_reticle_matrix);
    matrix_identity(&SCALE->matrix);
    SCALE->matrix.right.x = 2.5f;
    SCALE->matrix.up.y = 2.5f;
    SCALE->matrix.at.z = 2.5f;
    matrix_multiply(&PLACE->matrix, &SCALE->matrix, &hud_reticle_matrix);
    PLACE->matrix.pos.x = 0.0f;
    PLACE->matrix.pos.y = 0.0f;
    PLACE->matrix.pos.z = -0.1f;
    ui_model_render(&PLACE->matrix, MODEL_CLUMP(373), 1);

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
        if (fabsf(missile_spin - heading) < 2.0f)
            next = heading;
        else {
            if (missile_spin < heading)
                next = missile_spin + 2.0f;
            else
                next = missile_spin + -2.0f;   /* the original adds the negative constant, it does not subtract */
            if (missile_spin < heading)
                missile_spin_step = 1.0f;
            else
                missile_spin_step = -1.0f;
        }
        if (next < 0.0f)
            next += 360.0f;
        else if (next > 360.0f)
            next -= 360.0f;
        fold = heading;
        missile_spin = next;
        while (fold > 45.0f)
            fold -= 45.0f;
        if (fold < 7.5 || fold > 37.5)
            selected = 2;
        else
            selected = !(fold < 22.5);   /* the original's form: the compare's -1 goes through slt */
        blend = 1.0f - __builtin_fabsf(next - heading) / 60.0f;
    } else {
        missile_spin += missile_spin_step * (1.0f / 30.0f) * 60.0f * 0.25f;
        next = missile_spin;
    }
    missile_heading_lamps(selected, blend);

    if (scope_view.target != 0 && (scope_view.target->flags2 & 0x40) && guided_projectile != 0) {
        record = (AmmoRecord *)ACTOR_DATA((Actor *)guided_projectile);
        if (scope_view.range < record->blast_inner)
            value = 1.0f;
        else if (record->blast_radius < scope_view.range)
            value = 0.0f;
        else
            value = 1.0f - (scope_view.range - record->blast_inner) / (record->blast_radius - record->blast_inner);
        missile_lock_lamps(1, value);
    } else
        missile_lock_lamps(0, 0.0f);

    if (guided_projectile != 0) {
        p = ((Actor *)guided_projectile)->attach ? actor_target_position(((Actor *)guided_projectile)->attach) : &((Actor *)guided_projectile)->pos;
        FROM->x = p->x;
        FROM->y = p->y;
        FROM->z = p->z;
        p = controlled_actor->attach ? actor_target_position(controlled_actor->attach) : &controlled_actor->pos;
        TO->x = p->x;
        TO->y = p->y;
        TO->z = p->z;
        SLOT0->x = FROM->x; SLOT0->y = FROM->y; SLOT0->z = FROM->z;
        SLOT1->x = TO->x; SLOT1->y = TO->y; SLOT1->z = TO->z;
        VU0_DISTANCE_T8(distance, T, *SLOT0, *SLOT1);
        record = (AmmoRecord *)ACTOR_DATA((Actor *)guided_projectile);
        if (distance < record->blast_inner)
            value = 1.0f;
        else if (record->blast_radius < distance)
            value = 0.0f;
        else
            value = 1.0f - (distance - record->blast_inner) / (record->blast_radius - record->blast_inner);
        missile_range_lamp(value);
    } else
        missile_range_lamp(0.0f);

    *TURNED = *PLACE;
    matrix_turn_y(&TURNED->matrix, &PLACE->matrix, (int)(next * 2048.0f / 360.0f));
    matrix_scale(&PLACE->matrix, &TURNED->matrix, 1.1f);
    ui_model_render(&PLACE->matrix, MODEL_CLUMP(374), 1);
}
