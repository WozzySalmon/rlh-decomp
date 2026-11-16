/* anim_clip_special_rate 0x19a7d0: byte for byte the original's (match_check.py: MATCH, 2026-11-12, since its
 * third test of clip 0xa7 (which returns the default) supplies the dead li 0xa7 in the second branch's delay slot,
 * and OWN gives the default name the gp-relative load the file's own data gets).
 * The name (not a rate, despite the export's name) of the frame animation a clip starts: "Open" for clip 0x68,
 * "Idle" for clip 1, "default" for any other (verified: the three words in the image point at those strings; the
 * extra test of 0xa7, which also returns the default, is inferred from the li 0xa7 the original compares in its
 * second test and changes nothing). */
#include "anim.h"

/* The original reaches the default name gp-relative even where it is not in a branch delay slot, so its own file
 * defined it (rlh.h's OWN rule); the other two names it reaches that way only in delay slots, so they are others'. */
OWN(0x4101a0, const char *anim_name_default);

const char *anim_clip_special_rate(int clip)
{
    if (clip == 0x68)
        return anim_name_clip_104;
    if (clip == 1)
        return anim_name_clip_1;
    if (clip == 0xa7)
        return anim_name_default;
    return anim_name_default;
}
