/* matanim_section_table_release 0x14ff60: When a section unloads, puts each used flip entry's first frame back on its
 * texture, then clears the table head. */
#include "matanim.h"
#include "system.h"

void matanim_section_table_release(int section)
{
    MatanimFlip *f = matanim_flips[section];
    int i;

    for (i = 15; i >= 0; i--, f++) {
        if (f->texture)
            RwTextureSetRaster(f->texture, f->rasters[0]);
    }
    memset(matanim_flips[section], 0, 16);
}
