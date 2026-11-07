/* creature_side_hit_clip 0x116218: a hit-reaction clip from the side
 * table for the creature's type and model group: a row of 2 or 4 records
 * is indexed by the side the attacker hit from (actor_hit_side, two-way for
 * 2), any other row at random; 0 when the type has no row. */
#include "creature.h"
#include "rand.h"

int creature_side_hit_clip(Creature *creature, Actor *attacker)
{
    AttackRow *row = creature_side_hit_clips;
    RwV3d *from;
    int index;

    for (; row->type != 0; row++)
        if (row->type == creature->type && (row->group == creature->anim->group || row->group == 0))
            break;
    if (row->type == 0)
        return 0;
    if (row->count == 2 || row->count == 4) {
        from = attacker->attach ? actor_target_position(attacker->attach) : &attacker->pos;
        index = actor_hit_side((Actor *)creature, from, row->count == 2);
    } else {
        index = rand_int_range(0, row->count - 1);
    }
    return row->records[index].clip;
}
