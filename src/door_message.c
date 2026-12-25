/* door_message 0x12aa28: byte for byte the original's (match_check.py: MATCH, 2026-11-14, no gotos: every case
 * breaks to one shared return 1 after the switch, with door_position inline, the original's case-body order and
 * case 9's arms in the original's order).
 * A door's messages. 1 and 2 ask it to open or close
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
#include "actor.h"
#include "actor_kind.h"
#include "anim.h"
#include "cone.h"


static inline RwV3d *door_position(Actor *actor)
{
    return actor->attach ? actor_target_position(actor->attach) : &actor->pos;
}

int door_message(Actor *actor, Actor *sender, int message, int data, void *reply)
{
    DoorData *d = DOOR_DATA(actor);
    int *out = (int *)data;
    float dist;

    switch (message) {
    case MSG_START:
        if (!(ACTOR_STATE(actor) & 0x8000))
            d->requested = message;
        break;
    case MSG_STOP:
        if (ACTOR_STATE(actor) & 0x8000)
            break;
        d->requested = DOOR_CLOSING;
        break;
    case 9:
        if (data) {
            d->requested = 0;
        } else {
            anim_clip_start(actor->anim, 0);
            d->requested = 0x8000;
        }
        break;
    case 5:
        if (d->requested == 0x10) {
            automap_add_lock(door_position(actor));
            if (sender->kind != DOOR_KIND_PLAYER)
                break;
            if (!trigger_get(d->lock_flag))
                break;
            if (!(d->reach > 0.0f))
                break;
            dist = actor_distance(actor, sender);
            if (!(dist <= d->reach))
                break;
            if (!actor_in_view_cone(sender, actor, 90.0f, 0))
                break;
            if (inventory_find_item(d->key_item) || inventory_find_weapon(d->key_item)) {
                automap_remove_lock(door_position(actor));
                d->requested = 0;
                actor_send_message(actor, actor, MSG_START, 0, 0);
                break;
            }
            if (d->keypad_code == 0)
                break;
            if (screen_top == 0x2b)
                break;
            keypad_open(actor, d->keypad_code);
            break;
        }
        if (d->automatic) {
            if (sender->kind != message)
                break;
        }
        if (d->requested)
            break;
        if (!(d->reach > 0.0f))
            break;
        if (!trigger_get(d->lock_flag))
            break;
        dist = actor_distance(actor, sender);
        if (!(dist <= d->reach))
            break;
        if (!actor_in_view_cone(sender, actor, 90.0f, 0))
            break;
        actor_send_message(actor, sender, MSG_START, 0, 0);
        break;
    case 0x74:
        *(float *)out = d->body_mass;
        break;
    case MSG_DELETE:
        actor_delete(actor);
        break;
    case 0x1d:
        if (actor->model)
            actor_start_clip(actor, out[0], 2);
        break;
    case MSG_NOT_FLAG:
        out[0] = d->requested != DOOR_OPEN;
        break;
    case MSG_CHANGE_STATE:
        door_change_state(actor, out);
        break;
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
        } else if ((unsigned int)(sender->kind - KIND_PLAYER) < 2) {
            out[0] = 0;
        } else if (sender->type == 0x1c) {
            out[0] = 0;
        } else {
            out[0] = 1;
        }
        break;
    }
    case 0x59:
        d->requested = out[0];
        break;
    case MSG_AIM_POINT: {
        float *dst = (float *)out;
        float *src = (float *)reply;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        break;
    }
    case 0x69:
        automap_remove_lock(door_position(actor));
        d->requested = 0;
        actor_send_message(actor, actor, MSG_START, 0, 0);
        break;
    default:
        return 0;
    }
    /* One shared return-1 tail, the last block before the epilogue (verified:
     * the li v0,1 at +0x404, 0x12ae2c, falls into 0x12ae30's ld ra,48(sp);
     * the exits that branch straight to 0x12ae30 carry a copy of the 1 in
     * their delay slot). */
    return 1;
}
