/* matanim_text_draw 0x150a00: byte for byte the original's (match_check.py: MATCH, 2026-11-12, adopted).
 * Draws the stored text overlay onto the material's texture raster, clipped to the raster, at the stored position,
 * font and alignment. */
#include "matanim.h"
#include "text.h"
#include "renderware.h"

/* The five words at 0x2cec00 are one record: the original builds the string pointer's address once
 * (lui s2,%hi; addiu s1,s2,%lo) and takes x, y, align and colour as its displacements (lh 4(s1), lh 8(s1),
 * lbu 16(s1), lw 12(s1)), reloading the string with the same %hi (lw a0,-5120(s2)). */
typedef struct MatanimTextState {
    char *text;                  /* +0x00 the overlay's string (menu memory) */
    int x;                       /* +0x04 */
    int y;                       /* +0x08 */
    int align;                   /* +0x0c 0: layout mode 6, else 4 */
    int colour;                  /* +0x10 its low byte becomes the current font */
} MatanimTextState;
#define MATANIM_TEXT ((MatanimTextState *)&matanim_text)

void matanim_text_draw(void *material)
{
    RwRaster *raster;

    if (material && matanim_text) {
        raster = **(RwRaster ***)material;
        text_set_clip(0, 0, (short)raster->height, (short)raster->width);
        text_from_fb_x((short)MATANIM_TEXT->x, (short)MATANIM_TEXT->y);
        font_current = MATANIM_TEXT->colour;
        text_layout(matanim_text, 1, MATANIM_TEXT->align ? 4 : 6, 1, raster, 1.0f);
    }
}
