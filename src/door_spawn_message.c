/* door_spawn_message 0x101788: UNCHECKED (match_check.py: NO MATCH, 29 words differ, ours 111 words, original 111; the 0x77 arm (the original loads max_count once into a0 and tests used < max before both stores; ours reloads it after *data = 1 and stores the count first), the original's copy of the list head into its loop pointer, and the 121 loop's back edge (ours bgtz, the original bne)).
 * Message handler of the door-spawn entity (kind 62).
 * 0x77 (119): asks to use it: *data = 0 unless both triggers are set and the blocking one is clear; otherwise
 *   *data = 1 and the use count rises, and when it reaches the maximum the timer is set to the period plus 1.
 * 0x12 (18): sends 0x12 with 1 to every listed actor, then the common handler.
 * 0x79 (121): clears the actor from the list (every slot equal to *data's pointer, `data` itself here).
 * Every message but 0x77 and 0x79 goes on to scriptent_use_message. Returns 1 for 0x77 and 0x79 (verified:
 * disassembly; roles inferred).
 * The parameters go through pinned copies (the original copies actor to s4, message to s3 and sender to s7; our
 * allocation swaps sender and reply), and each list loop's pointer is pinned to the register the original uses for
 * it (s0 while the loop can call, v1 in the one that cannot). Left: the 0x77 arm, where the original loads max_count
 * once into a0 and evaluates used < max before both stores (ours reloads it after *data = 1 and stores the count
 * first), and the original's copy of the list head into its loop pointer (daddu s0,v0,zero and daddu v1,v0,zero,
 * which our build coalesces into the load), and the 121 loop's back edge (ours bgtz, the original bne). */
#include "scriptent.h"
#include "gameplay.h"

/* See door_spawn_setup.c: the original treats actor_send_message as returning nothing here. */
#define send_message ((void (*)(Actor *, Actor *, int, int, void *))actor_send_message)

int door_spawn_message(Actor *actor, Actor *sender, int message, int *data, int *reply)
{
    register Actor *sd asm("$23") = sender;     /* nudge: the original keeps sender in s7 */
    register Actor *a asm("$20") = actor;      /* nudge: the original keeps actor in s4 */
    register int m asm("$19") = message;       /* nudge: the original keeps message in s3 */
    int *dp = data;
    DoorSpawnData *d = DOOR_SPAWN(a);

    switch (m) {
    case 119:
        if (!trigger_get(d->flag_a)) {
            *dp = 0;
        } else if (!trigger_get(d->flag_b)) {
            *dp = 0;
        } else if (trigger_get(d->flag_blocked)) {
            *dp = 0;
        } else if (d->count < d->max_count) {
            int used = d->count + 1;

            *dp = 1;
            d->count = used;
            if (!(used < d->max_count))
                d->timer = (float)d->period + 1.0f;
        } else {
            *dp = 0;
        }
        return 1;
    case MSG_DELETE: {
        register Actor **p asm("$16") = d->list;    /* nudge: the original keeps the list pointer in s0 */
        int i;

        for (i = 0; i < d->list_count; i++, p++) {
            if (*p)
                send_message(*p, a, MSG_DELETE, 1, 0);
        }
        break;
    }
    case 121: {
        register Actor **p asm("$3") = d->list;     /* nudge: the original keeps this one in v1 (no call in the loop) */
        int i;

        for (i = d->list_count; i > 0; i--, p++) {
            if (*p == (Actor *)dp)
                *p = 0;
        }
        return 1;
    }
    }
    return scriptent_use_message(a, (int)sd, m, dp, reply);
}
