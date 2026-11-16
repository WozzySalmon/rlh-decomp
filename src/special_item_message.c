/* special_item_message 0x141c08: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the holder
 * test is if(!attach)/else-if arms, the data block pointer is assigned inside the type test of the 0x8f and 0x90
 * cases, the amount is read off the actor inline, and item_screen_record is the file's own gp-relative OWN).
 * Messages of the special items. Types
 * 0x118-0x11c: on message 6 (picked up) with no holder, gives the player
 * the item's amount (message 0x26), tells the sender the pickup's template
 * word (message 0x8e) and deletes itself. Types 0x111-0x113: message 0x20
 * opens a text screen. Type 0x117: message 0x8f switches an effect and a
 * sound on, 0x90 off. Everything else goes to item_message. */
#include "item.h"
#include "effect.h"
#include "screen.h"

OWN(0x40f820, int *item_screen_record);   /* the file's own gp-relative global; item.h names it */

int special_item_message(Actor *actor, Actor *sender, int message, int data, void *reply)
{
    int type = actor->type;

    if ((unsigned int)(type - 0x118) < 5) {
        if (message == MSG_TAKE_ITEM) {
            int holder;
            Attach *attach = actor->attach;

            if (!attach)
                holder = 0;
            else if (attach->flags & ATTACH_FOLLOW)
                holder = 0;             /* ATTACH_FOLLOW: its own matrix is the world one, so it has no holder */
            else
                holder = (int)attach->parent;
            if (!holder) {
                Actor *template;

                actor_send_message(controlled_actor, actor, MSG_SET_ARMOR, ((SpecialItemData *)ACTOR_DATA(actor))->amount, 0);
                template = item_template_find(0x14a);
                actor_send_message(sender, actor, 0x8e, *(int *)((char *)template + 0x3c), 0);
                actor_delete(actor);
                return 1;
            }
        }
    } else if (message == MSG_USE) {
        char *record = 0;

        if (type == 0x111)
            record = item_screen_records;
        if (type == 0x112)
            record = item_screen_records + 0x18;
        if (type == 0x113)
            record = item_screen_records + 0x30;
        if (record) {
            item_screen_record = (int *)record;
            screen_push_enter(0x2a, 1);
            return 1;
        }
    } else if (message == 0x8f) {
        SpecialItemData *s;

        if (type == 0x117 && !(s = (SpecialItemData *)ACTOR_DATA(actor))->on) {
            s->on = 1;
            if (effect_container)
                s->effect_handle = effect_start(actor, effect_container->effect, 0.0f, 0, 1, 2);
            s->sound_handle = actor_play_sound(s->start_sound, actor, 0, 0.0f, 0.0f, 0);
        }
    } else if (message == 0x90) {
        SpecialItemData *s;

        if (type == 0x117 && (s = (SpecialItemData *)ACTOR_DATA(actor))->on) {
            s->on = 0;
            effect_stop(s->effect_handle, 0);
            actor_sound_stop(s->sound_handle, 0.0f);
            actor_play_sound(s->stop_sound, actor, 0, 0.0f, 0.0f, 0);
        }
    }
    return item_message(actor, sender, message, data, reply);
}
