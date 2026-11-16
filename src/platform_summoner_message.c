/* platform_summoner_message 0x1cf428: byte for byte the original's (match_check.py: MATCH, 2026-11-13, since the
 * cases run 0x2c, 1, then the shared send, then 2/0x16/0x17; call set inside case 0x2c; pos copied member by
 * member; the platform pointer loaded into a local before the send, which puts its load in the branch's delay
 * slot; and the send keeps its goto, as writing it out in both arms leaves 14 words different).
 * A summoner stop's messages. 1 arms it and calls its platform; 2 disarms; 0x16 and 0x17 set and clear its
 * "platform here" flag; 0x2c (use) from a living actor within reach, while armed, calls the platform. */
#include "platform.h"
#include "trigger.h"

int platform_summoner_message(Actor *actor, Actor *sender, int message, int data, void *reply)
{
    PlatformSummonerData *d = PLATFORM_SUMMONER(actor);
    int call;
    RwV3d pos;
    RwV3d *p;
    Actor *plat;

    switch (message) {
    case 0x2c:
        if (!sender || *(short *)((char *)sender + 0x26c) <= 0 || d->enabled == 0)
            break;
        call = 0;
        p = actor->attach ? actor_target_position(actor->attach) : &actor->pos;
        pos.x = p->x;
        pos.y = p->y;
        pos.z = p->z;
        if (platform_in_reach(&pos, sender, 1, d->use_reach))
            call = d->platform != 0;
        if (!call)
            break;
        plat = d->platform;
        /* needed for the match: with the send written out here as well, 14 words differ */
        goto send;
    case MSG_START:
        plat = d->platform;
        if (d->enabled == 0)
            d->enabled = 1;
    send:
        actor_send_message(plat, actor, MSG_START, 0, 0);
        return 1;
    case MSG_STOP:
        d->enabled = 0;
        break;
    case 0x16:
        trigger_set(d->here_flag, 1);
        return 1;
    case 0x17:
        trigger_set(d->here_flag, 0);
        return 1;
    default:
        return 0;
    }
    return 1;
}
