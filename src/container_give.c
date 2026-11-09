/* container_give 0x1009f8: a use of the container: in the one-at-a-time mode a container with nothing left
 * becomes empty (state 3) and shows the "nothing left" message; otherwise, if it is unlocked (the key item held),
 * and not refused (it holds an item the player already has, in the exclusive mode), it starts to open (clip 0x68,
 * message 7 to the user, its sound), or when it has no model gives the items at once. */
#include "container.h"
#include "system.h"

void container_give(Actor *container, Actor *user)
{
    ContainerData *d = CONTAINER_DATA(container);
    int any = 0;
    int i;

    if (d->one_at_a_time) {
        for (i = 0; i < 6; i++) {
            if (d->items[i].count)
                any = 1;
            if (any)
                break;
        }
        if (!any)
            ACTOR_STATE(container) = CONTAINER_EMPTY;
    }
    if (ACTOR_STATE(container) == CONTAINER_EMPTY) {
        char *name;

        if (!d->one_at_a_time)
            return;
        name = string_lookup(item_names, d->items[0].type);
        sprintf(container_text, "%s %s...", strings_res + 0x6a24, name);
        message_box_show(container_text, 0, 0, 0, 0);
        return;
    }
    if (d->locked) {
        if (user->kind != 5)
            return;
        if (!inventory_find_item(d->key_item))
            return;
        d->locked = 0;
    }
    if (d->exclusive) {
        for (i = 0; i < 6; i++) {
            int type = d->items[i].type;

            if (type == 0x141 && ammo_reserve[12] != 0)    /* 0x2b8b20 */
                return;
            if (type != 0 && inventory_find_item(type))
                return;
            if (d->extra_item != 0 && inventory_find_item(d->extra_item))
                return;
        }
    }
    if (container->model) {
        d->giver = user;
        ACTOR_STATE(container) = CONTAINER_OPENING;
        actor_start_clip(container, 0x68, 0x12);
        actor_send_message(user, container, 7, 0, 0);
        actor_play_sound(d->open_sound, container, 0, 0.0f, 0.0f, 0);
    } else {
        ACTOR_STATE(container) = CONTAINER_OPEN;
        container_take(container, user);
    }
}
