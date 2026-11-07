/* anim_clip_length 0x19deb8: the length of a model instance's current clip, or 0 when it has none. */
struct ClipData { char unknown_0[0xc]; float length; };           /* +0xc length (inferred) */
struct ClipPlay { char unknown_0[0x8]; struct ClipData *clip; };  /* +0x8 (inferred) */
struct Instance { char unknown_0[0xc]; struct ClipPlay *play; };  /* +0xc (inferred) */

float anim_clip_length(struct Instance *instance)
{
    struct ClipPlay *play = instance->play;

    if (play && play->clip)
        return play->clip->length;
    return 0.0f;
}
