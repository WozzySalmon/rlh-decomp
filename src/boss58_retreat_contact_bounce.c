/* boss58_retreat_contact_bounce 0x109790: UNCHECKED (match_check.py: NO MATCH, 107 words differ, ours 174 words, original 182; the four line-operand loads come out in a different order and register set (pinned to the original's f3, f4, f2, f1, the rest of the head now matches); the tail is 8 words short: the original keeps the scaled offsets in the n vector's slot, stores body->pos.y back into in.y before writing it, and reaches the y and z of body->pos and body->slide through address registers, but each of those only reallocated the head).
 * Boss 0x58's contact callback while it retreats (installed at Actor.field_c4 by boss58_enter_retreat): when
 * `other` is within its body radius + 0.5 of the boss on the ground plane, turns the boss to its forward axis
 * reflected off the line between them (the boss's three axis rows are rebuilt from that heading) and sets its
 * body's goal to a point 2 x (radius + 0.5) from the other along that heading, with the slide direction the line
 * and the slide count 10, then flag 0x2000000 (verified: the arithmetic and stores; roles inferred from the port's
 * note). */
#include "creature_update.h"
#include "body.h"

void boss58_retreat_contact_bounce(Creature *boss, Actor *other)
{
    RwV3d boss_pos;
    RwV3d other_pos;
    RwV3d line;
    RwV3d *p;
    RwV3d *fwd;
    RwV3d *axis;
    Body *body;
    float radius;
    float length;
    float bx, bz;                     /* the line's operands in named locals: the original loads both of the
                                       * boss's before both of the other's, which the bare expression does not give */
    register float ox asm("$f2");     /* nudge: the original's four line operands are f3, f4, f2, f1; these two
                                       * pins put the loads and the two subtractions in its registers */
    register float oz asm("$f1");

    p = boss->attach ? actor_target_position(boss->attach) : &boss->pos;
    boss_pos.x = p->x; boss_pos.y = p->y; boss_pos.z = p->z;
    p = other->attach ? actor_target_position(other->attach) : &other->pos;
    other_pos.x = p->x; other_pos.y = p->y; other_pos.z = p->z;
    radius = body_radius(other) + 0.5f;
    bx = boss_pos.x;
    bz = boss_pos.z;
    ox = other_pos.x;
    oz = other_pos.z;
    line.y = 0.0f;
    line.x = ox - bx;
    line.z = oz - bz;
    length = boss_vu0_vec3_length(&line);
    if (length < radius) {
        RwV3d forward;
        RwV3d out;
        RwV3d in;
        RwV3d n;
        RwMatrix m;

        line.x = line.x / length;
        line.y = line.y / length;
        line.z = line.z / length;
        fwd = &((Actor *)boss)->forward;
        if (boss->attach) {
            p = (RwV3d *)((char *)path_point_position(boss->attach) + 32);
            forward.x = p->x; forward.y = p->y; forward.z = p->z;
        } else {
            forward.x = fwd->x; forward.y = fwd->y; forward.z = fwd->z;
        }
        in.x = line.x; in.y = line.y; in.z = line.z;
        n.x = forward.x; n.y = forward.y; n.z = forward.z;
        vec3_reflect(&out, &in, &n);
        matrix_from_direction(&m, &out);
        axis = &((Actor *)boss)->right;
        axis->x = m.right.x; axis->y = m.right.y; axis->z = m.right.z;
        axis = &((Actor *)boss)->up;
        axis->x = m.up.x; axis->y = m.up.y; axis->z = m.up.z;
        fwd->x = m.at.x; fwd->y = m.at.y; fwd->z = m.at.z;
        body = (Body *)((Actor *)boss)->body;
        radius = radius + radius;
        in.x = other_pos.x + radius * out.x;
        in.y = other_pos.y + radius * out.y;
        in.z = other_pos.z + radius * out.z;
        body->pos.x = in.x; body->pos.y = in.y; body->pos.z = in.z;
        body->slide_count = 10;
        boss->flags |= 0x2000000;
        body->slide.x = line.x; body->slide.y = line.y; body->slide.z = line.z;
    }
}
