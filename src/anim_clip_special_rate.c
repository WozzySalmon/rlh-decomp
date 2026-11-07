/* anim_clip_special_rate 0x19a7d0: the stored rate word for clip 0x68, for clip 1, or for any other clip. */
#include "anim.h"

int anim_clip_special_rate(int clip)
{
    if (clip == 0x68)
        return anim_rate_clip_104;
    if (clip == 1)
        return anim_rate_clip_1;
    return anim_rate_default;
}
