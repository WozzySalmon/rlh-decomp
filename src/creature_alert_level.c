/* creature_alert_level 0x1179e0: 2.0 when the AI state is negative or clip
 * 0x2a / 0x56 plays (inferred: alerted), 1.0 when state bit 0x40000000 is
 * set or clip 0x29 plays, else 0. */
#include "creature.h"

float creature_alert_level(Creature *creature)
{
    int state = creature->state;
    int clip;

    if (state >= 0) {
        clip = creature->anim->clip;
        if (clip != 0x2a && clip != 0x56) {
            if ((state & 0x40000000) || clip == 0x29)
                return 1.0f;
            return 0.0f;
        }
    }
    return 2.0f;
}
