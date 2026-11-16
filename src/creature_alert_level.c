/* creature_alert_level 0x1179e0: byte for byte the original's (match_check.py: MATCH, 2026-11-15, since the 2.0
 * return is one test, state < 0 || clip == 0x2a || clip == 0x56, with the result float starting at 0.0 (the
 * original's mtc1 zero first)).
 * 2.0 when the AI state is negative or clip
 * 0x2a / 0x56 plays (inferred: alerted), 1.0 when the state has the
 * CREATURE_STATE_WALK bit or clip 0x29 plays, else 0. */
#include "creature.h"

float creature_alert_level(Creature *creature)
{
    int state = creature->state;
    float level = 0.0f;
    int clip;

    if (state < 0 || (clip = creature->anim->clip) == 0x2a || clip == 0x56)
        return 2.0f;
    if ((state & CREATURE_STATE_WALK) || clip == 0x29)
        level = 1.0f;
    return level;
}
