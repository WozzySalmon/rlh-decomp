/* door_someone_near 0x12a398: whether an actor within the door's reach (word
 * 11) of its spawn position should open it: any non-player when the door is
 * automatic (word 16), the player when word 17 is set, otherwise a player,
 * NPC or type 0x1c actor (a non-player only counts when word 10 is set,
 * as read from the disassembly). */
#include "door.h"

int door_someone_near(Actor *actor)
{
    DoorData *d = DOOR_DATA(actor);
    ActorQuery query;
    Actor *candidate;

    if (!(0.0f < d->reach))
        return 0;
    actor_query_init_ret(&query, (int)actor, &d->spawn_pos, d->reach, 0.0f);
    actor_query_set_filter(&query, QUERY_CHARACTERS);
    while ((candidate = actor_query_iterate(&query)) != 0) {
        if (d->automatic && candidate->kind != DOOR_KIND_PLAYER)
            return 1;
        if (d->player_opens && candidate->kind == DOOR_KIND_PLAYER)
            return 1;
        if ((candidate->class_flags & 3) || candidate->type == 0x1c) {
            if (d->requested)
                return 1;
            return candidate->kind != DOOR_KIND_PLAYER;
        }
    }
    return 0;
}
