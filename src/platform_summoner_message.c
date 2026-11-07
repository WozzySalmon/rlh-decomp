/* platform_summoner_message 0x1cf428: a summoner stop's messages. 1 arms it and calls its platform; 2 disarms; 0x16 and 0x17 set and clear its "platform here" flag; 0x2c (use) from a living actor within reach, while armed, calls the platform. */
#include "platform.h"
#include "trigger.h"

int platform_summoner_message(Actor *actor, Actor *sender, int message, int data, void *reply)
{
    PlatformSummonerData *d = PLATFORM_SUMMONER(actor);
    int call = 0;
    RwV3d pos;

    switch (message) {
    case 1:
        if (d->enabled == 0)
            d->enabled = 1;
        break;
    case 2:
        d->enabled = 0;
        return 1;
    case 0x16:
        trigger_set(d->here_flag, 1);
        return 1;
    case 0x17:
        trigger_set(d->here_flag, 0);
        return 1;
    case 0x2c:
        if (!sender || *(short *)((char *)sender + 0x26c) <= 0 || d->enabled == 0)
            return 1;
        pos = *(actor->attach ? actor_target_position(actor->attach) : &actor->pos);
        if (platform_in_reach(&pos, sender, 1, d->use_reach))
            call = d->platform != 0;
        if (!call)
            return 1;
        break;
    default:
        return 0;
    }
    actor_send_message(d->platform, actor, 1, 0, 0);
    return 1;
}
