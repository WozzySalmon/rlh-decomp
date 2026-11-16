/* iris_door_message 0x1b6220: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the case
 * bodies are in the original's layout order 1, 0x84, 0x59, 2, 0x51, 9, 5, 0x7e, 0x69, not ascending; every case
 * breaks to one return 1 after the switch, with default: return 0; case 0x51's answer is a local stored once, so
 * it stays in a0; and case 5's item lookup ends in if (item) {the two sends} else {the keypad}, which puts the
 * keypad block out of line after them).
 * An iris door's messages. 1 and 2 open and
 * close it (not when locked, 0x8000); 5 is the player's touch on a door
 * waiting for its key (state 0x10): with the key item or weapon the door
 * unlocks and the player is sent 0x45, else a keypad door opens the keypad;
 * 9 locks or unlocks; 0x51 answers whether it can be opened by hand; 0x59
 * sets the state; 0x69 unlocks it; 0x7e and 0x84 hand out values. */
#include "iris_door.h"
#include "actor_kind.h"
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
    case MSG_START:
        if (d->requested == 0x8000)
            break;
        if (d->requested != DOOR_CLOSED)
            break;
        d->requested = DOOR_OPENING;
        trigger_set(d->open_flag, 1);
        actor_play_sound(d->open_sound, actor, 0, 0.0f, 0.0f, 0);
        iris_door_update(actor);
        break;
    case MSG_NOT_FLAG:
        out[0] = d->requested != DOOR_OPEN;
        break;
    case 0x59:
        d->requested = out[0];
        break;
    case MSG_STOP:
        if (d->requested == 0x8000)
            break;
        if (d->requested != DOOR_OPEN)
            break;
        actor_play_sound(d->close_sound, actor, 0, 0.0f, 0.0f, 0);
        d->requested = DOOR_CLOSING;
        iris_door_update(actor);
        break;
    case 0x51: {
        int can = 0;
        if (d->requested != DOOR_OPEN && !d->automatic)
            can = sender->kind != KIND_CREATURE;
        out[0] = can;
        break;
    }
    case 9:
        if (data != 0)
            d->requested = 0;
        else
            d->requested = 0x8000;
        break;
    case 5:
        if (d->requested != 0x10)
            break;
        if (sender->kind != DOOR_KIND_PLAYER)
            break;
        if (!trigger_get(d->lock_flag))
            break;
        if (!(d->reach > 0.0f))
            break;
        dist = actor_distance(actor, sender);
        if (!(dist <= d->reach))
            break;
        if (!actor_in_view_cone(90.0f, sender, actor, 0))
            break;
        item = inventory_find_item(d->key_item);
        if (!item)
            item = inventory_find_weapon(d->key_item);
        if (item) {
            d->requested = 0;
            actor_send_message((Actor *)item, 0, MSG_DELETE, 0, 0);
            actor_send_message(sender, actor, 0x45, 0, 0);
        } else {
            if (d->keypad_code == 0)
                break;
            if (screen_top == 0x2b)
                break;
            keypad_open(actor, d->keypad_code);
            break;
        }
        break;
    case MSG_AIM_POINT: {
        float *dst = (float *)out;
        float *src = (float *)reply;
        if (data == 0)
            break;
        if (reply == 0)
            break;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        break;
    }
    case 0x69:
        d->requested = 0;
        actor_send_message(actor, actor, MSG_START, 0, 0);
        break;
    default:
        return 0;
    }
    return 1;
}
