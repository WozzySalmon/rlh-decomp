/* movie_subtitle_init 0x1618a0: byte for byte the original's (match_check.py: MATCH, 2026-11-09).
 * Prepares the movie subtitles (verified: disassembly; roles inferred): remembers the display base, the screen width
 * and height and the shift of the scaled y, marks all 63 font slots closed (the 1 first, in a local before the loop:
 * inferred from the order of the two `addiu reg,zero` before the loop), clears the current font and sets a white
 * colour, builds a 16-entry grey ramp palette (entry = alpha (i * 127) >> 4, colour 0x7f7f7f) swizzled into a
 * 256-entry table (index (i / 8) * 16 + i % 8), uploads it to the GS as a 16 x 16 image at texture block
 * `display_base` (sceGsSetDefLoadImage, FlushCache, sceGsExecLoadImage) and waits for the VIF1/GIF to go idle.
 * Returns display_base + 4, the next free block. */
#include "movie.h"
#include "movie_subtitle.h"
#include "scratchpad.h"

OWN(0x40fb5c, int movie_subtitle_vshift);

int movie_subtitle_init(int display_base, int width, int height, int vshift)
{
    unsigned int palette[256];
    char load_image_data[96];
    char *load_image = load_image_data;
    int i;

    movie_subtitle_screen_height = height;
    movie_subtitle_screen_width = width;
    {
        int closed = 1;

        for (i = 62; i >= 0; i--)
            movie_subtitle_fonts[i].closed = closed;
    }
    movie_subtitle_display_base = display_base;
    for (i = 0; i < 16; i++)
        palette[(i / 8) * 16 + i % 8] = ((i * 127) >> 4 << 24) + 0x7f7f7f;
    sceGsSetDefLoadImage(load_image, display_base, 1, 0, 0, 0, 16, 16);
    FlushCache(0);
    sceGsExecLoadImage(load_image, palette);
    dma_wait_vif1_gif_idle(0, 0);
    movie_subtitle_vshift = vshift;
    movie_subtitle_colour = 0x3f8000007f7f7f7fUL;
    movie_subtitle_font = 0;
    return display_base + 4;
}
