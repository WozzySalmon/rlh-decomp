/* matanim_flip_update 0x14fbe0: UNCHECKED (match_check.py: NO MATCH, 114 words differ, ours 170 words, original
 * 168; without the pins the 2 and rand()'s result take other registers, and the flip loop's schedule follows them
 * (2 words longer); 2026-11-20: was a forced match, its two register pins dropped by the owner's rule of
 * 2026-11-19). The forced match's notes: the cases follow the original's block order (5-8, 9, 2, 3, 1), and two
 * register pins: rand()'s result in v0 and the constant 2 in v1.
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
            int two;
            int r;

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
