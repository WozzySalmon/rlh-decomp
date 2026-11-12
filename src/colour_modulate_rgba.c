/* colour_modulate_rgba 0x189cc8: byte for byte the original's (match_check.py: MATCH, 2026-11-12, written).
 * Scales one packed colour by another, channel by channel, out = a * b / 255, and
 * returns the result by value (verified from the words: four byte load pairs, four multiply/divide-by-255 sequences,
 * four byte stores; the 255 is the divider in every one). The channels are named red, green, blue, alpha in packed
 * order 0xBBGGRR (inferred from the caller, which splits the result into the four bytes of a vertex colour).
 * The arguments and the result are 4-byte structs passed in one register each (verified: the arguments are spilled
 * whole and read byte by byte, and the result is built in a register from the local's bytes). */
#include "renderware.h"

RwRGBA colour_modulate_rgba(RwRGBA colour, RwRGBA tint)
{
    RwRGBA out;
    RwRGBA ret;
    unsigned int product;   /* one channel's product; the original keeps one for all four (verified) */

    product = (unsigned int)colour.red * tint.red;
    out.red = product / 255;
    product = (unsigned int)colour.green * tint.green;
    out.green = product / 255;
    product = (unsigned int)colour.blue * tint.blue;
    out.blue = product / 255;
    product = (unsigned int)colour.alpha * tint.alpha;
    out.alpha = product / 255;
    ret = out;
    return ret;
}
