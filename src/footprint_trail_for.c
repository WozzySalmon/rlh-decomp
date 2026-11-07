/* footprint_trail_for 0x1b2520: the footprint trail of this creature and
 * puddle: the one already tied to them, else the least recently claimed of the
 * 8, set up for them. Only the player (kind 5) and types 3, 0x19, 0x1a leave
 * prints. Returns 0 when the creature's kind has no print effect. Every trail
 * the search passes without a match has in_use cleared, the match has it set. */
#include "footprint.h"
#include "level.h"

FootprintTrail *footprint_trail_for(Actor *creature, Actor *puddle)
{
    FootprintTrail *found = 0;
    FootprintTrail *t;
    unsigned int oldest = 0xffffffff;
    int oldest_index = 0;
    int i;

    if (creature->kind != 5 && creature->type != 3 && creature->type != 0x19 && creature->type != 0x1a)
        return 0;

    for (i = 0; i < FOOTPRINT_TRAILS; i++) {
        t = &footprint_trails[i];
        if (t->claimed_at < oldest) {
            oldest = t->claimed_at;
            oldest_index = i;
        }
        if (t->creature == creature) {
            if (t->puddle == puddle) {
                found = t;
                t->in_use = 1;
            } else {
                t->in_use = 0;
            }
        }
        if (found)
            break;
    }
    if (found) {
        found->in_use = 1;
        return found;
    }

    t = &footprint_trails[oldest_index];
    t->step = PUDDLE_STEP(puddle);
    t->puddle = puddle;
    t->field_0c = PUDDLE_FIELD_0C(puddle);
    t->creature = creature;
    t->colour_r = PUDDLE_COLOUR_R(puddle);
    t->colour_g = PUDDLE_COLOUR_G(puddle);
    t->colour_b = PUDDLE_COLOUR_B(puddle);
    t->colour_a = PUDDLE_COLOUR_A(puddle);
    if (creature->kind == 5)
        t->print_effect = footprint_effect_player;
    else if (creature->type == 3)
        t->print_effect = footprint_effect_type3;
    else if (creature->type == 0x19)
        t->print_effect = footprint_effect_type19;
    else if (creature->type == 0x1a)
        t->print_effect = footprint_effect_type1a;
    else
        t->print_effect = 0;
    if (!t->print_effect) {
        t->field_1bb0 = 0;
        t->in_use = 0;
        return 0;
    }
    t->claimed_at = level_update_counter;
    t->print_effect_value = *t->print_effect;
    t->field_1bb0 = 1;
    t->field_1b9c = 0;
    t->field_1ba0 = 0;
    t->in_use = 1;
    return t;
}
