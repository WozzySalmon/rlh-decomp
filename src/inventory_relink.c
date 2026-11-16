/* inventory_relink 0x1b43c0: byte for byte the original's (match_check.py: MATCH, 2026-11-10, since the change
 * decomp-permuter found (its comment in the code)). */
/* inventory_relink 0x1b43c0: after a level load, walks the weapon table (20) and the item table (40). A held actor
 * that has a model and an animation record gets its model bound again (actor_change_model) and a weapon is
 * attached to the player again, when its model group has a clump; with no clump it is removed from the inventory
 * and sent message 18 (inferred: function-notes; the flow and offsets verified from the words). The weapon table
 * and the item table are one block off item_table's base in the original (weapon_slots = item_table[40..59]). */
#include "inventory.h"
#include "anim.h"
#include "player.h"

void inventory_relink(void)
{
    int i;
    Weapon *w;
    ModelRecord *r;

    for (i = 0; i < 20; i++) {
        w = item_table[40 + i];
        if (w != 0 && w->actor.model != 0 && w->actor.anim != 0) {
            /* the record's address taken and followed, without the local the second loop uses: with the local
             * here too the clump pointer loads into v0 in both loops, where the original has v1, and the plain
             * `model_records[...].clump` leaves one word differing (decomp-permuter, 2026-11-10) */
            if ((&model_records[w->actor.model])->clump != 0) {
                actor_change_model(&w->actor, w->actor.model);
                player_weapon_attach((Player *)controlled_actor, w);
            } else {
                inventory_remove(w);
                actor_send_message(&w->actor, &w->actor, MSG_DELETE, 0, 0);
            }
        }
    }
    for (i = 0; i < 40; i++) {
        w = item_table[i];
        if (w != 0 && w->actor.model != 0 && w->actor.anim != 0) {
            r = &model_records[w->actor.model];
            if (r->clump != 0) {
                actor_change_model(&w->actor, w->actor.model);
                player_weapon_attach((Player *)controlled_actor, w);
            } else {
                inventory_remove(w);
                actor_send_message(&w->actor, &w->actor, MSG_DELETE, 0, 0);
            }
        }
    }
}
