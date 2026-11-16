/* platform_message 0x1cf038: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the original
 * reuses message for the 'back' flag (5 saved registers) and copies the panel point field by field into a second
 * local before platform_in_reach (the header takes a pointer; the original passes a by-value copy); cases ordered
 * 1, 0x2c, 2, 0x12, default, 0x2d).
 * A platform's messages. 1 sets off for a stop (the sender's, one along the chain for a player or NPC, or the
 * payload's) and tells the old stop it was left (0x17); 2 disables it; 0x12 deletes it; 0x2c (use) from a living
 * rider within reach of its panel sends it message 1. */
#include "platform.h"
#include "actor_kind.h"

int platform_message(Actor *actor, Actor *sender, int message, int data, void *reply)
{
    PlatformData *d = PLATFORM(actor);
    RwV3d panel, reach_pt;
    int has_panel;

    switch (message) {
    case MSG_START:
        if (d->enabled == 0) {
            d->enabled = 1;
            return 1;
        }
        if (d->moving)
            return 1;
        if (sender != d->current_stop)
            d->sound_handle = actor_play_sound(d->travel_sound, actor, 0, 0.0f, 0.0f, 0);
        if (sender->kind == KIND_PLATFORM_SUMMONER) {
            platform_route_to(sender, actor);
            platform_start_segment(actor, d->target_stop);
        } else if ((unsigned int)(sender->kind - KIND_PLAYER) < 2) {
            platform_step_stop(actor, data != 0);
            platform_start_segment(actor, d->target_stop);
        } else if (data && ((Actor *)data)->kind == KIND_PLATFORM_SUMMONER) {
            platform_route_to((Actor *)data, actor);
            platform_start_segment(actor, d->target_stop);
        }
        if (d->target_stop)
            actor_send_message(d->current_stop, actor, 0x17, 0, 0);
        return 1;
    case 0x2c:
        if (d->enabled == 0 || d->moving != 0 || !sender)
            return 1;
        if (ACTOR_HEALTH(sender) <= 0)
            return 1;
        has_panel = platform_panel_position(actor, &panel);
        message = message != 0x2d;
        if (!platform_can_go_back(actor, message))
            return 1;
        if (!(sender->flags2 & 8))
            return 1;
        reach_pt.x = panel.x;
        reach_pt.y = panel.y;
        reach_pt.z = panel.z;
        if (platform_in_reach(&reach_pt, sender, has_panel, d->reach))
            actor_send_message(actor, sender, MSG_START, message, 0);
        return 1;
    case MSG_STOP:
        d->enabled = 0;
        return 1;
    case MSG_DELETE:
        actor_delete(actor);
        return 1;
    default:
        return 0;
    case 0x2d:
        return 1;
    }
}
