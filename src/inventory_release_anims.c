/* inventory_release_anims 0x1b4540: byte for byte the original's (match_check.py: MATCH, 2026-11-08). */
/* inventory_release_anims 0x1b4540: frees the model instance of every weapon (20 slots) and item (40 slots) held,
 * when its animation record has a clump (+4); called when leaving a level state (inferred: function-notes; the
 * loops and tests are verified from the words). The weapon table and the item table are one block off
 * item_table's base in the original (weapon_slots = item_table[40..59]), so it is indexed from item_table. */
#include "inventory.h"
#include "anim.h"

void inventory_release_anims(void)
{
    int i;
    AnimState *anim;

    for (i = 0; i < 20; i++) {
        if (item_table[40 + i] != 0) {
            anim = item_table[40 + i]->actor.anim;
            if (anim != 0 && anim->clump != 0)
                model_instance_free(anim);
        }
    }
    for (i = 0; i < 40; i++) {
        if (item_table[i] != 0) {
            anim = item_table[i]->actor.anim;
            if (anim != 0 && anim->clump != 0)
                model_instance_free(anim);
        }
    }
}
