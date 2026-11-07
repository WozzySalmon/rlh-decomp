/* anim_clip_special_rate 0x19a7d0: the name (not a rate, despite the export's name) of the frame animation a clip starts: "Open" for clip 0x68, "Idle" for clip 1, "default" for any other (verified: the three words in the image point at those strings). */
#include "anim.h"

const char *anim_clip_special_rate(int clip)
{
    if (clip == 0x68)
        return anim_name_clip_104;
    if (clip == 1)
        return anim_name_clip_1;
    return anim_name_default;
}
