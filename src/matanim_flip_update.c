/* matanim_flip_update 0x14fbe0: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since the cases
 * follow the original's block order (5-8, 9, 2, 3, 1), and two register pins: rand()'s result in v0 and the
 * constant 2 in v1).
 * Each tick steps the texture-flip entries of
 * every loaded world section: state 1 cycles the frames with the update
 * counter, state 2 waits for a random flicker (to frame 1), 3 flickers
 * through the frames, 5-8 count up, 9 resets to frame 0. */
#include "matanim.h"
#include "sound.h"
#include "screen.h"
#include "system.h"

void matanim_flip_update(void)
{
    int s, i;

    for (s = 0; s < MATANIM_SECTIONS; s++) {
        if (world_sections[s].loaded == 0)
            continue;
        for (i = 0; i < MATANIM_ENTRIES; i++) {
            MatanimFlip *f = &matanim_flips[s][i];
            register int two asm("$3"); /* nudge: the original's 2 is in v1; no call between its set and use */
            register int r asm("$2"); /* nudge: keep rand()'s result in v0 as the original does */

            if (f->texture == 0)
                continue;
            switch (f->state) {
            case 5:
            case 6:
            case 7:
            case 8:
                f->state = f->state + 1;
                break;
            case 9:
                RwTextureSetRaster(f->texture, f->rasters[0]);
                two = 2;
                f->state = two;
                break;
            case 2:
                if (update_counter % (unsigned int)(int)f->period == 0) {
                    r = rand();
                    if (r / 2 * 2 == r - 1) {
                        f->state = 5;
                        RwTextureSetRaster(f->texture, f->rasters[1]);
                    }
                }
                break;
            case 3:
                if (f->index == 0) {
                    if (update_counter % (unsigned int)(int)f->period == 0) {
                        r = rand();
                        if (r / 2 * 2 == r - 1) {
                            f->index = f->index + 1;
                            RwTextureSetRaster(f->texture, f->rasters[f->index]);
                        }
                    }
                } else {
                    f->index = f->index + 1;
                    if (!(f->index < f->count))
                        f->index = 0;
                }
                break;
            case 1:
                RwTextureSetRaster(f->texture,
                    f->rasters[(int)((float)update_counter / f->period) % f->count]);
                break;
            }
        }
    }
}
