/* platform_message 0x1cf038: a platform's messages. 1 sets off for a stop (the sender's, one along the chain for a player or NPC, or the payload's) and tells the old stop it was left (0x17); 2 disables it; 0x12 deletes it; 0x2c (use) from a living rider within reach of its panel sends it message 1. */
#include "platform.h"

int platform_message(Actor *actor, Actor *sender, int message, int data, void *reply)
{
    PlatformData *d = PLATFORM(actor);
    RwV3d panel;
    int has_panel, back;

    switch (message) {
    case 1:
        if (d->enabled == 0) {
            d->enabled = 1;
            return 1;
        }
        if (d->moving)
            return 1;
        if (sender != d->current_stop)
            d->sound_handle = actor_play_sound(d->travel_sound, actor, 0, 0, 0.0f, 0.0f);
        if (sender->kind == 0x40) {
            platform_route_to(sender, actor);
            platform_start_segment(actor, d->target_stop);
        } else if ((unsigned int)(sender->kind - 5) < 2) {
            platform_step_stop(actor, data != 0);
            platform_start_segment(actor, d->target_stop);
        } else if (data && ((Actor *)data)->kind == 0x40) {
            platform_route_to((Actor *)data, actor);
            platform_start_segment(actor, d->target_stop);
        }
        if (d->target_stop)
            actor_send_message(d->current_stop, actor, 0x17, 0, 0);
        return 1;
    case 2:
        d->enabled = 0;
        return 1;
    case 0x12:
        actor_delete(actor);
        return 1;
    case 0x2c:
        if (d->enabled == 0 || d->moving != 0 || !sender)
            return 1;
        if (*(short *)((char *)sender + 0x26c) <= 0)
            return 1;
        has_panel = platform_panel_position(actor, &panel);
        back = message != 0x2d;
        if (!platform_can_go_back(actor, back))
            return 1;
        if (!(sender->flags2 & 8))
            return 1;
        if (platform_in_reach(&panel, sender, has_panel, d->reach))
            actor_send_message(actor, sender, 1, back, 0);
        return 1;
    case 0x2d:
        return 1;
    default:
        return 0;
    }
}
