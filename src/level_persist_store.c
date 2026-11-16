/* level_persist_store 0x1ccbc8: UNCHECKED (match_check.py: NO MATCH, 36 words differ, ours 74 words, original 74;
 * the same instructions apart from register choice and schedule: the original keeps `state` in a0 and the slot
 * pointer in a1 with the end in a2 and -1 in a3, ours copies `state` to a2 and uses v1, a1, a0, and the original
 * clamps health with slti/movn where ours gets slt/movz).
 * Leaving level `state` for `next_state`. When the row's two neighbours (row +0x10 and +0x14) name the level
 * requested (the levels this one keeps its data for; role inferred), the level's actor data is stored in its
 * persistence slot (the slot already holding `state`, else the first empty one) by persist_data_size mode 21, the
 * size kept; otherwise all six slots are emptied. Then, unless no level is requested, the controlled actor's hit
 * points (kept only above 0) and its words +0x224 and +0x228 (kept only above -1) are stored for
 * level_persist_restore (verified from the words; the roles are inferred from the port's notes). */
#include "save.h"
#include "level.h"
#include "state.h"
#include "gameplay.h"

OWN(0x4105fc, int persist_carried_health);   /* save.h names it */
OWN(0x410600, int persist_carried_armour);   /* save.h names it */
OWN(0x410604, int persist_carried_armour2);   /* save.h names it */

void level_persist_store(int state, int next_state)
{
    GameStateRow *row;
    PersistSlot *slot;
    int *record;
    int end;
    char *data;
    int health;
    int armour;
    int armour2;

    row = &game_state_table[state];
    if (row->neighbours[0] == next_state || row->neighbours[1] == next_state) {
        slot = persist_slots;
        end = (int)slot + 6 * sizeof(PersistSlot);
        data = persist_slots[0].data;
        do {
            if (slot->state == state || slot->state == -1) {
                slot->state = state;
                /* the slot's size (PersistSlot.size), through the data pointer the original keeps */
                *(int *)(data + 0x6000) = persist_data_size(data, 0x6000, 21);
                break;
            }
            slot++;
            data += sizeof(PersistSlot);
        } while ((int)slot < end);
    } else {
        slot = persist_slots;
        end = (int)slot + 6 * sizeof(PersistSlot);
        do {
            slot->state = -1;
            slot->size = 0;
            slot++;
        } while ((int)slot < end);
    }
    if (next_state != 0) {
        /* the data block's words +0xbc and +0xc0 are Player.saved_224 and saved_228: the field form
           adds 0x224 to the actor instead of 0xbc to the block, which changes the built code */
        record = (int *)(ACTOR_DATA(controlled_actor));
        health = ACTOR_HEALTH(controlled_actor);
        armour = record[0xbc / 4];
        armour2 = record[0xc0 / 4];
        if (health <= 0)
            health = 0;
        if (!(-1 < armour2))
            armour2 = 0;
        if (!(-1 < armour))
            armour = 0;
        persist_carried_armour2 = armour2;
        persist_carried_armour = armour;
        persist_carried_health = health;
    }
}
