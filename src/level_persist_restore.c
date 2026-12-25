/* level_persist_restore 0x1cca10: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the card
 * object's adjust is raised and lowered after the non-checkpoint restore (the old C lacked it) and the checkpoint
 * and its flag are in a one-pass do-while).
 * arriving in level `state`. With a load mode of 2 to 4 (a card save or the checkpoint): makes the card object if
 * needed, takes the name of the save the menu list points at (top + row), builds the card name for `state`, copies
 * the list's name in for modes 2 and 3, restores the save (the RAM checkpoint for mode 4, else a card save), takes
 * the automatic checkpoint (save_game_to_memory mode 0x49), marks a checkpoint present and clears the load mode.
 * Otherwise (a normal arrival): finds the persistence slot of `state` and has persist_data_size load it (mode 22),
 * puts the carried hit points and armour words back into the controlled actor unless `state` is 0 or 74, sets the
 * section flag's trigger, resets the flag to 255, takes the checkpoint and marks it present (verified from the
 * words; the roles of the carried words are inferred from the port's notes). */
#include "save.h"
#include "level.h"
#include "card.h"
#include "save_list.h"
#include "trigger.h"
#include "gameplay.h"
#include "system.h"

OWN(0x4105b4, int save_load_mode);   /* save.h names it */
OWN(0x4105b0, int checkpoint_size);   /* save.h names it */
OWN(0x4105bc, int checkpoint_present);   /* screen.h names it */
OWN(0x4105b8, int save_section_flag);   /* save.h names it */
OWN(0x4105fc, int persist_carried_health);   /* save.h names it */
OWN(0x410600, int persist_carried_armour);   /* save.h names it */
OWN(0x410604, int persist_carried_armour2);   /* save.h names it */

void level_persist_restore(int state)
{
    char name[32];
    char *entry;
    int i;
    int *record;

    if ((unsigned int)(save_load_mode - 2) < 3) {
        if (!card_object) {
            card_object = card_create();
            card_object->vtable->init.fn((char *)card_object + card_object->vtable->init.adjust);
        }
        entry = card_dir_entry_name(card_object, menu_block.card_list.top + menu_block.card_list.row, 0);
        save_card_name(state, name);
        if ((unsigned int)(save_load_mode - 2) < 2)
            strcpy(name, entry);
        if (save_load_mode == 4)
            save_restore(name, checkpoint_size, 74);
        else {
            save_restore(name, 0x1f400, 42);
            /* fix: the original raises the card object's adjust and lowers it again here (net no change, but its
               code does the load and the two stores; the old C did not). Found by the permuter; the match needs it. */
            card_object->vtable->init.adjust++;
            card_object->vtable->init.adjust--;
        }
        /* nudge: the checkpoint and its flag are in a one-pass do-while (a leftover of the original's macro,
           presumably; found by the permuter: with it the two arms share one call to save_restore) */
        do {
            save_game_to_memory(state, 0x49);
            checkpoint_present = 1;
        } while (0);
        save_load_mode = 0;
    } else {
        for (i = 0; i < 6; i++) {
            if (persist_slots[i].state == state) {
                persist_data_size(persist_slots[i].data, 0x6000, 22);
                break;
            }
        }
        if (state != 0 && state != 74) {
            /* the data block's words +0xbc and +0xc0 are Player.armor_charges and armor_reduction: the field form
               adds 0x224 to the actor instead of 0xbc to the block, which changes the built code */
            record = (int *)(ACTOR_DATA(controlled_actor));
            if (persist_carried_armour > 0)
                record[0xbc / 4] = persist_carried_armour;
            if (persist_carried_armour2 > 0)
                record[0xc0 / 4] = persist_carried_armour2;
            if (persist_carried_health > 0)
                ACTOR_HEALTH(controlled_actor) = persist_carried_health;
        }
        trigger_set(save_section_flag, 1);
        save_section_flag = 255;
        save_game_to_memory(state, 0x49);
        checkpoint_present = 1;
    }
}
