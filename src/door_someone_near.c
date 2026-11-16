/* door_someone_near 0x12a398: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since the radius
 * guard wraps the loop with one return 0, and inside it the person check is if (!requested) { if (kind == PLAYER)
 * return 0; } return 1;, one shared return 1 reached by the word-10 test, so no if-conversion).
 * Whether an actor within the door's reach (word 11) of its spawn position
 * should open it: any non-player when the door is automatic (word 16), the
 * player when word 17 is set, otherwise a player, NPC or type 0x1c actor
 * (word 10 set counts anyone, else only a non-player; read from the
 * disassembly). */
#include "door.h"

int door_someone_near(Actor *actor)
{
    DoorData *d = DOOR_DATA(actor);
    ActorQuery query;
    Actor *candidate;

    if (0.0f < d->reach) {
        actor_query_init_ret(&query, (int)actor, &d->spawn_pos, d->reach, 0.0f);
        actor_query_set_filter(&query, QUERY_CHARACTERS);
        while ((candidate = actor_query_iterate(&query)) != 0) {
            if (d->automatic && candidate->kind != DOOR_KIND_PLAYER)
                return 1;
            if (d->player_opens && candidate->kind == DOOR_KIND_PLAYER)
                return 1;
            if ((candidate->class_flags & 3) || candidate->type == 0x1c) {
                if (!d->requested) {
                    if (candidate->kind == DOOR_KIND_PLAYER)
                        return 0;
                }
                return 1;
            }
        }
    }
    return 0;
}
