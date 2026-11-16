/* container_give 0x1009f8: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the empty check
 * is one for loop whose own counter ends it (`n < 6 && !any`), the sprintf's string_lookup is inline (so strings +
 * 0x6a24, container_text and the format sit in saved registers before the call), ammo_reserve[12] is read off
 * item_table's base (item_table[72]), and the item list is fetched before the exclusive test, which gives the
 * original's addiu v1,d,92 then daddu s0,v1,zero).
 * A use of the container: in the one-at-a-time mode a container with nothing left
 * becomes empty (state 3) and shows the "nothing left" message; otherwise, if it is unlocked (the key item held),
 * and not refused (it holds an item the player already has, in the exclusive mode), it starts to open (clip 0x68,
 * message 7 to the user, its sound), or when it has no model gives the items at once. */
#include "container.h"
#include "actor_kind.h"
#include "system.h"

void container_give(Actor *container, Actor *user)
{
    ContainerData *d = CONTAINER_DATA(container);
    ContainerItem *items;
    int i;

    if (d->one_at_a_time) {
        int any = 0;
        int n;

        for (n = 0; n < 6 && !any; n++) {
            if (d->items[n].count)
                any = 1;
        }
        if (!any)
            ACTOR_STATE(container) = CONTAINER_EMPTY;
    }
    if (ACTOR_STATE(container) == CONTAINER_EMPTY) {
        if (!d->one_at_a_time)
            return;
        sprintf(container_text, "%s %s...", strings_res + 0x6a24,
                string_lookup(item_names, d->items[0].type));
        message_box_show(container_text, 0, 0, 0, 0);
        return;
    }
    if (d->locked) {
        if (user->kind != KIND_PLAYER)
            return;
        if (!inventory_find_item(d->key_item))
            return;
        d->locked = 0;
    }
    /* the item list is fetched before the test: the original builds the address once here and copies it
     * into the loop's walker (addiu v1,d,92 then daddu s0,v1,zero) */
    items = d->items;
    if (d->exclusive) {
        ContainerItem *item = items;

        for (i = 0; i < 6; i++) {
            int type = item->type;

            if (type == 0x141 && item_table[72] != 0)    /* 0x2b8b20, the original reads ammo_reserve[12] off item_table's base */
                return;
            if (type != 0 && inventory_find_item(type))
                return;
            if (d->extra_item != 0 && inventory_find_item(d->extra_item))
                return;
            item++;
        }
    }
    if (container->model) {
        d->giver = user;
        ACTOR_STATE(container) = CONTAINER_OPENING;
        actor_start_clip(container, 0x68, 0x12);
        actor_send_message(user, container, MSG_PICK_UP, 0, 0);
        actor_play_sound(d->open_sound, container, 0, 0.0f, 0.0f, 0);
    } else {
        ACTOR_STATE(container) = CONTAINER_OPEN;
        container_take(container, user);
    }
}
