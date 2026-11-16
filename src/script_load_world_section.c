/* script_load_world_section 0x1c8a40: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * walks the actor lists of every kind (0 to 80) except 9 (doors) and 0x36 and changes each actor's world section
 * (+0x16c) from `previous` to `section` (verified from the words and the port's note; the name's meaning is the
 * export's, inferred). */
#include "script_actions.h"
#include "actor_kind.h"

void script_load_world_section(int section, int previous)
{
    int kind;
    Actor *actor;
    int *record;

    for (kind = 0; kind < 81; kind++) {
        if (kind != KIND_DOOR && kind != KIND_IRIS_DOOR) {
            for (actor = kind_lists[kind].first; actor; actor = actor->next_of_kind) {
                record = (int *)(ACTOR_DATA(actor));
                if (record[1] == previous)
                    record[1] = section;
            }
        }
    }
}
