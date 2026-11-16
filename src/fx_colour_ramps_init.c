/* fx_colour_ramps_init 0x1e06d8: byte for byte the original's (match_check.py: MATCH, 2026-11-08 ).
 * A boot constructor: clears the 73 bitmap slots and level_texture_dictionary, stores 0x8000 at the start of each
 * of the four colour ramps, fills the ramps with colour_ramp_fill (1 to 256: black to red, green to yellow, black
 * to white, white to black, all with alpha 128 to 255; verified from the words), then destroys the current texture
 * dictionary through a tail call. Written count-up: the compiler reverses the counted loop itself. */
#include "fx.h"
#include "bitmap.h"
#include "level_data.h"
#include "matanim.h"

OWN(0x4107b0, void *level_texture_dictionary);   /* level_data.h names it in texture_dictionary_load (verified) */

void fx_colour_ramps_init(void)
{
    int i;

    for (i = 72; i != -1; i--)
        bitmap_slots[i] = 0;
    level_texture_dictionary = 0;
    for (i = 0; i < 256; i++) {
        fx_colour_ramp_0[0] = fx_colour_ramp_1[0] = fx_colour_ramp_2[0] = fx_colour_ramp_3[0] = 0x8000;
    }
    colour_ramp_fill((unsigned short *)fx_colour_ramp_0, 1, 256, 0, 0, 0, 128, 128, 0, 0, 255);
    colour_ramp_fill((unsigned short *)fx_colour_ramp_1, 1, 256, 0, 128, 0, 128, 255, 255, 0, 255);
    colour_ramp_fill((unsigned short *)fx_colour_ramp_2, 1, 256, 0, 0, 0, 128, 255, 255, 255, 255);
    colour_ramp_fill((unsigned short *)fx_colour_ramp_3, 1, 256, 255, 255, 255, 255, 0, 0, 0, 255);
    RwTexDictionaryDestroy(RwTexDictionaryGetCurrent());
}
