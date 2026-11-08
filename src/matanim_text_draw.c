/* matanim_text_draw 0x150a00: draws the stored text overlay onto the material's texture raster, clipped to the raster, at the stored position, font and alignment. */
#include "matanim.h"
#include "text.h"
#include "renderware.h"

void matanim_text_draw(void *material)
{
    RwRaster *raster;

    if (material && matanim_text) {
        raster = **(RwRaster ***)material;
        text_set_clip(0, 0, (short)raster->height, (short)raster->width);
        text_from_fb_x((short)matanim_text_x, (short)matanim_text_y);
        font_current = matanim_text_colour;
        text_layout(matanim_text, 1, matanim_text_align ? 4 : 6, 1, 1.0f, raster);
    }
}
