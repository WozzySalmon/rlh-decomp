/* anim_clip_length 0x19deb8, for swap_check's tests: the length of a model
 * instance's current clip, or 0 when it has none. The layouts are only what
 * this function reads (open: what the records are). */
struct ClipData { char unknown_0[0xc]; float length; };           /* +0xc length */
struct ClipPlay { char unknown_0[0x8]; struct ClipData *clip; };  /* +0x8 */
struct Instance { char unknown_0[0xc]; struct ClipPlay *play; };  /* +0xc */

float anim_clip_length(struct Instance *instance)
{
    struct ClipPlay *play = instance->play;

    if (play && play->clip)
        return play->clip->length;
    return 0.0f;
}
