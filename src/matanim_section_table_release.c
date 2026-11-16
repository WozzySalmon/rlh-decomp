/* matanim_section_table_release 0x14ff60: byte for byte the original's (match_check.py: MATCH, 2026-11-10,
 * adopted).
 * When a section unloads, puts each used flip entry's first frame back on its texture, then clears the table head.
 */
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
