/* footprint_trail_for 0x1b2520: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the loop is
 * a goto loop with found, the oldest claim and the index pinned or steered (compiler nudges, commented), the
 * counter read before the effect-word test, and the four footprint-effect globals declared AT_ABS (header
 * proposal)).
 * The footprint trail of this creature and
 * puddle: the one already tied to them, else the least recently claimed of the
 * 8, set up for them. Only the player (kind 5) and types 3, 0x19, 0x1a leave
 * prints. Returns 0 when the creature's kind has no print effect. Every trail
 * the search passes without a match has in_use cleared, the match has it set. */
#include "footprint.h"
#include "level.h"

FootprintTrail *footprint_trail_for(Actor *creature, Actor *puddle)
{
    FootprintTrail *found = 0;
    int oldest_index = 0;
    /* nudge: the original keeps the oldest claim time in $10 and the index in $8 (t2, t0) */
    register unsigned int oldest asm("$10") = 0xffffffff;
    register int i asm("$8");
    char *d; /* the puddle's record (actor +0x168), taken once as the original does */
    int one;
    /* nudge: the counter is read in the branch's delay slot, in $3 (v1) */
    register unsigned int now asm("$3");

    if (creature->kind != 5 && creature->type != 3 && creature->type != 0x19 && creature->type != 0x1a)
        return 0;

    i = 0;
    /* nudge: keeps `found` out of $6, which the loop's table base takes (so found is in $7) */
    asm volatile("" ::: "$6");
    /* the loop is a goto loop: the original's has no loop optimisation (the index is multiplied in the loop) */
next:
    {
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
        i++;
        if (i < FOOTPRINT_TRAILS && !found)
            goto next;
    }
    if (!found) {
        found = &footprint_trails[oldest_index];
        d = ACTOR_DATA(puddle);
        found->step = *(float *)(d + 0x20);
        found->puddle = puddle;
        found->field_0c = *(float *)(d + 0x1c);
        found->creature = creature;
        found->colour_r = *(unsigned char *)(d + 0x14);
        found->colour_g = *(unsigned char *)(d + 0x15);
        found->colour_b = *(unsigned char *)(d + 0x16);
        found->colour_a = *(unsigned char *)(d + 0x18);
        if (creature->kind == 5)
            found->print_effect = footprint_effect_player;
        else if (creature->type == 3)
            found->print_effect = footprint_effect_type3;
        else if (creature->type == 0x19)
            found->print_effect = footprint_effect_type19;
        else if (creature->type == 0x1a)
            found->print_effect = footprint_effect_type1a;
        else
            found->print_effect = 0;
        now = level_update_counter;
        if (!found->print_effect) {
            found->in_use = 0;
            found->field_1bb0 = 0;
            return 0;
        }
        /* nudge: the constant 1 is loaded before the effect word is read (the empty asm is a scheduling barrier) */
        one = 1;
        asm volatile("");
        found->print_effect_value = *found->print_effect;
        found->claimed_at = now;
        found->field_1bb0 = one;
        found->field_1b9c = 0;
        found->field_1ba0 = 0;
    }
    found->in_use = 1;
    return found;
}
