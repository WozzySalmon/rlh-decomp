/* anim_upper_update 0x19bcb8: per-update upkeep of the upper layer: resets it, restarts it if upper_mode flag 0x10 is set (clearing the flag), clears the upper clip and playing words when flag 0x100 is set (clearing that flag). */
#include "anim.h"

void anim_upper_reset(AnimState *anim);   /* 0x19b5c8 */
void anim_upper_start(AnimState *anim);   /* 0x19c170 */

void anim_upper_update(AnimState *anim)
{
    anim_upper_reset(anim);
    if (anim->upper_mode & 0x10) {
        anim->upper_mode &= ~0x10u;
        anim_upper_start(anim);
    }
    if (anim->upper_mode & 0x100) {
        anim->upper_clip = 0;
        anim->upper_playing = 0;
        anim->upper_mode &= ~0x100u;
    }
}
