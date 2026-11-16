/* music_cues_update 0x1d8e68: byte for byte the original's (match_check.py: MATCH, 2026-11-14, since each cue is
 * indexed as music_cues[n] per use, which rebuilds its address with a mult in every block, and the cases are in
 * the original's layout order, 1 4 2 5 3 6, so its shared step = -1 falls into the tail).
 * Every update steps each active music cue whose interval has passed, by its mode 1 to 6 (play to the end, loop,
 * fade up or down, ping-pong). The cases are in the order the original lays its blocks out in (verified: the jump
 * table's targets). */
#include "music.h"
#include "timer_clock.h"
#include "system.h"

void music_cues_update(void)
{
    int n;

    for (n = 0; n < 3; n++) {
        unsigned int now;

        if (music_cues[n].mode == 0)
            continue;
        now = fptoui((float)clock_accumulate_elapsed() * 0.01f);
        if (!(music_cues[n].interval < now - music_cues[n].last_step))
            continue;
        switch (music_cues[n].mode) {
        case 1:
            if (music_tracks[music_cues[n].track].length - 1 <= music_cues[n].frame)
                music_cues[n].mode = 0;
            break;
        case 4:
            if (music_tracks[music_cues[n].track].length - 1 <= music_cues[n].frame)
                music_cues[n].frame = 0;
            break;
        case 2:
            if (music_cues[n].frame == 0)
                music_cues[n].mode = 0;
            break;
        case 5:
            if (music_cues[n].frame == 0)
                music_cues[n].frame = music_tracks[music_cues[n].track].length;
            break;
        case 3:
            if (music_tracks[music_cues[n].track].length - 1 <= music_cues[n].frame) {
                music_cues[n].step = -1;
            } else if (music_cues[n].step == -1 && music_cues[n].frame == 0) {
                music_cues[n].mode = 0;
            }
            break;
        case 6:
            if (music_tracks[music_cues[n].track].length - 1 <= music_cues[n].frame) {
                music_cues[n].step = -1;
            } else if (music_cues[n].frame == 0) {
                music_cues[n].step = 1;
            }
            break;
        }
        music_cues[n].last_step = now;
        music_cues[n].frame += music_cues[n].step;
    }
}
