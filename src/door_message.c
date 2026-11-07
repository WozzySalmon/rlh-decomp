/* door_message 0x12aa28: a door's messages. 1 and 2 ask it to open or close
 * (not when locked); 5 is the player's touch (a locked door opens with its key
 * item, a keypad door opens the keypad, a plain one opens when its lock trigger
 * is set and the player is near and facing it); 9 sets it locked or unlocked;
 * 0x12 deletes it; 0x1d plays a clip; 0x47 changes state; 0x51 answers whether
 * it can be opened by hand; 0x59 sets the requested state; 0x69 unlocks it;
 * 0x74, 0x7e and 0x84 hand out values. */
#include "door.h"
#include "screen.h"
#include "inventory.h"
#include "automap.h"
#include "scriptent.h"

float actor_distance(Actor *a, Actor *b);   /* 0x1921e0 (the name is the export's) */
void anim_clip_start(AnimState *anim, const char *name);   /* 0x19ced0 */
void automap_remove_lock(RwV3d *position);   /* 0x165560 */

static RwV3d *door_position(Actor *actor)
{
    return actor->attach ? actor_target_position(actor->attach) : &actor->pos;
}

int door_message(Actor *actor, Actor *sender, int message, int data, void *reply)
{
    DoorData *d = DOOR_DATA(actor);
    int *out = (int *)data;
    float dist;

    switch (message) {
    case 0x47:
        door_change_state(actor, out);
        return 1;
    case 1:
        if (!(ACTOR_STATE(actor) & 0x8000))
            d->requested = message;
        return 1;
    case 2:
        if (ACTOR_STATE(actor) & 0x8000)
            return 1;
        d->requested = DOOR_CLOSING;
        return 1;
    case 9:
        if (data == 0) {
            anim_clip_start(actor->anim, 0);
            d->requested = 0x8000;
        } else {
            d->requested = 0;
        }
        return 1;
    case 5:
        if (d->requested == 0x10) {
            automap_add_lock(door_position(actor));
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
            if (inventory_find_item(d->key_item) || inventory_find_weapon(d->key_item)) {
                automap_remove_lock(door_position(actor));
                d->requested = 0;
                actor_send_message(actor, actor, 1, 0, 0);
                return 1;
            }
            if (d->keypad_code == 0)
                return 1;
            if (screen_top == 0x2b)
                return 1;
            door_keypad_open(actor, d->keypad_code);
            return 1;
        }
        if (d->automatic) {
            if (sender->kind != message)
                return 1;
        }
        if (d->requested)
            return 1;
        if (!(d->reach > 0.0f))
            return 1;
        if (!trigger_get(d->lock_flag))
            return 1;
        dist = actor_distance(actor, sender);
        if (!(dist <= d->reach))
            return 1;
        if (!actor_in_view_cone(90.0f, sender, actor, 0))
            return 1;
        actor_send_message(actor, sender, 1, 0, 0);
        return 1;
    case 0x12:
        actor_delete(actor);
        return 1;
    case 0x1d:
        if (actor->model)
            actor_start_clip(actor, out[0], 2);
        return 1;
    case 0x51: {
        int r = d->requested;
        if (r == DOOR_OPEN || r == DOOR_LOCKED_OPENING) {
            out[0] = 0;
        } else if (r == 0x10) {
            out[0] = 1;
        } else if (d->automatic) {
            out[0] = 0;
        } else if (sender == 0) {
            out[0] = 0;
        } else if ((unsigned int)(sender->kind - 5) < 2) {
            out[0] = 0;
        } else if (sender->type == 0x1c) {
            out[0] = 0;
        } else {
            out[0] = 1;
        }
        return 1;
    }
    case 0x59:
        d->requested = out[0];
        return 1;
    case 0x69:
        automap_remove_lock(door_position(actor));
        d->requested = 0;
        actor_send_message(actor, actor, 1, 0, 0);
        return 1;
    case 0x74:
        *(float *)out = d->value_24;
        return 1;
    case 0x7e: {
        float *dst = (float *)out;
        float *src = (float *)reply;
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
