/* footprint_trail_for 0x1b2520: byte for byte the original's (match_check.py: MATCH, 2026-11-21, plain for loop
 * and non-aliasing pointer dereference for print_effect).
 * The footprint trail of this creature and
 * puddle: the one already tied to them, else the least recently claimed of the
 * 8, set up for them. Only the player (kind 5) and types 3, 0x19, 0x1a leave
 * prints. Returns 0 when the creature's kind has no print effect. Every trail
 * the search passes without a match has in_use cleared, the match has it set. */
#include "footprint.h"
#include "actor_kind.h"
#include "level.h"

FootprintTrail *footprint_trail_for(Actor *creature, Actor *puddle)
{
    FootprintTrail *found = 0;
    int oldest_index = 0;
    unsigned int oldest = 0xffffffff;
    int i;
    char *d; /* the puddle's record (actor +0x168), taken once as the original does */

    if (creature->kind != KIND_PLAYER && creature->type != 3 && creature->type != 0x19 && creature->type != 0x1a)
        return 0;

    for (i = 0; i < FOOTPRINT_TRAILS && !found; i++) {
        if (footprint_trails[i].claimed_at < oldest) {
            oldest = footprint_trails[i].claimed_at;
            oldest_index = i;
        }
        if (footprint_trails[i].creature == creature) {
            if (footprint_trails[i].puddle == puddle) {
                found = &footprint_trails[i];
                found->in_use = 1;
            } else {
                footprint_trails[i].in_use = 0;
            }
        }
    }
    if (!found) {
        found = &footprint_trails[oldest_index];
        d = ACTOR_DATA(puddle);
        found->step = *(float *)(d + 0x20);
        found->puddle = puddle;
        found->fade_rate = *(float *)(d + 0x1c);
        found->creature = creature;
        found->colour_r = *(unsigned char *)(d + 0x14);
        found->colour_g = *(unsigned char *)(d + 0x15);
        found->colour_b = *(unsigned char *)(d + 0x16);
        found->colour_a = *(unsigned char *)(d + 0x18);
        if (creature->kind == KIND_PLAYER)
            found->print_effect = footprint_effect_player;
        else if (creature->type == 3)
            found->print_effect = footprint_effect_type3;
        else if (creature->type == 0x19)
            found->print_effect = footprint_effect_type19;
        else if (creature->type == 0x1a)
            found->print_effect = footprint_effect_type1a;
        else
            found->print_effect = 0;
        if (!found->print_effect) {
            found->in_use = 0;
            found->has_effect = 0;
            return 0;
        }
        found->claimed_at = level_update_counter;
        /* nudge: a pointer dereference does not alias claimed_at (unsigned int), which gives the original's
         * texture->raster load schedule */
        found->print_effect_value = (int)*(void **)found->print_effect;
        found->has_effect = 1;
        found->next_print = 0;
        found->print_count = 0;
    }
    found->in_use = 1;
    return found;
}
