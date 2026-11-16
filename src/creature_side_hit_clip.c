/* creature_side_hit_clip 0x116218: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * found body sits inside the do/while loop and returns there (the entry check is a separate if (row->type != 0)),
 * creature->type is on the left of the ==, and each arm indexes row->records with the call's result directly (no
 * index local)).
 * A hit-reaction clip from the side
 * table for the creature's type and model group: a row of 2 or 4 records
 * is indexed by the side the attacker hit from (actor_hit_side, two-way for
 * 2), any other row at random; 0 when the type has no row. */
#include "creature.h"
#include "rand.h"

int creature_side_hit_clip(Creature *creature, Actor *attacker)
{
    AttackRow *row = creature_side_hit_clips;
    RwV3d *from;

    if (row->type != 0) {
        do {
            if (creature->type == row->type
                && (row->group == creature->anim->group || row->group == 0)) {
                if (row->count == 2 || row->count == 4) {
                    from = attacker->attach ? actor_target_position(attacker->attach) : &attacker->pos;
                    return row->records[actor_hit_side((Actor *)creature, from, row->count == 2)].clip;
                }
                return row->records[rand_int_range(0, row->count - 1)].clip;
            }
            row++;
        } while (row->type != 0);
    }
    return 0;
}
