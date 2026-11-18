/* actor_spawn_update 0x103f50: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the flag
 * bits are two statements (ori 0xc, then or 0x1000000) and the message sender is called through a void cast).
 * First time through, hides the actors it will spawn from and clears their state; then spawns while its triggers
 * allow, else (once idle) restarts its count; then the common update. */
#include "spawner.h"

/* The original calls the message sender as a function returning nothing (verified: the reply word is read into v0
 * after the call; a call with a result leaves v0 taken there, and the load goes to v1. The header has it returning
 * int, which its other callers used). */
#define send_message ((void (*)(Actor *, Actor *, int, int, void *))actor_send_message)

void actor_spawn_update(Actor *actor)
{
    SpawnerData *d = SPAWNER(actor);
    int idle, i;
    Actor *a;

    if (d->initialised == 0) {
        for (i = 0; i < 4; i++) {
            if (d->template_decl[i] == -1)
                continue;
            a = actor_by_decl_index(d->template_decl[i]);
            if (a) {
                *(int *)((char *)a + 0x104) = 0;   /* open */
                *(int *)((char *)a + 0x100) = 0;   /* open */
                a->flags |= ACTOR_HIDE_FLAGS;   /* two statements, as the original has them: an ori of 0xc then an
                                                 or of 0x1000000 (verified: ori v0,v0,0xc; or v0,v0,s5) */
                a->flags |= 0x1000000;   /* open */
                actor_change_model(a, 0);
            } else {
                d->template_decl[i] = -1;
            }
        }
        d->initialised = 1;
    }
    if (trigger_get(d->trigger_a) && trigger_get(d->trigger_b) && !trigger_get(d->trigger_c)) {
        spawn_tick(actor);
    } else {
        send_message(actor, actor, MSG_QUERY_STATE, (int)&idle, 0);
        if (idle && d->max_total != 0)
            d->total = 0;
    }
    scriptent_update_common(actor);
}
