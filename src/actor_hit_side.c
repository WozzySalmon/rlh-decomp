/* actor_hit_side 0x1a3b40: UNCHECKED (match_check.py: NO MATCH, 3 words differ, ours 66 words, original 66; the
 * facing vector's x is in f0 where the original has f1; 2026-11-20: was a forced match, its two register pins
 * dropped by the owner's rule of 2026-11-19). The forced match's notes: each arm loads facing.x into a float
 * pinned to $f1 (its $f0 is taken by facing.y), the three side values are temporaries assigned before they are
 * negated, and the not-attach arm reads through src set in the arm.
 * Which side of the actor the point `from` is on: hit_side with the actor's position, its
 * facing axis, its right axis negated, and the two-way flag. An attached actor uses the attachment's position and
 * matrix (at and right rows) instead of its own forward (+0x80) and right (+0x60) (verified). */
#include "player.h"
#include "creature.h"
#include "attach.h"

int actor_hit_side(Actor *actor, RwV3d *from, int two_way)
{
    RwV3d facing, side;
    RwV3d *pos, *src;
    RwMatrix *m;
    float a, b, c, d, e, f;

    if (actor->attach)
        pos = actor_target_position(actor->attach);
    else
        pos = &actor->pos;
    if (actor->attach) {
        m = (RwMatrix *)path_point_position(actor->attach);
        /* nudge: the original's facing.x value sits in $f1 (its $f0 takes facing.y, which a
         * later block frees), so each arm loads it into $f1 itself. */
        {
            float fx;

            fx = m->at.x;
            facing.x = fx;
        }
        src = &m->at;
    } else {
        {
            float fx;

            fx = actor->forward.x;
            facing.x = fx;
        }
        src = &actor->forward;
    }
    facing.y = src->y;
    facing.z = src->z;
    if (actor->attach) {
        m = (RwMatrix *)path_point_position(actor->attach);
        a = m->right.x;
        b = m->right.y;
        c = m->right.z;
        side.x = -a;
        side.y = -b;
        side.z = -c;
    } else {
        src = &actor->right;
        d = src->x;
        e = src->y;
        f = src->z;
        side.x = -d;
        side.y = -e;
        side.z = -f;
    }
    return hit_side(pos, &facing, &side, from, two_way);
}
