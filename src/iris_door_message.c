/* iris_door_message 0x1b6220: an iris door's messages. 1 and 2 open and
 * close it (not when locked, 0x8000); 5 is the player's touch on a door
 * waiting for its key (state 0x10): with the key item or weapon the door
 * unlocks and the player is sent 0x45, else a keypad door opens the keypad;
 * 9 locks or unlocks; 0x51 answers whether it can be opened by hand; 0x59
 * sets the state; 0x69 unlocks it; 0x7e and 0x84 hand out values. */
#include "iris_door.h"
#include "gameplay.h"
#include "screen.h"
#include "inventory.h"
#include "cone.h"

int iris_door_message(Actor *actor, Actor *sender, int message, int data, void *reply)
{
    DoorData *d = DOOR_DATA(actor);
    int *out = (int *)data;
    Weapon *item;
    float dist;

    switch (message) {
    case 1:
        if (d->requested == 0x8000)
            return 1;
        if (d->requested != DOOR_CLOSED)
            return 1;
        d->requested = DOOR_OPENING;
        trigger_set(d->open_flag, 1);
        actor_play_sound(d->open_sound, actor, 0, 0, 0.0f, 0.0f);
        iris_door_update(actor);
        return 1;
    case 2:
        if (d->requested == 0x8000)
            return 1;
        if (d->requested != DOOR_OPEN)
            return 1;
        actor_play_sound(d->close_sound, actor, 0, 0, 0.0f, 0.0f);
        d->requested = DOOR_CLOSING;
        iris_door_update(actor);
        return 1;
    case 5:
        if (d->requested != 0x10)
            return 1;
        if (sender->kind != DOOR_KIND_PLAYER)
            return 1;
        if (!trigger_get(d->lock_flag))
            return 1;
        if (!(d->reach > 0.0f))
            return 1;
        dist = actor_distance(actor, sender);
        if (!(dist <= d->reach))
            return 1;
        if (!actor_in_view_cone(90.0f, sender, actor, 0))
            return 1;
        item = inventory_find_item(d->key_item);
        if (item) {
            d->requested = 0;
        } else {
            item = inventory_find_weapon(d->key_item);
            if (!item) {
                if (d->keypad_code == 0)
                    return 1;
                if (screen_top == 0x2b)
                    return 1;
                keypad_open(actor, d->keypad_code);
                return 1;
            }
            d->requested = 0;
        }
        actor_send_message((Actor *)item, 0, 0x12, 0, 0);
        actor_send_message(sender, actor, 0x45, 0, 0);
        return 1;
    case 9:
        if (data != 0)
            d->requested = 0;
        else
            d->requested = 0x8000;
        return 1;
    case 0x51:
        if (d->requested == DOOR_OPEN) {
            out[0] = 0;
        } else if (d->automatic) {
            out[0] = 0;
        } else {
            out[0] = sender->kind != 7;
        }
        return 1;
    case 0x59:
        d->requested = out[0];
        return 1;
    case 0x69:
        d->requested = 0;
        actor_send_message(actor, actor, 1, 0, 0);
        return 1;
    case 0x7e: {
        float *dst = (float *)out;
        float *src = (float *)reply;
        if (data == 0)
            return 1;
        if (reply == 0)
            return 1;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        return 1;
    }
    case 0x84:
        out[0] = d->requested != DOOR_OPEN;
        return 1;
    }
    return 0;
}
