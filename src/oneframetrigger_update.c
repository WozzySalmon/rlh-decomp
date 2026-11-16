/* oneframetrigger_update 0x102910: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the
 * watched-actor test is written the positive way (if (watched) { if (mode == 0xb) ... } else ok = 0), which puts
 * the ok=0 arm out of line after the mode 0xb block).
 * A one-frame trigger. Idle (state 0): when flags +0x14 and +0x18 are set and
 * +0x20 clear, and its mode condition holds, it clears the two flags, sets its
 * output (+0x1c), clears +0x20 and goes to state 1; next update (state 1) it
 * clears the output and returns to state 0. Mode 0xb also needs the watched
 * actor (+0x24) to have 0 health or less; any mode other than 0 needs that
 * actor to exist; modes 0x1e and 0x1d set and clear a global flag as the flags
 * pass (even when the mode condition fails). */
#include "scriptent.h"

void oneframetrigger_update(Actor *actor)
{
    OneFrameTriggerData *d = (OneFrameTriggerData *)ACTOR_DATA(actor);
    int ok;

    if (ACTOR_STATE(actor) == 0) {
        if (!trigger_get(d->flag_a) || !trigger_get(d->flag_b) || trigger_get(d->flag_blocked))
            return;
        ok = 1;
        if (d->mode != 0) {
            Actor *watched = actor_by_decl_index(d->watched_decl);
            if (watched) {
                if (d->mode == 0xb)
                    ok = ACTOR_HEALTH(watched) < 1;
            } else {
                ok = 0;
            }
        }
        if (d->mode == 0x1e)
            one_frame_flag = 1;
        if (d->mode == 0x1d)
            one_frame_flag = 0;
        if (ok) {
            trigger_set(d->flag_a, 0);
            trigger_set(d->flag_b, 0);
            trigger_set(d->output, 1);
            trigger_set(d->flag_blocked, 0);
            ACTOR_STATE(actor) = 1;
        }
    } else if (ACTOR_STATE(actor) == 1) {
        trigger_set(d->output, 0);
        ACTOR_STATE(actor) = 0;
    }
}
