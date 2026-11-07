/* oneframetrigger_update 0x102910: a one-frame trigger. Idle (state 0): when
 * flags +0x14 and +0x18 are set and +0x20 clear, and its mode condition
 * holds, it clears the two flags, sets its output (+0x1c), clears +0x20 and
 * goes to state 1; next update (state 1) it clears the output and returns
 * to state 0. Mode 0xb also needs the watched actor (+0x24) to have 0 health
 * or less; any mode other than 0 needs that actor to exist; modes 0x1e and
 * 0x1d set and clear a global flag as the flags pass (even when the mode
 * condition fails). */
#include "scriptent.h"

typedef struct OneFrameTriggerData {
    char unknown_00[0x14];
    int flag_a;                  /* +0x14 must be set; cleared on firing (verified) */
    int flag_b;                  /* +0x18 must be set; cleared on firing (verified) */
    int output;                  /* +0x1c set for one update (verified) */
    int flag_blocked;            /* +0x20 must be clear; cleared on firing (verified) */
    int watched_decl;            /* +0x24 declaration index of the watched actor (verified) */
    int mode;                    /* +0x28 0 none, 0xb: watched actor's health, 0x1d/0x1e: the global flag (verified) */
} OneFrameTriggerData;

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
            if (!watched)
                ok = 0;
            else if (d->mode == 0xb)
                ok = ACTOR_HEALTH(watched) < 1;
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
