/* door_spawn_message 0x101788: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the 0x77 arm's count, maximum, new count and literal were pinned to the original's registers inside the arm, both list loops indexed a local head, and an empty asm kept actor out of the 121 loop's pointer).
 * Message handler of the door-spawn entity (kind 62).
 * 0x77 (119): asks to use it: *data = 0 unless both triggers are set and the blocking one is clear; otherwise
 *   *data = 1 and the use count rises, and when it reaches the maximum the timer is set to the period plus 1.
 * 0x12 (18): sends 0x12 with 1 to every listed actor, then the common handler.
 * 0x79 (121): clears the actor from the list (every slot equal to *data's pointer, `data` itself here).
 * Every message but 0x77 and 0x79 goes on to scriptent_use_message. Returns 1 for 0x77 and 0x79 (verified:
 * disassembly; roles inferred).
 * The parameters go through pinned copies (the original copies actor to s4, message to s3 and sender to s7).
 * Both list loops index a local copy of the list head, which GCC strength-reduces to the original's stepped
 * pointer with its head copy. In 0x77 the count and the maximum are pinned to v1/a0 and the new count and the
 * literal 1 to v0/v1, so the guard's test and the stores land in the original's registers and delay slots.
 * The empty asm after the 121 loop keeps actor's register out of that loop's pointer (verified: match_check). */
#include "scriptent.h"
#include "gameplay.h"

/* See door_spawn_setup.c: the original treats actor_send_message as returning nothing here. */
#define send_message ((void (*)(Actor *, Actor *, int, int, void *))actor_send_message)

int door_spawn_message(Actor *actor, Actor *sender, int message_in, int *data, int *reply)
{
    register Actor *sd asm("$23") = sender;     /* nudge: the original keeps sender in s7 */
    register Actor *a asm("$20") = actor;       /* nudge: the original keeps actor in s4 */
    register int m asm("$19") = message_in;     /* nudge: the original keeps message in s3 */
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
        } else {
            register int c asm("$3") = d->count;   /* nudge: the original keeps count in v1 */
            register int x asm("$4") = d->max_count; /* nudge: the original keeps max in a0 */
            if (c < x) {
                register int used asm("$2") = c + 1;  /* nudge: the original computes the new count in v0 */
                register int one asm("$3") = 1;        /* nudge: the original holds the literal in v1 */

                *dp = one;
                d->count = used;
                if (!(used < x))
                    d->timer = (float)d->period + 1.0f;
            } else {
                *dp = 0;
            }
        }
        return 1;
    case MSG_DELETE: {
        Actor **list = d->list;
        int i;

        for (i = 0; i < d->list_count; i++) {
            if (list[i])
                send_message(list[i], a, MSG_DELETE, 1, 0);
        }
        break;
    }
    case 121: {
        Actor **list = d->list;
        int i;

        for (i = 0; i < d->list_count; i++) {
            if (list[i] == (Actor *)dp)
                list[i] = 0;
        }
        asm volatile("" :: "r"(a));  /* nudge: keep actor's register out of this loop */
        return 1;
    }
    }
    return scriptent_use_message(a, (int)sd, m, dp, reply);
}
