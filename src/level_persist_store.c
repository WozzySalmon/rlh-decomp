/* level_persist_store 0x1ccbc8: byte for byte the original's (match_check.py: MATCH, 2026-11-17, since the level
 * row is read inline, the slot base, sentinel and clear pointer are pinned to the original's registers, the
 * true-arm assignments are ordered with the data pointer from the base, and an empty asm output places the
 * clear-loop end in a1).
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
    int *record;
    int end;
    char *data;
    int health;
    int armour;
    int armour2;
    int dead;
    register int empty asm("$7");   /* nudge: original slot sentinel in a3 */
    register PersistSlot *base asm("$3");   /* nudge: original slot base in v1 */

    register PersistSlot *slot asm("$5");   /* nudge: the original walks the slots in a1 */
    register int st asm("$4");   /* nudge: the original keeps state whole in a0 (the product in a2) */

    st = state;
    if (game_state_table[st].neighbours[0] == next_state || game_state_table[st].neighbours[1] == next_state) {
        base = persist_slots;
        empty = -1;
        data = base->data;
        slot = base;
        end = (int)base + 6 * sizeof(PersistSlot);
        do {
            if (slot->state == st || slot->state == empty) {
                slot->state = st;
                /* the slot's size (PersistSlot.size), through the data pointer the original keeps */
                *(int *)(data + 0x6000) = persist_data_size(data, 0x6000, 21);
                break;
            }
            slot++;
            data += sizeof(PersistSlot);
        } while ((int)slot < end);
    } else {
        register PersistSlot *clear asm("$3");   /* nudge: original clear pointer in v1 */
        register int cend asm("$5");   /* nudge: the clear loop end is in a1 */
        clear = persist_slots;
        /* nudge: the tied asm emits no instruction; it places the clear-loop end in a1. */
        asm volatile("" : "=r"(cend) : "0"((int)clear + 6 * sizeof(PersistSlot)));
        do {
            clear->state = -1;
            clear->size = 0;
            clear++;
        } while ((int)clear < cend);
    }
    if (next_state != 0) {
        /* the data block's words +0xbc and +0xc0 are Player.saved_224 and saved_228: the field form
           adds 0x224 to the actor instead of 0xbc to the block, which changes the built code */
        record = (int *)(ACTOR_DATA(controlled_actor));
        health = ACTOR_HEALTH(controlled_actor);
        armour = record[0xbc / 4];
        armour2 = record[0xc0 / 4];
        dead = health <= 0;
        if (dead)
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
