/* motion_blur_update 0x1ba630: byte for byte the original's (match_check.py: MATCH, 2026-11-13, written).
 * Fades the motion blur and draws its full-screen quad (verified: the words; the roles
 * of the record's floats are inferred from motion_blur_set, which starts the fade). Does nothing while the blur is
 * off, and nothing is drawn until it has a raster. While the duration left is positive it blends the strength from
 * the strength the blur started at toward the target, t = duration / duration_copy of the way, and takes 30 off the
 * duration; with the duration run out the strength snaps to the target, and with no target the blur turns itself
 * off. Then it hands motion_blur_draw_quad the raster and a colour whose red, green and blue are this file's grey
 * (0.51) x 255 and whose alpha is the strength x 255: the memset and four byte stores, passed as the packed word.
 * The original's two extra 4-byte copies before the call (the packed colour into a second local and straight back,
 * a no-op) are kept as its words have them. */
#include "screenfx.h"
#include "system.h"

/* The blur quad's grey, x 255 into red, green and blue (0.51 in the ELF's data, which the match build cannot
 * initialise: OWN writes 0 there, so its words are the original's but not its data). This file's own small data
 * (verified: one gp-relative read, here, and no other game code reaches it). */
OWN(0x4104b4, float motion_blur_grey);

void motion_blur_update(void)
{
    MotionBlurColour copy;
    MotionBlurColour packed;
    void *colour_memory;
    float t;

    if (motion_blur.active == 0)
        return;
    if (motion_blur.raster == 0)
        return;
    if (motion_blur.duration <= 0.0f) {
        motion_blur.current = motion_blur.target;
        if (motion_blur.target == 0.0f)
            motion_blur.active = 0;
    } else {
        t = motion_blur.duration / motion_blur.duration_copy;
        motion_blur.duration = motion_blur.duration - 30.0f;
        motion_blur.current = (1.0f - t) * motion_blur.target + t * motion_blur.from;
    }
    colour_memory = &packed;   /* through a pointer: the original calls memset, it does not store one word */
    memset(colour_memory, 0, sizeof packed);
    packed.red = (unsigned char)(motion_blur_grey * 255.0f);
    packed.green = (unsigned char)(motion_blur_grey * 255.0f);
    packed.blue = (unsigned char)(motion_blur_grey * 255.0f);
    packed.alpha = (unsigned char)(motion_blur.current * 255.0f);
    copy = packed;
    packed = copy;
    motion_blur_draw_quad((int)motion_blur.raster, packed);
}
